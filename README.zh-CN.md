<p align="center">
  <img src="assets/images/cover.jpg" alt="Beginning C++ Programming - From Beginner to Beyond" width="100%" />
</p>

<h1 align="center">C++ 编程入门：从零基础到进阶</h1>

<p align="center">
  Udemy 课程 <strong>Beginning C++ Programming - From Beginner to Beyond</strong> 的学习笔记、动手实践代码与结构化整理。
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white" alt="C++" />
  <img src="https://img.shields.io/badge/Course-Udemy-A435F0?style=flat-square" alt="Udemy" />
  <img src="https://img.shields.io/badge/Status-In%20Progress-2ea44f?style=flat-square" alt="In Progress" />
</p>

<p align="center">
  <a href="./README.md">English</a> | <strong>简体中文</strong>
</p>

---

## 📖 关于本仓库

本仓库整理自 Udemy 课程 *Beginning C++ Programming - From Beginner to Beyond* 的学习代码与笔记，涵盖 C++ 基础语法、流程控制、函数、数组与 `vector`、指针与引用、面向对象编程、继承与多态、STL、模板、异常处理、文件 I/O 以及现代 C++ 特性。

仓库按章节组织概念笔记和代码示例，其中部分示例刻意演示错误和未定义行为。

---

## 🎬 课程视频

你也可以在 Bilibili 免费观看课程视频：

* **Part 1：** [https://www.bilibili.com/video/BV1E4W36oEJv/](https://www.bilibili.com/video/BV1E4W36oEJv/)
* **Part 2：** [https://www.bilibili.com/video/BV16KWZ6oEYE/](https://www.bilibili.com/video/BV16KWZ6oEYE/)

---

## 🗂️ 课程大纲与资源

| 章节 | 主题 | 笔记 | 代码 |
| :---: | :--- | :---: | :---: |
| **01** | Introduction（课程简介） | 笔记 | 代码 |
| **02** | Installation and Setup（环境安装与配置） | 笔记 | 代码 |
| **04** | Getting Started（快速上手） | 笔记 | [代码](./04%20-%20Getting%20Started) |
| **05** | Structure of a C++ Program（C++ 程序结构） | [笔记](./cpp-notes/05.%20Structure%20of%20a%20C%2B%2B%20Program) | [代码](./05%20-%20Structure%20of%20a%20C%2B%2B%20Program) |
| **06** | Variables and Constants（变量与常量） | [笔记](./cpp-notes/06.%20Variables%20and%20Constants) | [代码](./06%20-%20Variables%20and%20Constants) |
| **07** | Arrays and Vectors（数组与 `vector`） | [笔记](./cpp-notes/07.%20Arrays%20and%20Vectors) | [代码](./07%20-%20Arrays%20and%20Vectors) |
| **08** | Statements and Operators（语句与运算符） | [笔记](./cpp-notes/08.%20Statements%20and%20Operators) | [代码](./08%20-%20Statements%20and%20Operators) |
| **09** | Controlling Program Flow（控制程序流程） | [笔记](./cpp-notes/09.%20Controlling%20Program%20Flow) | [代码](./09%20-%20Controlling%20Program%20Flow) |
| **10** | Characters and Strings（字符与字符串） | [笔记](./cpp-notes/10.%20Characters%20and%20Strings) | [代码](./10%20-%20Characters%20and%20Strings) |
| **11** | Functions（函数） | [笔记](./cpp-notes/11.%20Functions) | [代码](./11%20-%20Functions) |
| **12** | Pointers and References（指针与引用） | [笔记](./cpp-notes/12.%20Pointers%20and%20References) | [代码](./12%20-%20Pointers%20and%20References) |
| **13** | OOP — Classes and Objects（面向对象：类与对象） | [笔记](./cpp-notes/13.%20OOP%20-%20Classes%20and%20Objects) | [代码](./13%20-%20OOP%20-%20Classes%20and%20Objects/) |
| **14** | Operator Overloading（运算符重载） | [笔记](./cpp-notes/14.%20Operator%20Overloading) | [代码](./14%20-%20Operator%20Overloading) |
| **15** | Inheritance（继承） | [笔记](./cpp-notes/15.%20Inheritance) | [代码](./15%20-%20Inheritance) |
| **16** | Polymorphism（多态） | [笔记](./cpp-notes/16.%20Polymorphism) | [代码](./16%20-%20Polymorphism) |
| **17** | Smart Pointers（智能指针） | [笔记](./cpp-notes/17.%20Smart%20Pointers) | [代码](./17%20-%20Smart%20Pointers) |
| **18** | Exception Handling（异常处理） | [笔记](./cpp-notes/18.%20Exception%20Handling) | [代码](./18%20-%20Exception%20Handling) |
| **19** | I/O and Streams（I/O 与流） | [笔记](./cpp-notes/19.%20IO%20and%20Streams) | [代码](./19%20-%20IO%20and%20Streams) |
| **20** | The Standard Template Library (STL)（标准模板库 STL） | [笔记](./cpp-notes/20.%20The%20Standard%20Template%20Library%20%28STL%29) | [代码](./20%20-%20The%20Standard%20Template%20Library%20%28STL%29/) |
| **21** | Lambda Expressions（Lambda 表达式） | [笔记](./cpp-notes/21.%20Lambda%20Expressions) | [代码](./21%20-%20Lambda%20Expressions) |
| **23** | Enumerations（枚举） | [笔记](./cpp-notes/23.%20Bonus%20Section%20-%20Enumerations) | [代码](./23%20-%20Bonus%20Section%20-%20Enumerations) |

---

## 🛠️ 编译与运行

每个示例目录是一个独立程序。进入示例目录后，使用 C++17 编译器编译目录中的所有 `.cpp` 文件：

```bash
g++ -std=c++17 -Wall -Wextra *.cpp -o main
./main
```

部分示例需要标准输入或当前目录中的数据文件。`CompilerErrors` 和 `LinkerError` 刻意展示构建错误；`ShallowCopy` 刻意演示未定义行为，可能崩溃。

---

## 📌 免责声明

本仓库仅用于个人学习、笔记记录与代码整理，内容基于 *Beginning C++ Programming - From Beginner to Beyond* 课程资料；所有原始课程材料与题目归原作者所有。
