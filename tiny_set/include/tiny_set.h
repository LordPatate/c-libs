#ifndef TINY_SET_H
#define TINY_SET_H

#include <stdint.h>

/* A tiny set can contain up to 16 elements. */
typedef uint16_t tinyset_t;
typedef uint8_t tinyset_size_t;
#define TINYSET_MAXSIZE ((tinyset_size_t) 16)

/* Each element is a number from 0 to 15. */
typedef int8_t tinyset_elt_t;

/* Return an empty set. */
tinyset_t tinyset_empty(void);

/* Return a singleton containing elem_id. elem_id must be at most 15. */
tinyset_t tinyset_single(tinyset_elt_t elem_id);

/* Verify if the set contains the element. elem_id must be at most 15. */
int tinyset_contains(tinyset_t set, tinyset_elt_t elem_id);

/* Add the element to the set. elem_id must be at most 15.
** No effect if it is already present. */
void tinyset_add(tinyset_t *set, tinyset_elt_t elem_id);

/* Remove the element from the set. elem_id must be at most 15.
** No effect if it was not there. */
void tinyset_remove(tinyset_t *set, tinyset_elt_t elem_id);

/* Return the set with elem_id added. elem_id must be at most 15.
** No effect if it is already present.*/
tinyset_t tinyset_with(tinyset_t set, tinyset_elt_t elem_id);

/* Return the set with elem_id removed. elem_id must be at most 15.
** No effect if it was not there.*/
tinyset_t tinyset_without(tinyset_t set, tinyset_elt_t elem_id);

/* Return the number of elements the set contains. */
tinyset_size_t tinyset_cardinal(tinyset_t set);

/* Return a set containing all elements of left and right sets. */
tinyset_t tinyset_union(tinyset_t left_set, tinyset_t right_set);

/* Return a set containing elements that are in both left and right sets. */
tinyset_t tinyset_intersection(tinyset_t left_set, tinyset_t right_set);

/* Return a set containing elements of the left set
** except those that are also in the right set. */
tinyset_t tinyset_diff(tinyset_t left_set, tinyset_t right_set);

/* Return a set containing elements that are in left or right sets
** but not both. */
tinyset_t tinyset_exclusive_disjunction(tinyset_t left_set, tinyset_t right_set);

/* Return a set containing only the elements not in the given set. */
tinyset_t tinyset_complement(tinyset_t set);

/* Execute loop_body for each elem_id contained in set.
** The variable `elem_id` is accessible inside the loop body. */
#define TINYSET_FOREACH_elem_id_IN(set, loop_body)

#include "tiny_set_macro_definitions.h"

#endif /* !TINY_SET_H */
