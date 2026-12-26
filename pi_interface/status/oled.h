#pragma once

#include <string>
#include <initializer_list>
#include <cstdint>
#include <array>
// Interface used for talking to the OLED board
namespace Status {
    static constexpr const char* i2c_device = "/dev/i2c-1";
    static constexpr uint8_t oled_address = 0x3C; 

    // Input Type
    // Retrieved from pdf of https://www.crystalfontz.com/controllers/datasheet-viewer.php?id=339 
    constexpr uint8_t COMMANDS = 0x00; // Page 20
    constexpr uint8_t PIXELS = 0x40; 

    // Commands
    constexpr uint8_t RAM_ENABLE = 0xA4; // Page 28
    constexpr uint8_t RAMD_DISABLE = 0xA5; // all pixels are on
    constexpr uint8_t DISPLAY_OFF = 0xAE; 
    constexpr uint8_t DISPLAY_ON = 0xAF;

    constexpr uint8_t SET_MODE = 0x20; // Page 30
    constexpr uint8_t HORIZONTAL_MODE = 0x00; 
    constexpr uint8_t SET_COLUMN = 0x21; 
    constexpr uint8_t SET_PAGE = 0x22; 
    constexpr uint8_t FLIP_COLUMN = 0xA1; // Page 31
    constexpr uint8_t FLIP_ROWS = 0xC8; 

    constexpr uint8_t CHARGE = 0x8D; // Page 62
    constexpr uint8_t DISABLE_PUMP = 0x10;
    constexpr uint8_t ENABLE_PUMP = 0x14; 

    class Oled {
    public:
        Oled(); 
        Oled(const Oled&) = delete;
        Oled& operator=(const Oled&) = delete; 
        ~Oled();
        void clear(); 
        void set_pixel(int x, int y, bool on);
        void draw_text(int x, int y, const std::string& s); 
        void show(); // actually draws the stuff
    private:
        int fd; 
        std::array<uint8_t, 1024> buf{};
        void command(std::initializer_list<uint8_t> cmds); 
    };
}
