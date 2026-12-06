add_executable(2026-05-rhythmic_factory main.cpp)

target_link_libraries(2026-05-rhythmic_factory PRIVATE Parser)

copy_dat_file(2026-05-rhythmic_factory buttons.dat)