################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/Kernel/portable/ARM_CM4F/port.c 

OBJS += \
./FreeRTOS/Kernel/portable/ARM_CM4F/port.o 

C_DEPS += \
./FreeRTOS/Kernel/portable/ARM_CM4F/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/Kernel/portable/ARM_CM4F/%.o FreeRTOS/Kernel/portable/ARM_CM4F/%.su FreeRTOS/Kernel/portable/ARM_CM4F/%.cyclo: ../FreeRTOS/Kernel/portable/ARM_CM4F/%.c FreeRTOS/Kernel/portable/ARM_CM4F/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F407VETx -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../App/Inc -I../Middleware/MQTT/include -I../BSP/Inc -I../Config -I../Drivers/MCU/stm32f407/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Config/config_slave -I../services/include -I../Middleware/Modbus/include -I../Middleware/utils/CRC/include -I../Storage/include -I../diagnostics/include -I../FreeRTOS/Config -I../FreeRTOS/include -I../FreeRTOS/Kernel/include -I../FreeRTOS/Kernel/portable/ARM_CM4F -I../Middleware/Network/LwIP/src/include -I../Middleware/Network/Port/Include -I../Middleware/Serialization/include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FreeRTOS-2f-Kernel-2f-portable-2f-ARM_CM4F

clean-FreeRTOS-2f-Kernel-2f-portable-2f-ARM_CM4F:
	-$(RM) ./FreeRTOS/Kernel/portable/ARM_CM4F/port.cyclo ./FreeRTOS/Kernel/portable/ARM_CM4F/port.d ./FreeRTOS/Kernel/portable/ARM_CM4F/port.o ./FreeRTOS/Kernel/portable/ARM_CM4F/port.su

.PHONY: clean-FreeRTOS-2f-Kernel-2f-portable-2f-ARM_CM4F

