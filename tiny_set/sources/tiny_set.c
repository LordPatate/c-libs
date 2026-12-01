#include "tiny_set.h"

/* Return the number of elements the set contains. */
uint8_t tinyset_cardinal(uint8_t set) {
    uint8_t c = 0;
    TINYSET_FOREACH_elem_id_IN(set, {
        c += 1;
    })
    return c;
}
