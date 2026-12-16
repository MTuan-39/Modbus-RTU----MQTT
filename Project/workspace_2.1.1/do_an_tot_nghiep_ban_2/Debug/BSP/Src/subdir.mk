################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../BSP/Src/board.c \
../BSP/Src/bsp_button.c \
../BSP/Src/bsp_ethernet.c \
../BSP/Src/bsp_lan8720a.c \
../BSP/Src/bsp_led.c \
../BSP/Src/bsp_rs485.c \
../BSP/Src/bsp_usart1.c \
../BSP/Src/bsp_usart2.c \
../BSP/Src/bsp_w25qxx.c 

OBJS += \
./BSP/Src/board.o \
./BSP/Src/bsp_button.o \
./BSP/Src/bsp_ethernet.o \
./BSP/Src/bsp_lan8720a.o \
./BSP/Src/bsp_led.o \
./BSP/Src/bsp_rs485.o \
./BSP/Src/bsp_usart1.o \
./BSP/Src/bsp_usart2.o \
./BSP/Src/bsp_w25qxx.o 

C_DEPS += \
./BSP/Src/board.d \
./BSP/Src/bsp_button.d \
./BSP/Src/bsp_ethernet.d \
./BSP/Src/bsp_lan8720a.d \
./BSP/Src/bsp_led.d \
./BSP/Src/bsp_rs485.d \
./BSP/Src/bsp_usart1.d \
./BSP/Src/bsp_usart2.d \
./BSP/Src/bsp_w25qxx.d 


# Each subdirectory must supply rules for building sources it contributes
BSP/Src/%.o BSP/Src/%.su BSP/Src/%.cyclo: ../BSP/Src/%.c BSP/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F407VETx -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../App/Inc -I../Middleware/MQTT/include -I../BSP/Inc -I../Config -I../Drivers/MCU/stm32f407/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Config/config_slave -I../services/include -I../Middleware/Modbus/include -I../Middleware/utils/CRC/include -I../Storage/include -I../diagnostics/include -I../FreeRTOS/Config -I../FreeRTOS/include -I../FreeRTOS/Kernel/include -I../FreeRTOS/Kernel/portable/ARM_CM4F -I../Middleware/Network/LwIP/src/include -I../Middleware/Network/Port/Include -I../Middleware/Serialization/include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-BSP-2f-Src

clean-BSP-2f-Src:
	-$(RM) ./BSP/Src/board.cyclo ./BSP/Src/board.d ./BSP/Src/board.o ./BSP/Src/board.su ./BSP/Src/bsp_button.cyclo ./BSP/Src/bsp_button.d ./BSP/Src/bsp_button.o ./BSP/Src/bsp_button.su ./BSP/Src/bsp_ethernet.cyclo ./BSP/Src/bsp_ethernet.d ./BSP/Src/bsp_ethernet.o ./BSP/Src/bsp_ethernet.su ./BSP/Src/bsp_lan8720a.cyclo ./BSP/Src/bsp_lan8720a.d ./BSP/Src/bsp_lan8720a.o ./BSP/Src/bsp_lan8720a.su ./BSP/Src/bsp_led.cyclo ./BSP/Src/bsp_led.d ./BSP/Src/bsp_led.o ./BSP/Src/bsp_led.su ./BSP/Src/bsp_rs485.cyclo ./BSP/Src/bsp_rs485.d ./BSP/Src/bsp_rs485.o ./BSP/Src/bsp_rs485.su ./BSP/Src/bsp_usart1.cyclo ./BSP/Src/bsp_usart1.d ./BSP/Src/bsp_usart1.o ./BSP/Src/bsp_usart1.su ./BSP/Src/bsp_usart2.cyclo ./BSP/Src/bsp_usart2.d ./BSP/Src/bsp_usart2.o ./BSP/Src/bsp_usart2.su ./BSP/Src/bsp_w25qxx.cyclo ./BSP/Src/bsp_w25qxx.d ./BSP/Src/bsp_w25qxx.o ./BSP/Src/bsp_w25qxx.su

.PHONY: clean-BSP-2f-Src

