# singularity

singularity is a lightweight low-level C++ application development framework.  

## Building

Install `vcpkg, cmake, C++20 compiler`.  
Run `cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"`,  
for engine development add `-DCMAKE_EXPORT_COMPILE_COMMANDS=ON`.  
Run `cmake --build build`

## Demo

There's a demo built with the engine, it's executable is placed in `build/demo` directory.

## License

No license at all! Do whatever you want!