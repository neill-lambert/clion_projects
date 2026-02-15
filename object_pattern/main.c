#include <stdio.h>
#include "my_object.h"

    struct application{
        struct my_object obj;
    };
    int application_init(struct application *self){
        my_object_init(&self->obj);

        return 0;
    }

int main() {

    //example way in to initialising an app/object
    struct application my_app;
    application_init(&my_app);
    my_app.obj.flags = 12;

    printf("%d\n",my_app.obj.flags);
    my_app.obj.flags = 13;
    printf("%d\n",my_app.obj.flags);

    printf("%d\n",my_app.obj.variable);
    my_app.obj.variable = 12;

    printf("%d\n",my_app.obj.variable);

    printf("Hello, World!\n");
    return 0;
}
