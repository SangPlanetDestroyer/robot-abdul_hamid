CC      ?= gcc
CFLAGS  ?= -std=c99 -Wall -Wextra -Werror -O2 -Isrc
LDLIBS  = -lm
BUILD   = build

.PHONY: all test sim clean

all: $(BUILD)/test_pid

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/test_pid: test/test_pid.c src/pid.c src/pid.h | $(BUILD)
	$(CC) $(CFLAGS) test/test_pid.c src/pid.c -o $@ $(LDLIBS)

test: $(BUILD)/test_pid
	./$(BUILD)/test_pid

clean:
	rm -rf $(BUILD)
