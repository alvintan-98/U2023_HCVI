///////////////////////////////////////////////////////////////////
// Name:          ModDemodGsm.cpp
// Purpose:       GSM Demodulation DSP library
// Author:        James Kondel
// Copyright:     (c) LTXC 2014
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Oct 30, 2014   Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodGsm.h"
#include "UTL_ModDemod.h"


namespace UTL {
    namespace APPS {

ModDemodGsm::ModDemodGsm() {}
ModDemodGsm::~ModDemodGsm() {}
void ModDemodGsm::MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                               const UnsignedS &numSymbols, const UnsignedS &oversamplingRatio,
                               RfTriggerSource &trigger)
{
    UnsignedS N          = numSymbols * oversamplingRatio;
    FloatS    symbolRate = 26e6 / 96;
    FloatS    sampleRate = symbolRate * oversamplingRatio;
    FloatS    loOffset   = -17e6;
    ModDemodHw::MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, sampleRate, N, 1, 28e6, 40e6,
                             MATH.Abs(loOffset), trigger);
}

void ModDemodGsm::GetGsmDemodulationResults(GsmDemodData &results, const BoolS &enablePlots, const StringS &plotTag)
{
    FloatM1D timeDomain = GetMeasureTimeDomain(false);
    GsmDemodulation(timeDomain, GetMeasureSampleRateCache(), results, enablePlots, plotTag);
}

void ModDemodGsm::GsmDemodulation(FloatM1D &cplxTimeDomain, const FloatS &sampleRate, FloatM1D &results, FloatM1D &constellation, const BoolS &enablePlots , const StringS &plotTag )
{

    GsmDemodData internalresults;
    FloatM1D moreResults;
    
    DemodT1(cplxTimeDomain, sampleRate, 26e6 / 96, 0.3, internalresults, enablePlots, plotTag, moreResults);

       // enum GSM_RESULTS_VALUES{GSM_RMS_EVM_PCT=0, GSM_RMS_PHASE_ERR_DEG, GSM_RMS_MAG_ERR_PCT, GSM_CFO_HZ, GSM_PK_PHASE_ERR_DEG};
    if(results.GetSize()<5)
    {
        results.Resize(5);
    }
    
    results.SetValue(GSM_RMS_EVM_PCT, internalresults.evmPercent);
    results.SetValue(GSM_RMS_PHASE_ERR_DEG, internalresults.rmsPhaseErrorDegrees);
    results.SetValue(GSM_RMS_MAG_ERR, internalresults.rmsMagnitudeError);
    results.SetValue(GSM_CFO_HZ, internalresults.frequencyErrorHz);
    if(moreResults.GetSize()>0)
    {
        results.SetValue(GSM_PK_PHASE_ERR_DEG, moreResults[0]);
    }
    constellation = internalresults.constellation;
 
}

void ModDemodGsm::GsmDemodulation(FloatM1D &cplxTimeDomain, const FloatS &sampleRate, GsmDemodData &results,
                                  const BoolS &enablePlots, const StringS &plotTag)
{
    DemodT1(cplxTimeDomain, sampleRate, 26e6 / 96, 0.3, results, enablePlots, plotTag);
}

void ModDemodGsm::DemodT1(FloatM1D &cplxTimeDomain, const FloatS &sampleRate, const FloatS &symRate,
                          const FloatS &filterBeta, GsmDemodData &results, const BoolS &enablePlots,
                          const StringS &plotTag, FloatM1D &moreResults)
{

    if(moreResults!=UTL_VOID)
        moreResults.Resize(1);

    // FloatS symRate = 26MHz/96;
    FloatS frac;
    IntS   in;
    VSA.Math.IntFrac(sampleRate / symRate, frac, in);
    if (frac != 0.0)
    {
        fprintf(stderr, "GSMDemod::Error -> Sample rate must be a multiple of the "
                        "symbol rate!\n");
        return;
    }
    if (!VSA.Math.IsPowerOfTwo(in))
    {
        fprintf(stderr, "GSMDemod::Error -> Oversampling ratio must be a power of 2!\n");
        return;
    }
    UnsignedS OSR   = in;
    UnsignedS N     = cplxTimeDomain.GetSize() / 2;
    UnsignedS NCplx = N * 2;

    if (N % 2)
    {
        fprintf(stderr, "GSMDemod::Error->NumSamples must be even\n");
        return;
    }
    VSA.Math.IntFrac(N / OSR, frac, in);
    if (frac != 0.0)
    {
        fprintf(stderr, "GSMDemod::Error->NumSamples must be a multiple of the "
                        "oversampling ratio!\n");
        return;
    }
    FloatS    FF     = sampleRate / N;
    UnsignedS symBin = MATH.Round((symRate * 2) / (FF));

    FloatM1D iArray, qArray;
    VSA.Math.DeInterleaveComplex(cplxTimeDomain, iArray, qArray);

    FloatM1D phaseout;
    FloatM1D phaseDiff;
    VSA.Math.PhaseProfile(iArray, qArray, PHASE_DEG, phaseout);
    VSA.Math.Differentiate(phaseout, phaseDiff);
    phaseDiff.Resize(N);
    phaseDiff.SetValue(N - 1, phaseDiff[N - 2]);

    FloatM1D window;
    VSA.Math.BuildBurstTaperWindow(N, 4 * OSR, TAPER_COSINE, window);

    FloatM1D phaseUnwindow = phaseDiff;
    phaseDiff -= MATH.Average(phaseDiff); // Center this the best we can. Won't be
                                          // perfect due to unequal num of + and -
                                          // databits...

    phaseDiff *= window;
    FloatM1D phaseDiffSq = phaseDiff * phaseDiff;

    FloatM1D ft  = MATH.FFT(phaseDiffSq);
    FloatM   pv  = (MATH.ATan2(FloatM(-ft[symBin + 1]), FloatM(-ft[symBin])));
    FloatM   pvd = MATH.Deg(pv) - 360 * ((2.0 / sampleRate) / (1 / symRate * 2));

    FloatM dly;
    dly = ((pvd / 360.0) * ((1.0 / (symRate)))) + 0.5 / sampleRate;

    VSA.Math.TimeDelay(iArray, sampleRate, dly - 1.0 / sampleRate);
    VSA.Math.TimeDelay(qArray, sampleRate, dly - 1.0 / sampleRate);
    VSA.Math.TimeDelay(phaseUnwindow, sampleRate, MATH.Round(dly / (1 / sampleRate)) * (1 / sampleRate));
    VSA.Math.TimeDelay(phaseout, sampleRate,
                       dly - 1.0 / sampleRate); /////RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR

    FloatM1D cplxdeci((N / OSR) * 2);
    FloatM1D id(N), qd(N);
    FloatM1D phaseDeci(N / OSR);
    FloatM1D phaseSamp(N);
    IntS     start = OSR / 2 - 1; // 16;

    VP.Pick(iArray, start, OSR, cplxdeci, 0, 2, N / OSR);
    VP.Pick(iArray, start, OSR, id, start, OSR, N / OSR);
    VP.Pick(qArray, start, OSR, cplxdeci, 1, 2, N / OSR);
    VP.Pick(qArray, start, OSR, qd, start, OSR, N / OSR);

    phaseUnwindow = MATH.RunningAverage(phaseUnwindow, OSR / 4);

    VP.Pick(phaseUnwindow, start, OSR, phaseDeci, 0, 1, N / OSR);
    VP.Pick(phaseUnwindow, start, OSR, phaseSamp, start, OSR, N / OSR);

#if 0 
   FloatM1D cplxDeciSq = MATH.ComplexMultiply(cplxdeci, cplxdeci);
   cplxDeciSq = MATH.ComplexMultiply(cplxDeciSq, cplxDeciSq);

   FloatM1D phaseconstel;
   VSA.Math.PhaseProfile(cplxDeciSq, PHASE_RAD, phaseconstel);
   phaseconstel/=4.0;
    
    FloatM slope, inter;
    FloatM1D ramp(phaseconstel.GetSize());
    ramp = MATH.GenerateRamp(phaseconstel.GetSize(), 0.0,FloatS( phaseconstel.GetSize()-1));
    VSA.Math.LeastSquaresFit(phaseconstel, ramp, slope, inter);
    
  //  VSAPlotter::PLOT.BasicLine("DebugDemod", "phaseconstel", "blah", phaseconstel);
    
    inter = MATH.Deg(inter) -45.0;
    inter.Print();
    slope*=symRate;
    slope/=(2.0*M_PI);
    
   
    FloatM offset = (2*M_PI*slope)/sampleRate;
    
  printf("Freq Error = ");slope.Print();  
    FloatM1D cplxFreqCorrect;
    VSA.Math.InterleaveComplex(iArray, qArray, cplxFreqCorrect);
    VSA.Math.FrequencyCorrect(cplxFreqCorrect, sampleRate,   slope);   //////////////////////////////////////////////////////
    VSA.Math.DeInterleaveComplex(cplxFreqCorrect, iArray, qArray);
#endif

    VSA.Math.PhaseProfile(iArray, qArray, PHASE_DEG, phaseout); /// xxxxxxxxxxx

    VP.Pick(iArray, start, OSR, cplxdeci, 0, 2, N / OSR);
    VP.Pick(qArray, start, OSR, cplxdeci, 1, 2, N / OSR);
    FloatM avgPhase = MATH.Average(phaseDeci);

    FloatM1D phaseideal(N / OSR);
    for (int i = 0; i < N / OSR; i++)
    {
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if (phaseDeci[*siterator][i] > avgPhase)
                phaseideal[*siterator][i] = 1.0;
            else
                phaseideal[*siterator][i] = -1.0;
        }
    }

    FloatM slop, interx;
    VSA.Math.LeastSquaresFit((phaseDeci), phaseideal, slop, interx);

    FloatM1D phaseup = MATH.UpSample(phaseideal, OSR, UP_SAMPLE_ZERO_ORDER_HOLD);
    phaseup *= (M_PI / OSR / 2.0);

    FloatM1D phaseUpInt;

    // Integrate
    phaseUpInt.Resize(phaseup.GetSize());
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        double *dataStart, *dataEnd;
        double *integStart, *integEnd;
        phaseup[*siterator].GetPointers(dataStart, dataEnd);
        phaseUpInt[*siterator].GetPointers(integStart, integEnd);
        integStart[0] = dataStart[0];
//        *dataStart++;
//        for (int i = 1; dataStart != dataEnd; *dataStart++, i++)
//        HELP James. I made this increment the pointer, not data (which post increment does nothing)
        dataStart++;
        for (int i = 1; dataStart != dataEnd; dataStart++, i++)
        {
            integStart[i] = integStart[i - 1] + (*dataStart);
        }
    }

    FloatS1D filter(OSR * 6);
    VSA.Math.GaussianImpulse(filterBeta, sampleRate, OSR, filter);
    FloatM1D filterm  = filter;
    FloatM1D filtered = MATH.FirFilter(phaseUpInt, filterm);
    VSA.Math.TimeDelay(filtered, sampleRate, -(1 / sampleRate) * (filter.GetSize() / 2));

    FloatM1D iIdealArray = MATH.Cos(filtered);
    FloatM1D qIdealArray = MATH.Sin(filtered);

    FloatM1D diff = filtered.Slice((int)(8 * OSR), (int)(phaseout.GetSize() - (16 * OSR) - 1)) -
                    MATH.Rad(phaseout.Slice((int)(8 * OSR), (int)(phaseout.GetSize() - (16 * OSR) - 1)));

    FloatM   sloper, interr;
    FloatM1D ramper(phaseout.GetSize() - (8 * OSR + 16 * OSR));
    VP.GenerateRamp(0.0, 1.0, ramper, 1, ramper.GetSize());
    VSA.Math.LeastSquaresFit(diff, ramper, sloper, interr);
    FloatM rott = interr - 8 * OSR * sloper;

    VSA.Math.CarrierRotation(iArray, qArray, MATH.Deg(rott));

    // VSAPlotter::PLOT.BasicLine("DebugDemod", "sloper", "stuff", diff);

    FloatM1D cplxFre;
    VSA.Math.InterleaveComplex(iArray, qArray, cplxFre);
    UnsignedS size = iArray.GetSize();
    FloatM1D  rampx(size);
    FloatM1D  cplxCorrect;

    // sloper.... rad/sample
    FloatM newSlope = sloper * sampleRate;
    newSlope /= (2 * M_PI);

    results.frequencyErrorHz = newSlope;

    // printf("Freq Error New = ");newSlope.Print();

    VSA.Math.FrequencyCorrect(cplxFre, sampleRate, -newSlope);
    VSA.Math.DeInterleaveComplex(cplxFre, iArray, qArray);
    phaseout = MATH.Rad(phaseout);

    VP.GenerateRamp(0.0, 1.0, rampx, 1, size);
    rampx *= -sloper;
    rampx -= rott;
    phaseout -= rampx;

    //    VSAPlotter::PLOT.BasicLine("DebugDemod", "sloper", "rampsx", rampx);

    FloatM1D hwind = MATH.HannWindow(iArray.GetSize());
    //  VSA.Math.BuildBurstTaperWindow(iArray.GetSize() , OSR*4,
    //  TAPER_COSINE,hwind);
    hwind        = 1.0;
    FloatM1D isq = (iArray * hwind) * (iArray * hwind);
    isq          = MATH.FFT(isq);

    FloatM clockPhase = (MATH.ATan2(FloatM(isq[(symBin / 2) + 1]), FloatM(isq[symBin / 2])));
    FloatM pxyz       = (MATH.Deg(clockPhase) / 360.0) * (2.0 / symRate);
    FloatM newdly     = -pxyz + 1 / sampleRate;

    FloatM1D wndo;
    VSA.Math.BuildBurstTaperWindow(phaseout.GetSize(), OSR * 8, TAPER_COSINE, wndo);
    phaseout *= wndo;
    filtered *= wndo;
    iArray *= wndo;
    qArray *= wndo;

    VSA.Math.TimeDelay(phaseout, sampleRate, -newdly);
    VSA.Math.TimeDelay(iArray, sampleRate, -newdly);
    VSA.Math.TimeDelay(qArray, sampleRate, -newdly);

    FloatM slopi, interi;
    FloatM slopq, interq;
    //      VSA.Math.LeastSquaresFit(iIdealArray.Slice((int)(OSR*16),(int)(
    //      iIdealArray.GetSize()-OSR*16-1)), iArray.Slice((int)(OSR*16),
    //      (int)(iIdealArray.GetSize()-OSR*16-1)), slopi, interi);
    //      VSA.Math.LeastSquaresFit(qIdealArray.Slice((int)(OSR*16),
    //      (int)(iIdealArray.GetSize()-OSR*16-1)), qArray.Slice((int)(OSR*16),
    //      (int)(iIdealArray.GetSize()-OSR*16-1)), slopq, interq);
    //
    //      slop = (slopi+slopq)/2.0;
    //
    //
    //      iArray*=slop;
    //      qArray*=slop;

    FloatM1D iDec(iIdealArray.GetSize() / OSR), qDec(iIdealArray.GetSize() / OSR);
    FloatM1D iiDec(iIdealArray.GetSize() / OSR), qiDec(iIdealArray.GetSize() / OSR);

    VP.Pick(iIdealArray, OSR / 2 - 1, OSR, iiDec, 0, 1, iIdealArray.GetSize() / OSR);
    VP.Pick(qIdealArray, OSR / 2 - 1, OSR, qiDec, 0, 1, qIdealArray.GetSize() / OSR);
    VP.Pick(qArray, OSR / 2 - 1, OSR, qDec, 0, 1, qIdealArray.GetSize() / OSR);
    VP.Pick(iArray, OSR / 2 - 1, OSR, iDec, 0, 1, qIdealArray.GetSize() / OSR);

    //  iiDec*=MATH.Sqrt(2.0);
    //  qiDec*=MATH.Sqrt(2.0);

    VSA.Math.LeastSquaresFit(iiDec.Slice(16, iiDec.GetSize() - 16 - 1), iDec.Slice(16, iiDec.GetSize() - 16 - 1), slopi,
                             interi);
    VSA.Math.LeastSquaresFit(qiDec.Slice(16, iiDec.GetSize() - 16 - 1), qDec.Slice(16, qiDec.GetSize() - 16 - 1), slopq,
                             interq);

    slop = (slopi + slopq) / 2.0;

    iDec *= slop;
    qDec *= slop;

    //   iDec+=interi;
    //   qDec+=interq;

    FloatM1D clxideal, clx;
    VSA.Math.InterleaveComplex(iiDec.Slice(16, iiDec.GetSize() - 16 - 1), qiDec.Slice(16, iiDec.GetSize() - 16 - 1),
                               clxideal);
    VSA.Math.InterleaveComplex(iDec.Slice(16, iiDec.GetSize() - 16 - 1), qiDec.Slice(16, iDec.GetSize() - 16 - 1), clx);
    clx = MATH.ComplexDivide(clxideal, clx);
    FloatM1D deciphase;
    FloatM1D envel;
    VSA.Math.PhaseProfile(clx, PHASE_DEG, deciphase);
    VSA.Math.Envelope(clx, envel);

    FloatM mag = MATH.Average(envel);
    iDec *= mag;
    qDec *= mag;

    FloatM1D slopyLine = MATH.BestFitLine(deciphase);
    slopyLine -= slopyLine[0];
    slopyLine *= -1.0;

    FloatM rotate = MATH.Average(deciphase);
    VSA.Math.CarrierRotation(iDec, qDec, rotate);

#if 0 // this doesnt do anything at the moment, need to fix it so that I can use
      // the ib and qb arrays
        slopyLine = MATH.Rad(slopyLine);
        
        FloatM1D magLine(slopyLine.GetSize(), 1.0);
        FloatM1D cplxCorrector;
        VSA.Math.InterleaveComplex(magLine, slopyLine, cplxCorrector);
        cplxCorrector= CONV.PolarToCartesian(cplxCorrector);
         
        VSA.Math.InterleaveComplex( iDec.Slice( 16, iiDec.GetSize()-16-1), qiDec.Slice( 16, iDec.GetSize()-16-1), clx);
        clx = MATH.ComplexMultiply(clx, cplxCorrector);
        FloatM1D ib, qb;
        VSA.Math.DeInterleaveComplex(clx, ib, qb);

#endif

    FloatM1D constel;
    FloatM1D constelideal;
    VSA.Math.InterleaveComplex(iDec.Slice(16, iiDec.GetSize() - 16 - 1), qDec.Slice(16, iiDec.GetSize() - 16 - 1),
                               constel);
    VSA.Math.InterleaveComplex(iiDec.Slice(16, iiDec.GetSize() - 16 - 1), qiDec.Slice(16, iiDec.GetSize() - 16 - 1),
                               constelideal);

    FloatM1D ierror = iiDec - iDec;
    FloatM1D qerror = qiDec - qDec;

    FloatM sumsi = MATH.SumOfSquares(ierror.Slice(20, ierror.GetSize() - 20 - 1));
    sumsi += MATH.SumOfSquares(qerror.Slice(20, ierror.GetSize() - 20 - 1));
    FloatM error = MATH.Sqrt(sumsi / (ierror.GetSize() - 40)) * 100.0;
    // printf("******\n");
    //  printf("EVM ");
    //  error.Print();

    results.evmPercent         = error;
    results.constellation      = constel;
    results.constellationIdeal = constelideal;

    FloatM1D magErrorVsSymbol;
    magErrorVsSymbol =
        MATH.Sqrt((iDec.Slice(20, iiDec.GetSize() - 20 - 1) * iDec.Slice(20, iiDec.GetSize() - 20 - 1)) +
                  (qDec.Slice(20, iiDec.GetSize() - 20 - 1) * qDec.Slice(20, iiDec.GetSize() - 20 - 1))) -
        MATH.Sqrt((iiDec.Slice(20, iiDec.GetSize() - 20 - 1) * iiDec.Slice(20, iiDec.GetSize() - 20 - 1)) +
                  (qiDec.Slice(20, iiDec.GetSize() - 20 - 1) * qiDec.Slice(20, iiDec.GetSize() - 20 - 1)));

    // VSAPlotter::PLOT.BasicLine("blah", "blar", "asdf", magErrorVsSymbol);

    results.rmsMagnitudeError = MATH.Sqrt(MATH.SumOfSquares(magErrorVsSymbol) / (iiDec.GetSize() - 40)) / 2.0;

    // VSAPlotter::PLOT.BasicLine("DebugDemod", "PhaseError", "plot", filtered);
    // VSAPlotter::PLOT.BasicLine("DebugDemod", "PhaseError", "plotv", phaseout);

    diff               = (filtered.Slice((int)(OSR * 16), phaseout.GetSize() - (int)(OSR * 16) - 1) -
            (phaseout.Slice((int)(OSR * 16), phaseout.GetSize() - (int)(OSR * 16) - 1)));
    FloatM phaseRotate = MATH.Average(diff);
    diff -= phaseRotate;
    FloatM rmsError = (MATH.Deg(MATH.RMS(diff)));
    FloatM pkPhaseError = MATH.Deg(MATH.Max(diff));
    
    if(moreResults.GetSize())
        moreResults.SetValue(0, pkPhaseError);

    results.rmsPhaseErrorDegrees = rmsError;

    if (enablePlots)
    {

        GsmPlotData plotData;
        plotData.results          = results;
        plotData.phaseErrorVsTime = diff;
        plotData.evmVsSymbol =
            100.0 *
            MATH.Sqrt(ierror.Slice(20, ierror.GetSize() - 20 - 1) * ierror.Slice(20, ierror.GetSize() - 20 - 1) +
                      qerror.Slice(20, ierror.GetSize() - 20 - 1) * qerror.Slice(20, ierror.GetSize() - 20 - 1));
        plotData.sampleRate = sampleRate;
        VSA.Math.InterleaveComplex(iIdealArray.Slice((int)(OSR * 16), (int)(iIdealArray.GetSize() - OSR * 16 - 1)),
                                   qIdealArray.Slice((int)(OSR * 16), (int)(iIdealArray.GetSize() - OSR * 16 - 1)),
                                   plotData.cplxIdeal);
        VSA.Math.InterleaveComplex(iArray.Slice((int)(OSR * 16), (int)(iArray.GetSize() - OSR * 16 - 1)),
                                   qArray.Slice((int)(OSR * 16), (int)(iIdealArray.GetSize() - OSR * 16 - 1)),
                                   plotData.cplxMeasure);
        plotData.cplxMeasure *= slop;

        plotData.magErrorVsTime = magErrorVsSymbol;

        PlotDemodData(plotData, plotTag);
    }
}
void ModDemodGsm::PlotDemodData(GsmPlotData &data, const StringS &plotTag)
{

    RfPowerSpectrum spectrumPlot;
    spectrumPlot.CreateFromCplxTime(data.cplxMeasure, data.sampleRate, 10e3, 0.0);
    FloatM1D plotArray = spectrumPlot.GetPowerSpectrumArray();
    plotArray          = CONV.VoltsTodBm(MATH.Sqrt(plotArray / 2.0), 50.0);

    VSAPlotter::PLOT.SetGlobalBackgroundColor(16); // Black
    VSAPlotter::PlotConfiguration pconfigx = VSAPlotter::PLOT.GetConfigLine();
    pconfigx.yaxisconfig.Label             = "EVM%";
    pconfigx.xaxisconfig.Label             = "Symbol Number";
    int offsetx                            = 50;
    VSAPlotter::PLOT.LockedLine("GmskDemod_" + plotTag, "evmVsSymbol", "evm", data.evmVsSymbol, offsetx, 0, 25, 25,
                                pconfigx);

    pconfigx.yaxisconfig.Label = "Phase Error [DEG]";
    pconfigx.xaxisconfig.Label = "Sample";
    VSAPlotter::PLOT.LockedLine("GmskDemod_" + plotTag, "phaseErrorVsTime", "phaseError",
                                MATH.Deg(MATH.Abs(data.phaseErrorVsTime)), offsetx, 25, 25, 25, pconfigx);

    pconfigx.yaxisconfig.Label = "[dBm]";
    pconfigx.xaxisconfig.Label = " ";
    VSAPlotter::PLOT.LockedLine("GmskDemod_" + plotTag, "Spectrum", "Spectrum", plotArray, 26, 0, 23, 50, pconfigx);

    VSAPlotter::PlotConfiguration pconfig = VSAPlotter::PLOT.GetConfigConstellation();
    pconfig.plotconfig.Title              = "";
    pconfig.plotconfig.SubTitle           = "";
    pconfig.dataconfig.Type               = PAIRS_LINE_CIRCLES_PLOT;

    pconfig.dataconfig.Type = PAIRS_PLUSES_PLOT;
    VSAPlotter::PLOT.LockedXY("GmskDemod_" + plotTag, "Constellation", "constellation measure",
                              data.results.constellation, 0, 0, 25, 50, pconfig);

    pconfig.dataconfig.Type = PAIRS_CIRCLES_PLOT;
    VSAPlotter::PLOT.LockedXY("GmskDemod_" + plotTag, "Constellation", "constellation ideal",
                              data.results.constellationIdeal, 0, 0, 25, 50, pconfig);
    //

    pconfigx.yaxisconfig.Label = "";
    pconfigx.xaxisconfig.Label = "Sample";

    FloatM1D im, qm, ii, qi;
    VSA.Math.DeInterleaveComplex(data.cplxMeasure, im, qm);
    VSA.Math.DeInterleaveComplex(data.cplxIdeal, ii, qi);

    VSAPlotter::PLOT.LockedLine("GmskDemod_" + plotTag, "I/Q", "iMeasured", im, 0, 50, 75, 50, pconfigx);
    VSAPlotter::PLOT.LockedLine("GmskDemod_" + plotTag, "I/Q", "qMeasured", qm, 0, 50, 75, 50, pconfigx);
    VSAPlotter::PLOT.LockedLine("GmskDemod_" + plotTag, "I/Q", "iRef", ii, 0, 50, 75, 50, pconfigx);
    VSAPlotter::PLOT.LockedLine("GmskDemod_" + plotTag, "I/Q", "qRef", qi, 0, 50, 75, 50, pconfigx);

    StringS htmlText;
    char    buff[1000];

    htmlText = "<html><head></head><body bgcolor=\"black\"><p>&nbsp;</p>";
    htmlText += "<table border=\"0\" cellspacing=\"2\" cellpadding=\"2\" "
                "align=\"left\"><caption>Summary</caption>";

    // Site column text
    htmlText += "<tbody><tr><td>&nbsp;</td><font color=\"yellow\">";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">Site %d&nbsp;&nbsp;&nbsp;&nbsp;</td>", iter.GetValue());
        htmlText += buff;
    }
    htmlText += "</font></tr>";

    // EVM (rms)
    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">RMS EVM (%)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", data.results.evmPercent[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";
    // htmlText += "<font color=\"white\">";

    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Frequency Error "
                "[Hz] </td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", data.results.frequencyErrorHz[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">RMS Phase Error "
                "[DEG] </td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>",
                 data.results.rmsPhaseErrorDegrees[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">RMS Mag Error [%] </td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>",
                 data.results.rmsMagnitudeError[*iter].GetScalarValue() * 100.0);
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    //
    //    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">GFSK Power
    //    [dBm] </td>";
    //    for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    //    {
    //        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>",
    //        plotData.demodResults.gfskBurstPowerdBm[*iter].GetScalarValue());
    //        htmlText += buff;
    //    }
    //    htmlText += "</tr></font>";
    //
    //        htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">EDR
    //        Power [dBm] </td>";
    //    for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    //    {
    //        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>",
    //        plotData.demodResults.edrBurstPowerdBm[*iter].GetScalarValue());
    //        htmlText += buff;
    //    }
    //    htmlText += "</tr></font>";
    //
    //         htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Num
    //         Slots  </td>";
    //    for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    //    {
    //        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>",
    //        plotData.demodResults.numSlots[*iter].GetScalarValue());
    //        htmlText += buff;
    //    }
    //    htmlText += "</tr></font>";
    //
    //             htmlText += "<font color=\"white\"><tr><td
    //             nowrap=\"nowrap\">Burst Duration [samples]  </td>";
    //    for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    //    {
    //        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>",
    //        plotData.demodResults.burstDurationSamples[*iter].GetScalarValue());
    //        htmlText += buff;
    //    }
    //    htmlText += "</tr></font>";

    htmlText += "</tr>";
    htmlText += "</font></tbody></table></body></html>";

    VSAPlotter::PLOT.LockedHTML("GmskDemod_" + plotTag, "Results", htmlText, 76, 0, 24, 100);
}

    }; // namespace APPS
};     // namespace UTL         
