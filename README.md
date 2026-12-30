# push_swap

`push_swap` is a C implementation of the 42 sorting project. It receives a sequence of integers and prints a sequence of stack operations that sorts them in ascending order using two stacks, `A` and `B`.

The program validates its input, handles already-sorted sequences without generating operations, and uses dedicated sorting strategies for small and large inputs.

## Requirements

- A Unix-like system and GCC.
- GNU Make.
- Optional for the test targets: Valgrind.

The project has no external library dependencies.

## Build

Build from the repository root:

```sh
make
```

This creates the `push_swap` executable. Useful Makefile targets are:

```sh
make        # Build push_swap
make clean  # Remove object files
make fclean # Remove object files and executable
make re     # Clean and rebuild
```

## Usage

Pass the integers as separate arguments:

```sh
./push_swap 4 67 3 87 23
```

Or pass a space-separated sequence as one quoted argument:

```sh
./push_swap "4 67 3 87 23"
```

The program prints the operations to standard output, one per line. Feed that output to the included checker on Linux to verify the result:

```sh
./push_swap 4 67 3 87 23 | ./checker_linux 4 67 3 87 23
```

The checker is a prebuilt Linux x86-64 executable. The optional `make test size=100` target also uses Linux tools and Valgrind to generate and check a random sequence.

## Input Rules

- Values must be valid integers within the range of a C `int`.
- Duplicate values are not allowed.
- Invalid or duplicate values cause the program to print `Error` and exit.
- If the values are already sorted, no operations are needed.

## Sorting Approach

The project stores each stack as a linked list and implements the standard swap, push, rotate, and reverse-rotate operations.

| Operations | Effect |
|---|---|
| `sa`, `sb` | Swap the top two values of stack `A` or `B`. |
| `pa`, `pb` | Push the top value from `B` to `A`, or from `A` to `B`. |
| `ra`, `rb` | Rotate a stack upward: move its top value to the bottom. |
| `rra`, `rrb` | Reverse-rotate a stack: move its bottom value to the top. |

- Inputs of up to three values use a small, direct sorting routine.
- Inputs of four or five values move the minimum values to stack `B`, sort the remaining values, and push the minimum values back.
- Larger inputs are normalized to their relative ranks and sorted with a bitwise radix strategy using both stacks.

The output is a valid operation sequence for the input; it is not guaranteed to be the globally shortest possible sequence.

## Project Structure

```text
push_swap.c      Argument handling and program entry point
parsing.c        Input validation and stack construction helpers
sort_sm_md.c     Sorting routines for small inputs
radix_sort.c     Rank normalization and radix sort for larger inputs
swap.c           Swap operations
push.c           Push operations between stacks
rotate.c         Forward rotations
reverse_rotate.c Reverse rotations
operations.c     Sorting checks and quicksort helper
utils.c          Parsing, printing, and memory-management utilities
```