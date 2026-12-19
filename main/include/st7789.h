#ifndef st7789_H
#define st7789_H

#include <stdint.h>
#include "driver/gpio.h"
#include "driver/spi_master.h"

// Comandos do ST7789
#define st7789_SWRESET  0x01  // Software Reset
#define st7789_SLPOUT   0x11  // Sleep Out
#define st7789_NORON    0x13  // Normal Display Mode On
#define st7789_INVON    0x21  // Display Inversion On
#define st7789_DISPON   0x29  // Display On
#define st7789_CASET    0x2A  // Column Address Set
#define st7789_RASET    0x2B  // Row Address Set
#define st7789_RAMWR    0x2C  // Memory Write
#define st7789_MADCTL   0x36  // Memory Data Access Control
#define st7789_COLMOD   0x3A  // Interface Pixel Format

// Cores Básicas RGB565
#define COLOR_BLACK   0x0000
#define COLOR_WHITE   0xFFFF
#define COLOR_RED     0xF800
#define COLOR_GREEN   0x07E0
#define COLOR_BLUE    0x001F

// Dimensões da memória gráfica (GRAM)
#define st7789_RAM_WIDTH  240
#define st7789_RAM_HEIGHT 320

// Estrutura do Display
// ST7789P3 possui uma memória gráfica (GRAM) de 240 × 320 pixels
typedef struct {
    spi_device_handle_t spi;
    gpio_num_t pin_dc;
    gpio_num_t pin_reset;
    uint16_t width;
    uint16_t height;
    uint16_t offset_x;
    uint16_t offset_y;
} st7789_t;

// Assinaturas das Funções (Padrão st7789_)
void st7789_init(st7789_t *dev, spi_host_device_t host, gpio_num_t sclk, gpio_num_t mosi, gpio_num_t cs, gpio_num_t dc, gpio_num_t rst, uint16_t width, uint16_t height);
void st7789_reset(st7789_t *dev);
void st7789_draw_pixel(st7789_t *dev, uint16_t x, uint16_t y, uint16_t color);
void st7789_fill_screen(st7789_t *dev, uint16_t color);
void st7789_fill_rect(st7789_t *dev, uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void st7789_draw_char(st7789_t *dev, uint16_t x, uint16_t y, char caractere, uint16_t color);
void st7789_draw_string(st7789_t *dev, uint16_t x, uint16_t y, const char *texto, uint16_t color);

#endif