cmake_minimum_required(VERSION 3.20)
project(test)

# Set LLVM_DIR *before* find_package
set(LLVM_DIR "C:/build/lib/cmake/llvm")
find_package(LLVM REQUIRED CONFIG)

message(STATUS "Found LLVM ${LLVM_PACKAGE_VERSION}")
message(STATUS "Using LLVMConfig.cmake in: ${LLVM_DIR}")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED YES)

include_directories(${LLVM_INCLUDE_DIRS})
add_definitions(${LLVM_DEFINITIONS})

llvm_map_components_to_libnames(LLVM_LIBS core support irreader)

add_executable(test test.cpp test.h
                    Exp.h Log.h Log.cpp

                      
 )
target_link_libraries(test ${LLVM_LIBS})

# ---- LLVM IR generation ----
add_custom_command(
  OUTPUT test.ll
  COMMAND clang++ -S -emit-llvm ${CMAKE_SOURCE_DIR}/test.cpp
          -I "C:/build/include"
          -L "C:/build/lib"
          -o ${CMAKE_BINARY_DIR}/test.ll
  DEPENDS ${CMAKE_SOURCE_DIR}/test.cpp
  COMMENT "Generating LLVM IR for test.cpp"
)
add_custom_target(generate-ll DEPENDS test.ll)


