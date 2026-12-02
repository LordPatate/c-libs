#include "tiny_set.h"

#include <stdio.h>

int main(void) {
    tinyset_t s = tinyset_empty();
    tinyset_add(&s, 1);
    tinyset_add(&s, 3);
    tinyset_add(&s, 5);
    TINYSET_FOREACH_elem_id_IN(s,
        printf("%u ", elem_id);
    )
    printf("\nsize: %u\n", tinyset_cardinal(s));
    return 0;
}
