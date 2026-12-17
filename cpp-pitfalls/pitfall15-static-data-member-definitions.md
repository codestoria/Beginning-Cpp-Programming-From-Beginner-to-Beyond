# Pitfall: Static Data Member Declarations and Definitions

> **Takeaway:** A non-inline static data member declaration inside a class is not a definition. Provide one namespace-scope definition when the member is odr-used, or use an inline static data member in C++17 and later. Non-static data members, by contrast, are subobjects of individual class instances.

## The problem

Suppose a class stores both per-player health and a shared player count:

```cpp
class Player {
public:
    int health = 100;
    static int num_players;
};

int main() {
    Player p;
    ++Player::num_players;
}
```

The class declaration is valid, but the program typically fails to link with an undefined reference to `Player::num_players` (or an unresolved external symbol on MSVC).

The declaration tells the compiler the member's name and type, but it does not provide the definition required by the use in `main`. Creating a `Player` object does not create the static member.

Trying to initialize the ordinary non-inline static member directly in the class does not solve the problem:

```cpp
class Player {
public:
    static int num_players = 0;  // Error: non-inline static int.
};
```

## Why it happens

A class definition describes a type, including the layout and initialization of its non-static data members. It does not, by itself, create an instance of that class.

A non-static data member is a subobject of each containing object. For example:

```cpp
class Player {
public:
    int health = 100;
};

int main() {
    Player p1;
    Player p2;

    p1.health = 80;
    // p2.health is still 100.
}
```

Each `Player` has its own `health` member. Its storage is part of the containing object, and its lifetime is governed by the construction and destruction of that object. The member does not need a separate namespace-scope definition.

A static data member is different. It is not a subobject of any `Player` instance and does not contribute to the per-object storage required by `sizeof(Player)`. An ordinary static data member has static storage duration and can be used even when no instance of the class exists.

The in-class declaration of a non-inline static data member introduces the member without defining it. When the program odr-uses the member, such as by modifying it or taking its address, a definition is required.

## Define non-inline static members in one source file

For a class shared across translation units, place the class definition in a header and the static member definition in one source file:

```cpp
// player.hpp
#ifndef PLAYER_HPP
#define PLAYER_HPP

class Player {
public:
    int health = 100;
    static int num_players;
};

#endif
```

```cpp
// player.cpp
#include "player.hpp"

int Player::num_players = 0;
```

```cpp
// main.cpp
#include "player.hpp"
#include <iostream>

int main() {
    Player p1;
    Player p2;

    p1.health = 80;
    Player::num_players = 2;

    std::cout << p1.health << ' ' << p2.health << '\n';
    std::cout << Player::num_players << '\n';
}
```

Compile and link both source files:

```bash
g++ -std=c++11 main.cpp player.cpp -o player
```

Output:

```text
80 100
2
```

The out-of-class definition uses the qualified name `Player::num_players`. Do not repeat the `static` specifier there. The initializer is optional in this example: `int Player::num_players;` also defines the member, and its initial value is zero because it has static storage duration.

The count is updated explicitly here. Declaring a static counter does not automatically track object construction or destruction.

## Avoid multiple definitions in headers

It is tempting to put the definition next to the class:

```cpp
// player.hpp
#pragma once

class Player {
public:
    static int num_players;
};

int Player::num_players = 0;  // Problem if included in multiple translation units.
```

If two source files include this header, each translation unit contains a definition of the same non-inline variable. For an ordinary externally linked class, this violates the One Definition Rule (ODR). A typical toolchain reports a multiple-definition linker error, although the standard does not require a diagnostic for this cross-translation-unit violation.

Include guards and `#pragma once` prevent repeated inclusion within a translation unit. They do not prevent the header from being included in other translation units.

## Use inline static members in C++17 and later

C++17 introduced inline variables, allowing a static data member to be defined directly inside its class:

```cpp
// player.hpp
#pragma once

class Player {
public:
    int health = 100;
    inline static int num_players = 0;
};
```

No separate definition in `player.cpp` is needed. The member can be used just as before:

```cpp
Player::num_players = 2;
```

For an inline variable with external linkage, equivalent definitions may appear in multiple translation units, provided the ODR requirements are satisfied. They denote one entity with one address, not a separate variable in each source file.

Here, `inline` concerns the definition and linkage model (allowing identical definitions across translation units under the ODR), not a guarantee of inlining. It does not mean that the variable is copied into each object or that accesses are necessarily optimized away—just as `inline` on a function allows multiple definitions across translation units without requiring the compiler to inline calls.

## Compare static and non-static members

| Property | Non-static data member | Ordinary non-inline static data member |
| --- | --- | --- |
| Ownership | Part of each class object | Shared independently of class instances |
| Storage | Within the containing object | Static storage duration |
| Lifetime | Governed by the containing object's lifetime | Independent of class instances |
| Object size | Can contribute to object size | Does not contribute to per-object storage |
| In-class declaration | Specifies a member subobject | Declares the static member without defining it |
| Separate definition | Not needed | Required when odr-used |
| Typical access | `p.health` | `Player::num_players` |

## Related traps

- **`static const` integral members:** A non-inline static member of `const` integral or enumeration type can have an in-class constant initializer, such as `static const int limit = 100;`. An out-of-class definition without an initializer is still required if the member is odr-used (for example, by taking its address). Merely using its value in a constant expression may not require that definition.
- **`static constexpr` members:** Since C++17, a `static constexpr` data member is implicitly `inline`. In C++11 and C++14, an odr-used `static constexpr` member still requires a namespace-scope definition without an initializer.
- **Initialization timing:** Static storage duration does not mean that every static member's initialization is completed at program startup. Dynamic initialization and initialization order across translation units require separate consideration.
- **Thread safety:** Sharing a static member does not make concurrent writes safe. Use synchronization or an appropriate atomic type when multiple threads modify shared state.
- **Not always a single shared instance:** A `static thread_local` member has one instance per thread. Class template specializations (and instantiations) have their own static members, and distinct class entities (such as classes with internal linkage in different translation units) do not share a member merely because their names match.

Prefer `ClassName::member` for static member access. It makes the shared nature of the member explicit and avoids suggesting that the value belongs to a particular object.
