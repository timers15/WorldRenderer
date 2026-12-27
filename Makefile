.PHONY: all build edit clean test headers

# Default target
all: build

headers: #tiny_gltf


tiny_gltf:
	@mkdir -p include
	curl -L -o include/tiny_gltf.h https://raw.githubusercontent.com/syoyo/tinygltf/v2.9.7/tiny_gltf.h
	curl -L -o include/json.hpp https://raw.githubusercontent.com/nlohmann/json/develop/single_include/nlohmann/json.hpp
	curl -L -o include/stb_image.h https://raw.githubusercontent.com/nothings/stb/master/stb_image.h
	curl -L -o include/stb_image_write.h https://raw.githubusercontent.com/nothings/stb/master/stb_image_write.h

build: headers
	@mkdir -p build
	@cd build && cmake .. && make

test: build
	@build/WorldRenderer

edit:
	gvim Makefile CMakeLists.txt src/*.cpp include/*.h

clean:
	rm -rf build
