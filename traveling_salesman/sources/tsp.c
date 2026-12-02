#include "tsp.h"

void print_tsp_answer(struct tsp_answer a) {
    printf("0");
    for (struct path_node *node = a.first; node != 0; node = node->next)
        printf(" -> %u", node->node_id);
    printf("; size = %f\n", a.total_weight);
}

static double travel_cost(struct graph *G, tinyset_elt_t source_id, tinyset_elt_t dest_id) {
    return G->nodes[source_id].edges[dest_id].weight;
}

static void append_node_to_answer(struct tsp_answer *a, tinyset_elt_t node_id, struct graph *G) {
    if (a->last == 0) {
        a->total_weight = travel_cost(G, 0, node_id);
        a->last = malloc(sizeof (struct path_node));
        a->first = a->last;
    } else {
        a->total_weight += travel_cost(G, a->last->node_id, node_id);
        a->last->next = malloc(sizeof (struct path_node));
        a->last = a->last->next;
    }
    a->last->next = 0;
    a->last->node_id = node_id;
}

static void free_path(struct path_node *head) {
    if (head != 0) {
        free_path(head->next);
        free(head);
    }
}

void destroy_tsp_answer(struct tsp_answer *a) {
    free_path(a->first);
    *a = (struct tsp_answer) {0};
}

struct tsp_answer copy_answer(struct tsp_answer a) {
    struct tsp_answer copy = {.total_weight = a.total_weight, .first = 0, .last = 0};
    if (a.first != 0) {
        copy.first = malloc(sizeof (struct path_node));
        copy.first->node_id = a.first->node_id;
        copy.first->next = 0;
        copy.last = copy.first;
        for (struct path_node *node = a.first->next; node != 0; node = node->next) {
            copy.last->next = malloc(sizeof (struct path_node));
            copy.last->next->node_id = node->node_id;
            copy.last = copy.last->next;
            copy.last->next = 0;
        }
    }
    return copy;
}

static struct tsp_answer cached_shortest_visit(
    struct tsp_answer *cache,
    struct graph *G,
    tinyset_t remaining_visits_set
);

static struct tsp_answer shortest_visit(
    struct tsp_answer *cache,
    struct graph *G,
    tinyset_t remaining_visits_set
) {
    struct tsp_answer best = {0};
    best.total_weight = INFINITY;
    if (tinyset_cardinal(remaining_visits_set) <= 2) {
        TINYSET_FOREACH_elem_id_IN(remaining_visits_set, {
            append_node_to_answer(&best, elem_id, G);
        })
    } else {
        TINYSET_FOREACH_elem_id_IN(remaining_visits_set, {
            tinyset_t subset = tinyset_without(remaining_visits_set, elem_id);
            struct tsp_answer other = cached_shortest_visit(
                cache, G, subset
            );
            append_node_to_answer(&other, elem_id, G);
            if (other.total_weight < best.total_weight) {
                destroy_tsp_answer(&best);
                best = other;
            } else {
                destroy_tsp_answer(&other);
            }
        })
    }
    return best;
}

static struct tsp_answer cached_shortest_visit(
    struct tsp_answer *cache,
    struct graph *G,
    tinyset_t remaining_visits_set
) {
    if (cache[remaining_visits_set].unset) {
        cache[remaining_visits_set] = shortest_visit(
            cache, G, remaining_visits_set
        );
        cache[remaining_visits_set].unset = false;
    }
    return copy_answer(cache[remaining_visits_set]);
}

struct tsp_answer shortest_tour(struct graph *G) {
    size_t cache_size = 1 << G->size;
    struct tsp_answer *cache = malloc(cache_size * sizeof (struct tsp_answer));
    for (size_t i = 0; i < cache_size; ++i) {
        cache[i].unset = true;
    }
    tinyset_t all_except_start = tinyset_empty();
    for (tinyset_elt_t node_id = 1; node_id < G->size; ++node_id) {
        tinyset_add(&all_except_start, node_id);
    }
    struct tsp_answer best = {0};
    best.total_weight = INFINITY;
    TINYSET_FOREACH_elem_id_IN(all_except_start, {
        tinyset_t subset = tinyset_without(all_except_start, elem_id);
        struct tsp_answer other = cached_shortest_visit(cache, G, subset);
        append_node_to_answer(&other, elem_id, G);
        append_node_to_answer(&other, 0, G);
        if (other.total_weight < best.total_weight) {
            destroy_tsp_answer(&best);
            best = other;
        } else {
            destroy_tsp_answer(&other);
        }
    })
    for (size_t i = 0; i < cache_size; ++i) {
        if (!cache[i].unset) {
            free_path(cache[i].first);
        }
    }
    free(cache);
    return best;
}
