TARGET ?= minieval
SRC_DIR := src
INC_DIR := include
BASE_OBJ_DIR ?= build
BASE_BIN_DIR ?= bin

include config.mk

OBJ_DIR := $(BASE_OBJ_DIR)/$(MODE)
BIN_DIR := $(BASE_BIN_DIR)/$(MODE)
CPPFLAGS := -I$(INC_DIR)

BUILD_FILES := $(MAKEFILE_LIST)
ifneq ($(wildcard $(SRC_DIR)/.),)
  SOURCES := $(sort $(shell find $(SRC_DIR) -name '*.c' -type f))
  SOURCE_DIRS := $(shell find $(SRC_DIR) -type d)
endif

LIB_SOURCES := $(filter-out $(SRC_DIR)/cli/%,$(SOURCES))
LIB_SOURCE_DIRS := $(filter-out $(SRC_DIR)/cli $(SRC_DIR)/cli/%,$(SOURCE_DIRS))
OBJECTS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/exec/%.o,$(SOURCES))
LIB_OBJECTS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/lib/%.o,$(LIB_SOURCES))
DEPS := $(OBJECTS:.o=.d) $(LIB_OBJECTS:.o=.d)
EXEC := $(BIN_DIR)/$(TARGET)
STATIC_LIB := $(BIN_DIR)/lib$(TARGET).a
SHARED_LIB := $(BIN_DIR)/lib$(TARGET).so

ifeq ($(SOURCES),)
all:
	$(error no c sources in $(SRC_DIR))
else
all: $(EXEC)

$(EXEC): $(OBJECTS) $(SOURCE_DIRS) $(BUILD_FILES) | $(BIN_DIR)
	$(LD) $(LDFLAGS) $(OBJECTS) $(LDLIBS) -o $@
endif

lib: lib-static lib-shared

ifeq ($(LIB_SOURCES),)
lib-static lib-shared:
	$(error no library c sources in $(SRC_DIR))
else
lib-static: $(STATIC_LIB)
lib-shared: $(SHARED_LIB)

$(STATIC_LIB): $(LIB_OBJECTS) $(LIB_SOURCE_DIRS) $(BUILD_FILES) | $(BIN_DIR)
	$(RM) $@
	$(AR) rcs $@ $(LIB_OBJECTS)

$(SHARED_LIB): $(LIB_OBJECTS) $(LIB_SOURCE_DIRS) $(BUILD_FILES) | $(BIN_DIR)
	$(LD) $(LDFLAGS) -shared $(LIB_OBJECTS) $(LDLIBS) -o $@
endif

$(OBJ_DIR)/exec/%.o: $(SRC_DIR)/%.c $(BUILD_FILES)
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(OBJ_DIR)/lib/%.o: $(SRC_DIR)/%.c $(BUILD_FILES)
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -fPIC -MMD -MP -c $< -o $@

$(BIN_DIR):
	@mkdir -p $@

test:
	$(MAKE) -C tests MODE=$(MODE)

clean:
	$(RM) -r -- "$(BASE_OBJ_DIR)" "$(BASE_BIN_DIR)"
	$(MAKE) -C tests clean

-include $(DEPS)

.DELETE_ON_ERROR:
.PHONY: all lib lib-static lib-shared test clean
