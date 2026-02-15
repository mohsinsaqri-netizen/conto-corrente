cmake_minimum_required(VERSION 3.10)
project(ContoCorrente CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(finance_lib
    src/Transaction.cpp
    src/BankAccount.cpp
    src/TransactionRepository.cpp
)

target_include_directories(finance_lib PUBLIC include)

add_executable(finance_app src/main.cpp)
target_link_libraries(finance_app PRIVATE finance_lib)

enable_testing()
add_executable(finance_tests tests/test_main.cpp)
target_link_libraries(finance_tests PRIVATE finance_lib)
add_test(NAME finance_tests COMMAND finance_tests)
