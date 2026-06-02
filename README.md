# TPMS Receiver unit

This is my realization of TPMS Receiver, made with STM32 and CC1101.  
I implemented only one protocol for my car, but you can easily can add yours.  

## Code

Designed in STM32CubeIDE. Added some Python scripts to creating arrays for bitmaps and fonts (folder "py").  
Also working on EEPROM Editor.  

## Schematics, PCB

Device was designed for Gainta G200MF enclosure with long USB-C socket and pigtail for antenna.  
You can find my project for Proteus 9 and exported pdf & grb files in "Schematic & PCB" folder.  

If you want to use this project somehow, please add my credentials or reference as "Rinon Ninqueon".

## Features

* Multiple TPMS protocols can be used (but one one same time for all sensors).
* EEPROM for store protocol settings, IDs, and expressions for converting values ​​from sensors.
* Supports pressure, temperature. Also battery, but still not tested.
* Receive 5 sensors, can switch between two sets in settings (summer/winter tires set)
* USB support for TPMS Android app like Deelife or so.
* SH1122 display support, but cant work without.
* Graphs for pressure and temperature for 32 minutes.
* And more less interesting...

## Implemented protocols

* Schrader 52933-C1100 (Hyundai Creta 1G)

## Controls

It works even without display, but uncomfortable.  
Device has three main screens:  

* Home screen - car image with pressure and temperature values.
* Tire change screen - 5 tires with circle arrows.
* ID change screen - 4 tires with ID near them.

Press Left/Right to switch between them.  
Press Exit to switch to Home screen.  
Press Menu to Enter screen.  
Long press Menu on Home Screen to enter Main Menu.  

| Screen  | Left/Right | Menu | Exit | Description |
| ------- | ---------- | ---- | ---- | ----------- |
| Home | Select Wheel | Graph Screen | Exit | Line from wheel will be blinking |
| Change | Select Wheels to change | Change ID between two wheels | Exit | Line between two wheels will appear |
| ID | Select Wheel | ID Scan Mode | Exit | Wheel will be blinking |
| Graph | Select Wheel | Switch pressure/temperature | Exit | Graph for 32 minutes |
| ID Scan | Scroll up/down | Select ID | Exit | Table for 8 sensors in real time, without ID filtering |
| Menu | Scroll up/down or change settings | Select settings | Exit/Deselect | Device settings |
| ID Editor | Scroll up/down or change character | Select ID/Character | Exit/Deselect | Current sensors ID, available from Main Menu |

## EEPROM structure

<details>

<summary>(Click to expand) EEPROM contains devise settings, sensors ID, protocol description and settings.</summary>

| Address  | Length | Data | Description |
| -------- | ------ | ---- | ----------- |
| 0x0000   | 4 | 0x54 0x50 0x4D 0x53 | "TPMS" Header |
| 0x0004   | 1 | 24 | Preferences Marker |
| 0x0005   | 6 | 0x00 0x00 0x0 0x00 0x00 0x00 | Preferences |
| -------- | ------ | ---- | ----------- |
| 0x000B   | 1 | 0x07 | ID Marker  |
| -------- | ------ | ---- | Summer ID set |
| 0x000C   | 1 | 0x00 | Front Left |
| 0x000D   | 4 | 0x00000000 | ID |
| 0x0011   | 1 | 0x01 | Front Right |
| 0x0012   | 4 | 0x00000000 | ID |
| 0x0016   | 1 | 0x02 | Rear Left |
| 0x0017   | 4 | 0x00000000 | ID |
| 0x001B   | 1 | 0x03 | Rear Right |
| 0x001C   | 4 | 0x00000000 | ID |
| 0x0020   | 1 | 0x04 | Spare |
| 0x0021   | 4 | 0x00000000 | ID |
| -------- | ------ | ---- | Winter ID set |
| 0x0025   | 1 | 0x10 | Front Left |
| 0x0026   | 4 | 0x00000000 | ID |
| 0x002A   | 1 | 0x11 | Front Right |
| 0x002B   | 4 | 0x00000000 | ID |
| 0x002F   | 1 | 0x12 | Rear Left |
| 0x0030   | 4 | 0x00000000 | ID |
| 0x0034   | 1 | 0x13 | Rear Right |
| 0x0035   | 4 | 0x00000000 | ID |
| 0x0039   | 1 | 0x14 | Spare |
| 0x003A   | 4 | 0x00000000 | ID |
| -------- | ------ | ---- | ----------- |
| 0x003E   | 1 | 0xFE | CRC Marker |
| 0x003F   | 1 | 0x00 | XOR8 CRC 0x000C-0x0021 |
| -------- | ------ | ---- | ----------- |
| 0x0040   | 1 | 0x19 | Protocols Marker |
| 0x0041   | 1 | 0x01 | Protocols Count |
| -------- | ------ | ---- | Address Table |
| 0x0042   | 2 | 0x0044 | Protocol Address |
| -------- | ------ | ---- | Protocol Description |
| Addr + 0x00 |  1 | 0x00        | Protocl ID |
| Addr + 0x01 |  1 | 0x00        | Decoder<br>0 = Manchester<br>1 = PCM (not implemented)  |
| Addr + 0x02 |  1 | 0x09        | Packet Length |
| Addr + 0x03 |  2 | 0x0000      | Manchester High Level Length (ms)  |
| Addr + 0x05 |  2 | 0x0000      | Manchester Low Level Length (ms)   |
| Addr + 0x07 | 47 | 0x00 - 0x00 | CC1101 Registers  |
| Addr + 0x36 | 32 | 0x00 - 0x00 | Protocol Name |
| Addr + 0x56 |  1 | 0x01 | Number of data fields |
| Field + 0x00 | 1 | 0x00 | Field bit length |
| Field + 0x01 | 1 | 0x00 | Field destination & type<br>(field & 0xF0) >> 4 = destination<br>field & 0x0F = type |
| Field + 0x02 | 1 | 0x00 | Expression length |
| Field + 0x03 | Len | 0x00 | Expression |
| Field + M   | 1 | 0x00 | CRC1 type |
| Field + M+1 | 1 | 0x00 | CRC1 start |
| Field + M+2 | 1 | 0x00 | CRC1 length |
| Field + M+3 | 1 | 0x00 | CRC2 type |
| Field + M+4 | 1 | 0x00 | CRC2 start |
| Field + M+5 | 1 | 0x00 | CRC2 length |
| -------- | ------ | ---- | ----------- |
| N           | 1 | 0xFE          | CRC Marker |
| N+1         | 1 | 0x00          | XOR 8 CRC 0x0041-N-1 |

</details>

## Stack and Expressions

Data from sensor received if uint8_t array. You can manipulate every bit to convert values.  
First, set bit length. And then field destination and field type:  

<details>

<summary>(Click to expand) Destinations</summary>

| Value | Destination |
| ----- | ----------- |
| 0x00  | Skip        |
| 0x01  | ID          |
| 0x02  | Pressure    |
| 0x03  | Temperature |
| 0x04  | Flags (Do not use!!!) |
| 0x05  | Battery (Not tested) |
| 0x07  | CRC1        |
| 0x08  | CRC2        |

</details>
<details>

<summary>(Click to expand) Types</summary>

| Value | Type |
| ----- | ----------- |
| 0x00  | None (skip) |
| 0x01  | Byte[4]     |
| 0x02  | uint8_t     |
| 0x04  | uint16_t    |
| 0x05  | uint32_t    |
| 0x06  | float       |
| 0x42  | int8_t     |
| 0x44  | int16_t    |
| 0x45  | int32_t    |
| 0x80  | use data from sensor |

</details>

Here you can use only first 6 types (4 bits).  
Next, create expression for stack calculator. Stack depth is only 4. Stack is not cleared on exit.  
Use like this:  
```
Operand Type [Data]  
```
Data used only in RAW and PUSH operand. Set bit 0x80 for using data from sensor.  
Here you can use all types available.  

<details>

<summary>(Click to expand) Operands</summary>

| Value | Operand |
| ----- | ------- |
| 0x00  | RAW     |
| 0x01  | PUSH    |
| 0x02  | POP     |
| 0x03  | ADD     |
| 0x04  | SUB     |
| 0x05  | MULT    |
| 0x06  | DIV     |
| 0x07  | AND     |
| 0x08  | OR      |
| 0x09  | NOT     |
| 0x0A  | XOR     |
| 0x0B  | LSH     |
| 0x0C  | RSH     |

</details>

Binary operand works like this:  
```
var1 = POP
var2 = POP
PUSH = var2 OPERAND var1
```

#### Example

Example:  
```
01 82 01 02 06 04 02 02 02
```

Explanation:  
* 01 82 = PUSH uint8_t from sensor to stack
* 01 02 06 = PUSH uint8_t 06 to stack
* 04 02 = SUB = sensor - 06
* 02 02 = POP uint8_t

#### CRC

| Value | CRC Type |
| ----- | -------- |
| 0x00  | None     |
| 0x01  | SUM 8bit |
| 0x02  | XOR 8bit |

## Internal data types

This is how data stored in memory.

| Data | Type |
| ---- | ---- |
| Pressure | PSI * 2 |
| Temperature | T°С + 50 |
| Flags | My Own Flags.<br>Do not use it. |
| Battery | 0-100% |

## Used Libraries:

* https://github.com/victornpb/manch_decode
* https://github.com/pkarsy/CC1101_RF
* https://github.com/SumanSynth/at24cxx
* https://github.com/mikhail-tsaryov/SH1122-STM32-HAL-Driver

## Useful Links:

* https://habr.com/ru/companies/ruvds/articles/714476/
* https://4pda.to/forum/index.php?showtopic=1004199&st=1280#entry132287707
* https://pypi.org/project/tpms/
* https://www.hackster.io/jsmsolns/arduino-tpms-tyre-pressure-display-b6e544
* https://habr.com/ru/articles/516460/

