List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. TestDctmHUT.ut

   Purpose: Test hardware specific APIs on DCTM
   Owner:   Levon Babayan
   Created: 04/18/2016

   Merged HUT for DMDx and Xseries testers.

   History DMDx:
   Date:      Name     Description of change
   ================================================
   03/03/2011 jfulco   Created
   08/10/2011 tpetrov  Corrected pin type parameters in the UNA
   08/15/2011 jfulco   Pins modified 
   08/21/2012 kjin     Added more syntaxes and broaden the coverage of HUT
   01/15/2013 jfulco   Adjusted limits
   07/29/2013 jfulco   Added DC source cal API
   07/31/2013 jfulco   Added over range check
   03/01/2014 dshahnaz Ported DCTM HUT to OSPREY
   05/06/2015 dshahnaz Updated API's coverage.
   05/06/2015 dshahnaz Added "Constraints" test.
   03/22/2018 hmoghada Changed DCTMx source/measure path to THCTL to use Calbus.
   07/16/2021 tlamson  SPR180821 "TestDctMHUT: marginal failure(s)"
                       - DCLoopbackTriangle and DCLoopbackRamp: DMDx and X-Series use the same tolerance
                       - Fixed SelectActiveAdapterBoard to work with DxV.

   Supported Tester:        DMDx & DxV
   Required HW:             DCTMx & THCTL
   Required Load Board:     None

   History Xseries:
   Date:    Name     Description of change
   ================================================
   03/03/2011 jfulco   Created
   08/10/2011 tpetrov  Corrected pin type parameters in the UNA
   08/15/2011 jfulco   Pins modified 
   08/21/2012 kjin     Added more syntaxes and broaden the coverage of HUT
   01/15/2013 jfulco   Adjusted limits
   07/29/2013 jfulco   Added DC source cal API
   07/31/2013 jfulco   Added over range check
   04/09/2015 dshahnaz Updated API's coverage.

   Supported Tester:        X Series
   Required HW:             DCTM & Ovi
   Supported Tester Models: LX, MX and EX
   Required Load Board:     None

   ================================================

   API's Tested:
    DSP.Connect();
    DSP.ConnectDZ();
    DSP.ConnectTrigger();
    DSP.DefineNullWaveform();
    DSP.DefineRampWaveform();
    DSP.DefineSineWaveform();
    DSP.DefineTriangleWaveform();
    DSP.DefineWaveform();
    DSP.DeleteWaveform();
    DSP.Disconnect();
    DSP.DisconnectTrigger();
    DSP.GenerateInternalTriggers();
    DSP.Initialize();
    DSP.LoadWaveform();
    DSP.Prepare();
    DSP.ReadWaveform();
    DSP.Select();
    DSP.SetClockSource();
    DSP.SetCommonModeOffset();
    DSP.SetConfiguration();
    DSP.SetFilter();    
    DSP.SetFunction();    
    DSP.SetOffsetMode();    
    DSP.SetPoints();
    DSP.SetRange();
    DSP.SetSampleRate();
    DSP.SetSamplesPerPoint();
    DSP.SetStaticDCOutput();
    DSP.SetTimeout();
    DSP.SetTriggerDelay();
    DSP.Start();
    DSP.Stop();
    DSP.Wait();
	DSP.ReadOverrangeFlag();
	DSP.GetSampleRate();
	DSP.GetRange();
	DSP.GetMeasureMode();
	DSP.SetUTPAveraging();
	DSP.GetUTPAveraging();
	DSP.GetConstraints();
	DSP.DeleteAllWaveforms();
	DSP.GetSineAmplitude();
	DSP.GetSineOffset();
	DSP.GetSineFrequency();
	DSP.GetSinePhase();
	DSP.GetRampStartLevel();
	DSP.GetRampStopLevel();
	DSP.GetTriangleStartLevel();
	DSP.GetTrianglePeakLevel();
	DSP.GetFilter();
	DSP.GetFilterFrequency();

	Instructions:
		run TestDctmHUT.ut on tester
		There should be no error messages. All tests must pass.

	Note: At least an old cal factors needs to be in place to run HUT, otherwise
		  the results for ACLoopbackNull and DCLoopbackNull tests return with errors.


2.	TestDctmExecuteDCSrcCalHUT.ut
	================================================
	Purpose: Test ExecuteDCSrcCal API on  DMDx and Xseries
	Owner:   Levon Babayan
	Created: 04/18/2016
	
	Merged HUT for DMDx and Xseries testers.

	History DMDx:
	Date:        Name     Description of change
	================================================
        04/24/2019   ryoung   Updated test program to be in normal apps
                              mode instead of UDS diag mode

	Purpose: Test ExecuteDCSrcCal API on DCTMX
	Owner:   dshahnaz
	Created: 05/06/2015
	Supported Tester Model: DMDx
	Required HW: One DCTMx
	Required Load Board:     Removed

	History Xseries:
	Date:        Name     Description of change
	================================================
        04/24/2019   ryoung   Updated test program to be in normal apps
                              mode instead of UDS diag mode

	Purpose: Test ExecuteDCSrcCal API on  X Series
	Owner:   dshahnaz
	Created: 04/09/2015
	Supported Tester Model: X-series
	Required HW: One DCTM
	Required Load Board:     Removed

	API's Tested:
		DSP.ExecuteDCSrcCal();

	Instructions:
		run TestDctmExecuteDCSrcCalHUT.ut on tester


3.	DMDxTestDctmSmartMatrixHUT.ut
	Purpose: Test SmartMatrix Connection APIs on DCTMx
	Owner:   Mkhitar Mkhitaryan
	Created: 10/14/2014

	History:
	Date:       Name       Description of change
	================================================
	10/14/2014  mmkhitar   Created
	10/17/2014  dshahnaz   Added AC/DC Loopback test

	Supported Tester:        DMDx & DxV
	Required HW:             DCTMx
	Required Load Board:     DCTMx Finger Card

	API's Tested:
	DSP.Connect();
	DSP.ConnectDZ();
	DSP.Disconnect();

	Instructions:
		run DMDxTestDctmSmartMatrixHUT.ut on tester
		There should be no error messages. All tests must pass.
		
