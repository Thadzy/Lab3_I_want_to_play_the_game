#ifndef INC_MCP23S17_H_
#define INC_MCP23S17_H_

#include "main.h"

// Register addresses (IOCON.BANK = 0)
#define MCP_IODIRA   0x00
#define MCP_IODIRB   0x01
#define MCP_GPPUA    0x0C
#define MCP_GPPUB    0x0D
#define MCP_GPIOA    0x12
#define MCP_GPIOB    0x13
#define MCP_OLATA    0x14
#define MCP_OLATB    0x15

// SPI control byte (A2=A1=A0=0)
#define MCP_WRITE    0x40
#define MCP_READ     0x41

void MCP23S17_Init(SPI_HandleTypeDef *hspi, GPIO_TypeDef *csPort, uint16_t csPin);
void MCP23S17_WriteReg(uint8_t reg, uint8_t data);
uint8_t MCP23S17_ReadReg(uint8_t reg);
void MCP23S17_SetLEDs(uint8_t mask);
uint8_t MCP23S17_ReadButtons(void);

#endif
