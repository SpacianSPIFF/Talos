#pragma once
#include <uni.h>

// ---- Safety / tuning ----
#define FAILSAFE_US   300000    // no packet for this long: stop motors
#define DEADZONE      0.10f     // raise this if a cheap pad's sticks drift
#define SPEED_NORMAL  0.70f     // speed cap unless boost is held

// ---- Axes (gamepad struct fields) ----
#define AXIS_THROTTLE(p)  (-(p)->axis_y)    // left stick Y, up is negative
#define AXIS_TURN(p)      ((p)->axis_rx)    // right stick X

// ---- Buttons (Xbox-style names, work on any pad) ----
#define MAP_BOOST    BUTTON_SHOULDER_R
#define MAP_DASH     BUTTON_A
#define MAP_SPIN     BUTTON_B
#define MAP_FIRE     BUTTON_Y

// ---- D Pad ----
#define DPAD_DRIVE_FALLBACK  1     // 1 = D-pad drives when sticks idle, 0 = free for maneuvers

#define MAP_DPAD_UP_ACTION     action_dash
#define MAP_DPAD_LEFT_ACTION   action_spin180
// ...etc, as you design them