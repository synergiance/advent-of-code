add_executable(2026-03-foggy_forest main.cpp)

target_link_libraries(2026-03-foggy_forest PRIVATE Reader)
target_link_libraries(2026-03-foggy_forest PRIVATE Coordinates)

copy_dat_file(2026-03-foggy_forest treemap.dat)