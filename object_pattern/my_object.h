//
// Created by neill on 13/02/24.
//

#ifndef OBJECT_PATTERN_MY_OBJECT_H
#define OBJECT_PATTERN_MY_OBJECT_H

#include <stdint-gcc.h>
#include <string.h>

struct my_object {
    uint32_t variable;
    uint32_t flags;
};

int my_object_init (struct my_object *self);
int my_object_deinit (struct my_object *self);

#endif //OBJECT_PATTERN_MY_OBJECT_H
