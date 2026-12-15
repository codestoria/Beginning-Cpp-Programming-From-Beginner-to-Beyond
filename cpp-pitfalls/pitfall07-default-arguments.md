# Pitfall: Default Arguments in Function Declarations

> **Takeaway:** Place default arguments at the end of the parameter list and specify each default only once. When a function has a separate declaration and definition, prefer placing the defaults in the declaration visible to callers.

## The problem

It is tempting to give a parameter a default value while leaving a subsequent parameter without one:

```cpp
// Error: b has no default argument.
void f(int a = 1, int b);
```

For ordinary parameters, once a default argument is specified, every subsequent parameter must also have a default argument available from the current declaration or a previous declaration in the same scope.

The following are two valid alternatives (considered independently):

```cpp
void f(int a = 1, int b = 2);  // Both parameters have defaults.
```

```cpp
void f(int a, int b = 2);  // Only the last parameter has a default.
```

## Why it happens

Default arguments allow callers to omit trailing arguments.
Explicit arguments are matched to parameters from left to right:

```cpp
void f(int a = 1, int b = 2);

f(10, 20);   // a = 10, b = 20
f(10);       // a = 10, b = 2
f();         // a = 1,  b = 2
// f(, 20);  // Error: cannot skip the first argument.
```

C++ does not provide syntax for skipping an earlier argument while supplying a later one.
Place required parameters before optional parameters so that callers can omit a contiguous sequence of trailing arguments.

## Specify each default only once

Another common mistake is repeating a default argument in both the function declaration and its definition:

```cpp
// Declaration
double calc_cost(double base_cost, double tax_rate = 0.06);

// Error: the default argument for tax_rate is repeated.
double calc_cost(double base_cost, double tax_rate = 0.06) {
    return base_cost * (1.0 + tax_rate);
}
```

Within the visible declarations in scope, a redeclaration cannot redefine a default argument that is already visible, even if the new default is identical to the original one.
A later declaration in the same scope can supply a default argument for a parameter that does not yet have one — while keeping earlier defaults intact, provided any parameter with a default is not given `= ...` again — though keeping defaults in a single place (typically the header declaration) is much easier to maintain.

## Keep defaults in the declaration

When a function is declared in a header and defined in a source file, put its default arguments in the header:

```cpp
// cost.h
#pragma once

double calc_cost(double base_cost, double tax_rate = 0.06);
```

```cpp
// cost.cpp
#include "cost.h"

double calc_cost(double base_cost, double tax_rate) {
    return base_cost * (1.0 + tax_rate);
}
```

```cpp
// main.cpp
#include "cost.h"

int main() {
    double regular = calc_cost(100.0);       // Uses the default tax rate.
    double custom = calc_cost(100.0, 0.08);  // Uses an explicit tax rate.
}
```

Callers typically only include the header or see a forward declaration rather than the function definition; if a default argument were written only in the `.cpp` definition, callers compiling elsewhere would not know what fallback value to use. Default arguments are determined from the declarations visible at the call site, so keeping them in the header makes them consistently available to every source file that includes it before the call is made. Also make sure any names or constants used inside a default argument expression are already declared where the call occurs.

If there is no separate declaration, specify the default directly in the function definition before the calls that use it:

```cpp
double calc_cost(double base_cost, double tax_rate = 0.06) {
    return base_cost * (1.0 + tax_rate);
}
```

## Related traps

- Default arguments are evaluated at each call site when the argument is omitted, not once when the function is declared or defined.
- Default arguments are not part of a function's type and do not create additional overloads; calling through a function pointer does not supply default arguments either.
- Avoid overloads that become ambiguous when default arguments are used, such as `void f(int);` and `void f(int, int = 0);`. A call to `f(1)` cannot select between them.
