# __Example: *vl53l7cx_simple_ranging*__

How to use the VL53L7CX part API.

It illustrates it by getting ToF values and displaying it on a terminal.


## __1. Detailed scenario__

__Initialization phase__: At main program start, the `mx_system_init()` function is called. It initializes the peripherals, nonvolatile memory (such as flash memory, NVM, or external memories), MPU regions (if applicable), the system clock, and the SysTick.

The application executes the following __example steps__:

__Step 1__: Initializes and configure the VL53L7CX handle.

__Step 2__: Reads the values of the distance, ambient, signal, and status for each cell of ToF and displays them on a terminal.

__End of example__: It is an endless example that loops infinitely on step 2

You can follow these execution steps in the terminal logs:

```text
[INFO] Step 1: VL53L7CX sensor init completed
[INFO] Step 1: VL53L7CX sensor configuration completed
[INFO] Step 1: VL53L7CX sensor start completed
[INFO] Step 2: VL53L7CX[00] = Distance:0010mm, Ambient:00005kcps/spad, Signal:05194kcps/spad, Status:006
[INFO] Step 2: VL53L7CX[01] = Distance:0015mm, Ambient:00000kcps/spad, Signal:01302kcps/spad, Status:006
[INFO] Step 2: VL53L7CX[02] = Distance:0025mm, Ambient:00000kcps/spad, Signal:01021kcps/spad, Status:006
[INFO] Step 2: VL53L7CX[03] = Distance:0037mm, Ambient:00000kcps/spad, Signal:01032kcps/spad, Status:006
```


## __2. Example configuration__

This example demonstrates the following driver:

- Part vl53l7cx.c/.h
- Part vl53l7cx/interfaces/i2c/vl53l7cx_io.c/.h


In this example, the VL53L7CX component is configured to work at 5 Hz in continuous mode with a resolution of 4x4. Moreover, ambient and signals features are enabled.


## __3. Hardware environment and setup__

### __3.1. Generic Setup__

This section describes the hardware setup principles that apply to any board.

### __3.2. Specific board setups__

<details>
<summary>On STM32C5 series.</summary>
  <summary>On board NUCLEO-C562RE.</summary>

  | Board connector | MCU pin | Signal name | ARDUINO <br> connector pin |
  | :-------------: | :-----: | :---------: | :------------------------: |
  |      CN5-10     |   PB6   |  I2C1_SCL   |  ARDUINO CONNECTOR - D15   |
  |      CN5-9      |   PB7   |  I2C1_SDA   |  ARDUINO CONNECTOR - D14   |
  |      CN9-6      |   PB4   |  LPn        |  ARDUINO CONNECTOR - D5    |
  |      CN9-4      |   PB3   |  I2C_RST    |  ARDUINO CONNECTOR - D3    |

</details>

## __4. Software setup__

To create a functional project, complete the following steps:
- Select the appropriate IoC2 file based on the combination of NUCLEO and X-NUCLEO boards. For example, use c562re_53l7a1_vl53l7cx_simple_ranging.ioc2 for NUCLEO-C562RE and X-NUCLEO-53L7A1.
- Open the IoC2 file with STM32CubeMX2.
- Select the preferred toolchain and generate the source code.
- Copy the main.c, main.h, example.c, and example.h files into the project folder of the generated code.
- Open the Integrated Development Environment (IDE), add the example.c and example.h files to the project.
- Add the USE_TRACE=1 to the global variables of the project.
- Increase the stack size up to 0x1000.
- Compile the project.

## __5. Troubleshooting__

No specific debug tips.


## __6. See Also__

More information about VL53L7CX part driver can be found in the [VL53L7CX Part Driver](https://dev.st.com/stm32cube-docs/part-drivers-vl53l7cx/1.0.1/en/index.html)

More information about the STM32 ecosystem can be found in the [STM32 MCU Developer Zone](https://www.st.com/content/st_com/en/stm32-mcu-developer-zone.html).


## __7. License__

Copyright (c) 2026 STMicroelectronics.

This software is licensed under terms that can be found in the LICENSE file in the root directory
of this software component.
If no LICENSE file comes with this software, it is provided AS-IS.

