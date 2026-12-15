# Pitfall: Comparing and Assigning C-Style Strings

> **Takeaway:** The operators `==`, `<`, and `>` compare pointers rather than string contents when used with C-style strings. Character arrays cannot be assigned directly with `=`. Use `std::strcmp` for content comparison and bounded copying when working with character buffers, or prefer `std::string` for ordinary C++ string operations.

## The problem

Two character arrays can contain identical text without comparing equal:

```cpp
#include <iostream>

int main() {
    char first[] = "hello";
    char second[] = "hello";

    std::cout << std::boolalpha;
    std::cout << (first == second) << '\n';  // false
}
```

Both arrays contain the same characters, including the terminating null character (`'\0'`), but they occupy different storage. The comparison tests their addresses, not their contents.

Assignment presents a different problem:

```cpp
char text[16] = "hello";  // OK: initialization
text = "world";           // Error: arrays cannot be assigned
```

Initializing an array with a string literal is valid. Assigning a new string literal to an existing array is not.

## Why it happens

A C-style string is a sequence of characters terminated by a null character. It is commonly stored in a `char` array and accessed through a `char*` or `const char*`.

In most expressions, an array undergoes an array-to-pointer conversion, producing a pointer to its first element. Consequently, the built-in comparison operators operate on pointers:

- `==` and `!=` test pointer equality and inequality, not character equality.
- `<`, `>`, `<=`, and `>=` compare pointers according to pointer comparison rules, not lexicographical order. Relational ordering is well-defined within the same array (or one past its end), whereas for pointers into unrelated objects or arrays, the result is generally unspecified.

The assignment operator does not copy array elements. Assigning one pointer to another merely changes which object the destination pointer points to:

```cpp
const char* first = "hello";
const char* second = "world";

first = second;  // Copies the pointer, not the characters.
```

Both pointers now refer to the same string literal. No character buffer has been copied or modified.

## Compare contents with `std::strcmp`

The `<cstring>` header provides `std::strcmp`, which compares two null-terminated strings lexicographically:

```cpp
#include <cstring>
#include <iostream>

int main() {
    char first[] = "apple";
    char second[] = "banana";
    char third[] = "apple";

    std::cout << std::boolalpha;
    std::cout << (std::strcmp(first, third) == 0) << '\n';  // true
    std::cout << (std::strcmp(first, second) < 0) << '\n';  // true
    std::cout << (std::strcmp(second, first) > 0) << '\n';  // true
}
```

The return value indicates the ordering:

| Return value | Meaning |
| --- | --- |
| Negative | The first string precedes the second. |
| Zero | The strings have identical contents. |
| Positive | The first string follows the second. |

Test the sign of the result rather than assuming that `std::strcmp` returns `-1`, `0`, or `1`.
Characters are compared as `unsigned char` values, which is not locale-aware dictionary ordering (and matches `std::string`'s default character comparison behavior).

Both arguments must point to valid null-terminated strings. Passing a null pointer or a buffer without a reachable null terminator can result in undefined behavior.

## Copy contents into a character array

Use `std::strcpy` only when the destination has enough space for the source string and its null terminator:

```cpp
#include <cstring>
#include <iostream>

int main() {
    char text[16] = "hello";
    std::strcpy(text, "world");

    std::cout << text << '\n';  // world
}
```

The destination has room for all six characters, including `'\0'`. `std::strcpy` does not check the buffer capacity, and overlapping source and destination ranges are not allowed.

When the source length is not known in advance, check the capacity before copying:

```cpp
#include <cstring>

bool copy_text(char (&destination)[16], const char* source) {
    // Precondition: source points to a valid null-terminated string
    // and does not overlap destination.
    if (std::strlen(source) >= sizeof(destination)) {
        return false;
    }

    std::strcpy(destination, source);
    return true;
}
```

The array reference preserves the destination's size. An ordinary `char*` parameter would not provide that information through `sizeof`.

## Prefer `std::string` in C++

Unlike raw character arrays and pointers, `std::string` is a class with value semantics and overloaded comparison and assignment operators:

```cpp
#include <iostream>
#include <string>

int main() {
    std::string first = "apple";
    std::string second = "banana";
    std::string third = "apple";

    std::cout << std::boolalpha;
    std::cout << (first == third) << '\n';  // true
    std::cout << (first < second) << '\n';  // true
    std::cout << (second > first) << '\n';  // true

    first = second;  // Assigns the string value.
    first = "pear";  // Replaces the contents.
}
```

The comparison operators compare character sequences lexicographically, and assignment replaces the destination's contents. `std::string` manages its own storage, so there is no need to manually size a destination buffer before assignment.

Comparisons between a `std::string` and a valid C-style string also compare contents:

```cpp
#include <iostream>
#include <string>

int main() {
    std::string name = "Alice";
    const char* expected = "Alice";

    bool equal = (name == expected);
    std::cout << std::boolalpha << equal << '\n';  // true
}
```

The distinction is not simply C versus C++. C-style strings retain their pointer-based comparison behavior in C++ as well. Content comparison works here because a `std::string` operand enables the appropriate overloaded operator.

## Related traps

- Comparing two string literals with `==` does not compare their contents. Implementations may share storage for identical literals, so do not rely on the resulting pointer equality.
- `std::strncpy` is not a general drop-in safety replacement for `std::strcpy`: it may leave the destination without a null terminator when the source is too long.
- `std::string` can contain embedded null characters. `std::strcmp` stops at the first null character, whereas `std::string` comparison considers the entire stored sequence.
- For non-owning, read-only string access, C++17 `std::string_view` also provides content comparisons. It does not own the underlying storage, so the referenced characters must remain alive for as long as they are accessed.

Prefer `std::string` for owning text and `std::string_view` for suitable non-owning interfaces. Reserve raw character buffers and C string functions for cases that require them, such as interoperability with C APIs.
