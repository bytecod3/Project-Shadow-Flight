/*
/**
* @file ads1015.h
* @author Edwin
* @date 15/12/2026
* @brief Driver for ADS1025 ADC converters
*/


#ifndef ADS1015ID_ADS1015_H_
#define ADS1015ID_ADS1015_H_

#include "stm32f4xx.h"

#define ADS_CH0 (0)
#define ADS_CH1 (1)
#define ADS_CH2 (2)
#define ADS_CH3 (3)
#define ADS_CH4 (4)
#define ADS_CH5 (5)
#define ADS_CH6 (6)
#define ADS_CH7 (7)

typedef struct {
	I2C_HandleTypeDef* hi2c;
	uint16_t raw;
	float converted;

} ADS1015;

typedef ADS1015* ADS1015_t;

HAL_StatusTypeDef ADS1015_init(ADS1015_t device, I2C_HandleTypeDef* bus);
HAL_StatusTypeDef ADS1015_read_register(ADS1015_t device, uint8_t reg, uint8_t* data);
HAL_StatusTypeDef ADS1015_read_registers(ADS1015_t device, uint8_t reg, uint8_t* data, uint8_t length);
HAL_StatusTypeDef ADS1015_write_register(ADS1015_t device, uint8_t reg, uint8_t* data);


#endif
