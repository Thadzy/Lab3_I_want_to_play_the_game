#ifndef INC_EEPROM_24LC64_H_
#define INC_EEPROM_24LC64_H_

#include "main.h"

#define EEPROM_ADDR  0b10100000  // A2=A1=A0=0

void EEPROM_WriteByte(I2C_HandleTypeDef *hi2c, uint16_t memAddr, uint8_t data);
uint8_t EEPROM_ReadByte(I2C_HandleTypeDef *hi2c, uint16_t memAddr);
void EEPROM_WriteUint16(I2C_HandleTypeDef *hi2c, uint16_t memAddr, uint16_t data);
uint16_t EEPROM_ReadUint16(I2C_HandleTypeDef *hi2c, uint16_t memAddr);

#endif
