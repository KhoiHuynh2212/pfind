CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -g -O0
LDFLAGS  ?= -pthread

TARGET := pfind
SRCS   := $(wildcard *.cpp)
OBJS   := $(SRCS:.cpp=.o)
DEPS   := $(OBJS:.o=.d)

.PHONY: all release tsan clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

# Optimized build for benchmarks (use the same one for every mode)
release: clean
	$(MAKE) CXXFLAGS="-std=c++17 -Wall -Wextra -O2 -DNDEBUG"

# ThreadSanitizer build (Lab 3)
tsan: clean
	$(MAKE) CXXFLAGS="-std=c++17 -Wall -Wextra -g -O1 -fsanitize=thread" \
	        LDFLAGS="-pthread -fsanitize=thread"

clean:
	rm -f $(TARGET) $(OBJS) $(DEPS)

-include $(DEPS)