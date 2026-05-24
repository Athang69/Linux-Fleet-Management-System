cmake_minimum_required(VERSION 3.20)
project(fleet-agent CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Ensure threads are available
set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

find_package(OpenSSL REQUIRED)
find_package(CURL REQUIRED)

file(GLOB SRC_FILES "src/*.cc")

add_executable(${PROJECT_NAME} ${SRC_FILES})

# Static linking for easier deployment
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static-libgcc -static-libstdc++")

target_link_libraries(${PROJECT_NAME} PRIVATE
    Threads::Threads
    OpenSSL::SSL
    OpenSSL::Crypto
    ${CURL_LIBRARIES}
)

target_include_directories(${PROJECT_NAME} PRIVATE
    src
)
