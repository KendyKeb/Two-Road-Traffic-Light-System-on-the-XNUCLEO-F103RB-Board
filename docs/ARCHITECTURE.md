# Architecture

The project keeps CubeMX-generated startup and peripheral initialization in `STM32CubeIDE/Core`. `main.c` initializes the configured clock, GPIO, I2C1, and TIM2, then calls `App_Init()` once and `App_Run()` from the main loop. The existing PA5 heartbeat is retained.

`app.c` dispatches the selected `SystemMode` to one of three finite state machines. `global.c` owns the current mode and default timing values. The FSM files contain state scaffolds only and do not access hardware directly.

Hardware-facing modules are separate: `button.c`, `traffic_light.c`, `dht20.c`, and `lcd.c`. Their operations are intentionally inert until pin polarity, output color combinations, sensor connection, and display controller/address are verified. HAL calls belong in these modules when implemented.

`scheduler.c` declares the task API and `sTask` record but is not yet a working scheduler. Its future tick update should use relative task delays so `SCH_Update()` stays O(1); the configured TIM2 interrupt is not connected to it yet. `software_timer.c` provides a small independent countdown timer type for future use.
