ROOT     := ../..
CXX		 := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -g -pthread
PKGS	 := opencv4 alsa
INCLUDES := -I$(ROOT) -I$(ROOT)/pi_interface $(subst -I,-isystem ,$(shell pkg-config --cflags $(PKGS)))

LIBS     := $(shell pkg-config --libs $(PKGS)) -lgpiodcxx -lgpiod
SRCS     := $(wildcard $(ROOT)/pi_interface/*/*.cpp)
HDRS  := $(wildcard $(ROOT)/pi_interface/*/*.h)
TESTS := $(basename $(wildcard test*.cpp))

.PHONY: $(TESTS) clean

$(TESTS): %: build/%
	./build/$@

build/%: %.cpp $(SRCS) $(HDRS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(INCLUDES) $< $(SRCS) $(LIBS) -o $@

clean:
	rm -rf build