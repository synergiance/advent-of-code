add_executable(2026-07-lava_flows main.cpp)

target_link_libraries(2026-07-lava_flows PRIVATE Parser)
target_link_libraries(2026-07-lava_flows PRIVATE Coordinates)

copy_dat_file(2026-07-lava_flows location_instructions.dat)