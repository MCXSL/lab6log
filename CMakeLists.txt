cmake_minimum_required(VERSION 3.16)
project(Lab6Graphs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(graphs src/graph.cpp)
target_include_directories(graphs PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
if(MSVC)
    target_compile_options(graphs PUBLIC /W4 /utf-8)
else()
    target_compile_options(graphs PUBLIC -Wall -Wextra -Wpedantic)
endif()

add_executable(lab6 src/main.cpp)
target_link_libraries(lab6 PRIVATE graphs)

# Копируем DLL MinGW рядом с exe для запуска вне среды IDE.
if(MINGW)
    get_filename_component(MINGW_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
    foreach(runtime libstdc++-6.dll libgcc_s_seh-1.dll libgcc_s_dw2-1.dll libgcc_s_sjlj-1.dll libwinpthread-1.dll)
        if(EXISTS "${MINGW_BIN_DIR}/${runtime}")
            foreach(target lab6 graph_tests)
                if(TARGET ${target})
                    add_custom_command(TARGET ${target} POST_BUILD
                        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                            "${MINGW_BIN_DIR}/${runtime}" "$<TARGET_FILE_DIR:${target}>"
                        VERBATIM)
                endif()
            endforeach()
        endif()
    endforeach()
endif()

