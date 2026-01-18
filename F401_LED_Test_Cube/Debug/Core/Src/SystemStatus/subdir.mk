################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/SystemStatus/SystemStatus.c 

OBJS += \
./Core/Src/SystemStatus/SystemStatus.o 

C_DEPS += \
./Core/Src/SystemStatus/SystemStatus.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/SystemStatus/%.o Core/Src/SystemStatus/%.su Core/Src/SystemStatus/%.cyclo: ../Core/Src/SystemStatus/%.c Core/Src/SystemStatus/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F401xC -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-SystemStatus

clean-Core-2f-Src-2f-SystemStatus:
	-$(RM) ./Core/Src/SystemStatus/SystemStatus.cyclo ./Core/Src/SystemStatus/SystemStatus.d ./Core/Src/SystemStatus/SystemStatus.o ./Core/Src/SystemStatus/SystemStatus.su

.PHONY: clean-Core-2f-Src-2f-SystemStatus

