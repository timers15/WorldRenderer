.PHONY: all build edit clean test

# Default target
all: build

build:
	@mkdir -p build
	@cd build && cmake .. && make

test: build
	@build/WorldRenderer

edit:
	gvim src/*.cpp include/*.h

clean:
	rm -rf build
