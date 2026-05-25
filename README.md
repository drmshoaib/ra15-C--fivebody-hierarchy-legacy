# Five-Body Hierarchical Stability Analyser

A batch numerical-experiment tool that integrates a **symmetry-restricted 5-body
gravitational problem** over thousands of initial conditions and maps out how often
— and in which direction — the system switches between four distinct *hierarchical
configurations*.

Original implementation: Visual C++ 6.0 + FORTRAN 77, circa 2003–2007.

---

## Table of contents

1. [Physical setup](#1-physical-setup)
2. [Equations of motion](#2-equations-of-motion)
3. [The C₂ symmetry restriction](#3-the-c₂-symmetry-restriction)
4. [Initial condition construction](#4-initial-condition-construction)
5. [Hierarchical classification](#5-hierarchical-classification)
6. [The RA15 integrator](#6-the-ra15-integrator)
7. [Energy conservation check](#7-energy-conservation-check)
8. [Stability criterion](#8-stability-criterion)
9. [Hierarchy-change counting](#9-hierarchy-change-counting)
10. [Batch processing architecture](#10-batch-processing-architecture)
11. [File formats](#11-file-formats)
12. [Repository structure](#12-repository-structure)
13. [Build requirements](#13-build-requirements)

---

## 1. Physical setup

Five point masses move in a plane under mutual Newtonian gravity (G = 1).
The system exploits a **C₂ rotational symmetry** (180° rotation about the
origin), which reduces the effective degrees of freedom from 10 to 4 while
keeping all five gravitational interactions.

The five bodies are labelled 0–4 and arranged as follows:

```
          Body 1 • (B, 0)         Body 0 • (A, 0)
                                            ↑ y
                      Body 4 ●──── x   A > B > 0
                             origin
          Body 2 • (−B, 0)        Body 3 • (−A, 0)
```

| Body | Index | Position (t = 0) | Mass |
|------|-------|-----------------|------|
| 0 | 0 | (+A, 0) | m₀ |
| 1 | 1 | (+B, 0) | m₁ |
| 2 | 2 | (−B, 0) | m₁ |
| 3 | 3 | (−A, 0) | m₀ |
| 4 | 4 | (0, 0)  | m₄ |

The mass symmetry m₂ = m₁ and m₃ = m₀ is required for the C₂ symmetry to be
a dynamical invariant (see §3).

---

## 2. Equations of motion

Each body i obeys Newton's second law:

$$\ddot{\mathbf{r}}_i = \sum_{j \neq i} \frac{m_j (\mathbf{r}_j - \mathbf{r}_i)}{|\mathbf{r}_j - \mathbf{r}_i|^3}, \quad i = 0,\ldots,4$$

with G = 1 and all masses in the same dimensionless units.

### Total energy

$$E = K - U = \frac{1}{2}\sum_{i=0}^{4} m_i |\dot{\mathbf{r}}_i|^2
    - \sum_{i < j} \frac{m_i m_j}{|\mathbf{r}_i - \mathbf{r}_j|}$$

There are C(5,2) = **10 pairwise terms** in the potential:

$$U = \frac{m_0 m_1}{r_{01}} + \frac{m_0 m_2}{r_{02}} + \frac{m_0 m_3}{r_{03}}
    + \frac{m_0 m_4}{r_{04}} + \frac{m_1 m_2}{r_{12}} + \frac{m_1 m_3}{r_{13}}
    + \frac{m_1 m_4}{r_{14}} + \frac{m_2 m_3}{r_{23}} + \frac{m_2 m_4}{r_{24}}
    + \frac{m_3 m_4}{r_{34}}$$

### Total angular momentum (z-component)

$$L_z = \sum_{i=0}^{4} m_i (x_i \dot{y}_i - y_i \dot{x}_i)$$

---

## 3. The C₂ symmetry restriction

### Why the symmetry is exact

Under a 180° rotation about the origin, $\mathbf{r} \mapsto -\mathbf{r}$:

- Body 0 ↔ Body 3 (same mass m₀) 
- Body 1 ↔ Body 2 (same mass m₁)
- Body 4 stays at origin

Because the gravitational force law is isotropic and the paired bodies share
masses, the net force on body 4 is identically **zero** (forces from body 0
and body 3 cancel, as do those from bodies 1 and 2). Similarly the force on
body 3 equals minus the force on body 0, and the force on body 2 equals minus
the force on body 1.

Therefore, if the C₂ symmetry holds at t = 0, it is preserved for all time by
the equations of motion. This is a **dynamical invariant** of the mass
configuration, not an approximation.

### Practical enforcement ("rest2" variant)

At the end of every numerical timestep, the positions and velocities of bodies
2, 3 and 4 are explicitly reset:

```
r₂ = −r₁,  v₂ = −v₁
r₃ = −r₀,  v₃ = −v₀
r₄ = 0,    v₄ = 0
```

This prevents tiny numerical errors from breaking the symmetry over long
integrations, at the cost of no physical information (the constraint is already
satisfied to machine precision on a short timestep).

### Consequence: 4 effective degrees of freedom

Only bodies 0 and 1 carry independent information.  Body 4 is permanently fixed
at the origin; bodies 2 and 3 are determined by the above constraints.  The
active state vector is therefore:

$$\mathbf{q} = (x_0, y_0, x_1, y_1), \quad
  \dot{\mathbf{q}} = (\dot{x}_0, \dot{y}_0, \dot{x}_1, \dot{y}_1)$$

---

## 4. Initial condition construction

### Fixed parameters

Every run uses a fixed total energy:

$$E_0 = -0.07 \quad \text{(dimensionless)}$$

The sign is negative (bound system). The magnitude sets the overall energy
scale of the ensemble.

### The angular momentum parameter C₀

Each initial condition in the scan is characterised by a dimensionless
parameter C₀, read from the input file. From it a dimensional angular
momentum is derived:

$$c = \sqrt{\frac{C_0}{-E_0}}$$

### Starting positions

All bodies begin on the x-axis:

$$\mathbf{r}_0 = (A, 0), \quad \mathbf{r}_1 = (B, 0)$$

with A and B read from the initial-condition file (A > 0, B > 0).

### Solving for the initial velocities

With all bodies on the x-axis and all x-velocities set to zero, the
y-velocities $V_0 \equiv \dot{y}_0$ and $V_1 \equiv \dot{y}_1$ are determined
by **two simultaneous constraints**:

**Constraint 1 — angular momentum:**

$$L_z = 2 m_0 A V_0 + 2 m_1 B V_1 = c$$

*(The factor of 2 arises because body 3 mirrors body 0 and body 2 mirrors
body 1.)*

**Constraint 2 — energy:**

$$K = 2 \times \tfrac{1}{2} m_0 V_0^2 + 2 \times \tfrac{1}{2} m_1 V_1^2
    = E_0 + U$$

*(Body 4 is at rest. Bodies 2 and 3 contribute the same kinetic energy as
bodies 1 and 0 respectively.)*

Substituting Constraint 1 into Constraint 2 and solving the resulting
quadratic in V₀:

$$V_0 = \frac{A c m_0 - B\sqrt{m_0 m_1 \bigl[-c^2 + 4(A^2 m_0 + B^2 m_1)(E_0 + U)\bigr]}}{2 m_0^2 A^2 + 2 m_1 m_0 B^2}$$

$$V_1 = \frac{B c m_1 + A\sqrt{m_0 m_1 \bigl[-c^2 + 4(A^2 m_0 + B^2 m_1)(E_0 + U)\bigr]}}{2 m_0 m_1 A^2 + 2 m_1^2 B^2}$$

For a valid initial condition the discriminant must be non-negative:

$$\Delta = -c^2 + 4(A^2 m_0 + B^2 m_1)(E_0 + U) \geq 0$$

If Δ < 0 the combination (A, B, C₀) is physically inaccessible at the chosen
energy and the row is skipped with a sentinel value (−9999) in the output.

The remaining velocities follow from the symmetry constraint:

$$\dot{y}_2 = -V_1, \quad \dot{y}_3 = -V_0, \quad \dot{y}_4 = 0$$

---

## 5. Hierarchical classification

### Diagnostic distances

At each timestep, the code computes four distances:

| Symbol | Formula | Meaning |
|--------|---------|---------|
| r₁ | $\sqrt{x_0^2 + y_0^2}$ | distance of body 0 from origin |
| r₂ | $\sqrt{x_1^2 + y_1^2}$ | distance of body 1 from origin |
| r₁₂ | $|\mathbf{r}_0 - \mathbf{r}_1|$ | separation of bodies 0 and 1 |
| r₁₃ | $|\mathbf{r}_0 - \mathbf{r}_2|$ = $|\mathbf{r}_0 + \mathbf{r}_1|$ | separation of body 0 from body 2 |

Note that r₁₃ uses the position of body 2, which is −**r**₁ due to the
C₂ constraint.

### The four hierarchy states

Four **boundary parameters** are read from the boundary file and scaled by the
energy:

$$b_1^{\rm eff} = \frac{b_1}{|E_0|}, \quad b_2^{\rm eff} = \frac{b_2}{|E_0|}, \quad
  b_3^{\rm eff} = \frac{b_3}{|E_0|}, \quad b_4^{\rm eff} = \frac{b_4}{|E_0|}$$

With the sample values `b2.txt` = (0.35, 0.122, 0.35, 0.122) and E₀ = −0.07:

$$b_1^{\rm eff} = b_3^{\rm eff} = 5.0, \qquad b_2^{\rm eff} = b_4^{\rm eff} \approx 1.74$$

The classification logic (applied in order of priority):

| State | Label | Condition | Physical meaning |
|-------|-------|-----------|-----------------|
| **H23** | 23 | r₂ < b₂ᵉᶠᶠ AND r₁ > b₁ᵉᶠᶠ | Body 1 close to central body 4; body 0 far out |
| **H14** | 14 | r₁ < b₄ᵉᶠᶠ AND r₂ > b₃ᵉᶠᶠ | Body 0 close to central body 4; body 1 far out |
| **H12** | 12 | outer region AND r₁₂ < r₁₃ | Bodies 0 and 1 paired together (nearer to each other than to their reflections) |
| **H13** | 13 | outer region AND r₁₃ < r₁₂ | Body 0 nearer to body 2 (−**r**₁) than to body 1 |
| **—**  | −1 | none of the above | Undetermined — transition zone |

The "outer region" condition is: (r₁ > b₁ᵉᶠᶠ AND r₂ > b₂ᵉᶠᶠ) OR
(r₁ > b₄ᵉᶠᶠ AND r₂ > b₃ᵉᶠᶠ).

### Physical interpretation of H12 vs H13

In H12 bodies 0 and 1 travel as a close pair on one side of the origin,
with bodies 2 and 3 (their mirrors) forming a companion pair on the other side.
In H13 the pair (0, 2) is the close one, meaning that body 0 has "crossed over"
to orbit with the body that mirrors body 1 — an exchange of partners. The
transition H12 ↔ H13 is the most dynamically interesting event.

---

## 6. The RA15 integrator

The numerical integration uses E. Everhart's **RA15** algorithm (Radau,
15th order), the same integrator used in the companion four-body code.

### Reference

> E. Everhart, *"An efficient integrator that uses Gauss-Radau spacings"*,
> in *Dynamics of Comets: Their Origin and Evolution*, Reidel, 1985, pp. 185–202.

### How it works (overview)

RA15 fits a 15th-degree polynomial through the solution at eight
**Gauss-Radau quadrature points** within each integration sequence:

$$h_j \in \{0,\ 0.0563,\ 0.1802,\ 0.3526,\ 0.5472,\ 0.7342,\ 0.8853,\ 0.9775\}$$

The polynomial coefficients are stored in a 7×NV matrix **B** (divided
differences of the force evaluations). At each substep j the positions and
velocities are predicted, new forces are computed, and **B** is updated
iteratively (typically 6 iterations on the first sequence, 2 thereafter).

At the end of a sequence, positions and velocities are advanced with
15th-order accuracy:

$$\mathbf{x}_{n+1} = \mathbf{x}_n + h\dot{\mathbf{x}}_n
  + h^2\!\left(\frac{1}{2}\mathbf{f}_0 + \sum_{k=1}^{7} w_k \mathbf{B}_k\right)$$

$$\dot{\mathbf{x}}_{n+1} = \dot{\mathbf{x}}_n
  + h\!\left(\mathbf{f}_0 + \sum_{k=1}^{7} u_k \mathbf{B}_k\right)$$

where $w_k$, $u_k$ are fixed quadrature weights.

### Parameters used in this code

| Parameter | Value | Meaning |
|-----------|-------|---------|
| `NV` | 10 | equations of motion (5 bodies × 2 coordinates) |
| `NCLASS` | −2 | second-order conservative: **r**̈ = F(**r**) |
| `LL` | 8 | adaptive accuracy: ss = 10⁻⁸ per sequence |
| `timestep` | 0.001 | requested output interval per call |

### Step-size control

After each sequence the magnitude of the highest B coefficient determines the
next sequence size:

$$h_{\rm new} = \left(\frac{10^{-\rm LL}}{|B_7|/h^7}\right)^{1/9}$$

capped at 1.4× the current step to prevent sudden enlargements.

---

## 7. Energy conservation check

After every timestep, the total energy is recomputed and compared to its
initial value E₀:

$$\left|\frac{E(t) - E_0}{E_0}\right| > 10^{-5} \quad \Rightarrow \quad \text{abort (return } {-1}\text{)}$$

When this occurs the output row is written with a sentinel value of −999 and
the initial condition is marked as having suffered an *energy-convergence
failure*. This typically indicates a very close approach that the integrator
could not resolve within the chosen step-size.

---

## 8. Stability criterion

The code contains a `CheckStability` function designed to detect when the
**C₂ symmetry is broken** in an unrestricted run. It tests:

$$\bigl((x_0 + x_3)(x_0 + x_2) + (y_0+y_3)^2 \geq 0.1\bigr)
\;\text{ AND }\;
\bigl((x_1 + x_2)(x_1 + x_3) + (y_1+y_5)^2 \geq 0.1\bigr)$$

In the **rest2** (symmetry-enforced) variant these conditions are always
identically zero because $x_3 = -x_0$, $y_3 = -y_0$ etc., so `CheckStability`
always returns 0 (stable). The function is retained for completeness and for
use in the unrestricted variants (rest1, free).

---

## 9. Hierarchy-change counting

Each time the active hierarchy state changes from one labelled state to
another, a counter is incremented. The 12 possible directed transitions are:

| Index | Transition | Index | Transition |
|-------|------------|-------|------------|
| 0 | H12 → H13 | 6 | H14 → H12 |
| 1 | H12 → H14 | 7 | H14 → H13 |
| 2 | H12 → H23 | 8 | H14 → H23 |
| 3 | H13 → H12 | 9 | H23 → H12 |
| 4 | H13 → H14 | 10 | H23 → H13 |
| 5 | H13 → H23 | 11 | H23 → H14 |

In addition, the total **time spent** in each state is accumulated:

$$\Delta t_{12} = \sum_{\rm steps\ in\ H12} \Delta t, \qquad
  \Delta t_{13}, \quad \Delta t_{14}, \quad \Delta t_{23}$$

Transitions to/from the undetermined state (−1) are ignored.

---

## 10. Batch processing architecture

The program is designed to sweep large parameter spaces by processing
multiple (boundary, initial-condition, output) file triplets in sequence.

### `filenames.txt`

```
21               ← number of file triplets
3000 10          ← initial conditions per file,  integration steps per IC
b1.txt r1.txt out1.txt
b2.txt r2.txt out2.txt
...
b21.txt r21.txt out21.txt
```

### Execution flow

```
main()
 └─ read filenames.txt
 └─ findstart()          ← resume an interrupted run (finds last completed file
 |                           and last completed row within it)
 └─ for each file triplet:
     oldmain(b, r, out, N, steps)
      ├─ read boundary parameters from b*.txt
      ├─ for each of N initial conditions in r*.txt:
      │    compute initial velocities  (§4)
      │    check discriminant          (§4)
      │    Integration()               (§5–§8)
      │     ├─ RA15 step ×steps
      │     ├─ enforce C₂ symmetry
      │     ├─ IdentifyHie()
      │     ├─ HierChangeCounter()
      │     └─ energy check / stability check
      └─ write result row to out*.txt
```

The `findstart()` function scans existing output files to find where a
previously interrupted run stopped, allowing the batch to be resumed without
repeating completed work.

---

## 11. File formats

### Boundary file (`b*.txt`)

```
b1  b2  b3  b4
```

Four space-separated floats.  Scaled by 1/|E₀| inside the code.  Example
(`b2.txt`):

```
0.35 0.122 0.35 0.122
```

### Initial-condition file (`r*.txt`)

Each row is one initial condition, 8 space-separated floats:

```
A   col2  col3  B   m0  m1  m4  C0
```

| Column | Variable | Meaning |
|--------|----------|---------|
| 1 | A | x-position of body 0 (must be > 0 to be valid) |
| 2 | — | read but unused (legacy column) |
| 3 | — | read but unused (legacy column) |
| 4 | B | x-position of body 1 |
| 5 | m₀ | mass of bodies 0 and 3 |
| 6 | m₁ | mass of bodies 1 and 2 |
| 7 | m₄ | mass of central body |
| 8 | C₀ | angular momentum parameter |

### Output file (`out*.txt`)

23 space-separated columns per row:

```
A  B  flag  h12→h13  h12→h14  h12→h23  h13→h12  h13→h14  h13→h23
         h14→h12  h14→h13  h14→h23  h23→h12  h23→h13  h23→h14
         t12  t13  t14  t23
         xf0  yf0  xf1  yf1
```

| Columns | Content |
|---------|---------|
| 1–2 | Initial A, B (body positions) |
| 3 | Status: 0 = stable, 1 = unstable, −999 = energy fail, −9999 = discriminant fail |
| 4–15 | 12 hierarchy-transition counts (see §9) |
| 16–19 | Time spent in H12, H13, H14, H23 |
| 20–23 | Final positions of bodies 0 and 1: (x₀, y₀, x₁, y₁) |

---

## 12. Repository structure

```
Hierchange5body/
│
├── 5Body/
│   ├── FiveBODY.CPP          Main application (647 lines, C++)
│   ├── FiveBODY.dsp/.dsw     Visual Studio 6.0 project/workspace
│   ├── filenames.txt         Batch configuration (21 file triplets)
│   ├── b2.txt                Sample boundary file
│   ├── r1.txt / r2.txt       Sample initial-condition files
│   ├── out1.txt (etc.)       Output files (generated at run time)
│   ├── S4BP-out1.txt         Example large output (~1.2 MB)
│   ├── orbit5body.m          MATLAB trajectory plotter
│   └── counter.m             MATLAB hierarchy-count aggregator
│
├── 5BodyIntegrator/
│   ├── 5BodyIntegrator.cpp   DLL entry point: wraps RA15 for 5 bodies
│   ├── 5BodyIntegrator.h     Exported function declarations
│   ├── Force.for             FORTRAN 77 — 5-body gravitational force
│   └── Radu15.for            FORTRAN 77 — Everhart RA15 integrator
│
└── 5bodyintrest2.dll         Pre-compiled integrator library
```

---

## 13. Build requirements

The original code requires an environment that is no longer standard:

| Component | Original requirement |
|-----------|---------------------|
| C++ compiler | Microsoft Visual C++ 6.0 (MSVC 6, cl.exe) |
| FORTRAN compiler | Compaq/Intel Fortran (df.exe) |
| Build system | Visual Studio 6.0 `.dsp`/`.dsw` project files |
| Windows framework | MFC (used for `AfxMessageBox` only) |
| Architecture | 32-bit x86 only |

The FORTRAN DLL (`5bodyintrest2.dll`) and the C++ application are separate
build targets. The application links against the DLL at run time via
`__declspec(dllimport)`.

---

## 14. Known limitations of the original code

| Issue | Location | Detail |
|-------|----------|--------|
| `DIMENSION F(8)` for 5 bodies | `Force.for` line 7 | Declares force array with 8 elements but 5 bodies × 2D requires 10. The 5th body (central, always at origin) is written beyond the declared array bound. Works in practice because body 4's force is overwritten by the symmetry constraint, but is technically undefined behaviour. |
| `AfxMessageBox` dependency | `FiveBODY.CPP` | Requires MFC; prevents running as a pure console application on modern Windows. |
| Hardcoded file paths in comments | `FiveBODY.CPP` line 342 | Refer to `c:/hierchange5body/...`; no functional impact but indicates the original development environment. |
| `fopen`/`fscanf` I/O | `FiveBODY.CPP` | Deprecated in MSVC 2019+; produces C4996 warnings. |
| 32-bit only | `.dsp` files | No 64-bit build target. |
| No error handling on `RA15` | `5BodyIntegrator.cpp` | The `NCOUNT > 10` guard in `Radu15.for` can silently return a partially-integrated state. |
