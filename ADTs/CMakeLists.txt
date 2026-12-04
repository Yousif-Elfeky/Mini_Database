add_library(ADTs STATIC)
# get the files for the lib
file(GLOB_RECURSE ADTS_SOURCES CONFIGURE_DEPENDS
    src/*.cpp
    include/*.hpp
)
target_sources(ADTs PRIVATE
    ${ADTS_SOURCES}
)
target_include_directories(ADTs PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)