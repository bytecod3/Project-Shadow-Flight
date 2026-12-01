/*
 * camera.c
 *
 *  Created on: Jul 7, 2026
 *      Author: edwin
 */

#include "camera.h"


/**
 * @brief initialize camera
 * @return 1 if initialization OK
 */
PAYLOAD_STATUS_T camera_init() {
	return ov7670_init(&hdcmi, &hdma_dcmi, &hi2c2);
}

/**
 * @brief Configure camera capture mode
 * @param mode Mode to use to capture image. Continuous or single frame
 */
PAYLOAD_STATUS_T camera_config(uint32_t mode) {
	uint32_t ov7670_mode;

	switch (mode) {
		case CAMERA_MODE_QVGA_RGB565:
			myprintf("Mode: RGB565 format\r\n");
			ov7670_mode = CAMERA_MODE_QVGA_RGB565;
			break;
		case CAMERA_MODE_QVGA_YUV:
			myprintf("Mode: YUV format\r\n");
			ov7670_mode = CAMERA_MODE_QVGA_YUV;
			break;
		default:
			printf("Capture mode not supported\r\n");
			return PAYLOAD_STATUS_ERR;
	}

	return ov7670_config(ov7670_mode);

}

/**
 * @brief start frame capture
 * @param cap_mode Mode to use to capture image. Continuous or single frame
 * @param dest_handle where to route the frame data to
 */
PAYLOAD_STATUS_T camera_start_cap(uint32_t cap_mode, void* dest_handle) {
	myprintf("CAMERA: camera call received, starting capture...\r\n");

	uint32_t ov7670_cap_mode;

	switch(cap_mode){
		case CAMERA_CAP_CONTINOUS:
			ov7670_cap_mode = CAMERA_CAP_CONTINOUS;
			break;
		case CAMERA_CAP_SINGLE_FRAME:
			ov7670_cap_mode = CAMERA_CAP_SINGLE_FRAME;
			break;
		default:
			myprintf("Capture mode %d is not supported\r\n", cap_mode);
			return PAYLOAD_STATUS_ERR;
	}

	return ov7670_start_capture(ov7670_cap_mode, (uint32_t) dest_handle);
}

/**
 * @brief Stop frame capture
 */
PAYLOAD_STATUS_T camera_stop_cap() {
	PAYLOAD_STATUS_T s = ov7670_stop_capture();
	myprintf("CAMERA STOP PAYLOAD STATUS: %d\r\n", s);
	return s;
}

/**
 * @brief Register call-backs used for handling vertical and horizontal sync events
 */
PAYLOAD_STATUS_T camera_register_callback(void(*cbHSYnc)(uint32_t h), void (*cbVSync)(uint32_t v)) {
	ov7670_register_callback(cbHSYnc, cbVSync);
}

//void read_reg(uint8_t addr) {
//
//
//}
















