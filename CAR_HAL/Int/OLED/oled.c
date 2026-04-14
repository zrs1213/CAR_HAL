/**
  ******************************************************************************
  * @file    oled.c
  * @author  张若森
  * @date    2025
  * @brief   OLED显示驱动模块 (SSD1306)
  *          支持128x64分辨率，SPI通信接口
  ******************************************************************************
  */

#include "oled.h"
#include "oledfont.h"
#include <stdlib.h>
#include <string.h>

static uint8_t OLED_GRAM[128][8];

#define OLED_CMD    0
#define OLED_DATA   1

static void OLED_WR_Byte(uint8_t dat, uint8_t cmd)
{
    if (cmd)
        OLED_DC_Set();
    else
        OLED_DC_Clr();

    OLED_CS_Clr();
    HAL_SPI_Transmit(&hspi1, &dat, 1, 2000);
    OLED_CS_Set();
    OLED_DC_Set();
}

void OLED_Refresh(void)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        OLED_WR_Byte(0xB0 + i, OLED_CMD);
        OLED_WR_Byte(0x00, OLED_CMD);
        OLED_WR_Byte(0x10, OLED_CMD);
        for (uint8_t n = 0; n < 128; n++)
            OLED_WR_Byte(OLED_GRAM[n][i], OLED_DATA);
    }
}

void OLED_Clear(void)
{
    memset(OLED_GRAM, 0, sizeof(OLED_GRAM));
    OLED_Refresh();
}

void OLED_DrawPoint(uint8_t x, uint8_t y, uint8_t t)
{
    if (x >= 128 || y >= 64) return;

    uint8_t i = y / 8;
    uint8_t m = y % 8;
    uint8_t n = 1 << m;

    if (t)
        OLED_GRAM[x][i] |= n;
    else
        OLED_GRAM[x][i] &= ~n;
}

void OLED_ShowChar(uint8_t x, uint8_t y, uint8_t chr, uint8_t size, uint8_t mode)
{
    if (x >= 128 || y >= 64) return;

    uint8_t temp, size2;
    uint8_t x0 = x, y0 = y;
    uint8_t chr1 = chr - ' ';

    size2 = (size == 8) ? 6 : (size / 8 + ((size % 8) ? 1 : 0)) * (size / 2);

    for (uint8_t i = 0; i < size2; i++)
    {
        switch (size)
        {
        case 8:  temp = asc2_0806[chr1][i]; break;
        case 12: temp = asc2_1206[chr1][i]; break;
        case 16: temp = asc2_1608[chr1][i]; break;
        case 24: temp = asc2_2412[chr1][i]; break;
        default: return;
        }

        for (uint8_t m = 0; m < 8; m++)
        {
            OLED_DrawPoint(x, y, (temp & 0x01) ? mode : !mode);
            temp >>= 1;
            y++;
        }
        x++;
        if ((size != 8) && ((x - x0) == size / 2))
        {
            x = x0;
            y0 += 8;
        }
        y = y0;
    }
}

void OLED_ShowString(uint8_t x, uint8_t y, uint8_t *chr, uint8_t size, uint8_t mode)
{
    while ((*chr >= ' ') && (*chr <= '~'))
    {
        OLED_ShowChar(x, y, *chr, size, mode);
        x += (size == 8) ? 6 : size / 2;
        chr++;
    }
}

void OLED_Init(void)
{
    OLED_RES_Clr();
    HAL_Delay(200);
    OLED_RES_Set();

    uint8_t init_cmds[] = {
        0xAE, 0x00, 0x10, 0x40, 0x81, 0xCF, 0xA1, 0xC8, 0xA6, 0xA8,
        0x3F, 0xD3, 0x00, 0xD5, 0x80, 0xD9, 0xF1, 0xDA, 0x12, 0xDB,
        0x40, 0x20, 0x02, 0x8D, 0x14, 0xA4, 0xA6, 0xAF
    };

    for (uint8_t i = 0; i < sizeof(init_cmds); i++)
        OLED_WR_Byte(init_cmds[i], OLED_CMD);

    OLED_Clear();
}
