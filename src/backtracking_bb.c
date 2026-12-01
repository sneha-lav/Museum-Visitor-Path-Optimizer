#include "algorithms.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================================
 * N-QUEENS BACKTRACKING (Constraint-Solving Security Camera Placement)
 * Places N omnidirectional 360-degree security sensors on an N x N gallery grid
 * so no two sensors obstruct or overlap each other's row, column, or diagonal line-of-sight.
 * Time Complexity: O(N!) worst case | Space Complexity: O(N)
 * ========================================================================= */
static int nq_is_safe(const int board[], int row, int col) {
    int i;
    for (i = 0; i < row; ++i) {
        int qcol = board[i];
        if (qcol == col || abs(qcol - col) == abs(i - row)) return 0;
    }
    return 1;
}

static int nq_backtrack(int n, int row, int board[]) {
    int col;
    if (row == n) return 1;
    for (col = 0; col < n; ++col) {
        if (nq_is_safe(board, row, col)) {
            board[row] = col;
            if (nq_backtrack(n, row + 1, board)) return 1;
        }
    }
    return 0;
}

int solve_n_queens(int n, int board_out[], int print_board) {
    int local_board[20];
    int *board = board_out ? board_out : local_board;
    int r, c;
    if (n <= 0 || n > 16) return 0;
    for (r = 0; r < n; ++r) board[r] = -1;
    if (!nq_backtrack(n, 0, board)) return 0;

    if (print_board) {
        printf("\n[N-Queens Backtracking] %dx%d Gallery Grid Non-Interfering Sensor Placement:\n", n, n);
        for (r = 0; r < n; ++r) {
            printf("  Row %2d: ", r);
            for (c = 0; c < n; ++c) {
                printf("%s ", (board[r] == c) ? "[S]" : " . ");
            }
            printf(" (Col %d)\n", board[r]);
        }
    }
    return 1;
}

/* =========================================================================
 * SUM OF SUBSETS BACKTRACKING (Exact Gallery Space Partition)
 * Finds a subset of exhibits whose space_required sums to exactly target_space.
 * Time Complexity: O(2^n) with pruning | Space Complexity: O(n)
 * ========================================================================= */
static int subset_rec(const Exhibit exhibits[], int count, int idx,
                      int current_sum, int remaining_sum, int target,
                      int current_sel[], int chosen_out[]) {
    if (current_sum == target) {
        if (chosen_out) memcpy(chosen_out, current_sel, (size_t)count * sizeof(int));
        return 1;
    }
    if (idx >= count || current_sum > target || current_sum + remaining_sum < target) {
        return 0;
    }
    /* Include exhibits[idx] */
    current_sel[idx] = 1;
    if (subset_rec(exhibits, count, idx + 1,
                   current_sum + exhibits[idx].space_required,
                   remaining_sum - exhibits[idx].space_required,
                   target, current_sel, chosen_out)) {
        return 1;
    }
    /* Exclude exhibits[idx] */
    current_sel[idx] = 0;
    return subset_rec(exhibits, count, idx + 1,
                      current_sum,
                      remaining_sum - exhibits[idx].space_required,
                      target, current_sel, chosen_out);
}

int subset_sum_exhibits(const Exhibit exhibits[], int count, int target_space, int chosen_out[]) {
    int current_sel[MAX_EXHIBITS] = {0};
    int rem = 0, i;
    if (!exhibits || count <= 0 || target_space < 0) return 0;
    if (count > MAX_EXHIBITS) count = MAX_EXHIBITS;
    for (i = 0; i < count; ++i) rem += exhibits[i].space_required;
    if (chosen_out) memset(chosen_out, 0, (size_t)count * sizeof(int));
    return subset_rec(exhibits, count, 0, 0, rem, target_space, current_sel, chosen_out);
}

/* =========================================================================
 * 0/1 KNAPSACK BY BACKTRACKING + BRANCH-AND-BOUND (FIFO, LIFO, LEAST-COST)
 * Compares state-space search strategies with fractional upper-bound pruning.
 * ========================================================================= */
typedef struct {
    Exhibit items[MAX_EXHIBITS];
    int orig_index[MAX_EXHIBITS];
    int count;
    int capacity;
    int best_val;
    int best_sel[MAX_EXHIBITS];
    int cur_sel[MAX_EXHIBITS];
    int nodes_visited;
} KnapSearchCtx;

static double compute_fractional_bound(const KnapSearchCtx *ctx, int level, int cur_weight, int cur_val) {
    double bound = (double)cur_val;
    int tot_weight = cur_weight;
    int i = level;
    if (cur_weight >= ctx->capacity) return 0.0;
    while (i < ctx->count && tot_weight + ctx->items[i].space_required <= ctx->capacity) {
        tot_weight += ctx->items[i].space_required;
        bound += ctx->items[i].visitor_interest;
        i++;
    }
    if (i < ctx->count) {
        bound += (double)(ctx->capacity - tot_weight) *
                 ((double)ctx->items[i].visitor_interest / (double)ctx->items[i].space_required);
    }
    return bound;
}

static void prepare_sorted_knap_ctx(KnapSearchCtx *ctx, const Exhibit exhibits[], int count, int capacity) {
    int i, j;
    memset(ctx, 0, sizeof(*ctx));
    if (count > MAX_EXHIBITS) count = MAX_EXHIBITS;
    ctx->count = count;
    ctx->capacity = capacity;
    for (i = 0; i < count; ++i) {
        ctx->items[i] = exhibits[i];
        ctx->orig_index[i] = i;
    }
    /* Sort by descending value/weight density for tight upper-bound pruning */
    for (i = 0; i < count - 1; ++i) {
        for (j = 0; j < count - 1 - i; ++j) {
            double d1 = (double)ctx->items[j].visitor_interest / (double)ctx->items[j].space_required;
            double d2 = (double)ctx->items[j + 1].visitor_interest / (double)ctx->items[j + 1].space_required;
            if (d1 < d2) {
                Exhibit te = ctx->items[j];
                int ti = ctx->orig_index[j];
                ctx->items[j] = ctx->items[j + 1];
                ctx->orig_index[j] = ctx->orig_index[j + 1];
                ctx->items[j + 1] = te;
                ctx->orig_index[j + 1] = ti;
            }
        }
    }
}

static void knap_bt_rec(KnapSearchCtx *ctx, int level, int cur_w, int cur_v) {
    ctx->nodes_visited++;
    if (cur_w <= ctx->capacity && cur_v > ctx->best_val) {
        ctx->best_val = cur_v;
        memcpy(ctx->best_sel, ctx->cur_sel, (size_t)ctx->count * sizeof(int));
    }
    if (level >= ctx->count) return;
    if (compute_fractional_bound(ctx, level, cur_w, cur_v) <= (double)ctx->best_val) {
        return; /* Prune unpromising subtree */
    }
    if (cur_w + ctx->items[level].space_required <= ctx->capacity) {
        ctx->cur_sel[level] = 1;
        knap_bt_rec(ctx, level + 1,
                    cur_w + ctx->items[level].space_required,
                    cur_v + ctx->items[level].visitor_interest);
    }
    ctx->cur_sel[level] = 0;
    knap_bt_rec(ctx, level + 1, cur_w, cur_v);
}

int knapsack_backtracking(const Exhibit exhibits[], int count, int capacity, int chosen_out[]) {
    KnapSearchCtx ctx;
    int i;
    if (!exhibits || count <= 0 || capacity <= 0) return 0;
    prepare_sorted_knap_ctx(&ctx, exhibits, count, capacity);
    knap_bt_rec(&ctx, 0, 0, 0);
    if (chosen_out) {
        memset(chosen_out, 0, (size_t)count * sizeof(int));
        for (i = 0; i < count; ++i) {
            if (ctx.best_sel[i]) chosen_out[ctx.orig_index[i]] = 1;
        }
    }
    return ctx.best_val;
}

/* =========================================================================
 * BRANCH-AND-BOUND NODES FOR FIFO (Queue), LIFO (Stack), LEAST-COST (Priority Queue)
 * ========================================================================= */
typedef struct {
    int level;
    int profit;
    int weight;
    double bound;
    unsigned int mask; /* Bitmask of selected sorted items (up to 30 items) */
} BBNode;

#define MAX_BB_NODES 4096

static void unpack_bb_mask(const KnapSearchCtx *ctx, unsigned int best_mask, int chosen_out[]) {
    int i;
    if (!chosen_out) return;
    memset(chosen_out, 0, (size_t)ctx->count * sizeof(int));
    for (i = 0; i < ctx->count && i < 30; ++i) {
        if (best_mask & (1U << i)) {
            chosen_out[ctx->orig_index[i]] = 1;
        }
    }
}

int knapsack_bb_fifo_solve(const Exhibit exhibits[], int count, int capacity, int chosen_out[], int *nodes_out) {
    KnapSearchCtx ctx;
    BBNode *queue;
    int head = 0, tail = 0, max_profit = 0;
    unsigned int best_mask = 0;
    if (nodes_out) *nodes_out = 0;
    if (!exhibits || count <= 0 || capacity <= 0) return 0;
    prepare_sorted_knap_ctx(&ctx, exhibits, count, capacity);
    queue = (BBNode *)malloc(MAX_BB_NODES * sizeof(BBNode));
    if (!queue) return 0;

    queue[tail++] = (BBNode){0, 0, 0, compute_fractional_bound(&ctx, 0, 0, 0), 0U};
    while (head < tail) {
        BBNode u = queue[head++];
        ctx.nodes_visited++;
        if (u.level < ctx.count && u.bound > (double)max_profit) {
            unsigned int inc_bit = (u.level < 30) ? (1U << u.level) : 0U;
            BBNode v_inc = {
                u.level + 1,
                u.profit + ctx.items[u.level].visitor_interest,
                u.weight + ctx.items[u.level].space_required,
                0.0,
                u.mask | inc_bit
            };
            if (v_inc.weight <= capacity && v_inc.profit > max_profit) {
                max_profit = v_inc.profit;
                best_mask = v_inc.mask;
            }
            v_inc.bound = compute_fractional_bound(&ctx, v_inc.level, v_inc.weight, v_inc.profit);
            if (v_inc.bound > (double)max_profit && tail < MAX_BB_NODES) {
                queue[tail++] = v_inc;
            }

            BBNode v_exc = {
                u.level + 1,
                u.profit,
                u.weight,
                compute_fractional_bound(&ctx, u.level + 1, u.weight, u.profit),
                u.mask
            };
            if (v_exc.bound > (double)max_profit && tail < MAX_BB_NODES) {
                queue[tail++] = v_exc;
            }
        }
    }
    unpack_bb_mask(&ctx, best_mask, chosen_out);
    if (nodes_out) *nodes_out = ctx.nodes_visited;
    free(queue);
    return max_profit;
}

int knapsack_bb_fifo(const Exhibit exhibits[], int count, int capacity) {
    return knapsack_bb_fifo_solve(exhibits, count, capacity, NULL, NULL);
}

int knapsack_bb_lifo_solve(const Exhibit exhibits[], int count, int capacity, int chosen_out[], int *nodes_out) {
    KnapSearchCtx ctx;
    BBNode *stack;
    int top = 0, max_profit = 0;
    unsigned int best_mask = 0;
    if (nodes_out) *nodes_out = 0;
    if (!exhibits || count <= 0 || capacity <= 0) return 0;
    prepare_sorted_knap_ctx(&ctx, exhibits, count, capacity);
    stack = (BBNode *)malloc(MAX_BB_NODES * sizeof(BBNode));
    if (!stack) return 0;

    stack[top++] = (BBNode){0, 0, 0, compute_fractional_bound(&ctx, 0, 0, 0), 0U};
    while (top > 0) {
        BBNode u = stack[--top];
        ctx.nodes_visited++;
        if (u.level < ctx.count && u.bound > (double)max_profit) {
            unsigned int inc_bit = (u.level < 30) ? (1U << u.level) : 0U;
            BBNode v_exc = {
                u.level + 1,
                u.profit,
                u.weight,
                compute_fractional_bound(&ctx, u.level + 1, u.weight, u.profit),
                u.mask
            };
            if (v_exc.bound > (double)max_profit && top < MAX_BB_NODES) {
                stack[top++] = v_exc;
            }

            BBNode v_inc = {
                u.level + 1,
                u.profit + ctx.items[u.level].visitor_interest,
                u.weight + ctx.items[u.level].space_required,
                0.0,
                u.mask | inc_bit
            };
            if (v_inc.weight <= capacity && v_inc.profit > max_profit) {
                max_profit = v_inc.profit;
                best_mask = v_inc.mask;
            }
            v_inc.bound = compute_fractional_bound(&ctx, v_inc.level, v_inc.weight, v_inc.profit);
            if (v_inc.bound > (double)max_profit && top < MAX_BB_NODES) {
                stack[top++] = v_inc;
            }
        }
    }
    unpack_bb_mask(&ctx, best_mask, chosen_out);
    if (nodes_out) *nodes_out = ctx.nodes_visited;
    free(stack);
    return max_profit;
}

int knapsack_bb_lifo(const Exhibit exhibits[], int count, int capacity) {
    return knapsack_bb_lifo_solve(exhibits, count, capacity, NULL, NULL);
}

int knapsack_bb_least_cost_solve(const Exhibit exhibits[], int count, int capacity, int chosen_out[], int *nodes_out) {
    KnapSearchCtx ctx;
    BBNode *pq;
    int pq_size = 0, max_profit = 0;
    unsigned int best_mask = 0;
    if (nodes_out) *nodes_out = 0;
    if (!exhibits || count <= 0 || capacity <= 0) return 0;
    prepare_sorted_knap_ctx(&ctx, exhibits, count, capacity);
    pq = (BBNode *)malloc(MAX_BB_NODES * sizeof(BBNode));
    if (!pq) return 0;

    pq[pq_size++] = (BBNode){0, 0, 0, compute_fractional_bound(&ctx, 0, 0, 0), 0U};
    while (pq_size > 0) {
        int best_idx = 0, i;
        BBNode u;
        for (i = 1; i < pq_size; ++i) {
            if (pq[i].bound > pq[best_idx].bound) best_idx = i;
        }
        u = pq[best_idx];
        pq[best_idx] = pq[--pq_size];
        ctx.nodes_visited++;

        if (u.bound > (double)max_profit && u.level < ctx.count) {
            unsigned int inc_bit = (u.level < 30) ? (1U << u.level) : 0U;
            BBNode v_inc = {
                u.level + 1,
                u.profit + ctx.items[u.level].visitor_interest,
                u.weight + ctx.items[u.level].space_required,
                0.0,
                u.mask | inc_bit
            };
            if (v_inc.weight <= capacity && v_inc.profit > max_profit) {
                max_profit = v_inc.profit;
                best_mask = v_inc.mask;
            }
            v_inc.bound = compute_fractional_bound(&ctx, v_inc.level, v_inc.weight, v_inc.profit);
            if (v_inc.bound > (double)max_profit && pq_size < MAX_BB_NODES) {
                pq[pq_size++] = v_inc;
            }

            BBNode v_exc = {
                u.level + 1,
                u.profit,
                u.weight,
                compute_fractional_bound(&ctx, u.level + 1, u.weight, u.profit),
                u.mask
            };
            if (v_exc.bound > (double)max_profit && pq_size < MAX_BB_NODES) {
                pq[pq_size++] = v_exc;
            }
        }
    }
    unpack_bb_mask(&ctx, best_mask, chosen_out);
    if (nodes_out) *nodes_out = ctx.nodes_visited;
    free(pq);
    return max_profit;
}

int knapsack_bb_least_cost(const Exhibit exhibits[], int count, int capacity) {
    return knapsack_bb_least_cost_solve(exhibits, count, capacity, NULL, NULL);
}

void demo_backtracking_and_bb(const Museum *museum) {
    Exhibit list[MAX_EXHIBITS];
    int chosen[MAX_EXHIBITS] = {0};
    int board[8];
    int count, i, cap = 25, target_space = 25;
    int v_bt, v_fifo, v_lifo, v_lc;

    if (!museum) return;
    count = museum_get_all_exhibits(museum, list, MAX_EXHIBITS);

    puts("\n============================================================");
    puts("      BACKTRACKING & BRANCH-AND-BOUND WORKBENCH");
    puts("============================================================");

    /* 1. N-Queens Camera Placement */
    solve_n_queens(4, board, 1);

    /* 2. Sum of Subsets */
    printf("\n[Sum of Subsets Backtracking] Exact Display Space Target = %d units:\n", target_space);
    if (subset_sum_exhibits(list, count, target_space, chosen)) {
        printf("  Exact subset found: ");
        for (i = 0; i < count; ++i) {
            if (chosen[i]) printf("[%s: %d units] ", list[i].name, list[i].space_required);
        }
        putchar('\n');
    } else {
        puts("  No subset matches exact target space.");
    }

    /* 3. Backtracking vs FIFO, LIFO, and Least-Cost Branch-and-Bound for 0/1 Knapsack */
    v_bt   = knapsack_backtracking(list, count, cap, chosen);
    v_fifo = knapsack_bb_fifo(list, count, cap);
    v_lifo = knapsack_bb_lifo(list, count, cap);
    v_lc   = knapsack_bb_least_cost(list, count, cap);

    printf("\n[Exact 0/1 Knapsack Comparison at Capacity = %d units]\n", cap);
    printf("  - Backtracking with Bound Pruning : %d interest points\n", v_bt);
    printf("  - FIFO Branch-and-Bound (Queue)   : %d interest points\n", v_fifo);
    printf("  - LIFO Branch-and-Bound (Stack)   : %d interest points\n", v_lifo);
    printf("  - Least-Cost Branch-and-Bound (PQ): %d interest points\n", v_lc);
}
