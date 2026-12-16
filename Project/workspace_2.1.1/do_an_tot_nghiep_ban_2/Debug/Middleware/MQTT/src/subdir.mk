################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middleware/MQTT/src/mqtt_client.c \
../Middleware/MQTT/src/mqtt_packet.c 

OBJS += \
./Middleware/MQTT/src/mqtt_client.o \
./Middleware/MQTT/src/mqtt_packet.o 

C_DEPS += \
./Middleware/MQTT/src/mqtt_client.d \
./Middleware/MQTT/src/mqtt_packet.d 


# Each subdirectory must supply rules for building sources it contributes
Middleware/MQTT/src/%.o Middleware/MQTT/src/%.su Middleware/MQTT/src/%.cyclo: ../Middleware/MQTT/src/%.c Middleware/MQTT/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F407VETx -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../App/Inc -I../Middleware/MQTT/include -I../BSP/Inc -I../Config -I../Drivers/MCU/stm32f407/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Config/config_slave -I../services/include -I../Middleware/Modbus/include -I../Middleware/utils/CRC/include -I../Storage/include -I../diagnostics/include -I../FreeRTOS/Config -I../FreeRTOS/include -I../FreeRTOS/Kernel/include -I../FreeRTOS/Kernel/portable/ARM_CM4F -I../Middleware/Network/LwIP/src/include -I../Middleware/Network/Port/Include -I../Middleware/Serialization/include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middleware-2f-MQTT-2f-src

clean-Middleware-2f-MQTT-2f-src:
	-$(RM) ./Middleware/MQTT/src/mqtt_client.cyclo ./Middleware/MQTT/src/mqtt_client.d ./Middleware/MQTT/src/mqtt_client.o ./Middleware/MQTT/src/mqtt_client.su ./Middleware/MQTT/src/mqtt_packet.cyclo ./Middleware/MQTT/src/mqtt_packet.d ./Middleware/MQTT/src/mqtt_packet.o ./Middleware/MQTT/src/mqtt_packet.su

.PHONY: clean-Middleware-2f-MQTT-2f-src

