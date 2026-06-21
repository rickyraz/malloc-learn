CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -O0 -g

SRC_DIR := src
BUILD_DIR := build

INTRO_SOURCES := $(shell find $(SRC_DIR)/intro -name '*.c' 2>/dev/null | sort)
INTRO_PROGRAMS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%,$(INTRO_SOURCES))
PROGRAMS := $(INTRO_PROGRAMS)

.PHONY: all clean list run-01 run-02 run-03 run-04 run-04b run-05

all: $(PROGRAMS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%: $(SRC_DIR)/%.c | $(BUILD_DIR)
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< -o $@

list:
	@echo "Program yang tersedia:"
	@for program in $(PROGRAMS); do echo "  $$program"; done
	@echo
	@echo "Jalankan dengan:"
	@echo "  make run-01"
	@echo "  make run-02"
	@echo "  make run-03"
	@echo "  make run-04"
	@echo "  make run-04b"
	@echo "  make run-05"

run-01: $(BUILD_DIR)/intro/01_dasar/01_dasar
	./$(BUILD_DIR)/intro/01_dasar/01_dasar

run-02: $(BUILD_DIR)/intro/02_alignment/02_alignment
	./$(BUILD_DIR)/intro/02_alignment/02_alignment

run-03: $(BUILD_DIR)/intro/03_fragmentasi/03_fragmentasi
	./$(BUILD_DIR)/intro/03_fragmentasi/03_fragmentasi

run-04: $(BUILD_DIR)/intro/04_prev_size_consolidation/04_prev_size_consolidation
	./$(BUILD_DIR)/intro/04_prev_size_consolidation/04_prev_size_consolidation

run-04b: $(BUILD_DIR)/intro/04b_tcache_vs_topchunk/04b_tcache_vs_topchunk
	./$(BUILD_DIR)/intro/04b_tcache_vs_topchunk/04b_tcache_vs_topchunk

run-05: $(BUILD_DIR)/intro/05_mallinfo_realloc/05_mallinfo_realloc
	./$(BUILD_DIR)/intro/05_mallinfo_realloc/05_mallinfo_realloc

clean:
	rm -rf $(BUILD_DIR)
