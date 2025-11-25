

HUT's
-----
1. WFCompilerSupportHUT.ut

   Purpose: Tests the Formats in the LTXC_Formats Theme file.  Each format is verified by running
            the Pattern burst and edges found using the system search mechanism.  
            
            The Drive formats that are tested are:
              Low, High, NRZ, NRZC, RZ, RZC, RO, ROC, CLK, CLKC, CLK2, CLK2C, MAN, MANC, RC, RCC,
              PBC, PBCC, PBO, PBOC, PBZ, PBZC, SBC, SBCC, SBZ, SBZC, SBO, SBOC, NRZ2, RZ2, RO2,
              RC2, PBC2, NRZ3.
              
              Each format with a NumData of 1 is verified with data of 0 and 1, each format with
              NumData of 2 is verified with data of 00, 01, 10, 11, and the NRZ3 format is verified with
              data of 000, 001, 010, 011, 100, 101, 110, 111.
              
            The Compare formats that are tested are:
              Mask, EdgeLow, EdgeHigh, EdgeFloat, EdgeValid, Edge, Window, Edge2.  The Edge2 format is
              verified with data of 00, 01, 10, 11.  Also tested is an event based Window Low, Window High,
              Window Float, Window Valid.
              
              Not currently tested:  Window2 and Edge3.  
              
            Also verified are the pin mode programming.
               
   Owner: Frank Nguyen
   Created: ca 2009
   History:
   Date:       Name        Description of change                   
   ==============================================================================================
   01/18/2016  HFZ         Fixed a datalogging issue along with general cleanup for the "FindEdge"
                           and "ValidateData" search routines. This work was performed as part of
                           SPR 160956.
   01/08/2016  HFZ         Added CheckIOData test for SPR 160580
   04/14/2015  KG          Updated .una file to use Standard cal
   10/21/2013  jhanson     Updated for change from SPR150499.
   08/14/2013  jhanson     Added Window Low, High, and Valid Compare formats.
   08/13/2013  jhanson     Updated Testcase for Formats tested.
   05/22/2013  jimosley    Updated Testcase for changes to DIGITAL_CMP_MODE and DIGITAL_LD_MODE.

   Supported Tester Model: Diamond or DiamondX with DPIN96-16M, DPIN96-32M or DPIN96-64M instruments

        Required HW: One DPIN96 in any slot.  Site 1: pins 0-31.  Site 2: pins 32-63.
        Required Load Board Name: Odd/Even Shorts finger card.
        Associated Adapter Board: EvenOdd_Generic_Site1_0000_Site2_0032


APIs Tested:


   Instructions: Execute WFCompilerSupportHUT.ut from command line.
