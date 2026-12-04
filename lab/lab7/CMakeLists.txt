cmake_minimum_required(VERSION 3.10)

set(myproject "lab7_app")
# Project name
project(${myproject})

# Specify the required C++ standard
if(CMAKE_VERSION GREATER "3.1.2") 
    set(CMAKE_CXX_STANDARD 14)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)
else()
    if(CMAKE_COMPILER_IS_GNUCXX)
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++14")
    endif()    
endif()

set(myfiles
    src/operators.cpp inc/operators.hpp
    src/inheritance.cpp inc/inheritance.hpp
    src/namespaces.cpp inc/namespaces.hpp)

add_library(lib STATIC ${myfiles})

add_executable(${myproject} src/main.cpp)

target_link_libraries(${myproject} PUBLIC lib)

target_include_directories(${myproject} 
 PRIVATE src INTERFACE
	$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/inc>
	$<INSTALL_INTERFACE:inc>)