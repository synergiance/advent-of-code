add_executable(2022-18-boiling_boulders main.cpp)

target_link_libraries(2022-18-boiling_boulders PRIVATE Parser)
target_link_libraries(2022-18-boiling_boulders PRIVATE Reader)
target_link_libraries(2022-18-boiling_boulders PRIVATE Coordinates)

copy_dat_file(2022-18-boiling_boulders obsidian_scan.dat)