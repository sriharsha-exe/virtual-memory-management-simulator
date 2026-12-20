VIRTUAL MEMORY MANAGEMENT & PAGE REPLACEMENT SIMULATOR
=====================================================

Student: Sriharsha Machavaram
Roll Number: SE25UCSE016
Language: C (C99 or later)
Platform tested: Windows, MSYS2 UCRT64 GCC, Visual Studio Code terminal

1. PROJECT OVERVIEW
-------------------
This command-line educational simulator demonstrates page replacement and frame allocation concepts in operating systems. It models page references in a limited number of memory frames and reports page hits, faults and ratios.

2. FEATURES
-----------
- FIFO, LRU and Optimal page replacement algorithms
- User-defined reference strings and frame counts
- Step-by-step frame states, page hits and page faults
- Comparative performance table for all three algorithms
- Multi-process simulation with equal fixed frame allocation and local FIFO replacement
- Two-process dynamic frame allocation using a simplified window-based page-fault-frequency (PFF) policy and local FIFO replacement
- CSV export of algorithm comparison results
- FIFO Belady's anomaly experiment using different frame counts

3. SOURCE FILES
---------------
01_Source_Code/
  main.c
  supporting_files/
    algorithms.h
    fifo.c
    lru.c
    optimal.c
    allocation.h
    allocation.c
    dynamic.h
    dynamic.c
    export.h
    export.c

Other required submission folders:
02_Project_Report/Project_Report.pdf
03_Test_Cases/Test_Cases.pdf
04_Execution_Screenshots/ (PNG files)
05_README/README.txt
06_AI_Declaration/AI_Usage_Declaration.pdf

4. REQUIREMENTS
---------------
- GCC compiler supporting C99 or later (tested with GCC 16.2.0)
- Terminal or command prompt
- No external C libraries required beyond the standard library

5. HOW TO BUILD (WINDOWS POWERSHELL)
-------------------------------------
Open a terminal inside the 01_Source_Code directory.

Compile:

gcc -std=c11 -Wall -Wextra -Werror main.c supporting_files/fifo.c supporting_files/lru.c supporting_files/optimal.c supporting_files/allocation.c supporting_files/dynamic.c supporting_files/export.c -o simulator.exe

Run:

.\simulator.exe

On a Unix-like system, use the same gcc command with '-o simulator', then run './simulator'.

6. MENU OPTIONS
---------------
1 - FIFO page replacement
2 - LRU page replacement
3 - Optimal page replacement
4 - Compare all three algorithms and export CSV
5 - Multi-process simulation with fixed allocation
6 - Dynamic frame allocation (two processes)
0 - Exit

For options 1-4, provide the number of page references, nonnegative integer page values, and the number of memory frames. Options 5 and 6 request their own process-specific inputs.

7. QUICK VERIFICATION
---------------------
Select option 4.
Number of pages: 12
Reference string: 1 2 3 4 1 2 5 1 2 3 4 5
Number of frames: 3

Expected page-fault counts:
FIFO: 9
LRU: 10
Optimal: 7

The comparison output is exported to 'comparison_results.csv' in the current working directory. Each new export overwrites that file.

Belady's anomaly: Repeat the same reference string with FIFO and 4 frames. FIFO produces 10 page faults, compared with 9 page faults with 3 frames.

8. SIMULATION ASSUMPTIONS AND LIMITATIONS
----------------------------------------
- This is a model of page replacement and frame allocation, not an operating system kernel or hardware memory manager.
- Optimal uses future knowledge of page references and is a theoretical benchmark.
- The fixed multi-process mode allocates frames approximately equally and uses local FIFO replacement.
- The dynamic mode uses exactly two simulated processes, transfers at most one frame after each four-round monitoring window when one process has at least two more faults, and never leaves a process with fewer than one frame.
- The dynamic policy is a simplified PFF-inspired heuristic; it does not guarantee fewer faults.
- Input is expected to be numeric. Non-numeric input handling is limited; restart the program after invalid text input if needed.
- No actual virtual-to-physical address translation or hardware interrupts are implemented.

9. DOCUMENTATION
----------------
See Project_Report.pdf for design, algorithms, experiments and analysis.
See Test_Cases.pdf for test inputs, expected results and verification.
See 04_Execution_Screenshots for original execution evidence.
See AI_Usage_Declaration.pdf for disclosure of AI assistance.
