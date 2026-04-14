/**
  ******************************************************************************
  * @file    App_Task.c
  * @author  张若森
  * @date    2025
  * @brief   FreeRTOS任务管理模块
  ******************************************************************************
  */

#include "App_Task.h"

/* 任务句柄与配置 */
static TaskHandle_t start_task_handle;
static TaskHandle_t data_task_handle;
static TaskHandle_t pid_task_handle;
static TaskHandle_t display_task_handle;

#define START_TASK_STACK    128
#define DATA_TASK_STACK     128
#define PID_TASK_STACK      128
#define DISPLAY_TASK_STACK  128

#define START_TASK_PRIORITY     1
#define DATA_TASK_PRIORITY      3
#define PID_TASK_PRIORITY       3
#define DISPLAY_TASK_PRIORITY   3

/* 任务函数声明 */
static void App_Task_Start(void *pvParameters);
static void App_Task_GetData(void *pvParameters);
static void App_Task_PID(void *pvParameters);
static void App_Task_Display(void *pvParameters);

void App_Task_Init(void)
{
    xTaskCreate((TaskFunction_t)App_Task_Start,
                (char *)"StartTask",
                START_TASK_STACK,
                NULL,
                START_TASK_PRIORITY,
                &start_task_handle);

    vTaskStartScheduler();
}

static void App_Task_Start(void *pvParameters)
{
    (void)pvParameters;

    taskENTER_CRITICAL();

    xTaskCreate((TaskFunction_t)App_Task_GetData,
                (char *)"DataTask",
                DATA_TASK_STACK,
                NULL,
                DATA_TASK_PRIORITY,
                &data_task_handle);

    xTaskCreate((TaskFunction_t)App_Task_PID,
                (char *)"PIDTask",
                PID_TASK_STACK,
                NULL,
                PID_TASK_PRIORITY,
                &pid_task_handle);

    xTaskCreate((TaskFunction_t)App_Task_Display,
                (char *)"DisplayTask",
                DISPLAY_TASK_STACK,
                NULL,
                DISPLAY_TASK_PRIORITY,
                &display_task_handle);

    vTaskDelete(NULL);
    taskEXIT_CRITICAL();
}

static void App_Task_GetData(void *pvParameters)
{
    (void)pvParameters;
    TickType_t last_wake_time = xTaskGetTickCount();

    for (;;)
    {
        App_Car_GetAngle();
        xTaskNotifyGive(pid_task_handle);
        vTaskDelayUntil(&last_wake_time, pdMS_TO_TICKS(10));
    }
}

static void App_Task_PID(void *pvParameters)
{
    (void)pvParameters;

    for (;;)
    {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        App_Car_PID();
    }
}

static void App_Task_Display(void *pvParameters)
{
    (void)pvParameters;
    TickType_t last_wake_time = xTaskGetTickCount();

    for (;;)
    {
        App_Car_Display();
        vTaskDelayUntil(&last_wake_time, pdMS_TO_TICKS(50));
    }
}
