/**
  ******************************************************************************
  * @file    Int_TB6612.h
  * @author  张若森
  * @date    2025
  * @brief   TB6612电机驱动模块头文件
  ******************************************************************************
  */

#ifndef __INT_TB6612_H
#define __INT_TB6612_H

#include "tim.h"

#define AIN1_L  HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_RESET)
#define AIN1_H  HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_SET)
#define AIN2_L  HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_RESET)
#define AIN2_H  HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_SET)
#define BIN1_L  HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, GPIO_PIN_RESET)
#define BIN1_H  HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, GPIO_PIN_SET)
#define BIN2_L  HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, GPIO_PIN_RESET)
#define BIN2_H  HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, GPIO_PIN_SET)

void Int_TB6612_SetPWM(int pwma, int pwmb);

#endif
