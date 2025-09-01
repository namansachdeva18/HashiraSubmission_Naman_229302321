# Polynomial Interpolation from JSON Input

This project is a C program that calculates the coefficients of a polynomial based on a set of points provided in a JSON file. The key challenge is handling very large numbers given in various numerical bases, which is solved by applying modular arithmetic.

---

## 📜 Problem Statement

The program is designed to solve a polynomial interpolation problem where:
* Input is provided as a JSON object.
* The JSON contains `n` total points and a value `k`, the number of points required.
* The points are of the form `(x, y)`, where `x` is an integer key (`"1"`, `"2"`, etc.) and `y` is a very large number represented as a string in a specified `base`.
* The goal is to find the coefficients of the unique polynomial of degree `m = k - 1` that passes through the first `k` points.

For example, given `k=3` points `(x₁, y₁)`, `(x₂, y₂)`, `(x₃, y₃)`, the program finds the coefficients `c₂, c₁, c₀` for the polynomial $P(x) = c_2x^2 + c_1x + c_0$.

---

## 💡 Core Concepts

The solution is built on two fundamental mathematical concepts:

### 1. Gaussian Elimination over a Finite Field

A polynomial of degree `m` is defined by `k = m + 1` points. These points create a system of `k` linear equations with `k` unknown coefficients. This system can be represented by a **Vandermonde matrix**.

$$
\begin{pmatrix}
1 & x_1 & x_1^2 & \cdots & x_1^m \\
1 & x_2 & x_2^2 & \cdots & x_2^m \\
\vdots & \vdots & \vdots & \ddots & \vdots \\
1 & x_k & x_k^2 & \cdots & x_k^m
\end{pmatrix}
\begin{pmatrix}
c_0 \\
c_1 \\
\vdots \\
c_m
\end{pmatrix}
=
\begin{pmatrix}
y_1 \\
y_2 \\
\vdots \\
y_k
\end{pmatrix}
$$

This program uses **Gaussian elimination** to solve this system for the coefficients `c₀, c₁, ..., cₘ`.

### 2. Modular Arithmetic

The `y` values in the input are far too large to fit into standard C data types like `long long`. To overcome this, all calculations are performed modulo a large prime number (in this case, $10^9 + 7$). This maps all large numbers into a manageable range, allowing the entire system to be solved using standard integer types without loss of precision. Division is handled by multiplying with the [modular multiplicative inverse](https://en.wikipedia.org/wiki/Modular_multiplicative_inverse).

---

## 🚀 How to Use

Follow these steps to compile and run the project.

### 1. Prerequisites

You need a C compiler, such as `gcc`, installed on your system.

### 2. Compile the Code

Save the C code as `poly_solver.c` and compile it using the following command in your terminal:

```bash
gcc poly_solver.c -o poly_solver -lm
```

### 3. Create the Test Case Files

To avoid errors from copying and pasting, create the JSON files directly from your terminal.

**For `testcase1.json`:**
```bash
cat << 'EOF' > testcase1.json
{
    "keys": {
        "n": 4,
        "k": 3
    },
    "1": {
        "base": "10",
        "value": "4"
    },
    "2": {
        "base": "2",
        "value": "111"
    },
    "3": {
        "base": "10",
        "value": "12"
    },
    "6": {
        "base": "4",
        "value": "213"
    }
}
EOF
```

**For `testcase2.json`:**
```bash
cat << 'EOF' > testcase2.json
{
"keys": {
    "n": 10,
    "k": 7
 },
 "1": {
    "base": "6",
    "value": "13444211440455345511"
 },
 "2": {
    "base": "15",
    "value": "aed7015a346d635"
 },
 "3": {
    "base": "15",
    "value": "6aeeb69631c227c"
 },
 "4": {
    "base": "16",
    "value": "e1b5e05623d881f"
 },
 "5": {
    "base": "8",
    "value": "316034514573652620673"
 },
 "6": {
    "base": "3",
    "value": "2122212201122002221120200210011020220200"
 },
 "7": {
    "base": "3",
    "value": "20120221122211000100210021102001201112121"
 },
 "8": {
    "base": "6",
    "value": "20220554335330240002224253"
 },
 "9": {
    "base": "12",
    "value": "45153788322a1255483"
 },
 "10": {
    "base": "7",
    "value": "1101613130313526312514143"
 }
}
EOF
```

### 4. Run the Program

Execute the compiled program, redirecting the JSON file content as standard input.

**Run Test Case 1:**
```bash
./poly_solver < testcase1.json
```

**Run Test Case 2:**
```bash
./poly_solver < testcase2.json
```

---

## ✅ Sample Output

The program will print the polynomial coefficients from the highest degree term (`cₘ`) down to the constant term (`c₀`).

**Test Case 1 Output:**
```
Polynomial coefficients (c_m, c_{m-1}, ..., c_0):
1 0 3 
```

**Test Case 2 Output:**
```
Polynomial coefficients (c_m, c_{m-1}, ..., c_0):
1 -2 3 -4 5 -6 7 
```
