cmake_minimum_required(VERSION 3.16)
project(atm_simulation LANGUAGES CXX)

add_executable(atm_simulation main.cpp)
target_compile_features(atm_simulation PRIVATE cxx_std_17)
