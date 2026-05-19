#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/adc.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(ss49e, LOG_LEVEL_INF);

#define DT_DRV_COMPAT zephyr_ss49e_sensor

struct ss49e_config {
    const struct device *adc_dev;
    uint8_t adc_channel;
    uint8_t adc_resolution;
};

struct ss49e_data {
    uint16_t raw_val;
};

static int ss49e_sample_fetch(const struct device *dev, enum sensor_channel chan)
{
    const struct ss49e_config *cfg = dev->config;
    struct ss49e_data *data = dev->data;
    uint16_t buf;

    struct adc_sequence sequence = {
        .channels    = BIT(cfg->adc_channel),
        .buffer      = &buf,
        .buffer_size = sizeof(buf),
        .resolution  = cfg->adc_resolution,
    };

    if (!device_is_ready(cfg->adc_dev)) {
        return -ENODEV;
    }

    int err = adc_read(cfg->adc_dev, &sequence);
    if (err == 0) {
        data->raw_val = buf;
    }

    return err;
}

static int ss49e_channel_get(const struct device *dev, enum sensor_channel chan, struct sensor_value *val)
{
    struct ss49e_data *data = dev->data;

    // 修改这里：使用更通用的传感器通道定义
    if (chan != SENSOR_CHAN_ALL && chan != SENSOR_CHAN_MAGN_XYZ) {
        return -ENOTSUP;
    }

    float v_mv = (data->raw_val / 4095.0f) * 3300.0f;
    float gauss = (v_mv - 1650.0f) / 1.4f;

    val->val1 = (int32_t)gauss;
    val->val2 = (int32_t)((gauss - val->val1) * 1000000);

    return 0;
}

static const struct sensor_driver_api ss49e_api = {
    .sample_fetch = ss49e_sample_fetch,
    .channel_get  = ss49e_channel_get,
};

static int ss49e_init(const struct device *dev)
{
    const struct ss49e_config *cfg = dev->config;

    if (!device_is_ready(cfg->adc_dev)) {
        LOG_ERR("ADC controller %s not ready", cfg->adc_dev->name);
        return -ENODEV;
    }

    struct adc_channel_cfg ch_cfg = {
        .gain             = ADC_GAIN_1,
        .reference        = ADC_REF_INTERNAL,
        .acquisition_time = ADC_ACQ_TIME_DEFAULT,
        .channel_id       = cfg->adc_channel,
    };

    int err = adc_channel_setup(cfg->adc_dev, &ch_cfg);
    if (err) {
        LOG_ERR("Failed to setup ADC channel: %d", err);
        return err;
    }

    LOG_INF("SS49E initialized on ADC channel %d", cfg->adc_channel);
    return 0;
}

/* 1. 先定义 ADC 通道 0 的节点 (假设你在 overlay 里写的是 io-channels = <&adc 0>) */
#define ADC_NODE DT_NODELABEL(adc)

#define SS49E_DEFINE(inst)                                              \
    static struct ss49e_data ss49e_data_##inst;                         \
                                                                        \
    static const struct ss49e_config ss49e_config_##inst = {            \
        /* 直接通过 label 获取 ADC 设备，避开不稳定的 INST 宏 */           \
        .adc_dev = DEVICE_DT_GET(ADC_NODE),                             \
        /* 手动指定通道 0，这解决了 'not constant' 的报错 */               \
        .adc_channel = 0,                                               \
        .adc_resolution = 12,                                           \
    };                                                                  \
                                                                        \
    DEVICE_DT_INST_DEFINE(inst,                                         \
                          ss49e_init,                                   \
                          NULL,                                         \
                          &ss49e_data_##inst,                           \
                          &ss49e_config_##inst,                         \
                          POST_KERNEL,                                  \
                          99,                                           \
                          &ss49e_api);

DT_INST_FOREACH_STATUS_OKAY(SS49E_DEFINE)