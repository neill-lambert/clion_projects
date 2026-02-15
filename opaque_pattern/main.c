/* opaque pattern charactersitics
 *
 * object defn is in c file.
 * (to keep defn private, we just put declaration in .h)
 * consequence, implementation is responsible for allocation.
 * user cannot allocate, because defn is private/unseen.
 * objects allocated on stack first
 *
 */


#include <stdio.h>
#include <stdlib.h>
#include "opaque.h"
#include <assert.h>


int main() {

    //stack allocation
    struct opaque *obj = alloca(opaque_size());
    opaque_init(obj);
    opaque_set(obj,123);

    printf("%d \n", opaque_get(obj));
    printf("Hello, World!\n");
    opaque_deinit(obj);
    printf("%d \n", opaque_get(obj));

    // dynamic allocation
    // allocate new opaque on the heap
    struct opaque *obj2 = opaque_new();
    assert (obj2);

    opaque_init(obj2);
    opaque_set(obj2, 456);
    printf("%d \n", opaque_get(obj2));
    opaque_deinit(obj2);
    printf("%d \n", opaque_get(obj2));
    opaque_free(&obj2);



    return 0;
}
