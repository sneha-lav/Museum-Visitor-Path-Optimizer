#include "algorithms.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================================
 * BELLMAN-FORD SHORTEST PATH (Dynamic Programming Single-Source Shortest Path)
 * Time Complexity: Theta(V * E) | Space Complexity: Theta(V)
 * ========================================================================= */
int bellman_ford_shortest_path(const Graph *graph, int source, int destination) {
    int dist[GRAPH_MAX_ROOMS], parent[GRAPH_MAX_ROOMS];
    int i, e, n;
    if (!graph || source < 0 || destination < 0 ||
        source >= graph->vertex_count || destination >= graph->vertex_count) {
        puts("Invalid source or destination room for Bellman-Ford.");
        return GRAPH_INF;
    }
    n = graph->vertex_count;
    for (i = 0; i < n; ++i) {
        dist[i] = GRAPH_INF;
        parent[i] = -1;
    }
    dist[source] = 0;

    for (i = 1; i <= n - 1; ++i) {
        int updated = 0;
        for (e = 0; e < graph->edge_count; ++e) {
            int u = graph->edges[e].from;
            int v = graph->edges[e].to;
            int w = graph->edges[e].weight;
            if (dist[u] != GRAPH_INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                updated = 1;
            }
        }
        if (!updated) break;
    }

    /* Check for negative-weight cycles */
    for (e = 0; e < graph->edge_count; ++e) {
        int u = graph->edges[e].from;
        int v = graph->edges[e].to;
        int w = graph->edges[e].weight;
        if (dist[u] != GRAPH_INF && dist[u] + w < dist[v]) {
            puts("[Bellman-Ford] Warning: Negative-weight cycle detected!");
            return -GRAPH_INF;
        }
    }

    if (dist[destination] == GRAPH_INF) {
        puts("[Bellman-Ford] Destination room is unreachable.");
        return GRAPH_INF;
    }

    {
        int path[GRAPH_MAX_ROOMS], count = 0, curr;
        for (curr = destination; curr != -1 && count < GRAPH_MAX_ROOMS; curr = parent[curr]) {
            path[count++] = curr;
        }
        printf("\n[Bellman-Ford] Shortest route: ");
        for (i = count - 1; i >= 0; --i) {
            printf("Room %d%s", path[i], (i > 0) ? " -> " : "\n");
        }
        printf("Total distance: %d units (Complexity: O(V * E))\n", dist[destination]);
    }
    return dist[destination];
}

/* =========================================================================
 * FLOYD-WARSHALL ALL-PAIRS SHORTEST PATHS (Dynamic Programming)
 * Time Complexity: Theta(V^3) | Space Complexity: Theta(V^2)
 * ========================================================================= */
void floyd_warshall_all_pairs(const Graph *graph, int dist_out[][GRAPH_MAX_ROOMS]) {
    int i, j, k, n;
    if (!graph || !dist_out) return;
    n = graph->vertex_count;
    for (i = 0; i < n; ++i) {
        for (j = 0; j < n; ++j) {
            dist_out[i][j] = (i == j) ? 0 : GRAPH_INF;
        }
    }
    for (i = 0; i < graph->edge_count; ++i) {
        int u = graph->edges[i].from;
        int v = graph->edges[i].to;
        int w = graph->edges[i].weight;
        if (w < dist_out[u][v]) dist_out[u][v] = w;
    }
    for (k = 0; k < n; ++k) {
        for (i = 0; i < n; ++i) {
            for (j = 0; j < n; ++j) {
                if (dist_out[i][k] != GRAPH_INF && dist_out[k][j] != GRAPH_INF) {
                    if (dist_out[i][k] + dist_out[k][j] < dist_out[i][j]) {
                        dist_out[i][j] = dist_out[i][k] + dist_out[k][j];
                    }
                }
            }
        }
    }
}

/* =========================================================================
 * PRIM'S MINIMUM SPANNING TREE (Greedy Infrastructure Wiring)
 * Time Complexity: Theta(V^2) | Space Complexity: Theta(V)
 * ========================================================================= */
int prim_mst(const Graph *graph) {
    int key[GRAPH_MAX_ROOMS], parent[GRAPH_MAX_ROOMS], in_mst[GRAPH_MAX_ROOMS] = {0};
    int i, step, total_weight = 0, n;
    if (!graph || graph->vertex_count <= 0) return 0;
    n = graph->vertex_count;
    for (i = 0; i < n; ++i) {
        key[i] = GRAPH_INF;
        parent[i] = -1;
    }
    key[0] = 0;

    for (step = 0; step < n; ++step) {
        int u = -1, e;
        for (i = 0; i < n; ++i) {
            if (!in_mst[i] && (u == -1 || key[i] < key[u])) u = i;
        }
        if (u == -1 || key[u] == GRAPH_INF) break;
        in_mst[u] = 1;
        total_weight += key[u];

        for (e = graph->head[u]; e != -1; e = graph->edges[e].next) {
            int v = graph->edges[e].to;
            int w = graph->edges[e].weight;
            if (!in_mst[v] && w < key[v]) {
                key[v] = w;
                parent[v] = u;
            }
        }
    }

    puts("\n[Prim's MST] Minimum Spanning Security/Fiber Backbone:");
    for (i = 1; i < n; ++i) {
        if (parent[i] != -1) {
            printf("  Corridor Room %d <-> Room %d (cost %d)\n", parent[i], i, key[i]);
        }
    }
    printf("Total MST Infrastructure Cost (Prim): %d units\n", total_weight);
    return total_weight;
}

/* =========================================================================
 * KRUSKAL'S MINIMUM SPANNING TREE (Greedy + Disjoint Set Union)
 * Time Complexity: O(E log E) | Space Complexity: O(V + E)
 * ========================================================================= */
static int dsu_find(int parent[], int i) {
    while (parent[i] != i) {
        parent[i] = parent[parent[i]];
        i = parent[i];
    }
    return i;
}

static void dsu_union(int parent[], int rank_arr[], int x, int y) {
    int rx = dsu_find(parent, x);
    int ry = dsu_find(parent, y);
    if (rx == ry) return;
    if (rank_arr[rx] < rank_arr[ry]) parent[rx] = ry;
    else if (rank_arr[rx] > rank_arr[ry]) parent[ry] = rx;
    else {
        parent[ry] = rx;
        rank_arr[rx]++;
    }
}

int kruskal_mst(const Graph *graph) {
    Edge unique_edges[GRAPH_MAX_ROOMS * GRAPH_MAX_ROOMS];
    int parent[GRAPH_MAX_ROOMS], rank_arr[GRAPH_MAX_ROOMS] = {0};
    int e_count = 0, i, j, total_weight = 0, edges_used = 0;

    if (!graph || graph->vertex_count <= 0) return 0;
    for (i = 0; i < graph->edge_count; ++i) {
        if (graph->edges[i].from < graph->edges[i].to) {
            unique_edges[e_count++] = graph->edges[i];
        }
    }
    /* Sort edges by ascending weight */
    for (i = 0; i < e_count - 1; ++i) {
        for (j = 0; j < e_count - 1 - i; ++j) {
            if (unique_edges[j].weight > unique_edges[j + 1].weight) {
                Edge tmp = unique_edges[j];
                unique_edges[j] = unique_edges[j + 1];
                unique_edges[j + 1] = tmp;
            }
        }
    }
    for (i = 0; i < graph->vertex_count; ++i) parent[i] = i;

    puts("\n[Kruskal's MST] Minimum Spanning Security/Fiber Backbone:");
    for (i = 0; i < e_count && edges_used < graph->vertex_count - 1; ++i) {
        int u = unique_edges[i].from;
        int v = unique_edges[i].to;
        if (dsu_find(parent, u) != dsu_find(parent, v)) {
            dsu_union(parent, rank_arr, u, v);
            total_weight += unique_edges[i].weight;
            edges_used++;
            printf("  Corridor Room %d <-> Room %d (cost %d)\n", u, v, unique_edges[i].weight);
        }
    }
    printf("Total MST Infrastructure Cost (Kruskal): %d units\n", total_weight);
    return total_weight;
}

/* =========================================================================
 * ACTIVITY SELECTION & INTERVAL PARTITIONING (Greedy Tour Scheduling)
 * Time Complexity: O(n log n)
 * ========================================================================= */
int activity_selection_tours(const TourEvent tours[], int count, TourEvent selected_out[]) {
    TourEvent sorted[MAX_TOURS];
    int i, j, sel_count = 0, last_end = -1;
    if (!tours || count <= 0) return 0;
    if (count > MAX_TOURS) count = MAX_TOURS;
    memcpy(sorted, tours, (size_t)count * sizeof(TourEvent));

    /* Sort by earliest finish time */
    for (i = 0; i < count - 1; ++i) {
        for (j = 0; j < count - 1 - i; ++j) {
            if (sorted[j].end_time > sorted[j + 1].end_time) {
                TourEvent t = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = t;
            }
        }
    }
    for (i = 0; i < count; ++i) {
        if (sorted[i].start_time >= last_end) {
            if (selected_out) selected_out[sel_count] = sorted[i];
            sel_count++;
            last_end = sorted[i].end_time;
        }
    }
    return sel_count;
}

int interval_partitioning_tours(const TourEvent tours[], int count, int room_assigned_out[]) {
    TourEvent sorted[MAX_TOURS];
    int hall_end_time[MAX_TOURS];
    int num_halls = 0, i, j;
    if (!tours || count <= 0) return 0;
    if (count > MAX_TOURS) count = MAX_TOURS;
    memcpy(sorted, tours, (size_t)count * sizeof(TourEvent));

    /* Sort by earliest start time */
    for (i = 0; i < count - 1; ++i) {
        for (j = 0; j < count - 1 - i; ++j) {
            if (sorted[j].start_time > sorted[j + 1].start_time) {
                TourEvent t = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = t;
            }
        }
    }
    for (i = 0; i < count; ++i) {
        int placed = 0;
        for (j = 0; j < num_halls; ++j) {
            if (hall_end_time[j] <= sorted[i].start_time) {
                hall_end_time[j] = sorted[i].end_time;
                if (room_assigned_out) room_assigned_out[i] = j + 1;
                placed = 1;
                break;
            }
        }
        if (!placed) {
            hall_end_time[num_halls] = sorted[i].end_time;
            if (room_assigned_out) room_assigned_out[i] = num_halls + 1;
            num_halls++;
        }
    }
    return num_halls;
}

/* =========================================================================
 * HUFFMAN CODING (Greedy Prefix-Free Compression for Audio-Guide Transcripts)
 * Time Complexity: O(k log k) where k = alphabet size
 * ========================================================================= */
typedef struct {
    unsigned char ch;
    int freq;
    int left;
    int right;
    int used;
} HuffNode;

static void build_huff_codes(const HuffNode nodes[], int idx, char prefix[], int depth,
                             char codes[256][64], int code_len[256]) {
    if (idx < 0) return;
    if (nodes[idx].left == -1 && nodes[idx].right == -1) {
        if (depth == 0) {
            codes[nodes[idx].ch][0] = '0';
            codes[nodes[idx].ch][1] = '\0';
            code_len[nodes[idx].ch] = 1;
        } else {
            prefix[depth] = '\0';
            strcpy(codes[nodes[idx].ch], prefix);
            code_len[nodes[idx].ch] = depth;
        }
        return;
    }
    prefix[depth] = '0';
    build_huff_codes(nodes, nodes[idx].left, prefix, depth + 1, codes, code_len);
    prefix[depth] = '1';
    build_huff_codes(nodes, nodes[idx].right, prefix, depth + 1, codes, code_len);
}

void huffman_coding_demo(const char *text) {
    int freq[256] = {0};
    HuffNode nodes[512];
    char codes[256][64] = {{0}};
    int code_len[256] = {0};
    char prefix[64];
    int node_count = 0, active = 0, i, total_chars = 0, compressed_bits = 0, root = -1;

    if (!text || text[0] == '\0') return;
    for (i = 0; text[i] != '\0'; ++i) {
        freq[(unsigned char)text[i]]++;
        total_chars++;
    }
    for (i = 0; i < 256; ++i) {
        if (freq[i] > 0) {
            nodes[node_count++] = (HuffNode){(unsigned char)i, freq[i], -1, -1, 0};
            active++;
        }
    }
    while (active > 1) {
        int m1 = -1, m2 = -1;
        for (i = 0; i < node_count; ++i) {
            if (!nodes[i].used && (m1 == -1 || nodes[i].freq < nodes[m1].freq)) m1 = i;
        }
        nodes[m1].used = 1;
        for (i = 0; i < node_count; ++i) {
            if (!nodes[i].used && (m2 == -1 || nodes[i].freq < nodes[m2].freq)) m2 = i;
        }
        nodes[m2].used = 1;
        nodes[node_count++] = (HuffNode){0, nodes[m1].freq + nodes[m2].freq, m1, m2, 0};
        active--;
    }
    for (i = 0; i < node_count; ++i) {
        if (!nodes[i].used) {
            root = i;
            break;
        }
    }
    build_huff_codes(nodes, root, prefix, 0, codes, code_len);
    for (i = 0; i < 256; ++i) {
        if (freq[i] > 0) compressed_bits += freq[i] * code_len[i];
    }

    puts("\n[Huffman Coding] Audio-Guide Description Compression:");
    printf("  Original ASCII size : %d chars * 8 bits = %d bits\n", total_chars, total_chars * 8);
    printf("  Huffman encoded size: %d bits (Compression Savings: %.1f%%)\n",
           compressed_bits, 100.0 * (1.0 - (double)compressed_bits / (double)(total_chars * 8)));
    printf("  Sample prefix codes : ");
    {
        int shown = 0;
        for (i = 0; i < 256 && shown < 6; ++i) {
            if (freq[i] > 0 && i > 32) {
                printf("'%c'(%d)=%s  ", (char)i, freq[i], codes[i]);
                shown++;
            }
        }
        putchar('\n');
    }
}

/* =========================================================================
 * FRACTIONAL KNAPSACK (Greedy Upper-Bound / Modular Display Allocation)
 * Time Complexity: O(n log n)
 * ========================================================================= */
double fractional_knapsack_exhibits(const Exhibit exhibits[], int count, int capacity) {
    return fractional_knapsack_solve(exhibits, count, capacity, NULL, NULL, NULL, NULL);
}

double fractional_knapsack_solve(const Exhibit exhibits[], int count, int capacity,
                                 Exhibit sorted_out[], double fractions_out[], int *taken_count_out, double *space_used_out) {
    Exhibit sorted[MAX_EXHIBITS];
    int i, j, rem = capacity, taken = 0;
    double total_val = 0.0, used_space = 0.0;
    if (taken_count_out) *taken_count_out = 0;
    if (space_used_out) *space_used_out = 0.0;
    if (!exhibits || count <= 0 || capacity <= 0) return 0.0;
    if (count > MAX_EXHIBITS) count = MAX_EXHIBITS;
    memcpy(sorted, exhibits, (size_t)count * sizeof(Exhibit));

    /* Sort by descending value/space density */
    for (i = 0; i < count - 1; ++i) {
        for (j = 0; j < count - 1 - i; ++j) {
            double r1 = (double)sorted[j].visitor_interest / (double)sorted[j].space_required;
            double r2 = (double)sorted[j + 1].visitor_interest / (double)sorted[j + 1].space_required;
            if (r1 < r2) {
                Exhibit t = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = t;
            }
        }
    }
    for (i = 0; i < count && rem > 0; ++i) {
        if (sorted[i].space_required <= rem) {
            total_val += sorted[i].visitor_interest;
            used_space += sorted[i].space_required;
            rem -= sorted[i].space_required;
            if (sorted_out) sorted_out[taken] = sorted[i];
            if (fractions_out) fractions_out[taken] = 1.0;
            taken++;
        } else {
            double frac = (double)rem / (double)sorted[i].space_required;
            total_val += sorted[i].visitor_interest * frac;
            used_space += (double)rem;
            if (sorted_out) sorted_out[taken] = sorted[i];
            if (fractions_out) fractions_out[taken] = frac;
            taken++;
            rem = 0;
        }
    }
    if (taken_count_out) *taken_count_out = taken;
    if (space_used_out) *space_used_out = used_space;
    return total_val;
}

/* =========================================================================
 * MATRIX-CHAIN MULTIPLICATION (Dynamic Programming)
 * Time Complexity: Theta(n^3) | Space Complexity: Theta(n^2)
 * Models multi-stage room crowd transition / projection pipeline cost.
 * ========================================================================= */
int matrix_chain_order(const int dims[], int n) {
    int m[25][25] = {{0}};
    int len, i, j, k;
    if (!dims || n < 2 || n > 24) return 0;
    for (len = 2; len <= n; ++len) {
        for (i = 1; i <= n - len + 1; ++i) {
            j = i + len - 1;
            m[i][j] = GRAPH_INF;
            for (k = i; k <= j - 1; ++k) {
                int cost = m[i][k] + m[k + 1][j] + dims[i - 1] * dims[k] * dims[j];
                if (cost < m[i][j]) m[i][j] = cost;
            }
        }
    }
    return m[1][n];
}

/* =========================================================================
 * LONGEST COMMON SUBSEQUENCE (Dynamic Programming)
 * Time Complexity: Theta(m * n) | Space Complexity: Theta(m * n)
 * Compares two visitor walking itineraries to extract shared room sequence.
 * ========================================================================= */
int lcs_visitor_routes(const int routeA[], int lenA, const int routeB[], int lenB, int lcs_out[]) {
    int dp[30][30] = {{0}};
    int i, j, idx;
    if (!routeA || !routeB || lenA <= 0 || lenB <= 0 || lenA > 28 || lenB > 28) return 0;
    for (i = 1; i <= lenA; ++i) {
        for (j = 1; j <= lenB; ++j) {
            if (routeA[i - 1] == routeB[j - 1])
                dp[i][j] = dp[i - 1][j - 1] + 1;
            else
                dp[i][j] = (dp[i - 1][j] >= dp[i][j - 1]) ? dp[i - 1][j] : dp[i][j - 1];
        }
    }
    idx = dp[lenA][lenB];
    if (lcs_out) {
        int cur = idx - 1;
        i = lenA;
        j = lenB;
        while (i > 0 && j > 0) {
            if (routeA[i - 1] == routeB[j - 1]) {
                lcs_out[cur--] = routeA[i - 1];
                i--;
                j--;
            } else if (dp[i - 1][j] >= dp[i][j - 1]) {
                i--;
            } else {
                j--;
            }
        }
    }
    return idx;
}

/* =========================================================================
 * OPTIMAL BINARY SEARCH TREE (Dynamic Programming)
 * Time Complexity: Theta(n^3) | Space Complexity: Theta(n^2)
 * Minimizes expected lookup cost for kiosk exhibit queries by access frequency.
 * ========================================================================= */
double optimal_bst_exhibits(const Exhibit exhibits[], const double probabilities[], int count) {
    double cost[30][30] = {{0.0}};
    double weight[30][30] = {{0.0}};
    int i, j, r, len;
    (void)exhibits;
    if (!probabilities || count <= 0 || count > 25) return 0.0;
    for (i = 1; i <= count + 1; ++i) {
        cost[i][i - 1] = 0.0;
        weight[i][i - 1] = 0.0;
    }
    for (len = 1; len <= count; ++len) {
        for (i = 1; i <= count - len + 1; ++i) {
            j = i + len - 1;
            cost[i][j] = 1e18;
            weight[i][j] = weight[i][j - 1] + probabilities[j - 1];
            for (r = i; r <= j; ++r) {
                double c = cost[i][r - 1] + cost[r + 1][j] + weight[i][j];
                if (c < cost[i][j]) cost[i][j] = c;
            }
        }
    }
    return cost[1][count];
}

/* =========================================================================
 * TRAVELLING SALESPERSON PROBLEM - HELD-KARP EXACT DP SOLVER
 * Time Complexity: Theta(n^2 * 2^n) | Space Complexity: Theta(n * 2^n)
 * Computes optimal complete museum tour visiting every room and returning.
 * ========================================================================= */
int tsp_held_karp(const Graph *graph, int start_room, int tour_out[]) {
    int dist[GRAPH_MAX_ROOMS][GRAPH_MAX_ROOMS];
    int n, full_mask, mask, u, v, best_cost = GRAPH_INF, last_room = -1;
    int *dp, *parent;

    if (!graph || graph->vertex_count <= 0 || graph->vertex_count > 13) return GRAPH_INF;
    n = graph->vertex_count;
    if (start_room < 0 || start_room >= n) start_room = 0;

    /* Use all-pairs shortest path metric closure so curator can walk via corridors */
    floyd_warshall_all_pairs(graph, dist);
    full_mask = (1 << n) - 1;

    dp = (int *)malloc((size_t)(1 << n) * (size_t)n * sizeof(int));
    parent = (int *)malloc((size_t)(1 << n) * (size_t)n * sizeof(int));
    if (!dp || !parent) {
        free(dp);
        free(parent);
        return GRAPH_INF;
    }

    for (mask = 0; mask <= full_mask; ++mask) {
        for (u = 0; u < n; ++u) {
            dp[mask * n + u] = GRAPH_INF;
            parent[mask * n + u] = -1;
        }
    }
    dp[(1 << start_room) * n + start_room] = 0;

    for (mask = 1; mask <= full_mask; ++mask) {
        if (!(mask & (1 << start_room))) continue;
        for (u = 0; u < n; ++u) {
            int cur_cost = dp[mask * n + u];
            if (cur_cost == GRAPH_INF) continue;
            for (v = 0; v < n; ++v) {
                if (v == start_room) continue;
                if (!(mask & (1 << v)) && dist[u][v] < GRAPH_INF) {
                    int next_mask = mask | (1 << v);
                    int cand = cur_cost + dist[u][v];
                    if (cand < dp[next_mask * n + v]) {
                        dp[next_mask * n + v] = cand;
                        parent[next_mask * n + v] = u;
                    }
                }
            }
        }
    }

    for (u = 0; u < n; ++u) {
        if (u == start_room && n > 1) continue;
        if (dp[full_mask * n + u] < GRAPH_INF && dist[u][start_room] < GRAPH_INF) {
            int total = dp[full_mask * n + u] + dist[u][start_room];
            if (total < best_cost) {
                best_cost = total;
                last_room = u;
            }
        }
    }

    if (best_cost < GRAPH_INF && tour_out) {
        int cur_mask = full_mask;
        int cur_u = last_room;
        int idx = n - 1;
        tour_out[n] = start_room;
        while (cur_u != -1 && idx >= 0) {
            int prev_u = parent[cur_mask * n + cur_u];
            tour_out[idx--] = cur_u;
            cur_mask ^= (1 << cur_u);
            cur_u = prev_u;
        }
    }

    free(dp);
    free(parent);
    return best_cost;
}

/* =========================================================================
 * INTERACTIVE DEMONSTRATION FOR GREEDY & DYNAMIC PROGRAMMING
 * ========================================================================= */
void demo_greedy_and_dp(const Museum *museum) {
    Exhibit list[MAX_EXHIBITS];
    TourEvent sel_tours[MAX_TOURS];
    int hall_assign[MAX_TOURS];
    int fw_dist[GRAPH_MAX_ROOMS][GRAPH_MAX_ROOMS];
    int count, sel_count, halls, i, j, mcm_cost, lcs_len, tsp_cost;
    int dims[5] = {10, 30, 5, 60, 20};
    int routeA[6] = {0, 1, 2, 3, 4, 1};
    int routeB[6] = {0, 2, 1, 3, 0, 4};
    int lcs_seq[6];
    double probs[6] = {0.25, 0.20, 0.15, 0.15, 0.15, 0.10};
    int tsp_tour[GRAPH_MAX_ROOMS + 1];

    if (!museum) return;
    count = museum_get_all_exhibits(museum, list, MAX_EXHIBITS);

    puts("\n============================================================");
    puts("      GREEDY & DYNAMIC PROGRAMMING WORKBENCH");
    puts("============================================================");

    /* 1. Activity Selection & Interval Partitioning */
    sel_count = activity_selection_tours(museum->tours, museum->tour_count, sel_tours);
    halls = interval_partitioning_tours(museum->tours, museum->tour_count, hall_assign);
    printf("\n1) Greedy Tour Scheduling (%d total requested tours):\n", museum->tour_count);
    printf("   - Activity Selection (1 guide max non-overlapping tours): %d tours\n", sel_count);
    for (i = 0; i < sel_count; ++i) {
        printf("     * [%02d:%02d - %02d:%02d] %s (Room %d)\n",
               sel_tours[i].start_time / 60, sel_tours[i].start_time % 60,
               sel_tours[i].end_time / 60, sel_tours[i].end_time % 60,
               sel_tours[i].title, sel_tours[i].room_id);
    }
    printf("   - Interval Partitioning (min lecture halls for all tours): %d halls\n", halls);

    /* 2. Fractional vs 0/1 Knapsack */
    printf("\n2) Fractional Knapsack (Greedy) vs 0/1 Knapsack (DP) [Capacity = 25 units]:\n");
    printf("   - Fractional Knapsack Upper Bound: %.2f interest points\n",
           fractional_knapsack_exhibits(list, count, 25));
    knapsack_exhibits(list, count, 25);

    /* 3. Huffman Coding */
    huffman_coding_demo(list[0].description);

    /* 4. Prim & Kruskal MST */
    prim_mst(&museum->graph);
    kruskal_mst(&museum->graph);

    /* 5. Dijkstra, Bellman-Ford, Floyd-Warshall */
    dijkstra_shortest_path(&museum->graph, 0, museum->graph.vertex_count - 1);
    bellman_ford_shortest_path(&museum->graph, 0, museum->graph.vertex_count - 1);
    floyd_warshall_all_pairs(&museum->graph, fw_dist);
    puts("\n[Floyd-Warshall] All-Pairs Shortest Distance Matrix:");
    for (i = 0; i < museum->graph.vertex_count; ++i) {
        printf("  From R%d: ", i);
        for (j = 0; j < museum->graph.vertex_count; ++j) {
            if (fw_dist[i][j] >= GRAPH_INF) printf(" INF ");
            else printf("%4d ", fw_dist[i][j]);
        }
        putchar('\n');
    }

    /* 6. Matrix-Chain Multiplication, LCS, Optimal BST, TSP */
    mcm_cost = matrix_chain_order(dims, 4);
    printf("\n6) Matrix-Chain Multiplication (4 transition matrices 10x30, 30x5, 5x60, 60x20):\n");
    printf("   Minimum scalar multiplications: %d\n", mcm_cost);

    lcs_len = lcs_visitor_routes(routeA, 6, routeB, 6, lcs_seq);
    printf("\n7) Longest Common Subsequence (Visitor Route Similarity): length = %d | Rooms: ", lcs_len);
    for (i = 0; i < lcs_len; ++i) printf("R%d ", lcs_seq[i]);
    putchar('\n');

    printf("\n8) Optimal Binary Search Tree (Kiosk Exhibit Lookup Index):\n");
    printf("   Minimum expected comparisons per search: %.3f\n",
           optimal_bst_exhibits(list, probs, (count < 6) ? count : 6));

    tsp_cost = tsp_held_karp(&museum->graph, 0, tsp_tour);
    printf("\n9) Travelling Salesperson Problem (Held-Karp Exact DP Full-Museum Tour):\n");
    if (tsp_cost < GRAPH_INF) {
        printf("   Optimal Tour Distance: %d units | Route: ", tsp_cost);
        for (i = 0; i <= museum->graph.vertex_count; ++i) {
            printf("R%d%s", tsp_tour[i], (i < museum->graph.vertex_count) ? " -> " : "\n");
        }
    }
}
