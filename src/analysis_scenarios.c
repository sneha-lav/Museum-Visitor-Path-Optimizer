#include "algorithms.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* =========================================================================
 * THREE REALISTIC DEMONSTRATION SCENARIOS (Mandatory Brief Requirement)
 * 1. Scenario A: Normal Museum Operation (5 rooms, 8 exhibits, balanced corridors)
 * 2. Scenario B: Capacity / Constraint Shock (corridor closure + reduced gallery space)
 * 3. Scenario C: Large-Data Stress Case (12 rooms, 48 exhibits, dense routing graph)
 * ========================================================================= */
static void evaluate_scenario(const char *title, const Museum *museum, int knap_capacity) {
    Exhibit list[MAX_EXHIBITS];
    int chosen[MAX_EXHIBITS];
    int count = museum_get_all_exhibits(museum, list, MAX_EXHIBITS);
    int dst = museum->graph.vertex_count - 1;
    int d_dijk, d_bf, max_flow, mst_p, mst_k, dp_val, lc_val;
    double frac_val;

    printf("\n------------------------------------------------------------\n");
    printf(" %s\n", title);
    printf(" Rooms: %d | Exhibits: %d | Display Budget: %d space units\n",
           museum->room_count, count, knap_capacity);
    printf("------------------------------------------------------------\n");

    d_dijk = dijkstra_shortest_path(&museum->graph, 0, dst);
    d_bf   = bellman_ford_shortest_path(&museum->graph, 0, dst);
    max_flow = ford_fulkerson_max_flow(&museum->graph, 0, dst);
    mst_p  = prim_mst(&museum->graph);
    mst_k  = kruskal_mst(&museum->graph);
    frac_val = fractional_knapsack_exhibits(list, count, knap_capacity);
    dp_val = knapsack_exhibits(list, count, knap_capacity);
    lc_val = knapsack_bb_least_cost(list, (count > 24) ? 24 : count, knap_capacity);
    (void)chosen;

    printf("\n[Scenario Summary & Cross-Strategy Comparison]\n");
    printf("  * Shortest Path (R0 -> R%d) : Dijkstra = %d | Bellman-Ford = %d\n", dst, d_dijk, d_bf);
    printf("  * Infrastructure MST Cost   : Prim = %d | Kruskal = %d\n", mst_p, mst_k);
    printf("  * Max Visitor Crowd Flow    : %d visitors/hour (Ford-Fulkerson)\n", max_flow);
    printf("  * Exhibit Placement Value   : Fractional Greedy Upper Bound = %.2f | 0/1 DP Exact = %d | B&B = %d\n",
           frac_val, dp_val, lc_val);
}

void run_three_scenarios_comparison(void) {
    Museum m;
    puts("\n============================================================");
    puts("  THREE REALISTIC CULTURAL TECHNOLOGY SCENARIOS");
    puts("============================================================");

    museum_load_sample_data(&m);
    evaluate_scenario("SCENARIO 1: NORMAL OPERATION (Baseline Museum Layout)", &m, 25);

    museum_load_shock_scenario(&m);
    evaluate_scenario("SCENARIO 2: CAPACITY / CONSTRAINT SHOCK (Corridor Closure & Space Cut)", &m, 16);

    museum_load_stress_scenario(&m);
    evaluate_scenario("SCENARIO 3: LARGE-DATA STRESS CASE (12 Galleries, 48 Exhibits)", &m, 45);
}

/* =========================================================================
 * EMPIRICAL PERFORMANCE BENCHMARK RUNNER (clock() timing across sizes)
 * ========================================================================= */
void run_performance_benchmarks(void) {
    int sizes[3] = {100, 300, 600};
    int s, i, rep;
    clock_t t0, t1;

    puts("\n================================================================================");
    puts("                 EMPIRICAL PERFORMANCE & SCALABILITY BENCHMARKS");
    puts("================================================================================");
    puts("Note: Times measured via C11 clock() over repeated trials to avoid timer jitter.\n");

    printf("%-28s | %-10s | %-14s | %-20s\n",
           "Algorithm", "Input Size", "Time (ms)", "Theoretical Complexity");
    puts("--------------------------------------------------------------------------------");

    /* 1. Merge Sort vs Quick Sort */
    for (s = 0; s < 3; ++s) {
        int n = sizes[s];
        Exhibit *arr = (Exhibit *)malloc((size_t)n * sizeof(Exhibit));
        if (!arr) continue;

        t0 = clock();
        for (rep = 0; rep < 200; ++rep) {
            for (i = 0; i < n; ++i) {
                arr[i].id = n - i;
                arr[i].visitor_interest = (i * 37 + 13) % 100;
                arr[i].space_required = 5 + (i % 10);
            }
            merge_sort_exhibits(arr, n);
        }
        t1 = clock();
        printf("%-28s | N = %-6d | %10.3f ms | Theta(n log n) time, O(n) space\n",
               "Merge Sort (200x)", n, 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC);

        t0 = clock();
        for (rep = 0; rep < 200; ++rep) {
            for (i = 0; i < n; ++i) {
                arr[i].id = n - i;
                arr[i].visitor_interest = (i * 37 + 13) % 100;
                arr[i].space_required = 5 + (i % 10);
            }
            quick_sort_exhibits_by_interest(arr, n);
        }
        t1 = clock();
        printf("%-28s | N = %-6d | %10.3f ms | Avg Theta(n log n), Worst O(n^2)\n",
               "Quick Sort (200x)", n, 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC);
        free(arr);
    }

    /* 2. String Matching Benchmark (Naive vs Rabin-Karp vs Finite Automaton vs KMP) */
    {
        char text_buf[4096];
        const char *pat = "RenaissanceMasterpiece";
        int pos = 0;
        memset(text_buf, 'A', sizeof(text_buf) - 1);
        text_buf[sizeof(text_buf) - 1] = '\0';
        memcpy(text_buf + 3800, pat, strlen(pat));

        t0 = clock();
        for (rep = 0; rep < 2000; ++rep) pos ^= string_match_naive(text_buf, pat);
        t1 = clock();
        printf("%-28s | L = 4095   | %10.3f ms | O((n - m + 1) * m)\n",
               "Naive String Match (2000x)", 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC);

        t0 = clock();
        for (rep = 0; rep < 2000; ++rep) pos ^= string_match_rabin_karp(text_buf, pat);
        t1 = clock();
        printf("%-28s | L = 4095   | %10.3f ms | Avg Theta(n + m), Worst O(nm)\n",
               "Rabin-Karp Match (2000x)", 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC);

        t0 = clock();
        for (rep = 0; rep < 500; ++rep) pos ^= string_match_finite_automaton(text_buf, pat);
        t1 = clock();
        printf("%-28s | L = 4095   | %10.3f ms | O(m^3 |Sigma| + n)\n",
               "Finite Automaton (500x)", 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC);

        t0 = clock();
        for (rep = 0; rep < 2000; ++rep) pos ^= string_match_kmp(text_buf, pat);
        t1 = clock();
        printf("%-28s | L = 4095   | %10.3f ms | Theta(n + m) guaranteed\n",
               "KMP String Match (2000x)", 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC);
        if (pos == -999999) putchar('\n');
    }

    /* 3. Knapsack Solvers (Backtracking vs FIFO B&B vs LIFO B&B vs Least-Cost B&B) */
    {
        Museum m;
        Exhibit list[MAX_EXHIBITS];
        int count, acc = 0;
        museum_load_stress_scenario(&m);
        count = museum_get_all_exhibits(&m, list, 20);

        t0 = clock();
        for (rep = 0; rep < 500; ++rep) acc += knapsack_backtracking(list, count, 40, NULL);
        t1 = clock();
        printf("%-28s | N = 20,W=40| %10.3f ms | O(2^n) worst-case, bound pruned\n",
               "0/1 Knapsack Backtrack(500x)", 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC);

        t0 = clock();
        for (rep = 0; rep < 500; ++rep) acc += knapsack_bb_fifo(list, count, 40);
        t1 = clock();
        printf("%-28s | N = 20,W=40| %10.3f ms | O(2^n) worst-case, BFS queue\n",
               "0/1 Knapsack FIFO B&B (500x)", 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC);

        t0 = clock();
        for (rep = 0; rep < 500; ++rep) acc += knapsack_bb_lifo(list, count, 40);
        t1 = clock();
        printf("%-28s | N = 20,W=40| %10.3f ms | O(2^n) worst-case, DFS stack\n",
               "0/1 Knapsack LIFO B&B (500x)", 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC);

        t0 = clock();
        for (rep = 0; rep < 500; ++rep) acc += knapsack_bb_least_cost(list, count, 40);
        t1 = clock();
        printf("%-28s | N = 20,W=40| %10.3f ms | Best-first priority bound search\n",
               "0/1 Knapsack LC B&B (500x)", 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC);
        if (acc == -1) putchar('\n');
    }
    puts("================================================================================");
}

/* =========================================================================
 * RECURRENCE RELATIONS, P/NP CLASSIFICATION & REDUCTION REPORT
 * ========================================================================= */
void display_complexity_and_reduction_report(void) {
    puts("\n================================================================================");
    puts("  RECURRENCE SOLUTIONS, COMPLEXITY CLASSES (P/NP) & POLYNOMIAL REDUCTION");
    puts("================================================================================");
    puts("\n1. RECURRENCE RELATIONS & MASTER THEOREM SOLUTIONS:");
    puts("   - Binary Search       : T(n) = T(n/2) + Theta(1)      => a=1, b=2, f(n)=1 => Case 2: Theta(log n)");
    puts("   - Merge Sort          : T(n) = 2T(n/2) + Theta(n)     => a=2, b=2, f(n)=n => Case 2: Theta(n log n)");
    puts("   - Max Subarray (D&C)  : T(n) = 2T(n/2) + Theta(n)     => a=2, b=2, f(n)=n => Case 2: Theta(n log n)");
    puts("   - Strassen Matrix Mult: T(n) = 7T(n/2) + Theta(n^2)   => a=7, b=2, f(n)=n^2 => Case 1: Theta(n^log2(7))");
    puts("   - Fast Exponentiation : T(k) = T(k/2) + Theta(1)      => Theta(log k)");
    puts("   - Quick Sort (Worst)  : T(n) = T(n-1) + Theta(n)      => Master Theorem NOT applicable (unbalanced);");
    puts("                           Solved by substitution/iteration: sum_{i=1..n} i = Theta(n^2).");
    puts("   - Held-Karp TSP / B&B : T(n) = n * T(n-1) + O(1)      => Master Theorem NOT applicable (non-polynomial).");

    puts("\n2. COMPLEXITY CLASS CLASSIFICATION (P, NP, NP-Complete, NP-Hard):");
    puts("   - Class P (Polynomial Time):");
    puts("     * Shortest Path (Dijkstra, Bellman-Ford, Floyd-Warshall)");
    puts("     * Minimum Spanning Tree (Prim, Kruskal)");
    puts("     * Tour Scheduling (Activity Selection, Interval Partitioning)");
    puts("     * Maximum Crowd Flow (Ford-Fulkerson / Edmonds-Karp) & Bipartite Matching");
    puts("     * String Matching (Naive, Rabin-Karp, Finite Automaton, KMP)");
    puts("   - NP-Complete (Decision Versions):");
    puts("     * Exhibit Placement Decision (0/1 Knapsack: Is interest >= K within space <= W?)");
    puts("     * Exact Gallery Space Partition (Sum of Subsets: Does a subset sum to exactly S?)");
    puts("     * Full-Museum Tour Decision (TSP Decision: Is there a tour visiting all rooms of length <= L?)");
    puts("   - NP-Hard (Optimization Versions):");
    puts("     * Maximizing total visitor interest in 0/1 Exhibit Placement and minimizing TSP tour length.");

    puts("\n3. POLYNOMIAL-TIME REDUCTION MAPPING:");
    puts("   - Theorem: Subset-Sum <=_p 0/1 Exhibit Placement (Knapsack Decision):");
    puts("     Given a Subset-Sum instance (S = {s_1, ..., s_n}, target T), construct a Museum Exhibit");
    puts("     Placement instance in O(n) time by creating n exhibits where exhibit i has:");
    puts("       space_required(i) = s_i   and   visitor_interest(i) = s_i,");
    puts("     with gallery capacity W = T and target interest threshold K = T.");
    puts("     Then a subset of S sums to exactly T if and only if the museum can place exhibits");
    puts("     with total space <= T achieving total visitor interest >= T.");
    puts("   - Theorem: Hamiltonian Cycle <=_p Museum TSP Route Decision:");
    puts("     Given graph G=(V,E), assign corridor distance 1 if (u,v) in E and 2 otherwise;");
    puts("     a Hamiltonian cycle exists iff a museum TSP tour has total distance <= |V|.");

    puts("\n4. RECOMMENDED PRODUCTION STRATEGY:");
    puts("   - Use Dijkstra / Floyd-Warshall for real-time visitor routing.");
    puts("   - Use 0/1 Knapsack DP when gallery capacity W is moderate (W <= 10,000), and Least-Cost");
    puts("     Branch-and-Bound or Fractional Greedy approximation when weights are large/continuous.");
    puts("   - Use KMP for deterministic linear-time exhibit text search.");
}
