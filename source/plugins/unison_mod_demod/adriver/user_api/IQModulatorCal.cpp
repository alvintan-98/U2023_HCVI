///////////////////////////////////////////////////////////////////
// Name:          IQModulatorCal.cpp
// Purpose:       I/Q Modulator optimization DSP library
// Author:        Bill Corley
// Copyright:     (c) LTXC 2013
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Oct30, 2013    Created
//
///////////////////////////////////////////////////////////////////
//$Header: /u/wcorley/Modulation/IQModulatorCal/RCS/IQModulatorCal.cpp,v 1.7
// 2014/10/29 18:17:31 wcorley Exp wcorley $
//$RCSfile: IQModulatorCal.cpp,v $
//$Log: IQModulatorCal.cpp,v $
// Revision 1.7  2014/10/29 18:17:31  wcorley
// Single port cal working, procedures for calfile generation, waveform
// correctinon and combo defined
// hummingbird detection added
// calfile e[3~generated according to rf freaq filter freq rf and awg cal dates
//
// Revision 1.6  2014/09/30 15:39:55  wcorley
// Digitizer frequency changes to accomodate hummingbird when present DIGHSB
// 102.4MHz, Hummingbird 204.8MHz.
//
// Revision 1.5  2014/08/14 18:21:27  wcorley
// Revisions for Upsample and Downsample by one error, RF.TriggerDisconnect
// function
//
// Revision 1.4  2014/08/12 19:26:47  wcorley
// Removed debug printf statements
//
// Revision 1.3  2014/08/12 14:05:02  wcorley
// Finished for first customer.  Linear interpolation replaces spline .
// Multisite debugged.
//
// Revision 1.2  2014/08/07 19:39:11  wcorley
// Fixed include ModDemod.h problem, speedup in progress
//
// Revision 1.1  2014/08/06 18:25:33  wcorley
// Initial revision
//
///////////////////////////////////////////////////////////////////

#include "UTL_IQModulatorCal.h"
#include "UTL_IQModulatorCalData.h"
#include "UTL_ModDemod.h"

#include <complex>


namespace UTL {
    namespace APPS {
        namespace MDIQCALIBRATION {

BoolS  m_useSplitMode = false;
FloatM m_timeSkewPs;
FloatM m_phaseSkewDeg;
FloatM m_ampDb;

// IQModulatorCal IQC;

IQModulatorCal::IQModulatorCal()
{
    IntS i = 1;

    InitData();
    // m_Mode =IQ_CAL_RUN_DEFERRED;  // IQ_CAL_RUN_IMMEDIATE_AS_REQUIRED;
    m_runCalImmediate = false;
}
IQModulatorCal::~IQModulatorCal() {}

IntS IQModulatorCal::ReSample(const IntS &upSample, const IntS &downSample, const FloatS1D &inAry, FloatS1D &outAry)
{
    FloatS1D bigAry;
    if (upSample > 1)
        bigAry = MATH.UpSample(inAry, upSample, UP_SAMPLE_IDEAL);
    else
        bigAry = inAry;

    if (downSample > 1)
        outAry = MATH.Decimate(bigAry, downSample);
    else
        outAry = bigAry;

    IntS outSz = outAry.GetSize(0);
    return (outSz);
}

IntS IQModulatorCal::ReSampleM(const IntS &upSample, const IntS &downSample, const FloatM1D &inAry, FloatM1D &outAry)
{
    FloatM1D bigAry;
    if (upSample > 1)
        bigAry = MATH.UpSample(inAry, upSample, UP_SAMPLE_IDEAL);
    else
        bigAry = inAry;

    if (downSample > 1)
        outAry = MATH.Decimate(bigAry, downSample);
    else
        outAry = bigAry;

    IntS outSz = outAry.GetSize(0);
    return (outSz);
}

IntS IQModulatorCal::GenerateIqCalfactors(const PinM &srcPort, FloatS &awgFilterFreq, FloatS &rfFreq)
{
    FloatS1D  deskewCalfactorA(24);
    UnsignedS uTime = time(NULL);
    UnsignedS awgCalDate;
    UnsignedS rfCalDate;
    UnsignedS iqCalDate = 0;
    StringS1D awgChanName(4);
    UnsignedM genNums;
    PinM      awgPins;
    PinM      digPins;
    FloatM1D  iQCorrectionSaved;
    FloatM1D  groupDelayCartesian;
    int       chirpIndex;
    IntS      intFreq;
    BoolS     runCal = false;
    intFreq          = int(rfFreq * 1.0e-6);
    if (awgFilterFreq > 50.0e6)
        chirpIndex = IQC_100MHZ_AWG_FILTER;
    else if (awgFilterFreq > 10.0e6)
        chirpIndex = IQC_50MHZ_AWG_FILTER;
    else
        chirpIndex = IQC_50MHZ_AWG_FILTER;
    IntS j  = 0;
    genNums = GetGenNums(srcPort);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        if (genNums[*si] < 3)
        {
            RF.GetDSPLoopbackPins(srcPort, RF_MODULATION_Q, RF_TONE_1, awgPins, digPins);
        }
        else
        {
            RF.GetDSPLoopbackPins(srcPort, RF_MODULATION_Q, RF_TONE_2, awgPins, digPins);
        }
        awgChanName[j]  = awgPins.GetChannelName(*si);
        awgCalDate      = GetAwghsbCalDate(awgChanName[j]);
        rfCalDate       = GetDragonRfCalDate();
        StringS calPath = "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/iqModCalfacs_" +
                          CONV.IntToString(intFreq) + "_" + awgChanName[j] + "_" + CONV.UnsignedToString(genNums[*si]) +
                          "_" + CONV.IntToString(chirpIndex);
        if (IO.Exist(calPath))
        {
            IntS file1 = IO.Open(calPath, "r");
            IO.Scan(file1, "%u", iqCalDate);
            IO.Close(file1);
            if (iqCalDate < awgCalDate || iqCalDate < rfCalDate)
                runCal = true;
        }
        else
            runCal = true;
        ++j;
    }
    if (runCal)
        CorrectSystemIqError1P(srcPort, srcPort, rfFreq, chirpIndex, iQCorrectionSaved, groupDelayCartesian);

    TIME.Wait(0.001);
    return (0);
}
IntS IQModulatorCal::CalibrateIqWaveforms(const PinM &srcPort, FloatM1D &iInAry, FloatM1D &qInAry, FloatM1D &iOut,
                                          FloatM1D &qOut, FloatS &clockRate, FloatS &maxFrequency,
                                          FloatS &awgFilterFreq, FloatS &rfFreq)
{

    UnsignedS uTime = time(NULL);
    UnsignedS awgCalDate;
    UnsignedS rfCalDate;
    UnsignedS iqCalDate = 0;
    StringS1D awgChanName(4);
    PinM      awgPins;
    PinM      digPins;
    FloatM1D  iQCorrectionSaved;
    FloatM1D  groupDelayCartesian;
    int       chirpIndex;
    IntS      intFreq;
    BoolS     runCal = false;
    intFreq          = int(rfFreq * 1.0e-6);

    if (awgFilterFreq > 50.0e6)
        chirpIndex = IQC_100MHZ_AWG_FILTER;
    else if (awgFilterFreq > 10.0e6)
        chirpIndex = IQC_50MHZ_AWG_FILTER;
    else
        chirpIndex = IQC_50MHZ_AWG_FILTER;
    IntS j = 0;

    //    RF.GetDSPLoopbackPins 	(	srcPort , RF_MODULATION_Q ,
    //    RF_TONE_1,awgPins,digPins);
    UnsignedM genNums = GetGenNums(srcPort);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        if (genNums[*si] < 3)
        {
            RF.GetDSPLoopbackPins(srcPort, RF_MODULATION_Q, RF_TONE_1, awgPins, digPins);
        }
        else
        {
            RF.GetDSPLoopbackPins(srcPort, RF_MODULATION_Q, RF_TONE_2, awgPins, digPins);
        }

        awgChanName[j] = awgPins.GetChannelName(*si);
        awgCalDate     = GetAwghsbCalDate(awgChanName[j]);

        rfCalDate       = GetDragonRfCalDate();
        StringS calPath = "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/iqModCalfacs_" +
                          CONV.IntToString(intFreq) + "_" + awgChanName[j] + "_" + CONV.UnsignedToString(genNums[*si]) +
                          "_" + CONV.IntToString(chirpIndex);
        if (IO.Exist(calPath))
        {
            IntS file1 = IO.Open(calPath, "r");
            IO.Scan(file1, "%u", iqCalDate);
            IO.Close(file1);
            if (iqCalDate < awgCalDate || iqCalDate < rfCalDate)
                runCal = true;
        }
        else
            runCal = true;
        ++j;
    }
    // runCal = true;
    if (runCal)
    {

        if (m_runCalImmediate)
        {

            //            printf("Running IQ Calibration ");
            //            rfFreq.Print();
            double filter = 50e6;
            if (chirpIndex != IQC_50MHZ_AWG_FILTER)
                filter = 100e6;
            printf("Calibrating IQ Modulator at %f on Pin %s using filter %f\n", rfFreq.GetScalarValue(),
                   static_cast<std::string>(srcPort.GetText()).c_str(), filter);

            // StringS setup = RF.GetCurrentSetup(RF_SETUP_SRC);
            CorrectSystemIqError1P(srcPort, srcPort, rfFreq, chirpIndex, iQCorrectionSaved, groupDelayCartesian);
            // RF.SelectSetup(setup);
        }
        else
        {
            fprintf(stderr,
                    "IQModulatorCal::Warning -> Calfile not found for "
                    "Frequency:    %f \n",
                    rfFreq.GetScalarValue());
            fprintf(stderr, "   Source EVM performance may be degraded.\n");
            fprintf(stderr, "   Please re-run IQModulator calibration by executing "
                            "the RunCalibration() method of the cal object\n");
            fprintf(stderr, "   Or set the calibration mode to IMMEDIATE with the "
                            "SetIqCalibrationRunMode API. \n");
        }
    }
    // maxFrequency.Print();
    BuildCalibratedIandQ(srcPort, iInAry, qInAry, iOut, qOut, clockRate, maxFrequency, awgFilterFreq, rfFreq);
    TIME.Wait(0.001);
    return (0);
}
IntS IQModulatorCal::CorrectSystemIqError1P(const PinM &srcPort, const PinM &msrPort, const FloatS rfFreq,
                                            int chirpIndex, FloatM1D &iQCorrectionSaved, FloatM1D &groupDelayCartesian)
{
    int srcSz;
    int msrSz;

    InitData();

    FloatS sff         = FloatS(chirpData[chirpIndex].srcFourierFreq);
    FloatS mff         = FloatS(chirpData[chirpIndex].msrFourierFreq);
    IntS   minBin      = IntS(chirpData[chirpIndex].minBin);
    IntS   maxBin      = IntS(chirpData[chirpIndex].maxBin);
    IntS   co          = IntS(chirpData[chirpIndex].carrierOffsetBin);
    IntS   bs          = IntS(chirpData[chirpIndex].binSpacing);
    IntS   bsc         = IntS(chirpData[chirpIndex].binSpacingCplx);
    FloatS df          = FloatS(chirpData[chirpIndex].digitizerFreq);
    FloatS sf          = FloatS(chirpData[chirpIndex].sourceFreq);
    srcSz              = (chirpData[chirpIndex].srcSz);
    msrSz              = (chirpData[chirpIndex].msrSz);
    FloatM as          = (chirpData[chirpIndex].angleScalar);
    IntS   mbo         = IntS(chirpData[chirpIndex].msrBinOffset);
    IntS   mbs         = IntS(chirpData[chirpIndex].msrBinSpacing);
    FloatS moFreq      = FloatS(chirpData[chirpIndex].msrOffsetFreq);
    FloatS srcFiltFreq = FloatS(chirpData[chirpIndex].srcFilterFreq);

    int       i;
    int       j;
    IntS      k              = 0;
    IntS      l              = 0;
    IntS      s              = 0;
    float     angle          = 0.0;
    float     angleIncrement = 360.0 / 7.0;
    BoolS     upperSideband  = true;
    FloatM1D  iChirpAry;
    FloatM1D  qChirpAry;
    FloatM1D  freqAry;
    FloatM1D  iFreqAry;
    FloatM1D  qFreqAry;
    FloatM1D  complexRf;
    FloatM1D  cplxSrcErr;
    FloatM1D  cplxSrcErrAcc;
    FloatM1D  cplxFreqRef;
    FloatM1D  cplxFreqData;
    FloatM1D  phaseLine;
    FloatM1D  phaseRef;
    FloatM1D  correctionAcc;
    FloatM1D  correctionFinal;
    FloatM1D  groupDelaySaved;
    StringS   IDString      = "iqCalWfm";
    FloatS    srcLevel      = 0.0;
    FloatS    srcOffsetFreq = 0.0;
    FloatS    peakToAvg     = 0.0;
    UnsignedS averages      = 256;
    FloatS    bbFilterFreq  = 99e6;
    FloatM1D  capAry(msrSz);
    FloatM1D  groupDelay;
    PinM      awgPins;
    PinM      digPins;
    //    FloatM1D groupDelayCartesian;
    complexRf.Resize(2 * msrSz);
    cplxFreqData.Resize(2 * (2 * maxBin + 1));
    cplxFreqRef.Resize(2 * (2 * maxBin + 1));
    cplxSrcErr.Resize(2 * (2 * maxBin + 1));
    cplxSrcErrAcc.Resize(2 * (2 * maxBin + 1));
    phaseLine.Resize(2 * maxBin + 1);
    correctionAcc.Resize(2 * (2 * maxBin + 1));
    correctionFinal.Resize(2 * maxBin + 1);
    groupDelaySaved.Resize(2 * maxBin + 1);
    iChirpAry.Resize(srcSz, SV_CONTENT_LOSE);
    qChirpAry.Resize(srcSz, SV_CONTENT_LOSE);
    iFreqAry.Resize(srcSz, SV_CONTENT_LOSE);
    qFreqAry.Resize(srcSz, SV_CONTENT_LOSE);
    iQCorrectionSaved.Resize(2 * maxBin + 1);
    groupDelay.Resize(2 * (2 * maxBin + 1));
    groupDelayCartesian.Resize(2 * (2 * maxBin + 1));

    iChirpAry = 0.5;
    qChirpAry = 0.5;
    //    RF.Initialize(RF_INITIALIZE_FULL);

    m_HardwareAccess.SourceWaveform(srcPort, "ChirpWave", rfFreq, srcLevel - 12.0, iChirpAry, qChirpAry, sf,
                                    bbFilterFreq, true);
    RF.DisconnectTrigger(srcPort, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
    printf("          0****************100%%\n");
    printf("Progress: ");
    //    CorrectSystemGroupDelay  ( srcPort , msrPort , rfFreq , chirpIndex ,
    //    groupDelay , groupDelayCartesian );
    CorrectSystemGroupDelay1P(srcPort, srcPort, rfFreq, chirpIndex, groupDelay, groupDelayCartesian);
    correctionFinal = 0.0;
    correctionAcc   = 0.0;
    for (angle = 0.0; angle < 359.0; angle += angleIncrement)
    {
        printf(".");
        for (k = 0; k < 12; ++k)
        {
            s = MakeChirpScaled(iChirpAry, qChirpAry, freqAry, FloatS(angle), chirpIndex, BoolS(true), BoolS(false),
                                BoolS(true), minBin, maxBin);
            // IQM_MakeReferenceAry ( freqAry , refAry );
            BuildIqErrorArray(k, chirpIndex, iChirpAry, qChirpAry, iFreqAry, qFreqAry, cplxSrcErr, cplxSrcErrAcc);
            // IQC_MakeReferenceAry ( freqAry , refAry )
            complexRf     = 0.0;
            i             = 0;
            srcOffsetFreq = 0.0; // 1.0 * double ( i ) * TONE_SPACING
            if (angle == 0.0 && k == 0)
            {
                RF.DefineSetup("IQ", srcPort, RF_SOURCE_MOD, RF_GEN_PER_PORT);
                RF.DefineSetup("IQ", msrPort, RF_MEASURE);
                RF.ResolveSetup("IQ");
                RF.SelectSetup("IQ");
            }
            RF.DefineWaveform(IDString, srcPort, sf, srcFiltFreq, RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);
            RF.LoadWaveform(IDString, iChirpAry, qChirpAry, RF_TONE_1);
            RF.SelectSetup("IQ");
            RF.EnableModulation(srcPort);
            RF.SetSource(srcPort, srcLevel + 3.0, rfFreq, RF_PERFORMANCE_HIGH_SNR);
            RF.ConnectAWG(srcPort, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetMeasureUser(msrPort, RF_INCIDENT, srcLevel, rfFreq, -moFreq, RF_FILTER_LOW_PASS, bbFilterFreq,
                              bbFilterFreq, RF_PERFORMANCE_HIGH_SNR);
            RF.SetDigitizer(msrPort, df, IntS(msrSz), df, RF_HIGH_PRECISION, averages, RF_AVERAGE_UTP, 1, false);
            RF.SelectWaveform(IDString, srcPort, RF_MODULATION_I_Q, RF_TONE_1);
            RF.Prepare();
            PinM awgPins;
            PinM digPins;
            RF.GetDSPLoopbackPins(srcPort, RF_MODULATION_Q, RF_TONE_1, awgPins, digPins);
            UnsignedM genNums;
            genNums = GetGenNums(srcPort);
            RF.StartAWG(srcPort, RF_MODULATION_I_Q, RF_TONE_1);

            if (k < 1)
                TIME.Wait(20e-3); // first measure
            TIME.Wait(2e-3);

            RF.StartMeasure(msrPort);

            RF.SetTimeout((msrSz / df) * averages * 1.5);
            RF.Wait(msrPort);

            RF.ReadTimeDomain(msrPort, RF_DATA_RAW, capAry, UTL_VOID);

            //             capAry = m_HardwareAccess.GetMeasureTimeDomain ( BoolS (
            //             false ) );
            //            VSA.RfCapture( IDString + "J" , msrPort , srcLevel , rfFreq
            //            , df , UnsignedS ( msrSz ) , averages , -moFreq , FloatS (
            //            0.0 ) , bbFilterFreq , bbFilterFreq , capAry );
            VP.Pick(capAry, 0, 1, complexRf, 0, 2, msrSz);
            complexRf = MATH.ComplexFFT(complexRf);
            MakeIqErrorArray(upperSideband, chirpIndex, freqAry, cplxFreqRef, cplxFreqData, cplxSrcErr, complexRf,
                             phaseLine, groupDelayCartesian);
            cplxSrcErr.Slice(int(maxBin * 2), int(maxBin * 2 + 1)) = 0.0;
        }
        correctionAcc += cplxSrcErrAcc;
        //       printf ( " %f " , angle );
    }
    upperSideband   = false;
    correctionFinal = correctionAcc * angleIncrement / 360.0;
    //    groupDelaySaved = phaseLineFinal;
    correctionAcc = 0.0;

    for (angle = 0.0; angle < 359.0; angle += angleIncrement)
    {
        printf(".");
        for (k = 0; k < 12; ++k)
        {
            s = MakeChirpScaled(iChirpAry, qChirpAry, freqAry, FloatS(angle), chirpIndex, BoolS(false), BoolS(true),
                                BoolS(true), minBin, maxBin);
            // IQM_MakeReferenceAry ( freqAry , refAry );
            BuildIqErrorArray(k, chirpIndex, iChirpAry, qChirpAry, iFreqAry, qFreqAry, cplxSrcErr, cplxSrcErrAcc);
            // IQC_MakeReferenceAry ( freqAry , refAry )
            complexRf     = 0.0;
            i             = 0;
            srcOffsetFreq = 0.0; // 1.0 * double ( i ) * TONE_SPACING
            if (angle == 0.0 && k == 0)
            {
                RF.DefineSetup("IQ", srcPort, RF_SOURCE_MOD, RF_GEN_PER_PORT);
                RF.DefineSetup("IQ", msrPort, RF_MEASURE);
                RF.ResolveSetup("IQ");
                RF.SelectSetup("IQ");
            }
            RF.DefineWaveform(IDString, srcPort, sf, srcFiltFreq, RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);
            RF.LoadWaveform(IDString, iChirpAry, qChirpAry, RF_TONE_1);
            RF.SelectSetup("IQ");
            RF.EnableModulation(srcPort);
            RF.SetSource(srcPort, srcLevel + 3.0, rfFreq, RF_PERFORMANCE_HIGH_SNR);
            RF.ConnectAWG(srcPort, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetMeasureUser(msrPort, RF_INCIDENT, srcLevel, rfFreq, -moFreq, RF_FILTER_LOW_PASS, bbFilterFreq,
                              bbFilterFreq, RF_PERFORMANCE_HIGH_SNR);
            RF.SetDigitizer(msrPort, df, IntS(msrSz), df, RF_HIGH_PRECISION, averages, RF_AVERAGE_UTP, 1, false);
            RF.SelectWaveform(IDString, srcPort, RF_MODULATION_I_Q, RF_TONE_1);
            RF.Prepare();
            RF.StartAWG(srcPort, RF_MODULATION_I_Q, RF_TONE_1);
            if (k < 1)
                TIME.Wait(20e-3); // first measure
            TIME.Wait(2e-3);

            RF.StartMeasure(msrPort);

            RF.SetTimeout((msrSz / df) * averages * 1.5);
            RF.Wait(msrPort);

            RF.ReadTimeDomain(msrPort, RF_DATA_RAW, capAry, UTL_VOID);
            //             capAry = m_HardwareAccess.GetMeasureTimeDomain ( BoolS (
            //             false ) );
            //            VSA.RfCapture( IDString + "J" , msrPort , srcLevel , rfFreq
            //            , df , UnsignedS ( msrSz ) , averages , -moFreq , FloatS (
            //            0.0 ) , bbFilterFreq , bbFilterFreq , capAry );
            VP.Pick(capAry, 0, 1, complexRf, 0, 2, msrSz);
            complexRf = MATH.ComplexFFT(complexRf);
            MakeIqErrorArray(upperSideband, chirpIndex, freqAry, cplxFreqRef, cplxFreqData, cplxSrcErr, complexRf,
                             phaseLine, groupDelayCartesian);
            cplxSrcErr.Slice(int(maxBin * 2), int(maxBin * 2 + 1)) = 0.0;
        }
        correctionAcc += cplxSrcErrAcc;
        //       printf ( " %f " , angle );
    }

    printf("DONE!\n");
    correctionFinal.Slice(0, maxBin * 2) = correctionAcc.Slice(0, maxBin * 2) * angleIncrement / 360.0;
    //   correctionFinal.Slice ( (int)maxBin * 2 , (int)maxBin * 4 ) =
    //   correctionAcc.Slice ( (int)maxBin * 2 , (int)maxBin * 4 ) *
    //   angleIncrement / 360.0;
    iQCorrectionSaved = correctionFinal;
    IntS intFreq;
    intFreq = int(rfFreq * 1.0e-6);
    IntS intFilt;
    intFilt = int(srcFiltFreq * 1.0e-6);

    UnsignedM genNums = GetGenNums(srcPort);

    RF.GetDSPLoopbackPins(srcPort, RF_MODULATION_Q, RF_TONE_1, awgPins, digPins);

    UnsignedS uTime = time(NULL);
    UnsignedS awgCalDate;
    UnsignedS rfCalDate;
    FloatS    x;
    StringS1D awgChanName(4);
    j          = 0;
    IntS uDate = time(NULL);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        if (genNums[*si] < 3)
        {
            RF.GetDSPLoopbackPins(srcPort, RF_MODULATION_Q, RF_TONE_1, awgPins, digPins);
        }
        else
        {
            RF.GetDSPLoopbackPins(srcPort, RF_MODULATION_Q, RF_TONE_2, awgPins, digPins);
        }
        awgChanName[j]  = awgPins.GetChannelName(*si);
        awgCalDate      = GetAwghsbCalDate(awgChanName[j]);
        rfCalDate       = GetDragonRfCalDate();
        StringS calPath = "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/iqModCalfacs_" +
                          CONV.IntToString(intFreq) + "_" + awgChanName[j] + "_" + CONV.UnsignedToString(genNums[*si]) +
                          "_" + CONV.IntToString(chirpIndex);
        IntS file1 = IO.Open(calPath, "w");
        IO.Print(file1, "%d \n", uDate);
        IO.Print(file1, "%f12 \n", sff);
        IO.Print(file1, "%d \n", maxBin);
        for (i = 0; i < 4 * maxBin + 2; ++i)
        {
            x = iQCorrectionSaved[*si][i];
            IO.Print(file1, "%f12 \n", x);
        }
        IO.Close(file1);
        ++j;
    }

    return (0);
}

IntS IQModulatorCal::CorrectSystemIqError(const PinM &srcPort, const PinM &msrPort, const FloatS rfFreq, int chirpIndex,
                                          FloatM1D &iQCorrectionSaved, FloatM1D &groupDelayCartesian)
{
    int srcSz;
    int msrSz;

    InitData();

    FloatS sff         = FloatS(chirpData[chirpIndex].srcFourierFreq);
    FloatS mff         = FloatS(chirpData[chirpIndex].msrFourierFreq);
    IntS   minBin      = IntS(chirpData[chirpIndex].minBin);
    IntS   maxBin      = IntS(chirpData[chirpIndex].maxBin);
    IntS   co          = IntS(chirpData[chirpIndex].carrierOffsetBin);
    IntS   bs          = IntS(chirpData[chirpIndex].binSpacing);
    IntS   bsc         = IntS(chirpData[chirpIndex].binSpacingCplx);
    FloatS df          = FloatS(chirpData[chirpIndex].digitizerFreq);
    FloatS sf          = FloatS(chirpData[chirpIndex].sourceFreq);
    srcSz              = (chirpData[chirpIndex].srcSz);
    msrSz              = (chirpData[chirpIndex].msrSz);
    FloatM as          = (chirpData[chirpIndex].angleScalar);
    IntS   mbo         = IntS(chirpData[chirpIndex].msrBinOffset);
    IntS   mbs         = IntS(chirpData[chirpIndex].msrBinSpacing);
    FloatS moFreq      = FloatS(chirpData[chirpIndex].msrOffsetFreq);
    FloatS srcFiltFreq = FloatS(chirpData[chirpIndex].srcFilterFreq);

    int       i;
    IntS      k              = 0;
    IntS      l              = 0;
    IntS      s              = 0;
    float     angle          = 0.0;
    float     angleIncrement = 360.0 / 7.0;
    BoolS     upperSideband  = true;
    FloatM1D  iChirpAry;
    FloatM1D  qChirpAry;
    FloatM1D  freqAry;
    FloatM1D  iFreqAry;
    FloatM1D  qFreqAry;
    FloatM1D  complexRf;
    FloatM1D  cplxSrcErr;
    FloatM1D  cplxSrcErrAcc;
    FloatM1D  cplxFreqRef;
    FloatM1D  cplxFreqData;
    FloatM1D  phaseLine;
    FloatM1D  phaseRef;
    FloatM1D  correctionAcc;
    FloatM1D  correctionFinal;
    FloatM1D  groupDelaySaved;
    StringS   IDString      = "iqCalWfm";
    FloatS    srcLevel      = 0.0;
    FloatS    srcOffsetFreq = 0.0;
    FloatS    peakToAvg     = 0.0;
    UnsignedS averages      = 256;
    FloatS    bbFilterFreq  = 99e6;
    FloatM1D  capAry;
    FloatM1D  groupDelay;
    //    FloatM1D groupDelayCartesian;
    complexRf.Resize(2 * msrSz);
    cplxFreqData.Resize(2 * (2 * maxBin + 1));
    cplxFreqRef.Resize(2 * (2 * maxBin + 1));
    cplxSrcErr.Resize(2 * (2 * maxBin + 1));
    cplxSrcErrAcc.Resize(2 * (2 * maxBin + 1));
    phaseLine.Resize(2 * maxBin + 1);
    correctionAcc.Resize(2 * (2 * maxBin + 1));
    correctionFinal.Resize(2 * maxBin + 1);
    groupDelaySaved.Resize(2 * maxBin + 1);
    iChirpAry.Resize(srcSz, SV_CONTENT_LOSE);
    qChirpAry.Resize(srcSz, SV_CONTENT_LOSE);
    iFreqAry.Resize(srcSz, SV_CONTENT_LOSE);
    qFreqAry.Resize(srcSz, SV_CONTENT_LOSE);
    iQCorrectionSaved.Resize(2 * maxBin + 1);
    groupDelay.Resize(2 * (2 * maxBin + 1));
    groupDelayCartesian.Resize(2 * (2 * maxBin + 1));

    iChirpAry = 0.5;
    qChirpAry = 0.5;
    RF.Initialize(RF_INITIALIZE_FULL);
    m_HardwareAccess.SourceWaveform(srcPort, "ChirpWave", rfFreq, srcLevel - 6.0, iChirpAry, qChirpAry, sf,
                                    bbFilterFreq, true);
    RF.DisconnectTrigger(srcPort, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);

    CorrectSystemGroupDelay(srcPort, msrPort, rfFreq, chirpIndex, groupDelay, groupDelayCartesian);
    correctionFinal = 0.0;
    correctionAcc   = 0.0;
    for (angle = 0.0; angle < 359.0; angle += angleIncrement)
    {
        for (k = 0; k < 12; ++k)
        {
            s = MakeChirpScaled(iChirpAry, qChirpAry, freqAry, FloatS(angle), chirpIndex, BoolS(true), BoolS(false),
                                BoolS(true), minBin, maxBin);
            // IQM_MakeReferenceAry ( freqAry , refAry );
            BuildIqErrorArray(k, chirpIndex, iChirpAry, qChirpAry, iFreqAry, qFreqAry, cplxSrcErr, cplxSrcErrAcc);
            // IQC_MakeReferenceAry ( freqAry , refAry )
            complexRf     = 0.0;
            i             = 0;
            srcOffsetFreq = 0.0; // 1.0 * double ( i ) * TONE_SPACING
            // fprintf(stdout, "Peak to average = %f\n",
            // (float)PeakToAvg.GetScalarValue());
            //            VSA.SetupModulationWaveform( IDString , srcPort ,
            //            "ChirpWave" , iChirpAry , qChirpAry , sf , RF_SAMPLING_AUTO
            //            , bbFilterFreq , true );
            //            VSA.SourceModulated ( IDString , srcPort , "ChirpWave" ,
            //            srcLevel , rfFreq , sf , bbFilterFreq );
            m_HardwareAccess.SetSourcePowerMode(RF_POWER_PEAK);
            m_HardwareAccess.SourceWaveform(srcPort, "ChirpWave", rfFreq, srcLevel - 6.0, iChirpAry, qChirpAry, sf,
                                            srcFiltFreq, true);
            //            m_HardwareAccess.MeasureSetup ( msrPort , srcLevel , rfFreq
            //            - moFreq , 0.0 , df , UnsignedS ( msrSz ) , averages ,
            //            bbFilterFreq , bbFilterFreq , FloatS ( 0.0 ));
            m_HardwareAccess.Measure(1.0);
            capAry = m_HardwareAccess.GetMeasureTimeDomain(BoolS(false));
            //            VSA.RfCapture( IDString + "J" , msrPort , srcLevel , rfFreq
            //            , df , UnsignedS ( msrSz ) , averages , -moFreq , FloatS (
            //            0.0 ) , bbFilterFreq , bbFilterFreq , capAry );
            VP.Pick(capAry, 0, 1, complexRf, 0, 2, msrSz);
            complexRf = MATH.ComplexFFT(complexRf);
            MakeIqErrorArray(upperSideband, chirpIndex, freqAry, cplxFreqRef, cplxFreqData, cplxSrcErr, complexRf,
                             phaseLine, groupDelayCartesian);
            cplxSrcErr.Slice(int(maxBin * 2), int(maxBin * 2 + 1)) = 0.0;
        }
        correctionAcc += cplxSrcErrAcc;
        //       printf ( " %f " , angle );
    }
    upperSideband   = false;
    correctionFinal = correctionAcc * angleIncrement / 360.0;
    //    groupDelaySaved = phaseLineFinal;
    correctionAcc = 0.0;

    for (angle = 0.0; angle < 359.0; angle += angleIncrement)
    {
        for (k = 0; k < 12; ++k)
        {
            s = MakeChirpScaled(iChirpAry, qChirpAry, freqAry, FloatS(angle), chirpIndex, BoolS(false), BoolS(true),
                                BoolS(true), minBin, maxBin);
            // IQM_MakeReferenceAry ( freqAry , refAry );
            BuildIqErrorArray(k, chirpIndex, iChirpAry, qChirpAry, iFreqAry, qFreqAry, cplxSrcErr, cplxSrcErrAcc);
            // IQC_MakeReferenceAry ( freqAry , refAry )
            complexRf     = 0.0;
            i             = 0;
            srcOffsetFreq = 0.0; // 1.0 * double ( i ) * TONE_SPACING
            // fprintf(stdout, "Peak to average = %f\n",
            // (float)PeakToAvg.GetScalarValue());
            //            VSA.SetupModulationWaveform( IDString , srcPort ,
            //            "ChirpWave" , iChirpAry , qChirpAry , sf , RF_SAMPLING_AUTO
            //            , bbFilterFreq , true );
            //            VSA.SourceModulated ( IDString , srcPort , "ChirpWave" ,
            //            srcLevel , rfFreq , sf , bbFilterFreq );
            m_HardwareAccess.SourceWaveform(srcPort, "ChirpWave", rfFreq, srcLevel - 6.0, iChirpAry, qChirpAry, sf,
                                            srcFiltFreq, true);
            //            m_HardwareAccess.MeasureSetup ( msrPort , srcLevel , rfFreq
            //            - moFreq , 0.0 , df , UnsignedS ( msrSz ) , averages ,
            //            bbFilterFreq , bbFilterFreq , FloatS ( 0.0 ));
            m_HardwareAccess.Measure(1.0);
            capAry = m_HardwareAccess.GetMeasureTimeDomain(BoolS(false));
            //            VSA.RfCapture( IDString + "J" , msrPort , srcLevel , rfFreq
            //            , df , UnsignedS ( msrSz ) , averages , -moFreq , FloatS (
            //            0.0 ) , bbFilterFreq , bbFilterFreq , capAry );
            VP.Pick(capAry, 0, 1, complexRf, 0, 2, msrSz);
            complexRf = MATH.ComplexFFT(complexRf);
            MakeIqErrorArray(upperSideband, chirpIndex, freqAry, cplxFreqRef, cplxFreqData, cplxSrcErr, complexRf,
                             phaseLine, groupDelayCartesian);
            cplxSrcErr.Slice(int(maxBin * 2), int(maxBin * 2 + 1)) = 0.0;
        }
        correctionAcc += cplxSrcErrAcc;
        //       printf ( " %f " , angle );
    }

    correctionFinal.Slice(0, maxBin * 2) = correctionAcc.Slice(0, maxBin * 2) * angleIncrement / 360.0;
    //   correctionFinal.Slice ( (int)maxBin * 2 , (int)maxBin * 4 ) =
    //   correctionAcc.Slice ( (int)maxBin * 2 , (int)maxBin * 4 ) *
    //   angleIncrement / 360.0;
    iQCorrectionSaved = correctionFinal;
    IntS intFreq;
    intFreq = int(rfFreq * 1.0e-6);
    IntS intFilt;
    intFilt         = int(srcFiltFreq * 1.0e-6);
    StringS calPath = "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/iqModCalfacs_" + CONV.IntToString(intFreq) +
                      "_" + CONV.IntToString(intFilt);

    IntS file1 = IO.Open(calPath, "w");
    IO.Print(file1, "%f12 \n", sff);
    IO.Print(file1, "%d \n", maxBin);
    //    FloatS xx;
    //    xx = - sff * maxBin;
    for (i = 0; i < 4 * maxBin + 2; ++i)
    {
        IO.Print(file1, "%f12 \n", iQCorrectionSaved[i]);
        //        IO.Print ( file1 , "%f12 \n" , xx );
        //        if ( ( i & 1 ) == 1 ) xx += sff;
    }
    IO.Close(file1);

    return (0);
}

IntS IQModulatorCal::CorrectSystemO2Errors(const PinM &srcPort, const PinM &msrPort, int chirpIndex,
                                           const FloatS rfFreq, FloatM1D &groupDelayCartesian, FloatS &awgSampRate,
                                           FloatS &digSampRate, FloatS &moFreq, FloatM1D &iAry, FloatM1D &qAry,
                                           FloatS1D &refAry)
{
    int srcSz;
    int msrSz;

    InitData();

    FloatS sff    = FloatS(chirpData[chirpIndex].srcFourierFreq);
    FloatS mff    = FloatS(chirpData[chirpIndex].msrFourierFreq);
    IntS   minBin = IntS(chirpData[chirpIndex].minBin);
    IntS   maxBin = IntS(chirpData[chirpIndex].maxBin);
    IntS   co     = IntS(chirpData[chirpIndex].carrierOffsetBin);
    IntS   bs     = IntS(chirpData[chirpIndex].binSpacing);
    IntS   bsc    = IntS(chirpData[chirpIndex].binSpacingCplx);
    FloatS df     = FloatS(chirpData[chirpIndex].digitizerFreq);
    FloatS sf     = FloatS(chirpData[chirpIndex].sourceFreq);
    srcSz         = (chirpData[chirpIndex].srcSz);
    msrSz         = (chirpData[chirpIndex].msrSz);
    FloatM as     = (chirpData[chirpIndex].angleScalar);
    IntS   mbo    = IntS(chirpData[chirpIndex].msrBinOffset);
    IntS   mbs    = IntS(chirpData[chirpIndex].msrBinSpacing);
    //    FloatS moFreq       = FloatS ( chirpData [ chirpIndex ].msrOffsetFreq );
    FloatS srcFiltFreq = FloatS(chirpData[chirpIndex].srcFilterFreq);

    IntS      k = 0;
    IntS      l = 0;
    IntS      s = 0;
    FloatM1D  freqAry;
    FloatM1D  complexRf;
    FloatM1D  cplxFreqRef;
    FloatM1D  cplxFreqData;
    FloatM1D  cplxFreqError;
    FloatM1D  cplxFreqErrorRef;
    FloatM1D  cplxFreqErrorAcc;
    FloatM1D  phaseLine;
    FloatM1D  phaseRef;
    StringS   IDString     = "iqCalO2";
    FloatS    srcLevel     = 0.0;
    FloatS    peakToAvg    = 0.0;
    UnsignedS averages     = 256;
    FloatS    bbFilterFreq = 99e6;
    FloatM1D  capAry;

    msrSz = refAry.GetSize();
    srcSz = msrSz / 2;
    cplxFreqData.Resize(msrSz);
    cplxFreqError.Resize(msrSz);
    cplxFreqErrorRef.Resize(msrSz);
    cplxFreqErrorAcc.Resize(msrSz);
    cplxFreqRef.Resize(srcSz * 2);
    cplxFreqRef = MATH.ComplexFFT(refAry);
    complexRf.Resize(2 * msrSz);

    cplxFreqErrorRef = 0.0;
    VP.Set(1.0, cplxFreqErrorRef, 2, msrSz / 2);
    cplxFreqErrorAcc = cplxFreqErrorRef;
    for (k = 0; k < 32; ++k)
    {
        // make reference freq domain array
        cplxFreqData = MATH.ComplexMultiply(cplxFreqErrorAcc, cplxFreqRef);
        cplxFreqData = MATH.InverseComplexFFT(cplxFreqData);
        VP.Pick(cplxFreqData, 0, 2, iAry, 0, 1, srcSz);
        VP.Pick(cplxFreqData, 1, 2, qAry, 0, 1, srcSz);

        // IQM_MakeReferenceAry ( freqAry , refAry );

        // fprintf(stdout, "Peak to average = %f\n",
        // (float)PeakToAvg.GetScalarValue());
        //        VSA.SetupModulationWaveform( IDString , srcPort , "ChirpWave" ,
        //        iAry , qAry , awgSampRate , RF_SAMPLING_AUTO , bbFilterFreq , true
        //        );
        //        VSA.SourceModulated ( IDString , srcPort , "ChirpWave" , srcLevel
        //        + peakToAvg , rfFreq , awgSampRate , bbFilterFreq );
        m_HardwareAccess.SourceWaveform(srcPort, "ChirpWave", rfFreq, srcLevel, iAry, qAry, awgSampRate, srcFiltFreq,
                                        true);

        m_HardwareAccess.MeasureSetup(msrPort, srcLevel, rfFreq, -moFreq, digSampRate, UnsignedS(msrSz), averages,
                                      bbFilterFreq, bbFilterFreq, FloatS(0.0));
        m_HardwareAccess.Measure();
        capAry = m_HardwareAccess.GetMeasureTimeDomain(BoolS(false));
        //        VSA.RfCapture( IDString + "J" , msrPort , FloatM ( 0.0 ) , rfFreq
        //        , digSampRate , UnsignedS ( msrSz ) , averages , -moFreq , FloatS
        //        ( 0.0 ) , bbFilterFreq , bbFilterFreq , capAry );
        VP.Set(0.0, complexRf, 1, 2 * msrSz);
        VP.Pick(capAry, 0, 1, complexRf, 0, 2, msrSz);
        complexRf = MATH.ComplexFFT(complexRf);

        cplxFreqData = 0.0;
    }
    return (0);
}
IntS IQModulatorCal::CorrectSystemGroupDelay(const PinM &srcPort, const PinM &msrPort, const FloatS rfFreq,
                                             int chirpIndex, FloatM1D &groupDelaySaved, FloatM1D &groupDelayCartesian)
{

    //  printf("Trace->CorrectSystemgroupDelay\n");
    //  printf("Chirp Index = %i\n", chirpIndex);

    int srcSz;
    int msrSz;

    InitData();
    FloatS sff         = FloatS(chirpData[chirpIndex].srcFourierFreq);
    FloatS mff         = FloatS(chirpData[chirpIndex].msrFourierFreq);
    IntS   minBin      = IntS(chirpData[chirpIndex].minBin);
    IntS   maxBin      = IntS(chirpData[chirpIndex].maxBin);
    IntS   co          = IntS(chirpData[chirpIndex].carrierOffsetBin);
    IntS   bs          = IntS(chirpData[chirpIndex].binSpacing);
    IntS   bsc         = IntS(chirpData[chirpIndex].binSpacingCplx);
    FloatS df          = FloatS(chirpData[chirpIndex].digitizerFreq);
    FloatS sf          = FloatS(chirpData[chirpIndex].sourceFreq);
    srcSz              = (chirpData[chirpIndex].srcSz);
    msrSz              = (chirpData[chirpIndex].msrSz);
    FloatM as          = (chirpData[chirpIndex].angleScalar);
    IntS   mbo         = IntS(chirpData[chirpIndex].msrBinOffset);
    IntS   mbs         = IntS(chirpData[chirpIndex].msrBinSpacing);
    FloatS moFreq      = FloatS(chirpData[chirpIndex].msrOffsetFreq);
    FloatS srcFiltFreq = FloatS(chirpData[chirpIndex].srcFilterFreq);

    int       i;
    int       j;
    IntS      k              = 0;
    IntS      l              = 0;
    IntS      s              = 0;
    float     angle          = 0.0;
    float     angleIncrement = 120.0;
    FloatM1D  iChirpAry;
    FloatM1D  qChirpAry;
    FloatM1D  freqAry;
    FloatM1D  complexRf;
    FloatM1D  cplxFreqRef;
    FloatM1D  cplxFreqData;
    FloatM1D  phaseLine;
    FloatM1D  phaseRef;
    FloatM1D  phaseLineAcc;
    FloatM1D  phaseLineFinal;
    StringS   IDString     = "iqCalWfm";
    FloatS    srcLevel     = 0.0;
    FloatS    peakToAvg    = 0.0;
    UnsignedS averages     = 256;
    FloatS    bbFilterFreq = 199e6;
    FloatM1D  capAry;
    complexRf.Resize(2 * msrSz);
    cplxFreqData.Resize(2 * (2 * maxBin + 1));
    cplxFreqRef.Resize(2 * (2 * maxBin + 1));
    phaseLine.Resize(2 * maxBin + 1);
    phaseLineAcc.Resize(2 * maxBin + 1);
    phaseLineFinal.Resize(2 * maxBin + 1);
    iChirpAry.Resize(srcSz, SV_CONTENT_LOSE);
    qChirpAry.Resize(srcSz, SV_CONTENT_LOSE);

    //    RF.DisconnectTrigger( srcPort ,DSP_TRIGGER_AWG_START ,RF_MODULATION_I_Q
    //    ,RF_TONE_1);
    phaseLineFinal = 0.0;
    for (angle = 0.0; angle < 360.0; angle += angleIncrement)
    {
        phaseLineAcc = 0.0;
        for (k = 0; k < 32; ++k)
        {
            s = MakeChirpScaled(iChirpAry, qChirpAry, freqAry, FloatS(angle), chirpIndex, BoolS(true), BoolS(true),
                                BoolS(true), minBin, maxBin);
            // IQM_MakeReferenceAry ( freqAry , refAry );

            //            VSAPlotter::PLOT.BasicLine("IQMODCAL", "Chirp", "i",
            //            iChirpAry);
            //            VSAPlotter::PLOT.BasicLine("IQMODCAL", "Chirp", "q",
            //            qChirpAry);

            FloatM par;
            VSA.Math.PeakToAverage(iChirpAry, qChirpAry, par);
            //            printf("PAR = ");par.Print();

            m_HardwareAccess.SetSourcePowerMode(RF_POWER_PEAK);
            m_HardwareAccess.SourceWaveform(srcPort, "ChirpWave", rfFreq, srcLevel, iChirpAry, qChirpAry, sf,
                                            srcFiltFreq, true);
            //      RF.StartAWG(srcPort , RF_MODULATION_I_Q , RF_TONE_1 );
            m_HardwareAccess.MeasureSetup(msrPort, srcLevel + par + 6/*dB*/, rfFreq - moFreq, 0.0, df, UnsignedS(msrSz),
                                          averages, bbFilterFreq, bbFilterFreq, FloatS(0.0));
            m_HardwareAccess.Measure(1.0);
            TIME.Wait(0.1);
            capAry = m_HardwareAccess.GetMeasureTimeDomain(BoolS(false));

            //           VSAPlotter::PLOT.BasicLine("IQMODCAL", "Capture",
            //           "capAry"+CONV.IntToString(k), capAry);

            //            VSA.RfCapture( IDString + "J" , msrPort , FloatM ( 0.0 ) ,
            //            rfFreq , df , UnsignedS ( msrSz ) , averages , -moFreq ,
            //            FloatS ( 0.0 ) , bbFilterFreq , bbFilterFreq , capAry );V
            //            VP.Set ( 0.0 , complexRf , 1 , 2 * msrSz );
            VP.Pick(capAry, 0, 1, complexRf, 0, 2, msrSz);
            complexRf = MATH.ComplexFFT(complexRf);
            //            cplxFreqData.Resize ( complexRf.GetSize , SV_CONTENT_LOSE );

            //            DOT11.DeshuffleToComplex( complexRf , cplxFreqData , mbo ,
            //            mbs );
            cplxFreqData = 0.0;
            VP.Pick(complexRf, mbo * 2, mbs * 2, cplxFreqData, 2 * maxBin, 2, maxBin + 1);
            VP.Pick(complexRf, mbo * 2 + 1, mbs * 2, cplxFreqData, 2 * maxBin + 1, 2, maxBin + 1);
            VP.Pick(complexRf, 2 * msrSz - mbs * 2 + mbo * 2, -mbs * 2, cplxFreqData, 2 * maxBin - 2, -2, maxBin);
            VP.Pick(complexRf, 2 * msrSz - mbs * 2 + mbo * 2 + 1, -mbs * 2, cplxFreqData, 2 * maxBin - 1, -2, maxBin);

            VP.Pick(freqAry, 0, bsc, cplxFreqRef, 2 * maxBin, 2, maxBin + 1);
            VP.Pick(freqAry, 1, bsc, cplxFreqRef, 2 * maxBin + 1, 2, maxBin + 1);
            VP.Pick(freqAry, 2 * srcSz - bsc, -bsc, cplxFreqRef, 2 * maxBin - 2, -2, maxBin);
            VP.Pick(freqAry, 2 * srcSz - bsc + 1, -bsc, cplxFreqRef, 2 * maxBin - 1, -2, maxBin);

            VP.ComplexDivide(cplxFreqData, 1, cplxFreqRef, 1, cplxFreqData, 1, 2 * maxBin + 1);
            cplxFreqData = CONV.CartesianToPolar(cplxFreqData);
            VP.Pick(cplxFreqData, 1, 2, phaseLine, 0, 1, 2 * maxBin + 1);

            j = int(2 * maxBin);
            for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
            {
                for (i = 0; i < j; ++i)
                {
                    if (phaseLine[*si][i + 1] < phaseLine[*si][i] - 180.0)
                        phaseLine[*si].Slice(i + 1, j) = phaseLine[*si].Slice(i + 1, j) + 360.0;
                    else if (phaseLine[*si][i + 1] > phaseLine[*si][i] + 180.0)
                        phaseLine[*si].Slice(i + 1, j) = phaseLine[*si].Slice(i + 1, j) - 360.0;
                }
            }
            phaseRef  = MATH.BestFitLine(phaseLine);
            phaseLine = phaseLine - phaseRef;

            i += 1;

            for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
            {
                for (i = 0; i < j; ++i)
                {
                    if (phaseLine[*si][i + 1] < phaseLine[*si][i] - 180.0)
                        phaseLine[*si].Slice(i + 1, j) = phaseLine[*si].Slice(i + 1, j) + 360.0;
                    else if (phaseLine[*si][i + 1] > phaseLine[*si][i] + 180.0)
                        phaseLine[*si].Slice(i + 1, j) = phaseLine[*si].Slice(i + 1, j) - 360.0;
                }
            }

            phaseRef  = MATH.BestFitLine(phaseLine);
            phaseLine = phaseLine - phaseRef;

            for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
            {
                while (phaseLine[*si][maxBin - maxBin / 8] > phaseLine[*si][maxBin + maxBin / 8] + 90.0)
                    phaseLine[*si].Slice(j / 2, j) = phaseLine[*si].Slice(j / 2, j) + 180.0;
                phaseRef  = MATH.BestFitLine(phaseLine);
                phaseLine = phaseLine - phaseRef;
                while (phaseLine[*si][maxBin - maxBin / 8] < phaseLine[*si][maxBin + maxBin / 8] - 90.0)
                    phaseLine[*si].Slice(j / 2, j) = phaseLine[*si].Slice(j / 2, j) - 180.0;
                phaseRef  = MATH.BestFitLine(phaseLine);
                phaseLine = phaseLine - phaseRef;
            }
            //           phaseRef = MATH.BestFitLine ( phaseLine );
            //           phaseLine = phaseLine - phaseRef;

            phaseLineAcc += phaseLine;
        }
        phaseLineAcc = phaseLineAcc / FloatM(double(k));
        //       printf ( " %f " , angle );
        phaseLineFinal += phaseLineAcc;
    }
    phaseLineFinal      = phaseLineFinal * angleIncrement / 360.0;
    groupDelaySaved     = phaseLineFinal;
    groupDelayCartesian = 1.0;
    VP.Pick(groupDelaySaved, 0, 1, groupDelayCartesian, 1, 2, 2 * maxBin + 1);
    groupDelayCartesian = CONV.PolarToCartesian(groupDelayCartesian);

    return (0);
}
IntS IQModulatorCal::CorrectSystemGroupDelay1P(const PinM &srcPort, const PinM &msrPort, const FloatS rfFreq,
                                               int chirpIndex, FloatM1D &groupDelaySaved, FloatM1D &groupDelayCartesian)
{

    //  printf("Trace->CorrectSystemgroupDelay\n");
    //  printf("Chirp Index = %i\n", chirpIndex);

    int srcSz;
    int msrSz;

    InitData();
    FloatS sff         = FloatS(chirpData[chirpIndex].srcFourierFreq);
    FloatS mff         = FloatS(chirpData[chirpIndex].msrFourierFreq);
    IntS   minBin      = IntS(chirpData[chirpIndex].minBin);
    IntS   maxBin      = IntS(chirpData[chirpIndex].maxBin);
    IntS   co          = IntS(chirpData[chirpIndex].carrierOffsetBin);
    IntS   bs          = IntS(chirpData[chirpIndex].binSpacing);
    IntS   bsc         = IntS(chirpData[chirpIndex].binSpacingCplx);
    FloatS df          = FloatS(chirpData[chirpIndex].digitizerFreq);
    FloatS sf          = FloatS(chirpData[chirpIndex].sourceFreq);
    srcSz              = (chirpData[chirpIndex].srcSz);
    msrSz              = (chirpData[chirpIndex].msrSz);
    FloatM as          = (chirpData[chirpIndex].angleScalar);
    IntS   mbo         = IntS(chirpData[chirpIndex].msrBinOffset);
    IntS   mbs         = IntS(chirpData[chirpIndex].msrBinSpacing);
    FloatS moFreq      = FloatS(chirpData[chirpIndex].msrOffsetFreq);
    FloatS srcFiltFreq = FloatS(chirpData[chirpIndex].srcFilterFreq);

    int       i;
    int       j;
    IntS      k              = 0;
    IntS      l              = 0;
    IntS      s              = 0;
    float     angle          = 0.0;
    float     angleIncrement = 120.0;
    FloatM1D  iChirpAry;
    FloatM1D  qChirpAry;
    FloatM1D  freqAry;
    FloatM1D  complexRf;
    FloatM1D  cplxFreqRef;
    FloatM1D  cplxFreqData;
    FloatM1D  phaseLine;
    FloatM1D  phaseRef;
    FloatM1D  phaseLineAcc;
    FloatM1D  phaseLineFinal;
    StringS   IDString     = "iqCalWfm";
    FloatS    srcLevel     = 0.0;
    FloatS    peakToAvg    = 0.0;
    UnsignedS averages     = 256;
    FloatS    bbFilterFreq = 199e6;
    FloatM1D  capAry;
    complexRf.Resize(2 * msrSz);
    cplxFreqData.Resize(2 * (2 * maxBin + 1));
    cplxFreqRef.Resize(2 * (2 * maxBin + 1));
    phaseLine.Resize(2 * maxBin + 1);
    phaseLineAcc.Resize(2 * maxBin + 1);
    phaseLineFinal.Resize(2 * maxBin + 1);
    iChirpAry.Resize(srcSz, SV_CONTENT_LOSE);
    qChirpAry.Resize(srcSz, SV_CONTENT_LOSE);
    FloatM rbRfCalF;

    //    RF.DisconnectTrigger( srcPort ,DSP_TRIGGER_AWG_START ,RF_MODULATION_I_Q
    //    ,RF_TONE_1);
    phaseLineFinal = 0.0;
    for (angle = 0.0; angle < 360.0; angle += angleIncrement)
    {
        printf(".");
        phaseLineAcc = 0.0;
        for (k = 0; k < 32; ++k)
        {
            s = MakeChirpScaled(iChirpAry, qChirpAry, freqAry, FloatS(angle), chirpIndex, BoolS(true), BoolS(true),
                                BoolS(true), minBin, maxBin);

            FloatM par;
            VSA.Math.PeakToAverage(iChirpAry, qChirpAry, par);
            if (angle == 0.0 && k == 0)
            {
                RF.DefineSetup("IQ", srcPort, RF_SOURCE_MOD, RF_GEN_PER_PORT);
                RF.DefineSetup("IQ", msrPort, RF_MEASURE);
                RF.ResolveSetup("IQ");
                RF.SelectSetup("IQ");
            }
            RF.DefineWaveform(IDString, srcPort, sf, srcFiltFreq, RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);
            RF.LoadWaveform(IDString, iChirpAry, qChirpAry, RF_TONE_1);
            RF.SelectSetup("IQ");

            RF.EnableModulation(srcPort);
            RF.SetSource(srcPort, srcLevel, rfFreq, RF_PERFORMANCE_HIGH_SNR);

            RF.ConnectAWG(srcPort, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetMeasureUser(msrPort, RF_INCIDENT, srcLevel, rfFreq, -moFreq, RF_FILTER_LOW_PASS, bbFilterFreq,
                              bbFilterFreq, RF_PERFORMANCE_HIGH_SNR);
            RF.SetDigitizer(msrPort, df, IntS(msrSz), df, RF_HIGH_PRECISION, averages, RF_AVERAGE_UTP, 1, false);
            RF.SelectWaveform(IDString, srcPort, RF_MODULATION_I_Q, RF_TONE_1);
            RF.Prepare();
            RF.StartAWG(srcPort, RF_MODULATION_I_Q, RF_TONE_1);

            if (k < 1)
                TIME.Wait(20e-3); // first measure
            TIME.Wait(2e-3);

            RF.StartMeasure(msrPort);

            RF.SetTimeout((msrSz / df) * averages * 1.5);
            RF.Wait(msrPort);

            RF.ReadTimeDomain(msrPort, RF_DATA_RAW, capAry, UTL_VOID);

            VP.Pick(capAry, 0, 1, complexRf, 0, 2, msrSz);
            complexRf = MATH.ComplexFFT(complexRf);
            //            cplxFreqData.Resize ( complexRf.GetSize , SV_CONTENT_LOSE );

            //            DOT11.DeshuffleToComplex( complexRf , cplxFreqData , mbo ,
            //            mbs );
            cplxFreqData = 0.0;
            VP.Pick(complexRf, mbo * 2, mbs * 2, cplxFreqData, 2 * maxBin, 2, maxBin + 1);
            VP.Pick(complexRf, mbo * 2 + 1, mbs * 2, cplxFreqData, 2 * maxBin + 1, 2, maxBin + 1);
            VP.Pick(complexRf, 2 * msrSz - mbs * 2 + mbo * 2, -mbs * 2, cplxFreqData, 2 * maxBin - 2, -2, maxBin);
            VP.Pick(complexRf, 2 * msrSz - mbs * 2 + mbo * 2 + 1, -mbs * 2, cplxFreqData, 2 * maxBin - 1, -2, maxBin);

            VP.Pick(freqAry, 0, bsc, cplxFreqRef, 2 * maxBin, 2, maxBin + 1);
            VP.Pick(freqAry, 1, bsc, cplxFreqRef, 2 * maxBin + 1, 2, maxBin + 1);
            VP.Pick(freqAry, 2 * srcSz - bsc, -bsc, cplxFreqRef, 2 * maxBin - 2, -2, maxBin);
            VP.Pick(freqAry, 2 * srcSz - bsc + 1, -bsc, cplxFreqRef, 2 * maxBin - 1, -2, maxBin);

            VP.ComplexDivide(cplxFreqData, 1, cplxFreqRef, 1, cplxFreqData, 1, 2 * maxBin + 1);
            cplxFreqData = CONV.CartesianToPolar(cplxFreqData);
            VP.Pick(cplxFreqData, 1, 2, phaseLine, 0, 1, 2 * maxBin + 1);

            j = int(2 * maxBin);
            for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
            {
                for (i = 0; i < j; ++i)
                {
                    if (phaseLine[*si][i + 1] < phaseLine[*si][i] - 180.0)
                        phaseLine[*si].Slice(i + 1, j) = phaseLine[*si].Slice(i + 1, j) + 360.0;
                    else if (phaseLine[*si][i + 1] > phaseLine[*si][i] + 180.0)
                        phaseLine[*si].Slice(i + 1, j) = phaseLine[*si].Slice(i + 1, j) - 360.0;
                }
            }
            phaseRef  = MATH.BestFitLine(phaseLine);
            phaseLine = phaseLine - phaseRef;

            i += 1;

            for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
            {
                for (i = 0; i < j; ++i)
                {
                    if (phaseLine[*si][i + 1] < phaseLine[*si][i] - 180.0)
                        phaseLine[*si].Slice(i + 1, j) = phaseLine[*si].Slice(i + 1, j) + 360.0;
                    else if (phaseLine[*si][i + 1] > phaseLine[*si][i] + 180.0)
                        phaseLine[*si].Slice(i + 1, j) = phaseLine[*si].Slice(i + 1, j) - 360.0;
                }
            }

            phaseRef  = MATH.BestFitLine(phaseLine);
            phaseLine = phaseLine - phaseRef;

            for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
            {
                while (phaseLine[*si][maxBin - maxBin / 8] > phaseLine[*si][maxBin + maxBin / 8] + 90.0)
                    phaseLine[*si].Slice(j / 2, j) = phaseLine[*si].Slice(j / 2, j) + 180.0;
                phaseRef  = MATH.BestFitLine(phaseLine);
                phaseLine = phaseLine - phaseRef;
                while (phaseLine[*si][maxBin - maxBin / 8] < phaseLine[*si][maxBin + maxBin / 8] - 90.0)
                    phaseLine[*si].Slice(j / 2, j) = phaseLine[*si].Slice(j / 2, j) - 180.0;
                phaseRef  = MATH.BestFitLine(phaseLine);
                phaseLine = phaseLine - phaseRef;
            }
            //           phaseRef = MATH.BestFitLine ( phaseLine );
            //           phaseLine = phaseLine - phaseRef;

            phaseLineAcc += phaseLine;
        }
        phaseLineAcc = phaseLineAcc / FloatM(double(k));
        //       printf ( " %f " , angle );
        phaseLineFinal += phaseLineAcc;
    }
    phaseLineFinal      = phaseLineFinal * angleIncrement / 360.0;
    groupDelaySaved     = phaseLineFinal;
    groupDelayCartesian = 1.0;
    VP.Pick(groupDelaySaved, 0, 1, groupDelayCartesian, 1, 2, 2 * maxBin + 1);
    groupDelayCartesian = CONV.PolarToCartesian(groupDelayCartesian);

    return (0);
}

// MATH.GenerateRamp
//    InterleaveComplex
//  DeInterleaveComplex
IntS IQModulatorCal::MakeChirpScaled(FloatM1D &iChirpAry, FloatM1D &qChirpAry, FloatM1D &freqAry, const FloatS angle,
                                     int chirpIndex, const BoolS upperSideband, const BoolS lowerSideband,
                                     const BoolS dcBin, const IntS minBin, const IntS maxBin)
{
    FloatM1D waveAry;
    int      srcSz;
    SiteIter siterator;
    FloatS   sff = FloatS(chirpData[chirpIndex].srcFourierFreq);
    FloatS   mff = FloatS(chirpData[chirpIndex].msrFourierFreq);
    //    IntS   minBin = IntS   ( chirpData [ chirpIndex ].minBin );
    //    IntS   maxBin = IntS   ( chirpData [ chirpIndex ].maxBin );
    IntS   co          = IntS(chirpData[chirpIndex].carrierOffsetBin);
    IntS   bs          = IntS(chirpData[chirpIndex].binSpacing);
    IntS   bsc         = IntS(chirpData[chirpIndex].binSpacingCplx);
    FloatS df          = FloatS(chirpData[chirpIndex].digitizerFreq);
    FloatS sf          = FloatS(chirpData[chirpIndex].sourceFreq);
    srcSz              = (chirpData[chirpIndex].srcSz);
//    int msrSz              = (chirpData[chirpIndex].msrSz);
    FloatM as          = (chirpData[chirpIndex].angleScalar);
    FloatS srcFiltFreq = FloatS(chirpData[chirpIndex].srcFilterFreq);

    freqAry.Resize(srcSz * 2, SV_CONTENT_LOSE);
    waveAry.Resize(srcSz * 2, SV_CONTENT_LOSE);

    FloatM1D inAry(2);
    inAry.SetValue(1, FloatM(angle));
    inAry.SetValue(0, 1.0);

    FloatM angleScalar = FloatM(2.95);
    IntM   i           = IntM(2 * co);
    IntM   j           = i + 1;
    IntM   k;
    IntM   l;
    IntM   m;
    if (dcBin)
    {
        freqAry.Slice(i, j) = CONV.PolarToCartesian(inAry);
    }

    if (upperSideband)
    {
        for (k = IntM(minBin); k <= maxBin; ++k)
        {
            l = IntM(co * 2 + bsc * k);
            m = l + 1;
            inAry.SetValue(1, FloatM(angle) + FloatM(k) * FloatM(k) / as);
            freqAry.Slice(l, m) = CONV.PolarToCartesian(inAry);
        }
    }

    if (lowerSideband)
    {
        for (k = IntM(minBin); k <= maxBin; ++k)
        {
            l = FloatM(srcSz * 2) - IntM(co * 2 + bsc * k);
            m = l + 1;
            inAry.SetValue(1, FloatM(angle) + FloatM(k) * FloatM(k) / as);
            freqAry.Slice(l, m) = CONV.PolarToCartesian(inAry);
        }
    }
    k += k;
    waveAry = MATH.InverseComplexFFT(freqAry);
    VP.Pick(waveAry, 0, 2, iChirpAry, 0, 1, srcSz);
    VP.Pick(waveAry, 1, 2, qChirpAry, 0, 1, srcSz);

    MD_MATH.NormalizeToRss(iChirpAry, qChirpAry);

    return (0);
}
IntS IQModulatorCal::InitData()
{
    // printf("Trace->InitData()\n");
    // int sz = sizeof(chirpData)/sizeof(chirpDataStruct);
    // printf("Size Of ChirpData %i\n", sz);

    chirpData.clear();
    IntS            hummingBirdMultiplier = GetDigitizerType();
    chirpDataStruct tempdata;

    tempdata.srcFourierFreq   = IQC_LO_SRC_F_FREQ;
    tempdata.msrFourierFreq   = IQC_LO_MSR_F_FREQ;
    tempdata.maxBin           = IQC_LO_MAX_BIN;
    tempdata.minBin           = IQC_LO_MIN_BIN;
    tempdata.carrierOffsetBin = IQC_LO_CARRIER_OFFSET;
    tempdata.binSpacing       = IQC_LO_MOD_BIN_SPACING;
    tempdata.binSpacingCplx   = IQC_LO_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq    = IQC_LO_DIG_FREQ;
    tempdata.sourceFreq       = IQC_LO_SRC_FREQ;
    tempdata.msrSz            = IQC_LO_MSR_SZ;
    tempdata.srcSz            = IQC_LO_SRC_SZ;
    tempdata.angleScalar      = IQC_LO_ANGLE_SCALAR;
    tempdata.msrBinOffset     = IQC_LO_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing    = IQM_LO_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq    = IQC_LO_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq    = IQM_HI_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_LO]   = tempdata;

    tempdata.srcFourierFreq   = IQC_MD_SRC_F_FREQ;
    tempdata.msrFourierFreq   = IQC_MD_MSR_F_FREQ;
    tempdata.maxBin           = IQC_MD_MAX_BIN;
    tempdata.minBin           = IQC_MD_MIN_BIN;
    tempdata.carrierOffsetBin = IQC_MD_CARRIER_OFFSET;
    tempdata.binSpacing       = IQC_MD_MOD_BIN_SPACING;
    tempdata.binSpacingCplx   = IQC_MD_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq    = IQC_MD_DIG_FREQ * hummingBirdMultiplier;
    tempdata.sourceFreq       = IQC_MD_SRC_FREQ;
    tempdata.msrSz            = IQC_MD_MSR_SZ * hummingBirdMultiplier;
    tempdata.srcSz            = IQC_MD_SRC_SZ;
    tempdata.angleScalar      = IQC_MD_ANGLE_SCALAR;
    tempdata.msrBinOffset     = IQC_MD_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing    = IQM_MD_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq    = IQC_MD_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq    = IQM_MD_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_MD]   = tempdata;

    tempdata.srcFourierFreq   = IQC_HI_SRC_F_FREQ;
    tempdata.msrFourierFreq   = IQC_HI_MSR_F_FREQ;
    tempdata.maxBin           = IQC_HI_MAX_BIN;
    tempdata.minBin           = IQC_HI_MIN_BIN;
    tempdata.carrierOffsetBin = IQC_HI_CARRIER_OFFSET;
    tempdata.binSpacing       = IQC_HI_MOD_BIN_SPACING;
    tempdata.binSpacingCplx   = IQC_HI_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq    = IQC_HI_DIG_FREQ * hummingBirdMultiplier;
    tempdata.sourceFreq       = IQC_HI_SRC_FREQ;
    tempdata.msrSz            = IQC_HI_MSR_SZ * hummingBirdMultiplier;
    tempdata.srcSz            = IQC_HI_SRC_SZ;
    tempdata.angleScalar      = IQC_HI_ANGLE_SCALAR;
    tempdata.msrBinOffset     = IQC_HI_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing    = IQM_HI_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq    = IQC_HI_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq    = IQM_HI_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_HI]   = tempdata;

    return (0);
}

IntS IQModulatorCal::BuildIqErrorArray(const IntS k, int chirpIndex, FloatM1D &iChirpAry, FloatM1D &qChirpAry,
                                       FloatM1D &iFreqAry, FloatM1D &qFreqAry, FloatM1D &cplxSrcErr,
                                       FloatM1D &cplxSrcErrAcc)
{

    int i;

    FloatM1D x;
    x.Resize(2);

    FloatM1D y;
    y.Resize(2);

    FloatM   z;
    FloatM1D xtm;
    xtm.Resize(4);

    FloatS sff         = FloatS(chirpData[chirpIndex].srcFourierFreq);
    FloatS mff         = FloatS(chirpData[chirpIndex].msrFourierFreq);
    IntS   minBin      = IntS(chirpData[chirpIndex].minBin);
    IntS   maxBin      = IntS(chirpData[chirpIndex].maxBin);
    IntS   co          = IntS(chirpData[chirpIndex].carrierOffsetBin);
    IntS   bs          = IntS(chirpData[chirpIndex].binSpacing);
    IntS   bsc         = IntS(chirpData[chirpIndex].binSpacingCplx);
    FloatS df          = FloatS(chirpData[chirpIndex].digitizerFreq);
    FloatS sf          = FloatS(chirpData[chirpIndex].sourceFreq);
//  int srcSz              = (chirpData[chirpIndex].srcSz);
//  int msrSz              = (chirpData[chirpIndex].msrSz);
    FloatM as          = (chirpData[chirpIndex].angleScalar);
    IntS   mbo         = IntS(chirpData[chirpIndex].msrBinOffset);
    IntS   mbs         = IntS(chirpData[chirpIndex].msrBinSpacing);
    FloatS moFreq      = FloatS(chirpData[chirpIndex].msrOffsetFreq);
    FloatS srcFiltFreq = FloatS(chirpData[chirpIndex].srcFilterFreq);

    if (k == 0)
    {
        cplxSrcErr    = 0.0;
        cplxSrcErrAcc = 0.0;
    }
    else
    {
        cplxSrcErr.Slice(int(maxBin * 2), int(maxBin * 2) + 1) = 0.0;
        iFreqAry                                               = MATH.FFT(iChirpAry);
        qFreqAry                                               = MATH.FFT(qChirpAry);
        cplxSrcErrAcc = cplxSrcErrAcc + (cplxSrcErr); // / MATH.Sqrt ( double ( k ) );
        for (i = int(minBin); i <= int(maxBin); ++i)
        {
            x.Slice(0, 0) = 1.0 + cplxSrcErrAcc.Slice(int(maxBin - i) * 2, int(maxBin - i) * 2);
            x.Slice(1, 1) = -cplxSrcErrAcc.Slice(int(maxBin - i) * 2 + 1, int(maxBin - i) * 2 + 1);
            iFreqAry.Slice(i * int(bsc), i *int(bsc) + 1) =
                MATH.ComplexMultiply(iFreqAry.Slice(i * int(bsc), i *int(bsc) + 1), x);
            y.Slice(0, 0) = 1.0 - cplxSrcErrAcc.Slice(int(maxBin - i) * 2, int(maxBin - i) * 2);
            y.Slice(1, 1) = cplxSrcErrAcc.Slice(int(maxBin - i) * 2 + 1, int(maxBin - i) * 2 + 1);
            qFreqAry.Slice(i * int(bsc), i *int(bsc) + 1) =
                MATH.ComplexMultiply(qFreqAry.Slice(i * int(bsc), i *int(bsc) + 1), y);
        }
        iChirpAry = MATH.InverseFFT(iFreqAry);
        qChirpAry = MATH.InverseFFT(qFreqAry);
    }

    z   = 0.0;
    xtm = MATH.Xtrm(iChirpAry);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        if (z[*si] < MATH.Abs(xtm[*si][0]))
            z[*si] = MATH.Abs(xtm[*si][0]);
        if (z[*si] < MATH.Abs(xtm[*si][2]))
            z[*si] = MATH.Abs(xtm[*si][2]);
    }

    xtm = MATH.Xtrm(qChirpAry);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        if (z[*si] < MATH.Abs(xtm[*si][0]))
            z[*si] = MATH.Abs(xtm[*si][0]);
        if (z[*si] < MATH.Abs(xtm[*si][2]))
            z[*si] = MATH.Abs(xtm[*si][2]);
    }

    iChirpAry = iChirpAry / z;
    qChirpAry = qChirpAry / z;

    return (0);
}
IntS IQModulatorCal::MakeIqErrorArray(const BoolS upperSideband, int chirpIndex, FloatM1D &freqAry,
                                      FloatM1D &cplxFreqRef, FloatM1D &cplxFreqData, FloatM1D &cplxSrcErr,
                                      FloatM1D &complexRf, FloatM1D &phaseLine, FloatM1D &groupDelay)
{

    BoolS    USB = true;
    int      srcSz;
    int      msrSz;
    int      i;
    int      j;
    int      k;
    IntS     regressionStart;
    IntS     regressionSz;
    FloatM   unwrLim;
    FloatM1D outAry;
    FloatM1D x;
    FloatM1D y;
    FloatM1D cplxSrcPolar;
    outAry.Resize(2);

    FloatS sff         = FloatS(chirpData[chirpIndex].srcFourierFreq);
    FloatS mff         = FloatS(chirpData[chirpIndex].msrFourierFreq);
    IntS   minBin      = IntS(chirpData[chirpIndex].minBin);
    IntS   maxBin      = IntS(chirpData[chirpIndex].maxBin);
    IntS   co          = IntS(chirpData[chirpIndex].carrierOffsetBin);
    IntS   bs          = IntS(chirpData[chirpIndex].binSpacing);
    IntS   bsc         = IntS(chirpData[chirpIndex].binSpacingCplx);
    FloatS df          = FloatS(chirpData[chirpIndex].digitizerFreq);
    FloatS sf          = FloatS(chirpData[chirpIndex].sourceFreq);
    srcSz              = (chirpData[chirpIndex].srcSz);
    msrSz              = (chirpData[chirpIndex].msrSz);
    FloatM as          = (chirpData[chirpIndex].angleScalar);
    IntS   mbo         = IntS(chirpData[chirpIndex].msrBinOffset);
    IntS   mbs         = IntS(chirpData[chirpIndex].msrBinSpacing);
    FloatS moFreq      = FloatS(chirpData[chirpIndex].msrOffsetFreq);
    FloatS srcFiltFreq = FloatS(chirpData[chirpIndex].srcFilterFreq);
    cplxSrcPolar.Resize(4 * maxBin + 2);

    regressionSz = maxBin / 4;
    if (upperSideband)
        regressionStart = maxBin * 5 / 4;
    else
        regressionStart = maxBin / 2;

    cplxFreqRef = 0.0;

    //    i = 2 * MOD_BIN_OFFSET + 1
    i = bs - 1;

    //    j = 2 * MOD_BIN_OFFSET + 7671
    j = srcSz * 2 - bs * 2 + 2 * int(co);

    VP.Pick(freqAry, i, bsc, cplxFreqRef, maxBin * 2, 2, maxBin + 1);
    VP.Pick(freqAry, i + 1, bsc, cplxFreqRef, maxBin * 2 + 1, 2, maxBin + 1);
    VP.Pick(freqAry, j, -bsc, cplxFreqRef, maxBin * 2 - 2, -2, maxBin);
    VP.Pick(freqAry, j + 1, -bsc, cplxFreqRef, maxBin * 2 - 1, -2, maxBin);

    i = 2 * int(mbo) + 0 * int(mbs) + 2 * int(mbs * co);
    j = 2 * int(mbo) - 2 * int(mbs) + 2 * int(co) + 2 * msrSz;

    VP.Pick(complexRf, i, 2 * mbs, cplxFreqData, maxBin * 2, 2, maxBin + 1);
    VP.Pick(complexRf, i + 1, 2 * mbs, cplxFreqData, maxBin * 2 + 1, 2, maxBin + 1);
    VP.Pick(complexRf, j, -2 * mbs, cplxFreqData, maxBin * 2 - 2, -2, maxBin);
    VP.Pick(complexRf, j + 1, -2 * mbs, cplxFreqData, maxBin * 2 - 1, -2, maxBin);
    unwrLim      = MATH.Average(cplxFreqData) * 1000.0;
    cplxFreqData = cplxFreqData / MATH.Max(cplxFreqData);
    cplxSrcErr   = MATH.ComplexDivide(cplxFreqRef, cplxFreqData);
    cplxSrcPolar = CONV.CartesianToPolar(cplxSrcErr);
    VP.Pick(cplxSrcPolar, 1, 2, phaseLine, 0, 1, 2 * maxBin + 1);

    j = int(2 * maxBin);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        for (i = 0; i < j; ++i)
        {
            if (phaseLine[*si][i + 1] < phaseLine[*si][i] - 180.0)
                phaseLine[*si].Slice(i + 1, j) = phaseLine[*si].Slice(i + 1, j) + 360.0;
            else if (phaseLine[*si][i + 1] > phaseLine[*si][i] + 180.0)
                phaseLine[*si].Slice(i + 1, j) = phaseLine[*si].Slice(i + 1, j) - 360.0;
        }
    }
    //    for ( i = 0  ; i < 640  ; ++i )
    //        phaseLine.Slice ( i , i ) = float ( i + 5 );
    y.Resize(2);
    phaseLine.GetSize(i);
    x.Resize(i + 1);
    PolyRegressionDouble(phaseLine, regressionStart, 1, regressionSz, outAry);
    for (i = 0; i < j + 1; ++i)
    {
        y.Slice(0, 0) = 1.0;
        y.Slice(1, 1) = outAry.Slice(0, 0) + outAry.Slice(1, 1) * FloatM(i) + 90.0;
        x.SetValue(i, y[1]);
        y                                    = CONV.PolarToCartesian(y);
        cplxFreqData.Slice(2 * i, 2 * i + 1) = MATH.ComplexMultiply(cplxFreqData.Slice(2 * i, 2 * i + 1), y);
    }
    cplxFreqData = MATH.ComplexMultiply(groupDelay, cplxFreqData);
    j            = 2 * maxBin + 2;
    k            = 4 * maxBin + 0;
    cplxSrcErr   = 0.0;
    if (upperSideband)
        for (i = j; i <= k; i += 2)
        {
            x             = cplxFreqData.Slice(k - i, k - i + 1);
            y.Slice(0, 0) = cplxFreqData.Slice(i, i);

            y.Slice(1, 1)                      = -cplxFreqData.Slice(i + 1, i + 1);
            cplxSrcErr.Slice(k - i, k - i + 1) = MATH.ComplexDivide(x, y);
            cplxSrcErr.Slice(i, i)             = cplxSrcErr.Slice(k - i, k - i);
            cplxSrcErr.Slice(i + 1, i + 1)     = -cplxSrcErr.Slice(k - i + 1, k - i + 1);
        }
    else
        for (i = 2; i <= maxBin * 2; i += 2)
        {
            x             = cplxFreqData.Slice(k - i, k - i + 1);
            y.Slice(0, 0) = cplxFreqData.Slice(i, i);

            y.Slice(1, 1)                      = -cplxFreqData.Slice(i + 1, i + 1);
            cplxSrcErr.Slice(k - i, k - i + 1) = MATH.ComplexDivide(x, y);
            cplxSrcErr.Slice(i, i)             = cplxSrcErr.Slice(k - i, k - i);
            cplxSrcErr.Slice(i + 1, i + 1)     = -cplxSrcErr.Slice(k - i + 1, k - i + 1);
        }

    //    cplxFreqData = CONV.CartesianToPolar ( cplxFreqData );
    return (0);
}
IntS IQModulatorCal::PolyRegressionDouble(FloatM1D &inAry, int offset, int increment, int length, FloatM1D &outAry)
{

    int      i;
    int      i2;
    int      j;
    int      l;
    FloatM1D x1; //[ SIZE ]
    FloatM1D y;  //[ SIZE ]
    FloatM2D x;  //[ SIZE , SIZE ]
    FloatM   y1;
    FloatM   x0;
    FloatM   xx0;
    FloatM   source_volts;
    int      order;

    order = outAry.GetSize(1);
    x.ResizeDimension(1, order);
    x.ResizeDimension(2, order);
    x = 0.0;

    x1.Resize(order);
    x1 = 0.0;

    y.Resize(order);
    y = 0.0;

    for (l = 0; l < length; ++l)
    {
        x0 = l * increment + offset;
        y1 = inAry[l * increment + offset];
        x1.SetValue(0, 1.0);
        for (i = 1; i < order; ++i)
            x1.SetValue(i, x0 * x1[i - 1]);

        y = y + x1 * y1;

        for (i = 0; i < order; ++i)
            for (j = 0; j < order; ++j)
                x.SetValue(i, j, x[i][j] + x1[i] * x1[j]);
    }

    for (i = 0; i < order; ++i)
    {
        j = i;
        y.SetValue(i, y[i] / x[i][j]);
        x.SetValue(i, x[i] / x[i][j]);
        for (i2 = 0; i2 < order; ++i2)
        {
            if (i2 != i)
            {
                y.SetValue(i2, y[i2] - y[i] * x[i2][j]);
                x.SetValue(i2, x[i2] - x[i] * x[i2][j]);
            }
        }
    }

    outAry = y;
    return (0);
}
IntS IQModulatorCal::BuildCalibratedIandQ(FloatS1D &iInAry, FloatS1D &qInAry, FloatM1D &iOut, FloatM1D &qOut,
                                          FloatS &clockRate, FloatS &maxFrequency, FloatS &awgFiltFreq, FloatS &rfFreq)
{
    FloatM1D inI = iInAry;
    FloatM1D inQ = qInAry;
    return (BuildCalibratedIandQ(inI, inQ, iOut, qOut, clockRate, maxFrequency, awgFiltFreq, rfFreq));
}
IntS IQModulatorCal::BuildCalibratedIandQ(const PinM &srcPort, FloatS1D &iInAry, FloatS1D &qInAry, FloatM1D &iOut,
                                          FloatM1D &qOut, FloatS &clockRate, FloatS &maxFrequency, FloatS &awgFiltFreq,
                                          FloatS &rfFreq)
{
    FloatM1D inI = iInAry;
    FloatM1D inQ = qInAry;
    return (BuildCalibratedIandQ(srcPort, inI, inQ, iOut, qOut, clockRate, maxFrequency, awgFiltFreq, rfFreq));
}
IntS IQModulatorCal::BuildCalibratedIandQ(FloatM1D &iInAry, FloatM1D &qInAry, FloatM1D &iOut, FloatM1D &qOut,
                                          FloatS &clockRate, FloatS &maxFrequency, FloatS &awgFiltFreq, FloatS &rfFreq)
{
    FloatM1D calAry;
    FloatM1D iCplx;
    FloatM1D qCplx;
    FloatS1D CplxAry;
    IntS     pickSz = iInAry.GetSize();
    CplxAry.Resize(pickSz * 2);
    /*    for ( SiteIter si = ActiveSites.Begin(); ActiveSites.Begin(); ++si)
            {
            VP.Pick ( iInAry [ *si ] , 0 , 1 , CplxAry , 0 , 2 , pickSz );
            VP.Pick ( qInAry [ *si ] , 0 , 1 , CplxAry , 1 , 2 , pickSz );
            }*/
    SiteIter si = ActiveSites.Begin();
    VP.Pick(iInAry[*si], 0, 1, CplxAry, 0, 2, pickSz);
    VP.Pick(qInAry[*si], 0, 1, CplxAry, 1, 2, pickSz);
    iCplx.Resize(pickSz * 2, 0.0);
    qCplx.Resize(pickSz * 2, 0.0);
    calAry.Resize(pickSz * 2, 0.0);
    return (
        BuildCalibratedIandQ(CplxAry, calAry, iCplx, qCplx, iOut, qOut, clockRate, maxFrequency, awgFiltFreq, rfFreq));
}
IntS IQModulatorCal::BuildCalibratedIandQ(const PinM &srcPort, FloatM1D &iInAry, FloatM1D &qInAry, FloatM1D &iOut,
                                          FloatM1D &qOut, FloatS &clockRate, FloatS &maxFrequency, FloatS &awgFiltFreq,
                                          FloatS &rfFreq)
{
    FloatM1D calAry;
    FloatM1D iCplx;
    FloatM1D qCplx;
    FloatS1D CplxAry;
    IntS     pickSz = iInAry.GetSize();
    CplxAry.Resize(pickSz * 2);
    /*    for ( SiteIter si = ActiveSites.Begin(); ActiveSites.Begin(); ++si)
            {
            VP.Pick ( iInAry [ *si ] , 0 , 1 , CplxAry , 0 , 2 , pickSz );
            VP.Pick ( qInAry [ *si ] , 0 , 1 , CplxAry , 1 , 2 , pickSz );
            }*/
    SiteIter si = ActiveSites.Begin();
    VP.Pick(iInAry[*si], 0, 1, CplxAry, 0, 2, pickSz);
    VP.Pick(qInAry[*si], 0, 1, CplxAry, 1, 2, pickSz);
    iCplx.Resize(pickSz * 2, 0.0);
    qCplx.Resize(pickSz * 2, 0.0);
    calAry.Resize(pickSz * 2, 0.0);
    return (BuildCalibratedIandQ(srcPort, CplxAry, calAry, iCplx, qCplx, iOut, qOut, clockRate, maxFrequency,
                                 awgFiltFreq, rfFreq));
}
IntS IQModulatorCal::BuildCalibratedIandQ(FloatS1D &inAry, FloatM1D &calAry, FloatM1D &iCplx, FloatM1D &qCplx,
                                          FloatM1D &iOut, FloatM1D &qOut, FloatS &clockRate, FloatS &maxFrequency,
                                          FloatS &awgFiltFreq, FloatS &rfFreq)
{
    int i;
    int j;

    int chirpIndex;
    int maxWaveCalBin;

    chirpIndex = (awgFiltFreq > 50.0001e6)
                     ? IQC_100MHZ_AWG_FILTER
                     : ((awgFiltFreq > 10.0001e6) ? IQC_50MHZ_AWG_FILTER : IQC_10MHZ_AWG_FILTER);
    FloatS sff         = FloatS(chirpData[chirpIndex].srcFourierFreq);
    FloatS mff         = FloatS(chirpData[chirpIndex].msrFourierFreq);
    IntS   minBin      = IntS(chirpData[chirpIndex].minBin);
    IntS   maxBin      = IntS(chirpData[chirpIndex].maxBin);
    IntS   co          = IntS(chirpData[chirpIndex].carrierOffsetBin);
    IntS   bs          = IntS(chirpData[chirpIndex].binSpacing);
    IntS   bsc         = IntS(chirpData[chirpIndex].binSpacingCplx);
    FloatS df          = FloatS(chirpData[chirpIndex].digitizerFreq);
    FloatS sf          = FloatS(chirpData[chirpIndex].sourceFreq);
//    int srcSz          = (chirpData[chirpIndex].srcSz);
//    int msrSz          = (chirpData[chirpIndex].msrSz);
    FloatM as          = (chirpData[chirpIndex].angleScalar);
    IntS   mbo         = IntS(chirpData[chirpIndex].msrBinOffset);
    IntS   mbs         = IntS(chirpData[chirpIndex].msrBinSpacing);
    FloatS moFreq      = FloatS(chirpData[chirpIndex].msrOffsetFreq);
    FloatS srcFiltFreq = FloatS(chirpData[chirpIndex].srcFilterFreq);

    IntS length;
    IntS k;

    FloatS   fourierFreq;
    FloatM1D x(2);
    FloatM1D y(2);
    FloatM1D z(2);

    length = inAry.GetSize(length);
    calAry.Resize(length, SV_CONTENT_LOSE);
    iCplx.Resize(length, SV_CONTENT_LOSE);
    qCplx.Resize(length, SV_CONTENT_LOSE);
    iOut.Resize(length / 2, SV_CONTENT_LOSE);
    qOut.Resize(length / 2, SV_CONTENT_LOSE);
    fourierFreq   = clockRate / (length / 2);
    maxWaveCalBin = (int)(maxFrequency / fourierFreq);

    //    if 2 * maxBin > length then
    //        println ( stdout , "Array size error.  Max calibrated frequency
    //        exceeds Nyquist frequency!" )
    //        println ( stdout , "    from:
    //        iqMultitoneCal.mod/IQM_BuildCalibratedIandQ." )
    //    endif

    ReadIqErrorArray(calAry, maxFrequency, fourierFreq, rfFreq, chirpIndex);
    iCplx = 0.0;
    qCplx = 0.0;
    VP.Pick(inAry, 0, 2, iCplx, 0, 2, length / 2);
    VP.Pick(inAry, 1, 2, qCplx, 0, 2, length / 2);

    iCplx = MATH.ComplexFFT(iCplx);
    qCplx = MATH.ComplexFFT(qCplx);
    j     = length;

    for (i = 1; i < maxWaveCalBin; ++i)
    {
        x.SetValue(0, 1.0 + calAry[j / 2 - i * 2]);
        x.SetValue(1, -calAry[j / 2 - i * 2 + 1]);
        z                             = MATH.ComplexMultiply(iCplx.Slice(i * 2, i * 2 + 1), x);
        iCplx.Slice(i * 2, i * 2 + 1) = z;
        x.SetValue(0, 1.0 + calAry[j / 2 + i * 2]);
        x.SetValue(1, -calAry[j / 2 + i * 2 + 1]);
        z                                     = MATH.ComplexMultiply(iCplx.Slice(j - i * 2, j - i * 2 + 1), x);
        iCplx.Slice(j - i * 2, j - i * 2 + 1) = z;
        y.SetValue(0, 1.0 - calAry[j / 2 - i * 2]);
        y.SetValue(1, +calAry[j / 2 - i * 2 + 1]);
        z                             = MATH.ComplexMultiply(qCplx.Slice(i * 2, i * 2 + 1), y);
        qCplx.Slice(i * 2, i * 2 + 1) = z;
        y.SetValue(0, 1.0 - calAry[j / 2 + i * 2]);
        y.SetValue(1, +calAry[j / 2 + i * 2 + 1]);
        z                                     = MATH.ComplexMultiply(qCplx.Slice(j - i * 2, j - i * 2 + 1), y);
        qCplx.Slice(j - i * 2, j - i * 2 + 1) = z;
    }
    iCplx = MATH.InverseComplexFFT(iCplx);
    qCplx = MATH.InverseComplexFFT(qCplx);
    VP.Pick(iCplx, 0, 2, iOut, 0, 1, length / 2);
    VP.Pick(qCplx, 0, 2, qOut, 0, 1, length / 2);
    //    VP.Pick ( iCplx , 0 , 2 , inAry , 0 , 2 , length / 2 );
    //    VP.Pick ( qCplx , 0 , 2 , inAry , 1 , 2 , length / 2 );
    return (j);
}
IntS IQModulatorCal::BuildCalibratedIandQ(const PinM &srcPort, FloatS1D &inAry, FloatM1D &calAry, FloatM1D &iCplx,
                                          FloatM1D &qCplx, FloatM1D &iOut, FloatM1D &qOut, FloatS &clockRate,
                                          FloatS &maxFrequency, FloatS &awgFiltFreq, FloatS &rfFreq)
{
    int i;
    int j;

    int chirpIndex;
    int maxWaveCalBin;

    chirpIndex = (awgFiltFreq > 50.0001e6)
                     ? IQC_100MHZ_AWG_FILTER
                     : ((awgFiltFreq > 10.0001e6) ? IQC_50MHZ_AWG_FILTER : IQC_10MHZ_AWG_FILTER);
    FloatS sff         = FloatS(chirpData[chirpIndex].srcFourierFreq);
    FloatS mff         = FloatS(chirpData[chirpIndex].msrFourierFreq);
    IntS   minBin      = IntS(chirpData[chirpIndex].minBin);
    IntS   maxBin      = IntS(chirpData[chirpIndex].maxBin);
    IntS   co          = IntS(chirpData[chirpIndex].carrierOffsetBin);
    IntS   bs          = IntS(chirpData[chirpIndex].binSpacing);
    IntS   bsc         = IntS(chirpData[chirpIndex].binSpacingCplx);
    FloatS df          = FloatS(chirpData[chirpIndex].digitizerFreq);
    FloatS sf          = FloatS(chirpData[chirpIndex].sourceFreq);
//    int srcSz          = (chirpData[chirpIndex].srcSz);
//    int msrSz          = (chirpData[chirpIndex].msrSz);
    FloatM as          = (chirpData[chirpIndex].angleScalar);
    IntS   mbo         = IntS(chirpData[chirpIndex].msrBinOffset);
    IntS   mbs         = IntS(chirpData[chirpIndex].msrBinSpacing);
    FloatS moFreq      = FloatS(chirpData[chirpIndex].msrOffsetFreq);
    FloatS srcFiltFreq = FloatS(chirpData[chirpIndex].srcFilterFreq);

    IntS length;
    IntS k;

    FloatS   fourierFreq;
    FloatM1D x(2);
    FloatM1D y(2);
    FloatM1D z(2);

    length = inAry.GetSize(length);
    calAry.Resize(length, SV_CONTENT_LOSE);
    iCplx.Resize(length, SV_CONTENT_LOSE);
    qCplx.Resize(length, SV_CONTENT_LOSE);
    iOut.Resize(length / 2, SV_CONTENT_LOSE);
    qOut.Resize(length / 2, SV_CONTENT_LOSE);
    fourierFreq   = clockRate / (length / 2);
    maxWaveCalBin = (int)(maxFrequency / fourierFreq);

    //    if 2 * maxBin > length then
    //        println ( stdout , "Array size error.  Max calibrated frequency
    //        exceeds Nyquist frequency!" )
    //        println ( stdout , "    from:
    //        iqMultitoneCal.mod/IQM_BuildCalibratedIandQ." )
    //    endif
    // TIME.StartTimer();
    ReadIqErrorArray2(srcPort, calAry, maxFrequency, fourierFreq, rfFreq, chirpIndex);
    // printf("ReadIqErrorArray2  ");TIME.StopTimer().Print();
    // TIME.StartTimer();
    iCplx = 0.0;
    qCplx = 0.0;
    VP.Pick(inAry, 0, 2, iCplx, 0, 2, length / 2);
    VP.Pick(inAry, 1, 2, qCplx, 0, 2, length / 2);

    iCplx = MATH.ComplexFFT(iCplx);
    qCplx = MATH.ComplexFFT(qCplx);
    j     = length;

    double *calpt, *zgarbage;
    double *ipt, *qpt;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        calAry[*siterator].GetPointers(calpt, zgarbage);
        iCplx[*siterator].GetPointers(ipt, zgarbage);
        qCplx[*siterator].GetPointers(qpt, zgarbage);
        std::complex<double> xcplx, zcplx, icplx, qcplx;

        // printf("Max Wave CalBin = %i\n", maxWaveCalBin);
        for (i = 1; i < maxWaveCalBin; ++i)
        {

            if ((j / 2 - i * 2 >= 0) && (j / 2 - i * 2 < calAry.GetSize()) && (j / 2 - i * 2 + 1 >= 0) &&
                (j / 2 - i * 2 + 1 < calAry.GetSize()) && (i * 2 >= 0) && (i * 2 < iCplx.GetSize()) &&
                (j - i * 2 >= 0) && (j - i * 2 < iCplx.GetSize()))
            {

                xcplx          = std::complex<double>(1.0 + calpt[j / 2 - i * 2], -calpt[j / 2 - i * 2 + 1]);
                icplx          = std::complex<double>(ipt[i * 2], ipt[i * 2 + 1]);
                zcplx          = xcplx * icplx;
                ipt[i * 2]     = zcplx.real();
                ipt[i * 2 + 1] = zcplx.imag();

                xcplx              = std::complex<double>(1.0 + calpt[j / 2 + i * 2], -calpt[j / 2 + i * 2 + 1]);
                icplx              = std::complex<double>(ipt[j - i * 2], ipt[j - i * 2 + 1]);
                zcplx              = xcplx * icplx;
                ipt[j - i * 2]     = zcplx.real();
                ipt[j - i * 2 + 1] = zcplx.imag();

                xcplx          = std::complex<double>(1.0 - calpt[j / 2 - i * 2], +calpt[j / 2 - i * 2 + 1]);
                qcplx          = std::complex<double>(qpt[i * 2], qpt[i * 2 + 1]);
                zcplx          = qcplx * xcplx;
                qpt[i * 2]     = zcplx.real();
                qpt[i * 2 + 1] = zcplx.imag();

                xcplx              = std::complex<double>(1.0 - calpt[j / 2 + i * 2], +calpt[j / 2 + i * 2 + 1]);
                qcplx              = std::complex<double>(qpt[j - i * 2], qpt[j - i * 2 + 1]);
                zcplx              = qcplx * xcplx;
                qpt[j - i * 2]     = zcplx.real();
                qpt[j - i * 2 + 1] = zcplx.imag();
            }
        }
    }

    iCplx = MATH.InverseComplexFFT(iCplx);
    qCplx = MATH.InverseComplexFFT(qCplx);
    VP.Pick(iCplx, 0, 2, iOut, 0, 1, length / 2);
    VP.Pick(qCplx, 0, 2, qOut, 0, 1, length / 2);

    // printf("Applyit  ");TIME.StopTimer().Print();
    return (j);
}
IntS IQModulatorCal::ReadIqErrorArray(FloatM1D &calAry, FloatS &bandwidth, FloatS &fourierFreq, FloatS &rfFreq,
                                      int chirpIndex)
{

    int i;
    int j;
    int length;
    int localMaxBin;

    FloatS sff         = FloatS(chirpData[chirpIndex].srcFourierFreq);
    FloatS mff         = FloatS(chirpData[chirpIndex].msrFourierFreq);
    IntS   minBin      = IntS(chirpData[chirpIndex].minBin);
    IntS   maxBin      = IntS(chirpData[chirpIndex].maxBin);
    IntS   co          = IntS(chirpData[chirpIndex].carrierOffsetBin);
    IntS   bs          = IntS(chirpData[chirpIndex].binSpacing);
    IntS   bsc         = IntS(chirpData[chirpIndex].binSpacingCplx);
    FloatS df          = FloatS(chirpData[chirpIndex].digitizerFreq);
    FloatS sf          = FloatS(chirpData[chirpIndex].sourceFreq);
//    int srcSz          = (chirpData[chirpIndex].srcSz);
//    int msrSz          = (chirpData[chirpIndex].msrSz);
    FloatM as          = (chirpData[chirpIndex].angleScalar);
    IntS   mbo         = IntS(chirpData[chirpIndex].msrBinOffset);
    IntS   mbs         = IntS(chirpData[chirpIndex].msrBinSpacing);
    FloatS moFreq      = FloatS(chirpData[chirpIndex].msrOffsetFreq);
    FloatS srcFiltFreq = FloatS(chirpData[chirpIndex].srcFilterFreq);

    IntS     intRfFreq;
    IntS     file1;
    StringS  calPath;
    StringS  inStr;
    FloatS   binFreq;
    FloatS   iPart;
    FloatS   qPart;
    FloatM1D x(4);
    FloatM1D y(4);
    FloatS   splineOffset;
    FloatS   calBase;
    FloatM1D inAry(maxBin * 4 + 2);
    FloatS   maxFreq;
    FloatM   z;
    maxFreq   = mff * int(maxBin);
    calAry    = 0.0;
    intRfFreq = int(rfFreq * 1.0e-6);
    IntS intFilt;
    intFilt = int(srcFiltFreq * 1.0e-6);

    calPath = "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/iqModCalfacs_" + CONV.IntToString(intRfFreq) + "_" +
              CONV.IntToString(intFilt);

    file1 = IO.Open(calPath, "r");
    IO.Scan(file1, "%f", sff);
    IO.Scan(file1, "%d", maxBin);

    for (i = 0; i < maxBin * 4 + 2; ++i)
    {
        IntS count = IO.Scan(file1, "%f", z);
        inAry.SetValue(i, z);
    }
    IO.Close(file1);

    length      = calAry.GetSize(1);
    localMaxBin = int(bandwidth / fourierFreq);
    FloatM value;
    for (i = -localMaxBin; i < localMaxBin; ++i)
    {
        binFreq = fourierFreq * i;
        j       = 2 * MATH.Round(0.5 + (binFreq + 0.0001) / sff) + 2 * maxBin - 2;
        VP.Pick(inAry, j - 2, 2, x, 0, 1, 4);
        VP.Pick(inAry, j - 1, 2, y, 0, 1, 4);
        splineOffset = -((sff * (FloatS(j) - 2.0 * maxBin - 2)) / 2.0 - binFreq) / sff;
        //         calBase = IQM_TONE_SPACING * double ( (  j + 1 ) / 2 - 2 )
        //         println ( stdout , i , j , binFreq:20 , splineOffset:20 ,
        //         calBase:20 )
        //         calAry.SetValue ( 2 * i + length / 2     , CubicSpline ( x ,
        //         splineOffset ) );
        LinearInterp(x, splineOffset, value);
        calAry.SetValue(2 * i + length / 2, value);
        //        calAry.SetValue ( 2 * i + length / 2 + 1 , CubicSpline ( y ,
        //        splineOffset ) );
        LinearInterp(y, splineOffset, value);
        calAry.SetValue(2 * i + length / 2 + 1, value);
    }
    return (0);
}
IntS IQModulatorCal::ReadIqErrorArray2(const PinM srcPort, FloatM1D &calAry, FloatS &bandwidth, FloatS &fourierFreq,
                                       FloatS &rfFreq, int chirpIndex)
{

    int i;
    int j;
    int length;
    int localMaxBin;

    double sff = (chirpData[chirpIndex].srcFourierFreq);

    FloatS mff         = FloatS(chirpData[chirpIndex].msrFourierFreq);
    IntS   minBin      = IntS(chirpData[chirpIndex].minBin);
    int    maxBin      = (chirpData[chirpIndex].maxBin);
    IntS   co          = IntS(chirpData[chirpIndex].carrierOffsetBin);
    IntS   bs          = IntS(chirpData[chirpIndex].binSpacing);
    IntS   bsc         = IntS(chirpData[chirpIndex].binSpacingCplx);
    FloatS df          = FloatS(chirpData[chirpIndex].digitizerFreq);
    FloatS sf          = FloatS(chirpData[chirpIndex].sourceFreq);
//    int srcSz          = (chirpData[chirpIndex].srcSz);
//    int msrSz          = (chirpData[chirpIndex].msrSz);
    FloatM as          = (chirpData[chirpIndex].angleScalar);
    IntS   mbo         = IntS(chirpData[chirpIndex].msrBinOffset);
    IntS   mbs         = IntS(chirpData[chirpIndex].msrBinSpacing);
    FloatS moFreq      = FloatS(chirpData[chirpIndex].msrOffsetFreq);
    FloatS srcFiltFreq = FloatS(chirpData[chirpIndex].srcFilterFreq);

    IntS     intRfFreq;
    IntS     file1;
    StringS  calPath;
    StringS  inStr;
    double   binFreq;
    FloatS   iPart;
    FloatS   qPart;
    FloatM1D x(4);
    FloatM1D y(4);
    double   splineOffset;
    FloatS   calBase;
    FloatM1D inAry(maxBin * 4 + 2);
    FloatS   maxFreq;
    FloatS   z;
    maxFreq   = mff * int(maxBin);
    calAry    = 0.0;
    intRfFreq = int(rfFreq * 1.0e-6);
    IntS intFilt;
    intFilt           = int(srcFiltFreq * 1.0e-6);
    IntS      intFreq = int(rfFreq * 1.0e-6);
    StringS1D awgChanName(4);
    UnsignedS iqCalDate;
    UnsignedM genNums = GetGenNums(srcPort);
    PinM      awgPins;
    PinM      digPins;
    //    RF.GetDSPLoopbackPins 	(	srcPort , RF_MODULATION_Q ,
    //    RF_TONE_1,awgPins,digPins);

    j = 0;
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        if (genNums[*si] < 3)
        {
            RF.GetDSPLoopbackPins(srcPort, RF_MODULATION_Q, RF_TONE_1, awgPins, digPins);
        }
        else
        {
            RF.GetDSPLoopbackPins(srcPort, RF_MODULATION_Q, RF_TONE_2, awgPins, digPins);
        }

        awgChanName[j]  = awgPins.GetChannelName(*si);
        StringS calPath = "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/iqModCalfacs_" +
                          CONV.IntToString(intFreq) + "_" + awgChanName[j] + "_" + CONV.UnsignedToString(genNums[*si]) +
                          "_" + CONV.IntToString(chirpIndex);

        if (IO.Exist(calPath))
            file1 = IO.Open(calPath, "r");
        else
            return (1);

        FloatS val;
        IntS   intval;

        IO.Scan(file1, "%u", iqCalDate);
        IO.Scan(file1, "%f", val);
        sff = val;
        IO.Scan(file1, "%d", intval);
        maxBin = intval;

        for (i = 0; i < maxBin * 4 + 2; ++i)
        {
            IntS count    = IO.Scan(file1, "%f", z);
            inAry[*si][i] = z;
        }
        IO.Close(file1);

        ++j;
    }

    length       = calAry.GetSize(1);
    double ffloc = fourierFreq;
    localMaxBin  = int(bandwidth / ffloc);

    double *inptr, *zgarbage;
    double *calptr;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        inAry[*siterator].GetPointers(inptr, zgarbage);
        calAry[*siterator].GetPointers(calptr, zgarbage);
        for (i = -localMaxBin; i < localMaxBin; ++i)
        {
            binFreq = ffloc * i;
            j       = 2 * (int)roundf(0.5 + (binFreq + 0.0001) / sff) + 2 * maxBin - 2;

            splineOffset = -((sff * ((j)-2.0 * maxBin - 2)) / 2.0 - binFreq) / sff;

            if ((2 * i + length / 2 >= 0) && (2 * i + length / 2 < calAry.GetSize()) && (2 * i + length / 2 + 1 >= 0) &&
                (2 * i + length / 2 + 1 < calAry.GetSize()) && ((j - 2) + 2 >= 0) && ((j - 2) + 2 < inAry.GetSize()) &&
                ((j - 1) + 2 >= 0) && ((j - 1) + 2 < inAry.GetSize()) && ((j - 2) + 4 >= 0) &&
                ((j - 2) + 4 < inAry.GetSize()) && ((j - 1) + 4 >= 0) && ((j - 1) + 4 < inAry.GetSize()))
            {
                calptr[2 * i + length / 2] =
                    inptr[(j - 2) + 2] * (2.0 - splineOffset) + inptr[(j - 2) + 4] * (splineOffset - 1);
                calptr[2 * i + length / 2 + 1] =
                    inptr[(j - 1) + 2] * (2.0 - splineOffset) + inptr[(j - 1) + 4] * (splineOffset - 1);
            }
        }
    }

    return (0);
}
FloatM IQModulatorCal::CubicSpline(FloatM1D &yAry, FloatS &x)
{
    int      length;
    int      j;
    FloatM1D z(4);
    FloatM   y;

    j = yAry.GetSize();
    if (j == 4)
    {
        length = 4;
        PolyRegressionDouble(yAry, 0, 1, length, z);
        y = z[0] + z[1] * x + z[2] * x * x + z[3] * x * x * x;
        return (y);
    }
    IO.Print(IO.Stdout, "ERROR dimension of input array is not 4.");
    IO.Print(IO.Stdout, "Value of 0.0 will be returned.");
    IO.Print(IO.Stdout, "From: clkCtrl.mod/CubicSpline.");
    return (0.0);
}
// FloatM IQModulatorCal::LinearInterp ( FloatM1D &yAry , FloatS &x )
void IQModulatorCal::LinearInterp(FloatM1D &yAry, FloatS &x, FloatM &result)
{
    // int                 length;
    // int                 offset;
    // int                 increment;
    // int                 i;
    int j;
    // FloatM1D            z ( 4 );
    //  FloatM              y;

    j = yAry.GetSize();
    if (j == 4)
    {
        //  length = 4;
        //        PolyRegressionDouble ( yAry , 0 , 1 , length , z );
        //        y = z [ 0 ] + z [ 1 ] * x + z [ 2 ] * x * x + z [ 3 ] * x * x * x;
        // y = yAry [ 1 ] * ( 2.0 - x ) + yAry [ 2 ] * ( x - 1.0 );
        // return ( y );

        double *yAryptr;
        double *noNeed;
        double  xval1 = x.GetScalarValue() - 1;
        double  xval2 = 2.0 - x.GetScalarValue();
        // James Modifications below
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {

            yAry[*siterator].GetPointers(yAryptr, noNeed);
            result[*siterator] = yAryptr[1] * (xval2) + yAryptr[2] * (xval1);
        }

        return;

        // return(y);
    }
    IO.Print(IO.Stdout, "ERROR dimension of input array is not 4.");
    IO.Print(IO.Stdout, "Value of 0.0 will be returned.");
    IO.Print(IO.Stdout, "From: clkCtrl.mod/CubicSpline.");
    return;
}
void IQModulatorCal::LinearInterp(FloatM1D &yAry, double &x, FloatM &result)
{
    // int                 length;
    // int                 offset;
    // int                 increment;
    // int                 i;
    int j;
    // FloatM1D            z ( 4 );
    //  FloatM              y;

    j = yAry.GetSize();
    if (j == 4)
    {
        //  length = 4;
        //        PolyRegressionDouble ( yAry , 0 , 1 , length , z );
        //        y = z [ 0 ] + z [ 1 ] * x + z [ 2 ] * x * x + z [ 3 ] * x * x * x;
        // y = yAry [ 1 ] * ( 2.0 - x ) + yAry [ 2 ] * ( x - 1.0 );
        // return ( y );

        double *yAryptr;
        double *noNeed;
        double  xval1 = x - 1;
        double  xval2 = 2.0 - x;
        // James Modifications below
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {

            yAry[*siterator].GetPointers(yAryptr, noNeed);
            result[*siterator] = yAryptr[1] * (xval2) + yAryptr[2] * (xval1);
        }

        return;

        // return(y);
    }
    IO.Print(IO.Stdout, "ERROR dimension of input array is not 4.");
    IO.Print(IO.Stdout, "Value of 0.0 will be returned.");
    IO.Print(IO.Stdout, "From: clkCtrl.mod/CubicSpline.");
    return;
}

IntS IQModulatorCal::RotateM1D(int shift, FloatM1D &inAry)
{
    int arySz;
    arySz = inAry.GetSize();
    FloatM1D scratchAry(arySz);
    VP.Pick(inAry, shift, 1, scratchAry, 0, 1, arySz - shift);
    VP.Pick(inAry, 0, 1, scratchAry, arySz - shift, 1, shift);
    inAry = scratchAry;
    return (IntS(arySz));
}

IntS IQModulatorCal::GetDigitizerType()
{
    StringS   cmd;
    IntS      cmdOk;
    IntS      file1;
    IntS      i;
    IntS      j;
    IntS      posOfDIG;
    IntS      bytesRead;
    IntS      bytes;
    StringS   digCfg;
    StringS1D s(7);
    if (SYS.GetTesterName().Length() > 0)
        cmd   = "grep RF32MSB /ltx/testers/" + SYS.GetTesterName() + "/pwrup/unison_config | grep DIGH > /tmp/scratch.tmp ";
    else
        cmd   = "grep RF32MSB ./unison_config | grep DIGH > /tmp/scratch.tmp ";
    cmdOk = SYS.Command(cmd);
    if (IO.Exist("/tmp/scratch.tmp"))
    {
        file1 = IO.Open("/tmp/scratch.tmp", "r");
        for (i = 0; i < 40; ++i)
        {
            bytesRead = IO.ReadLine(file1, digCfg);
            bytes     = IO.Scan(digCfg, "%s %s %s %s %s %s %s", s[0], s[1], s[2], s[3], s[4], s[5], s[6]);
            if (bytesRead < 1)
                break;
            if (s[0] != ";")
            {
                for (j = 1; j < 7; ++j)
                {
                    posOfDIG = s[j].Find("DIGHB");
                    if (posOfDIG >= 0)
                    {
                        IO.Close(file1);
                        cmd   = "rm /tmp/scratch.tmp ";
                        cmdOk = SYS.Command(cmd);
                        return (2);
                    }
                    posOfDIG = s[j].Find("DIGHSB");
                    if (posOfDIG >= 0)
                    {
                        IO.Close(file1);
                        cmd   = "rm /tmp/scratch.tmp ";
                        cmdOk = SYS.Command(cmd);
                        return (1);
                    }
                }
            }
            if (bytesRead < 1)
                break;
        }
        IO.Close(file1);
    }

    return (0);
}

UnsignedS IQModulatorCal::GetAwghsbCalDate(StringS awgPinName)
{
    BoolS calStale;
    // Find SWGs used with RF
    IntS        bytesRead;
    IntS        bytes;
    IntS        posOfSWG;
    IntS        i;
    IntS        j;
    IntS        k;
    UnsignedS1D calDates(4);
    IntS        p;
    IntS        l;
    StringS1D   awgCfg(4);
    StringS1D   slotNum(4);
    IntS        file1;
    StringS     cmd;
    StringS1D   s(10);
    UnsignedS1D str(256);
    IntS        cmdOk;
    slotNum = "x";
    if (SYS.GetTesterName().Length() > 0)
        cmd     = "grep RFGEN /ltx/testers/" + SYS.GetTesterName() + "/pwrup/unison_config | grep _I | grep SWGHSB > /tmp/scratch.tmp ";
    else
        cmd     = "grep RFGEN ./unison_config | grep _I | grep SWGHSB > /tmp/scratch.tmp "; // unit test solution
    cmdOk = SYS.Command(cmd);
    if (IO.Exist("/tmp/scratch.tmp"))
    {
        file1 = IO.Open("/tmp/scratch.tmp", "r");
        for (i = 0; i < 4; ++i)
        {
            bytesRead = IO.ReadLine(file1, awgCfg[i]);
            bytes     = IO.Scan(awgCfg[i], "%s %s %s %s %s %s %s", s[0], s[1], s[2], s[3], s[4], s[5], s[6]);
            if (bytesRead < 1)
                break;
            if (s[0] != ";")
            {
                for (j = 1; j < 7; ++j)
                {
                    posOfSWG = s[j].Find("WGHSB");
                    if (posOfSWG > 0)
                    {
                        s[j].Replace(0, 6, "");
                        l = s[j].Length();
                        p = s[j].Find("_");
                        s[j].Replace(p, l - p, "");
                        slotNum[i] = s[j];
                        break;
                    }
                }
            }
            if (bytesRead < 1)
                break;
        }
        IO.Close(file1);
        cmd   = "rm /tmp/scratch.tmp ";
        cmdOk = SYS.Command(cmd);
    }

    for (i = 0; i < 4; ++i)
    {
        s = "";
        if (slotNum[i] != "x")
            if (IO.Exist("/ltx/testers/" + SYS.GetTesterName() + "/calfiles/awghsb-" + slotNum[i]))
            {
                file1 = IO.Open("/ltx/testers/" + SYS.GetTesterName() + "/calfiles/awghsb-" + slotNum[i], "r");
                UnsignedS byte;
                l     = 0;
                bytes = IO.Read(file1, str, BIG_ENDIAN_UNS32);
                IO.Close(file1);
                for (j = 0; j < 64; ++j)
                {
                    for (k = 0; k < 4; ++k)
                    {
                        byte = (str[j] >> (8 * (3 - k))) & 0xFF;
                        if (byte >= 0x30 and byte <= 0x39)
                        {
                            l += 1;
                            s[0] = s[0] + CONV.UnsignedToString(byte & 0xF);
                        }
                        else
                        {
                            l    = 0;
                            s[0] = "";
                        }
                        if (l >= 10)
                            break;
                    }
                    if (l >= 10)
                        break;
                }
            }
        calDates[i] = CONV.StringToUnsigned(s[0]);
    }

    return (MATH.Max(calDates));
}

UnsignedS IQModulatorCal::GetDragonRfCalDate()
{
    UnsignedS1D str(8);
    UnsignedS   calDate;
    IntS        bytes;
    IntS        file1;
    if (IO.Exist("/ltx/testers/" + SYS.GetTesterName() + "/calfiles/RF32Calibration"))
    {
        file1 = IO.Open("/ltx/testers/" + SYS.GetTesterName() + "/calfiles/RF32Calibration", "r");
        UnsignedS byte;
        bytes = IO.Read(file1, str, NO_CONVERT);
        IO.Close(file1);
        calDate = ((str[3] << 16) & 0xFFFF0000) + ((str[2] >> 16) & 0xFFFF);
    }
    return (calDate);
}

UnsignedM IQModulatorCal::GetChanNum(PinM Pin, IntM eraseSize)
{
    // get channel number from pin the hard way!

    SitesContext cxt(LOADED_SITES_TYPE);

    StringM srcChanStr;
    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si)
    {
        srcChanStr[*si] = Pin.GetChannelName(*si);
    }
    srcChanStr.Erase(0, eraseSize);

    UnsignedM srcChan;
    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si)
    {
        srcChan[*si] = UnsignedS(srcChanStr[*si]);
    }
    return (srcChan);
}

UnsignedS IQModulatorCal::PortIsOdd(const UnsignedS sPort)
{
    // return 1 if odd, 0 if even
    if (sPort % 2)
        return (1);
    return (0);
}

UnsignedM IQModulatorCal::GetGenNums(PinM SRC)
{
    // set deskew per site
    SitesContext cxt(LOADED_SITES_TYPE);

    UnsignedS srcGenI;
    UnsignedM srcGen;
    UnsignedM srcChan   = GetChanNum(SRC, 5);
    BoolS     firstOdd  = true;
    BoolS     firstEven = true;

    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si)
    {
        if (m_useSplitMode)
        {
            firstOdd  = true;
            firstEven = true;
        } // RF_GEN_SPLIT mode only uses gen 1 or 2
        if (PortIsOdd(srcChan[*si]))
        {
            if (firstOdd)
            {
                srcGen[*si] = 1;
                firstOdd    = false;
            }
            else
            {
                srcGen[*si] = 3;
            } // RF_GEN_PER_PORT mode
        }
        else
        {
            if (firstEven)
            {
                srcGen[*si] = 2;
                firstEven   = false;
            }
            else
            {
                srcGen[*si] = 4;
            } // RF_GEN_PER_PORT mode
        }
        srcGenI = srcGen[*si];
    }
    return (srcGen);
}

//};

        }; // namespace MDIQCALIBRATION
    }; // namespace APPS
};     // namespace UTL         
