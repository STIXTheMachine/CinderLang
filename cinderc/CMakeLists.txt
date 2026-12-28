project(cinderc)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(GENERATED_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated)

file(
        GLOB_RECURSE
        SOURCE_FILES
        CONFIGURE_DEPENDS
        ${SRC_DIR}/*.cpp
)

set(GENERATED_TOKEN_HPP ${CMAKE_CURRENT_BINARY_DIR}/generated/Token.generated.hpp)
add_custom_command(
        OUTPUT ${GENERATED_TOKEN_HPP}
        COMMAND ${CMAKE_BINARY_DIR}/tools/gentok/cgentok.exe ${CMAKE_SOURCE_DIR}/spec/tokens.def ${GENERATED_TOKEN_HPP}
        DEPENDS ${CMAKE_BINARY_DIR}/tools/gentok/cgentok.exe ${CMAKE_SOURCE_DIR}/spec/tokens.def
        VERBATIM
)

add_executable(${PROJECT_NAME} ${SOURCE_FILES})
target_sources(${PROJECT_NAME} PRIVATE ${GENERATED_TOKEN_HPP})
target_include_directories(${PROJECT_NAME} PRIVATE ${INCLUDE_DIR} ${GENERATED_DIR})
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_BINARY_DIR}/generated)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(${PROJECT_NAME} PRIVATE -freflection)
endif()

if(WIN32)
    target_link_libraries(cinderc PRIVATE stdc++exp)
endif()
