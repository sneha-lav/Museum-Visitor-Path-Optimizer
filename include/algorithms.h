#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "models.h"
#include "graph.h"
#include "museum.h"

/* =========================================================================
 * 1. SORTING, SEARCHING & DIVIDE-AND-CONQUER (algorithms.c)
 * ========================================================================= */
void merge_sort_exhibits(Exhibit exhibits[], int count);
void quick_sort_exhibits_by_id(Exhibit exhibits[], int count);
void quick_sort_exhibits_by_interest(Exhibit exhibits[], int count);
int binary_search_exhibit_iterative(const Exhibit sorted_by_id[], int count, int target_id);
int binary_search_exhibit_recursive(const Exhibit sorted_by_id[], int left, int right, int target_id);

/* Maximum Subarray (Divide-and-Conquer O(n log n)) for peak visitor attendance surge */
typedef struct {
    int left_index;
    int right_index;
    int max_sum;
} SubarrayResult;
SubarrayResult max_subarray_divide_conquer(const int changes[], int left, int right);

/* Fast Exponentiation O(log exp) (modular and integer powering) */
long long fast_power_mod(long long base, long long exp, long long mod);

/* Celebrity Discovery Problem O(n) (Hub Exhibit / Universal Focal Landmark discovery) */
int find_celebrity_exhibit(int n, int attention_matrix[][MAX_ROOMS]);

/* Classical vs Strassen Matrix Multiplication (2^k x 2^k room transition matrices) */
void matrix_multiply_classical(int n, int A[][MAX_ROOMS], int B[][MAX_ROOMS], int C[][MAX_ROOMS]);
void matrix_multiply_strassen(int n, int A[][MAX_ROOMS], int B[][MAX_ROOMS], int C[][MAX_ROOMS]);
void demo_divide_and_conquer(const Museum *museum);

/* =========================================================================
 * 2. GREEDY, ROUTING, SPANNING TREES & DYNAMIC PROGRAMMING (algorithms.c & graph_dp.c)
 * ========================================================================= */
int dijkstra_shortest_path(const Graph *graph, int source, int destination);
int dijkstra_get_path(const Graph *graph, int source, int destination, int path_out[], int *path_len_out);
int bellman_ford_shortest_path(const Graph *graph, int source, int destination);
void floyd_warshall_all_pairs(const Graph *graph, int dist_out[][GRAPH_MAX_ROOMS]);
int prim_mst(const Graph *graph);
int kruskal_mst(const Graph *graph);

/* Scheduling & Compression (Greedy) */
int activity_selection_tours(const TourEvent tours[], int count, TourEvent selected_out[]);
int interval_partitioning_tours(const TourEvent tours[], int count, int room_assigned_out[]);
void huffman_coding_demo(const char *text);

/* Knapsack & Dynamic Programming */
int knapsack_exhibits(const Exhibit exhibits[], int count, int capacity);
int knapsack_dp_solve(const Exhibit exhibits[], int count, int capacity, int chosen_out[], int *space_used_out);
double fractional_knapsack_exhibits(const Exhibit exhibits[], int count, int capacity);
double fractional_knapsack_solve(const Exhibit exhibits[], int count, int capacity,
                                 Exhibit sorted_out[], double fractions_out[], int *taken_count_out, double *space_used_out);
int matrix_chain_order(const int dims[], int n);
int lcs_visitor_routes(const int routeA[], int lenA, const int routeB[], int lenB, int lcs_out[]);
double optimal_bst_exhibits(const Exhibit exhibits[], const double probabilities[], int count);
int tsp_held_karp(const Graph *graph, int start_room, int tour_out[]);
void demo_greedy_and_dp(const Museum *museum);

/* =========================================================================
 * 3. BACKTRACKING & BRANCH-AND-BOUND (backtracking_bb.c)
 * ========================================================================= */
int solve_n_queens(int n, int board_out[], int print_board);
int subset_sum_exhibits(const Exhibit exhibits[], int count, int target_space, int chosen_out[]);
int knapsack_backtracking(const Exhibit exhibits[], int count, int capacity, int chosen_out[]);
int knapsack_bb_fifo(const Exhibit exhibits[], int count, int capacity);
int knapsack_bb_lifo(const Exhibit exhibits[], int count, int capacity);
int knapsack_bb_least_cost(const Exhibit exhibits[], int count, int capacity);
int knapsack_bb_fifo_solve(const Exhibit exhibits[], int count, int capacity, int chosen_out[], int *nodes_out);
int knapsack_bb_lifo_solve(const Exhibit exhibits[], int count, int capacity, int chosen_out[], int *nodes_out);
int knapsack_bb_least_cost_solve(const Exhibit exhibits[], int count, int capacity, int chosen_out[], int *nodes_out);
void demo_backtracking_and_bb(const Museum *museum);

/* =========================================================================
 * 4. NETWORK FLOW, BIPARTITE MATCHING, CRT & STRING MATCHING (flow_string_math.c)
 * ========================================================================= */
int ford_fulkerson_max_flow(const Graph *graph, int source, int sink);
int max_bipartite_matching_guides(const Museum *museum, int match_room_to_guide[]);
long long chinese_remainder_theorem(const long long remainders[], const long long moduli[], int k);

int string_match_naive(const char *text, const char *pattern);
int string_match_rabin_karp(const char *text, const char *pattern);
int string_match_finite_automaton(const char *text, const char *pattern);
int string_match_kmp(const char *text, const char *pattern);
void demo_flow_string_math(const Museum *museum, const char *search_query);

/* =========================================================================
 * 5. SCENARIOS, BENCHMARKS & COMPLEXITY ANALYSIS (analysis_scenarios.c)
 * ========================================================================= */
void run_three_scenarios_comparison(void);
void run_performance_benchmarks(void);
void display_complexity_and_reduction_report(void);

#endif
