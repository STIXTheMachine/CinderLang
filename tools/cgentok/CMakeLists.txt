cmake_minimum_required(VERSION 3.29)
project(cgentok)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)

file(
        GLOB_RECURSE
        SOURCE_FILES
        CONFIGURE_DEPENDS
        ${SRC_DIR}/*.cpp
)

add_executable(${PROJECT_NAME} ${SOURCE_FILES})

target_include_directories(${PROJECT_NAME} PRIVATE ${INCLUDE_DIR} ${CMAKE_SOURCE_DIR}/common/include)
target_link_libraries(${PROJECT_NAME} PRIVATE ctre)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(${PROJECT_NAME} PRIVATE -freflection)
endif()

if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE stdc++exp)
endif()
