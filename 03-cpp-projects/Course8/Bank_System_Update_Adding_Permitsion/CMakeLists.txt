cmake_minimum_required(VERSION 3.16)
project(bank_system_update LANGUAGES CXX)

add_executable(bank_system_update main.cpp)
target_compile_features(bank_system_update PRIVATE cxx_std_17)