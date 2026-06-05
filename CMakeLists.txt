cmake_minimum_required(VERSION 3.10)
project(laba8)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV QUIET)
find_package(OpenSSL QUIET)

add_executable(laba8 
    main.cpp
    task1.cpp
    task2.cpp
    task3.cpp
)

target_include_directories(laba8 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(OpenCV_FOUND AND OPENSSL_FOUND)
    target_link_libraries(laba8 
        ${OpenCV_LIBS}
        ${OPENSSL_LIBRARIES}
    )
    target_include_directories(laba8 PRIVATE 
        ${OpenCV_INCLUDE_DIRS}
        ${OPENSSL_INCLUDE_DIR}
    )
    message(STATUS "OpenCV and OpenSSL found - Task 3 will work")
else()
    message(STATUS "OpenCV or OpenSSL not found - Task 3 will be skipped")
endif()

if(WIN32)
    set_target_properties(laba8 PROPERTIES LINK_FLAGS "-mconsole")
endif()