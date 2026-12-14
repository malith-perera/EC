cmake_minimum_required(VERSION 3.28)
project(EC)

# set(CMAKE_BUILD_TYPE Debug)  #Debug #Release

# Bump up warning levels appropriately for clang, gcc & msvc

# Also set debug/optimization flags depending on the build type. IDE users choose this when

# selecting the build mode in their IDE
if (${CMAKE_C_COMPILER_ID} STREQUAL "GNU" OR ${CMAKE_C_COMPILER_ID} STREQUAL "Clang")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -ggdb3 -O0 -std=c11 -Wall -lm")
    set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS} ${CMAKE_C_FLAGS_DEBUG} -g")
    set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS} ${CMAKE_C_FLAGS_RELEASE} -O2")
elseif (${CMAKE_C_COMPILER_ID} STREQUAL "MSVC")
    if (CMAKE_C_FLAGS MATCHES "/W[0-4]")
        string(REGEX REPLACE "/W[0-4]" "/W4" CMAKE_C_FLAGS "${CMAKE_C_FLAGS}")
    else()
        set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} /W4")
    endif()
endif()

#get_filename_component
#get_filename_component(PARENT_DIR ${PROJECT_SOURCE_DIR} DIRECTORY)

set(PROJECT_INCLUDE_DIRS ${PROJECT_SOURCE_DIR}/ecLIB/include ${PROJECT_SOURCE_DIR}/ecEXE/include ${PROJECT_SOURCE_DIR}/test/src )
set(PROJECT_LINK_DIRS ${CMAKE_BINARY_DIR})

file(GLOB_RECURSE EC_LIB_SOURCE_FILES "${PROJECT_SOURCE_DIR}/ecLIB/src/*.c")
file(GLOB_RECURSE EC_SOURCE_FILES "${PROJECT_SOURCE_DIR}/ecEXE/src/*.c")
file(GLOB_RECURSE TEST_SOURCE_FILES "${PROJECT_SOURCE_DIR}/test/src/*.c")

add_library(libEC SHARED ${EC_LIB_SOURCE_FILES})
add_executable(ec ${EC_SOURCE_FILES})
add_executable(ec_test ${TEST_SOURCE_FILES})

set_target_properties(libEC PROPERTIES OUTPUT_NAME EC)

target_include_directories(libEC PUBLIC ${PROJECT_SOURCE_DIR}/ecLIB/include)
target_include_directories(ec PRIVATE ${PROJECT_SOURCE_DIR}/ecEXE/include)
target_include_directories(ec_test PRIVATE ${PROJECT_SOURCE_DIR}/test/include)

target_link_directories(ec PUBLIC ${PROJECT_LINK_DIRS})
target_link_directories(ec_test PUBLIC ${PROJECT_LINK_DIRS})

target_link_libraries(ec libEC)
target_link_libraries(ec_test libEC)


# Set the location for library installation -- i.e., /usr/local/lib in this case
# not really necessary in this example. Use "sudo make install" to apply
# install(TARGETS Engine DESTINATION /usr/local/lib)
