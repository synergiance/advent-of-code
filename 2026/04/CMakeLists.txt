add_executable(2026-04-perilous_pier main.cpp)

target_link_libraries(2026-04-perilous_pier PRIVATE Reader)

copy_dat_file(2026-04-perilous_pier barcodes.dat)