#pragma once

#include "oled.h"
#include "info.h"
// Wraps around info.h and oled.h to actually print the stuff out

namespace Status {
    class Displayer {
    public:
        Displayer() : oled() {}
        ~Displayer() {}
        void display_status();
    private:
        Oled oled; 
    };
}