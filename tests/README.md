# Automated & Manual Test Suite (`tests/test_suite.c`)

## 1. Automated C11 Unit & Integration Tests
Compile and run the full 43-assertion test suite from the project root:

```powershell
gcc -std=c11 -Wall -Wextra -pedantic -Iinclude tests/test_suite.c src/museum.c src/graph.c src/algorithms.c src/graph_dp.c src/backtracking_bb.c src/flow_string_math.c src/analysis_scenarios.c -o MuseumTests.exe
.\MuseumTests.exe
```

### What `test_suite.c` Verifies:
1. **Sorting & Searching**: Merge Sort descending by interest, Quick Sort ascending by ID, Iterative and Recursive Binary Search (including missing/negative ID edge cases).
2. **Divide & Conquer**: Maximum Subarray attendance surge (`[1..4] = 46`), Fast Modular Exponentiation (`3^10 = 59049`), Celebrity Hub Gallery discovery (`Room 2`), and Strassen vs Classical $4 \times 4$ Matrix Multiplication equivalence.
3. **Graph Routing, MST & TSP**: Dijkstra (`25`), Bellman-Ford (`25`), Floyd-Warshall all-pairs matrix, Prim (`29`) and Kruskal (`29`) MST equivalence, Held-Karp Exact DP TSP (`53`), plus disconnected graph and negative room ID handling.
4. **Greedy, DP, Backtracking & Branch-and-Bound**: Activity Selection (`4` tours), Interval Partitioning (`3` halls), Fractional Knapsack upper bound vs 0/1 Knapsack DP (`275`), Backtracking (`275`), FIFO B&B (`275`), LIFO B&B (`275`), Least-Cost B&B (`275`), Matrix-Chain Multiplication (`8500`), LCS (`4`), Optimal BST (`1.80`), N-Queens ($4 \times 4$ solvable, $3 \times 3$ unsolvable), and Subset Sum (`25`).
5. **Network Flow, Matching, CRT, Strings & File I/O**: Ford-Fulkerson max crowd flow (`80/hr`), Maximum Bipartite Matching (`5/5` guides to rooms), Chinese Remainder Theorem (`23 mod 105`), Naive / Rabin-Karp / Finite-Automaton / KMP string matching (`index 25`), and CSV/JSON persistence.
