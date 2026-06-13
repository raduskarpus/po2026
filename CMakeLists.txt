cmake_minimum_required(VERSION 3.26)
project(292756)

set(CMAKE_CXX_STANDARD 17)
add_compile_options(-Wall)
IF (WIN32)
    # Include local sfml cmake config
    set(SFML_DIR "C:/lib/SFML-2.5.1/lib/cmake/SFML")
    # Link sfml statically (Optional)
    set(SFML_STATIC_LIBRARIES TRUE)
ENDIF()

find_package(SFML 2.5 COMPONENTS graphics audio REQUIRED)
add_subdirectory(Lab1)
add_subdirectory(Saper)
add_subdirectory(SFML)
add_subdirectory(PKN)
add_subdirectory(SNAKE_old)
add_subdirectory(SNAKE)
add_subdirectory(operatory)

