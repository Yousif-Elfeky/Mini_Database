cmake_minimum_required(VERSION 3.20)
project(Mini_Database VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

include(CTest)

add_subdirectory(ADTs)

if(BUILD_TESTING)
    add_subdirectory(Tests)
endif()

add_executable(Mini_Database
    main.cpp
)
target_link_libraries(Mini_Database
    PRIVATE
        ADTs
)