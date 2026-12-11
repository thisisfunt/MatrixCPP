# MatrixCPP
Build on windows:
`g++ -std=c++17 -Wall -Wextra -pedantic main.cpp AppManager.cpp Console.cpp Line.cpp Explosion.cpp Symbol.cpp -o matrix.exe`

Запуск в PowerShell: `.\matrix.exe <частота> <скорость> <длина> <Y|N> <вероятность> <мин. радиус> <макс. радиус>`.

Например: `.\matrix.exe 3 23 8 Y 100 1 4`.