include config.mk

all: image

image: $(BUILD_DIR)/image.img

$(BUILD_DIR)/image.img: mbr loader
	@python3 scripts/image.py $@

mbr:
	@$(MAKE) -C mbr/

loader:
	@$(MAKE) -C loader/

run: $(BUILD_DIR)/image.img
	@qemu-system-i386 -hda $<

clean:
	@rm -rf $(BUILD_DIR)/*

.PHONY: all image mbr loader run clean