# Two-Road Traffic Light System

CO3009 Microprocessors and Microcontrollers course project for the STM32F103RB on the XNUCLEO-F103RB board.

## Planned features

- Automatic traffic control for two roads.
- Button-driven manual control and adjustable red, green, and amber durations.
- DHT20 temperature and humidity monitoring with an I2C LCD.
- A cooperative scheduler for periodic and one-shot tasks.
- Finite state machines for automatic, manual, and tuning modes.

## Current status

The CubeMX-generated STM32CubeIDE project is preserved in `STM32CubeIDE/`. Application modules are minimal scaffolds. The application entry points and FSM dispatch are connected, while sensor, display, button, traffic-light, and scheduler operations remain unimplemented. The existing PA5 LED heartbeat in `main.c` remains in place.

The `.ioc` configures I2C1 on PB8/PB9, TIM2, four button-labeled input pins, two LED outputs, and four traffic-light-labeled outputs. The PC13 pin labeled `BTN_USER` is currently configured as an output, so it must be corrected and regenerated before button handling is added. Traffic-light signal colors, button polarity, the DHT20 connection, and LCD address/controller have not been verified.

## Project layout

```text
STM32CubeIDE/       Existing CubeIDE project, generated code, Drivers, and Startup
  Core/Inc/         Application and hardware-module headers
  Core/Src/         Application and hardware-module implementations
  TrafficLight.ioc  CubeMX configuration
docs/               Architecture overview and future test checklist
README.md           Project overview and build instructions
```

## Open and build

1. Open STM32CubeIDE and choose **File → Import → Existing Projects into Workspace**.
2. Select this repository's `STM32CubeIDE/` directory and import the `TrafficLight` project.
3. Choose the **Debug** or **Release** configuration and use **Project → Build Project**.

The generated project uses the STM32CubeIDE GNU Arm toolchain and the existing linker script. Build outputs are ignored by Git.

## Not implemented yet

- Relative-delay O(1) scheduler, task dispatch, and periodic/one-shot execution.
- Button scanning, polarity handling, and debounce.
- Safe road-light output mapping and transitions.
- Non-blocking DHT20 acquisition and LCD driver.
- Automatic, manual, and timing-tuning state transitions.

Implement and validate one module at a time. The current source is a project scaffold, not a complete traffic-light system.
