ROOT     := ../..
CXX		 := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -g
INCLUDES := -I$(ROOT) -I$(ROOT)/pi_interface $(subst -I,-isystem ,$(shell pkg-config --cflags alsa))

LIBS     := $(shell pkg-config --libs alsa)
SRCS     := $(wildcard $(ROOT)/pi_interface/audio/*.cpp $(ROOT)/pi_interface/network/*.cpp)
HDRS  := $(wildcard $(ROOT)/pi_interface/lib/*.h $(ROOT)/pi_interface/audio/*.h $(ROOT)/pi_interface/network/*.h)
TESTS := $(basename $(wildcard test*.cpp))

.PHONY: $(TESTS) clean

$(TESTS): %: build/%
	./build/$@

build/%: %.cpp $(SRCS) $(HDRS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(INCLUDES) $< $(SRCS) $(LIBS) -o $@

clean:
	rm -rf build