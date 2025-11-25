List each EUT in this directory separately in this file:

HUT's
-----
1. hprfDiCbitEUT.ut

   Purpose: Test all Cbit APIs under simulator
   Owner:   Niraj Rangwala
   Created: 08/26/2020

   History:
   Date:    Name       Description of change
   ================================================
   08/26/20 nrangwal   Initial rev.

   Supported Tester: PAx with HPRF DI installed
   Required HW: none (simulation test) 

   Supported Tester Models: PAx
   Required Load Board: None
     Associated Adapter Board(s): using "my_lb"

   API's Tested:
     Control
       CBIT.Close(const PinML &Pins);
       CBIT.Open(const PinML &Pins);
       CBIT.Set(const PinML &Pins, const UnsignedML &List);
       CBIT.Set(const PinML &Pins, const PinML &RefPins);
       CBIT.Set(const PinML &Pins, const UnsignedM &Mask);
     Output Status
       CBIT.GetBooleanStatus(const PinM &Pin);
       CBIT.GetBooleanStatus(const PinML &Pins);
       CBIT.GetUnsignedStatus(const PinML &Pins);
     Input Status
       CBIT.ReadBooleanStatus(PinML const &Pins, BoolM1D &Status, BoolM1D simValue);
       CBIT.ReadBooleanStatus(PinM const &Pin, BoolM &Status, BoolM simValue);
       CBIT.ReadUnsignedStatus(PinML const &Pins, UnsignedM &Status, UnsignedM simValue);

   Instructions: run hprfDiCbitEUT.ut from command line
   There should be no error messages. All tests must pass.
