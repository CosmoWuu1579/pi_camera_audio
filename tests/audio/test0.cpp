#include "pi_interface/audio/microphone.h"
#include "pi_interface/audio/speaker.h"

#include <cstdio>
#include <string>

int main() {
    using namespace Audio;
    printf("Start talking\n");
    bool res = record_wav("testing.wav", 5);
    if (!res) {
        fprintf(stderr, "Failed to record\n"); return 1; 
    }

    printf("Playing it back\n");
    res = play_wav("testing.wav"); 
    if (!res) {
        fprintf(stderr, "Failed to play\n"); return 1; 
    }
    return 0;
}