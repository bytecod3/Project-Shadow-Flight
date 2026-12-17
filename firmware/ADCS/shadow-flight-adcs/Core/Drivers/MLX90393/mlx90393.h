/*
 * @file mlx90393.h
 * @brief 3-axis magnetometer driver
 * @date Dec 17, 2026
 * @author Edwin
 */

#ifndef MLX90393_MLX90393_H_
#define MLX90393_MLX90393_H_

#include "stm32f4xx.h"


/**
 * Registers and definitions
 */

#define ADDR 			(0xAA)


/**
 * @brief MLX90393 sensor struct
 *
 */
typedef struct {

	I2C_HandleTypeDef* hi2c;
	uint8_t sample_mode;
	uint8_t address;

	uint16_t raw_data[4];
	float x_mag_flux;
	float y_mag_flux;
	float z_mag_flux;
	float temperature;

} MLX90393;

typedef MLX90393* MLX90393_t;

extern MLX90393 mlx90393;
extern MLX90393_t p_mlx90393;

/**
 * @brief define which mode we want to use
 * BURST MODE
 * SINGLE-MEASUREMENT MODE
 * WAKE-ON-CHANGE MODE
 */
typedef enum {
	BURST_MODE = 0,
	SINGLE_MEASUREMENT_MODE,
	WAKE_ON_CHANGE_MODE
} MLX_SAMPLING_MODE_t;

extern MLX_SAMPLING_MODE_t sampling_mode;

/**
 * @brief initialise sensor
 */
HAL_StatusTypeDef MLX90393_init(MLX90393_t p_sensor, I2C_HandleTypeDef* i2c_bus, uint8_t mode);

/**
 * @brief Read a single register
 */
HAL_StatusTypeDef MLX90393_read_register(MLX90393_t p_sensor, uint8_t reg, uint8_t* data);

/**
 * @brief Read multiple registers
 */
HAL_StatusTypeDef MLX90393_read_registers(MLX90393_t p_sensor, uint8_t reg, uint8_t* data, uint8_t length);

/**
 * @brief Write a single register
 */
HAL_StatusTypeDef MLX90393_write_register(MLX90393_t p_sensor, uint8_t reg, uint8_t* data);

/**
 * @brief Read data from the magnetometer
 *
 * in BURST_MODE,
 * INT pin goes HIGH to indicate the presence of data
 * It will remain HIGH until the master has sent the command to read out at least one of the
 * converted quantities
 *
 * If the master fails to read on time, the INT pin is strobed LOW for 10us, and the next
 * rising edge will indicate a new set of data is ready
 *
 * in SINGLE_MEASUREMENT_MODE
 *
 * in WAKE_ON_CHANGE_MODE
 */
void MLX90393_sample_data(MLX90393_t p_sensor);

#endif /* _MLX90393_MLX90393_H_ */
