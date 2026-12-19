### Lista potrzebnych części (BOM)

**Status rozwojowy:** Wersja bazowa oparta na Arduino Nano (bez wyświetlacza). W planach / w toku jest wersja na **ESP32** (z myślą o rozbudowie, m.in. o magistralę CAN).

### Sterowanie i logika
- **Mikrokontroler:** 1x Arduino Nano V3 *(docelowo w planach: ESP32)*
- **Przyciski:** przełącznik/przyciski sterowania napędem **Nissan X-Trail T30 (przedlift)**
- **Separacja galwaniczna:** 2x transoptor **PC817**
- **Rezystory:** **1x220Ω** 1x **2,2 kΩ**, 2x **10 kΩ** *(do doprecyzowania na schemacie: rezystory ograniczające prąd LED w PC817 oraz podciągające/rozładowujące bramkę MOSFET-a)*

### Stopień wykonawczy i ochrona
- **Klucz mocy** tranzystor MOSFET logic-level **IRLZ44N** (lub inny dobrany pod prąd cewki i napięcie sterowania)
- **Dioda flyback (zabezpieczenie cewki sprzęgła):** **SB560** lub zamienniki:
  - **Szybkie / Schottky (do PWM):** `SR560`, `MBR10100`, `1N5822` (tylko na niskie napięcia/testy, lepiej wyższe napięcie wsteczne), `SS34` / `SS54` (zależnie od prądu i chłodzenia)
  - **Ultraszybkie / klasyczne (awaryjnie):** `UF5404` / `UF5408`, `FR604` (uwaga na czas przełączania przy wyższym PWM)
- **Zabezpieczenie nadprądowe:** 1x bezpiecznik **UNI 7,5 A** na zasilaniu układu/cewki

### Zasilanie
- **Przetwornica step-down:** przetwornica izolowana DC-DC (12–14,4 V → 5 V) lub **LM2596** (z uwzględnieniem odseparowania mas, jeśli nie jest izolowana)

### Mechanika i wiązka
- **Sprzęgło / dyferencjał:** hybrydowy tylny dyferencjał (obudowa i sprzęgło elektromagnetyczne **Nissan X-Trail T30** + przekładnia **Renault Kangoo 4x4**)
- **Wiązka:** przewody samochodowe dobrane prądowo, złącza hermetyczne, koszulki termokurczliwe, czarne opaski kablowe odporne na UV
