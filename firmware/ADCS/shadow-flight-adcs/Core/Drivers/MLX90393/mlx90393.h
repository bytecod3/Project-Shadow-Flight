/*
 * @file mlx90393.h
 * @brief 3-axis magnetometer driver
 * The MLX90393 uses a command-based communication protocol,
 * a little bit different from the I2C direct request and read.
 * @date Dec 17, 2026
 * @author Edwin
 */

#ifndef MLX90393_MLX90393_H_
#define MLX90393_MLX90393_H_

#include "stm32f4xx.h"


/**
 * @brief Registers and definitions
 */
#define ADDR 			(0xAA)

/**
 * @brief Commands list
 * The following commands are conditionally accepted
 *
 * MODE	____________________SYMBOL___________PURPOSE
 * Start burst mode			SB				Continuously perform measurements
 * Start wake-up on change	SW				Monitor for changes and wake up on accordingly
 * Start single measurement	SM				Perform one measurement
 * Read measurement			RM				Retrieve measurement results
 * Read register			RR				Read an internal configuration register
 * Write register			WR				Write to an internal configuration register
 * Exit mode				EX				Exit the current operating mode
 * Memory recall			HR				Recall stored configuration from non-volatile memory
 * Memory store 			HS				Store configuration in non-volatile memory
 * Reset					RT				Reset the sensor
 *
 */
#define CMD_RESET			(0xF0)
#define CMD_MEM_STORE		(0xE0)
#define CMD_MEM_RECALL		(0xD0)
#define CMD_EXIT_MODE		(0x80)

typedef enum {
	CMD_SB = 0x1F, 		/* start burst mode */
	CMD_SW = 0x2F,		/* start wake-up on change */
	CMD_SM = 0x3F,
	CMD_RM = 0x3F,
	CMD_RR,
	CMD_WR,
	CMD_EX,
	CMD_HR,
	CMD_HS,
	CMD_RT

} MLX90393_Command_List_t;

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
