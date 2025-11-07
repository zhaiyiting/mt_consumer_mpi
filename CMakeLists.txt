cmake_minimum_required(VERSION 3.10)
project(JobProcessor)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add compiler flags for threading
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread")

# Find threads
find_package(Threads REQUIRED)

# Add executable
add_executable(job_processor 
    main.cpp
    job_processor.cpp
)

add_executable(test_job_processor
    test_job_processor.cpp
    job_processor.cpp
)

# Link threads
target_link_libraries(test_job_processor Threads::Threads)

# Link threads
target_link_libraries(job_processor Threads::Threads)