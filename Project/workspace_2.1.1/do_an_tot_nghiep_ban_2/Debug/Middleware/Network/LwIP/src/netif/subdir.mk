################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middleware/Network/LwIP/src/netif/bridgeif.c \
../Middleware/Network/LwIP/src/netif/bridgeif_fdb.c \
../Middleware/Network/LwIP/src/netif/ethernet.c \
../Middleware/Network/LwIP/src/netif/lowpan6.c \
../Middleware/Network/LwIP/src/netif/lowpan6_ble.c \
../Middleware/Network/LwIP/src/netif/lowpan6_common.c \
../Middleware/Network/LwIP/src/netif/zepif.c 

OBJS += \
./Middleware/Network/LwIP/src/netif/bridgeif.o \
./Middleware/Network/LwIP/src/netif/bridgeif_fdb.o \
./Middleware/Network/LwIP/src/netif/ethernet.o \
./Middleware/Network/LwIP/src/netif/lowpan6.o \
./Middleware/Network/LwIP/src/netif/lowpan6_ble.o \
./Middleware/Network/LwIP/src/netif/lowpan6_common.o \
./Middleware/Network/LwIP/src/netif/zepif.o 

C_DEPS += \
./Middleware/Network/LwIP/src/netif/bridgeif.d \
./Middleware/Network/LwIP/src/netif/bridgeif_fdb.d \
./Middleware/Network/LwIP/src/netif/ethernet.d \
./Middleware/Network/LwIP/src/netif/lowpan6.d \
./Middleware/Network/LwIP/src/netif/lowpan6_ble.d \
./Middleware/Network/LwIP/src/netif/lowpan6_common.d \
./Middleware/Network/LwIP/src/netif/zepif.d 


# Each subdirectory must supply rules for building sources it contributes
Middleware/Network/LwIP/src/netif/%.o Middleware/Network/LwIP/src/netif/%.su Middleware/Network/LwIP/src/netif/%.cyclo: ../Middleware/Network/LwIP/src/netif/%.c Middleware/Network/LwIP/src/netif/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F407VETx -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../App/Inc -I../Middleware/MQTT/include -I../BSP/Inc -I../Config -I../Drivers/MCU/stm32f407/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Config/config_slave -I../services/include -I../Middleware/Modbus/include -I../Middleware/utils/CRC/include -I../Storage/include -I../diagnostics/include -I../FreeRTOS/Config -I../FreeRTOS/include -I../FreeRTOS/Kernel/include -I../FreeRTOS/Kernel/portable/ARM_CM4F -I../Middleware/Network/LwIP/src/include -I../Middleware/Network/Port/Include -I../Middleware/Serialization/include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middleware-2f-Network-2f-LwIP-2f-src-2f-netif

clean-Middleware-2f-Network-2f-LwIP-2f-src-2f-netif:
	-$(RM) ./Middleware/Network/LwIP/src/netif/bridgeif.cyclo ./Middleware/Network/LwIP/src/netif/bridgeif.d ./Middleware/Network/LwIP/src/netif/bridgeif.o ./Middleware/Network/LwIP/src/netif/bridgeif.su ./Middleware/Network/LwIP/src/netif/bridgeif_fdb.cyclo ./Middleware/Network/LwIP/src/netif/bridgeif_fdb.d ./Middleware/Network/LwIP/src/netif/bridgeif_fdb.o ./Middleware/Network/LwIP/src/netif/bridgeif_fdb.su ./Middleware/Network/LwIP/src/netif/ethernet.cyclo ./Middleware/Network/LwIP/src/netif/ethernet.d ./Middleware/Network/LwIP/src/netif/ethernet.o ./Middleware/Network/LwIP/src/netif/ethernet.su ./Middleware/Network/LwIP/src/netif/lowpan6.cyclo ./Middleware/Network/LwIP/src/netif/lowpan6.d ./Middleware/Network/LwIP/src/netif/lowpan6.o ./Middleware/Network/LwIP/src/netif/lowpan6.su ./Middleware/Network/LwIP/src/netif/lowpan6_ble.cyclo ./Middleware/Network/LwIP/src/netif/lowpan6_ble.d ./Middleware/Network/LwIP/src/netif/lowpan6_ble.o ./Middleware/Network/LwIP/src/netif/lowpan6_ble.su ./Middleware/Network/LwIP/src/netif/lowpan6_common.cyclo ./Middleware/Network/LwIP/src/netif/lowpan6_common.d ./Middleware/Network/LwIP/src/netif/lowpan6_common.o ./Middleware/Network/LwIP/src/netif/lowpan6_common.su ./Middleware/Network/LwIP/src/netif/zepif.cyclo ./Middleware/Network/LwIP/src/netif/zepif.d ./Middleware/Network/LwIP/src/netif/zepif.o ./Middleware/Network/LwIP/src/netif/zepif.su

.PHONY: clean-Middleware-2f-Network-2f-LwIP-2f-src-2f-netif

