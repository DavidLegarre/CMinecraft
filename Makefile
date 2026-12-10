MESON ?= meson
BUILD_DIR ?= build

.PHONY: all build run test clean

all: build

$(BUILD_DIR)/build.ninja:
	$(MESON) setup $(BUILD_DIR)

build: $(BUILD_DIR)/build.ninja
	$(MESON) compile -C $(BUILD_DIR) cmin

run: build
	$(BUILD_DIR)/cmin

test: $(BUILD_DIR)/build.ninja
	$(MESON) test -C $(BUILD_DIR) --print-errorlogs

clean:
	rm -rf $(BUILD_DIR)
