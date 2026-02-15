#pragma once
#include "myObject.h"

typedef struct application
{
    struct myObject object;
}myApplication;


int application_init(struct application *self);
int application_run(struct application *self);
void application_deinit(struct application *self);


