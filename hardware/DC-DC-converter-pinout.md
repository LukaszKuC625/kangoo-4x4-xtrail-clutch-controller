# dc-dc-supply

Isolated DC-DC converter power supply documentation for **Arduino Nano** (current hardware build). Planned **ESP32 + CAN** migration remains a future concept and is not part of this wiring.

## Power Feed & Wiring (Arduino Nano / EN / ES / PL)

| Element / Elemento / Element | Connected to / Conectado a / Połączenie | Description (EN) | Descripción (ES) | Opis (PL) |
| :--- | :--- | :--- | :--- | :--- |
| **Fuse / Fusible / Bezpiecznik** | Ignition-switched `+12V` (`ACC`/`IGN`) -> **7.5 A** fuse | Overcurrent protection on switched supply line | Protección contra sobrecorriente en la línea conmutada | Zabezpieczenie nadprądowe toru po stacyjce |
| **Converter IN+ / Entrada+** | After `7.5 A` fuse (via relay / clean tap) | Switched `+12V` input to isolated DC-DC converter | Entrada de `+12V` tras el fusible al convertidor aislado | Wejście `+12V` po stacyjce (za bezpiecznikiem `7,5 A`) |
| **Converter IN- / Entrada-** | `GND_AUTO` | Car / chassis ground on primary (input) side | Masa del coche en el lado primario (entrada) | Masa auta (`GND_AUTO`) po stronie pierwotnej |
| **Converter OUT+ / Salida+** | Arduino Nano `5V` (+ `10 kΩ` VSS pull-up) | Isolated regulated logic rail | Alimentación lógica aislada y regulada | Izolowana szyna zasilania logiki |
| **Converter OUT- / Salida-** | Arduino Nano `GND` + PC817 logic pins | Isolated logic ground (`GND_ARDUINO`) | Masa lógica aislada (`GND_ARDUINO`) | Izolowana masa logiki (`GND_ARDUINO`) |

## Safety Notes / Notas de seguridad / Uwagi bezpieczeństwa
- **EN:** Do not bridge `IN-` (`GND_AUTO`) and `OUT-` (`GND_ARDUINO`). Avoid loose relay-socket push-ins; use a proper fuse tap or soldered/heat-shrink joint.
- **ES:** No unas `IN-` (`GND_AUTO`) con `OUT-` (`GND_ARDUINO`). Evita conexiones flojas en zócalos de relé; usa derivador de fusible o unión soldada con termorretráctil.
- **PL:** Nie zwieraj `IN-` (`GND_AUTO`) z `OUT-` (`GND_ARDUINO`). Nie wciskaj przewodu „na luzie” w gniazdo przekaźnika — użyj złodziejki bezpiecznika albo pewnego lutowania z koszulką z klejem.

**You can tap into the +12V supply intended for the sunroof (if your vehicle isn't equipped with one, replace the 20A fuse in slot F22 of the fuse box with a 7.5A
fuse); additionally, you can connect the ground and the switched +12V (ignition-on power) at the red connector located behind the glove box, beneath the climate
control dials.**

**Puedes aprovechar la alimentación de +12 V destinada al techo solar (si tu vehículo no cuenta con uno, sustituye el fusible de 20 A de la ranura F22 de la caja 
de fusibles por uno de 7,5 A); además, puedes conectar la toma de tierra y la alimentación de +12 V bajo contacto (que se activa al encender el vehículo) en el 
conector rojo situado detrás de la guantera, debajo de los mandos del climatizador.**

**+12V można wziąć z zasilania odsuwanym dachem (jeśli nie masz tej opcji wyposażenia, zmieniamy bezpiecznik w skrzynce bezpieczników F22 z 20A na 7,5A) z 
czerwonej wtyczki za schowkiem pod pokrętłami nawiewu, można podłączyć masę i +12V po stacyjce.**
