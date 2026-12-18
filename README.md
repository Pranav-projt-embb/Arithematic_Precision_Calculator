# Arbitrary Precision Calculator (APC)

A command-line calculator written in C that works on numbers of any length, far beyond what `int` or `long long` can hold. Each number is stored digit by digit in a doubly linked list (DLL), and the arithmetic is done on those lists.

## Features

- Addition, subtraction, multiplication and division
- Operands of any length
- Negative numbers, handled with a sign variable
- Input validation: every character of an operand must be a digit (an optional leading `-` for negative numbers)
- Digits stored in DLL nodes using insert-at-last

## Project Structure

```
APC_DS/
├── Makefile
├── README.md
├── *.h        (function declarations, structures)
└── *.c        (main, list operations, arithmetic operations)
```

## Build

From inside the project folder:

```
make
```

This compiles every `.c` file and creates the executable `apc`.

To remove the build output:

```
make clean
```

To force a fresh rebuild:

```
make clean && make
```

## Run

```
./apc <number1> <operator> <number2>
```

Operators:

| Operation      | Operator |
|----------------|----------|
| Addition       | `+`      |
| Subtraction    | `-`      |
| Multiplication | `x`      |
| Division       | `/`      |

### Examples

```
./apc 123456789123456789 + 987654321987654321
./apc 500 - 1234
./apc -25 x 40
./apc 100000000000000000000 / 25
```

Multiplication uses the letter `x`, not `*`, so the shell does not expand it into file names.

## How It Works

1. The command-line arguments are read as `number1`, `operator`, `number2`.
2. Each operand is validated. Every character must be a digit, and a leading `-` sets the sign.
3. Each digit is stored in a node of a doubly linked list using insert-at-last, so the most significant digit is at the head and the least significant digit at the tail.
4. The selected operation runs on the two lists, working from the tail (least significant digit) towards the head, with carry or borrow as needed.
5. The sign of the result is decided from the signs of the operands and the operation.
6. The result list is printed digit by digit.

## Why a Doubly Linked List

Moving from the last digit to the first, as addition and multiplication need, is easy with a `prev` pointer. Walking forward from the head is just as easy, which suits printing and comparing the numbers.

## Author

Pranav More[www.linkedin.com/in/more-pranav-b98290381]
