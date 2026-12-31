cmake_minimum_required(VERSION 3.20)
project(notdefteri CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(cekirdek
    src/ders_kaydi.cpp src/ders_tanimi.cpp src/karne.cpp src/not_defteri.cpp
    src/not_hesap.cpp src/odev.cpp src/ogrenci.cpp src/proje.cpp src/sinav.cpp)
target_include_directories(cekirdek PUBLIC include)
if(MSVC)
    target_compile_options(cekirdek PUBLIC /W4 /utf-8)
else()
    target_compile_options(cekirdek PUBLIC -Wall -Wextra)
endif()

add_executable(uygulama src/main.cpp)
target_link_libraries(uygulama PRIVATE cekirdek)

enable_testing()
add_executable(testler tests/testler.cpp)
target_link_libraries(testler PRIVATE cekirdek)
add_test(NAME tum_testler COMMAND testler)
