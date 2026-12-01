#include "algorithms.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================================
 * DIJKSTRA'S SHORTEST PATH (Greedy Non-Negative Shortest Path)
 * Time Complexity: O(V^2 + E) with array scan | Space Complexity: O(V)
 * ========================================================================= */
int dijkstra_shortest_path(const Graph *graph, int source, int destination) {
    int dist[GRAPH_MAX_ROOMS], parent[GRAPH_MAX_ROOMS], used[GRAPH_MAX_ROOMS] = {0};
    int i, step;
    if (!graph || source < 0 || destination < 0 ||
        source >= graph->vertex_count || destination >= graph->vertex_count) {
        if (graph && graph->vertex_count > 0) {
            printf("Invalid room ID. Valid IDs are 0 to %d.\n", graph->vertex_count - 1);
        } else {
            puts("Graph is empty.");
        }
        return GRAPH_INF;
    }
    for (i = 0; i < graph->vertex_count; ++i) {
        dist[i] = GRAPH_INF;
        parent[i] = -1;
    }
    dist[source] = 0;

    for (step = 0; step < graph->vertex_count; ++step) {
        int u = -1, edge;
        for (i = 0; i < graph->vertex_count; ++i) {
            if (!used[i] && (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }
        if (u == -1 || dist[u] == GRAPH_INF) break;
        used[u] = 1;

        for (edge = graph->head[u]; edge != -1; edge = graph->edges[edge].next) {
            int v = graph->edges[edge].to;
            int w = graph->edges[edge].weight;
            if (w >= 0 && !used[v] && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
            }
        }
    }

    if (dist[destination] == GRAPH_INF) {
        puts("No route exists between those rooms.");
        return GRAPH_INF;
    }

    {
        int path[GRAPH_MAX_ROOMS], count = 0, v;
        for (v = destination; v != -1 && count < GRAPH_MAX_ROOMS; v = parent[v]) {
            path[count++] = v;
        }
        printf("\n[Dijkstra] Shortest route: ");
        for (i = count - 1; i >= 0; --i) {
            printf("Room %d", path[i]);
            if (i > 0) printf(" -> ");
        }
    }
    printf("\nTotal distance: %d units\n", dist[destination]);
    puts("Time complexity: Theta(V^2) array-based / O((V + E) log V) binary heap; Space: Theta(V).");
    return dist[destination];
}

int dijkstra_get_path(const Graph *graph, int source, int destination, int path_out[], int *path_len_out) {
    int dist[GRAPH_MAX_ROOMS], parent[GRAPH_MAX_ROOMS], used[GRAPH_MAX_ROOMS] = {0};
    int rev[GRAPH_MAX_ROOMS];
    int i, step, count = 0, v;
    if (path_len_out) *path_len_out = 0;
    if (!graph || source < 0 || destination < 0 ||
        source >= graph->vertex_count || destination >= graph->vertex_count) {
        return GRAPH_INF;
    }
    for (i = 0; i < graph->vertex_count; ++i) {
        dist[i] = GRAPH_INF;
        parent[i] = -1;
    }
    dist[source] = 0;

    for (step = 0; step < graph->vertex_count; ++step) {
        int u = -1, edge;
        for (i = 0; i < graph->vertex_count; ++i) {
            if (!used[i] && (u == -1 || dist[i] < dist[u])) u = i;
        }
        if (u == -1 || dist[u] == GRAPH_INF) break;
        used[u] = 1;
        for (edge = graph->head[u]; edge != -1; edge = graph->edges[edge].next) {
            int nxt = graph->edges[edge].to;
            int w = graph->edges[edge].weight;
            if (w >= 0 && !used[nxt] && dist[u] + w < dist[nxt]) {
                dist[nxt] = dist[u] + w;
                parent[nxt] = u;
            }
        }
    }
    if (dist[destination] == GRAPH_INF) return GRAPH_INF;
    for (v = destination; v != -1 && count < GRAPH_MAX_ROOMS; v = parent[v]) {
        rev[count++] = v;
    }
    if (path_out) {
        for (i = 0; i < count; ++i) path_out[i] = rev[count - 1 - i];
    }
    if (path_len_out) *path_len_out = count;
    return dist[destination];
}

/* =========================================================================
 * MERGE SORT (Divide & Conquer) - Descending by visitor_interest
 * Recurrence: T(n) = 2T(n/2) + Theta(n) => Theta(n log n) via Master Theorem Case 2
 * ========================================================================= */
static void merge_sort_range(Exhibit a[], Exhibit temp[], int left, int right) {
    int mid, i, j, k;
    if (left >= right) return;
    mid = left + (right - left) / 2;
    merge_sort_range(a, temp, left, mid);
    merge_sort_range(a, temp, mid + 1, right);
    i = left;
    j = mid + 1;
    k = left;
    while (i <= mid && j <= right) {
        temp[k++] = (a[i].visitor_interest >= a[j].visitor_interest) ? a[i++] : a[j++];
    }
    while (i <= mid) temp[k++] = a[i++];
    while (j <= right) temp[k++] = a[j++];
    for (i = left; i <= right; ++i) a[i] = temp[i];
}

void merge_sort_exhibits(Exhibit exhibits[], int count) {
    Exhibit *temp;
    if (!exhibits || count <= 1) return;
    temp = (Exhibit *)malloc((size_t)count * sizeof(Exhibit));
    if (!temp) {
        puts("Not enough memory to sort exhibits.");
        return;
    }
    merge_sort_range(exhibits, temp, 0, count - 1);
    free(temp);
}

/* =========================================================================
 * QUICK SORT (Divide & Conquer) - By ID (ascending) and by Interest (descending)
 * Best/Average: Theta(n log n), Worst: O(n^2), Space: O(log n) stack
 * ========================================================================= */
static void swap_exhibits(Exhibit *a, Exhibit *b) {
    Exhibit t = *a;
    *a = *b;
    *b = t;
}

static int partition_by_id(Exhibit a[], int low, int high) {
    int pivot = a[high].id;
    int i = low - 1, j;
    for (j = low; j < high; ++j) {
        if (a[j].id <= pivot) {
            ++i;
            swap_exhibits(&a[i], &a[j]);
        }
    }
    swap_exhibits(&a[i + 1], &a[high]);
    return i + 1;
}

static void quick_sort_id_rec(Exhibit a[], int low, int high) {
    if (low < high) {
        int p = partition_by_id(a, low, high);
        quick_sort_id_rec(a, low, p - 1);
        quick_sort_id_rec(a, p + 1, high);
    }
}

void quick_sort_exhibits_by_id(Exhibit exhibits[], int count) {
    if (!exhibits || count <= 1) return;
    quick_sort_id_rec(exhibits, 0, count - 1);
}

static int partition_by_interest(Exhibit a[], int low, int high) {
    int pivot = a[high].visitor_interest;
    int i = low - 1, j;
    for (j = low; j < high; ++j) {
        if (a[j].visitor_interest >= pivot) {
            ++i;
            swap_exhibits(&a[i], &a[j]);
        }
    }
    swap_exhibits(&a[i + 1], &a[high]);
    return i + 1;
}

static void quick_sort_interest_rec(Exhibit a[], int low, int high) {
    if (low < high) {
        int p = partition_by_interest(a, low, high);
        quick_sort_interest_rec(a, low, p - 1);
        quick_sort_interest_rec(a, p + 1, high);
    }
}

void quick_sort_exhibits_by_interest(Exhibit exhibits[], int count) {
    if (!exhibits || count <= 1) return;
    quick_sort_interest_rec(exhibits, 0, count - 1);
}

/* =========================================================================
 * BINARY SEARCH (Iterative and Recursive) on ID-sorted Exhibits
 * Recurrence: T(n) = T(n/2) + Theta(1) => Theta(log n)
 * ========================================================================= */
int binary_search_exhibit_iterative(const Exhibit sorted_by_id[], int count, int target_id) {
    int left = 0, right = count - 1;
    if (!sorted_by_id || count <= 0) return -1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (sorted_by_id[mid].id == target_id) return mid;
        if (sorted_by_id[mid].id < target_id) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

int binary_search_exhibit_recursive(const Exhibit sorted_by_id[], int left, int right, int target_id) {
    int mid;
    if (!sorted_by_id || left > right) return -1;
    mid = left + (right - left) / 2;
    if (sorted_by_id[mid].id == target_id) return mid;
    if (sorted_by_id[mid].id < target_id) {
        return binary_search_exhibit_recursive(sorted_by_id, mid + 1, right, target_id);
    }
    return binary_search_exhibit_recursive(sorted_by_id, left, mid - 1, target_id);
}

/* =========================================================================
 * MAXIMUM SUBARRAY (Divide & Conquer)
 * Models multi-day net visitor attendance surge window.
 * Recurrence: T(n) = 2T(n/2) + Theta(n) => Theta(n log n)
 * ========================================================================= */
static SubarrayResult max_crossing_subarray(const int changes[], int left, int mid, int right) {
    int left_sum = -1000000000, sum = 0, max_left = mid, i;
    int right_sum = -1000000000, max_right = mid + 1;
    SubarrayResult res;

    for (i = mid; i >= left; --i) {
        sum += changes[i];
        if (sum > left_sum) {
            left_sum = sum;
            max_left = i;
        }
    }
    sum = 0;
    for (i = mid + 1; i <= right; ++i) {
        sum += changes[i];
        if (sum > right_sum) {
            right_sum = sum;
            max_right = i;
        }
    }
    res.left_index = max_left;
    res.right_index = max_right;
    res.max_sum = left_sum + right_sum;
    return res;
}

SubarrayResult max_subarray_divide_conquer(const int changes[], int left, int right) {
    SubarrayResult base = {0, 0, 0};
    if (!changes || left > right) return base;
    if (left == right) {
        base.left_index = left;
        base.right_index = right;
        base.max_sum = changes[left];
        return base;
    } else {
        int mid = left + (right - left) / 2;
        SubarrayResult left_res = max_subarray_divide_conquer(changes, left, mid);
        SubarrayResult right_res = max_subarray_divide_conquer(changes, mid + 1, right);
        SubarrayResult cross_res = max_crossing_subarray(changes, left, mid, right);
        if (left_res.max_sum >= right_res.max_sum && left_res.max_sum >= cross_res.max_sum)
            return left_res;
        else if (right_res.max_sum >= left_res.max_sum && right_res.max_sum >= cross_res.max_sum)
            return right_res;
        else
            return cross_res;
    }
}

/* =========================================================================
 * FAST EXPONENTIATION (Divide & Conquer Powering)
 * Recurrence: T(k) = T(k/2) + Theta(1) => Theta(log k)
 * Used for modular ticket authentication codes & compounding visitor growth.
 * ========================================================================= */
long long fast_power_mod(long long base, long long exp, long long mod) {
    long long result = 1;
    if (mod <= 0) return 0;
    base %= mod;
    if (base < 0) base += mod;
    while (exp > 0) {
        if (exp & 1LL) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

/* =========================================================================
 * CELEBRITY DISCOVERY PROBLEM (O(n) Elimination)
 * Domain meaning: A "Flagship/Hub Gallery" that every other gallery's signage
 * directs visitors toward (everyone "knows" it), while the flagship gallery
 * itself has no outbound redirection signage (it "knows" no other gallery).
 * ========================================================================= */
int find_celebrity_exhibit(int n, int attention_matrix[][MAX_ROOMS]) {
    int candidate = 0, i;
    if (n <= 0 || n > MAX_ROOMS || !attention_matrix) return -1;
    for (i = 1; i < n; ++i) {
        if (attention_matrix[candidate][i] == 1) {
            /* candidate directs to i, so candidate cannot be the sink celebrity */
            candidate = i;
        }
    }
    for (i = 0; i < n; ++i) {
        if (i != candidate) {
            if (attention_matrix[candidate][i] == 1 || attention_matrix[i][candidate] == 0) {
                return -1;
            }
        }
    }
    return candidate;
}

/* =========================================================================
 * CLASSICAL vs STRASSEN MATRIX MULTIPLICATION
 * Classical: Theta(n^3) | Strassen: T(n) = 7T(n/2) + Theta(n^2) => Theta(n^log2(7)) ~ O(n^2.807)
 * Applied to multi-step visitor transition counts across rooms.
 * ========================================================================= */
void matrix_multiply_classical(int n, int A[][MAX_ROOMS], int B[][MAX_ROOMS], int C[][MAX_ROOMS]) {
    int i, j, k;
    for (i = 0; i < n; ++i) {
        for (j = 0; j < n; ++j) {
            int sum = 0;
            for (k = 0; k < n; ++k) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;
        }
    }
}

static void strassen_rec(int n, int A[][MAX_ROOMS], int B[][MAX_ROOMS], int C[][MAX_ROOMS]) {
    int half, i, j;
    int A11[MAX_ROOMS][MAX_ROOMS] = {{0}}, A12[MAX_ROOMS][MAX_ROOMS] = {{0}};
    int A21[MAX_ROOMS][MAX_ROOMS] = {{0}}, A22[MAX_ROOMS][MAX_ROOMS] = {{0}};
    int B11[MAX_ROOMS][MAX_ROOMS] = {{0}}, B12[MAX_ROOMS][MAX_ROOMS] = {{0}};
    int B21[MAX_ROOMS][MAX_ROOMS] = {{0}}, B22[MAX_ROOMS][MAX_ROOMS] = {{0}};
    int M1[MAX_ROOMS][MAX_ROOMS] = {{0}}, M2[MAX_ROOMS][MAX_ROOMS] = {{0}};
    int M3[MAX_ROOMS][MAX_ROOMS] = {{0}}, M4[MAX_ROOMS][MAX_ROOMS] = {{0}};
    int M5[MAX_ROOMS][MAX_ROOMS] = {{0}}, M6[MAX_ROOMS][MAX_ROOMS] = {{0}};
    int M7[MAX_ROOMS][MAX_ROOMS] = {{0}};
    int T1[MAX_ROOMS][MAX_ROOMS] = {{0}}, T2[MAX_ROOMS][MAX_ROOMS] = {{0}};

    if (n <= 1) {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }
    half = n / 2;
    for (i = 0; i < half; ++i) {
        for (j = 0; j < half; ++j) {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + half];
            A21[i][j] = A[i + half][j];
            A22[i][j] = A[i + half][j + half];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + half];
            B21[i][j] = B[i + half][j];
            B22[i][j] = B[i + half][j + half];
        }
    }

    /* M1 = (A11 + A22)(B11 + B22) */
    for (i = 0; i < half; ++i)
        for (j = 0; j < half; ++j) {
            T1[i][j] = A11[i][j] + A22[i][j];
            T2[i][j] = B11[i][j] + B22[i][j];
        }
    strassen_rec(half, T1, T2, M1);

    /* M2 = (A21 + A22)B11 */
    for (i = 0; i < half; ++i)
        for (j = 0; j < half; ++j)
            T1[i][j] = A21[i][j] + A22[i][j];
    strassen_rec(half, T1, B11, M2);

    /* M3 = A11(B12 - B22) */
    for (i = 0; i < half; ++i)
        for (j = 0; j < half; ++j)
            T2[i][j] = B12[i][j] - B22[i][j];
    strassen_rec(half, A11, T2, M3);

    /* M4 = A22(B21 - B11) */
    for (i = 0; i < half; ++i)
        for (j = 0; j < half; ++j)
            T2[i][j] = B21[i][j] - B11[i][j];
    strassen_rec(half, A22, T2, M4);

    /* M5 = (A11 + A12)B22 */
    for (i = 0; i < half; ++i)
        for (j = 0; j < half; ++j)
            T1[i][j] = A11[i][j] + A12[i][j];
    strassen_rec(half, T1, B22, M5);

    /* M6 = (A21 - A11)(B11 + B12) */
    for (i = 0; i < half; ++i)
        for (j = 0; j < half; ++j) {
            T1[i][j] = A21[i][j] - A11[i][j];
            T2[i][j] = B11[i][j] + B12[i][j];
        }
    strassen_rec(half, T1, T2, M6);

    /* M7 = (A12 - A22)(B21 + B22) */
    for (i = 0; i < half; ++i)
        for (j = 0; j < half; ++j) {
            T1[i][j] = A12[i][j] - A22[i][j];
            T2[i][j] = B21[i][j] + B22[i][j];
        }
    strassen_rec(half, T1, T2, M7);

    /* Combine quadrants into C */
    for (i = 0; i < half; ++i) {
        for (j = 0; j < half; ++j) {
            C[i][j] = M1[i][j] + M4[i][j] - M5[i][j] + M7[i][j];
            C[i][j + half] = M3[i][j] + M5[i][j];
            C[i + half][j] = M2[i][j] + M4[i][j];
            C[i + half][j + half] = M1[i][j] - M2[i][j] + M3[i][j] + M6[i][j];
        }
    }
}

void matrix_multiply_strassen(int n, int A[][MAX_ROOMS], int B[][MAX_ROOMS], int C[][MAX_ROOMS]) {
    int pow2 = 1, i, j;
    int Apad[MAX_ROOMS][MAX_ROOMS] = {{0}};
    int Bpad[MAX_ROOMS][MAX_ROOMS] = {{0}};
    int Cpad[MAX_ROOMS][MAX_ROOMS] = {{0}};
    if (n <= 0 || n > MAX_ROOMS) return;
    while (pow2 < n && pow2 * 2 <= MAX_ROOMS) pow2 *= 2;
    if (pow2 > MAX_ROOMS || pow2 < n) {
        matrix_multiply_classical(n, A, B, C);
        return;
    }
    for (i = 0; i < n; ++i) {
        for (j = 0; j < n; ++j) {
            Apad[i][j] = A[i][j];
            Bpad[i][j] = B[i][j];
        }
    }
    strassen_rec(pow2, Apad, Bpad, Cpad);
    for (i = 0; i < n; ++i) {
        for (j = 0; j < n; ++j) {
            C[i][j] = Cpad[i][j];
        }
    }
}

/* =========================================================================
 * 0/1 KNAPSACK (Dynamic Programming)
 * Time Complexity: Theta(n * W) | Space Complexity: Theta(n * W)
 * ========================================================================= */
int knapsack_exhibits(const Exhibit exhibits[], int count, int capacity) {
    int i, w, best_score;
    int *dp;
    int width = capacity + 1;
    if (!exhibits || count <= 0 || capacity < 0 || capacity > 10000) {
        puts("Invalid exhibit list or capacity.");
        return 0;
    }
    dp = (int *)calloc((size_t)(count + 1) * (size_t)width, sizeof(int));
    if (!dp) {
        puts("Not enough memory for Knapsack table.");
        return 0;
    }

    for (i = 1; i <= count; ++i) {
        int space = exhibits[i - 1].space_required;
        int value = exhibits[i - 1].visitor_interest;
        for (w = 0; w <= capacity; ++w) {
            int *cell = &dp[i * width + w];
            *cell = dp[(i - 1) * width + w];
            if (space > 0 && space <= w) {
                int candidate = value + dp[(i - 1) * width + (w - space)];
                if (candidate > *cell) *cell = candidate;
            }
        }
    }

    best_score = dp[count * width + capacity];
    printf("\n[0/1 Knapsack DP] Maximum total visitor-interest score: %d (Capacity: %d)\n",
           best_score, capacity);
    puts("Selected exhibits:");
    w = capacity;
    for (i = count; i > 0; --i) {
        if (dp[i * width + w] != dp[(i - 1) * width + w]) {
            const Exhibit *e = &exhibits[i - 1];
            printf("  - [ID %d] %s (space %d, interest %d)\n",
                   e->id, e->name, e->space_required, e->visitor_interest);
            w -= e->space_required;
        }
    }
    puts("Time complexity: Theta(n * capacity); Space complexity: Theta(n * capacity).");
    free(dp);
    return best_score;
}

int knapsack_dp_solve(const Exhibit exhibits[], int count, int capacity, int chosen_out[], int *space_used_out) {
    int i, w, best_score, total_space = 0;
    int *dp;
    int width = capacity + 1;
    if (space_used_out) *space_used_out = 0;
    if (!exhibits || count <= 0 || capacity < 0 || capacity > 10000) return 0;
    if (chosen_out) memset(chosen_out, 0, (size_t)count * sizeof(int));
    dp = (int *)calloc((size_t)(count + 1) * (size_t)width, sizeof(int));
    if (!dp) return 0;

    for (i = 1; i <= count; ++i) {
        int space = exhibits[i - 1].space_required;
        int value = exhibits[i - 1].visitor_interest;
        for (w = 0; w <= capacity; ++w) {
            int *cell = &dp[i * width + w];
            *cell = dp[(i - 1) * width + w];
            if (space > 0 && space <= w) {
                int candidate = value + dp[(i - 1) * width + (w - space)];
                if (candidate > *cell) *cell = candidate;
            }
        }
    }

    best_score = dp[count * width + capacity];
    w = capacity;
    for (i = count; i > 0; --i) {
        if (dp[i * width + w] != dp[(i - 1) * width + w]) {
            if (chosen_out) chosen_out[i - 1] = 1;
            total_space += exhibits[i - 1].space_required;
            w -= exhibits[i - 1].space_required;
        }
    }
    if (space_used_out) *space_used_out = total_space;
    free(dp);
    return best_score;
}

/* =========================================================================
 * INTERACTIVE DEMONSTRATION FOR DIVIDE-AND-CONQUER MODULE
 * ========================================================================= */
void demo_divide_and_conquer(const Museum *museum) {
    Exhibit list[MAX_EXHIBITS], list_qs[MAX_EXHIBITS];
    int count, idx_iter, idx_rec, i, j, celeb;
    SubarrayResult sub;
    long long token;
    int sign_matrix[MAX_ROOMS][MAX_ROOMS] = {{0}};
    int A[MAX_ROOMS][MAX_ROOMS] = {{0}}, B[MAX_ROOMS][MAX_ROOMS] = {{0}};
    int C_class[MAX_ROOMS][MAX_ROOMS] = {{0}}, C_stras[MAX_ROOMS][MAX_ROOMS] = {{0}};
    int dim = 4;

    if (!museum) return;
    count = museum_get_all_exhibits(museum, list, MAX_EXHIBITS);
    memcpy(list_qs, list, (size_t)count * sizeof(Exhibit));

    puts("\n============================================================");
    puts("   DIVIDE-AND-CONQUER & SEARCHING/SORTING WORKBENCH");
    puts("============================================================");

    /* 1. Merge Sort vs Quick Sort */
    merge_sort_exhibits(list, count);
    quick_sort_exhibits_by_interest(list_qs, count);
    printf("\n1) Merge Sort & Quick Sort by Visitor Interest (%d exhibits):\n", count);
    for (i = 0; i < count; ++i) {
        printf("   #%d: [ID %d] %-26s | Interest: %3d | Space: %2d\n",
               i + 1, list[i].id, list[i].name, list[i].visitor_interest, list[i].space_required);
    }

    /* 2. Quick Sort by ID + Iterative and Recursive Binary Search */
    quick_sort_exhibits_by_id(list_qs, count);
    idx_iter = binary_search_exhibit_iterative(list_qs, count, 4);
    idx_rec = binary_search_exhibit_recursive(list_qs, 0, count - 1, 4);
    printf("\n2) Binary Search for Exhibit ID 4 (Iterative idx=%d, Recursive idx=%d):\n", idx_iter, idx_rec);
    if (idx_iter >= 0) {
        printf("   Found: %s (%s) in Room %d\n",
               list_qs[idx_iter].name, list_qs[idx_iter].category, list_qs[idx_iter].room_id);
    }

    /* 3. Maximum Subarray (Divide and Conquer) */
    if (museum->attendance_days > 0) {
        sub = max_subarray_divide_conquer(museum->daily_attendance, 0, museum->attendance_days - 1);
        printf("\n3) Maximum Subarray (Peak Attendance Surge Window over %d days):\n", museum->attendance_days);
        printf("   Daily net changes: ");
        for (i = 0; i < museum->attendance_days; ++i) printf("%+d ", museum->daily_attendance[i]);
        printf("\n   Peak period: Day %d to Day %d | Net Surge: +%d visitors\n",
               sub.left_index + 1, sub.right_index + 1, sub.max_sum);
    }

    /* 4. Fast Exponentiation */
    token = fast_power_mod(7, 256, 1000003);
    printf("\n4) Fast Exponentiation O(log n): 7^256 mod 1000003 = %lld (Ticket Auth Hash)\n", token);

    /* 5. Celebrity Identification (Hub Gallery) */
    for (i = 0; i < 5; ++i) {
        if (i != 3) sign_matrix[i][3] = 1; /* All galleries point to Room 3 (Technology Hall) */
    }
    celeb = find_celebrity_exhibit(5, sign_matrix);
    printf("\n5) Celebrity Identification O(n): Flagship Hub Gallery = Room %d (%s)\n",
           celeb, (celeb >= 0 && celeb < museum->room_count) ? museum->rooms[celeb].name : "None");

    /* 6. Classical vs Strassen Matrix Multiplication */
    for (i = 0; i < dim; ++i) {
        for (j = 0; j < dim; ++j) {
            A[i][j] = (i == j) ? 2 : (graph_get_weight(&museum->graph, i, j) < GRAPH_INF ? 1 : 0);
            B[i][j] = A[i][j];
        }
    }
    matrix_multiply_classical(dim, A, B, C_class);
    matrix_multiply_strassen(dim, A, B, C_stras);
    puts("\n6) Classical O(n^3) vs Strassen O(n^2.807) 2-Step Room Transition Matrix (4x4):");
    for (i = 0; i < dim; ++i) {
        printf("   Row %d: Classical [", i);
        for (j = 0; j < dim; ++j) printf("%2d%s", C_class[i][j], (j + 1 < dim) ? " " : "");
        printf("] | Strassen [");
        for (j = 0; j < dim; ++j) printf("%2d%s", C_stras[i][j], (j + 1 < dim) ? " " : "");
        puts("]");
    }
}
