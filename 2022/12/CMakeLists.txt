add_executable(2022-12-hill_climbing main.cpp)

target_link_libraries(2022-12-hill_climbing PRIVATE Parser)
target_link_libraries(2022-12-hill_climbing PRIVATE Reader)
target_link_libraries(2022-12-hill_climbing PRIVATE Coordinates)

copy_dat_file(2022-12-hill_climbing map.dat)