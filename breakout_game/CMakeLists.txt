cmake_minimum_required(VERSION 3.16)
project(breakout_game C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 你的 raylib 路径（已经填好）
set(RAYLIB_PATH "C:/Users/13691/Desktop/raylib-5.5_win64_mingw-w64 (1)/raylib-5.5_win64_mingw-w64")

include_directories(${RAYLIB_PATH}/include)

# 游戏主程序
add_executable(game
    main.cpp
    game.cpp
)

# 单元测试程序
add_executable(test
    test.cpp
    game.cpp
)

# 链接库
target_link_libraries(game
    ${RAYLIB_PATH}/lib/libraylib.a
    gdi32
    winmm
)

target_link_libraries(test
    ${RAYLIB_PATH}/lib/libraylib.a
    gdi32
    winmm
)