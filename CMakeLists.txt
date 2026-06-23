cmake_minimum_required(VERSION 3.10)
project(3D_Snake CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Настройка путей, чтобы программа видела файлы .so при запуске
set(CMAKE_BUILD_RPATH_USE_ORIGIN TRUE)
set(CMAKE_BUILD_WITH_INSTALL_RPATH TRUE)
set(CMAKE_INSTALL_RPATH "$ORIGIN/raylib-5.5_linux_amd64/lib")

# Создаем исполняемый файл змейки
add_executable(3D_Snake
    main.cpp
    SnakeGame.cpp
)

# Указываем папки с заголовочными файлами (.h)
target_include_directories(3D_Snake PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/raylib-5.5_linux_amd64/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Явно задаем путь к динамической библиотеке, которая точно загружена на GitHub
set(RAYLIB_SHARED "${CMAKE_CURRENT_SOURCE_DIR}/raylib-5.5_linux_amd64/lib/libraylib.so.5.5.0")

# Линкуем проект с конкретным .so файлом и системными библиотеками Linux
target_link_libraries(3D_Snake PRIVATE
    ${RAYLIB_SHARED}
    GL
    m
    pthread
    dl
    rt
    X11
)
