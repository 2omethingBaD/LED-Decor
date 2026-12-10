
# LED Decor User and Assembly Guide

This project is designed to create an interactive, customizable LED decoration while introducing users to the fundamentals of electronics, soldering, and embedded systems.

Whether you're assembling a tea light, Christmas ornament, or another compatible LED decor design, this guide will help you assemble, operate, and customize your project.

![LED Tea Light Banner](img/12.png)
![LED Ornament Banner](img/Copy%20of%20Take%20This....png)

---

## Table of Contents

- [Features](#features)
- [Assembly](#assembly)
  - [The Microcontroller](#the-microcontroller)
  - [The Button, JST Connector, and 5V Linear Regulator](#the-button-jst-connector-and-5v-linear-regulator)
  - [The IR Receiver](#the-ir-receiver)
  - [The Photoresistor](#the-photoresistor)
  - [The LEDs and Resistors](#the-leds-and-resistors)
- [Operation and Functions](#operation-and-functions)
  - [IR Remote Control](#ir-remote-control)
  - [Creating and Saving Custom Colors](#creating-and-saving-custom-colors)
  - [Room Light Detection](#room-light-detection)
- [Troubleshooting](#troubleshooting)
- [Other Notes](#other-notes)

---

## Features

- **Wireless Control** – Control your LED decoration using the included 44-button infrared remote.
- **Adjustable Brightness** – Increase or decrease the brightness of the LEDs.
- **RGB Color Control** – Choose from preset colors or create your own custom colors.
- **Custom Color Storage** – Save your favorite custom colors using the DIY memory slots.
- **Special Animations** – Choose from effects including candle flickering, falling snowflakes, twinkling stars, and rainbow cycling.
- **Adjustable Animation Speed** – Speed up, slow down, or pause supported animations.
- **Ambient Light Detection** – Use the integrated photoresistor to enable light-reactive functionality.
- **Flexible LED Configuration** – Populate as many or as few LED positions as desired within the PCB's supported configuration.
- **Reprogrammable Microcontroller** – Modify the open-source ATtiny85 firmware to create your own colors, animations, and remote-control functions.
- **System Reset** – Manually restart the system using the onboard RESET button.

---

## Assembly

> These assembly instructions apply to all compatible LED decor PCB designs. The physical layout of components may vary depending on the design.

You can complete these steps in any order, although soldering shorter components before taller components is recommended.

Always disconnect the power source before soldering, installing, or removing components.

<a id="the-microcontroller"></a>
<details>
<summary><strong>The Microcontroller</strong></summary>

<br>

The **ATtiny85** used in this project includes an optional 8-pin DIP socket, allowing the open-source firmware to be modified and re-flashed without desoldering the microcontroller.

![ATtiny85 and 8-pin DIP socket](img/32.png)

Although the DIP socket itself is not electrically polarized, it is recommended to align its notch with the corresponding marking on the PCB to make identifying the correct microcontroller orientation easier.

When installing the ATtiny85:

- Locate the small circular indentation on the microcontroller.
- Align it with the corresponding circle marking on the PCB.
- Carefully insert the microcontroller into the DIP socket or solder it directly onto the PCB.

Incorrect orientation may permanently damage the microcontroller or other components.

When removing the ATtiny85 from its socket, use an IC extraction tool or carefully lift each end in small increments using tweezers to avoid bending or damaging its pins.

![ATtiny85 orientation](img/33.png)
![ATtiny85 installation](img/34.png)

> **Did You Know?**
>
> The ATtiny85 is an 8-bit microcontroller with only 8 KB of flash memory, 512 bytes of SRAM, and 512 bytes of EEPROM. Despite its small size, it can process infrared signals, control RGB lighting, generate animations, and monitor environmental light levels.

</details>

---

<a id="the-button-jst-connector-and-5v-linear-regulator"></a>
<details>
<summary><strong>The Button, JST Connector, and 5V Linear Regulator</strong></summary>

<br>

### 5V Linear Regulator

The **5 V linear voltage regulator** should be installed in the footprint labeled **REG**, with its back facing the double line printed on the PCB.

The regulator is orientation-sensitive, so verify its placement before soldering.

### JST Connector

Install the **JST connector** in its corresponding rectangular footprint, with the larger section facing outward as shown in the assembly images.

The connector should fit within the boundaries of the printed footprint.

### Reset Button

Install the momentary push button in the footprint labeled **RESET**.

The included 2-pin reset button is not polarized and can be installed in either direction.

This button allows the microcontroller to be restarted manually for troubleshooting.

![Regulator, JST connector, and button placement](img/37.png)
![Regulator, JST connector, and button installation](img/38.png)

> **Did You Know?**
>
> A linear voltage regulator maintains a stable output voltage when supplied with an appropriate input voltage. Unlike switching regulators, linear regulators dissipate excess electrical energy as heat. This is why supplying the correct input voltage is important for both efficiency and component safety.

</details>

---

<a id="the-ir-receiver"></a>
<details>
<summary><strong>The IR Receiver</strong></summary>

<br>

The **infrared (IR) receiver** should be installed in the footprint labeled **IR**, with the sensor facing the semicircular marking printed on the PCB.

The IR receiver is orientation-sensitive. Installing it backward may prevent it from functioning or damage the component.

For reliable operation, ensure the receiver is not obstructed by other components, decorations, or the enclosure.

![IR receiver orientation](img/39.png)
![IR receiver installation](img/40.png)

> **Did You Know?**
>
> Infrared remote controls communicate using pulses of invisible infrared light. Each button transmits an encoded signal that the microcontroller interprets as a specific command.
>
> Although infrared light is invisible to the human eye, some smartphone cameras can detect it. Try pointing your remote at your phone's camera and pressing a button!

</details>

---

<a id="the-photoresistor"></a>
<details>
<summary><strong>The Photoresistor</strong></summary>

<br>

The **photoresistor**, also known as a light-dependent resistor (LDR), should be installed in the footprint labeled **PHOTO**.

The photoresistor is not polarized and can be installed in either direction.

It is recommended to install the photoresistor on the back of the PCB, as shown below, to reduce interference from the decoration's own LEDs.

Ensure the photoresistor is still exposed to the surrounding room light.

![Photoresistor placement](img/35.png)
![Rear-mounted photoresistor](img/36.png)

> **Did You Know?**
>
> A photoresistor changes its electrical resistance depending on how much light reaches its surface.
>
> - Brighter environments generally produce lower resistance.
> - Darker environments generally produce higher resistance.
>
> By measuring the voltage in a circuit containing a photoresistor, a microcontroller can estimate surrounding light levels. Similar technology is used in automatic night lights, streetlights, and light-sensitive electronic devices.

</details>

---

<a id="the-leds-and-resistors"></a>
<details>
<summary><strong>The LEDs and Resistors</strong></summary>

<br>

### Resistors

Carefully match each resistor to its corresponding footprint on the PCB.

Resistors are not polarized and can be installed in either direction. However, different resistor values perform different functions, so verify each resistor's value before soldering.

Resistor values can be identified using their colored bands or by measuring them with a multimeter before installation.

### RGB LEDs

This project uses **common-cathode RGB LEDs**.

Unlike resistors, LEDs are polarized and must be installed in the correct orientation.

For the RGB LEDs included in this kit:

- The longest leg is the common cathode (−).
- Align the longest leg with the hole marked **−** on the PCB.
- Carefully insert the remaining legs into their corresponding holes without crossing them.

If using replacement RGB LEDs, verify their pinout before installation, as not all RGB LEDs share the same pin configuration.

The LEDs are wired in parallel, allowing you to populate as many or as few LED positions as desired within the PCB's supported configuration while preserving functionality.

![RGB LED and resistor orientation](img/41.png)
![RGB LED and resistor installation](img/42.png)

> **Did You Know?**
>
> An RGB LED contains three separate light-emitting diodes inside a single package: red, green, and blue.
>
> By adjusting the relative brightness of these three colors, the microcontroller can produce a wide range of additional colors through a process called additive color mixing.
>
> | Red | Green | Blue | Resulting Color |
> | --- | --- | --- | --- |
> | On | Off | Off | Red |
> | Off | On | Off | Green |
> | Off | Off | On | Blue |
> | On | On | Off | Yellow |
> | On | Off | On | Magenta |
> | Off | On | On | Cyan |
> | On | On | On | White |
> | Off | Off | Off | Off |
>
> Intermediate colors can be created using **Pulse Width Modulation (PWM)**, which rapidly switches an LED on and off to control its perceived brightness.
>
> Resistors help limit electrical current and prevent LEDs from drawing excessive power.

</details>

---

## Operation and Functions

### IR Remote Control

All compatible LED decor designs include a **44-button infrared remote control** with pre-programmed functions.

![44-button IR remote control function guide](img/28.png)

| Function | Description |
| --- | --- |
| Power | Turn the LED lighting on or off. |
| Brightness Adjustment | Increase or decrease LED brightness. |
| Animation Pause | Pause the current animation. |
| Preset Solid Colors | Select from pre-programmed RGB colors. |
| DIY Color Adjustment | Independently adjust color channels to create custom colors. |
| DIY Color Save | Enter the custom color-saving mode. |
| DIY Save Slots | Save and recall custom colors. |
| Candle Flicker | Simulate the irregular flickering of a candle flame. |
| Snowflake Animation | Display the pre-programmed snowflake lighting effect. |
| Star Twinkling | Simulate the twinkling appearance of stars. |
| Rainbow Cycling | Cycle through a range of RGB colors. |
| Animation Speed | Increase or decrease the speed of supported animations. |
| Room Light Sensor | Enable or disable ambient light-reactive functionality. |

All remote-control functions can be modified through the open-source ATtiny85 firmware.

---

### Creating and Saving Custom Colors

The DIY color functionality allows you to create and store your own RGB color combinations.

To create and save a custom color:

1. Select or create a solid color using the remote.
2. Use the DIY color adjustment buttons to adjust the individual color channels.
3. Once satisfied with your custom color, press the **DIY Color Save** button.
4. The LEDs will flash blue, indicating that the system has entered DIY saving mode.
5. Press one of the available DIY save slot buttons to save your custom color.
6. Recall your saved color by pressing its corresponding DIY slot button during normal operation.

Repeat this process whenever you want to replace an existing custom color.

> **Did You Know?**
>
> Microcontrollers can use a type of non-volatile memory called EEPROM to store small amounts of information even when power is disconnected. EEPROM is commonly used to save device settings, calibration values, and user preferences.

---

### Room Light Detection

The integrated photoresistor allows the LED decoration to react to changes in surrounding light levels.

Use the **Room Light Sensor** button on the remote to enable or disable this feature.

For the best results:

- Keep the photoresistor exposed to surrounding light.
- Avoid pointing the decoration's LEDs directly toward the photoresistor.
- Avoid covering the photoresistor with decorative materials.
- Mount the photoresistor on the back of the PCB when possible.

The light-reactive behavior can also be customized by modifying the ATtiny85 firmware.

---

## Troubleshooting

If your LED decoration is not functioning as expected, review the following common issues before replacing any components.

| Problem | Possible Solution |
| --- | --- |
| The decoration does not turn on. | Check the power source, power switch, JST connection, and regulator orientation. |
| None of the LEDs illuminate. | Check the ATtiny85 orientation, LED polarity, resistor placement, and solder joints. |
| Only some LEDs illuminate. | Inspect the affected LEDs and their solder connections. |
| Incorrect colors are displayed. | Verify the RGB LED pinout, orientation, resistor placement, and solder joints. |
| The remote does not respond. | Check the remote battery, IR receiver orientation, and whether the receiver is obstructed. |
| The light sensor behaves unexpectedly. | Ensure the photoresistor is not being directly illuminated by the decoration's LEDs. |
| The decoration freezes or stops responding. | Press the onboard RESET button. |
| The system behaves unexpectedly after reprogramming. | Verify the modified firmware or re-upload the original source code using a compatible programmer. |

Always disconnect the power source before inspecting, adjusting, or replacing soldered components.

> **Helpful Tip:** A multimeter is one of the most useful tools for troubleshooting electronics. It can measure voltage, resistance, and continuity, helping you identify short circuits, incorrect resistor values, and faulty electrical connections.

---

## Other Notes

- The **8-pin DIP socket** is optional but recommended for users who want to experiment with the ATtiny85 firmware.
- The included **resistors, photoresistor, and 2-pin reset button** are not polarized.
- The **ATtiny85, RGB LEDs, voltage regulator, and IR receiver** must be installed in their correct orientations.
- The parallel LED configuration allows individual LED positions to remain unpopulated without interrupting the remaining LEDs.
- Disconnect the power source before removing or reprogramming the microcontroller.
- Only use power sources compatible with the PCB and its components.
- Inspect the PCB for accidental solder bridges, loose connections, and incorrectly installed components before applying power.
- The full **ATtiny85 source code** is included in this repository for user customization.
- A compatible ATtiny85 programmer is required to upload modified firmware.
- Users are encouraged to experiment with custom animations, remote-control functions, color combinations, and light-reactive behaviors.

This project is intended for both decorative and educational purposes. SomethingBAD Studios LLC is not responsible for damage resulting from incorrect assembly, incompatible components, improper power supplies, or user modifications.

Experiment responsibly, learn something new, and have fun building!

---

*Liked this project? Check out my YouTube channel, [SomethingBAD Labs!]([https://www.youtube.com/@somethingBAD_Labs](https://www.youtube.com/@something_BAD)), for more electronics, embedded systems, and mechatronics projects.*

*Looking for more DIY electronics kits? Visit the [SomethingBAD Studios Etsy Shop]([https://somethingbadstudios.etsy.com](https://somethingbadstudios.etsy.com)).*

**SomethingBAD Studios LLC — "Something genius? Something built? Something BAD!"**
