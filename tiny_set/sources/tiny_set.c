#include "tiny_set.h"

/* Return the number of elements the set contains. */
tinyset_size_t tinyset_cardinal(tinyset_t set) {
    tinyset_size_t c = 0;
    TINYSET_FOREACH_elem_id_IN(set, {
        c += 1;
    })
    return c;
}
