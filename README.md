<p align="center">
  <img src="assets/images/cover.jpg" alt="C++ programming course cover" width="560" />
</p>

<h1 align="center">Beginning C++ Programming</h1>
<p align="center"><strong>From first program to object-oriented C++ and the STL.</strong></p>
<p align="center">Course examples, exercises, and study notes, organized for learning and revisiting C++ one topic at a time.</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus&logoColor=white" alt="C++17" />
  <img src="https://img.shields.io/badge/Focus-Learn%20by%20doing-2d6a73?style=flat-square" alt="Learn by doing" />
  <img src="https://img.shields.io/badge/Notes-Topic%20by%20topic-b7793f?style=flat-square" alt="Topic-by-topic notes" />
</p>

<p align="center"><strong>English</strong> &nbsp;·&nbsp; <a href="README.zh-CN.md">简体中文</a></p>
<p align="center"><a href="#start-here">Start here</a> &nbsp;·&nbsp; <a href="#course-map">Course map</a> &nbsp;·&nbsp; <a href="#build-and-run">Build &amp; run</a> &nbsp;·&nbsp; <a href="#course-resources">Resources</a></p>

---

## Start here

This repository collects coursework from *Beginning C++ Programming - From Beginner to Beyond*. Read a topic in [`cpp-notes/`](./cpp-notes), then open the matching numbered section to explore small programs and challenge solutions.

| Path | Topics | A place to begin |
| --- | --- | --- |
| **01 · Foundations** | Program structure, variables, arrays, control flow and functions | [Arrays and vectors](./07%20-%20Arrays%20and%20Vectors) |
| **02 · Objects & ownership** | Pointers, references, classes, inheritance and polymorphism | [Classes and objects](./13%20-%20OOP%20-%20Classes%20and%20Objects) |
| **03 · Modern C++ tools** | Smart pointers, exceptions, streams, STL and lambdas | [STL algorithms](./20%20-%20The%20Standard%20Template%20Library%20%28STL%29/Algorithms) |

Each example directory is a separate program. The notes are in English and follow the course topics; section numbers reflect the available course materials.

## Course map

Choose a section to browse its notes and examples. A dash means no corresponding notes are included here.

| Section | Topic | Notes | Examples / resources |
| :---: | --- | :---: | :---: |
| **01** | Introduction | — | [Resources](./01%20-%20Introduction) |
| **02** | Installation and Setup | — | [Resources](./02%20-%20Installation%20and%20Setup) |
| **04** | Getting Started | — | [Code](./04%20-%20Getting%20Started) |
| **05** | Structure of a C++ Program | [Note](./cpp-notes/05.%20Structure%20of%20a%20C%2B%2B%20Program) | [Code](./05%20-%20Structure%20of%20a%20C%2B%2B%20Program) |
| **06** | Variables and Constants | [Note](./cpp-notes/06.%20Variables%20and%20Constants) | [Code](./06%20-%20Variables%20and%20Constants) |
| **07** | Arrays and Vectors | [Note](./cpp-notes/07.%20Arrays%20and%20Vectors) | [Code](./07%20-%20Arrays%20and%20Vectors) |
| **08** | Statements and Operators | [Note](./cpp-notes/08.%20Statements%20and%20Operators) | [Code](./08%20-%20Statements%20and%20Operators) |
| **09** | Controlling Program Flow | [Note](./cpp-notes/09.%20Controlling%20Program%20Flow) | [Code](./09%20-%20Controlling%20Program%20Flow) |
| **10** | Characters and Strings | [Note](./cpp-notes/10.%20Characters%20and%20Strings) | [Code](./10%20-%20Characters%20and%20Strings) |
| **11** | Functions | [Note](./cpp-notes/11.%20Functions) | [Code](./11%20-%20Functions) |
| **12** | Pointers and References | [Note](./cpp-notes/12.%20Pointers%20and%20References) | [Code](./12%20-%20Pointers%20and%20References) |
| **13** | OOP — Classes and Objects | [Note](./cpp-notes/13.%20OOP%20-%20Classes%20and%20Objects) | [Code](./13%20-%20OOP%20-%20Classes%20and%20Objects/) |
| **14** | Operator Overloading | [Note](./cpp-notes/14.%20Operator%20Overloading) | [Code](./14%20-%20Operator%20Overloading) |
| **15** | Inheritance | [Note](./cpp-notes/15.%20Inheritance) | [Code](./15%20-%20Inheritance) |
| **16** | Polymorphism | [Note](./cpp-notes/16.%20Polymorphism) | [Code](./16%20-%20Polymorphism) |
| **17** | Smart Pointers | [Note](./cpp-notes/17.%20Smart%20Pointers) | [Code](./17%20-%20Smart%20Pointers) |
| **18** | Exception Handling | [Note](./cpp-notes/18.%20Exception%20Handling) | [Code](./18%20-%20Exception%20Handling) |
| **19** | I/O and Streams | [Note](./cpp-notes/19.%20IO%20and%20Streams) | [Code](./19%20-%20IO%20and%20Streams) |
| **20** | The Standard Template Library (STL) | [Note](./cpp-notes/20.%20The%20Standard%20Template%20Library%20%28STL%29) | [Code](./20%20-%20The%20Standard%20Template%20Library%20%28STL%29/) |
| **21** | Lambda Expressions | [Note](./cpp-notes/21.%20Lambda%20Expressions) | [Code](./21%20-%20Lambda%20Expressions) |
| **23** | Enumerations | [Note](./cpp-notes/23.%20Enumerations) | [Code](./23%20-%20Enumerations) |

## Build and run

Use a compiler with C++17 support. For example, from the repository root:

```bash
cd "20 - The Standard Template Library (STL)/Algorithms"
g++ -std=c++17 -Wall -Wextra *.cpp -o main
./main
```

Compile from the **individual example directory**: some programs have multiple `.cpp` files, and file I/O examples expect their data files in the current directory. Interactive examples prompt for input.

> **Learning examples:** `CompilerErrors` and `LinkerError` intentionally fail to build. `ShallowCopy` intentionally demonstrates undefined behavior and may crash. Read the comments before running an unfamiliar example.

## Course resources

- **Course:** *Beginning C++ Programming - From Beginner to Beyond* on Udemy.
- **Video links:** [Part 1](https://www.bilibili.com/video/BV1E4W36oEJv/) · [Part 2](https://www.bilibili.com/video/BV16KWZ6oEYE/)
- **Setup materials:** [CodeLite and MinGW resources](./02%20-%20Installation%20and%20Setup)

---

<sub>Personal coursework and study notes based on the course. Course materials and original problem prompts belong to their respective creators.</sub>
