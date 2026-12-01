#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(aht20_app, LOG_LEVEL_INF);

int main(void)
{
    const struct device *const dev = DEVICE_DT_GET_ONE(aosong_aht20);

    if (!device_is_ready(dev)) {
        LOG_ERR("AHT20 sensor not ready or not found on I2C bus");
        return 0;
    }

    struct sensor_value temp, hum;

    while (1) {
        if (sensor_sample_fetch(dev) < 0) {
            LOG_ERR("Failed to fetch sample from AHT20");
        } else {
            sensor_channel_get(dev, SENSOR_CHAN_AMBIENT_TEMP, &temp);
            sensor_channel_get(dev, SENSOR_CHAN_HUMIDITY, &hum);

            LOG_INF("Temperature: %.2f C | Humidity: %.2f %%",
                    sensor_value_to_double(&temp),
                    sensor_value_to_double(&hum));
        }

        k_msleep(2000);
    }

    return 0;
}