## Arduino Nano Pinout / Asignación de pines / Rozpiska pinów

| Arduino Nano Pin | Connected to / Conectado a / Połączenie | Description (EN) | Descripción (ES) | Opis (PL) |
| :--- | :--- | :--- | :--- | :--- |
| **5V** | Isolated DC-DC (+5V) & PC817 VSS pull-up (`10 kΩ`) | Regulated isolated +5V logic supply | Alimentación lógica aislada de +5V | Izolowane zasilanie logiki +5V |
| **GND** | Isolated DC-DC (GND), PC817 PWM pin 2, PC817 VSS pin 3 | Isolated logic ground (`GND_ARDUINO`, separate from car chassis!) | Masa lógica aislada (`GND_ARDUINO`, ¡separada del chasis!) | Izolowana masa logiki (`GND_ARDUINO`, oddzielona od masy auta!) |
| **D2 (INT0)** | PC817 (VSS) pin 4 (Collector) + `10 kΩ` pull-up to `+5V` | Vehicle speed sensor (VSS) pulse input (falling edge interrupt) | Entrada de pulsos de velocidad VSS (interrupción por flanco de bajada) | Wejście impulsów prędkości VSS (przerwanie, zbocze opadające) |
| **D3** | Secondary Arduino Nano (`D8`) | Mode output bit 0 (`BIT0`) for display/cluster controller | Bit 0 de salida de modo (`BIT0`) para controlador de pantalla | Wyjście bitu 0 trybu (`BIT0`) do drugiego Arduino (licznik/ekran) |
| **D4** | Secondary Arduino Nano (`D9`) | Mode output bit 1 (`BIT1`) for display/cluster controller | Bit 1 de salida de modo (`BIT1`) para controlador de pantalla | Wyjście bitu 1 trybu (`BIT1`) do drugiego Arduino (licznik/ekran) |
| **D5** | Nissan X-Trail AWD switch (Pin 2 / Line A) | Drive mode switch input A (`INPUT_PULLUP`) | Entrada A del selector de modo 4x4 (`INPUT_PULLUP`) | Wejście A przełącznika trybów Nissana (`INPUT_PULLUP`) |
| **D6** | Nissan X-Trail AWD switch (Pin 3 / Line B) | Drive mode switch input B (`INPUT_PULLUP`) | Entrada B del selector de modo 4x4 (`INPUT_PULLUP`) | Wejście B przełącznika trybów Nissana (`INPUT_PULLUP`) |
| **D9 (PWM)** | `220 Ω` → PC817 (PWM) pin 1 (Anode) | PWM output driving the optocoupler and `IRLZ44N` MOSFET gate | Salida PWM que controla el optoacoplador y el MOSFET `IRLZ44N` | Wyjście PWM sterujące transoptorem i bramką MOSFET-a `IRLZ44N` |

### Mode Bit Table / Tabla de bits de modo / Tabela bitów trybów (`D3` / `D4`)

| Mode / Modo / Tryb | `D5` (Line A) | `D6` (Line B) | `D3` (`BIT0`) | `D4` (`BIT1`) |
| :--- | :---: | :---: | :---: | :---: |
| **2WD** | `HIGH` | `LOW` | `LOW` | `LOW` |
| **AUTO** | `LOW` | `LOW` | `HIGH` | `LOW` |
| **LOCK** | `LOW` | `HIGH` | `HIGH` | `HIGH` |


I recommend using an isolated converter to separate the vehicle's power and ground from the Arduino. 
**In memory of four fallen Arduino Nanos.**

Recomiendo utilizar un convertidor aislado para separar la alimentación y la conexión a tierra del vehículo de las del Arduino. 
**En memoria de cuatro Arduino Nano caídos.**

Zalecam użycie przetwornicy izolowanej i odseparowanie prądu i masy z auta od Arduino.
**Ku pamięci czterech poległych arduino nano**
