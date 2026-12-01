#include "museum.h"
#include "algorithms.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int tests_run = 0;
static int tests_passed = 0;

#define CHECK(cond, msg) do { \
    tests_run++; \
    if (cond) { \
        tests_passed++; \
        printf("  [PASS] %s\n", msg); \
    } else { \
        printf("  [FAIL] %s (Line %d)\n", msg, __LINE__); \
    } \
} while (0)

static void test_sorting_and_searching(void) {
    Museum m;
    Exhibit list[MAX_EXHIBITS];
    int count, i, sorted_ok = 1;

    puts("\n--- 1. Testing Merge Sort, Quick Sort & Binary Search ---");
    museum_load_sample_data(&m);
    count = museum_get_all_exhibits(&m, list, MAX_EXHIBITS);
    CHECK(count == 8, "Loaded 8 sample exhibits across 5 rooms");

    merge_sort_exhibits(list, count);
    for (i = 0; i < count - 1; ++i) {
        if (list[i].visitor_interest < list[i + 1].visitor_interest) sorted_ok = 0;
    }
    CHECK(sorted_ok && list[0].visitor_interest == 100, "Merge Sort orders descending by visitor_interest");

    quick_sort_exhibits_by_id(list, count);
    sorted_ok = 1;
    for (i = 0; i < count - 1; ++i) {
        if (list[i].id > list[i + 1].id) sorted_ok = 0;
    }
    CHECK(sorted_ok && list[0].id == 1, "Quick Sort orders ascending by Exhibit ID");

    CHECK(binary_search_exhibit_iterative(list, count, 5) == 4, "Iterative Binary Search finds ID 5");
    CHECK(binary_search_exhibit_recursive(list, 0, count - 1, 5) == 4, "Recursive Binary Search finds ID 5");
    CHECK(binary_search_exhibit_iterative(list, count, 999) == -1, "Iterative Binary Search handles missing ID");
    CHECK(binary_search_exhibit_recursive(list, 0, count - 1, -5) == -1, "Recursive Binary Search handles negative ID");
}

static void test_divide_and_conquer(void) {
    int changes[10] = {-5, 12, 18, -4, 20, -15, 6, -10, 4, -2};
    SubarrayResult sub;
    int att[MAX_ROOMS][MAX_ROOMS] = {{0}};
    int A[MAX_ROOMS][MAX_ROOMS] = {{0}}, B[MAX_ROOMS][MAX_ROOMS] = {{0}};
    int C1[MAX_ROOMS][MAX_ROOMS] = {{0}}, C2[MAX_ROOMS][MAX_ROOMS] = {{0}};
    int i, j, match = 1;

    puts("\n--- 2. Testing Divide-and-Conquer Modules ---");
    sub = max_subarray_divide_conquer(changes, 0, 9);
    CHECK(sub.max_sum == 46 && sub.left_index == 1 && sub.right_index == 4,
          "Maximum Subarray D&C finds peak attendance surge [1..4] = 46");

    CHECK(fast_power_mod(3, 10, 100000) == 59049LL, "Fast Exponentiation computes 3^10 = 59049");
    CHECK(fast_power_mod(2, 0, 101) == 1LL, "Fast Exponentiation handles zero exponent");

    for (i = 0; i < 5; ++i) {
        if (i != 2) att[i][2] = 1;
    }
    CHECK(find_celebrity_exhibit(5, att) == 2, "Celebrity Discovery identifies universal hub gallery 2");
    att[2][0] = 1; /* Break celebrity condition */
    CHECK(find_celebrity_exhibit(5, att) == -1, "Celebrity Discovery returns -1 when no celebrity exists");

    for (i = 0; i < 4; ++i) {
        for (j = 0; j < 4; ++j) {
            A[i][j] = i + j + 1;
            B[i][j] = (i == j) ? 2 : 1;
        }
    }
    matrix_multiply_classical(4, A, B, C1);
    matrix_multiply_strassen(4, A, B, C2);
    for (i = 0; i < 4; ++i) {
        for (j = 0; j < 4; ++j) {
            if (C1[i][j] != C2[i][j]) match = 0;
        }
    }
    CHECK(match == 1, "Strassen Matrix Multiplication matches Classical Matrix Multiplication exactly");
}

static void test_graph_routing_and_mst(void) {
    Museum m;
    Graph disconnected;
    int fw[GRAPH_MAX_ROOMS][GRAPH_MAX_ROOMS];
    int tour[GRAPH_MAX_ROOMS + 1];
    int d_dijk, d_bf, mst_p, mst_k, tsp_cost;

    puts("\n--- 3. Testing Graph Routing, MST, TSP & Disconnected Edge Cases ---");
    museum_load_sample_data(&m);
    d_dijk = dijkstra_shortest_path(&m.graph, 0, 4);
    d_bf   = bellman_ford_shortest_path(&m.graph, 0, 4);
    floyd_warshall_all_pairs(&m.graph, fw);

    CHECK(d_dijk == 25, "Dijkstra shortest path from Room 0 to Room 4 is 25 units");
    CHECK(d_bf == 25, "Bellman-Ford shortest path from Room 0 to Room 4 is 25 units");
    CHECK(fw[0][4] == 25 && fw[1][4] == 15, "Floyd-Warshall all-pairs distances match single-source oracle");

    mst_p = prim_mst(&m.graph);
    mst_k = kruskal_mst(&m.graph);
    CHECK(mst_p == 29 && mst_p == mst_k, "Prim and Kruskal MST both yield minimum spanning weight 29");

    tsp_cost = tsp_held_karp(&m.graph, 0, tour);
    CHECK(tsp_cost == 53 && tour[0] == 0 && tour[5] == 0,
          "Held-Karp Exact DP TSP finds optimal closed tour of length 53");

    /* Edge Case: Disconnected Graph & Invalid Room IDs */
    graph_init(&disconnected, 4);
    graph_add_undirected_edge(&disconnected, 0, 1, 10);
    CHECK(dijkstra_shortest_path(&disconnected, 0, 3) == GRAPH_INF,
          "Dijkstra handles unreachable room in disconnected graph");
    CHECK(bellman_ford_shortest_path(&disconnected, 0, 3) == GRAPH_INF,
          "Bellman-Ford handles unreachable room in disconnected graph");
    CHECK(dijkstra_shortest_path(&m.graph, -1, 4) == GRAPH_INF,
          "Dijkstra rejects negative source room ID");
}

static void test_greedy_dp_backtracking_bb(void) {
    Museum m;
    Exhibit list[MAX_EXHIBITS];
    TourEvent sel[MAX_TOURS];
    int part[MAX_TOURS];
    int chosen[MAX_EXHIBITS];
    int board[8];
    int count, v_dp, v_bt, v_fifo, v_lifo, v_lc;
    double v_frac;
    int dims[5] = {10, 30, 5, 60, 20};
    int rA[5] = {0, 1, 2, 3, 4}, rB[5] = {0, 2, 3, 1, 4}, lcs_out[5];
    double probs[4] = {0.4, 0.3, 0.2, 0.1};

    puts("\n--- 4. Testing Greedy, DP, Backtracking & Branch-and-Bound ---");
    museum_load_sample_data(&m);
    count = museum_get_all_exhibits(&m, list, MAX_EXHIBITS);

    CHECK(activity_selection_tours(m.tours, m.tour_count, sel) == 4,
          "Activity Selection schedules 4 mutually compatible tours");
    CHECK(interval_partitioning_tours(m.tours, m.tour_count, part) == 3,
          "Interval Partitioning uses minimum 3 lecture halls for overlapping tours");

    v_frac = fractional_knapsack_exhibits(list, count, 25);
    v_dp   = knapsack_exhibits(list, count, 25);
    v_bt   = knapsack_backtracking(list, count, 25, chosen);
    v_fifo = knapsack_bb_fifo(list, count, 25);
    v_lifo = knapsack_bb_lifo(list, count, 25);
    v_lc   = knapsack_bb_least_cost(list, count, 25);

    CHECK(v_dp == 275, "0/1 Knapsack DP finds optimal interest score 275 at capacity 25");
    CHECK(v_bt == v_dp && v_fifo == v_dp && v_lifo == v_dp && v_lc == v_dp,
          "Backtracking, FIFO B&B, LIFO B&B and Least-Cost B&B all match 0/1 Knapsack DP (275)");
    CHECK(v_frac >= (double)v_dp, "Fractional Knapsack upper bound >= 0/1 Knapsack optimal value");

    CHECK(matrix_chain_order(dims, 4) == 8500, "Matrix-Chain Multiplication DP computes optimal cost 8500");
    CHECK(lcs_visitor_routes(rA, 5, rB, 5, lcs_out) == 4, "LCS DP finds common route subsequence of length 4");
    CHECK(optimal_bst_exhibits(list, probs, 4) > 1.79 && optimal_bst_exhibits(list, probs, 4) < 1.81,
          "Optimal BST computes minimum expected search cost 1.80");

    CHECK(solve_n_queens(4, board, 0) == 1, "N-Queens Backtracking solves 4x4 sensor placement");
    CHECK(solve_n_queens(3, board, 0) == 0, "N-Queens Backtracking correctly reports 3x3 is unsatisfiable");
    CHECK(subset_sum_exhibits(list, count, 25, chosen) == 1,
          "Subset Sum Backtracking finds exact exhibit combination summing to 25 space units");
}

static void test_flow_matching_crt_strings_io(void) {
    Museum m, m_csv;
    int match[MAX_ROOMS];
    long long rem[3] = {2, 3, 2}, mod[3] = {3, 5, 7};
    const char *txt = "Interactive heliocentric planetary orbital mechanics model";
    const char *pat = "planetary";

    puts("\n--- 5. Testing Network Flow, Bipartite Matching, CRT, String Matching & Persistence ---");
    museum_load_sample_data(&m);

    CHECK(ford_fulkerson_max_flow(&m.graph, 0, 4) == 80,
          "Ford-Fulkerson (Edmonds-Karp) computes max visitor flow = 80/hr from Room 0 to Room 4");
    CHECK(max_bipartite_matching_guides(&m, match) == 5,
          "Maximum Bipartite Matching assigns all 5 qualified tour guides to 5 rooms");
    CHECK(chinese_remainder_theorem(rem, mod, 3) == 23LL,
          "Chinese Remainder Theorem solves x = 2(mod 3), 3(mod 5), 2(mod 7) => 23");

    CHECK(string_match_naive(txt, pat) == 25, "Naive String Matching finds 'planetary' at index 25");
    CHECK(string_match_rabin_karp(txt, pat) == 25, "Rabin-Karp String Matching finds 'planetary' at index 25");
    CHECK(string_match_finite_automaton(txt, pat) == 25, "Finite-Automaton Matching finds 'planetary' at index 25");
    CHECK(string_match_kmp(txt, pat) == 25, "KMP String Matching finds 'planetary' at index 25");
    CHECK(string_match_kmp(txt, "nonexistent") == -1, "KMP String Matching returns -1 on non-matching pattern");

    CHECK(museum_load_from_csv(&m_csv, "data/sample_museum.csv") == 6,
          "CSV Loader parses 6 exhibits from data/sample_museum.csv");
    CHECK(museum_save_to_csv(&m, "data/exported_museum.csv") == 1,
          "CSV Exporter saves museum state to data/exported_museum.csv");
    CHECK(museum_export_report_json(&m, "data/museum_report.json") == 1,
          "JSON Exporter writes structured report to data/museum_report.json");
}

int main(void) {
    puts("======================================================================");
    puts("   MUSEUM OPTIMIZER AUTOMATED C11 UNIT & INTEGRATION TEST SUITE");
    puts("======================================================================");

    test_sorting_and_searching();
    test_divide_and_conquer();
    test_graph_routing_and_mst();
    test_greedy_dp_backtracking_bb();
    test_flow_matching_crt_strings_io();

    puts("\n======================================================================");
    printf("   TEST SUMMARY: %d / %d assertions passed.\n", tests_passed, tests_run);
    puts("======================================================================");

    return (tests_passed == tests_run) ? 0 : 1;
}
