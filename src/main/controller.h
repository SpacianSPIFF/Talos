#pragma once
#include <uni.h>

void controller_start(void);                       // call once Bluepad32 is up
void controller_update(const uni_gamepad_t *gp);   // call from on_controller_data