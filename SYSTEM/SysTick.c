#include "SysTick.h"

/* 单次延时，us 建议不超过 1000 */
static void delay_1us(uint32_t us)
{
	uint32_t ticks = us * (SystemCoreClock / 1000000U);

	SysTick->LOAD = ticks - 1;
	SysTick->VAL  = 0;
	SysTick->CTRL = (1 << 2) | (1 << 0);       /* 时钟源 HCLK，使能 */
	while ((SysTick->CTRL & (1 << 16)) == 0);  /* 等待计数到 0 */
	SysTick->CTRL = 0;
}

void us_delay(uint32_t us)
{
	while (us > 1000U)
	{
		delay_1us(1000);
		us -= 1000U;
	}
	if (us) delay_1us(us);
}

void ms_delay(uint32_t ms)
{
	while (ms--)
	{
		delay_1us(1000);
	}
}



