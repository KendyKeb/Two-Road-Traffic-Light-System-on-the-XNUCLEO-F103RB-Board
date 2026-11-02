# CO3009 – First hardware tests (run BEFORE flashing the full app)

These snippets are TEMPORARY. Use the base CubeMX-generated main.c, not the full app.

## A. Blink PA5 and verify flashing again

Inside generated `while(1)` USER CODE:

```c
HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
HAL_Delay(500);
```

The `HAL_Delay` is only acceptable for this **temporary hardware test**. The full app uses scheduler tasks, not HAL_Delay.

## B. Light 1 – discover exact 2-bit mapping

```c
for (int code=0;code<4;code++) {
    HAL_GPIO_WritePin(TL1_A_GPIO_Port,TL1_A_Pin, ((code>>1)&1)?GPIO_PIN_SET:GPIO_PIN_RESET);
    HAL_GPIO_WritePin(TL1_B_GPIO_Port,TL1_B_Pin, (code&1)?GPIO_PIN_SET:GPIO_PIN_RESET);
    HAL_Delay(2000);
}
```

Record: 00=____; 01=____; 10=____; 11=____.
Repeat by changing TL1 to TL2; **do not assume** two modules share the same combination until checked. The current starter uses one common mapping for both; if maps differ, modify `traffic_light.c` to use one map per road.

## C. Buttons

Watch GPIO state in CubeIDE debugger while pressed/released:

```c
volatile GPIO_PinState sample;
while (1) {
    sample=HAL_GPIO_ReadPin(BTN_1_GPIO_Port, BTN_1_Pin);
}
```

Repeat for BTN_2, BTN_3, BTN_4, BTN_USER.
Set `BUTTON_ACTIVE_LOW` (four external buttons) and `USER_BUTTON_ACTIVE_LOW` (PC13) in `project_config.h` accordingly.

## D. I2C scan

After MX_I2C1_Init() and before while(1), temporarily run:

```c
uint8_t found[8]; int n=0;
for(uint8_t addr=1;addr<128;addr++) {
    if(HAL_I2C_IsDeviceReady(&hi2c1,addr<<1,1,10)==HAL_OK && n<8) found[n++]=addr;
}
```

Inspect `n` and `found[]` using debugger. Expect DHT20 usually 0x38 and one LCD device. Record the LCD's actual 7-bit address and controller type. If the scan shows no devices, confirm PB8/PB9 **I2C1 remap**, pull-ups, cables and module power.

## E. Calibration checklist

- [ ] NUCLEO-F103RB, SYS Debug = Serial Wire
- [ ] PA5 blink tested, flash repeated successfully
- [ ] TL1 mapping table filled
- [ ] TL2 mapping table filled and compared to TL1
- [ ] All 5 buttons pressed logic verified
- [ ] I2C scan finds expected devices
- [ ] LCD module type / controller determined
- [ ] Set `TL_CODE_*`, `LCD_BACKEND`, `LCD_I2C_ADDRESS`, button polarity
- [ ] Only then: set `TRAFFIC_MAP_CONFIRMED` to 1
