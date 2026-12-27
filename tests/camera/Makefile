ROOT     := ../..
CXX		 := g++
# pthread just tells ur program that it's multithreaded
CXXFLAGS := -std=c++20 -Wall -Wextra -g -pthread
# subst -I -isystem (notice the space) literally means subsitute all -I into wtv
# the shell pkg-config part just means find all the flags needed from the config manager 
# to make it possible to run opencv stuff 
INCLUDES := -I$(ROOT) -I$(ROOT)/pi_interface $(subst -I,-isystem ,$(shell pkg-config --cflags opencv4))

LIBS     := $(shell pkg-config --libs opencv4)
SRCS     := $(wildcard $(ROOT)/pi_interface/status/*.cpp $(ROOT)/pi_interface/camera/*.cpp)
HDRS  := $(wildcard $(ROOT)/pi_interface/status/*.h $(ROOT)/pi_interface/lib/*.h $(ROOT)/pi_interface/camera/*.h)
TESTS := $(basename $(wildcard test*.cpp))

.PHONY: $(TESTS) clean

$(TESTS): %: build/%
	./build/$@

build/%: %.cpp $(SRCS) $(HDRS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(INCLUDES) $< $(SRCS) $(LIBS) -o $@

clean:
	rm -rf build