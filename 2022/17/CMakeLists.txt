add_executable(2022-17-pyroclastic_flow main.cpp)

target_link_libraries(2022-17-pyroclastic_flow PRIVATE Parser)
target_link_libraries(2022-17-pyroclastic_flow PRIVATE Reader)
target_link_libraries(2022-17-pyroclastic_flow PRIVATE Coordinates)

copy_dat_file(2022-17-pyroclastic_flow rock_formations.dat)
copy_dat_file(2022-17-pyroclastic_flow wind_pattern.dat)