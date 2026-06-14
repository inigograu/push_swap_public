*This project has been created as part of the 42 curriculum by clferrei and igrau-y-.*

# Push_swap — The Art of Sorting

## Description
**Push_swap** is a highly optimized data-sorting project developed within the 42 curriculum. The core objective is to sort a chaotic stack of integers (Stack A) using an auxiliary stack (Stack B) and a strictly limited set of stack operations (`sa`, `sb`, `pa`, `pb`, `ra`, `rb`, `rra`, `rrb`, etc.). 

This project was an incredible and intense learning journey for both of us. It stood out as one of the most challenging yet rewarding milestones in our curriculum, pushing our understanding of algorithmic efficiency, data structures, and rigorous memory management to their absolute limits.

---

## Instructions

### Compilation & Installation
The project compiles into an executable using a strict and robust `Makefile`. It includes all standard compliance rules required by the 42 curriculum.

```bash
# Clone the repository
git clone <your-repository-link> push_swap
cd push_swap

# Compile the mandatory push_swap program
make

# Clean object files
make clean

# Clean all binaries and objects
make fclean

# Recompile from scratch
make re
```

### Execution & Flag Rules
Our program features a powerful and clean input paradigm. To function correctly, the program enforces a **perfectly sanitized input**, preventing any algorithmic processing if the arguments do not comply with our strict formatting rules:

1. **No Duplicates / Non-Numerics:** The parser immediately rejects inputs with non-integer characters or repeated numbers.
2. **Strict Range Checks:** Integers exceeding `INT_MIN` or `INT_MAX` trigger an immediate error.
3. **Flag Ordering:** Input flags must respect a precise sequence. The program accepts only **one algorithm flag** at a time to prevent conflicting instruction routines.

#### Usage Examples:
```bash
# Run with standard integer input
./push_swap 2 1 3 6 5 8

# Run with custom flags (e.g., choose the sorting method)
./push_swap --simple 2 1 3 6 5 8
```

Whenever an invalid input is detected (e.g., `./push_swap 1 2 3 "four"`), the program intercepts it immediately during the parsing phase, outputs `Error` to the standard error (`stderr`), and terminates safely with an exit code of `1` without leaking a single byte.

---

## Technical Choices, Thresholds & Complexity Rationale

Unlike traditional implementations that choose algorithms based solely on stack size ($n$), our architecture utilizes an intelligent **Disorder Router**. The system calculates a disorder coefficient between `0.0` (fully sorted) and `1.0` (reverse sorted) by measuring **Inversions** (comparing each number against all elements ahead of it).

The table below documents our thresholds, chosen internal techniques, and mathematical bounds within the Push_swap model:

| Regime | Threshold Condition | Algorithm Selected | Time Complexity | Space Complexity |
| :--- | :--- | :--- | :--- | :--- |
| **Simple (Low)** | Disorder < 0.2 | Optimized Insertion Sort | $O(n^2)$ | $O(n)$ |
| **Medium** | $0.2 \le \text{Disorder} < 0.5$ | Bucket Sort ($\sqrt{n}$) | $O(n\sqrt{n})$ | $O(n)$ |
| **Complex (High)** | $\text{Disorder} \ge 0.5$ | Turk Sort | $O(n \log n)$ | $O(n)$ |

### Internal Techniques & Upper Bounds Justification

#### 1. Low Disorder ($O(n^2)$ Time | $O(n)$ Space)
For pre-sorted or low-disorder environments, we implemented an **Optimized Insertion Sort**. Stack B is meticulously kept sorted from highest to lowest. Since the elements are already close to their natural positions, the upper bound of operations stays extremely low, making it the smartest choice to avoid unnecessary heavy sorting machinery.

#### 2. Medium Disorder ($O(n\sqrt{n})$ Time | $O(n)$ Space)
When disorder is moderate, we group data into $\sqrt{n}$ sub-containers (**Bucket Sort**) for inputs of less than 40 elements. For larger inputs, our sorting algorithm takes into account a midpoint between bucket bounds as soon as half of stack B has been populated: it inserts the elements in the smaller half of the bucket first, before looking for the elements in the larger half. For the last quarter of buckets this becomes a three-way instead of a halfway split. This was necessary to achieve competitive operation counts for large inputs with a borderline disorder level.

#### 3. High Disorder ($O(n \log n)$ Time | $O(n)$ Space)
In high-entropy scenarios, our ambition led us to look beyond basic approaches. We initially experimented with a *Radix Sort*, but found it too rigid—making too many movements because it relies on binary representation rather than numerical distance. 

Driven to lower our movement metrics significantly, we researched and implemented the **Turk Sort**. This greedy, cost-calculated algorithm evaluates the exact rotation prices (`ra`, `rb`, `rra`, `rrb`) for every potential move, selecting the path of least resistance. It successfully caps our upper bounds safely below the 42 curriculum's maximum requirements for large sets.

---

## Learners' Contributions
This project was a true 50/50 collaborative effort where both team members faced unique programming challenges:

* **clferrei:** Developed the logic for data parsing, input sanitization, and co-created the central error handling mechanism. Additionally, engineered the disorder metrics coding and built the complex algorithmic logic, from the preliminary Radix Sort tests to the final Turk Sort engine.
* **igrau-y-:** Responsible for the deep memory cleanup routines and lifecycle safety. Created the benchmarks framework (--bench), designed the flexible adaptive algorithmic router logic, and created the Bucket Sort and the Insertion Sort adapted to this project.

---

## Resources & AI Use Declaration

### Academic & Classic References
* *The "Turk Sort" Algorithm Publication* — For cost-aware stack sorting methodologies.
* *Community Knowledge Base — Reviewed multiple educational vlogs, breakdown videos, and student blog posts to gain structural insights from peers who successfully navigated this project before us.

### Artificial Intelligence Disclosure
In compliance with the 42 curriculum guidelines, AI was utilized responsibly throughout this project under the following clear boundaries:

* **Where AI was used:** Acted as a personalized learning tutor to unpack complex behaviors and helped write robust edge-case stress tests. Crucially, no AI-generated solution or snippet was integrated blindly; every suggestion underwent a rigorous critical review and architectural analysis to ensure full comprehension and strict code ownership.
* **Where Human Logic prevailed:** The parsing architecture, the physical implementation of data structures and the mathematical design of the custom sorting logic were fully designed and written exclusively by us.

