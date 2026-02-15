#include "application.h"

int application_init(struct application *self)
{
    myObjectInit(&self->object);
    return 0;
}