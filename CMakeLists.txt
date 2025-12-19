cmake_minimum_required(VERSION 3.10)
project(GoodsCatalog VERSION 1.0)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Исходные файлы
set(SOURCES
    src/main.cpp
    src/file_reader.cpp
    src/filter.cpp
    src/sort.cpp
)

# Исполняемый файл
add_executable(goods_catalog ${SOURCES})

# Подключение директорий
target_include_directories(goods_catalog PRIVATE include)

# Настройки компиляции
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(goods_catalog PRIVATE -g -O0 -Wall -Wextra)
else()
    target_compile_options(goods_catalog PRIVATE -O2)
endif()

# Копирование данных
configure_file(data/products.txt ${CMAKE_CURRENT_BINARY_DIR}/products.txt COPYONLY)
