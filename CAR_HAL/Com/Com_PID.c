/**
  ******************************************************************************
  * @file    Com_PID.c
  * @author  张若森
  * @date    2025
  * @brief   PID控制算法模块
  *          实现直立环PD控制、速度环PI控制、转向环P控制
  ******************************************************************************
  */

#include "Com_PID.h"

int Com_PID_Balance(float kp, float kd, float kalman_angle, float balance_angle, short gy)
{
    float bias_angle = kalman_angle - balance_angle;
    return (int)(kp * bias_angle + kd * (float)gy);
}

int Com_PID_Velocity(float kp, float ki, int encoder_a, int encoder_b, int remote_move)
{
    static int least_velocity = 0;
    static int last_velocity = 0;

    int bias_velocity = encoder_a + encoder_b;

    bias_velocity = (int)(0.8f * last_velocity + 0.2f * bias_velocity);
    last_velocity = bias_velocity;

    least_velocity += bias_velocity;
    least_velocity -= remote_move;

    if (least_velocity > 10000)
        least_velocity = 10000;
    else if (least_velocity < -10000)
        least_velocity = -10000;

    return (int)(kp * bias_velocity + ki * least_velocity);
}

int Com_PID_Turn(float kp, short gz)
{
    return (int)(kp * (float)gz);
}
