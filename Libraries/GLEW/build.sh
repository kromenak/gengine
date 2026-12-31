#!/bin/bash
# Builds GLEW for use with G-Engine.

UNAME="$(uname)"

if [ ${UNAME} == "Darwin" ]; then
	# Remove files generated from previous builds.
	rm -rf build_macos
	rm -rf out

	# Make CMake build directory.
	mkdir build_macos && cd build_macos

	# Build with CMake.
	cmake ../build/cmake \
	  -DCMAKE_BUILD_TYPE=Release \
	  -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64" \
	  -DCMAKE_OSX_DEPLOYMENT_TARGET=11.0 \
	  -DCMAKE_INSTALL_PREFIX=../out \
	  -DBUILD_UTILS=OFF
	cmake --build . --config Release

	# Put built files in out folder.
	cmake --install .

	install_name_tool -id @rpath/libGLEW.dylib ../out/lib/libGLEW.dylib
fi