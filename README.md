# Сборка и запуск проводились в macos
1. `cmake -S . -B build -DCMAKE_PREFIX_PATH="$HOME/Qt/6.8.3/macos"`
2. `cmake --build build`
3. `./build/travel-analyzer`

# Запуск
`./build/travel-analyzer <inputfile> <outputfile>`
- запуск также возмен без аргументов командной строки, тогда файл `log.csv` должен быть расположен в корне проекта.
