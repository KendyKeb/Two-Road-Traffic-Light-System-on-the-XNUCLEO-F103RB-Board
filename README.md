# Two-Road Traffic Light System

CO3009 Microprocessors and Microcontrollers project for the STM32F103RB on the NUCLEO-F103RB (XNUCLEO-F103RB) board.

The board runs a two-road intersection. A cooperative scheduler, driven by a 10 ms TIM2 tick, runs button scanning, the traffic state machines, a nonblocking DHT20 read, and a 16x2 I2C LCD. The onboard user button selects the mode. External buttons change the lights in manual mode and edit the phase times in tuning mode. Both roads are never green at the same time.

Default phase times are green 7 s, amber 3 s, and red 10 s. Edited times stay in RAM until the next reset.

## Folder structure

```text
README.md                      This file
docs/                          Architecture notes and test plan
STM32CubeIDE/                  STM32CubeIDE project (TrafficLight)
  TrafficLight.ioc             CubeMX pin and peripheral setup
  Core/Inc/                    Application headers
    app.h                      Init and run entry points
    global.h                   Current mode and phase durations
    project_config.h           Light codes, button polarity, LCD address, tick time
    scheduler.h                Task add, delete, update, and dispatch
    software_timer.h           Countdown timer used by automatic mode
    button.h                   Button ids and scan interface
    traffic_light.h            Road color interface
    fsm_automatic.h            Automatic mode states
    fsm_manual.h               Manual mode states
    fsm_tuning.h               Tuning fields and save status
    dht20.h                    Temperature and humidity sensor
    lcd.h                      16x2 I2C LCD
  Core/Src/                    Application sources
    app.c                      Mode dispatch, LCD text, DHT20 tasks
    global.c                   Default mode and phase durations
    scheduler.c                Relative delay task list, 10 ms tick
    software_timer.c           Start, update, and expire a countdown
    button.c                   Debounced active low inputs
    traffic_light.c            Two bit outputs for both roads
    fsm_automatic.c            Timed red, green, and amber cycle
    fsm_manual.c               Button selected light pairs
    fsm_tuning.c               Edit and save phase durations
    dht20.c                    DHT20 read on I2C1
    lcd.c                      HD44780 LCD through a PCF8574 backpack
  Core/Startup                 Reset handler and vector table
  Drivers/                     STM32F1 HAL and CMSIS
  Debug/, Release/             Build outputs (elf, hex, bin)
```

## Wiring

Connect each external button between its pin and GND. Internal pullups are enabled. The DHT20 (7 bit address `0x38`) and the LCD backpack (7 bit address `0x21`) share I2C1 at 100 kHz: PB8 SCL (D15) and PB9 SDA (D14), plus 3.3 V and GND.

| Signal | Pin | Arduino header | Function |
| --- | --- | --- | --- |
| BTN_USER | PC13 | onboard B1 | Cycle mode |
| BTN_1 | PA8 | D7 | Manual: road 1 green. Tuning: next field |
| BTN_2 | PA9 | D8 | Manual: road 1 amber. Tuning: add 1 s |
| BTN_3 | PC7 | D9 | Manual: road 2 green. Tuning: subtract 1 s |
| BTN_4 | PB6 | D10 | Manual: road 2 amber. Tuning: save |
| TL1_A, TL1_B | PB3, PB5 | D3, D4 | Road 1 color |
| TL2_A, TL2_B | PB4, PB10 | D5, D6 | Road 2 color |
| LED_1 | PA5 | D13 / LD2 | Heartbeat, about 1 Hz |
| LED_2 | PC9 | none | Spare output, held low |

Each traffic module uses two pins. A is the high bit and B is the low bit:

| Color | A | B |
| --- | --- | --- |
| Red | 1 | 1 |
| Green | 1 | 0 |
| Amber | 0 | 1 |
| Off | 0 | 0 |

## Build and flash

Use STM32CubeIDE with the on-board ST-LINK.

1. Choose **File**, then **Import**, then **Existing Projects into Workspace**.
2. Select this repository's `STM32CubeIDE/` directory and import the `TrafficLight` project.
3. Choose the **Debug** or **Release** configuration and use **Project**, then **Build Project**.
4. Connect the board with the USB cable on the ST-LINK connector.
5. Use **Run**, then **Debug**, or **Run**, then **Run**, to program the flash and start the firmware. The debug launch is `Testing Hardware 1.0`.

A successful Debug build writes `STM32CubeIDE/Debug/TrafficLight.elf`, `.hex`, and `.bin`. Those files can also be downloaded with STM32CubeProgrammer over ST-LINK.

The system clock is 64 MHz from the HSI through the PLL. TIM2 interrupts every 10 ms.

## Operation

Press the onboard user button (B1) to move through the modes: Automatic, then Manual, then Tuning, then Automatic. The LCD is 16 characters by 2 lines. If the DHT20 is absent or not ready, the second line shows `T:--C H:--%`. LD2 blinks while the scheduler is running.

### Automatic

The intersection cycles on its own:

1. Road 1 red, road 2 green, for the green time.
2. Road 1 red, road 2 amber, for the amber time.
3. Road 1 green, road 2 red, for the green time.
4. Road 1 amber, road 2 red, for the amber time.

The LCD first line is `AUTO R1/R2`. The second line is temperature and humidity, for example `T:27C H:60%`.

### Manual

Both roads start red and stay on the last selected pair. The LCD first line is `MANUAL R1/R2`.

| Button | Lights |
| --- | --- |
| BTN_1 | Road 1 green, road 2 red |
| BTN_2 | Road 1 amber, road 2 red |
| BTN_3 | Road 1 red, road 2 green |
| BTN_4 | Road 1 red, road 2 amber |

### Tuning

Both roads stay red. The first LCD line shows the selected field and its time in seconds, for example `TUNE GREEN  7s`. The second line is `B4:Save B1:Next`, or `B4:Save INVALID` if the last save was rejected.

| Button | Action |
| --- | --- |
| BTN_1 | Next field: red, green, amber |
| BTN_2 | Add 1 s |
| BTN_3 | Subtract 1 s |
| BTN_4 | Save |

A save is accepted only when green is 3 to 60 s, amber is 1 to 10 s, red equals green plus amber, and red is at most 70 s. Saved times are used the next time automatic mode starts. They are lost on reset.
