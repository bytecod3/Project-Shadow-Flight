/**
* @file temt6000.c
* @author Edwin
* @brief Driver for TEMT6000 ambient light sensing. This is an anlog sensors so we hust read the analog voltage
* and convert. This is a fallback to using the ADCS to capture the analog voltages, incase we need to jump the ADCS converters
 */

#include "temt6000.h"
#include "ads1015.h"

TEMT6000 sun_sensor_1;
TEMT6000 sun_sensor_2;
TEMT6000 sun_sensor_3;
TEMT6000 sun_sensor_4;
TEMT6000 sun_sensor_5;
TEMT6000 sun_sensor_6;

TEMT6000_t p_sun1 = &sun_sensor_1;
TEMT6000_t p_sun2 = &sun_sensor_2;
TEMT6000_t p_sun3 = &sun_sensor_3;
TEMT6000_t p_sun4 = &sun_sensor_4;
TEMT6000_t p_sun5 = &sun_sensor_5;
TEMT6000_t p_sun6 = &sun_sensor_6;

sun_sensor_t sun_sensors_raw_adc_arr[NUM_SUN_SENSORS];
sun_sensor_t sun_sensors_adc_ic_arr[NUM_SUN_SENSORS];


HAL_StatusTypeDef TEMT6000_init(TEMT6000_t p_sensor, void* bus, uint32_t ch) {
    #if ADCS_CONVERTERS_ENABLE
        p_sensor->hi2c = (I2C_HandleTypeDef*) bus;
        p_sensor->ads_channel = ch;
        p_sensor->TEMT6000_read_adc = TEMT6000_read_raw_adc;

        // initial settings for the converter ICs
    #else 
        p_sensor->hadc = (ADC_HandleTypeDef*) bus;
        p_sensor->channel = channel;
        p_sensor->TEMT6000_read_adc = TEMT6000_read_adc_ic;

        /* enable callibration for each sensor */

    #endif

    p_sensor->adc_val = 0;
    p_sensor->real_val = 0;
    return HAL_OK;
}

/**
 * @brief Read the raw ADC value from pin connected to the sun sensor
 * Note that for this to work, the hardware must be configured for ADC sampling
 * Default method uses ADCS converters
 * There are 6 sun sensors in total
 *
 * Configure with the following settings
 * - Asynchronous clock mode div by 256
 * - Resolution 12bits
 * - Right alignment
 * - Continous conversion mode Enabled
 * - Software trigger
 * - Sampling time for CH6 (92.5 cycles)
 * - DMA continous requests Enabled
 */
HAL_StatusTypeDef TEMT6000_read_raw_adc(TEMT6000_t p_sensor) {


}

/**
 * @brief Read from the ADC converter IC channel
 */
uint16_t TEMT6000_read_adc_ic(TEMT6000_t p_sensor) {


}

uint16_t TEMT6000_get_real_value(TEMT6000_t p_sensor);
