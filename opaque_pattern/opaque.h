//
// Created by neill on 13/02/24.
//

#ifndef OPAQUE_PATTERN_OPAQUE_H
#define OPAQUE_PATTERN_OPAQUE_H

#include <stdint-gcc.h>
#include <string.h>

struct opaque;
struct opaque_d;
struct opaque *opaque_new();

//init and deinit
int opaque_init(struct opaque *self);
int opaque_deinit(struct opaque *self);

int opaque_set(struct opaque *self, uint32_t data);
uint32_t opaque_get(struct opaque *self);
size_t opaque_size(void);

void opaque_free(struct opaque **self);

#endif //OPAQUE_PATTERN_OPAQUE_H
