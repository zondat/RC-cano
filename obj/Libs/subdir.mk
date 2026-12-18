################################################################################
# MRS Version: 3.1.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../Libs/led.cpp 

CPP_DEPS += \
./Libs/led.d 

OBJS += \
./Libs/led.o 

DIR_OBJS += \
./Libs/*.o \

DIR_DEPS += \
./Libs/*.d \

DIR_EXPANDS += \
./Libs/*.271r.expand \


# Each subdirectory must supply rules for building sources it contributes
Libs/%.o: ../Libs/%.cpp $(FLAGS_CPP_FILE)
	@	riscv32-wch-elf-g++ -march=rv32ec_zmmul_xw -mabi=ilp32e -msmall-data-limit=0 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -gdwarf-4 -I"d:/MounRiver/CH32M007E8R/Peripheral/inc" -I"d:/MounRiver/CH32M007E8R/Core" -I"d:/MounRiver/CH32M007E8R/User" -I"d:/MounRiver/CH32M007E8R/Libs" -I"d:/MounRiver/CH32M007E8R/Debug" -std=gnu++11 -fabi-version=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

