################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include services/src/subdir.mk
-include diagnostics/src/subdir.mk
-include Storage/src/subdir.mk
-include Startup/subdir.mk
-include Src/subdir.mk
-include Security/src/subdir.mk
-include Middleware/utils/RingBuffer/src/subdir.mk
-include Middleware/utils/CRC/src/subdir.mk
-include Middleware/Serialization/src/subdir.mk
-include Middleware/Network/Port/src/subdir.mk
-include Middleware/Network/LwIP/src/netif/subdir.mk
-include Middleware/Network/LwIP/src/core/ipv6/subdir.mk
-include Middleware/Network/LwIP/src/core/ipv4/subdir.mk
-include Middleware/Network/LwIP/src/core/subdir.mk
-include Middleware/Network/LwIP/src/api/subdir.mk
-include Middleware/Modbus/src/subdir.mk
-include Middleware/MQTT/src/subdir.mk
-include FreeRTOS/src/subdir.mk
-include FreeRTOS/Kernel/portable/MemMang/subdir.mk
-include FreeRTOS/Kernel/portable/ARM_CM4F/subdir.mk
-include FreeRTOS/Kernel/subdir.mk
-include Drivers/STM32F4xx_HAL_Driver/Src/Legacy/subdir.mk
-include Drivers/STM32F4xx_HAL_Driver/Src/subdir.mk
-include Drivers/MCU/stm32f407/Src/subdir.mk
-include Drivers/Devices/W25Qxx/subdir.mk
-include Drivers/Devices/LAN8720A/subdir.mk
-include Drivers/CMSIS/Device/ST/STM32F4xx/Source/Templates/subdir.mk
-include BSP/Src/subdir.mk
-include App/Src/subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := do_an_tot_nghiep_ban_2
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
EXECUTABLES += \
do_an_tot_nghiep_ban_2.elf \

MAP_FILES += \
do_an_tot_nghiep_ban_2.map \

SIZE_OUTPUT += \
default.size.stdout \

OBJDUMP_LIST += \
do_an_tot_nghiep_ban_2.list \


# All Target
all: main-build

# Main-build Target
main-build: do_an_tot_nghiep_ban_2.elf secondary-outputs

# Tool invocations
do_an_tot_nghiep_ban_2.elf do_an_tot_nghiep_ban_2.map: $(OBJS) $(USER_OBJS) C:\Users\Admin\STM32CubeIDE\workspace_2.1.1\do_an_tot_nghiep_ban_2\STM32F407VETX_FLASH.ld makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-gcc -o "do_an_tot_nghiep_ban_2.elf" @"objects.list" $(USER_OBJS) $(LIBS) -mcpu=cortex-m4 -T"C:\Users\Admin\STM32CubeIDE\workspace_2.1.1\do_an_tot_nghiep_ban_2\STM32F407VETX_FLASH.ld" --specs=nosys.specs -Wl,-Map="do_an_tot_nghiep_ban_2.map" -Wl,--gc-sections -static --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -Wl,--start-group -lc -lm -Wl,--end-group
	@echo 'Finished building target: $@'
	@echo ' '

default.size.stdout: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-size  $(EXECUTABLES)
	@echo 'Finished building: $@'
	@echo ' '

do_an_tot_nghiep_ban_2.list: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objdump -h -S $(EXECUTABLES) > "do_an_tot_nghiep_ban_2.list"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) default.size.stdout do_an_tot_nghiep_ban_2.elf do_an_tot_nghiep_ban_2.list do_an_tot_nghiep_ban_2.map
	-@echo ' '

secondary-outputs: $(SIZE_OUTPUT) $(OBJDUMP_LIST)

fail-specified-linker-script-missing:
	@echo 'Error: Cannot find the specified linker script. Check the linker settings in the build configuration.'
	@exit 2

warn-no-linker-script-specified:
	@echo 'Warning: No linker script specified. Check the linker settings in the build configuration.'

.PHONY: all clean dependents main-build fail-specified-linker-script-missing warn-no-linker-script-specified

-include ../makefile.targets
