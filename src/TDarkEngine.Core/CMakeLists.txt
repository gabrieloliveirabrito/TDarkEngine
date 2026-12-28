cmake_minimum_required(VERSION 3.15)
project(TDarkEngine.Core VERSION 1.0.0 LANGUAGES CXX)

# Configurar C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Diretórios do projeto
set(PROJECT_DIR ${CMAKE_CURRENT_SOURCE_DIR})
set(INCLUDE_DIR ${PROJECT_DIR}/include)
set(SRC_DIR ${PROJECT_DIR}/src)
set(EX_DIR ${PROJECT_DIR}/examples)
set(BUILD_DIR ${EX_DIR}/release)

# Buscar Vulkan SDK
set(VULKAN_LIB_DIR /usr/lib)
set(VULKAN_INCLUDE_DIR /usr/include)
find_package(Vulkan REQUIRED)
find_package(SDL2 REQUIRED)
find_package(OpenGL REQUIRED)

# Listas automáticas
file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS
    "${INCLUDE_DIR}/**/*.h"
)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${SRC_DIR}/**/*.cpp"
)

# Include directories
include_directories(${INCLUDE_DIR})
include_directories(${SDL2_INCLUDE_DIRS})

# Saída dos binários
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${BUILD_DIR})
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${BUILD_DIR}/lib)

# Criar biblioteca
add_library(TDarkEngine.Core STATIC ${SOURCES} ${HEADERS})

target_link_libraries(TDarkEngine.Core PUBLIC
    Vulkan::Vulkan
    ${SDL2_LIBRARIES}
    OpenGL::GL
)

if(WIN32)
    target_link_libraries(TDarkEngine.Core PUBLIC d3d11 dxgi d3dcompiler)
endif()

# Compilação PInvoke
target_compile_definitions(TDarkEngine.Core PRIVATE
    _USE_MATH_DEFINES
)

# Criar exemplo
add_executable(TDarkEngine.Core.Example ${EX_DIR}/main.cpp)
target_link_libraries(TDarkEngine.Core.Example PRIVATE TDarkEngine.Core)

# Regras para teste
add_executable(TDarkEngine.Core.Test ${EX_DIR}/main.cpp)
target_link_libraries(TDarkEngine.Core.Test PRIVATE TDarkEngine.Core)
