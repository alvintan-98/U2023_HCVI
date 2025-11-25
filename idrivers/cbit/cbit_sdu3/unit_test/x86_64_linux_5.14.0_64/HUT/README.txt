
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. cbitSdu3HUT.ut

   Purpose: Test all Cbit APIs on Phx SDU, including defaults
   Owner:  Adel Sawaya
   Created: 12/16/2010

   History:
   Date:    Name       Description of change
   ================================================
   12/16/10 AdelS       Copied and modified for Sdu from /vobs/idrivers/cbit/cbit_dibu/unit_test/README.txt
   08/17/16 tlamson     Updated .una file to use Standard cal
   11/15/16 REP		Copied from cbitSduHUT for SDU3

   Supported Tester: DxV
   Required HW: DxV, no extra boards needed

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

   Instructions: run cbitSdu3HUT.ut on tester
     There should be no error messages. All tests must pass.

AUT's
-----
None
