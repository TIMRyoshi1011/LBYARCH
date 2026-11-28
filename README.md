# LBYARCH x86-to-C Interface Programming Project

GitHub Repository for x86-to-C Interface Programming Project in LBYARCH Course from CCS in DLSU from Term 1 AY 2026-2027

- The  `.asm` Program is Made in SASM
- The `.c` Program is Made, Compiled and Run in Visual Studio Code

#### To Run: click or type in cmd `run.bat`

## Project Specifications
Write the kernel in (1) C program and (2) an x86-64 assembly language. The kernel must calculate the distances between the coordinate points across two vectors.  

*Required to use functional scalar SIMD registers  

*Required to use functional scalar SIMD floating-point instructions  

**Input**: Scalar variable *n* (integer) contains the length of the vector; Vectors *X<sub>1</sub>, X<sub>2</sub>, Y<sub>1</sub>, Y<sub>2</sub>,* and *Z* are **double-precision float.**  

**Process**: $Z[i] = \sqrt{(X_2[i] - X_1[i])^2 + (Y_2[i] - Y_1[i])^2}$

**Example**:  

X<sub>1</sub> -> 1.5, 4.0, 3.5, 2.0  

X<sub>2</sub> -> 3.0, 2.5, 2.5, 1.0  

Y<sub>1</sub> -> 4.0, 3.0, 3.5, 3.0  

Y<sub>2</sub> -> 2.0, 2.5, 1.0, 1.5  

(answer)
Z-> 2.5. 1.58113883, 2.692582404, 1.802775638  

**Output**: store result in vector *Z*. Display the result of 1st ten elements of vector *Z* for all versions of kernel (i.e., C and x86-64).