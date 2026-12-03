add_executable(2022-11-monkey_in_the_middle main.cpp)

target_link_libraries(2022-11-monkey_in_the_middle PRIVATE Parser)
target_link_libraries(2022-11-monkey_in_the_middle PRIVATE Reader)

copy_dat_file(2022-11-monkey_in_the_middle monkeys.dat)