# irlz44n

Low-side / high-side power MOSFET stage documentation for **Arduino Nano** (current hardware build). Planned **ESP32 + CAN** migration remains a future concept and is not part of this wiring.

## IRLZ44N Pinout & Wiring (Arduino Nano / EN / ES / PL)

| IRLZ44N Pin | Connected to / Conectado a / Połączenie | Description (EN) | Descripción (ES) | Opis (PL) |
| :--- | :--- | :--- | :--- | :--- |
| **G (Gate)** | PC817 (PWM) pin 3 (Emitter) + **10 kΩ** pull-down to `GND_AUTO` | Logic-level gate driven via optocoupler with pull-down to car ground | Compuerta lógica controlada por optoacoplador con pull-down a masa del coche | Bramka logiczna sterowana przez transoptor + pull-down do masy auta |
| **D (Drain)** | Clutch coil return (coil side 1) + `SB650` cathode (band) | Switched negative/return path to clutch coil (verify topology) | Ruta conmutada hacia la bobina del embrague (verificar topología) | Kluczowane połączenie do cewki sprzęgła (zweryfikuj topologię) |
| **S (Source)** | `GND_AUTO` | Car / chassis ground reference | Referencia de masa del vehículo / chasis | Masa samochodu / podwozia |

## Coil & Protection / Bobina y protección / Cewka i zabezpieczenia
- **Clutch coil / Bobina / Cewka:** Switched `+12V` on the other terminal; `SB650` flyback diode wired across the coil (cathode/band to `+12V`, anode to `GND_AUTO` / switched side).
- **Load check / Prueba de carga / Test obciążenia:** Verified with automotive lamp load; stays cool when driven into full saturation by `PC817` (`+12V` gate drive).

## Safety Notes / Notas de seguridad / Uwagi bezpieczeństwa
- **EN:** Do not tie `GND_AUTO` to `GND_ARDUINO` (keep isolated DC-DC and PC817 separation). Keep `SB650` soldered close to the clutch connector and sealed with adhesive heat-shrink.
- **ES:** No unas `GND_AUTO` con `GND_ARDUINO` (mantén la separación del convertidor aislado y PC817). Suelda el diodo `SB650` cerca del conector del embrague y séllalo con termorretráctil con adhesivo.
- **PL:** Nie łącz `GND_AUTO` z `GND_ARDUINO` (zachowaj rozdział przetwornicy i PC817). Diodę `SB650` daj jak najbliżej wtyczki sprzęgła i zamknij w koszulce z klejem.
