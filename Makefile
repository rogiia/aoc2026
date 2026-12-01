CC ?= cc
MODE ?= release

CFLAGS ?= -std=c17 -Wall -Wextra -Wpedantic -Wshadow -g
LDFLAGS ?=
LDLIBS ?=

BUILD_DIR := build/$(MODE)
SRCS := $(wildcard src/day*.c)
BINS := $(patsubst src/%.c,$(BUILD_DIR)/%,$(SRCS))

ifeq ($(MODE),debug)
CFLAGS += -O0 -g3 -fsanitize=address,undefined
LDFLAGS += -fsanitize=address,undefined
else
CFLAGS += -O2
endif

.PHONY: all clean list

all: $(BINS)

$(BUILD_DIR)/%: src/%.c src/aoc.c src/aoc.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -Isrc -o $@ $< src/aoc.c $(LDFLAGS) $(LDLIBS)

$(BUILD_DIR):
	mkdir -p $@

list:
	@printf '%s\n' $(notdir $(BINS))

clean:
	rm -rf build
