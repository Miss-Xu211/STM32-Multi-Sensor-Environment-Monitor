#include "dht11.h"
#include "SysTick.h"

#define DHT11_TIMEOUT  300   /* 等待超时，单位 us */

static void DHT11_OUT(void)
{
	GPIO_InitTypeDef gpio;
	gpio.GPIO_Pin   = DHT11_PIN;
	gpio.GPIO_Mode  = GPIO_Mode_Out_PP;
	gpio.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(DHT11_PORT, &gpio);
}

static void DHT11_IN(void)
{
	GPIO_InitTypeDef gpio;
	gpio.GPIO_Pin  = DHT11_PIN;
	gpio.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(DHT11_PORT, &gpio);
}

/* 等引脚变成指定电平，超时返回 0，防止传感器没接时死等 */
static uint8_t DHT11_WaitLevel(uint8_t level)
{
	uint16_t t = 0;
	while (GPIO_ReadInputDataBit(DHT11_PORT, DHT11_PIN) != level)
	{
		if (++t > DHT11_TIMEOUT) return 0;
		us_delay(1);
	}
	return 1;
}

void DHT11_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	DHT11_OUT();
	GPIO_SetBits(DHT11_PORT, DHT11_PIN);
	ms_delay(1000);          /* 上电后至少 1s 内不能读 */
}

static uint8_t DHT11_ReadBit(void)
{
	uint8_t dat = 0;

	if (!DHT11_WaitLevel(1)) return 0;   /* 等 50us 低电平结束 */
	us_delay(30);                        /* 高电平 >30us 判为 1 */
	if (GPIO_ReadInputDataBit(DHT11_PORT, DHT11_PIN)) dat = 1;
	if (!DHT11_WaitLevel(0)) return 0;

	return dat;
}

static uint8_t DHT11_ReadByte(void)
{
	uint8_t i, dat = 0;
	for (i = 0; i < 8; i++)
	{
		dat <<= 1;
		dat |= DHT11_ReadBit();
	}
	return dat;
}

uint8_t DHT11_ReadData(uint8_t *temp, uint8_t *humi)
{
	uint8_t buf[5];
	uint8_t i;

	DHT11_OUT();
	GPIO_ResetBits(DHT11_PORT, DHT11_PIN);
	ms_delay(20);                     /* 关键：原来 us_delay(20) 只有 20us，必须 ≥18ms */
	GPIO_SetBits(DHT11_PORT, DHT11_PIN);
	DHT11_IN();

	if (!DHT11_WaitLevel(0)) return 0;
	if (!DHT11_WaitLevel(1)) return 0;
	if (!DHT11_WaitLevel(0)) return 0;

	for (i = 0; i < 5; i++)
	{
		buf[i] = DHT11_ReadByte();
	}

	if ((uint8_t)(buf[0] + buf[1] + buf[2] + buf[3]) == buf[4])
	{
		*humi = buf[0];
		*temp = buf[2];
		return 1;
	}
	return 0;
}