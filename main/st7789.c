#include "st7789.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// Fontes 5x7 das letras A-Z
static const uint8_t fonte_A[7] = {0b01110, 0b10001, 0b10001, 0b11111, 0b10001, 0b10001, 0b10001};
static const uint8_t fonte_B[7] = {0b11110, 0b10001, 0b10001, 0b11110, 0b10001, 0b10001, 0b11110};
static const uint8_t fonte_C[7] = {0b01111, 0b10000, 0b10000, 0b10000, 0b10000, 0b10000, 0b01111};
static const uint8_t fonte_D[7] = {0b11110, 0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b11110};
static const uint8_t fonte_E[7] = {0b11111, 0b10000, 0b10000, 0b11110, 0b10000, 0b10000, 0b11111};
static const uint8_t fonte_F[7] = {0b11111, 0b10000, 0b10000, 0b11110, 0b10000, 0b10000, 0b10000};
static const uint8_t fonte_G[7] = {0b01111, 0b10000, 0b10000, 0b10011, 0b10001, 0b10001, 0b01110};
static const uint8_t fonte_H[7] = {0b10001, 0b10001, 0b10001, 0b11111, 0b10001, 0b10001, 0b10001};
static const uint8_t fonte_I[7] = {0b01110, 0b00100, 0b00100, 0b00100, 0b00100, 0b00100, 0b01110};
static const uint8_t fonte_J[7] = {0b00111, 0b00010, 0b00010, 0b00010, 0b00010, 0b10010, 0b01100};
static const uint8_t fonte_K[7] = {0b10001, 0b10010, 0b10100, 0b11000, 0b10100, 0b10010, 0b10001};
static const uint8_t fonte_L[7] = {0b10000, 0b10000, 0b10000, 0b10000, 0b10000, 0b10000, 0b11111};
static const uint8_t fonte_M[7] = {0b10001, 0b11011, 0b10101, 0b10101, 0b10001, 0b10001, 0b10001};
static const uint8_t fonte_N[7] = {0b10001, 0b11001, 0b10101, 0b10011, 0b10001, 0b10001, 0b10001};
static const uint8_t fonte_O[7] = {0b01110, 0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b01110};
static const uint8_t fonte_P[7] = {0b11110, 0b10001, 0b10001, 0b11110, 0b10000, 0b10000, 0b10000};
static const uint8_t fonte_Q[7] = {0b01110, 0b10001, 0b10001, 0b10001, 0b10101, 0b10010, 0b01101};
static const uint8_t fonte_R[7] = {0b11110, 0b10001, 0b10001, 0b11110, 0b10100, 0b10010, 0b10001};
static const uint8_t fonte_S[7] = {0b01111, 0b10000, 0b10000, 0b01110, 0b00001, 0b00001, 0b11110};
static const uint8_t fonte_T[7] = {0b11111, 0b00100, 0b00100, 0b00100, 0b00100, 0b00100, 0b00100};
static const uint8_t fonte_U[7] = {0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b01110};
static const uint8_t fonte_V[7] = {0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b01010, 0b00100};
static const uint8_t fonte_W[7] = {0b10001, 0b10001, 0b10001, 0b10101, 0b10101, 0b11011, 0b10001};
static const uint8_t fonte_X[7] = {0b10001, 0b10001, 0b01010, 0b00100, 0b01010, 0b10001, 0b10001};
static const uint8_t fonte_Y[7] = {0b10001, 0b10001, 0b01010, 0b00100, 0b00100, 0b00100, 0b00100};
static const uint8_t fonte_Z[7] = {0b11111, 0b00001, 0b00010, 0b00100, 0b01000, 0b10000, 0b11111};

static void st7789_command(st7789_t *dev, uint8_t command) {
    gpio_set_level(dev->pin_dc, 0);
    spi_transaction_t t = {
        .length = 8,
        .tx_buffer = &command
    };
    spi_device_transmit(dev->spi, &t);
}

static void st7789_data(st7789_t *dev, const uint8_t *data, int length) {
    gpio_set_level(dev->pin_dc, 1);
    spi_transaction_t t = {
        .length = length * 8,
        .tx_buffer = data
    };
    spi_device_transmit(dev->spi, &t);
}

static void st7789_data_byte(st7789_t *dev, uint8_t data) {
    st7789_data(dev, &data, 1);
}

void st7789_reset(st7789_t *dev) {
    gpio_set_level(dev->pin_reset, 0);
    vTaskDelay(pdMS_TO_TICKS(100));
    gpio_set_level(dev->pin_reset, 1);
    vTaskDelay(pdMS_TO_TICKS(100));
}

static void st7789_set_window(st7789_t *dev, uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
    uint8_t data[4];

    // Aplica o offset da memória gráfica
    x0 += dev->offset_x;
    x1 += dev->offset_x;
    y0 += dev->offset_y;
    y1 += dev->offset_y;

    st7789_command(dev, st7789_CASET);
    data[0] = x0 >> 8; data[1] = x0 & 0xFF;
    data[2] = x1 >> 8; data[3] = x1 & 0xFF;
    st7789_data(dev, data, 4);

    st7789_command(dev, st7789_RASET);
    data[0] = y0 >> 8; data[1] = y0 & 0xFF;
    data[2] = y1 >> 8; data[3] = y1 & 0xFF;
    st7789_data(dev, data, 4);

    st7789_command(dev, st7789_RAMWR);
}

void st7789_draw_pixel(st7789_t *dev, uint16_t x, uint16_t y, uint16_t color) {
    if (x >= dev->width || y >= dev->height) return;

    st7789_set_window(dev, x, y, x, y);
    uint8_t data[2] = { color >> 8, color & 0xFF };
    st7789_data(dev, data, 2);
}

void st7789_fill_rect(st7789_t *dev, uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
    // Verifica se o retângulo possui dimensões válidas
    if (w == 0 || h == 0) return;

    // Verifica se o ponto inicial está fora da tela
    if (x >= dev->width || y >= dev->height) return;

    // Limita a largura ao espaço disponível
    if (x + w > dev->width)
        w = dev->width - x;

    // Limita a altura ao espaço disponível
    if (y + h > dev->height)
        h = dev->height - y;

    st7789_set_window(dev, x, y, x + w - 1, y + h - 1);

    uint8_t buffer[w * 2];
    for (int i = 0; i < w; i++) {
        buffer[i * 2] = color >> 8;
        buffer[i * 2 + 1] = color & 0xFF;
    }

    for (int row = 0; row < h; row++) {
        st7789_data(dev, buffer, sizeof(buffer));
    }
}

void st7789_fill_screen(st7789_t *dev, uint16_t color) {
    st7789_fill_rect(dev, 0, 0, dev->width, dev->height, color);
}

void st7789_draw_char(st7789_t *dev, uint16_t x, uint16_t y, char caractere, uint16_t color) {
    const uint8_t *fonte = NULL;

    switch (caractere) {
        case 'A': fonte = fonte_A; break;
        case 'B': fonte = fonte_B; break;
        case 'C': fonte = fonte_C; break;
        case 'D': fonte = fonte_D; break;
        case 'E': fonte = fonte_E; break;
        case 'F': fonte = fonte_F; break;
        case 'G': fonte = fonte_G; break;
        case 'H': fonte = fonte_H; break;
        case 'I': fonte = fonte_I; break;
        case 'J': fonte = fonte_J; break;
        case 'K': fonte = fonte_K; break;
        case 'L': fonte = fonte_L; break;
        case 'M': fonte = fonte_M; break;
        case 'N': fonte = fonte_N; break;
        case 'O': fonte = fonte_O; break;
        case 'P': fonte = fonte_P; break;
        case 'Q': fonte = fonte_Q; break;
        case 'R': fonte = fonte_R; break;
        case 'S': fonte = fonte_S; break;
        case 'T': fonte = fonte_T; break;
        case 'U': fonte = fonte_U; break;
        case 'V': fonte = fonte_V; break;
        case 'W': fonte = fonte_W; break;
        case 'X': fonte = fonte_X; break;
        case 'Y': fonte = fonte_Y; break;
        case 'Z': fonte = fonte_Z; break;
        default: return;
    }

    for (int linha = 0; linha < 7; linha++) {
        uint8_t bits = fonte[linha];
        for (int coluna = 0; coluna < 5; coluna++) {
            if (bits & (1 << (4 - coluna))) {
                st7789_draw_pixel(dev, x + coluna, y + linha, color);
            }
        }
    }
}

void st7789_draw_string(st7789_t *dev, uint16_t x, uint16_t y, const char *texto, uint16_t color) {
    while (*texto) {
        st7789_draw_char(dev, x, y, *texto, color);
        x += 6;
        texto++;
    }
}

// ST7789P3 possui uma memória gráfica (GRAM) de 240 × 320 pixels
void st7789_init(st7789_t *dev, spi_host_device_t host, gpio_num_t sclk, gpio_num_t mosi, gpio_num_t cs, gpio_num_t dc, gpio_num_t rst, uint16_t width, uint16_t height) {
    dev->pin_dc = dc;
    dev->pin_reset = rst;
    dev->width = width;
    dev->height = height;
    dev->offset_x = (st7789_RAM_WIDTH - width) / 2;
    dev->offset_y = (st7789_RAM_HEIGHT - height) / 2;

    gpio_set_direction(dc, GPIO_MODE_OUTPUT);
    gpio_set_direction(rst, GPIO_MODE_OUTPUT);

    spi_bus_config_t buscfg = {
        .sclk_io_num = sclk,
        .mosi_io_num = mosi,
        .miso_io_num = -1,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = dev->width * 2
    };

    spi_device_interface_config_t devcfg = {
        .clock_speed_hz = 10 * 1000 * 1000,
        .mode = 0,
        .spics_io_num = cs,
        .queue_size = 1
    };

    ESP_ERROR_CHECK(spi_bus_initialize(host, &buscfg, SPI_DMA_CH_AUTO));
    ESP_ERROR_CHECK(spi_bus_add_device(host, &devcfg, &dev->spi));

    // Reset físico do controlador
    st7789_reset(dev);

    // Reset por software
    st7789_command(dev, st7789_SWRESET);
    vTaskDelay(pdMS_TO_TICKS(150));

    // Retira o controlador do modo de repouso
    st7789_command(dev, st7789_SLPOUT);
    vTaskDelay(pdMS_TO_TICKS(150));

    // Configura o formato de cores RGB565 (16 bits)
    st7789_command(dev, st7789_COLMOD);
    st7789_data_byte(dev, 0x55);
    vTaskDelay(pdMS_TO_TICKS(10));

    // Configura a orientação da memória gráfica
    st7789_command(dev, st7789_MADCTL);
    st7789_data_byte(dev, 0x00);

    // Habilita a inversão do display
    st7789_command(dev, st7789_INVON);

    // Habilita o modo de exibição normal
    st7789_command(dev, st7789_NORON);

    // Liga o display
    st7789_command(dev, st7789_DISPON);
    vTaskDelay(pdMS_TO_TICKS(100));
}