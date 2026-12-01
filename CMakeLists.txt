cmake_minimum_required(VERSION 3.16)
project(MuseumOptimizerC LANGUAGES C)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CORE_SOURCES
    src/museum.c
    src/graph.c
    src/algorithms.c
    src/graph_dp.c
    src/backtracking_bb.c
    src/flow_string_math.c
    src/analysis_scenarios.c
)

# 1. Interactive C11 Console Application
add_executable(MuseumOptimizer
    main.c
    ${CORE_SOURCES}
)
target_include_directories(MuseumOptimizer PRIVATE include)

# 2. Native Win32 Desktop GUI Application
if(WIN32)
    add_executable(MuseumOptimizerGUI WIN32
        gui_main.c
        src/gui.c
        ${CORE_SOURCES}
    )
    target_include_directories(MuseumOptimizerGUI PRIVATE include)
    target_link_libraries(MuseumOptimizerGUI PRIVATE user32 gdi32 comctl32 comdlg32)
endif()

# 3. Automated C11 Unit & Integration Test Suite
add_executable(MuseumTests
    tests/test_suite.c
    ${CORE_SOURCES}
)
target_include_directories(MuseumTests PRIVATE include)
