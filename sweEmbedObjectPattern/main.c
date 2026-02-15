#include <stdio.h>

#include "application.h"


int main(void) {

    myApplication myApp;
    application_init(&myApp);
    printf("Hello, World!\n");

    myObjectSetVelocity(&myApp.object, 20);

    // Use the object's method
    myApp.object.print(&myApp.object);

    printf("obj velocity = %d\n", myApp.object.velocity);
    return 0;

}