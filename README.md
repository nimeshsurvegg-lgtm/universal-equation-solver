# 🧮 Universal Equation Solver

A command-line mathematical equation solver built in **C** that solves linear systems, quadratic equations, cubic equations, and higher-degree polynomials (up to degree 10). It supports both interactive menu-driven execution and automated batch processing through text files.

---

## ✨ Features

- **Linear Equations (1 Variable):** Solves equations of the form `ax + b = 0`.
- **Linear Systems (2 Variables):** Solves `2 × 2` systems and detects cases with no unique solution.
- **Linear Systems (3 Variables):** Solves `3 × 3` systems using determinants (Cramer's Rule).
- **Quadratic Equations:** Solves `ax² + bx + c = 0`, including real and complex roots.
- **Cubic Equations:** Analytically solves cubic equations for real and complex roots.
- **Higher-Degree Polynomials (Degree 4–10):** Numerically approximates real and complex roots using complex arithmetic.
- **Batch File Processing:** Reads and solves multiple equations automatically from an `input.txt` file.
- **Interactive Interface:** Provides a menu-driven command-line interface for easy operation.

---

## 📁 Project Structure

```text
universal-equation-solver/
│
├── src/
│   └── equationsolver.c       # Core C source code
│
├── examples/
│   └── input.txt              # Sample batch input file
│
├── .gitignore                 # Ignored files and build artifacts
├── LICENSE                    # MIT License
├── Makefile                   # Build automation
└── README.md                  # Project documentation
```

---

## 🚀 Getting Started

### Prerequisites

Before running the project, ensure you have:

- A C compiler supporting **C11 or C17** (GCC, Clang, or MinGW-w64).
- Standard C Math Library (`-lm` on Linux/macOS).

### Compilation

**Linux / macOS (GCC)**

```bash
gcc -O2 -Wall src/equationsolver.c -o equationsolver -lm
```

**Windows (GCC / MinGW)**

```bash
gcc -O2 -Wall src/equationsolver.c -o equationsolver.exe
```

**Using Make**

```bash
make
```

### Running the Program

**Linux / macOS**

```bash
./equationsolver
```

**Windows**

```bash
equationsolver.exe
```

---

## 💻 Usage

### Interactive Menu

Upon launching the program, the following menu is displayed:

```text
===== UNIVERSAL EQUATION SOLVER =====

1. Linear (1 Variable)
2. Linear (2 Variables)
3. Linear (3 Variables)
4. Quadratic
5. Cubic
6. Polynomial (Degree 4-10)
7. Read from File
8. Exit

Enter choice:
```

Select the desired operation and enter the required coefficients when prompted.

---

## 📄 Batch File Processing

The solver supports batch processing, allowing multiple equations to be solved automatically from a single `input.txt` file.

### Input Format

Each line must begin with an equation type prefix, followed by the corresponding coefficients.

| Prefix | Equation Type | Input Format |
|:---:|---|---|
| `L1` | Linear (1 Variable) | `L1 a b` |
| `L2` | Linear (2 Variables) | `L2 a1 b1 c1 a2 b2 c2` |
| `L3` | Linear (3 Variables) | `L3 a1 b1 c1 d1 a2 b2 c2 d2 a3 b3 c3 d3` |
| `QD` | Quadratic | `QD a b c` |
| `CU` | Cubic | `CU a b c d` |

### Sample Input (`input.txt`)

```text
L1 2 -6
L2 1 1 5 2 -1 1
L3 1 1 1 6 0 2 5 -4 2 5 -1 27
QD 1 -3 2
CU 1 -6 11 -6
```

### Example Equations

| Prefix | Example | Equation |
|:---:|---|---|
| `L1` | `L1 2 -6` | 2x - 6 = 0 |
| `QD` | `QD 1 -3 2` | x² - 3x + 2 = 0 |
| `CU` | `CU 1 -6 11 -6` | x³ - 6x² + 11x - 6 = 0 |

**How to Run Batch Processing:**

1. Create an `input.txt` file containing the equations.
2. Place it in the program's working directory.
3. Compile and execute the program.
4. Select **Option 7 – Read from File**.
5. The program processes the equations automatically.

---

## 🛠️ Technologies Used

- **Programming Language:** C
- **Standard:** C11 / C17
- **Libraries:** Standard C Library, Math Library
- **Compiler:** GCC / Clang / MinGW-w64
- **Build Tool:** Make

---

## 📜 License

This project is distributed under the **MIT License**.

See the [LICENSE](LICENSE) file for more information.

---

<p align="center">
  <b>Universal Equation Solver</b><br>
  Built with C ❤️
</p>
