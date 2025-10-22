#ifndef LCD_H
#define LCD_H

#include <stdint.h>

#define I2C_DEVICE_FILE_PATH "/dev/i2c-2"
#define SLAVE_ADDRESS_LCD 0x27
#define LCD_BACKLIGHT 0x08
#define LCD_ENABLE 0x04
#define LCD_RS 0x01

void lcd_pulse(int fd, uint8_t data);
int lcd_send(int fd, uint8_t data, uint8_t mode);
int lcd_init(int fd);
int lcd_print(int fd, const char *str);
void lcd_set_cursor(int fd, int row, int col);
void lcd_clear_line(int fd, int row);

#endif // LCD_H
