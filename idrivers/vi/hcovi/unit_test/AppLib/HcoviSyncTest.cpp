#include <Unison.h>


IntS SyncFunction(const PinML& TestPins, const PinML& DigPins, const PinML& forcepin,  const PinML& measpin)
{
printf("Begin of HCOVI sync test \n");
//UTL_TIME myTime;
    DIGITAL.SetVihVil (DigPins, 3 /*V*/, 0 /*V*/);    
    DIGITAL.Connect (DigPins, DIGITAL_DCL_TO_DUT);  
//Setup force Statements 
    FloatM1D voltage(forcepin.GetNumPins() );
    voltage[SITE_1] = 7.5 /*V*/;
    voltage[SITE_2] = 6.0 /*V*/;  
printf("Voltage ="); 
voltage.Print();
printf("\n"); 
    VI.Connect   (forcepin, VI_TO_ABUS, VI_MODE_REMOTE); 
    VI.ForceV    (forcepin, voltage);
    VI.SetClampsI(forcepin, 10e-3 /*mA*/, -10e-3 /*mA*/);

//setup measure
    //VI.Connect   (measpin, VI_TO_DUT, VI_MODE_REMOTE, VI_MODE_LOCAL);   
	 VI.Connect   (measpin, VI_TO_ABUS, VI_MODE_REMOTE);   
    VI.SetClampsV(measpin, 16 /*V*/, -16 /*V*/);
    VI.ForceI    (measpin, 0e-3 /*mA*/);

//gate on
    VI.Gate (TestPins, VI_GATE_ON);

//setup measurement
    VI.SetMeasureVRange (measpin, 16 /*V*/);
    VI.SetMeasureMethod (MEASURE_SERIAL);
    VI.SetMeasureSamples(measpin, 100);

//connect sync trig
    StringS myPattern = "MyPattern";
    DIGITAL.ConnectSyncRefs (myPattern);
    VI.ConnectMeasureTrigger (measpin, VI_TRIGGER_START, "MySyncRef");
    StringS exPattern = "MyPattern.StartSingle";
    DIGITAL.ExecutePattern (exPattern);
    FloatM1D  simValue(measpin.GetNumPins(), 6.0 /*V*/);
    FloatM2D  simM2D(measpin.GetNumPins(),100 , 7.5 /*V*/);
printf("Simulated Values simValue = " );
simValue.Print();
printf("Simulated Values simM2D = " );
simM2D.Print();
simM2D[SITE_2] = 6.0;
printf("Simulated Values site 2 changed simM2D = " );
simM2D.Print();
//Make Measurement
UnsignedS hour, minute, second;
//TIME.GetTime(hour, minute,second);
    FloatM2D SamplesRes (measpin.GetNumPins(), 100 , 0.0 /*V*/);
    FloatM1D SamplesAvg (measpin.GetNumPins(), 0.0 /*V*/);
//TIME.StartTimer();    
//myTime.StartTimer();
     VI.MeasureVSamples(measpin,  SamplesRes, simM2D);
     VI.MeasureVAverage(measpin, SamplesAvg, simValue);

//FloatS resultTime = myTime.StopTimer();
    if(SamplesRes[SITE_1] < 7.4 /*V*/ || SamplesRes[SITE_1] > 7.6 /*V*/)
        printf("result Site 1 is out or range \n" );
    else if ( SamplesRes[SITE_2] < 5.9 /*V*/ || SamplesRes[SITE_2] > 6.1 /*V*/)
        printf("result Site 2 is out or range \n" );
    else
    {
        printf("SamplesRes[SITE_1] = " );
        SamplesRes[SITE_1].Print();
        printf("\n" );
        printf("SamplesRes[SITE_2] = " );
        SamplesRes[SITE_2].Print();
        printf("\n" );
    }

        printf("SamplesAvg = " );
        SamplesAvg.Print();
        printf("\n" );

    VI.Disconnect(measpin);
    VI.Disconnect(forcepin);
    DIGITAL.AbortPattern();    
     
    
	return 0;
}

