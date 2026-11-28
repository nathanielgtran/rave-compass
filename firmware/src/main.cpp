#if !defined(NATIVE_TEST)

#include <Arduino.h>

void setup() {
    Serial.begin(115200);
}

#ifdef ROLE_BEACON

void loop() {}

#endif

#ifdef ROLE_TOKEN

void loop() {}

#endif

#endif
