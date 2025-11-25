1. GXDataSequencerSharedSegHUT.ut

   Purpose: Test GX1 DIGITAL APIs that are supported with a data sequencer recording with shared segments per site.

   Owner:   Tom Lamson
   Created: May 25, 2016

   History:
   Date:        Name    Description of change                   
   ================================================
   06-22-2017   TM      Added SegmentInteractionsTest to verify shared ID is cleared from EV_MAP on release of a DataSequencer Event.
   05-25-2016   TDL     Initial release.

   Supported Tester Model:   DiamondX with GX instruments

   Required HW:              Single GX1 instrument
                                                 
   Required Load Board Name: Stinger Odd/Even Loopback Adapter

   Simulation Supported:     Yes, but not all features can be tested in simulation.
                             Only tests that apply to simulation are run in simulation mode.
