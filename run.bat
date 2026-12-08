@echo off

g++ -std=c++17 app/main.cpp ^
src/algorithms/BFS.cpp ^
src/algorithms/Dijkstra.cpp ^
src/algorithms/AStar.cpp ^
src/benchmark/Benchmark.cpp ^
src/utils/CSVLoader.cpp ^
src/utils/Haversine.cpp ^
src/utils/DataGenerator.cpp ^
-o FlightRouter.exe

if %errorlevel% neq 0 exit /b

FlightRouter.exe