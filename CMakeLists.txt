cmake_minimum_required(VERSION 3.20)

project(TradingSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Werror -Wpedantic)

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

include_directories(
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/exchange
)

add_subdirectory(common)
add_subdirectory(exchange)

add_executable(exchange_main exchange/exchange_main.cpp)

target_link_libraries(exchange_main PRIVATE
    libexchange
    libcommon
    Threads::Threads
)

file(GLOB TRADING_SOURCES CONFIGURE_DEPENDS trading/*/*.cpp)
add_executable(trading_main trading/trading_main.cpp ${TRADING_SOURCES})
target_include_directories(trading_main PRIVATE trading)
target_link_libraries(trading_main PRIVATE libcommon Threads::Threads)

add_subdirectory(benchmarks)

option(BUILD_EXAMPLES "Build standalone C++ examples" OFF)
if(BUILD_EXAMPLES)
    file(GLOB EXAMPLE_SOURCES CONFIGURE_DEPENDS examples/*.cpp)
    foreach(source IN LISTS EXAMPLE_SOURCES)
        get_filename_component(name "${source}" NAME_WE)
        add_executable(${name} "${source}")
        target_link_libraries(${name} PRIVATE libcommon Threads::Threads)
    endforeach()
endif()
