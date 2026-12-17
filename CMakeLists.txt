cmake_minimum_required(VERSION 3.30)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


project(vet-app)

include(CTest)

add_subdirectory(src)
add_subdirectory(app)


if(BUILD_TESTING)
  add_subdirectory(tests)
endif()

