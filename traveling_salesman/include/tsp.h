#ifndef TSP_H
#define TSP_H

#include <float.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "tiny_set.h"

struct path_node {
    struct path_node *next;
    uint8_t node_id;
};

struct tsp_answer {
    uint8_t unset;
    double total_weight;
    struct path_node *first;
    struct path_node *last;
};

struct edge {
    double weight;
    uint8_t target_node_id;
};

struct graph_node {
    struct edge *edges;
    uint8_t node_id;
};

struct graph {
    struct graph_node *nodes;
    uint8_t size;
};

struct tsp_answer shortest_tour(struct graph *G);

void print_tsp_answer(struct tsp_answer a);

void destroy_tsp_answer(struct tsp_answer *a);

#endif /* !TSP_H */
