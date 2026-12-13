CC ?= cc
AR ?= ar
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Werror -Iinclude
BUILD := build
SRCS := src/mac/dci21_bitmap.c src/mac/urllc_scheduler.c src/phy/ofdm_puncture.c src/rrc/per_downlink_preemption.c
OBJS := $(patsubst src/%.c,$(BUILD)/%.o,$(SRCS))

.PHONY: all test clean
all: $(BUILD)/liblweb4g.a $(BUILD)/test_all_modules
$(BUILD)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@
$(BUILD)/liblweb4g.a: $(OBJS)
	$(AR) rcs $@ $(OBJS)
$(BUILD)/test_all_modules: tests/test_all_modules.c $(BUILD)/liblweb4g.a
	$(CC) $(CFLAGS) $< $(BUILD)/liblweb4g.a -o $@
test: all
	./$(BUILD)/test_all_modules
clean:
	rm -rf $(BUILD)
