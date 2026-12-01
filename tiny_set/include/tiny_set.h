#ifndef TINY_SET_H
#define TINY_SET_H

#include <stdint.h>

/* A tiny set can contain up to 8 elements. */
uint8_t tinyset_empty(void);

/* Verify if the set contains the element. elem_id is between 0 and 7. */
int tinyset_contains(uint8_t set, uint8_t elem_id);

/* Add the element to the set. elem_id is between 0 and 7.
** No effect if it is already present. */
void tinyset_add(uint8_t *set, uint8_t elem_id);

/* Remove the element from the set. elem_id is between 0 and 7.
** No effect if it was not there. */
void tinyset_remove(uint8_t *set, uint8_t elem_id);

/* Return the number of elements the set contains. */
uint8_t tinyset_cardinal(uint8_t set);

/* Return a set containing all elements of left and right sets. */
uint8_t tinyset_union(uint8_t left_set, uint8_t right_set);

/* Return a set containing elements that are in both left and right sets. */
uint8_t tinyset_intersection(uint8_t left_set, uint8_t right_set);

/* Return a set containing elements of the left set
** except those that are also in the right set. */
uint8_t tinyset_diff(uint8_t left_set, uint8_t right_set);

/* Return a set containing elements that are in left or right sets
** but not both. */
uint8_t tinyset_exclusive_disjunction(uint8_t left_set, uint8_t right_set);

/* Return a set containing only the elements not in the given set. */
uint8_t tinyset_complement(uint8_t set);

/* Execute loop_body for each elem_id contained in set.
** The variable `elem_id` is accessible inside the loop body. */
#define TINYSET_FOREACH_elem_id_IN(set, loop_body)

#include "tiny_set_macro_definitions.h"

#endif /* !TINY_SET_H */
