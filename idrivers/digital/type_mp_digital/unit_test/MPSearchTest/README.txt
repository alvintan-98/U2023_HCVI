   MPSearchTestHUT.ut

   Purpose: Tests the UTL API driver implementations for Diamond that are listed in the Search section
            of the Digital Syntax Reference.

   Owner:   Tom Lamson
   Created: Nov 14, 2013

   History:
   Date:        Name    Description of change                   
   ================================================
   11-24-2013   TWP     Initial release
   06-17-2014   TDL     Updated Owner, Required HW, APIs Tested, and Adapter Board
   10-14-2014   TDL     Update the Pins passed to DIGITAL.SetupSearch and DIGITAL.ExecuteSearch.
                        The pins must reside on different ports.
   11-09-2014   TDL     Replace SetupEntryObject with UnitTestSetupObjects.
   03-09-2015   TDL     Remove unused DebugMargin which referenced non-existant Axis_tcmp1 for unsupported Scan Mode.
   04-10-2015   TDL     Add __SlotChannelCal values to AdapterBoard; revise SpecTiming values and tolerances; add Datalog.
   04-14-2015   KG      Updated .una file to use Standard cal

   Supported Tester Model: DMDx

        Required HW: One MP1 in any slot
                                                 
        Required Load Board Name: Tornado Loopback Adapter
        Associated Adapter Board: AdapterBoard_MP1_slot0
        Simulation Supported: Yes, but not many search features can be tested in simulation because tests rely on
                              specific hardware behavior.

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

        DIGITAL SEARCH:
            DIGITAL.SetupSearch(Pins, Parameter, Minimum, Maximum)
            DIGITAL.SetupSearch(Pins, Parameter, Minimum, Maximum, BurstName)
            DIGITAL.ExecuteSearchStep(BurstName, Value)
            DIGITAL.ExecuteSearch(Pins, AxisObject, BurstName, Algorithm)
            DIGITAL.ReadSearchResult(Result, SimulatedValue)
            DIGITAL.ReadSearchAllPass(Result, SimulatedValue)
            DIGITAL.ReadSearchLastPass(Result, SimulatedValue)
            DIGITAL.RestoreSearchParam();

   Instructions: Execute MPSearchTestHUT.ut from command line.


