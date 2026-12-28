#include <Arduino.h>

// Піни світлодіодів
constexpr uint8_t LED1 = 4;
constexpr uint8_t LED2 = 6;
constexpr uint8_t LED3 = 48;

// Інтервали перемикання
constexpr uint32_t INTERVAL1 = 200;
constexpr uint32_t INTERVAL2 = 500;
constexpr uint32_t INTERVAL3 = 1000;

// Незалежні таймери
uint32_t last1 = 0;
uint32_t last2 = 0;
uint32_t last3 = 0;

// Стани світлодіодів
bool state1 = false;
bool state2 = false;
bool state3 = false;

void setup() {
    pinMode(LED1, OUTPUT);
    pinMode(LED2, OUTPUT);

    digitalWrite(LED1, LOW);
    digitalWrite(LED2, LOW);
    rgbLedWrite(LED3, 0, 0, 0);
}

void loop() {
    uint32_t now = millis();

    // LED1 — кожні 200 мс
    if (now - last1 >= INTERVAL1) {
        last1 = now;
        state1 = !state1;
        digitalWrite(LED1, state1);
    }

    // LED2 — кожні 500 мс
    if (now - last2 >= INTERVAL2) {
        last2 = now;
        state2 = !state2;
        digitalWrite(LED2, state2);
    }

    // LED3 — кожні 1000 мс
    if (now - last3 >= INTERVAL3) {
        last3 = now;
        state3 = !state3;
        rgbLedWrite(LED3, 0, 0, state3 ? 50 : 0);
    }
}
