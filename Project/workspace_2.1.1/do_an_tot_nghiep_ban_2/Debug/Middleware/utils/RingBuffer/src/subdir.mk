################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middleware/utils/RingBuffer/src/ring_buffer.c 

OBJS += \
./Middleware/utils/RingBuffer/src/ring_buffer.o 

C_DEPS += \
./Middleware/utils/RingBuffer/src/ring_buffer.d 


# Each subdirectory must supply rules for building sources it contributes
Middleware/utils/RingBuffer/src/%.o Middleware/utils/RingBuffer/src/%.su Middleware/utils/RingBuffer/src/%.cyclo: ../Middleware/utils/RingBuffer/src/%.c Middleware/utils/RingBuffer/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F407VETx -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../App/Inc -I../Middleware/MQTT/include -I../BSP/Inc -I../Config -I../Drivers/MCU/stm32f407/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Config/config_slave -I../services/include -I../Middleware/Modbus/include -I../Middleware/utils/CRC/include -I../Storage/include -I../diagnostics/include -I../FreeRTOS/Config -I../FreeRTOS/include -I../FreeRTOS/Kernel/include -I../FreeRTOS/Kernel/portable/ARM_CM4F -I../Middleware/Network/LwIP/src/include -I../Middleware/Network/Port/Include -I../Middleware/Serialization/include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middleware-2f-utils-2f-RingBuffer-2f-src

clean-Middleware-2f-utils-2f-RingBuffer-2f-src:
	-$(RM) ./Middleware/utils/RingBuffer/src/ring_buffer.cyclo ./Middleware/utils/RingBuffer/src/ring_buffer.d ./Middleware/utils/RingBuffer/src/ring_buffer.o ./Middleware/utils/RingBuffer/src/ring_buffer.su

.PHONY: clean-Middleware-2f-utils-2f-RingBuffer-2f-src

