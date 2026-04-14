/**
  ******************************************************************************
  * @file    Com_Filter.c
  * @author  张若森
  * @date    2025
  * @brief   卡尔曼滤波算法模块
  *          实现一维卡尔曼滤波，融合加速度计与陀螺仪数据
  ******************************************************************************
  */

#include "Com_Filter.h"

/* 卡尔曼滤波器参数 */
static const float Q_ANGLE = 0.001f;
static const float Q_GYRO = 0.003f;
static const float R_ANGLE = 0.5f;
static const float DT = 0.005f;

/* 卡尔曼滤波器状态 */
float angle = 0.0f;
static float q_bias = 0.0f;
static float p[2][2] = {{1.0f, 0.0f}, {0.0f, 1.0f}};

void Com_Filter_Kalman(float accel_angle, float gyro)
{
    float p_dot[4];
    float angle_err;
    float pc_t_0, pc_t_1;
    float e;
    float k_0, k_1;
    float t_0, t_1;

    angle += (gyro - q_bias) * DT;

    p_dot[0] = Q_ANGLE - p[0][1] - p[1][0];
    p_dot[1] = -p[1][1];
    p_dot[2] = -p[1][1];
    p_dot[3] = Q_GYRO;

    p[0][0] += p_dot[0] * DT;
    p[0][1] += p_dot[1] * DT;
    p[1][0] += p_dot[2] * DT;
    p[1][1] += p_dot[3] * DT;

    angle_err = accel_angle - angle;

    pc_t_0 = p[0][0];
    pc_t_1 = p[1][0];

    e = R_ANGLE + pc_t_0;

    k_0 = pc_t_0 / e;
    k_1 = pc_t_1 / e;

    t_0 = pc_t_0;
    t_1 = p[0][1];

    p[0][0] -= k_0 * t_0;
    p[0][1] -= k_0 * t_1;
    p[1][0] -= k_1 * t_0;
    p[1][1] -= k_1 * t_1;

    angle += k_0 * angle_err;
    q_bias += k_1 * angle_err;
}
