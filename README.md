Zephyr RTOS 16x2 I2C LCD Device Driver

An out-of-tree Zephyr RTOS device driver for a 16x2 I2C character LCD, built using Zephyr's standard device model. It features custom Devicetree bindings, Kconfig integration, and a modular subsystem API (lcd_on, lcd_off, lcd_show, lcd_clear) decoupled from hardware-specific logic via struct device vtables.
