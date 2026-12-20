/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dma.h"
#include "spi.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "W25Q64.h"
#include "stdio.h"
#include "string.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t tx_data=0;
uint8_t rx_data=0;
char command1[]="receivel";
char command2[]="transmit";
char command[128];
volatile uint16_t rx_len=0;
volatile uint8_t rx_flag=0;
char frame[128];
volatile uint16_t frame_len = 0;

/* USER CODE END PV */



HAL_StatusTypeDef res;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
int fputc(int ch,FILE *f)
{
	HAL_UART_Transmit(&huart1,(uint8_t*)&ch,1,100);
  return ch;
}
//static void UART_READ_COMMAND(char *buf,uint16_t size)
//{
//	uint16_t idx=0;
//	memset(buf,0,size);
//	while(idx<(uint16_t)(size-1))
//	{
//		 uint8_t ch=0;
//		//uint32_t timeout=(idx==0)?HAL_MAX_DELAY:1000;
//		if(HAL_UART_Receive(&huart1,&ch,1,HAL_MAX_DELAY)!=HAL_OK)
//		{ 
//			__HAL_UART_CLEAR_OREFLAG(&huart1);
//			break;
//		}
////		if(ch=='\r'||ch=='\n')
////		{
////			if(idx==0){
////				continue;
////			}else{
////				break;
////			}
//	//	}
//		buf[idx++]=(char)ch;
//		if (idx == 8)
//        {
//            break;
//        }
//	}
//	buf[idx]='\0';
//}、




/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_SPI1_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
	HAL_UART_Receive_DMA(&huart1,(uint8_t *)command,128);
	__HAL_UART_ENABLE_IT(&huart1,UART_IT_IDLE);
	

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		
		if(rx_flag)
		{
			char buf[108];
      uint16_t len;
      __disable_irq();
      len = frame_len;
      if (len > (128 - 1))
      {
        len =128-1;
      }
      memcpy(buf, (const void *)frame, len);
      buf[len] = '\0';
      rx_flag = 0;
      __enable_irq();
			printf("rx_len=%d:%s\r\n",rx_len,command);
		
		
		if(len>=9&&strncmp(buf,command1,8)==0){
//			if(HAL_UART_Receive(&huart1,&tx_data,1,HAL_MAX_DELAY)!=HAL_OK){
//				printf("UART_RX ERROR");
//				continue;
//			}
		tx_data=buf[8];
		
		if(w25q64_read_device_id()){
			printf("device_id error");
			continue;
		}
		if(w25q64_erase_sector(0)!=0){
			printf("erase error");
			continue;
		}
		if(w25q64_page_program(0,&tx_data,1)!=0){
			printf("program error");
			continue;
		}
		printf("write succeed:0x%02X\r\n",tx_data);
	}else if(len==8&&strncmp(buf,command2,8)==0){
		if(w25q64_read_data(0,&rx_data,1)!=0){
			printf("read error");
			continue;
		}
		if(HAL_UART_Transmit(&huart1,&rx_data,1,HAL_MAX_DELAY)!=0){
			printf("rx_data error");
		}
	}
	memset(command,0,128);
}
			
//while(1){
//uint8_t data=0;
//HAL_UART_Receive(&huart1,&data,1,HAL_MAX_DELAY);
//HAL_UART_Transmit(&huart1,&data,1,100);
//	}
//			
			
		
		
		
		
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
 }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
