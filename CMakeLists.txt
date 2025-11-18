cmake_minimum_required(VERSION 3.20)
project(SimuladorJardim)

# Define a versão do C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Ativa todos os warnings (bom para a defesa)
if (MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# Ficheiros fonte do projeto
set(SOURCE_FILES
        main.cpp
        GestorComandos.cpp
        Jardim.cpp
        Jardineiro.cpp
        Ferramenta.cpp
        Planta.cpp)
# Cria o executável
add_executable(${PROJECT_NAME} ${SOURCE_FILES})

# Inclui os headers para o compilador encontrar
target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)
