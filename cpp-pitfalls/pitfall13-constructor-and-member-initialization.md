# Pitfall: Constructor and Member Initialization

> **Takeaway:** A default constructor does not necessarily initialize scalar members. Give members sensible default values, and use a constructor's member initializer list to initialize them directly rather than assigning to them in the constructor body.

## The problem

A class can have a perfectly valid default constructor without giving every member a usable initial value:

```cpp
#include <string>

struct Account {
    std::string owner;
    int id;
    double balance;
};

void example() {
    Account account;

    // account.owner is an empty string.
    // account.id and account.balance have not been initialized.
    // double amount = account.balance;  // Undefined behavior through C++23.
}
```

The implicitly defined default constructor default-initializes the members. The `std::string` member is default-constructed, but no initialization is performed for the scalar members in this example.

Do not assume that uninitialized members contain zero or predictable garbage values. A program that appears to work in a debug build may behave differently in an optimized build. Neither behavior makes the read valid.

## Why it happens

Default-initializing a class object selects a constructor. For an ordinary non-delegating constructor, each non-static data member is initialized before the constructor body executes:

- If the member appears in the member initializer list, that initializer is used.
- Otherwise, if the member has a default member initializer, that initializer is used.
- Otherwise, the member is default-initialized. For scalar types such as `int`, `double`, and raw pointers, this performs no initialization. For class types, default-initialization selects a constructor.

These rules apply to both implicitly defined default constructors and user-written constructors.

Storage duration also matters. Objects with static or thread storage duration are zero-initialized if constant initialization is not performed, before any subsequent dynamic initialization. This can explain why an apparently identical global object and local object behave differently.

## Give members sensible defaults

Since C++11, default member initializers provide a convenient way to establish a valid initial state:

```cpp
#include <string>

struct Account {
    std::string owner;
    int id = 0;
    double balance = 0.0;
    int* linked_id = nullptr;
};

void example() {
    Account account;
    // All members now have well-defined initial values.
}
```

Use defaults that make sense for the class rather than blindly setting every numeric member to zero. If a member must be supplied by the caller, require it through a constructor instead.

### Do not rely on empty braces to fix every class

For the original `Account` aggregate without default member initializers, `Account a{};` initializes the omitted scalar members to zero. However, empty braces do not guarantee zero-initialization of members in every class:

```cpp
struct Counter {
    int value;

    Counter() {}  // User-provided default constructor.
};

void example() {
    Counter a;    // value is not initialized.
    Counter b{};  // value is still not initialized.
}
```

For a non-aggregate class, value-initialization first zero-initializes the object if the selected default constructor is not user-provided, and then default-initializes it. A user-provided default constructor skips that preliminary zero-initialization.

Default member initializers avoid relying on this distinction for ordinary member defaults.

## Initialize members instead of assigning to them

Consider a constructor that assigns values in its body:

```cpp
#include <string>

class Account {
    std::string owner_;
    double balance_;

public:
    Account(const std::string& owner, double balance) {
        owner_ = owner;
        balance_ = balance;
    }
};
```

Before the body begins, `owner_` has already been default-constructed and `balance_` has been default-initialized without receiving a value. The two statements in the body perform assignment, not initialization.

Assigning to the previously uninitialized `balance_` is valid because the assignment does not read its old value. However, directly initializing both members is clearer:

```cpp
#include <string>

class Account {
    std::string owner_;
    double balance_;

public:
    Account(const std::string& owner, double balance)
        : owner_(owner), balance_(balance) {}
};
```

The member initializer list directly initializes `owner_` using the string's copy constructor and initializes `balance_` from the supplied argument. It avoids the separate default-construction and assignment operations for `owner_`.

For simple scalar members, the generated machine code may be identical. The main distinction is the language semantics, not a guaranteed performance improvement.

## Know which members require initialization

Some members cannot simply be default-initialized and assigned later. Common examples include scalar `const` members, reference members, and class-type members without an accessible, usable default constructor:

```cpp
class Token {
    int value_;

public:
    explicit Token(int value) : value_(value) {}
};

class Session {
    const int id_;
    int& counter_;
    Token token_;

public:
    Session(int id, int& counter)
        : id_(id), counter_(counter), token_(id) {}
};
```

- `id_` must receive an initial value; it cannot be assigned to afterward.
- `counter_` must bind to an object during initialization. Assigning through a reference modifies the referred-to object rather than rebinding the reference.
- `token_` must be constructed with an argument because `Token` has no default constructor.

A member initializer list is not the only solution. A valid default member initializer can also supply the required initialization:

```cpp
struct Settings {
    const int limit = 100;
    Token token{42};
};
```

A reference member may likewise have a valid default member initializer. Also, some `const` class-type members can be default-initialized if their types satisfy the applicable rules; the restriction is not a blanket requirement to list every `const` member explicitly.

## Initialize members in declaration order

Members are initialized in the order in which they are declared in the class, not the order in which they appear in the member initializer list:

```cpp
struct Range {
    int begin;
    int end;

    // Incorrect: begin is initialized before end.
    explicit Range(int last) : end(last), begin(end - 1) {}
};
```

Initializing `begin` reads `end` before it has been initialized. Reordering the initializer list alone cannot fix the problem. Initialize from the constructor parameter instead:

```cpp
struct Range {
    int begin;
    int end;

    explicit Range(int last) : begin(last - 1), end(last) {}
};
```

This example assumes `last - 1` is representable as an `int`. Keep initializer lists in declaration order and avoid dependencies on members that have not yet been initialized. Warnings such as `-Wreorder` in GCC and Clang help identify mismatched ordering.

## Related traps

- A member initializer list overrides a default member initializer for the same member. The default member initializer is not evaluated in that constructor.
- `new Account` default-initializes the object, whereas `new Account()` value-initializes it. Neither spelling guarantees that a user-provided constructor initializes every member.
- A default constructor explicitly defaulted on its first declaration is not user-provided. An otherwise equivalent constructor defaulted outside the class after its first declaration is user-provided.
- Through C++23, reading an uninitialized `int` or `double` in the examples above generally causes undefined behavior. C++26 distinguishes indeterminate values from erroneous values: ordinary uninitialized automatic storage generally starts with erroneous values, while dynamic storage starts with indeterminate values. Evaluating such scalar values can therefore cause erroneous behavior or undefined behavior, respectively. Initialize members rather than relying on either behavior.
- Initializing a reference member does not extend the lifetime of an object supplied by the caller. Ensure that the referred-to object outlives any use of that member.
