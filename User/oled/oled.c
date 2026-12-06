#include "oled.h"
#include "stm32f10x.h"
#include "SysTick.h"
#include "codetab.h"

/* PB6=SCL  PB7=SDA  硬件 I2C1 */
void I2C_Configuration(void)
{
	I2C_InitTypeDef  I2C_InitStructure;
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, ENABLE);

	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_OD;
	GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	I2C_DeInit(I2C1);
	I2C_InitStructure.I2C_Ack                 = I2C_Ack_Enable;
	I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
	I2C_InitStructure.I2C_ClockSpeed          = 400000;
	I2C_InitStructure.I2C_DutyCycle           = I2C_DutyCycle_2;
	I2C_InitStructure.I2C_Mode                = I2C_Mode_I2C;
	I2C_InitStructure.I2C_OwnAddress1         = 0x30;
	I2C_Init(I2C1, &I2C_InitStructure);
	I2C_Cmd(I2C1, ENABLE);
}

void T2C_WriteByte(uint8_t addr, uint8_t data)
{
	while (I2C_GetFlagStatus(I2C1, I2C_FLAG_BUSY));

	I2C_GenerateSTART(I2C1, ENABLE);
	while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT));

	I2C_Send7bitAddress(I2C1, OLED_ADDRESS, I2C_Direction_Transmitter);
	while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));

	I2C_SendData(I2C1, addr);
	while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTING));

	I2C_SendData(I2C1, data);
	while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));  /* 等真正发完 */

	I2C_GenerateSTOP(I2C1, ENABLE);
}

void WriteCmd(unsigned char I2C_Command)
{
	T2C_WriteByte(0x00, I2C_Command);
}

void WriteDat(unsigned char I2C_Data)
{
	T2C_WriteByte(0x40, I2C_Data);
}

void OLED_Init(void)
{
	I2C_Configuration();      /* 关键：原来漏了，必须第一句 */
	ms_delay(100);

	WriteCmd(0xAE);
	WriteCmd(0x20);
	WriteCmd(0x10);
	WriteCmd(0xb0);
	WriteCmd(0xc8);
	WriteCmd(0x00);
	WriteCmd(0x10);
	WriteCmd(0x40);
	WriteCmd(0x81);
	WriteCmd(0xff);
	WriteCmd(0xa1);
	WriteCmd(0xa6);
	WriteCmd(0xa8);
	WriteCmd(0x3F);
	WriteCmd(0xa4);
	WriteCmd(0xd3);
	WriteCmd(0x00);
	WriteCmd(0xd5);
	WriteCmd(0xf0);
	WriteCmd(0xd9);
	WriteCmd(0x22);
	WriteCmd(0xda);
	WriteCmd(0x12);
	WriteCmd(0xdb);
	WriteCmd(0x20);
	WriteCmd(0x8d);
	WriteCmd(0x14);
	WriteCmd(0xaf);
}

void OLED_SetPos(unsigned char x, unsigned char y)
{
	WriteCmd(0xb0 + y);
	WriteCmd(((x & 0xf0) >> 4) | 0x10);
	WriteCmd(x & 0x0f);       /* 原来是 (x&0x0f)|0x01，会错位 */
}

void OLED_Fill(unsigned char Fill_Data)
{
	unsigned char m, n;
	for (m = 0; m < 8; m++)
	{
		WriteCmd(0xb0 + m);
		WriteCmd(0x00);
		WriteCmd(0x10);
		for (n = 0; n < 128; n++)
		{
			WriteDat(Fill_Data);
		}
	}
}

void OLED_CLS(void)
{
	OLED_Fill(0x00);
}

void OLED_ON(void)
{
	WriteCmd(0x8D);
	WriteCmd(0x14);
	WriteCmd(0xAF);
}

void OLED_OFF(void)
{
	WriteCmd(0x8D);
	WriteCmd(0x10);
	WriteCmd(0xAE);
}

void OLED_ShowStr(unsigned char x, unsigned y, const char ch[], unsigned TextSize)
{
	unsigned char c = 0, i = 0, j = 0;

	switch (TextSize)
	{
		case 1:
			while (ch[j] != '\0')
			{
				c = (unsigned char)(ch[j] - 32);
				if (x > 122)
				{
					x = 0;
					y++;
				}
				OLED_SetPos(x, y);
				for (i = 0; i < 6; i++)
				{
					WriteDat(F6x8[c][i]);
				}
				x += 6;
				j++;
			}
			break;

		case 2:
			while (ch[j] != '\0')     /* 原来少了花括号，这里会死循环 */
			{
				c = (unsigned char)(ch[j] - 32);
				if (x > 120)
				{
					x = 0;
					y++;
				}
				OLED_SetPos(x, y);
				for (i = 0; i < 8; i++)
				{
					WriteDat(F8X16[c * 16 + i]);
				}
				OLED_SetPos(x, y + 1);
				for (i = 0; i < 8; i++)
				{
					WriteDat(F8X16[c * 16 + i + 8]);
				}
				x += 8;
				j++;
			}
			break;
	}
}