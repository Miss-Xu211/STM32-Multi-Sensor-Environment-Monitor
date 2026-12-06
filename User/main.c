#include "stm32f10x.h"
#include "main.h"
#include "led.h"
#include "usart.h"
#include "tim.h"
#include "SysTick.h"
#include "oled.h"
#include "dht11.h"
#include "adc.h"

/* 数字转字符串 */
void num2str(uint16_t num, char *buf)
{
	uint8_t i = 0, j;
	char t;
	if (num == 0)
	{
		buf[i++] = '0';
		buf[i] = '\0';
		return;
	}
	while (num > 0)
	{
		buf[i++] = num % 10 + '0';
		num /= 10;
	}
	buf[i] = '\0';
	for (j = 0; j < i / 2; j++)
	{
		t = buf[j];
		buf[j] = buf[i - 1 - j];
		buf[i - 1 - j] = t;
	}
}

char buf[12];
uint8_t temp, humi;
uint8_t dht_ret;
uint16_t soil_val, light_val;

#define SOIL_DRY_THRESHOLD   3000   /* 按实测调整 */
#define LIGHT_DARK_THRESHOLD 3000   /* 按实测调整，光敏 AO 极性可能相反 */

int main(void)
{
	LED_Init();
	OLED_Init();          /* 内部已调用 I2C_Configuration() */
	OLED_CLS();
	OLED_ShowStr(0, 0, "TEST OK", 1);

	DHT11_Init();
	ADC1_Init();

	OLED_Fill(0xFF);
	ms_delay(1000);
	OLED_Fill(0x00);
	ms_delay(1000);

	while (1)
	{
		dht_ret   = DHT11_ReadData(&temp, &humi);
		soil_val  = ADC_Read(ADC_Channel_3);
		light_val = ADC_Read(ADC_Channel_4);

		OLED_CLS();

		if (dht_ret == 1)
		{
			OLED_ShowStr(0, 0, "T:", 1);
			num2str(temp, buf);
			OLED_ShowStr(16, 0, buf, 1);
			OLED_ShowStr(32, 0, "C ", 1);

			OLED_ShowStr(50, 0, "H:", 1);
			num2str(humi, buf);
			OLED_ShowStr(66, 0, buf, 1);
			OLED_ShowStr(82, 0, "%", 1);
		}
		else
		{
			OLED_ShowStr(0, 0, "DHT Read Err!", 1);
		}

		num2str(soil_val, buf);
		OLED_ShowStr(0, 2, "Soil:", 1);
		OLED_ShowStr(40, 2, buf, 1);

		num2str(light_val, buf);
		OLED_ShowStr(0, 4, "Light:", 1);
		OLED_ShowStr(40, 4, buf, 1);

		if (soil_val > SOIL_DRY_THRESHOLD || light_val > LIGHT_DARK_THRESHOLD)
		{
			GPIO_SetBits(GPIOA, GPIO_Pin_1);
		}
		else
		{
			GPIO_ResetBits(GPIOA, GPIO_Pin_1);
		}

		ms_delay(1000);
	}
}