project(cinderc)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(GENERATED_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated)

if((NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU") OR (CMAKE_CXX_COMPILER_VERSION VERSION_LESS "16.2"))
        message(FATAL_ERROR "cinderc must be compiled with GCC 16.2 or later, no other compilers are supported.")
endif()

########################################################################################################################
## Pre-build step: generate tokenizer
########################################################################################################################
set(CGENTOK_COMPLETE ${GENERATED_DIR}/cgentok.complete)

set(GENERATED_TOKENIZER_FILES
        ${GENERATED_DIR}/include/Token.generated.hpp
)

add_custom_command(
        OUTPUT ${CGENTOK_COMPLETE}
        BYPRODUCTS ${GENERATED_TOKENIZER_FILES}

        DEPENDS ${CMAKE_BINARY_DIR}/tools/cgentok/cgentok
                ${CMAKE_SOURCE_DIR}/spec/tokens.def

        COMMAND ${CMAKE_COMMAND} -E make_directory ${GENERATED_DIR}
        COMMAND ${CMAKE_COMMAND} -E make_directory ${GENERATED_DIR}/include
        COMMAND ${CMAKE_COMMAND} -E make_directory ${GENERATED_DIR}/src

        COMMAND ${CMAKE_BINARY_DIR}/tools/cgentok/cgentok
                ${CMAKE_SOURCE_DIR}/spec/tokens.def
                ${GENERATED_DIR}

        COMMAND ${CMAKE_COMMAND} -E touch ${CGENTOK_COMPLETE}

        VERBATIM
)

add_custom_target(GenerateTokenizer
        DEPENDS ${CGENTOK_COMPLETE}
)

########################################################################################################################
## Compile cinderc
########################################################################################################################
file(
        GLOB_RECURSE
        PROJECT_SOURCE_FILES
        CONFIGURE_DEPENDS
        ${SRC_DIR}/*.cpp
)

add_executable(
        ${PROJECT_NAME}
        ${PROJECT_SOURCE_FILES}
        ${GENERATED_TOKENIZER_FILES}
        ${GENERATED_PARSER_FILES} #currently nothing
)
target_include_directories(
        ${PROJECT_NAME}
        PRIVATE
        ${INCLUDE_DIR}
        ${GENERATED_DIR}/include
        ${CMAKE_SOURCE_DIR}/common/include
)
add_dependencies(${PROJECT_NAME} GenerateTokenizer)
target_compile_options(${PROJECT_NAME} PRIVATE -freflection) # Required, we use reflection
target_link_libraries(${PROJECT_NAME} PRIVATE ctre)
if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE stdc++exp)
endif()