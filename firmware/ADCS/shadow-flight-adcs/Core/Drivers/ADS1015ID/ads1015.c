/*
/**
* @file ads1015.c
* @author Edwin
* @date 15/12/2026
* @brief Driver for ADS1025 ADC converters
*/

#include "ads1015.h"

/**
 * @brief initialise the converter
 */
HAL_StatusTypeDef ADS1015_init(ADS1015_t device, I2C_HandleTypeDef* bus) {
	device->hi2c = bus;

	device->raw = 0;
	device->converted_val = 0.0f;

}
