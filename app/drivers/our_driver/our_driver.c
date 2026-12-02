#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/gpio.h>
#include <string.h>
#include <zephyr/logging/log.h>
#include "our_driver_api.h"

#define DT_DRV_COMPAT our_driver

LOG_MODULE_REGISTER(our_driver, LOG_LEVEL_INF);

/* Config struct with gpio_dt_spec for the LED */
struct our_driver_config {
    struct gpio_dt_spec led;
};

/* Dynamic data struct */
struct our_driver_data {
    uint8_t brightness;
};

static struct our_driver_data driver_data = {
    .brightness = 0x20,
};

/* Custom extension API function */
int our_driver_set_brightness(const struct device *dev, uint8_t brightness)
{
    struct our_driver_data *data = dev->data;
    data->brightness = brightness;
    LOG_INF("Brightness set to 0x%02x", brightness);
    return 0;
}

static int sample_fetch_impl(const struct device *dev,
                             enum sensor_channel chan)
{
    const struct our_driver_config *cfg = dev->config;
    gpio_pin_set_dt(&cfg->led, 1);
    LOG_INF("sample_fetch: LED ON");
    return 0;
}

static int channel_get_impl(const struct device *dev,
                            enum sensor_channel chan,
                            struct sensor_value *val)
{
    const struct our_driver_config *cfg = dev->config;
    gpio_pin_set_dt(&cfg->led, 0);
    val->val1 = 0;
    val->val2 = 0;
    LOG_INF("channel_get: LED OFF");
    return 0;
}

static DEVICE_API(sensor, api_iomico_lecture) = {
    .sample_fetch = sample_fetch_impl,
    .channel_get = channel_get_impl,
};

static int init(const struct device *dev)
{
    const struct our_driver_config *cfg = dev->config;

    if (!gpio_is_ready_dt(&cfg->led)) {
        LOG_ERR("LED GPIO not ready");
        return -ENODEV;
    }

    int ret = gpio_pin_configure_dt(&cfg->led, GPIO_OUTPUT_INACTIVE);
    if (ret < 0) {
        LOG_ERR("Failed to configure LED GPIO: %d", ret);
        return ret;
    }

    LOG_INF("Device Initialized!");
    return 0;
}

static const struct our_driver_config driver_config = {
    .led = GPIO_DT_SPEC_INST_GET(0, led_gpios),
};

DEVICE_DT_INST_DEFINE(0, init, NULL, &driver_data, &driver_config, POST_KERNEL, 90, &api_iomico_lecture);
