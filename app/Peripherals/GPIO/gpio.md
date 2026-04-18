# GPIO Programming

Luckfox Pico, Luckfox Pico Plus, Luckfox Pico Mini A, Luckfox Pico Mini B

In this chapter, we will learn how to use the sysfs file system to access and control GPIO (General-Purpose Input/Output) pins.

## 1\. GPIO Subsystem [​](https://wiki.luckfox.com/Luckfox-Pico-Plus-Mini/GPIO/\#1-gpio-subsystem "Direct link to 1. GPIO Subsystem")

GPIO (General-Purpose Input/Output) is a type of universal pin that can be controlled by microcontrollers (MCUs) or CPUs. It has various functions, including detecting high or low-level inputs and controlling outputs. In Linux, GPIO pins can be exported to user space and controlled through the sysfs file system, allowing GPIO pins to be used for various purposes such as serial communication, I2C, network communication, voltage detection, and more.

Linux has a dedicated GPIO subsystem driver framework for handling GPIO devices. Through this framework, users can easily interact with the GPIO pins of the CPU. This driver framework supports using pins for basic input and output functions, and input functions also support interrupt detection. This allows developers to easily use GPIO pins for various purposes, providing flexibility and programmability. More detailed information about the GPIO subsystem can be found in the `<Linux Kernel Source>/Documentation/gpio` directory.

## 2\. GPIO Control (Shell) [​](https://wiki.luckfox.com/Luckfox-Pico-Plus-Mini/GPIO/\#2-gpio-control-shell "Direct link to 2. GPIO Control (Shell)")

**2.1 Pin Distribution**

When exporting GPIO pins to user space, pin numbers are typically needed. These pin numbers can be determined using interface diagrams. For example, the pin name for pin 4 is GPIO1\_C7\_d, and the pin number is 55.

1. LuckFox Pico Diagram:
<!-- 
![](https://wiki.luckfox.com/assets/images/LUCKFOX-PICO-GPIO-930638b3efc86ba693a261f5946924ea.jpg) -->

2. LuckFox Pico Mini A/B Diagram:

<!-- ![](https://wiki.luckfox.com/assets/images/LUCKFOX-PICO-MINI-GPIO-d000d5d50133f835cbde5525e7528597.jpg) -->

3. LuckFox Pico Plus Diagram:

<table>
  <thead>
    <tr>
      <th>Pin</th>
      <th>Voltage</th>
      <th>Function1</th>
      <th>Function2</th>
      <th>Function3</th>
      <th>Function4</th>
    </tr>
  </thead>
  <tbody>
      <tr>
      <td>118</td>
      <td></td>
      <td></td>
      <td></td>
      <td>GPIO3_C6_d</td>
      <td></td>
    </tr>
    <tr>
      <td>42</td>
      <td>3.3V</td>
      <td></td>
      <td>UART2_TX_M1</td>
      <td>GPIO1_B2_d</td>
      <td></td>
    </tr>
    <tr>
      <td>43</td>
      <td>3.3V</td>
      <td></td>
      <td>UART2_TX_M1</td>
      <td>GPIO1_B3_u</td>
      <td></td>
    </tr>
    <tr>
      <td>GND</td>
      <td></td>
      <td></td>
      <td></td>
      <td></td>
      <td></td>
    </tr>
    <tr>
      <td>55</td>
      <td>3.3V</td>
      <td>PWM11_IR_M1</td>
      <td>UART4_CTS_M1</td>
      <td>GPIO1_C7_d</td>
      <td></td>
    </tr>
    <tr>
      <td>54</td>
      <td>3.3V</td>
      <td>PWM10_M1</td>
      <td>UART4_RTS_M1</td>
      <td>GPIO1_C6_d</td>
      <td></td>
    </tr>
    <tr>
      <td>53</td>
      <td>3.3V</td>
      <td>PWM9_M1</td>
      <td>UART4_TX_M1</td>
      <td>GPIO1_C5_d</td>
      <td></td>
    </tr>
    <tr>
      <td>52</td>
      <td>3.3V</td>
      <td>PWM8_M1</td>
      <td>UART2_RX_M1</td>
      <td>GPIO1_C4_d</td>
      <td></td>
    </tr>
    <tr>
      <td>GND</td>
      <td></td>
      <td></td>
      <td></td>
      <td></td>
      <td></td>
    </tr>
    <tr>
      <td>58</td>
      <td>3.3V</td>
      <td>PWM0_M1</td>
      <td>SPI0_CS1_M0</td>
      <td>GPIO1_D2_d</td>
      <td>I2C3_SDA_M1</td>
    </tr>
    <tr>
      <td>59</td>
      <td>3.3V</td>
      <td>PWM11_IR_M2</td>
      <td></td>
      <td>GPIO1_D3_d</td>
      <td>I2C3_SCL_M1</td>
    </tr>
    <tr>
      <td>34</td>
      <td>3.3V</td>
      <td>PWM0_M0</td>
      <td></td>
      <td>GPIO1_A2_d</td>
      <td></td>
    </tr>
    <tr>
      <td>48</td>
      <td>3.3V</td>
      <td>PWM2_M2</td>
      <td>SPI0_CS0_M0</td>
      <td>GPIO1_C0_d</td>
      <td></td>
    </tr>
    <tr>
      <td></td>
      <td></td>
      <td></td>
      <td></td>
      <td>GND</td>
      <td></td>
    </tr>
    <tr>
      <td>49</td>
      <td>3.3V</td>
      <td>PWM4_M2</td>
      <td>SPI0_CLK_M0</td>
      <td>GPIO1_C1_d</td>
      <td></td>
    </tr>
    <tr>
      <td>50</td>
      <td>3.3V</td>
      <td>PWM5_M2</td>
      <td>SPI0_MOSI_M0</td>
      <td>GPIO1_C2_d</td>
      <td></td>
    </tr>
    <tr>
      <td>51</td>
      <td>3.3V</td>
      <td>PWM6_M2</td>
      <td>SPI0_MISO_M0</td>
      <td>GPIO1_C3_d</td>
      <td></td>
    </tr>
    <tr>
      <td>4</td>
      <td>3.3V</td>
      <td>PWM1_M0</td>
      <td></td>
      <td>GPIO0_A4_d</td>
      <td></td>
    </tr>
    <tr>
      <td></td>
      <td></td>
      <td></td>
      <td></td>
      <td>GND</td>
      <td></td>
    </tr>
    <tr>
      <td>56</td>
      <td>3.3V</td>
      <td>PWM3_IR_M2</td>
      <td>UART3_TX_M1</td>
      <td>GPIO1_D0_d</td>
      <td></td>
    </tr>
    <tr>
      <td>57</td>
      <td>3.3V</td>
      <td>PWM10_M2</td>
      <td>UART3_RX_M1</td>
      <td>GPIO1_D1_d</td>
      <td></td>
    </tr>
    <tr>
      <td>102</td>
      <td>3.3V</td>
      <td></td>
      <td>UART5_TX_M0</td>
      <td>GPIO3_A6_u</td>
      <td></td>
    </tr>
    <tr>
      <td>103</td>
      <td>3.3V</td>
      <td></td>
      <td>UART5_RX_M0</td>
      <td>GPIO3_A7_u</td>
      <td></td>
    </tr>
    <tr>
      <td></td>
      <td></td>
      <td></td>
      <td></td>
      <td>GND</td>
      <td></td>
    </tr>
    <tr>
      <td>101</td>
      <td>3.3V</td>
      <td>PWM11_IR_M0</td>
      <td>UART5_CTS_M0</td>
      <td>GPIO3_A5_u</td>
      <td>I2C0_SDA_M2</td>
    </tr>
    <tr>
      <td>100</td>
      <td>3.3V</td>
      <td>PWM10_M0</td>
      <td>UART5_RTS_M0</td>
      <td>GPIO3_A4_d</td>
      <td>I2C0_SCL_M2</td>
    </tr>
    <tr>
      <td>98</td>
      <td>3.3V</td>
      <td>PWM9_M0</td>
      <td></td>
      <td>GPIO3_A2_u</td>
      <td></td>
    </tr>
    <tr>
      <td>99</td>
      <td>3.3V</td>
      <td>PWM8_M0</td>
      <td></td>
      <td>GPIO3_A3_u</td>
      <td></td>
    </tr>
    <tr>
      <td></td>
      <td></td>
      <td></td> 
      <td></td>
      <td>GND</td>
      <td></td>
    </tr>
    <tr>
      <td>97</td>
      <td>3.3V</td>
      <td></td>
      <td></td>
      <td>GPIO3_A1_u</td>
      <td></td>
    </tr>
    <tr>
      <td></td>
      <td></td>
      <td></td>
      <td></td>
      <td>NC</td>
      <td></td>
    </tr>
    <tr>
      <td>144</td>
      <td>1.8V</td>
      <td></td>
      <td></td>
      <td>GPIO4_C0_z</td>
      <td>SARADC_IN0</td>
    </tr>
    <tr>
      <td>145</td>
      <td>3.3V</td>
      <td></td>
      <td></td>
      <td>GPIO4_C1_z</td>
      <td>SARADC_IN1</td>
    </tr>
  </tbody>
</table>


The pin numbers corresponding to GPIOs are marked in the pinout diagram, and you can use them directly or calculate them as follows:

- GPIOs are divided into 5 banks: GPIO0 to GPIO4, with each bank having 4 groups, resulting in a total of 32 pins: A0 to A7, B0 to B7, C0 to C7, D0 to D7.

- GPIOs are named in the format GPIO{bank}\_{group}{X}, as shown below:





```text
GPIO0_A0 ~ A7
GPIO0_B0 ~ B7
GPIO0_C0 ~ C7
GPIO0_D0 ~ D7

GPIO1_A0 ~ A7
....
GPIO1_D0 ~ D7
....
GPIO4_D0 ~ D7
```

- The GPIO pin number can be calculated using the following formula:





```text
GPIO pin number calculation formula: pin = bank * 32 + number
GPIO group number calculation formula: number = group * 8 + X
Therefore: pin = bank * 32 + (group * 8 + X)
```









As an example, let's consider GPIO1\_C7\_d, where:


  - `bank` : 1
  - `group` : 2 (A=0, B=1, C=2, D=3)
  - `X` : 7

So, the pin number of GPIO1\_C7\_d is: 1 x 32 + (2 x 8 + 7) = 55

**2.3 Device Directory**

In the `/sys/class/gpio` directory, each GPIO device has its own folder. The folder names are gpio followed by the pin number, for example, `/sys/class/gpio/gpio55` represents pin number 55, which is GPIO1\_C7\_d. You can use the following command to check:

```bash
# echo 55 > /sys/class/gpio/export
# ls /sys/class/gpio/
gpio55   gpiochip96   gpiochip0    gpiochip128  unexport     export       gpiochip32
```

**2.4 Device Attributes**

In these device directories, you can also find control files related to GPIO pins, including direction, value, and interrupts, among others. Each GPIO device directory contains a set of attribute files used to configure and manage GPIO pins. You can use the following command in the GPIO device directory:

1. View the attribute files of GPIO 55 device:





```bash
# echo 55 > /sys/class/gpio/export
# cd gpio55
# ls
value       power       subsystem   active_low
uevent      edge        device      direction
```

2. Attribute Files

Using these attribute files, you can easily configure and control GPIO pins to adapt to different application scenarios and requirements. Some of the key attributes include:

   - Direction (direction):
     - Configured as input: in
     - Configured as output: out
   - Value (value):
     - Output low level: 0
     - Output high level: 1
   - Interrupt edge (edge):
     - Rising edge-triggered: rising
     - Falling edge-triggered: falling
     - Both edge-triggered: both
     - Disable interrupts: none

**2.5 Controlling GPIO Pin Levels**

The device's attribute files serve as an interface for function parameters. For `/sys/class/gpio/gpio55/value`, each time a write operation is performed on the file, it triggers the driver code to modify the level of GPIO pin 55 using the content written as a parameter. Each time a read operation is performed, it triggers the driver code to update the current level of GPIO pin 55 to the `/sys/class/gpio/gpio55/value` file.

1. Export GPIO 55 to user space:





```shell
echo 55 > /sys/class/gpio/export
```

2. Read the level of GPIO1\_C7\_d:





```shell
echo 55 > /sys/class/gpio/export
echo in > /sys/class/gpio/gpio55/direction
cat /sys/class/gpio/gpio55/value
```

3. Control the level of GPIO1\_C7\_d:





```shell
echo out > /sys/class/gpio/gpio55/direction
echo 1 > /sys/class/gpio/gpio55/value
echo 0 > /sys/class/gpio/gpio55/value
```

4. Unexport GPIO 55 from user space:





```shell
echo 55 > /sys/class/gpio/unexport
```


## 3\. GPIO Control (Python Program) [​](https://wiki.luckfox.com/Luckfox-Pico-Plus-Mini/GPIO/\#3-gpio-control-python-program "Direct link to 3. GPIO Control (Python Program)")

In the previous sections, we demonstrated how to use the `echo` command to modify device files to achieve device control. Next, we will implement GPIO control using a Python program.

**3.1 Complete Code**

The following program enables the control and reading of GPIO pin levels.

```python
from periphery import GPIO
import time

Write_Pin = 55
Read_Pin = 54

Write_GPIO = GPIO(Write_Pin, "out")
Read_GPIO = GPIO(Read_Pin, "in")

try:
    while True:
        try:
            Write_GPIO.write(True)
            pin_state = Read_GPIO.read()
            print(f"Pin state: {pin_state}")

            Write_GPIO.write(False)
            pin_state = Read_GPIO.read()
            print(f"Pin state: {pin_state}")

            time.sleep(1)

        except KeyboardInterrupt:
            Write_GPIO.write(False)
            break

except IOError:
    print("Error")

finally:
    Write_GPIO.close()
    Read_GPIO.close()
```

**3.2 Configure GPIO Direction**

This code segment uses the `periphery` library to open two GPIO pins in Python. `Write_GPIO` is used for output, and `Read_GPIO` is used for input.

```python
Write_GPIO = GPIO(Write_Pin, "out")
Read_GPIO = GPIO(Read_Pin, "in")
```

**3.3 Control Pin Output Level**

This code segment uses the `Write_GPIO` object to write a logic value of True to the GPIO pin to set the pin output to a high level. Writing a logic value of False to the GPIO pin sets the pin output to a low level.

```python
Write_GPIO.write(True)
....
Write_GPIO.write(False)
```

**3.4 Control Pin Read Level**

This code reads the state of the `Read_GPIO` pin and prints it. `Read_GPIO.read()` returns the level state of the pin (True for high level, False for low level).

```python
pin_state = Read_GPIO.read()
print(f"Pin state: {pin_state}")
```

**3.5 Running the Program**

1. Use the vi tool in the terminal to create a Python file, paste the Python program, and save it.





```text
# nano gpio.py
```

2. Run the program.





```text
# python3 gpio.py
```


## 4\. GPIO Control (C Program) [​](https://wiki.luckfox.com/Luckfox-Pico-Plus-Mini/GPIO/\#4-gpio-control-c-program "Direct link to 4. GPIO Control (C Program)")

In the previous sections, we demonstrated how to control GPIO using the `echo` command and Python programs. Additionally, you can also use the `vi` editor to modify files, but be cautious about user permissions when making changes. Moreover, we can use C library functions or system calls to read and write device files for device control. Please note that to run programs on specific embedded systems, it's often necessary to use cross-compilation tools to compile the code and generate executable files that can run on the target development board. Let's explore the specific implementation steps together.

**4.1 Complete Code**

With the following program, you can control the GPIO pin levels.

```c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int gpio_pin;

    printf("Please enter the GPIO pin number: ");
    scanf("%d", &gpio_pin);

    FILE *export_file = fopen("/sys/class/gpio/export", "w");
    if (export_file == NULL) {
        perror("Failed to open GPIO export file");
        return -1;
    }
    fprintf(export_file, "%d", gpio_pin);
    fclose(export_file);

    char direction_path[50];
    snprintf(direction_path, sizeof(direction_path), "/sys/class/gpio/gpio%d/direction", gpio_pin);
    FILE *direction_file = fopen(direction_path, "w");
    if (direction_file == NULL) {
        perror("Failed to open GPIO direction file");
        return -1;
    }
    fprintf(direction_file, "out");
    fclose(direction_file);

    char value_path[50];
    char cat_command[100];
    snprintf(value_path, sizeof(value_path), "/sys/class/gpio/gpio%d/value", gpio_pin);
    snprintf(cat_command, sizeof(cat_command), "cat %s", value_path);
    FILE *value_file = fopen(value_path, "w");
    if (value_file == NULL) {
        perror("Failed to open GPIO value file");
        return -1;
    }

    for (int i = 0; i < 3; i++) {
        fprintf(value_file, "1");
        fflush(value_file);

        system(cat_command);
        sleep(1);

        fprintf(value_file, "0");
        fflush(value_file);

        system(cat_command);
        sleep(1);
    }

    fclose(value_file);

    FILE *unexport_file = fopen("/sys/class/gpio/unexport", "w");
    if (unexport_file == NULL) {
        perror("Failed to open GPIO unexport file");
        return -1;
    }
    fprintf(unexport_file, "%d", gpio_pin);
    fclose(unexport_file);

    return 0;
}
```

**4.2 Exporting a Pin to User Space**

This code reads the user-input pin number, opens the `/sys/class/gpio/export` file, and writes that number to it, achieving the export operation for a GPIO pin.

```c
printf("Please enter the GPIO pin number: ");
scanf("%d", &gpio_pin);

FILE *export_file = fopen("/sys/class/gpio/export", "w");
if (export_file == NULL) {
    perror("Failed to open GPIO export file");
    return -1;
}
fprintf(export_file, "%d", gpio_pin);
fclose(export_file);
```

**4.3 Configuring GPIO Direction**

This code opens the `/sys/class/gpio/gpiox/direction` file and writes "out" to ensure that the GPIO pin is set to output mode. If you want to configure it as an input, you would write "in" instead.

```c
char direction_path[50];
snprintf(direction_path, sizeof(direction_path), "/sys/class/gpio/gpio%d/direction", gpio_pin);
FILE *direction_file = fopen(direction_path, "w");
if (direction_file == NULL) {
    perror("Failed to open GPIO direction file");
    return -1;
}
fprintf(direction_file, "out");
fclose(direction_file);
```

**4.4 Controlling Pin Output Level**

This code is used to control the GPIO pin's logic level. First, you need to open the `/sys/class/gpio/gpiox/value` file, which is used to set the GPIO pin's logic level. In a loop, we control the pin by sequentially writing "1" and "0" to the file. Then, we use the `cat` command to check the value stored in the `value` file to verify if the write was successful.

Note that the standard C library typically uses buffers to improve the efficiency of file operations rather than writing data to disk files immediately after each write. This means that even though you use `fprintf` to write data, the data may be temporarily held in the buffer and not immediately written to the file. If you want to ensure that data is written to the file immediately, you can use the `fflush` function to flush the buffer, which forces the data in the buffer to be written to the file, or use the `fopen->fprintf->fclose` approach for each write.

```c
char value_path[50];
char cat_command[100];
snprintf(value_path, sizeof(value_path), "/sys/class/gpio/gpio%d/value", gpio_pin);
snprintf(cat_command, sizeof(cat_command), "cat %s", value_path);
FILE *value_file = fopen(value_path, "w");
if (value_file == NULL) {
    perror("Failed to open GPIO value file");
    return -1;
}

for (int i = 0; i < 3; i++) {
    fprintf(value_file, "1");
    fflush(value_file);

    system(cat_command);
    sleep(1);

    fprintf(value_file, "0");
    fflush(value_file);

    system(cat_command);
    sleep(1);
}

fclose(value_file);
```

**4.5 Unexporting a Pin**

This code opens the `/sys/class/gpio/unexport` file and writes the GPIO pin's number to it, achieving the unexport operation for a GPIO pin.

```c
FILE *unexport_file = fopen("/sys/class/gpio/unexport", "w");
if (unexport_file == NULL) {
    perror("Failed to open GPIO unexport file");
    return -1;
}
fprintf(unexport_file, "%d", gpio_pin);
fclose(unexport_file);
```

**4.6 Cross-Compilation**

1. Specify the Cross-Compilation Tool

First, you need to add the path to the cross-compilation tool to the system's `PATH` environment variable so that you can use the cross-compilation tool from anywhere. You can add the following line to your shell configuration file (usually `~/.bashrc` or `~/.bash_profile` or `~/.zshrc`, depending on your shell). Note that the path after `PATH=` should point to the directory where the cross-compilation tool is located.

   - gcc path





     ```text
     <SDK Directory>/tools/linux/toolchain/arm-rockchip830-linux-uclibcgnueabihf/bin/arm-rockchip830-linux-uclibcgnueabihf-gcc
     ```

   - Open the shell configuration file.





     ```shell
     vi ~/.bashrc
     ```

   - Add the path of the cross-compilation tool to the system's PATH environment variable. Replace `<SDK Directory>` with your own SDK path, such as `/home/luckfox/luckfox-pico/`.





     ```shell
     export PATH=<SDK Directory>/tools/linux/toolchain/arm-rockchip830-linux-uclibcgnueabihf/bin:$PATH
     ```

   - Reload the shell configuration file to apply the changes:





     ```shell
     source ~/.bashrc
     ```
2. Compile the Program Using the Cross-Compilation Tool





```shell
arm-rockchip830-linux-uclibcgnueabihf-gcc gpio.c -o gpio
```

3. After successful cross-compilation, an executable file that can run on the development board will be generated in the current directory.





```text
# ls
gpio  gpio.c
```


**4.7 Running the Program**

1. File Transfer

First, transfer the `gpio` program from the virtual machine to Windows, and then transfer it to the development board via TFTP or ADB. Here are the steps to transfer the file from Windows to the development board using ADB:





```text
adb push path_to_file destination_on_development_board

eg: (Transferring the `gpio` file from the current directory to the root directory of the development board)
adb push gpio /
```

2. Running the Program

Modify the permissions of the `gpio` file and then run the program:





```text
# chmod 777 gpio
# ./gpio
```
