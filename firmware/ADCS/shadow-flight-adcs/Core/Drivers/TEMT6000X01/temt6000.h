/**
* @file temt6000.h
* @author Edwin
* @brief Driver for TEMT6000 ambient light sensing. This is an anlog sensors so we hust read the analog voltage
* and convert. This is a fallback to using the ADCS to capture the analog voltages, incase we need to jump the ADCS converters
 */

#ifndef TEMT6000_H
#define TEMT6000_H

#include "stm32f4xx.h"
#include "stdint.h"

#define NUM_SUN_SENSORS (6)

typedef struct {
    uint8_t pin;
    uint16_t adc_val;
    uint16_t real_val;

    #if ADCS_CONVERTERS_ENABLE
        HAL_StatusTypeDef (*TEMT6000_init)(TEMT6000*);
        I2C_HandleTypeDef* hi2c;
        uint8_t ads_addr;
        uint8_t ads_channel;
        HAL_StatusTypeDef (*TEMT6000_read_adc)(TEMT6000_t p_sensor, I2C_HandleTypeDef* hi2c, uint8_t ch);
    #else
        ADC_HandleTypeDef* hadc;
        uint32_t channel;
        HAL_StatusTypeDef (*TEMT6000_read_adc)(TEMT6000_t p_sensor, ADC_HandleTypeDef* hadc);
    #endif

} TEMT6000;

typedef TEMT6000* TEMT6000_t;

/* create sun sensor objects */
TEMT6000 sun_sensor_1;
TEMT6000 sun_sensor_2;
TEMT6000 sun_sensor_3;
TEMT6000 sun_sensor_4;
TEMT6000 sun_sensor_5;
TEMT6000 sun_sensor_6;

extern TEMT6000_t p_sun1;
extern TEMT6000_t p_sun2;
extern TEMT6000_t p_sun3;
extern TEMT6000_t p_sun4;
extern TEMT6000_t p_sun5;
extern TEMT6000_t p_sun6;

// hold an array of 6 sun sensors
extern TEMT6000_t sun_sensors_arr[NUM_SUN_SENSORS];

void TEMT6000_init(TEMT6000_t p_sensor, void* bus, uint32_t ch);
uint16_t TEMT6000_read_raw_adc(TEMT6000_t p_sensor);
uint16_t TEMT6000_read_raw_IC(TEMT6000_t p_sensor);
uint16_t TEMT6000_get_real_value(TEMT6000_t p_sensor);

#endif