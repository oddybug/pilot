# lib src
set(GENERIC_SRC
    "${CMAKE_CURRENT_SOURCE_DIR}/src/data/list.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/data/priority_queue.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/data/queue.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/data/serial.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/data/atom.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/data/hashmap.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/data/hashmap_helpers.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/bitset.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/generic.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/log.c")

add_library(generic SHARED ${GENERIC_SRC})

target_include_directories(generic PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
