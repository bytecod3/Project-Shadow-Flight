################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Drivers/TEMT6000X01/temt6000.c 

OBJS += \
./Core/Drivers/TEMT6000X01/temt6000.o 

C_DEPS += \
./Core/Drivers/TEMT6000X01/temt6000.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Drivers/TEMT6000X01/%.o Core/Drivers/TEMT6000X01/%.su Core/Drivers/TEMT6000X01/%.cyclo: ../Core/Drivers/TEMT6000X01/%.c Core/Drivers/TEMT6000X01/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F401xC -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I"C:/Users/edwin.mwiti/Desktop/repositories/Project-Shadow-Flight/firmware/ADCS/shadow-flight-adcs/Core/Drivers" -I"C:/Users/edwin.mwiti/Desktop/repositories/Project-Shadow-Flight/firmware/ADCS/shadow-flight-adcs/Core/Drivers/ADXL345" -I"C:/Users/edwin.mwiti/Desktop/repositories/Project-Shadow-Flight/firmware/ADCS/shadow-flight-adcs/Core/Drivers/ATGM336H" -I"C:/Users/edwin.mwiti/Desktop/repositories/Project-Shadow-Flight/firmware/ADCS/shadow-flight-adcs/Core/Drivers/ADS1015ID" -I"C:/Users/edwin.mwiti/Desktop/repositories/Project-Shadow-Flight/firmware/ADCS/shadow-flight-adcs/Core/Drivers/MLX90393" -I"C:/Users/edwin.mwiti/Desktop/repositories/Project-Shadow-Flight/firmware/ADCS/shadow-flight-adcs/Core/Drivers/MPU6050" -I"C:/Users/edwin.mwiti/Desktop/repositories/Project-Shadow-Flight/firmware/ADCS/shadow-flight-adcs/Core/Drivers/TEMT6000X01" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Drivers-2f-TEMT6000X01

clean-Core-2f-Drivers-2f-TEMT6000X01:
	-$(RM) ./Core/Drivers/TEMT6000X01/temt6000.cyclo ./Core/Drivers/TEMT6000X01/temt6000.d ./Core/Drivers/TEMT6000X01/temt6000.o ./Core/Drivers/TEMT6000X01/temt6000.su

.PHONY: clean-Core-2f-Drivers-2f-TEMT6000X01

