
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. viHdviHUT.ut

   Purpose: Test all VI APIs on Diamond HDVI, including defaults
   Owner:   Anthony Thongkham
   Created: 11/04/2009

   History:
   Date:    Name     Description of change
   ================================================
   11/04/09 athongkh Created
   01/23/10 kgraham  Modified read statements to return value as parameter.
   04/05/10 athongkh Added tests for VFVM/VFIM/IFIM/IFVM on ganged by 2,
                     ganged by 4, and ganged by 8.
   05/12/10 athongkh Added HUT's for sync trigger tests on both single site
                     multiple sites.
   06/03/10 stang/
            athongkh Updated with separate entries for the new two tests added.
   06/10/10 athongkh Updated to support the new HDVI loadboard
   06/28/10 athongkh Updated EUT/HUT to support voltmeter mode for HDVI by 
                     using VI.Connect with a VI_MODE_VM connect mode. 
   07/12/10 athongkh Updated EUT/HUT to support loading PAS waveform on
                     odd/even channels accross sites.
   07/26/10 athongkh Update HUT to support HDVI loadboard debug using
                     environment variable (setenv LOADBOARD_DEBUG 1).
   10/05/10 athongkh Update HUT to use the correct maximum current clamp in 
                     PinType. Also Improved the HDVI loadboard debug message.
   11/09/10 athongkh SPR131286 updated HUT to support the samples average
                     count.
   11/19/10 stang    Listed addtional 2 measure APIs Added by athongkh for
		     supporting the sampples average
   11/26/10 athongkh SPR130822 updated viHdviLIB.cpp to add VI.SelectWaveform
                     and VI.PrepareWaveform calls before VI.StartWaveform.
   12/11/10 athongkh SPR132682 Updated viHdviLIB.cpp to test VI.StartMeasure
                     and VI.MeasureV/ISamples/Average for the CPU (non-sync)
                     trigger.
   12/14/10 athongkh SPR132829 updated viHdviLIB.cpp to check for measure
                     count correctly.
   12/24/10 athongkh SPR133088 updated the error file to match with the 
                     improved error messages. 
   01/23/11 athongkh SPR132978 updated HUT's to remove the delay after
                     calling VI.ForceV since the physical driver calculates
                     and queues settling time delay based on the vforce
                     chance, voltage range, current measure range, and
                     compensation.
   02/03/11 lschaefe SPR129384 requires that no pattern .uno files contain 
                     the old enVision or enVisionObject header.  Provided a 
                     Unison header in the .uno file so the compiler will not
                     fail.
   09/12/11 athongkh SPR135466 Fixed the viHdviLIP.cpp to remove the VI_GATE_OFF_HIZ
                     from VI.Gate statement test and add a negative. Fixed
                     viHdviSyncMSiteLIB.cpp to force 0 current or voltage
                     each test to make sure there is no current flowing that
                     causes a problem in gang pins of the next tests.
   06/13/11 bwhite   Submit viHdviHUT (one HUT only) for Phoenix.
   10/11/11 dbaghdas SPR137332: corrected usage of SyncTables in the *LIB.cpp files
   10/15/11 athongkh SPR138178: The D2P adapter has additional trace resistance and 
                     caused some marginal fail in ganged by 4 and by 8 when 
                     VI_MODE_LOCAL was used in VI.Connect. Fixed the HUT to use 
                     VI_MODE_REMOTE in VI.Connect. Also the additional trace
                     resistance cause the pins that have capactance to fail.
                     Increased the resolution to 20 % in these pins.
   10/25/11 athongkh SPR138690: Added tests on current clamp below a current
                     clamp threshold of 32 mA in viHdviHUT and viHdviEUT.
   11/30/11 athongkh SPR134229: The Constraints are tested in both simulator
                     and hardware tester.
   01/14/12 athongkh SPR140088 updated the waveform loop count to support
                     0 (infinite loop) and 1 (one loop).
   03/11/12 athongkh SPR141193 updated sync HUT's to reduce the timeout on 
                     negative tests to save time.
   03/20/12 tlamson  Added note to require 2 D96s and to remove their loadboards.
   03/29/12 tpetrov  Added a test for site serialization with duplicate pins.
   05/09/12 athongkh Updated viHdviHUT to use the min settling time. Updated 
                     viHdviSyncMSiteHUT to increase hw average counts and
                     limits for small current/voltage measure ranges to avoid
                     intermittent failure on some marginal HDVI instruments. 
   05/17/12 athongkh Fixed viHdviSyncMSiteHUT to reduce the hw average counts
                     from 32 to 4 to avoid an intermittent problem on pattern
                     trigger time is not long enough.
   07/07/12 athongkh SPR142793 updated the non-sync EUT/HUT to check for local
                     when calling VI.GetConnectDZMode().
   12/18/12 athongkh SPR146141 added a manual test for PAS waveform to test
                     waveform start and stop on the following channel combinations:
                     - odd and odd
                     - even and even
                     - odd and even
   01/15/13 athongkh SPR146368 updated the single site sync HUT to test gang
                     pins on generating source waveform with one sync and 
                     measuring waveform with other sync.
   03/12/13 athongkh SPR146802 updated the non-sync HUT to test PTE cache on
                     measure V/I average.
   09/17/13 hhovakim SPR145651: Updated due to a change default value of 
                     "Invalid measure value" to UTL_FAIL_VALUE                                
   03/03/15 vkurkchi Replace ExecuteSetupObject with UnitTestSetupObjects
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   03/07/16 lbabayan SPR160799: Added test case TEST(SYSConnectHDVItoDVM) for CalBus connection testing using SYS.Connect() API.
                                The test runs only on DMDx testers, because SYS.Connect() API for Diamond testers currently support only Dpin96. 
   08/17/16 tlamson  Updated .una file to use Standard cal
   10/16/16 athongkh Updated viHdviLIB.cpp to add tests for the 161696 fix
   11/10/16 athongkh Updated viHdviLIB.cpp to remove one of the tests added
                     for 161696 since it did not work reliably for all testers.
   01/17/17 athongkh Updated viHdviLIB.cpp to add a test for 165821 (VClamps).
   01/18/17 athongkh Updated viHdviLIB.cpp to update the VFVMCpuTrigger to increase measure samples.
   09/06/17 athongkh Updated viHdviLIB.cpp to add the connect/disconnect state
                     on sot/eot for SPR169204.
   10/09/18 gschuman Updated viHdviLIB.cpp to add test coverage for VI optimization project - CFM version of DCTEST.Measure()
   10/31/18 tlamson  SPR173825 Add test coverage for VI optimization project - CFM version of DCTEST.Measure()
   09/26/23 nrangwal Fixed the README.txt for ganged by 4 resister value from 6 Ohms to 4 Ohms.
   04/29/24 mawong   SPR191036 updated viHdviLIB.cpp to add TEST(FORCE_SPR191036) for the fix, this test would be run in simulation only.

   Supported Testers: Diamond, Phoenix
   Required HW: DIBU board on slot 10, HDVI on any other slot, 2 D96s.
   Required Load Board: HDVI Jig
			389-7667-00 PCB, DTP (DUT TEST POINTS) + (5) 131-8725-00 Connectors
			And resistor loads on gang and non-gang channels.
			Remove loadboards from the first 2 D96s.
     Associated Adapter Board(s): using "my_lb"

   Instrctions on the PAS waveform manual test for channel combination
   (odd/odd, even/even, odd/even):
   - setenv HOLD_DEBUG 1
   - launch OpTool and load viHdviHUT.una
   - execute Start to set up the Breakpoint
   - On OpTool, click Break and select On
   - On OpTool, click B and select Scope (pop-up manual)
   - execute Start and following the instructions on the Dataviewer and
     Breaktool.
   - unsetenv HOLD_DEBUG

   Channels, pins, pin groups, and resistor values

     Diamond     Unison       Resistor
     Channels    Channels     Values
     ----------------------------------
     0-1         1-2          1 M Ohms
     2-3         3-4          1 M Ohms, 0.1 uF
     4-7         5-8          40 Ohms
     8-11        9-12         392 Ohms
     12-15       13-16        3920 Ohms
     16-19       17-20        8 Ohms (ganged by 2)
     20-23       21-24        8 Ohms (ganged by 2)
     24-31       25-32        4 Ohms (ganged by 4)
     32-39       33-40        4 Ohms (ganged by 4)
     40-55       41-56        2 Ohms (ganged by 8)
     56-71       57-72        2 Ohms (ganged by 8)

     Pins        Unison Channels
     -------------------------------
     Pin1        1, 3
     Pin2        2, 4
     Pin3        5, 7
     Pin4        6, 8
     Pin5        9, 11
     Pin6        10, 12
     Pin7        13, 15
     Pin8        14, 16
     pin9        17, 21
     pin10       19, 23
     pin11       25, 33
     pin12       29, 37
     pin13       41, 57
     pin14       49, 65

     PinGroups   Pins
     -------------------------------
     Odd1        Pin1, Pin3
     Even1       Pin2, Pin4
     All1        Pin1, Pin2, Pin3, Pin4
     Odd2        Pin5, Pin7
     Even2       Pin6, Pin8
     All2        Pin5, Pin6, Pin7, Pin8
     Odd3        Pin7
     Even3       Pin8
     All3        Pin7, Pin8
     Odd4        Pin1
     Even4       Pin2
     All4        Pin1, Pin2
     Odd5        Pin3
     Even5       Pin4
     All5        Pin3, Pin4
     GangBy2     Pin9, Pin10
     GangBy4     Pin11, Pin12
     GangBy8     Pin13, Pin14

   API's Tested:
     Config
       VI.SetConfig
       VI.SetConfigIndependent
       VI.GetConfigV
       VI.GetConfigI
       VI.GetConfigMode
     Connect
       VI.Connect
       VI.ConnectDZ
       VI.Gate
       VI.Disconnect
       VI.ConnectMS
       VI.DisconnectMS
       VI.SetSwitchMode
       VI.SetGateMode
       VI.SetGateTime
       VI.GetConnectPath
       VI.GetConnectMode
       VI.GetConnectDZMode
       VI.GetSwitchMode
       VI.GetGateState
       VI.GetMeasureTriggerConnectState
       VI.GetMeasureTriggerSyncRef
       VI.GetSourceTriggerConnectState
       VI.GetSourceTriggerSyncRef
       VI.GetMSState
       VI.GetGateTime
     Clamp
       VI.SetClampsI
       VI.GetClampImax
       VI.GetClampImin
       VI.SetClampsV
       VI.GetClampVmax
       VI.GetClampVmin
     Force
       VI.ForceV
       VI.ForceI
       VI.Force
       VI.GetForceV
       VI.GetForceVRange
       VI.GetForceI
       VI.GetForceIRange
       VI.GetForceType 
     Measure
       VI.SetInvalidMeasureValue
       VI.GetInvalidMeasureValue
       VI.SetMeasureVRange
       VI.GetMeasureVRange
       VI.SetMeasureIRange
       VI.GetMeasureIRange
       VI.SetMeasureSamples
       VI.GetMeasureSamples
       VI.SetMeasureDelay
       VI.GetMeasureDelay
       VI.SetMeasureFilter
       VI.GetMeasureFilterType
       VI.GetMeasureFilterFrequency
       VI.SetMeasureMethod
       VI.GetMeasureMethod
       VI.InitializeMeasure
       VI.MeasureVAverage
       VI.MeasureVSamples
       VI.MeasureVdiffAverage
       VI.MeasureVdiffSamples
       VI.MeasureIAverage
       VI.MeasureISamples
       VI.ClearMeasurements
       VI.StartMeasure
       VI.StartMeasureDiff
       VI.GetMeasureType
       VI.GetMeasureMode
       VI.GetMeasureRefPins
       VI.ReadMeasureAverage
       VI.ReadMeasureSamples
       VI.ReadMeasureGanged
       VI.ReadMeasureCount
       VI.SetSamplesAverageCount
       VI.GetSamplesAverageCount
     Ripple
       VI.ConnectRipple
       VI.DisconnectRipple
       VI.GetRippleConnectPath
       VI.GetRippleMode
       VI.SetRippleGain
       VI.GetRippleGain      
     Waveform
       VI.DefineWaveform
       VI.DefineSineWaveform
       VI.DefineRampWaveform
       VI.DefineTriangleWaveform
       VI.GetWaveformType
       VI.GetWaveformForceType
       VI.GetWaveformSamples
       VI.SetWaveformSampleRate
       VI.GetWaveformSampleRate
       VI.SetWaveformRange
       VI.GetWaveformRange
       VI.SetWaveformLoopCount
       VI.GetWaveformLoopCount
       VI.GetSineWaveformAmplitude
       VI.GetSineWaveformOffset
       VI.GetSineWaveformPhase
       VI.GetSineWaveformFrequency
       VI.GetRampWaveformStartLevel
       VI.GetRampWaveformStopLevel
       VI.GetTriangleWaveformStartLevel
       VI.GetTriangleWaveformPeakLevel
       VI.LoadWaveform
       VI.SelectWaveform
       VI.PrepareWaveform
       VI.StartWaveform
       VI.StopWaveform
       VI.DeleteWaveform
       VI.DeleteAllWaveforms
       VI.GetWaveformNames
     Compensation
       VI.SetDefaultBandwidth
       VI.SetBandwidthV
       VI.GetCompensationVType
       VI.GetCompensationVCload
       VI.SetBandwidth
       VI.SetAmmeterCompensation
       VI.SetBandwidthFactors
       VI.GetBandwidth
       VI.GetAmmeterCompensation
       VI.GetBandwidthFactors       
     Miscellaneous
       VI.SetTimeout
       VI.GetTimeout
       VI.Wait
       VI.WaitForCharge
       VI.ReadAlarms
       VI.ReadDutyCycleCredit
       VI.EnableAutomaticRails
       VI.SetRailsV
       VI.GetRailVmax
       VI.GetRailVmin
       VI.SetSource
       VI.GetSource
       VI.SetAccuracy
       VI.GetAccuracy
       VI.Initialize
       VI.GetConstraints

   Limitations
     Since an odd and even pins are connected together on the loadboard,
     we can only test the zero diff voltage of the odd and even pin pair.

     Need the external trigger support to capture the waveform in the measured
     memory. Currently, we need to use a scope to see a waveform.

   Instructions: run viHdviHUT.ut on tester.
     There should be no error messages. All tests must pass.

2. viHdviSyncSSiteHUT.ut

   Purpose: Test all VI APIs on Diamond HDVI for sync trigger on siggle site
   Owner:   Anthony Thongkham
   Created: 05/12/2010

   History:
   Date:    Name     Description of change
   ================================================
   06/03/10 stang/
            athongkh Updated with a separate entry for viHdviSyncSSiteHUT.ut
   06/10/10 athongkh Updated to support new HDVI loadboard
   09/09/10 FDN      Added digital pin connection before PatternBurst.
   11/26/10 athongkh SPR130822 updated viHdviSyncSSiteHUT.cpp to add 
                     VI.SelectWaveform and VI.PrepareWaveform calls before 
                     VI.StartWaveform.
   03/23/12 tlamson  Added note to require 2 D96s and to remove their loadboards.
   03/31/13 athongkh Added current waveform tests for gang pins.
   06/21/13 tlamson  Translated to UDIG
   07/24/13 tlamson  Fixed a bug in WaveformTable
   06/17/15 ncolijn  Updated to match the waveform start change (VIS 1st sample on output)
   03/17/21 vtien    SPR183043 Added tests ForceVAfterWaveformStopped and ForceIAfterWaveformStopped for the fix
   09/26/23 nrangwal Fixed the README.txt for ganged by 4 resister value from 6 Ohms to 4 Ohms.

   Supported Testers: Diamond, Phoenix
   Required HW: DIBU board on slot 10, HDVI on any other slot, 2 D96s.
   Required Load Board: HDVI Jig
			389-7667-00 PCB, DTP (DUT TEST POINTS) + (5) 131-8725-00 Connectors
			And resistor loads on gang and non-gang channels.
			Remove loadboards from the first 2 D96s.
     Associated Adapter Board(s): using "my_lb"

   Channels, pins, pin groups, and resistor values

     Diamond     Unison       Resistor
     Channels    Channels     Values
     ----------------------------------
     0-1         1-2          1 M Ohms
     2-3         3-4          1 M Ohms, 0.1 uF
     4-7         5-8          40 Ohms
     8-11        9-12         392 Ohms
     12-15       13-16        3920 Ohms
     16-19       17-20        8 Ohms (ganged by 2)
     20-23       21-24        8 Ohms (ganged by 2)
     24-31       25-32        4 Ohms (ganged by 4)
     32-39       33-40        4 Ohms (ganged by 4)
     40-55       41-56        2 Ohms (ganged by 8)
     56-71       57-72        2 Ohms (ganged by 8)

     Pins        Unison Channels
     -------------------------------
     PwrPin1        13
     PwrPin2        14
     PwrPin3        15
     PwrPin4        16
     PwrPin5        5
     PwrPin6        6
     PwrPin7        7
     PwrPin8        8
     PwrPin9        25
     PwrPin10       27
     PwrPin11       29
     PwrPin12       31
     PwrPin13       33
     PwrPin14       35
     PwrPin15       41
     PwrPin16       45
     PwrPin17       49
     PwrPin18       53
     PwrPin19       57
     PwrPin20       61
     P00-P31        0-30,96

     PinGroups   Pins
     -------------------------------
     OddPwrPins  PwrPin3, PwrPin5, PwrPin7
     EvenPwrPins PwrPin4, PwrPin6, PwrPin8
     SourceGangBy2Pins PwrPin9, PwrPin11, PwrPin13
     MeasGangBy2Pins   PwrPin10, PwrPin12, PwrPin14
     SourceGangBy4Pins PwrPin15, PwrPin17, PwrPin19
     MeasGangBy4Pins   PwrPin16, PwrPin18, PwrPin20
     AllPwrPins  PwrPin3, PwrPin4, PwrPin5, PwrPin6, PwrPin7, PwrPin8
     Lbus        P00-P15
     Hbus        P16-P31
     DataPins    Lbus, Hbus
     AllPins     DataPins
     ChanA       P00, P04, P08, P12, P16, P20, P24,P28
     ChanA       P01, P05, P09, P13, P17, P21, P25,P29
     ChanA       P02, P06, P10, P14, P18, P22, P26,P30
     ChanA       P03, P07, P11, P15, P19, P23, P27,P31
     

   API's Tested:
     Config
       None (tested in viHdviHUT.ut)
     Connect
       VI.Connect 
       VI.Gate 
       VI.Disconnect
       VI.ConnectMeasureTrigger 
       VI.ConnectSourceTrigger  
       VI.DisconnectMeasureTrigger 
      VI.DisconnectSourceTrigger  
     Clamp
       None (tested in viHdviHUT.ut)     
     Force
       VI.Force
     Measure
       VI.SetInvalidMeasureValue
       VI.GetInvalidMeasureValue
       VI.SetMeasureMethod
       VI.GetMeasureMethod
       VI.InitializeMeasure
       VI.ClearMeasurements 
       VI.StartMeasure
       VI.ReadMeasureAverage
       VI.ReadMeasureSamples
       VI.ReadMeasureCount
     Ripple
       None (tested in viHdviHUT.ut)    
     Waveform
       VI.DefineWaveform 
       VI.DefineSineWaveform 
       VI.DefineRampWaveform 
       VI.DefineTriangleWaveform 
       VI.SetWaveformSampleRate
       VI.GetWaveformSampleRate
       VI.SetWaveformRange
       VI.GetWaveformRange
       VI.LoadWaveform
       VI.SelectWaveform
       VI.PrepareWaveform
       VI.StartWaveform
       VI.StopWaveform
       VI.DeleteWaveform
     Compensation
       None (tested in viHdviHUT.ut)
     Miscellaneous
       VI.SetTimeout
       VI.GetTimeout
       VI.Wait
       
   Instructions:  viHdviSyncSSiteHUT.ut on tester.
     There should be no error messages. All tests must pass.

3. viHdviSyncMSiteHUT.ut

   Purpose: Test all VI APIs on Diamond HDVI for sync trigger on multiple sites
   Owner:   Anthony Thongkham
   Created: 05/12/2010

   History:
   Date:    Name     Description of change
   ================================================
   06/03/10 stang/
            athongkh Updated with a separate entry for viHdviSyncMSiteHUT.ut
   06/10/10 athongkh Updated to support new HDVI loadboard
   09/09/10 FDN      Added digital pin connection before PatternBurst.
   11/09/10 athongkh SPR131286 updated HUT to support the samples average
                     count.
   12/11/10 athongkh SPR132682 Updated viHdviSyncMSiteLIB.cpp to test
                     VI.StartMeasure and VI.MeasureV/ISamples/Average for the
                     sync trigger.
   06/21/13 tlamson  Translated to UDIG
   07/24/13 tlamson  Fixed a bug in WaveformTable
   09/26/23 nrangwal Fixed the README.txt for ganged by 4 resister value from 6 Ohms to 4 Ohms.

   Supported Testers: Diamond, Phoenix
   Required HW: DIBU board on slot 10, HDVI on any other slot
   Required Load Board: HDVI Jig
			389-7667-00 PCB, DTP (DUT TEST POINTS) + (5) 131-8725-00 Connectors
			And resistor loads on gang and non-gang channels.
     Associated Adapter Board(s): using "my_lb"

   Channels, pins, pin groups, and resistor values

     Diamond     Unison       Resistor
     Channels    Channels     Values
     ----------------------------------
     0-1         1-2          1 M Ohms
     2-3         3-4          1 M Ohms, 0.1 uF
     4-7         5-8          40 Ohms
     8-11        9-12         392 Ohms
     12-15       13-16        3920 Ohms
     16-19       17-20        8 Ohms (ganged by 2)
     20-23       21-24        8 Ohms (ganged by 2)
     24-31       25-32        4 Ohms (ganged by 4)
     32-39       33-40        4 Ohms (ganged by 4)
     40-55       41-56        2 Ohms (ganged by 8)
     56-71       57-72        2 Ohms (ganged by 8)

     Pins        Unison Channels
     -------------------------------
     Pin1        1, 3
     Pin2        2, 4
     Pin3        5, 7
     Pin4        6, 8
     Pin5        9, 11
     Pin6        10, 12
     Pin7        13, 15
     Pin8        14, 16
     pin9        17, 21
     pin10       19, 23
     pin11       25, 33
     pin12       29, 37
     pin13       41, 57
     pin14       49, 65
     P00-P31     0-31, 96-127

     PinGroups   Pins
     -------------------------------
     Odd1        Pin1, Pin3
     Even1       Pin2, Pin4
     All1        Pin1, Pin2, Pin3, Pin4
     Odd2        Pin5, Pin7
     Even2       Pin6, Pin8
     All2        Pin5, Pin6, Pin7, Pin8
     Odd3        Pin7
     Even3       Pin8
     All3        Pin7, Pin8
     Odd4        Pin1
     Even4       Pin2
     All4        Pin1, Pin2
     Odd5        Pin3
     Even5       Pin4
     All5        Pin3, Pin4
     GangBy2     Pin9, Pin10
     GangBy4     Pin11, Pin12
     GangBy8     Pin13, Pin14

   API's Tested:
     Config
       None (tested in viHdviHUT.ut)
     Connect
       VI.Connect
       VI.Disconnect
       VI.ConnectMeasureTrigger 
       VI.DisconnectMeasureTrigger    
     Clamp
       None (tested in viHdviHUT.ut)
     Force
       VI.Force
     Measure
       VI.SetMeasureMethod
       VI.GetMeasureMethod
       VI.InitializeMeasure
       VI.ClearMeasurements
       VI.StartMeasure
       VI.StartMeasureDiff
       VI.ReadMeasureAverage
       VI.ReadMeasureCount
     Ripple
       None (tested in viHdviHUT.ut)   
     Waveform
       None (tested in viHdviHUT.ut and viHdviSyncSSiteHUT.ut)
     Compensation
       None (tested in viHdviHUT.ut)    
     Miscellaneous
       VI.SetTimeout
       VI.GetTimeout
       VI.Wait
       VI.Initialize

   Instructions: viHdviSyncMSiteHUT.ut on tester.
     There should be no error messages. All tests must pass.

4. viHdviSyncSSiteSDpinHUT.ut

   Purpose: Test all VI APIs on Diamond HDVI for sync trigger on siggle site
            single DPIN96.
   Owner:   Anthony Thongkham
   Created: 04/23/2013

   History:
   Date:    Name     Description of change
   ================================================
   04/23/13 athongkh Added an initial version.
   08/20/13 tlamson  Translated to UDIG.
   06/17/15 ncolijn  Updated to match the waveform start change (VIS 1st sample on output)
   09/26/23 nrangwal Fixed the README.txt for ganged by 4 resister value from 6 Ohms to 4 Ohms.

   Supported Testers: Diamond, Phoenix
   Required HW: DIBU board on slot 10, HDVI on any other slot, 1 DPIN96.
   Required Load Board: HDVI Jig
			389-7667-00 PCB, DTP (DUT TEST POINTS) + (5) 131-8725-00 Connectors
			And resistor loads on gang and non-gang channels.
			Remove loadboards from the first 2 D96s.
     Associated Adapter Board(s): using "my_lb"

   Channels, pins, pin groups, and resistor values

     Diamond     Unison       Resistor
     Channels    Channels     Values
     ----------------------------------
     0-1         1-2          1 M Ohms
     2-3         3-4          1 M Ohms, 0.1 uF
     4-7         5-8          40 Ohms
     8-11        9-12         392 Ohms
     12-15       13-16        3920 Ohms
     16-19       17-20        8 Ohms (ganged by 2)
     20-23       21-24        8 Ohms (ganged by 2)
     24-31       25-32        4 Ohms (ganged by 4)
     32-39       33-40        4 Ohms (ganged by 4)
     40-55       41-56        2 Ohms (ganged by 8)
     56-71       57-72        2 Ohms (ganged by 8)

     Pins        Unison Channels
     -------------------------------
     PwrPin1        13
     PwrPin2        14
     PwrPin3        15
     PwrPin4        16
     PwrPin5        5
     PwrPin6        6
     PwrPin7        7
     PwrPin8        8
     PwrPin9        25
     PwrPin10       27
     PwrPin11       29
     PwrPin12       31
     PwrPin13       33
     PwrPin14       35
     PwrPin15       41
     PwrPin16       45
     PwrPin17       49
     PwrPin18       53
     PwrPin19       57
     PwrPin20       61
     P00-P31        0-31,

     PinGroups   Pins
     -------------------------------
     OddPwrPins  PwrPin3, PwrPin5, PwrPin7
     EvenPwrPins PwrPin4, PwrPin6, PwrPin8
     SourceGangBy2Pins PwrPin9, PwrPin11, PwrPin13
     MeasGangBy2Pins   PwrPin10, PwrPin12, PwrPin14
     SourceGangBy4Pins PwrPin15, PwrPin17, PwrPin19
     MeasGangBy4Pins   PwrPin16, PwrPin18, PwrPin20
     AllPwrPins  PwrPin3, PwrPin4, PwrPin5, PwrPin6, PwrPin7, PwrPin8

   API's Tested:
     Config
       None (tested in viHdviHUT.ut)
     Connect
       VI.Connect 
       VI.Gate 
       VI.Disconnect
       VI.ConnectMeasureTrigger 
       VI.ConnectSourceTrigger  
       VI.DisconnectMeasureTrigger 
       VI.DisconnectSourceTrigger  
     Clamp
       None (tested in viHdviHUT.ut)     
     Force
       VI.Force
     Measure
       VI.SetInvalidMeasureValue
       VI.GetInvalidMeasureValue
       VI.SetMeasureMethod
       VI.GetMeasureMethod
       VI.InitializeMeasure
       VI.ClearMeasurements 
       VI.StartMeasure
       VI.ReadMeasureAverage
       VI.ReadMeasureSamples
       VI.ReadMeasureCount
     Ripple
       None (tested in viHdviHUT.ut)    
     Waveform
       VI.DefineWaveform 
       VI.DefineSineWaveform 
       VI.DefineRampWaveform 
       VI.DefineTriangleWaveform 
       VI.SetWaveformSampleRate
       VI.GetWaveformSampleRate
       VI.SetWaveformRange
       VI.GetWaveformRange
       VI.LoadWaveform
       VI.SelectWaveform
       VI.PrepareWaveform
       VI.StartWaveform
       VI.StopWaveform
       VI.DeleteWaveform
     Compensation
       None (tested in viHdviHUT.ut)
     Miscellaneous
       VI.SetTimeout
       VI.GetTimeout
       VI.Wait
       
   Instructions:  viHdviSyncSSiteSDpinHUT.ut on tester.
     There should be no error messages. All tests must pass.

5. viHdviPowerConsumptionHUT.ut

   Purpose: Test all VI APIs on Diamond HDVI for power consumption.
   Owner:   Anthony Thongkham
   Created: 06/01/2015

   History:
   Date:    Name     Description of change
   ================================================
   06/01/15 athongkh Added an initial version.
   06/17/15 ncolijn  Fixed to run under U4.X
   08/26/17 athongkh Fixed a test on power consumption to verify SPR169106.
                     When current changes between low and high currents
                     (15uA->1mA->30mA->15uA->1mA->32mA->15uA->1mA->32mA),
                     the gang mode changes to ungang and then regang.
                     This caused a problem in a power consumption calculation.

   Supported Testers: Diamond, Phoenix
   Required HW: DIBU board on slot 10, HDVI on any other slot,
   Required Load Board: HDVI Jig
			389-7667-00 PCB, DTP (DUT TEST POINTS) + (5) 131-8725-00 Connectors
			And resistor loads on gang and non-gang channels.
			Remove loadboards from the first 2 D96s.
     Associated Adapter Board(s): using "my_lb"

   Channels, pins, pin groups, and resistor values

     Pins        Unison Channels  Gang
     ----------------------------------
     pin1        1, 9             8
     pin2        17, 25           8
     pin3        33, 41           8
     pin4        49, 51           2
     pin5        53, 55           2
     pin6        57, 59           2

     PinGroups   Pins
     ----------------------------------
     pgGangBy8   pin1, pin2, pin3
     pgGangBy2   pin4, pin5, pin6

   API's Tested:
     Config
       None (tested in viHdviHUT.ut)
     Connect
       VI.Connect 
       VI.Gate 
       VI.Disconnect
     Clamp
       None (tested in viHdviHUT.ut)     
     Force
       VI.Force
     Measure
       VI.SetMeasureFilter
       VI.SetMeasureIRange
       VI.SetMeasureSamples
       VI.SetMeasureDelay
       VI.MeasureIAverage
     Ripple
       None (tested in viHdviHUT.ut)    
     Waveform
       None
     Compensation
       None (tested in viHdviHUT.ut)
     Miscellaneous
       VI.SetTimeout
       
   Instructions:  viHdviPowerConsumptionHUT.ut on tester.
     The tests should pass but with similar error messages in the DataViewer:
------------
Expected exception output on the following 2 lines.
Exceeded Power Consumption: 14.999760128
Exceeded Power Consumption: 17.399702998
------------
      There should be similar error messages in the ErrorTool:
------------
>> __ADVISORY 1:__________________________________
<< __ERROR 1:_____________________________________
Warning: CSCERROR: Hardware failure when turning on the VIS channel: Exceeding the maximum power consumption!
Pin: pgGangBy2
Force I: S1D[3] = 0.5,0.5,0.5, S1D[3] = 0.5,0.5,0.5
Force I Range: S1D[3] = 0.5,0.5,0.5, S1D[3] = 0.5,0.5,0.5

<< __ERROR 2:_____________________________________
Warning: CSCERROR: Hardware failure when turning on the VIS channel: Exceeding the maximum power consumption!
Pin: pgGangBy2
Measure Type: VI_MEASURE_TYPE::VI_MEASURE_V
Measure V Range: S1D[3] = 1,1,1, S1D[3] = 1,1,1
------------

6. viHdviSysTrigSSiteHUT.ut

   Purpose: Test all VI APIs on Diamond HDVI for SYS trigger on siggle site
   Owner:   Anthony Thongkham
   Created: 11/12/2015

   History:
   Date:    Name     Description of change
   ================================================
   11/12/15 ncolijn  Qualify this HUT into the SQA test suite
   07/12/22 azunino  SPR187799 Updated so SYS.GenerateTrigger() is in context
                     of SYS.ConnectSyncRef() and SYS.DisconnectSyncRef()
   09/26/23 nrangwal Fixed the README.txt for ganged by 4 resister value from 6 Ohms to 4 Ohms.

   Supported Testers: Diamond, Phoenix
   Required HW: DIBU board on slot 10, HDVI on any other slot.
   Required Load Board: HDVI Jig
			389-7667-00 PCB, DTP (DUT TEST POINTS) + (5) 131-8725-00 Connectors
			And resistor loads on gang and non-gang channels.
			Remove loadboards from the first 2 D96s.
     Associated Adapter Board(s): using "my_lb"

   Channels, pins, pin groups, and resistor values

     Diamond     Unison       Resistor
     Channels    Channels     Values
     ----------------------------------
     0-1         1-2          1 M Ohms
     2-3         3-4          1 M Ohms, 0.1 uF
     4-7         5-8          40 Ohms
     8-11        9-12         392 Ohms
     12-15       13-16        3920 Ohms
     16-19       17-20        8 Ohms (ganged by 2)
     20-23       21-24        8 Ohms (ganged by 2)
     24-31       25-32        4 Ohms (ganged by 4)
     32-39       33-40        4 Ohms (ganged by 4)
     40-55       41-56        2 Ohms (ganged by 8)
     56-71       57-72        2 Ohms (ganged by 8)

     Pins        Unison Channels
     -------------------------------
     PwrPin1        13
     PwrPin2        14
     PwrPin3        15
     PwrPin4        16
     PwrPin5        5
     PwrPin6        6
     PwrPin7        7
     PwrPin8        8
     PwrPin9        25
     PwrPin10       27
     PwrPin11       29
     PwrPin12       31
     PwrPin13       33
     PwrPin14       35
     PwrPin15       41
     PwrPin16       45
     PwrPin17       49
     PwrPin18       53
     PwrPin19       57
     PwrPin20       61
     P00-P31        0-30,96

     PinGroups   Pins
     -------------------------------
     OddPwrPins  PwrPin3, PwrPin5, PwrPin7
     EvenPwrPins PwrPin4, PwrPin6, PwrPin8
     SourceGangBy2Pins PwrPin9, PwrPin11, PwrPin13
     MeasGangBy2Pins   PwrPin10, PwrPin12, PwrPin14
     SourceGangBy4Pins PwrPin15, PwrPin17, PwrPin19
     MeasGangBy4Pins   PwrPin16, PwrPin18, PwrPin20
     AllPwrPins  PwrPin3, PwrPin4, PwrPin5, PwrPin6, PwrPin7, PwrPin8
     Lbus        P00-P15
     Hbus        P16-P31
     DataPins    Lbus, Hbus
     AllPins     DataPins
     ChanA       P00, P04, P08, P12, P16, P20, P24,P28
     ChanA       P01, P05, P09, P13, P17, P21, P25,P29
     ChanA       P02, P06, P10, P14, P18, P22, P26,P30
     ChanA       P03, P07, P11, P15, P19, P23, P27,P31
     

   API's Tested:
     Config
       None (tested in viHdviHUT.ut)
     Connect
       VI.Connect 
       VI.Gate 
       VI.Disconnect
       VI.ConnectMeasureTrigger 
       VI.ConnectSourceTrigger  
       VI.DisconnectMeasureTrigger 
      VI.DisconnectSourceTrigger  
     Clamp
       None (tested in viHdviHUT.ut)     
     Force
       VI.Force
     Measure
       VI.SetInvalidMeasureValue
       VI.GetInvalidMeasureValue
       VI.SetMeasureMethod
       VI.GetMeasureMethod
       VI.InitializeMeasure
       VI.ClearMeasurements 
       VI.StartMeasure
       VI.ReadMeasureAverage
       VI.ReadMeasureSamples
       VI.ReadMeasureCount
     Ripple
       None (tested in viHdviHUT.ut)    
     Waveform
       VI.DefineWaveform 
       VI.DefineSineWaveform 
       VI.DefineRampWaveform 
       VI.DefineTriangleWaveform 
       VI.SetWaveformSampleRate
       VI.GetWaveformSampleRate
       VI.SetWaveformRange
       VI.GetWaveformRange
       VI.LoadWaveform
       VI.SelectWaveform
       VI.PrepareWaveform
       VI.StartWaveform
       VI.StopWaveform
       VI.DeleteWaveform
     Compensation
       None (tested in viHdviHUT.ut)
     Miscellaneous
       VI.SetTimeout
       VI.GetTimeout
       VI.Wait
     System Trigger
       SYS.ConnectSyncRef
       SYS.GenerateTrigger
       SYS.DisconnectSyncRef
       
   Instructions:  viHdviSysTrigSSiteHUT.ut on tester.
     There should be no error messages. All tests must pass.

7. viHdviGangGroupsHUT.ut

   Purpose: Test reusability of the gang resource groups on Diamond HDVI on single sites.
   Owner:   Anthony Thongkham
   Created: 11/12/2015

   History:
   Date:    Name     Description of change
   ================================================
   11/12/15 athongkh Qualifying the viHdviGangGroupsHUT.ut for SQA test suite
   09/26/23 nrangwal Fixed the README.txt for ganged by 4 resister value from 6 Ohms to 4 Ohms.

   Supported Testers: Diamond, Phoenix
   Required HW: DIBU board on slot 10, HDVI on any other slot
   Required Load Board: Load board is not used but it is OK to leave it on. 
     Associated Adapter Board(s): using "my_lb"

   Channels, pins, pin groups, and resistor values

     Diamond     Unison       Resistor
     Channels    Channels     Values
     ----------------------------------
     0-1         1-2          1 M Ohms
     2-3         3-4          1 M Ohms, 0.1 uF
     4-7         5-8          40 Ohms
     8-11        9-12         392 Ohms
     12-15       13-16        3920 Ohms
     16-19       17-20        8 Ohms (ganged by 2)
     20-23       21-24        8 Ohms (ganged by 2)
     24-31       25-32        4 Ohms (ganged by 4)
     32-39       33-40        4 Ohms (ganged by 4)
     40-55       41-56        2 Ohms (ganged by 8)
     56-71       57-72        2 Ohms (ganged by 8)

     Pins        Unison Channels
     -------------------------------
     Pin1        1, gang by 2
     Pin2        3, gang by 2
     Pin3        5, gang by 2
     Pin4        7, gang by 2
     ...
     Pin36       71, gang by 2

     PinGroups   Pins
     -------------------------------
     pinGroupAll Pin1, Pin2, Pin3, Pin4, ... Pin36

   API's Tested:
     Config
       None (tested in viHdviHUT.ut)
     Connect
       VI.Gate
       VI.Connect
       VI.Disconnect
     Clamp
       None (tested in viHdviHUT.ut)
     Force
       VI.Force
     Measure
       VI.SetMeasureMethod
       VI.InitializeMeasure
       VI.StartMeasure
       VI.ReadMeasureAverage
     Ripple
       None (tested in viHdviHUT.ut)   
     Waveform
       None (tested in viHdviHUT.ut and viHdviSyncSSiteHUT.ut)
     Compensation
       None (tested in viHdviHUT.ut)    
     Miscellaneous
       None (tested in viHdviHUT.ut)

   Instructions: viHdviGangGroupsHUT.ut on tester.
     There should be no error messages. All tests must pass.


   Notes: Since DPIN96 can only generate one source sync per instrument and 
     there are mostly two DPIN96 instruments per D10 tester in our labs, I had
     to create two HDVI Sync HUT's. The first HUT is viHdviSyncMSiteHUT that 
     is focusing on testing Sync in multiple sites (one Source Sync pin per
     site on DPIN96 but multiple Destination pins on HDVI). It tests 
     exhaustively on ADC measurements for VFVM, VFVMDiff, VFIM, IFIM, IFVM 
     on non-gang, ganged by 2, ganged by 4, and ganged by 8 with constant force
     voltage or current. The second HUT is viHdviSyncSSiteHUT that is focusing
     on testing the VIS/PAS waveform generation on HDVI odd channels and ADC 
     measurements on the even channels of the odd/even pairs. One sync line 
     from DPIN96 will trigger the VIS/PAS source memory on HDVI odd channels
     and another sync line from DPIN96 will trigger the ADC measurements on 
     HDVI even channels.

AUT's
-----
None



