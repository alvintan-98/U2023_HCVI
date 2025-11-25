/* @file RFMUXVerifyP1dB.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Matt Begg                 08/08/2023          Created.
 *
 */

#include "RFMUXVerifyP1dB.h"
#include "RFMUXVerifyTestIDRegistry.h" // for localRegistry[]
#include "../../common/support/RFInitializeFunctions.h"
#include "../../common/support/PlotTable.h"          // PlotTable, AdditionalTrace, TypedLevel, LevelList

#define ONE_MHZ 1e6
using namespace DCV;
using namespace Plottable;

static const MeasSetup measSetups[] = {
    // 10kHz RBW
    {   4.8e6, true, 150e3,   50e6,   7e6, 2.4576e9, 1536, 160, 16 }, // FC 17
    { 288.0e6, true, 150e3, 1000e6, 400e6, 2.4576e9, 1536, 160,  8 }, // FC  9
};


RFMUXVerifyP1dB::RFMUXVerifyP1dB()
{
}

void RFMUXVerifyP1dB::InitParams()
{ // Used to initialize Task data
  // characterization parameters added here.
    RFMUX_TRACE("RFMUXVerifyP1dB::InitParams", "ENTER")

    // characterization parameters added here.
    AddCharParameter("SelectedSourceMode", "0 = Both paths (mux+split), Num=Path (1=mux,2=split)", IntS(0));
    AddCharParameter("SelectedPerformanceMode", "0 = Both Modes (High Linearity+High SNR), Num=Path (1=High Linearity,2= High SNR)", IntS(0));
    AddCharParameter("FreqStart", "Frequency Start MHz , should be >= 10 MHz", FloatS(10.0));
    AddCharParameter("FreqStop", "Frequency Stop  MHz, should be <= 8500 MHz", FloatS(8500.0));
    AddCharParameter("FreqStep", "Frequency Step  MHz, use FFF freqs when StepFreq = 0 otherwise run  freq sweep from StartFreq to StopFreq", FloatS(0.0));
    AddCharParameter("LevelStart", "Level Start dBm", FloatS(6.0));
    AddCharParameter("LevelStop", "Level Stop  dBm", FloatS(-10));
    AddCharParameter("LevelStep", "Level Step  dB, use max source level if LevelStep = 0", FloatS(0.0));

    RFMUX_TRACE("RFMUXVerifyP1dB::InitParams", "EXIT")
}

void RFMUXVerifyP1dB::TaskSetup()
{
    RFMUX_TRACE("RFMUXVerifyP1dB::TaskSetup", "ENTER")

    // skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXVerifyP1dB::TaskSetup", "EXIT");
        return;
    }

    // Populate Characterization Parameters from the UI
    GET_CHAR_PARAM_INT(SelectedSourceMode, 0, 0, 2)
    GET_CHAR_PARAM_INT(SelectedPerformanceMode, 0, 0, 2);
    GET_CHAR_PARAM_FLOAT(FreqStart, 10e9, (10 - 0.1), 8500);
    GET_CHAR_PARAM_FLOAT(FreqStop, 10e9, (10 - 0.1), 8500);
    GET_CHAR_PARAM_FLOAT(FreqStep, 0.0, 0.0, 1.0e9);
    GET_CHAR_PARAM_FLOAT(LevelStart, 6, -20, 10);
    GET_CHAR_PARAM_FLOAT(LevelStop, -10, -20, 10);
    GET_CHAR_PARAM_FLOAT(LevelStep, 0.0, 0.0, 120);
    TIME.EnableSystemDelays();

    RFMUX_TRACE("TaskPass", TaskPass)

    RFMUX_TRACE("RFMUXVerifyP1dB::TaskSetup", "EXIT")
}

void RFMUXVerifyP1dB::DCVTaskExecute() // Used to execute a Task
{
    RFMUX_TRACE("RFMUXVerifyP1dB::DCVTaskExecute", "ENTER")
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX); // RF_SYSTEM_RFMUX

    // skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXVerifyP1dB::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("RFMUXVerifyP1dB");

    //-------------------
    // RD Init & Nominal RD Calfactors
    //-------------------
    IF_TESTER RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    IF_TESTER RF.Initialize(RF_INITIALIZE_FULL);
    IF_TESTER RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);
    //-------------------------------
    // RFDIAGDigitizer Class instantiation doesn't work in RF_SYSTEM_RFMUX, so do it here
    //-------------------------------
    if (RFFunctions::pRFDiagDig == NULL)
        RFFunctions::pRFDiagDig = new RFFunctions::RFDIAGDigitizer;

    RFFunctions::Initialize(
        RF_SYSTEM_RFMUX,            // RFSystemS rfSysType:           RF_SYSTEM_DRAGON, RF_SYSTEM_REDDRAGON, RF_SYSTEM_CARDINAL
        RF_INITIALIZE_FULL,         // RFInitializeS initType:        RF_INITIALIZE_FULL, RF_INITIALIZE_PARTIAL
        false,                      // BoolS inCalMode:               True=CalMode, False=VerifyMode
        RF_NOMINAL_CAL_FACTOR_NONE, // RFNominalCalFactorS nomCalFac: RF_NOMINAL_CAL_FACTOR_NONE ...
        1.0,                        // FloatS rfInitDelay:            Delay after RFInitialize
        5.0,                        // FloatS dspTimeOut:             Delay in seconds
        false,                      // BoolS resumeCal:               True=resume current cal, False=start new cal
        false /* intentionally */,  // BoolS forceFullCal:            True=FullCal, False=IncrementalCal
        UseServiceFFF,              // BoolS useServiceFFF:           True=Use the ServiceFFF, False=Use DefaultFFF plus customerFFFs
        UseDefaultFFF,              // BoolS useDefaultFFF:           True=Use the DefaultFFF only, False=Use DefaultFFF plus customerFFFs
        UseIncrementalFFF,
        DoSerialMeasure, // BoolS doSerialMeasure:         True=Get one pin at a time from the CalObject, False=multiple pins
        ExpandedDatalog, // BoolS expandedDatalog:         True=datalog supporting information, False=do not
        RfmuxTrace,      // BoolS dcvTrace:                True=call trace macros, False= don't call trace macros
        RFDumpTrace,     // BoolS drvTrace:                True=setup driver debug tracing, False=turn off drive debug tracing
        false            // BoolS useAppsDlog:             True=Apps datalogger, False=DCV datalogger
    );
    //---------------
    // Open Loadboard
    //---------------
    if (AutoCalLbStatus != RF_AUTOCAL_OK)
    {
        RFMUX_TRACE("opening Autocal LB", "CALL")
        IF_TESTER AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        RFMUX_TRACE("Autocal LB Status", RFMUXBase::AutoCalLbStatus)
    }
    IF_TESTER if (AutoCalLbStatus != RF_AUTOCAL_OK)
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "Could not open Autocal Load Board", "");

    DoVerifyP1dB();

    TaskIncomplete = false; // reset to false at the end of the task, when the task runs all the way through
    RFMUX_TRACE("TaskIncomplete", TaskIncomplete)
    RFMUX_TRACE("TaskPass", TaskPass)

    RFMUX_TRACE("RFMUXVerifyP1dB::DCVTaskExecute", "EXIT")
    return;
}


void RFMUXVerifyP1dB::buildFreqList(std::vector<double> &freqList, const TestFreqPortStructure &calStruct)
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


void RFMUXVerifyP1dB::buildLevelList(Plottable::LevelList &levelList)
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


void RFMUXVerifyP1dB::readPower(PinML srcPins, FloatM1D& point, const char* pointName, const MeasSetup& ms, double freq, double level)
{
    int numPins(srcPins.GetNumPins());
    FloatM2D timeDomain;
    FloatM2D simData(numPins, ms.samples, 0.0);
    RF.ReadTimeDomain(srcPins, RF_DATA_RAW, timeDomain, simData);
    // OverRange Check
    BoolM1D overrangeM1D;
    BoolM1D simOverrangeM1D(numPins, false);
    RF.ReadDigitizerOverrangeFlag(srcPins, overrangeM1D, simOverrangeM1D);
    if(overrangeM1D.AnyEqual(true) && IS_TESTER) 
        cout << "ReadDigitizerOverrangeFlag returned TRUE" << endl;
    int numSamples = timeDomain.GetSize(1);

    bool doDDC = true;
    if (doDDC) numSamples /= 2;
    long bin = RFS::MATH::Bin(numSamples, ms.converterRate/ms.decimation, doDDC ? ms.basebandFreq : ms.loOffset, 0.0);

    for (int pinIdx=0; pinIdx < numPins; ++pinIdx) {
        double fundamental;
        double linSNR;
        double linUsage;
        double linNoise;
        FloatS1D tDom(timeDomain[SITE_1][pinIdx]);
        if (doDDC) {
            if (0.0 == ms.basebandFreq) {
                FloatM magMean, magMax, magStdDev;
                RFS::MATH::CplxStatsMag(timeDomain[pinIdx], UTL_VOID, magMean, UTL_VOID, magMax, UTL_VOID, magStdDev);
                RFMUX_TRACE_COUT << srcPins[pinIdx].GetName() << "  magMax:  " << magMax << "  magStdDev: " << magStdDev << endl;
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
                if (RFMUXBase::RfmuxTrace && pointName) {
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

        if (RFMUXBase::RfmuxTrace && pointName) {
            FloatM1D simData(numPins);
            FloatM calfRF(0);
            RF.ReadCalFactorsRF(srcPins[pinIdx], calfRF);
            double calibrated(point[SITE_1][pinIdx] + 10 + calfRF[SITE_1]);
            cout << srcPins[pinIdx] << " " << std::fixed << std::setprecision(3) << std::setw(8) << freq*1e-6 << "MHz " << std::setw(6) << std::setprecision(2) << level << "dBm " << pointName << ": Value " << std::setw(6) << std::setprecision(2) << point[pinIdx] << " dB  SNR " << std::setw(6) << 20*log10(linSNR) << " dB  Usage " << std::setw(6) << 20*log10(linUsage) << "  Calibrated " << std::setw(6) << calibrated << "\n";
        }
    }
}


FloatM1D RFMUXVerifyP1dB::makeCompressionMeasurement(const PinML& msrPins, const PinML& srcPins, const std::set<RF_GENERATOR>& gens, const MeasSetup& ms, double freq, double level)
{
    // Read current generator level
    static StringS srcPow(":POW?");
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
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
        RFMUX_TRACE_COUT << "Generator[" << gen << "] starting level " << std::fixed << std::setprecision(2) << std::setw(7) << genLevels[idx] << " dBm\n";
        idx++;
    }
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);

    // Measure 4 points to determine 2 lines, AB and CD.  The upper
    // line (AB) is assumed to be compressed while the lower line is not.
    // Use attenuation as far back in chain as possible to pick up
    // as many sources of compression as possible.
    TIME.Wait(SourceDelay);

    RF.StartMeasure(msrPins);
    int numPins(msrPins.GetNumPins());
    FloatM1D pointA(numPins), pointB(numPins), pointC(numPins), pointD(numPins);
    readPower(msrPins, pointA, "point A", ms, freq, level);

    char buff[100];
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);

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

    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
    TIME.Wait(SourceDelay);
    RF.StartMeasure(msrPins);
    readPower(msrPins, pointC, "point C", ms, freq, level);
    // Switch in another ~10dB worth of attenuation to draw the other end of the line
    // Assume if system has only one generator we won't try to parallelize pins across bricks
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    for (int pinIdx = 0; pinIdx < numPins; ++pinIdx) {
        RF_BRICK brick = RFDIAG.GetBrick(srcPins[pinIdx]);
        RF_MODULE mod = RFDIAG.GetMuxModule(srcPins[pinIdx]);
        RFDIAG.SetMuxInputDSA(brick, mod, RF_MUX_INPUT_A, 10.0/*DSA*/);
    }
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
    TIME.Wait(SourceDelay);
    RF.StartMeasure(msrPins);
    readPower(msrPins, pointD, "point D", ms, freq, level);
    // Switch original ~10dB worth of attenuation back in to draw the upper line
    idx = 0;
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    for (RF_GENERATOR gen : gens) {
        snprintf(buff, sizeof(buff), ":POW %.2f;*OPC?", genLevels[idx++]);
        StringS sss(buff);
        RFDIAG.SendGeneratorCommand(gen, sss);
    }
    for (RF_GENERATOR gen : gens)
        StringS one = RFDIAG.ReadGeneratorResponse(gen);

    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
    TIME.Wait(SourceDelay);
    RF.StartMeasure(msrPins);
    RF.ReadPower(msrPins, pointB, UTL_VOID);
    readPower(msrPins, pointB, "point B", ms, freq, level);

    // Turn ALC back On
    static StringS srcAlcOn(":POW:ALC ON");
    for (RF_GENERATOR gen : gens)
        RFDIAG.SendGeneratorCommand(gen, srcAlcOn);

    FloatM1D predictedA(pointC - pointD + pointB);
    FloatM1D compression(predictedA - pointA);

    RFMUX_TRACE_COUT << "Points A, B, C, D: ( " << std::setprecision(2) << std::fixed << pointA << " " << pointB << " " << pointC << " " << pointD << " ) A-B = " << pointA - pointB << "  C-D = " << pointC - pointD << " Predicted A " << pointB + pointC - pointD << "  Compression " << compression << "dB\n";

    return compression;
}


void RFMUXVerifyP1dB::DoVerifyP1dB()
{
    RFMUX_TRACE("RFMUXVerifyP1dB::DoVerifyP1dB", "ENTER");

    //-----------------
    // GET PORT LIST
    //-----------------
    RFMUX::RFMUX_CAL_OBJECT *pRFMUXCalObj = (RFMUX::RFMUX_CAL_OBJECT *)RFDIAG.GetCalObject(RF_SYSTEM_RFMUX);
    pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

    RFCalPortFreqList *pCalList = pRFMUXCalObj->GetPortList(RF_SOURCE_CW, RF_AUTOCAL_THRU, FREQUENCIES_ONLY, &(RFMUXFunctions::MapFFFRemoveNonRFMUXPorts));
    UnsignedS numPinSets = pCalList->size();
    if (numPinSets < 1)
        cout << "VerifyP1dB Port List Has No Ports" << endl;

    std::vector<RFResourceModeS> rfMUXsrcModes;
    if (!SelectedSourceMode || SelectedSourceMode == 1)
        rfMUXsrcModes.push_back(RF_GEN_SPLIT);
    if (!SelectedSourceMode || SelectedSourceMode == 2)
        rfMUXsrcModes.push_back(RF_PORTEXP_GEN_SPLIT);
    if (!rfMUXsrcModes.size())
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
        // TODO: fix for parallel calibration
        IntS Port1NumI = IntS(GetChanFromPinM(srcPins[0]));
        if (!RFMUXBase::isPortSelected(Port1NumI))
        {
            cout << "Source port " << Port1NumI << " not selected, skipping." << endl;
            continue;
        }

        
        for (RFResourceModeS rfMUXsrcMode : rfMUXsrcModes)
        {

            StringS theSetup("loopbackSetup");
            RF.DefineSetup(theSetup, srcPins, RF_SOURCE_CW, rfMUXsrcMode);
            RF.DefineSetup(theSetup, msrPins, RF_MEASURE);
            RF.ResolveSetup(theSetup);

            // Assume dual brick --> may be two active generators for 4 pins (one per 50Ohm load)
            RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
            PinML rdPins;
            for (int pinIdx = 0; pinIdx < numPins; ++pinIdx)
                rdPins += RFMUXBase::MapPMEpinToRDrefPinXseries(srcPins[pinIdx]);
            RFGeneratorM1D gens1(RFDIAG.GetGeneratorID(rdPins, RF_TONE_1));
            RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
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
                COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "RFMUXVerifyP1dB: Frequency List is Empty", "");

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


            RF.SetDigitizer(msrPins, ms.converterRate, ms.decimation, ms.samples, 900_MHz, RF_HIGH_PRECISION, utps, RF_AVERAGE_UTP, 1u/*loops*/, ms.doDDC ? ms.loOffset : 0.0, RF_IF_FREQUENCY, ms.basebandFreq, false, false);
            RF.SetMeasureUser(msrPins, RF_SCALAR, FloatM1D(numPins, +23_dBm), FloatM1D(numPins, freqList[0]), FloatM1D(numPins, ms.loOffset), RF_FILTER_LOW_PASS, FloatM1D(numPins, ms.ifFilterFreq), FloatM1D(numPins, ms.diplexerFreq), RF_PERFORMANCE_HIGH_LINEARITY);

            IF_TESTER RF.ConnectAutoCalLoadBoard(srcPins, msrPins, RF_AUTOCAL_THRU_10DB);
            TIME.Wait(ALBConnectDelay);

            Plottable::LevelList levelList;
            buildLevelList(levelList);

            for (double freq : freqList)
            {
                // Values from "RedDragon wPORTEXP p1dB- Specification-Rev0.00.docx"
                double maxSrcLevelForFreq(freq >= 6e9 ? 4 : freq < 4e9 ? 6 : 5);
                if (rfMUXsrcMode == RF_PORTEXP_GEN_SPLIT)
                    maxSrcLevelForFreq = (freq >= 6e9 ? 6 : freq < 4e9 ? 10 : 9);
                                                    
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
                RF.SetDigitizer(msrPins, ms.converterRate, ms.decimation, ms.samples, 900_MHz, RF_HIGH_PRECISION, utps, RF_AVERAGE_UTP, 1u/*loops*/, ms.doDDC ? ms.loOffset : 0.0, RF_IF_FREQUENCY, ms.basebandFreq, false, false);
                RF.SetMeasureUser(msrPins, RF_SCALAR, msrLvlM1D, freqM1D, FloatM1D(numPins, ms.loOffset), RF_FILTER_LOW_PASS, FloatM1D(numPins, ms.ifFilterFreq), FloatM1D(numPins, ms.diplexerFreq), RF_PERFORMANCE_HIGH_LINEARITY);

                for (RFPerformanceS perf : perfs)
                {

                    for (TypedLevel tLevel : levelList.typedLevels)
                    {
                        double level = tLevel.level;
                        if (level > maxSrcLevelForFreq)
                            continue;

                        RF.SetSource(srcPins, level, freq, perf);
                        RF.Prepare();

                        FloatM1D compression = makeCompressionMeasurement(msrPins, srcPins, gens, ms, freq, level);

                        unsigned testId = (int)(freq*1e-6) + 10000 * (perf + 5*(rfMUXsrcMode == RF_GEN_SPLIT)) + 100000 * (int)(level*10+0.5 + 1200/*-120dBm min*/);
                        const char* pathName(rfMUXsrcMode == RF_GEN_SPLIT ? "MUX  " : "SPLIT");
                        const char* perfName(perf == RF_PERFORMANCE_HIGH_LINEARITY ? "LIN" : "SNR");
                        char buff[100];
                        sprintf(buff, "RFMuxP1dBVrf: %s %s Compression %4.0fMHz %7.2fdBm", pathName, perfName, freq*1e-6, level);
                        // Datalog the results
                        for (int pinIdx = 0; pinIdx < numPins; ++pinIdx)
                        {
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
                        }
                    }
                }
            }
        }
    }

    RFMUX_TRACE("RFMUXVerifyP1dB::DoVerifyP1dB", "EXIT");
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RFMUXVerifyP1dB::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    RFMUX_TRACE("RFMUXVerifyP1dB::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    RFMUX_TRACE("RFMUXVerifyP1dB::TaskCleanup", "EXIT")
}

void RFMUXVerifyP1dB::UpdateCharParams() // Used to update Char parameters
{
        RFMUX_TRACE("RFMUXVerifyP1dB::UpdateCharParams", "ENTER")

        // This function is called when the characterization parameters are
        // modified and should be used to validate the input values for the
        // characterization parameters.

        RFMUX_TRACE("RFMUXVerifyP1dB::UpdateCharParams", "EXIT")
}

UDSTASK_CLASS(RFMUXVerifyP1dB)
