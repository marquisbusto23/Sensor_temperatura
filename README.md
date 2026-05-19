# Sensor de Temperatura y Humedad con DHT11

Proyecto Arduino basado en PlatformIO para leer temperatura y humedad con un sensor DHT11 y mostrar resultados promediados en el monitor serie.

## Descripción

Este proyecto utiliza un Arduino Uno y un sensor DHT11 para:
- leer temperatura en grados Celsius
- leer humedad relativa en porcentaje
- calcular un promedio de varias lecturas para mejorar la estabilidad
- aplicar un filtro exponencial para suavizar las variaciones
- mostrar el valor promedio en el monitor serie cada minuto

## Hardware requerido

- Arduino Uno
- Sensor DHT11
- Resistencias según el módulo del sensor (normalmente 10 kΩ entre VCC y DATA)
- Cableado para conexión al Arduino

## Conexiones

- `VCC` del DHT11 -> `5V` del Arduino
- `GND` del DHT11 -> `GND` del Arduino
- `DATA` del DHT11 -> pin digital `D2` del Arduino

## Software y librerías

Este proyecto está configurado con PlatformIO y usa las siguientes librerías:
- `adafruit/DHT sensor library`
- `adafruit/Adafruit Unified Sensor`

## Archivo principal

- `src/main.cpp`

Contiene la lógica de lectura del sensor, calibración manual, acumulación de lecturas, promedio y filtro exponencial.

## Funcionamiento

1. Inicia el monitor serie a `9600` baudios.
2. Lee temperatura y humedad del DHT11 cada `20 segundos`.
3. Suma tres lecturas consecutivas para obtener un promedio de un minuto.
4. Aplica un filtro exponencial para suavizar los resultados.
5. Muestra la temperatura y humedad calculadas en el monitor serie.

## Parámetros configurables

En `src/main.cpp` se pueden ajustar:
- `offsetTemperatura`: corrección manual de la temperatura para calibración con un termómetro real.
- `intervaloLectura`: tiempo entre lecturas del sensor en milisegundos.
- `lecturasPorPromedio`: número de lecturas usadas para calcular el promedio.
- `alpha`: factor del filtro exponencial (0.0 = muy suave, 1.0 = sin filtro).

## Plataforma de compilación

La configuración de PlatformIO se encuentra en `platformio.ini`:

- `board = uno`
- `framework = arduino`
- `monitor_speed = 9600`

## Uso

1. Abre el proyecto en VS Code con PlatformIO.
2. Conecta el Arduino Uno al equipo.
3. Compila y sube el firmware con PlatformIO.
4. Abre el monitor serie a `9600` baudios.
5. Observa las lecturas de temperatura y humedad cada minuto.

## Notas

- El sensor DHT11 es económico y sencillo, pero tiene menor precisión comparado con otros sensores como DHT22 o SHT31.
- Ajusta el `offsetTemperatura` si necesitas una calibración fina.
- Si el sensor devuelve `nan`, revisa la conexión y el cableado.
