cmake_minimum_required(VERSION 3.18...3.30)
project(nats_cpp LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
    nats_c
    GIT_REPOSITORY https://github.com/nats-io/nats.c.git
    GIT_TAG        v3.12.0
)

set(NATS_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(NATS_BUILD_TESTS    OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(nats_c)


add_executable(nats_cpp_test
    main.cpp
    src/NatsBase.cpp
    src/NatsKv.cpp
    src/NatsSubs.cpp
)
target_include_directories(nats_cpp_test PRIVATE include)
target_link_libraries(nats_cpp_test PRIVATE nats)

# Optional – very useful when developing
target_include_directories(nats_cpp_test PRIVATE
    $<TARGET_PROPERTY:nats,INTERFACE_INCLUDE_DIRECTORIES>
)

# Optional: copy helpful compile definitions from nats.c
target_compile_definitions(nats_cpp_test PRIVATE
    $<$<TARGET_EXISTS:nats>:NATS_HAS_STATIC>
)

# Optional: enable strict aliasing + optimization in release
target_compile_options(nats_cpp_test PRIVATE
    $<$<CONFIG:Release>:-O2>
    $<$<CONFIG:Release>:-DNDEBUG>
)
