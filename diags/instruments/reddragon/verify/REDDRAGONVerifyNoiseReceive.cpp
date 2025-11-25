// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONVerifyNoiseReceive.cpp
// Description: REDDRAGON DCV source file
//

#include "REDDRAGONVerifyNoiseReceive.h"


using namespace DCV;


void REDDRAGONVerifyNoiseReceive::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
    AddCharParameter("SELECT_PORT", "0 = All ports, Num = PortNum", IntS(0));
    AddCharParameter("DSA_Level", "0.0 = No Gain Change", FloatS(receiveDSAValue[SITE_1][0]));
    AddCharParameter("NOISE_VERIFY_PLOT", "Plot Noise Verify", bNOISE_VERIFY_PLOT);
}

void REDDRAGONVerifyNoiseReceive::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
    
    //skip if setup failed unless Continue on Fail is true
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONVerifyNoiseReceive::TaskSetup", "EXIT");
        return;
    }
}

void REDDRAGONVerifyNoiseReceive::DCVTaskExecute()        // Used to execute a Task
{
    if(DCVTrace)  cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    //skip if setup failed unless Continue on Fail is true
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONVerifyNoiseReceive::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // task start time
    StartTaskTimeTrace();

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pREDDRAGONCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time


    RF.Initialize();
    // Use generic datalogger
    StringS rfTitle = "REDDRAGONVerifyNoiseSource";
    pDatalogger->DLogTestTitle(rfTitle);
    pDatalogger->useRegistry(localRegistry);
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
    REDDRAGONVerify_NoiseSourceReceive();
    ResetAll();

}


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONVerifyNoiseReceive::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    // restore cal mode
    pREDDRAGONCalObj->LoadEngineeringCalMode(PreviousCalMode);
}


void REDDRAGONVerifyNoiseReceive::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    //TODO fix this when opvars go away
    bNOISE_VERIFY_PLOT = false;
    GetCharParameter("NOISE_VERIFY_PLOT", bNOISE_VERIFY_PLOT);
    StringS OpvarString = "NOISE_VERIFY_PLOT";
    REDDRAGON_TRACE("NOISE_VERIFY_PLOT =",   bNOISE_VERIFY_PLOT)

    receiveDSAValueParam = receiveDSAValue[SITE_1][0];
    OpvarString = "DSA_Level";
    if(!GetCharParameter("DSA_Level", receiveDSAValueParam)) if(DCVTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
    REDDRAGON_TRACE("receiveDSAValueParam =",   receiveDSAValueParam)

    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}



void REDDRAGONVerifyNoiseReceive::REDDRAGONVerify_NoiseSourceReceive()
{

    double measureLevel = -64.0;  //db //used to set recieve path to highest gain level
    FloatS limitTarget, limitLow, limitHigh;
    StringS PlotTitle;

    PinM pinMsr, pinSrc;
    PinML  digPin;

    receiveDSAValue[SITE_1][0] = receiveDSAValueParam; //How Much NFsys should change by

    FloatS insertionLossGenLevelS = -70.0;
    FloatM1D GenFrequencyArray(8000);
    int genFrequencyArraySize;
    FloatM2D simData(1, 13); // same dimensions as LB_CalFactors
    simData = 0.0;

    UnsignedS digitizerIndex = 1;
    UnsignedS testID;
    UnsignedS baseTestId = 0;
    UnsignedS numDigits = 4;
    UnsignedS numaverages = 16;

    FloatM2D LB_CalFactors(1, 13);
    FloatM2D MeasureCalfactors(1, 4);
    MeasureCalfactors = 1.0;
    FloatM2D SourceCalfactors(1, 3);
    SourceCalfactors = 1.0;

    FloatM1D arrayDigData1(NoiseNumsamples); //used for Noise
    FloatM1D digSimData;
    FloatS   noisePower;
    UnsignedS oldNumAverages;

    struct_VerifySourceDutGaindB.name = "REDDRAGON_VerifySourceDutGaindB";
    struct_VerifySourceDutGaindB.fileName = "/tmp/REDDRAGON_VerifySourceDutGaindBB.csv";
    struct_VerifySourceDutGaindB.X_DataLabel = "Frequency";
    struct_VerifySourceDutGaindB.X_Data_Size = 0;
    struct_VerifySourceDutGaindB.Y_Data_Size = 0;
    struct_VerifySourceDutGaindB.BaseTestId = baseTestId + 30000;

    struct_verifySourceNoiseCold.name = "struct_verifySourceNoiseCold";
    struct_verifySourceNoiseCold.fileName = "/tmp/struct_verifySourceNoiseCold.csv";
    struct_verifySourceNoiseCold.X_DataLabel = "Frequency";
    struct_verifySourceNoiseCold.X_Data_Size = 0;
    struct_verifySourceNoiseCold.Y_Data_Size = 0;
    struct_verifySourceNoiseCold.BaseTestId = 0;

    struct_verifySourceNoiseHot.name = "struct_verifySourceNoiseHot";
    struct_verifySourceNoiseHot.fileName = "/tmp/struct_verifySourceNoiseHot.csv";
    struct_verifySourceNoiseHot.X_DataLabel = "Frequency";
    struct_verifySourceNoiseHot.X_Data_Size = 0;
    struct_verifySourceNoiseHot.Y_Data_Size = 0;
    struct_verifySourceNoiseHot.BaseTestId = 0;


    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
    if(AutoCalLbStatus != RF_AUTOCAL_OK)
    {
        REDDRAGON_TRACE("OpenAutoCalLoadBoard", "")
        AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        if(ReddragonTrace) cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    if(AutoCalLbStatus != RF_AUTOCAL_OK) throw TaskIncompleteException("Auto Cal Loadboard Not Open");

    // proceed if the AutoCalLoadBord and CalObject are OK, otherwise skip the rest of the task.
    if(AutoCalLbStatus == RF_AUTOCAL_OK) // TODO: resolve calConfigStatus with Katie!!!  && calConfigStatus==true,  currently it is false when ResumeCal is not capable.)
    {
        //PortFrequencyStructurelist = *pREDDRAGONCalObj->GetPortList(RF_SOURCE_NOISE, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_PER_PORT_GROUP, &&MapFFFRemoveAboveMaxSourceFreq);

//TODO Fix this for noise
PortFrequencyStructurelist = *pREDDRAGONCalObj->GetPortList(RF_SOURCE_MOD, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAboveMaxSourceFreq);


        for( PortFrequencyStructurelistIterator = PortFrequencyStructurelist.begin(); PortFrequencyStructurelistIterator != PortFrequencyStructurelist.end(); ++PortFrequencyStructurelistIterator )
        {
            pinMsr = (*PortFrequencyStructurelistIterator).Ports[0];
            pinSrc = (*PortFrequencyStructurelistIterator).PairedPort[0];

            IntS msrPortNum = IntS(GetChanFromPinM(pinMsr));
            if (!isPortSelected(msrPortNum)) {
                cout << "Measure Port " << msrPortNum << " not selected, skipping." << endl;
                continue;
            }
            IntS frequencyArraySize = (*PortFrequencyStructurelistIterator).FrequencyList.GetSize();
            FloatM1D frequencyArray = (*PortFrequencyStructurelistIterator).FrequencyList;


            UnsignedS maxdigitizerchannels = RFDIAG.GetNumDIGs();
            for( digitizerIndex = 1; digitizerIndex <= maxdigitizerchannels; ++digitizerIndex )
            {
                //RF.DefineSetup("NoiseSetup", pinSrc, RF_SOURCE_NOISE);
                RFDIAG.DefineSetup("NoiseSetup", pinMsr, RF_MEASURE, RF_DEFAULT_MODE, digitizerIndex);
                RFDIAG.ResolveSetup("NoiseSetup");

                if(RFDIAG.GetSetupResolved())     //if valid Setup
                {

                    RF_BRICK brickNum;
                    RF_MODULE portModuleNum;
                    GetBrickAndModule(pinMsr, brickNum, portModuleNum);


                    RF.ConnectAutoCalLoadBoard(pinMsr, RF_AUTOCAL_NOISE_SOURCE);
                    RF.SetAutoCalLoadBoardNoiseSource(RF_NOISE_OFF);
                    TIME.Wait(ALBConnectDelay);


                    //------------------------------------------------------------------------------------------
                    //-------------------                      Termination method                  ---------------
                    //------------------------------------------------------------------------------------------

                    for( int frequencyIndex = 0; frequencyIndex < frequencyArraySize; frequencyIndex++ )
                    {
                       FloatM DUTGain = 1;
                       UnsignedS numAverages = 8;
                       FloatM1D noiseData;

                       RF.SetMeasureNoiseTermination(pinMsr, frequencyArray[frequencyIndex], pinSrc, DUTGain, numAverages);
                       RF.Prepare();

                       RFDIAG.ConnectTrigger(pinMsr);

                       RF.StartMeasure(pinMsr);
                       RF.ReadNoise(pinMsr, noiseData, UTL_VOID);

                       cout<<"Read noise. Noise Factor: "  << noiseData[SITE_1][0] <<   "\tNoise Figure: " << noiseData[SITE_1][1]   <<  "\tGain: " << noiseData[SITE_1][2]   <<endl;

                    } //Termination method


/*                  
                    //------------------------------------------------------------------------------------------
                    //------------------------------   Cold Measurement  ---------------------------------------
                    //------------------------------------------------------------------------------------------
                    FloatS tempPower;
                    numaverages = Get_numaverages(10e6);
                    oldNumAverages = numaverages;
                    RF.SetDigitizer(pinMsr, NoiseSampleRate, NoiseNumsamples, NoiseDigHsbFilter, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, numaverages, true);
                    TIME.Wait(DigitizerDelay);
                    RFDIAG.ConnectTrigger(pinMsr);
                    RF.Prepare();
                    TIME.Wait(DigitizerDelay);







                    for( int GenFrequencyIndex = 0; GenFrequencyIndex < genFrequencyArraySize; GenFrequencyIndex++ )
                    {
                        if(GenFrequencyArray[SITE_1][GenFrequencyIndex] > 6e9) continue;
                        //  RF.Initialize(RF_INITIALIZE_PARTIAL);
                        numaverages = Get_numaverages(GenFrequencyArray[SITE_1][GenFrequencyIndex]);

                        if(numaverages != oldNumAverages)
                        {
                            RF.SetDigitizer(pinMsr, NoiseSampleRate, NoiseNumsamples, NoiseDigHsbFilter, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, numaverages, true);
                            RF.Prepare();
                            TIME.Wait(DigitizerDelay);
                            oldNumAverages =  numaverages;
                        }

                        FloatM1D arrayDigData3, digSimData; //Used for Noise
                        digSimData.Resize(numaverages * NoiseNumsamples);

                        if(ReddragonTrace) cout << "REDDRAGON3 Verify Noise Source: Cold Measurement. Frequency :" << GenFrequencyArray[SITE_1][GenFrequencyIndex] << endl;;
                        RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_1, RF_SCALAR, measureLevel, GenFrequencyArray[SITE_1][GenFrequencyIndex], NoiseLOoffset, NoiseFilterType, NoiseFiltervalue, NoiseDiplexerValue);
                        FloatM1D dsaCalValue(1);
                        dsaCalValue[SITE_1][0] = arrayCalDSAValue[GenFrequencyIndex];


                        RFDIAG.SetPortOutputDSA(pinMsr, receiveDSAValue);                   //set receive DSA to Test Value
                        TIME.Wait(SourceDelay);
                        RF.Terminate(pinSrc); //from ALs algorithm in cal
                        FloatM1D calDSAAtten(1);
                        calDSAAtten[SITE_1][0] = arrayCalDSAValue[GenFrequencyIndex];
                        RFDIAG.SetPortOutputDSA(pinSrc, calDSAAtten);



                            NoiseIFdsaValue = 20;
                        }
                        else NoiseIFdsaValue = 8;


                        RFDIAG.SetPortRcvIF(sourceBrick,  SourceModule, RF_PORT_DIPLEXER_7MHZ, NoiseIFdsaValue, RF_PORT_FILTER_LP_25MHZ);
                        RF.StartMeasure(pinMsr);
                        TIME.Wait(FilterDelay);
                        for( int n = 0; n < numaverages; n++ )
                        {
                            RFDIAG.GenerateTrigger(pinMsr);
                            ForceTrigger(pinMsr);   //Force the trigger to happen now by reading a test registerin the DigHsb
                            TIME.Wait(NoiseMeasureTime);
                        }

                        if(RFDumpTrace)
                        {
                            cout << "Cold Noise" << endl;
                            for( unsigned brickNum = 1; brickNum <= 2; ++brickNum ) 
                                if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) != -1)
                                    RFDIAG.Dump(brickNum);
                        }

                        FloatM1D noiseArray(NoiseNumsamples * numaverages);
                        RF.ReadTimeDomain(pinMsr, RF_DATA_RAW, noiseArray, digSimData);

                        FloatS1D noiseArray1(NoiseNumsamples * numaverages);
                        noiseArray1 = noiseArray[SITE_1];

                        PlotTitle = pinSrc.GetName() + "_ENR_Hot_Noise_" + FloatS(GenFrequencyArray[SITE_1][GenFrequencyIndex] / 1.0e6).GetText() + "MHz_" + digPin.GetName();
                        FloatS1D ENRHotArraySpursRemoved(0);
                        FloatM NoisePower;
                        NoisePower = RFDIAG.PowerAverage(noiseArray1, numaverages);
                        noisePower = NoisePower[SITE_1];

                        arraySourceNoiseCold[GenFrequencyIndex] = noisePower;
                        if(ReddragonTrace) cout << "REDDRAGON3 Verify Noise Receive:Noise Cold " << GenFrequencyArray[SITE_1][GenFrequencyIndex] << "\tNoise Cold:" << noisePower << endl;

                        if(tr_sp->reset_flag != EVs_RUN_MODE)    throw std::exception();
                    } //end of for frequency Clod Measurement

                    DSP.DisconnectTrigger(RFDIAG.GetDIGPins(pinMsr), DSP_TRIGGER_START);
                    //------------------------------------------------------------------------------------------
                    //------------------------------   Hot Measurement  ---------------------------------------
                    //------------------------------------------------------------------------------------------
                    RF.SetSourceNoise(pinSrc, 10e6);
                    RF.SetNoiseSource(pinSrc, RF_NOISE_ON);


                    numaverages = Get_numaverages(10e6);
                    oldNumAverages = numaverages;

                    RF.SetDigitizer(pinMsr, NoiseSampleRate, NoiseNumsamples, NoiseDigHsbFilter, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, numaverages, true);
                    TIME.Wait(DigitizerDelay);
                    RFDIAG.ConnectTrigger(pinMsr);
                    RF.Prepare();

                    TIME.Wait(DigitizerDelay);
                    for( int GenFrequencyIndex = 0; GenFrequencyIndex < genFrequencyArraySize; GenFrequencyIndex++ )
                    {
                        if(GenFrequencyArray[SITE_1][GenFrequencyIndex] > 6e9) continue;
                        numaverages = Get_numaverages(GenFrequencyArray[SITE_1][GenFrequencyIndex]);

                        if(numaverages != oldNumAverages)
                        {

                            RF.SetDigitizer(pinMsr, NoiseSampleRate, NoiseNumsamples, NoiseDigHsbFilter, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, numaverages, true);
                            RF.Prepare();
                            TIME.Wait(DigitizerDelay);
                            oldNumAverages =  numaverages;
                        }
                        FloatM1D arrayDigData3, digSimData; //Used for Noise
                        arrayDigData3.Resize(numaverages * NoiseNumsamples);
                        digSimData.Resize(numaverages * NoiseNumsamples);

                        REDDRAGON_TRACE("REDDRAGON3 Verify Noise Source: Hot Measurement. Frequency :", GenFrequencyArray[SITE_1][GenFrequencyIndex])

                        RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_1, RF_SCALAR, measureLevel, GenFrequencyArray[SITE_1][GenFrequencyIndex], NoiseLOoffset, NoiseFilterType, NoiseFiltervalue, NoiseDiplexerValue);
                        FloatM1D dsaCalValue(1);
                        dsaCalValue[SITE_1][0] = arrayCalDSAValue[GenFrequencyIndex];
                        RFDIAG.SetPortOutputDSA(pinSrc, dsaCalValue);
                        RFDIAG.SetPortOutputDSA(pinMsr, receiveDSAValue);                   //set receive DSA to Test Value
                        TIME.Wait(SourceDelay);

                        if(GenFrequencyArray[SITE_1][GenFrequencyIndex] < 3e9)
                        {
                            NoiseIFdsaValue = 20;
                        }
                        else NoiseIFdsaValue = 8;

                        RFDIAG.SetPortRcvIF(sourceBrick,  SourceModule, RF_PORT_DIPLEXER_7MHZ, NoiseIFdsaValue, RF_PORT_FILTER_LP_25MHZ);
                        RF.StartMeasure(pinMsr);
                        TIME.Wait(FilterDelay);
                        for( int n = 0; n < numaverages; n++ )
                        {
                            RFDIAG.GenerateTrigger(pinMsr);
                            ForceTrigger(pinMsr);   //Force the trigger to happen now by reading a test registerin the DigHsb
                            TIME.Wait(NoiseMeasureTime);
                        }

                        if(RFDumpTrace)
                        {
                            cout << "Hot Noise" << endl;
                            for( unsigned brickNum = 1; brickNum <= 2; ++brickNum ) 
                                if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) != -1)
                                    RFDIAG.Dump(brickNum);
                        }

                        FloatM1D noiseArray(NoiseNumsamples * numaverages);
                        RF.ReadTimeDomain(pinMsr, RF_DATA_RAW, noiseArray, digSimData);
                        noisePower = 0;
                        PlotTitle = pinSrc.GetName() + "_ENR_Hot_Noise_" + FloatS(GenFrequencyArray[SITE_1][GenFrequencyIndex] / 1.0e6).GetText() + "MHz_" + digPin.GetName();
                        FloatS1D ENRHotArraySpursRemoved(0);
                        FloatM NoisePower;
                        NoisePower = RFDIAG.PowerAverage(noiseArray, numaverages);
                        noisePower = NoisePower[SITE_1];


                        if(ReddragonTrace) cout << "REDDRAGON3 Verify Noise Receive: Frequency " << GenFrequencyArray[SITE_1][GenFrequencyIndex] << "\tNoise Hot: " << noisePower << endl;
                        arraySourceNoiseHot[GenFrequencyIndex] = noisePower;



                        if(bNOISE_VERIFY_PLOT == true)
                        {
                            StringS tempString;
                            IO.Print(tempString, "Measure pin %s, Digitizer Pin %s ,Frequency %0.2eHz ", pinMsr.GetName(), digPin.GetName(), FloatS(GenFrequencyArray[SITE_1][GenFrequencyIndex]));
                            struct_verifySourceNoiseHot.Y_DataLabels[struct_verifySourceNoiseHot.Y_Data_Size] = tempString;
                            struct_verifySourceNoiseHot.Y_Data_Size = 1;
                        }

                        if(tr_sp->reset_flag != EVs_RUN_MODE)    throw std::exception();
                    } //end of for frequency Hot Measurement

                    DSP.DisconnectTrigger(RFDIAG.GetDIGPins(pinMsr), DSP_TRIGGER_START);
                    RF.SetNoiseSource(pinSrc, RF_NOISE_OFF);
                    //Connect here for next loop to save time



                    //------------------------------------------------------------------------------------------
                    //------------------------------   Process Data and Datalog       --------------------------
                    //------------------------------------------------------------------------------------------
                    for( int GenFrequencyIndex = 0; GenFrequencyIndex < genFrequencyArraySize; GenFrequencyIndex++ )
                    {
                        if(GenFrequencyArray[SITE_1][GenFrequencyIndex] > 6e9) continue;
                        FloatM1D testFrequency;
                        testFrequency = GenFrequencyArray[GenFrequencyIndex];
                        if(ReddragonTrace) cout << "REDDRAGON3 Verify Noise Source: Source Noise Source on " << arraySourceNoiseHot[GenFrequencyIndex] <<  "\tSource Noise Source off " << arraySourceNoiseCold[GenFrequencyIndex] << "\tYport: "  << arraySourceNoiseHot[GenFrequencyIndex] / arraySourceNoiseCold[GenFrequencyIndex] << endl;
                        //prevent divide by 0 and Log10(<=0) errors
                        if(arraySourceNoiseCold[GenFrequencyIndex] <= 0.0) arraySourceNoiseCold[GenFrequencyIndex] = 1e-9;

                        arraySource_nsENRdB[GenFrequencyIndex] = 10 * log10f(arraySource_nsENR[GenFrequencyIndex] + 1.0e-21);

                        if(arraySOURCE_NOISE_ENRrx_TC_over_T0[GenFrequencyIndex] < 1) arraySOURCE_NOISE_ENRrx_TC_over_T0[GenFrequencyIndex] = 1;


                        FloatS Nh_Nc  = 290.0 * array_kBG[GenFrequencyIndex] * arraySource_nsENR[GenFrequencyIndex];    // This is the hypothetical Nh-Nc term for the calibration measurement,  this is required for the DUT gain calculation
                        REDDRAGON_TRACE("REDDRAGON3 Verify Noise Source: Nh_Nc : ",  Nh_Nc)

                        if(Nh_Nc == 0) Nh_Nc = 1.0e-21;

                        FloatS dut_gain   =  (arraySourceNoiseHot[GenFrequencyIndex] - arraySourceNoiseCold[GenFrequencyIndex]) / Nh_Nc;

                        //remove LoadBoard Loss
                        dut_gain = dut_gain * array_pinSrc_pinMsr_LB_S21Abs_Loss[GenFrequencyIndex];
                        REDDRAGON_TRACE("REDDRAGON3 Verify Noise Source: Dut Gain : ",  dut_gain)

                        FloatS dut_gain_dB = log10(dut_gain) * 10.0;
                        REDDRAGON_TRACE("REDDRAGON3 Verify Noise Source: Dut Gain dB : ",  dut_gain_dB)

                        // calculate noise factor
                           double ytotal = arraySourceNoiseHot[GenFrequencyIndex] / arraySourceNoiseCold[GenFrequencyIndex];
                        REDDRAGON_TRACE("REDDRAGON3 Verify Noise Source: ytotal : ",  ytotal)

                           double ftotal =  arraySource_nsENR[GenFrequencyIndex] / (ytotal - 1.0);
                        REDDRAGON_TRACE("REDDRAGON3 Verify Noise Source: ftotal : ",  ftotal)


                           double fsys_1 = arrayFsysCal[GenFrequencyIndex] - 1.0;
                        FloatS factor = ftotal -  (fsys_1 / dut_gain);
                        REDDRAGON_TRACE("REDDRAGON3 Verify Noise Source: factor : ",  factor)
                        arrayFsys[GenFrequencyIndex] = factor;




                        arrayDUTGainAdjusted[GenFrequencyIndex] = dut_gain_dB;

                        //DataLog and Save Data
                        FloatS testFrequencyS = GenFrequencyArray[SITE_1][GenFrequencyIndex];

                        StringS commentString, nameString;
                        nameString = struct_VerifySourceDutGaindB.name;
                        testID  = struct_VerifySourceDutGaindB.BaseTestId  + int(GenFrequencyArray[SITE_1][GenFrequencyIndex] / 1e6);
                        GetTaskLimits("REDDRAGON_VerifyFsysdB", limitTarget, limitLow, limitHigh, 0.0, -0.5, 0.5);

                        StringS digInfoString;
                        GetDigitizerInfoString(pinMsr, digInfoString);
                        BoolS tempDlogBool;
                        tempDlogBool = DlogBool;
                        IO.Print(commentString,  "\t%s,Source: %s, Measure: %s,Digitizer: %s,Frequency: %.4eHz ", nameString, pinSrc.GetName(), pinMsr.GetName(), digInfoString, testFrequencyS);
                        FloatS dutGainAdjusted = arrayDUTGainAdjusted[GenFrequencyIndex];
                        tempDlogBool &= pDatalogger->DLog(testID,
                                                          pinSrc,
                                                          dutGainAdjusted,
                                                          limitTarget,
                                                          limitLow,
                                                          limitHigh,
                                                          DLOG_SCALE_NONE,
                                                          DLOG_UNIT_DB,
                                                          commentString,
                                                          numDigits,
                                                          STDF_RATIO_LINEAR);

                        //only plot if fail
                        if((bNOISE_VERIFY_PLOT == true) && (tempDlogBool == true))
                        {
                            if(ReddragonTrace) cout << "Plotting. Noise Cold X data size " << struct_verifySourceNoiseCold.X_Data_Size << "\tYdata Size: " << struct_verifySourceNoiseCold.Y_Data_Size << endl;
                            PlotData(&struct_verifySourceNoiseCold);
                            if(ReddragonTrace) cout << "Plotting. Noise Cold X data size " << struct_verifySourceNoiseHot.X_Data_Size << "\tYdata Size: " << struct_verifySourceNoiseHot.Y_Data_Size << endl;
                            PlotData(&struct_verifySourceNoiseHot);
                        }
                        DlogBool = DlogBool &&  tempDlogBool;

                        struct_VerifySourceDutGaindB.Y_Data[struct_VerifySourceDutGaindB.X_Data_Size][struct_VerifySourceDutGaindB.Y_Data_Size] = arrayDUTGainAdjusted[GenFrequencyIndex];
                        struct_VerifySourceDutGaindB.X_Data[struct_VerifySourceDutGaindB.X_Data_Size] = GenFrequencyArray[SITE_1][GenFrequencyIndex];
                        struct_VerifySourceDutGaindB.X_Data_Size++;

                        if(tr_sp->reset_flag != EVs_RUN_MODE)    throw std::exception();
                    } //end for. Process data and data log
                    ResetAll();



*/





                } //if setup resolved
                StringS tempString;
                IO.Print(tempString,"%s %s", pinMsr.GetName(),digPin.GetName());
                struct_VerifySourceDutGaindB.Y_DataLabels[struct_VerifySourceDutGaindB.Y_Data_Size] = tempString;
                struct_VerifySourceDutGaindB.Y_Data_Size++;
            }//For digitizer index

            pDatalogger->DLogTestMessage(0, "\n");
        } //for PortFrequencyStructurelistIterator



        if(bNOISE_VERIFY_PLOT == true)
        {
            PlotData(&struct_VerifySourceDutGaindB);
        }
    }   //if AutoCal ok
} //Noise Source1


void REDDRAGONVerifyNoiseReceive::ResetAll()
{

    for( int brickNum = 1; brickNum <= 2; brickNum++ )
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) == -1)
            continue;

        // set input A and B of Mux A source to low power level - this will set all possible generator options
        RFDIAG.SetSourceMux(brickNum, 1, offGeneratorFrequency, minGeneratorLevel, RF_MUX_INPUT_B);
        RFDIAG.SetSourceMux(brickNum, 1, offGeneratorFrequency, minGeneratorLevel, RF_MUX_INPUT_A);
    }

    ResetMuxesAndPorts();
}


#ifdef UNUSED_CODE
//=================================Calculate Bin===================================================
int REDDRAGONVerifyNoiseReceive::CalculateBin(int    N,       // (in)    number of samples
                                          double Fs,      // (in)    sampling frequency
                                          double *Ftone)  // (inout) desired tone frequency
{
    double Mtemp     = 0.0;
    double M_local   = 0.0;
    int    M         = 0;   // (out)   bin number
    int    NyqRegion = 1;   //  0< Region1 <F2/2 ,  Fs/2<Region2<1Fs;
                            // Fs< Region3 <3F2/2, 3Fs/2<Region4<2Fs;
                            //2Fs< Region5 <5F2/2, 5Fs/2<Region6<3Fs;
                            //3Fs< Region7 <7F2/2, 7Fs/2<Region8<4Fs;
    M_local =  (*Ftone * (double)(N)) / Fs;         // calculate fractional M:
    M  =  (int)(M_local + 0.5);                  // round to get an integer value for M:
    Mtemp = M;

    *Ftone = ((double)(M)) * Fs / ((double)N); // calculate actual bin tone
    while( Mtemp > (N / 2) )
    {
        Mtemp = N - Mtemp;
        NyqRegion = NyqRegion + 1;
        if(Mtemp < 0)
        {
            Mtemp = (Mtemp * (-1));
        }
    }
    M = (int)Mtemp;
    return M;
} // REDDRAGONCheckAwgToGenerator::CalculateBin()
#endif //UNUSED_CODE
/*********************************************************************************/
/***************     Plot data from Struct_SaveDataVrfNoise       ****************/
/*********************************************************************************/
void REDDRAGONVerifyNoiseReceive::PlotData(Struct_SaveDataVrfNoise *SaveData_ptr)
{
    int numPoints = 2048;
    int numParams = 32 * 6;
    const int MaxPoints = 700;
    const int MaxNumParams = 32 * 6;


    Struct_SaveDataVrfNoise testData = *SaveData_ptr;


    if(testData.X_Data_Size > MaxPoints) numPoints = MaxPoints;
    else numPoints = testData.X_Data_Size;

    if(testData.Y_Data_Size > MaxNumParams) numParams = MaxNumParams;
    else numParams = testData.Y_Data_Size + 1;
    StringS1D headers(numParams, "");
    FloatS2D plotData(numPoints, numParams);
    BoolS Persist_Mode = true;

    GNUPlotSV  NoisePlot(testData.name);

    NoisePlot.SetBinaryDataFileMode(false);
    NoisePlot.SetPersist(Persist_Mode);
    NoisePlot.SetXLabel("Freq MHz");
    NoisePlot.SetYLabel("dB");
    NoisePlot.SetTitle(testData.name);


    //Fill out the header array
    for( int m = 1; m < numParams; m++ )
    {
        headers[m] = (testData).Y_DataLabels[m - 1];
    }
    //fill out the data array
    for( int n = 0; n < numPoints; n++ )
    {
        plotData[n][0] = testData.X_Data[n];
        for( int m = 1; m < numParams; m++ )
        {
            plotData[n][m] = testData.Y_Data[n][m - 1];
        }
    }

    NoisePlot.PlotXY(plotData, headers);
    NoisePlot.Close();

    //Write the data to a file
    WriteSVArray(plotData, headers, "/tmp/" + testData.name + ".txt", ",");
}

UnsignedS REDDRAGONVerifyNoiseReceive::Get_numaverages(double frequency)
{

    int numaverages = 32;
    if(frequency < 300e6) numaverages = 64;
    else if(frequency < 2e9) numaverages = 32;
    else if(frequency < 4e9) numaverages = 16;
    else if(frequency < 5e9) numaverages = 32;
    else if(frequency < 5.5e9) numaverages = 64;
    else numaverages = 128;

    return( numaverages );
}

bool REDDRAGONVerifyNoiseReceive::GetDigitizerInfoString(PinM rfPin, StringS& digInfoString)
{

    bool rtnBool = true;

    if(RFDIAG.GetSetupResolved())
    {
        PinML digPin = RFDIAG.GetDIGPins(rfPin);
        //StringS digPinNameString = digPin.GetName();  // currently returns an empty string
        //cout << "\t\t\trfPinML name = " << rfPin.GetName() << ", digPinNameString = " << digPinNameString << endl;
        utl_IPinML internal_pin = UTL_GetInternalPinML(digPin);
        utl_IPinMLIter ipinsIter = internal_pin.Begin();
        if(!ipinsIter.End())
        {
            UnsignedS res = (*ipinsIter).GetResource();
            //cout << "\t\t\tDigResource = " << res << endl;
            UnsignedS slot = (*ipinsIter).GetBoardSlot();
            //cout << "\t\t\tDigSlot = " << slot << endl;
            UnsignedS channel = (*ipinsIter).GetBoardChannel();
            //RFDIAG.SetDebug(RF_DEBUG_ON);
            BoolM1D IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(rfPin);
            //RFDIAG.SetDebug(RF_DEBUG_OFF);
            IsSysCoax = IsSysCoaxM1D[SITE_1][0];
            StringS coaxS = IsSysCoax ? "SysCoax" : "UserCoax";
            //cout << "\t\t\tDigChan = " << channel << coaxS << endl;
            UnsignedS instance = (*ipinsIter).GetInstance();
            //cout << "\t\t\tDigInstance = " << instance << endl;
            IO.Print(digInfoString, "Dig Slot%i Ch%i %s", slot, channel, coaxS);
            rtnBool = true;
        }
        else
        {
            rtnBool = false;
        } //if( !ipinsIter.End())
    }
    else
    {
        rtnBool = false;
    } // if( RFDIAG.GetSetupResolved())

    return( rtnBool );
}




UDSTASK_CLASS(REDDRAGONVerifyNoiseReceive); 

