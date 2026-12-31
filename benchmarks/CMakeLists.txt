add_executable(logger_benchmark logger_benchmark.cpp)
target_link_libraries(logger_benchmark PRIVATE libcommon Threads::Threads)

add_executable(release_benchmark release_benchmark.cpp)
target_link_libraries(release_benchmark PRIVATE libcommon Threads::Threads)

add_executable(hash_benchmark hash_benchmark.cpp)
target_link_libraries(hash_benchmark PRIVATE libexchange libcommon Threads::Threads)

add_executable(crtp_benchmark crtp_benchmark.cpp)
