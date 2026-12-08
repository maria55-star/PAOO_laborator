cmake_minimum_required(VERSION 3.10)
project(laborator7 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# biblioteca cu clasele (Punct, Forme, Desen)
add_subdirectory(geometrie)

# aplicatia demonstrativa (main)
add_subdirectory(app)
