@echo off
REM Build and run. Uses g++ from PATH, or the one inside Dev-C++.
REM -std=c++17 is required: the program uses std::move, std::to_string and override.
setlocal
set "OUT=main.exe"

where g++ >nul 2>nul
if errorlevel 1 goto try_devcpp
set "GXX=g++"
goto build

:try_devcpp
if exist "C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\g++.exe" (
    set "GXX=C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\g++.exe"
) else if exist "C:\Program Files\Dev-Cpp\MinGW64\bin\g++.exe" (
    set "GXX=C:\Program Files\Dev-Cpp\MinGW64\bin\g++.exe"
) else (
    echo [ERROR] g++ was not found. Install Dev-C++ or MinGW.
    pause
    exit /b 1
)

:build
echo Compiling main.cpp ...
"%GXX%" -std=c++17 -Wall -Wextra -static -o %OUT% main.cpp
if errorlevel 1 (
    echo [ERROR] Build failed. Read the messages above.
    pause
    exit /b 1
)

echo.
%OUT%
echo.
pause
endlocal
