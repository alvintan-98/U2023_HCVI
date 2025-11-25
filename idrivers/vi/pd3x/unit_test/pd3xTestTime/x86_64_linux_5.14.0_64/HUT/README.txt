
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. viPD3xTestTime.ut (not used for SQA test but for development to debug test time overhead)

   Purpose: Test PD3x on test time overhead.
   Owner:   Anthony T
   Created: 03/19/2021

   History:
   Date:    Name     Description of change
   ================================================
   03/19/21 athongkh Created

   Supported Tester: Phoenix
   Required HW: PD3x on slot 5 and GX1 on slot 14.

   Supported Tester Models: DMDx
   Required Load Board: N/A
   Associated Adapter Boards: no_lb_12p5V for the 12.5V compliance mode (mode 1) and
                              no_lb_25V for the 25V compliance mode (mode 2).

   Limitations:

   Instructions: run viPD3xTestTime.ut on tester
     There should be no error messages. All tests must pass.

AUT's
-----
None
