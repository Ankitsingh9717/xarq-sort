cmake_minimum_required(VERSION 3.15)
project(xarq_sort VERSION 1.0.0 LANGUAGES CXX)

# C++17 required
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Header-only library
add_library(xarq_sort INTERFACE)
target_include_directories(xarq_sort INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include>
)

# Set alias for subdirectory usage
add_library(xarq_sort::xarq_sort ALIAS xarq_sort)

# Create package config files for find_package()
include(CMakePackageConfigHelpers)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/xarq_sortConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY AnyNewerVersion
)

# Install rules
install(TARGETS xarq_sort EXPORT xarq_sortTargets)
install(FILES xarq_sort.h DESTINATION include)
install(EXPORT xarq_sortTargets
    FILE xarq_sortTargets.cmake
    NAMESPACE xarq_sort::
    DESTINATION lib/cmake/xarq_sort
)
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/xarq_sortConfigVersion.cmake"
    DESTINATION lib/cmake/xarq_sort
)