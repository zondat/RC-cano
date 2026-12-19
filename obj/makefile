################################################################################
# MRS Version: 3.1.0
# Automatically-generated file. Do not edit!
################################################################################
-include ../makefile.init

RM := rm -rf
FLAGS_C :=  -march=rv32ec_zmmul_xw -mabi=ilp32e -msmall-data-limit=0 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -gdwarf-4 -I"d:/MounRiver/CH32M007E8R/Debug" -I"d:/MounRiver/CH32M007E8R/Core" -I"d:/MounRiver/CH32M007E8R/User" -I"d:/MounRiver/CH32M007E8R/Peripheral/inc" -I"d:/MounRiver/CH32M007E8R/Libs" -std=gnu99
FLAGS_C_FILE := .compile_c_flags

FLAGS_CPP :=  -march=rv32ec_zmmul_xw -mabi=ilp32e -msmall-data-limit=0 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -gdwarf-4 -I"d:/MounRiver/CH32M007E8R/Peripheral/inc" -I"d:/MounRiver/CH32M007E8R/Core" -I"d:/MounRiver/CH32M007E8R/User" -I"d:/MounRiver/CH32M007E8R/Libs" -I"d:/MounRiver/CH32M007E8R/Debug" -std=gnu++11 -fabi-version=0
FLAGS_CPP_FILE := .compile_cpp_flags

FLAGS_ASM :=  -march=rv32ec_zmmul_xw -mabi=ilp32e -msmall-data-limit=0 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -gdwarf-4 -x assembler-with-cpp -I"d:/MounRiver/CH32M007E8R/Startup" -I"d:/MounRiver/CH32M007E8R/Libs" -I"d:/MounRiver/CH32M007E8R/Peripheral/inc" -I"d:/MounRiver/CH32M007E8R/Core" -I"d:/MounRiver/CH32M007E8R/User"
FLAGS_ASM_FILE := .compile_asm_flags

FLAGS_LD:=  -march=rv32ec_zmmul_xw -mabi=ilp32e -msmall-data-limit=0 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -gdwarf-4 -T "d:\MounRiver\CH32M007E8R\Ld\Link.ld" -nostartfiles -Xlinker --gc-sections -Wl,-Map,"CH32M007E8R.map" --specs=nano.specs --specs=nosys.specs -lprintf
FLAGS_LD_FILE := .ld_flags

$(FLAGS_C_FILE): FORCE
	@echo '$(FLAGS_C)' | cmp -s - $@ || echo '$(FLAGS_C)' > $@
$(FLAGS_CPP_FILE): FORCE
	@echo '$(FLAGS_CPP)' | cmp -s - $@ || echo '$(FLAGS_CPP)' > $@
$(FLAGS_ASM_FILE): FORCE
	@echo '$(FLAGS_ASM)' | cmp -s - $@ || echo '$(FLAGS_ASM)' > $@
$(FLAGS_LD_FILE): FORCE
	@echo '$(FLAGS_LD)' | cmp -s - $@ || echo '$(FLAGS_LD)' > $@
.PHONY: FORCE
FORCE:

# All of the sources participating in the build are defined here
-include sources.mk
-include User/subdir.mk
-include Startup/subdir.mk
-include Peripheral/src/subdir.mk
-include Libs/RF24/subdir.mk
-include Libs/Motor/subdir.mk
-include Libs/LED/subdir.mk
-include Debug/subdir.mk
-include Core/subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(ASM_UPPER_DEPS)),)
-include $(ASM_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
ifneq ($(strip $(C_UPPER_DEPS)),)
-include $(C_UPPER_DEPS)
endif
ifneq ($(strip $(CC_DEPS)),)
-include $(CC_DEPS)
endif
ifneq ($(strip $(C++_DEPS)),)
-include $(C++_DEPS)
endif
ifneq ($(strip $(CXX_DEPS)),)
-include $(CXX_DEPS)
endif
ifneq ($(strip $(CPP_DEPS)),)
-include $(CPP_DEPS)
endif
endif

-include ../makefile.defs

SOURCES_LIST := .sources_list
$(SOURCES_LIST): FORCE
	@echo '$(C_SRCS) $(CPP_SRCS) $(S_UPPER_SRCS)' | tr ' ' '\n' | sort > $@.tmp
	@cmp -s $@.tmp $@ || mv $@.tmp $@
	@rm -f $@.tmp

LD_SCRIPTS := d:/MounRiver/CH32M007E8R/Ld/Link.ld

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH += \
CH32M007E8R.hex \

SECONDARY_LIST += \
CH32M007E8R.lst \

SECONDARY_SIZE += \
CH32M007E8R.siz \


# All Target
all: 
	$(MAKE) --no-print-directory main-build 

main-build: CH32M007E8R.elf secondary-outputs

# Tool invocations
CH32M007E8R.elf: $(OBJS) $(USER_OBJS_ESCAPE) $(SOURCES_LIST) $(FLAGS_LD_FILE) $(LD_SCRIPTS)
	@	riscv32-wch-elf-g++ -march=rv32ec_zmmul_xw -mabi=ilp32e -msmall-data-limit=0 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -gdwarf-4 -T "d:\MounRiver\CH32M007E8R\Ld\Link.ld" -nostartfiles -Xlinker --gc-sections -Wl,-Map,"CH32M007E8R.map" --specs=nano.specs --specs=nosys.specs -o "CH32M007E8R.elf" $(OBJS) $(LIBS) -lprintf
CH32M007E8R.hex: CH32M007E8R.elf
	@	riscv32-wch-elf-objcopy -O ihex "CH32M007E8R.elf" "CH32M007E8R.hex"
CH32M007E8R.lst: CH32M007E8R.elf
	@	riscv32-wch-elf-objdump --all-headers --demangle --disassemble -M xw "CH32M007E8R.elf" > "CH32M007E8R.lst"
CH32M007E8R.siz: CH32M007E8R.elf
	riscv32-wch-elf-size --format=berkeley "CH32M007E8R.elf"

# Other Targets
clean:
	-$(RM) $(DIR_OBJS) $(SECONDARY_FLASH)$(SECONDARY_LIST)$(SECONDARY_SIZE) CH32M007E8R.elf
	-$(RM) $(DIR_EXPANDS) $(CALLGRAPH_DOT)
	-$(RM) $(DIR_DEPS)
	-$(RM) $(FLAGS_C_FILE) $(FLAGS_CPP_FILE) $(FLAGS_ASM_FILE) $(FLAGS_LD_FILE) $(SOURCES_LIST)
secondary-outputs: $(SECONDARY_FLASH) $(SECONDARY_LIST) $(SECONDARY_SIZE)

.PHONY: all clean dependents

-include ../makefile.targets