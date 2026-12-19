#include <stdint.h>
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"
#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "st7789.h"
#include "m5pm1.h"

// Pinos I2C
#define SDA GPIO_NUM_47
#define SCL GPIO_NUM_48

// Pinos do Display
#define LCD_SCK  GPIO_NUM_40
#define LCD_MOSI GPIO_NUM_39
#define LCD_CS   GPIO_NUM_41
#define LCD_DC   GPIO_NUM_45
#define LCD_RST  GPIO_NUM_21
#define LCD_BL   GPIO_NUM_38

// Resolução do Display
#define LCD_WIDTH  135
#define LCD_HEIGHT 240

// Instâncias de Hardware
static st7789_t display;
static m5pm1_t pmic;

void app_main(void) {

    // Configuração do backlight
    gpio_config_t bl = {
        .pin_bit_mask = 1ULL << LCD_BL,
        .mode = GPIO_MODE_OUTPUT
    };

    ESP_ERROR_CHECK(gpio_config(&bl));
    ESP_ERROR_CHECK(gpio_set_level(LCD_BL, 0));

    // Inicialização do display
    st7789_init(
        &display,
        SPI2_HOST,
        LCD_SCK,
        LCD_MOSI,
        LCD_CS,
        LCD_DC,
        LCD_RST,
        LCD_WIDTH,
        LCD_HEIGHT
    );

    // Preenche a tela
    st7789_fill_screen(&display, COLOR_BLACK);

    // Desenha um retângulo
    st7789_fill_rect(
        &display, 5, 5, LCD_WIDTH - 10, 20, COLOR_BLUE
    );

    // Escreve textos
    st7789_draw_string(
        &display, 10, 10, "TFT LCD", COLOR_WHITE
    );

    st7789_draw_string(
        &display, 10, 35, "HELLO WORLD", COLOR_GREEN
    );

    // Liga o backlight
    ESP_ERROR_CHECK(gpio_set_level(LCD_BL, 1));
}