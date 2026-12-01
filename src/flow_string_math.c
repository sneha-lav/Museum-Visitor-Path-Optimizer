#include "algorithms.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================================
 * FORD-FULKERSON (EDMONDS-KARP BFS AUGMENTING PATHS) MAXIMUM FLOW
 * Models hourly visitor crowd throughput capacity from Entrance (source) to Exit (sink).
 * Time Complexity: O(V * E^2) | Space Complexity: O(V^2)
 * ========================================================================= */
static int bfs_residual(int n, int rGraph[][GRAPH_MAX_ROOMS], int s, int t, int parent[]) {
    int visited[GRAPH_MAX_ROOMS] = {0};
    int queue[GRAPH_MAX_ROOMS];
    int head = 0, tail = 0, u, v;

    queue[tail++] = s;
    visited[s] = 1;
    parent[s] = -1;

    while (head < tail) {
        u = queue[head++];
        for (v = 0; v < n; ++v) {
            if (!visited[v] && rGraph[u][v] > 0) {
                if (v == t) {
                    parent[v] = u;
                    return 1;
                }
                queue[tail++] = v;
                parent[v] = u;
                visited[v] = 1;
            }
        }
    }
    return 0;
}

int ford_fulkerson_max_flow(const Graph *graph, int source, int sink) {
    int rGraph[GRAPH_MAX_ROOMS][GRAPH_MAX_ROOMS] = {{0}};
    int parent[GRAPH_MAX_ROOMS];
    int max_flow = 0, i, u, v, n;

    if (!graph || source < 0 || sink < 0 ||
        source >= graph->vertex_count || sink >= graph->vertex_count || source == sink) {
        return 0;
    }
    n = graph->vertex_count;
    for (i = 0; i < graph->edge_count; ++i) {
        u = graph->edges[i].from;
        v = graph->edges[i].to;
        rGraph[u][v] += graph->edges[i].capacity;
    }

    while (bfs_residual(n, rGraph, source, sink, parent)) {
        int path_flow = GRAPH_INF;
        for (v = sink; v != source; v = parent[v]) {
            u = parent[v];
            if (rGraph[u][v] < path_flow) path_flow = rGraph[u][v];
        }
        for (v = sink; v != source; v = parent[v]) {
            u = parent[v];
            rGraph[u][v] -= path_flow;
            rGraph[v][u] += path_flow;
        }
        max_flow += path_flow;
    }
    return max_flow;
}

/* =========================================================================
 * MAXIMUM BIPARTITE MATCHING (Specialist Tour Guides <-> Museum Rooms)
 * Uses DFS augmenting paths (Kuhn's algorithm / Hopcroft-Karp foundation).
 * Time Complexity: O(V * E) | Space Complexity: O(V)
 * ========================================================================= */
static int bpm_dfs(const Museum *museum, int guide_idx, int seen_room[], int match_room_to_guide[]) {
    int r;
    for (r = 0; r < museum->room_count; ++r) {
        if (museum->guides[guide_idx].can_lead_room[r] && !seen_room[r]) {
            seen_room[r] = 1;
            if (match_room_to_guide[r] < 0 ||
                bpm_dfs(museum, match_room_to_guide[r], seen_room, match_room_to_guide)) {
                match_room_to_guide[r] = guide_idx;
                return 1;
            }
        }
    }
    return 0;
}

int max_bipartite_matching_guides(const Museum *museum, int match_room_to_guide[]) {
    int local_match[MAX_ROOMS];
    int *match = match_room_to_guide ? match_room_to_guide : local_match;
    int r, g, result = 0;

    if (!museum) return 0;
    for (r = 0; r < MAX_ROOMS; ++r) match[r] = -1;

    for (g = 0; g < museum->guide_count; ++g) {
        int seen_room[MAX_ROOMS] = {0};
        if (bpm_dfs(museum, g, seen_room, match)) {
            result++;
        }
    }
    return result;
}

/* =========================================================================
 * CHINESE REMAINDER THEOREM (Number & Polynomial Representation Utility)
 * Reconstructs total museum turnstile attendance X from distributed modular
 * turnstile counters: X === remainders[i] (mod moduli[i]), pairwise coprime.
 * Time Complexity: O(k log M) using Extended Euclidean Algorithm
 * ========================================================================= */
static long long ext_gcd(long long a, long long b, long long *x, long long *y) {
    long long x1, y1, d;
    if (b == 0) {
        *x = 1;
        *y = 0;
        return a;
    }
    d = ext_gcd(b, a % b, &x1, &y1);
    *x = y1;
    *y = x1 - y1 * (a / b);
    return d;
}

long long chinese_remainder_theorem(const long long remainders[], const long long moduli[], int k) {
    long long M = 1, result = 0;
    int i;
    if (!remainders || !moduli || k <= 0) return -1;
    for (i = 0; i < k; ++i) {
        if (moduli[i] <= 1) return -1;
        M *= moduli[i];
    }
    for (i = 0; i < k; ++i) {
        long long Mi = M / moduli[i];
        long long inv, y, g;
        g = ext_gcd(Mi, moduli[i], &inv, &y);
        if (g != 1) return -1; /* Moduli not pairwise coprime */
        inv = (inv % moduli[i] + moduli[i]) % moduli[i];
        result = (result + (remainders[i] % M) * Mi % M * inv) % M;
    }
    return (result + M) % M;
}

/* =========================================================================
 * STRING MATCHING SUITE (Naive, Rabin-Karp, Finite Automaton, KMP)
 * Searches museum exhibit descriptions and catalog metadata.
 * ========================================================================= */
int string_match_naive(const char *text, const char *pattern) {
    int n, m, i, j;
    if (!text || !pattern) return -1;
    n = (int)strlen(text);
    m = (int)strlen(pattern);
    if (m == 0) return 0;
    if (m > n) return -1;

    for (i = 0; i <= n - m; ++i) {
        for (j = 0; j < m; ++j) {
            if (text[i + j] != pattern[j]) break;
        }
        if (j == m) return i;
    }
    return -1;
}

int string_match_rabin_karp(const char *text, const char *pattern) {
    int n, m, i, j;
    const int d = 256;
    const int q = 101; /* prime modulus */
    int p = 0, t = 0, h = 1;

    if (!text || !pattern) return -1;
    n = (int)strlen(text);
    m = (int)strlen(pattern);
    if (m == 0) return 0;
    if (m > n) return -1;

    for (i = 0; i < m - 1; ++i) h = (h * d) % q;
    for (i = 0; i < m; ++i) {
        p = (d * p + (unsigned char)pattern[i]) % q;
        t = (d * t + (unsigned char)text[i]) % q;
    }

    for (i = 0; i <= n - m; ++i) {
        if (p == t) {
            for (j = 0; j < m; ++j) {
                if (text[i + j] != pattern[j]) break;
            }
            if (j == m) return i;
        }
        if (i < n - m) {
            t = (d * (t - (unsigned char)text[i] * h) + (unsigned char)text[i + m]) % q;
            if (t < 0) t += q;
        }
    }
    return -1;
}

static int fa_next_state(const char *pat, int m, int state, int x) {
    int ns, i;
    if (state < m && x == (unsigned char)pat[state]) return state + 1;
    for (ns = state; ns > 0; --ns) {
        if ((unsigned char)pat[ns - 1] == x) {
            for (i = 0; i < ns - 1; ++i) {
                if (pat[i] != pat[state - ns + 1 + i]) break;
            }
            if (i == ns - 1) return ns;
        }
    }
    return 0;
}

int string_match_finite_automaton(const char *text, const char *pattern) {
    int n, m, i, state = 0, x;
    int (*tf)[256];
    if (!text || !pattern) return -1;
    n = (int)strlen(text);
    m = (int)strlen(pattern);
    if (m == 0) return 0;
    if (m > n) return -1;

    tf = (int (*)[256])calloc((size_t)(m + 1), sizeof(*tf));
    if (!tf) return string_match_naive(text, pattern);

    for (state = 0; state <= m; ++state) {
        for (x = 0; x < 256; ++x) {
            tf[state][x] = fa_next_state(pattern, m, state, x);
        }
    }

    state = 0;
    for (i = 0; i < n; ++i) {
        state = tf[state][(unsigned char)text[i]];
        if (state == m) {
            free(tf);
            return i - m + 1;
        }
    }
    free(tf);
    return -1;
}

int string_match_kmp(const char *text, const char *pattern) {
    int n, m, i = 0, j = 0, len = 0;
    int *lps;
    if (!text || !pattern) return -1;
    n = (int)strlen(text);
    m = (int)strlen(pattern);
    if (m == 0) return 0;
    if (m > n) return -1;

    lps = (int *)calloc((size_t)m, sizeof(int));
    if (!lps) return string_match_naive(text, pattern);

    i = 1;
    while (i < m) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) len = lps[len - 1];
            else {
                lps[i] = 0;
                i++;
            }
        }
    }

    i = 0;
    j = 0;
    while (i < n) {
        if (pattern[j] == text[i]) {
            j++;
            i++;
        }
        if (j == m) {
            free(lps);
            return i - j;
        } else if (i < n && pattern[j] != text[i]) {
            if (j != 0) j = lps[j - 1];
            else i++;
        }
    }
    free(lps);
    return -1;
}

void demo_flow_string_math(const Museum *museum, const char *search_query) {
    Exhibit list[MAX_EXHIBITS];
    int match[MAX_ROOMS];
    int count, i, max_flow, matched;
    long long rem[3] = {2, 3, 2};
    long long mod[3] = {3, 5, 7};
    long long crt_val;
    const char *query = (search_query && search_query[0] != '\0') ? search_query : "robotics";

    if (!museum) return;
    count = museum_get_all_exhibits(museum, list, MAX_EXHIBITS);

    puts("\n============================================================");
    puts("  NETWORK FLOW, BIPARTITE MATCHING, CRT & STRING MATCHING");
    puts("============================================================");

    /* 1. Ford-Fulkerson Max Flow */
    max_flow = ford_fulkerson_max_flow(&museum->graph, 0, museum->graph.vertex_count - 1);
    printf("\n1) Ford-Fulkerson (Edmonds-Karp) Maximum Visitor Flow (Room 0 -> Room %d):\n",
           museum->graph.vertex_count - 1);
    printf("   Maximum sustained visitor throughput: %d visitors/hour\n", max_flow);

    /* 2. Maximum Bipartite Matching */
    matched = max_bipartite_matching_guides(museum, match);
    printf("\n2) Maximum Bipartite Matching (Specialist Tour Guides -> Galleries): %d/%d rooms matched\n",
           matched, museum->room_count);
    for (i = 0; i < museum->room_count; ++i) {
        if (match[i] >= 0) {
            printf("   - Room %d (%s) <-- Guide: %s [%s]\n",
                   i, museum->rooms[i].name,
                   museum->guides[match[i]].name, museum->guides[match[i]].specialty);
        }
    }

    /* 3. Chinese Remainder Theorem */
    crt_val = chinese_remainder_theorem(rem, mod, 3);
    puts("\n3) Chinese Remainder Theorem (Distributed Turnstile Counter Reconstruction):");
    printf("   Turnstile residues: X = %lld (mod %lld), X = %lld (mod %lld), X = %lld (mod %lld)\n",
           rem[0], mod[0], rem[1], mod[1], rem[2], mod[2]);
    printf("   Reconstructed canonical visitor batch count: X = %lld (mod 105)\n", crt_val);

    /* 4. String Matching across Exhibit Catalog */
    printf("\n4) String Matching Catalog Search for pattern \"%s\":\n", query);
    for (i = 0; i < count; ++i) {
        int p_naive = string_match_naive(list[i].description, query);
        int p_rk    = string_match_rabin_karp(list[i].description, query);
        int p_fa    = string_match_finite_automaton(list[i].description, query);
        int p_kmp   = string_match_kmp(list[i].description, query);
        if (p_naive >= 0 || p_rk >= 0 || p_fa >= 0 || p_kmp >= 0) {
            printf("   Match in Exhibit #%d (%s): \"%s\"\n",
                   list[i].id, list[i].name, list[i].description);
            printf("     Offsets -> Naive: %d | Rabin-Karp: %d | Finite-Automaton: %d | KMP: %d\n",
                   p_naive, p_rk, p_fa, p_kmp);
        }
    }
}
