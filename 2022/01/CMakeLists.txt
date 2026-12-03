add_executable(2022-01-elf_calories main.cpp)

target_link_libraries(2022-01-elf_calories PRIVATE Input)
copy_dat_file(2022-01-elf_calories elf_calories.dat)