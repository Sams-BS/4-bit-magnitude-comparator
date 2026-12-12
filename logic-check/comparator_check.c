/*
 * 4-bit Magnitude Comparator - logic checker
 * CSE345 (Electrical Circuits), East West University - Group 06
 *
 * Our real project is a hardware circuit (breadboard + Proteus).
 * This small program copies the SAME gate equations we used in the
 * circuit and checks them in software:
 *
 *   1. It tests all 256 possible inputs (16 values of A x 16 values of B)
 *      and compares the gate result with normal C comparison (>, ==, <).
 *   2. Then you can type your own A and B to see what the LEDs would show.
 *
 * Only AND, OR, NOT and NOR are used, same as the circuit (no XOR/XNOR).
 */

#include <stdio.h>

/* basic gates, each input is 0 or 1 */
int NOT(int a)               { return !a; }
int AND2(int a, int b)       { return a && b; }
int AND3(int a, int b, int c) { return a && b && c; }
int AND4(int a, int b, int c, int d) { return a && b && c && d; }
int OR4(int a, int b, int c, int d) { return a || b || c || d; }
int NOR2(int a, int b)       { return !(a || b); }

/* get bit number i (0 = LSB, 3 = MSB) of a 4-bit number */
int bit(int x, int i) { return (x >> i) & 1; }

/* runs the circuit and fills gt, eq, lt (each 0 or 1) */
void comparator(int A, int B, int *gt, int *eq, int *lt)
{
    int a[4], b[4], g[4], l[4], e[4];
    int i;

    for (i = 0; i < 4; i++) {
        a[i] = bit(A, i);
        b[i] = bit(B, i);

        /* first level: for each bit, is A bigger or is B bigger? */
        g[i] = AND2(a[i], NOT(b[i]));   /* A_i = 1 and B_i = 0 */
        l[i] = AND2(NOT(a[i]), b[i]);   /* A_i = 0 and B_i = 1 */

        /* bit is equal when neither one is bigger -> NOR gate */
        e[i] = NOR2(g[i], l[i]);
    }

    /* A > B : start from MSB, a lower bit only counts if all higher bits are equal */
    *gt = OR4(g[3],
              AND2(g[2], e[3]),
              AND3(g[1], e[3], e[2]),
              AND4(g[0], e[3], e[2], e[1]));

    /* A < B : same idea */
    *lt = OR4(l[3],
              AND2(l[2], e[3]),
              AND3(l[1], e[3], e[2]),
              AND4(l[0], e[3], e[2], e[1]));

    /* A = B : every bit must be equal */
    *eq = AND4(e[3], e[2], e[1], e[0]);
}

void print_bin(int x)
{
    int i;
    for (i = 3; i >= 0; i--)
        printf("%d", bit(x, i));
}

/* read a number 0-15, returns -1 on bad input or end of input */
int read_value(const char *name)
{
    int x;
    printf("Enter %s (0-15, or -1 to quit): ", name);
    if (scanf("%d", &x) != 1)
        return -1;
    return x;
}

int main(void)
{
    int A, B, gt, eq, lt;
    int passed = 0, failed = 0;

    printf("==== 4-bit Magnitude Comparator (gate level check) ====\n\n");

    /* Part 1: test every input */
    for (A = 0; A < 16; A++) {
        for (B = 0; B < 16; B++) {
            comparator(A, B, &gt, &eq, &lt);

            if (gt == (A > B) && eq == (A == B) && lt == (A < B)
                && gt + eq + lt == 1)
                passed++;
            else {
                failed++;
                printf("WRONG: A=%d B=%d -> A>B=%d A=B=%d A<B=%d\n",
                       A, B, gt, eq, lt);
            }
        }
    }
    printf("Tested all 256 inputs: %d passed, %d failed\n\n", passed, failed);

    /* Part 2: same rows as the truth table in our report */
    {
        int rows[][2] = { {0,5}, {2,1}, {5,5}, {8,10}, {11,12}, {14,14}, {15,13} };
        int n = sizeof(rows) / sizeof(rows[0]);
        int r;

        printf("Some rows from the report:\n");
        printf("  A     (dec)   B     (dec)   A>B  A=B  A<B\n");
        for (r = 0; r < n; r++) {
            A = rows[r][0];
            B = rows[r][1];
            comparator(A, B, &gt, &eq, &lt);
            printf("  ");
            print_bin(A);
            printf("  (%2d)    ", A);
            print_bin(B);
            printf("  (%2d)     %d    %d    %d\n", B, gt, eq, lt);
        }
        printf("\n");
    }

    /* Part 3: try your own numbers */
    printf("Now try your own numbers.\n");
    while (1) {
        A = read_value("A");
        if (A < 0) break;
        B = read_value("B");
        if (B < 0) break;
        if (A > 15 || B > 15) {
            printf("Only 4-bit numbers please (0 to 15).\n\n");
            continue;
        }

        comparator(A, B, &gt, &eq, &lt);
        printf("A = ");
        print_bin(A);
        printf(" (%d), B = ", A);
        print_bin(B);
        printf(" (%d)\n", B);
        printf("LEDs ->  A>B: %d   A=B: %d   A<B: %d\n\n", gt, eq, lt);
    }

    printf("Bye!\n");
    return 0;
}
