
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. AT1xCalDataHUT.ut

   Purpose: Test AT1x CalData loading on hardware by comparing the value from cal data structure
            and the value read from hardware.
   Owner:   Anthony Thongkham
   Created: 11/15/2017

   History:
   Date:    Name     Description of change
   ================================================
   11/15/17 athongkh Created
   01/30/18 athongkh Updated the README.txt to correct the CalData field from 
                     wfmsAdc.adc (old name) to wfms.mv (new name) to match with the code.

   Supported Tester: Phoenix
   Required HW: one or more AT1x on any slot. If two or more AT1x slots are in the system,
                the first two AT1x slots will be tested. 

   Supported Tester Models: DMDx
   Required Load Board: N/A (note: can run with or without any loadboard)
     Associated Adapter Board(s): using "my_bd" for one AT1x slot or
                                  "my_bd_2slots" for two or more AT1x slots.

   Channels, pins and pin group

     Pins                                 Unison Channels         
     --------------------------------------------------------------------------------
     P001                                 1 
     P002                                 2
     P003                                 3
     ...                                  ...
     P064                                 64

     PinGroups         Pins
     --------------------------------------------------------------------------------
     AllPins           "P001+P002+P003+P004+P005+P006+P007+P008+P009+P010+P011+P012+P013+
                        P014+P015+P016+P017+P018+P019+P020+P021+P022+P023+P024+P025+P026+
                        P027+P028+P029+P030+P031+P032+P033+P034+P035+P036+P037+P038+P039+
                        P040+P041+P042+P043+P044+P045+P046+P047+P048+P049+P050+P051+P052+
                        P053+P054+P055+P056+P057+P058+P059+P060+P061+P062+P063+P064"

   AT1x CalData Fields Tested:
     - ppmu.fv (per segment)
     - ppmu.mi (per pin)
     - cmr.cmrr (per pin)
     - linVTerm.vterm (per pin)
     - wfmsHwOffset.hwOffset (per pin)
     - wfms.mv (per section and per pin)

AUT's
-----
None
