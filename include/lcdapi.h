#ifndef LCDAPI_H
#define LCDAPI_H

struct lcd_apis{
    int (*on)(const struct device *dev);
    int (*off)(const struct device *dev);
    int (*show)(const struct device *dev,const char *text);
    int (*clear)(const struct device *dev);
};


int lcd_on(const struct device *dev);
int lcd_off(const struct device *dev);
int lcd_show(const struct device *dev,char *text);
int lcd_clear(const struct device *dev);

#endif