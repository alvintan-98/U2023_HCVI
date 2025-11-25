List each HUT and AUT in this directory separately in this file:

---------------------------------------------------------------------------

EUT's
-----

1. TestHsioIteratorEUT.ut

   Purpose      :       Test HsioIterator
   Owner        :       Niraj Rangwala
   Created      :       04/18/2011

   History:
   Date         Name    Description of change
   ================================================
   04/18/2011   Niraj   Created

        Supported Tester Models         : Any X series with FX1 & HSIO pins
        Required HW                     : FXn[0..15, 128..144, 256..271, 384..399]
                                          HSIO[1..8, 17..24, 33..40, 49..56]
        Required Load Board             : N/A
        Associated Adapter Board(s)     : MyHsioAdapterBoard defined in TestHsioItearatorEUT.uno
        Simulation Supported            : Yes

   API's Tested:

   Instructions: Run TestHsioIteratorEUT.ut on tester or simulator.
                 There should be no error messages in Dataviewer.
                 All tests must pass. Errors are to be expected in ErrorTool.


HUT's
-----
None

AUT's
-----
None

