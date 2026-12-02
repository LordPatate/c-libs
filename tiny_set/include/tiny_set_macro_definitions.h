#ifndef TINY_SET_MACRO_DEFINITIONS_H
#define TINY_SET_MACRO_DEFINITIONS_H

#include "tiny_set.h"

#define tinyset_empty() ((tinyset_t) 0)
#define tinyset_single(elem_id) ((tinyset_t) (1 << (elem_id)))

#define tinyset_contains(set, elem_id) (((set) & (1 << (elem_id))) != 0)

#define tinyset_add(set, elem_id) (*(set) |= (1 << (elem_id)))
#define tinyset_remove(set, elem_id) (*(set) &= ~(1 << (elem_id)))

#define tinyset_with(set, elem_id) ((set) | (1 << (elem_id)))
#define tinyset_without(set, elem_id) ((set) & ~(1 << (elem_id)))

#define tinyset_union(left_set, right_set) ((left_set) | (right_set))
#define tinyset_intersection(left_set, right_set) ((left_set) & (right_set))
#define tinyset_diff(left_set, right_set) ((left_set) & ~(right_set))
#define tinyset_exclusive_disjunction(left_set, right_set) ((left_set) ^ (right_set))
#define tinyset_complement(set) (~(set))

#undef TINYSET_FOREACH_elem_id_IN
#define TINYSET_FOREACH_elem_id_IN(set, loop_body) \
for (tinyset_elt_t elem_id = 0, mask = 1; elem_id < TINYSET_MAXSIZE; ++elem_id, mask <<= 1) { \
    if ((set) & mask) { \
        loop_body \
    } \
}

#endif /* !TINY_SET_MACRO_DEFINITIONS_H */
