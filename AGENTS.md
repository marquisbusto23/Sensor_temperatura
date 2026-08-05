# AGENTS.md

## Proyecto

Arduino Uno (DHT11) basado en PlatformIO. Todo el firmware vive en `src/main.cpp`; no hay `.ino`. Código, README y mensajes seriales están en **español** — mantener el idioma en cambios nuevos.

## Comandos

- Build: `pio run`
- Upload a placas (requiere hardware conectado): `pio run -t upload`
- Monitor serie: `pio device monitor` (baud rate ya configurado en `platformio.ini`: `monitor_speed = 9600`; también se puede pasar `-b 9600`)
- No hay lint ni tests; la verificación es compilar con `pio run`.

## Configuración

- Target único: `board = uno`, `framework = arduino`, en `platformio.ini`.
- Librerías vía `lib_deps`: `adafruit/DHT sensor library` y `adafruit/Adafruit Unified Sensor` (no hay librerías en `lib/` propias; no editarlas dentro de `.pio/`).
- `DHT11` en pin digital `D2` (`define DHTPIN 2` en `src/main.cpp:4`).

## Gotchas

- `include/`, `lib/`, `test/` contienen solo READMEs de Plantilla; el código real está únicamente en `src/main.cpp`.
- Tuning está en constantes de `src/main.cpp`: `offsetTemperatura` (calibración manual), `intervaloLectura`, `lecturasPorPromedio`, `alpha` (filtro exponencial).
- `isnan()` en `loop()` no descarta el contador de lecturas: si el sensor retorna `nan`, esas lecturas fallidas no se acumulan — no cambiar este comportamiento sin verificar la lógica de promedio.