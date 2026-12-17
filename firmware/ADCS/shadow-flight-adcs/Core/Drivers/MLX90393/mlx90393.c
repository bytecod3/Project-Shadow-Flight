/*
 * @file mlx90393.c
 * @brief 3-axis magnetometer
 * @date Dec 17 2026
 * @author Edwin
 */

MLX_SAMPLING_MODE_t sampling_mode = BURST_MODE;

HAL_StatusTypeDef MLX90393_read_register(ADXL345* a, uint8_t reg, uint8_t* data) {
	return HAL_I2C_Mem_Read(a->i2c_handle, ADXL345_ADDRESS, reg, I2C_MEMADD_SIZE_8BIT, data, 1, 1000);
}

HAL_StatusTypeDef ADXL345_read_registers(ADXL345* a, uint8_t reg, uint8_t* data, uint8_t length) {
	return HAL_I2C_Mem_Read(a->i2c_handle, ADXL345_ADDRESS, reg, I2C_MEMADD_SIZE_8BIT, data, length, 1000);
}

HAL_StatusTypeDef ADXL345_write_register(ADXL345* a, uint8_t reg, uint8_t* data) {
	return  HAL_I2C_Mem_Write(a->i2c_handle, ADXL345_ADDRESS, reg, I2C_MEMADD_SIZE_8BIT, data, 1, 1000);
}
