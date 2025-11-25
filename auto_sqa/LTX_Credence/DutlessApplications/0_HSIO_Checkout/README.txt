HSIO_CHECKOUT

Purpose: This tests will checkout the neccessary syntax and features of the HSIO
instrument.

Original Program Developer: Arsen Martirosyan

Revisions:
??/??/????    ????    Initial Release
06/29/2015    JEP     updated to add additional adapterboard for Unison Configuration compatiblity


Required HW:
    --- FVLB2 Loard board
    --- X-series test system with HSIO installed in Slot 
    --- FX1 or FX2 digital in slots 16 and 18
    --- HSIO in slot 45 or Slot 21 or Slot 13
    
Running instructions:
-- load the FVLB2 onto the testhead
-- set_os to the release under test
-- launch optool
-- load the program hsio_test.eva
-- press start 
-- Bin Tool should report a Pass
-- there should be no errors in either the dataviewer or error tool
-- if the Bin tool reports a Pass and there are no errors reported this test can
be marked as a pass in the SQA spreadsheet. 
