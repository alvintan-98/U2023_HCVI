
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. D96NullPinTestHUT.ut

   Purpose: Test Diamond DPIN96 using NullPin Type
   Owner:   Jeff Hanson
   Created: 09/20/2013

   History:
   Date:      Name        Description of change
   ================================================
   09.20/2013 jhanson     Created - Address issues with SPR149937 and duplicates

   Supported Tester Model: Diamond or DiamondX with DPIN96-16M, DPIN96-32M or DPIN96-64M instruments

        Required HW: One DPIN96 in any slot.  Site 1: pins 0-31.  Site 2: pins 32-63.
        Required Load Board Name: Odd/Even Shorts finger card.
        Associated Adapter Board: EvenOdd_Generic_Site1_0000_Site2_0032

   Instructions: run D96NullPinTestHUT.ut on tester
     There should be no error messages. All tests must pass.

AUT's
-----
None
