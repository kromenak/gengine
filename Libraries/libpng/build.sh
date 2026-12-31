#!/bin/bash
# Builds libpng for use with G-Engine.

# Get platform.
UNAME="$(uname)"

# macOS
if [ ${UNAME} == "Darwin" ]; then
	# Remove files generated from previous builds.
	rm -rf build
	rm -rf out

	# Generate project to build.
	cmake -S . -B build \
	  -DCMAKE_BUILD_TYPE=Release \
	  -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64" \
	  -DCMAKE_OSX_DEPLOYMENT_TARGET=11.0 \
	  -DCMAKE_INSTALL_PREFIX=out \
	  -DPNG_ARM_NEON=off \
	  -DPNG_TESTS=off \
	  -DCMAKE_PREFIX_PATH="../zlib-1.4/out" \

	# Build it.
	cmake --build build --config Release

	# Put built files in out folder.
	cmake --install build

	# Update generated dylib to use @rpath.
	install_name_tool -id @rpath/libpng.dylib out/lib/libpng.dylib
fi