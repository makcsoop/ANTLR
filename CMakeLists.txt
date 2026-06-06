cmake_minimum_required(VERSION 3.10)
project(MyAntlrProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(ANTLR_CPP_RUNTIME_PREFIX "/opt/homebrew/opt/antlr4-cpp-runtime")
set(ANTLR_CPP_RUNTIME_INCLUDE "${ANTLR_CPP_RUNTIME_PREFIX}/include/antlr4-runtime")
set(ANTLR_CPP_RUNTIME_LIB "${ANTLR_CPP_RUNTIME_PREFIX}/lib")

link_directories(${ANTLR_CPP_RUNTIME_LIB})

find_program(ANTLR_EXECUTABLE antlr)
if(NOT ANTLR_EXECUTABLE)
    message(FATAL_ERROR "antlr not found. Please install with: brew install antlr")
endif()

message(STATUS "Found ANTLR: ${ANTLR_EXECUTABLE}")

set(ANTLR4_INPUT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/grammar)
set(ANTLR4_OUTPUT_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated)

set(GRAMMAR_NAME SimpleProgram)

file(MAKE_DIRECTORY ${ANTLR4_OUTPUT_DIR})
add_custom_command(
    OUTPUT 
        ${ANTLR4_OUTPUT_DIR}/${GRAMMAR_NAME}Lexer.cpp 
        ${ANTLR4_OUTPUT_DIR}/${GRAMMAR_NAME}Parser.cpp
        ${ANTLR4_OUTPUT_DIR}/${GRAMMAR_NAME}BaseVisitor.h
        ${ANTLR4_OUTPUT_DIR}/${GRAMMAR_NAME}BaseVisitor.cpp
        ${ANTLR4_OUTPUT_DIR}/${GRAMMAR_NAME}Visitor.h
    COMMAND ${ANTLR_EXECUTABLE} -Dlanguage=Cpp -visitor -o ${ANTLR4_OUTPUT_DIR} ${ANTLR4_INPUT_DIR}/${GRAMMAR_NAME}.g4
    DEPENDS ${ANTLR4_INPUT_DIR}/${GRAMMAR_NAME}.g4
    COMMENT "Generating parser and visitor from ${GRAMMAR_NAME}.g4"
)

add_library(${GRAMMAR_NAME}Parser STATIC
    ${ANTLR4_OUTPUT_DIR}/${GRAMMAR_NAME}Lexer.cpp
    ${ANTLR4_OUTPUT_DIR}/${GRAMMAR_NAME}Parser.cpp
    ${ANTLR4_OUTPUT_DIR}/${GRAMMAR_NAME}BaseVisitor.cpp
)

target_include_directories(${GRAMMAR_NAME}Parser PRIVATE ${ANTLR_CPP_RUNTIME_INCLUDE})
target_include_directories(${GRAMMAR_NAME}Parser PUBLIC ${ANTLR4_OUTPUT_DIR})

target_link_libraries(${GRAMMAR_NAME}Parser antlr4-runtime)

add_executable(SimpleProgram src/main.cpp)

target_include_directories(SimpleProgram PRIVATE ${ANTLR_CPP_RUNTIME_INCLUDE})
target_include_directories(SimpleProgram PUBLIC ${ANTLR4_OUTPUT_DIR})

target_link_libraries(SimpleProgram ${GRAMMAR_NAME}Parser antlr4-runtime)