################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../diagnostics/src/assert.c \
../diagnostics/src/debug.c \
../diagnostics/src/diagnostics.c \
../diagnostics/src/fault.c \
../diagnostics/src/log.c 

OBJS += \
./diagnostics/src/assert.o \
./diagnostics/src/debug.o \
./diagnostics/src/diagnostics.o \
./diagnostics/src/fault.o \
./diagnostics/src/log.o 

C_DEPS += \
./diagnostics/src/assert.d \
./diagnostics/src/debug.d \
./diagnostics/src/diagnostics.d \
./diagnostics/src/fault.d \
./diagnostics/src/log.d 


# Each subdirectory must supply rules for building sources it contributes
diagnostics/src/%.o diagnostics/src/%.su diagnostics/src/%.cyclo: ../diagnostics/src/%.c diagnostics/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F407VETx -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../App/Inc -I../Middleware/MQTT/include -I../BSP/Inc -I../Config -I../Drivers/MCU/stm32f407/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Config/config_slave -I../services/include -I../Middleware/Modbus/include -I../Middleware/utils/CRC/include -I../Storage/include -I../diagnostics/include -I../FreeRTOS/Config -I../FreeRTOS/include -I../FreeRTOS/Kernel/include -I../FreeRTOS/Kernel/portable/ARM_CM4F -I../Middleware/Network/LwIP/src/include -I../Middleware/Network/Port/Include -I../Middleware/Serialization/include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-diagnostics-2f-src

clean-diagnostics-2f-src:
	-$(RM) ./diagnostics/src/assert.cyclo ./diagnostics/src/assert.d ./diagnostics/src/assert.o ./diagnostics/src/assert.su ./diagnostics/src/debug.cyclo ./diagnostics/src/debug.d ./diagnostics/src/debug.o ./diagnostics/src/debug.su ./diagnostics/src/diagnostics.cyclo ./diagnostics/src/diagnostics.d ./diagnostics/src/diagnostics.o ./diagnostics/src/diagnostics.su ./diagnostics/src/fault.cyclo ./diagnostics/src/fault.d ./diagnostics/src/fault.o ./diagnostics/src/fault.su ./diagnostics/src/log.cyclo ./diagnostics/src/log.d ./diagnostics/src/log.o ./diagnostics/src/log.su

.PHONY: clean-diagnostics-2f-src

