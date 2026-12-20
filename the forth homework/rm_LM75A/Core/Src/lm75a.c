#include "LM75A.H"
#define LM75A_ADDRESS 0X90
float LM75A_Readtemperature(I2C_HandleTypeDef *hi2c1){
	uint8_t readbuf[2];
	int16_t raw;
	float temperature;
  if(HAL_I2C_Mem_Read(hi2c1,LM75A_ADDRESS,0X00,I2C_MEMADD_SIZE_8BIT,readbuf,2,100)!=HAL_OK){
		return -999.0f;
	}else{
			raw=(int16_t)(readbuf[0]<<8)|readbuf[1];
      raw>>=5;
			temperature=raw*0.125;
		return temperature;
	}
}
	

	
	