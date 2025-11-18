@echo off
echo ==========================================
echo   COMPILADOR DO SIMULADOR DE JARDIM
echo ==========================================
echo.

echo Compilando com g++...
g++ -std=c++17 -Wall -Wextra -pedantic -o jardim.exe main.cpp GestorComandos.cpp Jardim.cpp Jardineiro.cpp Ferramenta.cpp Planta.cpp

if %errorlevel% == 0 (
    echo.
    echo ==========================================
    echo   COMPILACAO CONCLUIDA COM SUCESSO!
    echo ==========================================
    echo.
    echo Execute: jardim.exe
    echo.
) else (
    echo.
    echo ==========================================
    echo   ERRO NA COMPILACAO!
    echo ==========================================
    echo.
)

pause
