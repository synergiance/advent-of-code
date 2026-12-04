add_executable(2022-16-proboscidea_volcanium main.cpp)

target_link_libraries(2022-16-proboscidea_volcanium PRIVATE Parser)
target_link_libraries(2022-16-proboscidea_volcanium PRIVATE Reader)

copy_dat_file(2022-16-proboscidea_volcanium valve_scan.dat)