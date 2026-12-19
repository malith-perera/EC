cmake_minimum_required(VERSION 3.28)
project(EC)

set(CMAKE_BUILD_TYPE Debug)  #Debug #Release
# add_definitions(-DNDEBUG)

# Bump up warning levels appropriately for clang, gcc & msvc

# Also set debug/optimization flags depending on the build type. IDE users choose this when

# selecting the build mode in their IDE
if (${CMAKE_C_COMPILER_ID} STREQUAL "GNU" OR ${CMAKE_C_COMPILER_ID} STREQUAL "Clang")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -ggdb3 -O0 -std=c17 -Wall -lm")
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

set(PROJECT_INCLUDE_DIRS ${PROJECT_SOURCE_DIR}/ecLib/include ${PROJECT_SOURCE_DIR}/ecExe/include ${PROJECT_SOURCE_DIR}/ecTest/include )
set(PROJECT_LINK_DIRS ${CMAKE_BINARY_DIR})

file(GLOB_RECURSE EC_LIB_SOURCE_FILES "${PROJECT_SOURCE_DIR}/ecLib/src/*.c")
file(GLOB_RECURSE EC_SOURCE_FILES "${PROJECT_SOURCE_DIR}/ecExe/src/*.c")
file(GLOB_RECURSE EC_TEST_SOURCE_FILES "${PROJECT_SOURCE_DIR}/ecTest/src/*.c")

add_library(libEC SHARED ${EC_LIB_SOURCE_FILES})
add_library(libTest SHARED ${EC_TEST_SOURCE_FILES})
add_executable(ec ${EC_SOURCE_FILES})
add_executable(test_ec ${EC_TEST_SOURCE_FILES})

set_target_properties(libEC PROPERTIES OUTPUT_NAME ec)
set_target_properties(libTest PROPERTIES OUTPUT_NAME ectest)

target_include_directories(libEC PUBLIC ${PROJECT_SOURCE_DIR}/ecLib/include ${PROJECT_SOURCE_DIR}/ecTest/include)
target_include_directories(libTest PUBLIC ${PROJECT_SOURCE_DIR}/ecTest/include PUBLIC ${PROJECT_SOURCE_DIR}/ecLib/include)
target_include_directories(ec PRIVATE ${PROJECT_SOURCE_DIR}/ecExe/include ${PROJECT_SOURCE_DIR}/ecTest/include)
target_include_directories(test_ec PRIVATE ${PROJECT_SOURCE_DIR}/ecTest/include)

target_link_directories(ec PUBLIC ${PROJECT_LINK_DIRS})
target_link_directories(test_ec PUBLIC ${PROJECT_LINK_DIRS})

target_link_libraries(ec libEC)
target_link_libraries(test_ec libEC)


# Set the location for library installation -- i.e., /usr/local/lib in this case
# not really necessary in this example. Use "sudo make install" to apply
# install(TARGETS Engine DESTINATION /usr/local/lib)
