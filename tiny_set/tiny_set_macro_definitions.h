#ifndef TINY_SET_MACRO_DEFINITIONS_H
#define TINY_SET_MACRO_DEFINITIONS_H

#include <stdint.h>

/* A tiny set can contain up to 8 elements. */
#define tinyset_empty() ((uint8_t) 0)

/* Verify if the set contains the element. elem_id is between 0 and 7. */
#define tinyset_contains(set, elem_id) (((set) & (1 << (elem_id))) != 0)

/* Add the element to the set. elem_id is between 0 and 7.
** No effect if it is already present. */
#define tinyset_add(set, elem_id) (*(set) |= (1 << (elem_id)))

/* Remove the element from the set. elem_id is between 0 and 7.
** No effect if it was not there. */
#define tinyset_remove(set, elem_id) (*(set) &= ~(1 << (elem_id)))

/* Return a set containing all elements of left and right sets. */
#define tinyset_union(left_set, right_set) ((left_set) | (right_set))

/* Return a set containing elements that are in both left and right sets. */
#define tinyset_intersection(left_set, right_set) ((left_set) & (right_set))

/* Return a set containing elements of the left set
** except those that are also in the right set. */
#define tinyset_diff(left_set, right_set) ((left_set) & ~(right_set))

/* Return a set containing elements that are in left or right sets
** but not both. */
#define tinyset_exclusive_disjunction(left_set, right_set) ((left_set) ^ (right_set))

/* Return a set containing only the elements not in the given set. */
#define tinyset_complement(set) (~(set))

/* Execute loop_body for each elem_id contained in set.
** The variable `elem_id` is accessible inside the loop body. */
#undef TINYSET_FOREACH_elem_id_IN
#define TINYSET_FOREACH_elem_id_IN(set, loop_body) \
for (uint8_t elem_id = 0, mask = 1; elem_id < 8; ++elem_id, mask <<= 1) { \
    if ((set) & mask) { \
        loop_body \
    } \
}

#endif /* !TINY_SET_MACRO_DEFINITIONS_H */
