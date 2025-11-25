
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. HSI2xPatternLoadHUT.ut

   Purpose: Test HSI2x Pattern Load for TX pin data, loads upto 8G Bits of pattern data
            to the TX pins. (default: loads 8M bits of data using all 4 interfaces,
            (ie, UnsignedS1D, UnsignedM1D, UnsignedS2D and UnsignedM2D).

   Created: 10/28/2018

   History:
   Date:    Name       Description of change
   ================================================
   10/28/18 glt   Initial creations
   12/14/20 jolee SPR176469 Optimization HSI2xPatternLoadHUT test time to 6.72sec from 46.18 sec.
                  Use operator variable IsExtendTest TRUE to enable all tests.

   Supported Tester: Phoenix
   Required HW: HSI2x any slot 

   Supported Tester Models: DMDx
   Required Load Board: none

   Limitations:

   Instructions: run HSI2xPatternLoadHUT.ut on tester
   There should be no error messages. All tests must pass.

AUT's
-----
None
