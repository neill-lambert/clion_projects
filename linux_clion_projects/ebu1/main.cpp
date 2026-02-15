#include <iostream>
#include "inc/ebu_r128_proc.h"
float a[2] = {100.0, 200.0};
float *myIn = a;

/*float *neill = static_cast<float *>(malloc(3 * sizeof(float)));
neill[0] = 100;
neill[1] = 200;
neill[2] = 300;
*/


//myIn[1] = {&a[1]};
//myIn[0] = {&a[0]};

int main() {
    using namespace LV2M;

    std::cout << myIn[1] << std::endl;
    std::cout << a[1] << std::endl;
    std::cout << myIn[0]  << std::endl;

    Ebu_r128_proc* myEbu = new Ebu_r128_proc();

    myEbu->init(2,44100);
    myEbu->reset();
    myEbu->integr_reset();
    myEbu->process(1, &myIn);


    return 0;
}
