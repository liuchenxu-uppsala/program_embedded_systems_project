#define DT_DRV_COMPAT honeywell_ss49e
#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/adc.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(SS49E, CONFIG_SENSOR_LOG_LEVEL);
#define DT_DRV_COMPAT honeywell_ss49e
struct ss49e_config {
    struct adc_dt_spec adc_channel;
};

struct ss49e_data {
    uint16_t raw_val;
};

/**
** Get raw data
**/
static int ss49e_sample_fetch(const struct device *dev, enum sensor_channel chan) {
    const struct ss49e_config *cfg = dev->config;
    struct ss49e_data *data = dev->data;
    uint16_t buf;
    struct adc_sequence sequence = {
        .channels    = BIT(cfg->adc_channel.channel_id),
        .buffer      = &buf,
        .buffer_size = sizeof(buf),
        .resolution  = 12,
    };

    int err = adc_read(cfg->adc_channel.dev, &sequence);
    if (err == 0) data->raw_val = buf;
    return err;
}

static int ss49e_channel_get(const struct device *dev, enum sensor_channel chan, struct sensor_value *val) {
    struct ss49e_data *data = dev->data;
    // Vcc=3.3V, 12-bit ADC
    float v = (data->raw_val / 4095.0f) * 3300.0f;
    float gauss = (v - 1650.0f) / 1.4f;

    val->val1 = (int32_t)gauss;
    val->val2 = (int32_t)((gauss - val->val1) * 1000000);
    return 0;
}

static const struct sensor_driver_api ss49e_api = {
    .sample_fetch = ss49e_sample_fetch,
    .channel_get = ss49e_channel_get,
};

static int ss49e_init(const struct device *dev) {
    const struct ss49e_config *cfg = dev->config;
    return adc_channel_setup_dt(&cfg->adc_channel);
}

#define SS49E_INST(inst) \
    static struct ss49e_data ss49e_data_##inst; \
    static const struct ss49e_config ss49e_cfg_##inst = { \
        .adc_channel = ADC_DT_SPEC_INST_GET(inst), \
    }; \
    DEVICE_DT_INST_DEFINE(inst, ss49e_init, NULL, &ss49e_data_##inst, \
                          &ss49e_cfg_##inst, POST_KERNEL, \
                          CONFIG_SENSOR_INIT_PRIORITY, &ss49e_api);

DT_INST_FOREACH_STATUS_OKAY(SS49E_INST)
