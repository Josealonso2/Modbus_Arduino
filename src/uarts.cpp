#include "uarts.h"
#include "freertos/FreeRTOS.h"

// static QueueHandle_t uart0_queue; // Not needed for Arduino Serial
#define tamBUFFER 1024

//**************************************
//*************** TASKs ****************
//**************************************

void TareaEventosUART0(void *Parametro) {
  // uart_event_t evento;
  uint8_t *datoRX = (uint8_t *)malloc(tamBUFFER);

  // Set timeout for Modbus RTU framing (approx 3.5 chars at 9600 baud is ~4ms)
  // We use a slightly larger timeout to ensure we capture the full packet
  Serial.setTimeout(20);

  for (;;) {
    if (Serial.available()) {
      if (datoRX != NULL) {
        memset(datoRX, 0, tamBUFFER);
        // Read bytes until timeout or buffer full
        size_t len = Serial.readBytes(datoRX, tamBUFFER);

        if (len > 0) {
          modbusSerial(datoRX, (uint16_t)len);
        }
      }
    }
    vTaskDelay(10 / portTICK_PERIOD_MS); // Yield to other tasks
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
