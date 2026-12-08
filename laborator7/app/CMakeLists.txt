add_executable(laborator7 main.cpp)

# link cu biblioteca; include-urile vin automat de la target-ul geometrie
target_link_libraries(laborator7 PRIVATE geometrie)

if(MSVC)
    target_compile_options(laborator7 PRIVATE /W4)
else()
    target_compile_options(laborator7 PRIVATE -Wall -Wextra)
endif()
