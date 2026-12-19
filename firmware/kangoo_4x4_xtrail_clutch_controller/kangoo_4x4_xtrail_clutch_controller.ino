// Definicje pinów wejściowych (Przełącznik Nissana)
// Input pin definitions (Nissan switch)
// Definiciones de los pines de entrada (interruptor Nissan)
const int PIN_BTN_LINE_A = 5; // Pin 2 wtyczki przełącznika | Switch plug pin 2 | Pin 2 del conector del interruptor
const int PIN_BTN_LINE_B = 6; // Pin 3 wtyczki przełącznika | Switch plug pin 3 | Pin 3 del conector del interruptor

// Definicje pinów wyjściowych do komunikacji z drugim Arduino (Licznik/Radio)
// Output pin definitions for communication with another Arduino (Instrument panel/Radio)
// Definiciones de pines de salida para la comunicación con otro Arduino (cuadro/radio)
const int PIN_OUT_BIT0 = 3;   // Łączysz z pinem D8 drugiego Arduino | Connect to D8 of second Arduino | Conectar al pin D8 del segundo Arduino
const int PIN_OUT_BIT1 = 4;   // Łączysz z pinem D9 drugiego Arduino | Connect to D9 of second Arduino | Conectar al pin D9 del segundo Arduino

// Pin sterujący tranzystorem MOSFET (Sprzęgło)
// MOSFET control pin (Clutch)
// Pin de control del MOSFET (embrague)
const int PIN_PWM = 9;        // Wyjście na bramkę MOSFET-a | MOSFET gate output | Salida a la puerta del MOSFET
const int PIN_SPEED = 2;      // Wejście sygnału prędkości (musi być D2 dla przerwania INT0) | Speed input (must be D2 for INT0) | Entrada de velocidad (debe ser D2 para INT0)

// Definicje trybów
// Mode definitions
// Definiciones de modos
const int MODE_2WD = 0;
const int MODE_AUTO = 1;
const int MODE_LOCK = 2;

// Zmienne do pomiaru prędkości (Interrupt)
// Speed measurement variables (Interrupt)
// Variables de medición de velocidad (interrupción)
volatile unsigned long lastImpulseTime = 0;
volatile unsigned long impulseInterval = 0;
volatile bool newImpulseReceived = false;

// Zmienne logiczne prędkości
// Speed logic variables
// Variables lógicas de velocidad
float currentSpeed = 0.0;
float previousSpeed = 0.0;
unsigned long lastSpeedUpdateTime = 0;

int currentMode = -1; // -1 wymusi odświeżenie stanów na starcie | -1 forces state refresh on startup | -1 fuerza actualizar estados al inicio
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

int pwmValue = 0; // Zadeklarowana zmienna do sterowania wypełnieniem PWM | PWM duty cycle variable | Variable para el ciclo de trabajo PWM

// --- FUNKCJA OBSŁUGI PRZERWANIA (SPEED SENSOR) ---
// --- INTERRUPT SERVICE ROUTINE (SPEED SENSOR) ---
// --- RUTINA DE INTERRUPCIÓN (SENSOR DE VELOCIDAD) ---
void speedPulseISR() {
  unsigned long currentTime = micros();
  unsigned long interval = currentTime - lastImpulseTime;
  
  // Prosty filtr drgań styków dla czujnika (deglitcher) - ignoruj impulsy szybsze niż dla 200 km/h
  // Simple deglitch filter - ignore pulses faster than ~200 km/h
  // Filtro antirrebote simple - ignora pulsos más rápidos que ~200 km/h
  if (interval > 2500) { 
    impulseInterval = interval;
    lastImpulseTime = currentTime;
    newImpulseReceived = true;
  }
}

void setup() {
  Serial.begin(115200);
  
  // Konfiguracja wejść z wewnętrznym podciąganiem
  // Configure inputs with internal pull-up
  // Configurar entradas con pull-up interno
  pinMode(PIN_BTN_LINE_A, INPUT_PULLUP);
  pinMode(PIN_BTN_LINE_B, INPUT_PULLUP);
  
  // Konfiguracja pinu prędkości jako wejście
  // Configure speed pin as input
  // Configurar pin de velocidad como entrada
  pinMode(PIN_SPEED, INPUT);
  // Podpięcie przerwania na pinie D2 (FALLING - reaguje na zbocze opadające)
  // Attach interrupt on D2 (FALLING edge)
  // Adjuntar interrupción en D2 (flanco descendente / FALLING)
  attachInterrupt(digitalPinToInterrupt(PIN_SPEED), speedPulseISR, FALLING);
  
  // Konfiguracja wyjść komunikacyjnych
  // Configure communication outputs
  // Configurar salidas de comunicación
  pinMode(PIN_OUT_BIT0, OUTPUT);
  pinMode(PIN_OUT_BIT1, OUTPUT);
  
  // Bezpieczny stan początkowy komunikacji (Domyślnie 2WD: LOW, LOW)
  // Safe initial communication state (Default 2WD: LOW, LOW)
  // Estado inicial seguro de comunicación (por defecto 2WD: LOW, LOW)
  digitalWrite(PIN_OUT_BIT0, LOW);
  digitalWrite(PIN_OUT_BIT1, LOW);
  
  // Konfiguracja pinu MOSFET
  // Configure MOSFET pin
  // Configurar pin del MOSFET
  pinMode(PIN_PWM, OUTPUT);
  analogWrite(PIN_PWM, 255); // Wyłączone sprzęgło na starcie | Clutch off at startup | Embrague apagado al inicio
}

void loop() {
  unsigned long currentMillis = millis();

  // ==========================================
  // 1. OBLICZANIE AKTUALNEJ PRĘDKOŚCI CO OBIEG
  // 1. CURRENT SPEED CALCULATION PER REVOLUTION
  // 1. CÁLCULO DE VELOCIDAD ACTUAL POR VUELTA
  // ==========================================
  if (newImpulseReceived) {
    noInterrupts();
    unsigned long interval = impulseInterval;
    newImpulseReceived = false;
    interrupts();
    
    // Zapamiętaj poprzednią prędkość przed obliczeniem nowej
    // Save previous speed before calculating new one
    // Guardar velocidad anterior antes de calcular la nueva
    previousSpeed = currentSpeed;
    
    // Przelicznik dopasowany do Twojego licznika (skoryguj wartość 750000.0 w razie potrzeby)
    // Scale factor matched to your gauge (adjust 750000.0 if needed)
    // Factor ajustado a tu marcador (ajusta 750000.0 si hace falta)
    currentSpeed = 750000.0 / interval; 
    lastSpeedUpdateTime = currentMillis;
  } 
  else if (currentMillis - lastSpeedUpdateTime > 500) {
    previousSpeed = currentSpeed;
    currentSpeed = 0.0; // Auto stoi w miejscu | Car is stationary | El coche está parado
  }
  // ==========================================
  // 2. ODCZYT PRZYCISKÓW I KOMUNIKACJA (D3/D4)
  // 2. BUTTON READOUT AND COMMUNICATION (D3/D4)
  // 2. LECTURA DE BOTONES Y COMUNICACIÓN (D3/D4)
  // ==========================================
  int stateA = digitalRead(PIN_BTN_LINE_A);
  int stateB = digitalRead(PIN_BTN_LINE_B);
  int detectedMode = currentMode; 

  if (stateA == LOW && stateB == HIGH) {
    detectedMode = MODE_LOCK;
  } 
  else if (stateA == LOW && stateB == LOW) {
    detectedMode = MODE_AUTO;
  } 
  else if (stateA == HIGH && stateB == LOW) {
    detectedMode = MODE_2WD;
  }

  // Debouncing przycisków
  // Button debouncing
  // Antirrebote de botones
  static int lastDetectedMode = -1;
  if (detectedMode != lastDetectedMode) {
    lastDebounceTime = currentMillis;
    lastDetectedMode = detectedMode;
  }

  if ((currentMillis - lastDebounceTime) > debounceDelay) {
    if (detectedMode != currentMode) {
      currentMode = detectedMode;
      
      // Natychmiast poinformuj drugie Arduino o zmianie trybu na pinach D3 i D4
      // Immediately notify second Arduino of mode change on D3 and D4
      // Avisar de inmediato al segundo Arduino del cambio de modo en D3 y D4
      if (currentMode == MODE_2WD) {
        digitalWrite(PIN_OUT_BIT0, LOW);
        digitalWrite(PIN_OUT_BIT1, LOW);
        Serial.println("Komunikat: 2WD (LOW, LOW) wysłany");
      }
      else if (currentMode == MODE_AUTO) {
        digitalWrite(PIN_OUT_BIT0, HIGH);
        digitalWrite(PIN_OUT_BIT1, LOW);
        Serial.println("Komunikat: AUTO (HIGH, LOW) wysłany");
      }
      else if (currentMode == MODE_LOCK) {
        digitalWrite(PIN_OUT_BIT0, HIGH);
        digitalWrite(PIN_OUT_BIT1, HIGH);
        Serial.println("Komunikat: LOCK (HIGH, HIGH) wysłany");
      }
    }
  }

  // ==========================================
  // 3. STAŁA KONTROLA MOCY SPRZĘGŁA (MOSFET)
  // 3. CONTINUOUS CLUTCH POWER CONTROL (MOSFET)
  // 3. CONTROL CONTINUO DE POTENCIA DEL EMBRAGUE (MOSFET)
  // ==========================================
  if (currentMode == MODE_2WD) {
    // Całkowite rozpięcie napędu | Full drivetrain disengage | Desconexión total de la tracción
    pwmValue = 0;
    analogWrite(PIN_PWM, 255 - pwmValue);
  }
  
  else if (currentMode == MODE_AUTO) {
    if (currentSpeed < 2.0) {
      pwmValue = 0; // Na postoju napęd rozłączony | Disengaged at standstill | Desconectado en parado
    } 
    else if (currentSpeed >= 2.0 && currentSpeed <= 30.0) {
      pwmValue = 255; // Pełna moc przy ruszeniu | Full power on launch | Plena potencia al arrancar
    } 

    // Płynne, liniowe wygaszanie spięcia mostu w zakresie 30 - 50 km/h
    // Smooth linear clutch ramp-down between 30 - 50 km/h
    // Reducción lineal suave del acoplamiento entre 30 - 50 km/h
    if (currentSpeed > 30.0 && currentSpeed <= 50.0) {
      pwmValue = map(currentSpeed, 30, 50, 255, 0);
      pwmValue = constrain(pwmValue, 0, 255); // Zabezpieczenie zakresu bajtu | Byte range clamp | Límite de rango de byte
    }
    else if (currentSpeed > 50.0) {
      pwmValue = 0; // Powyżej 50 km/h napęd całkowicie rozpięty dla bezpieczeństwa | Above 50 km/h fully disengaged for safety | Por encima de 50 km/h desconectado por seguridad
    }

    analogWrite(PIN_PWM, 255 - pwmValue);
  }
  
  else if (currentMode == MODE_LOCK) {
    // TRYB LOCK Z HISTEREZĄ BEZPIECZEŃSTWA (30 - 35 km/h)
    // LOCK MODE WITH SAFETY HYSTERESIS (30 - 35 km/h)
    // MODO LOCK CON HISTÉRESIS DE SEGURIDAD (30 - 35 km/h)
    static bool lockBlokada = false;
    
    if (currentSpeed > 30.0) {
      lockBlokada = true;
    }
    else if (currentSpeed < 35.0) {
      lockBlokada = false;
    }

    if (lockBlokada) {
      pwmValue = 0; // Rozepnij most przy wysokiej prędkości | Disengage at high speed | Desconectar a alta velocidad
      analogWrite(PIN_PWM, 255 - pwmValue);
      // Serial puszczamy co jakiś czas, żeby nie zapchać bufora
      // Rate-limit Serial prints to avoid buffer overflow
      // Limitar envíos por Serial para no saturar el búfer
      static unsigned long zadajnikCzasu = 0;
      if (currentMillis - zadajnikCzasu > 1000) {
        Serial.print("-> [LOCK - BEZPIECZNIK] V: "); Serial.print(currentSpeed); Serial.println(" km/h | Most ROZPIĘTY");
        zadajnikCzasu = currentMillis;
      }
    } else {
      pwmValue = 255; // Pełne spięcie mostu w bezpiecznym zakresie prędkości | Full lock in safe speed range | Bloqueo total en rango seguro
      analogWrite(PIN_PWM, 255 - pwmValue);
    }
  }

  // Delikatny, bezpieczny delay zapobiegający przeciążeniu pętli
  // Short safe delay to avoid loop overload
  // Pausa corta y segura para evitar saturar el bucle
  delay(20);
}
