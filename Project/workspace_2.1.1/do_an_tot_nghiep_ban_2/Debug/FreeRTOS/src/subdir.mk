################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/src/freertos_hooks.c \
../FreeRTOS/src/modbus_task.c \
../FreeRTOS/src/mqtt_task.c \
../FreeRTOS/src/os_sync.c \
../FreeRTOS/src/system_task.c \
../FreeRTOS/src/task_manager.c 

OBJS += \
./FreeRTOS/src/freertos_hooks.o \
./FreeRTOS/src/modbus_task.o \
./FreeRTOS/src/mqtt_task.o \
./FreeRTOS/src/os_sync.o \
./FreeRTOS/src/system_task.o \
./FreeRTOS/src/task_manager.o 

C_DEPS += \
./FreeRTOS/src/freertos_hooks.d \
./FreeRTOS/src/modbus_task.d \
./FreeRTOS/src/mqtt_task.d \
./FreeRTOS/src/os_sync.d \
./FreeRTOS/src/system_task.d \
./FreeRTOS/src/task_manager.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/src/%.o FreeRTOS/src/%.su FreeRTOS/src/%.cyclo: ../FreeRTOS/src/%.c FreeRTOS/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F407VETx -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../App/Inc -I../Middleware/MQTT/include -I../BSP/Inc -I../Config -I../Drivers/MCU/stm32f407/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Config/config_slave -I../services/include -I../Middleware/Modbus/include -I../Middleware/utils/CRC/include -I../Storage/include -I../diagnostics/include -I../FreeRTOS/Config -I../FreeRTOS/include -I../FreeRTOS/Kernel/include -I../FreeRTOS/Kernel/portable/ARM_CM4F -I../Middleware/Network/LwIP/src/include -I../Middleware/Network/Port/Include -I../Middleware/Serialization/include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FreeRTOS-2f-src

clean-FreeRTOS-2f-src:
	-$(RM) ./FreeRTOS/src/freertos_hooks.cyclo ./FreeRTOS/src/freertos_hooks.d ./FreeRTOS/src/freertos_hooks.o ./FreeRTOS/src/freertos_hooks.su ./FreeRTOS/src/modbus_task.cyclo ./FreeRTOS/src/modbus_task.d ./FreeRTOS/src/modbus_task.o ./FreeRTOS/src/modbus_task.su ./FreeRTOS/src/mqtt_task.cyclo ./FreeRTOS/src/mqtt_task.d ./FreeRTOS/src/mqtt_task.o ./FreeRTOS/src/mqtt_task.su ./FreeRTOS/src/os_sync.cyclo ./FreeRTOS/src/os_sync.d ./FreeRTOS/src/os_sync.o ./FreeRTOS/src/os_sync.su ./FreeRTOS/src/system_task.cyclo ./FreeRTOS/src/system_task.d ./FreeRTOS/src/system_task.o ./FreeRTOS/src/system_task.su ./FreeRTOS/src/task_manager.cyclo ./FreeRTOS/src/task_manager.d ./FreeRTOS/src/task_manager.o ./FreeRTOS/src/task_manager.su

.PHONY: clean-FreeRTOS-2f-src

