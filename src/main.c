#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>

int main(void)
{
    // 1. 获取 SS49E 设备实例（使用我们在 overlay 里定义的节点名）
    const struct device *ss49e_dev = DEVICE_DT_GET(DT_NODELABEL(my_ss49e));

    // 2. 检查设备是否就绪
    if (!device_is_ready(ss49e_dev)) {
        printk("SS49E device not ready\n");
        return 0;
    }

    printk("SS49E sensor initialized and ready!\n");

    struct sensor_value gauss_val;

    while (1) {
        // 3. 触发采样（这会调用你驱动里的 ss49e_sample_fetch）
        int err = sensor_sample_fetch(ss49e_dev);
        if (err) {
            printk("Fetch failed: %d\n", err);
            continue;
        }

        // 4. 获取转换后的磁场值（这会调用你驱动里的 ss49e_channel_get）
        // 通道使用 SENSOR_CHAN_MAGN_XYZ 或 SENSOR_CHAN_ALL
        err = sensor_channel_get(ss49e_dev, SENSOR_CHAN_MAGN_XYZ, &gauss_val);
        if (err == 0) {
            // sensor_value 包含 val1（整数）和 val2（微部分）
            printf("Magnetic Field: %d.%06d Gauss\n", gauss_val.val1, gauss_val.val2);
        }

        k_msleep(500);
    }

    return 0;
}