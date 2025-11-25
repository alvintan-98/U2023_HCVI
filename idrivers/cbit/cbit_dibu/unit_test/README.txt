
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. cbitDibuHUT.ut

   Purpose: Test all Cbit APIs on Diamond DIBU, including defaults
   Owner:   David Lam
   Created: 10/27/2009

   History:
   Date:    Name       Description of change
   ================================================
   08/17/16 tlamson    Updated .una file to use Standard cal
   06/04/10 mpopov     Removed unnecessary isSim() check before
                       SYS.ReadDUTPowerStatus() in EnablePowerSupplies test.
                        
   03/02/10 dlam       Add sleep to fix intermitent DIBU Power Supply issue
   02/02/10 jabbate    Added API's for SYS to control the DIBU Power Supplies
   01/29/10 dlam       Use power pins, remove power hack in driver code
   01/11/10 dlam       Update ReadXxx to new syntax (return via parameter)
   10/29/09 dlam       Add list of tested APIs in README.txt
   10/27/09 dlam       Created

   Supported Tester: Diamond
   Required HW: DIBU board on slot 10

   Supported Tester Models: D10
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

   Instructions: run cbitDibuHUT.ut on tester
     There should be no error messages. All tests must pass.

AUT's
-----
None
