ROOT     := ../..
# project folder
CXX      := g++
# the compiler
CXXFLAGS := -std=c++20 -Wall -Wextra -g
# flags
INCLUDES := -I$(ROOT) -I$(ROOT)/pi_interface
# what to include 
# := sets a variable. $(NAME) uses it -> similar to Linux shell

# wildcard - finds everything in this format
# basename - removes extension? so page.c -> page 
SRCS  := $(wildcard $(ROOT)/pi_interface/status/*.cpp)
HDRS  := $(wildcard $(ROOT)/pi_interface/status/*.h $(ROOT)/pi_interface/lib/*.h)
TESTS := $(basename $(wildcard test*.cpp))

.PHONY: $(TESTS) clean

# this basicallty creates a list of "functions" that you can call
# by doing make test0 and shi -> so kinda like a compressed form 
$(TESTS): %: build/%
	./build/$@
# think of % as the loop element -> so test0 from TESTS
# $@ is the first thing to the left of the colon (once expanded) ->
# so like test0 for example in the above case
# $< is the first thing to the right of the colon -> so like test0.cpp
# in the example below
# these are what the make depends on so that it knows whether or not to rerun
build/%: %.cpp $(SRCS) $(HDRS)
	mkdir -p build 
	$(CXX) $(CXXFLAGS) $(INCLUDES) $< $(SRCS) -o $@

clean:
	rm -rf build