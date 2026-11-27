#pragma once
#include <stdbool.h>

void drive_init(void);
void drive_enable(bool on);                 // powers the BTS7960 drivers on/off
void drive_arcade(float throttle, float turn); // each -1..1, call at a fixed rate
void drive_stop(void);                      // zero output immediately