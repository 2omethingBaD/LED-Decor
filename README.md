# LED Decor User and assembly Guide

This project is designed to be a decorative interactable LED display.

![LED tea light banner](https://github.com/2omethingBaD/LED-Decor/blob/main/img/12.png?raw=true)
![LED Ornament banner](https://github.com/2omethingBaD/LED-Decor/blob/main/img/Copy%of%Take%This....png?raw=true)

## Light Assembly (applicable to all LED decor styles)

The Microcontroller

The **ATtiny85** used in this project includes an 8-pin DIP socket, allowing the completely open-source code to be modified and re-flashed without resoldering (this socket is optional and requires careful removal of the
attiny85 with tweazers to avoid damaging pins). 

![LED tea light banner](https://github.com/2omethingBaD/LED-Decor/blob/main/img/32.png?raw=true)

When soldering, the 8-pin DIP does not need to be oriented in a specific direction, but when placing or soldering the ATtiny85 into the PCB or DIP socket, the small circle on the ATtiny85 must align with the circle marking on the PCB to avoid damaging the microcontroller or other components.

![LED tea light banner](https://github.com/2omethingBaD/LED-Decor/blob/main/img/33.png?raw=true)
![LED tea light banner](https://github.com/2omethingBaD/LED-Decor/blob/main/img/34.png?raw=true)

The button, JST connector, and 5V Linear Regulator

The **5 V linear regulator** should be placed with its back facing the double line in the footprint ladled REG.
The JST connecttor can be placed in the square footprint with the larger section facing outward (it should perfectly fit withing the bounds of the footprint), with the button
able to be placed in any orientation on the RESET footprint.

![LED tea light banner](https://github.com/2omethingBaD/LED-Decor/blob/main/img/37.png?raw=true)
![LED tea light banner](https://github.com/2omethingBaD/LED-Decor/blob/main/img/38.png?raw=true)

The IR receiver

The IR receiver should be placed with the IR sensor facing the cemi circle on the IR footprint

![LED tea light banner](https://github.com/2omethingBaD/LED-Decor/blob/main/img/39.png?raw=true)
![LED tea light banner](https://github.com/2omethingBaD/LED-Decor/blob/main/img/40.png?raw=true)

The Photoresistor

The photo resistor is also not a polarized component so can be placed in any orientation on the PHOTO footprint though, it is recommended to place the photoresistor on the back of the PCB to avoid being influenced by the 
LEDs as seen in the image below.

![LED tea light banner](https://github.com/2omethingBaD/LED-Decor/blob/main/img/35.png?raw=true)
![LED tea light banner](https://github.com/2omethingBaD/LED-Decor/blob/main/img/36.png?raw=true)

The LEDs and resistors 

be sure to carefully match each resistor to its corresponding footprint. polarity also dose not matter here, but dose for the LEDs which should careefully be placed with the longest pin matching up with the 
pin hole marked with a - . since the LEDs are set in parallel you can add as many or as little LEDs as the PCB allows while still preserving function

![LED tea light banner](https://github.com/2omethingBaD/LED-Decor/blob/main/img/41.png?raw=true)
![LED tea light banner](https://github.com/2omethingBaD/LED-Decor/blob/main/img/42.png?raw=true)

## Functions

![LED tea light banner](https://github.com/2omethingBaD/LED-Decor/blob/main/img/28.png?raw=true)

All LED decor designs come with a 44 button IR controller with the following pre programmeed features:

- Brightness adjust
- pause animation
- power
- pre set solid colors
- DIY color save (press after youve made a custom color to enter DIY mode indicated by LEDs flashing blue enabling you to then save your custom color to one of the DIY save slots by pressing one)
- special animations including, candle flicker, snowflake, and star twinkling
- solid DIY color adjust
- animation speed adjust
- room light sensor toggle
- DIY save slots
- rainbow cycling animations

any and all button features can be reprogramed via the open source code but please note I am not responsible for damages caused from experimentation! 
