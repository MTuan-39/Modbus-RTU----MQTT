################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middleware/Serialization/src/json_encoder.c 

OBJS += \
./Middleware/Serialization/src/json_encoder.o 

C_DEPS += \
./Middleware/Serialization/src/json_encoder.d 


# Each subdirectory must supply rules for building sources it contributes
Middleware/Serialization/src/%.o Middleware/Serialization/src/%.su Middleware/Serialization/src/%.cyclo: ../Middleware/Serialization/src/%.c Middleware/Serialization/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F407VETx -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../App/Inc -I../Middleware/MQTT/include -I../BSP/Inc -I../Config -I../Drivers/MCU/stm32f407/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Config/config_slave -I../services/include -I../Middleware/Modbus/include -I../Middleware/utils/CRC/include -I../Storage/include -I../diagnostics/include -I../FreeRTOS/Config -I../FreeRTOS/include -I../FreeRTOS/Kernel/include -I../FreeRTOS/Kernel/portable/ARM_CM4F -I../Middleware/Network/LwIP/src/include -I../Middleware/Network/Port/Include -I../Middleware/Serialization/include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middleware-2f-Serialization-2f-src

clean-Middleware-2f-Serialization-2f-src:
	-$(RM) ./Middleware/Serialization/src/json_encoder.cyclo ./Middleware/Serialization/src/json_encoder.d ./Middleware/Serialization/src/json_encoder.o ./Middleware/Serialization/src/json_encoder.su

.PHONY: clean-Middleware-2f-Serialization-2f-src

