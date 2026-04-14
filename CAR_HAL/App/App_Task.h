/**
  ******************************************************************************
  * @file    App_Task.h
  * @author  张若森
  * @date    2025
  * @brief   FreeRTOS任务管理模块头文件
  ******************************************************************************
  */

#ifndef __APP_TASK_H
#define __APP_TASK_H

#include "FreeRTOS.h"
#include "task.h"
#include "App_Car.h"

void App_Task_Init(void);

#endif
