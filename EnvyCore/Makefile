# yes, i vibecoded this
# TODO: add cmake build script so microsofters can compile this too

NAME             := envycore
VERSION          := 0.2.0
DEV_STAGE				 := alpha

CXX              := c++
CC               := cc

CFLAGS           := -Wno-discarded-qualifiers -Wall -Wextra -Wpedantic -O0 -ggdb -I./Include -I. -I./Source

PYTHON_ALIAS		 := python

OUTPUT_FILE_NAME := $(NAME).a

BUILD_DIR        := ../build-$(NAME)
SRC_DIR          := ./Source

rwildcard=$(foreach d,$(wildcard $(1:=/*)),$(call rwildcard,$d,$2) $(filter $(subst *,%,$2),$d))

SOURCES          := $(call rwildcard,$(SRC_DIR),*.c)
OBJECTS          := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SOURCES))
HEADERS          := $(call rwildcard,./Include,*.h)

.PHONY: all clean

all: $(BUILD_DIR)/lib/$(OUTPUT_FILE_NAME)

$(BUILD_DIR)/lib/$(OUTPUT_FILE_NAME): $(OBJECTS)
	@mkdir -p $(BUILD_DIR)/lib
	@mkdir -p $(BUILD_DIR)/include
	ar rcs $@ $^
	@if [ -d "./Include" ]; then cp -R ./Include/. $(BUILD_DIR)/include/ 2>/dev/null || true; fi
	@echo "forming definitions from ./Envy.h"
	$(PYTHON_ALIAS) ./version_definitions_prepwork.py "$(VERSION)" "$(DEV_STAGE)" "$(CC)" "$(shell $(CC) -dumpversion)" "$(BUILD_DIR)/include/Envy.h"

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) -c -o $@ $< $(CFLAGS)

clean:
	@echo "backups of old builds kept at /tmp"
	@cp -r $(BUILD_DIR)* /tmp 2>/dev/null || true
	rm -rf $(BUILD_DIR)*
