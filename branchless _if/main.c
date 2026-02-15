#include <stdio.h>
#include <stdbool.h>

int y = 12;
int x = 5;
int z;

bool cond = false;

int main(void) {
   // if (cond) {y=x;}
    bool new = (x<=y);
    y = new*x+(1-new)*y;

    // y = true *x+(1-true )*y;
    // x = true*x+(1-true)*y;
    // z = false*x+(1-false)*y;
    //
    // printf("Hello, World! x = %i\n", x);
    // printf("Hello, World! z = %i\n", z);
    printf("Hello, World! y = %i\n", y);
    return 0;
}