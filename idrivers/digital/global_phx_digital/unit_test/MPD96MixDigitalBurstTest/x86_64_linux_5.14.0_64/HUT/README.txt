MPD96MixDigitalTestHUT.ut

   Purpose: Tests Diamondx mixed digital instrumentation using D96 and MP1 instrumentation.
            Pattern share pins from both D96 (running at DataRatio=1) and MP1 (running at DataRatio=8).
            Tests include both passing and failing bursts, including following DIGITAL API features.
                DIGITAL.TestPattern(Name, EnableDlog, SimResult);
                DIGITAL.TestPattern(Name, Modes, EnableDlog, SimResult);
                DIGITAL.StartPattern(Name, EnableDlog);
                DIGITAL.AbortPattern();
                DIGITAL.ReadPatternStatus(Status, SimulatedValue);
                DIGITAL.GetNumPatternInfoRecs();
                DIGITAL.GetPatternInfo();
                DIGITAL.GetPatternPinInfo();
                DIGITAL.CaptureFailDomainCycles(Pins, Name, MaxExecs, PackMode, StartCycle, MaxFailCycles);
                DIGITAL.CaptureAllDomainCycles(Pins, Name, MaxExecs, PackMode, StartCycle, MaxCycles);

            APIs not tested:
                DIGITAL.AdjustPeriod(periodExprName, value);
                DIGITAL.AdjustTiming(pins, markerExprName, value);
                DIGITAL.ReadCounter(const PinM &Pin, const DigitalCounterS &Counter, UnsignedM &Value, const UnsignedM &SimulatedValue);
                DIGITAL.ReadCounter(const PinML &Pins, const DigitalCounterS &Counter, UnsignedM1D &Value, const UnsignedM &SimulatedValue);
                DIGITAL.ReadFlag(const DigitalFlagS &Flag, BoolM &Value, const BoolM &SimulatedValue);
                DIGITAL.ReadFlag(const PinM &Pin, const DigitalFlagS &Flag, BoolM &Value, const BoolM &SimulatedValue);
                DIGITAL.ReadFlag(const PinML &Pins, const DigitalFlagS &Flag, BoolM1D &Value, const BoolM &SimulatedValue);
                DIGITAL.SetFlag(const DigitalFlagS &Flag, const BoolM &Value);
                DIGITAL.WaitForFlag(const DigitalFlagS &Flag, const BoolM &Value);

   Owner:   Niraj Rangwala
   Created: 04-02-2014

   History:
   Date:        Name              Description of change                   
   ==========================================================================
   04-02-2014   Niraj Rangwala    Initial release.
   10-21-2014   Tom Lamson        Fix expected results for these tests:
                                  - CaptureAllDomainCycles(PatBurstDrvCmp2) by Cycles
                                  - CaptureAllDomainCycles(PatBurstDrvCmp2) by Pins
   11-09-2014   Tom Lamson        Replace SetupEntryObject with UnitTestSetupObjects.
   02-23-2015   Tom Lamson        Added instruction to not enable Datalog.

   Supported Tester         : DiamondX with single D96 (32M) and single MP1 instrument
   Required Hardware        : One MP1 in any slot and one D96 (32M) in any slot.
   Required Load Board Name : MP1 loopback adapter and D96 odd-even loopback adapter.
   Associated Adapter Board : AutoConfigMixDigitalAB
   Simulation Supported     : Yes.

   Instructions: 
        Install the required MP1 loopback on first MP1 instrument and D96 Odd-Even finger board installed on first D96 (32M) instrument.
        Execute MPD96MixDigitalTestHUT.ut from command line.
        If loading from OperatorTool (or for simulator testing), pre-compile the pattern by executing $ upc -c *.una
        and do not enable datalog.
        For simulator testing make sure there is at least one MP1 and DPIN96 (32M) instrument.
