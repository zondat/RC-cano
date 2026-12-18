################################################################################
# MRS Version: 3.1.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Peripheral/inc/src/ch32v00X_adc.c \
../Peripheral/inc/src/ch32v00X_dbgmcu.c \
../Peripheral/inc/src/ch32v00X_dma.c \
../Peripheral/inc/src/ch32v00X_exti.c \
../Peripheral/inc/src/ch32v00X_flash.c \
../Peripheral/inc/src/ch32v00X_gpio.c \
../Peripheral/inc/src/ch32v00X_i2c.c \
../Peripheral/inc/src/ch32v00X_iwdg.c \
../Peripheral/inc/src/ch32v00X_misc.c \
../Peripheral/inc/src/ch32v00X_opa.c \
../Peripheral/inc/src/ch32v00X_pwr.c \
../Peripheral/inc/src/ch32v00X_rcc.c \
../Peripheral/inc/src/ch32v00X_spi.c \
../Peripheral/inc/src/ch32v00X_tim.c \
../Peripheral/inc/src/ch32v00X_usart.c \
../Peripheral/inc/src/ch32v00X_wwdg.c 

C_DEPS += \
./Peripheral/inc/src/ch32v00X_adc.d \
./Peripheral/inc/src/ch32v00X_dbgmcu.d \
./Peripheral/inc/src/ch32v00X_dma.d \
./Peripheral/inc/src/ch32v00X_exti.d \
./Peripheral/inc/src/ch32v00X_flash.d \
./Peripheral/inc/src/ch32v00X_gpio.d \
./Peripheral/inc/src/ch32v00X_i2c.d \
./Peripheral/inc/src/ch32v00X_iwdg.d \
./Peripheral/inc/src/ch32v00X_misc.d \
./Peripheral/inc/src/ch32v00X_opa.d \
./Peripheral/inc/src/ch32v00X_pwr.d \
./Peripheral/inc/src/ch32v00X_rcc.d \
./Peripheral/inc/src/ch32v00X_spi.d \
./Peripheral/inc/src/ch32v00X_tim.d \
./Peripheral/inc/src/ch32v00X_usart.d \
./Peripheral/inc/src/ch32v00X_wwdg.d 

OBJS += \
./Peripheral/inc/src/ch32v00X_adc.o \
./Peripheral/inc/src/ch32v00X_dbgmcu.o \
./Peripheral/inc/src/ch32v00X_dma.o \
./Peripheral/inc/src/ch32v00X_exti.o \
./Peripheral/inc/src/ch32v00X_flash.o \
./Peripheral/inc/src/ch32v00X_gpio.o \
./Peripheral/inc/src/ch32v00X_i2c.o \
./Peripheral/inc/src/ch32v00X_iwdg.o \
./Peripheral/inc/src/ch32v00X_misc.o \
./Peripheral/inc/src/ch32v00X_opa.o \
./Peripheral/inc/src/ch32v00X_pwr.o \
./Peripheral/inc/src/ch32v00X_rcc.o \
./Peripheral/inc/src/ch32v00X_spi.o \
./Peripheral/inc/src/ch32v00X_tim.o \
./Peripheral/inc/src/ch32v00X_usart.o \
./Peripheral/inc/src/ch32v00X_wwdg.o 

DIR_OBJS += \
./Peripheral/inc/src/*.o \

DIR_DEPS += \
./Peripheral/inc/src/*.d \

DIR_EXPANDS += \
./Peripheral/inc/src/*.271r.expand \


# Each subdirectory must supply rules for building sources it contributes
Peripheral/inc/src/%.o: ../Peripheral/inc/src/%.c $(FLAGS_C_FILE)
	@	riscv32-wch-elf-gcc -march=rv32ec_zmmul_xw -mabi=ilp32e -msmall-data-limit=0 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -gdwarf-4 -I"d:/MounRiver/CH32M007E8R/Debug" -I"d:/MounRiver/CH32M007E8R/Core" -I"d:/MounRiver/CH32M007E8R/User" -I"d:/MounRiver/CH32M007E8R/Peripheral/inc" -I"d:/MounRiver/CH32M007E8R/Libs" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

