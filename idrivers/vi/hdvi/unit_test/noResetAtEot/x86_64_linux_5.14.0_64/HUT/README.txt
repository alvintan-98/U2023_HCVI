
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. viHdviNoResetAtEotHUT.ut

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
   11/26/10 athongkh SPR130822 updated viHdviNoResetAtEotLIB.cpp to add VI.SelectWaveform
                     and VI.PrepareWaveform calls before VI.StartWaveform.
   12/11/10 athongkh SPR132682 Updated viHdviNoResetAtEotLIB.cpp to test VI.StartMeasure
                     and VI.MeasureV/ISamples/Average for the CPU (non-sync)
                     trigger.
   12/14/10 athongkh SPR132829 updated viHdviNoResetAtEotLIB.cpp to check for measure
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
   06/13/11 bwhite   Submit viHdviNoResetAtEotHUT (one HUT only) for Phoenix.
   10/11/11 dbaghdas SPR137332: corrected usage of SyncTables in the *LIB.cpp files
   10/15/11 athongkh SPR138178: The D2P adapter has additional trace resistance and 
                     caused some marginal fail in ganged by 4 and by 8 when 
                     VI_MODE_LOCAL was used in VI.Connect. Fixed the HUT to use 
                     VI_MODE_REMOTE in VI.Connect. Also the additional trace
                     resistance cause the pins that have capactance to fail.
                     Increased the resolution to 20 % in these pins.
   10/25/11 athongkh SPR138690: Added tests on current clamp below a current
                     clamp threshold of 32 mA in viHdviNoResetAtEotHUT and viHdviEUT.
   11/30/11 athongkh SPR134229: The Constraints are tested in both simulator
                     and hardware tester.
   01/14/12 athongkh SPR140088 updated the waveform loop count to support
                     0 (infinite loop) and 1 (one loop).
   03/11/12 athongkh SPR141193 updated sync HUT's to reduce the timeout on 
                     negative tests to save time.
   03/20/12 tlamson  Added note to require 2 D96s and to remove their loadboards.
   03/29/12 tpetrov  Added a test for site serialization with duplicate pins.
   05/09/12 athongkh Updated viHdviNoResetAtEotHUT to use the min settling time. Updated 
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
   10/16/16 athongkh Updated viHdviNoResetAtEotLIB.cpp to add tests for the 161696 fix
   11/10/16 athongkh Updated viHdviNoResetAtEotLIB.cpp to remove one of the tests added
                     for 161696 since it did not work reliably for all testers.
   01/17/17 athongkh Updated viHdviNoResetAtEotLIB.cpp to add a test for 165821 (VClamps).
   01/18/17 athongkh Updated viHdviNoResetAtEotLIB.cpp to update the VFVMCpuTrigger to increase measure samples.
   09/06/17 athongkh Updated viHdviNoResetAtEotLIB.cpp to add the connect/disconnect state
                     on sot/eot for SPR169204.
   10/09/18 gschuman Updated viHdviNoResetAtEotLIB.cpp to add test coverage for VI optimization project - CFM version of DCTEST.Measure()
   10/31/18 tlamson  SPR173825 Add test coverage for VI optimization project - CFM version of DCTEST.Measure()
   04/08/19 athongkh Fixed the README.txt not to require DPIN96 board for the noResetAtEot HUT. 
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

   Instructions: run viHdviNoResetAtEotHUT.ut on tester.
     There should be no error messages. All tests must pass.
     Need to run viHdviNoResetAtEotHUT.ut from this HUT directory or to launch OpTool from this HUT directory and load viHdviNoResetAtEotHUT.una 


AUT's
-----
None



