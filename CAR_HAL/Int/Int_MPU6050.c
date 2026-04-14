/**
  ******************************************************************************
  * @file    Int_MPU6050.c
  * @author  张若森
  * @date    2025
  * @brief   MPU6050六轴传感器驱动模块
  *          实现I2C通信、寄存器配置、数据读取
  ******************************************************************************
  */

#include "Int_MPU6050.h"

static uint8_t Int_MPU6050_ReadByte(uint8_t reg_addr, uint8_t *receive_byte)
{
    return HAL_I2C_Mem_Read(&hi2c2, MPU_IIC_ADDR << 1, reg_addr,
                           I2C_MEMADD_SIZE_8BIT, receive_byte, 1, 2000);
}

static uint8_t Int_MPU6050_ReadBytes(uint8_t reg_addr, uint8_t *receive_buff, uint8_t size)
{
    return HAL_I2C_Mem_Read(&hi2c2, MPU_IIC_ADDR << 1, reg_addr,
                           I2C_MEMADD_SIZE_8BIT, receive_buff, size, 2000);
}

static uint8_t Int_MPU6050_WriteByte(uint8_t reg_addr, uint8_t write_byte)
{
    return HAL_I2C_Mem_Write(&hi2c2, MPU_IIC_ADDR << 1, reg_addr,
                            I2C_MEMADD_SIZE_8BIT, &write_byte, 1, 2000);
}

static void Int_MPU6050_Set_DLPF_CFG(uint16_t rate)
{
    uint8_t cfg = 0;
    rate = rate / 2;

    if (rate > 188)
        cfg = 1;
    else if (rate > 98)
        cfg = 2;
    else if (rate > 42)
        cfg = 3;
    else if (rate > 20)
        cfg = 4;
    else if (rate > 10)
        cfg = 5;
    else
        cfg = 6;

    Int_MPU6050_WriteByte(MPU_CFG_REG, cfg);
}

static void Int_MPU6050_SetGyroRate(uint16_t rate)
{
    if (rate < 4)
        rate = 4;
    else if (rate > 1000)
        rate = 1000;

    uint8_t sample_div = 1000 / rate - 1;
    Int_MPU6050_WriteByte(MPU_SAMPLE_RATE_REG, sample_div);
    Int_MPU6050_Set_DLPF_CFG(rate);
}

void Int_MPU6050_Init(void)
{
    uint8_t dev_id = 0;

    Int_MPU6050_WriteByte(MPU_PWR_MGMT1_REG, 0x80);
    HAL_Delay(300);
    Int_MPU6050_WriteByte(MPU_PWR_MGMT1_REG, 0x00);

    Int_MPU6050_WriteByte(MPU_GYRO_CFG_REG, 3 << 3);
    Int_MPU6050_WriteByte(MPU_ACCEL_CFG_REG, 0 << 3);

    Int_MPU6050_WriteByte(MPU_INT_EN_REG, 0x00);
    Int_MPU6050_WriteByte(MPU_USER_CTRL_REG, 0x00);
    Int_MPU6050_WriteByte(MPU_FIFO_EN_REG, 0x00);

    Int_MPU6050_ReadByte(MPU_DEVICE_ID_REG, &dev_id);
    if (dev_id == MPU_IIC_ADDR)
    {
        Int_MPU6050_WriteByte(MPU_PWR_MGMT1_REG, 0x01);
        Int_MPU6050_SetGyroRate(100);
        Int_MPU6050_WriteByte(MPU_PWR_MGMT2_REG, 0x00);
    }
}

void Int_MPU6050_Get_Gyro(short *gx, short *gy, short *gz)
{
    uint8_t buff[6];
    Int_MPU6050_ReadBytes(MPU_GYRO_XOUTH_REG, buff, 6);

    *gx = ((short)buff[0] << 8) | buff[1];
    *gy = ((short)buff[2] << 8) | buff[3];
    *gz = ((short)buff[4] << 8) | buff[5];
}

void Int_MPU6050_Get_Accel(short *ax, short *ay, short *az)
{
    uint8_t buff[6];
    Int_MPU6050_ReadBytes(MPU_ACCEL_XOUTH_REG, buff, 6);

    *ax = ((short)buff[0] << 8) | buff[1];
    *ay = ((short)buff[2] << 8) | buff[3];
    *az = ((short)buff[4] << 8) | buff[5];
}
