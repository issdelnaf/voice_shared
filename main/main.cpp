#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_motor.hpp"

namespace {

static const char *TAG = "motor_test";

constexpr gpio_num_t kPwmGpio = GPIO_NUM_4;
constexpr gpio_num_t kIn1Gpio = GPIO_NUM_5;
constexpr gpio_num_t kIn2Gpio = GPIO_NUM_6;

void run_motor_smoke_test()
{
    esp_motor::Motor motor(kPwmGpio, kIn1Gpio, kIn2Gpio);
    if (!motor.isValid()) {
        ESP_LOGE(TAG, "Motor initialization failed on PWM=%d IN1=%d IN2=%d",
                 static_cast<int>(kPwmGpio), static_cast<int>(kIn1Gpio), static_cast<int>(kIn2Gpio));
        return;
    }

    ESP_LOGI(TAG, "Motor initialized successfully");

    ESP_LOGI(TAG, "Forward 50%%");
    motor.setSpeed(0.5f);
    vTaskDelay(pdMS_TO_TICKS(2000));

    ESP_LOGI(TAG, "Reverse 50%%");
    motor.setSpeed(-0.5f);
    vTaskDelay(pdMS_TO_TICKS(2000));

    ESP_LOGI(TAG, "Speed percent test: 25%%");
    motor.setSpeedPercent(25.0f);
    vTaskDelay(pdMS_TO_TICKS(1000));

    ESP_LOGI(TAG, "Stopping motor");
    motor.stop();
    vTaskDelay(pdMS_TO_TICKS(1000));

    ESP_LOGI(TAG, "Final speed: %.2f", motor.getSpeed());
}

} // namespace

extern "C" void app_main(void)
{
    run_motor_smoke_test();
}