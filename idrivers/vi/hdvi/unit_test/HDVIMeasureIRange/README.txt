List each HUT and EUT in this directory separately in this file:

EUT's
-----
HDVIMeasureIRangeEUT.ut

    Purpose: Verify setting of measure current range with different ganging modes

    Owner:   Anatoly Yurtsev
    Created: December 1, 2023

    History:
    
    Date             | Name            | Description of change       
    -----------------+-----------------+---------------------
    December 1, 2023 | Anatoly Yurtsev | Initial version
                     |                 |  
 
    Supported Tester Model: Diamondx
    
    APIs Tested:

        VI.SetMeasureIRange
        VI.StartMeasure   (with setup of measure current range)
        DCTEST.Setup      (with setup of measure current range)  
        DCTEST.Measure    (with setup of measure current range)
        
        
    Instructions: Execute HDVIMeasureIRangeEUT.ut from command line.
        There should be no error message. All tests must pass.

HUT's
-----
HDVIDynamicGangingHUT.ut

    Purpose: Verify setting of measure current range with different ganging modes

    Owner:   Anatoly Yurtsev
    Created: December 1, 2023

    History:
    
    Date             | Name            | Description of change       
    -----------------+-----------------+---------------------
    December 1, 2023 | Anatoly Yurtsev | Initial version
                     |                 |  
 
    Supported Tester Model: Diamondx

    Required HW: DimondX,  HDVI (82-7642-04).

    Required Load Board(s):  CCTest (979-1663-00) or Osprey (979-1574-00):
    	HDVI Jig (979-1649) on the first HDVI slot.  
         

    Simulation Supported: Yes
    
    APIs Tested:

        VI.SetMeasureIRange
        VI.StartMeasure   (with setup of measure current range)
        DCTEST.Setup      (with setup of measure current range)  
        DCTEST.Measure    (with setup of measure current range)
        
        
    Instructions: Execute HDVIDynamicGangingHUT.ut from command line.
        There should be no error message. All tests must pass.

    
	"datalog.txt" file contatins typical datalog for this HUT (VerboseLevel set to 5).
