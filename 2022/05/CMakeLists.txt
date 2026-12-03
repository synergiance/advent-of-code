add_executable(2022-05-supply-stacks main.cpp)

target_link_libraries(2022-05-supply-stacks PRIVATE Parser)
target_link_libraries(2022-05-supply-stacks PRIVATE Reader)

copy_dat_file(2022-05-supply-stacks supply_stacks.dat)