#include "W25Q64.h"
#include "spi.h"
#include "main.h"
#include "usart.h"
#include "string.h"
#define W25Q64_CS(x) HAL_GPIO_WritePin(W25Q64_PIN_PORT,W25Q64_PIN_CS,x?GPIO_PIN_SET:GPIO_PIN_RESET)
uint8_t manufacture;
uint8_t device;

//读设备和厂商ID
int w25q64_read_device_id(void)
{
	HAL_StatusTypeDef res;
	uint8_t tx_buf[6]={W25Q64_READ_MANUFACTURER_DEVICE,0xff,0xff,0x00,0xff,0xff};
	uint8_t rx_buf[6];
	W25Q64_CS(0);
	res=HAL_SPI_TransmitReceive(&hspi1,tx_buf,rx_buf,6,100);
	W25Q64_CS(1);
	if(res!=HAL_OK){
		return -1; //spi通信失败
	}
	manufacture=rx_buf[4];
	device=rx_buf[5];
	switch(device)
	{
		case 0x16:
		printf("This Flash is W25Q64\r\n");
		break;
		default:
			return -2;//未识别到指定设备
	}
	return 0;
}
//W25Q64写使能
int w25q64_write_enable(void)
{
	HAL_StatusTypeDef res;
	uint8_t tx_buf[1]={W25Q64_WRITE_ENABLE};
	W25Q64_CS(0);
	res=HAL_SPI_Transmit(&hspi1,tx_buf,1,100);
	W25Q64_CS(1);
	if(res!=HAL_OK){
		return -1;
	}
	return 0;
}
//W25Q64写禁止
int w25q64_write_disable(void)
{
	HAL_StatusTypeDef res;
	uint8_t tx_buf[1]={W25Q64_WRITE_DISABLE};
	W25Q64_CS(0);
	res=HAL_SPI_Transmit(&hspi1,tx_buf,1,100);
	W25Q64_CS(1);
	if(res!=HAL_OK){
		return -1;
	}
	return 0;
}	
//W25Q64读忙状态
int w25q64_read_busy(void)
{
	HAL_StatusTypeDef res;
	uint8_t tx_buf[2]={W25Q64_READ_REG1,0xff};
	uint8_t rx_buf[2];
	W25Q64_CS(0);
	res=HAL_SPI_TransmitReceive(&hspi1,tx_buf,rx_buf,2,100);
	W25Q64_CS(1);
	if(res!=HAL_OK){
		return -1;
	}
	return (rx_buf[1]&0x01)?1:0;
}
//W25Q64等待空闲
int w25q64_wait_busy(uint32_t time_out)
{
	uint32_t old_time=HAL_GetTick();
	for (;;)
  {
    int busy = w25q64_read_busy();
    if (busy < 0)
    {
      return -1;              
    }
    if (busy == 0)
    {
      return 0;
    }
    if ((HAL_GetTick() - old_time) > time_out)
    {
      return -1;
    }
  }
//	while(w25q64_read_busy()){
//		if(HAL_GetTick()-old_time>time_out){
//			return -1;
//		}
//	}
//	return 0;
}
//W25Q64页写
int w25q64_page_program(uint32_t address,uint8_t *data,uint32_t len)
{
	HAL_StatusTypeDef res;
	uint8_t tx_buf[4]={W25Q64_PAGE_PROGRAM,0x00,0x00,0x00};
	tx_buf[1]=(address>>16)&0xff;
	tx_buf[2]=(address>>8)&0xff;
	tx_buf[3]=address&0xff;
	 if (data == NULL || len == 0U || len > 256U)
  {
    return -2;
  }
  if (((address & 0xFFU) + len) > 256U)
  {
    return -2;  
  }
	if(w25q64_wait_busy(1000)!=0){
		return -1;
	}
	if(w25q64_write_enable()!=0){
		return -1;
	}
   W25Q64_CS(0);
	res=HAL_SPI_Transmit(&hspi1,tx_buf,4,100);
	if(res!=HAL_OK){
		return -1;
	}
	res=HAL_SPI_Transmit(&hspi1,data,len,100);
	W25Q64_CS(1);
	if(res!=HAL_OK){
		return -1;
	}
	if (w25q64_wait_busy(1000) != 0)  
  {
    return -1;
  }
	if(w25q64_write_disable()!=0){
		return -1;
	}
	return 0;
}
//w25q64扇区擦除
int w25q64_erase_sector(uint32_t address)
{
	HAL_StatusTypeDef res;
	uint8_t tx_buf[4]={W25Q64_SECTOR_ERASE,0x00,0x00,0x00};
	tx_buf[1]=(address>>16)&0xff;
	tx_buf[2]=(address>>8)&0xff;
	tx_buf[3]=address&0xff;
	if(w25q64_wait_busy(1000)!=0){
		return -1;
	}
	if(w25q64_write_enable()!=0){
		return -1;
	}
	W25Q64_CS(0);
	res=HAL_SPI_Transmit(&hspi1,tx_buf,4,100);
	W25Q64_CS(1);
	if(res!=HAL_OK){
		return -1;
	}
	if(w25q64_wait_busy(1000)!=0){
		return -1;
	}
	if(w25q64_write_disable()!=0){
		return -1;
	}
	return 0;
}
//W25Q64读取数据
int w25q64_read_data(uint32_t address,uint8_t *data,uint32_t len)
{
	HAL_StatusTypeDef res;
	uint8_t tx_buf[4]={W25Q64_LOWREAD_DATA,0x00,0x00,0x00};
	tx_buf[1]=(address>>16)&0xff;
	tx_buf[2]=(address>>8)&0xff;
	tx_buf[3]=address&0xff;
	if (data == NULL || len == 0U || len > 65535U)
  {
    return -2;
  }
	if(w25q64_wait_busy(1000)!=0){
		return -1;
	}
//	if(w25q64_write_enable()!=0){
//		return -1;
//	}
	W25Q64_CS(0);
	res=HAL_SPI_Transmit(&hspi1,tx_buf,4,100);
	if(res!=HAL_OK){
		return -1;
	}
	memset(data, 0xFF, len);
	res=HAL_SPI_Receive(&hspi1,data,len,100);
	W25Q64_CS(1);
//	if(res!=0){
//		return -1;
//	}
//	if(w25q64_wait_busy(1000)!=0){
//		return -1;
//	}
//	if(w25q64_write_disable()!=0){
//		return -1;
//	}
	return (res==HAL_OK)?0:-1;
}

	

	

	
	
	
		
	
	