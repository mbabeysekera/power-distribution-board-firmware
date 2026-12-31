# power-distribution-board-firmware

Arduino Nano firmware that shows the DC current draw on a 16x2 LCD and switches
four output channels from a rotary encoder menu.

## Wiring

| Part                        | Nano pin                     |
|-----------------------------|------------------------------|
| LCD (I2C, address 0x27)     | SDA = A4, SCL = A5           |
| Encoder CLK / DT / SW       | D2 / D3 / D4                 |
| ACS712-05B output           | A0 (AREF tied to 5 V)        |
| Channels 1-4 (high-side)    | D5, D6, D7, D8 (HIGH = on)   |

Pins, sensor sensitivity and switching polarity are set in `config.h`.

Drive each load through a transistor high-side switch, never directly from a
Nano pin. Each driver needs a resistor that holds it off while the Nano is in
reset, and each relay coil needs a flyback diode.

## Use

- The home screen shows the current and which channels are on.
- Turn or press the knob to open the menu.
- Turn to choose a channel, `All ON`, `All OFF` or `Back`, then press.
- The menu closes after 10 s without input.

All channels are off after power-up.

### Current reading

The zero point is fixed at the sensor's nominal mid-point, and it is not
adjusted at power-up, so the board's own draw is included. Expect errors of
around 0.1 A: one ADC step of the ACS712-05B is about 26 mA.

## Build

Needs the `LiquidCrystal I2C` library by Frank de Brabander.

```
arduino-cli compile -b arduino:avr:nano .
arduino-cli upload -b arduino:avr:nano -p COM13 .
```

The LCD text is mirrored to the serial port at 115200 baud.

**AREF warning:** 5 V is wired to AREF, so any sketch on this board must call
`analogReference(EXTERNAL)` before its first `analogRead()`.
