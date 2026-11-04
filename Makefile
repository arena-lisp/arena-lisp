# Generate the compile_commands.json and compiler_flags.txt files for clangd by running `bear -- make`
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g -Isrc/include

lisp: src/main.cpp src/include/tokenizer.hpp
	$(CXX) $(CXXFLAGS) src/main.cpp -o arena-lisp

run: arena-lisp
	./arena-lisp

clean:
	rm -f arena-lisp

.PHONY: run clean
