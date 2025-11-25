///////////////////////////////////////////////////////////////////
// Name:          ModDemodIQCal.cpp
// Purpose:       I/Q Modulator Calibration Wrapper
// Author:        James Kondel
// Copyright:     (c) LTXC 2014
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0          Nov 11, 2014    Created
//
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodIQCal.h"
#include <map>


namespace UTL {
    namespace APPS {

// James stuff below   5 Nov 2014

IqCalibration::IqCalibration()
    : IqCorrector("IqCalibration")
{
    // m_CorrectionAlgo = new IQModulatorCal();

    m_recorderPath = "/tmp/" + static_cast<std::string>(SYS.GetProgramFileName()) + ".cal";
    m_FreqRecorder.SetFilePath(m_recorderPath);
}
IqCalibration::IqCalibration(const IqCalibration &that)
    : IqCorrector(that)
{
    *this = that;
    //    printf("This %p     That %p\n", &m_CorrectionAlgo,
    //    &that.m_CorrectionAlgo);
}
IqCalibration::~IqCalibration()
{
    //    if(m_CorrectionAlgo)
    //        delete m_CorrectionAlgo;
    //
}
IqCorrector *IqCalibration::Clone() { return (static_cast<IqCorrector *>(new IqCalibration(*this))); }
void         IqCalibration::SetIqCalibrationRunMode(const IQCalibrationRunMode &mode)
{

    //  if(m_CorrectionAlgo)
    if (mode == IQ_CAL_RUN_IMMEDIATE_AS_REQUIRED)
        m_CorrectionAlgo.SetCalRunImmediate(true);
    else
        m_CorrectionAlgo.SetCalRunImmediate(false);

    //  m_CorrectionAlgo.SetIqCalibrationRunMode(mode);
}

void IqCalibration::ClearCalPoints() { m_FreqRecorder.ClearCalPoints(); }
void IqCalibration::AddCalPoint(const FloatS &frequency, const PinM &rfPin)
{
    m_FreqRecorder.AddCalPoint(frequency.GetScalarValue(), static_cast<std::string>(rfPin.GetText()));
}
void IqCalibration::RunCalibration()
{

    //    if(!m_CorrectionAlgo)
    //    {
    //        fprintf(stderr, "IqCalibration::RunCalibration()->Error, correction
    //        algorithm not set!\n");
    //        return;
    //    }
    m_FreqRecorder.ReadFreqFile();

    m_FreqRecorder.PrintCalPoints();

    int numPointsToCal = m_FreqRecorder.GetNumCalpoints();
    int returnval;
    for (int i = 0; i < numPointsToCal; i++)
    {
        CalPoint point;
        returnval = m_FreqRecorder.ReadCalPoint(i, point);
        if (returnval < 0)
        {
            fprintf(stderr, "IqCalibration::RunCalibration() -> Error, invalid cal "
                            "point index\n");
        }
        else
        {
            FloatS filter   = 50e6;
            PinM   pinToUse = PinM(StringS(point.GetPinName().c_str()));
            FloatS Freq     = FloatS(point.GetRfFreq());

            printf("Calibrating IQ Modulator at %f on Pin %s using filter %f\n", point.GetRfFreq(),
                   point.GetPinName().c_str(), filter.GetScalarValue());
            m_CorrectionAlgo.GenerateIqCalfactors(pinToUse, filter, Freq);

            filter = 100e6;
            printf("Calibrating IQ Modulator at %f on Pin %s using filter %f\n", point.GetRfFreq(),
                   point.GetPinName().c_str(), filter.GetScalarValue());
            m_CorrectionAlgo.GenerateIqCalfactors(pinToUse, filter, Freq);
        }
    }
}
void IqCalibration::ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray, FloatS &sampleRate, const FloatS &awgFilter,
                                    const FloatM &RfFrequency, const PinM &RfSourcePin, const BoolS &splitMode,
                                    const StringS &waveName)
{
    // FloatM1D icorr(iArray.GetSize());
    //  FloatM1D qcorr(qArray.GetSize());
    FloatM1D cplx;
    MD_MATH.InterleaveComplex(iArray, qArray, cplx);
    FloatS1D results;
    MD_MATH.OccupiedBandwidthComplex(cplx[*ActiveSites.Begin()], sampleRate, sampleRate, 99.9, results);

    FloatS filter  = awgFilter;
    FloatS rfFreq  = RfFrequency[*ActiveSites.Begin()];
    FloatS maxFreq = (FloatS(results[0]) / 2.0) + fabs(results[1]); // 17 Oct 2016 added centroid freq
    maxFreq *= 1.01;
    if (results[0] > 120e6)
    {
        fprintf(stderr,
                "IqCalibration::Warning->Calibration does not support "
                "bandwidths exceeding 120MHz. Signal bandwidth is %f\n",
                results[0]);
    }
    // printf("MaxFreq  ");
    //   maxFreq.Print();
    //     printf("%f ", results[1]);
    if (!SYS.TesterSimulated())
        m_CorrectionAlgo.CalibrateIqWaveforms(RfSourcePin, iArray, qArray, iArray, qArray, sampleRate, maxFreq, filter,
                                              rfFreq);
    //   m_CorrectionAlgo.CalibrateIqWaveforms( RfSourcePin , iArray , qArray
    //   ,icorr , qcorr, sampleRate, maxFreq, filter , rfFreq);

    m_FreqRecorder.ReadFreqFile();
    m_FreqRecorder.AddCalPoint(rfFreq, static_cast<std::string>(RfSourcePin.GetText()));
    m_FreqRecorder.WriteFreqFile();

    // iArray = icorr;
    //  qArray = qcorr;
}

/////////////////////////////////////////////////////////////
//
// DOt11Ac stuff....
//
/////////////////////////////////////////////////////////////
Dot11AcIqCalibration::Dot11AcIqCalibration()
    : IqCorrector("Dot11AcIqCalibration")
{
}
Dot11AcIqCalibration::Dot11AcIqCalibration(const Dot11AcIqCalibration &that)
    : IqCorrector(that)
{
    *this = that;
    //    printf("This %p     That %p\n", &m_CorrectionAlgo,
    //    &that.m_CorrectionAlgo);
}
Dot11AcIqCalibration::~Dot11AcIqCalibration()
{
    //    if(m_CorrectionAlgo)
    //        delete m_CorrectionAlgo;
    //
}
IqCorrector *Dot11AcIqCalibration::Clone() { return (static_cast<IqCorrector *>(new Dot11AcIqCalibration(*this))); }

void Dot11AcIqCalibration::ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray, FloatS &sampleRate,
                                           const FloatS &awgFilter, const FloatM &RfFrequency, const PinM &RfSourcePin,
                                           const BoolS &splitMode, const StringS &waveName)
{

    //  printf("Dot11AcIqCalibration::ApplyCorrection\n");

    // FloatM1D icorr(iArray.GetSize());
    //  FloatM1D qcorr(qArray.GetSize());
    FloatM1D cplx;
    MD_MATH.InterleaveComplex(iArray, qArray, cplx);
    FloatS1D results;
    MD_MATH.OccupiedBandwidthComplex(cplx[*ActiveSites.Begin()], sampleRate, sampleRate, 99.9, results);

    cplx.Clear();

    FloatS filter  = awgFilter;
    FloatS rfFreq  = RfFrequency[*ActiveSites.Begin()];
    FloatS maxFreq = FloatS(results[0]) / 2.0;

    StringS waveNameLoc = waveName;
    if (waveName == "")
        waveNameLoc = "Dot11AcCalibrationWave";

    FloatS digFs = 200e6;
    {

        if (results[0] > 100e6)
            digFs = 400e6;
    }

    if (!RunTime.TestForLicenseFeature("HBF400") && digFs > 250e6) // hummingbird 400MHz
    {
        fprintf(stderr, "Dot11AcIqCalibration->Warning::License not found for "
                        "Humminbird high speed ADC, unable to calibrate "
                        "waveform\n");

        return;
    }

    if (!SYS.TesterSimulated())
        m_CorrectionAlgo.CorrectWaveformGeneral(RfSourcePin, waveNameLoc, iArray, qArray, rfFreq, 110e6, filter,
                                                sampleRate, digFs, splitMode);
}
/*
class NighthawkFmBandIqCalibration:public IqCorrector
{

    public:
        NighthawkFmBandIqCalibration();
        NighthawkFmBandIqCalibration(const NighthawkFmBandIqCalibration& that);
        ~NighthawkFmBandIqCalibration();


        ///\brief Applies IQ calibration to a waveform
        ///
        ///This API will apply calibration to a baseband waveform.
        virtual void ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray, FloatS
&sampleRate, const FloatS &awgFilter, const FloatM &RfFrequency, const PinM
&RfSourcePin, const BoolS &splitMode = false, const StringS &waveName = "" );

        ///\brief Does this calibration require a unique waveform per center
frequency? Yes!
        virtual BoolS RequiresWaveformPerCenterFreq(){return(true);};

        ///\brief Required clone method.
        virtual IqCorrector * Clone();



};*/
/////////////////////////////////////////////////////////////
//
// Nighthawk FM Band Stuff
//
/////////////////////////////////////////////////////////////
NighthawkFmBandIqCalibration::NighthawkFmBandIqCalibration()
    : IqCorrector("NighthawkFmBandIqCalibration")
{
}
NighthawkFmBandIqCalibration::NighthawkFmBandIqCalibration(const NighthawkFmBandIqCalibration &that)
    : IqCorrector(that)
{
    *this = that;
    //    printf("This %p     That %p\n", &m_CorrectionAlgo,
    //    &that.m_CorrectionAlgo);
}
NighthawkFmBandIqCalibration::~NighthawkFmBandIqCalibration()
{
    //    if(m_CorrectionAlgo)
    //        delete m_CorrectionAlgo;
    //
}
IqCorrector *NighthawkFmBandIqCalibration::Clone()
{
    return (static_cast<IqCorrector *>(new NighthawkFmBandIqCalibration(*this)));
}

FloatM NighthawkFmBandIqCalibration::RunMeasure(const FloatM &RfFrequency, const PinM &RfSourcePin, FloatM &perr,
                                                FloatM &merr, const UnsignedS &numAvg)
{

    FloatS    loOffset = 5e6;
    FloatS    digFs    = 1.953125e6; // 3.84MHz/4;
    FloatS    digFF    = 12.52e3;    // digFs/digN;
    UnsignedS digN     = (unsigned)MATH.Round(digFs / digFF);

    FloatS toneFreq = MATH.Round(100e3 / digFF) * digFF;
    // toneFreq.Print();

    FloatS    awgFF = digFF;
    FloatS    awgFs = 1.953125e6 * 32; // 30.72MHz;
    UnsignedS awgN  = (unsigned)MATH.Round(awgFs / awgFF);

    //        digN.Print();
    //        digFs.Print();
    //        (digFs/digN).Print();
    //        awgN.Print();
    //        awgFs.Print();
    //         (awgFs/awgN).Print();

    //     perr.Print();
    //     merr.Print();

    FloatM1D iLoc = MATH.SineFrequency(awgFs, awgN, 1.0, toneFreq, 0.0);
    FloatM1D qLoc = MATH.SineFrequency(awgFs, awgN, 1.0, toneFreq, MATH.Rad(-90.0));

    // MD_MATH.NormalizeToRss(iLoc, qLoc);

    MD_MATH.QuadraturePhaseCorrection(iLoc, qLoc, perr);
    iLoc *= merr;

    MD_MATH.NormalizeToRss(iLoc, qLoc);

    RF.DefineSetup("NhawkFmBandIqCalibration", RfSourcePin, RF_SOURCE_MOD);
    //   RF.DefineSetup("NhawkFmBandIqCalibration", RfSourcePin, RF_MEASURE);

    RF.ResolveSetup("NhawkFmBandIqCalibration");
    RF.SelectSetup("NhawkFmBandIqCalibration");

    RF.EnableModulation(RfSourcePin);

    RF.DefineWaveform("NhawkFmBandCalWave", RfSourcePin, awgFs, 50e6, RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);
    RF.LoadWaveform("NhawkFmBandCalWave", iLoc, qLoc, RF_TONE_1, true);
    RF.SelectWaveform("NhawkFmBandCalWave", RfSourcePin, RF_MODULATION_I_Q);

    RF.SetSource(RfSourcePin, -105/*dBm*/, RfFrequency);
    RF.Prepare();
    TIME.Wait(20e-3);

    RF.StartAWG(RfSourcePin, RF_MODULATION_I_Q);

    RF.DefineSetup("NhawkFmBandIqCalibrationMeasure", RfSourcePin, RF_MEASURE);

    RF.ResolveSetup("NhawkFmBandIqCalibrationMeasure");
    RF.SelectSetup("NhawkFmBandIqCalibrationMeasure");

    //  RF.SelectSetup("NhawkFmBandIqCalibration");
    RF.SetMeasureUser(RfSourcePin, RF_LOOPBACK, -50/*dBm*/, RfFrequency, loOffset, RF_FILTER_LOW_PASS, 50e6, 50e6);
    RF.SelectWaveform("NhawkFmBandCalWave", RfSourcePin, RF_MODULATION_I_Q);
    RF.SetSource(RfSourcePin, -15/*dBm*/, RfFrequency);

    RF.Prepare();
    TIME.Wait(20e-3);

    RF.SetMeasureUser(RfSourcePin, RF_LOOPBACK, -50/*dBm*/, RfFrequency, loOffset, RF_FILTER_LOW_PASS, 50e6, 50e6);

    RF.SetDigitizer(RfSourcePin, digFs, digN, 50e6, RF_HIGH_PRECISION, numAvg, RF_AVERAGE_UTP, 1, MATH.Abs(loOffset),
                    RF_LO_FREQUENCY, MATH.Abs(loOffset));
    RF.Prepare();
    TIME.Wait(20e-3);

    RF.StartAWG(RfSourcePin, RF_MODULATION_I_Q);
    TIME.Wait(10e-3);
    // RF.SetSource(RfSourcePin, -10dBm, RfFrequency);
    RF.StartMeasure(RfSourcePin);

    RF.Wait(RfSourcePin);

    TIME.Wait(1 / digFF * (numAvg + 1));

    FloatM1D timeDomain;
    RF.ReadTimeDomain(RfSourcePin, RF_DATA_RAW, timeDomain, UTL_VOID);

    // VSAPlotter::PLOT.BasicLine("NighthawkFMCalibration", "TimeDomain",
    // "timeDomain", timeDomain);

    RfPowerSpectrum spec;
    spec.CreateFromCplxTime(timeDomain, digFs, digFF, 0.0);
    //  spec.Plot("NhawkCalSpec");

    FloatM usb         = spec.GetTonePower(-toneFreq);
    FloatM lsb         = spec.GetTonePower(toneFreq);
    FloatM suppression = usb - lsb;

    return (suppression);
}

void NighthawkFmBandIqCalibration::ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray, FloatS &sampleRate,
                                                   const FloatS &awgFilter, const FloatM &RfFrequency,
                                                   const PinM &RfSourcePin, const BoolS &splitMode,
                                                   const StringS &waveName)
{

    if (RfFrequency[*ActiveSites.Begin()] < 300e6)
    {
        FloatM pval = 0.0;
        FloatM mval = 0.0;

        if (!m_CarrierFreqToGain.count(RfFrequency[*ActiveSites.Begin()]))
        {
            printf("NighthawkFmBandIqCalibration\n");
            printf("Calibrating at frequency %f\n", RfFrequency[*ActiveSites.Begin()].GetScalarValue());
            FloatM    m       = 1.0;
            FloatM    p       = 0.0;
            UnsignedS a       = 1;
            FloatM    rawSupp = RunMeasure(RfFrequency, RfSourcePin, p, m, a);

            FloatM maxSupp = 0.0;

            FloatML suppressionValues;
            FloatS  pStart = -35.0;
            FloatS  pStop  = 35.0;
            FloatS  pStep  = 1.0;
            printf("Step 1 of 3....");
            for (FloatS phaseErr = pStart; phaseErr <= pStop; phaseErr += pStep)
            {

                FloatM    merror      = 1.0;
                FloatM    perr        = phaseErr;
                UnsignedS avgs        = 1;
                FloatM    suppression = RunMeasure(RfFrequency, RfSourcePin, perr, merror, avgs);

                for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
                {
                    if (suppression[*siterator] > maxSupp[*siterator])
                    {
                        maxSupp[*siterator] = suppression[*siterator];
                        pval[*siterator]    = phaseErr;
                    }
                }

                // suppression.Print();

                //  printf("\n");

                suppressionValues.PushBack(suppression);
            }

            //     VSAPlotter::PLOT.BasicLine("IQCAL", "psweep", "sweepPhase",
            //     suppressionValues);

            suppressionValues.Clear();

            pStart = 0.8;
            pStop  = 1.3;
            pStep  = 0.1;

            maxSupp = 0.0;

            for (FloatS magErr = pStart; magErr <= pStop; magErr += pStep)
            {

                FloatM    merror      = magErr;
                FloatM    perr        = pval;
                UnsignedS avgs        = 1;
                FloatM    suppression = RunMeasure(RfFrequency, RfSourcePin, perr, merror, avgs);

                for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
                {
                    if (suppression[*siterator] > maxSupp[*siterator])
                    {
                        maxSupp[*siterator] = suppression[*siterator];
                        mval[*siterator]    = magErr;
                    }
                }

                // suppression.Print();

                //   printf("\n");

                suppressionValues.PushBack(suppression);
            }
            printf("Done!\n");
            printf("Step 2 of 3....");

            //   VSAPlotter::PLOT.BasicLine("IQCAL", "psweep", "sweepMag",
            //   suppressionValues);
            suppressionValues.Clear();

            // printf("************************************************************\n");
            //////////////////////
            //////////////////////
            ///////////////////////
            /////////////////////
            maxSupp = 0.0;

            FloatM pvalOld = pval;
            for (FloatS phaseErr = -10.0; phaseErr <= 10.0; phaseErr += 0.1)

            {

                FloatM pcorr = pvalOld + phaseErr;

                FloatM    merror      = mval;
                FloatM    perr        = pcorr;
                UnsignedS avgs        = 1;
                FloatM    suppression = RunMeasure(RfFrequency, RfSourcePin, perr, merror, avgs);

                for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
                {
                    if (suppression[*siterator] > maxSupp[*siterator])
                    {
                        maxSupp[*siterator] = suppression[*siterator];
                        pval[*siterator]    = pcorr[*siterator];
                    }
                }
                //    suppression.Print();
                //         printf("\n");
                suppressionValues.PushBack(suppression);
            }

            //  VSAPlotter::PLOT.BasicLine("IQCAL", "psweep", "sweepPhaseAgain",
            //  suppressionValues);
            suppressionValues.Clear();

            //       printf("************************************************************\n");
            //  printf("************************************************************\n");
            //  printf("************************************************************\n");

            maxSupp       = 0.0;
            FloatM magOld = mval;
            //      magOld.Print();

            for (FloatS magErr = -0.3; magErr <= 0.3; magErr += 0.01)
            {

                FloatM mcorr = magOld + magErr;

                //         phaseErr.Print();
                FloatM    merror      = mcorr;
                FloatM    perr        = pval;
                UnsignedS avgs        = 1;
                FloatM    suppression = RunMeasure(RfFrequency, RfSourcePin, perr, merror, avgs);

                for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
                {
                    if (suppression[*siterator] > maxSupp[*siterator])
                    {
                        maxSupp[*siterator] = suppression[*siterator];
                        mval[*siterator]    = mcorr[*siterator];
                    }
                }

                //  suppression.Print();

                //   printf("\n");

                suppressionValues.PushBack(suppression);
            }
            //   VSAPlotter::PLOT.BasicLine("IQCAL", "psweep", "sweepMagAgain",
            //   suppressionValues);
            suppressionValues.Clear();

            printf("Done!\n");
            printf("Step 3 of 3....");

            //////////////////////
            //////////////////////
            ///////////////////////
            /////////////////////
            pvalOld = pval;
            maxSupp = 0.0;
            for (FloatS phaseErr = -5.0; phaseErr <= 5.0; phaseErr += 0.1)

            {

                FloatM pcorr = pvalOld + phaseErr;

                FloatM    merror      = mval;
                FloatM    perr        = pcorr;
                UnsignedS avgs        = 16;
                FloatM    suppression = RunMeasure(RfFrequency, RfSourcePin, perr, merror, avgs);

                for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
                {
                    if (suppression[*siterator] > maxSupp[*siterator])
                    {
                        maxSupp[*siterator] = suppression[*siterator];
                        pval[*siterator]    = pcorr[*siterator];
                    }
                }
                //   suppression.Print();
                //       printf("\n");
                suppressionValues.PushBack(suppression);
            }

            //    VSAPlotter::PLOT.BasicLine("IQCAL", "psweep",
            //    "sweepPhaseAgainAgain", suppressionValues);
            suppressionValues.Clear();

            magOld  = mval;
            maxSupp = 0.0;
            for (FloatS magErr = -0.1; magErr <= 0.1; magErr += 0.01)
            {

                FloatM mcorr = magOld + magErr;

                FloatM    merror      = mcorr;
                FloatM    perr        = pval;
                UnsignedS avgs        = 16;
                FloatM    suppression = RunMeasure(RfFrequency, RfSourcePin, perr, merror, avgs);

                for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
                {
                    if (suppression[*siterator] > maxSupp[*siterator])
                    {
                        maxSupp[*siterator] = suppression[*siterator];
                        mval[*siterator]    = mcorr[*siterator];
                    }
                }

                // suppression.Print();

                //   printf("\n");

                suppressionValues.PushBack(suppression);
            }
            //   VSAPlotter::PLOT.BasicLine("IQCAL", "psweep", "sweepMagAgainAgain",
            //   suppressionValues);
            suppressionValues.Clear();
            printf("Done!\n");

            //     mval.Print();
            //     pval.Print();
            //     maxSupp.Print();

            printf("Result = ");
            (rawSupp - maxSupp).Print();

            m_CarrierFreqToGain[RfFrequency[*ActiveSites.Begin()]]  = mval;
            m_CarrierFreqToPhase[RfFrequency[*ActiveSites.Begin()]] = pval;
        }

        mval = m_CarrierFreqToGain[RfFrequency[*ActiveSites.Begin()]];
        pval = m_CarrierFreqToPhase[RfFrequency[*ActiveSites.Begin()]];

        MD_MATH.QuadraturePhaseCorrection(iArray, qArray, pval);
        iArray *= mval;

        MD_MATH.NormalizeToRss(iArray, qArray);
    }

    //  MD_MATH.QuadraturePhaseCorrection(iArray, qArray, -6.95);
    //        iArray*=1.00966;
    //
    //
    //         MD_MATH.NormalizeToRss(iArray, qArray);
}

#if 0
/////////////////////////////////////////////////////////////
//
//LTE stuff....
//
/////////////////////////////////////////////////////////////
LteIqCalibration::LteIqCalibration():IqCorrector("LteIqCalibration")
{
 
    
}
LteIqCalibration::LteIqCalibration(const LteIqCalibration& that):IqCorrector(that)
{   *this=that;
//    printf("This %p     That %p\n", &m_CorrectionAlgo, &that.m_CorrectionAlgo);
} 
LteIqCalibration::~LteIqCalibration()
{
//    if(m_CorrectionAlgo)     
//        delete m_CorrectionAlgo;
// 
    
} 
IqCorrector * LteIqCalibration::Clone()
{
    return(static_cast<IqCorrector*> (new LteIqCalibration(*this)));
}

void LteIqCalibration::ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray, FloatS &sampleRate, const FloatS &awgFilter, const FloatM &RfFrequency, const PinM &RfSourcePin, const BoolS &splitMode , const StringS &waveName  )
{

  //  printf("Dot11AcIqCalibration::ApplyCorrection\n");

    // FloatM1D icorr(iArray.GetSize()); 
   //  FloatM1D qcorr(qArray.GetSize());
//    FloatM1D cplx;
//    MD_MATH.InterleaveComplex(iArray, qArray, cplx);
//    FloatS1D results;
//    MD_MATH.OccupiedBandwidthComplex(cplx[*ActiveSites.Begin()] , sampleRate, sampleRate, 99.9, results);
//    
//    
  //        cplx.Clear();
    
    FloatS filter = awgFilter;
    FloatS rfFreq = RfFrequency[*ActiveSites.Begin()];
   // FloatS maxFreq = FloatS(results[0])/2.0;
   FloatS digFs = 245.76MHz;
   FloatS      DIG_IF      = 150MHz; 
    
    StringS waveNameLoc = waveName;
    if(waveName == "")
        waveNameLoc = "LteIqCalibrationWave";
        
     
 
      
//    if(!RunTime.TestForLicenseFeature("HBF400") && digFs> 250MHz) //hummingbird 400MHz  
//    {
//        fprintf(stderr, "LteIqCalibration->Warning::License not found for Humminbird high speed ADC, unable to calibrate waveform\n");
//    
//        return;
//    
//    }
//        
    
    
    if(!SYS.TesterSimulated())
      m_CorrectionAlgo.CorrectWaveform_LTE_General(RfSourcePin,waveNameLoc,  iArray,  qArray, rfFreq,  DIG_IF, filter, sampleRate, digFs, splitMode);

      
 

}

#endif

    }; // namespace APPS
};     // namespace UTL         
