The purpose of this sample is to demonstrate how to use 
WinDriver to implement a firmware download to an EZ-USB device. 

This directory contains the following firmware examples:
For the Cypress' Chips EZ-USB chip 1.0 -dev_io.hex, memtest.hex.
For the Cypress' Chips EZ-USB chip 2.0 (FX2) - fx2_dev_io.hex, imemtest.hex,
LEDCycle.hex.

Cypress is the sole owner of all right, title, and interest in and to the
firmware examples and all intellectual property rights associated therewith
(including, without limitation, patent, trademark, copyright, trade secrete,
and an other proprietary rights).

You must first read the CYPRESS SOFTWARE LICENSE AGREEMENT (included in the
Cypress EZ-USB development kit) and agree to be bound by its terms, before you
can use the Cypress firmware examples.

dev_io.hex, fx2_dev_io.hex
--------------------------
The purpose of this firmware is to demonstrate how
to use the buttons and LED on the EZ-USB developer's
kit.

The device I/O example program uses the LED on the Development board
to display a running application program on the EZ-USB chip.
The buttons on the development board may be pressed to count up (F3),
count down (F2), and reset the seven segment LED to "0" (F1) or "F" (F4).
The code is written in C and uses several EZ-USB library functions.  
It does not use the FrameWorks. 


memtest.hex, imemtest.hex
-------------------------
The purpose of this firmware is to test the internal
memory segments in the Ez-Usb chip.
That is why it is called "imemtest", instead of "memtest".

This example will output the string "good" on the 7 segment 
LED if the mem test passes, or it will output the first address 
where the memtest fails.


LEDCycle.hex
------------
The purpose of this firmware is to cycle the 4 LED lights 
on the Dev Board. A portion of the CPLD (U2) decodes 8051 reads to certain 
external memory addresses to turn the four general-purpose indicators D2-D5 
on and off.

