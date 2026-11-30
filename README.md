# DC---Motor---Speed---Control
# DC Motor Speed Control Using Arduino

## Project Overview

This project involves the design and construction of a closed-loop DC motor speed-control system using an Arduino Uno R3.

The objective is to maintain a desired motor speed using encoder feedback and PWM control, even when external mechanical disturbances are introduced.

The project is inspired by agricultural machinery, specifically tractors pulling grain carts alongside combines during harvesting. As the grain cart fills, the tractor experiences an increase in load. This project explores how feedback control can compensate for additional resistance and maintain a relatively constant speed.

## Hardware Components

- Arduino/Elegoo Uno R3
- DC motor
- TB6612FNG motor driver
- Optical encoder
- Potentiometer
- LCD1602 display
- External 9V power supply
- Custom 3D-printed encoder wheel and mounting components
- Tool to add a controlled source of mechanical friction/resistance

## System Operation

1. The potentiometer is used to select the desired motor speed.
2. The optical encoder measures the actual rotational speed of the motor.
3. The Arduino calculates the difference between the desired and actual RPM.
4. A feedback controller adjusts the PWM output to the motor driver.
5. The LCD displays the desired and measured motor speeds.

Additional mechanical friction is applied to the motor shaft to introduce an external load disturbance. The controller is expected to compensate for the increased resistance by adjusting the motor input.

## Repository Contents

- **Arduino:** Source code for the motor speed-control system.
- **Measurements:** Experimental data collected during testing.
- **Photos:** Prototype construction, wiring, and testing photographs.
- **Engineering Notes:** Design decisions, challenges, observations, and modifications.
- **Proposal:** Original project proposal.
- **Final Report:** Completed project report.

## Reproducing the Project

1. Assemble the hardware using the wiring information and photographs provided in this repository.
2. Connect the Arduino Uno R3 to a computer.
3. Open the Arduino source code using the Arduino IDE.
4. Upload the program to the Arduino.
5. Power the motor driver and verify that the encoder is measuring motor speed.
6. Adjust the potentiometer to select a desired RPM.
7. Introduce additional mechanical friction and observe how the controller responds.

## Project Objective

Demonstrate how a closed-loop feedback controller can regulate DC motor speed and compensate for external mechanical disturbances.

## Author

Matthew Gray

British Columbia Institute of Technology (BCIT)

Electrical Engineering
