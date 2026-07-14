# ESP32 Learning Journey

Aprendizaje de ESP32-S3 con ESP-IDF oficial, desde cero y entendiendo cada pieza.
Objetivo final: diseñar sistemas completos de automatización y domótica sobre Linux.

## Hardware y entorno

- ESP32-S3-WROOM-1-N16R8 (16MB flash, 8MB PSRAM)
- Freenove Breakout Board (LED de estado por GPIO, puente USB-serie CH343)
- Fedora Linux, zsh, VS Code + nvim
- ESP-IDF v6.0.2 (instalación manual: git clone + install.sh, sin EIM ni extensiones)

## Metodología

- Cada proyecto introduce exactamente un concepto nuevo.
- Los dispositivos concretos (sensores, relés, pantallas) no son proyectos:
  son ejercicios dentro del concepto que ilustran.
- Nada se ejecuta sin entender qué hace, qué se espera y cómo verificarlo.
- FreeRTOS se aprende en dosis, donde se necesita, no como tema aislado.
- sdkconfig se versiona (decisiones); build/ se ignora (derivados).

## Progresión

| # | Proyecto | Concepto | Ejercicios asociados |
|---|----------|----------|----------------------|
| 00 | environment | Instalación y anatomía de ESP-IDF | auditoría, toolchains, menuconfig |
| 01 | blink | Proyecto mínimo, GPIO out, build/flash/monitor | serpiente de LEDs |
| 02 | gpio_input | GPIO in, pull-up/down, botones | botón + LED |
| 03 | freertos_tasks | Tareas, vTaskDelay, prioridades | dos tareas parpadeando |
| 04 | pwm | LEDC, brillo, frecuencia | fade, respiración |
| 05 | adc | Lectura analógica | potenciómetro |
| 06 | uart | Comunicación serie | eco, protocolo simple |
| 07 | i2c | Bus I²C | BME280, OLED |
| 08 | spi | Bus SPI | tarjeta SD |
| 09 | partitions | Tabla de particiones custom (los 15MB pendientes) | — |
| 10 | nvs | Almacenamiento clave-valor persistente | contador de arranques |
| 11 | filesystem | SPIFFS/LittleFS | logs en flash |
| 12 | wifi_station | Conexión WiFi, eventos | — |
| 13 | freertos_queues | Colas y eventos entre tareas | sensor → red |
| 14 | mqtt | Cliente MQTT (publish/subscribe) | broker local |
| 15 | home_assistant | Integración con HA vía MQTT discovery | primer dispositivo domótico |
| 16 | http_client | Peticiones HTTP, APIs externas | — |
| 17 | json | Parseo y generación (cJSON) | — |
| 18 | http_server | Servidor web en el chip | panel de control |
| 19 | ota | Actualización por red | — |
| 20 | deep_sleep | Bajo consumo, wakeup sources | sensor a pilas |
| 21 | ble | Bluetooth LE básico | — |
| 22 | final_node | Nodo IoT completo integrando todo | — |

Opcionales fuera de secuencia: cámara, ESPHome, componentes propios.

## Estructura

- `NN_nombre/` — un proyecto ESP-IDF autocontenido por concepto
- `docs/` — notas técnicas transversales
- `journal/` — diario de aprendizaje (qué, errores, pendientes)
- `datasheets/`, `diagrams/`, `scripts/` — material de apoyo

## Filosofía

No memorizar comandos. Entender el sistema.
Verificar siempre; no suponer nunca.
Los errores se documentan: son la parte que enseña.
