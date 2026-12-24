ASMFLAGS += -f elf
CFLAGS += -ffreestanding -nostdlib -mcmodel=small
LDFLAGS += -T linker.ld -nostdlib
LIBS += -lgcc

SRC_ASM=$(wildcard *.asm)
SRC_C=$(wildcard *.c)
OBJ_ASM=$(patsubst %.asm, $(BUILD_DIR)/loader/%.o, $(SRC_ASM))
OBJ_C=$(patsubst %.c, $(BUILD_DIR)/loader/%.o, $(SRC_C))

all: $(BUILD_DIR)/loader.bin

$(BUILD_DIR)/loader.bin: $(OBJ_ASM) $(OBJ_C)
	@mkdir -p $(@D)
	$(LD) $(LDFLAGS) -Wl,-Map=$(BUILD_DIR)/loader.map -o $@ $^ $(LIBS)

$(BUILD_DIR)/loader/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR)/loader/%.o: %.asm
	@mkdir -p $(@D)
	$(ASM) $(ASMFLAGS) -o $@ $<

.PHONY: all