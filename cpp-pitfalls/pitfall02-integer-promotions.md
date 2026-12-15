# Pitfall: Integer Promotions

> **Takeaway:** Small integer types typically promote to `int` before arithmetic or bitwise operations. An unsigned operand does not necessarily produce an unsigned result, and the destination type does not determine the type used to evaluate an expression.

## The problem

It is tempting to assume that arithmetic on two unsigned integers always produces an unsigned result:

```cpp
#include <iostream>

int main() {
    unsigned short a = 5;
    unsigned short b = 10;

    auto diff = a - b;
    std::cout << diff << '\n';  // -5 on typical platforms
}
```

On a platform with 16-bit `short` and 32-bit `int`, both operands promote to `int` before subtraction. The result is therefore a signed `int`, not an `unsigned short`.

The examples below assume 8-bit bytes, 16-bit `short`, and 32-bit `int`, unless otherwise stated.

## Why it happens

Integer promotions convert certain integer types to a type of higher conversion rank before an operation takes place. For ordinary narrow integer types such as `char`, `signed char`, `unsigned char`, `short`, and `unsigned short`, the rule is:

- If `int` can represent every value of the original type, promote to `int`.
- Otherwise, promote to `unsigned int`.
- `bool` promotes to `int`, with `false` becoming `0` and `true` becoming `1`.

These promotions preserve the original value. An unsigned value does not have to remain unsigned, and a negative signed value remains negative when promoted to `int`.

Integer promotions occur in many arithmetic and bitwise expressions, unary `+`, unary `-`, `~`, shifts, and default argument promotions for arguments passed through `...`.

On typical platforms, the following expression types can be verified at compile time (C++17):

```cpp
#include <type_traits>

static_assert(std::is_same_v<decltype(+true), int>);
static_assert(std::is_same_v<decltype(+static_cast<unsigned char>(1)), int>);
static_assert(std::is_same_v<decltype(+static_cast<unsigned short>(1)), int>);
```

Integer promotions are distinct from the usual arithmetic conversions. For many binary operators, the operands are first promoted and then converted to a common type. A conversion to the destination type, if needed, happens after the expression has been evaluated.

## Mixing signed and unsigned values

A subtraction that produces a negative `int` can become surprising when compared with an unsigned value:

```cpp
#include <iostream>

int main() {
    unsigned short a = 5;
    unsigned short b = 10;
    unsigned int threshold = 3;

    if (a - b < threshold) {
        std::cout << "Smaller\n";
    } else {
        std::cout << "Not smaller\n";  // Actual output
    }
}
```

The expression is evaluated in two stages:

1. Both `a` and `b` promote to `int`, so `a - b` produces `-5`.
2. The comparison applies the usual arithmetic conversions to `int` and `unsigned int`. The negative value is converted to `unsigned int`, becoming `4294967291` on a platform with 32-bit `unsigned int`.

The comparison is therefore false. This conversion is well-defined; it is not signed integer overflow.

If a negative difference is meaningful, preserve it as a signed value. In C++20, `std::cmp_less` provides a safe comparison between these signed and unsigned integer types:

```cpp
#include <utility>

const int diff = a - b;
if (std::cmp_less(diff, threshold)) {
    // Correctly treats -5 as smaller than 3.
}
```

Before C++20, an explicit range or sign check can achieve the same result. Avoid blindly casting an unsigned value to `int`, since it may exceed the range of `int`.

## Bitwise complement and unexpected high bits

The bitwise complement operator `~` applies integer promotions to its operand:

```cpp
#include <iostream>

int main() {
    unsigned char flags = 0x0F;

    auto inverted = ~flags;  // int, with value -16
    unsigned int mask = inverted;

    std::cout << std::hex << mask << '\n';  // fffffff0
}
```

On the assumed platform, using two's complement representation, the operation complements all 32 bits of the promoted `int`, not just the original eight bits:

```text
Original byte:  00000000 00000000 00000000 00001111
Complement:     11111111 11111111 11111111 11110000
```

If an eight-bit complement is intended, explicitly convert the result back to the desired width:

```cpp
unsigned char narrow_mask = static_cast<unsigned char>(~flags);
// narrow_mask has value 0xF0.
```

Without this conversion, an expression such as `~flags == 0xF0` is false because the promoted result is `-16`, not `240`.

Using `std::uint8_t` does not avoid integer promotions. When available, it is still a narrow integer type and typically promotes to `int`.

## Shift operations use the promoted type

Both operands of a shift undergo integer promotions, and the result has the type of the promoted left operand:

```cpp
unsigned short s = 1;
auto shifted = s << 20;  // int, with value 1048576
```

The shift is performed using the width of `int`, not the width of `unsigned short`. A shift count that is negative or greater than or equal to the width of the promoted left operand causes undefined behavior:

```cpp
short x = 1;
auto valid = x << 30;  // Valid with 32-bit int.
// auto invalid = x << 32;  // Undefined behavior with 32-bit int.
```

Signed left shifts require particular care across language versions.
In C++14 and C++17, shifting a nonnegative signed value is well-defined if the mathematical result is representable in the promoted left operand's type (whereas shifting a negative signed value or overflowing that signed type is undefined).
In C++20, shifting a nonnegative signed value still requires the mathematical result to be representable in the promoted type (overflow remains undefined behavior), whereas unsigned types follow modular arithmetic modulo $2^N$ where $N$ is the width of the promoted type.

For bit masks, prefer an explicitly unsigned left operand of sufficient width:

```cpp
#include <cstdint>

std::uint32_t mask = std::uint32_t{1} << 31;
```

On the assumed platform, this produces `0x80000000` using unsigned arithmetic. Unsigned operands do not make invalid shift counts safe.

## Negating a narrow unsigned integer

Unary `-` also applies integer promotions before computing its result:

```cpp
#include <iostream>
#include <type_traits>

int main() {
    unsigned char value = 1;
    auto negated = -value;

    static_assert(std::is_same_v<decltype(negated), int>);
    std::cout << negated << '\n';  // -1

    unsigned char byte = static_cast<unsigned char>(negated);
    std::cout << static_cast<int>(byte) << '\n';  // 255
}
```

The negation produces a signed `int`. Converting that result back to `unsigned char` produces a value congruent modulo 256 on an eight-bit platform.

By contrast, negating an `unsigned int` performs unsigned arithmetic directly. This distinction matters when using `auto`, `decltype`, function overloads, or templates.

## Related traps

- **Character classification:** A negative `char` promotes to a negative `int`. Passing it to a `<cctype>` function is undefined unless its value equals `EOF`. For byte-oriented text, use `std::isdigit(static_cast<unsigned char>(ch))`.
- **Intermediate overflow:** Even unsigned narrow operands can produce signed overflow. With 16-bit `unsigned short` and 32-bit `int`, multiplying two values of `60000` overflows `int`. Assigning the result to a wider type does not prevent this; widen an operand before multiplication, for example `static_cast<unsigned long long>(a) * b`.
- **Assignment does not control evaluation:** `unsigned char result = a - b;` does not make the subtraction an eight-bit unsigned operation. The subtraction happens first, followed by conversion to `unsigned char`.
- **Platform assumptions:** On a platform with 16-bit `int` and 16-bit `unsigned short`, `unsigned short` promotes to `unsigned int` instead. Avoid assuming that the promotion behavior observed on one platform is universal.

When the result's sign or width matters, reason about the promoted operands, the operation's result type, and the final conversion separately. Use explicit conversions at the stage where they are needed, and verify assumptions with `decltype` or `static_assert` when appropriate.
