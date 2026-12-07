cmake_minimum_required(VERSION 4.3)
project(2DFM2nd_Turbo)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

# Fixed point library -- not used yet but there for later.
add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)
set(FPM_VERSION 1.1.0)
find_package(fpm ${FPM_VERSION} QUIET)
if(NOT fpm_FOUND)
    include(FetchContent)
    FetchContent_Declare(
            fpm
            DOWNLOAD_EXTRACT_TIMESTAMP OFF
            URL https://github.com/MikeLankamp/fpm/archive/refs/tags/v${FPM_VERSION}.tar.gz
    )
    FetchContent_GetProperties(fpm)
    if(NOT fpm_POPULATED)
        set(FETCHCONTENT_QUIET NO)
        FetchContent_MakeAvailable(fpm)
    endif()
endif()

add_executable(${PROJECT_NAME} src/main.cpp
        src/structures/updated/global/Types.hpp
        include/SDL_Types_Interface.hpp
        src/GameEngine.hpp
        include/protos.hpp
        src/structures/legacy/LegacyTypes.hpp
        src/loaders/FileLoader.hpp
        src/structures/updated/battle/BattleTypes.hpp
        src/loaders/AudioLoader.hpp
)

target_link_libraries(${PROJECT_NAME}  PRIVATE SDL3::SDL3 fpm)