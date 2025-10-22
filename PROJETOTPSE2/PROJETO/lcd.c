#include "lcd.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <sys/ioctl.h>

#define PULSE_DELAY 500
#define CMD_DELAY 1000
#define INIT_DELAY 4500

void lcd_pulse(int fd, uint8_t data) {
    uint8_t buf[1];
    buf[0] = data;
    write(fd, buf, 1);
    usleep(PULSE_DELAY);
    
    buf[0] = data | LCD_ENABLE;
    write(fd, buf, 1);
    usleep(PULSE_DELAY);
    
    buf[0] = data;
    write(fd, buf, 1);
    usleep(PULSE_DELAY);
}

int lcd_send(int fd, uint8_t data, uint8_t mode) {
    uint8_t high_nibble = (data & 0xF0) | LCD_BACKLIGHT | mode;
    uint8_t low_nibble = ((data << 4) & 0xF0) | LCD_BACKLIGHT | mode;
    
    lcd_pulse(fd, high_nibble);
    lcd_pulse(fd, low_nibble);
    
    usleep(CMD_DELAY);
    return 0;
}

int lcd_init(int fd) {
    usleep(INIT_DELAY);
    uint8_t init_sequence[] = {0x03, 0x03, 0x03, 0x02};
    for (int i = 0; i < 4; i++) {
        lcd_send(fd, init_sequence[i], 0);
        usleep(INIT_DELAY);
    }
    lcd_send(fd, 0x28, 0);
    lcd_send(fd, 0x08, 0);
    lcd_send(fd, 0x01, 0);
    lcd_send(fd, 0x06, 0);
    lcd_send(fd, 0x0C, 0);
    return 0;
}

int lcd_print(int fd, const char *str) {
    while (*str) {
        lcd_send(fd, (uint8_t)*str++, LCD_RS);
    }
    return 0;
}

void lcd_set_cursor(int fd, int row, int col) {
    int row_offsets[] = {0x00, 0x40, 0x14, 0x54};
    lcd_send(fd, 0x80 | (row_offsets[row] + col), 0);
}

void lcd_clear_line(int fd, int row) {
    lcd_set_cursor(fd, row, 0);
    for (int i = 0; i < 16; i++) {
        lcd_print(fd, " ");
    }
    lcd_set_cursor(fd, row, 0);
}
