/*
 * simon_game.c
 */

#include "simon_game.h"
#include <string.h>
#include <stdio.h>

static SPI_HandleTypeDef  *_hspi;
static GPIO_TypeDef       *_csPort;
static uint16_t            _csPin;
static I2C_HandleTypeDef  *_hi2c;
static UART_HandleTypeDef *_huart;

static uint8_t  sequence[MAX_LEVEL];
static uint16_t high_score = 0;

// ------------------------------------------------------------------ helpers

static void uart_print(const char *msg)
{
    HAL_UART_Transmit(_huart, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
}

static void uart_flush(void)
{
    uint8_t dummy;
    while (HAL_UART_Receive(_huart, &dummy, 1, 10) == HAL_OK) {}
}

static void wait_for_start(void)
{
    uint8_t rx = 0;
    uart_flush();
    uart_print("Press 's' to start...\r\n");
    while (rx != 's') {
        HAL_UART_Receive(_huart, &rx, 1, HAL_MAX_DELAY);
    }
}

static void show_led(uint8_t btn)
{
    MCP23S17_SetLEDs(btn == 0 ? 0x03 : 0x0C);
    HAL_Delay(400);
    MCP23S17_SetLEDs(0x00);
    HAL_Delay(200);
}

static void play_sequence(uint8_t level)
{
    for (uint8_t i = 0; i < level; i++) {
        show_led(sequence[i]);
    }
}

static uint8_t wait_button(void)
{
    uint8_t btn = 0xFF;
    while (btn == 0xFF) {
        uint8_t raw = MCP23S17_ReadButtons();
        if      (raw & 0x01) btn = 0;
        else if (raw & 0x02) btn = 1;
        HAL_Delay(20);
    }
    while (MCP23S17_ReadButtons()) HAL_Delay(20);
    return btn;
}

static void generate_sequence(uint8_t level)
{
    static uint16_t lfsr = 0xACE1;
    for (uint8_t i = 0; i < level; i++) {
        uint16_t bit = ((lfsr >> 0) ^ (lfsr >> 2) ^ (lfsr >> 3) ^ (lfsr >> 5)) & 1;
        lfsr = (lfsr >> 1) | (bit << 15);
        sequence[i] = lfsr & 0x01;
    }
}

static void save_high_score(uint16_t score)
{
    if (score > high_score) {
        high_score = score;
        EEPROM_WriteUint16(_hi2c, EEPROM_HS_ADDR, high_score);
        uart_print("New High Score!\r\n");
    }
}

static void game_over(uint16_t score)
{
    char buf[64];

    MCP23S17_SetLEDs(0x0F);
    HAL_Delay(1000);
    MCP23S17_SetLEDs(0x00);

    snprintf(buf, sizeof(buf), "Score: %d\r\n", score);
    uart_print(buf);

    save_high_score(score);

    snprintf(buf, sizeof(buf), "High Score: %d\r\n", high_score);
    uart_print(buf);

    HAL_Delay(500);
    uart_flush();
}

static void game_win(void)
{
    char buf[64];

    uart_print("YOU WIN!\r\n");

    for (int i = 0; i < 3; i++) {
        MCP23S17_SetLEDs(0x0F);
        HAL_Delay(200);
        MCP23S17_SetLEDs(0x00);
        HAL_Delay(200);
    }

    snprintf(buf, sizeof(buf), "Score: %d\r\n", (uint16_t)MAX_LEVEL);
    uart_print(buf);

    save_high_score(MAX_LEVEL);

    snprintf(buf, sizeof(buf), "High Score: %d\r\n", high_score);
    uart_print(buf);

    HAL_Delay(500);
    uart_flush();
}

// ------------------------------------------------------------------ public

void Simon_Init(SPI_HandleTypeDef *hspi, GPIO_TypeDef *csPort, uint16_t csPin,
                I2C_HandleTypeDef *hi2c, UART_HandleTypeDef *huart)
{
    _hspi   = hspi;
    _csPort = csPort;
    _csPin  = csPin;
    _hi2c   = hi2c;
    _huart  = huart;

    MCP23S17_Init(hspi, csPort, csPin);

    high_score = EEPROM_ReadUint16(hi2c, EEPROM_HS_ADDR);
    if (high_score == 0xFFFF) high_score = 0;
}

void Simon_Run(void)
{
    char buf[64];

    snprintf(buf, sizeof(buf), "\r\n=== SIMON SAYS ===\r\n");
    uart_print(buf);
    snprintf(buf, sizeof(buf), "High Score: %d\r\n", high_score);
    uart_print(buf);

    wait_for_start();

    for (uint8_t level = 1; level <= MAX_LEVEL; level++) {
        snprintf(buf, sizeof(buf), "\r\nLevel %d\r\n", level);
        uart_print(buf);

        generate_sequence(level);
        HAL_Delay(500);
        play_sequence(level);

        uint8_t failed = 0;
        for (uint8_t i = 0; i < level; i++) {
            uint8_t input = wait_button();

            if (input != sequence[i]) {
                uart_print("WRONG! Game Over\r\n");
                game_over(level - 1);
                failed = 1;
                break;
            }
        }

        if (failed) return;

        uart_print("Correct!\r\n");
    }

    game_win();
}
