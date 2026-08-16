#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/devicetree.h>
#include <errno.h>

#include "lcdapi.h"

struct lcd_config{
    struct i2c_dt_spec lcd;
};

struct lcd_data{
    bool state;
};


static int lcd_on_imp(const struct device *dev){
    
    const struct lcd_config *conf = dev->config;
    struct lcd_data *data = dev->data;
    
    uint8_t d = 0x08;

    int ret = i2c_write_dt(&conf->lcd,&d,1);

    if (ret < 0 ){
        return ret;
    }

    data->state = 1;

    return 0;
}

static int lcd_off_imp(const struct device *dev){

    const struct lcd_config *conf = dev->config;
    struct lcd_data *data = dev->data;

    uint8_t d = 0x00;
    
    int ret = i2c_write_dt(&conf->lcd,&d,1);

    if (ret < 0 ){
        return ret;
    }

    data->state = 0;

    return 0;
}

static const struct lcd_apis apis = {
    .on = lcd_on_imp,
    .off = lcd_off_imp,
};

static int lcd_init(const struct device *dev){


    const struct lcd_config *conf = dev->config;
    struct lcd_data *data = dev->data;

    if (!i2c_is_ready_dt(&conf->lcd)){
        return -ENODEV;
    }


    data->state = false;

    return 0;
}


#define LCD_NODE DT_ALIAS(lcd)


static const struct lcd_config lcd_conf = {
    .lcd = I2C_DT_SPEC_GET(LCD_NODE),
};

static struct lcd_data lcd_data;

DEVICE_DT_DEFINE(
    LCD_NODE,
    lcd_init,
    NULL,
    &lcd_data,
    &lcd_conf,
    POST_KERNEL,
    90,
    &apis
);

int lcd_on(const struct device *dev){
    const struct lcd_apis *api = dev->api;
    return api->on(dev);
}

int lcd_off(const struct device *dev){
    const struct lcd_apis *api = dev->api;
    return api->off(dev);
}