CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror
CPPFLAGS ?= -Iinclude
BUILD ?= build
SOURCES := $(wildcard tests/*.cpp)
TESTS := $(patsubst tests/%.cpp,$(BUILD)/%,$(SOURCES))
HEADERS := $(wildcard include/dsa/*.hpp) tests/test_support.hpp
.PHONY: test sanitize demo
test: $(TESTS)
	@set -e; for bin in $(TESTS); do "$$bin"; done
$(BUILD)/%: tests/%.cpp $(HEADERS)
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@
sanitize:
	$(MAKE) BUILD=build/sanitize CXXFLAGS="-std=c++17 -O1 -g -Wall -Wextra -Wpedantic -Werror -fsanitize=address,undefined -fno-omit-frame-pointer -fno-pie -no-pie" test
demo: $(BUILD)/demo
	$(BUILD)/demo
$(BUILD)/demo: examples/demo.cpp $(HEADERS)
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@
