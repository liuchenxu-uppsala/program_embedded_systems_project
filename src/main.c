#include <zephyr/kernel.h>
#include <zephyr/drivers/sensor.h>

void main(void) {
    const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(hall_sensor_0));

    if (!device_is_ready(dev)) {
        printk("Sensor not ready!\n");
        return;
    }

    while (1) {
        struct sensor_value val;
        
        // 1. Sample
        sensor_sample_fetch(dev);
        
        // 2. Get magenatic value
        sensor_channel_get(dev, SENSOR_CHAN_MAGN_Y, &val);

        printk("Magnetic Field: %d.%06d Gauss\n", val.val1, val.val2);

        k_msleep(500);
    }
}
