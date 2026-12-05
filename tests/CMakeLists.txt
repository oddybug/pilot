include(CTest)
add_subdirectory(modules/generic)
add_subdirectory(modules/iom)
add_subdirectory(modules/render)

if(BUILD_TESTING)
    add_subdirectory(tests/generic)
endif()
