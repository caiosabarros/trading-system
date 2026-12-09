cmake_minimum_required(VERSION 3.20)

project(LowLatencyApp LANGUAGES CXX)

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
    libcommon
    libexchange
    Threads::Threads
)
