# Arduino/STM32 Motor Control Project

Embedded motor control implementation for DC and stepper motors using Arduino and STM32 microcontrollers.

## Features

### DC Motor Control (Arduino)
- PWM-based speed control (0-255 duty cycle)
- Bidirectional control (forward/reverse)
- Real-time RPM measurement using interrupt-based encoder reading
- Analog potentiometer for manual speed adjustment
- Serial command interface for remote control
- Motor parameter monitoring and logging

### Stepper Motor Control (STM32)
- Full-step and half-step control modes
- Variable speed control with configurable step delays
- Absolute position tracking
- Push-button interface for manual control
- Serial command interface for automation
- Support for 28BYJ-48 stepper motor with ULN2003 driver

## Hardware Requirements

### DC Motor Setup
- Arduino Uno/Nano
- L298N motor driver module
- DC motor (6-12V)
- Power supply (appropriate for motor voltage)
- Potentiometer (10kΩ)
- IR speed sensor or rotary encoder
- Connecting wires

### Stepper Motor Setup
- STM32 Blue Pill (STM32F103C8T6)
- 28BYJ-48 stepper motor
- ULN2003 driver board
- 3x push buttons
- 5V power supply
- Connecting wires

## Wiring Diagrams

### DC Motor (Arduino)
```
Arduino    ->    L298N Motor Driver
Pin 7      ->    IN1
Pin 8      ->    IN2
Pin 9      ->    ENA (PWM)
5V         ->    +5V
GND        ->    GND

Arduino    ->    Sensors
Pin A0     ->    Potentiometer middle pin
Pin 2      ->    Speed sensor signal
```

### Stepper Motor (STM32)
```
STM32      ->    ULN2003 Driver
PA0        ->    IN1
PA1        ->    IN2
PA2        ->    IN3
PA3        ->    IN4

STM32      ->    Buttons
PB0        ->    CW Button
PB1        ->    CCW Button
PB2        ->    Stop Button
```

## Installation

### Arduino IDE Setup
1. Install Arduino IDE from [arduino.cc](https://www.arduino.cc/en/software)
2. Open `dc_motor_control.ino`
3. Select your board: Tools → Board → Arduino Uno/Nano
4. Select the correct COM port: Tools → Port
5. Click Upload

### STM32 Setup
1. Install Arduino IDE with STM32 support:
   - Add board manager URL: `http://dan.drown.org/stm32duino/package_STM32duino_index.json`
   - Install STM32F1xx/GD32F1xx boards
2. Open `stepper_motor_control.ino`
3. Select board: Tools → Board → Generic STM32F103C8
4. Set upload method: Tools → Upload Method → STLink
5. Click Upload

## Usage

### DC Motor Control Commands
Via Serial Monitor (9600 baud):
- `F` - Set direction to forward
- `R` - Set direction to reverse
- `S` - Stop motor

Speed is controlled via the potentiometer (0-3000 RPM).

### Stepper Motor Control Commands
Via Serial Monitor (115200 baud):
- `C` - Rotate clockwise
- `A` - Rotate counter-clockwise
- `S` - Stop motor
- `+` - Increase speed (decrease delay)
- `-` - Decrease speed (increase delay)
- `R` - Reset position counter

Physical buttons provide the same functionality.

## Code Structure

### DC Motor (`dc_motor_control.ino`)
- **setup()**: Initializes pins, serial, and interrupts
- **loop()**: Main control loop handling input and updates
- **countPulse()**: ISR for encoder pulse counting
- **calculateRPM()**: Computes motor RPM from pulse count
- **setMotorSpeed()**: Applies PWM and direction to motor
- **handleCommand()**: Processes serial commands
- **displayStatus()**: Outputs current parameters to serial

### Stepper Motor (`stepper_motor_control.ino`)
- **setup()**: Configures GPIO and communication
- **loop()**: Polls buttons and executes commands
- **stepMotor()**: Advances motor one step in sequence
- **setMotorPins()**: Applies coil activation pattern
- **moveSteps()**: Executes specific number of steps
- **handleCommand()**: Processes serial input
- **displayStatus()**: Reports position and speed

## Performance Characteristics

### DC Motor
- Speed range: 0-3000 RPM (motor dependent)
- PWM frequency: 490 Hz (Arduino pins 9, 10)
- Response time: ~100ms to target speed
- RPM accuracy: ±5% (with proper encoder)

### Stepper Motor
- Steps per revolution: 2048 (28BYJ-48)
- Maximum speed: ~15 RPM at 1ms step delay
- Position accuracy: 0.176° per step
- Holding torque: ~34 N·cm

## Troubleshooting

**Motor doesn't spin (DC)**
- Check power supply voltage and connections
- Verify motor driver wiring
- Test motor separately with battery

**Incorrect RPM readings**
- Adjust PULSES_PER_REV constant for your encoder
- Check sensor alignment and wiring
- Verify interrupt pin connection

**Stepper motor skipping steps**
- Increase step delay for slower operation
- Check power supply current capacity
- Verify all coil connections

**No serial output**
- Verify correct baud rate in Serial Monitor
- Check USB connection
- Ensure board is powered

## Future Enhancements

- PID-based speed control for DC motor
- Acceleration/deceleration profiles for stepper
- Multiple motor coordination
- SD card data logging
- LCD display integration
- Wireless control via Bluetooth/WiFi

## License

MIT License - Feel free to use and modify for your projects

## Author

Shafaq - [GitHub](https://github.com/shafaq0410)

## Acknowledgments

- Arduino community for libraries and examples
- STM32duino project for STM32 Arduino support