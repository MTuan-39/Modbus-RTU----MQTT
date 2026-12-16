################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middleware/Network/LwIP/src/core/ipv6/dhcp6.c \
../Middleware/Network/LwIP/src/core/ipv6/ethip6.c \
../Middleware/Network/LwIP/src/core/ipv6/icmp6.c \
../Middleware/Network/LwIP/src/core/ipv6/inet6.c \
../Middleware/Network/LwIP/src/core/ipv6/ip6.c \
../Middleware/Network/LwIP/src/core/ipv6/ip6_addr.c \
../Middleware/Network/LwIP/src/core/ipv6/ip6_frag.c \
../Middleware/Network/LwIP/src/core/ipv6/mld6.c \
../Middleware/Network/LwIP/src/core/ipv6/nd6.c 

OBJS += \
./Middleware/Network/LwIP/src/core/ipv6/dhcp6.o \
./Middleware/Network/LwIP/src/core/ipv6/ethip6.o \
./Middleware/Network/LwIP/src/core/ipv6/icmp6.o \
./Middleware/Network/LwIP/src/core/ipv6/inet6.o \
./Middleware/Network/LwIP/src/core/ipv6/ip6.o \
./Middleware/Network/LwIP/src/core/ipv6/ip6_addr.o \
./Middleware/Network/LwIP/src/core/ipv6/ip6_frag.o \
./Middleware/Network/LwIP/src/core/ipv6/mld6.o \
./Middleware/Network/LwIP/src/core/ipv6/nd6.o 

C_DEPS += \
./Middleware/Network/LwIP/src/core/ipv6/dhcp6.d \
./Middleware/Network/LwIP/src/core/ipv6/ethip6.d \
./Middleware/Network/LwIP/src/core/ipv6/icmp6.d \
./Middleware/Network/LwIP/src/core/ipv6/inet6.d \
./Middleware/Network/LwIP/src/core/ipv6/ip6.d \
./Middleware/Network/LwIP/src/core/ipv6/ip6_addr.d \
./Middleware/Network/LwIP/src/core/ipv6/ip6_frag.d \
./Middleware/Network/LwIP/src/core/ipv6/mld6.d \
./Middleware/Network/LwIP/src/core/ipv6/nd6.d 


# Each subdirectory must supply rules for building sources it contributes
Middleware/Network/LwIP/src/core/ipv6/%.o Middleware/Network/LwIP/src/core/ipv6/%.su Middleware/Network/LwIP/src/core/ipv6/%.cyclo: ../Middleware/Network/LwIP/src/core/ipv6/%.c Middleware/Network/LwIP/src/core/ipv6/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F407VETx -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../App/Inc -I../Middleware/MQTT/include -I../BSP/Inc -I../Config -I../Drivers/MCU/stm32f407/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Config/config_slave -I../services/include -I../Middleware/Modbus/include -I../Middleware/utils/CRC/include -I../Storage/include -I../diagnostics/include -I../FreeRTOS/Config -I../FreeRTOS/include -I../FreeRTOS/Kernel/include -I../FreeRTOS/Kernel/portable/ARM_CM4F -I../Middleware/Network/LwIP/src/include -I../Middleware/Network/Port/Include -I../Middleware/Serialization/include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middleware-2f-Network-2f-LwIP-2f-src-2f-core-2f-ipv6

clean-Middleware-2f-Network-2f-LwIP-2f-src-2f-core-2f-ipv6:
	-$(RM) ./Middleware/Network/LwIP/src/core/ipv6/dhcp6.cyclo ./Middleware/Network/LwIP/src/core/ipv6/dhcp6.d ./Middleware/Network/LwIP/src/core/ipv6/dhcp6.o ./Middleware/Network/LwIP/src/core/ipv6/dhcp6.su ./Middleware/Network/LwIP/src/core/ipv6/ethip6.cyclo ./Middleware/Network/LwIP/src/core/ipv6/ethip6.d ./Middleware/Network/LwIP/src/core/ipv6/ethip6.o ./Middleware/Network/LwIP/src/core/ipv6/ethip6.su ./Middleware/Network/LwIP/src/core/ipv6/icmp6.cyclo ./Middleware/Network/LwIP/src/core/ipv6/icmp6.d ./Middleware/Network/LwIP/src/core/ipv6/icmp6.o ./Middleware/Network/LwIP/src/core/ipv6/icmp6.su ./Middleware/Network/LwIP/src/core/ipv6/inet6.cyclo ./Middleware/Network/LwIP/src/core/ipv6/inet6.d ./Middleware/Network/LwIP/src/core/ipv6/inet6.o ./Middleware/Network/LwIP/src/core/ipv6/inet6.su ./Middleware/Network/LwIP/src/core/ipv6/ip6.cyclo ./Middleware/Network/LwIP/src/core/ipv6/ip6.d ./Middleware/Network/LwIP/src/core/ipv6/ip6.o ./Middleware/Network/LwIP/src/core/ipv6/ip6.su ./Middleware/Network/LwIP/src/core/ipv6/ip6_addr.cyclo ./Middleware/Network/LwIP/src/core/ipv6/ip6_addr.d ./Middleware/Network/LwIP/src/core/ipv6/ip6_addr.o ./Middleware/Network/LwIP/src/core/ipv6/ip6_addr.su ./Middleware/Network/LwIP/src/core/ipv6/ip6_frag.cyclo ./Middleware/Network/LwIP/src/core/ipv6/ip6_frag.d ./Middleware/Network/LwIP/src/core/ipv6/ip6_frag.o ./Middleware/Network/LwIP/src/core/ipv6/ip6_frag.su ./Middleware/Network/LwIP/src/core/ipv6/mld6.cyclo ./Middleware/Network/LwIP/src/core/ipv6/mld6.d ./Middleware/Network/LwIP/src/core/ipv6/mld6.o ./Middleware/Network/LwIP/src/core/ipv6/mld6.su ./Middleware/Network/LwIP/src/core/ipv6/nd6.cyclo ./Middleware/Network/LwIP/src/core/ipv6/nd6.d ./Middleware/Network/LwIP/src/core/ipv6/nd6.o ./Middleware/Network/LwIP/src/core/ipv6/nd6.su

.PHONY: clean-Middleware-2f-Network-2f-LwIP-2f-src-2f-core-2f-ipv6

