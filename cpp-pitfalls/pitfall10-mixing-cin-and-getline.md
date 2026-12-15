# Pitfall: Mixing `operator>>` and `std::getline`

> **Takeaway:** Formatted input with `operator>>` usually leaves the trailing newline unread. A subsequent `std::getline` may consume that newline and return an empty string. Use `ignore()` to discard the remainder of the current line, and use `clear()` first if the stream is in a failed state.

## The problem

Reading a number followed by a line of text is a common input pattern:

```cpp
#include <iostream>
#include <string>

int main() {
    int age{};
    std::string name;

    std::cout << "Enter age: ";
    std::cin >> age;

    std::cout << "Enter full name: ";
    std::getline(std::cin, name);

    std::cout << "Name: [" << name << "]\n";
}
```

Suppose the user enters `25` and presses Enter. The program may immediately print `Name: []` without waiting for the name. The input operation has not failed; it simply read an empty line.

## Why it happens

`operator>>` and `std::getline` follow different input rules:

- `operator>>` performs formatted input. By default, it skips leading whitespace and extracts a value according to its type. It does not necessarily consume the whitespace following that value.
- `std::getline` reads characters until a delimiter is encountered (`'\n'` by default). It extracts and discards the delimiter without storing it in the resulting string.

For input containing `25\nAlice Smith\n`, the unread input changes as follows:

```text
Initially:                   25\nAlice Smith\n
After std::cin >> age:       \nAlice Smith\n
After getline(cin, name):    Alice Smith\n
```

The first `std::getline` encounters the leftover newline immediately. Since no characters precede the delimiter, `name` becomes empty. Consuming the delimiter counts as extraction, so an empty result in this case is not itself a stream failure.

## Discard the remainder of the current line

When the next value is intended to begin on a new line, use `ignore()` before switching to `std::getline`:

```cpp
#include <iostream>
#include <limits>
#include <string>

int main() {
    int age{};
    std::string name;

    std::cout << "Enter age: ";
    if (!(std::cin >> age)) {
        std::cerr << "Invalid age.\n";
        return 1;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Enter full name: ";
    if (std::getline(std::cin, name)) {
        std::cout << "Name: [" << name << "]\n";
    }
}
```

The call to `ignore()` extracts and discards characters up to and including the next newline (`'\n'`), or stops early if end-of-file is reached.
Using `std::numeric_limits<std::streamsize>::max()` removes the character-count cap rather than reading an unbounded amount of memory.

A plain `std::cin.ignore()` discards at most one character. It works when exactly one newline remains, but fails to remove the entire line if the number is followed by spaces or other characters.

## Recover from failed input with `clear()` and `ignore()`

A leftover newline and a failed extraction are different problems. If the user enters `abc` when an integer is expected, formatted extraction sets `failbit`. Further ordinary input operations cannot proceed normally until the error state is reset.

```cpp
#include <iostream>
#include <limits>
#include <string>

int main() {
    int age{};
    std::string name;

    while (true) {
        std::cout << "Enter age: ";
        if (std::cin >> age) {
            break;
        }

        if (std::cin.eof() || std::cin.bad()) {
            return 1;
        }

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid age. Try again.\n";
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Enter full name: ";
    if (std::getline(std::cin, name)) {
        std::cout << "Name: [" << name << "]\n";
    }
}
```

The order matters:

- `clear()` resets the stream's error flags; it does not discard unread characters.
- `ignore()` discards the remaining characters of the invalid input line.
- Retry the extraction.

Calling `ignore()` while `failbit` is set will not discard the invalid input.
Conversely, calling `clear()` alone leaves the offending characters unread and causes the next extraction to fail again.

After a successful extraction, `clear()` is unnecessary: only the remaining line needs to be discarded.

## Use `std::ws` when leading whitespace is irrelevant

Another option is to consume leading whitespace before reading the line:

```cpp
std::getline(std::cin >> std::ws, name);
```

`std::ws` consumes consecutive whitespace characters, including spaces, tabs, and newlines. Unlike `ignore(..., '\n')`, it can skip multiple blank lines and remove leading spaces from the next line. Use it only when leading whitespace and blank lines are not meaningful input.

## Related traps

- Do not discard the remainder of a line if it contains text that should be read. For input such as `25 Alice Smith`, `ignore(..., '\n')` would discard the name as well.
- If the input stream hits EOF during `ignore()`, `eofbit` is set and a subsequent `std::getline` will not wait for more input.
- Do not use `std::cin.sync()` or `fflush(stdin)` as a portable substitute for discarding unread input.
- Successful numeric extraction does not imply that the entire line is valid. For example, `25abc` can be accepted as the integer `25`, leaving `abc` unread. If complete-line validation matters, read with `std::getline` first and parse the resulting string separately.
- When preserving leading spaces, empty lines, or exact line boundaries matters, prefer line-based input throughout rather than mixing formatted and line-based extraction.
