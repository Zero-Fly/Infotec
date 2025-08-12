# IPv4-чат
![C++](https://img.shields.io/badge/C++-11-blue.svg)
![CMake](https://img.shields.io/badge/CMake-3.10+-brightgreen.svg)
![Ubuntu](https://img.shields.io/badge/Tested%20on-Ubuntu%2025.04-orange.svg)

Простое консольное приложение для обмена сообщениями по IPv4-адресу.
Язык программирования C++, система сборки cmake.
### Сборка
```bash
chmod +x build.sh  # Даем права на выполнение
./build.sh         # Собирает проект через CMake
```
Собранный бинарный файл появится в папке `build/`.
### Запуск
```bash
./build/chat -i <IPv4 address> -p <port>
```
Программа была создана и протестирована на Ubuntu 25.04.



