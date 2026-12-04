cmake_minimum_required(VERSION 3.20)
project(Mini_Database VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

include(CTest)
include(FetchContent)
FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE # Avoids timestamp warnings on CMake 3.24+
)
FetchContent_MakeAvailable(json)

add_subdirectory(ADTs)
add_subdirectory(Database)

if(BUILD_TESTING)
    add_subdirectory(Tests)
endif()

add_executable(Mini_Database
    main.cpp
)
target_link_libraries(Mini_Database
    PRIVATE
        ADTs
        nlohmann_json::nlohmann_json
        Database
)