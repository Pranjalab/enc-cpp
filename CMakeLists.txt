cmake_minimum_required(VERSION 3.10)

# Set project name and version
project(enc-cli CXX)

# Set C++ standard to 17 (required for std::filesystem)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GLIB REQUIRED glib-2.0)
pkg_check_modules(LIBSECRET REQUIRED libsecret-1)

# Add include directories
include_directories(
    include
    ${LIBSECRET_INCLUDE_DIRS}
    ${GLIB_INCLUDE_DIRS}
    ${CMAKE_CURRENT_BINARY_DIR}
)

link_directories(${GLIB_LIBRARY_DIRS} ${LIBSECRET_LIBRARY_DIRS})

# Add source files
set(SOURCES
    src/enc.cc
    src/session.cc
    src/secret_manager.cc
)

# Find Protobuf and gflags
find_package(Protobuf REQUIRED)
find_package(gflags REQUIRED)

protobuf_generate_cpp(PROTO_SRCS PROTO_HDRS protos/session.proto protos/context.proto)

# Add executable
add_executable(enc main.cc ${SOURCES} ${PROTO_SRCS} ${PROTO_HDRS} src/context.cc)

# Link libraries including filesystem explicitly for GCC
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_link_libraries(enc
        PRIVATE
        protobuf::libprotobuf
        gflags
        ${PROTOBUF_LIBRARIES}
        stdc++fs
        uuid
        ${LIBSECRET_LIBRARIES}
        ${GLIB_LIBRARIES}
    )
else()
    target_link_libraries(enc
        PRIVATE
        protobuf::libprotobuf
        gflags
        ${PROTOBUF_LIBRARIES}
        uuid
        ${GLIB_LIBRARIES}
    )
endif()

# Enable testing
enable_testing()

# Add a test
add_test(NAME RunPythonTests
    COMMAND ${PYTHON_EXECUTABLE} -m unittest discover -s ${CMAKE_SOURCE_DIR}/tests)
