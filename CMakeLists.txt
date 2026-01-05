cmake_minimum_required(VERSION 4.0)
project(LibraryManager_Dynamic C)

set(CMAKE_C_STANDARD 11)

add_executable(LibraryManager_Dynamic main.c
        book.h
        stats.h
        menu.h
        book.c
        stats.c
        ui.c
        ui.h)
