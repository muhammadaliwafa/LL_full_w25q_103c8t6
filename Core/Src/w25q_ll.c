/*
 * w25q_ll.c
 *
 *  Created on: May 3, 2026
 *      Author: me
 */


#include "w25q_ll.h"

/* --- Macro Internal untuk CS --- */
#define CS_LOW()  LL_GPIO_ResetOutputPin(GPIOA, LL_GPIO_PIN_4)
#define CS_HIGH() LL_GPIO_SetOutputPin(GPIOA, LL_GPIO_PIN_4)

/* --- Fungsi SPI Transfer Internal --- */
static inline uint8_t SPI_Transfer(uint8_t data) {
    while (!LL_SPI_IsActiveFlag_TXE(SPI1));
    LL_SPI_TransmitData8(SPI1, data);
    while (!LL_SPI_IsActiveFlag_RXNE(SPI1));
    return LL_SPI_ReceiveData8(SPI1);
}

/* --- Menunggu Chip tidak sibuk (BUSY bit) --- */
static void W25Q_WaitReady(void) {
    uint8_t status;
    do {
        CS_LOW();
        SPI_Transfer(W25Q_CMD_READ_STATUS_1);
        status = SPI_Transfer(0xFF);
        CS_HIGH();
    } while (status & 0x01); // Bit 0 adalah BUSY
}

void W25Q_Init(void) {
    CS_HIGH();
    LL_mDelay(10);

    // Software Reset
    CS_LOW();
    SPI_Transfer(W25Q_CMD_RESET_EN);
    CS_HIGH();

    CS_LOW();
    SPI_Transfer(W25Q_CMD_RESET);
    CS_HIGH();

    LL_mDelay(1);
}

uint32_t W25Q_ReadID(void) {
    uint32_t id;
    CS_LOW();
    SPI_Transfer(W25Q_CMD_JEDEC_ID);
    id = SPI_Transfer(0xFF) << 16; // Manufacturer ID
    id |= SPI_Transfer(0xFF) << 8;  // Memory Type
    id |= SPI_Transfer(0xFF);       // Capacity
    CS_HIGH();
    return id;
}

/* --- Implementasi FAST READ --- */
void W25Q_FastRead(uint32_t addr, uint8_t *buf, uint32_t len) {
    CS_LOW();
    SPI_Transfer(W25Q_CMD_FAST_READ);

    // Kirim Alamat 24-bit
    SPI_Transfer((addr >> 16) & 0xFF);
    SPI_Transfer((addr >> 8) & 0xFF);
    SPI_Transfer(addr & 0xFF);

    // DUMMY BYTE (Wajib untuk Fast Read)
    SPI_Transfer(0xFF);

    // Baca Data
    for (uint32_t i = 0; i < len; i++) {
        buf[i] = SPI_Transfer(0xFF);
    }
    CS_HIGH();
}

void W25Q_EraseSector(uint32_t sectorAddr) {
    // Write Enable
    CS_LOW();
    SPI_Transfer(W25Q_CMD_WRITE_ENABLE);
    CS_HIGH();

    CS_LOW();
    SPI_Transfer(W25Q_CMD_SECTOR_ERASE);
    SPI_Transfer((sectorAddr >> 16) & 0xFF);
    SPI_Transfer((sectorAddr >> 8) & 0xFF);
    SPI_Transfer(sectorAddr & 0xFF);
    CS_HIGH();

    W25Q_WaitReady();
}

void W25Q_WritePage(uint32_t addr, uint8_t *buf, uint32_t len) {
    CS_LOW();
    SPI_Transfer(W25Q_CMD_WRITE_ENABLE);
    CS_HIGH();

    CS_LOW();
    SPI_Transfer(W25Q_CMD_PAGE_PROGRAM);
    SPI_Transfer((addr >> 16) & 0xFF);
    SPI_Transfer((addr >> 8) & 0xFF);
    SPI_Transfer(addr & 0xFF);

    for (uint32_t i = 0; i < len; i++) {
        SPI_Transfer(buf[i]);
    }
    CS_HIGH();

    W25Q_WaitReady();
}
