# Pitfall: Implicitly Declared and Deleted Special Member Functions

> **Takeaway:** A special member function that is not implicitly declared is different from one that is declared but defined as deleted. Understand which operations the compiler supplies, how deleted operations affect overload resolution, and when `= default` can restore an operation. Prefer the Rule of Zero for ordinary classes.

## The problem

Adding a destructor to a class can unexpectedly change how objects are constructed from rvalues:

```cpp
#include <iostream>
#include <utility>

struct Record {
    Record() = default;

    Record(const Record&) {
        std::cout << "Copy\n";
    }

    ~Record() = default;
};

int main() {
    Record a;
    Record b = std::move(a);  // Prints Copy.
}
```

Neither the user-declared copy constructor nor the user-declared destructor allows an implicit move constructor to be declared. The copy constructor can bind its `const Record&` parameter to the xvalue produced by `std::move(a)`.

The code compiles, but it copies rather than moves. `std::move` itself does not transfer resources or guarantee that a move operation is called.

## Why it happens

Since C++11, a class has six categories of special member functions:

| Special member function | Typical declaration |
| --- | --- |
| Default constructor | `T()` |
| Copy constructor | `T(const T&)` |
| Copy assignment operator | `T& operator=(const T&)` |
| Move constructor | `T(T&&)` |
| Move assignment operator | `T& operator=(T&&)` |
| Destructor | `~T()` |

These are common signatures, not the only permitted forms. The compiler follows separate rules for declaring and defining each operation.

- **Implicitly declared:** The compiler introduces the declaration when the language rules permit it. An implicitly declared special member function is defaulted.
- **Implicitly defined:** The compiler supplies the implementation of a usable defaulted operation when required, such as when it is odr-used.
- **Not implicitly declared:** The compiler does not introduce the operation at all.
- **Defined as deleted:** The function exists, but cannot be called. A defaulted operation can become deleted because the language requires deletion or because the necessary operations on its subobjects are not usable.

A function declared with `= default` or `= delete` is still **user-declared**. A function defaulted on its first declaration is not user-provided; these terms are not interchangeable.

## Distinguish missing and deleted operations

An absent move constructor leaves the copy constructor available for overload resolution:

```cpp
#include <utility>

struct CopyOnly {
    CopyOnly() = default;
    CopyOnly(const CopyOnly&) = default;
};

struct NoMove {
    NoMove() = default;
    NoMove(const NoMove&) = default;
    NoMove(NoMove&&) = delete;
};

int main() {
    CopyOnly a;
    CopyOnly b = std::move(a);  // OK: copy constructor.

    NoMove x;
    // NoMove y = std::move(x);  // Error: deleted move constructor.
}
```

`CopyOnly` has no implicitly declared move constructor. In `NoMove`, the explicitly deleted move constructor participates in overload resolution and is the better match for the xvalue. Selecting it makes the program ill-formed; overload resolution does not retry with the copy constructor.

There is an important exception: a **defaulted move constructor or move assignment operator that is defined as deleted** is ignored by overload resolution. This allows a suitable copy operation to be selected instead.

```cpp
#include <utility>

struct Member {
    Member() = default;
    Member(const Member&) = default;
    Member(Member&&) = delete;
};

struct Wrapper {
    Member member;

    Wrapper() = default;
    Wrapper(const Wrapper&) = default;
    Wrapper(Wrapper&&) = default;
};

int main() {
    Wrapper a;
    Wrapper b = std::move(a);  // OK: copies Wrapper.
}
```

Memberwise move construction would select the deleted `Member(Member&&)`. The defaulted `Wrapper(Wrapper&&)` is therefore defined as deleted and ignored by overload resolution. The usable copy constructor of `Wrapper` is selected instead.

Overload resolution selects the best match, not the best usable match. The special rule for deleted defaulted moves removes those functions from consideration; it is not a general fallback rule for deleted functions.

## Know which declarations affect other operations

The following table assumes a class with ordinary, copyable and movable subobjects and only the user-declared function shown in the first column. The user-declared function's own implementation is not specified by the table.

| User declaration | Default ctor | Copy ctor | Copy assignment | Move ctor | Move assignment | Destructor |
| --- | --- | --- | --- | --- | --- | --- |
| None | I | I | I | I | I | I |
| Default ctor | U | I | I | I | I | I |
| Other non-copy/non-move constructor | — | I | I | I | I | I |
| Copy ctor | — | U | I* | — | — | I |
| Copy assignment | I | I* | U | — | — | I |
| Move ctor | — | D | D | U | — | I |
| Move assignment | I | D | D | — | U | I |
| Destructor | I | I* | I* | — | — | U |

- **I:** Implicitly declared and defaulted.
- **I\*:** Implicitly declared and defaulted, but its implicit definition is deprecated in this situation.
- **D:** Implicitly declared and defined as deleted.
- **—:** Not implicitly declared.
- **U:** User-declared.

The table describes declaration rules, not a guarantee that an operation is callable. In particular:

- Any user-declared constructor suppresses the implicit default constructor.
- A user-declared copy constructor, copy assignment operator, move constructor, move assignment operator, or destructor suppresses implicit declaration of either missing move operation.
- Declaring either move operation causes any implicitly declared copy operations to be defined as deleted.
- Declaring a destructor does not by itself delete the copy operations. Relying on their implicit definitions in this situation is deprecated, not prohibited.

For classes that directly manage resources, these rules help avoid silently introducing memberwise operations when the author has already taken control of copying, moving, or destruction. They do not, however, prove that the remaining operations preserve the class's invariants.

## Restore operations with `= default` when appropriate

A user-declared destructor suppresses implicit moves, but they can be explicitly requested. Similarly, declaring a move operation does not prevent explicitly defaulting a copy operation:

```cpp
#include <string>

struct Record {
    std::string name;

    Record() = default;
    ~Record() = default;

    Record(const Record&) = default;
    Record& operator=(const Record&) = default;
    Record(Record&&) = default;
    Record& operator=(Record&&) = default;
};
```

All six operations are usable here. The string member provides the necessary copy, move, and destruction behavior. No handwritten deep copy is required merely because a move constructor was declared.

Defaulting an operation does not override restrictions imposed by subobjects:

```cpp
#include <memory>

struct Owner {
    std::unique_ptr<int> resource;

    Owner() = default;
    Owner(const Owner&) = default;  // Defined as deleted.
    Owner(Owner&&) = default;       // Usable.
};
```

The copy constructor cannot copy the `std::unique_ptr` member. If independent copies are required, the class must implement suitable copy semantics or use a different representation. If exclusive ownership is intentional, explicitly deleting the copy operation can make that policy clearer.

## Prefer the Rule of Zero

Let resource-owning members manage their own lifetimes whenever possible:

```cpp
#include <string>
#include <vector>

struct Document {
    std::string title;
    std::vector<int> pages;
};
```

`Document` needs no handwritten copy, move, or destruction operations. Its members supply the required behavior, and the compiler-generated operations compose that behavior.

The Rule of Zero does not mean that every class becomes copyable. A class containing a `std::unique_ptr`, for example, is normally movable but not copyable when no other declaration interferes.

When a class directly manages a resource and needs custom copy, move, or destruction behavior, follow the **Rule of Five**: consider all five of those operations together, and implement, default, or delete each as appropriate. The default constructor is not part of the Rule of Five, but its availability should still be considered.

Neither rule requires writing all five functions by hand. In particular, defaulting a move for a raw owning pointer merely copies its pointer value; it does not transfer ownership or reset the source.

## Related traps

- A `const int` or reference data member can make defaulted assignment unavailable without preventing copy construction. Assignment and construction have different requirements.
- A member without a dedicated move constructor may still be constructible from an rvalue through its copy constructor. Memberwise move need not move every member.
- `std::is_move_constructible<T>::value` tests whether construction from a `T&&` expression is valid, not whether `T` declares a move constructor. A copy-only class can satisfy the trait.
- Explicitly defaulting a function after its first declaration makes it user-provided. Defaulting on the first declaration is often preferable when the default behavior is intended.

## Further reading

- [Copy constructors](https://en.cppreference.com/w/cpp/language/copy_constructor.html)
- [Move constructors](https://en.cppreference.com/w/cpp/language/move_constructor.html)
- [Copy assignment operators](https://en.cppreference.com/w/cpp/language/copy_assignment.html)
- [Move assignment operators](https://en.cppreference.com/w/cpp/language/move_assignment.html)
- [The Rule of Three, Five, and Zero](https://en.cppreference.com/w/cpp/language/rule_of_three.html)
