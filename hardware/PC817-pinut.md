# pin-pc817

Galvanic isolation pinout for **Arduino Nano** (current hardware build). Planned **ESP32 + CAN** migration remains a future concept and is not part of this wiring.

## PC817 Optocoupler Pinout (Arduino Nano / EN / ES / PL)

| PC817 Pin | Side / Lado / Strona | Wiring & Resistor / Conexión y resistencia / Połączenie i rezystor | Description (EN) | Descripción (ES) | Opis (PL) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **PWM — 1 (Anode)** | Logic (Nano) | `D9 (PWM)` -> **220 Ω** -> Pin 1 | PWM signal from Arduino Nano driving IR LED | Señal PWM desde Arduino Nano hacia el LED IR | Sygnał PWM z Arduino Nano na diodę IR |
| **PWM — 2 (Cathode)** | Logic (Nano) | `GND_ARDUINO` | Isolated logic ground | Masa lógica aislada | Izolowana masa logiki |
| **PWM — 3 (Emitter)** | Power (12V) | `IRLZ44N` Gate + **10 kΩ** pull-down to `GND_AUTO` | MOSFET gate drive & pull-down to car GND | Salida a compuerta MOSFET y pull-down a masa del coche | Wyjście na bramkę MOSFET + pull-down do masy auta |
| **PWM — 4 (Collector)** | Power (12V) | `+12V` (switched clutch supply) | +12V supply for MOSFET gate switching | Alimentación +12V para conmutar la compuerta del MOSFET | Zasilanie +12V do wysterowania bramki MOSFET |
| **VSS — 1 (Anode)** | Power (12V) | VSS pulse (12V) -> **1–2.2 kΩ** -> Pin 1 | Speed sensor 12V pulse via current-limiting resistor | Pulso VSS de 12V vía resistencia limitadora | Impuls VSS (12V) przez rezystor ograniczający |
| **VSS — 2 (Cathode)** | Power (12V) | `GND_AUTO` | Car / chassis ground | Masa del vehículo / chasis | Masa samochodu / podwozia |
| **VSS — 3 (Emitter)** | Logic (Nano) | `GND_ARDUINO` | Isolated logic ground | Masa lógica aislada | Izolowana masa logiki |
| **VSS — 4 (Collector)** | Logic (Nano) | `D2 (INT0)` + **10 kΩ** pull-up to `+5V` | Speed pulse output to Nano interrupt (5V logic) | Salida de pulsos a interrupción de Nano (lógica 5V) | Wyjście impulsów na przerwanie Nano (logika 5V) |

## VSS Pin 
licznik 2003-2005 wtyczka czerwona pin-13 po 2006 roku wtyczka zielona pin-14
Instrumental panel 2003–2005: red connector, pin 13; from 2006 onwards: green connector, pin 14.
Cuadro de instrumentos 2003–2005: conector rojo, pin 13; a partir de 2006: conector verde, pin 14.

## Safety Notes / Notas de seguridad / Uwagi bezpieczeństwa
- **EN:** Keep `GND_ARDUINO` and `GND_AUTO` separated across the isolated DC-DC converter and PC817 channels. Fit `SB650` flyback diode across the clutch coil (band to `+12V`, anode to `GND_AUTO`).
- **ES:** Mantén `GND_ARDUINO` y `GND_AUTO` separadas entre el convertidor DC-DC aislado y los canales PC817. Coloca el diodo `SB650` en paralelo a la bobina (banda a `+12V`, ánodo a `GND_AUTO`).
- **PL:** Nie łącz `GND_ARDUINO` z `GND_AUTO` (rozdział przez przetwornicę izolowaną i PC817). Diodę `SB650` daj równolegle przy cewce sprzęgła (pasek do `+12V`, anoda do `GND_AUTO`).
