#ifndef GRAPH_H
#define GRAPH_H

#define GRAPH_MAX_ROOMS 20
#define GRAPH_INF 1000000000

typedef struct {
    int from;
    int to;
    int weight;
    int capacity;
    int next;
} Edge;

typedef struct {
    int vertex_count;
    int edge_count;
    int head[GRAPH_MAX_ROOMS];
    Edge edges[GRAPH_MAX_ROOMS * GRAPH_MAX_ROOMS * 2];
} Graph;

void graph_init(Graph *graph, int vertex_count);
int graph_add_directed_edge(Graph *graph, int from, int to, int weight, int capacity);
int graph_add_undirected_edge(Graph *graph, int from, int to, int distance);
int graph_add_undirected_capacitated_edge(Graph *graph, int from, int to, int distance, int capacity);
int graph_get_weight(const Graph *graph, int from, int to);
void graph_display(const Graph *graph);

#endif
