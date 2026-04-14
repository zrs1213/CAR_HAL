/**
  ******************************************************************************
  * @file    Int_Encoder.h
  * @author  张若森
  * @date    2025
  * @brief   编码器驱动模块头文件
  ******************************************************************************
  */

#ifndef __INT_ENCODER_H
#define __INT_ENCODER_H

#include "tim.h"

int Int_Encoder_ReadCounter(uint8_t timx);

#endif
