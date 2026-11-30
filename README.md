*This project has been created as part of the 42 curriculum by hes-sofy, iel-hana.*

# Push_swap

## Description

Push_swap is a C project that sorts a list of unique integers using two stacks, Stack A and Stack B, and a limited set of operations. The goal is to produce an efficient sequence of operations that sorts Stack A in ascending order while leaving Stack B empty.

The project includes four sorting strategies: Simple (Selection Sort adaptation), Medium (Chunk Sort), Complex (Radix Sort), and Adaptive, which selects a strategy according to the initial disorder of the input. An optional benchmark mode reports the disorder, selected strategy, and operation counts.

## Instructions

### Compilation

Build the program with:

```bash
make
```

Other available Makefile commands:

```bash
make clean   # Remove object files
make fclean  # Remove object files and the executable
make re      # Clean and rebuild the project
```

### Execution

Run the program by passing each integer as a separate command-line argument. The first integer is the top of Stack A.

```bash
./push_swap 4 67 3 87 23
```

Adaptive is the default strategy. To select a strategy explicitly, use one of these options:

```bash
./push_swap --simple 5 4 3 2 1
./push_swap --medium 5 4 3 2 1
./push_swap --complex 5 4 3 2 1
./push_swap --adaptive 5 4 3 2 1
```

To enable benchmark reporting, add `--bench` together with an optional strategy selector:

```bash
./push_swap --bench --adaptive 4 67 3 87 23
```

Sorting operations are written to standard output. Benchmark information is written to standard error. To save them separately:

```bash
./push_swap --bench --adaptive 4 67 3 87 23 > operations.txt 2> benchmark.txt
```

If no arguments are provided, the program exits without displaying anything. Invalid input, values outside the `int` range, and duplicate numbers produce `Error` on standard error.

## Stack Operations

The project uses the Push_swap instruction set defined by the subject:

| Operation | Description |
|---|---|
| `sa` | Swap the first two elements of Stack A. |
| `sb` | Swap the first two elements of Stack B. |
| `ss` | Perform `sa` and `sb` simultaneously. |
| `pa` | Push the top element of Stack B onto Stack A. |
| `pb` | Push the top element of Stack A onto Stack B. |
| `ra` | Rotate Stack A upwards: its first element becomes its last. |
| `rb` | Rotate Stack B upwards: its first element becomes its last. |
| `rr` | Perform `ra` and `rb` simultaneously. |
| `rra` | Reverse-rotate Stack A: its last element becomes its first. |
| `rrb` | Reverse-rotate Stack B: its last element becomes its first. |
| `rrr` | Perform `rra` and `rrb` simultaneously. |

The implemented sorting strategies use the push and rotation operations needed by their algorithms.

## Algorithms and Strategies

### Rank Compression

Before sorting, `rank()` replaces each input value with its rank, from `0` to `n - 1`, while preserving the original relative order. This allows the sorting algorithms, especially Radix Sort, to work with a compact range of non-negative values.

### Disorder Metric

The initial disorder is calculated before sorting. It is the number of out-of-order pairs divided by the total number of possible pairs:

`disorder = inversions / (n * (n - 1) / 2)`

A sorted input has a disorder of `0`, while a reverse-sorted input has a disorder of `1`. For inputs with fewer than two elements, disorder is `0`.

### 1. Simple — Selection Sort Adaptation

The algorithm repeatedly finds the smallest value in Stack A, moves it to the top using the shorter direction (`ra` or `rra`), and pushes it to Stack B with `pb`. Once Stack A is empty, it moves the elements back with `pa`, leaving Stack A in ascending order.

**Push_swap operation complexity: O(n²).** Each extraction can require up to a linear number of rotations, and this process is repeated for the elements in Stack A. The push operations add only a linear number of moves.

### 2. Medium — Chunk Sort

The algorithm chooses a chunk width close to `sqrt(n)`. It progressively moves eligible ranks from Stack A to Stack B. Rotations are used to skip values outside the current rank range and to position smaller ranks in Stack B. It then brings the largest remaining rank in Stack B to the top, using the shorter rotation direction, and pushes it back to Stack A. Repeating this process restores ascending order.

**Target Push_swap operation complexity: O(n√n).** The chunk width is proportional to `sqrt(n)`. The chunk-based approach aims to limit the number of full stack traversals to a quantity proportional to the number of chunks, with each traversal involving at most `n` elements.

### 3. Complex — LSD Radix Sort

The algorithm processes the binary representation of each compressed rank, one bit at a time, starting with the least significant bit (LSD). For each pass, it examines the top element of Stack A. If the current bit is `1`, it rotates the element with `ra`; if the bit is `0`, it pushes the element to Stack B with `pb`. After processing the pass, all elements in Stack B are moved back to Stack A with `pa`.

**Push_swap operation complexity: O(n log n).** Each bit pass processes all `n` elements and uses at most a linear number of push and rotation operations. The number of passes is proportional to the number of bits needed to represent the ranks, which is O(log n).

### 4. Adaptive Strategy

Adaptive measures the initial disorder and selects one of the three strategies. The thresholds follow the requirements of the project subject:

| Initial disorder | Selected strategy | Push_swap operation complexity |
|---|---|---|
| `disorder < 0.2` | Simple | O(n²) |
| `0.2 <= disorder < 0.5` | Medium | O(n√n) |
| `disorder >= 0.5` | Complex | O(n log n) |

The thresholds separate low, medium, and high disorder inputs, allowing the program to choose the strategy assigned to each regime by the subject.

**Space complexity:** O(n) for all strategies. The program stores the two stacks in arrays whose capacities are proportional to the number of input elements; the additional algorithm variables use constant space.

**Complexity model note:** The complexity classes above describe the number of Push_swap instructions generated, as required by the subject. The current `disorder()` and `rank()` helper functions also perform O(n²) internal comparisons during preprocessing. These comparisons do not generate Push_swap instructions and are not included in the operation counts reported by the benchmark.

## Benchmark

The optional `--bench` mode reports:

- The initial disorder as a percentage with two decimal places.
- The requested strategy and the complexity class associated with the selected algorithm.
- The total number of generated operations.
- The count of each operation type (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, and `rrr`).

Benchmark information is written to standard error, so the operation sequence remains available on standard output for piping or redirection.

### Performance Targets from the Subject

The following are the evaluation targets specified by the project subject. They are requirements, not a claim of measured results:

| Input size | Pass | Good | Excellent |
|---|---:|---:|---:|
| 100 random numbers | fewer than 2,000 operations | fewer than 1,500 operations | fewer than 700 operations |
| 500 random numbers | fewer than 12,000 operations | fewer than 8,000 operations | fewer than 5,500 operations |

## Project Structure

| File | Responsibility |
|---|---|
| `main.c` | Handles program arguments, selects options, initializes the stacks, and starts sorting. |
| `pars.c` | Parses and validates integer arguments and rejects duplicates. |
| `utils.c` | Contains utility functions, rank compression, sorted-state checking, and disorder calculation. |
| `ops.c` | Implements the operation wrappers that perform stack moves, print instructions, and record benchmark counts. |
| `ops_raw.c` | Contains the low-level array operations used to manipulate the stacks. |
| `algo.c` | Implements the sorting strategies and strategy dispatch. |
| `bench.c` | Calculates the initial disorder, selects the Adaptive strategy, records operations, and prints benchmark results. |
| `ft_printf/` | Contains the custom formatted-output functions used by the project. |
| `Makefile` | Compiles the project and provides the `all`, `clean`, `fclean`, and `re` rules. |

## Contributions

- **Hamza (`hes-sofy`):** Implemented the benchmark system, including disorder-based strategy selection, operation counting, and benchmark reporting.
- **Teammate (`iel-hana`):** Implemented input parsing and validation.
- **Shared work:** The remaining project components were developed and integrated collaboratively. The sorting strategies were discussed and reviewed together; the final algorithm implementations were based on the teammate's implementation.

## Resources

- **Push_swap Subject, Version 1.2:** Project requirements, stack rules, operation definitions, algorithm requirements, and benchmark targets.
- **GeeksforGeeks — Sorting Algorithms:** https://www.geeksforgeeks.org/dsa/sorting-algorithms/
- **GeeksforGeeks — Complete Guide on Complexity Analysis:** https://www.geeksforgeeks.org/dsa/complete-guide-on-complexity-analysis/

### AI Usage

AI tools were used to help understand the project requirements, discuss implementation approaches and algorithms, review code, identify possible issues, suggest test cases, and organize the documentation. The outputs were reviewed and checked before use, and the team made sure to understand the implemented work.
