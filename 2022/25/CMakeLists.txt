add_executable(2022-25-full_of_hot_air main.cpp)

target_link_libraries(2022-25-full_of_hot_air PRIVATE Parser)
target_link_libraries(2022-25-full_of_hot_air PRIVATE Reader)

copy_dat_file(2022-25-full_of_hot_air fuel_requirements_encoded.dat)