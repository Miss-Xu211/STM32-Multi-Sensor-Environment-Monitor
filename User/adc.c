#include "adc.h"

void ADC1_Init(void)
{
	GPIO_InitTypeDef gpio;
	ADC_InitTypeDef adc;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1, ENABLE);

	/* PA3 土壤、PA4 光敏，模拟输入 */
	gpio.GPIO_Pin  = GPIO_Pin_3 | GPIO_Pin_4;
	gpio.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(GPIOA, &gpio);

	RCC_ADCCLKConfig(RCC_PCLK2_Div6);
	ADC_DeInit(ADC1);
	adc.ADC_Mode                = ADC_Mode_Independent;
	adc.ADC_ScanConvMode        = DISABLE;
	adc.ADC_ContinuousConvMode  = DISABLE;
	adc.ADC_ExternalTrigConv    = ADC_ExternalTrigConv_None;
	adc.ADC_DataAlign           = ADC_DataAlign_Right;
	adc.ADC_NbrOfChannel        = 1;
	ADC_Init(ADC1, &adc);
	ADC_Cmd(ADC1, ENABLE);

	ADC_ResetCalibration(ADC1);
	while (ADC_GetResetCalibrationStatus(ADC1));
	ADC_StartCalibration(ADC1);
	while (ADC_GetCalibrationStatus(ADC1));
}

uint16_t ADC_Read(uint8_t ch)
{
	ADC_RegularChannelConfig(ADC1, ch, 1, ADC_SampleTime_239Cycles5);
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);
	while (!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC));
	return ADC_GetConversionValue(ADC1);
}