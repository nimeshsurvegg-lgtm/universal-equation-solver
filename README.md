

# Universal Equation Solver



A command-line mathematical solver written in C capable of solving linear systems, quadratic and cubic equations, and higher-degree polynomials (up to degree 10), with support for both interactive input and batch file processing.



---



## Features



- **Linear Equations (1 Variable):** Solves equations of the form $ax + b = 0$.

- **Linear Systems (2 Variables):** Solves $2 \times 2$ systems ($a_1x + b_1y = c_1$, $a_2x + b_2y = c_2$) and detects cases with no unique solution.

- **Linear Systems (3 Variables):** Solves $3 \times 3$ systems ($ax + by + cz = d$) using determinants (Cramer's Rule).

- **Quadratic Equations:** Solves $ax^2 + bx + c = 0$, returning both real roots and complex conjugate roots ($a \pm bi$).

- **Cubic Equations:** Solves $ax^3 + bx^2 + cx + d = 0$ analytically for all real and complex roots.

- **Higher-Degree Polynomials (Degree 4–10):** Numerically approximates all real and complex roots using complex arithmetic routines.

- **Batch File Mode:** Reads and solves multiple equations automatically from an `input.txt` file.



---



## Project Structure



```text

universal-equation-solver/

├── src/

│   └── equationsolver.c    # Core C source code

├── examples/

│   └── input.txt           # Sample batch input file

├── .gitignore              # Ignored build artifacts and executables

├── LICENSE                 # MIT License

├── Makefile                # Build automation script

└── README.md               # Project documentation

```



---



## Getting Started



### Prerequisites

- A C compiler supporting C11 or C17 (e.g., `gcc`, `clang`, or MinGW-w64 on Windows)

- Standard C Math library (`-lm` on Linux/macOS)



### Compilation



**Using GCC (Linux / macOS):**

```bash

gcc -O2 -Wall src/equationsolver.c -o equationsolver -lm

```



**Using GCC / MinGW (Windows):**

```bash

gcc -O2 -Wall src/equationsolver.c -o equationsolver.exe

```



**Using Make:**

```bash

make

```



### Running the Program

```bash

./equationsolver

```



---



## Usage Guide



### Interactive Menu

When launched, the program displays the following menu:



```text

===== UNIVERSAL EQUATION SOLVER =====

1. Linear (1 variable)

2. Linear (2 variable)

3. Linear (3 variable)

4. Quadratic

5. Cubic

6. Polynomial (degree 4-10)

7. Read from file

8. Exit

Enter choice:

```



### Batch Input Format (`input.txt`)

To use **Option 7 (Read from file)**, place an `input.txt` file in the working directory using the following command prefixes:



| Prefix | Equation Type | Input Format | Example |

| :--- | :--- | :--- | :--- |

| `L1` | Linear (1 var) | `L1 a b` | `L1 2 -6` ($2x - 6 = 0$) |

| `L2` | Linear (2 vars) | `L2 a1 b1 c1 a2 b2 c2` | `L2 1 1 5 2 -1 1` |

| `L3` | Linear (3 vars) | `L3 a1 b1 c1 d1 ... d3` | `L3 1 1 1 6 0 2 5 -4 2 5 -1 27` |

| `QD` | Quadratic | `QD a b c` | `QD 1 -3 2` ($x^2 - 3x + 2 = 0$) |

| `CU` | Cubic | `CU a b c d` | `CU 1 -6 11 -6` ($x^3 - 6x^2 + 11x - 6 = 0$) |



---



## License



Distributed under the MIT License. See `LICENSE` for more information.
