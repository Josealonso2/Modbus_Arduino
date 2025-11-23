#include "modbus.h"
#include "tareas.h"
#include "uarts.h"
#include <Arduino.h>


void setup() {
  initUART0();
  modbus_init();

  xTaskCreatePinnedToCore(TareaEventosUART0, "Tarea_para_UART0", 1024 * 5, NULL,
                          12, NULL, 1);
  xTaskCreatePinnedToCore(TareaEntradaDatos, "Tarea_para_entrada1", 1024 * 2,
                          NULL, 3, NULL, 1);

  xTaskCreatePinnedToCore(TareaSetCoils, "Tarea_Salida_Binarias", 1024 * 2,
                          NULL, 2, NULL, 1);
  // Tarea para leer sensores DS18B20 en bus OneWire (almacena en
  // MBInputRegister desde dirección 200)
  xTaskCreatePinnedToCore(TareaLecturaTemperatura, "Tarea_DS18B20", 1024 * 3,
                          NULL, 3, NULL, 1);
}

void loop() {
  // Empty. Tasks are running in background.
  vTaskDelay(1000 / portTICK_PERIOD_MS);
}
