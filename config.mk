CC := clang
LD := $(CC)
AR := llvm-ar

MODE ?= dev

CFLAGS := -pipe -Wall -Wextra -std=gnu17
LDFLAGS := -fuse-ld=lld
LDLIBS += -lm

SANITIZERS := -fsanitize=address,undefined,leak
RELEASE_FLAGS := -O3 -flto=thin
RELEASE_CFLAGS := $(RELEASE_FLAGS) -DNDEBUG -ffunction-sections -fdata-sections
RELEASE_LDFLAGS := $(RELEASE_FLAGS) -Wl,--as-needed -Wl,--gc-sections
NATIVE_FLAGS := -march=native -mtune=native

ifeq ($(MODE),dev)
  CFLAGS += -Og -g3
else ifeq ($(MODE),debug)
  CFLAGS += -O0 -g3 $(SANITIZERS) -fno-omit-frame-pointer
  LDFLAGS += $(SANITIZERS)
else ifeq ($(MODE),release)
  CFLAGS += $(RELEASE_CFLAGS)
  LDFLAGS += $(RELEASE_LDFLAGS)
else ifeq ($(MODE),native)
  CFLAGS += $(RELEASE_CFLAGS) $(NATIVE_FLAGS)
  LDFLAGS += $(RELEASE_LDFLAGS) $(NATIVE_FLAGS)
else
  $(error unknown mode '$(MODE)' (expected dev, debug, release or native))
endif
