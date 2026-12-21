CC      ?= gcc
CFLAGS  ?= -std=c99 -Wall -Wextra -Werror -O2 -Isrc
LDLIBS  = -lm
BUILD   = build

.PHONY: all test sim clean

all: $(BUILD)/test_pid $(BUILD)/sim_motor

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/test_pid: test/test_pid.c src/pid.c src/pid.h | $(BUILD)
	$(CC) $(CFLAGS) test/test_pid.c src/pid.c -o $@ $(LDLIBS)

$(BUILD)/sim_motor: src/sim_motor.c src/pid.c src/pid.h src/config.h | $(BUILD)
	$(CC) $(CFLAGS) src/sim_motor.c src/pid.c -o $@ $(LDLIBS)

sim: $(BUILD)/sim_motor
	./$(BUILD)/sim_motor > $(BUILD)/sim.csv
	@echo "Hasil simulasi: $(BUILD)/sim.csv"

test: $(BUILD)/test_pid
	./$(BUILD)/test_pid

clean:
	rm -rf $(BUILD)
