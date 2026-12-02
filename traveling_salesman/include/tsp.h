#ifndef TSP_H
#define TSP_H

#include <float.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "tiny_set.h"

struct path_node {
    struct path_node *next;
    tinyset_elt_t node_id;
};

struct tsp_answer {
    bool unset;
    double total_weight;
    struct path_node *first;
    struct path_node *last;
};

struct edge {
    double weight;
    tinyset_elt_t target_node_id;
};

struct graph_node {
    struct edge *edges;
    tinyset_elt_t node_id;
};

struct graph {
    struct graph_node *nodes;
    tinyset_size_t size;
};

struct tsp_answer shortest_tour(struct graph *G);

void print_tsp_answer(struct tsp_answer a);

void destroy_tsp_answer(struct tsp_answer *a);

#endif /* !TSP_H */
