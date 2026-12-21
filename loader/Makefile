ASMFLAGS += -f elf
LDFLAGS += -T linker.ld -nostdlib

all: $(BUILD_DIR)/loader.bin

$(BUILD_DIR)/loader.bin: $(BUILD_DIR)/loader/loader.o
	@mkdir -p $(@D)
	$(LD) $(LDFLAGS) -Wl,-Map=$(BUILD_DIR)/loader.map -o $@ $<

$(BUILD_DIR)/loader/loader.o: loader.asm
	@mkdir -p $(@D)
	$(ASM) $(ASMFLAGS) -o $@ $<

.PHONY: all