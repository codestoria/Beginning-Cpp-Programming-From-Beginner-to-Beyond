# Pitfall: Friend Declarations and Name Lookup

> **Takeaway:** A friend declaration grants access to private and protected members, but it does not necessarily make a name visible to ordinary lookup. Non-member friends can be introduced inside a class, while a specific member function must already be declared before it can be named as a friend.

## The problem

It is tempting to assume that every friend must be declared before the class granting friendship, or that declaring a friend inside a class makes its name available everywhere:

```cpp
class Box {
    int secret = 42;

    friend int peek(const Box& b) {
        return b.secret;
    }
};

int main() {
    Box b;
    int value = peek(b);       // OK: argument-dependent lookup
    // int other = ::peek(b);  // Error: ordinary qualified lookup
}
```

The unqualified call succeeds, even though there is no namespace-scope declaration of `peek` outside the class. The qualified call fails. Friendship, name visibility, and function definition are separate concerns.

## Why it happens

A non-member function first declared as a friend in a non-local class belongs to the innermost enclosing namespace. It is not a member of the class granting friendship. However, its name is not visible to ordinary unqualified or qualified lookup until a matching declaration is provided at namespace scope.

Argument-dependent lookup (ADL) can find such a friend when the class granting friendship is among the associated classes of the call's arguments. In the example above, `Box` is an associated class because `b` has type `Box`.

A function introduced this way and hidden from ordinary lookup is commonly called a *hidden friend*. Merely having an argument from the same namespace does not guarantee that ADL will find a hidden friend.

## Declare non-member friends at namespace scope when needed

A non-member friend does not require a prior declaration. However, if ordinary lookup is needed, provide a matching namespace-scope declaration:

```cpp
class Box;
int peek(const Box& b);

class Box {
    int secret = 42;
    friend int peek(const Box& b);
};

int peek(const Box& b) {
    return b.secret;
}

int main() {
    Box b;
    int first = peek(b);     // OK
    int second = ::peek(b);  // OK
    auto function = &peek;   // OK
}
```

The forward declaration of `Box` is sufficient for declaring a function that takes a reference to it. The function definition appears after `Box` is complete so that it can access `secret`.

The namespace-scope declaration can also appear after the class, provided it is visible at the point where ordinary lookup is required. A friend declaration alone does not supply a function body; a definition must still be provided when required.

## Use hidden friends for argument-dependent calls

Hidden friends are useful for operators closely associated with a class:

```cpp
class Point {
    int x;
    int y;

public:
    Point(int x, int y) : x(x), y(y) {}

    friend bool operator==(const Point& lhs, const Point& rhs) {
        return lhs.x == rhs.x && lhs.y == rhs.y;
    }
};

int main() {
    Point a{1, 2};
    Point b{1, 2};
    bool equal = (a == b);  // OK: ADL finds operator==
}
```

A friend function defined inside a class is implicitly `inline` in ordinary header-based code. Since C++20, the implicit-inline rule does not apply when the function is attached to a named module.

A hidden friend with no arguments illustrates the limit of ADL:

```cpp
class Box {
    friend int answer() { return 42; }
};

// int x = answer();  // Error: no ordinary declaration and no ADL arguments
int answer();         // Makes the existing function visible
int x = answer();     // OK
```

Defining operators or helpers as hidden friends keeps them out of ordinary namespace lookup, reducing name pollution and accidental overload matches in unrelated expressions. Use hidden friends deliberately when the function is intended to be found through its arguments; otherwise, make the namespace-level interface explicit.

## Declare a member function before granting friendship

Granting friendship to a specific member function requires more than a forward declaration of its class:

```cpp
class GameEngine;

class Player {
    // Error: GameEngine is incomplete; displayPlayer is not known.
    friend void GameEngine::displayPlayer(const Player& p);
};
```

The compiler must be able to resolve the qualified member name and match its signature. A forward declaration introduces the class name but does not declare any of its members.

Arrange the declarations in the following order:

```cpp
#include <iostream>
#include <string>

class Player;

class GameEngine {
public:
    void displayPlayer(const Player& p);
};

class Player {
    std::string name = "Alex";
    int health = 100;
    int xp = 0;

    friend void GameEngine::displayPlayer(const Player& p);
};

void GameEngine::displayPlayer(const Player& p) {
    std::cout << p.name << ": " << p.health
              << " HP, " << p.xp << " XP\n";
}

int main() {
    Player player;
    GameEngine engine;
    engine.displayPlayer(player);
}
```

Unless stated otherwise, the examples below live in the global namespace; the same lookup and friendship rules apply inside a custom `namespace`.

The order matters for four reasons:

1. `class Player;` introduces the type name so that `GameEngine` can declare a function taking `const Player&`.
2. The definition of `GameEngine` makes its member function declaration available (a member function cannot be named as a friend via a qualified name while still only declared inside an incomplete `Player` class).
3. The definition of `Player` grants friendship to that specific function.
4. The definition of `displayPlayer` can now access the members of the complete `Player` type.

Defining the body of `displayPlayer` before `Player` is complete—or before the `friend` declaration is in place—would fail if the body accesses `Player` members. A reference to an incomplete type is allowed, but accessing its members requires the class definition.

## Grant friendship to an entire class when appropriate

Unlike a specific member function, an entire class can be named as a friend without a prior class definition:

```cpp
class Player {
    int health = 100;
    friend class GameEngine;
};

class GameEngine {
public:
    int getHealth(const Player& p) const {
        return p.health;
    }
};
```

If `GameEngine` has not already been declared, `friend class GameEngine;` can introduce it in the enclosing namespace. As with a first friend function declaration, this does not by itself make the name visible to ordinary lookup. Add a namespace-scope forward declaration if other code needs to name it before its definition.

Granting friendship to a whole class gives its members access, so prefer a specific function when only that function needs privileged access.

## Keep header dependencies manageable

The member-function friendship example can be split into three files:

```cpp
// game_engine.h
#pragma once

class Player;

class GameEngine {
public:
    void displayPlayer(const Player& p);
};
```

```cpp
// player.h
#pragma once
#include "game_engine.h"

class Player {
    int health = 100;
    friend void GameEngine::displayPlayer(const Player& p);
};
```

```cpp
// game_engine.cpp
#include "game_engine.h"
#include "player.h"
#include <iostream>

void GameEngine::displayPlayer(const Player& p) {
    std::cout << p.health << '\n';
}
```

`game_engine.h` only needs a forward declaration of `Player`, while `player.h` needs the definition of `GameEngine` to name its member function. Keeping the implementation in the source file avoids a circular header dependency.

## Related traps

- Friendship is not reciprocal, transitive, or inherited as a general rule (granting friendship to a class or function does not automatically grant it to its derived classes or base classes). Granting access to one function does not grant access to other overloads of that function.
- A non-member friend does not become a member function and has no implicit `this` pointer. Use an object or reference to access non-static members.
- The placement of a friend declaration under `public:`, `protected:`, or `private:` does not change the access it grants.
- `friend class Helper;` can introduce a class name, but `friend Helper;` requires `Helper` to already name an appropriate type (C++11 and later).
- Class templates, function templates, and template specializations have additional friendship rules. For example, `template<class T> friend class Helper;` grants friendship to all specializations of the named class template; it is not a declaration of one ordinary friend class.
- ADL is part of name lookup, not a mechanism for granting private access. A function must independently have the necessary access rights.
