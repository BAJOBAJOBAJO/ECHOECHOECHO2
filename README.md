# EchoEchoEcho

Delay estéreo inspirado en la función de Echoboy: tiempo, realimentación, mezcla, tono y saturación dentro del bucle.

Formatos: VST3 (Windows y macOS: Ableton, FL Studio, etc.) y AU (macOS: Logic Pro).

## Parámetros

| Parámetro | Rango | Función |
|---|---|---|
| Time | 1 – 2000 ms | Tiempo de retardo |
| Feedback | 0 – 95 % | Cantidad de repeticiones |
| Mix | 0 – 100 % | Señal seca / húmeda |
| Tone | 300 Hz – 18 kHz | Filtro paso bajo en las repeticiones |
| Drive | 0 – 100 % | Saturación en las repeticiones |

## Compilar en GitHub

1. Crea un repositorio nuevo en GitHub y sube el contenido de esta carpeta.
2. Ve a la pestaña **Actions**. Se compilan Windows y macOS automáticamente.
3. Entra en la ejecución terminada y descarga los artefactos `EchoEchoEcho-windows-latest` y `EchoEchoEcho-macos-latest`.

## Instalar

- **Windows:** copia `EchoEchoEcho.vst3` en `C:\Program Files\Common Files\VST3\`.
- **macOS VST3:** `~/Library/Audio/Plug-Ins/VST3/`.
- **macOS AU (Logic):** `~/Library/Audio/Plug-Ins/Components/`.

En macOS, si el sistema bloquea el plugin por no estar firmado, ábrelo desde Ajustes del Sistema > Privacidad y seguridad.

## Compilar en local (opcional)

Requiere CMake 3.22+ y un compilador (Visual Studio en Windows, Xcode en macOS).

```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```
