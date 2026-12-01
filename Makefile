# Host builds and host tests for the logic the sketch carries.
#
# The modules under src/ include no Arduino header, so a workstation compiles
# and tests them with nothing but a C++ compiler: no board, no serial port. The
# sketch itself is built by arduino-cli, as the stack profile says.

CXX ?= g++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -Werror
COVERAGE_FLAGS := --coverage

SOURCES := $(wildcard src/*.cpp)
TEST_SOURCES := $(wildcard tests/*.cpp)

HOST_DIR := build/host
HOST_OBJECTS := $(patsubst src/%.cpp,$(HOST_DIR)/%.o,$(SOURCES))

TEST_DIR := build/test
TEST_OBJECTS := $(patsubst src/%.cpp,$(TEST_DIR)/src/%.o,$(SOURCES)) \
                $(patsubst tests/%.cpp,$(TEST_DIR)/tests/%.o,$(TEST_SOURCES))
TEST_BINARY := $(TEST_DIR)/run_tests

.PHONY: host test coverage clean

# Compiles every extracted module on the host, warnings as errors.
host: $(HOST_OBJECTS)

$(HOST_DIR)/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -Isrc -c $< -o $@

# Builds and runs the host tests, instrumented for gcov.
test: $(TEST_BINARY)
	$(TEST_BINARY)

$(TEST_DIR)/src/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) -Isrc -c $< -o $@

$(TEST_DIR)/tests/%.o: tests/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) -Isrc -Itests -c $< -o $@

$(TEST_BINARY): $(TEST_OBJECTS)
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) $^ -o $@

# Runs the tests, then fails below the backend_coverage floor in rules.json.
coverage:
	@rm -f $(TEST_OBJECTS:.o=.gcda)
	@$(MAKE) --no-print-directory test
	python3 scripts/coverage.py $(TEST_DIR)

clean:
	rm -rf build
