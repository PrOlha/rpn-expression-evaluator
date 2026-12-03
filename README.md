# RPN Expression Evaluator

A C++17 mathematical expression parser and stack-based evaluator that converts standard infix expressions into **Reverse Polish Notation (RPN)** using the **Shunting Yard algorithm** and computes the final result.

## Features

* **Infix-to-Postfix Conversion:** Translates standard algebraic expressions into RPN tokens while respecting operator precedence and parentheses grouping.
* **Variables & Floating-Point Support:** Automatically detects single-letter variables (`a–z`, case-insensitive), prompts for their runtime values, and supports decimal numbers.
* **Extended Operator Set:**
  * Binary arithmetic operators (`+`, `-`, `*`)
  * Unary minus handling (e.g., `-5 + x`)
  * Postfix increment (`++`) and decrement (`--`) operators on variables
* **Syntax & Error Validation:** Checks for unbalanced parentheses, invalid characters, misplaced binary operators, and invalid operator sequences (such as `**`).

## Tech Stack

* **Language:** C++17
* **Data Structures:** `std::stack`, `std::vector`, `std::string`
* **Build System:** CMake
