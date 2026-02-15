#include <iostream>
#include "tinyAudioLib.h"
#include "portaudio.h"

int main() {
    tinyInit();
    Pa_Initialize();
    std::cout << "Hello, World!" << std::endl;
    return 0;
}
