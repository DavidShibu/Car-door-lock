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
#include "i2c-lcd.h"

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
/* USER CODE BEGIN Variables */
uint8_t vehicle_speed_high = 0; // 0 = Low Speed, 1 = High Speed
uint8_t crash_detected = 0;
uint8_t doors_locked = 0;
uint8_t system_locked = 0;
uint8_t door_closed = 1;
uint8_t fire_detected = 0;
uint8_t engine_on = 0;

/* USER CODE END Variables */
osThreadId defaultTaskHandle;
osThreadId Task1_DoorHandle;
osThreadId Task2_LockHandle;
osThreadId Task3_IgnitionHandle;
osThreadId Task4_CrashHandle;
osThreadId Task5_FireHandle;
osThreadId Task6_SpeedHandle;

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void const * argument);
void StartTask02(void const * argument);
void StartTask03(void const * argument);
void StartTask04(void const * argument);
void StartTask05(void const * argument);
void StartTask06(void const * argument);
void StartTask07(void const * argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* GetIdleTaskMemory prototype (linked to static allocation support) */
void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize );

/* USER CODE BEGIN GET_IDLE_TASK_MEMORY */
static StaticTask_t xIdleTaskTCBBuffer;
static StackType_t xIdleStack[configMINIMAL_STACK_SIZE];

void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize )
{
  *ppxIdleTaskTCBBuffer = &xIdleTaskTCBBuffer;
  *ppxIdleTaskStackBuffer = &xIdleStack[0];
  *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
  /* place for user code */
}
/* USER CODE END GET_IDLE_TASK_MEMORY */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of defaultTask */
  osThreadDef(defaultTask, StartDefaultTask, osPriorityNormal, 0, 128);
  defaultTaskHandle = osThreadCreate(osThread(defaultTask), NULL);

  /* definition and creation of Task1_Door */
  osThreadDef(Task1_Door, StartTask02, osPriorityLow, 0, 128);
  Task1_DoorHandle = osThreadCreate(osThread(Task1_Door), NULL);

  /* definition and creation of Task2_Lock */
  osThreadDef(Task2_Lock, StartTask03, osPriorityLow, 0, 128);
  Task2_LockHandle = osThreadCreate(osThread(Task2_Lock), NULL);

  /* definition and creation of Task3_Ignition */
  osThreadDef(Task3_Ignition, StartTask04, osPriorityNormal, 0, 128);
  Task3_IgnitionHandle = osThreadCreate(osThread(Task3_Ignition), NULL);

  /* definition and creation of Task4_Crash */
  osThreadDef(Task4_Crash, StartTask05, osPriorityHigh, 0, 128);
  Task4_CrashHandle = osThreadCreate(osThread(Task4_Crash), NULL);

  /* definition and creation of Task5_Fire */
  osThreadDef(Task5_Fire, StartTask06, osPriorityHigh, 0, 128);
  Task5_FireHandle = osThreadCreate(osThread(Task5_Fire), NULL);

  /* definition and creation of Task6_Speed */
  osThreadDef(Task6_Speed, StartTask07, osPriorityAboveNormal, 0, 128);
  Task6_SpeedHandle = osThreadCreate(osThread(Task6_Speed), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void const * argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartTask02 */
/**
* @brief Function implementing the Task1_Door thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTask02 */
void StartTask02(void const * argument)
{
/* USER CODE BEGIN StartTask02 */
  /* Infinite loop */
  for(;;)
  {
    // PA0 is the IR Sensor. LOW (RESET) means obstacle detected (Door Closed)
    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET) {
        if (door_closed == 0) { 
            door_closed = 1;
            lcd_clear();
            lcd_send_string("Door: CLOSED");
        }
    } else {
        // HIGH means nothing in front of sensor (Door Open)
        if (door_closed == 1) { 
            door_closed = 0;
            lcd_clear();
            lcd_send_string("Door: OPEN");
            lcd_send_cmd(0xC0); 
            lcd_send_string("System Unlocked");
        }
    }
    osDelay(100); // Check the sensor 10 times a second
  }
/* USER CODE END StartTask02 */
}

/* USER CODE BEGIN Header_StartTask03 */
void StartTask03(void const * argument)
{
 /* USER CODE BEGIN StartTask03 */
  /* Task2_Lock Logic */
	for(;;)
		{
			if (fire_detected == 1) {
					// DO NOTHING. The Fire Task has taken full control of the doors and LEDs.
					osDelay(100); 
					continue; // Skip the rest of the loop
			}
			else if (crash_detected == 1) {
        // EMERGENCY OVERRIDE: Always unlock during a crash
        if (doors_locked == 1) {
            doors_locked = 0;
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET); // Green LED OFF
            lcd_send_cmd(0xC0); // Second line
            lcd_send_string("DOORS: UNLOCKED ");
        }
    }
    else if (door_closed == 0) {
        // DOOR OPEN OVERRIDE: Force unlock if door is physically open
        if (doors_locked == 1) {
            doors_locked = 0;
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET); // Green LED OFF
        }
    }
    else if (vehicle_speed_high == 1 && doors_locked == 0 && door_closed == 1) {
        // AUTO-LOCK: Lock doors when speed is high AND door is closed
        doors_locked = 1;
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_SET); // Turn on Green LED (Locked)
        lcd_clear();
        lcd_send_string("SPEED SET: HIGH");
        lcd_send_cmd(0xC0);
        lcd_send_string("DOORS: LOCKED   ");
    }
    else if (vehicle_speed_high == 0 && doors_locked == 1) {
        // AUTO-UNLOCK: Unlock when car slows down
        doors_locked = 0;
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET); // Green LED OFF
        lcd_clear();
        lcd_send_string("SPEED SET: LOW");
        lcd_send_cmd(0xC0);
        lcd_send_string("DOORS: UNLOCKED ");
    }

    osDelay(200); // Check every 200ms
  }
/* USER CODE END StartTask03 */
}

/* USER CODE BEGIN Header_StartTask04 */
void StartTask04(void const * argument)
{
/* USER CODE BEGIN StartTask04 */
  /* Task3_Ignition Logic */
  
  // -- THE BYPASS HACK: Manually configure PA7 with a Pull-Up --
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  GPIO_InitStruct.Pin = GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
  // -----------------------------------------------------------

  uint8_t last_ign_button = GPIO_PIN_SET; 

  for(;;)
  {
    // Read the Ignition button on PA7 (D11)
    uint8_t current_ign_button = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7);

    if (current_ign_button == GPIO_PIN_RESET && last_ign_button == GPIO_PIN_SET) {
        
        if (engine_on == 0) {
            engine_on = 1; // Start Engine
            lcd_clear();
            lcd_send_string("ENGINE: STARTED");
            osDelay(1500); // Hold message on screen for 1.5 seconds
        } else {
            engine_on = 0; // Stop Engine
            vehicle_speed_high = 0; // Force speed to zero!
            
            lcd_clear();
            lcd_send_string("ENGINE: STOPPED");
            osDelay(1500);
        }
    }
    
    last_ign_button = current_ign_button;
    osDelay(50); 
  }
/* USER CODE END StartTask04 */
}

/* USER CODE BEGIN Header_StartTask05 */
void StartTask05(void const * argument)
{
  /* USER CODE BEGIN StartTask05 */
  /* This is the true Task4_Crash */
  for(;;)
  {
    // Check if the Crash button (PA4 / A2) is pressed
    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_4) == GPIO_PIN_RESET && crash_detected == 0) {
        crash_detected = 1; 
        
        lcd_clear();
        lcd_send_string("CRASH DETECTED!");
        
        if (vehicle_speed_high == 1) {
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_SET); 
            lcd_send_cmd(0xC0); 
            lcd_send_string("High Spd: IMMED");
        } 
        else {
            lcd_send_cmd(0xC0);
            lcd_send_string("Low Spd: DELAY");
            
            osDelay(3000); 
            
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_SET); 
            lcd_clear();
            lcd_send_string("Emergency Active");
        }
    }
    osDelay(50); 
  }
  /* USER CODE END StartTask05 */
}

/* USER CODE BEGIN Header_StartTask06 */
void StartTask06(void const * argument)
{
/* USER CODE BEGIN StartTask06 */
  for(;;)
  {
    // Fire Sensor connected to PA1 (A1). LOW (RESET) means FIRE DETECTED!
    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1) == GPIO_PIN_RESET) {
        
        // EVACUATION PROTOCOL
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_SET);   // Red Emergency LED ON
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET); // Green Lock LED OFF (Force Unlock)
        
        lcd_clear();
        lcd_send_string("FIRE DETECTED!");
        lcd_send_cmd(0xC0);
        lcd_send_string("EVACUATE IMMEDIATELY");
        
        // Hold the alarm state for 3 seconds before re-checking
        osDelay(3000); 
    }
    
    osDelay(100); // Check for fire 10 times a second
  }
/* USER CODE END StartTask06 */
}

/* USER CODE BEGIN Header_StartTask07 */
void StartTask07(void const * argument)
{
/* USER CODE BEGIN StartTask07 */
  /* Task6_Speed */
  uint8_t last_button_state = GPIO_PIN_SET; 

  for(;;)
  {
    uint8_t current_button_state = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13);

    if (current_button_state == GPIO_PIN_RESET && last_button_state == GPIO_PIN_SET) {
        
        // NEW: Only allow speed changes if the engine is running!
        if (engine_on == 1) {
            if (vehicle_speed_high == 0) {
                vehicle_speed_high = 1;
                lcd_clear();
                lcd_send_string("SPEED SET: HIGH");
            } else {
                vehicle_speed_high = 0;
                lcd_clear();
                lcd_send_string("SPEED SET: LOW");
            }
        } else {
            // Warn the driver if they try to gas it with the engine off
            lcd_clear();
            lcd_send_string("START ENGINE 1ST");
        }
    }
    
    last_button_state = current_button_state;
    osDelay(50); 
  }
/* USER CODE END StartTask07 */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */
