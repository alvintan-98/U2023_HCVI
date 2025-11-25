#include <Unison.h>
#include <stdio.h>
#include <string.h>
#include <sstream>

const int NumSamples = 100;
// -------------------------------------------------
//     Register trace marker
// -------------------------------------------------
TMResultM RegisterTraceMarker (PinML Pins, FloatS Value1, IntS Which = 0)
{
    if (Which < 0) 
        return TM_PASS;     // no-op
        
    if (Which == 1) {
        DIGITAL.SetVoh(Pins, Value1);
    }
    else {
        DIGITAL.SetVol(Pins, Value1);
    }
    return TM_PASS;
}

// -------------------------------------------------
//     Connect and Disconnect
// -------------------------------------------------
TMResultM ConnectDisconnect (PinML TestPins, UnsignedS NumLoops, StringS InstrName)
{
    std::stringstream dlog;
    dlog << __PRETTY_FUNCTION__ << " block: \"" << RunTime.GetActiveTestBlockName() << "\", pins: " << TestPins;    
    DLOG.Text(dlog.str().c_str());

    if (SYS.DUTBoardPresent()) {
        // DUT board is present, do not run the test
        std::cout << "DUT board is present, test is not run." << std::endl;
        return TM_FAIL;
    }

    bool isVI100((InstrName == "NGVI8") || (InstrName == "VI100_16") || (InstrName == "VI100_32"));
    if (!isVI100)
        TIME.EnableSystemDelays();

    VI.Gate (TestPins, VI_GATE_OFF_LOZ);
    if(isVI100)
        VI.Wait(TestPins);
    else
        TIME.WaitForAllDelays();

    for (int ii=0; ii<NumLoops; ++ii) {
        VI.Connect(TestPins,VI_TO_DUT,VI_MODE_REMOTE);
        if(isVI100)
            VI.Wait(TestPins);
        else
            TIME.WaitForAllDelays();
        VI.Disconnect(TestPins);
        if(isVI100)
            VI.Wait(TestPins);
        else
            TIME.WaitForAllDelays();
    }
    return TM_PASS;
}

// -------------------------------------------------
//     Gate
// -------------------------------------------------
TMResultM Gate (PinML TestPins, UnsignedS NumLoops, StringS InstrName)
{
    std::stringstream dlog;
    dlog << __PRETTY_FUNCTION__ << " block: \"" << RunTime.GetActiveTestBlockName() << "\", pins: " << TestPins;    
    DLOG.Text(dlog.str().c_str());

    if (SYS.DUTBoardPresent()) {
        // DUT board is present, do not run the test
        std::cout << "DUT board is present, test is not run." << std::endl;
        return TM_FAIL;
    }

    bool isVI100((InstrName == "NGVI8") || (InstrName == "VI100_16") || (InstrName == "VI100_32"));
    if (isVI100)
        TIME.EnableSystemDelays();

    VI.Gate (TestPins, VI_GATE_OFF_HIZ);  // hdvi, and vis16 report error for HIZ. Cannot run Gate test correctly on hdvi, vis16.
    VI.Force(TestPins,VI_FORCE_I, -10mA, -20mA, 10uV, -10uV); 
    VI.Connect(TestPins,VI_TO_DUT,VI_MODE_REMOTE);
    VI.Gate (TestPins, VI_GATE_ON);
    if(isVI100)
        VI.Wait(TestPins);
    else
        TIME.WaitForAllDelays();

    for (int ii=0; ii<NumLoops; ++ii) {
        VI.Gate (TestPins, VI_GATE_OFF_HIZ);
        if(isVI100)
            VI.Wait(TestPins);
        else
            TIME.WaitForAllDelays();
        VI.Gate (TestPins, VI_GATE_ON);
        if(isVI100)
            VI.Wait(TestPins);
        else
            TIME.WaitForAllDelays();
    }

    VI.Gate (TestPins, VI_GATE_OFF_LOZ);
    VI.Disconnect(TestPins);

    return TM_PASS;
}

// -------------------------------------------------
//     Force Voltage
// -------------------------------------------------
TMResultM ForceVoltage(PinML TestPins, UnsignedS NumLoops, StringS InstrName)
{   
    std::stringstream dlog;
    dlog << __PRETTY_FUNCTION__ << " block: \"" << RunTime.GetActiveTestBlockName() << "\", pins: " << TestPins;    
    DLOG.Text(dlog.str().c_str());

    if (SYS.DUTBoardPresent()) {
        // DUT board is present, do not run the test
        std::cout << "DUT board is present, test is not run." << std::endl;
        return TM_FAIL;
    }

    bool isVI100((InstrName == "NGVI8") || (InstrName == "VI100_16") || (InstrName == "VI100_32"));

    VI.Gate (TestPins, VI_GATE_OFF_LOZ);
    VI.Force(TestPins,VI_FORCE_V, 0mV, 50mV, 500uA, -500uA); 
    VI.Connect(TestPins,VI_TO_DUT,VI_MODE_REMOTE);
    VI.Gate (TestPins, VI_GATE_ON);
    if(isVI100)
        VI.Wait(TestPins);
    else
        TIME.WaitForAllDelays();

    TIME.ProfilerMarker ("Force API");
    for (int ii=0; ii<NumLoops; ++ii) {
        RegisterTraceMarker ("DigRef", FloatS("0.1mV"), -1);
        VI.Force(TestPins,VI_FORCE_V, 5mV, 50mV, 500uA, -500uA); 
        RegisterTraceMarker ("DigRef", FloatS("0.1mV"), -1);
        if(isVI100)
            VI.Wait(TestPins);
        else
            TIME.WaitForAllDelays();
        VI.Force(TestPins,VI_FORCE_V, 20mV, 50mV, 500uA, -500uA);
        if(isVI100)
            VI.Wait(TestPins);
        else
            TIME.WaitForAllDelays();
    }
 
    TIME.ProfilerMarker ("ForceV API");
    for (int ii=0; ii<NumLoops; ++ii) {
        VI.ForceV(TestPins, 5mV, 50mV);
        if(isVI100)
            VI.Wait(TestPins);
        else
            TIME.WaitForAllDelays();
        VI.ForceV(TestPins, 20mV, 50mV);
        if(isVI100)
            VI.Wait(TestPins);
        else
            TIME.WaitForAllDelays();
    }
 
    VI.Gate (TestPins, VI_GATE_OFF_LOZ);   
    VI.Disconnect(TestPins);

    return TM_PASS;
}

// -------------------------------------------------
//     Force Current
// -------------------------------------------------
TMResultM ForceCurrent(PinML TestPins, UnsignedS NumLoops, StringS InstrName)
{   
    std::stringstream dlog;
    dlog << __PRETTY_FUNCTION__ << " block: \"" << RunTime.GetActiveTestBlockName() << "\", pins: " << TestPins;    
    DLOG.Text(dlog.str().c_str());
    
    if (SYS.DUTBoardPresent()) {
        // DUT board is present, do not run the test
        std::cout << "DUT board is present, test is not run." << std::endl;
        return TM_FAIL;
    }

    bool isVI100((InstrName == "NGVI8") || (InstrName == "VI100_16") || (InstrName == "VI100_32"));

    VI.Gate (TestPins, VI_GATE_OFF_LOZ);
    VI.Force(TestPins,VI_FORCE_I, -11mA, -22mA, 10uV, -10uV); 
    VI.Connect(TestPins,VI_TO_DUT,VI_MODE_REMOTE);
    VI.Gate (TestPins, VI_GATE_ON);
    VI.SetAccuracy(TestPins, VI_ACCURACY_LOW);
    if(isVI100)
        VI.Wait(TestPins);
    else
        TIME.WaitForAllDelays();

    TIME.ProfilerMarker ("Force API");
    for (int ii=0; ii<NumLoops; ++ii) {
        VI.Force(TestPins,VI_FORCE_I, -11mA, -22mA, 10uV, -10uV); 
        if (isVI100)
            VI.Wait(TestPins);
       else
           TIME.WaitForAllDelays();
        VI.Force(TestPins,VI_FORCE_I, -10mA, -22mA, 10uV, -10uV); 
        if(isVI100)
            VI.Wait(TestPins);
        else
            TIME.WaitForAllDelays();
    }
 
    TIME.ProfilerMarker ("ForceI API");
    for (int ii=0; ii<NumLoops; ++ii) {
        VI.ForceI(TestPins, -11mA, -22mA);
        if(isVI100)
            VI.Wait(TestPins);
        else
            TIME.WaitForAllDelays();
        VI.ForceI(TestPins, -10mA, -22mA);
        if(isVI100)
            VI.Wait(TestPins);
        else
            TIME.WaitForAllDelays();
    }
 
    VI.Gate (TestPins, VI_GATE_OFF_LOZ);   
    VI.Disconnect(TestPins);

    return TM_PASS;
}

// -------------------------------------------------
//     Measure Voltage
// -------------------------------------------------
TMResultM MeasureVoltage(PinML TestPins, VIAccuracyS AccuracyMode, UnsignedS NumLoops, StringS InstrName)
{   
    std::stringstream dlog;
    dlog << __PRETTY_FUNCTION__ << " block: \"" << RunTime.GetActiveTestBlockName() << "\", pins: " << TestPins;    
    DLOG.Text(dlog.str().c_str());

    if (SYS.DUTBoardPresent()) {
        // DUT board is present, do not run the test
        std::cout << "DUT board is present, test is not run." << std::endl;
        return TM_FAIL;
    }

    std::stringstream ss;
    ss << "Instrument: " << InstrName;
    TIME.ProfilerMarker (ss.str().c_str());
    
    bool isVI100((InstrName == "NGVI8") || (InstrName == "VI100_16") || (InstrName == "VI100_32"));

#if 0   
    VI.Initialize(TestPins);
    // VI.SetAccuracy(TestPins, AccuracyMode); // move to here instead of below for hdvi
    VI.Gate (TestPins, VI_GATE_OFF_LOZ);
    VI.Connect(TestPins,VI_TO_DUT,VI_MODE_REMOTE);
    VI.Gate (TestPins, VI_GATE_ON);
    VI.Force(TestPins,VI_FORCE_I, 1.1mA, 2.2mA, 10uV, -10uV); 
#else    
    VI.Initialize(TestPins);
    // VI.SetAccuracy(TestPins, AccuracyMode); // move to here instead of below for hdvi
    VI.Gate (TestPins, VI_GATE_OFF_LOZ);
    VI.Force(TestPins,VI_FORCE_I, -11mA, -22mA, 10uV, -10uV);
    VI.Connect(TestPins,VI_TO_DUT,VI_MODE_REMOTE);
    VI.Gate (TestPins, VI_GATE_ON);
#endif
    VI.InitializeMeasure(TestPins);
    //VI.SetMeasureSamples(TestPins, NumSamples);
    //VI.SetMeasureDelay(TestPins, 100us);
    //FloatM1D MeasDelay = VI.GetMeasureDelay(TestPins);
    //DLOG.Value(TestPins, MeasDelay, FloatM1D(TestPins.GetNumPins(), 0.0s), FloatM1D(TestPins.GetNumPins(), 2s), "S");
    //VI.SetMeasureDelay(TestPins, 90.0us);
    if(isVI100)
        VI.SetMeasureDelay(TestPins, 500ns); // to automatically set the minimal measureDelay of VI100 based on the avg_count and passing in 500ns the API is faster than passing in UTL_VOID.
    else
        VI.SetMeasureDelay(TestPins, 90.0us);
    VI.SetMeasureVRange(TestPins, 1V);
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetAccuracy(TestPins, AccuracyMode); // move accuracy above #if for hdvi
    //VI.SetAccuracy(TestPins, VI_ACCURACY_HIGH);   // not applicable in FI mode
    //std::cout << "Accuracy Mode for pins: " << TestPins.GetName() << ", is: " << VI.GetAccuracy(TestPins) << std::endl;
    if(isVI100)
        VI.Wait(TestPins);
    else
        TIME.WaitForAllDelays();

    FloatM1D MeasResult (TestPins.GetNumPins(), 0.0V);
    FloatM1D SimResult (TestPins.GetNumPins(), 10mV);

    // pmvix bumps up to powers of 2 while ngvi does not. Need to change samples.
    // for (int num_samples : {1000, 500, 100, 50, 30, 10}) {
    // for (int num_samples : {1000}) {
    for (int num_samples : {1024, 512, 128, 64, 32, 16}) {
        VI.SetMeasureSamples(TestPins, num_samples);
        std::stringstream m_samples;
        m_samples << "ProfilerMarker_SetMeasureSamples to: " << num_samples << ", read back: " << VI.GetMeasureSamples(TestPins[0]);  
        TIME.ProfilerMarker (m_samples.str().c_str());
        DLOG.Text(m_samples.str().c_str());

        //for (int num_averages : {16, 8, 4, 2, 1}) {
        for (int num_averages : {1}) {
            VI.SetSamplesAverageCount(TestPins, num_averages);
            std::stringstream m_ave;
            m_ave << "ProfilerMarker_SetSamplesAverageCount to: " << num_averages << ", read back: " << VI.GetSamplesAverageCount(TestPins[0]);
            TIME.ProfilerMarker (m_ave.str().c_str());
            DLOG.Text(m_ave.str().c_str());

            for (int ii=0; ii<NumLoops; ++ii) {
                RegisterTraceMarker ("DigRef", FloatS("0.1mV"), 0);
                VI.MeasureVAverage(TestPins, MeasResult, SimResult);
                RegisterTraceMarker ("DigRef", FloatS("0.1mV"), 1);
                if(isVI100)
                    VI.Wait(TestPins);
                else
                    TIME.WaitForAllDelays();
            }
        }
    }
  
    VI.Gate (TestPins, VI_GATE_OFF_LOZ);   
    VI.Disconnect(TestPins);

    return TM_PASS;
}

// -------------------------------------------------
//     Measure Current
// -------------------------------------------------
TMResultM MeasureCurrent(PinML TestPins, VIForceTypeS ForceType, FloatM ForceValue,  FloatM ForceRange, FloatM ClampValue, UnsignedS NumLoops, StringS InstrName)
{   
    std::stringstream dlog;
    dlog << __PRETTY_FUNCTION__ << " block: \"" << RunTime.GetActiveTestBlockName() << "\", pins: " << TestPins;    
    DLOG.Text(dlog.str().c_str());

    if (SYS.DUTBoardPresent()) {
        // DUT board is present, do not run the test
        std::cout << "DUT board is present, test is not run." << std::endl;
        return TM_FAIL;
    }

    std::stringstream ss;
    ss << "Instrument: " << InstrName;
    TIME.ProfilerMarker (ss.str().c_str());
    
    bool isVI100((InstrName == "NGVI8") || (InstrName == "VI100_16") || (InstrName == "VI100_32"));

    VI.Initialize(TestPins);
    VI.Gate (TestPins, VI_GATE_OFF_LOZ);
    // VI.SetAccuracy(TestPins, VI_ACCURACY_HIGH);  // move to here instead of below for hdvi

    // pmvix cannot set Irange if in VI_FORCE_I mode.  Loop here.
    if (VI_FORCE_V == ForceType) {
        for (int ii=0; ii<NumLoops; ++ii) {
            VI.SetMeasureIRange(TestPins, 10mA);
            VI.SetMeasureIRange(TestPins, 100mA);
            VI.SetMeasureIRange(TestPins, 10mA);
        }
    }
   
    //VI.Connect(TestPins,VI_TO_DUT,VI_MODE_REMOTE);
    //VI.Gate (TestPins, VI_GATE_ON);
    //VI.Force(TestPins,VI_FORCE_V, -5mV, 50mV, 500uA);  // selection for PMVIx DPS MeasMode
    VI.Force(TestPins, ForceType, ForceValue, ForceRange, ClampValue);  // selection for PMVIx DPS MeasMode
    //VI.Force(TestPins,VI_FORCE_V, -2.4V, 2.5V, 500uA, -500uA);
    //VI.Force(TestPins,VI_FORCE_I, -100mA, -1A, 2.5V); // selection for PMVIx PCL MeasMode
    VI.Connect(TestPins,VI_TO_DUT,VI_MODE_REMOTE);
    VI.Gate (TestPins, VI_GATE_ON);
    VI.InitializeMeasure(TestPins);
    VI.SetMeasureSamples(TestPins, NumSamples);
    // VI.SetMeasureDelay(TestPins, 66us); // orig value 
    // VI.SetMeasureDelay(TestPins, 89us); // orig pmvix min value 
    if(isVI100)
        VI.SetMeasureDelay(TestPins, 500ns); // to automatically set the minimal measureDelay of VI100 based on the avg_count and passing in 500ns the API is faster than passing in UTL_VOID.
    else
        VI.SetMeasureDelay(TestPins, 89us);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetAccuracy(TestPins, VI_ACCURACY_HIGH);  // move accuracy above for hdvi
    if(isVI100)
        VI.Wait(TestPins);
    else
        TIME.WaitForAllDelays();

    FloatM1D MeasResult (TestPins.GetNumPins(), 0.0V);
    FloatM1D SimResult (TestPins.GetNumPins(), 10mV);

    // pmvix bumps up to powers of 2 while ngvi does not. Need to change samples.
    // for (int num_samples : {1000, 500, 100, 50, 30, 10}) {
    for (int num_samples : {1024, 512, 128, 64, 32, 16}) {
        VI.SetMeasureSamples(TestPins, num_samples);
        std::stringstream m_samples;
        m_samples << "ProfilerMarker_SetMeasureSamples to: " << num_samples << ", read back: " << VI.GetMeasureSamples(TestPins[0]);  
        TIME.ProfilerMarker (m_samples.str().c_str());
        DLOG.Text(m_samples.str().c_str());

        for (int num_averages : {1}) {
            VI.SetSamplesAverageCount(TestPins, num_averages);
            std::stringstream m_ave;
            m_ave << "ProfilerMarker_SetSamplesAverageCount to: " << num_averages << ", read back: " << VI.GetSamplesAverageCount(TestPins[0]);
            TIME.ProfilerMarker (m_ave.str().c_str());
            DLOG.Text(m_ave.str().c_str());
            // VI.SetMeasureIRange(TestPins, 10mA); // pmvix cannot set IRange in VI_FORCE_I mode.
            
            for (int ii=0; ii<NumLoops; ++ii) {
                RegisterTraceMarker ("DigRef", FloatS("0.1mV"), 0);
                VI.MeasureIAverage(TestPins,MeasResult, SimResult);
                if(isVI100)
                    VI.Wait(TestPins);
                else
                    TIME.WaitForAllDelays();
                RegisterTraceMarker ("DigRef", FloatS("0.1mV"), 1);
                VI.ClearMeasurements(TestPins);
            }
        }
    }   
  
    VI.Gate (TestPins, VI_GATE_OFF_LOZ);   
    VI.Disconnect(TestPins);

    return TM_PASS;
}

// -------------------------------------------------
//     Wait For Charge
// -------------------------------------------------
TMResultM WaitForCharge (PinML TestPins, UnsignedS NumLoops)
{   
    std::stringstream dlog;
    dlog << __PRETTY_FUNCTION__ << " block: \"" << RunTime.GetActiveTestBlockName() << "\", pins: " << TestPins;    
    DLOG.Text(dlog.str().c_str());

    VI.Gate (TestPins, VI_GATE_OFF_LOZ);
    VI.Connect(TestPins,VI_TO_DUT,VI_MODE_REMOTE);
    VI.Gate (TestPins, VI_GATE_ON);
    VI.Force(TestPins,VI_FORCE_V, 5mV, 50mV, 500uA, -500uA);    
    TIME.WaitForAllDelays();

    for (int ii=0; ii<NumLoops; ++ii) {
        VI.WaitForCharge(TestPins);
        TIME.WaitForAllDelays();
    }
    
    VI.Gate (TestPins, VI_GATE_OFF_LOZ);
    VI.Disconnect(TestPins);
    return TM_PASS;
}


// -------------------------------------------------
//     MT6360 Use Case #3
// -------------------------------------------------
TMResultM MT6360_UseCase3(PinML TestPins, UnsignedS NumLoops)
{   
    std::stringstream dlog;
    dlog << __PRETTY_FUNCTION__ << " block: \"" << RunTime.GetActiveTestBlockName() << "\", pins: " << TestPins;    
    DLOG.Text(dlog.str().c_str());

    VI.Initialize(TestPins);
    VI.Gate (TestPins, VI_GATE_OFF_LOZ);
    //VI.Connect(TestPins,VI_TO_DUT,VI_MODE_REMOTE);
    //VI.Gate (TestPins, VI_GATE_ON);
    VI.Force(TestPins,VI_FORCE_V, 5mV, 50mV, 500uA, -500uA);
    VI.Connect(TestPins,VI_TO_DUT,VI_MODE_REMOTE);
    VI.Gate (TestPins, VI_GATE_ON);
    VI.InitializeMeasure(TestPins);
    VI.SetMeasureSamples(TestPins, NumSamples);
    VI.SetMeasureDelay(TestPins, 89us);
    VI.SetMeasureIRange(TestPins, 1mA);
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    TIME.WaitForAllDelays();

    FloatM1D MeasResult (TestPins.GetNumPins(), 0.0V);
    FloatM1D SimResult (TestPins.GetNumPins(), 10mV);
    for (int ii=0; ii<NumLoops; ++ii) {
        VI.SetMeasureIRange(TestPins, 10mA);
        VI.MeasureIAverage(TestPins,MeasResult, SimResult);
        TIME.WaitForAllDelays();
        VI.SetMeasureIRange(TestPins, 1mA);
        VI.ClearMeasurements(TestPins);
    }
  
    VI.Gate (TestPins, VI_GATE_OFF_LOZ);   
    VI.Disconnect(TestPins);

    return TM_PASS;
}



// -------------------------------------------------
//     Control System Delay & Log Program Context
// -------------------------------------------------
TMResultM EnableSysDelays (BoolS Enable)
{
    if (Enable == true)
        TIME.EnableSystemDelays();
    else
        TIME.DisableSystemDelays();

    std::stringstream message;
    message << "NumActiveSites: " << ActiveSites.GetNumSites();
    for (SiteIter siter = ActiveSites.Begin (); !siter.End (); ++siter) {
        message << ", " << siter;
    }
    message << ", SystemDelayEnable: " << ((Enable == true) ?  "True" : "False");
    message << ", Adaperboard: " << TestProg.GetActiveAdapterboard().GetName();
    TIME.ProfilerMarker (message.str().c_str());
    DLOG.Text (message.str().c_str());
    return TM_PASS;
}

