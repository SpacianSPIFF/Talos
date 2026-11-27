#include "actions.h"
#include "esp_log.h"

static const char *TAG = "actions";

void action_dash(void)    { ESP_LOGI(TAG, "dash"); }
void action_spin180(void) { ESP_LOGI(TAG, "spin180"); }
void action_fire(void)    { ESP_LOGI(TAG, "fire"); }