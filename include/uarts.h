
#include "modbus.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include <Arduino.h>


void initUART0();
void TareaEventosUART0(void *Parametro);
