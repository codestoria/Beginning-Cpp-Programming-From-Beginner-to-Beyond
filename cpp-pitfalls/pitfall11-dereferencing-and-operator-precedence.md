# Pitfall: Dereferencing and Operator Precedence

> **Takeaway:** Postfix operators bind more tightly than unary dereference (`*`), while unary dereference binds more tightly than binary arithmetic, comparison, and assignment operators. Use parentheses to distinguish operations on a pointer from operations on the object it points to.

## The problem

Small changes in parentheses can change the meaning of a pointer expression:

```cpp
int values[] = {10, 20, 30};
int* p = values;

int a = *p + 1;    // 11: add to the pointed-to value.
int b = *(p + 1);  // 20: offset the pointer, then dereference.
```

Both expressions are valid, but they perform different operations. Other precedence mistakes may fail to compile or access memory outside an array.

## Why it happens

Operator precedence determines how expressions are grouped. The following table lists selected operators from higher to lower precedence; intermediate levels are omitted.

| Level | Operators |
| --- | --- |
| Postfix | Function call `()`, subscript `[]`, `.`, `->`, postfix `++` and `--` |
| Unary | Dereference `*`, address-of `&`, unary `+` and `-`, prefix `++` and `--` |
| Multiplicative | Binary `*`, `/`, `%` |
| Additive | Binary `+`, `-` |
| Shift | `<<`, `>>` |
| Relational | `<`, `<=`, `>`, `>=` |
| Equality | `==`, `!=` |
| Bitwise | `&`, `^`, `|` (three separate levels) |
| Logical | `&&`, `||` (two separate levels) |
| Conditional | `?:` |
| Assignment | `=`, `+=`, `-=`, and other compound assignments |

The conditional and assignment operators have special grammar rules; this table is a practical guide to the expressions discussed here, not a complete precedence specification.

Unary `*` and binary `*` have different meanings and precedence. Parentheses change grouping, but precedence itself does not specify the runtime order of evaluation or the sequencing of side effects.

## Access members through a pointer

The member access operator `.` binds more tightly than unary `*`:

```cpp
struct Item {
    int value;
    int get() const { return value; }
};

Item item{42};
Item* ptr = &item;

// int a = *ptr.value;  // Error: '.' requires a class/struct, and parses as *(ptr.value).
// int b = *ptr.get();  // Error: '.' requires a class/struct, and parses as *(ptr.get()).

int a = (*ptr).value;
int b = ptr->value;
int c = ptr->get();
```

For a built-in pointer, `ptr->value` is equivalent to `(*ptr).value`. Prefer `->` for ordinary member access through pointers.

## Distinguish a pointer to an array from a pointer to an element

A pointer to an array advances by whole arrays, not individual elements:

```cpp
int matrix[2][4] = {
    {10, 20, 30, 40},
    {50, 60, 70, 80}
};
int (*arr_ptr)[4] = matrix;

int a = (*arr_ptr)[1];  // 20: second element of the first row.
int b = *arr_ptr[1];    // 50: first element of the second row.
```

Because `[]` binds more tightly than unary `*`, `*arr_ptr[i]` means `*(arr_ptr[i])`, which selects row `i` and then its first element. It is not necessarily invalid, but it does not select element `i` of the first row. If the pointer refers to only one array, a nonzero row index cannot be used to access another array through it.

For an ordinary element pointer, use the usual indexing syntax:

```cpp
int* p = matrix[0];
int a = p[1];      // 20
int b = *(p + 1);  // 20
```

## Separate pointer arithmetic from value arithmetic

```cpp
int values[] = {10, 20, 30};
int* p = values;

int a = *p + 2;    // 12: (*p) + 2
int b = *(p + 2);  // 30: values[2]
int c = p[2];      // 30
```

Prefer `p[i]` when accessing an element by index. Pointer arithmetic must remain within the same array object or its one-past-the-end position; the one-past pointer must not be dereferenced.

## Compare addresses and values deliberately

```cpp
int x = 10;
int y = 10;
int* a = &x;
int* b = &y;

bool same_address = (a == b);  // false
bool same_value = (*a == *b);  // true

int* larger_ptr = (*a > *b) ? a : b;
int larger_value = (*a > *b) ? *a : *b;
```

The comparison in both conditional expressions uses the pointed-to values, but their results have different types.
The first selects a pointer; the second selects a value (copied into an `int`). Relational comparisons (`<`, `<=`, `>`, `>=`) are only well-defined for pointers into the same array object (or one past its end), and comparing pointers to unrelated objects does not yield a meaningful or portable ordering.

## Distinguish pointer increments from value increments

Postfix increment binds more tightly than dereference:

```cpp
int values[] = {10, 20, 30};
int* p = values;

int a = *p++;    // a = 10; p now points to values[1].
int b = (*p)++;  // b = 20; values[1] becomes 21; p is unchanged.
int c = *++p;    // p advances to values[2]; c = 30.
int d = ++*p;    // values[2] becomes 31; d = 31.
```

| Expression | Equivalent grouping | Effect |
| --- | --- | --- |
| `*p++` | `*(p++)` | Advance the pointer; access the original element. |
| `(*p)++` | `(*p)++` | Increment the element; produce its old value. |
| `*++p` | `*(++p)` | Advance the pointer; access the new element. |
| `++*p` | `++(*p)` | Increment the element; produce its updated value. |

When the compact form makes the side effect difficult to see, separate the operations:

```cpp
int value = *p;
++p;
```

This expresses the intent more clearly than `int value = *p++;` when reading an ordinary integer and advancing its pointer. A standalone `*p;` discards the expression result and is not a useful substitute for reading and using the value.

## Related traps

- `*p = 42` assigns to the pointed-to object; `p = &x` changes the pointer itself.
- `*p & mask == 0` groups as `(*p) & (mask == 0)`, not as `((*p) & mask) == 0`. Parenthesize the bitwise operation before comparing its result.
- `*p++` does not check array bounds. Advancing to the one-past position is allowed, but dereferencing it is not.
- Correct parentheses do not make null, dangling, or otherwise invalid pointers safe to dereference.
- These examples use built-in pointers and integer operators. Class types can overload operators and provide different behavior, although overloading cannot change operator precedence.

Keep pointer movement, value modification, and value selection visibly distinct.
When a compound pointer expression looks dense, split it into separate statements and prefer conventional forms such as `ptr->member` and `p[i]` whenever they express the intent directly.
