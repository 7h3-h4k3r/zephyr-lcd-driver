#ifndef LCDAPI_H
#define LCDAPI_H

struct lcd_apis{
    int (*on)(const struct device *dev);
    int (*off)(const struct device *dev);
};

int lcd_on(const struct device *dev);
int lcd_off(const struct device *dev);

#endif