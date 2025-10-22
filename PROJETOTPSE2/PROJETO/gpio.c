#include "gpio.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

void gpio_export(int pin) {
    char buffer[10];
    int fd = open("/sys/class/gpio/export", O_WRONLY);
    if (fd < 0) {
        perror("Erro ao exportar GPIO");
        return;
    }
    snprintf(buffer, sizeof(buffer), "%d", pin);
    write(fd, buffer, strlen(buffer));
    close(fd);
}

void gpio_unexport(int pin) {
    char buffer[10];
    int fd = open("/sys/class/gpio/unexport", O_WRONLY);
    if (fd < 0) {
        perror("Erro ao unexportar GPIO");
        return;
    }
    snprintf(buffer, sizeof(buffer), "%d", pin);
    write(fd, buffer, strlen(buffer));
    close(fd);
}

void gpio_set_direction(int pin, const char *direction) {
    char path[50];
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%d/direction", pin);
    int fd = open(path, O_WRONLY);
    if (fd < 0) {
        perror("Erro ao configurar direção do GPIO");
        return;
    }
    write(fd, direction, strlen(direction));
    close(fd);
}

void gpio_write_pin(int pin, const char *value) {
    char path[50];
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%d/value", pin);
    int fd = open(path, O_WRONLY);
    if (fd < 0) {
        perror("Erro ao escrever no GPIO");
        return;
    }
    write(fd, value, 1);
    close(fd);
}

int gpio_read_pin(int pin) {
    char path[50];
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%d/value", pin);
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        perror("Erro ao ler o GPIO");
        return -1;
    }
    char value[2];
    read(fd, value, 2);
    close(fd);
    return atoi(value);
}
