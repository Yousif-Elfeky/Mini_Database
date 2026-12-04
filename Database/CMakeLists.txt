add_library(Database STATIC)
# get the files for the lib
file(GLOB_RECURSE DATABASE_SOURCES CONFIGURE_DEPENDS
    src/*.cpp
    include/*.hpp
)
target_sources(Database PRIVATE
    ${DATABASE_SOURCES}
)
target_include_directories(Database PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_link_libraries(Database PRIVATE
    ADTs
    nlohmann_json::nlohmann_json
)