#include "drive.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include <math.h>

#define L_RPWM 25
#define L_LPWM 26
#define L_EN   27
#define R_RPWM 18
#define R_LPWM 19
#define R_EN   21

#define PWM_FREQ_HZ   20000
#define PWM_MAX_DUTY  1023            // 10-bit
#define SLEW_PER_TICK 0.10f           // max change per call (~200 ms 0 to full at 50 Hz)

typedef struct {
    ledc_channel_t fwd_ch, rev_ch;
    int en_pin;
    float current;                    // last commanded value, for slew limiting
} side_t;

static side_t left  = { LEDC_CHANNEL_0, LEDC_CHANNEL_1, L_EN, 0 };
static side_t right = { LEDC_CHANNEL_2, LEDC_CHANNEL_3, R_EN, 0 };

static void pwm_channel(int pin, ledc_channel_t ch) {
    ledc_channel_config_t c = {
        .gpio_num = pin, .speed_mode = LEDC_LOW_SPEED_MODE, .channel = ch,
        .timer_sel = LEDC_TIMER_0, .duty = 0, .hpoint = 0,
    };
    ledc_channel_config(&c);
}

static void set_duty(ledc_channel_t ch, uint32_t duty) {
    ledc_set_duty(LEDC_LOW_SPEED_MODE, ch, duty);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, ch);
}

static void side_write(side_t *s, float v) {
    uint32_t duty = (uint32_t)(fabsf(v) * PWM_MAX_DUTY);
    if (v >= 0) { set_duty(s->fwd_ch, duty); set_duty(s->rev_ch, 0); }
    else        { set_duty(s->fwd_ch, 0);    set_duty(s->rev_ch, duty); }
    s->current = v;
}

static void side_set(side_t *s, float target) {
    if (target >  1) target =  1;
    if (target < -1) target = -1;
    float d = target - s->current;
    if (d >  SLEW_PER_TICK) d =  SLEW_PER_TICK;
    if (d < -SLEW_PER_TICK) d = -SLEW_PER_TICK;
    side_write(s, s->current + d);
}

void drive_init(void) {
    ledc_timer_config_t t = {
        .speed_mode = LEDC_LOW_SPEED_MODE, .timer_num = LEDC_TIMER_0,
        .duty_resolution = LEDC_TIMER_10_BIT, .freq_hz = PWM_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    ledc_timer_config(&t);
    pwm_channel(L_RPWM, left.fwd_ch);  pwm_channel(L_LPWM, left.rev_ch);
    pwm_channel(R_RPWM, right.fwd_ch); pwm_channel(R_LPWM, right.rev_ch);

    gpio_set_direction(L_EN, GPIO_MODE_OUTPUT);
    gpio_set_direction(R_EN, GPIO_MODE_OUTPUT);
    drive_enable(false);
}

void drive_enable(bool on) {
    gpio_set_level(L_EN, on);
    gpio_set_level(R_EN, on);
}

void drive_arcade(float th, float turn) {
    float l = th + turn;
    float r = th - turn;
    float m = fmaxf(fabsf(l), fabsf(r));
    if (m > 1.0f) { l /= m; r /= m; }   // keep the turn ratio instead of clipping
    side_set(&left, l);
    side_set(&right, r);
}

void drive_stop(void) {
    side_write(&left, 0);
    side_write(&right, 0);
}