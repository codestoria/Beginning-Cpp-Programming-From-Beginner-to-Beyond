# Pitfall: Uninitialized Arrays and Zero Initialization

> **Takeaway:** A local array of built-in numeric types is not automatically initialized to zero. Use brace initialization when zero values are required. Arrays with static storage duration are zero-initialized when no initializer is provided, while `std::vector<int>(n)` constructs `n` elements initialized to zero.

## The problem

It is tempting to create a local array and assume that its elements initially contain zero:

```cpp
#include <iostream>

int main() {
    int counts[5];  // Elements are not initialized.

    ++counts[0];  // Error: reads an uninitialized value.
    std::cout << counts[0] << '\n';
}
```

The increment reads the existing value before writing a new one. Because the element has not been initialized, the program cannot rely on its behavior. An uninitialized element may appear to contain zero or some leftover memory value, but neither is guaranteed.

## Why it happens

The initialization of an array depends on its storage duration, element type, and initializer.

```cpp
int global_counts[5];  // All elements are zero.

void example() {
    int local_counts[5];          // Elements are not initialized.
    static int static_counts[5];  // All elements are initially zero.
}
```

`local_counts` has automatic storage duration. Without an initializer, its `int` elements are default-initialized, which performs no initialization for this type.

Both `global_counts` and `static_counts` have static storage duration. Without explicit initializers, their elements are zero-initialized. A local `static` array also retains its values between function calls; it is not reset on every call.

Automatic arrays are commonly stored on the stack, but C++ does not require a stack-based implementation. Their uninitialized elements should not be treated as usable random values. Before C++26, reading such an `int` is undefined behavior; C++26 changes default-initialized reads of ordinary automatic variables to erroneous behavior while keeping undefined behavior for cases involving indeterminate values.

## Initialize arrays explicitly

Use an empty brace initializer to initialize every element of a numeric array to zero:

```cpp
#include <iostream>

int main() {
    int counts[5]{};

    ++counts[0];
    std::cout << counts[0] << '\n';  // Prints 1.
}
```

Partial aggregate initialization also initializes the remaining numeric elements to zero:

```cpp
int a[5] = {0};     // {0, 0, 0, 0, 0}
int b[5] = {1, 2};  // {1, 2, 0, 0, 0}
int c[5] = {1};     // {1, 0, 0, 0, 0}, not five ones.
```

To assign the same nonzero value to every element, use `std::fill`:

```cpp
#include <algorithm>
#include <iterator>

int main() {
    int counts[5];
    std::fill(std::begin(counts), std::end(counts), 1);
}
```

It is also valid to leave an array uninitialized when every element is assigned a value before it is read.

## Prefer standard containers when appropriate

Unlike an uninitialized local built-in array, a size-constructed `std::vector<int>` using the default allocator contains zero-initialized elements:

```cpp
#include <vector>

int main() {
    std::vector<int> counts(5);     // {0, 0, 0, 0, 0}
    std::vector<int> values(5, 1);  // {1, 1, 1, 1, 1}
}
```

The size constructor creates the requested number of elements. With the default allocator, those elements are value-initialized. For built-in numeric types, this produces zero; for class types, initialization depends on the type's constructors.

For a fixed-size container, `std::array` provides a standard-library alternative, but it still requires explicit initialization for built-in numeric elements:

```cpp
#include <array>

void example() {
    std::array<int, 5> a;    // Elements are not initialized.
    std::array<int, 5> b{};  // All elements are zero.
}
```

## Related traps

- `std::vector<int> v(5)` creates five zeros, whereas `std::vector<int> v{5}` creates one element with the value `5`.
- `reserve(5)` increases a vector's capacity but does not create elements. Indexing an empty vector after `reserve` is invalid; use `resize(5)` or the size constructor instead.
- `new int[5]` leaves the elements uninitialized, while `new int[5]{}` initializes them to zero. Prefer standard containers for automatic resource management.
- `memset` fills bytes rather than assigning typed values. For example, setting every byte to `1` does not generally produce integer elements equal to `1`. Prefer brace initialization or `std::fill`.
- A compiler may warn about uninitialized reads, but the absence of a warning does not establish that every element has been initialized.
