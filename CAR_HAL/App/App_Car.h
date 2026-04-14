/**
  ******************************************************************************
  * @file    App_Car.h
  * @author  张若森
  * @date    2025
  * @brief   平衡小车控制核心模块头文件
  ******************************************************************************
  */

#ifndef __APP_CAR_H
#define __APP_CAR_H

#include <math.h>
#include <stdio.h>
#include "Int_MPU6050.h"
#include "Com_Filter.h"
#include "Com_PID.h"
#include "Int_Encoder.h"
#include "Int_TB6612.h"
#include "oled.h"
#include "adc.h"
#include "usart.h"
#include "stm32f1xx_hal_uart.h"

#define PI 3.14159265f

void App_Car_GetAngle(void);
void App_Car_Display(void);
void App_Car_PID(void);

#endif
