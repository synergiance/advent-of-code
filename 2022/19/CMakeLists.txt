add_executable(2022-19-not_enough_materials main.cpp)

target_link_libraries(2022-19-not_enough_materials PRIVATE Parser)
target_link_libraries(2022-19-not_enough_materials PRIVATE Reader)

copy_dat_file(2022-19-not_enough_materials blueprints.dat)