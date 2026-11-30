# singularity

singularity is a lightweight low-level game engine, written in C++.  
It's architecture is inspired by Unity but is more flexible than Unity's.

## Features

Multiple renderers:
- OpenGL(not implemented and not planned yet)
- Vulkan(WIP)
- Possibly Direct3D(why would I spend time implementing it if Vulkan is enough? However, feel free to create PR with your renderer implementation, but be aware that I won't maintain it)

Flexible and easy to use architecture:
- Each object has unique(in it's scene) id instead of name.
- Object stores only components: classes that implement `Component` abstract class.
- Component has no neccessary fields and only 8 callbacks:
  - On start(when scene starts/object is spawned on scene)
  - On destroy(when object or scene is destroyed)
  - On pre-update
  - On update
  - On post-update
  - On pre-render
  - On render
  - On post-render
- For communication between objects and engine systems Java-like event bus is used.
- Renderer provides low-level rendering calls

## Building

Install `vcpkg, cmake, C++20 compiler`.  
Run `cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"`, for engine development add `-DCMAKE_EXPORT_COMPILE_COMMANDS=ON`.  
Run `cmake --build build`

## Demo

There's a demo built with the engine, it's executable is placed in `build/demo` directory.

## License

No license at all! Do whatever you want!