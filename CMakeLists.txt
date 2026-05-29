cmake_minimum_required(VERSION 3.10)

project(CashFlowMinimizer)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(
    CashFlowMinimizer

    src/main.cpp
    src/BalanceCalculator.cpp
    src/SettlementEngine.cpp
)