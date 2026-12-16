################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middleware/Network/LwIP/src/api/api_lib.c \
../Middleware/Network/LwIP/src/api/api_msg.c \
../Middleware/Network/LwIP/src/api/err.c \
../Middleware/Network/LwIP/src/api/if_api.c \
../Middleware/Network/LwIP/src/api/netbuf.c \
../Middleware/Network/LwIP/src/api/netdb.c \
../Middleware/Network/LwIP/src/api/netifapi.c \
../Middleware/Network/LwIP/src/api/sockets.c \
../Middleware/Network/LwIP/src/api/tcpip.c 

OBJS += \
./Middleware/Network/LwIP/src/api/api_lib.o \
./Middleware/Network/LwIP/src/api/api_msg.o \
./Middleware/Network/LwIP/src/api/err.o \
./Middleware/Network/LwIP/src/api/if_api.o \
./Middleware/Network/LwIP/src/api/netbuf.o \
./Middleware/Network/LwIP/src/api/netdb.o \
./Middleware/Network/LwIP/src/api/netifapi.o \
./Middleware/Network/LwIP/src/api/sockets.o \
./Middleware/Network/LwIP/src/api/tcpip.o 

C_DEPS += \
./Middleware/Network/LwIP/src/api/api_lib.d \
./Middleware/Network/LwIP/src/api/api_msg.d \
./Middleware/Network/LwIP/src/api/err.d \
./Middleware/Network/LwIP/src/api/if_api.d \
./Middleware/Network/LwIP/src/api/netbuf.d \
./Middleware/Network/LwIP/src/api/netdb.d \
./Middleware/Network/LwIP/src/api/netifapi.d \
./Middleware/Network/LwIP/src/api/sockets.d \
./Middleware/Network/LwIP/src/api/tcpip.d 


# Each subdirectory must supply rules for building sources it contributes
Middleware/Network/LwIP/src/api/%.o Middleware/Network/LwIP/src/api/%.su Middleware/Network/LwIP/src/api/%.cyclo: ../Middleware/Network/LwIP/src/api/%.c Middleware/Network/LwIP/src/api/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F407VETx -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../App/Inc -I../Middleware/MQTT/include -I../BSP/Inc -I../Config -I../Drivers/MCU/stm32f407/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Config/config_slave -I../services/include -I../Middleware/Modbus/include -I../Middleware/utils/CRC/include -I../Storage/include -I../diagnostics/include -I../FreeRTOS/Config -I../FreeRTOS/include -I../FreeRTOS/Kernel/include -I../FreeRTOS/Kernel/portable/ARM_CM4F -I../Middleware/Network/LwIP/src/include -I../Middleware/Network/Port/Include -I../Middleware/Serialization/include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middleware-2f-Network-2f-LwIP-2f-src-2f-api

clean-Middleware-2f-Network-2f-LwIP-2f-src-2f-api:
	-$(RM) ./Middleware/Network/LwIP/src/api/api_lib.cyclo ./Middleware/Network/LwIP/src/api/api_lib.d ./Middleware/Network/LwIP/src/api/api_lib.o ./Middleware/Network/LwIP/src/api/api_lib.su ./Middleware/Network/LwIP/src/api/api_msg.cyclo ./Middleware/Network/LwIP/src/api/api_msg.d ./Middleware/Network/LwIP/src/api/api_msg.o ./Middleware/Network/LwIP/src/api/api_msg.su ./Middleware/Network/LwIP/src/api/err.cyclo ./Middleware/Network/LwIP/src/api/err.d ./Middleware/Network/LwIP/src/api/err.o ./Middleware/Network/LwIP/src/api/err.su ./Middleware/Network/LwIP/src/api/if_api.cyclo ./Middleware/Network/LwIP/src/api/if_api.d ./Middleware/Network/LwIP/src/api/if_api.o ./Middleware/Network/LwIP/src/api/if_api.su ./Middleware/Network/LwIP/src/api/netbuf.cyclo ./Middleware/Network/LwIP/src/api/netbuf.d ./Middleware/Network/LwIP/src/api/netbuf.o ./Middleware/Network/LwIP/src/api/netbuf.su ./Middleware/Network/LwIP/src/api/netdb.cyclo ./Middleware/Network/LwIP/src/api/netdb.d ./Middleware/Network/LwIP/src/api/netdb.o ./Middleware/Network/LwIP/src/api/netdb.su ./Middleware/Network/LwIP/src/api/netifapi.cyclo ./Middleware/Network/LwIP/src/api/netifapi.d ./Middleware/Network/LwIP/src/api/netifapi.o ./Middleware/Network/LwIP/src/api/netifapi.su ./Middleware/Network/LwIP/src/api/sockets.cyclo ./Middleware/Network/LwIP/src/api/sockets.d ./Middleware/Network/LwIP/src/api/sockets.o ./Middleware/Network/LwIP/src/api/sockets.su ./Middleware/Network/LwIP/src/api/tcpip.cyclo ./Middleware/Network/LwIP/src/api/tcpip.d ./Middleware/Network/LwIP/src/api/tcpip.o ./Middleware/Network/LwIP/src/api/tcpip.su

.PHONY: clean-Middleware-2f-Network-2f-LwIP-2f-src-2f-api

