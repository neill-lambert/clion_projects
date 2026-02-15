#pragma once
#include <stdint.h>

typedef struct myObject {
  uint32_t position;
  uint32_t velocity;
  uint32_t rotation;
  void (*print)(struct myObject *);

}myObject;

int myObjectInit(myObject *self);
void myObjectDestroy(myObject *self);

void myObjectSetFlag(myObject *self, uint8_t flag);
uint8_t myObjectGetFlag(myObject *self);

void myObjectSetVelocity(myObject *self, uint32_t velocity);

uint32_t myObjectGetVelocity(const myObject *self);

