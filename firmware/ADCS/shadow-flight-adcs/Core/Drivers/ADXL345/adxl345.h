/*
 * adxl345.h
 *
 *  Created on: Dec 17, 2026
 *      Author: edwin.mwiti
 */

#ifndef DRIVERS_ADXL345_ADXL345_H_
#define DRIVERS_ADXL345_ADXL345_H_

#include "stm32f4xx.h"

#include "main.h"
#include "string.h"

// register map
#define DEV_ID_REG	(0x00)
#define DEVICE_ID	(0x35)
#define BW_RATE_REG	(0x2C)
#define POWER_CTL_REG (0x2D)
#define DATA_FORMAT_REG (0x31)
#define DATA_X0_REG	(0x32)
#define DATA_X1_REG	(0x33)
#define DATA_Y0_REG	(0x34)
#define DATA_Y1_REG (0x35)
#define DATA_Z0_REG	(0x36)
#define DATA_Z1_REG	(0x37)
#define ADXL345_ADDRESS	(0x1D << 1)
#define MAX_G (8)
#define BW    (100)
#define DATA_FORMAT_MASK    (0b00000111)
#define BW_RATE_MASK		(0b00001111)
#define PWR_CTRL_MASK 		(0b00001100)

// other definitions
#define READ_WAIT_TIME  (1000)

/*
 * @brief specify the wake up and sample during sleep mode
 */
enum SLEEP_SAMPLE_FREQ {
	HZ_8,
	HZ_4,
	HZ_2,
	HZ_1
};

/**
 * @brief represents ADXL345 device
 *
 */
typedef struct {
	I2C_HandleTypeDef* i2c_handle;
	float acc[3];
} ADXL345;

typedef ADXL345* ADXL345_t;

extern ADXL345 adxl345;
extern ADXL345_t p_adxl345;

uint8_t ADXL345_init(ADXL345_t p_sensor, I2C_HandleTypeDef* i2c_handle);
void ADXL345_read_acceleration(ADXL345_t p_sensor);
void ADXL345_standby(ADXL345_t p_sensor );
void ADXL345_activate_measurement(ADXL345_t p_sensor);
void ADXL345_sleep(ADXL345_t p_sensor, uint8_t freq);
void ADXL345_wakeup(ADXL345_t p_sensor);
void ADXL345_enable_single_tap(ADXL345_t p_sensor);
void ADXL345_enable_double_tap(ADXL345_t p_sensor);
void ADXL345_detect_free_fall(ADXL345_t p_sensor);
void ADXL345_detect_inactivity(ADXL345_t p_sensor);
void ADXL345_detect_activity(ADXL345_t p_sensor);

HAL_StatusTypeDef ADXL345_read_register(ADXL345_t p_sensor, uint8_t reg, uint8_t* data);
HAL_StatusTypeDef ADXL345_read_registers(ADXL345_t p_sensor, uint8_t reg, uint8_t* data, uint8_t length);
HAL_StatusTypeDef ADXL345_write_register(ADXL345_t p_sensor, uint8_t reg, uint8_t* data);

#endif /* DRIVERS_ADXL345_ADXL345_H_ */
