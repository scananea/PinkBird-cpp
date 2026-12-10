cmake_minimum_required(VERSION 3.10)
project(FlapBird CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# caminho do OpenCV instalado pelo MSYS2
set(OpenCV_DIR "C:/msys64/mingw64/lib/cmake/opencv5")

find_package(OpenCV REQUIRED)

add_executable(FlapBird main.cpp)
target_include_directories(FlapBird PRIVATE ${CMAKE_SOURCE_DIR} ${OpenCV_INCLUDE_DIRS})
target_link_libraries(FlapBird PRIVATE ${OpenCV_LIBS})

# biblioteca do Windows pra tocar os sons
if (WIN32)
    target_link_libraries(FlapBird PRIVATE winmm)
endif()
