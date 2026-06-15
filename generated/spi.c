#include "spi.h"

// SPI handles array
SPI_HandleTypeDef hspi[4];

// SPI base address
#define SPI_BASE 0x50000000

SPI_HandleTypeDef* SPI_Init(SPI_TypeDef *Instance, uint32_t Mode, uint32_t BaudRatePrescaler, uint32_t DataSize, uint32_t FirstBit, uint32_t ClockPolarity, uint32_t ClockPhase, uint32_t NSSMode) {
    // Reset handle
    memset(&hspi, 0, sizeof(hspi));

    // Set Instance
    hspi[0].Instance = Instance;

    // Set Mode
    hspi[0].Mode = Mode;

    // Set BaudRatePrescaler
    hspi[0].BaudRatePrescaler = BaudRatePrescaler;

    // Set DataSize
    hspi[0].DataSize = DataSize;

    // Set FirstBit
    hspi[0].FirstBit = FirstBit;

    // Set ClockPolarity
    hspi[0].ClockPolarity = ClockPolarity;

    // Set ClockPhase
    hspi[0].ClockPhase = ClockPhase;

    // Set NSSMode
    hspi[0].NSSMode = NSSMode;

    // Set CR1
    Instance->CR1 = (Mode << 2) | (BaudRatePrescaler << 3) | (DataSize << 11) | (FirstBit << 7) | (ClockPolarity << 0) | (ClockPhase << 1);

    // Set CR2
    Instance->CR2 = (NSSMode << 2);

    // Reset BusyFlag
    hspi[0].BusyFlag = 0;

    // Return handle
    return &hspi[0];
}

void SPI_DeInit(SPI_TypeDef *Instance) {
    // Reset CR1
    Instance->CR1 = 0;

    // Reset CR2
    Instance->CR2 = 0;
}

void SPI_Write(SPI_TypeDef *Instance, uint32_t Data) {
    // Wait for busy
    while (Instance->SR & (1 << 0));

    // Write data
    Instance->DR = Data;
}

uint32_t SPI_Read(SPI_TypeDef *Instance) {
    // Wait for receive
    while (!(Instance->SR & (1 << 0)));

    // Read data
    return Instance->DR;
}

void SPI_EnableDMA(SPI_TypeDef *Instance, bool Rx, bool Tx) {
    // Enable Rx DMA
    if (Rx) {
        Instance->CR2 |= (1 << 0);
    }

    // Enable Tx DMA
    if (Tx) {
        Instance->CR2 |= (1 << 1);
    }
}

void SPI_DisableDMA(SPI_TypeDef *Instance, bool Rx, bool Tx) {
    // Disable Rx DMA
    if (Rx) {
        Instance->CR2 &= ~(1 << 0);
    }

    // Disable Tx DMA
    if (Tx) {
        Instance->CR2 &= ~(1 << 1);
    }
}

void SPI_EnableInterrupt(SPI_TypeDef *Instance, bool Rx, bool Tx) {
    // Enable Rx interrupt
    if (Rx) {
        Instance->IER |= (1 << 0);
    }

    // Enable Tx interrupt
    if (Tx) {
        Instance->IER |= (1 << 1);
    }
}

void SPI_DisableInterrupt(SPI_TypeDef *Instance, bool Rx, bool Tx) {
    // Disable Rx interrupt
    if (Rx) {
        Instance->IER &= ~(1 << 0);
    }

    // Disable Tx interrupt
    if (Tx) {
        Instance->IER &= ~(1 << 1);
    }
}

void SPI_IRQHandler(SPI_TypeDef *Instance) {
    // Check if Rx interrupt pending
    if (Instance->IFGR & (1 << 0)) {
        // Handle Rx interrupt
        Instance->IFGR &= ~(1 << 0);
    }

    // Check if Tx interrupt pending
    if (Instance->IFGR & (1 << 1)) {
        // Handle Tx interrupt
        Instance->IFGR &= ~(1 << 1);
    }
}