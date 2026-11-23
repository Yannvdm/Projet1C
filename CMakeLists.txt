cmake_minimum_required(VERSION 3.20)
project(Projet1C C)

set(CMAKE_C_STANDARD 11)

find_package(Threads REQUIRED)

include_directories(
    src/part1
    src/part2
    src/part2/tas
    src/part2/tatas
    src/part2/btatas
)

add_executable(philosophes src/part1/philosophes.c)
target_link_libraries(philosophes Threads::Threads)

add_executable(producer_consumer src/part1/producer_consumer.c)
target_link_libraries(producer_consumer Threads::Threads)

add_executable(reader_writer src/part1/reader_writer.c)
target_link_libraries(reader_writer Threads::Threads)

add_executable(philosophes_tas src/part2/tas/philosophes_tas.c)
target_link_libraries(philosophes_tas Threads::Threads)

add_executable(philosophes_tatas src/part2/tatas/philosophes_tatas.c)
target_link_libraries(philosophes_tatas Threads::Threads)

add_executable(compare_lock src/part2/compare_lock.c)
target_link_libraries(compare_lock Threads::Threads)
