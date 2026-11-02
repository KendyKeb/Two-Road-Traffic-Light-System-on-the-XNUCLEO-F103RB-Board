#ifndef LCD_H
#define LCD_H
#include <stdint.h>
void lcd_init(void);
void lcd_set_lines(const char *line1, const char *line2);
void lcd_task_10ms(void); /* initialization and slowly sending data */
uint8_t lcd_ready(void);
#endif
