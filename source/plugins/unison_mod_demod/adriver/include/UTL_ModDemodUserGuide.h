#pragma once

/*! \page userguide User Guide
    \tableofcontents


    \section section_about About the Library
    UTL_ModDemod is a collection of objects developed for measuring and analyzing complex modulated signals. API's for modulation analysis, error vector magnitude computation, spectral analysis and waveform manipulation may be found within this library. This version of the library is implemented as a Plugin and thus is available from within the Unison release. The Plugin is loaded automatically upon the start of the Unison runtime process and its include files are automatically available via the Unison MethodCompiler. The UTL_ModDemod Plugin is implemented completely within the UTL::APPS namespace so the symbols do not conflict with existing application library versions of ModDemod.

    As a Unison Plugin, any Unison long term release stream can have multiple revisions of the Plugin. To lock the application into a specific version of the Plugin it is advised to use the Test Program Release Association (TPRA) feature as the Plugin revision will be captured into the release association file (.tpra).

    \section section_tutorials Tutorials
    \subsection subsection_howto How to Use the Tutorials
    The tutorials are meant to help new users get started with the tools available in the library. New users can be people who have never used the ModDemod library at all, or experienced users who are learning new features and api's that have been recently introduced. The tutorials should help a user slowly build intuition on how to use the library features to make useful measurements. Tutorials will lead to working examples, but in most cases they will not result in production ready solutions. More information about api's and measurement techniques for specific use cases can be found by exploring the How To Guides and API documentation.

    \subsection subsection_tutorials_waveformInfo Waveform Management Using Waveform Info objects
    There are a number of classes provided through the ModDemod library that can be used to manage waveform data in a test program, including loading from file, accessing the standard specific data of certain waveforms, and interfacing with other measurement api's in the library. In this tutorial we will show how one of those classes, the UTL::APPS::RfModulation::RfWaveformInfo class can be used to perform a basic Wlan Evm measurement.

    The RfModulation::RfWaveformInfo class is an accessor object to globally stored waveform data in the program. To create a new waveform accessor all we need to do is create an instance of the class with the desired name of the waveform:
    \code
    StringS waveName("myWave");
    RfModulation::RfWaveformInfo myWaveformInfo(waveName);
    \endcode

    If data associated with that name already exists, the object will be able to access that data. Since this is a new waveform, we will have to load waveform data from a .urf file by calling load with the full path name.
     \code
     myWaveformInfo.LoadWaveform("/full/path/to/file.urf");
     myWaveformInfo.Plot();
     \endcode

     Now that the data has been loaded into the program, we can use it to source a modulated signal by calling SourceWaveform:
     \code 
     PinM sourcePin("RfSource");
     FloatS level(-10.0);
     FloatS frequency(2.4GHz);
     BoolS forceLoad(false);
     VSA.HW.SourceWaveform(sourcePin, frequency, level, myWaveformInfo, forceLoad);
     \endcode

     Now we can create the measure setup, using some of the available information pulled from the waveform data. In this example we will use the wlan specific reference sample rate as the measure sample rate. To retrieve any Wlan specific parameters, we can specify a WlanWaveformInfo object by passing it the RfWaveformInfo object so we can get the data that is associated with the specific string tag. We used the reference sample rate to show how to get standard specific data in the waveform, but in general the capture sample rate does not need to be the same as the reference sample rate and may be different depending on the measurement requirements:
     \code
     PinM measurePin("RfMeasure");
     RfModulation::WlanWaveformInfo myWlanInfo(myWaveformInfo);

     FloatS sampleRate = myWlanInfo.GetRefSampleRate();
     UnsignedS samples = MATH.Round(myWaveformInfo.GetPeriod()[*ActiveSites.Begin()] * sampleRate);

     FloatS peakToAverage = myWaveformInfo.GetPeakToAverage()[*ActiveSites.Begin()];
     FloatS loOffset(-250MHz);
     UnsignedS utpAverages(1);
     MeasureFilterCombo filters(900MHz, 1GHz, 400MHz);

     VSA.HW.MeasureSetup(measurePin, level + peakToAverage + 2.0, frequency, loOffset, sampleRate, samples, utpAverages, filters, -loOffset);
     VSA.HW.Measure(1s);


     \endcode

     We can set up a WlanCalc and use the RfWaveform info to set up the signal parameters for the calc. For more info on the calc see UTL::APPS::WlanCalc.

     \code
     StringS calcName = "wlanCalc";
     WlanCalc myCalc (calcName, measurePin ); 
    
     myCalc.DemodLoadReferenceData(myWaveformInfo);
     myCalc.SignalDescribeFromWaveform(myWaveformInfo);          

     myCalc.DemodEnable(true);  
     myCalc.DemodEnableConstellationResult(true);
     myCalc.DemodEnableMeasuredTimeDomainResult(true);
    
     VSA.HW.StartCalcs( myCalc, RF_DATA_CALIBRATED, UTL_VOID);
                                              
     WlanResults wlanResults(calcName, measurePin);      
     wlanResults.Plot();
     \endcode

     At this point we should have a fully functional loopback wlan test we can run it and see a plot of the evm calculated by the measure. For a complete list of the available API's that can be used see UTL::APPS::RfModulation::RfWaveformInfo, as well as the specific modulation info objects. The full code for the tutorial is below:

     \code
     StringS waveName("myWave");
     RfModulation::RfWaveformInfo myWaveformInfo(waveName);

     myWaveformInfo.LoadWaveform("/full/path/to/file.urf");
     myWaveformInfo.Plot();

     PinM sourcePin("RfSource");
     FloatS level(-10.0);
     FloatS frequency(2.4GHz);
     BoolS forceLoad(false);
     VSA.HW.SourceWaveform(sourcePin, frequency, level, myWaveformInfo, forceLoad);

     PinM measurePin("RfMeasure");
     RfModulation::WlanWaveformInfo myWlanInfo(myWaveformInfo);

     FloatS sampleRate = myWlanInfo.GetRefSampleRate();
     UnsignedS samples = MATH.Round(myWaveformInfo.GetPeriod()[*ActiveSites.Begin()] * sampleRate);

     FloatS peakToAverage = myWaveformInfo.GetPeakToAverage()[*ActiveSites.Begin()];
     FloatS loOffset(-250MHz);
     UnsignedS utpAverages(1);
     MeasureFilterCombo filters(900MHz, 1GHz, 400MHz);

     VSA.HW.MeasureSetup(measurePin, level + peakToAverage + 2.0, frequency, loOffset, sampleRate, samples, utpAverages, filters, -loOffset);
     VSA.HW.Measure(1s);

     StringS calcName = "wlanCalc";
     WlanCalc myCalc (calcName, measurePin ); 
    
     myCalc.DemodLoadReferenceData(myWaveformInfo);
     myCalc.SignalDescribeFromWaveform(myWaveformInfo);          

     myCalc.DemodEnable(true);  
     myCalc.DemodEnableConstellationResult(true);
     myCalc.DemodEnableMeasuredTimeDomainResult(true);
    
     VSA.HW.StartCalcs( myCalc, RF_DATA_CALIBRATED, UTL_VOID);
                                              
     WlanResults wlanResults(calcName, measurePin);      
     wlanResults.Plot();
     \endcode

    \subsection subsection_tutorials_powersweep Using the RfPowerSweep Class
    The ModDemod library provides a power sweep feature that allows you to make multiple scalar RF power measurements quickly with minimal hardware switching time. You can access this feature through the UTL::APPS::RfPowerSweep class and its related APIs. In this tutorial we will show how to use the RfPowerSweep to set up and execute a single tone carrier wave power sweep over multiple RF frequencies and levels, and then retrieve the measured powers, all using the RfPowerSweep class.

    The first step to creating a measurement sweep test is to instantiate an RfPowerSweep object with a unique string identifier. The RfPowerSweep object acts an accessor to a globally stored setup, so if the string you use to construct the object is already associated with an existing setup, it will grab the setup that already exists. Otherwise it will create a new sweep setup with the given string as it's global ID.
    \code
    RfPowerSweep mySweep("ExampleTest");
    \endcode

    Using the sweep object we created, we will set up parameters common to all measurements in the sweep, as well as add all of the measurements we want in the sweep. These can be added in whatever order you choose. Here we will first set the RF source settings. The source for the sweep can be either CW (no modulation) or use a complex IQ array to produce a modulated RF waveform. Here we will use CW.
    \code
    PinM SourcePin("RfSource");

    mySweep.SetSourcePin(SourcePin);
    mySweep.SetSourceMode(RfSourceMode::CW);
    mySweep.SetSourceSplitMode(true);
    mySweep.SetBasebandHardware(SYSTEM_AWG);
    \endcode
    Next we will set up the common measure settings. The power of the captures can either be measured using the complex envelope of the signal, or by converting the signal to the frequency domain and using the spectrum to compute a band power measurement. Here we will use the complex envelope.

    The optimization settings can be used to allow the measurement to optimize the hardware for best performance. Optimizing the measure points will allow the measurement to reorder the capture setups in the sweep to eliminate uneeded hardware setup time. This typically means sorting the setups by RF frequency. 
    \code
    PinM MeasurePin("RfMeasure");
    mySweep.SetMeasurePins(MeasurePin);

    mySweep.SetMeasureType(MeasurePower::ENVELOPE);

    mySweep.OptimizeMeasurePoints(true);
    \endcode

    The last common settings involve the trigger. In this example we will use an internal software trigger, but you could also use another trigger source as long as you have the appropriate RF sync table in your program. 

    \code
    mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
    \endcode

    Now we have all the common settings needed for this example. The only setup step left is to add the capture specific settings. For this example we will sweep across a subset of cellular band center frequencies and change the power by 5 dB for each capture.
    \code
    std::vector<FloatS> frequencies { 700MHz, 800MHz, 850MHz, 900MHz };
    std::vector<FloatS> levels      { -5dBm,  -10dBm, -15dBm,  -20dBm};

    FloatS  period          = 40us;
    FloatS  utpAverages     = 1;

    for(int i = 0; i < frequencies.size(); ++i)
    {
        mySweep.AddMeasurePoint(CONV.IntToString(i), levels[i], levels[i]+3.0, frequencies[i], frequencies[i], period, utpAverages);  
    }
    \endcode

    Each measure point defines the source level, measure level, source frequency, and measure frequency for that particular capture id. The period and the utp averages must be the same for every point in the capture. This is enforced at runtime.

    After all the settings for the measurement have defined, we can call the Prepare(). This function does all the work of checking for valid settings, ordering the captures if needed, dividing the captures into groups that can run with a minimal amount of RF hardware setup time, and setting up the RF hardware for the first measurement.

    \code
    mySweep.Prepare();
    \endcode
    Now we are ready to perform the measurements. We can create a loop using the number of points in the sweep, and for each point we call StartNextPoint(). This will set the RF source to the correct frequency and level, initiate the measure, or arm the digitizer if a user trigger is setup. After the capture is initiated, we need to wait for the capture to complete, and then we can start the next capture in the sweep or continue on once all the points have been completed.

    After all RF measurements have been completed, a cleanup function should be called which restores the hardware delay settings in use by the user, as well as disconnecting triggers and terminating the source. There is an additional overload of the cleanup that can be called if we wish to skip disconnecting the triggers or terminating the source for any reason.

    \code
    size_t sweepSize = mySweep.GetSize();
    for(int i = 0; i < sweepSize; ++i)
    {
        StringS id = mySweep.GetNextPoint();
        // Optionally perform hardware specific setup based on id

        mySweep.StartNextPoint();
        TIME.Wait(period);

    }

    mySweep.Cleanup();
    \endcode
    At this point all captures in the sweep have been completed we will have all the capture data sitting in the digitizer memory. A call is needed to transfer the data to the workstation and start processing the powers of each capture:
    \code
    mySweep.StartProcessing();
    \endcode
    Once the calculations are started, we can collect the results at any time before the end of the program run. If using the envelope method for power, the fastest way is to read all the points into a Unison Float array. A StringS array also needs to be passed which will return all the capture Id's in the same order as the powers are returned, which we can use for datalogging results.

    \code
    FloatM1D powers(frequencies.size());
    StringS1D tags(frequencies.size());

    mySweep.ReadPower(MeasurePin, tags, powers);
    \endcode

    A this point we have completed a basic sweep measurement and should have some familiarity with how the RfPowerSweep class can be used. For more specific setups see the \ref section_howto. Here is the full tutorial code:
    \code
    RfPowerSweep mySweep("ExampleTest");

    PinM SourcePin("RfSource");

    mySweep.SetSourcePin(SourcePin);
    mySweep.SetSourceMode(RfSourceMode::CW);
    mySweep.SetSourceSplitMode(true);
    mySweep.SetBasebandHardware(SYSTEM_AWG);

    PinM MeasurePin("RfMeasure");
    mySweep.SetMeasurePins(MeasurePin);

    mySweep.SetMeasureType(MeasurePower::ENVELOPE);

    mySweep.OptimizeMeasurePoints(true);

    mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);

    std::vector<FloatS> frequencies { 700MHz, 800MHz, 850MHz, 900MHz };
    std::vector<FloatS> levels      { -5dBm,  -10dBm, -5dBm,  -20dBm};

    FloatS  period          = 40us;
    FloatS  utpAverages     = 1;

    for(int i = 0; i < frequencies.size(); ++i)
    {
        mySweep.AddMeasurePoint(CONV.IntToString(i), levels[i], levels[i]+3.0, frequencies[i], frequencies[i], period, utpAverages);  
    }

    mySweep.Prepare();

    size_t sweepSize = mySweep.GetSize();
    for(int i = 0; i < sweepSize; ++i)
    {
        StringS id = mySweep.GetNextPoint();
        // Optionally perform hardware specific setup based on id

        mySweep.StartNextPoint();
        TIME.Wait(period);

    }

    mySweep.Cleanup();

    mySweep.StartProcessing();

    FloatM1D powers(frequencies.size());
    StringS1D tags(frequencies.size());

    mySweep.ReadPower(MeasurePin, tags, powers);
    \endcode

    \subsection subsection_measurements Using the RF Measurement Classes
    \subsubsection subsubsection_rfmeasure1 Part 1
    The RF measurement classes are a group of classes which provide a high level interface for performing an RF measurement on the tester. Each class provides access for creation and manipulation of a saved RF measure setup which is associated with a specific wireless signal type. These classes use user provided information, along with the constraints of the RF hardware, to manage the instrument setup and start the capture of the signal from the DUT (Device Under Test). They also handle any signal processing needed to supply the requested results and provide API's for retrieving these results after the processing is complete.  

    The measurement classes are designed to extract all results from a single capture of the DUT output. This means that all requested results will share the same time domain capture. An RFMeasurement object will not automatically make multiple captures to allow for measurements with different capture requirements. The measurement class will ensure that the hardware settings are set such that all requested results can be obtained through the DSP post-processing capabilities embedded in the measurement.  

    Writing a test with any of the RF Measurement classes should follow this basic process: 

    1. Instantiate an RFMeasurement object of the desired type with a unique ID string to name the test group instance. This unique ID string may be a test block name from test tool, a string provided by a customer test spec file, or any other string to uniquely identify the test group.  

    2. Create a RfWaveformInfo instance using a waveform ID string which names the waveform to be used for the test. This waveform ID is usually pulled from the customer test specification. 

    3. Set the general RF parameters such as the measure Pins, Center Frequency and reference level using the corresponding LteRfMeasurement methods.  

    4. Pass the RfWaveformInfo object to the measurement object to configure the measurement based on the characteristics of the waveform.  

    5. Use the enable methods of the measurement class to enable the desired measurement results, such as Power, EVM, or ACLR.  

    6. Execute the Prepare method of the measurement to resolve all the measurement requirements and program any necessary hardware changes.  

    7. Execute StartMeasure to start the data capture and then StartProcessing to transfer time domain data and initiate data post-processing threads (if any).  

    8. Later, the results may be retrieved anywhere in the test program by creating an instance of the same measurement object with the same unique ID string used in step1 and calling the relevant GetResult methods.

    We will use the LteRFMeasurement class to demonstrate how to program an RF measurement. The other Measurement classes will behave in a similar way but may have their own specific setup parameters and result values.

    In the first part of this example we will demonstrate a simple untriggered FDD Lte measurement where we are looking to measure just the output power. In the second part we will change the waveform type to TDD, add triggering, and enable EVM and ACLR results in addition to power.

    Before we set up the measurement, we will set up the code to generate the LTE signal that we will measure. We will use a Cohu generated LTE waveform file (.urf) to load into an RfWaveformInfo object and source from our defined source port on the tester. This example assumes that you have a similar waveform file to use and that you already have the source and measure ports of the test connected (a standard RF cable will work). Without a trigger defined, the signal will be output immediately after the call to StartBasebandSource().

    \code
    PinM Source("RfSource");
    FloatS level(-10.0);
    FloatS frequency(825MHz);

    RfModulation::RfWaveformInfo waveInfo("myLteWave");
    waveInfo.LoadWaveform("path_to_wave/lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");

    RFSource src("LteSourceSetup");
    src.SetSourceMode(RfSourceMode::MODULATED);
    src.SetFrequency(frequency);
    src.SetLevel(level);
    src.SetPins(Source);
    src.SetWaveform(Source, waveInfo);
    src.SetTriggerMode(SourceTriggerMode::TRIGGER_SOFTWARE);
    src.Prepare();
    src.StartBasebandSource();
    \endcode

    Now we are ready to setup the measurement. We define a LteRFMeasurement object with the unique string we want to use to access the setup in the future ( if the setup was already created the object will grab this setup to use). 
    \code
    LteRFMeasurement meas("MyMeasurement");
    \endcode 


    With our object we can start defining the general settings we want to use for the measurement including the measure pin, center frequency, and reference level. For this example we will ignore the loss in the connecting cable. The reference level is specified as peak power, so we need to add the peak to average of the waveform to the source level so that we do not compress the receive chain or clip the digitizer. The peak to average can be retrieved from the RfWaveformInfo object.

    \code
    PinM Measure("RfMeasure");
    meas.SetPins(Measure);
    meas.SetCenterFrequency(frequency);
    meas.SetReferenceLevel(level + waveInfo.GetPeakToAverage());
    meas.SetCalibrationMode(RF_DATA_CALIBRATED, true);
    \endcode

    The measurement needs to know a number of other parameters about the signal to be able to configure the hardware correctly, but the measurement can extract these from the RfWaveformInfo object.

    \code
    meas.SignalDescribeFromWaveform(waveInfo);
    \endcode

    Because the signal is an FDD type, the signal is continuously outputting, so to measure the power we can just enable the power result, which will measure the power averaged over the whole capture period. In the second part of the tutorial we will show how to measure power over specific parts of the capture.
    
    \code
    meas.EnablePowerResult(true);
    \endcode

    At this point all the information needed for the measurement has been defined. We now execute the Prepare() to compute any preprocessing required and set up the hardware. Then we can immediately start the measurement and then start processing.

    \code
    meas.Prepare();
    meas.StartMeasurement();
    meas.StartProcessing();
    \endcode

    After the processing has started we are free to read back the results that we enabled at any time. We can do this immediately in the same scope of the test program after the processing has started, or we can define another instance of LteRFMeasurement later in the program with the setup string and retrieve the saved results. If we want we can also display the settings used for the measurement, either in the data analysis tab using the Display api or in the dataview by piping the object using std::cout.

    \code
    meas.Display();
    std::cout << "Power = " << meas.GetEnvelopePower(Measure) << std::endl;
    \endcode

    That's it! This is the most basic use of the LteRFMeasurement, and the same methodology applies to any of the other measurement objects that are derived from the BaseRFMeasurement. Below is the full measurement code:

    \code
    PinM Source("RfSource");
    FloatM level(-10.0);
    FloatS frequency(825MHz);

    RfModulation::RfWaveformInfo waveInfo("myLteWave");
    waveInfo.LoadWaveform("path_to_wave/lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");

    RFSource src("LteSourceSetup");
    src.SetSourceMode(RfSourceMode::MODULATED);
    src.SetFrequency(frequency);
    src.SetLevel(level);
    src.SetPins(Source);
    src.SetWaveform(Source, waveInfo);
    src.SetTriggerMode(SourceTriggerMode::TRIGGER_SOFTWARE);
    src.Prepare();
    src.StartBasebandSource();

    LteRFMeasurement meas("MyMeasurement");

    PinM Measure("RfMeasure");
    meas.SetPins(Measure);
    meas.SetCenterFrequency(frequency);
    meas.SetReferenceLevel(level + waveInfo.GetPeakToAverage());
    meas.SetCalibrationMode(RF_DATA_CALIBRATED, true);

    meas.SignalDescribeFromWaveform(waveInfo);

    meas.EnablePowerResult(true);

    meas.Prepare();
    meas.StartMeasurement();
    meas.StartProcessing();

    meas.Display();
    std::cout << "Power = " << meas.GetEnvelopePower(Measure) << std::endl;

    \endcode

    \subsubsection subsubsection_lte_tutorial_2 Part 2
    In this part of the tutorial we will show how to add a trigger, add additional measurement results, and specify time gates for those measurements. We will start with the code previously defined for the source, however this time we will use a TDD LTE waveform with format UDC 0. This waveform contains a burst which is 3 ms long and starts at a 2 ms offset from the start of the waveform playback. It will require us to adjust the time gates of the measurements to get an accurate measurement.

    We will also define a trigger that will start the awg and digitizer synchronously. For this example we will use a bus based trigger that is started by the cpu with a command from the program. Other triggers such as digital pattern based triggers are beyond the scope of this tutorial. 

    We will start with the setup code for the modulated source:

    \code
    PinM Source("RfSource");
    FloatM level(-10.0);
    FloatS frequency(825MHz);

    RfModulation::RfWaveformInfo waveInfo("myLteWave");
    waveInfo.LoadWaveform("path_to_wave/lte-ul_udc0_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");

    RFSource src("LteSourceSetup");
    src.SetSourceMode(RfSourceMode::MODULATED);
    src.SetFrequency(frequency);
    src.SetLevel(level);
    src.SetPins(Source);
    src.SetWaveform(Source, waveInfo);
    src.SetTriggerMode(SourceTriggerMode::TRIGGER_BUS);
    src.SetSyncBusTrigger("mySyncName", DSP_TRIGGER_RISING);
    src.Prepare();
    \endcode

    The trigger will require a properly configured SyncTable object in the entry objects section of the test tool where this test is initiated. The mySyncName string can be changed to the name of the sync ref in your SyncTable object. 
    
    Moving on to the LteRFMeasurement setup, we need to add a line to specify that the trigger mode of the measure is now TRIGGER_BUS to indicate the measure should not start immediately. Then we can set the parameters needed to connect the trigger to the RF pin. This includes the sync ref name, trigger event, and trigger delay.

    \code
    LteRFMeasurement meas("MyMeasurement");

    PinM Measure("RfMeasure");
    meas.SetPins(Measure);
    meas.SetCenterFrequency(frequency);
    meas.SetReferenceLevel(level + waveInfo.GetPeakToAverage());
    meas.SetCalibrationMode(RF_DATA_CALIBRATED, true);

    meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS);
    meas.SetSyncBusTrigger("mySyncName", DSP_TRIGGER_HIGH, 0.0);

    meas.SignalDescribeFromWaveform(waveInfo);
    \endcode

    Because the waveform is burst based, we need to specify the portion of the capture that will be used to compute the measurements. We can pass the waveform info into the time gate api directly, and it will use the information from the waveform file to extract the burst start and stop locations. The waveform could potentially have multiple bursts, so the measurement takes the first indexed value of the start and stop burst sample information. There are also versions of the time gate api's where the start time and duration can be specified manually, see the api reference docs for more info.

    \code
    meas.EnablePowerResult(true);
    meas.PowerSetTimeGate(waveInfo);
    \endcode

    For this measurement, we want to also measure EVM and EUTRA ACLR in addition to power. At a minimum we need to enable the measurements and specify the time gate for each individual result. The rest of the parameters should normally not need to be specified manually, they will be auto-set through the DescribeSignalFromWaveform. However, api's are available if the measurement needs manual set up.

    \code
    

    meas.EnableEVMResult(true);
    meas.DemodSetSyncMode(LTE_SYNC_MODE::TRIGGERED_BURST);
    meas.DemodSetTimeGate(waveInfo);

    meas.EnableAclrEUTRAResult(true);
    meas.ACLRSetTimeGate(waveInfo);

    meas.EnableTimeDomainResult(true);
    meas.EnableConstellationResult(true);
    \endcode

    When using a trigger, the sync ref first needs to be connected before executing prepare for the measurement. Additionally, we now have to call StartBasebandSource() to arm the Awg. Once the StartMeasurement and StartBasebandSource are called, the instruments are armed and we can initiate the trigger.

    \code 

    meas.Prepare();
    SYS.ConnectSyncRef("SystemTrigger1", "mySyncName");
    meas.StartMeasurement();
    src.StartBasebandSource();
    SYS.GenerateTrigger("SystemTrigger1");
    meas.StartProcessing();
    \endcode

    The only thing that remains is readback of the results. For the EVM and ACLR it may be useful to plot the results if you need to debug something. This is why we enabled the time domain and constellation earlier. Take care to disable these features for production runs as it will increase test time.

    \code
    meas.Display();

    meas.PlotResults(Measure);
        
    FloatM evm = meas.GetDataEvm(Measure);
    FloatM power = meas.GetEnvelopePower(Measure);
    FloatM aclrUpper = meas.GetAclrResult(Measure, LTE_ACLR_EUTRA, UPPER_CHANNEL);
    FloatM aclrLower = meas.GetAclrResult(Measure, LTE_ACLR_EUTRA, LOWER_CHANNEL);

    std::cout << "Data Evm = " << evm << std::endl;
    std::cout << "Power = " << power << std::endl;
    std::cout << "Aclr Upper = " << aclrUpper << std::endl;
    std::cout << "Aclr Lower = " << aclrLower << std::endl;
    \endcode

    Now we have a working Lte measurement with EVM, ACLR, and power measurements for datalogging. Please see the api reference documentation for the full description of all available api's.

    Below is the full code:

    \code
    PinM Source("RfSource");
    FloatM level(-10.0);
    FloatS frequency(825MHz);

    RfModulation::RfWaveformInfo waveInfo("myLteWave");
    waveInfo.LoadWaveform("path_to_wave/lte-ul_udc0_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");

    RFSource src("LteSourceSetup");
    src.SetSourceMode(RfSourceMode::MODULATED);
    src.SetFrequency(frequency);
    src.SetLevel(level);
    src.SetPins(Source);
    src.SetWaveform(Source, waveInfo);
    src.SetTriggerMode(SourceTriggerMode::TRIGGER_BUS);
    src.SetSyncBusTrigger("mySyncName", DSP_TRIGGER_RISING);
    src.Prepare();

    LteRFMeasurement meas("MyMeasurement");

    PinM Measure("RfMeasure");
    meas.SetPins(Measure);
    meas.SetCenterFrequency(frequency);
    meas.SetReferenceLevel(level + waveInfo.GetPeakToAverage());
    meas.SetCalibrationMode(RF_DATA_CALIBRATED, true);

    meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS);
    meas.SetSyncBusTrigger("mySyncName", DSP_TRIGGER_HIGH, 0.0);

    meas.SignalDescribeFromWaveform(waveInfo);

    meas.EnablePowerResult(true);
    meas.PowerSetTimeGate(waveInfo);

    meas.EnableEVMResult(true);
    meas.DemodSetSyncMode(LTE_SYNC_MODE::TRIGGERED_BURST);
    meas.DemodSetTimeGate(waveInfo);

    meas.EnableAclrEUTRAResult(true);
    meas.ACLRSetTimeGate(waveInfo);

    meas.EnableTimeDomainResult(true);
    meas.EnableConstellationResult(true);

    meas.Prepare();
    SYS.ConnectSyncRef("SystemTrigger1", "mySyncName");
    meas.StartMeasurement();
    src.StartBasebandSource();
    SYS.GenerateTrigger("SystemTrigger1");
    meas.StartProcessing();

    meas.Display();

    meas.PlotResults(Measure);
        
    FloatM evm = meas.GetDataEvm(Measure);
    FloatM power = meas.GetEnvelopePower(Measure);
    FloatM aclrUpper = meas.GetAclrResult(Measure, LTE_ACLR_EUTRA, UPPER_CHANNEL);
    FloatM aclrLower = meas.GetAclrResult(Measure, LTE_ACLR_EUTRA, LOWER_CHANNEL);

    std::cout << "Data Evm = " << evm << std::endl;
    std::cout << "Power = " << power << std::endl;
    std::cout << "Aclr Upper = " << aclrUpper << std::endl;
    std::cout << "Aclr Lower = " << aclrLower << std::endl;

    \endcode

    \subsection subsection_measure_groups Using the MeasureGroup Class
    The MeasureGroup class is a wrapper that is meant to manage a group of RF measurement setups that all use the same measurement standard and common source settings. The grouping simplifies the measurement code and eliminates unneeded calls to prepare for setting the source. In this tutorial we will set up a simple group of measurements where we change the RF carrier frequency for each measurement setup. User should be familiar with using the RFMeasurement classes and the RFSource class before attempting to set up a measure group.

    The first step will be to set up the the list of frequencies and levels used in the group, load the modulated source waveform, and set up the RFSource that will be used with the measurement:

    \code
        std::vector<FloatS> freqs = { 1e9,  2e9,   3e9,   4e9,   5e9,  6e9  };
        std::vector<FloatM> lvls =  { 0.0, -5.0, -10.0, -15.0, -20.0, -30.0 };

        StringS waveName("fdd_1p4MHz_rb6_ecp");
        StringS wavePath("path_to_waveform/lte-ul_fdd_1.4MHz_cell0_rb6_rboff0_seed1_ecp_filt-wide_fs11.52MHz_ref11.52MHz.urf");

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(wavePath);
        }

        PinM Source("RfSource");
        FloatS initFreq(*freqs.begin());
        FloatM initLvl(*lvls.begin());
        RFSource src("grpSrc");
        src.SetPins(Source);
        src.SetFrequency(initFreq);
        src.SetBasebandSource(SYSTEM_AWG);
        src.SetLevel(initLvl);
        src.SetLoops(0);
        src.SetWaveform(Source, wave);
        src.SetSourceMode(RfSourceMode::MODULATED);
        src.SetSplitMode(true);
        src.SetWaveform(Source, wave);
    \endcode

    We set up the RFSource with the first frequency and level in the list. We can update the level and frequency of the source during the execution of the loop, but we will initialize the source to the first setting in the list to start. This initial setup is what will be used to determine the baseband and IQ calibration factors (if enabled), so choose the initial settings accordingly.

    In the next part we need to define a separate RFMeasurement for each carrier frequency measurement we intend to make. Each measurement can have different measurement settings and different results enabled, but they must be the same measurement standard, for example all LTE or all 5GNR. For this tutorial we are only changing the carrier frequency and reference level for each measurement.
    \code


        PinM Measure("RfMeasure");
        std::vector<StringS> msrNames = { "grpMsr_0", "grpMsr_1", "grpMsr_2", "grpMsr_3", "grpMsr_4", "grpMsr_5"};
        
        for(int i = 0; i < msrNames.size(); ++i)
        {
            LteRFMeasurement meas(msrNames[i]);
            meas.SetPins(Measure);
            meas.SetCenterFrequency(freqs[i]);
            FloatM msrRange (lvls[i] + wave.GetPeakToAverage() + 3.0);
            meas.SetReferenceLevel(msrRange);
            meas.SetDynamicRangeEnhancement(1);
            meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);

            meas.DemodSetTimeGate(0.0, 1e-3);
            
            meas.EnableEVMResult(true);
            meas.EnableOverrangeResult(true);
            meas.EnablePowerResult(true);
            
            meas.SignalDescribeFromWaveform(wave);
        }
    \endcode

    Now that we have defined the source and all the measurements, we can create a measure group object and add all of the required setups. The MeasureGroup object can accept a single source setup and any number of measurement setups. The measurements will be organized in the order that they are first added to the group.
    \code

        MeasureGroup grp("grpTest");
        grp.SetSourceSetup("grpSrc");
        
        for(int i = 0; i < msrNames.size(); ++i)
        {
            std::cout << "adding " << msrNames[i] << std::endl;
            grp.AddMeasureSetup(msrNames[i]);
        }

    \endcode

    At this point the group is configured and ready to be executed. Now we have to run the group Prepare(). This will set the current measure setup to the first setup in the group, and it will execute the measurement prepare and the RFSource prepare. In this example we are running the baseband waveform generation on an infinite loop with no trigger, so we can call the StartBaseband once before we loop through the measurements and adjust the level and frequency on the fly.

    \code
        grp.Prepare();
        grp.StartBaseband();

    \endcode

    During the group execution we will update the source level and frequency to match what we programmed in the setup, and we will make two envelope power measurements. This section could be anything from a simple power measurement to a servo loop. When the last capture of the current measurement setup has been completed, we can call startprocessing to start and calculations that may have been enabled for the measurement, and then we can jump to the next measurement by calling MoveToNextSetup(). This will move the current measurement to the next measurement in the group and call the prepare for that measurement.

    \code

        std::cout << "group size = " << grp.GetSize() << std::endl;
        for(int i = 0; i < grp.GetSize(); ++i)
        {
            grp.SourceUpdateRF(lvls[i], freqs[i]);
            grp.StartMeasurement();
            grp.WaitForCapture();
            auto highPower = grp.GetEnvelopePower(Measure);
            std::cout << "Freq " << freqs[i] << " High Power = " << highPower << std::endl;

            grp.SourceUpdateRF(lvls[i] - 10.0, freqs[i]);
            grp.StartMeasurement();
            grp.WaitForCapture();
            auto lowPower = grp.GetEnvelopePower(Measure);
            std::cout << "Freq " << freqs[i] << " Low Power = " << lowPower << std::endl;

            grp.StartProcessing();
            grp.MoveToNextSetup();
        }
    \endcode

    Now we have looped through all the measurements in the group and completed the measurement. If there are any calculations enabled that were started with StartProcessing(), the results can be collected by creating an instance of each measure object and using that instance to restrieve the required results.

    Below is the full code for this tutorial:

    \code
        std::vector<FloatS> freqs = { 1e9,  2e9,   3e9,   4e9,   5e9,  6e9  };
        std::vector<FloatM> lvls =  { 0.0, -5.0, -10.0, -15.0, -20.0, -30.0 };

        StringS waveName("fdd_1p4MHz_rb6_ecp");
        StringS wavePath("path_to_waveform/lte-ul_fdd_1.4MHz_cell0_rb6_rboff0_seed1_ecp_filt-wide_fs11.52MHz_ref11.52MHz.urf");

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(wavePath);
        }

        PinM Source("RfSource");
        FloatS initFreq(*freqs.begin());
        FloatM initLvl(*lvls.begin());
        RFSource src("grpSrc");
        src.SetPins(Source);
        src.SetFrequency(initFreq);
        src.SetBasebandSource(SYSTEM_AWG);
        src.SetLevel(initLvl);
        src.SetLoops(0);
        src.SetWaveform(Source, wave);
        src.SetSourceMode(RfSourceMode::MODULATED);
        src.SetSplitMode(true);
        src.SetWaveform(Source, wave);


        PinM Measure("RfMeasure");
        std::vector<StringS> msrNames = { "grpMsr_0", "grpMsr_1", "grpMsr_2", "grpMsr_3", "grpMsr_4", "grpMsr_5"};
        
        for(int i = 0; i < msrNames.size(); ++i)
        {
            LteRFMeasurement meas(msrNames[i]);
            meas.SetPins(Measure);
            meas.SetCenterFrequency(freqs[i]);
            FloatM msrRange (lvls[i] + wave.GetPeakToAverage() + 3.0);
            meas.SetReferenceLevel(msrRange);
            meas.SetDynamicRangeEnhancement(1);
            meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);

            meas.DemodSetTimeGate(0.0, 1e-3);
            
            meas.EnableEVMResult(true);
            meas.EnableOverrangeResult(true);
            meas.EnablePowerResult(true);
            
            meas.SignalDescribeFromWaveform(wave);
        }

        MeasureGroup grp("grpTest");
        grp.SetSourceSetup("grpSrc");
        
        for(int i = 0; i < msrNames.size(); ++i)
        {
            std::cout << "adding " << msrNames[i] << std::endl;
            grp.AddMeasureSetup(msrNames[i]);
        }

        grp.Prepare();
        grp.StartBaseband();
        std::cout << "group size = " << grp.GetSize() << std::endl;
        for(int i = 0; i < grp.GetSize(); ++i)
        {
            grp.SourceUpdateRF(lvls[i], freqs[i]);
            grp.StartMeasurement();
            grp.WaitForCapture();
            auto highPower = grp.GetEnvelopePower(Measure);
            std::cout << "Freq " << freqs[i] << " High Power = " << highPower << std::endl;

            grp.SourceUpdateRF(lvls[i] - 10.0, freqs[i]);
            grp.StartMeasurement();
            grp.WaitForCapture();
            auto lowPower = grp.GetEnvelopePower(Measure);
            std::cout << "Freq " << freqs[i] << " Low Power = " << lowPower << std::endl;

            grp.StartProcessing();
            grp.MoveToNextSetup();
        }
    \endcode

    

    \section section_howto How To Guides

    \subsection subsection_howtouse How To Use the Guides
    The how to guides should be used as recipes for using the techniques provided in the library. They provide examples of specific use cases that users can return to as a base for building their measurement code. 
    \subsection subsection_howto_powersweep How To Make Power Sweep Measurements
    This guide will step through the main options available for measuring power. Check out the \ref section_tutorials get familiar with the RfPowerSweep class. We will start with the template code that should be the same for all setup versions. The specific sections can be filled in by stepping through the guide.
    \code
    RfPowerSweep mySweep("ExampleTest");

    PinM SourcePin("RfSource");
    // ** Insert Source Setup **

    // ** Insert Measure Setup **

    // ** Insert Trigger Setup **

    std::vector<FloatS> frequencies { 700MHz, 800MHz, 850MHz, 900MHz };
    std::vector<FloatS> levels      { -5dBm,  -10dBm, -5dBm,  -20dBm};

    FloatS  period          = 40us;
    FloatS  utpAverages     = 1;

    for(int i = 0; i < frequencies.size(); ++i)
    {
        mySweep.AddMeasurePoint(CONV.IntToString(i), levels[i], levels[i]+3.0, frequencies[i], frequencies[i], period, utpAverages);  
    }

    mySweep.Prepare();

    size_t sweepSize = mySweep.GetSize();
    for(int i = 0; i < sweepSize; ++i)
    {
        StringS id = mySweep.GetNextPoint();
        // Optionally perform hardware specific setup based on id

        mySweep.StartNextPoint();
        // ** Optional trigger generation **
        TIME.Wait(period);

    }

    mySweep.Cleanup();

    mySweep.StartProcessing();

    // ** Insert Results Collection **
    \endcode

    The RfPowerSweep can be used to setup sweeps with CW or IQ modulated source signals. 
    <b> CW Source Setup </b>
    For the CW we just need to set the mode to CW, along with the other common hardware paramaters.
    \code
    mySweep.SetSourcePin(SourcePin);
    mySweep.SetSourceMode(RfSourceMode::CW);
    mySweep.SetSourceSplitMode(true);
    mySweep.SetBasebandHardware(SYSTEM_AWG);
    \endcode
    <b> Modulated Source Setup </b>
    For modulated setups we need to provide a UTL::APPS::RfModulation::RfWaveformInfo object, which is the class that provides access to a modulated waveform including all the settings and baseband IQ data. Typically this is loaded from a urf file stored somewhere in the program directory.

    For the RfPowerSweep the source power reference level for each point is specified as average power. Make sure to adjust the measure level accordingly as the measure reference level is interpreted as the peak expected power.

    \code
    mySweep.SetSourcePin(SourcePin);
    mySweep.SetSourceMode(RfSourceMode::MODULATED);
    mySweep.SetSourceSplitMode(true);
    mySweep.SetBasebandHardware(SYSTEM_AWG);

    RfModulation::RfWaveformInfo wave("lte-ul_fdd_10MHz_cell0_rb50_rboff0");
    StringS waveName = "waveform_urf_name";

    wavePath = SYS.GetProgramPath() +"/" + waveName;
    wave.LoadWaveform(wavePath);
    \endcode
    **
    <b> Trigger Setup </b>
    If the internal software trigger option is used, we only need one setup line:
    \code
    mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
    \endcode
    Note that the software trigger cannot be used with a modulated source setup because there is no way to provide any synchronization between the waveform start and the start of the capture. Modulated setups need to use a bus generated trigger.

    If a bus trigger is used, the setup will need an appropriate sync table in the test block. The RfPowerSweep trigger setup calls are used to give the class enough info to connect the trigger to the RF pins for the measure and source (if the source is modulated). The user would be responsible for setting up the connection to the syncref and generating the trigger for each measurement. An example of a bus trigger generated through the cpu is shown below:

    \code
    PinM trigPin("SystemTrigger1");
    StringS syncRef("sweepRef");

    mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS);
    mySweep.SetSyncTrigger(syncRef, DSP_TRIGGER_RISING, 0.0);

    // ** Measure setup **

    mySweep.Prepare();
    SYS.ConnectSyncRef(trigPin, syncRef, SYNC_REF_SOURCE_CPU);

    size_t sweepSize = mySweep.GetSize();
    for(int i = 0; i < sweepSize; ++i)
    {
        StringS id = mySweep.GetNextPoint();
        // Optionally perform hardware specific setup based on id

        mySweep.StartNextPoint();
        SYS.GenerateTrigger(trigPin);
        TIME.Wait(period);

    }
    \endcode

    <b> Measure Setup </b>
    The RfPowerSweep will take care of most of the dsp and hardware setup for the user. The only decisions we have to make here are whether to let the measurement optimize the order of the measure points, and whether to use a complex envelope calculation or a spectrum calculation for computing the measured power.

    For a complex envelope calculation, we can call:
    \code
    mySweep.SetMeasureType(MeasurePower::ENVELOPE);
    \endcode
    If we want to use a spectrum measurement we need to specify a bandwidth to measure the power over. The measurement will adjust the capture sample rate to make sure there is enough bandwidth available to perform the power measurement requested. The bandpower measurement used is always centered around the RF center frequency of each capture. We also can set a requested resolution bandwidth if needed. The setup is shown here:
    \code
    mySweep.SetMeasureType(MeasurePower::SPECTRUM);
    mySweep.SpectrumSetRbw(15kHz);
    mySweep.SetupBandMeasure("bandMeas", 10MHz);
    \endcode

    The band power setup requires an id tag because we can make multiple measurements over different bandwidths if required:
    \code
    mySweep.SetMeasureType(MeasurePower::SPECTRUM);
    mySweep.SpectrumSetRbw(15kHz);
    mySweep.SetupBandMeasure("bandMeasNarrow", 10MHz);
    mySweep.SetupBandMeasure("bandMeasWide", 30MHz);
    \endcode

    We can set the RfPowerSweep::OptimizeMeasurePoints() to determine whether the order of the measure points is optimized to run on the hardware. There are two versions of the UTL::APPS::AddMeasurePoint that are identical except for the addition of a userGroup number. For the version without this parameter, the optimization only considers the RF setup time in the optimization. If there are other order dependent constraints in the program that affect the test time, ie DUT mode setup time, we may want to organize our tests into groups based on these constraints and use the version of the api that accepts userGroup number. When the measure points are grouped, they will be sorted using the group number, with the RF sorting performed within the group. If neither of theses options are acceptable, the optimize flag can be set false you can run the points in the order that they are given.
    \code
    mySweep.OptimizeMeasurePoints(true);
    \endcode
    Setting this true may cause the order of the captures to be performed differently from the order they were entered by the user. In this case there are two options provided to determine which points will be run in what order:
    \code
    StringS1D measureTags;
    mySweep.ReadMeasurePoints(measureTags);
    \endcode
    This can be called if we need to know the order before we start the measure sweep. It needs to be called after Prepare() because this is where the optimization is performed.

    If we want to access the next measure point during the measure loop we can call:
    \code
    mySweep.GetNextPoint();
    \endcode
    This will always return the next point that is ready to run. If the sweep is complete it will return UTL_VOID.

    <b> Returning Results </b>
    The methods needed to return results to the user will depend on the calculation method used for the power measurement. If we used a bandpower measurement we need to specify the point ID and the measure tag. The result is an array with an entry for each measure pin in the setup. If only a single measure pin is used it will be an array of size 1.
    \code
    for(int i = 0; i < frequencies.size(); ++i)
    {
        FloatM1D power = mySweep.GetPower(CONV.IntToString(i), "bandMeas");
    }
    \endcode

    If we used the envelope method we can read back the power point by point, or we can read back in bulk into an array, those methods are given below. The point by point readback is slower due to repeated overhead of the calls.
    \code
    FloatM1D powers(frequencies.size());
    StringS1D tags(frequencies.size());

    // 1st way to read power
    mySweep.ReadPower(MeasurePin, tags, powers);

    // 2nd way to read power
    for(int i = 0; i < frequencies.size(); ++i)
    {
        FloatM1D power = mySweep.GetPower(CONV.IntToString(i));
    }
    \endcode


    <b> Common Debug Issues </b>
    - <b> Measurement isn't working as expected. </b>

        Start by printing out the sweep settings using std::cout << mySweep << std::endl or mySweep.Print(). Make sure the settings make sense and they are match what you expect. Next check captured data. The data for all the captures should be available for viewing using the Waveform Analyzer tool, under the name that you used to create the sweep object.
    - <b> Sweep is giving a Timeout error. </b>

        Make sure you are calling UTL::APPS::RfPowerSweep::StartNextPoint() for every point in your setup. Check that the trigger setup matches how you are trying to trigger the measurement. Check that the trigger is being initiated properly for every point in your measure loop. Check that you have enough wait time after the measurement is started to allow the capture to complete, this is determined by that measure period you have set.

    - <b> Measured powers all seem too low or too high </b>

        Make sure your source and measure ports are connected as expected and the DUT is powered and in the right mode. If you are using a modulated sweep, check that the waveformInfo that you are passing into the setup has valid IQ data in it (you can use the  UTL::APPS::RfModulation::RfWaveformInfo::Plot() method of the RfWaveformInfo for this). If you are using a modulated setup, make sure you are adjusting the measure reference levels to adjust for the waveform peak to average. If using a modulated setup with a spectrum band power measurement, make sure that the bandwidth requested is at least as large as the occupied bandwidth (this may need to be increased more if the waveform is not centered at 0 Hz baseband). Use the Waveform Analyzer to inspect the time domain and make sure that the captures are not clipping. If the setup waveform has a duty cycle, make sure you adjust your result accordingly. The RfPowerSweep calculation will not make any duty cycle correction.

    \section  section_theory Use Model Theory
    \subsection subsection_waveforminfo_theory Waveform Management
    Many RF tests require the use of modulated signals generated with a sequenced waveform generator (SWG) or Arbitrary Waveform Generator (AWG). Most commonly this data is saved in waveform files somewhere in the program directory and loaded into program memory during program load or first run of the program. Once in program memory it can be loaded into instrument memory for sourcing at RF frequencies. Additionally, many tests such as EVM require standard specific information that describes the characteristics of the waveform in order to properly set up the test.

    The WaveformInfo classes provided in the UTL::APPS::RfModulation namespace are provided as a way to load and manage these modulated waveforms in the user program, and they are designed to be a replacement for the BasicRfWaveform class and it's derived classes. The design of the WaveformInfo class is meant to improve on some of the short comings of the previous classes by moving more of the waveform management from the user domain into the ModDemod library.

    In contrast to UTL::APPS::BasicRfWaveform, UTL::APPS::RfModulation::RfWavformInfo objects do not directly hold the data from the waveform. Instead the waveform data is stored globally in program memory and the info object is used to access the data when needed. The benefit to this approach is that you should not have to keep maps of waveforms in their program or pass copies around different test methods, you only need to keep track of the string that you associate with the waveform data. When the waveform data is needed for a measurement, create an instance of the UTL::APPS::RfModulation::RfWaveformInfo using the right string name and get access to the data.

    The UTL::APPS::RfModulation::RfWavformInfo is the class that accesses the generic data associated with the waveform. There also may be other waveform info, for example if the waveform has a Wlan or other standard based modulation. These specific parameters can be accessed by creating the specific info object passing the RfWaveformInfo object into the constructor. Most waveforms used in test program measurements will have either no modulation type or a single modulation type, but waveform info structure is actually capable of supporting multiple sets of modulation info, which we refer to as a carrier. Check out the reference for UTL::APPS::RfModulation::RfWavformInfo to see the methods available for retrieving the number of carriers in the waveform and the type of each carrier.

    The design of the info classes allows the test program to be written in a generic way. There are overloads in most of the ModDemod Calculations to describe the signal by passing in the RfWaveformInfo object, and the calculation will do the work of parsing the modulation specific parameters. The reference array for calcs that require it can be specified in the same way, with the added benefit that you don't have to manually manage when the reference needs to be loaded. This is because there is a hash computed for reference arrays during the waveform load, and so the calculation can determine automatically whether the reference needs to be reloaded or not.

    \subsection subsection_powersweep_theory RfPowerSweep
    The UTL::APPS::RfPowerSweep class is designed to provide a way to make groups of RF power measurements quickly with minimal hardware setup time in between measurements. The design goals of the class are to provide fast optimized measure time while also providing ease of use by simplifying setup and automatically choosing DSP capture settings and RF front end instrument setup for the requested measurements.

    The measurement works by taking advantage of the digitizer loop feature to make multiple captures with a single DSP and RF setup. Measure points are divided into groups of frequencies which fit into the available measure bandwidth of the digitizer. Within a group, the frequency is shifted for each point by changing the ddc frequency of the digitizer rather than adjusting the LO generator frequency, which decreases measure setup time.

    
*/