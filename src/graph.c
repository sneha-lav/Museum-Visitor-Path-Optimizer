#include "graph.h"
#include <stdio.h>

void graph_init(Graph *graph, int vertex_count) {
    int i;
    if (!graph) return;
    if (vertex_count < 0) vertex_count = 0;
    if (vertex_count > GRAPH_MAX_ROOMS) vertex_count = GRAPH_MAX_ROOMS;
    graph->vertex_count = vertex_count;
    graph->edge_count = 0;
    for (i = 0; i < GRAPH_MAX_ROOMS; ++i) {
        graph->head[i] = -1;
    }
}

int graph_add_directed_edge(Graph *graph, int from, int to, int weight, int capacity) {
    int index;
    if (!graph) return 0;
    if (from < 0 || to < 0 || from >= graph->vertex_count ||
        to >= graph->vertex_count || from == to) {
        return 0;
    }
    if (graph->edge_count >= GRAPH_MAX_ROOMS * GRAPH_MAX_ROOMS * 2) {
        return 0;
    }
    index = graph->edge_count++;
    graph->edges[index].from = from;
    graph->edges[index].to = to;
    graph->edges[index].weight = weight;
    graph->edges[index].capacity = capacity;
    graph->edges[index].next = graph->head[from];
    graph->head[from] = index;
    return 1;
}

int graph_add_undirected_edge(Graph *graph, int from, int to, int distance) {
    return graph_add_undirected_capacitated_edge(graph, from, to, distance, 30 + (distance * 2));
}

int graph_add_undirected_capacitated_edge(Graph *graph, int from, int to, int distance, int capacity) {
    if (!graph) return 0;
    if (from < 0 || to < 0 || from >= graph->vertex_count ||
        to >= graph->vertex_count || from == to || distance < 0 || capacity < 0) {
        return 0;
    }
    if (!graph_add_directed_edge(graph, from, to, distance, capacity)) return 0;
    if (!graph_add_directed_edge(graph, to, from, distance, capacity)) return 0;
    return 1;
}

int graph_get_weight(const Graph *graph, int from, int to) {
    int edge;
    if (!graph || from < 0 || to < 0 || from >= graph->vertex_count || to >= graph->vertex_count) {
        return GRAPH_INF;
    }
    if (from == to) return 0;
    for (edge = graph->head[from]; edge != -1; edge = graph->edges[edge].next) {
        if (graph->edges[edge].to == to) {
            return graph->edges[edge].weight;
        }
    }
    return GRAPH_INF;
}

void graph_display(const Graph *graph) {
    int u, edge;
    if (!graph) return;
    puts("\n========== MUSEUM CORRIDOR GRAPH ==========");
    puts("Format: Room -> (NeighborRoom, Distance, CorridorCapacity/hr)");
    for (u = 0; u < graph->vertex_count; ++u) {
        printf("  Room %2d -> ", u);
        if (graph->head[u] == -1) {
            printf("(isolated)");
        }
        for (edge = graph->head[u]; edge != -1; edge = graph->edges[edge].next) {
            printf("(R%d, dist=%d, cap=%d) ",
                   graph->edges[edge].to,
                   graph->edges[edge].weight,
                   graph->edges[edge].capacity);
        }
        putchar('\n');
    }
}
