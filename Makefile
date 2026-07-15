CXX      := g++
CXXFLAGS := -std=c++23 -O2 -Wall -Wextra -Wpedantic
LDFLAGS  := -lX11

TARGET := rand_viz

SRCS := \
    main.cpp \
    rng.cpp \
    algorithms/randomized.cpp \
    algorithms/treap.cpp \
    algorithms/skiplist.cpp \
    ds/bloomfilter.cpp \
    ds/count_min_sketch.cpp \
    ds/hyper_log_log.cpp \
    ds/minhash.cpp \
    ds/cuckoo_filter.cpp \
    ds/flajolet_martin.cpp \
    ds/count_sketch.cpp \
    ds/quotient_filter.cpp \
    demo/demos.cpp \
    gui/colors.cpp \
    gui/draw.cpp

OBJS := $(SRCS:.cpp=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET)
