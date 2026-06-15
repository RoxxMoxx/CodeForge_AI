#ifndef SPI_H
#define SPI_H

#include <stdint.h>
#include <stdbool.h>

// SPI Register Structure
typedef struct {
    uint32_t CR1;         // Control Register 1
    uint32_t CR2;         // Control Register 2
    uint32_t SR;         // Status Register
    uint32_t DR;         // Data Register
    uint32_t CRCPR;      // CRC Polynomial Register
    uint32_t RXCRCR;     // RX CRC Register
    uint32_t TXCRCR;     // TX CRC Register
    uint32_t I2SCFGR;    // I2S Configuration Register
    uint32_t I2SPR;      // I2S Prescaler Register
    uint32_t reserved1;
    uint32_t reserved2;
    uint32_t reserved3;
    uint32_t IER;        // Interrupt Enable Register
    uint32_t ICR;        // Interrupt Clear Register
    uint32_t IPR;        // Interrupt Priority Register
    uint32_t IFGR;       // Interrupt Flag Register
} SPI_TypeDef;

// SPI Handle Structure
typedef struct {
    SPI_TypeDef *Instance;
    uint32_t Mode;
    uint32_t BaudRatePrescaler;
    uint32_t DataSize;
    uint32_t FirstBit;
    uint32_t ClockPolarity;
    uint32_t ClockPhase;
    uint32_t NSSMode;
    uint32_t BusyFlag;
} SPI_HandleTypeDef;

// SPI Mode
#define SPI_MODE_MASTER 0x00
#define SPI_MODE_SLAVE 0x01

// SPI BaudRatePrescaler
#define SPI_BAUDRATEPRESCALER_2 0x00
#define SPI_BAUDRATEPRESCALER_4 0x01
#define SPI_BAUDRATEPRESCALER_8 0x02
#define SPI_BAUDRATEPRESCALER_16 0x03
#define SPI_BAUDRATEPRESCALER_32 0x04
#define SPI_BAUDRATEPRESCALER_64 0x05
#define SPI_BAUDRATEPRESCALER_128 0x06
#define SPI_BAUDRATEPRESCALER_256 0x07

// SPI DataSize
#define SPI_DATASIZE_8BIT 0x00
#define SPI_DATASIZE_16BIT 0x01

// SPI FirstBit
#define SPI_FIRSTBIT_MSB 0x00
#define SPI_FIRSTBIT_LSB 0x01

// SPI ClockPolarity
#define SPI_CLOCKPOLARITY_LOW 0x00
#define SPI_CLOCKPOLARITY_HIGH 0x01

// SPI ClockPhase
#define SPI_CLOCKPHASE_1EDGE 0x00
#define SPI_CLOCKPHASE_2EDGE 0x01

// SPI NSSMode
#define SPI_NSSMODE_OUTPUT 0x00
#define SPI_NSSMODE_INPUT 0x01

// Function prototypes
SPI_HandleTypeDef* SPI_Init(SPI_TypeDef *Instance, uint32_t Mode, uint32_t BaudRatePrescaler, uint32_t DataSize, uint32_t FirstBit, uint32_t ClockPolarity, uint32_t ClockPhase, uint32_t NSSMode);
void SPI_DeInit(SPI_TypeDef *Instance);
void SPI_Write(SPI_TypeDef *Instance, uint32_t Data);
uint32_t SPI_Read(SPI_TypeDef *Instance);
void SPI_EnableDMA(SPI_TypeDef *Instance, bool Rx, bool Tx);
void SPI_DisableDMA(SPI_TypeDef *Instance, bool Rx, bool Tx);
void SPI_EnableInterrupt(SPI_TypeDef *Instance, bool Rx, bool Tx);
void SPI_DisableInterrupt(SPI_TypeDef *Instance, bool Rx, bool Tx);
void SPI_IRQHandler(SPI_TypeDef *Instance);

#endif // SPI_H