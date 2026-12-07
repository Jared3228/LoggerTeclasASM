# Proyecto Integrador Final — Proyecto 1B: "Logger de Teclas con Autenticación por LED"

## Integrantes
- Ley Gomez Leonardo Jared — Arquitectura general, programación en ensamblador Windows x64 (`pc/main.asm`), comunicación serie y cifrado XOR.
- Ley Gomez Leonardo Jared — Firmware en Arduino Uno (`arduino/main.ino`), control por registros del ATmega328P, patrones Morse y video de demostración.
- Ramos Vazquez Francisco — Pruebas, depuración en `x64dbg`, documentación y presentación de 10 minutos.

## Descripción
Aplicación en Windows escrita en ensamblador x64 (UASM) que corre en segundo plano, captura pulsaciones mediante `GetAsyncKeyState` y alterna entre los estados de grabación y detenido al detectar `Ctrl + Shift + K`. Se comunica por UART con un Arduino Uno para indicar el estado mediante parpadeo en código Morse y, al detener la grabación, cifra el registro en memoria con XOR y lo guarda en disco.

## Estructura del repositorio
```text
/
├── pc/
│   └── main.asm           # Código en ensamblador (MASM/UASM)
├── arduino/
│   └── proyecto_final.ino # Código del Arduino (C + registros ATmega328P)
└── README.md              # Este archivo
```
## Cómo compilar y ejecutar

## PC (Windows)

1. Ajusta el puerto COM correspondiente en pc/main.asm si es distinto a \\.\COM3.
2. Ensambla y enlaza:

```
uasm64 -win64 main.asm
GoLink.exe main.obj kernel32.dll user32.dll /fo main.exe /console /entry main
main.exe
```
## Arduino
1. Abrir arduino/main.ino en el IDE de Arduino.
2. Seleccionar placa: Arduino Uno.
3. Subir.

## Declaración de IA

"Declaro que no se generó código completo con herramientas de IA; únicamente se generaron los tiempos en milisegundos para el código Morse y se recibió ayuda con las funciones del ensamblador para guardar el input del teclado. Todo el código ha sido depurado y comprendido por el equipo. Adjuntamos los prompts principales como evidencia."

## Prompts utilizados

- Prompt 1: Generar los intervalos en milisegundos para representar los patrones de código Morse de los estados de grabación y detención.
- Prompt 2: Dame las librerias que se necesitan utilizar para registrar la pulsacion de teclas y la documentación o recursos necesarios para aprender a utlizarlos.
- Prompt 3: Limpia la estructura del código, no lo cambies, solo haz que se mire más presentable.
  
## Video de demostración
https://youtu.be/kiXK9oB-P7M

## Códigos Morse

'1' Activa grabando (Morse `"REC"`: `.-. . -.-.`)
'0' Activa estado detenido (Morse `"STP"`: `... - .--.`)
