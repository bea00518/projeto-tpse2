#ifndef GPIO_H
#define GPIO_H

void gpio_export(int pin);
void gpio_unexport(int pin);
void gpio_set_direction(int pin, const char *direction);
void gpio_write_pin(int pin, const char *value);
int gpio_read_pin(int pin);

#endif // GPIO_H
