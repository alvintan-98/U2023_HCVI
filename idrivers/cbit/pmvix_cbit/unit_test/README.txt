
List each HUT and AUT in this directory separately in this file:

EUT's
-----
1. vis72_cbitEUT.ut

   Purpose: Test all CBIT APIs on VIS72, including defaults
   Owner:   Niek Colijn
   Created: 11/17/2014

   History:
   Date:    Name     Description of change
   ================================================
   11/17/14 NiekC    Created
   03/09/15 NiekC    Ready for SQA Approval
   03/25/15 vkurkchi Replace ExecuteSetupObject with UnitTestSetupObjects
   01/04/15 AlfredD  Reworked review comments from LTX. Non system includes <> changed to "".
   04/08/15 NiekC    Removed required loadboard from EUT.
                     Fixed EUT naming in this readme.txt

   Supported Testers: Phoenix
   Required Load Board: NA
   Associated Adapter Board(s): using "my_lb"
    
   tested APIs:
    
    Defaults
        CBIT.GetBooleanStatus
        CBIT.GetUnsignedStatus
        
    NoOp
        CBIT.ReadBooleanStatus
        CBIT.ReadUnsignedStatus

    NegativeTests
        CBIT.Set

    OpenClose
        CBIT.Open
        CBIT.GetBooleanStatus
        CBIT.GetUnsignedStatus
        CBIT.Close
        
    StatusCheck
        CBIT.Set
        CBIT.GetBooleanStatus
        CBIT.GetUnsignedStatus

    SetCheck
        CBIT.Set
        CBIT.GetUnsignedStatus
    
    DefaultAtEndOfTest
        CBIT.GetBooleanStatus
        CBIT.GetUnsignedStatus
    


HUT's
-----
1. vis72_cbitHUT.ut

   Purpose: Test all CBIT APIs on VIS72, including defaults
   Owner:   Niek Colijn
   Created: 03/18/2013

   History:
   Date:    Name     Description of change
   ================================================
   03/18/13 pvo      Created
   08/25/14 NiekC    Updated supported API list
   11/17/14 AlfredD  Updated supported API list
   03/09/15 NiekC    Ready for SQA Approval
   04/08/15 NiekC    Added checks for CBIT.GetBooleanStatus 
                     Added checks for CBIT.GetUnsignedStatus 
   08/17/16 tlamson  Updated .una file to use Standard cal
   05/20/22 kwu      Added DxV support in LoadBoardCheck

   Supported Testers: DMDx, DxV
   Required Load Board: Osprey(979-1574) on DMDx and SQA DxV fixture #2(979-2014) on DxV using HAWK72 HUT Loopback finger board 974-1539-00F00_BA
   Associated Adapter Board(s): using "my_lb"
    
     HAWK          Unison        Resistor
     Channels      Channels      Values
     -------------------------------------
     44, 50        45, 51        1 M Ohms, 0.1 uF


     Pins        Unison Channels
     -------------------------------
     pin1        45, 51 (CBIT)
     vipin1      45, 51


     PinGroups     Pins
     -------------------------------
     pinGroup1     pin1
     pinGroup1_VI  vipin1

     
    tested APIs:
    
    OpenClose
        CBIT.Open
        CBIT.Close
        CBIT.GetBooleanStatus
        CBIT.GetUnsignedStatus

    Set
        CBIT.Set
        CBIT.GetBooleanStatus
        CBIT.GetUnsignedStatus

AUT's
-----
None


