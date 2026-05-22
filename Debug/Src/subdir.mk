################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/can_app.c \
../Src/dtc.c \
../Src/eeprom.c \
../Src/main.c \
../Src/pmic.c \
../Src/syscalls.c \
../Src/sysmem.c \
../Src/testcase.c \
../Src/uart_log.c 

OBJS += \
./Src/can_app.o \
./Src/dtc.o \
./Src/eeprom.o \
./Src/main.o \
./Src/pmic.o \
./Src/syscalls.o \
./Src/sysmem.o \
./Src/testcase.o \
./Src/uart_log.o 

C_DEPS += \
./Src/can_app.d \
./Src/dtc.d \
./Src/eeprom.d \
./Src/main.d \
./Src/pmic.d \
./Src/syscalls.d \
./Src/sysmem.d \
./Src/testcase.d \
./Src/uart_log.d 


# Each subdirectory must supply rules for building sources it contributes
Src/%.o Src/%.su Src/%.cyclo: ../Src/%.c Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F446RETx -c -I../Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src

clean-Src:
	-$(RM) ./Src/can_app.cyclo ./Src/can_app.d ./Src/can_app.o ./Src/can_app.su ./Src/dtc.cyclo ./Src/dtc.d ./Src/dtc.o ./Src/dtc.su ./Src/eeprom.cyclo ./Src/eeprom.d ./Src/eeprom.o ./Src/eeprom.su ./Src/main.cyclo ./Src/main.d ./Src/main.o ./Src/main.su ./Src/pmic.cyclo ./Src/pmic.d ./Src/pmic.o ./Src/pmic.su ./Src/syscalls.cyclo ./Src/syscalls.d ./Src/syscalls.o ./Src/syscalls.su ./Src/sysmem.cyclo ./Src/sysmem.d ./Src/sysmem.o ./Src/sysmem.su ./Src/testcase.cyclo ./Src/testcase.d ./Src/testcase.o ./Src/testcase.su ./Src/uart_log.cyclo ./Src/uart_log.d ./Src/uart_log.o ./Src/uart_log.su

.PHONY: clean-Src

