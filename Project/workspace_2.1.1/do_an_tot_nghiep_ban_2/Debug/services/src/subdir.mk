################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../services/src/config_service.c \
../services/src/connection_manager.c \
../services/src/data_pipeline.c \
../services/src/health_monitor.c \
../services/src/modbus_service.c \
../services/src/mqtt_service.c \
../services/src/storage_service.c \
../services/src/system_service.c \
../services/src/time_service.c \
../services/src/watchdog_service.c 

OBJS += \
./services/src/config_service.o \
./services/src/connection_manager.o \
./services/src/data_pipeline.o \
./services/src/health_monitor.o \
./services/src/modbus_service.o \
./services/src/mqtt_service.o \
./services/src/storage_service.o \
./services/src/system_service.o \
./services/src/time_service.o \
./services/src/watchdog_service.o 

C_DEPS += \
./services/src/config_service.d \
./services/src/connection_manager.d \
./services/src/data_pipeline.d \
./services/src/health_monitor.d \
./services/src/modbus_service.d \
./services/src/mqtt_service.d \
./services/src/storage_service.d \
./services/src/system_service.d \
./services/src/time_service.d \
./services/src/watchdog_service.d 


# Each subdirectory must supply rules for building sources it contributes
services/src/%.o services/src/%.su services/src/%.cyclo: ../services/src/%.c services/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F407VETx -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../App/Inc -I../Middleware/MQTT/include -I../BSP/Inc -I../Config -I../Drivers/MCU/stm32f407/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Config/config_slave -I../services/include -I../Middleware/Modbus/include -I../Middleware/utils/CRC/include -I../Storage/include -I../diagnostics/include -I../FreeRTOS/Config -I../FreeRTOS/include -I../FreeRTOS/Kernel/include -I../FreeRTOS/Kernel/portable/ARM_CM4F -I../Middleware/Network/LwIP/src/include -I../Middleware/Network/Port/Include -I../Middleware/Serialization/include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-services-2f-src

clean-services-2f-src:
	-$(RM) ./services/src/config_service.cyclo ./services/src/config_service.d ./services/src/config_service.o ./services/src/config_service.su ./services/src/connection_manager.cyclo ./services/src/connection_manager.d ./services/src/connection_manager.o ./services/src/connection_manager.su ./services/src/data_pipeline.cyclo ./services/src/data_pipeline.d ./services/src/data_pipeline.o ./services/src/data_pipeline.su ./services/src/health_monitor.cyclo ./services/src/health_monitor.d ./services/src/health_monitor.o ./services/src/health_monitor.su ./services/src/modbus_service.cyclo ./services/src/modbus_service.d ./services/src/modbus_service.o ./services/src/modbus_service.su ./services/src/mqtt_service.cyclo ./services/src/mqtt_service.d ./services/src/mqtt_service.o ./services/src/mqtt_service.su ./services/src/storage_service.cyclo ./services/src/storage_service.d ./services/src/storage_service.o ./services/src/storage_service.su ./services/src/system_service.cyclo ./services/src/system_service.d ./services/src/system_service.o ./services/src/system_service.su ./services/src/time_service.cyclo ./services/src/time_service.d ./services/src/time_service.o ./services/src/time_service.su ./services/src/watchdog_service.cyclo ./services/src/watchdog_service.d ./services/src/watchdog_service.o ./services/src/watchdog_service.su

.PHONY: clean-services-2f-src

