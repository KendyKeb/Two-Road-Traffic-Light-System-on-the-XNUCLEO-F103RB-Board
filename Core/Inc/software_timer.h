#ifndef SOFTWARE_TIMER_H
#define SOFTWARE_TIMER_H
#include <stdint.h>
void software_timer_init(void);
void software_timer_set(uint8_t id, uint32_t duration_ms);
void software_timer_cancel(uint8_t id);
uint8_t software_timer_expired(uint8_t id); /* true once, then consumed */
void software_timer_task_10ms(void);
#endif
