/*
 * w25q_ll.h
 *
 *  Created on: May 3, 2026
 *      Author: me
 */

#ifndef INC_W25Q_LL_H_
#define INC_W25Q_LL_H_

#include "main.h"

// W25Q Commands
#define W25Q_CMD_RESET_EN      0x66
#define W25Q_CMD_RESET         0x99
#define W25Q_CMD_JEDEC_ID      0x9F
#define W25Q_CMD_READ_STATUS_1 0x05
#define W25Q_CMD_WRITE_ENABLE  0x06
#define W25Q_CMD_FAST_READ     0x0B
#define W25Q_CMD_PAGE_PROGRAM  0x02
#define W25Q_CMD_SECTOR_ERASE  0x20

// Prototipe Fungsi
void W25Q_Init(void);
uint32_t W25Q_ReadID(void);
void W25Q_FastRead(uint32_t addr, uint8_t *buf, uint32_t len);
void W25Q_EraseSector(uint32_t sectorAddr);
void W25Q_WritePage(uint32_t addr, uint8_t *buf, uint32_t len);

#endif /* INC_W25Q_LL_H_ */
