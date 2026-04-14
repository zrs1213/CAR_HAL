/**
  ******************************************************************************
  * @file    Int_TB6612.c
  * @author  张若森
  * @date    2025
  * @brief   TB6612电机驱动模块
  *          实现双路电机PWM控制与方向控制
  ******************************************************************************
  */

#include "Int_TB6612.h"

#define MOTOR_GO    0
#define MOTOR_BACK  1
#define MOTOR_STOP  2

static void Int_TB6612_MotorA(uint8_t direct)
{
    switch (direct)
    {
    case MOTOR_GO:
        AIN1_L;
        AIN2_H;
        break;
    case MOTOR_BACK:
        AIN1_H;
        AIN2_L;
        break;
    default:
        AIN1_H;
        AIN2_H;
        break;
    }
}

static void Int_TB6612_MotorB(uint8_t direct)
{
    switch (direct)
    {
    case MOTOR_GO:
        BIN1_L;
        BIN2_H;
        break;
    case MOTOR_BACK:
        BIN1_H;
        BIN2_L;
        break;
    default:
        BIN1_H;
        BIN2_H;
        break;
    }
}

void Int_TB6612_SetPWM(int pwma, int pwmb)
{
    if (pwma > 0)
    {
        Int_TB6612_MotorA(MOTOR_GO);
    }
    else if (pwma < 0)
    {
        Int_TB6612_MotorA(MOTOR_BACK);
        pwma = -pwma;
    }
    else
    {
        Int_TB6612_MotorA(MOTOR_STOP);
    }
    __HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_4, (uint16_t)pwma);

    if (pwmb > 0)
    {
        Int_TB6612_MotorB(MOTOR_GO);
    }
    else if (pwmb < 0)
    {
        Int_TB6612_MotorB(MOTOR_BACK);
        pwmb = -pwmb;
    }
    else
    {
        Int_TB6612_MotorB(MOTOR_STOP);
    }
    __HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_3, (uint16_t)pwmb);
}
