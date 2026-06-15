#include "spi.h"

int main() {
    // Initialize SPI
    SPI_TypeDef *spi = (SPI_TypeDef *) SPI_BASE;
    SPI_HandleTypeDef *hspi = SPI_Init(spi, SPI_MODE_MASTER, SPI_BAUDRATEPRESCALER_2, SPI_DATASIZE_8BIT, SPI_FIRSTBIT_MSB, SPI_CLOCKPOLARITY_LOW, SPI_CLOCKPHASE_1EDGE, SPI_NSSMODE_OUTPUT);

    // Enable Rx and Tx interrupt
    SPI_EnableInterrupt(spi, true, true);

    // Write data
    SPI_Write(spi, 0x12);

    // Read data
    uint32_t data = SPI_Read(spi);

    // Print data
    printf("%x\n", data);

    // Disable Rx and Tx interrupt
    SPI_DisableInterrupt(spi, true, true);

    // DeInitialize SPI
    SPI_DeInit(spi);

    return 0;
}