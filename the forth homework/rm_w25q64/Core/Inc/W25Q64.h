#ifndef __W25Q64_H
#define __W25Q64_H
#ifdef __cplusplus
extern "C" {
#endif
/*1.include*/
#include "main.h"
#include "spi.h"
#include "stdio.h"
#include "gpio.h"
/*2.define*/
#define W25Q64_PIN_PORT GPIOA
#define W25Q64_PIN_CS GPIO_PIN_4
#define W25Q64_WRITE_ENABLE 0x06
#define W25Q64_WRITE_DISABLE 0x04
#define W25Q64_READ_REG1 0x05
#define W25Q64_READ_REG2 0x35
#define W25Q64_WRITE_REG 0x01
#define W25Q64_LOWREAD_DATA 0x03
#define W25Q64_FASTREAD_DATA 0x0B
#define W25Q64_PAGE_PROGRAM 0x02
#define W25Q64_READ_JEDECID 0x9F //读厂商地址
#define W25Q64_READ_UID 0x4B  //读设备地址
#define W25Q64_READ_MANUFACTURER_DEVICE 0x90 //读厂商和设备ID
#define W25Q64_SECTOR_ERASE 0x20
/*3.typedef*/
/*4.extern*/
extern SPI_HandleTypeDef hspi1;
/*function*/
int w25q64_read_device_id(void);
int w25q64_write_enable(void);
int w25q64_write_disable(void);
int w25q64_read_busy(void);
int w25q64_wait_busy(uint32_t time_out);
int w25q64_page_program(uint32_t address,uint8_t *data,uint32_t len);
int w25q64_erase_sector(uint32_t address);
int w25q64_read_data(uint32_t address,uint8_t *data,uint32_t len);
#ifdef __cplusplus
}
#endif
#endif /*__W25Q64_H*/
