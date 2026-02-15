#include <stdio.h>
#include "temp.h"

int main(void) {

    TemperatureSensor *pMyT = temperature_sensor_create();

    float T = temperature_sensor_read(pMyT);
    printf("Temperature: %f\n", T);
    printf("%f\n",T);
    printf("Hello, World!\n");
    return 0;
}