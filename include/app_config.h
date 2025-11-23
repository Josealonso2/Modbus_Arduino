#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#include <Arduino.h>

// =================================================================================
// --- Modbus Configuration ---
// =================================================================================

// --- Slave ID ---
#define MODBUS_SLAVE_ID 1

// --- Register Sizes ---
#define MAX_INPUT_REGISTERS 256
#define MAX_HOLDING_REGISTERS 256
#define MAX_COILS 16           // Implemented as a single 16-bit register
#define MAX_DISCRETE_INPUTS 16 // Implemented as a single 16-bit register

// =================================================================================
// --- Modbus Register Map ---
// =================================================================================
// The addresses for the simulated data in TareaEntradaDatos
#define MODBUS_INPUT_REG_SIM_S16_1 0
#define MODBUS_INPUT_REG_SIM_S16_2 1
#define MODBUS_INPUT_REG_SIM_S16_3 2
#define MODBUS_INPUT_REG_SIM_S16_4 3
#define MODBUS_INPUT_REG_SIM_FLOAT_1 100 // Spans 2 registers (100 and 101)

// The base address for DS18B20 temperature sensor data
#define MODBUS_INPUT_REG_TEMP_BASE 200

// =================================================================================
// --- Hardware Pin Definitions ---
// =================================================================================
#define COIL_OUTPUT_1_PIN 2
#define COIL_OUTPUT_2_PIN 16
#define COIL_OUTPUT_3_PIN 17
#define COIL_OUTPUT_4_PIN 20

#define DS18B20_ONE_WIRE_PIN 4

// --- DS18B20 Sensor Configuration ---
#define NUM_DS18B20 1 // Number of DS18B20 sensors on the bus

#endif // APP_CONFIG_H
