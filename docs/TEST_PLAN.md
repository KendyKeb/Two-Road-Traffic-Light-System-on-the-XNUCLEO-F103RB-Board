# Future Test Plan

## Project and build

- [ ] Import `STM32CubeIDE/` into STM32CubeIDE without recreating the project.
- [ ] Build Debug and Release configurations.
- [ ] Confirm generated clock and peripheral initialization remains unchanged after CubeMX regeneration.
- [ ] Confirm `App_Init()` and `App_Run()` link with the complete module set.

## GPIO and buttons

- [ ] Verify the board wiring for each button and determine its active level.
- [ ] Correct the PC13 `BTN_USER` direction in CubeMX and regenerate the project.
- [ ] Verify button scanning and debounce for four external buttons and the USER button.
- [ ] Verify the PA5 heartbeat without affecting traffic-light outputs.

## Traffic lights

- [ ] Verify which `TL1_A`, `TL1_B`, `TL2_A`, and `TL2_B` signal combination represents each color.
- [ ] Verify initialization never grants green to both roads.
- [ ] Check each automatic transition and configured red, green, and amber duration.
- [ ] Check manual changes keep both roads in a safe combination.

## Timing and scheduler

- [ ] Check software timer start, update, expiration, zero-duration, and cancel behavior.
- [ ] Check one-shot and periodic tasks, task deletion, and task-ID preservation.
- [ ] Measure or inspect `SCH_Update()` to confirm relative-delay O(1) behavior.
- [ ] Verify the selected timer's clock, period, and interrupt before connecting its ISR to the scheduler.

## DHT20 and LCD

- [ ] Verify the DHT20 is wired to I2C1 and confirm sensor timing/status requirements.
- [ ] Check measurement requests do not block the main loop.
- [ ] Verify LCD controller, I2C address, geometry, cursor positioning, and text output.

## Application modes

- [ ] Check automatic, manual, and timing-tuning FSM transitions.
- [ ] Check timing selection, increment/decrement, validation, and persistence behavior.
- [ ] Check sensor readings and mode/status display after the hardware drivers are implemented.
