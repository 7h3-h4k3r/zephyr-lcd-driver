#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/devicetree.h>
#include <errno.h>

#include "lcdapi.h"


#define PIN_RS            0X01
#define CLEAR             0x01
#define PIN_RW            0X02
#define PIN_EN            0x04
#define PIN_BACKLIGHT     0X08


struct lcd_config{
    struct i2c_dt_spec lcd;
};

struct lcd_data{
    bool state; 
};



static int __write__(const struct i2c_dt_spec *lcd, uint8_t data , bool mode){
    uint8_t rs_bit = mode ? PIN_RS : 0;
    uint8_t payload = (data & 0xF0) | PIN_BACKLIGHT | rs_bit;
    uint8_t tx_byte;

    int ret;

    tx_byte = payload | PIN_EN;
    ret = i2c_write_dt(lcd,&tx_byte,1);

    if (ret < 0){
        return ret;
    }
    k_sleep(K_USEC(100));


    tx_byte = payload &  ~PIN_EN;
    ret = i2c_write_dt(lcd,&tx_byte,1);

    if (ret < 0){
        return ret;
    }
    k_sleep(K_USEC(50));


    return 0;
}



static int __send_byte__(const struct i2c_dt_spec *lcd,uint8_t byte,bool mode){

    int ret;

   ret =  __write__(lcd,byte & 0xF0 , mode);
   if (ret > 0 ){
    return ret;
   }
   
   ret = __write__(lcd,(byte << 4) & 0xF0, mode);
   if (ret >0){
    return ret;
   }

   return 0;

}


static int __comment_write__(const struct i2c_dt_spec *lcd,uint8_t cmd){
    return __send_byte__(lcd,cmd,false);
}

static int __set_cursor__(const struct i2c_dt_spec *lcd,uint8_t row,uint8_t col){

    static const uint8_t row_offset[] = {0x00,0x40};

    if (row >= 2 || col >= 16){
        return -EINVAL;
    }

    uint8_t address = col + row_offset[row];
    return __comment_write__(lcd,0x80 | address);
}

static int __write_char__(const struct i2c_dt_spec *lcd,char ch){
    return __send_byte__(lcd,(uint8_t)ch,true);
}

static int __clear__(const struct i2c_dt_spec *lcd ){
    return __send_byte__(lcd,CLEAR,false);
}

static int lcd_clear_imp(const struct device *dev){
    const struct lcd_config *conf = dev->config;
    return __clear__(&conf->lcd);
}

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

static int lcd_show_imp(const struct device *dev,const char *str){
    const struct lcd_config *conf = dev->config;
    while (*str){
        __write_char__(&conf->lcd,*str++);
    }

    return 0;
}


static const struct lcd_apis apis = {
    .on = lcd_on_imp,
    .off = lcd_off_imp,
    .show = lcd_show_imp,
    .clear = lcd_clear_imp,
};

static int lcd_init(const struct device *dev){

    k_sleep(K_USEC(50)); // Power on delay

    const struct lcd_config *conf = dev->config;
    struct lcd_data *data = dev->data;

    if (!i2c_is_ready_dt(&conf->lcd)){
        return -ENODEV;
    }
    uint8_t byte = 0x30; // 4BIT mode reset
    __write__(&conf->lcd,byte,false);
    k_sleep(K_MSEC(5));
    __write__(&conf->lcd,byte,false);
    k_sleep(K_USEC(150));
    __write__(&conf->lcd,byte,false);

    byte = 0x20;
    __write__(&conf->lcd,byte,false);


    byte = 0x28;
    __comment_write__(&conf->lcd,byte);

    byte = 0x0C;
    __comment_write__(&conf->lcd,byte);

    byte = 0x06;
    __comment_write__(&conf->lcd,byte);

    byte = 0x01;
    __comment_write__(&conf->lcd,byte);

    k_sleep(K_MSEC(2));

    __set_cursor__(&conf->lcd,0,0);
    data->state = false;
    printk("__init__ return 0 LCD is now Good\n");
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


int lcd_show(const struct device *dev,char *text){
    const struct lcd_apis *api = dev->api;
    return api->show(dev,text);
}

int lcd_clear(const struct device *dev){
    const struct lcd_apis *api = dev->api;
    return api->clear(dev);
}