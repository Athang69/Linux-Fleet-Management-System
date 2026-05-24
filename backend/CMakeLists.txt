cmake_minimum_required(VERSION 3.20)
project(fleet-backend CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Drogon REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(PostgreSQL REQUIRED)

file(GLOB_RECURSE SRC_FILES
    "src/*.cc"
    "src/*.h"
)

add_executable(${PROJECT_NAME} ${SRC_FILES})

target_link_libraries(${PROJECT_NAME} PRIVATE
    Drogon::Drogon
    OpenSSL::SSL
    OpenSSL::Crypto
    PostgreSQL::PostgreSQL
)

target_include_directories(${PROJECT_NAME} PRIVATE
    src
    ${PostgreSQL_INCLUDE_DIRS}
)
