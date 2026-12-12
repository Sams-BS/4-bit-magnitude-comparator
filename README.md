# 4-bit Magnitude Comparator

This is our group project for **CSE345 (Digital Logic Design)** at **East West University**, Summer 2025.

We designed a circuit that takes two 4-bit binary numbers, **A** and **B**, and tells you if A is bigger, equal or smaller than B. We first built and tested it in **Proteus**, then wired the real thing on a breadboard with 74xx logic ICs in the lab.

![Circuit diagram](images/circuit-diagram.png)

## Group Members

| Name | Student ID |
|------|------------|
| Sams Bin Shahadat | 2023-1-60-267 |
| Bushra Jahan Monira | 2022-3-60-241 |
| Istiaque Ahmed | 2022-3-60-143 |
| Jannatul Alam Shifa | 2022-2-60-147 |

## Features

- Compares two 4-bit numbers (0 to 15)
- Three outputs, each shown on an LED: **A > B**, **A = B**, **A < B**
- Only one output is ON at a time
- Built using only AND, OR, NOT and NOR gates (no XOR or XNOR)
- Proteus simulation with two 7-segment displays that show A and B in decimal, so it's easy to check the result
- A small C program that checks our gate equations for all 256 input combinations

## How it works (simple version)

Think about how you compare two numbers by hand. You look at the leftmost digit first. If it's different, you already know the answer. If it's the same, you move to the next digit. The circuit does exactly this, starting from the MSB (A3, B3) down to the LSB (A0, B0).

![Block diagram](images/block-diagram.png)

**Step 1: compare each bit pair.** For every bit position *i* we make two signals:

- `Gi = Ai AND (NOT Bi)` → this bit of A is 1 and B is 0, so A is bigger here
- `Li = (NOT Ai) AND Bi` → this bit of B is 1 and A is 0, so B is bigger here

If neither of them is 1, the two bits are the same. That's where the **NOR gate** comes in:

- `Ei = NOR(Gi, Li)` → 1 when Ai and Bi are equal

This gives the same result as `(Ai AND Bi) OR (NOT Ai AND NOT Bi)` but saves gates.

**Step 2: combine the bits, highest first.** A lower bit only matters if all the bits above it are equal:

```
A > B = G3  OR  (G2 AND E3)  OR  (G1 AND E3 AND E2)  OR  (G0 AND E3 AND E2 AND E1)
A < B = L3  OR  (L2 AND E3)  OR  (L1 AND E3 AND E2)  OR  (L0 AND E3 AND E2 AND E1)
A = B = E3 AND E2 AND E1 AND E0
```

## Components

| Part | IC |
|------|----|
| NOT (hex inverter) | 7404 |
| 2-input AND | 7408 |
| 2-input NOR | 7402 |
| 3-input AND | 7411 |
| 4-input AND | 7421 |
| 4-input OR | 4072 |

Plus a breadboard, jumper wires, 8 switches for the inputs (A0-A3, B0-B3), 3 LEDs for the outputs and a +5V DC supply from the lab trainer board.

## Truth table (some of the rows we tested)

| A (bin) | A | B (bin) | B | A>B | A=B | A<B |
|---------|---|---------|---|-----|-----|-----|
| 0000 | 0 | 0101 | 5 | 0 | 0 | 1 |
| 0010 | 2 | 0001 | 1 | 1 | 0 | 0 |
| 0101 | 5 | 0101 | 5 | 0 | 1 | 0 |
| 0111 | 7 | 0100 | 4 | 1 | 0 | 0 |
| 1000 | 8 | 1010 | 10 | 0 | 0 | 1 |
| 1001 | 9 | 1001 | 9 | 0 | 1 | 0 |
| 1011 | 11 | 1100 | 12 | 0 | 0 | 1 |
| 1110 | 14 | 1110 | 14 | 0 | 1 | 0 |
| 1111 | 15 | 1101 | 13 | 1 | 0 | 0 |

The full table is in the report.

## Simulation results (Proteus)

| A = B (0 and 0) | A < B (2 and 6) | A > B (5 and 3) |
|---|---|---|
| ![A equals B](images/sim-a-equals-b.png) | ![A less than B](images/sim-a-less-than-b.png) | ![A greater than B](images/sim-a-greater-than-b.png) |

## Hardware

This is our circuit on the lab trainer board. Yes, it's a lot of wires 😅

![Hardware](images/hardware.jpg)

## How to run the logic checker

The folder `logic-check/` has a small C program that uses the same gate equations as the circuit. It tests every possible input and then lets you try your own numbers.

**Code::Blocks (Windows):** open `logic-check/comparator_check.c`, then press **F9** (Build and run).

**Command line (PowerShell with GCC, or WSL):**

```bash
cd logic-check
gcc comparator_check.c -o comparator_check
./comparator_check
```

### Example output

```
==== 4-bit Magnitude Comparator (gate level check) ====

Tested all 256 inputs: 256 passed, 0 failed

Some rows from the report:
  A     (dec)   B     (dec)   A>B  A=B  A<B
  0000  ( 0)    0101  ( 5)     0    0    1
  0010  ( 2)    0001  ( 1)     1    0    0
  0101  ( 5)    0101  ( 5)     0    1    0
  ...

Now try your own numbers.
Enter A (0-15, or -1 to quit): 5
Enter B (0-15, or -1 to quit): 3
A = 0101 (5), B = 0011 (3)
LEDs ->  A>B: 1   A=B: 0   A<B: 0
```

## Project files

```
├── README.md
├── images/          circuit, block diagram, simulation screenshots, hardware photo
├── logic-check/     C program that checks the gate equations
└── report/          full project report (PDF)
```

## What we learned

- How to turn a problem ("which number is bigger?") into logic expressions
- Why we compare from the MSB first, and how one bit's result depends on the bits above it
- How a NOR gate can replace an XNOR to check if two bits are equal
- How to read IC datasheets and pin layouts (7404, 7408, 7402, 7411, 7421, 4072)
- Simulating first in Proteus saves a lot of time before touching the breadboard
- Debugging real wiring is much harder than the simulation. One loose wire and the whole output is wrong!

## Course info

- **University:** East West University
- **Course:** CSE345 - Digital Logic Design
- **Semester:** Summer 2025
- **Instructor:** Nishat Tasnim, Senior Lecturer, Dept. of CSE
