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

#include "UTL_IQModulatorCalV2.h"
#include "UTL_IQModulatorCalDataV2.h"
#include "UTL_ModDemod.h"
#include <complex>
#include <cmath>

#include "UTL_ModDemodAveragingFilters.h"


namespace UTL {
    namespace APPS {
        namespace IQCALV2 {

BoolS           m_useSplitMode = false;
FloatM          m_timeSkewPs;
FloatM          m_phaseSkewDeg;
FloatM          m_ampDb;
StringS         IqCorrectionPathName;
IQModulatorCalx IQCX;

IQModulatorCalx::IQModulatorCalx()
{
    IntS i = 1;

    InitData();
}
IQModulatorCalx::~IQModulatorCalx() {}

IntS IQModulatorCalx::ReSample(const IntS &upSample, const IntS &downSample, const FloatS1D &inAry, FloatS1D &outAry)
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

IntS IQModulatorCalx::ReSampleM(const IntS &upSample, const IntS &downSample, const FloatM1D &inAry, FloatM1D &outAry)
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

IntS IQModulatorCalx::ReSampleCplx(const IntS &upSample, const IntS &downSample, const FloatM1D &inAry,
                                   FloatM1D &outAry)
{
    IntS     inSz = inAry.GetSize();
    FloatM1D s1(inSz / 2);
    IntS     outSz = outAry.GetSize();
    FloatM1D s2(outSz / 2);
    VP.Pick(inAry, 0, 2, s1, 0, 1, inSz / 2);
    ReSampleM(upSample, downSample, s1, s2);
    VP.Pick(s2, 0, 1, outAry, 0, 2, outSz / 2);
    VP.Pick(inAry, 1, 2, s1, 0, 1, inSz / 2);
    ReSampleM(upSample, downSample, s1, s2);
    VP.Pick(s2, 0, 1, outAry, 1, 2, outSz / 2);
    return (outSz);
}

IntS IQModulatorCalx::ReSampleCplx(const IntS &upSample, const IntS &downSample, const FloatS1D &inAry,
                                   FloatS1D &outAry)
{
    IntS     inSz = inAry.GetSize();
    FloatS1D s1(inSz / 2);
    IntS     outSz = outAry.GetSize();
    FloatS1D s2(outSz / 2);
    VP.Pick(inAry, 0, 2, s1, 0, 1, inSz / 2);
    ReSample(upSample, downSample, s1, s2);
    VP.Pick(s2, 0, 1, outAry, 0, 2, outSz / 2);
    VP.Pick(inAry, 1, 2, s1, 0, 1, inSz / 2);
    ReSample(upSample, downSample, s1, s2);
    VP.Pick(s2, 0, 1, outAry, 1, 2, outSz / 2);
    return (outSz);
}

IntS IQModulatorCalx::CreateMagPhasePredistortionArray(const PinM &srcPort, const FloatS rfFreq, int chirpIndex,
                                                       const FloatS demodRate, FloatM1D &distAry,
                                                       const BoolS &splitMode)
{
    int      i;
    int      j;
    int      k;
    int      length;
    int      localMaxBin;
    int      srcSz;
    int      msrSz;
    double   binFreq;
    double   splineOffset;
    FloatS   fourierFreq;
    FloatS   bandwidth;
    FloatM1D groupDelay;
    IntS     maxBin = IntS(chirpData[chirpIndex].maxBin);
    FloatS   sff    = FloatS(chirpData[chirpIndex].srcFourierFreq);

    fourierFreq = demodRate / (distAry.GetSize() / 2.0);
    bandwidth   = sff * maxBin;
    if (bandwidth > demodRate / 2)
        bandwidth = 0.99 * demodRate / 2;
    groupDelay.Resize(2 * (2 * maxBin + 1));
    groupDelayCartesian.Resize(2 * (2 * maxBin + 1));
    magPhaseErrorCartesian.Resize(2 * (2 * maxBin + 1));
    FloatM1D magPhaseErrorCartesianSim;
    magPhaseErrorCartesianSim.Resize(2 * (2 * maxBin + 1));
    // TIME.StartTimer ( );

    // RF.DisconnectTrigger( srcPort , DSP_TRIGGER_START, RF_MODULATION_I_Q,
    // RF_TONE_1);  //Not sure if I want this here??

    CorrectSystemGroupDelay1P(srcPort, srcPort, rfFreq, chirpIndex, groupDelay, groupDelayCartesian,
                              magPhaseErrorCartesian, splitMode);
    //    std::cout << "predistortion time " << chirpIndex << " \t" <<
    //    TIME.GetTimer ( ) << std::endl;
    //    TIME.StopTimer ( );

    FloatM1D iqOffset(2);
    FloatM1D cplxOne(2);
    cplxOne.SetValue(0, 1);
    iqOffset.SetValue(0, (magPhaseErrorCartesian[2 * maxBin - 2] + magPhaseErrorCartesian[2 * maxBin + 2]) / 2.0);
    iqOffset.SetValue(1, (magPhaseErrorCartesian[2 * maxBin - 1] + magPhaseErrorCartesian[2 * maxBin + 3]) / 2.0);
    IQCX.ComplexDivide(cplxOne, 0, 1, iqOffset, 0, 1, iqOffset, 0, 1, 1);
    IQCX.SComplexMultiply(iqOffset, magPhaseErrorCartesian, 0, 1, magPhaseErrorCartesian, 0, 1, 2 * maxBin + 1);
    IQCX.ComplexSet(cplxOne, 0, magPhaseErrorCartesian, maxBin, 1, 1);
    CompensateDragonRFSrcMagPhase(maxBin, chirpIndex, sff, magPhaseErrorCartesianSim);
    IQCX.ComplexDivide(magPhaseErrorCartesian, 0, 1, magPhaseErrorCartesianSim, 0, 1, magPhaseErrorCartesian, 0, 1,
                       2 * maxBin + 1);
    //       magPhaseErrorCartesian = magPhaseErrorCartesianSim;
    length       = distAry.GetSize(1);
    double ffloc = fourierFreq;
    localMaxBin  = int(bandwidth / ffloc);

    double *inptr, *zgarbage;
    double *calptr;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        magPhaseErrorCartesian[*siterator].GetPointers(inptr, zgarbage);
        distAry[*siterator].GetPointers(calptr, zgarbage);
        for (i = -localMaxBin; i < localMaxBin; ++i)
        {
            binFreq = ffloc * i;
            j       = 2 * roundf(0.5 + (binFreq + 0.0001) / sff) + 2 * maxBin - 2;

            splineOffset = -((sff * ((j)-2.0 * maxBin - 2)) / 2.0 - binFreq) / sff;

            calptr[2 * i + length / 2] =
                inptr[(j - 2) + 2] * (2.0 - splineOffset) + inptr[(j - 2) + 4] * (splineOffset - 1);
            calptr[2 * i + length / 2 + 1] =
                inptr[(j - 1) + 2] * (2.0 - splineOffset) + inptr[(j - 1) + 4] * (splineOffset - 1);
        }
    }
    IQCX.RotateM1D(length / 2, distAry);
    return (0);
}

IntS IQModulatorCalx::CorrectWaveformGeneral(const PinM &srcPort, const StringS &wfmName, FloatM1D &iArray,
                                             FloatM1D &qArray, const FloatS rfFreq, const FloatS ifFreq,
                                             const FloatS srcFiltFreq, const FloatS srcRate, const FloatS msrRate,
                                             const BoolS &splitMode)
{
    if (ReadWaveErrorFileGeneral(srcPort, wfmName, iArray, qArray, rfFreq, ifFreq, srcFiltFreq, srcRate, msrRate,
                                 splitMode))
    {

        FloatM1D cplxref;
        VSA.Math.InterleaveComplex(iArray, qArray, cplxref); // use the bb source waves as the reference

        IntS trys;
        for (trys = 4; 0 != (trys * CorrectWaveErrorGeneral(srcPort, srcPort, wfmName, cplxref, iArray, qArray, rfFreq,
                                                            ifFreq, srcFiltFreq, srcRate, msrRate, 5, splitMode));
             --trys)
            ;
        if (trys == 0)
        {
            std::cout << "IQMod Error Correction Failed after 4 trys" << std::endl;
            std::cout << "on waveform " + wfmName << std::endl;
            std::cout << "on pins " << srcPort << std::endl;
            std::cout << "from: IQModulatorCalx::CorrectWaveformGeneral" << std::endl;
        }
    }

    return (0);
}
IntS IQModulatorCalx::CorrectWaveErrorGeneral(const PinM &srcPort, const PinM &msrPort, const StringS &wfmName,
                                              FloatM1D &refAry, FloatM1D &iAry, FloatM1D &qAry, const FloatS rfFreq,
                                              const FloatS ifFreq, const FloatS srcFiltFreq, const FloatS srcRate,
                                              const FloatS msrRate, const UnsignedS m, const BoolS &splitMode)
{

    FloatM1D envelope;
    VSA.Math.PowerEnvelope(refAry, envelope);
    FloatS   integPeriod  = 4e3;
    unsigned integSamples = (unsigned)MATH.Round(integPeriod * srcRate);
    FloatM   refPower     = MATH.Average(envelope.Slice(0, integSamples - 1));
    unsigned blocks       = floor(envelope.GetSize() / integSamples);

    printf("Calibrating IQ Modulator at %f on Pin %s using filter %f\n", rfFreq.GetScalarValue(),
           static_cast<std::string>(srcPort.GetText()).c_str(), srcFiltFreq.GetScalarValue());

    // refPower.Print();
    unsigned endblock = 0;
    for (unsigned i = 0; i < blocks; i++)
    {
        FloatM sigpower = MATH.Average(envelope.Slice(i * integSamples, i * integSamples + integSamples - 1));
        //  printf(" Block = %u Power = ", i);sigpower.Print();

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if ((sigpower[*siterator] < refPower[*siterator] / 2 && i > endblock))
            {
                endblock             = i;
                refPower[*siterator] = 0.0;
            }
            //            else if ( i == blocks - 1  )      //had to back this out..jk
            //            {
            //                endblock= i+1;
            //                refPower[*siterator] = 0.0;
            //            }
        }
    }

    FloatS wavePeriod = (endblock * 2) * integPeriod;
    if (endblock > 250)
        wavePeriod = (endblock + 10) * integPeriod;

    wavePeriod.Print();

    UnsignedS resizeSamples = (unsigned)MATH.Round(wavePeriod * srcRate);
    if (resizeSamples > iAry.GetSize())
        resizeSamples = iAry.GetSize();

    // Save the iq arrays temporarily
    // Saving to file here because I was running out of memory....
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        StringS calPathStore = IqCorrectionPathName + "/iTemp_" + VSA.Math.SiteToString(*siterator);
        VSA.Math.WriteFloatArray(calPathStore, iAry[*siterator]);
        calPathStore = IqCorrectionPathName + "/qTemp_" + VSA.Math.SiteToString(*siterator);
        VSA.Math.WriteFloatArray(calPathStore, qAry[*siterator]);
    }

    UnsignedS oldRefSize = refAry.GetSize();
    UnsignedS oldInSize  = iAry.GetSize();

    refAry.Resize(resizeSamples * 2);
    iAry.Resize(resizeSamples);
    qAry.Resize(resizeSamples);

    BoolS enableVsaPlot = false;

    int       refSz;
    int       capSz;
    IntS      inSz;
    int       aSz;
    int       i;
    int       j;
    int       chirpIndex;
    UnsignedS k;
    UnsignedS k1;
    UnsignedS k2;
    // UnsignedS uCapDmod;

    IntS      msrSz    = 0;
    UnsignedS averages = 256;
    UnsignedS gcf;
    IntS      upSample;
    IntS      downSample;
    IntS      rat          = m;
    IntS      offsetBins   = (rat - 1) / 2;
    FloatS    srcLevel     = -3.0;
    FloatS    bbFilterFreq = 200e6;

    BoolS   True          = true;
    BoolS   False         = false;
    FloatS  digFilterFreq = ifFreq;
    StringS IDString      = "IQCALWAVEFORMV2)(*&^%%$##@!"; // wfmName;
    inSz                  = iAry.GetSize();
    refSz                 = refAry.GetSize();
    int initval           = 625; //(unsigned)MATH.Round((625.0/(double)  down))  *  down;
    // printf("Initval = %i\n", initval);
    //  for ( aSz = initval ; aSz < refSz ; aSz *= 2 );
    //  for ( aSz = 624 ; aSz < refSz ; aSz *= 2 );

    aSz = refSz;
    VSA.Math.NormalizeToRss(refAry);
    UnsignedS srcSz = aSz;
    capSz           = rat * int(0.5 + double(srcSz / 2) * msrRate / srcRate);
    ;
    FloatS moFreq = offsetBins * msrRate / capSz;
    IntS   ifBin  = capSz * (ifFreq + moFreq) / msrRate;

    FloatM1D distAry(int(0.5 + double(srcSz))); // asz

    FloatM1D outAry;

    PinM awgPins;
    PinM digPins;

    FloatM1D inErrAry(srcSz);
    FloatM1D inErrAcc(srcSz);
    FloatM1D inAryCplx(srcSz);
    FloatM1D inAryCplxCorr(srcSz);
    bool     datasaved = false;

    VP.Pick(iAry, 0, 1, inAryCplx, 0, 2, srcSz / 2);
    VP.Pick(qAry, 0, 1, inAryCplx, 1, 2, srcSz / 2);

    RfPowerSpectrum spectrum;
    spectrum.CreateFromCplxTime(refAry, srcRate, 10e3, 0.0);
    ObwResults obwr = spectrum.GetObw();

    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        if (CONV.dBmToVolts(obwr.OccupiedPowerdBm[*siterator], 50.0) < 0.001 ||
            std::isnan(CONV.dBmToVolts(obwr.OccupiedPowerdBm[*siterator], 50.0)))
        {
            fprintf(stderr, "IQModulatorCalx::CorrectWaveErrorGeneral->Error, array "
                            "has zero power\n");
            return (-1);
        }
    }

    FloatM bandwidthX    = obwr.OccupiedBandwidth;
    FloatS bwb           = 160e6;
    FloatS halfBandwidth = 85e6;
    chirpIndex           = IQC_CHIRP_AC160;
    if (bandwidthX < 100e6)
    {
        chirpIndex    = IQC_CHIRP_AC80;
        bwb           = 75e6;
        halfBandwidth = 41.5e6;
    }
    if (bandwidthX < 60e6)
    {
        chirpIndex    = IQC_CHIRP_AC40;
        bwb           = 40e6;
        halfBandwidth = 20e6;
    }
    if (bandwidthX < 30e6)
    {

        chirpIndex    = IQC_CHIRP_AC20;
        bwb           = 20e6;
        halfBandwidth = 10e6;
    }
    if (chirpIndex == IQC_CHIRP_AC160)
        printf("->Signal is 160MHz Bandwidth\n");
    if (chirpIndex == IQC_CHIRP_AC80)
        printf("->Signal is 80MHz Bandwidth\n");
    if (chirpIndex == IQC_CHIRP_AC40)
        printf("->Signal is 40MHz Bandwidth\n");
    if (chirpIndex == IQC_CHIRP_AC20)
        printf("->Signal is 20MHz Bandwidth\n");

    printf("->Calibrating over %i blocks\n", endblock);

    IntS   maxBin = IntS(chirpData[chirpIndex].maxBin);
    FloatS sff    = FloatS(chirpData[chirpIndex].srcFourierFreq);
    FloatS bw     = sff * maxBin;

    //   IntS                corBins = aSz * bw  /(bwb*1.33333333333)/ 2.0;
    IntS corBins = aSz * bw / (bwb * 2) / 2.0;

    // RF.DisconnectTrigger( srcPort , DSP_TRIGGER_START, RF_MODULATION_I_Q,
    // RF_TONE_1);  //Not sure if I want this here??

    printf("          0*******************100%%\n");
    printf("Progress: ");

    CreateMagPhasePredistortionArray(srcPort, rfFreq, chirpIndex, srcRate, distAry, splitMode);

    int                     kmax = 12;
    ModMovingAvgerageFilter slopeFilter;
    slopeFilter.SetNLimit(kmax / 3);
    FloatM prev = 0.0;

    OfdmEvmData acResults;
    FloatM      measuredEvm;
    IntS        trys = 0;

    FloatM1D errorVals(kmax);
    FloatM1D slopeVals(kmax);
    FloatM1D momVals(kmax);
    for (k = 0; k < kmax; ++k)

    {
        printf(".");
        if (k == 0)
        {
            SitesContext cxt(LOADED_SITES_TYPE);

            if (splitMode)
                RF.DefineSetup("IQ", srcPort, RF_SOURCE_MOD, RF_GEN_SPLIT);
            else
                RF.DefineSetup("IQ", srcPort, RF_SOURCE_MOD, RF_GEN_PER_PORT);
            RF.DefineSetup("IQ", srcPort, RF_MEASURE);
            RF.ResolveSetup("IQ");
            RF.SelectSetup("IQ");
        }
        RF.DefineWaveform(IDString, srcPort, srcRate, srcFiltFreq, RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);

        RF.LoadWaveform(IDString, iAry, qAry, false, RF_TONE_1);

        RF.SelectSetup("IQ");
        RF.EnableModulation(srcPort);
        RF.SetSource(srcPort, srcLevel, rfFreq, RF_PERFORMANCE_HIGH_SNR);
        RF.ConnectAWG(srcPort, RF_MODULATION_I_Q, RF_TONE_1);
        RF.SetMeasureUser(srcPort, RF_INCIDENT, -20.0, rfFreq - ifFreq, -moFreq, RF_FILTER_LOW_PASS, bbFilterFreq,
                          bbFilterFreq, RF_PERFORMANCE_HIGH_SNR);
        RF.SetDigitizer(srcPort, msrRate, capSz, msrRate, RF_HIGH_PRECISION, averages, RF_AVERAGE_UTP, 1, false);

        RF.SelectWaveform(IDString, srcPort, RF_MODULATION_I_Q, RF_TONE_1);

        RF.Prepare();
        RF.StartAWG(srcPort, RF_MODULATION_I_Q, RF_TONE_1);
        if (k < 1)
            TIME.Wait(20e-3); // first measure
        TIME.Wait(2e-3);

        RF.StartMeasure(srcPort);

        RF.SetTimeout((capSz / msrRate) * averages * 1.5);
        RF.Wait(srcPort);

        FloatM1D capAry(capSz);

        RF.ReadTimeDomain(srcPort, RF_DATA_RAW, capAry, UTL_VOID);

        outAry.Resize(distAry.GetSize());
        IQCX.ResequenceToCplx(capAry, outAry, ifBin, rat);

        // VSAPlotter::PLOT.BasicLine("IQCal", "TimeDomain", "capAry", capAry);
        FloatM maxtime = MATH.Max(capAry);
        FloatM mintime = MATH.Min(capAry);

        capAry.Clear(); // memory

        outAry = MATH.ComplexFFT(outAry);
        outAry = MATH.ComplexMultiply(outAry, distAry);
        outAry = MATH.InverseComplexFFT(outAry);

        UnsignedS Nv   = outAry.GetSize() / 2;
        FloatS    off  = srcRate / Nv;
        UnsignedS binz = (unsigned)MATH.Round(bwb / 2 / off);

        if (halfBandwidth > srcRate / 2.0)
            halfBandwidth = srcRate / 2.0;

#if 0
        refAry = MATH.ComplexFFT(refAry);
        refAry.Slice((int)(halfBandwidth/off)*2, refAry.GetSize()-((int)(halfBandwidth/off)*2)) = 0.0;
        refAry = MATH.InverseComplexFFT(refAry);
#endif

        FloatM errorval;

        // IQCX.RotateToReferenceJames ( corBins  ,binz, outAry , refAry , inErrAry,
        // errorval );
        errorval = IQCX.CalcTimeDomainError(corBins, outAry, refAry, inErrAry);
        outAry.Clear(); // again, memory issues
        errorVals.SetValue(k, errorval);

        // for(SiteIter siterat = ActiveSites.Begin();!siterat.End();++siterat)
        //{
        // if(isnan(errorval[*siterat]))
        //{

        // printf("NAN!\n");
        // if(!datasaved)
        //{
        // VSA.Math.WriteFloatArray("/u/jkondel/nanarray.bin", outAry);
        // datasaved = true;
        //}

        //}

        //}

        // errorval.Print();
        slopeFilter.AddValue(errorval - prev);
        prev = errorval;

        slopeVals.SetValue(k, slopeFilter.GetValue());
        momVals.SetValue(k, slopeFilter.GetMomentum());

        inErrAcc += inErrAry * (0.20 + 0.8 / (k + 1));
        inAryCplxCorr = inAryCplx + inErrAcc;
        VSA.Math.NormalizeToRss(inAryCplxCorr);

        VP.Pick(inAryCplxCorr, 0, 2, iAry, 0, 1, srcSz / 2);
        VP.Pick(inAryCplxCorr, 1, 2, qAry, 0, 1, srcSz / 2);

        if (maxtime > 0.97 || mintime < -0.97) // TODO:: Need a site loop for all of
                                               // this including the check below
        {
            srcLevel -= 1.0;
            k -= 1;
        }
        if (maxtime < 0.65 || mintime > -0.65)
        {
            srcLevel += 1.0;
            k -= 1;
        }
        //    if ( ( ( acResults.evm[SITE_1] > 0.55 ) || ( acResults.evm[SITE_2] ) >
        //    0.55 ) && ( k > 1 ) && ( trys < 7 ) )
        if (((acResults.evm[*ActiveSites.Begin()] > 0.55)) && (k > 1) && (trys < 7))
        {
            FloatM evm = acResults.evm;
            std::cout << "CalFail " << evm << " \t" << k << " \t" << trys << " \t" << srcPort << " \t" << rfFreq
                      << " \t" << std::endl;
            /*            VP.Pick ( inAryCplx , 0 , 2 , iAry , 0 , 1 , refSz / 2);
                        VP.Pick ( inAryCplx , 1 , 2 , qAry , 0 , 1 , refSz / 2);
                        inErrAcc = 0.0;
                        k = -1;*/
        }
        // std::cout <<"           "<<acResults.evm<<std::endl;
    }

    iAry.Resize(oldInSize);
    qAry.Resize(oldInSize);
    inErrAcc.Resize(oldInSize * 2);
    srcSz = oldInSize * 2;
    inSz  = iAry.GetSize();

    if (enableVsaPlot)
    {

        VSAPlotter::PLOT.BasicLine("ErrorValues", "errvals", "erv", errorVals);
        VSAPlotter::PLOT.BasicLine("ErrorValues", "errvals", "slv", slopeVals);
        VSAPlotter::PLOT.BasicLine("ErrorValues", "errvals", "mov", momVals);
    }

    printf("DONE!\n");

    printf("Initial Error Value : ");
    errorVals[0].Print();
    printf("Initial Error Slope : ");
    slopeVals[1].Print();
    printf("Final Error Value   : ");
    errorVals[kmax - 1].Print();
    printf("Final Error Slope   : ");
    slopeVals[kmax - 1].Print();
    // printf("Final Error Momentum: "); momVals[kmax-1].Print();
    printf("\n\n");

    IntS retval = 0;
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        // NAN is a blow up condition as well
        if (errorVals[*si][0] < errorVals[*si][kmax - 1] || std::isnan(errorVals[*si][kmax - 1]))
        {
            printf("Calibration FAILED!");
            printf("  Trying again\n");
            retval = 1;
        }
    }

    if (!retval)
    {
        IntS intRfFreq;
        intRfFreq = int(rfFreq * 1.0e-6);
        IntS intIfFreq;
        intIfFreq = int(ifFreq * 1.0e-3);
        IntS intFilt;
        intFilt           = int(srcFiltFreq * 1.0e-6);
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
            awgChanName[j] = awgPins.GetChannelName(*si);
            awgCalDate     = IQCX.GetAwghsbCalDate(awgChanName[j]);
            rfCalDate      = IQCX.GetDragonRfCalDate();

            StringS calPath = IqCorrectionPathName + "/IqCorr_" + wfmName + "_" + CONV.IntToString(intRfFreq) + "_" +
                              CONV.IntToString(intIfFreq) + "_" + CONV.IntToString(intFilt) + "_" + awgChanName[j] +
                              "_" + CONV.UnsignedToString(genNums[*si]) + "_" + CONV.UnsignedToString(splitMode);

            IntS file1 = IO.Open(calPath, "w");
            IO.Print(file1, "%d \n", uDate);
            IO.Print(file1, "%d \n", inSz * 2);
            for (i = 0; i < srcSz; ++i)
            {
                x = inErrAcc[*si][i];
                IO.Print(file1, "%f12 \n", x);
            }
            IO.Close(file1);
            ++j;
        }
    }
    else
    {

        // restore IQ arrays
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            FloatS1D tmp;
            StringS  calPathStore = IqCorrectionPathName + "/iTemp_" + VSA.Math.SiteToString(*siterator);
            VSA.Math.GetFloatArray(calPathStore, tmp);
            iAry[*siterator] = tmp;
            calPathStore     = IqCorrectionPathName + "/qTemp_" + VSA.Math.SiteToString(*siterator);
            VSA.Math.GetFloatArray(calPathStore, tmp);
            qAry[*siterator] = tmp;
        }
    }

    RF.DeleteWaveform(IDString);
    return (retval);
}
BoolS IQModulatorCalx::ReadWaveErrorFileGeneral(const PinM &srcPort, const StringS &wfmName, FloatM1D &iArray,
                                                FloatM1D &qArray, const FloatS rfFreq, const FloatS ifFreq,
                                                const FloatS srcFiltFreq, const FloatS srcRate, const FloatS msrRate,
                                                const BoolS &splitMode)
{

    int  i;
    int  j;
    int  chirpIndex;
    PinM awgPins;
    PinM digPins;
    int  inSz;
    inSz = 2 * iArray.GetSize();
    FloatM1D inErrAcc;
    inErrAcc.Resize(inSz, SV_CONTENT_LOSE);
    IntS intRfFreq;
    intRfFreq = int(rfFreq * 1.0e-6);
    IntS intIfFreq;
    intIfFreq         = int(ifFreq * 1.0e-3);
    UnsignedM genNums = GetGenNums(srcPort);
    RF.GetDSPLoopbackPins(srcPort, RF_MODULATION_Q, RF_TONE_1, awgPins, digPins);
    UnsignedS numValues;
    UnsignedS uTime = time(NULL);
    UnsignedS IqCalDate;
    UnsignedS awgCalDate;
    UnsignedS rfCalDate;
    FloatS    x;
    StringS1D awgChanName(4);
    j          = 0;
    IntS uDate = time(NULL);

    IntS intFilt;
    intFilt = (int)(srcFiltFreq * 1e-6); // int ( chirpData [ chirpIndex ].srcFilterFreq * 1.0e-6 );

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

        //  printf("Site: ");MD_MATH.SiteToString(*si).Print();
        //  printf("Awg Pins: ");awgPins.Print();
        //   printf("Gen Num: ");genNums[*si].Print();

        awgChanName[j] = awgPins.GetChannelName(*si);
        awgCalDate     = IQCX.GetAwghsbCalDate(awgChanName[j]);
        rfCalDate      = IQCX.GetDragonRfCalDate();

        IqCorrectionPathName =
            "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/IqCorrection/" + SYS.GetProgramFileName();
        if (IO.Exist(IqCorrectionPathName))
            ;
        else
        {
            SYS.Command("mkdir -p " + IqCorrectionPathName);
            SYS.Command("chmod 777 " + IqCorrectionPathName);
        }

        StringS calPath = IqCorrectionPathName + "/IqCorr_" + wfmName + "_" + CONV.IntToString(intRfFreq) + "_" +
                          CONV.IntToString(intIfFreq) + "_" + CONV.IntToString(intFilt) + "_" + awgChanName[j] + "_" +
                          CONV.UnsignedToString(genNums[*si]) + "_" + CONV.UnsignedToString(splitMode);
        if (IO.Exist(calPath))
        {
            IntS file1 = IO.Open(calPath, "r");
            IO.Scan(file1, "%u", IqCalDate);
            IO.Close(file1);
            if (IqCalDate < awgCalDate || IqCalDate < rfCalDate)
                return (true);
        }
        else
            return (true);

        IntS file1 = IO.Open(calPath, "r");
        IO.Scan(file1, "%u", IqCalDate);
        IO.Scan(file1, "%u", numValues);
        if (numValues != inSz)
            return (true);
        for (i = 0; i < numValues; ++i)
        {
            IO.Scan(file1, "%f", x);
            inErrAcc[*si][i] = x;
        }
        IO.Close(file1);
        ++j;
    }
    FloatM1D refAry;
    refAry.Resize(inSz);
    VP.Pick(iArray, 0, 1, refAry, 0, 2, inSz / 2);
    VP.Pick(qArray, 0, 1, refAry, 1, 2, inSz / 2);
    VSA.Math.NormalizeToRss(refAry);
    refAry += inErrAcc;
    VP.Pick(refAry, 0, 2, iArray, 0, 1, inSz / 2);
    VP.Pick(refAry, 1, 2, qArray, 0, 1, inSz / 2);
    return (false);

    return (0);
}

IntS IQModulatorCalx::CompensateDragonRFSrcMagPhase(int maxBin, int chirpIndex, FloatS &srcFourierFreq,
                                                    FloatM1D &magPhaseCartesianSimulated)
{
    FloatM1D magLineSimulated;
    FloatM1D phaseLineSimulated;
    magLineSimulated.Resize(2 * maxBin + 1);
    phaseLineSimulated.Resize(2 * maxBin + 1);
    FloatM cableLossFactor   = 0.000023;
    FloatM channelTiltFactor = 0.0000000015;
    FloatM phaseSlope        = 0.20;
    FloatM phaseCube         = -14.0;
    FloatM phaseFifth        = 34.0;
    FloatM binLevel;
    FloatM binPhase;
    FloatM binPhaseCenterMag   = 10.0;
    FloatM binPhaseCenterWidth = 1.0;
    FloatM x;
    int    k;
    FloatM filterModelMaxFreq = FloatS(chirpData[chirpIndex].srcFilterFreq) * 0.8;

    for (k = 0; k < 2 * maxBin + 1; ++k)
    {
        FloatM binFreq = (srcFourierFreq * (k - maxBin));
        if (binFreq != 0.0)
            binLevel = channelTiltFactor * binFreq + MATH.Pow(10.0, cableLossFactor * MATH.Sqrt(MATH.Abs(binFreq)));
        else
            binLevel = 1.0;
        magLineSimulated.SetValue(k, binLevel);
        x        = binFreq / filterModelMaxFreq;
        binPhase = phaseSlope * x + phaseCube * x * x * x + phaseFifth * x * x * x * x * x;
        phaseLineSimulated.SetValue(k, binPhase);
    }
    VP.Pick(magLineSimulated, 0, 1, magPhaseCartesianSimulated, 0, 2, (2 * maxBin + 1));
    VP.Pick(phaseLineSimulated, 0, 1, magPhaseCartesianSimulated, 1, 2, (2 * maxBin + 1));
    magPhaseCartesianSimulated = CONV.PolarToCartesian(magPhaseCartesianSimulated);
    return (0);
}

IntS IQModulatorCalx::CorrectSystemGroupDelay1P(const PinM &srcPort, const PinM &msrPort, const FloatS rfFreq,
                                                int chirpIndex, FloatM1D &groupDelaySaved,
                                                FloatM1D &groupDelayCartesian, FloatM1D &magPhaseErrorCartesian,
                                                const BoolS &splitMode)
{

    //  printf("Trace->CorrectSystemgroupDelay\n");
    // printf("->Using Chirp Index = %i\n", chirpIndex);

    int srcSz;
    int msrSz;
    int idx;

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
    FloatM1D  magLine;
    FloatM1D  magLineAcc;
    FloatM1D  magLineFinal;
    int       return_codes = 0;
    StringS   IDString     = "IqCalWfm";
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
    magLine.Resize(2 * maxBin + 1);
    magLineAcc.Resize(2 * maxBin + 1);
    magLineFinal.Resize(2 * maxBin + 1);
    iChirpAry.Resize(srcSz, SV_CONTENT_LOSE);
    qChirpAry.Resize(srcSz, SV_CONTENT_LOSE);
    FloatM   rbRfCalF;
    FloatM1D cplxErrWave;
    cplxErrWave.Resize(2 * srcSz);
    FloatM1D cplxSrcWave;
    cplxSrcWave.Resize(2 * srcSz);

    FloatM1D cplxOne(2);
    cplxOne.SetValue(0, 1.0);
    cplxOne.SetValue(1, 0.0);
    IQCX.ComplexSet(cplxOne, 0, cplxErrWave, 0, 1, srcSz);
    //    RF.DisconnectTrigger( srcPort ,DSP_TRIGGER_AWG_START ,RF_MODULATION_I_Q
    //    ,RF_TONE_1);
    phaseLineFinal = 0.0;
    magLineFinal   = 0.0;
    for (angle = 0.0; angle < 359.0; angle += angleIncrement)
    {
        printf(".");
        phaseLineAcc = 0.0;
        magLineAcc   = 0.0;
        for (k = 0; k < 16; ++k)
        {
            s = MakeChirpScaled(iChirpAry, qChirpAry, freqAry, FloatS(angle), chirpIndex, BoolS(true), BoolS(true),
                                BoolS(true), minBin, maxBin);
            VP.ComplexMultiply(freqAry, 1, cplxErrWave, 1, cplxSrcWave, 1, srcSz);
            cplxSrcWave = MATH.InverseComplexFFT(cplxSrcWave);
            VP.Pick(cplxSrcWave, 0, 2, iChirpAry, 0, 1, srcSz);
            VP.Pick(cplxSrcWave, 1, 2, qChirpAry, 0, 1, srcSz);
            MD_MATH.NormalizeToRss(iChirpAry, qChirpAry);

            FloatM par;
            VSA.Math.PeakToAverage(iChirpAry, qChirpAry, par);
            if (angle == 0.0 && k == 0)
            {

                if (splitMode)
                    RF.DefineSetup("IQ", srcPort, RF_SOURCE_MOD, RF_GEN_SPLIT);
                else
                    RF.DefineSetup("IQ", srcPort, RF_SOURCE_MOD, RF_GEN_PER_PORT);
                RF.DefineSetup("IQ", msrPort, RF_MEASURE);
                RF.ResolveSetup("IQ");
                RF.SelectSetup("IQ");
                RF.DisconnectTrigger(srcPort, DSP_TRIGGER_START, RF_MODULATION_I_Q,
                                     RF_TONE_1); // Not sure if I want this here??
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
            // RF.DisconnectTrigger( srcPort ,DSP_TRIGGER_AWG_START ,RF_MODULATION_I_Q
            // ,RF_TONE_1);
            //  RF.DisconnectTrigger( srcPort ,DSP_TRIGGER_AWG_START
            //  ,RF_MODULATION_I_Q ,RF_TONE_1);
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
            RotateM1D(mbo * 2, complexRf);
            cplxFreqData = 0.0;
            VP.Pick(complexRf, 0, mbs * 2, cplxFreqData, 2 * maxBin, 2, maxBin + 1);
            VP.Pick(complexRf, 1, mbs * 2, cplxFreqData, 2 * maxBin + 1, 2, maxBin + 1);
            VP.Pick(complexRf, 2 * msrSz - mbs * 2, -mbs * 2, cplxFreqData, 2 * maxBin - 2, -2, maxBin);
            VP.Pick(complexRf, 2 * msrSz - mbs * 2 + 1, -mbs * 2, cplxFreqData, 2 * maxBin - 1, -2, maxBin);

            VP.Pick(freqAry, 0, bsc, cplxFreqRef, 2 * maxBin, 2, maxBin + 1);
            VP.Pick(freqAry, 1, bsc, cplxFreqRef, 2 * maxBin + 1, 2, maxBin + 1);
            VP.Pick(freqAry, 2 * srcSz - bsc, -bsc, cplxFreqRef, 2 * maxBin - 2, -2, maxBin);
            VP.Pick(freqAry, 2 * srcSz - bsc + 1, -bsc, cplxFreqRef, 2 * maxBin - 1, -2, maxBin);

            RotateWaveToReference(cplxFreqData, cplxFreqRef);

            VP.ComplexDivide(cplxFreqData, 1, cplxFreqRef, 1, cplxFreqData, 1, 2 * maxBin + 1);
            cplxFreqData = CONV.CartesianToPolar(cplxFreqData);
            VP.Pick(cplxFreqData, 1, 2, phaseLine, 0, 1, 2 * maxBin + 1);
            VP.Pick(cplxFreqData, 0, 2, magLine, 0, 1, 2 * maxBin + 1);

            double  phaseOffset;
            double *pPhaseLine;
            double *zGarbage;

            j = int(maxBin * 2);
            for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
            {
                phaseLine[*si].GetPointers(pPhaseLine, zGarbage);
                phaseOffset = 0.0;
                for (i = 0; i < j; ++i)
                {
                    if (pPhaseLine[i + 1] + phaseOffset < pPhaseLine[i] - 180.0)
                        phaseOffset += 360.0;
                    else if (pPhaseLine[i + 1] + phaseOffset > pPhaseLine[i] + 180.0)
                        phaseOffset -= 360.0;
                    pPhaseLine[i + 1] += phaseOffset;
                }
            }

            /*            j = int ( 2 * maxBin );
                        for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
                            {
                            for ( i = 0  ; i < j  ; ++i )
                                {
                                if ( phaseLine [ *si ][i + 1 ] <  phaseLine [ *si ][ i
               ] - 180.0 )
                                    phaseLine[ *si ].Slice ( i + 1 , j ) = phaseLine[
               *si ].Slice ( i + 1 , j ) + 360.0;
                                else if ( phaseLine[ *si ] [ i + 1 ] >  phaseLine[ *si
               ] [ i ] + 180.0 )
                                    phaseLine[ *si ].Slice ( i + 1 , j ) = phaseLine[
               *si ].Slice ( i + 1 , j ) - 360.0;
                                }
                            }
                        phaseRef = MATH.BestFitLine ( phaseLine );
                        phaseLine = phaseLine - phaseRef;
            */
            i += 1;

            /*            for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
                            {
                            for ( i = 0  ; i < j  ; ++i )
                                {
                                if ( phaseLine[ *si ] [ i + 1 ] <  phaseLine [ *si ][
               i ] - 180.0 )
                                    phaseLine[ *si ].Slice ( i + 1 , j ) = phaseLine[
               *si ].Slice ( i + 1 , j ) + 360.0;
                                else if ( phaseLine[ *si ] [ i + 1 ] >  phaseLine [
               *si ][ i ] + 180.0 )
                                    phaseLine[ *si ].Slice ( i + 1 , j ) = phaseLine[
               *si ].Slice ( i + 1 , j ) - 360.0;
                                }
                            }
            */
            phaseRef  = MATH.BestFitLine(phaseLine);
            phaseLine = phaseLine - phaseRef;
            /*
                        for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
                            {
                            while ( phaseLine[ *si ] [ maxBin - maxBin / 8 ] >
               phaseLine[ *si ] [ maxBin + maxBin / 8 ] + 90.0 )
                                phaseLine[ *si ].Slice ( j / 2 , j ) = phaseLine[ *si
               ].Slice ( j / 2 , j ) + 180.0;
                                phaseRef = MATH.BestFitLine ( phaseLine );
                                phaseLine = phaseLine - phaseRef;
                            while ( phaseLine[ *si ] [ maxBin - maxBin / 8 ] <
               phaseLine [ *si ][ maxBin + maxBin / 8 ] - 90.0 )
                                phaseLine[ *si ].Slice ( j / 2 , j ) = phaseLine[ *si
               ].Slice ( j / 2 , j ) - 180.0;
                                phaseRef = MATH.BestFitLine ( phaseLine );
                                phaseLine = phaseLine - phaseRef;
                            }
            */
            phaseLineAcc += phaseLine;
            magLineAcc += magLine;
        }
        phaseLineAcc = phaseLineAcc / FloatM(double(k));
        //       printf ( " %f " , angle );
        phaseLineFinal += phaseLineAcc;
        magLineFinal += magLineAcc;
    }
    phaseLineFinal = phaseLineFinal * angleIncrement / 360.0;
    magLineFinal.SetValue(maxBin, (magLineFinal[maxBin - 1] + magLineFinal[maxBin + 1]) / 2.0);
    magLineFinal = MATH.Max(magLineFinal) / magLineFinal;

    groupDelaySaved     = phaseLineFinal;
    groupDelayCartesian = 1.0;
    VP.Pick(groupDelaySaved, 0, 1, groupDelayCartesian, 1, 2, 2 * maxBin + 1);
    VP.Pick(-groupDelaySaved, 0, 1, magPhaseErrorCartesian, 1, 2, 2 * maxBin + 1);
    VP.Pick(magLineFinal, 0, 1, magPhaseErrorCartesian, 0, 2, 2 * maxBin + 1);
    groupDelayCartesian    = CONV.PolarToCartesian(groupDelayCartesian);
    magPhaseErrorCartesian = CONV.PolarToCartesian(magPhaseErrorCartesian);
    magPhaseErrorCartesian.SetValue(2 * maxBin, 1);
    magPhaseErrorCartesian.SetValue(2 * maxBin + 1, 0);
    RF.DeleteWaveform(IDString);
    return (0);
}

IntS IQModulatorCalx::MakeChirpScaled(FloatM1D &iChirpAry, FloatM1D &qChirpAry, FloatM1D &freqAry, const FloatS angle,
                                      int chirpIndex, const BoolS upperSideband, const BoolS lowerSideband,
                                      const BoolS dcBin, const IntS minBin, const IntS maxBin)
{
    FloatM1D waveAry;
    int      srcSz;
    int      msrSz;
    SiteIter siterator;
    int      sitecount;
    double   as;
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
    msrSz              = (chirpData[chirpIndex].msrSz);
    as                 = (chirpData[chirpIndex].angleScalar);
    FloatS srcFiltFreq = FloatS(chirpData[chirpIndex].srcFilterFreq);

    freqAry.Resize(srcSz * 2, SV_CONTENT_LOSE);
    waveAry.Resize(srcSz * 2, SV_CONTENT_LOSE);

    FloatM1D inAry(2);
    inAry.SetValue(1, FloatM(angle));
    inAry.SetValue(0, 1.0);
    FloatS1D xAry(2);
    xAry[0] = 1.0;
    double *pxAry, *zgarbage;
    xAry.GetPointers(pxAry, zgarbage);
    FloatS1D fAry(srcSz * 2);
    double * pfAry;
    fAry.GetPointers(pfAry, zgarbage);
    FloatS1D yAry(srcSz * 2);
    double * pyAry;
    yAry.GetPointers(pyAry, zgarbage);
    int    kk;
    int    ii;
    int    ll;
    int    mm;
    FloatM angleScalar = FloatM(2.95);
    IntM   i           = IntM(2 * co);
    IntM   j           = i + 1;
    IntM   k;
    IntM   l;
    IntM   m;

    if (dcBin)
    {
        freqAry.Slice(i, j) = inAry;
    }

    if (upperSideband)
    {
        for (kk = minBin; kk <= maxBin; ++kk)
        {
            ll        = co * 2 + bsc * kk;
            mm        = ll + 1;
            pfAry[ll] = 1.0;
            pfAry[mm] = angle + double(kk * kk) / as;
        }
    }

    if (lowerSideband)
    {
        for (kk = minBin; kk <= maxBin; ++kk)
        {
            ll        = srcSz * 2 - (co * 2 + bsc * kk);
            mm        = ll + 1;
            pfAry[ll] = 1.0;
            pfAry[mm] = angle + double(kk * kk) / as;
        }
    }
    freqAry = CONV.PolarToCartesian(fAry);

    waveAry = MATH.InverseComplexFFT(freqAry);
    VP.Pick(waveAry, 0, 2, iChirpAry, 0, 1, srcSz);
    VP.Pick(waveAry, 1, 2, qChirpAry, 0, 1, srcSz);

    MD_MATH.NormalizeToRss(iChirpAry, qChirpAry);

    return (0);
}
IntS IQModulatorCalx::InitData()
{
    // printf("Trace->InitData()\n");
    // int sz = sizeof(chirpData)/sizeof(chirpDataStruct);
    // printf("Size Of ChirpData %i\n", sz);

    chirpData.clear();
    IntS             hummingBirdMultiplier = GetDigitizerType();
    chirpDataStructx tempdata;

    tempdata.srcFourierFreq   = IQC_10MHz_SRC_F_FREQ;
    tempdata.msrFourierFreq   = IQC_10MHz_MSR_F_FREQ;
    tempdata.maxBin           = IQC_10MHz_MAX_BIN;
    tempdata.minBin           = IQC_10MHz_MIN_BIN;
    tempdata.carrierOffsetBin = IQC_10MHz_CARRIER_OFFSET;
    tempdata.binSpacing       = IQC_10MHz_MOD_BIN_SPACING;
    tempdata.binSpacingCplx   = IQC_10MHz_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq    = IQC_10MHz_DIG_FREQ;
    tempdata.sourceFreq       = IQC_10MHz_SRC_FREQ;
    tempdata.msrSz            = IQC_10MHz_MSR_SZ;
    tempdata.srcSz            = IQC_10MHz_SRC_SZ;
    tempdata.angleScalar      = IQC_10MHz_ANGLE_SCALAR;
    tempdata.msrBinOffset     = IQC_10MHz_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing    = IQM_10MHz_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq    = IQC_10MHz_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq    = IQM_10MHz_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_LO]   = tempdata;

    tempdata.srcFourierFreq   = IQC_50MHz_SRC_F_FREQ;
    tempdata.msrFourierFreq   = IQC_50MHz_MSR_F_FREQ;
    tempdata.maxBin           = IQC_50MHz_MAX_BIN;
    tempdata.minBin           = IQC_50MHz_MIN_BIN;
    tempdata.carrierOffsetBin = IQC_50MHz_CARRIER_OFFSET;
    tempdata.binSpacing       = IQC_50MHz_MOD_BIN_SPACING;
    tempdata.binSpacingCplx   = IQC_50MHz_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq    = IQC_50MHz_DIG_FREQ;
    tempdata.sourceFreq       = IQC_50MHz_SRC_FREQ;
    tempdata.msrSz            = IQC_50MHz_MSR_SZ;
    tempdata.srcSz            = IQC_50MHz_SRC_SZ;
    tempdata.angleScalar      = IQC_50MHz_ANGLE_SCALAR;
    tempdata.msrBinOffset     = IQC_50MHz_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing    = IQM_50MHz_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq    = IQC_50MHz_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq    = IQM_50MHz_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_MD]   = tempdata;

    tempdata.srcFourierFreq   = IQC_100MHz_SRC_F_FREQ;
    tempdata.msrFourierFreq   = IQC_100MHz_MSR_F_FREQ;
    tempdata.maxBin           = IQC_100MHz_MAX_BIN;
    tempdata.minBin           = IQC_100MHz_MIN_BIN;
    tempdata.carrierOffsetBin = IQC_100MHz_CARRIER_OFFSET;
    tempdata.binSpacing       = IQC_100MHz_MOD_BIN_SPACING;
    tempdata.binSpacingCplx   = IQC_100MHz_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq    = IQC_100MHz_DIG_FREQ;
    tempdata.sourceFreq       = IQC_100MHz_SRC_FREQ;
    tempdata.msrSz            = IQC_100MHz_MSR_SZ;
    tempdata.srcSz            = IQC_100MHz_SRC_SZ;
    tempdata.angleScalar      = IQC_100MHz_ANGLE_SCALAR;
    tempdata.msrBinOffset     = IQC_100MHz_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing    = IQM_100MHz_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq    = IQC_100MHz_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq    = IQM_100MHz_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_HI]   = tempdata;

    tempdata.srcFourierFreq    = IQC_AC160_SRC_F_FREQ;
    tempdata.msrFourierFreq    = IQC_AC160_MSR_F_FREQ;
    tempdata.maxBin            = IQC_AC160_MAX_BIN;
    tempdata.minBin            = IQC_AC160_MIN_BIN;
    tempdata.carrierOffsetBin  = IQC_AC160_CARRIER_OFFSET;
    tempdata.binSpacing        = IQC_AC160_MOD_BIN_SPACING;
    tempdata.binSpacingCplx    = IQC_AC160_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq     = IQC_AC160_DIG_FREQ;
    tempdata.sourceFreq        = IQC_AC160_SRC_FREQ;
    tempdata.msrSz             = IQC_AC160_MSR_SZ;
    tempdata.srcSz             = IQC_AC160_SRC_SZ;
    tempdata.angleScalar       = IQC_AC160_ANGLE_SCALAR;
    tempdata.msrBinOffset      = IQC_AC160_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing     = IQM_AC160_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq     = IQC_AC160_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq     = IQM_AC160_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_AC160] = tempdata;

    tempdata.srcFourierFreq   = IQC_AC80_SRC_F_FREQ;
    tempdata.msrFourierFreq   = IQC_AC80_MSR_F_FREQ;
    tempdata.maxBin           = IQC_AC80_MAX_BIN;
    tempdata.minBin           = IQC_AC80_MIN_BIN;
    tempdata.carrierOffsetBin = IQC_AC80_CARRIER_OFFSET;
    tempdata.binSpacing       = IQC_AC80_MOD_BIN_SPACING;
    tempdata.binSpacingCplx   = IQC_AC80_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq    = IQC_AC80_DIG_FREQ;
    tempdata.sourceFreq       = IQC_AC80_SRC_FREQ;
    tempdata.msrSz            = IQC_AC80_MSR_SZ;
    tempdata.srcSz            = IQC_AC80_SRC_SZ;
    tempdata.angleScalar      = IQC_AC80_ANGLE_SCALAR;
    tempdata.msrBinOffset     = IQC_AC80_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing    = IQM_AC80_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq    = IQC_AC80_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq    = IQM_AC80_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_AC80] = tempdata;

    tempdata.srcFourierFreq   = IQC_AC40_SRC_F_FREQ;
    tempdata.msrFourierFreq   = IQC_AC40_MSR_F_FREQ;
    tempdata.maxBin           = IQC_AC40_MAX_BIN;
    tempdata.minBin           = IQC_AC40_MIN_BIN;
    tempdata.carrierOffsetBin = IQC_AC40_CARRIER_OFFSET;
    tempdata.binSpacing       = IQC_AC40_MOD_BIN_SPACING;
    tempdata.binSpacingCplx   = IQC_AC40_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq    = IQC_AC40_DIG_FREQ;
    tempdata.sourceFreq       = IQC_AC40_SRC_FREQ;
    tempdata.msrSz            = IQC_AC40_MSR_SZ;
    tempdata.srcSz            = IQC_AC40_SRC_SZ;
    tempdata.angleScalar      = IQC_AC40_ANGLE_SCALAR;
    tempdata.msrBinOffset     = IQC_AC40_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing    = IQM_AC40_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq    = IQC_AC40_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq    = IQM_AC40_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_AC40] = tempdata;

    tempdata.srcFourierFreq   = IQC_AC20_SRC_F_FREQ;
    tempdata.msrFourierFreq   = IQC_AC20_MSR_F_FREQ;
    tempdata.maxBin           = IQC_AC20_MAX_BIN;
    tempdata.minBin           = IQC_AC20_MIN_BIN;
    tempdata.carrierOffsetBin = IQC_AC20_CARRIER_OFFSET;
    tempdata.binSpacing       = IQC_AC20_MOD_BIN_SPACING;
    tempdata.binSpacingCplx   = IQC_AC20_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq    = IQC_AC20_DIG_FREQ;
    tempdata.sourceFreq       = IQC_AC20_SRC_FREQ;
    tempdata.msrSz            = IQC_AC20_MSR_SZ;
    tempdata.srcSz            = IQC_AC20_SRC_SZ;
    tempdata.angleScalar      = IQC_AC20_ANGLE_SCALAR;
    tempdata.msrBinOffset     = IQC_AC20_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing    = IQM_AC20_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq    = IQC_AC20_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq    = IQM_AC20_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_AC20] = tempdata;

    tempdata.srcFourierFreq    = IQC_LTE20_SRC_F_FREQ;
    tempdata.msrFourierFreq    = IQC_LTE20_MSR_F_FREQ;
    tempdata.maxBin            = IQC_LTE20_MAX_BIN;
    tempdata.minBin            = IQC_LTE20_MIN_BIN;
    tempdata.carrierOffsetBin  = IQC_LTE20_CARRIER_OFFSET;
    tempdata.binSpacing        = IQC_LTE20_MOD_BIN_SPACING;
    tempdata.binSpacingCplx    = IQC_LTE20_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq     = IQC_LTE20_DIG_FREQ;
    tempdata.sourceFreq        = IQC_LTE20_SRC_FREQ;
    tempdata.msrSz             = IQC_LTE20_MSR_SZ;
    tempdata.srcSz             = IQC_LTE20_SRC_SZ;
    tempdata.angleScalar       = IQC_LTE20_ANGLE_SCALAR;
    tempdata.msrBinOffset      = IQC_LTE20_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing     = IQM_LTE20_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq     = IQC_LTE20_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq     = IQM_LTE20_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_LTE20] = tempdata;

    tempdata.srcFourierFreq   = IQC_LTE5_SRC_F_FREQ;
    tempdata.msrFourierFreq   = IQC_LTE5_MSR_F_FREQ;
    tempdata.maxBin           = IQC_LTE5_MAX_BIN;
    tempdata.minBin           = IQC_LTE5_MIN_BIN;
    tempdata.carrierOffsetBin = IQC_LTE5_CARRIER_OFFSET;
    tempdata.binSpacing       = IQC_LTE5_MOD_BIN_SPACING;
    tempdata.binSpacingCplx   = IQC_LTE5_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq    = IQC_LTE5_DIG_FREQ;
    tempdata.sourceFreq       = IQC_LTE5_SRC_FREQ;
    tempdata.msrSz            = IQC_LTE5_MSR_SZ;
    tempdata.srcSz            = IQC_LTE5_SRC_SZ;
    tempdata.angleScalar      = IQC_LTE5_ANGLE_SCALAR;
    tempdata.msrBinOffset     = IQC_LTE5_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing    = IQM_LTE5_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq    = IQC_LTE5_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq    = IQM_LTE5_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_LTE5] = tempdata;

    tempdata.srcFourierFreq     = IQC_LTE5_2_SRC_F_FREQ;
    tempdata.msrFourierFreq     = IQC_LTE5_2_MSR_F_FREQ;
    tempdata.maxBin             = IQC_LTE5_2_MAX_BIN;
    tempdata.minBin             = IQC_LTE5_2_MIN_BIN;
    tempdata.carrierOffsetBin   = IQC_LTE5_2_CARRIER_OFFSET;
    tempdata.binSpacing         = IQC_LTE5_2_MOD_BIN_SPACING;
    tempdata.binSpacingCplx     = IQC_LTE5_2_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq      = IQC_LTE5_2_DIG_FREQ;
    tempdata.sourceFreq         = IQC_LTE5_2_SRC_FREQ;
    tempdata.msrSz              = IQC_LTE5_2_MSR_SZ;
    tempdata.srcSz              = IQC_LTE5_2_SRC_SZ;
    tempdata.angleScalar        = IQC_LTE5_2_ANGLE_SCALAR;
    tempdata.msrBinOffset       = IQC_LTE5_2_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing      = IQM_LTE5_2_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq      = IQC_LTE5_2_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq      = IQM_LTE5_2_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_LTE5_2] = tempdata;

    tempdata.srcFourierFreq    = IQC_LTE10_SRC_F_FREQ;
    tempdata.msrFourierFreq    = IQC_LTE10_MSR_F_FREQ;
    tempdata.maxBin            = IQC_LTE10_MAX_BIN;
    tempdata.minBin            = IQC_LTE10_MIN_BIN;
    tempdata.carrierOffsetBin  = IQC_LTE10_CARRIER_OFFSET;
    tempdata.binSpacing        = IQC_LTE10_MOD_BIN_SPACING;
    tempdata.binSpacingCplx    = IQC_LTE10_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq     = IQC_LTE10_DIG_FREQ;
    tempdata.sourceFreq        = IQC_LTE10_SRC_FREQ;
    tempdata.msrSz             = IQC_LTE10_MSR_SZ;
    tempdata.srcSz             = IQC_LTE10_SRC_SZ;
    tempdata.angleScalar       = IQC_LTE10_ANGLE_SCALAR;
    tempdata.msrBinOffset      = IQC_LTE10_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing     = IQM_LTE10_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq     = IQC_LTE10_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq     = IQM_LTE10_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_LTE10] = tempdata;

    tempdata.srcFourierFreq    = IQC_LTE15_SRC_F_FREQ;
    tempdata.msrFourierFreq    = IQC_LTE15_MSR_F_FREQ;
    tempdata.maxBin            = IQC_LTE15_MAX_BIN;
    tempdata.minBin            = IQC_LTE15_MIN_BIN;
    tempdata.carrierOffsetBin  = IQC_LTE15_CARRIER_OFFSET;
    tempdata.binSpacing        = IQC_LTE15_MOD_BIN_SPACING;
    tempdata.binSpacingCplx    = IQC_LTE15_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq     = IQC_LTE15_DIG_FREQ;
    tempdata.sourceFreq        = IQC_LTE15_SRC_FREQ;
    tempdata.msrSz             = IQC_LTE15_MSR_SZ;
    tempdata.srcSz             = IQC_LTE15_SRC_SZ;
    tempdata.angleScalar       = IQC_LTE15_ANGLE_SCALAR;
    tempdata.msrBinOffset      = IQC_LTE15_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing     = IQM_LTE15_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq     = IQC_LTE15_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq     = IQM_LTE15_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_LTE15] = tempdata;

    tempdata.srcFourierFreq     = IQC_CDMA2K_SRC_F_FREQ;
    tempdata.msrFourierFreq     = IQC_CDMA2K_MSR_F_FREQ;
    tempdata.maxBin             = IQC_CDMA2K_MAX_BIN;
    tempdata.minBin             = IQC_CDMA2K_MIN_BIN;
    tempdata.carrierOffsetBin   = IQC_CDMA2K_CARRIER_OFFSET;
    tempdata.binSpacing         = IQC_CDMA2K_MOD_BIN_SPACING;
    tempdata.binSpacingCplx     = IQC_CDMA2K_MOD_BIN_SPACING_CPLX;
    tempdata.digitizerFreq      = IQC_CDMA2K_DIG_FREQ;
    tempdata.sourceFreq         = IQC_CDMA2K_SRC_FREQ;
    tempdata.msrSz              = IQC_CDMA2K_MSR_SZ;
    tempdata.srcSz              = IQC_CDMA2K_SRC_SZ;
    tempdata.angleScalar        = IQC_CDMA2K_ANGLE_SCALAR;
    tempdata.msrBinOffset       = IQC_CDMA2K_MSR_BIN_OFFSET;
    tempdata.msrBinSpacing      = IQM_CDMA2K_MSR_BIN_SPACING;
    tempdata.msrOffsetFreq      = IQC_CDMA2K_MSR_OFFSET_FREQ;
    tempdata.srcFilterFreq      = IQM_CDMA2K_SRC_FILTER_FREQ;
    chirpData[IQC_CHIRP_CDMA2K] = tempdata;

    return (0);
}

IntS IQModulatorCalx::LinearRegessionXY(FloatM1D &xAry, FloatM1D &yAry, FloatM &slope, FloatM &offset)
{
    IntS   length = xAry.GetSize();
    FloatM xAvg   = MATH.Average(xAry);
    FloatM yAvg   = MATH.Average(yAry);
    FloatM xSum   = MATH.Sum(xAry);
    FloatM ySum   = MATH.Sum(yAry);
    FloatM xySum  = MATH.Sum(xAry * yAry);
    FloatM xSqSum = MATH.Sum(xAry * xAry);
    FloatM sxx    = xSqSum - (xSum * xSum / length);
    FloatM sxy    = xySum - (xSum * ySum / length);
    slope         = sxy / sxx;
    offset        = yAvg - slope * xAvg;
    return (0);
}

IntS IQModulatorCalx::RotateM1D(int shift, FloatM1D &inAry)
{
    int arySz;
    arySz = inAry.GetSize();
    while (shift < 0)
        shift += arySz;
    while (shift >= arySz)
        shift -= arySz;
    FloatM1D scratchAry(arySz);
    VP.Pick(inAry, shift, 1, scratchAry, 0, 1, arySz - shift);
    VP.Pick(inAry, 0, 1, scratchAry, arySz - shift, 1, shift);
    inAry = scratchAry;
    return (IntS(arySz));
}

IntS IQModulatorCalx::RotateS1D(int shift, FloatS1D &inAry)
{
    int arySz;
    arySz = inAry.GetSize();
    while (shift < 0)
        shift += arySz;
    while (shift >= arySz)
        shift -= arySz;
    if (shift == 0)
        return (0);
    FloatS1D scratchAry(arySz);
    if (arySz == 0)
        arySz = 0;
    VP.Pick(inAry, shift, 1, scratchAry, 0, 1, arySz - shift);
    VP.Pick(inAry, 0, 1, scratchAry, arySz - shift, 1, shift);
    inAry = scratchAry;
    return (IntS(arySz));
}

IntS IQModulatorCalx::GetDigitizerType()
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
        cmd   = "grep RF32MSB ./unison_config | grep DIGH > /tmp/scratch.tmp "; // unit test solution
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

UnsignedS IQModulatorCalx::GetAwghsbCalDate(StringS awgPinName)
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
    cmd     = "grep RFGEN /ltx/testers/" + SYS.GetTesterName() +
          "/pwrup/unison_config | grep _I | grep SWGHSB > /tmp/scratch.tmp ";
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

UnsignedS IQModulatorCalx::GetDragonRfCalDate()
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

UnsignedM GetChanNum(PinM Pin, IntM eraseSize)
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

UnsignedS PortIsOdd(const UnsignedS sPort)
{
    // return 1 if odd, 0 if even
    if (sPort % 2)
        return (1);
    return (0);
}

UnsignedM IQModulatorCalx::GetGenNums(PinM SRC)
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

IntS IQModulatorCalx::RotateWaveToReference(FloatM1D &inWave, FloatM1D &refWave)
{
    int       i;
    UnsignedS arySz = inWave.GetSize(1);
    FloatM1D  scrWave(arySz);
    FloatM1D  corWave(arySz);

    //    for ( i = 0 ; i < arySz ; i += 2 )
    //        {
    //        scrWave.SetValue ( i     ,  1.0 );
    //        scrWave.SetValue ( i + 1 , -1.0 );
    //        }
    FloatM1D cplxVal(2);
    cplxVal.SetValue(0, 1.0);
    cplxVal.SetValue(1, -1.0);
    IQCX.ComplexSet(cplxVal, 0, scrWave, 0, 1, arySz / 2);

    corWave = inWave * scrWave;
    VP.ComplexMultiply(refWave, 1, corWave, 1, corWave, 1, arySz / 2);
    corWave = MATH.InverseComplexFFT(corWave);
    IntM maxIndex;
    maxIndex = VP.IndexAbsMax(corWave, 1, arySz);
    inWave   = MATH.InverseComplexFFT(inWave);
    FloatS1D t(arySz);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        int s;
        s = -maxIndex[*si];
        s = 2 * (s / 2);
        t = inWave[*si];
        RotateS1D(s, t);
        inWave[*si] = t;
    }
    inWave = MATH.ComplexFFT(inWave);

    return (arySz);
}

IntS IQModulatorCalx::Derivative(FloatM1D &inAry, FloatM1D &dxAry)
{
    IntS     sz = inAry.GetSize(1);
    FloatM1D scrAry1(sz);
    FloatM1D scrAry2(sz, 0.0);
    FloatM1D scrAry3(sz / 2, -90.0);
    scrAry1 = MATH.ComplexFFT(inAry);
    scrAry1 = CONV.CartesianToPolar(scrAry1);
    VP.Pick(scrAry3, 0, 1, scrAry2, 1, 2, sz / 2);
    VP.Add(scrAry1, 1, scrAry2, 1, scrAry2, 1, sz);
    VP.GenerateRamp(double(sz / 4), -1.0, scrAry3, 1, sz / 4);
    RotateM1D(int(sz / 4), scrAry3);
    VP.GenerateRamp(0, 1.0, scrAry3, 1, sz / 4);
    VP.Mul(scrAry2, 2, scrAry3, 1, scrAry2, 2, sz / 2);
    scrAry2 = CONV.PolarToCartesian(scrAry2);
    dxAry   = MATH.InverseComplexFFT(scrAry2);
    return (sz);
}

// IntS ComplexRegression ( xAry , yAry , Reg
UnsignedS IQModulatorCalx::ComplexMultiply(FloatM1D &inAry1, UnsignedS offset1, UnsignedS increment1, FloatM1D &inAry2,
                                           UnsignedS offset2, UnsignedS increment2, FloatM1D &outAry, UnsignedS offset3,
                                           UnsignedS increment3, UnsignedS length)
{
    FloatM1D in1(length * 2);
    FloatM1D in2(length * 2);
    VP.Pick(inAry1, offset1 * 2, increment1 * 2, in1, 0, 2, length);
    VP.Pick(inAry1, offset1 * 2 + 1, increment1 * 2, in1, 1, 2, length);
    VP.Pick(inAry2, offset2 * 2, increment2 * 2, in2, 0, 2, length);
    VP.Pick(inAry2, offset2 * 2 + 1, increment2 * 2, in2, 1, 2, length);
    in1 = MATH.ComplexMultiply(in1, in2);
    VP.Pick(in1, 0, 2, outAry, offset3 * 2, increment3 * 2, length);
    VP.Pick(in1, 1, 2, outAry, offset3 * 2 + 1, increment3 * 2, length);
    return (length);
}

UnsignedS IQModulatorCalx::SComplexMultiply(FloatM1D &inAry1, FloatM1D &inAry2, UnsignedS offset2, UnsignedS increment2,
                                            FloatM1D &outAry, UnsignedS offset3, UnsignedS increment3, UnsignedS length)
{
    FloatM1D in1(length * 2);
    FloatM1D in2(length * 2);

    FloatM1D s(length);
    s = inAry1[0];
    VP.Pick(s, 0, 1, in1, 0, increment2 * 2, length);
    s = inAry1[1];
    VP.Pick(s, 0, 1, in1, 1, increment2 * 2, length);
    VP.Pick(inAry2, offset2 * 2, increment2 * 2, in2, 0, 2, length);
    VP.Pick(inAry2, offset2 * 2 + 1, increment2 * 2, in2, 1, 2, length);
    in1 = MATH.ComplexMultiply(in1, in2);
    VP.Pick(in1, 0, 2, outAry, offset3 * 2, increment3 * 2, length);
    VP.Pick(in1, 1, 2, outAry, offset3 * 2 + 1, increment3 * 2, length);
    return (length);
}

UnsignedS IQModulatorCalx::ComplexDivide(FloatM1D &inAry1, UnsignedS offset1, UnsignedS increment1, FloatM1D &inAry2,
                                         UnsignedS offset2, UnsignedS increment2, FloatM1D &outAry, UnsignedS offset3,
                                         UnsignedS increment3, UnsignedS length)
{
    FloatM1D in1(length * 2);
    FloatM1D in2(length * 2);
    VP.Pick(inAry1, offset1 * 2, increment1 * 2, in1, 0, 2, length);
    VP.Pick(inAry1, offset1 * 2 + 1, increment1 * 2, in1, 1, 2, length);
    VP.Pick(inAry2, offset2 * 2, increment2 * 2, in2, 0, 2, length);
    VP.Pick(inAry2, offset2 * 2 + 1, increment2 * 2, in2, 1, 2, length);
    in1 = MATH.ComplexDivide(in1, in2);
    VP.Pick(in1, 0, 2, outAry, offset3 * 2, increment3 * 2, length);
    VP.Pick(in1, 1, 2, outAry, offset3 * 2 + 1, increment3 * 2, length);
    return (length);
}

UnsignedS IQModulatorCalx::ComplexAdd(FloatM1D &inAry1, UnsignedS offset1, UnsignedS increment1, FloatM1D &inAry2,
                                      UnsignedS offset2, UnsignedS increment2, FloatM1D &outAry, UnsignedS offset3,
                                      UnsignedS increment3, UnsignedS length)
{
    FloatM1D in1(length * 2);
    FloatM1D in2(length * 2);
    VP.Pick(inAry1, offset1 * 2, increment1 * 2, in1, 0, 2, length);
    VP.Pick(inAry1, offset1 * 2 + 1, increment1 * 2, in1, 1, 2, length);
    VP.Pick(inAry2, offset2 * 2, increment2 * 2, in2, 0, 2, length);
    VP.Pick(inAry2, offset2 * 2 + 1, increment2 * 2, in2, 1, 2, length);
    VP.Add(in1, 1, in2, 1, in1, 1, length * 2);
    VP.Pick(in1, 0, 2, outAry, offset3 * 2, increment3 * 2, length);
    VP.Pick(in1, 1, 2, outAry, offset3 * 2 + 1, increment3 * 2, length);
    return (length);
}

UnsignedS IQModulatorCalx::ComplexSubtract(FloatM1D &inAry1, UnsignedS offset1, UnsignedS increment1, FloatM1D &inAry2,
                                           UnsignedS offset2, UnsignedS increment2, FloatM1D &outAry, UnsignedS offset3,
                                           UnsignedS increment3, UnsignedS length)
{
    FloatM1D in1(length * 2);
    FloatM1D in2(length * 2);
    VP.Pick(inAry1, offset1 * 2, increment1 * 2, in1, 0, 2, length);
    VP.Pick(inAry1, offset1 * 2 + 1, increment1 * 2, in1, 1, 2, length);
    VP.Pick(inAry2, offset2 * 2, increment2 * 2, in2, 0, 2, length);
    VP.Pick(inAry2, offset2 * 2 + 1, increment2 * 2, in2, 1, 2, length);
    VP.Sub(in1, 1, in2, 1, in1, 1, length * 2);
    VP.Pick(in1, 0, 2, outAry, offset3 * 2, increment3 * 2, length);
    VP.Pick(in1, 1, 2, outAry, offset3 * 2 + 1, increment3 * 2, length);
    return (length);
}
UnsignedS IQModulatorCalx::ComplexConjugate(FloatM1D &inAry, FloatM1D &outAry)
{
    int inSz;
    int outSz;
    inSz  = inAry.GetSize();
    outSz = outAry.GetSize();
    if (inSz == outSz)
    {
        VP.Pick(inAry, 0, 2, outAry, 0, 2, inSz / 2);
        FloatM1D sAry(inSz / 2);
        VP.Pick(inAry, 1, 2, sAry, 0, 1, inSz / 2);
        sAry = -sAry;
        VP.Pick(sAry, 0, 1, outAry, 1, 2, inSz / 2);
    }
    else
        outAry = 999.0;

    return (outSz - inSz);
}
UnsignedS IQModulatorCalx::ComplexSet(FloatM1D &inVal, int offset1, FloatM1D &outAry, int offset2, int increment2,
                                      int length)
{
    FloatM   s;
    FloatM1D scr(length);
    s = inVal[2 * offset1];
    VP.Set(s, scr, 1, length);
    VP.Pick(scr, 0, 1, outAry, offset2 * 2, increment2 * 2, length);
    s = inVal[2 * offset1 + 1];
    VP.Set(s, scr, 1, length);
    VP.Pick(scr, 0, 1, outAry, offset2 * 2 + 1, increment2 * 2, length);
    return (length);
}
UnsignedS IQModulatorCalx::ComplexSet(FloatS1D &inVal, int offset1, FloatS1D &outAry, int offset2, int increment2,
                                      int length)
{
    FloatS   s;
    FloatS1D scr(length);
    s = inVal[2 * offset1];
    VP.Set(s, scr, 1, length);
    VP.Pick(scr, 0, 1, outAry, offset2 * 2, increment2 * 2, length);
    s = inVal[2 * offset1 + 1];
    VP.Set(s, scr, 1, length);
    VP.Pick(scr, 0, 1, outAry, offset2 * 2 + 1, increment2 * 2, length);
    return (length);
}
UnsignedS IQModulatorCalx::ComplexSum(FloatM1D &outVal, UnsignedS offset1, FloatM1D &inAry, UnsignedS offset2,
                                      UnsignedS increment2, UnsignedS length)
{
    outVal.SetValue(offset1 * 2, VP.Sum(inAry, 2, length));
    FloatM1D s(length);
    VP.Pick(inAry, 1, 2, s, 0, 1, length);
    outVal.SetValue(offset1 * 2 + 1, MATH.Sum(s));
    return (length);
}

double IQModulatorCalx::AvgSegment(double *inAry, int indexStart, int indexStop)
{
    double avgVal;
    int    i;
    avgVal = 0.0;
    for (i = indexStart; i < indexStop; ++i)
        avgVal += inAry[i];
    avgVal /= (indexStop - indexStart);
    return (avgVal);
}
IntS IQModulatorCalx::RotateToReferenceJames(int spectrumSz, int correctSz, FloatM1D &inWave, FloatM1D &refWave,
                                             FloatM1D &errWave, FloatM &errval)
{
    int      j;
    int      i;
    FloatM1D cplxZero(2);
    cplxZero = 0.0;
    FloatM1D  polyAry(2);
    UnsignedS arySz = inWave.GetSize();
    FloatM1D  inSpectrum(arySz);
    FloatM1D  refSpectrum(arySz);
    FloatM1D  cplxSrcErr(arySz);
    FloatM1D  cplxSrcPolar(arySz);
    FloatM1D  refSpectrumMag(spectrumSz * 2 + 1);
    FloatM1D  refSpectrumPolar(arySz);
    FloatM1D  phaseErr(spectrumSz * 2 + 1);
    FloatM1D  refIndex(spectrumSz * 2 + 1);
    FloatM1D  phaseLine(spectrumSz * 2 + 1);
    FloatM1D  phaseErrScaled(spectrumSz * 2 + 1);
    FloatM1D  refIndexScaled(spectrumSz * 2 + 1);

    inSpectrum  = MATH.ComplexFFT(inWave);
    refSpectrum = MATH.ComplexFFT(refWave);
    RotateWaveToReference(inSpectrum, refSpectrum); // get close
    inWave = MATH.InverseComplexFFT(inSpectrum);

    cplxSrcPolar        = CONV.CartesianToPolar(inSpectrum);
    cplxSrcErr          = MATH.ComplexDivide(refSpectrum, inSpectrum + 1.0e-18);
    UnsignedS strtNull  = spectrumSz + 2;
    UnsignedS nullSteps = (arySz - spectrumSz * 2) / 2 - strtNull;

    //  cplxZero.Print();
    //  cplxSrcErr.Print();

    // printf("Here\n");
    IQCX.ComplexSet(cplxZero, 0, cplxSrcErr, strtNull, 1, nullSteps);
    // printf("ComplexSet\n");
    cplxSrcErr       = CONV.CartesianToPolar(cplxSrcErr);
    refSpectrumPolar = CONV.CartesianToPolar(refSpectrum);
    VP.Pick(cplxSrcErr, 1, 2, phaseErr, spectrumSz, 1, spectrumSz + 1);
    VP.Pick(cplxSrcErr, arySz - spectrumSz * 2 + 1, 2, phaseErr, 0, 1, spectrumSz);
    VP.Pick(refSpectrumPolar, 0, 2, refSpectrumMag, spectrumSz, 1, spectrumSz + 1);
    VP.Pick(refSpectrumPolar, arySz - spectrumSz * 2, 2, refSpectrumMag, 0, 1, spectrumSz);

    //  VSAPlotter::PLOT.BasicLine("AlignPhase", "PhaseAligtop ", "phaseErr",
    //  phaseErr);

    // VSAPlotter::PLOT.BasicLine("AlignPhase", "MagAlign", "refSpectrumMag",
    // refSpectrumMag);
    double  locAvg;
    double  phaseOffset;
    double *pPhaseErr;
    double *zGarbage;
    //        inAry[*siterator].GetPointers(inptr, zgarbage);

    j = int(spectrumSz * 2);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        phaseErr[*si].GetPointers(pPhaseErr, zGarbage);
        phaseOffset = 0.0;
        for (i = 0; i < j; ++i)
        {
            if (pPhaseErr[i + 1] + phaseOffset < pPhaseErr[i] - 180.0)
                phaseOffset += 360.0;
            else if (pPhaseErr[i + 1] + phaseOffset > pPhaseErr[i] + 180.0)
                phaseOffset -= 360.0;
            pPhaseErr[i + 1] += phaseOffset;
        }
    }

    IntM phStep = 360 * IntM(MATH.Average(phaseErr.Slice(int(0.9 * spectrumSz), int(1.1 * spectrumSz))) / 360);
    phaseErr -= phStep;
    phStep = IntM(MATH.Average(phaseErr.Slice(int(0.9 * spectrumSz), int(1.1 * spectrumSz))));
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        phaseErr[*si] =
            (phStep[*si] > 180 ? phaseErr[*si] - 360 : (phStep[*si] < -180 ? phaseErr[*si] + 360 : phaseErr[*si]));

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        phaseErr[*si].GetPointers(pPhaseErr, zGarbage);
        phaseOffset = 0.0;

        for (i = spectrumSz - 1; i <= j; ++i)
        {
            locAvg = AvgSegment(pPhaseErr, i - 100, i);
            if (pPhaseErr[i] - locAvg + phaseOffset < -180.0)
                phaseOffset += 360.0;
            else if (pPhaseErr[i] - locAvg + phaseOffset > 180.0)
                phaseOffset -= 360.0;
            pPhaseErr[i] += phaseOffset;
        }
        phaseOffset = 0.0;
        for (i = spectrumSz - 1; 0 < i; --i)
        {
            locAvg = AvgSegment(pPhaseErr, i, i + 100);
            if (pPhaseErr[i] - locAvg + phaseOffset < -180.0)
                phaseOffset += 360.0;
            else if (pPhaseErr[i] - locAvg + phaseOffset > 180.0)
                phaseOffset -= 360.0;
            pPhaseErr[i] += phaseOffset;
        }
        pPhaseErr[0] = locAvg;
    }

    FloatM avgLow;
    FloatM avgHi;
    FloatM upperLowerOffset = 0.0;

    // VSAPlotter::PLOT.BasicLine("AlignPhase", "PhaseAlign", "phaseErr",
    // phaseErr);
    // printf("Slice IndicesLow = %i  %i   \n",(spectrumSz - spectrumSz / 5
    // ),(spectrumSz - spectrumSz / 10));
    //  printf("Slice IndicesHigh = %i  %i   \n",(spectrumSz + spectrumSz / 10
    //  ),(spectrumSz + spectrumSz / 5));

    avgLow = MATH.Average(phaseErr.Slice(spectrumSz - spectrumSz / 5, spectrumSz - spectrumSz / 10));
    avgHi  = MATH.Average(phaseErr.Slice(spectrumSz + spectrumSz / 10, spectrumSz + spectrumSz / 5));

    // printf("UpperLowerOffset = ");upperLowerOffset.Print();

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        upperLowerOffset[*si] += (avgHi[*si] - avgLow[*si] > 180.0 ? 360 : avgLow[*si] - avgHi[*si] > 180.0 ? -360 : 0);
    VP.SAdd(upperLowerOffset, phaseErr, 1, phaseErr, 1, spectrumSz);
    phaseErr = phaseErr - upperLowerOffset;
    // VSAPlotter::PLOT.BasicLine("AlignPhase", "PhaseAlign", "phaseErrOffset",
    // phaseErr);

    VP.GenerateRamp(-spectrumSz, 1, refIndex, 1, spectrumSz * 2 + 1);
    // VSAPlotter::PLOT.BasicLine("AlignPhase", "PhaseAlignRamp",
    // "rampBeforeScale", refIndex);

    FloatM refPwr  = MATH.Average(refSpectrumMag);
    refIndexScaled = refIndex * refSpectrumMag / refPwr;
    phaseErrScaled = phaseErr * refSpectrumMag / refPwr;
    // VSAPlotter::PLOT.BasicLine("AlignPhase", "PhaseAlig ", "phaseErr",
    // phaseErr);

    //  VSAPlotter::PLOT.BasicLine("AlignPhase", "PhaseAlignScaled", "phaseErr",
    //  phaseErrScaled);
    // VSAPlotter::PLOT.BasicLine("AlignPhase", "PhaseAlignScaled", "refIndex",
    // refIndexScaled);
    FloatM   slope;
    FloatM   offset;
    FloatM1D reslice   = refIndexScaled; //.Slice(0, spectrumSz+correctSz/2);
    FloatM1D perrSlice = phaseErrScaled; //.Slice(0, spectrumSz+correctSz/2) ;

    // VSAPlotter::PLOT.BasicLine("AlignPhase", "PhaseAlignScaled", "phaseErr",
    // perrSlice);

    LinearRegessionXY(reslice, perrSlice, slope, offset);
    //  VSAPlotter::PLOT.BasicLine("AlignPhase", "PhaseAlignScaled", "refIndex",
    //  refIndexScaled );
    //  VSAPlotter::PLOT.BasicLine("AlignPhase", "PhaseAlignScaled", "perrsl",
    //  perrSlice*slope + offset );
    phaseLine = refIndex * slope + offset;

    // VSAPlotter::PLOT.BasicLine("AlignPhase", "PhaseAlignScaled", "phaseLine",
    // phaseLine);

    phaseErr        = phaseErr - phaseLine;
    FloatM maxPhase = MATH.Max(phaseErr);

    cplxSrcErr = 0.0;
    VP.Pick(phaseLine, 0, 1, cplxSrcErr, 1, 2, spectrumSz * 2 + 1);
    IQCX.RotateM1D(spectrumSz * 2, cplxSrcErr);
    cplxSrcPolar = cplxSrcPolar + cplxSrcErr;
    cplxSrcPolar = CONV.PolarToCartesian(cplxSrcPolar);
    cplxSrcPolar = MATH.InverseComplexFFT(cplxSrcPolar);
    MD_MATH.NormalizeToRss(cplxSrcPolar);
    MD_MATH.NormalizeToRss(refWave);

    // VSAPlotter::PLOT.BasicLine("Rotate", "timed", "ref", refWave);
    // VSAPlotter::PLOT.BasicLine("Rotate", "timed", "correctedCap",
    // cplxSrcPolar);

    // printf("Plottted\n");
    errWave = refWave - cplxSrcPolar * 1.00;

    FloatM1D powenv;
    FloatM1D powerr;
    VSA.Math.PowerEnvelope(refWave, powenv);
    VSA.Math.PowerEnvelope(errWave, powerr);

    FloatM sumpow = (MATH.Average(powenv));
    FloatM sumerr = (MATH.Average(powerr));
    //    FloatM rat = MATH.Sqrt(sumerr/sumpow)*13.11;;     //80MHz
    FloatM rat = MATH.Sqrt(sumerr / sumpow) * 40.82 * 0.38;
    ;

    //  rat.Print();

    errval = rat;

    FloatM errMet = (MATH.SumOfSquares(errWave) / MATH.SumOfSquares(refWave)) * 100;
    // printf("   Errmet: ");rat.Print();

    FloatM corr1   = MATH.Average(errWave * refWave) * 1e9;
    errWave        = refWave - cplxSrcPolar * 1.10;
    FloatM corr2   = MATH.Average(errWave * refWave) * 1e9;
    FloatM scalar1 = 1.0 + 0.10 * (corr1 / (corr1 - corr2));
    //   std::cout << scalar1 * 1000.0 << std::endl;
    errWave = refWave - cplxSrcPolar * scalar1;
    corr2   = MATH.Average(errWave * refWave) * 1e9;

    if ((MATH.Max(errWave[*ActiveSites.Begin()]) > 1.0))
        return (1);
    return (0);
}

IntS IQModulatorCalx::ResequenceToCplx(FloatM1D &capAry, FloatM1D &cplxAry, UnsignedS carrierBin, UnsignedS rat)
{
    UnsignedS capArySz  = capAry.GetSize();
    UnsignedS cplxArySz = cplxAry.GetSize();
    FloatM1D  capSpectrum(capArySz * 2);
    FloatM1D  cplxSpectrum(cplxArySz);
    capSpectrum = 0.0;
    VP.Pick(capAry, 0, 1, capSpectrum, 0, 2, capArySz);
    capSpectrum = MATH.ComplexFFT(capSpectrum);
    RotateM1D(carrierBin * 2, capSpectrum);
    UnsignedS cnt = (cplxArySz < capArySz / rat ? cplxArySz / 4 : capArySz / 4 / rat);
    VP.Pick(capSpectrum, 0, rat * 2, cplxSpectrum, 0, 2, cnt);
    VP.Pick(capSpectrum, 1, rat * 2, cplxSpectrum, 1, 2, cnt);
    VP.Pick(capSpectrum, (capArySz - rat) * 2, -rat * 2, cplxSpectrum, cplxArySz - 2, -2, cnt);
    VP.Pick(capSpectrum, (capArySz - rat) * 2 + 1, -rat * 2, cplxSpectrum, cplxArySz - 1, -2, cnt);
    cplxAry = MATH.InverseComplexFFT(cplxSpectrum);
    return (0);
}

UnsignedS IQModulatorCalx::GreatestCommonFactor(UnsignedS &inA, UnsignedS &inB)
{
    UnsignedS i;
    UnsignedS j;
    UnsignedS k;

    i = inA;
    j = inB;

    for (k = i % j; k > 0; k = i % j)
    {
        i = j;
        j = k;
    }
    return (j);
}
IntS IQModulatorCalx::Rotate(int shift, FloatM1D &inAry)
{
    int arySz;
    arySz = inAry.GetSize();
    while (shift < 0)
        shift += arySz;
    while (shift >= arySz)
        shift -= arySz;
    FloatM1D scratchAry(arySz);
    VP.Pick(inAry, shift, 1, scratchAry, 0, 1, arySz - shift);
    VP.Pick(inAry, 0, 1, scratchAry, arySz - shift, 1, shift);
    inAry = scratchAry;
    return (IntS(arySz));
}
FloatM IQModulatorCalx::CalcTimeDomainError(int spectrumSz, FloatM1D &inWave, FloatM1D &refWave, FloatM1D &errWave)
{
#if 1
    int      j;
    int      i;
    int      activeSz;
    FloatM1D cplxZero(2);
    cplxZero        = 0.0;
    UnsignedS arySz = inWave.GetSize();
    FloatM1D  inSpectrum(arySz);
    FloatM1D  refSpectrum(arySz);
    FloatM1D  cplxSrcErr(arySz);
    FloatM1D  cplxSrcPolar(arySz);
    FloatM1D  refSpectrumMag(spectrumSz * 2 + 1);
    FloatM1D  refSpectrumPolar(arySz);
    activeSz = spectrumSz;
    FloatM1D phaseErr(activeSz * 2 + 1);
    FloatM1D refIndex(activeSz * 2 + 1);
    FloatM1D phaseLine(activeSz * 2 + 1);
    inSpectrum  = MATH.ComplexFFT(inWave);
    refSpectrum = MATH.ComplexFFT(refWave);
    RotateWaveToReference(inSpectrum, refSpectrum); // get close
    inWave              = MATH.InverseComplexFFT(inSpectrum);
    cplxSrcPolar        = CONV.CartesianToPolar(inSpectrum);
    cplxSrcErr          = MATH.ComplexDivide(refSpectrum, inSpectrum + 1.0e-18);
    cplxSrcErr          = CONV.CartesianToPolar(cplxSrcErr);
    UnsignedS strtNull  = activeSz + 2;
    UnsignedS nullSteps = (arySz - activeSz * 2) / 2 - strtNull;
    IQCX.ComplexSet(cplxZero, 0, cplxSrcErr, strtNull, 1, nullSteps);
    refSpectrumPolar = CONV.CartesianToPolar(refSpectrum);
    VP.Pick(cplxSrcErr, 1, 2, phaseErr, activeSz, 1, activeSz + 1);
    VP.Pick(cplxSrcErr, arySz - activeSz * 2 + 1, 2, phaseErr, 0, 1, activeSz);
    VP.Pick(refSpectrumPolar, 0, 2, refSpectrumMag, spectrumSz, 1, spectrumSz + 1);
    VP.Pick(refSpectrumPolar, arySz - spectrumSz * 2, 2, refSpectrumMag, 0, 1, spectrumSz);

    double   refSpectrumSliceLevel;
    int      activeLow, activeHi;
    SiteIter si           = ActiveSites.Begin();
    refSpectrumSliceLevel = 0.31 * MATH.Max(refSpectrumMag[*si]); // set at -10dB to start
    double *ptr_refSpectrumMag;
    double *zGarbage;
    refSpectrumMag[*si].GetPointers(ptr_refSpectrumMag, zGarbage);
    for (i = 0; i < spectrumSz * 2 + 1; ++i)
        if (ptr_refSpectrumMag[i] > refSpectrumSliceLevel)
            break;
    activeLow = i;
    for (i = spectrumSz * 2; i > 0; --i)
        if (ptr_refSpectrumMag[i] > refSpectrumSliceLevel)
            break;
    activeHi = i;

    double  locAvg;
    double  phaseOffset;
    double *pPhaseErr;

    j = int(activeSz * 2);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        phaseErr[*si].GetPointers(pPhaseErr, zGarbage);
        phaseOffset = 0.0;
        for (i = activeLow; i < activeHi; ++i)
        {
            if (pPhaseErr[i + 1] + phaseOffset < pPhaseErr[i] - 180.0)
                phaseOffset += 360.0;
            else if (pPhaseErr[i + 1] + phaseOffset > pPhaseErr[i] + 180.0)
                phaseOffset -= 360.0;
            pPhaseErr[i + 1] += phaseOffset;
        }
    }

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        phaseErr[*si].GetPointers(pPhaseErr, zGarbage);
        phaseOffset = 0.0;
        for (i = activeLow + 101; i <= activeHi; ++i)
        {
            locAvg = AvgSegment(pPhaseErr, i - 100, i);
            if (pPhaseErr[i] - locAvg + phaseOffset < -180.0)
                phaseOffset += 360.0;
            else if (pPhaseErr[i] - locAvg + phaseOffset > 180.0)
                phaseOffset -= 360.0;
            pPhaseErr[i] += phaseOffset;
        }
        phaseOffset = 0.0;
        for (i = activeHi - 101; activeLow > i; --i)
        {
            locAvg = AvgSegment(pPhaseErr, i, i + 100);
            if (pPhaseErr[i] - locAvg + phaseOffset < -180.0)
                phaseOffset += 360.0;
            else if (pPhaseErr[i] - locAvg + phaseOffset > 180.0)
                phaseOffset -= 360.0;
            pPhaseErr[i] += phaseOffset;
        }
        pPhaseErr[0] = locAvg;
    }

    VP.GenerateRamp(-activeSz, 1, refIndex, 1, activeSz * 2 + 1);

    FloatM refPwr = 1.0; // MATH.Average ( refSpectrumMag.Slice ( activeLow , activeHi ) );

    FloatM   slope;
    FloatM   offset;
    FloatM1D refSlice = refIndex.Slice(activeLow, activeHi);
    FloatM1D phsSlice = phaseErr.Slice(activeLow, activeHi);

    VSAPlotter::PLOT.BasicLine("CorrectTimeDomain", "Alignment", "msrafter", phsSlice);

    LinearRegessionXY(refSlice, phsSlice, slope, offset);
    phaseLine = refIndex * slope + offset;
    phaseErr  = phaseErr - phaseLine;

    VSAPlotter::PLOT.BasicLine("CorrectTimeDomain", "Ohaser", "msrafter", phaseLine);

    int phaseLineSize = phaseLine.GetSize();
    int inarraySize   = refWave.GetSize() / 2; // real
    int deltasize     = inarraySize - phaseLineSize;

    // printf("In array size = %i   phase line size = %i\n", inarraySize,
    // phaseLineSize);

    cplxSrcErr = 0.0;
    VP.Pick(phaseLine, 0, 1, cplxSrcErr, 1, 2, spectrumSz * 2 + 1);

    FloatM firstPhaseValue = phaseLine[0];
    FloatM lastPhaseValue  = phaseLine[phaseLine.GetSize() - 1];

    // firstPhaseValue.Print();
    //  lastPhaseValue.Print();

    for (int i = phaseLine.GetSize() * 2 - 1;
         i < (cplxSrcErr.GetSize() - phaseLine.GetSize()) + phaseLine.GetSize() - 1; i += 2)
    {
        cplxSrcErr.SetValue(i, lastPhaseValue + 0.5 * slope * (i - phaseLine.GetSize() * 2 - 1));
    }
    for (int i = cplxSrcErr.GetSize() - 1;
         i > (cplxSrcErr.GetSize() - phaseLine.GetSize() * 2) + phaseLine.GetSize() - 1; i -= 2)
    {
        cplxSrcErr.SetValue(i, firstPhaseValue + 0.5 * slope * (i - cplxSrcErr.GetSize() - 1));
    }

    VSAPlotter::PLOT.BasicLine("CorrectTimeDomain", "asdf", "pol", cplxSrcPolar);
    VSAPlotter::PLOT.BasicLine("CorrectTimeDomain", "asdf", "err", cplxSrcErr);
    // printf("SSize = %i\n", spectrumSz  );

    IQCX.Rotate(spectrumSz * 2, cplxSrcErr);
    cplxSrcPolar = cplxSrcPolar + cplxSrcErr;
    cplxSrcPolar = CONV.PolarToCartesian(cplxSrcPolar);
    cplxSrcPolar = MATH.InverseComplexFFT(cplxSrcPolar);
    MD_MATH.NormalizeToRss(cplxSrcPolar);
    MD_MATH.NormalizeToRss(refWave);
    // errWave.Print();
    errWave        = refWave - cplxSrcPolar * 1.00;
    FloatM corr1   = MATH.Average(errWave * refWave) * 1e9;
    errWave        = refWave - cplxSrcPolar * 1.10;
    FloatM corr2   = MATH.Average(errWave * refWave) * 1e9;
    FloatM scalar1 = 1.0 + 0.10 * (corr1 / (corr1 - corr2));
    //   std::cout << scalar1 * 1000.0 << std::endl;
    errWave = refWave - cplxSrcPolar * scalar1;
    corr2   = MATH.Average(errWave * refWave) * 1e9;
    //    std::cout << scalar1 << corr2 << std::endl;
    FloatM residualError = MATH.Sqrt(MATH.SumOfSquares(errWave) / MATH.SumOfSquares(refWave));
    return (residualError);
#endif

#if 0
    int j;
    int i;
    int activeSz;
    FloatM1D cplxZero ( 2 );
    cplxZero = 0.0;
    FloatM1D polyAry ( 2 );
    UnsignedS arySz = inWave.GetSize ();
    FloatM1D inSpectrum ( arySz );
    FloatM1D refSpectrum ( arySz );
    FloatM1D cplxSrcErr ( arySz );
    FloatM1D cplxSrcPolar ( arySz );
    FloatM1D refSpectrumMag ( spectrumSz * 2 + 1);
    FloatM1D refSpectrumPolar ( arySz );
    activeSz = spectrumSz;
    FloatM1D phaseErr ( activeSz * 2 + 1  );
    FloatM1D refIndex ( activeSz * 2 + 1  );
    FloatM1D phaseLine ( activeSz * 2 + 1  );
    FloatM1D phaseErr2 ( spectrumSz * 2 + 1  );
    FloatM1D refIndex2 ( spectrumSz * 2 + 1  );
    FloatM1D phaseLine2 ( spectrumSz * 2 + 1  );
    FloatM1D phaseErrScaled ( activeSz * 2 + 1  );
    FloatM1D refIndexScaled ( activeSz * 2 + 1  );
    inSpectrum = MATH.ComplexFFT ( inWave );
    refSpectrum = MATH.ComplexFFT ( refWave );
    RotateWaveToReference ( inSpectrum , refSpectrum );  //get close
    inWave = MATH.InverseComplexFFT ( inSpectrum );
    cplxSrcPolar = CONV.CartesianToPolar ( inSpectrum );
    cplxSrcErr   = MATH.ComplexDivide ( refSpectrum+ 1.0e-18 , inSpectrum + 1.0e-18 );
    
   // VSA.Math.PhaseProfile(cplxSrcErr,PHASE_DEG, phaseErr);
    

    cplxSrcErr = CONV.CartesianToPolar ( cplxSrcErr );
    VP.Pick ( cplxSrcErr , 1 , 2 , phaseErr2 , spectrumSz , 1 , spectrumSz + 1 );
    VP.Pick ( cplxSrcErr , arySz - spectrumSz * 2 + 1 , 2 , phaseErr2 , 0 , 1 , spectrumSz );
    UnsignedS strtNull = activeSz + 2;
    UnsignedS nullSteps = ( arySz - activeSz * 2 ) / 2 - strtNull;
    IQCX.ComplexSet ( cplxZero , 0 , cplxSrcErr , strtNull , 1 , nullSteps );
    refSpectrumPolar = CONV.CartesianToPolar ( refSpectrum );
    VP.Pick ( cplxSrcErr , 1 , 2 , phaseErr , activeSz , 1 , activeSz + 1 );
    VP.Pick ( cplxSrcErr , arySz - activeSz * 2 + 1 , 2 , phaseErr , 0 , 1 , activeSz );
    VP.Pick ( refSpectrumPolar , 0 , 2 , refSpectrumMag , spectrumSz , 1 , spectrumSz + 1 );
    VP.Pick ( refSpectrumPolar , arySz - spectrumSz * 2  , 2 , refSpectrumMag , 0 , 1 , spectrumSz );

    double refSpectrumSliceLevel;
    int activeLow, activeHi;
    SiteIter si = ActiveSites.Begin();
    refSpectrumSliceLevel = 0.31 * MATH.Max ( refSpectrumMag [ *si ] ); // set at -15dB to start
    double *ptr_refSpectrumMag;
    double *zGarbage;
    refSpectrumMag[ *si ].GetPointers ( ptr_refSpectrumMag , zGarbage );
    for ( i = 0 ; i < spectrumSz * 2 + 1 ; ++i )
        if ( ptr_refSpectrumMag [ i ] > refSpectrumSliceLevel )
            break;
    activeLow = i;
    for ( i = spectrumSz * 2  ; i > 0 ; --i )
        if ( ptr_refSpectrumMag [ i ] > refSpectrumSliceLevel )
            break;
    activeHi = i;

    double locAvg;
    double phaseOffset;
    double *pPhaseErr;
//        inAry[*siterator].GetPointers(inptr, zgarbage);
  
    j = int ( activeSz * 2 );
    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        phaseErr[ *si ].GetPointers ( pPhaseErr , zGarbage );
        phaseOffset = 0.0;
        for ( i = activeLow  ; i < activeHi  ; ++i )
        {
            if ( pPhaseErr [i + 1 ] + phaseOffset <  pPhaseErr [ i ] - 180.0 )
                phaseOffset += 360.0;
            else if ( pPhaseErr [ i + 1 ] + phaseOffset >  pPhaseErr [ i ] + 180.0 )
                phaseOffset -= 360.0;
            pPhaseErr [i + 1 ] += phaseOffset;
        }
    }

    if ( false ) //activeLow < spectrumSz && spectrumSz < activeHi )
    {
        IntM phStep  = 360 * IntM ( MATH.Average ( phaseErr.Slice ( int ( 0.9 * activeSz ) , int ( 1.1 * activeSz ) ) ) / 360 );
        phaseErr -= phStep;
        phStep  = IntM ( MATH.Average ( phaseErr.Slice ( int ( 0.9 * activeSz ) , int ( 1.1 * activeSz ) ) ) );
        for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
            phaseErr [ *si ] = ( phStep [ *si ] > 180 ? phaseErr [ *si ] - 360 : ( phStep [ *si ] < -180 ? phaseErr [ *si ] + 360 : phaseErr [ *si ] ) );
    }
    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        phaseErr[ *si ].GetPointers ( pPhaseErr , zGarbage );
        phaseOffset = 0.0;

        for ( i = ( activeLow + activeHi ) / 2  ; i <= activeHi  ; ++i )
        {
            locAvg = AvgSegment ( pPhaseErr , i - 100 , i );
            if ( pPhaseErr [ i ] - locAvg + phaseOffset < - 180.0 )
                phaseOffset += 360.0;
            else if ( pPhaseErr [ i  ] - locAvg + phaseOffset > 180.0 )
                phaseOffset -= 360.0;
            pPhaseErr [ i ] += phaseOffset;
        }
        phaseOffset = 0.0;
        for ( i = ( activeLow + activeHi ) / 2 ; activeLow > i  ; --i )
        {
            locAvg = AvgSegment ( pPhaseErr , i , i + 100 );
            if ( pPhaseErr [i  ] - locAvg  + phaseOffset < - 180.0 )
                phaseOffset += 360.0;
            else if ( pPhaseErr [ i  ] - locAvg + phaseOffset > 180.0 )
                phaseOffset -= 360.0;
            pPhaseErr [ i ] += phaseOffset;
        }
        pPhaseErr [ 0 ] = locAvg;
    }

 


    /*
        FloatM avgLow;
        FloatM avgHi;
        FloatM upperLowerOffset = 0.0;
        avgLow = MATH.Average ( phaseErr.Slice ( activeSz - activeSz / 5 ,  activeSz - activeSz / 10 ) );
        avgHi =  MATH.Average ( phaseErr.Slice ( activeSz + activeSz / 10 ,  activeSz + activeSz / 5 ) );
        for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
            upperLowerOffset[ *si ] += ( avgHi [ *si ] - avgLow[ *si ] > 180.0 ?  360 :
                                         avgLow[ *si ] - avgHi [ *si ] > 180.0 ? -360 : 0 );
        VP.SAdd ( upperLowerOffset , phaseErr , 1 , phaseErr , 1 , activeSz );
        phaseErr = phaseErr - upperLowerOffset;

    */

    VP.GenerateRamp (  - activeSz   , 1 , refIndex  , 1 , activeSz   * 2 + 1 );
    VP.GenerateRamp (  - spectrumSz , 1 , refIndex2 , 1 , spectrumSz * 2 + 1 );
    
    

    
    

    FloatM refPwr = 1.0;//MATH.Average ( refSpectrumMag.Slice ( activeLow , activeHi ) );
    refIndexScaled = refIndex;// * refSpectrumMag / refPwr;
    phaseErrScaled = phaseErr;//* refSpectrumMag / refPwr;



    FloatM slope;
    FloatM offset;
    FloatM1D refSlice = refIndexScaled.Slice ( activeLow , activeHi );
    FloatM1D phsSlice = phaseErrScaled.Slice ( activeLow , activeHi );
    
    
 //Begin James changes
    VSAPlotter::PLOT.BasicLine("CorrectTimeDomain", "Alignment", "msr", phsSlice);
    FloatM1D phaseLessStep(phsSlice);
    for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
    
        unsigned window_width = 30;  
        double running_sum = 0.0;
        double avgz = 0.0;
        double work_var1, work_var2;
        int k = 0;
      
        for (i=1;i<window_width;i++)
        {
           //work_var1 = phaseLessStep[*si][i] - phaseLessStep[*si][i-1];
           //if (fabs(work_var1) > 180.0)
             while (fabs(phaseLessStep[*si][i] - phaseLessStep[*si][i-1]) > 180.0)
            {
                work_var1 = phaseLessStep[*si][i] + 360.0;
                work_var2 = phaseLessStep[*si][i] - 360.0;
                if (fabs(phaseLessStep[*si][i-1]-work_var1)< fabs(phaseLessStep[*si][i-1]-work_var2))
                {
                    phaseLessStep[*si][i] = phaseLessStep[*si][i] + 360.0;
                } else
                {
                    phaseLessStep[*si][i] = phaseLessStep[*si][i] - 360.0;
                }
            }
            running_sum +=phaseLessStep[*si][i];
        }

        for (i=window_width;i<phaseLessStep.GetSize();i++)
        {
            avgz = (running_sum/(float)(window_width+1));
            while(fabs(phaseLessStep[*si][i] - avgz) > 180.0)
            {

                work_var1 = phaseLessStep[*si][i] + 360.0;
                work_var2 = phaseLessStep[*si][i] - 360.0;
                if (fabs(phaseLessStep[*si][i-1]-work_var1)< fabs(phaseLessStep[*si][i-1]-work_var2))
                {
                    phaseLessStep[*si][i] = phaseLessStep[*si][i] + 360.0;
                } else
                {
                    phaseLessStep[*si][i] = phaseLessStep[*si][i] - 360.0;
                }

            }
            running_sum =0.0;
            for (k=i-window_width;k<=i;k++)
                running_sum += phaseLessStep[*si][k]; 
        }
       
    }
    
    phsSlice = phaseLessStep;
    
    //VSAPlotter::PLOT.BasicLine("CorrectTimeDomain", "Alignment", "reference", refSlice);
    VSAPlotter::PLOT.BasicLine("CorrectTimeDomain", "Alignment", "msrafter", phaseLessStep);
    
//end James Changes   


   refPwr = 1.0;//MATH.Average ( refSpectrumMag.Slice ( activeLow , activeHi ) );
    refIndexScaled = refIndex  * refSpectrumMag / refPwr;
    phaseErrScaled = phaseErr * refSpectrumMag / refPwr;



    LinearRegessionXY (  refSlice , phsSlice , slope , offset );
    phaseLine = refIndex * slope + offset;
    phaseErr = phaseErr - phaseLine ;
    phaseLine2 = refIndex2 * slope + offset;
    phaseErr2 = phaseErr2 - phaseLine2 ;
    FloatM maxPhase = MATH.Max ( phaseErr2 );

    cplxSrcErr = 0.0;
    VP.Pick ( phaseLine2 , 0 , 1 , cplxSrcErr , 1 , 2 , spectrumSz * 2 + 1 );
    IQCX.RotateM1D ( spectrumSz * 2 , cplxSrcErr );
    cplxSrcPolar = cplxSrcPolar + cplxSrcErr;
    cplxSrcPolar = CONV.PolarToCartesian ( cplxSrcPolar );
    cplxSrcPolar = MATH.InverseComplexFFT ( cplxSrcPolar );
    MD_MATH.NormalizeToRss( cplxSrcPolar );
    MD_MATH.NormalizeToRss( refWave );

    errWave = refWave - cplxSrcPolar *1.00 ;
    FloatM corr1 = MATH.Average ( errWave * refWave )*1e9;
    errWave = refWave - cplxSrcPolar *1.10 ;
    FloatM corr2 = MATH.Average ( errWave * refWave )*1e9;
    FloatM scalar1 = 1.0 + 0.10 * ( corr1 / ( corr1 - corr2 ));
//   std::cout << scalar1 * 1000.0 << std::endl;
    errWave = refWave - cplxSrcPolar * scalar1 ;
    corr2 = MATH.Average ( errWave * refWave )*1e9;
//    std::cout << scalar1 << corr2 << std::endl;
    FloatM residualError = MATH.Sqrt ( MATH.SumOfSquares ( errWave ) / MATH.SumOfSquares ( refWave ) );
    return ( residualError );
#endif
}
//}
IntS IQModulatorCalx::CorrectWaveform_LTE_General(const PinM &srcPort, const StringS &wfmName, FloatM1D &iAry,
                                                  FloatM1D &qAry, const FloatS rfFreq, const FloatS ifFreq,
                                                  const FloatS srcFiltFreq, const FloatS srcRate, const FloatS msrRate,
                                                  const BoolS &splitMode)
{
    InitData();

    if (ReadWaveErrorFile_LTE_General(srcPort, wfmName, iAry, qAry, rfFreq, ifFreq, srcFiltFreq, srcRate, msrRate,
                                      splitMode))
    {
        FloatM1D refAry;
        VSA.Math.InterleaveComplex(iAry, qAry, refAry); // use the bb source waves as the reference
        IntS trys;
        for (trys = 4; 0 != (trys * CorrectWaveError_LTE_General(srcPort, srcPort, wfmName, refAry, iAry, qAry, rfFreq,
                                                                 ifFreq, srcFiltFreq, srcRate, msrRate, 5, splitMode));
             --trys)
            ;
        if (trys == 0)
        {
            std::cout << "EVM Error Correction Failed after 4 trys" << std::endl;
            std::cout << "on waveform " + wfmName << std::endl;
            std::cout << "on pins " << srcPort << std::endl;
            std::cout << "from: IQModulatorCal::CorrectWaveform802_11General." << std::endl;
        }
    }
    return (0);
}

IntS IQModulatorCalx::CorrectWaveError_LTE_General(const PinM &srcPort, const PinM &msrPort, const StringS &wfmName,
                                                   FloatM1D &refAry, FloatM1D &iAry, FloatM1D &qAry,
                                                   const FloatS rfFreq, const FloatS ifFreq, const FloatS srcFiltFreq,
                                                   const FloatS srcRate, const FloatS msrRate, const UnsignedS m,
                                                   const BoolS &splitMode)
{
    InitData();
    BoolS enableVsaPlot = true;

    printf("Calibrating IQ Modulator at %f on Pin %s using filter %f\n", rfFreq.GetScalarValue(),
           static_cast<std::string>(srcPort.GetText()).c_str(), srcFiltFreq.GetScalarValue());

    int       refSz;
    int       capSz;
    IntS      inSz;
    int       aSz;
    int       i;
    int       j;
    int       chirpIndex;
    UnsignedS k;
    UnsignedS k1;
    UnsignedS k2;
    UnsignedS uCapDmod;
    UnsignedS dCapDmod;
    IntS      msrSz    = 0;
    UnsignedS averages = 256;
    UnsignedS gcf;
    IntS      upSample;
    IntS      downSample;
    IntS      rat          = m;
    IntS      offsetBins   = (rat - 1) / 2;
    FloatS    srcLevel     = -3.0;
    FloatS    bbFilterFreq = 200e6;

    //    LteCpType lteCp         = waveformData.cyclicPrefixType;
    BoolS   True          = true;
    BoolS   False         = false;
    FloatS  digFilterFreq = ifFreq;
    StringS IDString      = "IQCALWAVEFORMV2)(*&^%%$##@!";
    inSz                  = iAry.GetSize();
    refSz                 = refAry.GetSize(); // 2 * int ( 0.5 + float ( inSz ) * demodRate / srcRate );

    double   refSpectrumSliceLevel;
    int      activeLow, activeHi;
    SiteIter si            = ActiveSites.Begin();
    FloatM1D inputSpectrum = MATH.ComplexFFT(refAry);
    inputSpectrum          = CONV.CartesianToPolar(inputSpectrum);
    FloatM1D refSpectrumMag(refSz / 2);
    VP.Pick(inputSpectrum, 0, 2, refSpectrumMag, 0, 1, refSz / 2);
    IQCX.RotateM1D(refSz / 4, refSpectrumMag);
    refSpectrumSliceLevel = 0.31 * MATH.Max(refSpectrumMag[*si]); // set at -15dB to start
    double *ptr_refSpectrumMag;
    double *zGarbage;
    refSpectrumMag[*si].GetPointers(ptr_refSpectrumMag, zGarbage);
    for (i = 0; i < refSz / 2; ++i)
        if (ptr_refSpectrumMag[i] > refSpectrumSliceLevel)
            break;
    activeLow = i;
    for (i = refSz / 2; i > 0; --i)
        if (ptr_refSpectrumMag[i] > refSpectrumSliceLevel)
            break;
    activeHi         = i;
    FloatM refBw     = MATH.Abs(activeHi - refSz / 4) * srcRate / (refSz / 2);
    FloatM otherEdge = MATH.Abs(activeLow - refSz / 4) * srcRate / (refSz / 2);
    if (otherEdge > refBw)
        refBw = otherEdge;

    FloatM rmsError;
    for (aSz = 15360; aSz < refSz; aSz *= 2)
        ;
    FloatM1D filtAry(refSz);
    FloatM1D refAryA(aSz);
    FloatM1D cleanRef = refAry;
    GetFilter(filtAry, srcRate, refBw, 127);
    refAry = MATH.ComplexFFT(refAry);
    refAry = MATH.ComplexMultiply(refAry, filtAry);
    refAry = MATH.InverseComplexFFT(refAry);
    VSA.Math.NormalizeToRss(refAry);
    VP.Pick(refAry, 0, 1, refAryA, 0, 1, refSz);
    VSA.Math.NormalizeToRss(refAryA);
    FloatM1D iAryA(aSz / 2);
    FloatM1D qAryA(aSz / 2);
    VP.Pick(refAryA, 0, 2, iAryA, 0, 1, aSz / 2); //
    VP.Pick(refAryA, 1, 2, qAryA, 0, 1, aSz / 2);
    uCapDmod = int(srcRate);
    dCapDmod = int(srcRate);
    gcf      = IQCX.GreatestCommonFactor(uCapDmod, dCapDmod);
    uCapDmod /= gcf;
    dCapDmod /= gcf;
    UnsignedS srcSz = aSz * uCapDmod / dCapDmod;
    //    IntS srcSz = refSz;
    FloatM1D refArySrc(srcSz);
    FloatM1D iArySrc(srcSz / 2);
    FloatM1D qArySrc(srcSz / 2);
    IQCX.ReSampleCplx(uCapDmod, dCapDmod, refAryA,
                      refArySrc); // scales then fits at start of src A sz array.
    VSA.Math.NormalizeToRss(refArySrc);
    VP.Pick(refArySrc, 0, 2, iArySrc, 0, 1, srcSz / 2); //
    VP.Pick(refArySrc, 1, 2, qArySrc, 0, 1, srcSz / 2);
    capSz = rat * int(0.5 + float(srcSz / 2) * msrRate / srcRate);
    ;
    FloatS moFreq = offsetBins * msrRate / capSz;
    IntS   ifBin  = capSz * (ifFreq + moFreq) / msrRate;

    FloatM1D capAry(capSz);
    FloatM1D oldCapAry(capSz);
    FloatM1D distAry(aSz);
    FloatM1D outAry(aSz);
    FloatM1D errAry(aSz);
    PinM     awgPins;
    PinM     digPins;

    FloatM1D inErrAry(srcSz);
    FloatM1D inErrAcc(srcSz);
    FloatM1D inAryCplx(srcSz);
    FloatM1D inAryCplxCorr(srcSz);
    VSA.Math.NormalizeToRss(iAry, qAry);
    VP.Pick(iArySrc, 0, 1, inAryCplx, 0, 2, srcSz / 2);
    VP.Pick(qArySrc, 0, 1, inAryCplx, 1, 2, srcSz / 2);
    //    IQCX.ReSampleCplx ( 4 , 3 , inAryCplx , refAry );

    chirpIndex = (srcFiltFreq > 50.0e6 ? IQC_CHIRP_HI : srcFiltFreq > 10.0e6 ? IQC_CHIRP_MD : IQC_CHIRP_LO);

    IntS   maxBin  = IntS(chirpData[chirpIndex].maxBin);
    FloatS sff     = FloatS(chirpData[chirpIndex].srcFourierFreq);
    FloatS bw      = sff * maxBin;
    IntS   corBins = 0.98 * aSz / 4.0;

    //   VSA.HW.SourceWaveform ( srcPort , "ChirpWave" , rfFreq , srcLevel -0.0 ,
    //   iArySrc , qArySrc , srcRate , srcFiltFreq , true );
    //    RF.DisconnectTrigger( srcPort , DSP_TRIGGER_START, RF_MODULATION_I_Q,
    //    RF_TONE_1);

    RF.SetTimeout(1.0);
    // TIME.StartTimer ( );

    printf("          0*******************100%%\n");
    printf("Progress: ");

    CreateMagPhasePredistortionArray(srcPort, rfFreq, chirpIndex, srcRate, distAry, splitMode);

    //    std::cout << "predistortion time " << chirpIndex << " \t" <<
    //    TIME.GetTimer ( ) << std::endl;
    //    TIME.StopTimer ( );
    int                     kmax = 12;
    ModMovingAvgerageFilter slopeFilter;
    slopeFilter.SetNLimit(kmax / 3);
    FloatM prev = 0.0;

    FloatM1D errorVals(kmax);
    FloatM1D slopeVals(kmax);
    FloatM1D momVals(kmax);

    LteEvmData acResults;
    FloatM     measuredEvm;
    IntS       trys = 0;
    for (k = 0; k < kmax; ++k)
    {
        printf(".");

        if (k == 0)
        {

            SitesContext cxt(LOADED_SITES_TYPE);

            if (splitMode)
                RF.DefineSetup("IQ", srcPort, RF_SOURCE_MOD, RF_GEN_SPLIT);
            else
                RF.DefineSetup("IQ", srcPort, RF_SOURCE_MOD, RF_GEN_PER_PORT);
            RF.DefineSetup("IQ", srcPort, RF_MEASURE);
            RF.ResolveSetup("IQ");
            RF.SelectSetup("IQ");

            //
            //            RF.DefineSetup  ( "IQ" , srcPort , RF_SOURCE_MOD ,
            //            RF_GEN_PER_PORT );
            //            RF.DefineSetup  ( "IQ" , srcPort , RF_MEASURE );
            //            RF.ResolveSetup ( "IQ" );
            //            RF.SelectSetup  ( "IQ" );
        }
        RF.DefineWaveform(IDString, srcPort, srcRate, srcFiltFreq, RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);
        if (srcRate < 30.0e6)
        {
            iArySrc *= 0.8;
            qArySrc *= 0.8;
        }
        RF.LoadWaveform(IDString, iArySrc, qArySrc, RF_TONE_1);
        RF.SelectSetup("IQ");
        RF.EnableModulation(srcPort);
        RF.SetSource(srcPort, srcLevel, rfFreq, RF_PERFORMANCE_HIGH_SNR);
        RF.ConnectAWG(srcPort, RF_MODULATION_I_Q, RF_TONE_1);
        RF.SetMeasureUser(srcPort, RF_INCIDENT, -20.0, rfFreq - ifFreq, -moFreq, RF_FILTER_LOW_PASS, bbFilterFreq,
                          bbFilterFreq, RF_PERFORMANCE_HIGH_SNR);
        RF.SetDigitizer(srcPort, msrRate, capSz, msrRate, RF_HIGH_PRECISION, averages, RF_AVERAGE_UTP, 1, false);
        //        RF.SetDigitizer     ( srcPort , msrRate , capSz ,
        //        DSP_FILTER_BANDPASS, digFilterFreq  , RF_HIGH_PRECISION , averages
        //        , RF_AVERAGE_UTP, averages , False , True , False );
        //        DSP.SetFilter ( IDString , DSP_FILTER_BANDPASS , digFilterFreq );
        RF.SelectWaveform(IDString, srcPort, RF_MODULATION_I_Q, RF_TONE_1);
        RF.Prepare();
        RF.StartAWG(srcPort, RF_MODULATION_I_Q, RF_TONE_1);
        if (k < 1)
            TIME.Wait(20e-3); // first measure
        TIME.Wait(2e-3);
        RF.SetTimeout((capSz / msrRate) * averages * 1.5);
        RF.StartMeasure(srcPort);
        oldCapAry = capAry;

        RF.Wait(srcPort);
        //  printf("GOT HERE|n");
        RF.ReadTimeDomain(srcPort, RF_DATA_RAW, capAry, UTL_VOID);
        //  printf("REad time domain\n");
        IQCX.ResequenceToCplx(capAry, outAry, ifBin, rat);

        RfPowerSpectrum spec;
        spec.CreateFromCplxTime(outAry, srcRate, 10e3, 0.0);
        spec.Plot();

        //        outAry = MATH.ComplexFFT ( outAry );
        //        outAry = MATH.ComplexMultiply ( outAry , distAry );
        //        outAry = MATH.InverseComplexFFT ( outAry );

        //   LteTrigger myTrigger = LTE_FREE_RUN;
        //        VSA.LTE.Evm ( outAry , waveformData , myTrigger , 0 , demodRate ,
        //        acResults , enableVsaPlot , wfmName );
        //        VSA.LTE.UplinkEvm ( outAry , cleanRef , lteBW , lteCp , myTrigger
        //        , 0 , demodRate , acResults , enableVsaPlot , wfmName );

        //        VSA.DOT11.AC.Evm ( outAry , refAry , chanType , AMP_OFF_PHASE_ON ,
        //        0.0 , demodRate , LONG_TRAINING_ONLY , DOT11_FREE_RUN ,
        //        acResults ,enableVsaPlot );
        rmsError = IQCX.CalcTimeDomainError(corBins, outAry, refAryA, errAry);
        // rmsError.Print();
        //       IQCX.RotateToReference ( corBins , outAry , refAryA , errAry );

        slopeFilter.AddValue(rmsError - prev);
        prev = rmsError;
        // sometimes the first loop through will re-range and run through 2x
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if (rmsError[*siterator] > errorVals[*siterator][k])
                errorVals[*siterator][k] = rmsError[*siterator];
        }
        // errorVals.SetValue(k, rmsError);

        slopeVals.SetValue(k, slopeFilter.GetValue());
        momVals.SetValue(k, slopeFilter.GetMomentum());

        IQCX.ReSampleCplx(uCapDmod, dCapDmod, errAry, inErrAry);
        inErrAcc += inErrAry * (0.20 + 0.8 / (k + 1));
        inAryCplxCorr = inAryCplx + inErrAcc;
        VSA.Math.NormalizeToRss(inAryCplxCorr);
        VP.Pick(inAryCplxCorr, 0, 2, iArySrc, 0, 1, srcSz / 2);
        VP.Pick(inAryCplxCorr, 1, 2, qArySrc, 0, 1, srcSz / 2);
        if (MATH.Max(capAry) > 0.97 || MATH.Min(capAry) < -0.97)
        {
            srcLevel -= 1.0;
            k -= 1;
        }
        if (MATH.Max(capAry) < 0.65 || MATH.Min(capAry) > -0.65)
        {
            srcLevel += 1.0;
            k -= 1;
        }
        if (((rmsError[*ActiveSites.Begin()] > 0.55)) && (k > 1) && (trys < 7))
        {
            FloatM evm = rmsError;
            std::cout << "CalFail " << evm << " \t" << k << " \t" << trys << " \t" << srcPort << " \t" << rfFreq
                      << " \t" << std::endl;
            /*            VP.Pick ( inAryCplx , 0 , 2 , iAry , 0 , 1 , refSz / 2);
                        VP.Pick ( inAryCplx , 1 , 2 , qAry , 0 , 1 , refSz / 2);
                        inErrAcc = 0.0;
                        k = -1;*/
        }
    }
    printf("DONE!\n");

    printf("Initial Error Value : ");
    errorVals[0].Print();
    printf("Initial Error Slope : ");
    slopeVals[1].Print();
    printf("Final Error Value   : ");
    errorVals[kmax - 1].Print();
    printf("Final Error Slope   : ");
    slopeVals[kmax - 1].Print();
    // printf("Final Error Momentum: "); momVals[kmax-1].Print();
    printf("\n\n");

    IntS retval = 0;
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        // NAN is a blow up condition as well
        if (errorVals[*si][0] < errorVals[*si][kmax - 1] || std::isnan(errorVals[*si][kmax - 1]))
        {
            if ((splitMode && *si == ActiveSites.GetLargestSite()) || !splitMode)
            {

                printf("Calibration FAILED!");
                printf("  Trying again\n");
                retval = 1;
            }
        }
    }

    FloatS maxError = 0.0;

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {

        if (maxError < rmsError[*si])
            maxError = rmsError[*si];

        if (*si == ActiveSites.GetLargestSite() && splitMode)
        {
            maxError = rmsError[*si];
        }
    }

    // if ( maxError > 0.002 )
    //     return ( 1 );

    IntS intRfFreq;
    intRfFreq = int(rfFreq * 1.0e-6);
    IntS intIfFreq;
    intIfFreq = int(ifFreq * 1.0e-3);
    IntS intFilt;
    intFilt           = int(srcFiltFreq * 1.0e-6);
    UnsignedM genNums = GetGenNums(srcPort);
    RF.GetDSPLoopbackPins(srcPort, RF_MODULATION_Q, RF_TONE_1, awgPins, digPins);
    UnsignedS uTime = time(NULL);
    UnsignedS awgCalDate;
    UnsignedS rfCalDate;
    FloatS    x;
    StringS1D awgChanName(4);
    j          = 0;
    IntS uDate = time(NULL);
    std::cout << std::endl;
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
        awgCalDate     = IQCX.GetAwghsbCalDate(awgChanName[j]);
        rfCalDate      = IQCX.GetDragonRfCalDate();

        StringS calPath = IqCorrectionPathName + "/IqCorr_" + wfmName + "_" + CONV.IntToString(intRfFreq) + "_" +
                          CONV.IntToString(intIfFreq) + "_" + CONV.IntToString(intFilt) + "_" + awgChanName[j] + "_" +
                          CONV.UnsignedToString(genNums[*si]) + "_" + CONV.UnsignedToString(splitMode);

        IntS file1 = IO.Open(calPath, "w");
        IO.Print(file1, "%d \n", uDate);
        IO.Print(file1, "%d \n", inSz * 2);
        for (i = 0; i < srcSz; ++i)
        {
            x = inErrAcc[*si][i];
            IO.Print(file1, "%f12 \n", x);
        }
        IO.Close(file1);
        ++j;
        std::cout << calPath << " saved.\n    With residual error: " << rmsError[*si] * 100 << "pct. \n\n" << std::endl;
    }
    VP.Pick(iArySrc, 0, 1, iAry, 0, 1, srcSz / 2 > inSz ? inSz : srcSz / 2);
    VP.Pick(qArySrc, 0, 1, qAry, 0, 1, srcSz / 2 > inSz ? inSz : srcSz / 2);

    RF.DeleteWaveform(IDString);

    return (0);
}
BoolS IQModulatorCalx::ReadWaveErrorFile_LTE_General(const PinM &srcPort, const StringS &wfmName, FloatM1D &iAry,
                                                     FloatM1D &qAry, const FloatS rfFreq, const FloatS ifFreq,
                                                     const FloatS srcFiltFreq, const FloatS srcRate,
                                                     const FloatS msrRate, const BoolS &splitMode)
{
    int  i;
    int  j;
    int  chirpIndex;
    PinM awgPins;
    PinM digPins;
    int  inSz;
    inSz = 2 * iAry.GetSize();
    FloatM1D inErrAcc;
    inErrAcc.Resize(inSz, SV_CONTENT_LOSE);
    IntS intRfFreq;
    intRfFreq = int(rfFreq * 1.0e-6);
    IntS intIfFreq;
    intIfFreq         = int(ifFreq * 1.0e-3);
    UnsignedM genNums = GetGenNums(srcPort);
    RF.GetDSPLoopbackPins(srcPort, RF_MODULATION_Q, RF_TONE_1, awgPins, digPins);
    UnsignedS numValues;
    UnsignedS uTime = time(NULL);
    UnsignedS IqCalDate;
    UnsignedS awgCalDate;
    UnsignedS rfCalDate;
    FloatS    x;
    StringS1D awgChanName(4);
    j          = 0;
    IntS uDate = time(NULL);

    chirpIndex = (srcFiltFreq > 50.0e6 ? IQC_CHIRP_HI : srcFiltFreq > 10.0e6 ? IQC_CHIRP_MD : IQC_CHIRP_LO);

    IntS intFilt;
    intFilt = int(chirpData[chirpIndex].srcFilterFreq * 1.0e-6);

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
        awgCalDate     = IQCX.GetAwghsbCalDate(awgChanName[j]);
        rfCalDate      = IQCX.GetDragonRfCalDate();

        IqCorrectionPathName =
            "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/IqCorrection/" + SYS.GetProgramFileName();
        if (IO.Exist(IqCorrectionPathName))
            ;
        else
        {
            SYS.Command("mkdir -p " + IqCorrectionPathName);
            SYS.Command("chmod 777 " + IqCorrectionPathName);
        }

        StringS calPath = IqCorrectionPathName + "/IqCorr_" + wfmName + "_" + CONV.IntToString(intRfFreq) + "_" +
                          CONV.IntToString(intIfFreq) + "_" + CONV.IntToString(intFilt) + "_" + awgChanName[j] + "_" +
                          CONV.UnsignedToString(genNums[*si]) + "_" + CONV.UnsignedToString(splitMode);
        if (IO.Exist(calPath))
        {
            IntS file1 = IO.Open(calPath, "r");
            IO.Scan(file1, "%u", IqCalDate);
            IO.Close(file1);
            if (IqCalDate < awgCalDate || IqCalDate < rfCalDate)
                return (true);
        }
        else
            return (true);

        IntS file1 = IO.Open(calPath, "r");
        IO.Scan(file1, "%u", IqCalDate);
        IO.Scan(file1, "%u", numValues);
        if (numValues != inSz)
            return (true);
        for (i = 0; i < numValues; ++i)
        {
            IO.Scan(file1, "%f", x);
            inErrAcc[*si][i] = x;
        }
        IO.Close(file1);
        ++j;
    }

    double   refSpectrumSliceLevel;
    int      activeLow, activeHi;
    FloatM1D refAry;
    IntS     refSz = inSz;
    refAry.Resize(refSz);
    VP.Pick(iAry, 0, 1, refAry, 0, 2, inSz / 2);
    VP.Pick(qAry, 0, 1, refAry, 1, 2, inSz / 2);
    SiteIter si            = ActiveSites.Begin();
    FloatM1D inputSpectrum = MATH.ComplexFFT(refAry);
    inputSpectrum          = CONV.CartesianToPolar(inputSpectrum);
    FloatM1D refSpectrumMag(refSz / 2);
    VP.Pick(inputSpectrum, 0, 2, refSpectrumMag, 0, 1, refSz / 2);
    IQCX.RotateM1D(refSz / 4, refSpectrumMag);
    refSpectrumSliceLevel = 0.31 * MATH.Max(refSpectrumMag[*si]); // set at -15dB to start
    double *ptr_refSpectrumMag;
    double *zGarbage;
    refSpectrumMag[*si].GetPointers(ptr_refSpectrumMag, zGarbage);
    for (i = 0; i < refSz / 2; ++i)
        if (ptr_refSpectrumMag[i] > refSpectrumSliceLevel)
            break;
    activeLow = i;
    for (i = refSz / 2; i > 0; --i)
        if (ptr_refSpectrumMag[i] > refSpectrumSliceLevel)
            break;
    activeHi         = i;
    FloatM refBw     = MATH.Abs(activeHi - refSz / 4) * srcRate / (refSz / 2);
    FloatM otherEdge = MATH.Abs(activeLow - refSz / 4) * srcRate / (refSz / 2);
    if (otherEdge > refBw)
        refBw = otherEdge;
    FloatM1D filtAry(refSz);
    GetFilter(filtAry, srcRate, refBw, 127);
    VSA.Math.NormalizeToRss(refAry);
    refAry = MATH.ComplexFFT(refAry);
    refAry = MATH.ComplexMultiply(refAry, filtAry);
    refAry = MATH.InverseComplexFFT(refAry);

    VSA.Math.NormalizeToRss(refAry);
    refAry += inErrAcc;
    VSA.Math.NormalizeToRss(refAry);
    VP.Pick(refAry, 0, 2, iAry, 0, 1, inSz / 2);
    VP.Pick(refAry, 1, 2, qAry, 0, 1, inSz / 2);
    return (false);
}
// version without remez
IntS IQModulatorCalx::GetFilter2(FloatM1D &filtAry, FloatS sampleRate, FloatS startBand, FloatS stopBand, IntS nPoints)
{
    // printf("Hello\n");
    IntS   impulseSz = 127;
    IntS   arySz     = filtAry.GetSize();
    IntS   realSz    = arySz / 2;
    IntS   pbWeight  = 1.0;
    IntS   sbWeight  = 1.0;
    FloatS ff        = sampleRate / realSz;
    int    pbEdge;
    int    sbEdge;
    pbEdge = int(startBand / ff);
    sbEdge = int(stopBand / ff);
    FloatS1D tdAry(realSz);
    FloatS1D fdAry(realSz);
    FloatS1D rfdAry(realSz / 2);
    FloatS1D rerrAry(realSz / 2);
    FloatS1D cplxOne(2);
    cplxOne    = 0.0;
    cplxOne[0] = 1;
    ComplexSet(cplxOne, 0, fdAry, 0, 1, int(pbEdge));
    IntS    i;
    int     j;
    double *pFdAry, *pRfdAry, *pRerrAry, *zgarbage;
    fdAry.GetPointers(pFdAry, zgarbage);
    rfdAry.GetPointers(pRfdAry, zgarbage);
    rerrAry.GetPointers(pRerrAry, zgarbage);

    for (j = pbEdge * 2; j < sbEdge * 2; j += 2)
        pFdAry[j] = 0.5 + 0.5 * MATH.Cos(3.141592 * double(pbEdge - j / 2) / double(sbEdge - pbEdge));

    tdAry                                              = MATH.InverseFFT(fdAry);
    tdAry.Slice(impulseSz / 2, realSz - impulseSz / 2) = 0.0;
    fdAry                                              = MATH.FFT(tdAry);
    for (i = 0; i < 1000; ++i)
    {

        VP.Pick(fdAry, 0, 2, rfdAry, 0, 1, realSz / 2);
        rfdAry[0] *= 2.0;
        rerrAry                               = 0.0;
        rerrAry.Slice(0, pbEdge)              = (rfdAry.Slice(0, pbEdge) - 1.0) / sbWeight;
        rerrAry.Slice(sbEdge, realSz / 2 - 1) = rfdAry.Slice(sbEdge, realSz / 2 - 1);
        // double *pRfdAry, *pRerrAry, *zgarbage;

        for (j = pbEdge; j < sbEdge; ++j)
        {
            if (pRfdAry[j] > 1.0)
                pRerrAry[j] = pRfdAry[j] - 1;
            if (pRfdAry[j] < 0.0)
                pRerrAry[j] = pRfdAry[j];
        }

        // printf("here\n");
        FloatS rMax1 = MATH.Max(MATH.Abs(rerrAry));
        rerrAry      = rerrAry * MATH.Abs(rerrAry);
        FloatS rMax2 = MATH.Max(MATH.Abs(rerrAry));
        rerrAry      = rerrAry * (2.0 * rMax1 / rMax2);
        rfdAry -= rerrAry;
        rfdAry[0] /= 2.0;
        VP.Pick(rfdAry, 0, 1, fdAry, 0, 2, realSz / 2);
        tdAry                                              = MATH.InverseFFT(fdAry);
        tdAry.Slice(impulseSz / 2, realSz - impulseSz / 2) = 0.0;
        fdAry                                              = MATH.FFT(tdAry);
        // printf("%i\n", i.GetScalarValue());
    }

    filtAry = 0.0;
    VP.Pick(tdAry, 0, 1, filtAry, 0, 2, impulseSz / 2);
    VP.Pick(tdAry, 1, 1, filtAry, arySz - 2, -2, impulseSz / 2 - 1);
    filtAry = MATH.ComplexFFT(filtAry);
    IntS k;

    return (0);
}

IntS IQModulatorCalx::GetFilter(FloatM1D &filtAry, FloatS sampleRate, FloatM refBw, IntS nPoints)
{

    FloatS startBand;
    FloatS stopBand;
    FloatS lowerMidBand;
    FloatS upperMidBand;
    IntS   filterType;

    //        if      ( refBw > 9.01MHz    ) { startBand = 0.0MHz   ;  stopBand =
    //        20.0MHz  ;  lowerMidBand = 1.0MHz ;  upperMidBand = 19.0MHz ;
    //        filterType = 2 ; }
    if (refBw > 9.01e6)
    {
        startBand    = 19.0e6;
        stopBand     = 21.0e6;
        lowerMidBand = 0.0e6;
        upperMidBand = 0.0e6;
        filterType   = 1;
    }
    else if (refBw > 6.76e6)
    {
        startBand    = 9.0e6;
        stopBand     = 11.0e6;
        lowerMidBand = 0.0e6;
        upperMidBand = 0.0e6;
        filterType   = 1;
    }
    else if (refBw > 4.51e6)
    {
        startBand    = 6.75e6;
        stopBand     = 8.25e6;
        lowerMidBand = 0.0e6;
        upperMidBand = 0.0e6;
        filterType   = 1;
    }
    else if (refBw > 2.26e6)
    {
        startBand    = 4.5e6;
        stopBand     = 5.5e6;
        lowerMidBand = 0.0e6;
        upperMidBand = 0.0e6;
        filterType   = 1;
    }
    else if (refBw > 1.45e6)
    {
        startBand    = 2.25e6;
        stopBand     = 2.75e6;
        lowerMidBand = 0.0e6;
        upperMidBand = 0.0e6;
        filterType   = 1;
    }
    else if (refBw > 1.36e6)
    {
        startBand    = 1.44e6;
        stopBand     = 1.76e6;
        lowerMidBand = 0.0e6;
        upperMidBand = 0.0e6;
        filterType   = 1;
    }
    else if (refBw > 0.635e6)
    {
        startBand    = 1.35e6;
        stopBand     = 1.65e6;
        lowerMidBand = 0.0e6;
        upperMidBand = 0.0e6;
        filterType   = 1;
    }
    else if (refBw > 0.55e6)
    {
        startBand    = 0.625e6;
        stopBand     = 0.975e6;
        lowerMidBand = 0.0e6;
        upperMidBand = 0.0e6;
        filterType   = 1;
    }
    else if (refBw > 0.53e6)
    {
        startBand    = 0.54e6;
        stopBand     = 0.86e6;
        lowerMidBand = 0.0e6;
        upperMidBand = 0.0e6;
        filterType   = 1;
    }
    else
    {
        return (1);
    }

    if (filterType == 1)
        GetFilter2(filtAry, sampleRate, startBand, stopBand, nPoints);
    if (filterType == 2)
        GetFilter(filtAry, sampleRate, startBand, lowerMidBand, upperMidBand, stopBand, nPoints);

    return (0);
}
IntS IQModulatorCalx::GetFilter(FloatM1D &filtAry, FloatS sampleRate, FloatS startBand, FloatS stopBand, IntS nPoints)
{
    printf("Calling remez\n");
    StringS   cfgFile   = "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/IqCorrection/cfg.txt";
    StringS   exeFile   = SYS.GetProgramPath() + "remez";
    StringS   rsltFiles = "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/IqCorrection/";
    StringS   txtLine;
    StringS1D s(7);
    IntS      i;
    IntS      j;
    IntS      bytesRead;
    IntS      bytes;
    FloatS1D  coefficients(int(nPoints / 2 + 1));
    IntS      file1 = IO.Open(cfgFile, "w");
    IntS      intSampleRate;
    IntS      intStartBand;
    IntS      intStopBand;
    intSampleRate = int(sampleRate);
    intStartBand  = int(startBand);
    intStopBand   = int(stopBand);

    IO.Print(file1, "%d \n", intSampleRate); // sample rate as an integer
    IO.Print(file1, "%d \n", nPoints);
    IO.Print(file1, "1 \n"); // filter type: lowpass
    IO.Print(file1, "2 \n"); // number of bands: 2
    IO.Print(file1, "16 \n");
    IO.Print(file1, "0 %d %d %d \n", intStartBand, intStopBand, intSampleRate / 2);
    IO.Print(file1, "1 0 \n");  // band gains
    IO.Print(file1, "1 10 \n"); // band weights
    IO.Print(file1, rsltFiles + "results.txt\n");
    //    IO.Print ( file1 , rsltFiles + "fft.plt\n" );
    //    IO.Print ( file1 , rsltFiles + "param.plt\n" );
    IO.Close(file1);
    SYS.Command(exeFile + " < " + cfgFile + " > " + rsltFiles + "output.txt");

    TIME.Wait(1.0);

    if (IO.Exist(rsltFiles + "output.txt"))
        ;
    {
        file1 = IO.Open(rsltFiles + "output.txt", "r");
        for (i = 0; i < nPoints; ++i)
        {
            bytesRead = IO.ReadLine(file1, txtLine);
            bytes     = IO.Scan(txtLine, "%s %s %s %s %s %s %s", s[0], s[1], s[2], s[3], s[4], s[5], s[6]);
            if (s[0] == "*****" && s[1] == "IMPULSE" && s[2] == "RESPONSE")
                break;
        }
        for (i = 0; i <= nPoints / 2; ++i)
        {
            bytesRead = IO.ReadLine(file1, txtLine);
            bytes     = IO.Scan(txtLine, "%s %s %s %s %s %s %s", s[0], s[1], s[2], s[3], s[4], s[5], s[6]);
            for (j = 1; j < 3; ++j)
                if (s[j] == "=")
                {
                    coefficients[i] = FloatS(s[j + 1]);
                    break;
                }
            if (bytesRead < 1)
                break;
        }
        IO.Close(file1);
        IntS arySz = filtAry.GetSize();
        filtAry.SetValue(0, coefficients[nPoints / 2]);
        for (i = 1; i < nPoints / 2; ++i)
        {
            filtAry.SetValue(i * 2, coefficients[nPoints / 2 - i]);
            filtAry.SetValue(arySz - i * 2, coefficients[nPoints / 2 - i]);
        }
        filtAry *= 2.0;
        //        filtAry.SetValue ( 0 , filtAry [ 0 ] / 2.0 );
        filtAry = MATH.ComplexFFT(filtAry);
    }

    return (0);
}
IntS IQModulatorCalx::GetFilter(FloatM1D &filtAry, FloatS sampleRate, FloatS startBand, FloatS lowerMidBand,
                                FloatS upperMidBand, FloatS stopBand, IntS nPoints)
{
    printf("Calling remez\n");
    StringS   cfgFile   = "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/IqCorrection/cfg.txt";
    StringS   exeFile   = SYS.GetProgramPath() + "remez";
    StringS   rsltFiles = "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/IqCorrection/";
    StringS   txtLine;
    StringS1D s(7);
    IntS      i;
    IntS      j;
    IntS      bytesRead;
    IntS      bytes;
    FloatS1D  coefficients(int(nPoints / 2 + 1));
    IntS      file1 = IO.Open(cfgFile, "w");
    IntS      intSampleRate;
    IntS      intStartBand;
    IntS      intLowerMidBand;
    IntS      intUpperMidBand;
    IntS      intStopBand;
    intSampleRate   = int(sampleRate);
    intStartBand    = int(startBand);
    intLowerMidBand = int(lowerMidBand);
    intUpperMidBand = int(upperMidBand);
    intStopBand     = int(stopBand);

    IO.Print(file1, "%d \n", intSampleRate); // sample rate as an integer
    IO.Print(file1, "%d \n", nPoints);
    IO.Print(file1, "1 \n"); // filter type: lowpass
    IO.Print(file1, "3 \n"); // number of bands: 2
    IO.Print(file1, "16 \n");
    IO.Print(file1, "0 %d %d %d %d %d \n", intStartBand, intLowerMidBand, intUpperMidBand, intStopBand,
             intSampleRate / 2);
    IO.Print(file1, "0 1 0 \n");   // band gains
    IO.Print(file1, "10 1 10 \n"); // band weights
    IO.Print(file1, rsltFiles + "results.txt\n");
    //    IO.Print ( file1 , rsltFiles + "fft.plt\n" );
    //    IO.Print ( file1 , rsltFiles + "param.plt\n" );
    IO.Close(file1);
    SYS.Command("touch /tmp/filtLock;" + exeFile + " < " + cfgFile + " > " + rsltFiles + "output.txt" +
                "; rm /tmp/filtLock");
    TIME.Wait(1.0);
    IntS timeOut = 0;
    while (IO.Exist("/tmp/filtLock") || timeOut < 20)
    {
        TIME.Wait(0.5);
        ++timeOut;
    }

    if (IO.Exist(rsltFiles + "output.txt"))
        ;
    {
        file1 = IO.Open(rsltFiles + "output.txt", "r");
        for (i = 0; i < nPoints; ++i)
        {
            bytesRead = IO.ReadLine(file1, txtLine);
            bytes     = IO.Scan(txtLine, "%s %s %s %s %s %s %s", s[0], s[1], s[2], s[3], s[4], s[5], s[6]);
            if (s[0] == "*****" && s[1] == "IMPULSE" && s[2] == "RESPONSE")
                break;
        }
        for (i = 0; i <= nPoints / 2; ++i)
        {
            bytesRead = IO.ReadLine(file1, txtLine);
            bytes     = IO.Scan(txtLine, "%s %s %s %s %s %s %s", s[0], s[1], s[2], s[3], s[4], s[5], s[6]);
            for (j = 1; j < 3; ++j)
                if (s[j] == "=")
                {
                    coefficients[i] = FloatS(s[j + 1]);
                    break;
                }
            if (bytesRead < 1)
                break;
        }
        IO.Close(file1);
        IntS arySz = filtAry.GetSize();
        filtAry.SetValue(0, coefficients[nPoints / 2]);
        for (i = 1; i < nPoints / 2; ++i)
        {
            filtAry.SetValue(i * 2, coefficients[nPoints / 2 - i]);
            filtAry.SetValue(arySz - i * 2, coefficients[nPoints / 2 - i]);
        }
        filtAry *= 2.0;
        //        filtAry.SetValue ( 0 , filtAry [ 0 ] / 2.0 );
        filtAry = MATH.ComplexFFT(filtAry);
    }

    return (0);
}
IntS IQModulatorCalx::CorrectWaveform_CDMA_General(const PinM &srcPort, const StringS &wfmName, FloatM1D &iAry,
                                                   FloatM1D &qAry, const FloatS rfFreq, const FloatS ifFreq,
                                                   const FloatS srcFiltFreq, const FloatS srcRate, const FloatS msrRate,
                                                   const BoolS &splitMode)
{
    InitData();
    if (ReadWaveErrorFile_CDMA_General(srcPort, wfmName, iAry, qAry, rfFreq, ifFreq, srcFiltFreq, srcRate, msrRate,
                                       splitMode))
    {
        FloatM1D refAry;
        VSA.Math.InterleaveComplex(iAry, qAry, refAry); // use the bb source waves as the reference
        IntS trys;
        for (trys = 4; 0 != (trys * CorrectWaveError_CDMA_General(srcPort, srcPort, wfmName, refAry, iAry, qAry, rfFreq,
                                                                  ifFreq, srcFiltFreq, srcRate, msrRate, 1, splitMode));
             --trys)
            ;
        if (trys == 0)
        {
            std::cout << "EVM Error Correction Failed after 4 trys" << std::endl;
            std::cout << "on waveform " + wfmName << std::endl;
            std::cout << "on pins " << srcPort << std::endl;
            std::cout << "from: IQModulatorCal::CorrectWaveform802_11General." << std::endl;
        }
    }
    return (0);
}
IntS IQModulatorCalx::CorrectWaveError_CDMA_General(const PinM &srcPort, const PinM &msrPort, const StringS &wfmName,
                                                    FloatM1D &refAry, FloatM1D &iAry, FloatM1D &qAry,
                                                    const FloatS rfFreq, const FloatS ifFreq, const FloatS srcFiltFreq,
                                                    const FloatS srcRate, const FloatS msrRate, const UnsignedS m,
                                                    const BoolS &splitMode)
{
    BoolS enableVsaPlot = true;

    int       refSz;
    int       capSz;
    IntS      inSz;
    int       aSz;
    int       i;
    int       j;
    int       chirpIndex;
    UnsignedS k;
    UnsignedS k1;
    UnsignedS k2;
    UnsignedS uCapDmod;
    UnsignedS dCapDmod;
    IntS      msrSz    = 0;
    UnsignedS averages = 256;
    UnsignedS gcf;
    IntS      upSample;
    IntS      downSample;
    IntS      rat           = m;
    IntS      offsetBins    = (rat - 1) / 2;
    FloatS    srcLevel      = -3.0;
    FloatS    bbFilterFreq  = 200e6;
    UnsignedS decRatio      = 16;
    BoolS     True          = true;
    BoolS     False         = false;
    FloatS    digFilterFreq = ifFreq;
    StringS   IDString      = wfmName;
    inSz                    = iAry.GetSize();
    refSz                   = refAry.GetSize(); // 2 * int ( 0.5 + float ( inSz ) * demodRate / srcRate );
    aSz                     = refSz;
    //    for ( aSz = 15360 ; aSz < refSz ; aSz *= 2 );
    //    FloatM1D filtAry  ( refSz );
    FloatM1D refAryA;
    //    GetFilter ( filtAry , srcRate , 9.0MHz , 11.0MHz , 127 );
    //    refAry = MATH.ComplexMultiply ( refAry , filtAry);
    //    refAry = MATH.InverseComplexFFT ( refAry );
    VSA.Math.NormalizeToRss(refAry);
    refAryA = refAry;
    //    VP.Pick ( refAry , 0 , 1 , refAryA , 0 , 1 , refSz );
    VSA.Math.NormalizeToRss(refAryA);
    FloatM1D iAryA(aSz / 2);
    FloatM1D qAryA(aSz / 2);
    VP.Pick(refAryA, 0, 2, iAryA, 0, 1, aSz / 2); //
    VP.Pick(refAryA, 1, 2, qAryA, 0, 1, aSz / 2);
    uCapDmod = int(srcRate);
    dCapDmod = int(srcRate);
    gcf      = IQCX.GreatestCommonFactor(uCapDmod, dCapDmod);
    uCapDmod /= gcf;
    dCapDmod /= gcf;
    UnsignedS srcSz = aSz * uCapDmod / dCapDmod;
    FloatM1D  refArySrc(srcSz);
    FloatM1D  iArySrc(srcSz / 2);
    FloatM1D  qArySrc(srcSz / 2);
    IQCX.ReSampleCplx(uCapDmod, dCapDmod, refAryA,
                      refArySrc); // scales then fits at start of src A sz array.
    VSA.Math.NormalizeToRss(refArySrc);
    VP.Pick(refArySrc, 0, 2, iArySrc, 0, 1, srcSz / 2); //
    VP.Pick(refArySrc, 1, 2, qArySrc, 0, 1, srcSz / 2);
    capSz = rat * int(0.5 + float(srcSz / 2) * msrRate / srcRate);
    ;
    FloatS moFreq = offsetBins * msrRate / capSz;
    IntS   ifBin  = capSz * (ifFreq + moFreq) / msrRate;

    FloatM1D capAry(capSz * 2);
    FloatM1D distAry(aSz);
    FloatM1D outAry(aSz);
    FloatM1D errAry(aSz);
    PinM     awgPins;
    PinM     digPins;
    FloatM1D inErrAry(srcSz);
    FloatM1D inErrAcc(srcSz);
    FloatM1D inAryCplx(srcSz);
    FloatM1D inAryCplxCorr(srcSz);
    VSA.Math.NormalizeToRss(iAry, qAry);
    VP.Pick(iArySrc, 0, 1, inAryCplx, 0, 2, srcSz / 2);
    VP.Pick(qArySrc, 0, 1, inAryCplx, 1, 2, srcSz / 2);

    chirpIndex = (srcFiltFreq > 50.0e6 ? IQC_CHIRP_HI : srcFiltFreq > 10.0e6 ? IQC_CHIRP_MD : IQC_CHIRP_LO);

    IntS   maxBin  = IntS(chirpData[chirpIndex].maxBin);
    FloatS sff     = FloatS(chirpData[chirpIndex].srcFourierFreq);
    FloatS bw      = sff * maxBin;
    IntS   corBins = 0.95 * aSz / 4.0;

    VSA.HW.SourceWaveform(srcPort, "ChirpWave", rfFreq, srcLevel - 0.0, iArySrc, qArySrc, srcRate, srcFiltFreq, true);
    RF.DisconnectTrigger(srcPort, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
    // TIME.StartTimer ( );
    CreateMagPhasePredistortionArray(srcPort, rfFreq, chirpIndex, srcRate, distAry);

    //    std::cout << "predistortion time " << chirpIndex << " \t" <<
    //    TIME.GetTimer ( ) << std::endl;
    //    TIME.StopTimer ( );
    FloatM        rmsError;
    Cdma2kEvmData acResults;
    FloatM        measuredEvm;
    IntS          trys = 0;
    for (k = 0; k < 12; ++k)
    {
        if (k == 0)
        {
            RF.DefineSetup("IQ", srcPort, RF_SOURCE_MOD, RF_GEN_PER_PORT);
            RF.DefineSetup("IQ", srcPort, RF_MEASURE);
            RF.ResolveSetup("IQ");
            RF.SelectSetup("IQ");
        }
        RF.DefineWaveform(IDString, srcPort, srcRate, srcFiltFreq, RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);
        RF.LoadWaveform(IDString, iArySrc, qArySrc, RF_TONE_1);
        RF.SelectSetup("IQ");
        RF.EnableModulation(srcPort);
        RF.SetSource(srcPort, srcLevel, rfFreq, RF_PERFORMANCE_HIGH_SNR);
        RF.ConnectAWG(srcPort, RF_MODULATION_I_Q, RF_TONE_1);
        RF.SetMeasureUser(srcPort, RF_INCIDENT, -20.0, rfFreq, -150e6, RF_FILTER_LOW_PASS, bbFilterFreq, bbFilterFreq,
                          RF_PERFORMANCE_HIGH_SNR);
        RF.SetDigitizer(srcPort, msrRate * decRatio, decRatio, capSz, DSPFilterTypeS(DSP_FILTER_BANDPASS), 150e6,
                        RF_HIGH_PRECISION, averages, RF_AVERAGE_UTP, 1, 150e6, RF_IF_FREQUENCY, 0.0, false, false);
        //        RF.SetDigitizer        ( MSR , DIG_FS * decRatio , decRatio ,
        //        DIG_N , DSPFilterTypeS ( DSP_FILTER_BANDPASS ) , 150MHz ,
        //        RF_HIGH_PRECISION , AVERAGES , RF_AVERAGE_UTP , 1 , 150MHz ,
        //        RF_IF_FREQUENCY , 0.0 , false , false );
        //        RF.SetDigitizer     ( srcPort , msrRate , capSz ,  DSPFilterTypeS
        //        ( DSP_FILTER_BANDPASS ) , digFilterFreq  , RF_HIGH_PRECISION ,
        //        averages , RF_AVERAGE_UTP, averages , False , True , False );
        //        DSP.SetFilter ( IDString , DSP_FILTER_BANDPASS , digFilterFreq );
        RF.SelectWaveform(IDString, srcPort, RF_MODULATION_I_Q, RF_TONE_1);
        RF.Prepare();
        RF.StartAWG(srcPort, RF_MODULATION_I_Q, RF_TONE_1);
        if (k < 1)
            TIME.Wait(20e-3); // first measure
        TIME.Wait(2e-3);

        RF.StartMeasure(srcPort);
        TIME.Wait(20e-3);
        for (k2 = 0; k2 < 2000 && RF.Wait(srcPort).AnyEqual(true); ++k2)
            TIME.Wait(0.001);
        //            std::cout << "wait time \t" << k2 << " \t" << std::endl;
        RF.ReadTimeDomain(srcPort, RF_DATA_RAW, capAry, UTL_VOID);
        //        IQCX.ResequenceToCplx ( capAry , outAry, offsetBins , rat );
        //        outAry = capAry;

        VSAPlotter::PLOT.BasicLine("TimeDomain", "wtfds", "asdf", capAry);
        rmsError = IQCX.CalcTimeDomainError(corBins, capAry, refAryA, errAry);
        IQCX.ReSampleCplx(uCapDmod, dCapDmod, errAry, inErrAry);
        inErrAcc += inErrAry * (0.20 + 0.8 / (k + 1));
        inAryCplxCorr = inAryCplx + inErrAcc;
        VSA.Math.NormalizeToRss(inAryCplxCorr);
        VP.Pick(inAryCplxCorr, 0, 2, iArySrc, 0, 1, srcSz / 2);
        VP.Pick(inAryCplxCorr, 1, 2, qArySrc, 0, 1, srcSz / 2);
        if (MATH.Max(capAry) > 0.97 || MATH.Min(capAry) < -0.97)
        {
            srcLevel -= 1.0;
            k -= 1;
        }
        if (MATH.Max(capAry) < 0.65 || MATH.Min(capAry) > -0.65)
        {
            srcLevel += 1.0;
            k -= 1;
        }
        if (((acResults.evm[*ActiveSites.Begin()] > 0.55)) && (k > 1) && (trys < 7))
        {
            FloatM evm = acResults.evm;
            std::cout << "CalFail " << evm << " \t" << k << " \t" << trys << " \t" << srcPort << " \t" << rfFreq
                      << " \t" << std::endl;
            /*            VP.Pick ( inAryCplx , 0 , 2 , iAry , 0 , 1 , refSz / 2);
                        VP.Pick ( inAryCplx , 1 , 2 , qAry , 0 , 1 , refSz / 2);
                        inErrAcc = 0.0;
                        k = -1;*/
        }
    }
    //    measuredEvm = acResults.evm;
    FloatS maxError = 0.0;
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        if (maxError < rmsError[*si])
            maxError = rmsError[*si];

    if (maxError > 0.002)
        return (1);
    IntS intRfFreq;
    intRfFreq = int(rfFreq * 1.0e-6);
    IntS intIfFreq;
    intIfFreq = int(ifFreq * 1.0e-3);
    IntS intFilt;
    intFilt           = int(srcFiltFreq * 1.0e-6);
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
        awgChanName[j] = awgPins.GetChannelName(*si);
        awgCalDate     = IQCX.GetAwghsbCalDate(awgChanName[j]);
        rfCalDate      = IQCX.GetDragonRfCalDate();

        StringS calPath = IqCorrectionPathName + "/IqCorr_" + wfmName + "_" + CONV.IntToString(intRfFreq) + "_" +
                          CONV.IntToString(intIfFreq) + "_" + CONV.IntToString(intFilt) + "_" + awgChanName[j] + "_" +
                          CONV.UnsignedToString(genNums[*si]) + "_" + CONV.UnsignedToString(splitMode);

        IntS file1 = IO.Open(calPath, "w");
        IO.Print(file1, "%d \n", uDate);
        IO.Print(file1, "%d \n", inSz * 2);
        for (i = 0; i < srcSz; ++i)
        {
            x = inErrAcc[*si][i];
            IO.Print(file1, "%f12 \n", x);
        }
        IO.Close(file1);
        ++j;
    }
    VP.Pick(iArySrc, 0, 1, iAry, 0, 1, srcSz / 2 > inSz ? inSz : srcSz / 2);
    VP.Pick(qArySrc, 0, 1, qAry, 0, 1, srcSz / 2 > inSz ? inSz : srcSz / 2);
    return (0);
}
BoolS IQModulatorCalx::ReadWaveErrorFile_CDMA_General(const PinM &srcPort, const StringS &wfmName, FloatM1D &iAry,
                                                      FloatM1D &qAry, const FloatS rfFreq, const FloatS ifFreq,
                                                      const FloatS srcFiltFreq, const FloatS srcRate,
                                                      const FloatS msrRate, const BoolS &splitMode)
{
    int  i;
    int  j;
    int  chirpIndex;
    PinM awgPins;
    PinM digPins;
    int  inSz;
    inSz = 2 * iAry.GetSize();
    FloatM1D inErrAcc;
    inErrAcc.Resize(inSz, SV_CONTENT_LOSE);
    IntS intRfFreq;
    intRfFreq = int(rfFreq * 1.0e-6);
    IntS intIfFreq;
    intIfFreq         = int(ifFreq * 1.0e-3);
    UnsignedM genNums = GetGenNums(srcPort);
    RF.GetDSPLoopbackPins(srcPort, RF_MODULATION_Q, RF_TONE_1, awgPins, digPins);
    UnsignedS numValues;
    UnsignedS uTime = time(NULL);
    UnsignedS IqCalDate;
    UnsignedS awgCalDate;
    UnsignedS rfCalDate;
    FloatS    x;
    StringS1D awgChanName(4);
    j          = 0;
    IntS uDate = time(NULL);
    //   LTE_BANDWIDTH lteBW;
    chirpIndex = IQC_CHIRP_CDMA2K;

    IntS intFilt;
    intFilt = int(chirpData[chirpIndex].srcFilterFreq * 1.0e-6);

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
        awgCalDate     = IQCX.GetAwghsbCalDate(awgChanName[j]);
        rfCalDate      = IQCX.GetDragonRfCalDate();

        IqCorrectionPathName =
            "/ltx/testers/" + SYS.GetTesterName() + "/calfiles/IqCorrection/" + SYS.GetProgramFileName();
        if (IO.Exist(IqCorrectionPathName))
            ;
        else
        {
            SYS.Command("mkdir -p " + IqCorrectionPathName);
            SYS.Command("chmod 777 " + IqCorrectionPathName);
        }

        StringS calPath = IqCorrectionPathName + "/IqCorr_" + wfmName + "_" + CONV.IntToString(intRfFreq) + "_" +
                          CONV.IntToString(intIfFreq) + "_" + CONV.IntToString(intFilt) + "_" + awgChanName[j] + "_" +
                          CONV.UnsignedToString(genNums[*si]) + "_" + CONV.UnsignedToString(splitMode);
        if (IO.Exist(calPath))
        {
            IntS file1 = IO.Open(calPath, "r");
            IO.Scan(file1, "%u", IqCalDate);
            IO.Close(file1);
            if (IqCalDate < awgCalDate || IqCalDate < rfCalDate)
                return (true);
        }
        else
            return (true);

        IntS file1 = IO.Open(calPath, "r");
        IO.Scan(file1, "%u", IqCalDate);
        IO.Scan(file1, "%u", numValues);
        if (numValues != inSz)
            return (true);
        for (i = 0; i < numValues; ++i)
        {
            IO.Scan(file1, "%f", x);
            inErrAcc[*si][i] = x;
        }
        IO.Close(file1);
        ++j;
    }
    FloatM1D refAry;
    refAry.Resize(inSz);
    VSA.Math.NormalizeToRss(iAry, qAry);
    VP.Pick(iAry, 0, 1, refAry, 0, 2, inSz / 2);
    VP.Pick(qAry, 0, 1, refAry, 1, 2, inSz / 2);
    VSA.Math.NormalizeToRss(refAry);
    refAry += inErrAcc;
    VP.Pick(refAry, 0, 2, iAry, 0, 1, inSz / 2);
    VP.Pick(refAry, 1, 2, qAry, 0, 1, inSz / 2);
    return (false);
}

IntS IQModulatorCalx::RotateWaveToReferenceTD(FloatM1D &inWave, FloatM1D &refWave)
{
    int       i;
    UnsignedS arySz = inWave.GetSize(1);
    FloatM1D  scrWave(arySz);
    FloatM1D  corWave(arySz);

    //    for ( i = 0 ; i < arySz ; i += 2 )
    //        {
    //        scrWave.SetValue ( i     ,  1.0 );
    //        scrWave.SetValue ( i + 1 , -1.0 );
    //        }
    FloatM1D cplxVal(2);
    cplxVal.SetValue(0, 1.0);
    cplxVal.SetValue(1, -1.0);
    IQCX.ComplexSet(cplxVal, 0, scrWave, 0, 1, arySz / 2);

    corWave = MATH.ComplexFFT(inWave) * scrWave;
    VP.ComplexMultiply(MATH.ComplexFFT(refWave), 1, corWave, 1, corWave, 1, arySz / 2);
    corWave = MATH.InverseComplexFFT(corWave);
    IntM maxIndex;
    maxIndex = VP.IndexAbsMax(corWave, 1, arySz);
    //    inWave = MATH.InverseComplexFFT ( inWave );
    FloatS1D t(arySz);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        int s;
        s = -maxIndex[*si];
        s = 2 * (s / 2);
        t = inWave[*si];
        RotateS1D(s, t);
        inWave[*si] = t;
    }
    //    inWave = MATH.ComplexFFT ( inWave );

    return (arySz);
}

        }; // namespace IQCALV2
    }; // namespace APPS
};     // namespace UTL         
