cmake_minimum_required(VERSION 3.16)
project(MiniTrello LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_PREFIX_PATH "F:/Qt/6.5.3/mingw_64")

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(MiniTrello
    main.cpp
    boardwindow.cpp boardwindow.h
    columnwidget.cpp columnwidget.h
)
target_link_libraries(MiniTrello PRIVATE Qt6::Widgets)

# ---------- Тесты ----------
enable_testing()
find_package(Qt6 REQUIRED COMPONENTS Test)

add_executable(tst_json_storage tests/tst_json_storage.cpp)
target_link_libraries(tst_json_storage PRIVATE Qt6::Test)

add_test(NAME TestJsonStorage COMMAND tst_json_storage)
