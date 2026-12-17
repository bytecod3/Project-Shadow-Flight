/*
 * @file mlx90393.c
 * @brief 3-axis magnetometer
 * @date Dec 17 2026
 * @author Edwin
 */

#include "mlx90393.h"

MLX_SAMPLING_MODE_t sampling_mode = BURST_MODE;

MLX90393 mlx90393;
MLX90393_t p_mlx90393 = &mlx90393;

/**
 * @brief initialise sensor
 */
HAL_StatusTypeDef MLX90393_init(MLX90393_t p_sensor, I2C_HandleTypeDef* i2c_bus, uint8_t mode) {
	p_sensor->hi2c = i2c_bus;
	p_sensor->sample_mode = mode;
	p_sensor->address = ADDR;

	p_sensor->x_mag_flux = 0.0f;
	p_sensor->y_mag_flux = 0.0f;
	p_sensor->z_mag_flux = 0.0f;



}

/**
 * @brief Read a single register
 */
HAL_StatusTypeDef MLX90393_read_register(MLX90393_t p_sensor, uint8_t reg, uint8_t* data) {
	return HAL_I2C_Mem_Read(p_sensor->hi2c, p_sensor->address, reg, I2C_MEMADD_SIZE_8BIT, data, 1, 1000);
}

/**
 * @brief Read multiple registers
 */
HAL_StatusTypeDef MLX90393_read_registers(MLX90393_t p_sensor, uint8_t reg, uint8_t* data, uint8_t length) {
	return HAL_I2C_Mem_Read(p_sensor->hi2c, p_sensor->address, reg, I2C_MEMADD_SIZE_8BIT, data, length, 1000);
}

/**
 * @brief Write a single register
 */
HAL_StatusTypeDef MLX90393_write_register(MLX90393_t p_sensor, uint8_t reg, uint8_t* data) {
	return  HAL_I2C_Mem_Write(p_sensor->hi2c, p_sensor->address, reg, I2C_MEMADD_SIZE_8BIT, data, 1, 1000);
}
