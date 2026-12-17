# Pitfall: Exception Safety in Copy and Move Assignment

> **Takeaway:** Do not release an object's existing resource before acquiring its replacement if acquisition can throw. In copy assignment, prepare the new resource before committing the change. In move assignment, releasing the old resource first can be safe when ownership transfer cannot throw and self-move assignment is handled correctly.

## The problem

Consider a class that owns a dynamically allocated integer. Its copy assignment operator must replace the existing resource with an independent copy of the source's resource.

A tempting implementation is to release the old resource first:

```cpp
// Inside a resource-owning class with an int* member named data_.
Value& operator=(const Value& other) {
    delete data_;
    data_ = new int(*other.data_);
    return *this;
}
```

This implementation has two independent problems:

- If `new` throws `std::bad_alloc`, the assignment to `data_` never takes place. The pointer still holds its previous, now-dangling value. A later destructor may attempt to delete the same allocation again.
- If the object is assigned to itself (`a = a`), releasing `data_` also invalidates `other.data_`. Dereferencing it, if allocation succeeds, accesses an object whose lifetime has ended.

The example also assumes that the source owns an integer. A class that permits an empty or moved-from state must handle a null source pointer as well.

## Why it happens

Unlike construction, assignment operates on an object that already exists and may already own resources. Replacing a resource involves two separate responsibilities:

1. Acquire or prepare the replacement resource.
2. Release the old resource and install the replacement.

If the first step can fail, performing the second step too early can leave the object in an invalid state.

Exception safety is commonly described using three guarantees:

| Guarantee | Meaning |
| --- | --- |
| Basic guarantee | If an exception occurs, invariants are preserved and resources are not leaked. |
| Strong guarantee | If an exception occurs, the operation has no observable effect on the state it promises to preserve. |
| No-throw guarantee | The operation does not throw exceptions. |

For copy assignment, the strong guarantee is often a useful goal: if copying fails, the destination should retain its original value. The failing implementation above does not even provide the basic guarantee.

## Acquire the new resource before releasing the old one

The following complete C++11 example manages a single dynamically allocated integer. A null pointer represents an empty state, which is also the state left by a move.

```cpp
#include <utility>

class Value {
public:
    explicit Value(int value)
        : data_(new int(value)) {}

    ~Value() {
        delete data_;
    }

    Value(const Value& other)
        : data_(clone(other.data_)) {}

    Value& operator=(const Value& other) {
        if (this == &other) {
            return *this;
        }

        int* replacement = clone(other.data_);  // May throw.
        delete data_;                           // Does not throw.
        data_ = replacement;
        return *this;
    }

    Value(Value&& other) noexcept
        : data_(other.data_) {
        other.data_ = nullptr;
    }

    Value& operator=(Value&& other) noexcept {
        if (this != &other) {
            delete data_;
            data_ = other.data_;
            other.data_ = nullptr;
        }
        return *this;
    }

private:
    static int* clone(const int* source) {
        return source ? new int(*source) : nullptr;
    }

    int* data_;
};

int main() {
    Value a(10);
    Value b(20);

    a = b;             // Copy assignment.
    a = a;             // Safe self-copy assignment.
    a = std::move(b);  // Move assignment; b becomes empty.
    a = std::move(a);  // Safe self-move assignment; a is unchanged.
}
```

If `clone` throws during copy assignment, neither `data_` nor the resource it owns has been modified. Once cloning succeeds, the remaining operations cannot throw in this example. The copy assignment operator therefore provides the strong exception guarantee for the destination.

The self-assignment check avoids unnecessary allocation and copying. It is not what provides exception safety: even when two distinct objects are involved, deleting the old resource before an allocation that may throw is still unsafe.

In this implementation, preparing the replacement before deleting the old resource also makes self-copy assignment safe without an explicit check. The check is an optimization, not a correctness requirement for that particular implementation.

For more complicated resources, use an RAII object to hold the replacement until it is committed. A raw temporary pointer can leak if another operation throws after allocation succeeds.

## Consider copy-and-swap

Another way to implement copy assignment is to construct a temporary copy and swap its resources with the destination. Replace the copy assignment operator in the preceding class with:

```cpp
Value& operator=(const Value& other) {
    Value temp(other);  // May throw; *this is unchanged.
    swap(temp);         // Commit the replacement.
    return *this;
}

void swap(Value& other) noexcept {
    std::swap(data_, other.data_);
}
```

If construction of `temp` fails, the destination remains unchanged. Otherwise, the swap transfers the old resource to `temp`, whose destructor releases it when the function returns.

This implementation handles self-copy assignment naturally. It provides the strong guarantee here because the copy is prepared independently, the swap cannot throw, and destruction cannot throw.

Copy-and-swap is simple, but it may allocate and copy unnecessarily during self-assignment or when existing storage could be reused. For example, a buffer-owning class may benefit from retaining its allocated capacity when copying a smaller buffer.

## Move assignment is different

Copy assignment creates an independent resource. Move assignment can instead transfer ownership of an existing resource without allocating a replacement.

In the `Value` example, these operations are sufficient:

```cpp
Value& operator=(Value&& other) noexcept {
    if (this != &other) {
        delete data_;
        data_ = other.data_;
        other.data_ = nullptr;
    }
    return *this;
}
```

Releasing the destination's old resource first is safe here because deleting an `int`, assigning raw pointers, and setting a pointer to `nullptr` cannot throw. The source's resource is distinct from the destination's resource under the class's exclusive-ownership invariant.

The self-move check is important for this implementation. Without it, `a = std::move(a)` would release the very resource that the operation is supposed to transfer. This particular sequence would leave `a` empty; other unguarded implementations may leave dangling pointers or violate their invariants. The check preserves the original value.

Since C++14, `std::exchange` can express the ownership transfer more concisely (with `<utility>`):

```cpp
Value& operator=(Value&& other) noexcept {
    if (this != &other) {
        delete data_;
        data_ = std::exchange(other.data_, nullptr);
    }
    return *this;
}
```

The source is left in a valid empty state. A moved-from object does not universally have to be empty; its permitted state depends on the type's contract.

## Do not assume every move assignment is noexcept

`noexcept` is a promise, not a mechanism that makes an operation safe. If an exception escapes a `noexcept` function, `std::terminate` is called.

A move assignment operator can throw when, for example, it moves a member whose move assignment can throw or must allocate storage instead of transferring ownership. Allocator-aware containers may need to move individual elements when their allocators do not permit transferring the underlying allocation.

Defaulted move operations normally derive their exception specification from the corresponding operations of their base classes and members. For a user-written move assignment operator, declare `noexcept` only when the implementation can honor that guarantee.

A non-throwing move constructor is particularly useful for container reallocation: `std::vector` can often move elements rather than copy them when preserving its exception guarantee. This is about move **construction**, not a blanket requirement that move assignment be `noexcept`.

## Prefer the Rule of Zero

Most application classes should not manage raw owning pointers directly. If a resource is a sequence of values, a standard container can often provide the required ownership and value semantics:

```cpp
#include <cstddef>
#include <vector>

class Buffer {
public:
    explicit Buffer(std::size_t size)
        : data_(size) {}

private:
    std::vector<int> data_;
};
```

The compiler-generated copy and move operations delegate to `std::vector`. The container manages allocation, cleanup, and ownership transfer according to its own guarantees.

For exclusive ownership of a single dynamically allocated object, `std::unique_ptr` is often appropriate. It supports ownership transfer but deliberately disables copying. If the enclosing class needs deep-copy semantics, those semantics must be implemented explicitly or provided by another value-like resource wrapper.

## Related traps

- A self-assignment check alone does not protect copy assignment against allocation failure.
- Do not confuse moving a raw pointer with transferring ownership. `std::move(ptr)` does not reset the source pointer; the ownership transfer must be implemented explicitly.
- A defaulted move operation on a raw owning pointer merely copies its pointer value. It does not automatically prevent double deletion.
- If a class directly manages a resource, consider all five copy, move, and destruction operations together (the Rule of Five).
- Prefer an explicit prepare-and-commit structure when copying multiple resources. Updating members one at a time can leave an object partially modified if a later operation throws.
- Return `*this` by reference from conventional assignment operators to support chained assignment such as `a = b = c`.
