################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middleware/Network/LwIP/src/core/altcp.c \
../Middleware/Network/LwIP/src/core/altcp_alloc.c \
../Middleware/Network/LwIP/src/core/altcp_tcp.c \
../Middleware/Network/LwIP/src/core/def.c \
../Middleware/Network/LwIP/src/core/dns.c \
../Middleware/Network/LwIP/src/core/inet_chksum.c \
../Middleware/Network/LwIP/src/core/init.c \
../Middleware/Network/LwIP/src/core/ip.c \
../Middleware/Network/LwIP/src/core/mem.c \
../Middleware/Network/LwIP/src/core/memp.c \
../Middleware/Network/LwIP/src/core/netif.c \
../Middleware/Network/LwIP/src/core/pbuf.c \
../Middleware/Network/LwIP/src/core/raw.c \
../Middleware/Network/LwIP/src/core/stats.c \
../Middleware/Network/LwIP/src/core/sys.c \
../Middleware/Network/LwIP/src/core/tcp.c \
../Middleware/Network/LwIP/src/core/tcp_in.c \
../Middleware/Network/LwIP/src/core/tcp_out.c \
../Middleware/Network/LwIP/src/core/timeouts.c \
../Middleware/Network/LwIP/src/core/udp.c 

OBJS += \
./Middleware/Network/LwIP/src/core/altcp.o \
./Middleware/Network/LwIP/src/core/altcp_alloc.o \
./Middleware/Network/LwIP/src/core/altcp_tcp.o \
./Middleware/Network/LwIP/src/core/def.o \
./Middleware/Network/LwIP/src/core/dns.o \
./Middleware/Network/LwIP/src/core/inet_chksum.o \
./Middleware/Network/LwIP/src/core/init.o \
./Middleware/Network/LwIP/src/core/ip.o \
./Middleware/Network/LwIP/src/core/mem.o \
./Middleware/Network/LwIP/src/core/memp.o \
./Middleware/Network/LwIP/src/core/netif.o \
./Middleware/Network/LwIP/src/core/pbuf.o \
./Middleware/Network/LwIP/src/core/raw.o \
./Middleware/Network/LwIP/src/core/stats.o \
./Middleware/Network/LwIP/src/core/sys.o \
./Middleware/Network/LwIP/src/core/tcp.o \
./Middleware/Network/LwIP/src/core/tcp_in.o \
./Middleware/Network/LwIP/src/core/tcp_out.o \
./Middleware/Network/LwIP/src/core/timeouts.o \
./Middleware/Network/LwIP/src/core/udp.o 

C_DEPS += \
./Middleware/Network/LwIP/src/core/altcp.d \
./Middleware/Network/LwIP/src/core/altcp_alloc.d \
./Middleware/Network/LwIP/src/core/altcp_tcp.d \
./Middleware/Network/LwIP/src/core/def.d \
./Middleware/Network/LwIP/src/core/dns.d \
./Middleware/Network/LwIP/src/core/inet_chksum.d \
./Middleware/Network/LwIP/src/core/init.d \
./Middleware/Network/LwIP/src/core/ip.d \
./Middleware/Network/LwIP/src/core/mem.d \
./Middleware/Network/LwIP/src/core/memp.d \
./Middleware/Network/LwIP/src/core/netif.d \
./Middleware/Network/LwIP/src/core/pbuf.d \
./Middleware/Network/LwIP/src/core/raw.d \
./Middleware/Network/LwIP/src/core/stats.d \
./Middleware/Network/LwIP/src/core/sys.d \
./Middleware/Network/LwIP/src/core/tcp.d \
./Middleware/Network/LwIP/src/core/tcp_in.d \
./Middleware/Network/LwIP/src/core/tcp_out.d \
./Middleware/Network/LwIP/src/core/timeouts.d \
./Middleware/Network/LwIP/src/core/udp.d 


# Each subdirectory must supply rules for building sources it contributes
Middleware/Network/LwIP/src/core/%.o Middleware/Network/LwIP/src/core/%.su Middleware/Network/LwIP/src/core/%.cyclo: ../Middleware/Network/LwIP/src/core/%.c Middleware/Network/LwIP/src/core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F407VETx -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../App/Inc -I../Middleware/MQTT/include -I../BSP/Inc -I../Config -I../Drivers/MCU/stm32f407/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Config/config_slave -I../services/include -I../Middleware/Modbus/include -I../Middleware/utils/CRC/include -I../Storage/include -I../diagnostics/include -I../FreeRTOS/Config -I../FreeRTOS/include -I../FreeRTOS/Kernel/include -I../FreeRTOS/Kernel/portable/ARM_CM4F -I../Middleware/Network/LwIP/src/include -I../Middleware/Network/Port/Include -I../Middleware/Serialization/include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middleware-2f-Network-2f-LwIP-2f-src-2f-core

clean-Middleware-2f-Network-2f-LwIP-2f-src-2f-core:
	-$(RM) ./Middleware/Network/LwIP/src/core/altcp.cyclo ./Middleware/Network/LwIP/src/core/altcp.d ./Middleware/Network/LwIP/src/core/altcp.o ./Middleware/Network/LwIP/src/core/altcp.su ./Middleware/Network/LwIP/src/core/altcp_alloc.cyclo ./Middleware/Network/LwIP/src/core/altcp_alloc.d ./Middleware/Network/LwIP/src/core/altcp_alloc.o ./Middleware/Network/LwIP/src/core/altcp_alloc.su ./Middleware/Network/LwIP/src/core/altcp_tcp.cyclo ./Middleware/Network/LwIP/src/core/altcp_tcp.d ./Middleware/Network/LwIP/src/core/altcp_tcp.o ./Middleware/Network/LwIP/src/core/altcp_tcp.su ./Middleware/Network/LwIP/src/core/def.cyclo ./Middleware/Network/LwIP/src/core/def.d ./Middleware/Network/LwIP/src/core/def.o ./Middleware/Network/LwIP/src/core/def.su ./Middleware/Network/LwIP/src/core/dns.cyclo ./Middleware/Network/LwIP/src/core/dns.d ./Middleware/Network/LwIP/src/core/dns.o ./Middleware/Network/LwIP/src/core/dns.su ./Middleware/Network/LwIP/src/core/inet_chksum.cyclo ./Middleware/Network/LwIP/src/core/inet_chksum.d ./Middleware/Network/LwIP/src/core/inet_chksum.o ./Middleware/Network/LwIP/src/core/inet_chksum.su ./Middleware/Network/LwIP/src/core/init.cyclo ./Middleware/Network/LwIP/src/core/init.d ./Middleware/Network/LwIP/src/core/init.o ./Middleware/Network/LwIP/src/core/init.su ./Middleware/Network/LwIP/src/core/ip.cyclo ./Middleware/Network/LwIP/src/core/ip.d ./Middleware/Network/LwIP/src/core/ip.o ./Middleware/Network/LwIP/src/core/ip.su ./Middleware/Network/LwIP/src/core/mem.cyclo ./Middleware/Network/LwIP/src/core/mem.d ./Middleware/Network/LwIP/src/core/mem.o ./Middleware/Network/LwIP/src/core/mem.su ./Middleware/Network/LwIP/src/core/memp.cyclo ./Middleware/Network/LwIP/src/core/memp.d ./Middleware/Network/LwIP/src/core/memp.o ./Middleware/Network/LwIP/src/core/memp.su ./Middleware/Network/LwIP/src/core/netif.cyclo ./Middleware/Network/LwIP/src/core/netif.d ./Middleware/Network/LwIP/src/core/netif.o ./Middleware/Network/LwIP/src/core/netif.su ./Middleware/Network/LwIP/src/core/pbuf.cyclo ./Middleware/Network/LwIP/src/core/pbuf.d ./Middleware/Network/LwIP/src/core/pbuf.o ./Middleware/Network/LwIP/src/core/pbuf.su ./Middleware/Network/LwIP/src/core/raw.cyclo ./Middleware/Network/LwIP/src/core/raw.d ./Middleware/Network/LwIP/src/core/raw.o ./Middleware/Network/LwIP/src/core/raw.su ./Middleware/Network/LwIP/src/core/stats.cyclo ./Middleware/Network/LwIP/src/core/stats.d ./Middleware/Network/LwIP/src/core/stats.o ./Middleware/Network/LwIP/src/core/stats.su ./Middleware/Network/LwIP/src/core/sys.cyclo ./Middleware/Network/LwIP/src/core/sys.d ./Middleware/Network/LwIP/src/core/sys.o ./Middleware/Network/LwIP/src/core/sys.su ./Middleware/Network/LwIP/src/core/tcp.cyclo ./Middleware/Network/LwIP/src/core/tcp.d ./Middleware/Network/LwIP/src/core/tcp.o ./Middleware/Network/LwIP/src/core/tcp.su ./Middleware/Network/LwIP/src/core/tcp_in.cyclo ./Middleware/Network/LwIP/src/core/tcp_in.d ./Middleware/Network/LwIP/src/core/tcp_in.o ./Middleware/Network/LwIP/src/core/tcp_in.su ./Middleware/Network/LwIP/src/core/tcp_out.cyclo ./Middleware/Network/LwIP/src/core/tcp_out.d ./Middleware/Network/LwIP/src/core/tcp_out.o ./Middleware/Network/LwIP/src/core/tcp_out.su ./Middleware/Network/LwIP/src/core/timeouts.cyclo ./Middleware/Network/LwIP/src/core/timeouts.d ./Middleware/Network/LwIP/src/core/timeouts.o ./Middleware/Network/LwIP/src/core/timeouts.su ./Middleware/Network/LwIP/src/core/udp.cyclo ./Middleware/Network/LwIP/src/core/udp.d ./Middleware/Network/LwIP/src/core/udp.o ./Middleware/Network/LwIP/src/core/udp.su

.PHONY: clean-Middleware-2f-Network-2f-LwIP-2f-src-2f-core

