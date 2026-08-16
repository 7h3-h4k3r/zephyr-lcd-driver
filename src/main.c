#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/sys/printk.h>

#include "lcdapi.h"

#define LCD_NODE DT_ALIAS(lcd)

#define LCD_DEVICE DEVICE_DT_GET(LCD_NODE)



int main(void)
{
	if (!device_is_ready(LCD_DEVICE)) {
        printk("LCD  device is not ready\n");
        return 0;
    }

    printk("Custom LCD Drivers initialized \n");

    
    while(1){
        printk("ON LCD \n");
        lcd_on(LCD_DEVICE);
        k_sleep(K_SECONDS(1)); 
        printk("OFF LCD \n");
        lcd_off(LCD_DEVICE);
        k_sleep(K_SECONDS(1)); 
        lcd_show(LCD_DEVICE,"VANAKKAM !...");
        k_sleep(K_SECONDS(5));
        lcd_clear(LCD_DEVICE);
    }
    return 0;
}