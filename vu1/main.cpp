#include <iostream>

#include <math.h>
#include "vumeterdsp.h"

using LV2M::Vumeterdsp;

int main() {
    float n=0.045, *a;
    a = &n;



    Vumeterdsp myVu;
    myVu.init(44100);
    myVu.process(a,1000);



    std::cout << "Hello, World!" << std::endl;
    return 0;
}
