# Project 43: Museum Visitor Path and Exhibit Placement Optimizer (C11)

## 1. Project Overview & Problem Statement
Museums and cultural institutions face two interconnected operational challenges:
1. **Exhibit Placement & Resource Allocation**: Curators must select and place exhibits across rooms with constrained display space, security infrastructure, and specialist tour-guide availability to maximize visitor engagement.
2. **Visitor Path & Flow Optimization**: Visitors and guided groups must be routed along capacitated walking corridors to minimize travel distance, avoid bottlenecks during capacity shocks, and schedule non-conflicting guided tours.

This project implements a complete, portable **C11** cultural-technology simulator and algorithmic workbench that models museum galleries, exhibits, visitors, guided tour schedules, and walking corridors using typed C structures, trees, arrays, and weighted/capacitated graphs.

---

## 2. Objectives
- Represent exhibits, rooms, visitor interests, capacities, tour schedules, and walking paths through modular C data structures.
- Implement every required syllabus algorithm across Divide-and-Conquer, Greedy, Dynamic Programming, Backtracking, Branch-and-Bound, Network Flow, Bipartite Matching, Number Theory (CRT), and String Matching in **pure C11**.
- Compare alternative algorithmic paradigms on three realistic museum scenarios (**Normal Operation**, **Capacity/Constraint Shock**, and **Large-Data Stress Case**).
- Measure empirical runtime with `clock()` and pair it with theoretical asymptotic analysis, recurrence solutions, P/NP complexity classification, and polynomial-time reductions.

---

## 3. Project Architecture

```text
MuseumOptimizer_C/
├── gui_main.c                    # Win32 desktop GUI application entry point (WinMain)
├── main.c                        # Interactive 16-option CLI application entry point
├── CMakeLists.txt                # C11 CMake build configuration (GUI + CLI + Test Suite)
├── README.md                     # Comprehensive documentation & complexity report
├── include/
│   ├── gui.h                     # Native Win32 GUI & GDI floor-map interface
│   ├── models.h                  # Domain models: Exhibit, Room, Visitor, TourEvent, TourGuide
│   ├── graph.h                   # Weighted & capacitated adjacency-list graph interface
│   ├── museum.h                  # Museum management, scenario loaders, CSV/JSON persistence
│   └── algorithms.h              # Unified header for all syllabus algorithm modules
├── src/
│   ├── gui.c                     # Win32 window procedure, 10 navigation tabs, GDI floor canvas
│   ├── museum.c                  # Museum CRUD, sample/shock/stress scenarios, CSV/JSON I/O
│   ├── graph.c                   # Adjacency-list directed/undirected capacitated graph
│   ├── algorithms.c              # Merge Sort, Quick Sort, Binary Search, Max Subarray,
│   │                             # Fast Power, Celebrity Discovery, Strassen, Dijkstra, 0/1 Knapsack
│   ├── graph_dp.c                # Bellman-Ford, Floyd-Warshall, Prim, Kruskal, Activity Selection,
│   │                             # Interval Partitioning, Huffman Coding, Fractional Knapsack,
│   │                             # Matrix-Chain Multiplication, LCS, Optimal BST, Held-Karp TSP
│   ├── backtracking_bb.c         # N-Queens, Sum of Subsets, 0/1 Knapsack Backtracking,
│   │                             # FIFO, LIFO, and Least-Cost Branch-and-Bound
│   ├── flow_string_math.c        # Ford-Fulkerson Max Flow, Max Bipartite Matching,
│   │                             # Chinese Remainder Theorem, Naive/Rabin-Karp/FA/KMP String Match
│   └── analysis_scenarios.c      # 3 Realistic Scenarios, clock() Benchmarks, P/NP & Reductions
├── data/
│   ├── sample_museum.csv         # Baseline museum room & exhibit CSV dataset
│   ├── exported_museum.csv       # Generated CSV export from persistence module
│   └── museum_report.json        # Generated JSON report from persistence module
└── tests/
    ├── test_suite.c              # Automated 43-assertion C11 unit & integration test suite
    └── README.md                 # Testing instructions & oracle expectations
```

---

## 4. Requirement-to-Implementation Mapping

| Syllabus Area | Algorithm / Requirement | Source File & Function | Museum Domain Mapping |
| :--- | :--- | :--- | :--- |
| **Data Models & I/O** | Typed records, arrays, graphs, CSV/JSON | `include/models.h`, `src/museum.c`, `src/graph.c` | Rooms, Exhibits, Visitors, Tours, Guides, Corridors |
| **Divide & Conquer** | Merge Sort | `src/algorithms.c`: `merge_sort_exhibits()` | Rank exhibits by descending visitor-interest score |
| **Divide & Conquer** | Quick Sort | `src/algorithms.c`: `quick_sort_exhibits_by_id()`, `quick_sort_exhibits_by_interest()` | Index exhibits by ID or interest score |
| **Divide & Conquer** | Binary Search (Iterative & Recursive) | `src/algorithms.c`: `binary_search_exhibit_iterative()`, `binary_search_exhibit_recursive()` | Fast $O(\log n)$ exhibit catalog lookup by ID |
| **Divide & Conquer** | Maximum Subarray | `src/algorithms.c`: `max_subarray_divide_conquer()` | Identify multi-day peak visitor attendance surge window |
| **Divide & Conquer** | Fast Exponentiation | `src/algorithms.c`: `fast_power_mod()` | Modular ticket authentication hash & growth projection |
| **Divide & Conquer** | Celebrity Identification | `src/algorithms.c`: `find_celebrity_exhibit()` | Discover universal flagship hub gallery from signage matrix |
| **Divide & Conquer** | Classical vs Strassen Matrix Multiplication | `src/algorithms.c`: `matrix_multiply_classical()`, `matrix_multiply_strassen()` | Multi-step room-to-room visitor flow transition matrices |
| **Greedy Methods** | Activity Selection | `src/graph_dp.c`: `activity_selection_tours()` | Schedule max non-overlapping guided tours for a single guide |
| **Greedy Methods** | Interval Partitioning | `src/graph_dp.c`: `interval_partitioning_tours()` | Allocate minimum lecture halls/guides for all overlapping tours |
| **Greedy Methods** | Fractional Knapsack | `src/graph_dp.c`: `fractional_knapsack_exhibits()` | Modular display allocation & LP upper-bound for 0/1 Knapsack |
| **Greedy Methods** | Huffman Coding | `src/graph_dp.c`: `huffman_coding_demo()` | Prefix-free lossless compression of audio-guide descriptions |
| **Greedy Methods** | Dijkstra's Shortest Path | `src/algorithms.c`: `dijkstra_shortest_path()` | Non-negative shortest walking route between museum rooms |
| **Greedy Methods** | Prim's & Kruskal's MST | `src/graph_dp.c`: `prim_mst()`, `kruskal_mst()` | Minimum-cost security fiber/power backbone across rooms |
| **Dynamic Programming** | 0/1 Knapsack (DP) | `src/algorithms.c`: `knapsack_exhibits()` | Optimal discrete exhibit selection within gallery space budget |
| **Dynamic Programming** | Matrix-Chain Multiplication | `src/graph_dp.c`: `matrix_chain_order()` | Minimize scalar operations in multi-stage crowd projection pipeline |
| **Dynamic Programming** | Longest Common Subsequence (LCS) | `src/graph_dp.c`: `lcs_visitor_routes()` | Measure trajectory similarity between two visitor walking paths |
| **Dynamic Programming** | Optimal Binary Search Tree (OBST) | `src/graph_dp.c`: `optimal_bst_exhibits()` | Minimize expected kiosk lookup comparisons by exhibit popularity |
| **Dynamic Programming** | Bellman-Ford Shortest Path | `src/graph_dp.c`: `bellman_ford_shortest_path()` | Single-source shortest path with negative-cycle detection |
| **Dynamic Programming** | Floyd-Warshall All-Pairs Shortest Path | `src/graph_dp.c`: `floyd_warshall_all_pairs()` | Complete inter-room distance table for signage & TSP closure |
| **Dynamic Programming** | Bounded TSP (Held-Karp Exact DP) | `src/graph_dp.c`: `tsp_held_karp()` | Optimal closed curator/VIP tour visiting every museum gallery |
| **Backtracking & B&B** | N-Queens Backtracking | `src/backtracking_bb.c`: `solve_n_queens()` | Non-interfering 360-degree security sensor placement on $N \times N$ grid |
| **Backtracking & B&B** | Sum of Subsets Backtracking | `src/backtracking_bb.c`: `subset_sum_exhibits()` | Find exhibit subset matching exact gallery floor space |
| **Backtracking & B&B** | 0/1 Knapsack Backtracking | `src/backtracking_bb.c`: `knapsack_backtracking()` | Exact state-space tree search with fractional bound pruning |
| **Backtracking & B&B** | FIFO, LIFO & Least-Cost Branch-and-Bound | `src/backtracking_bb.c`: `knapsack_bb_fifo()`, `knapsack_bb_lifo()`, `knapsack_bb_least_cost()` | Queue (BFS), Stack (DFS), and Priority-Queue (Best-First) B&B |
| **Flow & Matching** | Ford-Fulkerson (Edmonds-Karp) Max Flow | `src/flow_string_math.c`: `ford_fulkerson_max_flow()` | Maximum hourly visitor throughput from Entrance to Exit |
| **Flow & Matching** | Maximum Bipartite Matching | `src/flow_string_math.c`: `max_bipartite_matching_guides()` | Assign qualified specialist tour guides to museum rooms |
| **Number Theory** | Chinese Remainder Theorem (CRT) | `src/flow_string_math.c`: `chinese_remainder_theorem()` | Reconstruct total visitor count from modular turnstile counters |
| **String Matching** | Naive, Rabin-Karp, Finite Automaton, KMP | `src/flow_string_math.c`: `string_match_*()` | Search exhibit descriptions and catalog metadata |
| **Analysis & Scenarios** | 3 Scenarios, `clock()` Benchmarks, P/NP | `src/analysis_scenarios.c`, `tests/test_suite.c` | Normal, Shock, Stress scenarios + complexity & reduction proofs |

---

## 5. Compilation & Execution Instructions

### A. Compile & Launch the Native Win32 Desktop GUI Application (`MuseumOptimizerGUI.exe`)
From `d:\MuseumOptimizer_C`:
```powershell
gcc -std=c11 -Wall -Wextra -pedantic -Iinclude gui_main.c src/gui.c src/museum.c src/graph.c src/algorithms.c src/graph_dp.c src/backtracking_bb.c src/flow_string_math.c src/analysis_scenarios.c -o MuseumOptimizerGUI.exe -mwindows -luser32 -lgdi32 -lcomctl32 -lcomdlg32
```

Launch the Windows Desktop GUI:
```powershell
.\MuseumOptimizerGUI.exe
```

Run the automated Win32 GUI self-test (switches through all 10 tabs and executes every button handler):
```powershell
.\MuseumOptimizerGUI.exe --self-test
```

### B. Compile & Run the Console Application (`MuseumOptimizer.exe`)
```powershell
gcc -std=c11 -Wall -Wextra -pedantic -Iinclude main.c src/museum.c src/graph.c src/algorithms.c src/graph_dp.c src/backtracking_bb.c src/flow_string_math.c src/analysis_scenarios.c -o MuseumOptimizer.exe
.\MuseumOptimizer.exe
```

### C. Compile & Run the Automated C11 Test Suite (`MuseumTests.exe`)
```powershell
gcc -std=c11 -Wall -Wextra -pedantic -Iinclude tests/test_suite.c src/museum.c src/graph.c src/algorithms.c src/graph_dp.c src/backtracking_bb.c src/flow_string_math.c src/analysis_scenarios.c -o MuseumTests.exe
.\MuseumTests.exe
```

---

## 6. Time & Space Complexity Summary

| Algorithm | Best Case | Average Case | Worst Case | Space Complexity |
| :--- | :--- | :--- | :--- | :--- |
| **Merge Sort** | $\Omega(n \log n)$ | $\Theta(n \log n)$ | $O(n \log n)$ | $\Theta(n)$ |
| **Quick Sort** | $\Omega(n \log n)$ | $\Theta(n \log n)$ | $O(n^2)$ | $O(\log n)$ |
| **Binary Search (Iter/Rec)** | $\Omega(1)$ | $\Theta(\log n)$ | $O(\log n)$ | $O(1)$ / $O(\log n)$ |
| **Maximum Subarray (D&C)** | $\Omega(n \log n)$ | $\Theta(n \log n)$ | $O(n \log n)$ | $O(\log n)$ |
| **Fast Exponentiation** | $\Omega(1)$ | $\Theta(\log k)$ | $O(\log k)$ | $O(1)$ |
| **Celebrity Identification** | $\Omega(n)$ | $\Theta(n)$ | $O(n)$ | $O(1)$ |
| **Matrix Mult (Classical vs Strassen)** | $\Theta(n^3)$ / $\Theta(n^{\log_2 7})$ | $\Theta(n^3)$ / $\Theta(n^{2.807})$ | $O(n^3)$ / $O(n^{2.807})$ | $O(n^2)$ |
| **Activity Selection / Interval Part.** | $\Omega(n \log n)$ | $\Theta(n \log n)$ | $O(n \log n)$ | $O(n)$ |
| **Huffman Coding** | $\Omega(k \log k)$ | $\Theta(k \log k)$ | $O(k^2)$ (array scan) | $O(k)$ |
| **Dijkstra (Array Adjacency)** | $\Omega(V^2)$ | $\Theta(V^2 + E)$ | $O(V^2 + E)$ | $\Theta(V)$ |
| **Prim / Kruskal MST** | $\Omega(V^2)$ / $\Omega(E \log E)$ | $\Theta(V^2)$ / $\Theta(E \log E)$ | $O(V^2)$ / $O(E \log E)$ | $O(V)$ / $O(V + E)$ |
| **0/1 Knapsack (DP)** | $\Omega(nW)$ | $\Theta(nW)$ | $O(nW)$ | $\Theta(nW)$ |
| **Matrix-Chain / Optimal BST** | $\Omega(n^3)$ | $\Theta(n^3)$ | $O(n^3)$ | $\Theta(n^2)$ |
| **Longest Common Subsequence** | $\Omega(mn)$ | $\Theta(mn)$ | $O(mn)$ | $\Theta(mn)$ |
| **Bellman-Ford / Floyd-Warshall** | $\Omega(E)$ / $\Omega(V^3)$ | $\Theta(VE)$ / $\Theta(V^3)$ | $O(VE)$ / $O(V^3)$ | $\Theta(V)$ / $\Theta(V^2)$ |
| **Held-Karp Exact DP TSP** | $\Omega(n^2 2^n)$ | $\Theta(n^2 2^n)$ | $O(n^2 2^n)$ | $\Theta(n 2^n)$ |
| **N-Queens / Subset Sum / Knapsack B&B** | $\Omega(n)$ | Pruned exponential | $O(n!)$ / $O(2^n)$ | $O(n)$ to $O(2^n)$ |
| **Ford-Fulkerson (Edmonds-Karp)** | $\Omega(E)$ | $O(V E^2)$ | $O(V E^2)$ | $\Theta(V^2)$ |
| **Max Bipartite Matching** | $\Omega(V + E)$ | $O(VE)$ | $O(VE)$ | $O(V)$ |
| **Chinese Remainder Theorem** | $\Omega(k)$ | $\Theta(k \log M)$ | $O(k \log M)$ | $O(1)$ |
| **String Match (Naive / RK / FA / KMP)** | $\Omega(n)$ | $\Theta(n + m)$ | $O(nm)$ / $O(nm)$ / $\Theta(n)$ / $\Theta(n+m)$ | $O(1)$ to $O(m|\Sigma|)$ |

---

## 7. Known Limitations
- **Fixed Maximum Bounds**: Static capacity constants (`MAX_ROOMS = 20`, `MAX_EXHIBITS = 600`, `MAX_VISITORS = 200`) are used for deterministic memory safety without external dependencies.
- **Exact Exponential Solvers**: Held-Karp TSP ($\Theta(n^2 2^n)$) is bounded to $n \le 13$ rooms and N-Queens to $n \le 16$ to guarantee interactive sub-second response times in the console.
