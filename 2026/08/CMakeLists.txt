add_executable(2026-08-word_pass main.cpp)

target_link_libraries(2026-08-word_pass PRIVATE Parser)
target_link_libraries(2026-08-word_pass PRIVATE Reader)

copy_dat_file(2026-08-word_pass seed_parameters.dat)