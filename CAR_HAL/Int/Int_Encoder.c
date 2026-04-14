/**
  ******************************************************************************
  * @file    Int_Encoder.c
  * @author  张若森
  * @date    2025
  * @brief   编码器驱动模块
  *          实现TIM2/TIM3编码器接口读取
  ******************************************************************************
  */

#include "Int_Encoder.h"

int Int_Encoder_ReadCounter(uint8_t timx)
{
    int encoder_value = 0;

    switch (timx)
    {
    case 2:
        encoder_value = (short)__HAL_TIM_GET_COUNTER(&htim2);
        __HAL_TIM_SET_COUNTER(&htim2, 0);
        break;
    case 3:
        encoder_value = (short)__HAL_TIM_GET_COUNTER(&htim3);
        __HAL_TIM_SET_COUNTER(&htim3, 0);
        break;
    default:
        break;
    }

    return encoder_value;
}
