cmake_minimum_required(VERSION 3.10)

project(FatalKombat1v1)

# Define o padrão C++ 
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Encontra todos os arquivos .cpp na pasta src/
file(GLOB SOURCES "src/*.cpp")

# Diz ao CMake para criar um executável chamado "fatalkombat"
# a partir de todos os arquivos .cpp encontrados
add_executable(fatalkombat ${SOURCES})

# fazer o compilador procurar arquivos .h na pasta "include/"
target_include_directories(fatalkombat PUBLIC include)