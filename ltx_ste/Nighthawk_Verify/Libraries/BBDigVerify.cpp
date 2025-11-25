#include "BBDigVerify.h"
#include "BBCommon.h"
#include "RFCommon.h"
#include "RFTrace.h"
#include "rf_generator.h"
#include "relayBoard.h"

extern RFS::GENERATOR *RFGen;

using namespace std;

// BB Variables Initialization
extern USB_RELAY_BOARD *pRelayBoard;
static float AlbConnectTime = 1000.0e-3;
static float AwgSettleTime = 5.0e-3;

extern StringS DigBbWaveformName; // = "NightHawk_BB_Dig_Measure";


// if RelativeToFMIN==true measures the difference from the voltage at FMIN...RelativeToFMIN==false measures the absolute voltage at each frequency, level and offset specified.
bool BBDigAcAccuracy(PinML& digPins, PinML& awgPins, StringS& accSpecFileName, IntS& accSpecNum, IntS& fNum, IntS& vNum, IntS& oNum, BoolS& EnablePlots, BoolS& RelativeToFMIN)

/// TODO:
////////////////////////////////////////
/// This function has stubbed code only.
/// Development has not been done yet. 
////////////////////////////////////////

{
    bool rtnBool = true;
    // Connects the RFGen a DigPin and loops over Freq, Level & Offset for a Filter and Voltage Range setting.
    // Assumes that the RFGen is flat over the Frequency range.
    // Spec: Fstart, Fstop, Fstep, VPeak, VOffset, FilterPath, FilterFreq, VRange, SampleRate, Samples, AvgMode, AvgNum, PassBandLimit
    //   #   FMIN,  FMAX,   FSTP,  VPEAK, VOFFSET, DIGFLT, DIGFLTFREQ, DIGVRNG, DIGRATE, DIGSAMPS, DIGAVGS, DIGAVGMODE, TOL,

    ////////////////////
    // Open Autocal
    ////////////////////
    bool  autoCalLoadboardOpened = false;
    RFAutoCalTypeS lbType = RF.GetAutoCalLoadBoardType();
    if(lbType == RF_AUTOCAL_NONE)
    {
        printf("-------------------------------------------------------\n");
        printf("-----                                             -----\n");
        printf("----- REQUIRES AUTOCAL LOAD BOARD TO RUN          -----\n");
        printf("-----                                             -----\n");
        printf("-------------------------------------------------------\n");
        //ERR.ReportError(ERR_INTERNAL, "REQUIRES AUTOCAL LOAD BOARD TO RUN");
    }
    else
    {
        // open loadboard
        RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard(false);
        autoCalLoadboardOpened = true;
        std::cout << std::endl;
    }

    ////////////////////
    // Get Accuracy Spec
    ////////////////////

    AccuracySpecList accSpecList;
    IntS specSize = BBDigGetAccuracySpec(accSpecFileName, accSpecList);
    APP_TRACE("accSpecList.size()", accSpecList.size())
    if(specSize == 0)
    {
        ERR.ReportError(ERR_INTERNAL, "Accuracy Spec File is Empty, size = ", specSize, SITE_1, UTL_VOID);
    }

    ///////////////////////////////////////////////
    // Measure Voltage Accuracy or Bandwidth Error
    ///////////////////////////////////////////////
    /////////////////////////
    // Loop through Spec List
    /////////////////////////
    for( IntS specIndex = 0; specIndex < specSize; ++specIndex )
    {
        // Skip all but selected SpecNum
        if(accSpecNum != 0  && accSpecNum != specIndex + 1)
        {
            APP_TRACE("Skipping specIndex", specIndex)
            continue;
        }
        APP_TRACE("specIndex", specIndex)
        AccuracySpecStruct accSpecStruct = accSpecList[specIndex];

        ////////////////////////////////////////////////////////////////////////
        // Get the Frequencies, Voltages and Offsets from the Spec
        ////////////////////////////////////////////////////////////////////////

        FloatS1D freqsS1D;
        IntS numFreqs = BBDigGetAccSpecFreqs(accSpecStruct, freqsS1D);
        APP_TRACE("freqsS1D", freqsS1D)

        FloatS1D voltagesS1D;
        IntS numVoltages = BBDigGetAccSpecVoltages(accSpecStruct, voltagesS1D);
        APP_TRACE("voltagesS1D", voltagesS1D)

        FloatS1D offsetsS1D;
        IntS numOffsets = BBDigGetAccSpecOffsets(accSpecStruct, offsetsS1D);
        APP_TRACE("offsetsS1D", offsetsS1D)

        ///////////////////////////////////////////////////////////////////////////////////////////////////
        // Measure actual RFGen voltage level - at freq, voltage and offset for Accuracy not RelativeToFMIN
        ///////////////////////////////////////////////////////////////////////////////////////////////////
        FloatS3D actualVotagesS3D;
        if(!RelativeToFMIN) actualVotagesS3D = BBDigMeasureActualACVoltages(freqsS1D, voltagesS1D, offsetsS1D);

        // Set the Digitizer Filter and Frequency
        DSPFilterTypeS digFltTypeS = DSP_FILTER_BYPASS;
        switch( accSpecStruct.digFltType )
        {
        case 'B':
            digFltTypeS = DSP_FILTER_BYPASS;
            break;
        case 'L':
            digFltTypeS = DSP_FILTER_LOW_PASS;
            break;
        case 'P':
            digFltTypeS = DSP_FILTER_BANDPASS;
            break;
        case 'N':
            digFltTypeS = DSP_FILTER_NOISE;
            break;
        default:
            digFltTypeS = DSP_FILTER_BYPASS;
            break;
        }
        FloatS digFltFreqS = accSpecStruct.digFltFreq;
        DSP.SetFilter( DigBbWaveformName, digFltTypeS, digFltFreqS);

        ///////////////////////
        // Loop through DigPins
        ///////////////////////
        for( IntS pinIndex = 0; pinIndex < digPins.GetNumPins(); ++pinIndex )
        {
            APP_TRACE("pinIndex", pinIndex)

            PinM digPin = digPins[pinIndex];
            PinM awgPin = awgPins[pinIndex];

            // Connect RFGen through the ALB to the relayboard
            PinM extRfGenPin = "Slot216_RF???";
            RF.ConnectAutoCalLoadBoard(extRfGenPin, RF_AUTOCAL_EXTERNAL_SOURCE);

            // Connect RFGen to Dig using relay board
            //BBComAcConnect( BB_RFGEN_TO_DIG, awgPin, digPin);

            //////////////////////
            // Loop Freqs
            //////////////////////
            for( IntS fIndex = 0; fIndex < numFreqs; ++fIndex )
            {
                // Skip all but selected ifNum
                if(fNum != 0  && fNum != fIndex + 1)
                {
                    APP_TRACE("Skipping fIndex", fIndex)
                    continue;
                }
                APP_TRACE("fIndex", fIndex)
                APP_TRACE("freqsS1D[fIndex]", freqsS1D[fIndex])

                FloatS freqS = freqsS1D[fIndex];

                ////////////////
                // Loop Voltage
                ////////////////
                for( IntS vIndex = 0; vIndex < numVoltages; ++vIndex )
                {
                    // Skip all but selected vNum
                    if(vNum != 0  && vNum != vIndex + 1)
                    {
                        APP_TRACE("Skipping vIndex", vIndex)
                        continue;
                    }
                    APP_TRACE("vIndex", vIndex)
                    APP_TRACE("voltagesS1D[vIndex]", voltagesS1D[vIndex])

                    FloatS voltageS = voltagesS1D[vIndex];
                    FloatS powerS = CONV.VoltsTodBm((voltageS / (MATH.Sqrt(2))), 50.0);

                    //////////////
                    // Loop Offset
                    //////////////
                    IntS oNumS = 0;
                    for( IntS oIndex = 0; oIndex < numOffsets; ++oIndex )
                    {
                        // Skip all but selected vNum
                        if(oNum != 0  && oNum != oIndex + 1)
                        {
                            APP_TRACE("Skipping oIndex", oIndex)
                            continue;
                        }
                        APP_TRACE("oIndex", oIndex)
                        APP_TRACE("offsetsS1D[oIndex]", voltagesS1D[oIndex])

                        FloatS offsetS = offsetsS1D[oIndex];

                        // Set the RFGen Frequency and level
                        APP_TRACE("SetSource", "")
                        if(!SYS.TesterSimulated())
                        {
                            // SetSource to rfFreqsS1D[rfFreqIndex] rfLevelsS1D[rfLevelIndex]
                            RFGen->SetFrequencyAndLevel(freqS, powerS);
                        }

                        // Measure with Digitizer
                        BoolS dig50ohms = true;
                        FloatS digRateS = accSpecStruct.digRate;
                        UnsignedS samplesS = accSpecStruct.digSamples;
                        UnsignedM samplesM = accSpecStruct.digSamples;
                        BoolS srcIsDcS = false;
                        IntS digAvgsS = accSpecStruct.digAvgs;
                        RFAverageModeS digAvgMode = RF_AVERAGE_UTP;

                        FloatS digWaitS = digRateS * samplesS + 10.0e-6;
                        FloatM vM = 0.0;
                        FloatM pwrM = 0.0;
                        FloatM1D tDomainM1D;
                        FloatM1D fDomainM1D;
                        //StringS conditionStrS = "Bandwidth: " + digPin.GetText() + " " + freqS.GetText() + " " + digRateS.GetText() + " " + samplesM[SITE_1].GetText() + " "
                        //   + voltageS.GetText() + " " + digAvgMode.GetText() + " " + digWaitS.GetText();
// #   FMIN,   FMAX,     FSTP,   VPKMIN,  VPKMAX, VPKSTEP, VOMIN,  VOMAX,  VOSTEP, AWGZOUT, DIGZIN, DIGFLT, DIGFLTFREQ, DIGVRNG, DIGRATE, DIGSAMPS, DIGAVGS, DIGWAIT,  TOL,
                        StringS conditionStrS = 
                            StringS("SPEC")+(specIndex+1).GetText()+StringS(" ")
                          + StringS("F")+(vIndex+1).GetText()+StringS("  ")
                          + freqS.GetText()+StringS("V ") 
                          + StringS("V")+(vIndex+1).GetText()+StringS("  ")
                          + voltageS.GetText()+StringS("V ") 
                          + StringS("O")+(oIndex+1).GetText()+StringS("  ")
                          + offsetS.GetText()+StringS("V ")
                          + FloatS( accSpecStruct.awgZout).GetText() + StringS( "Ohms ")
                          + FloatS( accSpecStruct.digZin).GetText() + StringS( "Ohms ")
                          + FloatS( accSpecStruct.digFltType).GetText() + StringS( " ")
                          + FloatS( accSpecStruct.digFltFreq).GetText() + StringS( "Hz ")
                          + FloatS( accSpecStruct.digVRng).GetText() + StringS( "V ")
                          + FloatS( accSpecStruct.digRate).GetText() + StringS( "Hz ")
                          + IntS( accSpecStruct.digSamples).GetText() + StringS( " ")
                          + IntS( accSpecStruct.digAvgs).GetText() + StringS( " ")
                          + FloatS( accSpecStruct.digWait).GetText() + StringS( "S ");

                        BBComDigMeasure(digPin, dig50ohms, freqS, digRateS, samplesM, voltageS, offsetS, srcIsDcS, digAvgsS, digAvgMode, digWaitS, vM,  pwrM, tDomainM1D, fDomainM1D, conditionStrS);

                        APP_TRACE("tDomainM1D", tDomainM1D)
                        for( int i = 0; i < 10; i++ )
                        {
                            APP_TRACE("i", i)
                            APP_TRACE("tDomainM1D[i]", tDomainM1D[i])
                        }
                        // Calculate Accuracy or Passband error
                        FloatS vMinS = 0.0;
                        if(RelativeToFMIN)
                        {
                            // Bandwidth Error
                            if(fIndex == 0)
                            {
                                vMinS = vM[SITE_1];
                            }

                            FloatS vPassBandErrorS = vM[SITE_1] - vMinS;

                            // Datalog with unique TestID for freq and level
                            FloatS loLimitS = -accSpecStruct.tolerance;
                            FloatS hiLimitS = +accSpecStruct.tolerance;
                            IntS minorIdS = BBDigGetBwMinorID(specIndex, fIndex, vIndex);
                            StringS dlogStringS = "DigBBAcAcc(Rel): " + conditionStrS;

                            APP_TRACE("DLOG.Value", "")
                            TMResultM testResultM = DLOG.Value(digPin, vPassBandErrorS, loLimitS, hiLimitS, "", dlogStringS, UTL_VOID, UTL_VOID, minorIdS, ER_PASS, true);
                            TMResultS testResultS = testResultM[SITE_1];
                            if(testResultS != TM_PASS) rtnBool = false;  // TODO: change return to be TMResultS

                            // If expanded data print measurements    **TODO**

                        }
                        else
                        {
                            // Accuracy Error
                            FloatS vAccuracyErrorS = vM[SITE_1] - actualVotagesS3D[fIndex][vIndex][oIndex];

                            // Datalog with unique TestID for freq and level
                            FloatS loLimitS = -accSpecStruct.tolerance;
                            FloatS hiLimitS = +accSpecStruct.tolerance;
                            IntS minorIdS = BBDigGetAcMinorID(specIndex, fIndex, vIndex);
                            StringS dlogStringS = "DigBBAcAcc(Abs): " + conditionStrS;

                            APP_TRACE("DLOG.Value", "")
                            TMResultM testResultM = DLOG.Value(digPin, vAccuracyErrorS, loLimitS, hiLimitS, "", dlogStringS, UTL_VOID, UTL_VOID, minorIdS, ER_PASS, true);
                            TMResultS testResultS = testResultM[SITE_1];
                            if(testResultS != TM_PASS) rtnBool = false;  // TODO: change return to be TMResultS

                            // If expanded data print measurements    **TODO**

                        } // if(RelativeToFMIN) else
                    } // for( int oIndex
                } // for( int vIndex
            } // for( int fIndex

        } // for( IntS pinIndex

        // If expanded data plot Freq Response    **TODO**

    } // for( IntS specIndex

    return( rtnBool );
} // BBDigAcAccuracy


bool BBDigDcAccuracy(PinML& digPins, PinML& awgPins, StringS& dcSpecFileName, IntS& offSpecNum, IntS& fNum, IntS& vNum, IntS& oNum, BoolS& EnablePlots)
{
    bool rtnBool = true;
    // Awg1 setup in static DC mode and will be connected to the Dmm and Digitizers 1,2,3,4
    // The program ignored the Freq Spec. It loops through the Vpeak and Voff steps in the spec file.
    // The Awg is programmed to the sum of the VPeak+Voff spec and Measured by the Dmm, then the Digitizer will be programed to the Voff and measurement made.
    // Accuracy is calculated as the difference between the Dmm actual input vs the VDigActual-Voff.
    // Spec: Freqstart, Freqstop, Freqstep, VPeakstart, VPeakstop, VPeakstep, VOffstart, VOffstop, VOffstep, FilterPath, FilterFreq, VRange, SampleRate, Samples, AvgMode, AvgNum, AccuracyLimit

    // Configure DMM
    PinM dmmPinM = PinML("ALL_DMM34401A")[0];
    FloatM dmmRdgM;
    FloatM simValM(0.1234567);
    FloatM voltageDC = 0.0;
    DMM.Initialize(dmmPinM);
    DMM.SetMeasureMode(dmmPinM, DMM_MODE_MEASURE_V);
    DMM.SetMeasureSamples(dmmPinM, 10);

    //Initialize AWG
    DSP.Initialize(awgPins);
    FloatM Zout = 500.0e3; //50.0; 
    DSP.SetDUTImpedance(awgPins, Zout);
    DSP.SetOffsetMode(awgPins, DSP_OFFSET_INTERNAL);
    DSP.SetCommonModeOffset(awgPins, 0.0);
    DSP.SetStaticDCOutput(awgPins, 0.0);

    // Initialize DIG
    DSP.Initialize(digPins);
    FloatM Zin = 500.0e3; // TODO make this a spec param
    DSP.SetDUTImpedance(digPins, Zin);
    DSP.SetOffsetMode(digPins,  DSP_OFFSET_GROUND); //DSP_OFFSET_INTERNAL
    DSP.SetCommonModeOffset(digPins, 0.0);

    ////////////////////
    // Get Offset Spec
    ////////////////////

    AccuracySpecList dcSpecList;
    IntS specSize = BBDigGetAccuracySpec(dcSpecFileName, dcSpecList);
    APP_TRACE("dcSpecList.size()", dcSpecList.size())
    if(rtnBool == false)
    {
        ERR.ReportError(ERR_INTERNAL, "Offset Spec File is Empty, size = ", specSize, SITE_1, UTL_VOID);
    }

    ///////////////////////
    // Measure DC Accuracy
    ///////////////////////

    // Connect Awg and DMM
    APP_TRACE("Connecting Awg and DMM", "")
    PinM awgPin = awgPins[0];        
    RF_DMM_SELECTOR awgDmmConn = AWG1_DMM;
    DSP.SetCommonModeOffset(awgPin, 0.0);
    DSP.SetStaticDCOutput(awgPins, 0.0);
    DSP.Connect(awgPin, DSP_TO_DUT, DSP_MODE_SE);
    pRelayBoard->ConnectionMake(awgDmmConn);

    /////////////////////////
    // Loop through Spec List
    /////////////////////////
    for( IntS specIndex = 0; specIndex < specSize; ++specIndex )
    {
        // Skip all but selected SpecNum
        if(offSpecNum != 0  && offSpecNum != specIndex + 1)
        {
            APP_TRACE("Skipping specIndex", specIndex)
            continue;
        }
        APP_TRACE("specIndex", specIndex)
        AccuracySpecStruct dcSpecStruct = dcSpecList[specIndex];

        ////////////////////////////////////////////////////////////////////////
        // Get the Frequencies, Voltages and Offsets from the Spec
        ////////////////////////////////////////////////////////////////////////

        FloatS1D freqsS1D;
        IntS numFreqs = BBDigGetAccSpecFreqs(dcSpecStruct, freqsS1D);
        APP_TRACE("freqsS1D", freqsS1D)

        FloatS1D voltagesS1D;
        IntS numVoltages = BBDigGetAccSpecVoltages(dcSpecStruct, voltagesS1D);
        APP_TRACE("voltagesS1D", voltagesS1D)

        FloatS1D offsetsS1D;
        IntS numOffsets = BBDigGetAccSpecOffsets(dcSpecStruct, offsetsS1D);
        APP_TRACE("offsetsS1D", offsetsS1D)

        /////////////////////
        // Setup for Plotting
        /////////////////////
        APP_TRACE("Setup for Plotting - Started", "")
#if NH_PLOT
        IntS plotFNum  = numFreqs;     if(fNum != 0) plotFNum = vNum;
        IntS plotVNum  = numVoltages;  if(vNum != 0) plotVNum = vNum;
        IntS plotONum = numOffsets;   if(oNum != 0) plotONum = oNum;

        GNUPlotSV plotV(StringS("BBDigAcc_V_PlotFile_Spec") + specIndex.GetText() + StringS("_F") + plotFNum.GetText() + StringS("_O") + plotONum.GetText(),
                        StringS("Spec") + (specIndex + 1).GetText() + StringS(" - Dig Accuracy - Voltages (")
                        + FloatS(dcSpecStruct.vPkMin).GetText() + StringS("V to ") + FloatS(dcSpecStruct.vPkMax).GetText() + StringS("V by ") + FloatS(dcSpecStruct.vPkStep).GetText() + StringS("V) ")
                        + StringS(" at F") + plotFNum.GetText() + StringS("(") + ((FloatS)freqsS1D[plotFNum - 1]).GetText() + StringS("Hz)")
                        + StringS(" O") + plotONum.GetText() + StringS("(") + ((FloatS)offsetsS1D[plotONum - 1]).GetText() + StringS("V)")
                        );
        FloatS vStep = dcSpecStruct.vPkStep;

        GNUPlotSV plotO(StringS("BBDigAcc_O_PlotFile_Spec") + specIndex.GetText() + StringS("_F") + plotFNum.GetText() + StringS("_V") + plotVNum.GetText(),
                        StringS("Spec") + (specIndex + 1).GetText() + StringS(" - Dig Accuracy - Offsets (")
                        + FloatS(dcSpecStruct.vOffMin).GetText() + StringS("Hz to ") + FloatS(dcSpecStruct.vOffMax).GetText() + StringS("Hz by ") + FloatS(dcSpecStruct.vOffStep).GetText() + StringS("Hz) ")
                        + StringS(" at F") + plotFNum.GetText() + StringS("(") + ((FloatS)freqsS1D[plotFNum - 1]).GetText() + StringS("Hz)")
                        + StringS(" V") + plotONum.GetText() + StringS("(") + ((FloatS)voltagesS1D[plotVNum - 1]).GetText() + StringS("V)")
                        );
        FloatS oStep = dcSpecStruct.vOffStep;

        plotV.SetPersist();
        plotO.SetPersist();

        plotV.SetGrid(true);
        plotO.SetGrid(true);

        FloatS1D plotVDataS1D(numVoltages, 0.0);
        FloatS1D plotODataS1D(numOffsets, 0.0);

        BoolS limitsPlotted = false;
#endif
        APP_TRACE("Setup for Plotting - Done", "")

        ////////////////////////////////////////
        // Set the Awg output Z and Dig input Z
        ////////////////////////////////////////

        Zout = dcSpecStruct.awgZout;
        Zin = dcSpecStruct.digZin;
        APP_TRACE("Zout", Zout)
        APP_TRACE("Zin", Zin)
        DSP.SetDUTImpedance(awgPins, Zout);
        DSP.SetDUTImpedance(digPins, Zin);

        ////////////////////////////////////////////////////////////
        // measure actual power level - at freq, voltage and offset
        ////////////////////////////////////////////////////////////

        // Set Filter and Frequency
        DSPFilterTypeS digFltTypeS = DSP_FILTER_BYPASS;
        switch( dcSpecStruct.digFltType )
        {
        case 'B':
            digFltTypeS = DSP_FILTER_BYPASS;
            break;
        case 'L':
            digFltTypeS = DSP_FILTER_LOW_PASS;
            break;
        case 'P':
            digFltTypeS = DSP_FILTER_BANDPASS;
            break;
        case 'N':
            digFltTypeS = DSP_FILTER_NOISE;
            break;
        default:
            digFltTypeS = DSP_FILTER_BYPASS;
            break;
        }
        FloatS digFltFreqS = dcSpecStruct.digFltFreq;
        APP_TRACE("digFltTypeS", digFltTypeS)
        APP_TRACE("digFltFreqS", digFltFreqS)
        DSP.SetFilter( DigBbWaveformName, digFltTypeS, digFltFreqS);

        ///////////////////////
        // loop through DigIns
        ///////////////////////
        for( IntS pinIndex = 0; pinIndex < digPins.GetNumPins(); ++pinIndex )
        {
            APP_TRACE("pinIndex", pinIndex)
            PinM digPin = digPins[pinIndex];

            APP_TRACE("digPin", digPin)
            APP_TRACE("awgPin", awgPin) 

            //BBComDigMeasureDc(digPin, digRateS, samplesM, voltageS, -offsetS, digAvgsS);
            //DebugBBComDigMeasureDc(digPin, 102.4e6, 300, 0.0, 0.0, 1); // debug
            //DSP.SetCommonModeOffset(digPin, 0.6);


            // Connect the DigIn via relay board to Awg and DMM
            APP_TRACE("Connecting DigIn via relay board to Awg and DMM", "")
            DSP.Connect(digPin, DSP_TO_DUT, DSP_MODE_SE);
            StringS digPinName = digPin.GetName();
            IntS nameLen = digPinName.Length();
            APP_TRACE("digPinName", digPinName)
            APP_TRACE("nameLen", "nameLen")

            StringS pinStr = digPinName.Substring(nameLen - 1, 1);
            IntS digRelayNum = CONV.StringToInt(pinStr) + 1;
            APP_TRACE("digRelayNum", digRelayNum)

            pRelayBoard->RelayOff(2);
            pRelayBoard->RelayOff(3);
            pRelayBoard->RelayOff(4);
            pRelayBoard->RelayOff(5);
            pRelayBoard->RelayOn(digRelayNum);
            APP_TRACE("RelayOn digRelayNum", digRelayNum)

            // Wait for relay settling
            TIME.Wait(AlbConnectTime); 

            //////////////
            // Loop Freqs
            //////////////
            for( IntS fIndex = 0; fIndex < numFreqs; ++fIndex )
            {
                // Skip all but selected fNum
                if(fNum != 0  && fNum != fIndex + 1)
                {
                    APP_TRACE("Skipping fIndex", fIndex)
                    continue;
                }
                APP_TRACE("fIndex", fIndex)
                APP_TRACE("freqsS1D[fIndex]", freqsS1D[fIndex])

                FloatS freqS = freqsS1D[fIndex];

                //////////////
                // Loop Offset
                //////////////
                IntS oNumS = 0;
                for( IntS oIndex = 0; oIndex < numOffsets; ++oIndex )
                {
                    // Skip all but selected oNum
                    if(oNum != 0  && oNum != oIndex + 1)
                    {
                        APP_TRACE("Skipping oIndex", oIndex)
                        continue;
                    }
                    APP_TRACE("oIndex", oIndex)
                    APP_TRACE("offsetsS1D[oIndex]", offsetsS1D[oIndex])

                    FloatS offsetS = offsetsS1D[oIndex];
                    DSP.SetCommonModeOffset(digPin, -offsetS); // this is need here so that large changes in offset don't cause errors ( must affect the input impedance)

                    ////////////////
                    // Loop Voltage
                    ////////////////
                    for( IntS vIndex = 0; vIndex < numVoltages; ++vIndex )
                    {
                        // Skip all but selected vNum
                        if(vNum != 0  && vNum != vIndex + 1)
                        {
                            APP_TRACE("Skipping vIndex", vIndex)
                            continue;
                        }
                        APP_TRACE("vIndex", vIndex)
                        APP_TRACE("voltagesS1D[vIndex]", voltagesS1D[vIndex])

                        FloatS voltageS = voltagesS1D[vIndex];
                        //FloatS powerS = CONV.VoltsTodBm ((voltageS/(MATH.Sqrt(2))), 50.0);

                        // Set Awg Voltage and Offset
                        FloatS digInVoltageS = voltageS + offsetS;
                        FloatS programAwgOutVoltageS = digInVoltageS;
                        if(Zout==50.0) programAwgOutVoltageS = 2.0 * programAwgOutVoltageS;
                        //if(Zin==50.0) programAwgOutVoltageS = 2.0 * programAwgOutVoltageS;
                        APP_TRACE("digInVoltageS", digInVoltageS)
                        APP_TRACE("programAwgOutVoltageS", programAwgOutVoltageS)

                        if(!SYS.TesterSimulated())
                        {
                            // Set Awg output to the sum of Vpk and Voff
                            APP_TRACE("DSP.SetStaticDCOutput(awgPins, digInVoltageS) digInVoltageS", programAwgOutVoltageS)
                            DSP.SetStaticDCOutput(awgPins, programAwgOutVoltageS);
                        }

                        // Measure with range 5.0V in APPTrace mode
                        if(APPTrace)
                        {
                            simValM = digInVoltageS;
                            APP_TRACE("PreDig DMM.Measure (dmmPinM, FloatS(5.0), FloatS(0.0001), dmmRdgM, simValM)", "")
                            DMM.Measure(dmmPinM, FloatS(5.0), FloatS(0.0001), dmmRdgM, simValM);
                            APP_TRACE("PreDig dmmRdgM", dmmRdgM)
                        }


                        if( oIndex==0 && vIndex==0)
                            TIME.Wait(0.10); // TODO: debug
                        else
                            TIME.Wait(AwgSettleTime);

                        // Measure with Digitizer
                        FloatS digRateS = dcSpecStruct.digRate;
                        UnsignedS samplesS = dcSpecStruct.digSamples;
                        UnsignedM samplesM = dcSpecStruct.digSamples;
                        BoolS srcIsDcS = true;
                        IntS digAvgsS = dcSpecStruct.digAvgs;
                        FloatS digWaitS = dcSpecStruct.digWait; // 1 / digRateS * samplesS + 10.0e-6;
                        FloatM digRdgM = 0.0;
                        FloatS digVRng = dcSpecStruct.digVRng;
                        FloatM pwrM = 0.0;
                        FloatM1D tDomainM1D;
                        FloatM1D fDomainM1D;

                        APP_TRACE("BBComDigMeasureDc(...)", "")
                        APP_TRACE("freqS", freqS)
                        APP_TRACE("digRateS", digRateS)
                        APP_TRACE("samplesM", samplesM)
                        APP_TRACE("voltageS", voltageS)
                        APP_TRACE("offsetS", offsetS)
                        APP_TRACE("srcIsDcS", srcIsDcS)
                        APP_TRACE("digAvgsS", digAvgsS)
                        APP_TRACE("digWaitS", digWaitS)

                        digRdgM = BBComDigMeasureDc(digPin, digRateS, samplesM, digVRng, voltageS, -offsetS, digAvgsS, digWaitS);

                        // Measure with range 5.0V
                        simValM = digInVoltageS;
                        APP_TRACE("DMM.Measure (dmmPinM, FloatS(5.0), FloatS(0.0001), dmmRdgM, simValM)", "")
                        DMM.Measure(dmmPinM, FloatS(5.0), FloatS(0.0001), dmmRdgM, simValM);
                        APP_TRACE("dmmRdgM", dmmRdgM)

                        // Calculate Accuracy
                        FloatS expectedDigRdgS = dmmRdgM[SITE_1] - offsetS;
                        APP_TRACE("expectedDigRdgS", expectedDigRdgS)

                        FloatS accErrorS = digRdgM[SITE_1] - expectedDigRdgS;
                        APP_TRACE("accErrorS", accErrorS)

                        // Datalog with unique TestID for freq, level and offset
                        FloatS loLimitS = -dcSpecStruct.tolerance;
                        FloatS hiLimitS = +dcSpecStruct.tolerance;
                        IntS minorIdS = BBDigGetDcMinorID(specIndex, vIndex, oIndex);

                        // #   FMIN,   FMAX,     FSTP,   VPKMIN,  VPKMAX, VPKSTEP, VOMIN,  VOMAX,  VOSTEP, AWGZOUT, DIGZIN, DIGFLT, DIGFLTFREQ, DIGVRNG, DIGRATE, DIGSAMPS, DIGAVGS, DIGWAIT,  TOL,
                        char digFltType[2] = { dcSpecStruct.digFltType, 0};
                        StringS dlogStringS = "DigBBDcAcc: " 
                          + StringS("SPEC")+(specIndex+1).GetText()+StringS(" ")
                          + StringS("F")+(fIndex+1).GetText()+StringS(" ")
                          + freqS.GetText()+StringS("Hz  ") 
                          + StringS("V")+(vIndex+1).GetText()+StringS(" ")
                          + voltageS.GetText()+StringS("V  ") 
                          + StringS("O")+(oIndex+1).GetText()+StringS(" ")
                          + offsetS.GetText()+StringS("V  ")
                          + StringS("Vin ")
                          + digInVoltageS.GetText()+StringS("V  ") 
                          + FloatS( dcSpecStruct.awgZout).GetText() + StringS( "Ohms ")
                          + FloatS( dcSpecStruct.digZin).GetText() + StringS( "Ohms ")
                          + StringS( digFltType) + StringS( " ")
                          + FloatS( dcSpecStruct.digFltFreq).GetText() + StringS( "Hz ")
                          + FloatS( dcSpecStruct.digVRng).GetText() + StringS( "V ")
                          + FloatS( dcSpecStruct.digRate).GetText() + StringS( "Hz ")
                          + IntS( dcSpecStruct.digSamples).GetText() + StringS( " ")
                          + IntS( dcSpecStruct.digAvgs).GetText() + StringS( " ")
                          + FloatS( dcSpecStruct.digWait).GetText() + StringS( "S ");

                        APP_TRACE("DLOG.Value", "")
                        TMResultM testResultM = DLOG.Value(digPin, accErrorS, loLimitS, hiLimitS, "", dlogStringS, UTL_VOID, UTL_VOID, minorIdS, ER_PASS, true);
                        TMResultS testResultS = testResultM[SITE_1];
                        if(testResultS != TM_PASS) rtnBool = false;  // TODO: change return to be TMResultS

                        // Expanded Datalog
                        if( ExpandedDatalog || (testResultS!=TM_PASS) )
                        {
                            cout << "                                                                  voltage  = " << voltageS << endl;
                            cout << "                                                                  offset   = " << offsetS << endl;
                            cout << "                                                                  awgOut   = " << digInVoltageS << endl;
                            cout << "                                                                  dmmRdg   = " << dmmRdgM[SITE_1] << endl;
                            cout << "                                                                  digoff   = " << -offsetS << endl;
                            cout << "                                                                  digexp   = " << expectedDigRdgS << endl;
                            cout << "                                                                  digRdg   = " << digRdgM[SITE_1] << endl;
                        }
#if NH_PLOT
                        // Save plot data
                        APP_TRACE("Save plot data", "")
 
                        if((fIndex == plotFNum - 1) && (oIndex == plotONum - 1)) plotVDataS1D[vIndex] = accErrorS;
                        if((fIndex == plotFNum - 1) && (vIndex == plotVNum - 1)) plotODataS1D[oIndex] = accErrorS;
#endif
                    } // for( IntS vIndex  

                    if( numVoltages>1 )
                        DLOG.Text("");
              
                } // for( IntS oIndex

                if( (numOffsets>1) && (numVoltages==1)  )
                    DLOG.Text("");

            } // for( IntS fIndex
#if NH_PLOT
            // Plot Limits once, the first time
            if(!limitsPlotted && EnablePlots)
            {
                APP_TRACE("Plot Limits once", "")
                FloatS1D plotVLimitMax(numVoltages, dcSpecStruct.tolerance); plotVLimitMax[0] += +0.0001;
                FloatS1D plotVLimitMin(numVoltages, -dcSpecStruct.tolerance); plotVLimitMin[0] -= +0.0001;
                FloatS1D plotOLimitMax(numOffsets, dcSpecStruct.tolerance); plotOLimitMax[0] += +0.0001;
                FloatS1D plotOLimitMin(numOffsets, -dcSpecStruct.tolerance); plotOLimitMin[0] -= +0.0001;

                if(numVoltages > 1) plotV.PlotYSeries(0, plotVLimitMax, vStep, "MaxLimit", "", true);
                if(numVoltages > 1) plotV.PlotYSeries(0, plotVLimitMin, vStep, "MinLimit", "", true);
                if(numOffsets > 1) plotO.PlotYSeries(0, plotOLimitMax, oStep, "MaxLimit", "", true);
                if(numOffsets > 1) plotO.PlotYSeries(0, plotOLimitMin, oStep, "MinLimit", "", true);
                limitsPlotted = true;
            }

            // Plot for each Pin
            StringS pinName = digPin.GetName();
            if(EnablePlots && numVoltages > 1) 
            {
                APP_TRACE("Plot plotVDataS1D", "")
                plotV.PlotYSeries(0, plotVDataS1D, vStep, pinName, "", true);
            }
            if(EnablePlots && numOffsets > 1) 
            {
                APP_TRACE("Plot plotODataS1D", "")
                plotO.PlotYSeries(0, plotODataS1D, oStep, pinName, "", true);
            }
#endif
        } // for( IntS pinIndex
#if NH_PLOT
        // Cleanup Plots
        APP_TRACE("Close plots", "")
        plotV.Close();
        plotO.Close();
#endif
    } // for( IntS specIndex

            // Display the Key to the Datalog Description 
        if( ExpandedDatalog )
        {
            DLOG.Text( "DATALOG DESCRIPTION KEY:" ); // TODO: finish datalog key
            DLOG.Text( "         BB Digitizer DC Accuracy:" );
            DLOG.Text( "         SPEC" );
            DLOG.Text( "         <spec line number from NHDigDCSpec.csv file>" );
            DLOG.Text( "    Typical Description:" );
        }

    return( rtnBool );
}

bool BBDigSpectrum(PinML& digPins, PinML& awgPins, StringS& spectrumSpecFileName, IntS& spectrumSpecNum, IntS& fNum, IntS& vNum, IntS& oNum, BoolS& EnablePlots)

/// TODO:
////////////////////////////////////////
/// This function has stubbed code only.
/// Development has not been done yet. 
////////////////////////////////////////

{
    bool rtnBool = true;
    // The DigIn pin is connected to an AwgOut
    // The AwgOut waveform is sourced and the Time Domain is measured with the DigIn.
    // The Spectrum parameters are the calculated.
    // Spec: Freq1, Freq2, Freq3, Freq4, Freq5, VPeak, VOffset, FilterPath, FilterFreq, VRange, SampleRate, Samples, AvgMode, AvgNum, SNRLimit, SFDRLimit, THDLimit,

    ////////////////////
    // Open Autocal
    ////////////////////
    bool  autoCalLoadboardOpened = false;
    RFAutoCalTypeS lbType = RF.GetAutoCalLoadBoardType();
    if(lbType == RF_AUTOCAL_NONE)
    {
        printf("-------------------------------------------------------\n");
        printf("-----                                             -----\n");
        printf("----- REQUIRES AUTOCAL LOAD BOARD TO RUN          -----\n");
        printf("-----                                             -----\n");
        printf("-------------------------------------------------------\n");
        //ERR.ReportError(ERR_INTERNAL, "REQUIRES AUTOCAL LOAD BOARD TO RUN");
    }
    else
    {
        // open loadboard
        RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard(false);
        autoCalLoadboardOpened = true;
        std::cout << std::endl;
    }

    ////////////////////
    // Get Accuracy Spec
    ////////////////////

    SpectrumSpecList spectrumSpecList;
    IntS specSize = BBDigGetSpectrumSpec(spectrumSpecFileName, spectrumSpecList);
    APP_TRACE("spectrumSpecList.size()", spectrumSpecList.size())
    if(specSize == 0)
    {
        ERR.ReportError(ERR_INTERNAL, "Spectrum Spec File Error ", 0, SITE_1, UTL_VOID);
    }

    ////////////////////
    // Measure Spectrum
    ////////////////////

    // Loop through Spec List
    for( IntS specIndex = 0; specIndex < specSize; ++specIndex )
    {
        // Skip all but selected SpecNum
        if(spectrumSpecNum != 0  && spectrumSpecNum != specIndex + 1)
        {
            APP_TRACE("Skipping specIndex", specIndex)
            continue;
        }
        APP_TRACE("specIndex", specIndex)
        SpectrumSpecStruct spectrumSpecStruct = spectrumSpecList[specIndex];

        ////////////////////////////////////
        // Get the Frequencies from the Spec
        ////////////////////////////////////

        FloatS1D freqsS1D;
        IntS numFreqs = BBDigGetSpectrumSpecFreqs(spectrumSpecStruct, freqsS1D);
        APP_TRACE("freqsS1D", freqsS1D)

        // Set Filter     **TODO**

        /////////////////////
        // loop through DigIns
        /////////////////////
        for( IntS pinIndex = 0; pinIndex < digPins.GetNumPins(); ++pinIndex )
        {
            APP_TRACE("pinIndex", pinIndex)

            PinM digPin = digPins[pinIndex];
            PinM awgPin = awgPins[pinIndex];

            // Connect AwgOut to DigIn    **TODO**

            /////////////
            // Loop Freqs
            /////////////
            for( IntS fIndex = 0; fIndex < numFreqs; ++fIndex )
            {
                // Skip all but selected fNum
                if(fNum != 0  && fNum != fIndex + 1)
                {
                    APP_TRACE("Skipping fIndex", fIndex)
                    continue;
                }
                APP_TRACE("fIndex", fIndex)
                APP_TRACE("freqsS1D[fIndex]", freqsS1D[fIndex])

                FloatS freqS = freqsS1D[fIndex];
                FloatS voltageS = spectrumSpecStruct.vPeak;
                FloatS offsetS = 0.0;

                BoolS dig50ohms = true;
                FloatS awgRateS = 80.0e6;


                // Set AWG frequency and voltage
                UnsignedM loopCountM = 1;

                BoolS sourceDcS = false;
                FloatS waitS = 0.0;
                FloatS awgSamplesFloatS = 0.0;
                FloatS1D awgBbWaveformS1D;
                StringS awgSetupNameS = "AWG:";
                // Create waveform at freq, rate and level and start
                BBComAwgSource(awgPin, dig50ohms, freqS, awgRateS, awgSamplesFloatS, loopCountM, voltageS, offsetS, sourceDcS, awgBbWaveformS1D, waitS, awgSetupNameS);

                // Measure time domain with Digitizer
                FloatS digRateS = spectrumSpecStruct.digRate;
                UnsignedS samplesS = spectrumSpecStruct.digSamples;
                UnsignedM samplesM = spectrumSpecStruct.digSamples;
                BoolS srcIsDcS = false;
                IntS digAvgsS = spectrumSpecStruct.digAvgs;
                RFAverageModeS digAvgMode = RF_AVERAGE_UTP;
                if(spectrumSpecStruct.digAvgMode == 'P')
                {
                    digAvgMode = RF_AVERAGE_POWER;
                }
                FloatS digWaitS = digRateS * samplesS + 10.0e-6;
                FloatM vM = 0.0;
                FloatM pwrM = 0.0;
                FloatM1D tDomainM1D;
                FloatM1D fDomainM1D;
                StringS conditionStrS = "Spectrum: " + digPin.GetText() + " " + freqS.GetText() + " " + digRateS.GetText() + " " + samplesM[SITE_1].GetText() + " "
                   + voltageS.GetText() + " " + digAvgMode.GetText() + " " + digWaitS.GetText();
                BBComDigMeasure(digPin, dig50ohms, freqS, digRateS, samplesM, voltageS, offsetS, srcIsDcS, digAvgsS, digAvgMode, digWaitS, vM,  pwrM, tDomainM1D, fDomainM1D, conditionStrS);

                FloatS1D vTimeDomainS1D = tDomainM1D[SITE_1];
                int tDomainLen = vTimeDomainS1D.GetSize();
                int fDomainLen = tDomainLen / 2 + 1;
                FloatS1D vFreqDomainS1D(fDomainLen);
                vFreqDomainS1D = MATH.MagFFT(vTimeDomainS1D);
                int fundBin = (freqS / digRateS) * tDomainLen + 0.5;
                double fundMag = vFreqDomainS1D[fundBin];
                double binFreq = digRateS / tDomainLen;
                double noiseMag = BBComSqrtSumSqs(vFreqDomainS1D, fDomainLen, fundBin, /*start*/1, /*stop*/fDomainLen,
                                                  /*DC*/false, /*Fund*/false, /*Harms*/false, /*noise*/true, binFreq);
                double maxSpurMag = 0.0;
                int maxSpurBin = 0;
                for( int bin = 1; bin < fDomainLen; bin++ )
                {
                    // Full Band - from 2nd harmonic to Nyquist
                    if(vFreqDomainS1D[bin] > maxSpurMag && bin >= fundBin * 2)
                    {
                        maxSpurMag = vFreqDomainS1D[bin];
                        maxSpurBin = bin;
                    }
                }
                double harmsMag = BBComSqrtSumSqs(vFreqDomainS1D, fDomainLen, fundBin, /*start*/1, /*stop*/fDomainLen,
                                                  /*DC*/false, /*Fund*/false, /*Harms*/true, /*noise*/false,  binFreq);

                /////////////////////////////////
                // Calculate Spectrum parameters
                /////////////////////////////////

                FloatS snrS  = 20.0 * log10(fundMag / noiseMag);

                FloatS sfdrS = 20.0 * log10(fundMag / maxSpurMag);

                FloatS thdS  = 20.0 * log10(harmsMag / fundMag);

                // Data log SNR
                FloatS loLimitS = -2000.0;
                FloatS hiLimitS = +spectrumSpecStruct.snrLimit;
                IntS minorIdS = BBDigGetSpectrumMinorID(specIndex, fIndex);
                StringS dlogStringS = "SPECTRUM Spec" + specIndex.GetText() + ": SNR: " + conditionStrS;
                TMResultM testResultM = DLOG.Value(digPin, snrS, loLimitS, hiLimitS, "", dlogStringS, UTL_VOID, UTL_VOID, minorIdS, ER_PASS, true);
                TMResultS testResultS = testResultM[SITE_1];
                if(testResultS != TM_PASS) rtnBool = false;  // TODO: change return to be TMResultS

                // Data log SFDR
                loLimitS = +spectrumSpecStruct.sfdrLimit;
                hiLimitS = +2000.0;
                minorIdS = BBDigGetSpectrumMinorID(specIndex, fIndex);
                dlogStringS = "SPECTRUM Spec" + specIndex.GetText() + ": SFDR: " + conditionStrS;
                testResultM = DLOG.Value(digPin, sfdrS, loLimitS, hiLimitS, "", dlogStringS, UTL_VOID, UTL_VOID, minorIdS, ER_PASS, true);
                testResultS = testResultM[SITE_1];
                if(testResultS != TM_PASS) rtnBool = false;  // TODO: change return to be TMResultS

                // Data log THD
                loLimitS = -2000.0;
                hiLimitS = +spectrumSpecStruct.thdLimit;
                minorIdS = BBDigGetSpectrumMinorID(specIndex, fIndex);
                dlogStringS = "SPECTRUM Spec" + specIndex.GetText() + ": THD: " + conditionStrS;
                testResultM = DLOG.Value(digPin, thdS, loLimitS, hiLimitS, "", dlogStringS, UTL_VOID, UTL_VOID, minorIdS, ER_PASS, true);
                testResultS = testResultM[SITE_1];
                if(testResultS != TM_PASS) rtnBool = false;  // TODO: change return to be TMResultS

                // If expanded data print measurements    **TODO**

            } // for( IntS fIndex
        } // for( IntS pinIndex
    } // for( IntS specIndex

    return( rtnBool );
}

IntS BBDigGetAccuracySpec(const StringS& bwFilename, AccuracySpecList& specList)
{
    int lineIndex   = 0;
    int lineNum     = lineIndex + 1;
    int count       = 0;
    std::ifstream ifs(bwFilename);
    std::string lineString;

    // Make sure the SpecList is empty
    specList.clear();

    if(ifs.is_open())
    {
        while( getline(ifs, lineString) )
        {
            APP_TRACE("lineString", lineString)
            std::vector<std::string> lineVector = split_string(lineString);
            int count = lineVector.size();

            // process spec lines
            if(count > 0 && lineVector[0] != "#")
            {
                if(count == 19)
                { // Valid number of spec parameters on line to process

                    // process the spec line
                    AccuracySpecStruct specStruct;
                    //   #   FMIN,  FMAX,   FSTP,  VPEAK, VOFFSET, DIGFLT, DIGFLTFREQ, DIGVRNG, DIGRATE, DIGSAMPS, DIGAVGS, DIGAVGMODE, TOL,
                    sscanf(lineVector[0].c_str(), "%lf", &specStruct.fMin);        // Hz
                    sscanf(lineVector[1].c_str(), "%lf", &specStruct.fMax);        // Hz
                    sscanf(lineVector[2].c_str(), "%lf", &specStruct.fStep);       // Hz
                    sscanf(lineVector[3].c_str(), "%lf", &specStruct.vPkMin);      // V
                    sscanf(lineVector[4].c_str(), "%lf", &specStruct.vPkMax);      // V
                    sscanf(lineVector[5].c_str(), "%lf", &specStruct.vPkStep);     // V
                    sscanf(lineVector[6].c_str(), "%lf", &specStruct.vOffMin);     // V
                    sscanf(lineVector[7].c_str(), "%lf", &specStruct.vOffMax);     // V
                    sscanf(lineVector[8].c_str(), "%lf", &specStruct.vOffStep);    // V
                    sscanf(lineVector[9].c_str(), "%lf", &specStruct.awgZout);     // Ohms
                    sscanf(lineVector[10].c_str(), "%lf", &specStruct.digZin);     // Ohms
                    sscanf(lineVector[11].c_str(), " %c", &specStruct.digFltType);  // B=Bypass L=LowPass P=BandPass N=Noise R=BandReject
                    sscanf(lineVector[12].c_str(), "%lf", &specStruct.digFltFreq); // Hz
                    sscanf(lineVector[13].c_str(), "%lf", &specStruct.digVRng);    // Voltage Range
                    sscanf(lineVector[14].c_str(), "%lf", &specStruct.digRate);    // Hz
                    sscanf(lineVector[15].c_str(), "%d", &specStruct.digSamples);  // N
                    sscanf(lineVector[16].c_str(), "%d", &specStruct.digAvgs);     // N
                    sscanf(lineVector[17].c_str(), "%lf", &specStruct.digWait);     // Sec
                    sscanf(lineVector[18].c_str(), "%lf", &specStruct.tolerance);  // +/-V

                    // add each struct for each line to the list
                    specList.push_back(specStruct);
                    if(0)
                    {
                        printf("specStruct.fMin = %lf\n", specStruct.fMin);
                        printf("specStruct.fMax = %lf\n", specStruct.fMax);
                        printf("specStruct.fStep = %lf\n", specStruct.fStep);
                        printf("specStruct.vPkMin = %lf\n", specStruct.vPkMin);
                        printf("specStruct.vPkMax = %lf\n", specStruct.vPkMax);
                        printf("specStruct.vPkStep = %lf\n", specStruct.vPkStep);
                        printf("specStruct.vOffMin = %lf\n", specStruct.vOffMin);
                        printf("specStruct.vOffMax = %lf\n", specStruct.vOffMax);
                        printf("specStruct.vOffStep = %lf\n", specStruct.vOffStep);
                        printf("specStruct.vOffStep = %lf\n", specStruct.awgZout);
                        printf("specStruct.vOffStep = %lf\n", specStruct.digZin);
                        printf("specStruct.digFltTypeS = %c\n", specStruct.digFltType);
                        printf("specStruct.digFltFreqS = %lf\n", specStruct.digFltFreq);
                        printf("specStruct.digVRng = %lf\n", specStruct.digVRng);
                        printf("specStruct.digRate = %lf\n", specStruct.digRate);
                        printf("specStruct.digSamples = %d\n", specStruct.digSamples);
                        printf("specStruct.digAvgs = %d\n", specStruct.digAvgs);
                        printf("specStruct.tolerance = %lf\n", specStruct.digWait);
                        printf("specStruct.tolerance = %lf\n", specStruct.tolerance);
                    }
                }
                else
                { // Incorrect number of spec parameters
                    std::cout << "Incorrect number of spec parameters on line " << lineNum << "of Spec file " << bwFilename << std::endl;
                }
            } // if( count>
            ++lineIndex;
            lineNum = lineIndex + 1;
        } // while( getline
    }
    else
    {
        std::cout << "Could not open file: " << bwFilename << std::endl;
    }


    return( specList.size() );
} // BBDigGetAccuracySpec



IntS BBDigGetSpectrumSpec(const StringS& spectrumSpecFileName, SpectrumSpecList& spectrumSpecList)
{
    int lineIndex   = 0;
    int lineNum     = lineIndex + 1;
    int count       = 0;
    std::ifstream ifs(spectrumSpecFileName);
    std::string lineString;

    // Make sure the SpecList is empty
    spectrumSpecList.clear();

    if(ifs.is_open())
    {
        while( getline(ifs, lineString) )
        {
            APP_TRACE("lineString", lineString)
            std::vector<std::string> lineVector = split_string(lineString);
            int count = lineVector.size();

            // process spec lines
            if(count > 0 && lineVector[0] != "#")
            {
                if(count == 19)
                { // Valid number of spec parameters on line to process

                    // process the spec line
                    SpectrumSpecStruct specStruct;
                    // #   F1,    F2,     F3,     F4,     F5,      VPEAK, VOFFSET,  DIGFLT,  DIGFLTFREQ, DIGVRNG, DIGRATE, DIGSAMPS, DIGAVGS, DIGAVGMODE, SNRLIMIT, SFDRLIMIT, THDLIMIT
                    sscanf(lineVector[0].c_str(), "%lf", &specStruct.f1);          // Hz
                    sscanf(lineVector[1].c_str(), "%lf", &specStruct.f2);          // Hz
                    sscanf(lineVector[2].c_str(), "%lf", &specStruct.f3);          // Hz
                    sscanf(lineVector[3].c_str(), "%lf", &specStruct.f4);          // Hz
                    sscanf(lineVector[4].c_str(), "%lf", &specStruct.f5);          // Hz
                    sscanf(lineVector[5].c_str(), "%lf", &specStruct.vPeak);       // V
                    sscanf(lineVector[6].c_str(), "%lf", &specStruct.vOffset);     // V
                    sscanf(lineVector[7].c_str(), "%lf", &specStruct.awgZout);     // Ohms
                    sscanf(lineVector[8].c_str(), "%lf", &specStruct.digZin);      // Ohms
                    sscanf(lineVector[9].c_str(), "%c", &specStruct.digFltType);   // B=Bypass L=LowPass P=BandPass N=Noise R=BandReject
                    sscanf(lineVector[10].c_str(), "%lf", &specStruct.digFltFreq); // Hz
                    sscanf(lineVector[11].c_str(), "%lf", &specStruct.digVRng);    // Voltage Range
                    sscanf(lineVector[12].c_str(), "%lf", &specStruct.digRate);    // Hz
                    sscanf(lineVector[13].c_str(), " %d", &specStruct.digSamples); // N
                    sscanf(lineVector[14].c_str(), " %d", &specStruct.digAvgs);    // N
                    sscanf(lineVector[15].c_str(), "%c", &specStruct.digAvgMode);  // U=UTP P=Power
                    sscanf(lineVector[16].c_str(), "%lf", &specStruct.snrLimit);   // dB
                    sscanf(lineVector[17].c_str(), "%lf", &specStruct.sfdrLimit);  // dB
                    sscanf(lineVector[18].c_str(), "%lf", &specStruct.thdLimit);   // dB

                    // add each struct for each line to the list
                    spectrumSpecList.push_back(specStruct);

                }
                else
                { // Incorrect number of spec parameters
                    std::cout << "Incorrect number of spec parameters on line " << lineNum << "of Spec file " << spectrumSpecFileName << std::endl;
                }
            } // if( count>
            ++lineIndex;
            lineNum = lineIndex + 1;
        } // while( getline
    }
    else
    {
        std::cout << "Could not open file: " << spectrumSpecFileName << std::endl;
    }

    return( spectrumSpecList.size() );
} // BBDigGetSpectrumSpec


std::vector<std::string> split_string(const std::string& st)
{
    std::vector<std::string> tokens;
    size_t comment_found = 0;
    size_t delimiter_found = 0;
    unsigned long string_stop = st.size() - 1; //This marks the last element of the string that we can use
    unsigned long string_start = 0;

    comment_found = st.find("#");  //Find a comment on the line
    if(comment_found == std::string::npos)    //We didnt find a comment
    {
        // printf("            No Comment on line\n");
        string_stop = st.size();
    }
    else
    {
        string_stop = comment_found;
        //  printf("        Comment found at: %u\n", string_stop);
    }

    if(string_start == string_stop) //All comment line, just return nothing
    {
        //printf("        All Comment, returning\n");
        return( tokens );
    }
    const char *delims = ",";
    std::string no_comment_string = st.substr(string_start, string_stop - string_start);
    no_comment_string += "\n";
    // printf("%s\n", no_comment_string.c_str());
    delimiter_found = no_comment_string.find_first_of(delims);
    while( delimiter_found != std::string::npos )
    {
        // printf("        start %i   stop %i   delim loc %i\n", string_start, string_stop, delimiter_found);
        tokens.push_back(no_comment_string.substr(string_start, delimiter_found - string_start));
        // printf("            token = %s\n", tokens[tokens.size()-1].c_str());
        string_start =  delimiter_found  + 1;
        delimiter_found = no_comment_string.find_first_of(delims, string_start); // string_stop-string_start+1);
    }

    // Remove whitespace from the tokens vector
    // Any token that is entirely whitespace gets removed
    // Whitespace from individual tokens remain.
    unsigned num_tokens = tokens.size();
    for( int i = 0; i < num_tokens; i++ )
    {
        delimiter_found = tokens[i].find_first_not_of("\t\n\v\f\r ");
        if(delimiter_found == std::string::npos)
        {
            tokens.erase(tokens.begin() + i);
            i--;
            num_tokens = tokens.size();
        }
    }

    if(0)
    {
        //Debug print this stuff off
        num_tokens = tokens.size();
        for( int i = 0; i < num_tokens; i++ )
        {
            printf("           new token = %s\n", tokens[i].c_str());
        }
    }
    return( tokens );
} // split_string




IntS BBDigGetAccSpecFreqs(AccuracySpecStruct& accSpecStruct, FloatS1D& freqsS1D)
{
    IntS numFreqs = 1;
    if((accSpecStruct.fMax <= accSpecStruct.fMin) || (accSpecStruct.fMax == 0) || (accSpecStruct.fStep == 0))
    {
        // Just one frequency specified
        freqsS1D.Resize(numFreqs, SV_CONTENT_LOSE);
        freqsS1D[0] = accSpecStruct.fMin;
    }
    else
    {
        // More than one frequency specified
        numFreqs = (accSpecStruct.fMax - accSpecStruct.fMin) / accSpecStruct.fStep + 1.001;
        if((accSpecStruct.fMin + numFreqs * accSpecStruct.fStep) < accSpecStruct.fMax) ++numFreqs;
        freqsS1D.Resize(numFreqs, SV_CONTENT_LOSE);
        int fIndex = 0;
        for( double freq = accSpecStruct.fMin; freq <= accSpecStruct.fMax + .001; freq += accSpecStruct.fStep, ++fIndex )
        {
            freqsS1D[fIndex] = freq;
        }
    }
    return( numFreqs );
} // BBDigGetAccSpecFreqs


IntS BBDigGetAccSpecVoltages(AccuracySpecStruct& accSpecStruct, FloatS1D& voltagesS1D)
{
    IntS numVoltages = 1;
    if((accSpecStruct.vPkMax <= accSpecStruct.vPkMin) || (accSpecStruct.vPkMax == 0) || (accSpecStruct.vPkStep == 0))
    {
        // Just one voltage specified
        voltagesS1D.Resize(numVoltages, SV_CONTENT_LOSE);
        voltagesS1D[0] = accSpecStruct.vPkMin;
    }
    else
    {
        // More than one voltage specified
        numVoltages = (accSpecStruct.vPkMax - accSpecStruct.vPkMin) / accSpecStruct.vPkStep + 1.001;
        if((accSpecStruct.vPkMin + numVoltages * accSpecStruct.vPkStep) < accSpecStruct.vPkMax) ++numVoltages;
        voltagesS1D.Resize(numVoltages, SV_CONTENT_LOSE);
        int vIndex = 0;
        for( double voltage = accSpecStruct.vPkMin; voltage <= accSpecStruct.vPkMax + .001; voltage += accSpecStruct.vPkStep, ++vIndex )
        {
            voltagesS1D[vIndex] = voltage;
        }
    }
    return( numVoltages );
} // BBDigGetAccSpecVoltages


IntS BBDigGetAccSpecOffsets(AccuracySpecStruct& accSpecStruct, FloatS1D& offsetsS1D)
{
    IntS numOffsets = 1;
    if((accSpecStruct.vOffMax <= accSpecStruct.vOffMin) || (accSpecStruct.vOffMax == 0) || (accSpecStruct.vOffStep == 0))
    {
        // Just one offset specified
        offsetsS1D.Resize(numOffsets, SV_CONTENT_LOSE);
        offsetsS1D[0] = accSpecStruct.vOffMin;
    }
    else
    {
        // More than one offset specified
        numOffsets = (accSpecStruct.vOffMax - accSpecStruct.vOffMin) / accSpecStruct.vOffStep + 1.001;
        if((accSpecStruct.vOffMin + numOffsets * accSpecStruct.vOffStep) < accSpecStruct.vOffMax) ++numOffsets;
        offsetsS1D.Resize(numOffsets, SV_CONTENT_LOSE);
        int oIndex = 0;
        for( double offset = accSpecStruct.vOffMin; offset <= accSpecStruct.vOffMax + .001; offset += accSpecStruct.vOffStep, ++oIndex )
        {
            offsetsS1D[oIndex] = offset;
        }
    }
    return( numOffsets );
} // BBDigGetAccSpecOffsets


IntS BBDigGetSpectrumSpecFreqs(SpectrumSpecStruct& spectrumSpecStruct, FloatS1D& freqsS1D)
{
    IntS numFreqs = 5;
    freqsS1D[0] = spectrumSpecStruct.f1;
    freqsS1D[1] = spectrumSpecStruct.f2;
    freqsS1D[2] = spectrumSpecStruct.f3;
    freqsS1D[3] = spectrumSpecStruct.f4;
    freqsS1D[4] = spectrumSpecStruct.f5;

    return( numFreqs );
}

IntS BBDigGetBwMinorID(IntS specIndex, IntS& fIndex, IntS& vIndex)
{
    IntS MinorID = 0 + 10000000*specIndex + 1000*vIndex + fIndex;
    return( MinorID );
}

IntS   BBDigGetAcMinorID(IntS specIndex, IntS& fIndex, IntS& vIndex)
{
    IntS MinorID = 100000000 + 10000000*specIndex  + 1000*vIndex + fIndex;
    return( MinorID );
}

IntS BBDigGetDcMinorID(IntS specIndex, IntS& vIndex, IntS& oIndex)
{
    IntS MinorID = 200000000 + 10000000*specIndex + 1000*vIndex + oIndex;
    return( MinorID );
}

IntS BBDigGetSpectrumMinorID(IntS specIndex, IntS& fIndex)
{
    IntS MinorID = 300000000 + 10000000*specIndex + fIndex;
    return( MinorID );
}

FloatS3D BBDigMeasureActualACVoltages(FloatS1D& freqsS1D, FloatS1D& voltagesS1D, FloatS1D& offsetsS1D)
{
    IntS numFreqs = freqsS1D.GetSize();
    IntS numVoltages = voltagesS1D.GetSize();
    IntS numOffsets = offsetsS1D.GetSize();

    FloatS3D rtnActualVoltagesS3D(numFreqs, numVoltages, numOffsets, 0.0);

    // Connect RFGen to Power Sensor on loadboard
    RF.ConnectAutoCalLoadBoard("Slot216_RF_1", RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR); //rf pin is only used to specify RFNH driver. Pin number is irrelevant as long as it is a valid RFNH pin
    TIME.Wait(AlbConnectTime);

    // loop frequencies
    for( IntS fIndex = 0; fIndex < numFreqs; ++fIndex )
    {
        // loop voltages
        for( IntS vIndex = 0; vIndex < numVoltages; ++vIndex )
        {
            // loop offsets
            for( IntS oIndex = 0; oIndex < numOffsets; ++oIndex )
            {
                // set RFGen to frequency, voltage and offset
                FloatS rfPwrLevel = voltagesS1D[vIndex] * voltagesS1D[vIndex] / 50.0;
                RFGen->SetFrequencyAndLevel(freqsS1D[fIndex], rfPwrLevel);

                // Measure with Power Sensor
                if(SYS.TesterSimulated())
                {
                    rtnActualVoltagesS3D[fIndex][vIndex][oIndex] = voltagesS1D[vIndex];
                }
                else
                {
                    FloatM pwrRdgM;
                    double useRFPinLevel = 10.0; // TODO: ???
                    FloatM rfLevelM = useRFPinLevel;
                    FloatM rfFreqM = freqsS1D[fIndex];
                    RF.MeasureAutoCalLoadBoardPower("Slot216_RF_1", rfLevelM, rfFreqM, pwrRdgM, UTL_VOID);
                    FloatS pwrSenRdg;
                    if(SYS.TesterSimulated()) pwrSenRdg = useRFPinLevel;
                    else pwrSenRdg = pwrRdgM[SITE_1];

                    // measure actual RFGen with power sensor    **TODO**
                    FloatS measDigVoltage = MATH.Sqrt(pwrSenRdg * 50.0);

                    rtnActualVoltagesS3D[fIndex][vIndex][oIndex] = measDigVoltage;
                }
            } // for( IntS oIndex
        } // for( IntS vIndex
    } // for(IntS fIndex

    return( rtnActualVoltagesS3D );
}

