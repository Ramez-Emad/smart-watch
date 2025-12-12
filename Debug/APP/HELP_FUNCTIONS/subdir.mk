################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../APP/HELP_FUNCTIONS/HF.c 

OBJS += \
./APP/HELP_FUNCTIONS/HF.o 

C_DEPS += \
./APP/HELP_FUNCTIONS/HF.d 


# Each subdirectory must supply rules for building sources it contributes
APP/HELP_FUNCTIONS/%.o: ../APP/HELP_FUNCTIONS/%.c APP/HELP_FUNCTIONS/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: AVR Compiler'
	avr-gcc -Wall -g2 -gstabs -O0 -fpack-struct -fshort-enums -ffunction-sections -fdata-sections -std=gnu99 -funsigned-char -funsigned-bitfields -mmcu=atmega32 -DF_CPU=8000000UL -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


