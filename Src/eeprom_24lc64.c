/*
 * eeprom_24lc64.c
 *
 *  Created on: May 13, 2026
 *      Author: thadzy
 */


#include "eeprom_24lc64.h"

void EEPROM_WriteByte(I2C_HandleTypeDef *hi2c, uint16_t memAddr, uint8_t data)
{
    HAL_I2C_Mem_Write(hi2c, EEPROM_ADDR, memAddr,
                      I2C_MEMADD_SIZE_16BIT, &data, 1, HAL_MAX_DELAY);
    HAL_Delay(5);  // write cycle time 24LC64 = 5ms max
}

uint8_t EEPROM_ReadByte(I2C_HandleTypeDef *hi2c, uint16_t memAddr)
{
    uint8_t data = 0;
    HAL_I2C_Mem_Read(hi2c, EEPROM_ADDR, memAddr,
                     I2C_MEMADD_SIZE_16BIT, &data, 1, HAL_MAX_DELAY);
    return data;
}

void EEPROM_WriteUint16(I2C_HandleTypeDef *hi2c, uint16_t memAddr, uint16_t data)
{
    uint8_t buf[2] = { (data >> 8) & 0xFF, data & 0xFF };
    HAL_I2C_Mem_Write(hi2c, EEPROM_ADDR, memAddr,
                      I2C_MEMADD_SIZE_16BIT, buf, 2, HAL_MAX_DELAY);
    HAL_Delay(5);
}

uint16_t EEPROM_ReadUint16(I2C_HandleTypeDef *hi2c, uint16_t memAddr)
{
    uint8_t buf[2] = {0};
    HAL_I2C_Mem_Read(hi2c, EEPROM_ADDR, memAddr,
                     I2C_MEMADD_SIZE_16BIT, buf, 2, HAL_MAX_DELAY);
    return (uint16_t)(buf[0] << 8) | buf[1];
}
