/**
  ******************************************************************************
  * @file    Com_Filter.h
  * @author  张若森
  * @date    2025
  * @brief   卡尔曼滤波算法模块头文件
  ******************************************************************************
  */

#ifndef __COM_FILTER_H
#define __COM_FILTER_H

extern float angle;

void Com_Filter_Kalman(float accel_angle, float gyro);

#endif
