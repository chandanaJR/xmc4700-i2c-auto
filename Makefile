CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

MCU     = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
CFLAGS  = $(MCU) -DXMC4700_F144x2048 -Iinc -O0 -g3 -Wall -ffunction-sections -fdata-sections
ASFLAGS = $(MCU) -x assembler-with-cpp
LDFLAGS = $(MCU) -Tlinker_script.ld -Wl,--gc-sections -nostartfiles --specs=nosys.specs

C_SRCS    = $(wildcard src/*.c)
S_SRCS    = $(wildcard src/*.S)
TEST_SRCS = $(wildcard tests/main_*.c)

COMMON_OBJS = $(patsubst src/%.c,build/common/%.o,$(C_SRCS)) $(patsubst src/%.S,build/common/%.o,$(S_SRCS))
ELFS        = $(patsubst tests/main_%.c,build/%.elf,$(TEST_SRCS))

all: $(ELFS)

build/common/%.o: src/%.c
	@if not exist build\common mkdir build\common
	$(CC) $(CFLAGS) -c $< -o $@

build/common/%.o: src/%.S
	@if not exist build\common mkdir build\common
	$(CC) $(ASFLAGS) -c $< -o $@

build/test_%.o: tests/main_%.c
	@if not exist build mkdir build
	$(CC) $(CFLAGS) -c $< -o $@

build/%.elf: build/test_%.o $(COMMON_OBJS)
	$(CC) $< $(COMMON_OBJS) $(LDFLAGS) -Wl,-Map=build/$*.map -o $@
	$(SIZE) $@

clean:
	@if exist build rmdir /s /q build
