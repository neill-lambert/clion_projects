#include "myObject.h"
#include <string.h>
#include <stdio.h>

// Method to print the value of the object
void printValue(const myObject *self) {
    printf("Object position: %d\n", self->position);
}
int myObjectInit(myObject *self)
    {
        memset(self, 0, sizeof(struct myObject));
        self->position = 0;
        self->velocity = 0;
        self->rotation = 0;
        self->print = (void*)&printValue;
        return 0;
    }


void myObjectDestroy(myObject *self)
        {
              memset(self, 0, sizeof(struct myObject));
              //cleanup
        }

void myObjectSetVelocity(struct myObject *self, const uint32_t velocity) {
    self->velocity = velocity;
}
uint32_t myObjectGetVelocity(const struct myObject * self) {
    return self->velocity;
}