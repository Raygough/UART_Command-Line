# ESP32 Hardware Debugger Shell

A command-line shell that runs on an ESP32 through UART (universal asynchronous receiver-transmitter protocol) and lets you modify hardware register address by typing commands, without reflashing. 

<!-- Your video or GIF of the LED turning on -->

## Example
```
poke 3ff44024 4     opens LED gate
poke 3ff44008 4     LED on
peek 3ff44004       reads value from output register (ON -> 4)
poke 3ff4400c 4     LED off
peek 3ff44004       reads value from output register (OFF -> 0)
```

## Commands
| Command | What it does |
|---|---|
| `peek <address>` | Reads value from a register address |
| `poke <address> <value>` | Writes value to a register address |
| `help` | List of commands on shell |

## How it works
Each input to the shell is a `key`, a single character. combinations of keys are stored in a `line`
(max 255 keys). That line is processed through a `parser` that extracts the shell command and any subsequent
values entered. Based on the command given (peek or poke) we read or write at the address the shell was given
to look at or modify GPIO registers on the ESP32. 

## Build and run
**You'll need:**
- An ESP32 dev board (I used a 30-pin board with an LED on GPIO 2)
- A USB cable
- [VS Code](https://code.visualstudio.com/) with the [PlatformIO](https://platformio.org/) extension

PlatformIO downloads ESP-IDF and the compiler on the first build.

**Steps:**
1. Clone this repo and open the folder in VS Code.
2. Plug in the board.
3. In a PlatformIO terminal, run:
   ```
   pio run -t upload -t monitor
   ```
4. Press **EN** on the board, then type `help`.

## What I learned
1. Verifiying valid address with strtoul
2. Blinking the ESP32's LED from my shell rather than through a breadboard

## Next steps
- [ ] Replace ESP-IDF's UART driver with my own interrupt and ring buffer
- [ ] PWM motor control through a MOSFET