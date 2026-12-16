################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/MCU/stm32f407/Src/eth_hw.c \
../Drivers/MCU/stm32f407/Src/exti_hw.c \
../Drivers/MCU/stm32f407/Src/gpio_hw.c \
../Drivers/MCU/stm32f407/Src/rcc_hw.c \
../Drivers/MCU/stm32f407/Src/spi_hw.c \
../Drivers/MCU/stm32f407/Src/system_clock_hw.c \
../Drivers/MCU/stm32f407/Src/timer_hw.c \
../Drivers/MCU/stm32f407/Src/uart_hw.c \
../Drivers/MCU/stm32f407/Src/watchdog_hw.c 

OBJS += \
./Drivers/MCU/stm32f407/Src/eth_hw.o \
./Drivers/MCU/stm32f407/Src/exti_hw.o \
./Drivers/MCU/stm32f407/Src/gpio_hw.o \
./Drivers/MCU/stm32f407/Src/rcc_hw.o \
./Drivers/MCU/stm32f407/Src/spi_hw.o \
./Drivers/MCU/stm32f407/Src/system_clock_hw.o \
./Drivers/MCU/stm32f407/Src/timer_hw.o \
./Drivers/MCU/stm32f407/Src/uart_hw.o \
./Drivers/MCU/stm32f407/Src/watchdog_hw.o 

C_DEPS += \
./Drivers/MCU/stm32f407/Src/eth_hw.d \
./Drivers/MCU/stm32f407/Src/exti_hw.d \
./Drivers/MCU/stm32f407/Src/gpio_hw.d \
./Drivers/MCU/stm32f407/Src/rcc_hw.d \
./Drivers/MCU/stm32f407/Src/spi_hw.d \
./Drivers/MCU/stm32f407/Src/system_clock_hw.d \
./Drivers/MCU/stm32f407/Src/timer_hw.d \
./Drivers/MCU/stm32f407/Src/uart_hw.d \
./Drivers/MCU/stm32f407/Src/watchdog_hw.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/MCU/stm32f407/Src/%.o Drivers/MCU/stm32f407/Src/%.su Drivers/MCU/stm32f407/Src/%.cyclo: ../Drivers/MCU/stm32f407/Src/%.c Drivers/MCU/stm32f407/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F407VETx -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../App/Inc -I../Middleware/MQTT/include -I../BSP/Inc -I../Config -I../Drivers/MCU/stm32f407/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Config/config_slave -I../services/include -I../Middleware/Modbus/include -I../Middleware/utils/CRC/include -I../Storage/include -I../diagnostics/include -I../FreeRTOS/Config -I../FreeRTOS/include -I../FreeRTOS/Kernel/include -I../FreeRTOS/Kernel/portable/ARM_CM4F -I../Middleware/Network/LwIP/src/include -I../Middleware/Network/Port/Include -I../Middleware/Serialization/include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-MCU-2f-stm32f407-2f-Src

clean-Drivers-2f-MCU-2f-stm32f407-2f-Src:
	-$(RM) ./Drivers/MCU/stm32f407/Src/eth_hw.cyclo ./Drivers/MCU/stm32f407/Src/eth_hw.d ./Drivers/MCU/stm32f407/Src/eth_hw.o ./Drivers/MCU/stm32f407/Src/eth_hw.su ./Drivers/MCU/stm32f407/Src/exti_hw.cyclo ./Drivers/MCU/stm32f407/Src/exti_hw.d ./Drivers/MCU/stm32f407/Src/exti_hw.o ./Drivers/MCU/stm32f407/Src/exti_hw.su ./Drivers/MCU/stm32f407/Src/gpio_hw.cyclo ./Drivers/MCU/stm32f407/Src/gpio_hw.d ./Drivers/MCU/stm32f407/Src/gpio_hw.o ./Drivers/MCU/stm32f407/Src/gpio_hw.su ./Drivers/MCU/stm32f407/Src/rcc_hw.cyclo ./Drivers/MCU/stm32f407/Src/rcc_hw.d ./Drivers/MCU/stm32f407/Src/rcc_hw.o ./Drivers/MCU/stm32f407/Src/rcc_hw.su ./Drivers/MCU/stm32f407/Src/spi_hw.cyclo ./Drivers/MCU/stm32f407/Src/spi_hw.d ./Drivers/MCU/stm32f407/Src/spi_hw.o ./Drivers/MCU/stm32f407/Src/spi_hw.su ./Drivers/MCU/stm32f407/Src/system_clock_hw.cyclo ./Drivers/MCU/stm32f407/Src/system_clock_hw.d ./Drivers/MCU/stm32f407/Src/system_clock_hw.o ./Drivers/MCU/stm32f407/Src/system_clock_hw.su ./Drivers/MCU/stm32f407/Src/timer_hw.cyclo ./Drivers/MCU/stm32f407/Src/timer_hw.d ./Drivers/MCU/stm32f407/Src/timer_hw.o ./Drivers/MCU/stm32f407/Src/timer_hw.su ./Drivers/MCU/stm32f407/Src/uart_hw.cyclo ./Drivers/MCU/stm32f407/Src/uart_hw.d ./Drivers/MCU/stm32f407/Src/uart_hw.o ./Drivers/MCU/stm32f407/Src/uart_hw.su ./Drivers/MCU/stm32f407/Src/watchdog_hw.cyclo ./Drivers/MCU/stm32f407/Src/watchdog_hw.d ./Drivers/MCU/stm32f407/Src/watchdog_hw.o ./Drivers/MCU/stm32f407/Src/watchdog_hw.su

.PHONY: clean-Drivers-2f-MCU-2f-stm32f407-2f-Src

