#include "pwm.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

#define PWM_BUZZER "/sys/class/pwm/pwmchip0/pwm0"

void setup_pwm_buzzer() {
    int fd = open("/sys/class/pwm/pwmchip0/export", O_WRONLY);
    if (fd < 0) {
        perror("Erro ao exportar PWM");
        return;
    }
    write(fd, "0", 1);
    close(fd);

    fd = open("/sys/class/pwm/pwmchip0/pwm0/period", O_WRONLY);
    if (fd < 0) {
        perror("Erro ao configurar período do PWM");
        return;
    }
    write(fd, "1000000", 8); // 1 segundo de período
    close(fd);

    fd = open("/sys/class/pwm/pwmchip0/pwm0/duty_cycle", O_WRONLY);
    if (fd < 0) {
        perror("Erro ao configurar ciclo de trabalho do PWM");
        return;
    }
    write(fd, "800000", 7); // 80% de ciclo de trabalho
    close(fd);

    fd = open("/sys/class/pwm/pwmchip0/pwm0/enable", O_WRONLY);
    if (fd < 0) {
        perror("Erro ao habilitar PWM");
        return;
    }
    write(fd, "1", 1);
    close(fd);
}

void control_buzzer(int state) {
    int fd = open("/sys/class/pwm/pwmchip0/pwm0/enable", O_WRONLY);
    if (fd < 0) {
        perror("Erro ao controlar buzzer");
        return;
    }
    write(fd, state ? "1" : "0", 1);
    close(fd);
}
