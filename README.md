
# Virtual Memory Management Simulator

A C-based educational simulator demonstrating virtual memory management and page replacement algorithms, including FIFO, LRU, Optimal Page Replacement, fixed frame allocation, multi-process simulation, and dynamic frame allocation.

## Overview

Virtual memory allows operating systems to manage memory by mapping virtual pages to physical memory frames. When a requested page is not present in memory, a page fault occurs, and the operating system may need to replace an existing page.

This project simulates these concepts through a menu-driven C application. It allows users to experiment with page reference strings, compare replacement algorithms, and observe memory allocation behaviour.

## Features

- **FIFO (First-In, First-Out):** Replaces the page that entered memory earliest.
- **LRU (Least Recently Used):** Replaces the page that has not been used for the longest time.
- **Optimal Page Replacement:** Replaces the page whose next use is farthest in the future.
- **Algorithm Comparison:** Compares page faults, page hits, and hit/fault ratios.
- **Fixed Frame Allocation:** Distributes available frames among multiple processes.
- **Multi-Process Simulation:** Simulates separate processes using their own page reference strings and frame allocations.
- **Dynamic Frame Allocation:** Demonstrates a simplified Page Fault Frequency (PFF)-inspired frame reallocation policy.
- **CSV Export:** Exports algorithm comparison results for further analysis.

## Algorithms Implemented

| Algorithm | Replacement Strategy |
|---|---|
| FIFO | Oldest loaded page |
| LRU | Least recently used page |
| Optimal | Page needed farthest in the future |

## Sample Comparison

The following example uses the page reference string:

`1 2 3 4 1 2 5 1 2 3 4 5`

Number of frames: `3`

| Algorithm | Page Faults | Page Hits | Hit Ratio |
|---|---:|---:|---:|
| FIFO | 9 | 3 | 25% |
| LRU | 10 | 2 | 16.67% |
| Optimal | 7 | 5 | 41.67% |

These results demonstrate how different page replacement strategies can produce different memory performance outcomes.

## Project Structure

```text
virtual-memory-management-simulator/
│
├── README.md
├── .gitignore
│
├── 01_Source_Code/
│   ├── main.c
│   └── supporting_files/
│       ├── fifo.c
│       ├── lru.c
│       ├── optimal.c
│       ├── allocation.c
│       ├── dynamic.c
│       ├── export.c
│       └── header files
│
├── 02_Project_Report/
│   └── Project_Report.pdf
│
├── 03_Test_Cases/
│   └── Test_Cases.pdf
│
├── 04_Execution_Screenshots/
│   └── Execution screenshots
│
└── 05_Sample_Outputs/
    └── comparison_results.csv
```

## Requirements

- GCC compiler
- Windows, Linux, or another environment with a compatible GCC toolchain
- Terminal or command prompt

## Compilation and Execution

Open a terminal in the `01_Source_Code` directory.

Compile the project using:

```bash
gcc -Wall -Wextra -Werror main.c supporting_files/fifo.c supporting_files/lru.c supporting_files/optimal.c supporting_files/allocation.c supporting_files/dynamic.c supporting_files/export.c -o simulator.exe
```

Run the simulator on Windows:

```powershell
.\simulator.exe
```

On Linux, you can compile to an executable named `simulator` and run it using `./simulator`.

## Execution Screenshots

Screenshots demonstrating the simulator's features and outputs are available in [`04_Execution_Screenshots`](04_Execution_Screenshots/).

## Testing and Documentation

- [Project Report](02_Project_Report/Project_Report.pdf)
- [Test Cases](03_Test_Cases/Test_Cases.pdf)
- [Sample CSV Output](05_Sample_Outputs/comparison_results.csv)

## Technologies Used

- C Programming Language
- GCC Compiler
- Git and GitHub
- CSV for exporting comparison results

## Scope and Limitations

This project is an educational simulation of virtual memory concepts. It does not directly manage physical RAM or interact with actual operating-system page tables, hardware memory management units, or disk-backed virtual memory.

The multi-process feature simulates processes sequentially rather than executing them concurrently. Dynamic frame allocation uses a simplified PFF-inspired policy rather than a complete production operating-system implementation.

## AI Assistance Disclosure

AI tools were used during development to support programming guidance, debugging, conceptual explanations, and documentation. The project is presented as an educational implementation, with its source code, test cases, and execution evidence included in this repository.

## Author

**Sriharsha Machavaram**

Computer Science and Engineering Student
