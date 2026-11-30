# Design Decisions and Engineering Notes

## 1. Encoder Wheel Selection

The original encoder wheel supplied with the sensor had too many slots for the operating speed of the DC motor.

At higher RPM, the resulting pulse frequency made reliable pulse counting more difficult and could lead to missed pulses and inaccurate speed measurements.

To address this, a replacement encoder wheel was designed in SolidWorks and 3D printed with six slots. This reduced the pulse frequency and made it easier for the Arduino to measure motor speed at higher RPM.

The final encoder configuration uses six pulses per revolution.

## 2. Motor Operating Range

The DC motor has relatively low torque, making it difficult to achieve stable operation at very low rotational speeds.

For this reason, the desired speed range was configured between approximately 250 and 1300 RPM.

The higher operating range also provides additional motor speed and torque capability when demonstrating the effects of increased mechanical friction.

## 3. Potentiometer Input Scaling

The potentiometer provides an analog input to the Arduino with a 10-bit resolution, producing readings from 0 to 1023.

These readings are mapped to the desired motor speed range of 250–1300 RPM.

The desired speed is rounded down to increments of 10 RPM to make the setpoint easier to adjust and display.

## 4. Motor Speed Feedback

The optical encoder generates electrical pulses as the motor shaft rotates.

The Arduino uses an interrupt to count rising edges from the encoder output. The pulse count is then used to calculate the actual motor RPM over a defined measurement interval.

The measured speed is compared with the desired speed to determine the control error.

## 5. PWM Motor Control

The Arduino adjusts the PWM output supplied to the TB6612FNG motor driver based on the difference between desired and actual RPM.

Larger speed errors result in larger PWM adjustments, while smaller errors result in finer adjustments.

This allows the system to make larger corrections when the motor is far from its target speed and smaller corrections as it approaches the desired RPM.

## 6. Disturbance Testing

Additional mechanical friction is applied to the motor shaft to introduce an external load disturbance.

The objective is to observe the resulting change in motor speed and determine whether the feedback controller can compensate by increasing the PWM output.
