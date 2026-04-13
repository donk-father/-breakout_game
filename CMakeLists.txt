cmake_minimum_required(VERSION 3.16)
project(breakout_game C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 你的raylib路径（注意路径不要有空格！如果有空格，用双引号包裹）
set(RAYLIB_PATH "C:/Users/13691/Desktop/raylib-5.5_win64_mingw-w64 (1)/raylib-5.5_win64_mingw-w64")

# 包含头文件目录
include_directories(${RAYLIB_PATH}/include)
# 链接库目录
link_directories(${RAYLIB_PATH}/lib)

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

# 链接raylib库（Windows MinGW必须加的系统依赖库）
target_link_libraries(game raylib winmm gdi32 opengl32)
target_link_libraries(test raylib winmm gdi32 opengl32)