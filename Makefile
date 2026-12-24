.DEFAULT_GOAL := all

CXX ?= c++
CXXFLAGS ?= -Wall -Wextra -pedantic
ROOT_DIR := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
OUTPUT := $(ROOT_DIR)/ota

MODULE_DIRS := $(notdir $(patsubst %/,%,$(dir $(wildcard $(ROOT_DIR)/[0-9][0-9]_*/CMakeLists.txt))))
NUMBERS := $(foreach module,$(MODULE_DIRS),$(firstword $(subst _, ,$(module))))
RUN_TARGETS := $(addsuffix -run,$(NUMBERS))
BUILD_TARGETS := $(addsuffix -build,$(NUMBERS))

# Every module writes the same executable, so builds must run sequentially.
.NOTPARALLEL:
.PHONY: all clean help $(RUN_TARGETS) $(BUILD_TARGETS)

all: $(BUILD_TARGETS)

# Always rebuild: ota may currently contain a different module.
$(BUILD_TARGETS): %-build:
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -I"$(ROOT_DIR)/$(filter $*_%, $(MODULE_DIRS))/include" $(wildcard $(ROOT_DIR)/$(filter $*_%, $(MODULE_DIRS))/src/*.cpp) $(LDFLAGS) $(LDLIBS) -o "$(OUTPUT)"

$(RUN_TARGETS): %-run: %-build
	"$(OUTPUT)"

clean:
	$(RM) "$(OUTPUT)"

help:
	@echo "make           : build all modules sequentially; keep only ota (module 23)"
	@echo "make 01-run    : build module 01 as ota and run it (01 through 23)"
	@echo "make 01-build  : build module 01 as ota (01 through 23)"
	@echo "make clean     : remove ota"
