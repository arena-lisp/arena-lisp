CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g -Isrc/include
SRCS     := $(wildcard src/*.cpp)

arena-lisp: $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $@
