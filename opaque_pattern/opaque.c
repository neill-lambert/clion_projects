//
// Created by neill on 13/02/24.
//

#include <malloc.h>
#include "opaque.h"
#include "string.h"


struct opaque{
    uint32_t data;
};

struct opaque_d{
    uint32_t data;
};

struct opaque *opaque_new(){
    // dynamically allocate an instance
    return malloc (sizeof (struct opaque));
}

void opaque_free(struct opaque **self){
    // free dynamically allocated instance
    free (*self);
    *self = NULL;
}

size_t opaque_size(void) {
    return sizeof(struct opaque);
}

int opaque_init(struct opaque *self){
    memset(self, 0, sizeof (*self));
    return 0;
}

int opaque_deinit(struct opaque *self){
    self->data = 0;
    //or maybe  memset (self, 0, sizeof (*self));??
    return 0;
}

int opaque_set(struct opaque *self, uint32_t data){
    self->data = data;
    return 0;
}

uint32_t opaque_get(struct opaque *self){

    return self->data;
}


