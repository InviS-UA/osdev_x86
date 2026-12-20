ASMFLAGS += -f elf
LDFLAGS += -T linker.ld -nostdlib

all: $(BUILD_DIR)/mbr.bin

$(BUILD_DIR)/mbr.bin: $(BUILD_DIR)/mbr/mbr.o
	@mkdir -p $(@D)
	$(LD) $(LDFLAGS) -Wl,-Map=$(BUILD_DIR)/mbr.map -o $@ $<

$(BUILD_DIR)/mbr/mbr.o: mbr.asm
	@mkdir -p $(@D)
	$(ASM) $(ASMFLAGS) -o $@ $<

.PHONY: all