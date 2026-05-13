#include "mcp23s17.h"

static SPI_HandleTypeDef *_hspi;
static GPIO_TypeDef      *_csPort;
static uint16_t           _csPin;

void MCP23S17_Init(SPI_HandleTypeDef *hspi, GPIO_TypeDef *csPort, uint16_t csPin)
{
    _hspi   = hspi;
    _csPort = csPort;
    _csPin  = csPin;

    // GPIOB[0..3] = output (LED), rest = input
    // LED off = all high (active low)
    MCP23S17_WriteReg(MCP_OLATB, 0xFF);

    // GPIOA[0..1] = input (Button), enable pull-up
    MCP23S17_WriteReg(MCP_IODIRA, 0xFF);  // all input
    MCP23S17_WriteReg(MCP_GPPUA,  0x03);  // pull-up on GPA0, GPA1

    // LED off
    MCP23S17_WriteReg(MCP_OLATB, 0x00);
}

void MCP23S17_WriteReg(uint8_t reg, uint8_t data)
{
    uint8_t buf[3] = { MCP_WRITE, reg, data };
    HAL_GPIO_WritePin(_csPort, _csPin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(_hspi, buf, 3, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(_csPort, _csPin, GPIO_PIN_SET);
}

uint8_t MCP23S17_ReadReg(uint8_t reg)
{
    uint8_t tx[3] = { MCP_READ, reg, 0x00 };
    uint8_t rx[3] = { 0 };
    HAL_GPIO_WritePin(_csPort, _csPin, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(_hspi, tx, rx, 3, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(_csPort, _csPin, GPIO_PIN_SET);
    return rx[2];
}

void MCP23S17_SetLEDs(uint8_t mask)
{
    // active low: invert mask
    MCP23S17_WriteReg(MCP_OLATB, (~mask) & 0x0F);
}

uint8_t MCP23S17_ReadButtons(void)
{
    uint8_t val = MCP23S17_ReadReg(MCP_GPIOA);
    // active low: invert bit0 and bit1
    return (~val) & 0x03;
}
