#include "tareas.h"
#include "app_config.h"
#include "modbus.h"
#include <Arduino.h>
#include <DallasTemperature.h>
#include <OneWire.h>


extern UINT16_VAL MBHoldingRegister[MAX_HOLDING_REGISTERS];
extern UINT16_VAL MBInputRegister[MAX_INPUT_REGISTERS];
extern UINT16_VAL MBCoils;
extern UINT16_VAL MBDiscreteInputs;

// Setup a oneWire instance to communicate with any OneWire devices
OneWire oneWire(DS18B20_ONE_WIRE_PIN);

// Pass our oneWire reference to Dallas Temperature.
DallasTemperature sensors(&oneWire);

void TareaEntradaDatos(void *Parametro) {
  int16_t datoInAux1 = -100;
  int16_t datoInAux2 = -20;
  int16_t datoInAux3 = 100;
  int16_t datoInAux4 = 0;
  uint8_t cont1 = 0;

  float_VAL datoFloat1;
  // float_VAL datoFloat2;

  datoFloat1.Val = -10.5;
  // datoFloat2.Val = 10.5;

  while (1) {
    // Registros 16 bit signo
    MBInputRegister[MODBUS_INPUT_REG_SIM_S16_1].Val = datoInAux1++;
    MBInputRegister[MODBUS_INPUT_REG_SIM_S16_2].Val = datoInAux2++;
    MBInputRegister[MODBUS_INPUT_REG_SIM_S16_3].Val = datoInAux3++;
    MBInputRegister[MODBUS_INPUT_REG_SIM_S16_4].Val = datoInAux4++;

    // Registros FLOAT (Little-endian with high word first)
    MBInputRegister[MODBUS_INPUT_REG_SIM_FLOAT_1].byte.HB =
        datoFloat1.byte.Byte1;
    MBInputRegister[MODBUS_INPUT_REG_SIM_FLOAT_1].byte.LB =
        datoFloat1.byte.Byte0;
    MBInputRegister[MODBUS_INPUT_REG_SIM_FLOAT_1 + 1].byte.HB =
        datoFloat1.byte.Byte3;
    MBInputRegister[MODBUS_INPUT_REG_SIM_FLOAT_1 + 1].byte.LB =
        datoFloat1.byte.Byte2;

    datoFloat1.Val = datoFloat1.Val + 1.1;

    if (cont1++ == 50) {
      datoInAux1 = -100;
      datoInAux2 = -20;
      datoInAux3 = 100;
      datoInAux4 = 0;

      datoFloat1.Val = -10.5;
      cont1 = 0;
    }
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

void TareaSetCoils(void *Parametro) {
  pinMode(COIL_OUTPUT_1_PIN, OUTPUT);
  pinMode(COIL_OUTPUT_2_PIN, OUTPUT);
  pinMode(COIL_OUTPUT_3_PIN, OUTPUT);
  pinMode(COIL_OUTPUT_4_PIN, OUTPUT);

  while (1) {
    digitalWrite(COIL_OUTPUT_1_PIN, MBCoils.bits.b5);
    digitalWrite(COIL_OUTPUT_2_PIN, MBCoils.bits.b6);
    digitalWrite(COIL_OUTPUT_3_PIN, MBCoils.bits.b7);
    digitalWrite(COIL_OUTPUT_4_PIN, MBCoils.bits.b8);

    vTaskDelay(200 / portTICK_PERIOD_MS);
  }
}

// ------------------ DS18B20 / OneWire ---------------------------------

void TareaLecturaTemperatura(void *Parametro) {

  // Start up the library
  sensors.begin();

  // Calcular máximo sensores que caben en los registros a partir de la
  // dirección 200
  const uint16_t baseAddr = MODBUS_INPUT_REG_TEMP_BASE;
  // Ahora cada sensor ocupa 1 registro (16 bits)
  uint16_t maxSensors =
      (MAX_INPUT_REGISTERS > baseAddr) ? (MAX_INPUT_REGISTERS - baseAddr) : 0;
  uint16_t sensorsToUse =
      (NUM_DS18B20 <= maxSensors) ? NUM_DS18B20 : maxSensors;

  // Set resolution to 12 bit (default)
  sensors.setResolution(12);

  while (1) {
    // Iniciar conversion en todos los sensores conectados
    sensors.requestTemperatures();

    // The library handles the delay for conversion if waitForConversion is true
    // (default) But since we are in a task, we might want to be non-blocking?
    // For now, blocking is fine as it yields? No, library delay uses delay()
    // which yields on ESP32. However, to be safe and consistent with previous
    // logic: The previous logic had a manual delay. requestTemperatures()
    // blocks by default. We can leave it as is.

    for (uint16_t idx = 0; idx < sensorsToUse; idx++) {
      // Get temperature in Celsius
      float tempC = sensors.getTempCByIndex(idx);

      if (tempC != DEVICE_DISCONNECTED_C) {
        // Convert to raw 16-bit value (1/16th degree C)
        // This mimics the raw DS18B20 format: 12-bit resolution, 0.0625 steps
        int16_t raw = (int16_t)(tempC * 16.0);

        uint16_t regIndex = baseAddr + idx; // 1 registro por sensor
        if (regIndex < MAX_INPUT_REGISTERS) {
          MBInputRegister[regIndex].Val = raw;
        }
      }
    }

    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}
