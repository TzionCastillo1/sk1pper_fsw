/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "cli.h"
#include "param_mgr.h"
#include "sensor_mgr.h"
#include <mavlink.h>
#include "printf/printf.h"
#include "link_mgr.h"
#include "flight_mgr.h"
#include "i_msgs.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
typedef StaticTask_t osStaticThreadDef_t;
typedef StaticQueue_t osStaticMessageQDef_t;
typedef StaticSemaphore_t osStaticMutexDef_t;
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
#define CLI_CMD_LINE_BUFF 256
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
uint32_t defaultTaskBuffer[ 128 ];
osStaticThreadDef_t defaultTaskControlBlock;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .cb_mem = &defaultTaskControlBlock,
  .cb_size = sizeof(defaultTaskControlBlock),
  .stack_mem = &defaultTaskBuffer[0],
  .stack_size = sizeof(defaultTaskBuffer),
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for cli */
osThreadId_t cliHandle;
uint32_t cliBuffer[ 1024 ];
osStaticThreadDef_t cliControlBlock;
const osThreadAttr_t cli_attributes = {
  .name = "cli",
  .cb_mem = &cliControlBlock,
  .cb_size = sizeof(cliControlBlock),
  .stack_mem = &cliBuffer[0],
  .stack_size = sizeof(cliBuffer),
  .priority = (osPriority_t) osPriorityBelowNormal1,
};
/* Definitions for housekeeper */
osThreadId_t housekeeperHandle;
uint32_t housekeeperBuffer[ 1024 ];
osStaticThreadDef_t housekeeperControlBlock;
const osThreadAttr_t housekeeper_attributes = {
  .name = "housekeeper",
  .cb_mem = &housekeeperControlBlock,
  .cb_size = sizeof(housekeeperControlBlock),
  .stack_mem = &housekeeperBuffer[0],
  .stack_size = sizeof(housekeeperBuffer),
  .priority = (osPriority_t) osPriorityBelowNormal2,
};
/* Definitions for flight_mgr */
osThreadId_t flight_mgrHandle;
uint32_t flight_mgrBuffer[ 2048 ];
osStaticThreadDef_t flight_mgrControlBlock;
const osThreadAttr_t flight_mgr_attributes = {
  .name = "flight_mgr",
  .cb_mem = &flight_mgrControlBlock,
  .cb_size = sizeof(flight_mgrControlBlock),
  .stack_mem = &flight_mgrBuffer[0],
  .stack_size = sizeof(flight_mgrBuffer),
  .priority = (osPriority_t) osPriorityHigh,
};
/* Definitions for link_mgr */
osThreadId_t link_mgrHandle;
uint32_t link_mgrBuffer[ 1024 ];
osStaticThreadDef_t link_mgrControlBlock;
const osThreadAttr_t link_mgr_attributes = {
  .name = "link_mgr",
  .cb_mem = &link_mgrControlBlock,
  .cb_size = sizeof(link_mgrControlBlock),
  .stack_mem = &link_mgrBuffer[0],
  .stack_size = sizeof(link_mgrBuffer),
  .priority = (osPriority_t) osPriorityBelowNormal,
};
/* Definitions for fm_queue */
osMessageQueueId_t fm_queueHandle;
uint8_t fm_queueBuffer[ 4 * sizeof(i_msgs_fm_t) ];
osStaticMessageQDef_t fm_queueControlBlock;
const osMessageQueueAttr_t fm_queue_attributes = {
  .name = "fm_queue",
  .cb_mem = &fm_queueControlBlock,
  .cb_size = sizeof(fm_queueControlBlock),
  .mq_mem = &fm_queueBuffer,
  .mq_size = sizeof(fm_queueBuffer)
};
/* Definitions for test_mutex */
osMutexId_t test_mutexHandle;
osStaticMutexDef_t test_mutexControlBlock;
const osMutexAttr_t test_mutex_attributes = {
  .name = "test_mutex",
  .cb_mem = &test_mutexControlBlock,
  .cb_size = sizeof(test_mutexControlBlock),
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void start_cli(void *argument);
void start_hk(void *argument);
void start_fm(void *argument);
void start_lm(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */
  /* Create the mutex(es) */
  /* creation of test_mutex */
  test_mutexHandle = osMutexNew(&test_mutex_attributes);

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of fm_queue */
  fm_queueHandle = osMessageQueueNew(4, sizeof(i_msgs_fm_t), &fm_queue_attributes);
  if(fm_queueHandle == NULL)
  {
    printf_("fm queue not created, handle failure");
  }

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of cli */
  cliHandle = osThreadNew(start_cli, NULL, &cli_attributes);

  /* creation of housekeeper */
  housekeeperHandle = osThreadNew(start_hk, NULL, &housekeeper_attributes);

  /* creation of flight_mgr */
  flight_mgrHandle = osThreadNew(start_fm, NULL, &flight_mgr_attributes);

  /* creation of link_mgr */
  link_mgrHandle = osThreadNew(start_lm, NULL, &link_mgr_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_start_cli */
/**
* @brief Function implementing the cli thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_start_cli */
void start_cli(void *argument)
{
  /* USER CODE BEGIN start_cli */
  //Start CLI UART
  HAL_UART_Receive_IT(&huart1, uart1_rxbuff, 1);
  cli_init();

  char cmd_line[CLI_CMD_LINE_BUFF];
  char *argv[CLI_MAX_LINE_LEN];
  /* Infinite loop */
  for(;;)
  {
    int cli_ret = cli_ringbuff_to_str(cmd_line);
    if(cli_ret)
    {
      int argc = cli_tokenizer(cmd_line, argv);
      cli_invoker(argc, argv);
    }
    osDelay(100);
  }
  /* USER CODE END start_cli */
}

/* USER CODE BEGIN Header_start_hk */
/**
* @brief Function implementing the housekeeper thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_start_hk */
void start_hk(void *argument)
{
  /* USER CODE BEGIN start_hk */
  param_mgr_init();
  osDelay(10);
  param_mgr_load();

  /* Infinite loop */;
  for(;;)
  {
    osDelay(100);
  }
  /* USER CODE END start_hk */
}

/* USER CODE BEGIN Header_start_fm */
/**
* @brief Function implementing the flight_mgr thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_start_fm */
void start_fm(void *argument)
{
  /* USER CODE BEGIN start_fm */
  //Base rate of 200Hz, should probably not be hardcoded like this
  int base_period_ticks = 5;
  int start_tick = osKernelGetTickCount();
  int next_tick = start_tick + base_period_ticks;

  error_t status = flight_mgr_init();

  if (status != ERROR_OK)
  {
      printf_("FLight Manager Error: %d\r\n", status);
  }


  /* Infinite loop */
  for(;;)
  {

    int now = osKernelGetTickCount();
    int wait = (int32_t)(next_tick - now) > 0 ? next_tick - now : 0;

    /**
     * TODO:
     * add code to fetch from the queue(s) 
     * 
     */
    i_msgs_fm_t msg;
    int status;
    if ( (status = osMessageQueueGet(fm_queueHandle, &msg, NULL, 0)) == osOK)
    {
      printf_("Flight Manager: Event Received\r\n");
      flight_mgr_evt_handler(&msg);
    }
    //else if (status != osErrorResource)
    //{
    //  printf_("Flight Manager: Error: %d\r\n", status);
    //}

    
    now = osKernelGetTickCount();
    if ((int32_t)(now - next_tick) >= 0)
    {
      next_tick += base_period_ticks;
      flight_mgr_tick_handler(now - start_tick);
    }
    osDelayUntil(next_tick);
  }
  /* USER CODE END start_fm */
}

/* USER CODE BEGIN Header_start_lm */
/**
* @brief Function implementing the link_mgr thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_start_lm */
void start_lm(void *argument)
{
  /* USER CODE BEGIN start_lm */
  //Base rate of 10Hz
  const uint32_t base_period_ticks = 100;
  const uint32_t period_ticks_5Hz = 200;
  const uint32_t period_ticks_1Hz = 1000;
  uint32_t start_tick = osKernelGetTickCount();
  uint32_t new_tick;

  //Need some way to wait until the sensors are initialized
  float alt_at_boot;
  sensormgr_get_baro_alt(&alt_at_boot);

  link_mgr_init(fm_queueHandle);


  /* Infinite loop */
  for(;;)
  {
    new_tick = osKernelGetTickCount();

    /******** Insert Base-frequency code ***************/
    link_mgr_rx_msg_process();
    link_mgr_tx_msgs(new_tick - start_tick);
    osDelayUntil(new_tick + base_period_ticks); 
    BSP_LED_Toggle(LED_BLUE);
  }
  /* USER CODE END start_lm */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

