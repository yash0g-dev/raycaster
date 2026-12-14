CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -Iinclude -MMD -MP

SRCS     := $(wildcard src/*.cpp)
OBJS     := $(patsubst src/%.cpp,build/%.o,$(SRCS))
DEPS     := $(OBJS:.o=.d)
TARGET   := game

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $^ -o $@

build/%.o: src/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEPS)

clean:
	rm -rf build $(TARGET)

run: $(TARGET)
	./$(TARGET)
