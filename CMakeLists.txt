cmake_minimum_required(VERSION 3.20)

project(OpenGLLearningProject LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(PROJECT_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/LeOpObj_01")
set(THIRD_PARTY_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party")

add_library(glad STATIC
    "${THIRD_PARTY_DIR}/glad/src/glad.c"
)

target_include_directories(glad PUBLIC
    "${THIRD_PARTY_DIR}/glad/include"
)

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(ASSIMP_PLATFORM_DIR "x64")
    set(ASSIMP_DLL_NAME "Assimp64.dll")
else()
    set(ASSIMP_PLATFORM_DIR "Win32")
    set(ASSIMP_DLL_NAME "Assimp32.dll")
endif()

set(GLM_ROOT "$ENV{GLM_ROOT}" CACHE PATH "Path to a GLM checkout or installation")
if(NOT GLM_ROOT AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/includies/glm/glm/glm.hpp")
    set(GLM_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/includies/glm" CACHE PATH "Path to a GLM checkout or installation" FORCE)
endif()

find_path(GLM_INCLUDE_DIR
    NAMES glm/glm.hpp
    HINTS "${GLM_ROOT}"
)

if(NOT GLM_INCLUDE_DIR)
    message(FATAL_ERROR "GLM was not found. Set GLM_ROOT or GLM_INCLUDE_DIR before configuring.")
endif()

set(ASSIMP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/packages/Assimp.3.0.0/build/native" CACHE PATH "Path to the legacy Assimp native package")
set(ASSIMP_REDIST_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/packages/Assimp.redist.3.0.0/build/native" CACHE PATH "Path to the legacy Assimp redist package")

set(ASSIMP_INCLUDE_DIR "" CACHE PATH "Path to Assimp include directory")
set(ASSIMP_LIBRARY "" CACHE FILEPATH "Path to assimp.lib")

if(EXISTS "${ASSIMP_ROOT}/include/assimp/Importer.hpp")
    set(ASSIMP_INCLUDE_DIR "${ASSIMP_ROOT}/include" CACHE PATH "Path to Assimp include directory" FORCE)
endif()

if(EXISTS "${ASSIMP_ROOT}/lib/${ASSIMP_PLATFORM_DIR}/assimp.lib")
    set(ASSIMP_LIBRARY "${ASSIMP_ROOT}/lib/${ASSIMP_PLATFORM_DIR}/assimp.lib" CACHE FILEPATH "Path to assimp.lib" FORCE)
endif()

find_path(ASSIMP_INCLUDE_DIR
    NAMES assimp/Importer.hpp
    HINTS "${ASSIMP_ROOT}/include"
)

find_library(ASSIMP_LIBRARY
    NAMES assimp
    HINTS "${ASSIMP_ROOT}/lib/${ASSIMP_PLATFORM_DIR}" "${ASSIMP_ROOT}/lib"
)

if(NOT ASSIMP_INCLUDE_DIR OR NOT ASSIMP_LIBRARY)
    message(FATAL_ERROR "Assimp was not found. Set ASSIMP_ROOT, ASSIMP_INCLUDE_DIR, or ASSIMP_LIBRARY before configuring.")
endif()

add_library(assimp_legacy STATIC IMPORTED GLOBAL)
set_property(TARGET assimp_legacy PROPERTY IMPORTED_LOCATION "${ASSIMP_LIBRARY}")
set_property(TARGET assimp_legacy PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${ASSIMP_INCLUDE_DIR}")

set(GLFW_ROOT "$ENV{GLFW_ROOT}" CACHE PATH "Path to a GLFW installation containing include/ and lib/")
if(NOT GLFW_ROOT AND WIN32 AND EXISTS "C:/Users/EIKO/Desktop/Study/Development/Libraries")
    set(GLFW_ROOT "C:/Users/EIKO/Desktop/Study/Development/Libraries" CACHE PATH "Path to a GLFW installation containing include/ and lib/" FORCE)
endif()

find_path(GLFW_INCLUDE_DIR
    NAMES GLFW/glfw3.h
    HINTS "${GLFW_ROOT}/Include" "${GLFW_ROOT}/include"
)

find_library(GLFW_LIBRARY
    NAMES glfw3 glfw
    HINTS "${GLFW_ROOT}/Lib/GLFW" "${GLFW_ROOT}/lib" "${GLFW_ROOT}/lib-vc2022" "${GLFW_ROOT}/lib-vc2019"
)

if(NOT GLFW_INCLUDE_DIR OR NOT GLFW_LIBRARY)
    message(FATAL_ERROR "GLFW was not found. Set GLFW_ROOT, GLFW_INCLUDE_DIR, or GLFW_LIBRARY before configuring.")
endif()

add_library(glfw_legacy STATIC IMPORTED GLOBAL)
set_property(TARGET glfw_legacy PROPERTY IMPORTED_LOCATION "${GLFW_LIBRARY}")
set_property(TARGET glfw_legacy PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${GLFW_INCLUDE_DIR}")

set(APP_SOURCES
    "${PROJECT_SOURCE_DIR}/main.cpp"
    "${PROJECT_SOURCE_DIR}/Camera.cpp"
    "${PROJECT_SOURCE_DIR}/Mesh.cpp"
    "${PROJECT_SOURCE_DIR}/Model.cpp"
    "${PROJECT_SOURCE_DIR}/Shader.cpp"
    "${PROJECT_SOURCE_DIR}/stb_image.cpp"
    "${PROJECT_SOURCE_DIR}/Texture.cpp"
)

set(APP_HEADERS
    "${PROJECT_SOURCE_DIR}/Camera.h"
    "${PROJECT_SOURCE_DIR}/Mesh.h"
    "${PROJECT_SOURCE_DIR}/Model.h"
    "${PROJECT_SOURCE_DIR}/Shader.h"
    "${PROJECT_SOURCE_DIR}/stb_image.h"
    "${PROJECT_SOURCE_DIR}/Texture.h"
)

file(GLOB APP_SHADERS CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/Shader/*.shader")

add_executable(LeOpObj_01
    ${APP_SOURCES}
    ${APP_HEADERS}
    ${APP_SHADERS}
)

target_include_directories(LeOpObj_01 PRIVATE
    "${PROJECT_SOURCE_DIR}"
    "${GLM_INCLUDE_DIR}"
)

target_link_libraries(LeOpObj_01 PRIVATE
    glad
    glfw_legacy
    assimp_legacy
    opengl32
)

if(MSVC)
    target_compile_options(LeOpObj_01 PRIVATE /W3 /permissive-)
    set_property(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" PROPERTY VS_STARTUP_PROJECT LeOpObj_01)
    set_property(TARGET LeOpObj_01 PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
endif()

source_group(TREE "${PROJECT_SOURCE_DIR}" FILES ${APP_SOURCES} ${APP_HEADERS} ${APP_SHADERS})

add_custom_command(TARGET LeOpObj_01 POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_directory
            "${PROJECT_SOURCE_DIR}/Shader"
            "$<TARGET_FILE_DIR:LeOpObj_01>/Shader"
    COMMAND "${CMAKE_COMMAND}" -E copy_directory
            "${PROJECT_SOURCE_DIR}/res"
            "$<TARGET_FILE_DIR:LeOpObj_01>/res"
)

if(EXISTS "${ASSIMP_REDIST_ROOT}/bin/${ASSIMP_PLATFORM_DIR}/${ASSIMP_DLL_NAME}")
    add_custom_command(TARGET LeOpObj_01 POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "${ASSIMP_REDIST_ROOT}/bin/${ASSIMP_PLATFORM_DIR}/${ASSIMP_DLL_NAME}"
                "$<TARGET_FILE_DIR:LeOpObj_01>/${ASSIMP_DLL_NAME}"
    )
endif()
