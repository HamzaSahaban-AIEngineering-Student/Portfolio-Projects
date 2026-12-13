cmake_minimum_required(VERSION 4.3)
project(Course8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB PROBLEM_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

foreach(PROBLEM_FILE IN LISTS PROBLEM_SOURCES)
    get_filename_component(PROBLEM_NAME "${PROBLEM_FILE}" NAME_WE)
    add_executable("${PROBLEM_NAME}" "${PROBLEM_FILE}")
endforeach()
