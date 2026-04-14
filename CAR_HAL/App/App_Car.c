/**
  ******************************************************************************
  * @file    App_Car.c
  * @author  张若森
  * @date    2025
  * @brief   平衡小车控制核心模块
  *          实现姿态解算、PID控制、OLED显示及遥控功能
  ******************************************************************************
  */

#include "App_Car.h"

/* 传感器原始数据 */
static short gx, gy, gz;
static short ax, ay, az;

/* 姿态解算结果 */
static float accel_angle;
static float gyro_y;
extern float angle;

/* 编码器数据 */
static int encoder_a, encoder_b;

/* 显示缓冲区 */
static char bat_str[8];
static char ea_str[8];
static char eb_str[8];
static char angle_str[8];

/* PID参数 - 直立环 */
static const float BALANCE_KP = -720.0f;
static const float BALANCE_KD = 0.72f;
static const float BALANCE_ANGLE = -1.0f;

/* PID参数 - 速度环 */
static const float VELOCITY_KP = 170.0f;
static const float VELOCITY_KI = 0.85f;

/* PID参数 - 转向环 */
static const float TURN_KP = 0.5f;

/* 遥控状态 */
static volatile uint8_t flag_up = 0;
static volatile uint8_t flag_down = 0;
static volatile uint8_t flag_left = 0;
static volatile uint8_t flag_right = 0;
static int remote_move = 0;
static int remote_turn = 0;

void App_Car_GetAngle(void)
{
    Int_MPU6050_Get_Accel(&ax, &ay, &az);
    Int_MPU6050_Get_Gyro(&gx, &gy, &gz);

    accel_angle = atan2f((float)ax, (float)az) * 180.0f / PI;
    gyro_y = -(float)gy / 16.4f;

    Com_Filter_Kalman(accel_angle, gyro_y);

    encoder_a = Int_Encoder_ReadCounter(2);
    encoder_b = -Int_Encoder_ReadCounter(3);
}

void App_Car_Display(void)
{
    HAL_ADC_Start(&hadc1);
    float bat_vol = (HAL_ADC_GetValue(&hadc1) * 3.3f / 4095.0f) * 4.0f;

    snprintf(bat_str, sizeof(bat_str), "%4.1f", bat_vol);
    snprintf(ea_str, sizeof(ea_str), "%6d", encoder_a);
    snprintf(eb_str, sizeof(eb_str), "%6d", encoder_b);
    snprintf(angle_str, sizeof(angle_str), "%5.1f", angle);

    OLED_ShowString(32, 0, (uint8_t *)bat_str, 16, 1);
    OLED_ShowString(24, 16, (uint8_t *)ea_str, 16, 1);
    OLED_ShowString(24, 32, (uint8_t *)eb_str, 16, 1);
    OLED_ShowString(48, 48, (uint8_t *)angle_str, 16, 1);

    OLED_Refresh();
}

void App_Car_PID(void)
{
    int balance_out = Com_PID_Balance(BALANCE_KP, BALANCE_KD, angle, BALANCE_ANGLE, gy);

    if (flag_up)
        remote_move = 50;
    else if (flag_down)
        remote_move = -50;
    else
        remote_move = 0;

    int velocity_out = Com_PID_Velocity(VELOCITY_KP, VELOCITY_KI, encoder_a, encoder_b, remote_move);

    int turn_out = 0;
    if (flag_left)
        remote_turn += -20;
    else if (flag_right)
        remote_turn += 20;
    else
    {
        remote_turn = 0;
        turn_out = Com_PID_Turn(TURN_KP, gz);
    }

    remote_turn = (remote_turn > 500) ? 500 : (remote_turn < -500) ? -500 : remote_turn;

    int pwma = balance_out + velocity_out + turn_out + remote_turn;
    int pwmb = balance_out + velocity_out - turn_out - remote_turn;

    Int_TB6612_SetPWM(pwma, pwmb);
}

static uint8_t rx_buff[1];

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2)
    {
        switch (rx_buff[0])
        {
        case 'U':
            flag_up = 1; flag_down = 0; flag_left = 0; flag_right = 0;
            break;
        case 'D':
            flag_up = 0; flag_down = 1; flag_left = 0; flag_right = 0;
            break;
        case 'L':
            flag_up = 0; flag_down = 0; flag_left = 1; flag_right = 0;
            break;
        case 'R':
            flag_up = 0; flag_down = 0; flag_left = 0; flag_right = 1;
            break;
        case 'S':
        default:
            flag_up = 0; flag_down = 0; flag_left = 0; flag_right = 0;
            break;
        }
    }
    HAL_UART_Receive_IT(&huart2, rx_buff, 1);
}
