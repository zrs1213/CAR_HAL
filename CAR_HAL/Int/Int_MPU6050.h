/**
  ******************************************************************************
  * @file    Int_MPU6050.h
  * @author  张若森
  * @date    2025
  * @brief   MPU6050六轴传感器驱动模块头文件
  ******************************************************************************
  */

#ifndef __INT_MPU6050_H
#define __INT_MPU6050_H

#include "i2c.h"

#define MPU_IIC_ADDR            0x68
#define MPU_SAMPLE_RATE_REG     0x19
#define MPU_CFG_REG             0x1A
#define MPU_GYRO_CFG_REG        0x1B
#define MPU_ACCEL_CFG_REG       0x1C
#define MPU_FIFO_EN_REG         0x23
#define MPU_INT_EN_REG          0x38
#define MPU_USER_CTRL_REG       0x6A
#define MPU_PWR_MGMT1_REG       0x6B
#define MPU_PWR_MGMT2_REG       0x6C
#define MPU_DEVICE_ID_REG       0x75
#define MPU_ACCEL_XOUTH_REG     0x3B
#define MPU_GYRO_XOUTH_REG      0x43

void Int_MPU6050_Init(void);
void Int_MPU6050_Get_Gyro(short *gx, short *gy, short *gz);
void Int_MPU6050_Get_Accel(short *ax, short *ay, short *az);

#endif
