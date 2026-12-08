# biblioteca statica "geometrie"
add_library(geometrie STATIC
    src/Punct.cpp
    src/Forme.cpp
    src/Desen.cpp
)

# cine face link cu geometrie primeste automat si folderul include (PUBLIC)
target_include_directories(geometrie PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(MSVC)
    target_compile_options(geometrie PRIVATE /W4)
else()
    target_compile_options(geometrie PRIVATE -Wall -Wextra)
endif()
