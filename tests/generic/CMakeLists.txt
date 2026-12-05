add_executable(test_priority_queue data/test_priority_queue.c)

target_link_libraries(test_priority_queue PRIVATE generic unity)

add_test(NAME priority_queue COMMAND test_priority_queue)
