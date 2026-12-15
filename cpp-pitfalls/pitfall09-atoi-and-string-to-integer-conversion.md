# Pitfall: Parsing Integers with `std::atoi`

> **Takeaway:** `std::atoi` returns `0` when no conversion is possible, making invalid input indistinguishable from a valid zero. It also accepts numeric prefixes without reporting trailing characters, and out-of-range results cause undefined behavior. Prefer `std::stoi` with exception and position checks, or `std::from_chars` for non-throwing integer parsing.

## The problem

The `<cstdlib>` header provides `std::atoi`, a function that converts a C-style string to an `int`:

```cpp
#include <cstdlib>
#include <iostream>

int main() {
    std::cout << std::atoi("42") << '\n';     // 42
    std::cout << std::atoi("0") << '\n';      // 0
    std::cout << std::atoi("hello") << '\n';  // 0
    std::cout << std::atoi("12abc") << '\n';  // 12
}
```

The results for `"0"` and `"hello"` are identical, although only the first string represents an integer. A nonzero result does not necessarily indicate valid input either: `"12abc"` produces `12`.

Consequently, neither `result == 0` nor `result != 0` is a reliable test of parsing success.

## Why it happens

`std::atoi` skips leading whitespace, accepts an optional sign, and reads decimal digits until it encounters a character that cannot be converted.

Its interface returns only the resulting integer. It does not provide a separate error status or report where parsing stopped.

| Input | Result | Explanation |
| --- | --- | --- |
| `"42"` | `42` | Valid integer |
| `"0"` | `0` | Valid zero |
| `""` | `0` | No conversion |
| `"hello"` | `0` | No conversion |
| `"  -42"` | `-42` | Leading whitespace and sign are accepted |
| `"12abc"` | `12` | Only the numeric prefix is converted |
| `"3.14"` | `3` | Parsing stops at the decimal point |
| `"999999999999999999999999"` | Undefined behavior | Out of range for a typical 32-bit `int` |

Do not rely on `errno`, a particular return value, or an exception to detect overflow from `std::atoi`. Its interface provides no reliable error-reporting mechanism.

## Use `std::stoi` with error checking

Since C++11, `<string>` provides `std::stoi`, which converts a `std::string` to an `int` and reports conversion failures through exceptions:

- `std::invalid_argument`: no conversion could be performed.
- `std::out_of_range`: the converted value is outside the representable range of `int`.

However, `std::stoi` also accepts numeric prefixes. For example, `std::stoi("12abc")` returns `12` without throwing. Use its optional position parameter (`std::size_t*`) to check whether the entire string was consumed.

```cpp
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    const std::string text = "12abc";

    try {
        std::size_t pos = 0;
        const int value = std::stoi(text, &pos, 10);

        if (pos != text.size()) {
            std::cout << "Unexpected trailing characters.\n";
        } else {
            std::cout << "Value: " << value << '\n';
        }
    } catch (const std::invalid_argument&) {
        std::cout << "Invalid integer.\n";
    } catch (const std::out_of_range&) {
        std::cout << "Integer out of range.\n";
    }
}
```

The position check rejects trailing characters, including trailing whitespace. Leading whitespace and an optional `+` or `-` sign are still accepted by `std::stoi`. If the input format requires stricter validation, check those characters separately.

## Use `std::from_chars` for non-throwing parsing

Since C++17, `<charconv>` provides `std::from_chars`. It parses a character range without requiring a null terminator and reports errors through a return value rather than exceptions.

```cpp
#include <charconv>
#include <iostream>
#include <string_view>
#include <system_error>

int main() {
    const std::string_view text = "42";
    int value = 0;

    const char* first = text.data();
    const char* last = first + text.size();
    const auto [ptr, ec] = std::from_chars(first, last, value, 10);

    if (ec == std::errc::invalid_argument) {
        std::cout << "Invalid integer.\n";
    } else if (ec == std::errc::result_out_of_range) {
        std::cout << "Integer out of range.\n";
    } else if (ptr != last) {
        std::cout << "Unexpected trailing characters.\n";
    } else {
        std::cout << "Value: " << value << '\n';
    }
}
```

A successful full conversion requires both `ec == std::errc{}` and `ptr == last`.
On invalid input or an out-of-range result, the destination value is left unchanged; check `ec` before `ptr != last`, because `ptr` still advances past the parsed digits on `result_out_of_range`.

Unlike `std::stoi`, integer `std::from_chars` does not skip leading whitespace or accept a leading `+` sign; only a leading `-` is accepted for signed integer types.
It is locale-independent and does not allocate memory, making it well suited for parsers and performance-sensitive code.

## Related traps

- In C or when working with C-style interfaces, use `strtol` (`std::strtol` in C++) instead of `atoi`. Check the end pointer for missing digits and trailing characters, check `errno` for `ERANGE` after setting it to zero before the call, and verify that the returned `long` fits in `int` before converting it.
- `std::stol`, `std::stoll`, and related functions follow similar parsing conventions. Choosing a wider result type does not eliminate the need to check errors and trailing characters.
- Numeric conversion and input validation are different tasks. If an input must match a particular format, such as an unsigned decimal identifier without whitespace, enforce those requirements explicitly.

For ordinary C++ code, `std::stoi` is a convenient choice when exceptions are appropriate. For explicit, non-throwing error handling, prefer `std::from_chars`. Avoid `std::atoi` when parsing success or numeric range matters.
