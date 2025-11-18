@echo off
echo ==========================================
echo   TESTADOR DO SIMULADOR DE JARDIM
echo ==========================================
echo.

if not exist jardim.exe (
    echo ERRO: jardim.exe nao encontrado!
    echo Execute primeiro: compilar.bat
    echo.
    pause
    exit /b 1
)

echo Teste 1: Comandos basicos
echo --------------------------
echo jardim 5 5 > teste_auto.txt
echo entra cc >> teste_auto.txt
echo planta cc c >> teste_auto.txt
echo lplantas >> teste_auto.txt
echo fim >> teste_auto.txt

jardim.exe < teste_auto.txt

echo.
echo ==========================================
echo   TESTES CONCLUIDOS
echo ==========================================
echo.

del teste_auto.txt

pause
