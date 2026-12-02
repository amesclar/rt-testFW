# Host builds and host tests for the logic the sketch carries.
#
# The modules under src/ include no Arduino header, so a workstation compiles
# and tests them with nothing but a C++ compiler: no board, no serial port. The
# sketch itself is built by arduino-cli, as the stack profile says.

CXX ?= g++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -Werror
COVERAGE_FLAGS := --coverage

CLANG_FORMAT ?= clang-format
ARDUINO_CLI ?= arduino-cli
# src/version.h is generated, so it is not a formatting input.
FORMAT_SOURCES := rt-testFW.ino \
                  $(filter-out src/version.h,$(wildcard src/*.cpp src/*.h tests/*.cpp tests/*.h))

SOURCES := $(wildcard src/*.cpp)
TEST_SOURCES := $(wildcard tests/*.cpp)

HOST_DIR := build/host
HOST_OBJECTS := $(patsubst src/%.cpp,$(HOST_DIR)/%.o,$(SOURCES))

TEST_DIR := build/test
TEST_OBJECTS := $(patsubst src/%.cpp,$(TEST_DIR)/src/%.o,$(SOURCES)) \
                $(patsubst tests/%.cpp,$(TEST_DIR)/tests/%.o,$(TEST_SOURCES))
TEST_BINARY := $(TEST_DIR)/run_tests

.PHONY: host test coverage format-check lint tree version version-check build clean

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

# Fails on any line .clang-format would change; CI runs the same command.
format-check:
	$(CLANG_FORMAT) --dry-run --Werror $(FORMAT_SOURCES)

# arduino-lint in specification mode, held to the rules .arduino-lint-waivers
# names, so a rule can only be waived by a line that says why.
lint:
	python3 scripts/arduino_lint.py

# Writes src/version.h from VERSION. The header is gitignored: CI and the bench
# both generate it rather than trusting a committed copy.
version:
	python3 scripts/version.py

# Fails when VERSION is not semver, when a src/version.h left in the tree
# disagrees with it, or when the generator stops being reproducible. CI runs
# this before it builds.
version-check:
	python3 scripts/version.py --verify

# The build gate: the header is generated from VERSION, then the sketch is
# compiled at the toolchain sketch.yaml pins.
build: version
	$(ARDUINO_CLI) compile --profile uno .

# Fails if a build artefact or a KiCad backup is tracked. .gitignore keeps them
# out of the tree; this catches the one that got past it.
tree:
	@if git ls-files | grep -nE '(^|/)build/|\.(hex|elf|map|bak)$$|-backups/'; then \
	  echo "tracked build or backup artefact: see .gitignore" >&2; exit 1; fi

clean:
	rm -rf build
