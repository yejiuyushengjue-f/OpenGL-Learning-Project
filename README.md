# OpenGL Learning Project

This project can now be configured with CMake while keeping the original Visual Studio project files.

## Build

```powershell
cmake --preset vs2019-x64
cmake --build build\vs2019-x64 --config Debug
```

The build copies `Shader/`, `res/`, and the legacy Assimp runtime DLL next to the executable.

## Dependencies

- GLAD is vendored in `third_party/glad`.
- GLFW is discovered from `GLFW_ROOT`, `GLFW_INCLUDE_DIR`, or `GLFW_LIBRARY`. On the original Windows workstation, CMake falls back to `C:/Users/EIKO/Desktop/Study/Development/Libraries`.
- GLM is discovered from `GLM_ROOT` or `GLM_INCLUDE_DIR`. The existing local `includies/glm` directory is used automatically when present.
- Assimp is discovered from `ASSIMP_ROOT`, `ASSIMP_INCLUDE_DIR`, or `ASSIMP_LIBRARY`. The existing NuGet-style `packages/Assimp.3.0.0` layout is used automatically when present.
