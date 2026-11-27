#include "controller.h"
#include "controls.h"
#include "drive.h"
#include "actions.h"
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"

static uni_gamepad_t g_pad;
static int64_t g_last_us;
static portMUX_TYPE g_mux = portMUX_INITIALIZER_UNLOCKED;

void controller_update(const uni_gamepad_t *gp) {
    portENTER_CRITICAL(&g_mux);
    g_pad = *gp;
    g_last_us = esp_timer_get_time();
    portEXIT_CRITICAL(&g_mux);
}

static float norm(int32_t v) {
    float f = v / 512.0f;
    if (f > 1) f = 1;
    if (f < -1) f = -1;
    return (fabsf(f) < DEADZONE) ? 0.0f : f;
}

static void control_task(void *arg) {
    uint16_t prev_buttons = 0;
    bool enabled = false;

    for (;;) {
        uni_gamepad_t p;
        int64_t last;
        portENTER_CRITICAL(&g_mux);
        p = g_pad;
        last = g_last_us;
        portEXIT_CRITICAL(&g_mux);

        bool fresh = last != 0 && (esp_timer_get_time() - last) < FAILSAFE_US;

        if (!fresh) {
            if (enabled) { drive_stop(); drive_enable(false); enabled = false; }
            prev_buttons = 0;
        } else {
            if (!enabled) { drive_enable(true); enabled = true; }

            float th   = norm(AXIS_THROTTLE(&p));
            float turn = norm(AXIS_TURN(&p));

            // D-pad fallback when the sticks are idle
            #if DPAD_DRIVE_FALLBACK
                if (th == 0 && turn == 0) {
                    if (p.dpad & DPAD_UP)    th   =  1;
                    if (p.dpad & DPAD_DOWN)  th   = -1;
                    if (p.dpad & DPAD_RIGHT) turn =  1;
                    if (p.dpad & DPAD_LEFT)  turn = -1;
                }
            #else
                // edge-detect the D-pad like the buttons
                uint8_t dp_pressed = p.dpad & ~prev_dpad;
                if (dp_pressed & DPAD_UP)   MAP_DPAD_UP_ACTION();
                if (dp_pressed & DPAD_LEFT) MAP_DPAD_LEFT_ACTION();
                prev_dpad = p.dpad;
            #endif

            float cap = (p.buttons & MAP_BOOST) ? 1.0f : SPEED_NORMAL;
            drive_arcade(th * cap, turn * cap);

            uint16_t pressed = p.buttons & ~prev_buttons;   // rising edges only
            if (pressed & MAP_DASH) action_dash();
            if (pressed & MAP_SPIN) action_spin180();
            if (pressed & MAP_FIRE) action_fire();
            prev_buttons = p.buttons;
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

void controller_start(void) {
    drive_init();
    xTaskCreate(control_task, "control", 4096, NULL, 5, NULL);
}