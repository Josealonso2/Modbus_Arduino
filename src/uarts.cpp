#include "uarts.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <Arduino.h>


#define tamBUFFER 1024

//**************************************
//*************** TASKs ****************
//**************************************

void TareaEventosUART0(void *Parametro) {
  uint8_t *datoRX = (uint8_t *)malloc(tamBUFFER);
  uint16_t rxIndex = 0;
  uint32_t lastByteTime = 0;
  const uint32_t modbusTimeout = 5; // > 3.5 chars at 9600bps (~4ms)

  if (datoRX == NULL) {
    vTaskDelete(NULL); // Should not happen, but safety first
  }

  for (;;) {
    // Check if data is available in the hardware buffer
    while (Serial.available()) {
      if (rxIndex < tamBUFFER) {
        datoRX[rxIndex++] = Serial.read();
        lastByteTime = millis();
      } else {
        // Buffer overflow, reset
        rxIndex = 0;
        // Optionally flush remaining data
        Serial.read();
      }
    }

    // If we have data and enough time has passed since last byte, assume frame
    // end
    if (rxIndex > 0) {
      if ((millis() - lastByteTime) > modbusTimeout) {
        // Frame received
        modbusSerial(datoRX, rxIndex);
        rxIndex = 0; // Reset for next frame
      }
    }

    vTaskDelay(pdMS_TO_TICKS(1)); // Minimal delay to yield
  }
}

//**************************************
//************* Init UARTs *************
//**************************************

// Función Para iniciar el UART0
void initUART0() {
  Serial.begin(9600);
  // Serial parameters (8N1) are default for Serial.begin

  // Note: In Arduino ESP32, pins are usually set in the constructor or begin()
  // Default pins for Serial (UART0) are usually GPIO 1 (TX) and 3 (RX)
  // which matches the original code: uart_set_pin(UART_NUM_0, 1, 3, ...)
}
