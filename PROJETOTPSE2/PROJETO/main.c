#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include "lcd.h"
#include "gpio.h"
#include "pwm.h"

#define GPIO_RELE_PIN 60   // GPIO1_28 (P9_12)
#define GPIO_SENSOR_PIN 49 // GPIO1_17 (P9_23)
#define GPIO_BOTAO_PIN 48  // GPIO1_16 (P9_15)

int main() {
    int fd_lcd;
    int bomba_ligada = 0;
    int botao_estado_anterior = 0;

    // Exportar e configurar GPIOs
    gpio_export(GPIO_RELE_PIN);
    gpio_set_direction(GPIO_RELE_PIN, "out");

    gpio_export(GPIO_SENSOR_PIN);
    gpio_set_direction(GPIO_SENSOR_PIN, "in");

    gpio_export(GPIO_BOTAO_PIN);
    gpio_set_direction(GPIO_BOTAO_PIN, "in");

    // Inicialização do LCD
    if ((fd_lcd = open(I2C_DEVICE_FILE_PATH, O_RDWR)) < 0) {
        perror("Erro ao abrir o barramento I2C");
        return EXIT_FAILURE;
    }

    if (ioctl(fd_lcd, I2C_SLAVE, SLAVE_ADDRESS_LCD) < 0) {
        perror("Erro ao configurar o endereço I2C");
        close(fd_lcd);
        return EXIT_FAILURE;
    }

    if (lcd_init(fd_lcd) < 0) {
        fprintf(stderr, "Erro ao inicializar o LCD\n");
        close(fd_lcd);
        return EXIT_FAILURE;
    }

    // Configuração do PWM do buzzer
    setup_pwm_buzzer();

    // Loop principal
    while (1) {
        // Leitura do sensor de umidade digital
        int solo_seco = gpio_read_pin(GPIO_SENSOR_PIN);

        // Atualização do LCD
        lcd_clear_line(fd_lcd, 0);
        lcd_set_cursor(fd_lcd, 0, 0);
        if (solo_seco == 1) {
            lcd_print(fd_lcd, "Solo seco      ");
        } else {
            lcd_print(fd_lcd, "Solo umido     ");
        }

        lcd_clear_line(fd_lcd, 1);
        lcd_set_cursor(fd_lcd, 1, 0);
        if (bomba_ligada) {
            lcd_print(fd_lcd, "Bomba ligada    ");
        } else {
            lcd_print(fd_lcd, "Bomba desligada ");
        }

        // Controle automático da bomba
        if (solo_seco == 1 && !bomba_ligada) {
            gpio_write_pin(GPIO_RELE_PIN, "1");
            bomba_ligada = 1;
        } else if (solo_seco == 0 && bomba_ligada) {
            gpio_write_pin(GPIO_RELE_PIN, "0");
            bomba_ligada = 0;
        }

        // Controle manual da bomba via botão
        int botao_estado = gpio_read_pin(GPIO_BOTAO_PIN);
        if (botao_estado == 1 && botao_estado_anterior == 0) {
            bomba_ligada = !bomba_ligada;
            gpio_write_pin(GPIO_RELE_PIN, bomba_ligada ? "1" : "0");
        }
        botao_estado_anterior = botao_estado;

        // Controle do buzzer
        control_buzzer(bomba_ligada);
        usleep(800000); // Aguarda 0.8s antes da próxima leitura

        usleep(100000); // Aguarda 100ms antes da próxima leitura
    }

    // Desexportar GPIOs ao finalizar
    gpio_unexport(GPIO_RELE_PIN);
    gpio_unexport(GPIO_SENSOR_PIN);
    gpio_unexport(GPIO_BOTAO_PIN);

    close(fd_lcd);
    return EXIT_SUCCESS;
}
