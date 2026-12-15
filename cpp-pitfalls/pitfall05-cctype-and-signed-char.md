# Pitfall: Passing `char` to `<cctype>` Functions

> **Takeaway:** When passing a character from a string to a `<cctype>` function such as `std::isdigit`, `std::isalpha`, or `std::tolower`, convert it to `unsigned char` first. Passing a negative `char` value that is not `EOF` causes undefined behavior.

## The problem

Character classification functions are commonly used when parsing strings:

```cpp
#include <cctype>
#include <string>

bool contains_digit(const std::string& text) {
    for (char ch : text) {
        if (std::isdigit(ch)) {  // Potential undefined behavior.
            return true;
        }
    }
    return false;
}
```

This code may work correctly for ordinary ASCII text, but it is not safe for arbitrary input. On platforms where `char` is signed, non-ASCII bytes in a UTF-8 string can produce negative values. Passing such a value to `std::isdigit` violates its argument requirements unless the value equals `EOF`.

The same problem applies to other `<cctype>` functions, including `std::isalpha`, `std::isspace`, `std::tolower`, and `std::toupper`.

## Why it happens

These functions accept an `int` argument, but not every `int` value is valid. The argument must be either:

- A value representable as `unsigned char`.
- The special value `EOF`.

The signedness of plain `char` is implementation-defined. On a typical platform with 8-bit bytes and signed `char`, consider a byte with the hexadecimal value `0xE4`:

| Interpretation | Value |
| --- | ---: |
| As `unsigned char` | 228 |
| As signed `char` | -28 |
| After promotion from signed `char` to `int` | -28 |

Integer promotion preserves the negative value rather than recovering the original unsigned byte value. Since `-28` is neither representable as `unsigned char` nor equal to `EOF` on typical platforms, passing it to a `<cctype>` function causes undefined behavior.

Some implementations use lookup tables for character classification. An invalid argument may lead to an out-of-bounds access, although the actual behavior depends on the implementation. A program that appears to work is not necessarily correct.

## Convert to `unsigned char` first

Convert the character before passing it to the classification function:

```cpp
#include <cctype>
#include <string>

bool contains_digit(const std::string& text) {
    for (char ch : text) {
        if (std::isdigit(static_cast<unsigned char>(ch))) {
            return true;
        }
    }
    return false;
}
```

Converting to `int` directly does not solve the problem:

```cpp
std::isdigit(ch);                              // Potential undefined behavior.
std::isdigit(static_cast<int>(ch));            // Still unsafe.
std::isdigit(static_cast<unsigned char>(ch));  // Safe for character bytes.
```

Converting to `unsigned char` yields a valid non-negative byte value, which then undergoes standard integer promotion to `int` when passed to the function.

## Use safe predicates with standard algorithms

The same issue arises when passing character classification functions to algorithms such as `std::all_of` and `std::find_if`.

Use a lambda that accepts `unsigned char`:

```cpp
#include <algorithm>
#include <cctype>
#include <string>

bool all_digits(const std::string& text) {
    return std::all_of(text.begin(), text.end(), [](unsigned char ch) {
        return std::isdigit(ch) != 0;
    });
}
```

Each character is converted to `unsigned char` when passed to the lambda. The comparison with zero makes the boolean result explicit: classification functions return zero for false and a nonzero value for true, not necessarily `1`.

Note that `std::all_of` returns `true` for an empty string. Add a `!text.empty()` check if at least one digit is required.

## Use direct comparisons for basic digits

If the goal is simply to recognize the digits `'0'` through `'9'`, a direct comparison is often clearer:

```cpp
bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}
```

This avoids the argument restrictions of `<cctype>` and does not depend on the current locale. The C++ basic execution character set guarantees that these ten digit values are consecutive.

On ASCII-compatible systems, similar range comparisons can recognize ASCII letters. Unlike digits, however, the standard does not require alphabetic characters to have consecutive values in every execution character encoding.

## Related traps

- **External input:** User input, network messages, configuration files, and other external text may contain unexpected bytes. Do not assume that input is ASCII merely because it usually contains letters or digits.
- **Locale and UTF-8:** Some `<cctype>` functions, such as `std::isalpha` and `std::tolower`, depend on the current C locale. `std::isdigit` is not locale-sensitive under the standard rules. These functions operate on individual byte values, not complete UTF-8 characters; casting to `unsigned char` prevents undefined behavior but does not provide Unicode-aware classification or case conversion.
- **Preserve `EOF`:** When reading with a function such as `std::getchar`, keep its result as `int` and check for `EOF` before converting to `unsigned char`. On platforms where `EOF` is `-1` and `char` is signed, a `0xFF` byte (`-1`) can otherwise collide with `EOF` or be misclassified.
- **Do not confuse `<cctype>` with `<locale>`:** Two-argument `std::isalpha(ch, loc)` comes from `<locale>` rather than `<cctype>`, and looks up facets for the argument's character type. Passing `static_cast<unsigned char>(ch)` selects `std::ctype<unsigned char>`, which can throw `std::bad_cast` if that facet is not installed in `loc`.
