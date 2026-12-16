################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/Devices/Slave_Sensor/sht20.c 

OBJS += \
./Drivers/Devices/Slave_Sensor/sht20.o 

C_DEPS += \
./Drivers/Devices/Slave_Sensor/sht20.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/Devices/Slave_Sensor/%.o Drivers/Devices/Slave_Sensor/%.su Drivers/Devices/Slave_Sensor/%.cyclo: ../Drivers/Devices/Slave_Sensor/%.c Drivers/Devices/Slave_Sensor/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F407VETx -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../App/Inc -I../BSP/Inc -I../Config -I../Drivers/MCU/stm32f407/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Drivers/Devices/Slave_Sensor -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-Devices-2f-Slave_Sensor

clean-Drivers-2f-Devices-2f-Slave_Sensor:
	-$(RM) ./Drivers/Devices/Slave_Sensor/sht20.cyclo ./Drivers/Devices/Slave_Sensor/sht20.d ./Drivers/Devices/Slave_Sensor/sht20.o ./Drivers/Devices/Slave_Sensor/sht20.su

.PHONY: clean-Drivers-2f-Devices-2f-Slave_Sensor

