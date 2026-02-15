#include <iostream>
#include "head/portsf.h"
#include "head/tinyAudioLib.h"
#include "portaudio.h"


int main() {
    psf_init();
    Pa_GetHostApiCount();
    Pa_Initialize();
    std::cout << "Hello, World!" << std::endl;
    setOutPort(3);

    return 0;
}
