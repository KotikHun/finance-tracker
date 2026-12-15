cmake_minimum_required(VERSION 3.20)
project(finance_tracker)

set(CMAKE_CXX_STANDARD 17)

add_executable(finance_tracker
        main.cpp
        src/Transaction.cpp
        src/Storage.cpp
        src/ConsoleUI.cpp
        src/BudgetManager.cpp
        src/Database.cpp

        third_party/sqlite/sqlite3.c
)

target_include_directories(finance_tracker PRIVATE include third_party/sqlite)