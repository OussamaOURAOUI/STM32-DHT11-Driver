################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (10.3-2021.10)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/dht11/dht11.c 

OBJS += \
./Drivers/dht11/dht11.o 

C_DEPS += \
./Drivers/dht11/dht11.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/dht11/%.o Drivers/dht11/%.su Drivers/dht11/%.cyclo: ../Drivers/dht11/%.c Drivers/dht11/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m0plus -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32G071xx -c -I../Core/Inc -I../Drivers/STM32G0xx_HAL_Driver/Inc -I../Drivers/STM32G0xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32G0xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/OURAOUI/Desktop/STM32L152RE_Test/blinkyG/Drivers/dht11" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Drivers-2f-dht11

clean-Drivers-2f-dht11:
	-$(RM) ./Drivers/dht11/dht11.cyclo ./Drivers/dht11/dht11.d ./Drivers/dht11/dht11.o ./Drivers/dht11/dht11.su

.PHONY: clean-Drivers-2f-dht11

