# Runs on the Pi (from the Mac: scripts/pi.sh build)
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -MMD -MP

SRCS := $(wildcard src/*.cpp)
OBJS := $(SRCS:src/%.cpp=build/%.o)

pimon: $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

build/%.o: src/%.cpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build:
	mkdir -p $@

clean:
	rm -rf build pimon

# Rebuild a file when a header it includes changes (written by -MMD)
-include $(OBJS:.o=.d)

.PHONY: clean
