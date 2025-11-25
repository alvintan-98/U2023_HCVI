List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. Vis16VMTestHUT.ut

   Purpose: Test SureTest Support connect/disconnect property
   Owner:   Gary Tellgren
   Created: 11/1/2023

   History:
   Date:    Name     Description of change
   ================================================
   11/06/23 glt      Creation of HUT.
                                
   Supported Tester: Phoenix
   Required HW:      VIS16 in any supported slot (DiamondX, DxV)

   SQA Supported Tester Model: DMDx
   Required Load Board: CCTEST SQA loadboard (979-1663-00) if VIS16 in slot 11
                        PPMU SQA loadboard (650-6433-00) if VIS16 in slot 10

   Additional Supported Tester Model: DxV (for engineering, non SQA configs)
   Required Load Board: 974-1648 "VIS16/DPS16 MEASURE JIG L" in correct location

   Channels, pins, pin groups, and resistor values

     Unison       Resistor
     Channels     Values
     ----------------------------------
     1, 2         50  Ohms (2 channels are tied together for ganged by 2)
     
     Pins        Unison Channels
     -------------------------------
     pin1         1
     pin2         2


   API's Tested:

   Limitations: None 

   Instructions: run Vis16VMTestHUT.ut on tester
     There should be no error messages. All tests must pass.
