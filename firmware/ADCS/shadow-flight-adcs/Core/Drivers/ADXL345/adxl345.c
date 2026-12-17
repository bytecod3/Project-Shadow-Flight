/*
 * @file adxl345.c
 * @author Edwin
 * @date Dec 17 2026
 */


#include "adxl345.h"

/**
 * define sensor instance
 */

ADXL345 adxl345;
ADXL345_t p_adxl345 = &adxl345;

uint8_t ADXL345_init(ADXL345* a, I2C_HandleTypeDef* i2c_handle) {
	a->i2c_handle =  i2c_handle;
	a->acc[0] = 0.0;
	a->acc[1] = 0.0;
	a->acc[2] = 0.0;

	uint8_t status;
	uint8_t reg_data;
	char d[10];
	status = HAL_I2C_Mem_Read(a->i2c_handle, ADXL345_ADDRESS, DEV_ID_REG, I2C_MEMADD_SIZE_8BIT, &reg_data, 1, 1000);

	if(reg_data == 0xE5) {
		int l = snprintf(d, sizeof(d), "0x%02X\r\n", reg_data); // TODO: use safe printf

		// confirm sensitivity
		HAL_I2C_Mem_Read(i2c_handle, ADXL345_ADDRESS, BW_RATE_REG, I2C_MEMADD_SIZE_8BIT, &reg_data, 1, 1);
		ADXL345_write_register(a, BW_RATE_REG, &reg_data);
		//my_printf("BW_RATE_REG: 0x%02X\r\n", reg_data);

		// 400Hz output rate, 200Hz Bandwidth
		HAL_I2C_Mem_Read(i2c_handle, ADXL345_ADDRESS, BW_RATE_REG, I2C_MEMADD_SIZE_8BIT, &reg_data, 1, 1);
		reg_data = (reg_data & ~BW_RATE_MASK) | 0b00001100;
		ADXL345_write_register(a, BW_RATE_REG, &reg_data);

		// full resolution, 8g range
		HAL_I2C_Mem_Read(i2c_handle, ADXL345_ADDRESS, DATA_FORMAT_REG, I2C_MEMADD_SIZE_8BIT, &reg_data, 1, 1);
		reg_data = (reg_data & ~DATA_FORMAT_MASK) | 0b00001010;
		ADXL345_write_register(a, DATA_FORMAT_REG, &reg_data);

		// activate measurement and disable standby mode
		HAL_I2C_Mem_Read(i2c_handle, ADXL345_ADDRESS, POWER_CTL_REG, I2C_MEMADD_SIZE_8BIT, &reg_data, 1, 1);
		reg_data = (reg_data & ~PWR_CTRL_MASK) | 0b00001000;
		ADXL345_write_register(a, POWER_CTL_REG, &reg_data);

		status = 1;
	} else {
		status = 0;
	}

	return status;
}

/**
 * Read acceleration
 * Values are read in little-endian, LSB first
 */
void ADXL345_read_acceleration(ADXL345* a) {
	uint8_t data[6];

	HAL_I2C_Mem_Read(a->i2c_handle, ADXL345_ADDRESS, DATA_X0_REG,I2C_MEMADD_SIZE_8BIT, data, 6, 1000);

	int16_t x = (int16_t) (data[1] << 8) | data[0];
	int16_t y = (int16_t) (data[3] << 8) | data[2];
	int16_t z = (int16_t) (data[5] << 8) | data[4];

	a->acc[0] =(float) x * 0.0039f;
	a->acc[1] =(float) y * 0.0039f;
	a->acc[2] =(float) z * 0.0039f;

}

/**
 * put the device in standby mode.
 * Measurements are completely stopped
 * PWR_CTRL register 0X2D
 */
void ADXL345_standby(ADXL345* a) {
	uint8_t b;
	uint8_t s;

	s = ADXL345_read_register(a, POWER_CTL_REG, &b);
	if (s == HAL_OK) {
		b &= ~(1 << 3);
		HAL_I2C_Mem_Write(a->i2c_handle, ADXL345_ADDRESS, POWER_CTL_REG, I2C_MEMADD_SIZE_8BIT, &b, 1, READ_WAIT_TIME);
	}
}

/**
 * activate measurement
 */
void ADXL345_activate_measurement(ADXL345* a) {
	uint8_t b;
	uint8_t s;

	s = ADXL345_read_register(a, POWER_CTL_REG, &b);
	if(s == HAL_OK) {
		b |= (1 << 3);
		ADXL345_write_register(a, POWER_CTL_REG, &b);
	}
}

/**
 * put the sensor to sleep
 * stops measurement, switches to sampling rate specified by WAKEUP_BITS
 * The output data registers are still updated at the sampling rates specified by the
 * WAKEUP bits
 */
void ADXL345_sleep(ADXL345* a, uint8_t freq) {
	uint8_t b;
	uint8_t s;

	s = ADXL345_read_register(a, POWER_CTL_REG, &b);

	b &= ~( (1 << 0) | (1 << 1) );

	if (s == HAL_OK) {
		switch(freq){
			case HZ_8:
				b &= ~( (1 << 0) | (1 << 1) );
				break;

			case HZ_4:
				b |= (1 << 0);
				break;

			case HZ_2:
				b |= (1 << 1);
				break;

			case HZ_1:
				b |= (1 << 0) | (1 << 1);
				break;
		}

		// activate sleep
		b |= (1 << 2);
		ADXL345_write_register(a, POWER_CTL_REG, &b);
	}
}

/*
 * Wake up the sensor
 */
void ADXL345_wakeup(ADXL345* a) {
	uint8_t b;
	uint8_t s;

	s = ADXL345_read_register(a, POWER_CTL_REG, &b);

	if (s == HAL_OK) {
		ADXL345_standby(a);
		b &= ~(1 << 2);
		ADXL345_write_register(a, POWER_CTL_REG, &b);
		ADXL345_activate_measurement(a);
	}

}

/**
 * enable single tap
 */
void ADXL345_enable_single_tap(ADXL345* a) {

}


HAL_StatusTypeDef ADXL345_read_register(ADXL345* a, uint8_t reg, uint8_t* data) {
	return HAL_I2C_Mem_Read(a->i2c_handle, ADXL345_ADDRESS, reg, I2C_MEMADD_SIZE_8BIT, data, 1, 1000);
}

HAL_StatusTypeDef ADXL345_read_registers(ADXL345* a, uint8_t reg, uint8_t* data, uint8_t length) {
	return HAL_I2C_Mem_Read(a->i2c_handle, ADXL345_ADDRESS, reg, I2C_MEMADD_SIZE_8BIT, data, length, 1000);
}

HAL_StatusTypeDef ADXL345_write_register(ADXL345* a, uint8_t reg, uint8_t* data) {
	return  HAL_I2C_Mem_Write(a->i2c_handle, ADXL345_ADDRESS, reg, I2C_MEMADD_SIZE_8BIT, data, 1, 1000);
}
