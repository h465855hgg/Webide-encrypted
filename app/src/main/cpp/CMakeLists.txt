cmake_minimum_required(VERSION 3.22.1)

project("webide_encrypted")

add_library(
        webide_encrypted
        SHARED
        native-lib.cpp)

find_library(
        log-lib
        log)

find_library(
        android-lib
        android)

target_link_libraries(
        webide_encrypted
        ${log-lib}
        ${android-lib})
