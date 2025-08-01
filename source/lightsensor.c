#include "lightsensor.h"
#include "stm32f1xx_hal.h"
#include "bsp.h"

uint16_t light_get_value()
{
	HAL_ADC_Start(&hadc1);
	if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
	{
		uint16_t adc_value = HAL_ADC_GetValue(&hadc1);
		return adc_value;
	}
	return 0;
}

