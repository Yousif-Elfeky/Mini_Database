add_executable(HashTableTests
    hash_table_tests.cpp
)

target_link_libraries(HashTableTests PRIVATE ADTs)

add_test(NAME HashTableTests COMMAND HashTableTests)