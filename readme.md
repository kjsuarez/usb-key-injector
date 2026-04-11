# USB Key Injector
This is firmware targeting the AVR atmega32u4 microcontroller. It uses the LUFA framework to pretend to be a USB keyboard in order to execute a keystroke injection attack. The firmware takes an INPUT string via preprocessor macro in the makefile and converts it to keystrokes.

## Building locally
### Prerequisits 
- avr-gcc
- avr-libc
- avrdude
### Hardware
This project was built with the Arduino Micro in mind but, with adjustments to the makefile, should be compatible with any AVR chip supported by LUFA.
### Common make Commands
- `make` builds for the specified target
- `make avrdude` will attempt to flash firmware to the device
- `make clean` removes build files
- `make test` runs unit tests natively


## Troubleshooting the device
### Confirm your usb keyboard's device descriptor is correct
run lsub first to find the device's bus and device numbers
`lsusb -s *bus*:*device* -v`

### Confirming your usb keyboard is configured correctly
`ls /dev/input`

### Capturing key press data
`sudo evtest`

## The input string syntax
multikey presses begin and end with a `0x7` char which is not read as a keypress
"`0x7`Mc`0x7`" becomes ⌘C
### char to keyboard table
 | character | key 
| -------- | -------- |
| Q| multikey|
| Z | left shift |
| E | Enter |
| B | SPACE |
| T | tab |
| C | caps |
| W | arrow up |
| A | arrow left |
| S | arrow down |
| D | arrow right |
| X | left command |
| O | option |
| Z | control |
| F | fn |
| * | sleep |
