add_executable(2022-07-clearing_space main.cpp)

target_link_libraries(2022-07-clearing_space PRIVATE Parser)
target_link_libraries(2022-07-clearing_space PRIVATE Reader)

copy_dat_file(2022-07-clearing_space terminal_output.log)