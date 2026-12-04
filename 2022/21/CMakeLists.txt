add_executable(2022-21-monkey_math main.cpp)

target_link_libraries(2022-21-monkey_math PRIVATE Parser)
target_link_libraries(2022-21-monkey_math PRIVATE Reader)

copy_dat_file(2022-21-monkey_math monkeys.dat)