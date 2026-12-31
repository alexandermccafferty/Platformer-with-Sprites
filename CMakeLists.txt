cmake_minimum_required(VERSION 3.15)

# Name of your project
project(Platformer VERSION 1.0 LANGUAGES CXX)

# Enforce your C++17 standard requirements
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#locate sdl2 packages
find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)
find_package(SDL2_image REQUIRED)


# Bundle all your source files together into a single target executable
add_executable(RiskOfSprinkle 
    src/main.cpp
    src/player.cpp
    include/player.h
    include/entity.h
    include/tile.h
    src/stageSetups.cpp
    include/stageSetups.h
    src/entity.cpp
    include/spriteIDs.h
    include/tileIDs.h
)

add_custom_target(copy_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:RiskOfSprinkle>/assets"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/privAssets"
        "$<TARGET_FILE_DIR:RiskOfSprinkle>/privAssets"
    COMMENT "Syncing assets and privAssets to build directory"
)


# Link SDL2 packages from the ones you have found
#adding "include" to include directories adds the include folder into CMake, allowing include statements to search through it without using file paths
target_include_directories(RiskOfSprinkle PRIVATE ${SDL2_INCLUDE_DIRS} include)
target_link_libraries(RiskOfSprinkle PRIVATE SDL2::SDL2main SDL2::SDL2 SDL2_ttf::SDL2_ttf SDL2_image::SDL2_image)