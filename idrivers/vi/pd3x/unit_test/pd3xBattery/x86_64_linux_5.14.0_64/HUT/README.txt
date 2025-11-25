
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. viPD3xBattery.ut (not used for SQA test but for development on the customer Battery application)

   Purpose: Test PD3x on the Battery loadboard.
   Owner:   Anthony T
   Created: 03/19/2021

   History:
   Date:    Name     Description of change
   ================================================
   03/19/21 athongkh Created

   Supported Tester: Phoenix
   Required HW: PD3x on slot 5 and GX1 on slot 14.

   Supported Tester Models: DMDx
   Required Load Board: PD1x/PD2x/PD3x Battery finger board
   Associated Adapter Boards: no_lb_12p5V for the 12.5V compliance mode (mode 1) and
                              no_lb_25V for the 25V compliance mode (mode 2).

   Limitations:

   Instructions: run viPD3xBattery.ut on tester
     There should be no error messages. All tests must pass.

AUT's
-----
None
