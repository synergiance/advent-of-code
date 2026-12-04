add_executable(2022-24-blizzard_basin main.cpp)

target_link_libraries(2022-24-blizzard_basin PRIVATE Parser)
target_link_libraries(2022-24-blizzard_basin PRIVATE Reader)
target_link_libraries(2022-24-blizzard_basin PRIVATE Coordinates)

copy_dat_file(2022-24-blizzard_basin blizzard_map.dat)