add_executable(2026-06-obscured_airfield main.cpp)

target_link_libraries(2026-06-obscured_airfield PRIVATE Reader)
target_link_libraries(2026-06-obscured_airfield PRIVATE Parser)
target_link_libraries(2026-06-obscured_airfield PRIVATE Coordinates)

copy_dat_file(2026-06-obscured_airfield lights.dat)