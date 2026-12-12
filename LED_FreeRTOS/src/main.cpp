#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <Adafruit_NeoPixel.h>

#define LED_PIN   D6
#define NUM_LEDS  16

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// Tarea de FreeRTOS: animación de arcoíris desplazándose
void taskAnimacion(void *pvParameters) {
  uint16_t offset = 0;
  for (;;) {
    for (int i = 0; i < NUM_LEDS; i++) {
      uint16_t hue = offset + (i * 65536UL / NUM_LEDS);
      strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(hue, 255, 120)));
    }
    strip.show();
    offset += 512;
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

void setup() {
  strip.begin();
  strip.show();
  xTaskCreate(taskAnimacion, "Animacion", 256, NULL, 1, NULL);
  vTaskStartScheduler();
}

void loop() {
  // Vacío: FreeRTOS controla la ejecución
}