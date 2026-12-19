# awd-switch-t30

Wiring notes for the pre-facelift **Nissan X-Trail T30** AWD mode selector (`2WD / AUTO / LOCK`) connected to **Arduino Nano** (current hardware build; **ESP32 + CAN** remains a future concept).

## Selector Wiring (EN / ES / PL)

| Wire / Cable / Przewód | Connected to / Conectado a / Połączenie | Description (EN) | Descripción (ES) | Opis (PL) |
| :--- | :--- | :--- | :--- | :--- |
| **Black / Negro / Czarny** | `GND_ARDUINO` (Arduino Nano `GND`) | Common logic ground for selector switches | Masa común lógica para el selector | Wspólna masa logiczna przełącznika (z przetwornicy izolowanej) |
| **Blue / Azul / Niebieski** | `D5` or `D6` (`INPUT_PULLUP` — verify in sketch) | Mode line A/B (confirm exact assignment in `.ino` before commit) | Línea A/B de modo (confirmar asignación exacta en el `.ino`) | Linia trybu A/B (do potwierdzenia w kodzie `.ino`, zamiennie z brązowym) |
| **Brown / Marrón / Brązowy** | `D6` or `D5` (`INPUT_PULLUP` — verify in sketch) | Mode line B/A (confirm exact assignment in `.ino` before commit) | Línea B/A de modo (confirmar asignación exacta en el `.ino`) | Linia trybu B/A (do potwierdzenia w kodzie `.ino`, zamiennie z niebieskim) |
| **Red / Rojo / Czerwony** | Isolated DC-DC `+5V` (via series resistor if LEDs replaced) | Button illumination feed (after LED swap to 5V-compatible diodes) | Alimentación de iluminación (tras cambiar LED a 5V) | Zasilanie podświetlenia przycisków (po wymianie diod na 5V) |

## Notes & Checks / Notas y comprobaciones / Uwagi i pomiary
- **EN:** Blue vs. brown mapping on `D5`/`D6` is still unverified in this note — read raw pin states in Serial Monitor for `2WD`, `AUTO`, and `LOCK`, then lock one truth table. Check LED current draw on the isolated `+5V` rail (do not overload the DC-DC converter).
- **ES:** El mapeo azul/marrón en `D5`/`D6` aún no está fijado — lee los estados en el Monitor Serie para `2WD`, `AUTO` y `LOCK` y fija una sola tabla. Revisa el consumo de los LED en `+5V` aislado.
- **PL:** Zamiana niebieskiego i brązowego na `D5`/`D6` wymaga potwierdzenia w kodzie — spisz odczyty z Serial Monitora dla `2WD`, `AUTO` i `LOCK`, a potem ujednolić w tabeli bitów. Jeśli w przyciskach są zwykłe diody LED (nie gotowe moduły na 5V), dodaj rezystor szeregowy, żeby nie przeciążyć szyny `+5V` przetwornicy.
