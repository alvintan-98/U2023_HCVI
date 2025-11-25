
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. cbitSduHUT.ut

   Purpose: Test all Cbit APIs on Phx SDU, including defaults
   Owner:  Adel Sawaya
   Created: 12/16/2010

   History:
   Date:    Name       Description of change
   ================================================
   12/16/10 AdelS       Copied and modified for Sdu from /vobs/idrivers/cbit/cbit_dibu/unit_test/README.txt
   08/17/16 tlamson     Updated .una file to use Standard cal

   Supported Tester: DMDx, DxV
   Required HW: SDU board on slot 0

   Supported Tester Models: Phx
   Required Load Board: None
     Associated Adapter Board(s): using "my_lb"

   API's Tested:
     OpenClose
       CBIT.Open
       CBIT.Close
     StatusCheck
       CBIT.GetBooleanStatus
       CBIT.ReadBooleanStatus
       CBIT.GetUnsignedStatus
       CBIT.ReadUnsignedStatus
     SetCheck
       CBIT.Set
     Power Supplies
       SYS.EnableDUTPower(pins)
       SYS.ReadDUTPowerStatus(pins)
       SYS.DisableDUTPower(pins)
       Note: SYS API's not found in API Dashboard

   Instructions: run cbitSduHUT.ut on tester
     There should be no error messages. All tests must pass.

AUT's
-----
None
