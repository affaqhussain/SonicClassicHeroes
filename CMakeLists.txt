cmake_minimum_required(VERSION 3.16)
project(SonicClassicHeroes LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.5 COMPONENTS graphics window audio system REQUIRED)

file(GLOB SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(game ${SOURCES})
target_link_libraries(game PRIVATE sfml-graphics sfml-window sfml-audio sfml-system)

if(MSVC)
    target_compile_options(game PRIVATE /W3)
else()
    target_compile_options(game PRIVATE -Wall -Wextra)
endif()
