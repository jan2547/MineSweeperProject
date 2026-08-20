cmake_minimum_required(VERSION 3.14)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
project(MineSweeperProject)

include(FetchContent)
FetchContent_Declare(
        malena
        GIT_REPOSITORY https://github.com/daversmith/Malena.git
        GIT_TAG "v0.3.4"
)
FetchContent_MakeAvailable(malena)

add_executable(${PROJECT_NAME}
        main.cpp
        GridApp.cpp
        GridApp.h
        AppManifest.cpp
        AppManifest.h
        GenerateGrid.cpp
        GenerateGrid.h
        TileType.cpp
        TileType.h
        MineSweeperSolver.cpp
        MineSweeperSolver.h
        Node.cpp
        Node.h
        Step.cpp
        Step.h
)

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(${PROJECT_NAME} PRIVATE Malena::Malena)