#include <cstdint>
#include <cstdio>
#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <sys/ioctl.h>
#include <unistd.h>

int main() {
    int fd = open("/dev/i2c-1", O_RDWR);           // open the I2C bus
    if (fd < 0) { perror("open"); return 1; }

    if (ioctl(fd, I2C_SLAVE, 0x3C) < 0) {          // talk to the OLED
        perror("ioctl"); return 1;
    }

    uint8_t cmds[] = {
        0x00,        // the bytes after this are commands
        0x8D, 0x14,  // turn on the screen's internal power
        0xA5,        // force every pixel on
        0xAF         // display on
    };
    if (write(fd, cmds, sizeof(cmds)) != (ssize_t)sizeof(cmds)) {
        perror("write"); return 1;
    }

    close(fd);
    puts("OLED should be fully lit");
}