cmake_minimum_required(VERSION 3.16)
project(BankingSystemSimulation LANGUAGES CXX)

add_executable(banking-sim main.cpp)
target_compile_features(banking-sim PRIVATE cxx_std_17)
