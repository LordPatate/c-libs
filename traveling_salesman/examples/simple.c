#include "tsp.h"

int main(void) {
    struct graph G;
    G.size = 5;
    struct edge edges_0[] = {
        {.weight = 0, .target_node_id = 0},
        {.weight = 1, .target_node_id = 1},
        {.weight = 1.41, .target_node_id = 2},
        {.weight = 1, .target_node_id = 3},
        {.weight = 0.7, .target_node_id = 4},
    };
    struct edge edges_1[] = {
        {.weight = 1, .target_node_id = 0},
        {.weight = 0, .target_node_id = 1},
        {.weight = 1, .target_node_id = 2},
        {.weight = 1.41, .target_node_id = 3},
        {.weight = 0.7, .target_node_id = 4},
    };
    struct edge edges_2[] = {
        {.weight = 1.41, .target_node_id = 0},
        {.weight = 1, .target_node_id = 1},
        {.weight = 0, .target_node_id = 2},
        {.weight = 1, .target_node_id = 3},
        {.weight = 0.7, .target_node_id = 4},
    };
    struct edge edges_3[] = {
        {.weight = 1, .target_node_id = 0},
        {.weight = 1.41, .target_node_id = 1},
        {.weight = 1, .target_node_id = 2},
        {.weight = 0, .target_node_id = 3},
        {.weight = 0.7, .target_node_id = 4},
    };
    struct edge edges_4[] = {
        {.weight = 0.7, .target_node_id = 0},
        {.weight = 0.7, .target_node_id = 1},
        {.weight = 0.7, .target_node_id = 2},
        {.weight = 0.7, .target_node_id = 3},
        {.weight = 0, .target_node_id = 4},
    };
    struct graph_node nodes[] = {
        {.edges = edges_0, .node_id = 0},
        {.edges = edges_1, .node_id = 1},
        {.edges = edges_2, .node_id = 2},
        {.edges = edges_3, .node_id = 3},
        {.edges = edges_4, .node_id = 4},
    };
    G.nodes = nodes;
    struct tsp_answer a = shortest_tour(&G);
    print_tsp_answer(a);
    destroy_tsp_answer(&a);
    return 0;
}
