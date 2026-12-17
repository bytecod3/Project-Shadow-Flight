/**
* @file temt6000.h
* @author Edwin
* @brief Driver for TEMT6000 ambient light sensing. This is an anlog sensors so we hust read the analog voltage
* and convert. This is a fallback to using the ADCS to capture the analog voltages, incase we need to jump the ADCS converters
 */

#ifndef TEMT6000_H
#define TEMT6000_H

#include "stm32f4xx.h"
#include "config.h"
#include "stdint.h"

#define NUM_SUN_SENSORS (6)

// forward declare the sensor struct
typedef struct TEMT6000 TEMT6000;
typedef TEMT6000* TEMT6000_t;

/**
 * @brief TEMT6000 struct allows use of multiple bus for communication
 */
typedef struct TEMT6000 {
    uint8_t pin;
    uint16_t adc_val;
    uint16_t real_val;

    #if ADCS_CONVERTERS_ENABLE
        I2C_HandleTypeDef* hi2c;
        uint8_t ads_addr;
        uint8_t ads_channel;
        HAL_StatusTypeDef (*TEMT6000_read_adc)(TEMT6000_t p_sensor, I2C_HandleTypeDef* hi2c, uint8_t ch);
    #else
        // NOTE: This will give an error if the ADC is not enabled on Hardware
        ADC_HandleTypeDef* hadc;
        uint32_t adc_channel;
        HAL_StatusTypeDef (*TEMT6000_read_adc)(TEMT6000_t p_sensor, ADC_HandleTypeDef* hadc);
    #endif

} TEMT6000;

typedef struct {
	TEMT6000_t sensor;
	uint8_t channel;
}sun_sensor_t;


/* create sun sensor objects */
extern TEMT6000 sun_sensor_1;
extern TEMT6000 sun_sensor_2;
extern TEMT6000 sun_sensor_3;
extern TEMT6000 sun_sensor_4;
extern TEMT6000 sun_sensor_5;
extern TEMT6000 sun_sensor_6;

extern TEMT6000_t p_sun1;
extern TEMT6000_t p_sun2;
extern TEMT6000_t p_sun3;
extern TEMT6000_t p_sun4;
extern TEMT6000_t p_sun5;
extern TEMT6000_t p_sun6;

// hold an array of sun sensors
extern sun_sensor_t sun_sensors_raw_adc_arr[NUM_SUN_SENSORS];
extern sun_sensor_t sun_sensors_adc_ic_arr[NUM_SUN_SENSORS];

HAL_StatusTypeDef TEMT6000_init(TEMT6000_t p_sensor, void* bus, uint32_t ch);
HAL_StatusTypeDef TEMT6000_read_raw_adc(TEMT6000_t p_sensor);
uint16_t TEMT6000_read_raw_IC(TEMT6000_t p_sensor);
uint16_t TEMT6000_get_real_value(TEMT6000_t p_sensor);

#endif
