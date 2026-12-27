ROOT     := ../..
CXX      := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -g
INCLUDES := -I$(ROOT) -I$(ROOT)/pi_interface
LIBS := -lgpiodcxx -lgpiod
# wildcard - finds everything in this format
# basename - removes extension? so page.c -> page 
SRCS  := $(wildcard $(ROOT)/pi_interface/sensor/*.cpp)
HDRS  := $(wildcard $(ROOT)/pi_interface/sensor/*.h $(ROOT)/pi_interface/lib/*.h)
TESTS := $(basename $(wildcard test*.cpp))

.PHONY: $(TESTS) clean

$(TESTS): %: build/%
	./build/$@

build/%: %.cpp $(SRCS) $(HDRS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(INCLUDES) $< $(SRCS) $(LIBS) -o $@

clean:
	rm -rf build