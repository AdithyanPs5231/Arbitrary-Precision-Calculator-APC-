# Arbitrary Precision Calculator in C

A command-line calculator written in C that works on integers of **any length**, far beyond the range of `int` or `long long`. Each digit of a number is stored in a node of a **doubly linked list**, and addition, subtraction, multiplication, and division are done digit by digit, the way you would on paper.

## Features

- Addition, subtraction, multiplication, and integer division
- Numbers of unlimited length (limited only by memory)
- Positive and negative operands (`-12`, `+7`)
- Division by zero detection
- Built on a custom doubly linked list implementation, with no external libraries

## How It Works

Each number is converted into a doubly linked list with one digit per node:

```
"4821"  ->  [4] <-> [8] <-> [2] <-> [1]
```

Working from the tail (the least significant digit) toward the head:

| Operation | Method |
|-----------|--------|
| Addition | Add digit pairs from the tail with a carry |
| Subtraction | Compare the two numbers, subtract the smaller from the larger with borrowing, then apply the sign |
| Multiplication | Multiply the first number by each digit of the second, shift by place value, and add the partial results |
| Division | Repeated subtraction of multiples of the divisor, building the quotient digit by digit |

The signs of the operands are handled first (`add_to_list`), which picks the real operation to run and whether the result must be negated.

## Project Structure

```
.
├── main.c         # Entry point: validates input and calls the operation
├── function.c     # Linked list helpers, comparison, validation, sign handling
├── operations.c   # addition, substraction, multiplication, division
├── apcheader.h    # Struct and function declarations
├── Makefile
└── README.md
```

## Requirements

- GCC (or any C compiler)
- Linux, macOS, or WSL

## Build

```bash
git clone https://github.com/<your-username>/<repo-name>.git
cd <repo-name>
make
```

Or compile manually:

```bash
gcc -o apc main.c function.c operations.c
```

## Usage

```bash
./apc <number1> <operator> <number2>
```

| Operator | Meaning |
|----------|---------|
| `+` | Addition |
| `-` | Subtraction |
| `x` | Multiplication (use a lowercase `x`, because `*` is expanded by the shell) |
| `/` | Division (integer quotient) |

### Examples

```bash
$ ./apc 123456789123456789 + 987654321987654321
1111111111111111110

$ ./apc 5 - 20
-15

$ ./apc 12345 x 6789
83810205

$ ./apc 99999999999999999999 x 99999999999999999999
9999999999999999999800000000000000000001

$ ./apc 100 / 7
14

$ ./apc 5 / 0
division by zero gives infinity..
```

## Known Limitations and Planned Improvements

This is a learning project, and some cases are not handled correctly yet:

- [ ] **Carry is not propagated** through the leftover digits in addition, so `999 + 1` prints `9100` instead of `1000`
- [ ] **Sign handling bug** when the first number is negative in addition: `-5 + 3` prints `2` instead of `-2`
- [ ] Division returns only the integer quotient (no remainder or decimals)
- [ ] Division by zero is detected by checking only the first digit of the divisor, so inputs with leading zeros such as `05` are misread
- [ ] Input validation is basic, and malformed input starting with `+` or `-` can slip through
- [ ] Memory leaks: `delete_first` does not free the removed node, and lists are not freed at exit
- [ ] Division uses repeated multiplication and subtraction, so it is slow for very large numbers
- [ ] `main` does not initialise `flag` and `option` and has no `return` statement

## Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/my-feature`)
3. Commit your changes (`git commit -m "Add my feature"`)
4. Push to the branch (`git push origin feature/my-feature`)
5. Open a Pull Request

## License

Distributed under the MIT License. See `LICENSE` for details.
