#include "adc.h"

uint32_t sensor_value;

int main(void)
{
	adc_init();
	start_conversion();

	while(1)
	{
		sensor_value = adc_get_data();
	}

    return 0;
}
