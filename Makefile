# Host builds of the logic the sketch carries.
#
# The modules under src/ include no Arduino header, so a workstation compiles
# them with nothing but a C++ compiler: no board, no serial port. The sketch
# itself is built by arduino-cli, as the stack profile says.

CXX ?= g++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -Werror

SOURCES := $(wildcard src/*.cpp)
BUILD_DIR := build/host
OBJECTS := $(patsubst src/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))

.PHONY: host clean

# Compiles every extracted module on the host, warnings as errors.
host: $(OBJECTS)

$(BUILD_DIR)/%.o: src/%.cpp
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -Isrc -c $< -o $@

clean:
	rm -rf build
