#include "oled.h"
#include "lib/debug.h"
#include <fcntl.h> // file control
#include <linux/i2c-dev.h> // i2c stuff
#include <sys/ioctl.h> // used for I/O
#include <unistd.h> // other file sys stuff it seems 
#include <vector>
#include <cerrno>

#include "font.h"

namespace Status {
    Oled::Oled() {
        fd = open(i2c_device, O_RDWR);
        if (fd < 0) { PANIC("Opening i2c device failed. Errno: %d", errno); }
        if (ioctl(fd, I2C_SLAVE, oled_address) < 0) { close(fd); PANIC("ioctl failed"); }
        
        command({DISPLAY_OFF}); // turn off display
        command({CHARGE, ENABLE_PUMP}); // enable pump for higher supply
        command({SET_MODE, HORIZONTAL_MODE}); // set the mode for addressing
        command({FLIP_COLUMN, FLIP_ROWS}); // fix orientation
        command({RAM_ENABLE});
        show(); 
        command({DISPLAY_ON});
    }

    Oled::~Oled() {
        command({DISPLAY_OFF});
        close(fd); 
    }

    void Oled::clear() {
        buf.fill(0);
    }

    void Oled::set_pixel(int x, int y, bool on) {
        if (x < 0 || y < 0 || x >= 128 || y >= 64) {
            fprintf(stderr, "Bad pixel location. x: %d, y: %d\n", x, y); 
            return; 
        }

        uint8_t page_num = y / 8;
        uint8_t page_offset = y % 8;
        uint16_t index = page_num * 128 + x;
        uint8_t val = (1 << page_offset);  
        buf[index] = on ? (buf[index] | val) : (buf[index] & ~val); 
    }

    void Oled::show() {
        command({SET_COLUMN, 0, 127}); // setting where the buffer is going to write to
        command({SET_PAGE, 0, 7});
        std::vector<uint8_t> out{PIXELS};
        out.insert(out.end(), buf.begin(), buf.end());
        ssize_t bytes_written = write(fd, out.data(), out.size());
        if (bytes_written != (ssize_t) out.size()) { 
            fprintf(stderr, "Write failed for OLED. Errno: %d. Written: %zd\n", errno, bytes_written); 
        }
    }

    void Oled::draw_text(int x, int y, const std::string& s) {
        if (s.size() + x / 8 > 2 * font_size) {
            fprintf(stderr, "Too many characters desired. Not drawing ts\n");
            return;
        }
        
        for (unsigned char c : s) { // think about why unsigned matters btw
            if (c >= 128) { c = '?'; } // we only have up to 128 chars
            for (uint8_t row = 0; row < font_size; row++) {
                for (uint8_t col = 0; col < font_size; col++) {
                    if (font8x8_basic[c][row] & (1 << col)) { set_pixel(x + col, y + row, true); }
                }
            }
            x += 8; 
        }
    }
    
    void Oled::command(std::initializer_list<uint8_t> cmds) {
        // std::initializer_list: https://en.cppreference.com/cpp/utility/initializer_list 
        // TLDR: Easy way of creating a butch of const elements 
        std::vector<uint8_t> out{COMMANDS}; // tells the OLED that it's commands
        out.insert(out.end(), cmds.begin(), cmds.end()); // insert the actual command
        ssize_t bytes_written = write(fd, out.data(), out.size());
        if (bytes_written != (ssize_t) out.size()) { 
            fprintf(stderr, "Write failed for OLED. Errno: %d. Written: %zd\n", errno, bytes_written); 
        }
    }
}