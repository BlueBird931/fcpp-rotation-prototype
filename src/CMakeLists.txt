cmake_minimum_required(VERSION 3.10)
project(RotationTest)

# Set C++ standard to C++17 (or your preferred standard)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add the executable
add_executable(rotation_test
    main.cpp
    lib/data/matrix.cpp
    lib/data/triple.cpp
    lib/body.cpp
    lib/common/quaternion.cpp
    lib/settings.cpp
)

# Include directories
target_include_directories(rotation_test PRIVATE
    lib
    lib/data
    lib/common
)

# If you have any dependencies, add them here
# Example: target_link_libraries(rotation_test PRIVATE some_library)
