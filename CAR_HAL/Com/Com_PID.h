/**
  ******************************************************************************
  * @file    Com_PID.h
  * @author  张若森
  * @date    2025
  * @brief   PID控制算法模块头文件
  ******************************************************************************
  */

#ifndef __COM_PID_H
#define __COM_PID_H

int Com_PID_Balance(float kp, float kd, float kalman_angle, float balance_angle, short gy);
int Com_PID_Velocity(float kp, float ki, int encoder_a, int encoder_b, int remote_move);
int Com_PID_Turn(float kp, short gz);

#endif
