# CO3009: STM32CubeMX / STM32CubeIDE – detailed setup (Vietnamese)

## 0. Important facts

- Source: official CO3009 announcement pages 6–10 and schematic page 7.
- Board selector MUST be **NUCLEO-F103RB** (MCU STM32F103RB), NOT STM32F103C6.
- SYS -> Debug = **Serial Wire**; this frees PB3/PB4 from JTAG and preserves SWD flash/debug.
- I2C slot in **supplied schematic** = **PB8 SCL / PB9 SDA**; select **I2C1 Remap**. It is NOT the default I2C1 PB6/PB7 pair.
- Do not flash the full traffic control before mapping the 4 two-bit light codes on BOTH modules.
- This project now includes the generated `TrafficLight.ioc`, HAL/CMSIS drivers, startup files, and generated `main.c` from the CubeMX output. This generated project keeps peripheral initialization in `main.c` rather than separate `i2c.c`/`tim.c` files; `Core/Inc/i2c.h` is a compatibility header that exports `hi2c1` for the application drivers.

## 1. Create base CubeMX project

1. Launch **STM32CubeMX** or STM32CubeIDE -> **File > New > STM32 Project**.
2. Choose **Board Selector** -> search **NUCLEO-F103RB** -> select it -> **Start Project**.
3. Keep **Initialize all peripherals with their default Mode?** as appropriate; we will check every pin below.
4. On the .ioc editor: **Pinout & Configuration > System Core > SYS > Debug > Serial Wire**.
5. Set project name `CO3009_TrafficLight`. For **standalone CubeMX**, set Toolchain/IDE = **STM32CubeIDE** and choose the target parent folder; generate to `CO3009_TrafficLight`.
6. This merged CubeMX output keeps peripheral initialization in `main.c` (there are no separate `i2c.c` or `tim.c` files). If you generate a fresh project with per-peripheral `.c/.h` files, recheck the `hi2c1` declaration and the EWARM source list before merging it.
7. For CubeIDE code generation, make sure **Keep User Code when re-generating** is enabled.

## 2. Configure pinout, use *exact* User Labels

Arduino pin | STM32 GPIO | Mode | User Label
--- | --- | --- | ---
D3 | PB3 | GPIO_Output | TL1_A
D4 | PB5 | GPIO_Output | TL1_B
D5 | PB4 | GPIO_Output | TL2_A
D6 | PB10 | GPIO_Output | TL2_B
D7 | PA8 | GPIO_Input | BTN_1
D8 | PB0 | GPIO_Input | BTN_2
D9 | PB1 | GPIO_Input | BTN_3
D10 | PB2 | GPIO_Input | BTN_4
Onboard LED 1 | PA5 | GPIO_Output | LED_1
Onboard LED 2 | PC9 | GPIO_Output | LED_2
Onboard USER | PC13 | GPIO_Input | BTN_USER
I2C slot SCL | PB8 | I2C1_SCL | (AF)
I2C slot SDA | PB9 | I2C1_SDA | (AF)

1. Click pin in chip view (or use `System Core > GPIO` settings).
2. Choose corresponding Input/Output, then add **User Label** matching table exactly (case-sensitive).
3. Output pins: **Push-Pull**; speed = Low/Medium sufficient.
4. Button inputs: choose Pull-Up or Pull-Down based on hardware test. The included button module assumes **active LOW** at default; change `BUTTON_ACTIVE_LOW` and/or `USER_BUTTON_ACTIVE_LOW` if necessary.
5. PC13 USER is typically active-low on the NUCLEO; confirm with debugger as required.
6. **Potential board collisions**: if a pin is marked in-use, inspect default board peripherals and disable unneeded ones; do not disable SYS Serial Wire.

## 3. Configure I2C1 (PB8/PB9)

1. Connectivity > I2C1 > Mode = **I2C**.
2. Click PB8 and select **I2C1_SCL**, PB9 -> **I2C1_SDA**. CubeMX should remap I2C1 as needed.
3. Target bus speed ~**100 kHz** (Standard Mode).
4. Use the GROVE I2C slot with SCL PB8 and SDA PB9 from schematic.
5. Verify 7-bit I2C addresses by scan: DHT20 typically 0x38; LCD actual address MUST be checked.
6. HAL sends `(addr7 << 1)`. The starter code handles that.
7. The starter LCD driver supports **PCF8574 16x2** or **ST7032 16x2** selected by `LCD_BACKEND`, but the physical LCD board/controller must be verified. Do not invent its controller from its appearance alone.

## 4. Configure TIM2 = 10 ms interrupt

1. Timers > TIM2 > Clock Source = **Internal Clock**.
2. Inspect **Clock Configuration** for the *actual TIM2 clock*, not only SYSCLK.
3. Formula: `T = (PSC+1) * (ARR+1) / f_TIM2`.
4. Examples: fTIM2=8MHz -> PSC=7999 ARR=9; 36MHz -> PSC=3599 ARR=99; 72MHz -> PSC=7199 ARR=99.
5. Enter PSC and Counter Period ARR, Counter Mode Up.
6. Enable **TIM2 global interrupt** in NVIC Settings.
7. Generate Code. Verify `MX_TIM2_Init()` exists.
8. In `HAL_TIM_PeriodElapsedCallback`, call `SCH_Update()` only if `htim->Instance==TIM2`.

## 5. Check the merged CubeMX base project

1. The generated project files are already in this project root: `TrafficLight.ioc`, `Core/Src/main.c`, `Core/Inc/main.h`, startup files, `Drivers/` and `EWARM/`.
2. In this generated version, `hi2c1` and `htim2` are defined in `Core/Src/main.c`; there are no separate `i2c.c`, `tim.c`, or `tim.h` files.
3. Check the board pin labels and the PB8/PB9 I2C remap against `TrafficLight.ioc` before rebuilding or regenerating.
4. Test all four light bit combinations for each module, buttons and I2C addresses. See `docs/HARDWARE_TESTS.md`.
5. Fill 4 `TL_CODE_*` macros in `Core/Inc/project_config.h`; change `TRAFFIC_MAP_CONFIRMED` from 0 to 1 only after checking.

## 6. Current merged layout

The CubeMX-generated files and application files are already merged under this project root. The application files are `app.c`, `button.c`, `dht20.c`, `fsm_automatic.c`, `fsm_manual.c`, `fsm_tuning.c`, `global.c`, `lcd.c`, `scheduler.c`, `software_timer.c`, and `traffic_light.c`.

The generated EWARM project at `EWARM/TrafficLight.ewp` includes all 11 application sources. `Core/Inc/i2c.h` provides the `hi2c1` declaration required by `dht20.c` and `lcd.c`, since this CubeMX output keeps the handle in `main.c`.

## 7. Preserve the integration in generated main.c (do NOT edit generated code outside USER CODE)

`Core/Src/main.c`:

A. Inside `/* USER CODE BEGIN Includes */`:

```c
#include "app.h"
#include "scheduler.h"
```

B. Inside `/* USER CODE BEGIN 2 */`, after the generated `MX_GPIO_Init`, `MX_I2C1_Init`, `MX_TIM2_Init` calls:

```c
if (App_Init() == 0U) Error_Handler();
if (HAL_TIM_Base_Start_IT(&htim2) != HAL_OK) Error_Handler();
```

C. Inside `/* USER CODE BEGIN 3 */` (inside `while (1)`):

```c
SCH_Dispatch_Tasks();
```

D. Inside `/* USER CODE BEGIN 4 */`:

```c
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM2) SCH_Update();
}
```

Do not paste a duplicate `HAL_TIM_PeriodElapsedCallback` if it already exists elsewhere. In the current merged project, `main.c` defines both `hi2c1` and `htim2`; the application I2C modules use the compatibility declaration in `Core/Inc/i2c.h`.

**Optional automated helper:** run `python scripts/integrate_cubemx_main.py` at the generated project root; then manually add the dispatch call in `while(1)` as in C. The helper backs up main.c and refuses nonempty USER CODE sections.

## 8. Compile, flash, then incrementally enable features

1. Verify `TRAFFIC_MAP_CONFIRMED=1`, LCD type and address settings, external/USER button polarities in `project_config.h`.
2. Build the EWARM project or CubeIDE project. The EWARM project explicitly lists the application modules; CubeIDE typically picks up sources under `Core/Src` automatically.
3. Plug in ST-LINK, `Run > Run` / green triangle to flash.
4. At start: AUTO, Road1 GREEN and Road2 RED; 10 s / 3 s phases (sample defaults).
5. USER -> MANUAL -> TUNING -> AUTO. Every manual and tuning entry sets both RED.
6. Buttons in MANUAL: B1=G/R, B2=A/R, B3=R/G, B4=R/A.
7. TUNING: B1 selects RED/GREEN/AMBER; B2 +1; B3 -1; B4 Save. Requires R=G+A.
8. DHT20 reading requested every 2 s; I2C read occurs 100 ms later as one-shot task.
9. LCD updates one character every scheduler tick to reduce blocking on I2C bus.
10. Check individual modes, I2C, and scheduler independently if anything is wrong.

## 9. GitHub push

From generated project's root:

```bash
git init
git switch -c main
git add .
git commit -m "feat: initialize CO3009 traffic light STM32 project"
git remote add origin https://github.com/YOUR_ACCOUNT/CO3009_TrafficLight.git
git push -u origin main
```

If you have already cloned an empty repository, skip `git init` and `git remote add origin`; simply copy in the generated files then `git add`, `git commit`, `git push`.

## 10. Notes / source limitations

The provided announcement references an additional `Project_Group.docx` as a detailed specification, but it was NOT supplied with this request. USER button mapping, time ranges, sample default periods and LCD layouts in this starter are **explicit group-design proposals**, not requirements definitively set by the lecturer. Update to match `Project_Group.docx` when available.

The board must be tested in hardware; files here have been host-compiled with fake HAL declarations but have not been built/verified on a real board in this environment.
