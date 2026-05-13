/*
 * simon_game.h
 *
 *  Created on: May 13, 2026
 *      Author: thadzy
 */

#ifndef INC_SIMON_GAME_H_
#define INC_SIMON_GAME_H_

#include "main.h"
#include "mcp23s17.h"
#include "eeprom_24lc64.h"

#define MAX_LEVEL     20
#define EEPROM_HS_ADDR  0x0000

void Simon_Init(SPI_HandleTypeDef *hspi, GPIO_TypeDef *csPort, uint16_t csPin,
                I2C_HandleTypeDef *hi2c, UART_HandleTypeDef *huart);
void Simon_Run(void);

#endif
