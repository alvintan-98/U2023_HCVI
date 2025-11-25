The purpose of this sample is to demonstrate how to use 
WinDriver in order to implement a bulk communication with Cypress' chip.
This sample downloads one of the following firmware examples to the 
EZ-USB device:

For the Cypress' Chips EZ-USB chip 1.0 - ep_pair.hex.
For the Cypress' Chips EZ-USB chip 2.0 (FX2) - bulkloop.hex.

Cypress is the sole owner of all right, title, and interest in and to the
firmware examples and all intellectual property rights associated therewith
(including, without limitation, patent, trademark, copyright, trade secrete,
and an other proprietary rights).

You must first read the CYPRESS SOFTWARE LICENSE AGREEMENT (included in the
Cypress EZ-USB development kit) and agree to be bound by its terms, before you
can use the Cypress firmware examples.

ep_pair.hex 
---------------------------------
Ep_pair is a program that loops back bulk endpoint packets from
EP2OUT to EP2IN.  The ep_pair.hex file loads into internal memory.


bulkloop.hex 
----------------------------------
Bulk loopback firmware based on the firmware frameworks.
Loops back EP2OUT to EP6IN and EP4OUT to EP8IN.

