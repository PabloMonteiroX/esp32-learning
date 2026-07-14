# 99_lab

Laboratorio de aprendizaje para ESP32 utilizando ESP-IDF.

## Objetivo

Crear un laboratorio modular donde desarrollar y probar de forma progresiva las principales funcionalidades del ESP32.

## Requisitos

- ESP-IDF
- ESP32-S3
- CMake
- Ninja
- Python 3

## Compilación

```bash
idf.py build
Flasheo
idf.py flash
Monitor serie
idf.py monitor
Estructura
main/
├── common/
├── labs/
├── menu/
├── system/
├── utils/
└── main.c
Estado

✅ Infraestructura base completada.

Licencia

MIT
