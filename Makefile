CC ?= gcc
CFLAGS ?= -Wall -Wextra -std=c11 -g
ASAN_FLAGS ?= -fsanitize=address -fno-omit-frame-pointer
PTHREAD_FLAGS ?= -pthread
BUILD_DIR := build

MEMORY_TARGETS := $(BUILD_DIR)/leak_example $(BUILD_DIR)/fixed_memory
THREAD_TARGETS := $(BUILD_DIR)/race_condition $(BUILD_DIR)/mutex_fixed
SECURITY_TARGETS := $(BUILD_DIR)/test_application
ASAN_TARGETS := $(BUILD_DIR)/leak_example_asan $(BUILD_DIR)/fixed_memory_asan

.PHONY: all memory threads security asan clean run-leak run-fixed run-race run-mutex run-security

all: memory threads security

memory: $(MEMORY_TARGETS)

threads: $(THREAD_TARGETS)

security: $(SECURITY_TARGETS)

asan: $(ASAN_TARGETS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/leak_example: memory/leak_example.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD_DIR)/fixed_memory: memory/fixed_memory.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD_DIR)/race_condition: threads/race_condition.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(PTHREAD_FLAGS) $< -o $@

$(BUILD_DIR)/mutex_fixed: threads/mutex_fixed.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(PTHREAD_FLAGS) $< -o $@

$(BUILD_DIR)/test_application: security/test_application.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD_DIR)/leak_example_asan: memory/leak_example.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(ASAN_FLAGS) $< -o $@

$(BUILD_DIR)/fixed_memory_asan: memory/fixed_memory.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(ASAN_FLAGS) $< -o $@

run-leak: $(BUILD_DIR)/leak_example
	./$(BUILD_DIR)/leak_example

run-fixed: $(BUILD_DIR)/fixed_memory
	./$(BUILD_DIR)/fixed_memory

run-race: $(BUILD_DIR)/race_condition
	./$(BUILD_DIR)/race_condition

run-mutex: $(BUILD_DIR)/mutex_fixed
	./$(BUILD_DIR)/mutex_fixed

run-security: $(BUILD_DIR)/test_application
	./$(BUILD_DIR)/test_application

clean:
	rm -rf $(BUILD_DIR)
