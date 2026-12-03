add_executable(2022-08-treehouse_scouting main.cpp)

target_link_libraries(2022-08-treehouse_scouting PRIVATE Reader)

copy_dat_file(2022-08-treehouse_scouting tree_heights.dat)