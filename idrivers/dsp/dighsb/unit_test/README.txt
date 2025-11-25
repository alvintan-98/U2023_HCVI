

PURPOSE : Test DIGHSB with actual Hardware

OWNER   : Kyo Jin (kjin)

Created : March 10, 2011

History :   03/10/2011  Created
            08/08/2011  tpetrov  	Resolved settling issues.
	    	06/05/2013 	dgoddard    Modified the adapter board to support the new X-Series SQA_UT_LOADBOARD,
				    				renamed TestDighsb.{una,cpp} files to TestDighsbXsHUT.{una,cpp} for X-Series tester,
				    				created seperate TestDighsbDMDxHUT.{una,cpp} files for DMDx tester.
	    	06/21/2013 	dgoddard    Updated required AWG & DIG hardware to be baseline 3 (AWGHSB BL3 and DIGHSB BL3).
	    	05/21/2014 	aday	    Added trigger connections involving DSP_TRIGGER_LOOP
	    08/20/2013 	tlamson     Updated TestDighsbDMDxHUT.una for UDIG syntax. No functional changes.
        09/19/2013  hhovakim    SPR145651: Updated due to a change default value of "Invalid measure value" to UTL_FAIL_VALUE.                                
	    12/12/2013 	tlamson     Updated TestDighsbXsHUT.una adapterboard to match SQA xUT LOADBOARD.
            03/03/2015  vkurkchi Replace SetupEntryObject with UnitTestSetupObjects
            08/17/2016 tlamson   Updated .una file to use Standard cal

SUPPORTED TESTER  :  X-Series MX/EX, and DMDx

REQUIRED HARDWARE : X-Series: AWGHSB BL3[27..28] or SWGHSB[27..28]  AND DIGHSB BL3[25..26]
		     		DMDx    : AWGHSB BL3[3..4] or SWGHSB[3..4]  AND DIGHSB BL3[1..2]

REQUIRED LOADBOARD:  X-Series: X-Series SQA xUT LOADBOARD (Part #: 974-1555-00)
                     DMDx    : HSB LOOPBACK LOADBOARD ( PART #: 954-1210-00 ) or CCTest Loadboard

APIs TESTED:

    DSP.DefineComplexWaveform 		("MeasureWave", inputPins);
    DSP.DefineWaveform 				(WaveformName,  inputPins ); 

    DSP.SetLoopCount   				(WaveformName, 4);
    DSP.SetSampleRate  				(WaveformName, SampleRate); 
    DSP.SetRange       				(WaveformName, Range     );					 
    DSP.SetPoints      				(WaveformName, NumSamples); 
    DSP.SetFilter      				(WaveformName, DSP_FILTER_LOW_PASS, 50e6); 

    DSP.Initialize 					(inputPins);

    DSP.EnableDownconversionMode 	(inputPins, carrierFrequency, 0.0); 
    DSP.DisableDownconversionMode	(inputPins);

    DSP.Connect        				(inputPins, DSP_TO_DUT, DSP_MODE_DIFF);
	DSP.Disconnect	   				(inputPins, DSP_TO_DUT);

    DSP.ConnectTrigger 				(inputPins, DSP_TRIGGER_START, "MySyncRef");
	DSP.GetTriggerConnectState		(inputPins, DSP_TRIGGER_START );
	DSP.GetTriggerSource       		(inputPins, DSP_TRIGGER_START );
	DSP.GetTriggerEvent        		(inputPins, DSP_TRIGGER_START );
	DSP.GetTriggerSyncRef      		(inputPins, DSP_TRIGGER_START );
	DSP.DisconnectTrigger			(inputPins,	DSP_TRIGGER_START);

	//	also verifies DSP_TRIGGER_STEP and DSP_TRIGGER_LOOP trigger types are accepted

	DSP.SetTriggerDelay				(inputPins, 0.025);
	DSP.GetTriggerDelay				(inputPins);

    DSP.DisableLowSamplingMode 		(inputPins);               

    DSP.SetOffsetMode       		(inputPins, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset 		(inputPins, 0.0);              

    DSP.Select 		(WaveformName, inputPins);
    DSP.Prepare		();
    DSP.SetTimeout	(1.0);
    DSP.Wait		(inputPins);

    DSP.ReadWaveform(WaveformName, inputPins, waveData, simData);

    DSP.Start 		(inputPins);
    DSP.Stop  		(InputPins);



INSTRUCTIONS:
    HUT mainly tests functionality of dighsb.  Most of validation and verification of other dighsb syntaxes 
    and their overridden methods are (to be) tested in the EUT.

