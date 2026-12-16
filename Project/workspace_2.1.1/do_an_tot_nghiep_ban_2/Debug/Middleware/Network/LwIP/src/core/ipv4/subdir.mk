################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middleware/Network/LwIP/src/core/ipv4/autoip.c \
../Middleware/Network/LwIP/src/core/ipv4/dhcp.c \
../Middleware/Network/LwIP/src/core/ipv4/etharp.c \
../Middleware/Network/LwIP/src/core/ipv4/icmp.c \
../Middleware/Network/LwIP/src/core/ipv4/igmp.c \
../Middleware/Network/LwIP/src/core/ipv4/ip4.c \
../Middleware/Network/LwIP/src/core/ipv4/ip4_addr.c \
../Middleware/Network/LwIP/src/core/ipv4/ip4_frag.c 

OBJS += \
./Middleware/Network/LwIP/src/core/ipv4/autoip.o \
./Middleware/Network/LwIP/src/core/ipv4/dhcp.o \
./Middleware/Network/LwIP/src/core/ipv4/etharp.o \
./Middleware/Network/LwIP/src/core/ipv4/icmp.o \
./Middleware/Network/LwIP/src/core/ipv4/igmp.o \
./Middleware/Network/LwIP/src/core/ipv4/ip4.o \
./Middleware/Network/LwIP/src/core/ipv4/ip4_addr.o \
./Middleware/Network/LwIP/src/core/ipv4/ip4_frag.o 

C_DEPS += \
./Middleware/Network/LwIP/src/core/ipv4/autoip.d \
./Middleware/Network/LwIP/src/core/ipv4/dhcp.d \
./Middleware/Network/LwIP/src/core/ipv4/etharp.d \
./Middleware/Network/LwIP/src/core/ipv4/icmp.d \
./Middleware/Network/LwIP/src/core/ipv4/igmp.d \
./Middleware/Network/LwIP/src/core/ipv4/ip4.d \
./Middleware/Network/LwIP/src/core/ipv4/ip4_addr.d \
./Middleware/Network/LwIP/src/core/ipv4/ip4_frag.d 


# Each subdirectory must supply rules for building sources it contributes
Middleware/Network/LwIP/src/core/ipv4/%.o Middleware/Network/LwIP/src/core/ipv4/%.su Middleware/Network/LwIP/src/core/ipv4/%.cyclo: ../Middleware/Network/LwIP/src/core/ipv4/%.c Middleware/Network/LwIP/src/core/ipv4/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F407VETx -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../App/Inc -I../Middleware/MQTT/include -I../BSP/Inc -I../Config -I../Drivers/MCU/stm32f407/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Config/config_slave -I../services/include -I../Middleware/Modbus/include -I../Middleware/utils/CRC/include -I../Storage/include -I../diagnostics/include -I../FreeRTOS/Config -I../FreeRTOS/include -I../FreeRTOS/Kernel/include -I../FreeRTOS/Kernel/portable/ARM_CM4F -I../Middleware/Network/LwIP/src/include -I../Middleware/Network/Port/Include -I../Middleware/Serialization/include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middleware-2f-Network-2f-LwIP-2f-src-2f-core-2f-ipv4

clean-Middleware-2f-Network-2f-LwIP-2f-src-2f-core-2f-ipv4:
	-$(RM) ./Middleware/Network/LwIP/src/core/ipv4/autoip.cyclo ./Middleware/Network/LwIP/src/core/ipv4/autoip.d ./Middleware/Network/LwIP/src/core/ipv4/autoip.o ./Middleware/Network/LwIP/src/core/ipv4/autoip.su ./Middleware/Network/LwIP/src/core/ipv4/dhcp.cyclo ./Middleware/Network/LwIP/src/core/ipv4/dhcp.d ./Middleware/Network/LwIP/src/core/ipv4/dhcp.o ./Middleware/Network/LwIP/src/core/ipv4/dhcp.su ./Middleware/Network/LwIP/src/core/ipv4/etharp.cyclo ./Middleware/Network/LwIP/src/core/ipv4/etharp.d ./Middleware/Network/LwIP/src/core/ipv4/etharp.o ./Middleware/Network/LwIP/src/core/ipv4/etharp.su ./Middleware/Network/LwIP/src/core/ipv4/icmp.cyclo ./Middleware/Network/LwIP/src/core/ipv4/icmp.d ./Middleware/Network/LwIP/src/core/ipv4/icmp.o ./Middleware/Network/LwIP/src/core/ipv4/icmp.su ./Middleware/Network/LwIP/src/core/ipv4/igmp.cyclo ./Middleware/Network/LwIP/src/core/ipv4/igmp.d ./Middleware/Network/LwIP/src/core/ipv4/igmp.o ./Middleware/Network/LwIP/src/core/ipv4/igmp.su ./Middleware/Network/LwIP/src/core/ipv4/ip4.cyclo ./Middleware/Network/LwIP/src/core/ipv4/ip4.d ./Middleware/Network/LwIP/src/core/ipv4/ip4.o ./Middleware/Network/LwIP/src/core/ipv4/ip4.su ./Middleware/Network/LwIP/src/core/ipv4/ip4_addr.cyclo ./Middleware/Network/LwIP/src/core/ipv4/ip4_addr.d ./Middleware/Network/LwIP/src/core/ipv4/ip4_addr.o ./Middleware/Network/LwIP/src/core/ipv4/ip4_addr.su ./Middleware/Network/LwIP/src/core/ipv4/ip4_frag.cyclo ./Middleware/Network/LwIP/src/core/ipv4/ip4_frag.d ./Middleware/Network/LwIP/src/core/ipv4/ip4_frag.o ./Middleware/Network/LwIP/src/core/ipv4/ip4_frag.su

.PHONY: clean-Middleware-2f-Network-2f-LwIP-2f-src-2f-core-2f-ipv4

