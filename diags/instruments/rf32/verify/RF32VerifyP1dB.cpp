/* @file RF32VerifyP1dB.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Matt Begg                 08/08/2023          Created.
 *
 */

#include "RF32VerifyP1dB.h"
#include "RF32VerifyTestIDRegistry.h" // for localRegistry[]
#include "../../common/support/RFInitializeFunctions.h"
#include "support_lib/rf/rf_math.h"
#include "../../common/support/PlotTable.h"          // PlotTable, AdditionalTrace, TypedLevel, LevelList

#define ONE_MHZ 1e6
using namespace DCV;
using namespace Plottable;

static const MeasSetup measSetups[] = {
    // 10kHz RBW
    {   4.8e6, true, 150e3,   50e6,   7e6, 400e6, 20, 2000, 16 }, // FC 17
    {   4.8e6, true, 150e3,   50e6,   7e6, 400e6, 20, 2000, 8 }, // FC 9
//    {   4.8e6, true, 150e3,   50e6,   7e6, 2.4576e9, 1536, 160, 16 }, // FC 17
//    { 288.0e6, true, 150e3, 1000e6, 400e6, 2.4576e9, 1536, 160,  8 }, // FC  9
};


RF32VerifyP1dB::RF32VerifyP1dB()
{
}

void RF32VerifyP1dB::InitParams()
{ // Used to initialize Task data
  // characterization parameters added here.
    if( DCVTrace ) cout << "RF32VerifyP1dB::InitParams, ENTER" << endl;

    // characterization parameters added here.
    AddCharParameter("GeneratorOption", "0 = Both gens (default), 1 = genOpt1, 2 = genOpt2 (not the same as gen ID)", IntS(0));
    AddCharParameter("SelectedSourceMode", "0 = Both paths (split+genPerPort), Num=Path (1=split,2=gpp)", IntS(0));
    AddCharParameter("SelectedPerformanceMode", "0 = Both Modes (High Linearity+High SNR), Num=Path (1=High Linearity,2= High SNR)", IntS(0));
    AddCharParameter("FreqStart", "Frequency Start MHz , should be >= 10 MHz", FloatS(10.0));
    AddCharParameter("FreqStop", "Frequency Stop  MHz, should be <= 6000 MHz", FloatS(6000.0));
    AddCharParameter("FreqStep", "Frequency Step  MHz, use FFF freqs when StepFreq = 0 otherwise run  freq sweep from StartFreq to StopFreq", FloatS(0.0));
    AddCharParameter("LevelStart", "Level Start dBm", FloatS(10.0));
    AddCharParameter("LevelStop", "Level Stop  dBm", FloatS(-10));
    AddCharParameter("LevelStep", "Level Step  dB (default to use P1dB source spec level if LevelStep = 0)", FloatS(0.0));
    AddCharParameter("LevelBackoff", "p1dB backoff in dB (default to test against P1dB source spec level if LevelBackoff = 0)", FloatS(0.0));
    AddCharParameter("DebugTraces", "1 = print debug info, 0 = default", IntS(0));
    AddCharParameter("UsePowerSensor", "1 = use power meter, 0 = default (use digitizer)", IntS(0));

    if( DCVTrace ) cout << "RF32VerifyP1dB::InitParams, EXIT" << endl;
}

void RF32VerifyP1dB::TaskSetup()
{
    if( DCVTrace ) cout << "RF32VerifyP1dB::TaskSetup, ENTER" << endl;

    // skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        if( DCVTrace ) cout << "RF32VerifyP1dB::TaskSetup, EXIT" << endl;
        return;
    }

    // Populate Characterization Parameters from the UI
    GET_CHAR_PARAM_INT(GeneratorOption, 0, 0, 2)
    GET_CHAR_PARAM_INT(SelectedSourceMode, 0, 0, 2)
    GET_CHAR_PARAM_INT(SelectedPerformanceMode, 0, 0, 2);
    GET_CHAR_PARAM_FLOAT(FreqStart, 10e9, (10 - 0.1), 6000);
    GET_CHAR_PARAM_FLOAT(FreqStop, 10e9, (10 - 0.1), 6000);
    GET_CHAR_PARAM_FLOAT(FreqStep, 0.0, 0.0, 1.0e9);
    GET_CHAR_PARAM_FLOAT(LevelStart, 6, -20, 10);
    GET_CHAR_PARAM_FLOAT(LevelStop, -10, -20, 10);
    GET_CHAR_PARAM_FLOAT(LevelStep, 0.0, 0.0, 120);
    GET_CHAR_PARAM_FLOAT(LevelBackoff, 0.0, -9.0, 20);
    GET_CHAR_PARAM_INT(DebugTraces, 0, 0, 1);
    GET_CHAR_PARAM_INT(UsePowerSensor, 0, 0, 1);
    
    TIME.EnableSystemDelays();

    if( DCVTrace ) cout << "TaskPass:" << TaskPass << endl;

    if( DCVTrace ) cout << "RF32VerifyP1dB::TaskSetup, EXIT" << endl;
}

void RF32VerifyP1dB::DCVTaskExecute() // Used to execute a Task
{
    if( DCVTrace ) cout << "RF32VerifyP1dB::DCVTaskExecute, ENTER" << endl;

    // skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        if( DCVTrace ) cout << "RF32VerifyP1dB::DCVTaskExecute, EXIT" << endl;
        TaskPass = false;
        return;
    }

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );  //one pin at a time

    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("RF32VerifyP1dB");

    //-------------------
    // RD Init & Nominal RD Calfactors
    //-------------------
    IF_TESTER RFDIAG.SetRFSystem(RF_SYSTEM_DRAGON);
    IF_TESTER RF.Initialize(RF_INITIALIZE_FULL);
    IF_TESTER RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);

    //---------------
    // Open Loadboard
    //---------------
    if (AutoCalLbStatus != RF_AUTOCAL_OK)
    {
        if( DCVTrace ) cout << "opening Autocal LB, CALL" << endl;
        IF_TESTER AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        if( DCVTrace ) cout << "Autocal LB Status:" << RF32Base::AutoCalLbStatus << endl;
    }
    IF_TESTER if (AutoCalLbStatus != RF_AUTOCAL_OK)
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "Could not open Autocal Load Board", "");

    // Turn off the 6-8 GHz source in the RF32AutoLoadBoard
	RF.SetAutoCalLoadBoardExternalSourceOff();

    // Run the test
    DoVerifyP1dB();

    TaskIncomplete = false; // reset to false at the end of the task, when the task runs all the way through
    if( DCVTrace ) cout << "TaskIncomplete:" << TaskIncomplete << endl;
    if( DCVTrace ) cout << "TaskPass:" << TaskPass << endl;

    if( DCVTrace ) cout << "RF32VerifyP1dB::DCVTaskExecute, EXIT" << endl;
    return;
}


void RF32VerifyP1dB::buildFreqList(std::vector<double> &freqList, const TestFreqPortStructure &calStruct)
{
    // Build frequency list based on char params
    const double fstart = FreqStart * ONE_MHZ;
    const double fstop  = FreqStop  * ONE_MHZ;
    if (FreqStep > 0 || fstart == fstop)
    {
        const double fstep = fstart == fstop ? 1.0 : (double)FreqStep * ONE_MHZ;
        for (double freq = fstart; freq <= fstop; freq += fstep)
            freqList.push_back(freq);
        // Make sure sweep ends on lastFreq
        double lastFreq = *freqList.rbegin();
        if (lastFreq < fstop)
        {
            if (lastFreq > fstop - fstep/2)
                // Avoid situation where 0.33 + 0.33 + 0.33 = 0.99 and lastFreq is 1.0
                *freqList.rbegin() = fstop;
            else
                freqList.push_back(fstop);
        }
    }
    else
    {
        int numFreqs = calStruct.FrequencyList.GetSize();
        for (int freqIndex = 0; freqIndex < numFreqs; freqIndex++)
        {
            double freq = calStruct.FrequencyList[freqIndex][SITE_1];
            if (freq >= fstart && freq <= fstop)
                freqList.push_back(freq);
        }
    }
}


void RF32VerifyP1dB::buildLevelList(Plottable::LevelList &levelList)
{
    // Build frequency list based on char params
    if (LevelStep > 0)
    {
        const double fstart = LevelStart;
        const double fstop  = LevelStop;
        const double fstep  = LevelStep;
        for (double level = LevelStart; level >= LevelStop; level -= LevelStep)
            levelList.typedLevels.emplace_back(TypedLevel::Normal, level);
        // Make sure sweep ends on LevelStop
        double lastLevel = levelList.typedLevels.rbegin()->level;
        if (lastLevel < LevelStop)
        {
            if (lastLevel > LevelStop - LevelStep/2)
                // Avoid situation where 0.33 + 0.33 + 0.33 = 0.99 and lastLevel is 1.0
                levelList.typedLevels.rbegin()->level = LevelStop;
            else
                levelList.typedLevels.emplace_back(TypedLevel::Normal, LevelStop);
        }
    }
    else
    {
        levelList.typedLevels.emplace_back(TypedLevel::SrcMaxLevel, 6.0/*for sorting*/);
        levelList.maxLevelIdx = 0;
    }
}


void RF32VerifyP1dB::readPower(PinML msrPins, PinML srcPins, FloatM1D& point, const char* pointName, const MeasSetup& ms, double freq, double level, BoolS usePowerSensor)
{        
    int numPins(srcPins.GetNumPins());

    if (usePowerSensor)
    {
        RF.MeasureAutoCalLoadBoardPower(srcPins, FloatM1D(numPins,level), FloatM1D(numPins,freq), point, point);
    }
    else
    {
        FloatM2D timeDomain;
        FloatM2D simData(numPins, ms.samples, 0.0);
        RF.ReadTimeDomain(msrPins, RF_DATA_RAW, timeDomain, simData);
        // OverRange Check
        BoolM1D overrangeM1D;
        BoolM1D simOverrangeM1D(numPins, false);
        RF.ReadDigitizerOverrangeFlag(msrPins, overrangeM1D, simOverrangeM1D);
        if(overrangeM1D.AnyEqual(true) && IS_TESTER) 
            cout << "ReadDigitizerOverrangeFlag returned TRUE" << endl;
        int numSamples = timeDomain.GetSize(1);
    
        bool doDDC = false;
        if (doDDC) numSamples /= 2;
        long bin = RFS::MATH::Bin(numSamples, 4.096e6, 1.101e6, 0);
        for (int pinIdx=0; pinIdx < numPins; ++pinIdx) 
        {
            double fundamental;
            double linSNR;
            double linUsage;
            double linNoise;
            FloatS1D tDom(timeDomain[SITE_1][pinIdx]);
            if (doDDC) {
                if (0.0 == ms.basebandFreq) {
                    FloatM magMean, magMax, magStdDev;
                    RFS::MATH::CplxStatsMag(timeDomain[pinIdx], UTL_VOID, magMean, UTL_VOID, magMax, UTL_VOID, magStdDev);
                    if (DCVTrace) cout << msrPins[pinIdx].GetName() << "  magMax:  " << magMax << "  magStdDev: " << magStdDev << endl;
                    fundamental = magMean[SITE_1] * magMean[SITE_1];
                    linNoise = magStdDev[SITE_1] / numSamples;
                    linSNR = magMean[SITE_1] / linNoise;
                    linUsage = magMax[SITE_1];
                } else {
                    double real(0), imag(0);
                    double *begin, *end;
                    tDom.GetPointers(begin, end);
                    RFS::MATH::ComplexDFT(numSamples, begin, bin, numSamples, real, imag);
                    fundamental = real*real + imag*imag;
                    if (DCVTrace && pointName) {
                        FloatS1D cpfft(UTL_MATH::ComplexPowerFFT(tDom));
                        int numSamps(cpfft.GetSize());
                        // non-trivial signals near DC in some captures
                        linNoise = (MATH.Sum(cpfft) - cpfft[bin] - cpfft[0] - cpfft[1] - cpfft[numSamps-1])/(numSamps-4);
                        linSNR = sqrt(fundamental/linNoise);
                        linUsage = MATH.Max(tDom);
                    }
                }
            } else {
                FloatS1D pfft = MATH.PowerFFT(tDom);
                fundamental = pfft[bin];
                int numSamps(pfft.GetSize());
                // non-trivial signals near DC in some captures
                linNoise = (MATH.Sum(pfft) - fundamental - pfft[0] - pfft[1] - pfft[numSamps-1])/(numSamps-4);
                linSNR = sqrt(fundamental/linNoise);
                linUsage = MATH.Max(tDom);
            }
            point[SITE_1][pinIdx] = 10*log10(fundamental);
    
            if (DCVTrace && pointName) {
                FloatM1D simData(numPins);
                FloatM calfRF(0);
                RF.ReadCalFactorsRF(msrPins[pinIdx], calfRF);
                double calibrated(point[SITE_1][pinIdx] + 10 + calfRF[SITE_1]);
                cout << msrPins[pinIdx] << " " << std::fixed << std::setprecision(3) << std::setw(8) << freq*1e-6 << "MHz " << std::setw(6) << std::setprecision(2) << level << "dBm " << pointName << ": Value " << std::setw(6) << std::setprecision(2) << point[pinIdx] << " dB  SNR " << std::setw(6) << 20*log10(linSNR) << " dB  Usage " << std::setw(6) << 20*log10(linUsage) << "  Calibrated " << std::setw(6) << calibrated << "\n";
            }
        } //for pinIdx
    } //if (!usePowerSensor)      
}


FloatM1D RF32VerifyP1dB::makeCompressionMeasurement(const PinML& msrPins, const PinML& srcPins, const std::set<RF_GENERATOR>& gens, const MeasSetup& ms, double freq, double level, FloatM1D& srcError, IntS genOpt, BoolS usePowerSensor)
{
    // Read current src path
    if( DCVTrace )
    { 
        RFDIAG.GetSourcePath(srcPins).Print();
        RFDIAG.GetAutoCalLoadBoardConnectionMode(srcPins).Print();
    }
    // Read current generator level
    static StringS srcPow(":POW?");
    for (RF_GENERATOR gen : gens)
        RFDIAG.SendGeneratorCommand(gen, srcPow);
    // Turn ALC Off
    static StringS srcAlcOff(":POW:ALC OFF");
    for (RF_GENERATOR gen : gens)
        RFDIAG.SendGeneratorCommand(gen, srcAlcOff);
    int numGens = gens.size();
    std::vector<double> genLevels(numGens);
    int idx = 0;
    for (RF_GENERATOR gen : gens) {
        StringS pow = RFDIAG.ReadGeneratorResponse(gen);
        genLevels[idx] = atof((const char*)pow);
        if(DCVTrace) cout << "Generator[" << gen << "] starting level " << std::fixed << std::setprecision(2) << std::setw(7) << genLevels[idx] << " dBm\n" << endl;
        idx++;
    }

    // Measure 4 points to determine 2 lines, AB and CD.  The upper
    // line (AB) is assumed to be compressed while the lower line is not.
    // Use attenuation as far back in chain as possible to pick up
    // as many sources of compression as possible.
    TIME.Wait(SourceDelay);

    RF.StartMeasure(msrPins);
    int numPins(msrPins.GetNumPins());
    FloatM1D pointA(numPins), pointB(numPins), pointC(numPins), pointD(numPins);
    readPower(msrPins, srcPins, pointA, "point A", ms, freq, level, usePowerSensor);
    srcError = pointA - level; 
    
    char buff[100];

    // Switch in ~10dB worth of attenuation to take us out of compression
    // Added *OPC? (generator sends back "1" when it's done) to address apparent race condition causing random large failures
    idx = 0;
    for (RF_GENERATOR gen : gens) {
        snprintf(buff, sizeof(buff), ":POW %.2f;*OPC?", genLevels[idx++] - 10.0);
        StringS sss(buff);
        RFDIAG.SendGeneratorCommand(gen, sss);
    }
    for (RF_GENERATOR gen : gens)
        StringS one = RFDIAG.ReadGeneratorResponse(gen);

    TIME.Wait(SourceDelay);
    RF.StartMeasure(msrPins);
    readPower(msrPins, srcPins, pointC, "point C", ms, freq, level, usePowerSensor);
    // Switch in another ~10dB worth of attenuation to draw the other end of the line
    // Assume if system has only one generator we won't try to parallelize pins across bricks
    RFDIAG.SetRFSystem(RF_SYSTEM_DRAGON);
    for (int pinIdx = 0; pinIdx < numPins; ++pinIdx) {
        RF_BRICK brick = RFDIAG.GetBrick(srcPins[pinIdx]);
        RF_MODULE mod = RFDIAG.GetMuxModule(srcPins[pinIdx]);
        RFDIAG.SetMuxInputDSA(brick, mod, RF_MUX_INPUT_A, 10.0/*DSA*/);
    }
    TIME.Wait(SourceDelay);
    RF.StartMeasure(msrPins);
    readPower(msrPins, srcPins, pointD, "point D", ms, freq, level, usePowerSensor);
    // Switch original ~10dB worth of attenuation back in to draw the upper line
    idx = 0;
    for (RF_GENERATOR gen : gens) {
        snprintf(buff, sizeof(buff), ":POW %.2f;*OPC?", genLevels[idx++]);
        StringS sss(buff);
        RFDIAG.SendGeneratorCommand(gen, sss);
    }
    for (RF_GENERATOR gen : gens)
        StringS one = RFDIAG.ReadGeneratorResponse(gen);

   // RFDIAG.SetRFSystem(RF_SYSTEM_DRAGON);
    TIME.Wait(SourceDelay);
    RF.StartMeasure(msrPins);
    RF.ReadPower(msrPins, pointB, UTL_VOID);
    readPower(msrPins, srcPins, pointB, "point B", ms, freq, level, usePowerSensor);

    // Turn ALC back On
    static StringS srcAlcOn(":POW:ALC ON");
    for (RF_GENERATOR gen : gens)
        RFDIAG.SendGeneratorCommand(gen, srcAlcOn);

    FloatM1D predictedA(pointC - pointD + pointB);
    FloatM1D compression(predictedA - pointA);

    if( DCVTrace ) cout  << "Points A, B, C, D: ( " << std::setprecision(2) << std::fixed << pointA << " " << pointB << " " << pointC << " " << pointD << " ) A-B = " << pointA - pointB << "  C-D = " << pointC - pointD << " Predicted A " << pointB + pointC - pointD << "  Compression " << compression << "dB\n" << endl;

    return compression;
}


void RF32VerifyP1dB::DoVerifyP1dB()
{
    DCVTrace = DebugTraces;
    if( DCVTrace ) cout << "RF32VerifyP1dB::DoVerifyP1dB, ENTER" << endl;

    //-----------------
    // GET PORT LIST
    //-----------------
    RFCalPortFreqList *pCalList = pRF32CalObj->GetPortList(RF_SOURCE_CW, RF_AUTOCAL_THRU, FREQUENCIES_ONLY);
    
    if (UsePowerSensor)
        pCalList = pRF32CalObj->GetPortList(RF_SOURCE_CW, RF_AUTOCAL_POWER_SENSOR, FREQUENCIES_ONLY);    
    
    UnsignedS numPinSets = pCalList->size();
    if (numPinSets < 1)
        cout << "VerifyP1dB Port List Has No Ports" << endl;

    std::vector<RFResourceModeS> rfSrcModes;
    if (!SelectedSourceMode || SelectedSourceMode == 1)
        rfSrcModes.push_back(RF_GEN_SPLIT);
    if (!SelectedSourceMode || SelectedSourceMode == 2)
        rfSrcModes.push_back(RF_GEN_PER_PORT);
    if (!rfSrcModes.size())
        cout << "SelectedSourceMode only supports values 0, 1, 2\n";

    //-----------------
    // LOOP PORTLIST
    //-----------------

    for (RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         ++calListIter)
    {
        TestFreqPortStructure calStruct = (*calListIter);

        PinML srcPins = calStruct.Ports;
        PinML msrPins = calStruct.PairedPort;
        int   numPins = srcPins.GetNumPins();
        // TODO: fix for parallel execution (serial for now)
        IntS Port1NumI = IntS(GetChanFromPinM(srcPins[0]));
        if (!isPortSelected(Port1NumI))
        {
            cout << "Source port " << Port1NumI << " not selected, skipping." << endl;
            continue;
        }

        for (UnsignedS genOpt = 1; genOpt <= RFDIAG.GetNumGeneratorOptions(); ++genOpt)
		{            
            if (GeneratorOption !=0 )
            {
                if (GeneratorOption != genOpt)
                    continue;
            }
            
            for (RFResourceModeS rfSrcMode : rfSrcModes)
            {    
                StringS theSetup("loopbackSetup");
                RFDIAG.DefineSetup(theSetup, srcPins, RF_SOURCE_CW, rfSrcMode, genOpt);
                RF.DefineSetup(theSetup, msrPins, RF_MEASURE);
                RFDIAG.ResolveSetup(theSetup);
                BoolS setupResolved = RFDIAG.GetSetupResolved();
                if (!setupResolved)
                {
                 		cout << " WARNING: can't resolve setup for genOpt" << genOpt << " for src Pin " << srcPins << endl;
                   continue;
                }
                // Assume dual brick --> may be two active generators for 4 pins (one per 50Ohm load)
                PinML rdPins;
                for (int pinIdx = 0; pinIdx < numPins; ++pinIdx)
                    rdPins += srcPins[pinIdx];
                RFGeneratorM1D gens1(RFDIAG.GetGeneratorID(rdPins, RF_TONE_1));
                if( DCVTrace ) 
                {
                    gens1.Print();
                    srcPins.Print();
                }
                RFDIAG.SetRFSystem(RF_SYSTEM_DRAGON);
                std::set<RF_GENERATOR> gens;
                for (int pinIdx = 0; pinIdx < numPins; ++pinIdx)
                    gens.insert(gens1[SITE_1][pinIdx]);
                int numGens(gens.size());
    
                //-----------------
                // LOOP FREQUENCIES
                //-----------------
                int numFreqs = calStruct.FrequencyList.GetSize();
                // Build the freq List based on the FreqStart, FreqStop and FreqStep.
                // Use FFF freqList if FreqStep = 0 otherwise run the freq sweep from FreqStart to FreqStop
                std::vector<double> freqList;
                buildFreqList(freqList, calStruct);
                if (!freqList.size())
                    COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "RF32VerifyP1dB: Frequency List is Empty", "");
    
                std::vector<RFPerformanceS> perfs;
                if (!SelectedPerformanceMode || SelectedPerformanceMode == 1)
                    perfs.push_back(RF_PERFORMANCE_HIGH_LINEARITY);
                if (!SelectedPerformanceMode || SelectedPerformanceMode == 2)
                    perfs.push_back(RF_PERFORMANCE_HIGH_SNR);
    
                unsigned utps(1);
                int measSetupIdx(0);
                if (freqList[0] >= 600e6)
                    ++measSetupIdx;
                const MeasSetup& ms = measSetups[measSetupIdx];
    
    
                RF.SetDigitizer(msrPins, 4.096e6, 4096,  50.0e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false); 
                RF.SetMeasureUser(msrPins, RF_SCALAR, FloatM1D(numPins, +23_dBm), FloatM1D(numPins, freqList[0]), FloatM1D(numPins, 1.101e6), RF_FILTER_BAND_PASS, FloatM1D(numPins,1e6), FloatM1D(numPins,7e6));
                
                if (UsePowerSensor)
                {
                    IF_TESTER RF.ConnectAutoCalLoadBoard(srcPins, RF_AUTOCAL_POWER_SENSOR); 
                }
                else
                {
                    IF_TESTER RF.ConnectAutoCalLoadBoard(srcPins, msrPins, RF_AUTOCAL_THRU_10DB);
                }    
                TIME.Wait(ALBConnectDelay);
    
                Plottable::LevelList levelList;
                buildLevelList(levelList);
    
                for (double freq : freqList)
                {
                    double maxSrcLevelForFreq(freq >= 4e9 ? 10 : 16);
    
                    
                    maxSrcLevelForFreq -= LevelBackoff;                                 
                    // On the first pass through the loop set the source to its maximum level
                    if (LevelStep <= 0)
                        levelList.updateSpecialLevel(maxSrcLevelForFreq, levelList.maxLevelIdx);
    
                    FloatM1D freqM1D(numPins, freq);
                    FloatS1D lbGain(GetAutoCalLbS12Mag(srcPins, msrPins, RF_AUTOCAL_THRU_10DB, freqM1D)[SITE_1]);
    
                    measSetupIdx = 0;
                    if (freq >= 600e6)
                        ++measSetupIdx;
                    const MeasSetup& ms = measSetups[measSetupIdx];
    
                    // Freeze Measure Level at highest level so if sweep Source Level the curve will have a consistent reference point
                    double msrLvl(levelList.typedLevels[0].level);
                    FloatM1D msrLvlM1D(numPins, msrLvl);
                    msrLvlM1D += lbGain;
                    RF.SetDigitizer(msrPins, 4.096e6, 4096,  50.0e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false); 
                    RF.SetMeasureUser(msrPins, RF_SCALAR, msrLvlM1D, freqM1D, FloatM1D(numPins, 1.101e6), RF_FILTER_BAND_PASS, FloatM1D(numPins,1e6), FloatM1D(numPins,7e6));
    
                    for (RFPerformanceS perf : perfs)
                    {
    
                        for (TypedLevel tLevel : levelList.typedLevels)
                        {
                            double level = tLevel.level;
                            if (level > maxSrcLevelForFreq)
                                continue;
    
                            RF.SetSource(srcPins, level, freq, perf);
                            RF.Prepare();
                            FloatM1D srcError(numPins, 999);
                            FloatM1D compression = makeCompressionMeasurement(msrPins, srcPins, gens, ms, freq, level, srcError, genOpt, BoolS(UsePowerSensor));
    
                            unsigned testId = (genOpt-1)*1e7 + (int)(freq*1e-6) + 10000 * (perf + 5*(rfSrcMode == RF_GEN_SPLIT)) + 100000 * (int)(level*10+0.5 + 1200/*-120dBm min*/);
                            const char* pathName(rfSrcMode == RF_GEN_SPLIT ? "GenSplit  " : "GenPerPort");
                            const char* perfName(perf == RF_PERFORMANCE_HIGH_LINEARITY ? "LIN" : "SNR");
                            char buff[100];
                            sprintf(buff, "RF32 P1dBVrf: %s %s Compression %4.0fMHz %7.2fdBm genOpt%d", pathName, perfName, freq*1e-6, level, unsigned(genOpt));
                            // Datalog the results
                            for (int pinIdx = 0; pinIdx < numPins; ++pinIdx)
                            {
                                if ((freq>10_MHz) || (perf==RF_PERFORMANCE_HIGH_SNR))
                                    pDatalogger->DLog(testId,
                                                  srcPins[pinIdx],
                                                  compression[SITE_1][pinIdx],
                                                  0.1,
                                                  -1.0, // Compression curves can go up before they go down; seeing this at 10MHz
                                                  1.0,
                                                  DLOG_SCALE_NONE,
                                                  DLOG_UNIT_DB,
                                                  buff,
                                                  2,
                                                  STDF_RATIO_LINEAR);
                                if (UsePowerSensor)
                                {
                                    sprintf(buff, "RF32 P1dBVrf: %s %s AbsSrcError %4.0fMHz %7.2fdBm genOpt%d", pathName, perfName, freq*1e-6, level, unsigned(genOpt));
                                    pDatalogger->DLog(testId+1e6,
                                                  srcPins[pinIdx],
                                                  srcError[SITE_1][pinIdx],
                                                  0.1,
                                                  -3.0, 
                                                  3.0,
                                                  DLOG_SCALE_NONE,
                                                  DLOG_UNIT_DB,
                                                  buff,
                                                  2,
                                                  STDF_RATIO_LINEAR);
                                    
                                } // if (UsePowerSensor)
                            } //for pinIdx
                        } //forklevel
                    } //for (RFPerformanceS
                } //for freq
                
            } //for split/gpp
        } //for genOpt
    } //for port

    if( DCVTrace ) cout << "RF32VerifyP1dB::DoVerifyP1dB, EXIT" << endl;
}

bool RF32VerifyP1dB::isPortSelected(int port)
{
    std::set<int> selectedPins;
    utl_IPinML iPins = GetTaskConfiguredPins();
    for (utl_IPinMLIter itr = iPins.Begin(); !itr.End(); ++itr)
    {
        int const port = (*itr).GetBoardChannel();
        selectedPins.emplace(port); 
    }

    if (selectedPins.find(port) == selectedPins.end())
        return false;
    return true;
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32VerifyP1dB::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    if( DCVTrace ) cout << "RF32VerifyP1dB::TaskCleanup, ENTER" << endl;

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    // restore cal mode
    pRF32CalObj->LoadEngineeringCalMode( PreviousCalMode );
    
    if( DCVTrace ) cout << "RF32VerifyP1dB::TaskCleanup, EXIT" << endl;
}

void RF32VerifyP1dB::UpdateCharParams() // Used to update Char parameters
{
        if( DCVTrace ) cout << "RF32VerifyP1dB::UpdateCharParams, ENTER" << endl;

        // This function is called when the characterization parameters are
        // modified and should be used to validate the input values for the
        // characterization parameters.

        if( DCVTrace ) cout << "RF32VerifyP1dB::UpdateCharParams, EXIT" << endl;
}

UDSTASK_CLASS(RF32VerifyP1dB)
