#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// ============================================================================
// COMPLEX NUMBER ARITHMETIC
// ============================================================================

typedef struct {
    double r;
    double i;
} Complex;

Complex make_complex(double r, double i) {
    Complex x = {r, i};
    return x;
}

Complex c_add(Complex a, Complex b) {
    return make_complex(a.r + b.r, a.i + b.i);
}

Complex c_sub(Complex a, Complex b) {
    return make_complex(a.r - b.r, a.i - b.i);
}

Complex c_mul(Complex a, Complex b) {
    return make_complex(
        a.r * b.r - a.i * b.i,
        a.r * b.i + a.i * b.r
    );
}

Complex c_div(Complex a, Complex b) {
    double denom = b.r * b.r + b.i * b.i;
    return make_complex(
        (a.r * b.r + a.i * b.i) / denom,
        (a.i * b.r - a.r * b.i) / denom
    );
}

// ============================================================================
// LINEAR EQUATION SOLVERS
// ============================================================================

void solve_linear_1(double a, double b) {
    if (a == 0) {
        printf("Invalid equation: 'a' cannot be 0.\n");
        return;
    }
    printf("Solution: x = %.6lf\n", -b / a);
}

void solve_linear_2(double m[2][3]) {
    double D = m[0][0] * m[1][1] - m[0][1] * m[1][0];
    if (D == 0) {
        printf("No unique solution (determinant is 0).\n");
        return;
    }

    double Dx = m[0][2] * m[1][1] - m[0][1] * m[1][2];
    double Dy = m[0][0] * m[1][2] - m[0][2] * m[1][0];

    printf("Solution: x = %.6lf,  y = %.6lf\n", Dx / D, Dy / D);
}

double determinant_3x3(double a[3][3]) {
    return a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1])
         - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0])
         + a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]);
}

void solve_linear_3(double m[3][4]) {
    double A[3][3], A1[3][3], A2[3][3], A3[3][3];

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            A[i][j]  = m[i][j];
            A1[i][j] = (j == 0) ? m[i][3] : m[i][j];
            A2[i][j] = (j == 1) ? m[i][3] : m[i][j];
            A3[i][j] = (j == 2) ? m[i][3] : m[i][j];
        }
    }

    double D = determinant_3x3(A);
    if (D == 0) {
        printf("No unique solution (determinant is 0).\n");
        return;
    }

    printf("Solution: x = %.6lf,  y = %.6lf,  z = %.6lf\n",
           determinant_3x3(A1) / D,
           determinant_3x3(A2) / D,
           determinant_3x3(A3) / D);
}

// ============================================================================
// POLYNOMIAL SOLVERS (QUADRATIC, CUBIC, & DURAND-KERNER METHOD)
// ============================================================================

void solve_quadratic(double a, double b, double c) {
    if (a == 0) {
        solve_linear_1(b, c);
        return;
    }

    double D = b * b - 4 * a * c;
    if (D >= 0) {
        printf("Real roots:\n  x1 = %.6lf\n  x2 = %.6lf\n",
               (-b + sqrt(D)) / (2 * a),
               (-b - sqrt(D)) / (2 * a));
    } else {
        printf("Complex roots:\n  x1 = %.6lf + %.6lfi\n  x2 = %.6lf - %.6lfi\n",
               -b / (2 * a), sqrt(-D) / (2 * a),
               -b / (2 * a), sqrt(-D) / (2 * a));
    }
}

void solve_cubic(double a, double b, double c, double d) {
    if (a == 0) {
        solve_quadratic(b, c, d);
        return;
    }

    // Normalize coefficients
    b /= a;
    c /= a;
    d /= a;

    double Q = (3 * c - b * b) / 9.0;
    double R = (9 * b * c - 27 * d - 2 * b * b * b) / 54.0;
    double D = Q * Q * Q + R * R;

    if (D >= 0) {
        double S = cbrt(R + sqrt(D));
        double T = cbrt(R - sqrt(D));
        double real_part = -b / 3.0 - (S + T) / 2.0;
        double imag_part = (sqrt(3.0) / 2.0) * (S - T);

        printf("Roots:\n");
        printf("  x1 = %.6lf\n", -b / 3.0 + S + T);
        if (fabs(imag_part) < 1e-9) {
            printf("  x2 = %.6lf\n  x3 = %.6lf\n", real_part, real_part);
        } else {
            printf("  x2 = %.6lf + %.6lfi\n", real_part, imag_part);
            printf("  x3 = %.6lf - %.6lfi\n", real_part, imag_part);
        }
    } else {
        double theta = acos(R / sqrt(-Q * Q * Q));
        double r = 2.0 * sqrt(-Q);

        printf("Real roots:\n");
        printf("  x1 = %.6lf\n", r * cos(theta / 3.0) - b / 3.0);
        printf("  x2 = %.6lf\n", r * cos((theta + 2 * M_PI) / 3.0) - b / 3.0);
        printf("  x3 = %.6lf\n", r * cos((theta + 4 * M_PI) / 3.0) - b / 3.0);
    }
}

Complex eval_polynomial(int n, const double *coef, Complex x) {
    Complex sum = make_complex(0, 0);
    for (int i = n; i >= 0; i--) {
        sum = c_add(c_mul(sum, x), make_complex(coef[i], 0));
    }
    return sum;
}

void solve_polynomial(int n, const double *a) {
    if (n < 1 || n > 10) {
        printf("Invalid degree (must be between 1 and 10).\n");
        return;
    }
    if (a[n] == 0) {
        printf("Leading coefficient cannot be zero.\n");
        return;
    }

    // Normalize polynomial so leading coefficient is 1 (required for Durand-Kerner)
    double norm_a[11];
    for (int i = 0; i <= n; i++) {
        norm_a[i] = a[i] / a[n];
    }

    Complex roots[11];
    for (int i = 0; i < n; i++) {
        double angle = 2.0 * M_PI * i / n + 0.1; // Slight offset avoids symmetry lock
        roots[i] = make_complex(cos(angle), sin(angle));
    }

    // Durand-Kerner iterative solver
    for (int iter = 0; iter < 700; iter++) {
        for (int i = 0; i < n; i++) {
            Complex p = eval_polynomial(n, norm_a, roots[i]);
            Complex denom = make_complex(1, 0);

            for (int j = 0; j < n; j++) {
                if (i != j) {
                    denom = c_mul(denom, c_sub(roots[i], roots[j]));
                }
            }
            roots[i] = c_sub(roots[i], c_div(p, denom));
        }
    }

    printf("Roots:\n");
    for (int i = 0; i < n; i++) {
        printf("  x%d = %.6lf %+.6lfi\n", i + 1, roots[i].r, roots[i].i);
    }
}

// ============================================================================
// FILE INPUT & MAIN MENU
// ============================================================================

void read_from_file(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Error: File '%s' not found!\n", filename);
        return;
    }

    char tag[8];
    while (fscanf(f, "%7s", tag) != EOF) {
        printf("\n--- Solving [%s] ---\n", tag);

        if (strcmp(tag, "L1") == 0) {
            double a, b;
            fscanf(f, "%lf %lf", &a, &b);
            solve_linear_1(a, b);
        } 
        else if (strcmp(tag, "L2") == 0) {
            double m[2][3];
            for (int i = 0; i < 2; i++) {
                fscanf(f, "%lf %lf %lf", &m[i][0], &m[i][1], &m[i][2]);
            }
            solve_linear_2(m);
        } 
        else if (strcmp(tag, "L3") == 0) {
            double m[3][4];
            for (int i = 0; i < 3; i++) {
                fscanf(f, "%lf %lf %lf %lf", &m[i][0], &m[i][1], &m[i][2], &m[i][3]);
            }
            solve_linear_3(m);
        } 
        else if (strcmp(tag, "QD") == 0) {
            double a, b, c;
            fscanf(f, "%lf %lf %lf", &a, &b, &c);
            solve_quadratic(a, b, c);
        } 
        else if (strcmp(tag, "CU") == 0) {
            double a, b, c, d;
            fscanf(f, "%lf %lf %lf %lf", &a, &b, &c, &d);
            solve_cubic(a, b, c, d);
        } 
        else if (tag[0] == 'P') { // Supports P4 through P10
            int n = atoi(&tag[1]);
            double a[11];
            for (int i = 0; i <= n && i <= 10; i++) {
                fscanf(f, "%lf", &a[i]);
            }
            solve_polynomial(n, a);
        } 
        else {
            printf("Unknown equation tag: %s\n", tag);
        }
    }

    fclose(f);
}

int main(void) {
    int choice;

    while (1) {
        printf("\n========================================\n");
        printf("       UNIVERSAL EQUATION SOLVER        \n");
        printf("========================================\n");
        printf("  1. Linear (1 variable)\n");
        printf("  2. Linear (2 variables)\n");
        printf("  3. Linear (3 variables)\n");
        printf("  4. Quadratic\n");
        printf("  5. Cubic\n");
        printf("  6. Polynomial (degree 4-10)\n");
        printf("  7. Read from file (input.txt)\n");
        printf("  8. Exit\n");
        printf("----------------------------------------\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1: {
                double a, b;
                printf("Format: ax + b = 0\nEnter a b: ");
                scanf("%lf %lf", &a, &b);
                solve_linear_1(a, b);
                break;
            }
            case 2: {
                double m[2][3];
                printf("Format:\n  a1*x + b1*y = c1\n  a2*x + b2*y = c2\n");
                printf("Enter row 1 (a1 b1 c1): ");
                scanf("%lf %lf %lf", &m[0][0], &m[0][1], &m[0][2]);
                printf("Enter row 2 (a2 b2 c2): ");
                scanf("%lf %lf %lf", &m[1][0], &m[1][1], &m[1][2]);
                solve_linear_2(m);
                break;
            }
            case 3: {
                double m[3][4];
                printf("Format: ax + by + cz = d\n");
                for (int i = 0; i < 3; i++) {
                    printf("Row %d (a b c d): ", i + 1);
                    scanf("%lf %lf %lf %lf", &m[i][0], &m[i][1], &m[i][2], &m[i][3]);
                }
                solve_linear_3(m);
                break;
            }
            case 4: {
                double a, b, c;
                printf("Format: ax^2 + bx + c = 0\nEnter a b c: ");
                scanf("%lf %lf %lf", &a, &b, &c);
                solve_quadratic(a, b, c);
                break;
            }
            case 5: {
                double a, b, c, d;
                printf("Format: ax^3 + bx^2 + cx + d = 0\nEnter a b c d: ");
                scanf("%lf %lf %lf %lf", &a, &b, &c, &d);
                solve_cubic(a, b, c, d);
                break;
            }
            case 6: {
                int n;
                printf("Degree (4-10): ");
                scanf("%d", &n);
                if (n < 4 || n > 10) {
                    printf("Degree must be between 4 and 10.\n");
                    break;
                }
                double a[11];
                printf("Enter coefficients a0 a1 ... a%d (constant term first):\n", n);
                for (int i = 0; i <= n; i++) {
                    scanf("%lf", &a[i]);
                }
                solve_polynomial(n, a);
                break;
            }
            case 7:
                read_from_file("input.txt");
                break;
            case 8:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please select 1-8.\n");
        }
    }

    return 0;
}
