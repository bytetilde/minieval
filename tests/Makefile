TARGET ?= minievaltest
ROOT := ..
INC_DIR := $(ROOT)/include
BASE_OBJ_DIR ?= build
BASE_BIN_DIR ?= bin

include $(ROOT)/config.mk

OBJ_DIR := $(BASE_OBJ_DIR)/$(MODE)
BIN_DIR := $(BASE_BIN_DIR)/$(MODE)
CPPFLAGS := -I$(INC_DIR) -I.

BUILD_FILES := $(MAKEFILE_LIST)
LIB := $(ROOT)/bin/$(MODE)/libminieval.a
SOURCES := runner.c $(sort $(shell find cases -type f -name '*.c'))
SOURCE_DIRS := $(shell find cases -type d)
OBJECTS := $(patsubst %.c,$(OBJ_DIR)/%.o,$(SOURCES))
DEPS := $(OBJECTS:.o=.d)
EXEC := $(BIN_DIR)/$(TARGET)
FILTER ?=

all: $(EXEC)
	$(EXEC) $(FILTER)

$(LIB): FORCE
	$(MAKE) -C $(ROOT) lib-static MODE=$(MODE) TARGET=minieval

$(EXEC): $(OBJECTS) $(LIB) $(SOURCE_DIRS) $(BUILD_FILES) | $(BIN_DIR)
	$(LD) $(LDFLAGS) $(OBJECTS) $(LIB) $(LDLIBS) -o $@

$(OBJ_DIR)/%.o: %.c $(BUILD_FILES)
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(BIN_DIR):
	@mkdir -p $@

clean:
	$(RM) -r -- "$(BASE_OBJ_DIR)" "$(BASE_BIN_DIR)"

FORCE:

-include $(DEPS)

.DELETE_ON_ERROR:
.PHONY: all clean FORCE
