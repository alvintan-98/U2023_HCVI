/*************************************************************************\
* (c) Copyright 2019-2022, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGONTestLibHUT.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include <cmath>
#include <list>
#include <iomanip>
#include <functional>
#include <sys/utsname.h>
#include "UTL_ModDemod.h" 
#include "cosmos/cosmlib/numeric/EngValue.h"
#include "support_lib/rf/rfUnitTestDebug.h"
#include "include/dev/UTLRFConnectionMap.h"
#include "support_lib/rf_config/RFConfigManager.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "config/icpi_wdsp/WDSPGlobals.h"
//#include "GNUplotSV.h"

using namespace std;

namespace
{
  /* verbose levels:
     0 - test names
     1 - fail + all of above
     2 - subtest names + all of above
     3 - subtest3 names + cout objects + all of above
     4 - all calls + P/F + all of above
     5 - expected vs actual + all of above
  */

    PinM pina("pina"), pinA("pinA");
    PinM pinb("pinb"), pinB("pinB");
    PinM pinc("pinc"), pinC("pinC");
    PinM pind("pind"), pinD("pinD");
    PinM pinShared("pinShared");
    PinM pinSwept("pinSwept");
    PinM pinSwept2("pinSwept2");
    PinM pinOctalSrc1("pinOctalSrc1");
    PinM pinOctalSrc2("pinOctalSrc2");
    PinM pinOctalMsr1("pinOctalMsr1");
    PinM pinOctalMsr2("pinOctalMsr2");
    PinM pinRfSwg("pinRfSwg"), pinDspSwg("pinDspSwg");
    PinM pinDmm("pinDmm");
    PinML pinsaA("pinsaA");
    PinML pinsab("pinsab");
    PinML pinsabcd("pinsabcd"), pinsABCD("pinsABCD");
    PinML pwrs("pwrs");
    
    //keep Buddy Sites of the same brick. odd+odd, even + even
    //TODO: For an even brick only config buddySites[2] = {SITE_3 + SITE_4, SITE_1 + SITE_2};
    Sites buddySites[2] = {SITE_1 + SITE_2, SITE_3 + SITE_4};
    Sites crossBrickSites[2] = {SITE_1 + SITE_3, SITE_2 + SITE_4};
    
    bool AutoCalLoadboardOpened = false;
    bool isWDSP(false);
    bool is6GHzGen(false);
    //bool REDDRAGONIsHB = false;
    bool isSaveToAwav(false);
    bool isExhaustiveTests(false);
    bool measureAllSites(true);
    int  numGens(0);
    int numAWGKS(0);
    
    int rdVersion(8);
    bool isRD6(false);
    //flag to determine if system should limit tests to max freq of 6GHz (depends on if it's a 6GHz gen system, or if RD6
    bool limitTo6GHz(false);
    bool isKS(false); //Keysight AWG in config

    double const delta(2.0);
    FloatM1D cfSim(8, 0.0);

    FloatS ALBConnectDelay = 0.100;   // After making ALB port connections


    void saveToFiles(std::string const &name, int const &numPins, FloatM1D dataM1D, FloatM speriod) {
        if (!isSaveToAwav)
            return;
        std::string const wavePath(stringVar("AwavDirectory", "/tmp"));
        if (!wavePath.empty())
            IO.SetWavePath(wavePath.c_str());
        IO.WriteWave(name.c_str(), WAVE_RRECT, dataM1D, speriod);
    }

    bool GetFloatArrayBin( StringS filePathname, FloatS1D &fAry )
    {   // use this function to read a binary file with data into an array of FloatS1D 
        IntS    fileNum;
        fileNum = IO.Open(filePathname, "r");
        if (fileNum == 0) {
            StringS message;
            message = "  ERROR: Failed to open BINARY file " + filePathname;
            message.Print();
            return(false);
        }
        IO.Read(fileNum, fAry);
        //IntS sizeVec = fAry.GetSize();
        //sizeVec.Print();
        //FloatS firstVal = fAry[1];
        //firstVal.Print();
        IntS errorClosing = IO.Close(fileNum);
        if ( errorClosing != 0 ) {
            StringS message;
            message = "ERROR: Failed to close BINARY file " + filePathname;
            message.Print();
        }
        return(true);
    } 

    struct TestPinPair {
        PinM const &pinSrc;
        PinM const &pinMsr;
        double const levelSrc;
        double const levelMsr;
        double const fundamental;
        unsigned const harmonic;
        RF_MEASURE_MODE const measMode;
        RFAutoCalConnectModeS const connection;

        void print(std::ostream &stm, char sep = ' ') const {
          static std::string const measModeStr[] = { "Scalar", "Incident", "Reflected", "Loopback" };
          stm << measModeStr[measMode] << sep << sep << "pinSrc" << sep << pinSrc << sep << sep << "pinMsr" << sep << pinMsr << sep << sep << "levelSrc" << sep << levelSrc << "dBm" << sep << sep << "levelMsr" << sep << levelMsr << "dBm" << sep << sep;
          if (harmonic > 1)
              stm << "fundamental" << sep << std::setprecision(2) << Cosmos::FrequencyValue(fundamental) << sep << sep << "harmonic" << sep << harmonic;
          else
              stm << "frequency" << sep << std::setprecision(2) << Cosmos::FrequencyValue(fundamental);
        }
    };
    typedef std::list<TestPinPair> TestPinPairList;

    struct TestMeasure {
        virtual bool isUtp() const = 0;
        virtual bool isDdc() const = 0;
        virtual bool isAsync() const = 0;

        virtual std::ostream &print(std::ostream &stm, char sep = ' ') const = 0;

        virtual void setupMeasure(TestPinPair const &testPinPair) const = 0;

        virtual void checkMeasureResults(TestPinPair const &testPinPair, SITE site, const double testMeasureDelta = delta) {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
            PinM const &pinSrc(testPinPair.pinSrc);
            PinM const &pinMsr(testPinPair.pinMsr);

            // loadboard calfactor
            FloatM1D cf;
            VERBOSE(RF.ReadAutoCalLoadBoardFactors(pinSrc, pinMsr, testPinPair.connection, FloatM(testPinPair.fundamental * testPinPair.harmonic), cf, cfSim));
            FloatM target_td((isSim()) ? 0.0 : testPinPair.levelSrc);
            if (isSim() || RF_INCIDENT != testPinPair.measMode) // no calfactors for incident with 50Ohm termination
                target_td += MATH.Log(cf[2] * cf[2] + cf[3] * cf[3] + 1e-21) * 10.0;
            FloatM target_fd(target_td - ((isAsync() && !isSim()) ? 1.76 : 0.0));

            // power
            FloatM power;
            VERBOSE(RF.ReadPower(pinMsr, power, target_td));
            VERBOSE_CHECK_CLOSE(pinMsr, target_td, power, 3*testMeasureDelta);
            
            // envelopePower
            FloatM envelopePower;
            VERBOSE(RF.ReadEnvelopePower(pinMsr, envelopePower, target_td));
            VERBOSE_CHECK_CLOSE(pinMsr, target_td, envelopePower, 3*testMeasureDelta);

            // power user
            FloatS const if_frequency(RF.GetMeasureIFFrequency(pinMsr)[site]);
            FloatM powerUser;
            VERBOSE(RF.ReadPowerUser(pinMsr, if_frequency, powerUser, target_fd));
            VERBOSE_CHECK_CLOSE(pinMsr, target_fd, powerUser, 3*testMeasureDelta);

            // calfactors
            FloatM rfc, rfg, ifg;
            VERBOSE(RF.ReadCalFactorsRF(pinMsr, rfc));
            VERBOSE(rfg = RF.GetMeasureRFGain(pinMsr));
            VERBOSE(ifg = RF.GetMeasureIFGain(pinMsr));
            VERBOSE_CHECK_CLOSE(pinMsr, rfc, - rfg - ifg, 1e-3);

            // time domain raw
            FloatM1D tr;
            VERBOSE(RF.ReadTimeDomain(pinMsr, RF_DATA_RAW, tr, UTL_VOID));
            UnsignedS bin = RF.GetMeasureBin(pinMsr)[site];
            FloatM ptr = (isDdc() ? MATH.ComplexPowerFFT(tr)[bin] : MATH.PowerFFT(tr)[bin]);
            ptr = MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfg - ifg;
            VERBOSE_CHECK_CLOSE(pinMsr, target_td, ptr, testMeasureDelta);
            if (isSaveToAwav) {
                std::ostringstream stm;
                stm << __FILE__ << "_" <<  __CLASS_NAME__ << "_PowerFFT_";
                testPinPair.print(stm, '_');
                print(stm, '_');
                stm << "_" << pinSrc.GetChannelName(site) << "_" << pinMsr.GetChannelName(site);
                saveToFiles(stm.str(), 1, tr, 1.0);
#if 0
                GNUPlotSV plot("PowerFFT", "PowerFFT");
                plot.SetPersist();
                plot.SetXLabel("Time");
                plot.SetYLabel("dB");
                plot.PlotYSeries(0, tr[site]);
                plot.Close();
#endif
            }

            FloatM1D trs;
            VERBOSE(RF.ReadTimeDomain(pinMsr, 2, 3, RF_DATA_RAW, trs, UTL_VOID));
            int const factor(isDdc() ? 2 : 1);
            if (!isAsync() && isUtp())
            {
                FloatM1D slc = tr.Slice(2*factor, (2+3)*factor-1);
                FloatM1D dif = slc - trs;
                VERBOSE_CHECK_CLOSE(pinMsr, MATH.Max(dif), FloatM(0.0), 0.0);
            }
            // time domain calibrated
            FloatM1D tc;
            VERBOSE(RF.ReadTimeDomain(pinMsr, RF_DATA_CALIBRATED, tc, UTL_VOID));
            FloatM ptc = (isDdc() ? MATH.ComplexPowerFFT(tc)[bin] : MATH.PowerFFT(tc)[bin]);
            ptc = MATH.Log(10.0 * ptc + 1e-21) * 10.0;
            VERBOSE_CHECK_CLOSE(pinMsr, target_td, ptc, 3*testMeasureDelta);
            if (isSaveToAwav) {
                std::ostringstream stm;
                stm << __FILE__ << "_" << __CLASS_NAME__ << "_PowerFFTCalibrated_";
                testPinPair.print(stm, '_');
                print(stm, '_');
                stm << "_" << pinSrc.GetChannelName(site) << "_" << pinMsr.GetChannelName(site);
                saveToFiles(stm.str(), 1, tr, 1.0);
            }

            if (isUtp() && !isDdc()) {
                // fft raw
                FloatM1D ffr;
                VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_FFT, RF_DATA_RAW, ffr, UTL_VOID));
                FloatM pffr = MATH.Log(10.0 * (ffr[bin*2]*ffr[bin*2] + ffr[bin*2+1]*ffr[bin*2+1]) + 1e-21) * 10.0 - rfg - ifg;
                VERBOSE_CHECK_CLOSE(pinMsr, target_fd, pffr, testMeasureDelta);

                // fft calibrated
                FloatM1D ffc;
                VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_FFT, RF_DATA_CALIBRATED, ffc, UTL_VOID));
                FloatM pffc = MATH.Log(10.0 * (ffc[bin*2]*ffc[bin*2] + ffc[bin*2+1]*ffc[bin*2+1]) + 1e-21) * 10.0;
                VERBOSE_CHECK_CLOSE(pinMsr, target_fd, pffc, testMeasureDelta);
            }

            // power fft raw
            FloatM1D fpr;
            VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_POWER_FFT, RF_DATA_RAW, fpr, UTL_VOID));
            FloatM pfpr = MATH.Log(10.0 * fpr[bin] + 1e-21) * 10.0 - rfg - ifg;
            VERBOSE_CHECK_CLOSE(pinMsr, target_fd, pfpr, testMeasureDelta);

            // power fft calibrated
            FloatM1D fpc;
            VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_POWER_FFT, RF_DATA_CALIBRATED, fpc, UTL_VOID));
            FloatM pfpc = MATH.Log(10.0 * fpc[bin] + 1e-21) * 10.0;
            VERBOSE_CHECK_CLOSE(pinMsr, target_fd, pfpc, 3*testMeasureDelta);

            // log dBm fft raw
            FloatM1D fmr;
            VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_LOG_DBM, RF_DATA_RAW, fmr, UTL_VOID));
            VERBOSE_CHECK_CLOSE(pinMsr, target_fd, fmr[bin] - rfg - ifg, testMeasureDelta);

            // log dBm fft calibrated
            FloatM1D fmc;
            VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_LOG_DBM, RF_DATA_CALIBRATED, fmc, UTL_VOID));
            VERBOSE_CHECK_CLOSE(pinMsr, target_fd, fmc[bin], 3*testMeasureDelta);

            // log dBc fft raw
            FloatM1D fcr;
            VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_LOG_DBC, RF_DATA_RAW, fcr, UTL_VOID));
            VERBOSE_CHECK_CLOSE(pinMsr, 0.0, fcr[bin], 0.0);

            // log dBc fft calibrated
            FloatM1D fcc;
            VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_LOG_DBC, RF_DATA_CALIBRATED, fcc, UTL_VOID));
            VERBOSE_CHECK_CLOSE(pinMsr, 0.0, fcc[bin], 0.0);
        }
        
        virtual void checkMeasureExternalResults(TestPinPair const &testPinPair, SITE site) {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
            PinM const &pinSrc(testPinPair.pinSrc);
            PinM const &pinMsr(testPinPair.pinMsr);
            
//            std::cout << "Entering External Source Measure Check Results. " << std::endl;
            double error = 7.0;
            double msr_offset = 15.0;

            // loadboard calfactor
            FloatM1D cf;
            VERBOSE(RF.ReadAutoCalLoadBoardFactors(pinSrc, pinMsr, testPinPair.connection, FloatM(testPinPair.fundamental * testPinPair.harmonic), cf, cfSim));
            FloatM target_td((isSim()) ? 0.0 : testPinPair.levelSrc);
            if (isSim() || RF_INCIDENT != testPinPair.measMode) // no calfactors for incident with 50Ohm termination
                target_td += MATH.Log(cf[2] * cf[2] + cf[3] * cf[3] + 1e-21) * 10.0;
                target_td -= msr_offset;
            FloatM target_fd(target_td - ((isAsync() && !isSim()) ? 1.76 : 0.0));

            // power
            FloatM power;
            VERBOSE(RF.ReadPower(pinMsr, power, target_td));
            VERBOSE_CHECK_CLOSE(pinMsr, target_td, power, error);

            // envelopePower
            FloatM envelopePower;
            VERBOSE(RF.ReadEnvelopePower(pinMsr, envelopePower, target_td));
            VERBOSE_CHECK_CLOSE(pinMsr, target_td, envelopePower, error);

            // power user
            FloatS const if_frequency(RF.GetMeasureIFFrequency(pinMsr)[site]);
            FloatM powerUser;
            VERBOSE(RF.ReadPowerUser(pinMsr, if_frequency, powerUser, target_fd));
            VERBOSE_CHECK_CLOSE(pinMsr, target_fd, powerUser, error);

            // calfactors
            FloatM rfc, rfg, ifg;
            VERBOSE(RF.ReadCalFactorsRF(pinMsr, rfc));
            VERBOSE(rfg = RF.GetMeasureRFGain(pinMsr));
            VERBOSE(ifg = RF.GetMeasureIFGain(pinMsr));
            VERBOSE_CHECK_CLOSE(pinMsr, rfc, - rfg - ifg, 1e-3);

            // time domain raw
            FloatM1D tr;
            VERBOSE(RF.ReadTimeDomain(pinMsr, RF_DATA_RAW, tr, UTL_VOID));
            UnsignedS bin = RF.GetMeasureBin(pinMsr)[site];
            FloatM ptr = (isDdc() ? MATH.ComplexPowerFFT(tr)[bin] : MATH.PowerFFT(tr)[bin]);
            ptr = MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfg - ifg;
            VERBOSE_CHECK_CLOSE(pinMsr, target_td, ptr, error);
            if (isSaveToAwav) {
                std::ostringstream stm;
                stm << __FILE__ << "_" <<  __CLASS_NAME__ << "_PowerFFT_";
                testPinPair.print(stm, '_');
                print(stm, '_');
                stm << "_" << pinSrc.GetChannelName(site) << "_" << pinMsr.GetChannelName(site);
                saveToFiles(stm.str(), 1, tr, 1.0);
#if 0
                GNUPlotSV plot("PowerFFT", "PowerFFT");
                plot.SetPersist();
                plot.SetXLabel("Time");
                plot.SetYLabel("dB");
                plot.PlotYSeries(0, tr[site]);
                plot.Close();
#endif
            }

            FloatM1D trs;
            VERBOSE(RF.ReadTimeDomain(pinMsr, 2, 3, RF_DATA_RAW, trs, UTL_VOID));
            int const factor(isDdc() ? 2 : 1);
            if (!isAsync() && isUtp())
            {
                FloatM1D slc = tr.Slice(2*factor, (2+3)*factor-1);
                FloatM1D dif = slc - trs;
                VERBOSE_CHECK_CLOSE(pinMsr, MATH.Max(dif), FloatM(0.0), 0.0);
            }
            // time domain calibrated
            FloatM1D tc;
            VERBOSE(RF.ReadTimeDomain(pinMsr, RF_DATA_CALIBRATED, tc, UTL_VOID));
            FloatM ptc = (isDdc() ? MATH.ComplexPowerFFT(tc)[bin] : MATH.PowerFFT(tc)[bin]);
            ptc = MATH.Log(10.0 * ptc + 1e-21) * 10.0;
            VERBOSE_CHECK_CLOSE(pinMsr, target_td, ptc, error);
            if (isSaveToAwav) {
                std::ostringstream stm;
                stm << __FILE__ << "_" << __CLASS_NAME__ << "_PowerFFTCalibrated_";
                testPinPair.print(stm, '_');
                print(stm, '_');
                stm << "_" << pinSrc.GetChannelName(site) << "_" << pinMsr.GetChannelName(site);
                saveToFiles(stm.str(), 1, tr, 1.0);
            }

            if (isUtp() && !isDdc()) {
                // fft raw
                FloatM1D ffr;
                VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_FFT, RF_DATA_RAW, ffr, UTL_VOID));
                FloatM pffr = MATH.Log(10.0 * (ffr[bin*2]*ffr[bin*2] + ffr[bin*2+1]*ffr[bin*2+1]) + 1e-21) * 10.0 - rfg - ifg;
                VERBOSE_CHECK_CLOSE(pinMsr, target_fd, pffr, error);

                // fft calibrated
                FloatM1D ffc;
                VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_FFT, RF_DATA_CALIBRATED, ffc, UTL_VOID));
                FloatM pffc = MATH.Log(10.0 * (ffc[bin*2]*ffc[bin*2] + ffc[bin*2+1]*ffc[bin*2+1]) + 1e-21) * 10.0;
                VERBOSE_CHECK_CLOSE(pinMsr, target_fd, pffc, error);
            }

            // power fft raw
            FloatM1D fpr;
            VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_POWER_FFT, RF_DATA_RAW, fpr, UTL_VOID));
            FloatM pfpr = MATH.Log(10.0 * fpr[bin] + 1e-21) * 10.0 - rfg - ifg;
            VERBOSE_CHECK_CLOSE(pinMsr, target_fd, pfpr, error);

            // power fft calibrated
            FloatM1D fpc;
            VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_POWER_FFT, RF_DATA_CALIBRATED, fpc, UTL_VOID));
            FloatM pfpc = MATH.Log(10.0 * fpc[bin] + 1e-21) * 10.0;
            VERBOSE_CHECK_CLOSE(pinMsr, target_fd, pfpc, error);

            // log dBm fft raw
            FloatM1D fmr;
            VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_LOG_DBM, RF_DATA_RAW, fmr, UTL_VOID));
            VERBOSE_CHECK_CLOSE(pinMsr, target_fd, fmr[bin] - rfg - ifg, error);

            // log dBm fft calibrated
            FloatM1D fmc;
            VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_LOG_DBM, RF_DATA_CALIBRATED, fmc, UTL_VOID));
            VERBOSE_CHECK_CLOSE(pinMsr, target_fd, fmc[bin], error);

            // log dBc fft raw
            FloatM1D fcr;
            VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_LOG_DBC, RF_DATA_RAW, fcr, UTL_VOID));
            VERBOSE_CHECK_CLOSE(pinMsr, 0.0, fcr[bin], 0.0);

            // log dBc fft calibrated
            FloatM1D fcc;
            VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_LOG_DBC, RF_DATA_CALIBRATED, fcc, UTL_VOID));
            VERBOSE_CHECK_CLOSE(pinMsr, 0.0, fcc[bin], 0.0);
        }
    };
    typedef std::list<TestMeasure *> TestMeasureList;

    struct TestMeasureComplete : public TestMeasure {
        double const band;
        RFPrecisionS const precision;
        unsigned const avgs;
        RFAverageModeS const avgMode;
        bool const lowSampling; // valid if !ddc
        double const carrier; // ddc if carrier != 0.0
        double const loOffset;
        double const rate; // srate if decim<=1 else crate
        unsigned const decimationRatio;
        double const dspFilter;
        unsigned const samples;
        RFPerformanceS const performance;
        RFSyncModeS const syncMode;
        FloatM const diplexer;
        double const filter;
        bool const syncDDC;
        bool const utpSync;
        bool const fir;

        TestMeasureComplete(double band, RFPrecisionS const &precision, unsigned avgs, RFAverageModeS const &avgMode,
                            bool lowSampling, double carrier, double loOffset, double rate, unsigned decimationRatio,
                            double dspFilter, unsigned samples, RFPerformanceS const &performance, RFSyncModeS const &syncMode,
                            FloatM const &diplexer, double filter, bool syncDDC = false, bool utpSync = false, bool fir = false) :
            band(band), precision(precision), avgs(avgs), avgMode(avgMode),
            lowSampling(lowSampling), carrier(carrier), loOffset(loOffset), rate(rate), decimationRatio(decimationRatio),
            dspFilter(dspFilter), samples(samples), performance(performance), syncMode(syncMode),
            diplexer(diplexer), filter(filter), syncDDC(syncDDC), utpSync(utpSync), fir(fir) {
        }
        virtual ~TestMeasureComplete() {}

        bool isUtp() const { return RF_AVERAGE_UTP == avgMode; }
        bool isDdc() const { return 0.0 != carrier; }
        bool isSrate() const { return 1 >= decimationRatio; }
        bool isHighSnr() const { return RF_PERFORMANCE_HIGH_SNR == performance; }
        bool isAsync() const { return RF_SYNC_MODE_ASYNCHRONOUS == syncMode; }
        bool isStandard() const { return UTL_VOID != diplexer && 0.0 == diplexer; }

        std::ostream &print(std::ostream &stm, char sep = ' ') const {
            stm << std::setprecision(0) << Cosmos::FrequencyValue(band)
                << sep << ((isUtp()) ? "utp" : "pwr");
            if (isHighSnr()) stm << sep << "highsnr";
            if (isAsync()) stm << sep << "async";
            //if (rate >= 192e6) stm << sep << "192msps";
            //else if (rate >= 64e6) stm << sep << "64msps";
            if (!isStandard()) stm << sep << "user";
            return stm;
        }

        void setupMeasure(TestPinPair const &testPinPair) const {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

            // measure
            PinM const &pinMsr(testPinPair.pinMsr);
            if (isStandard()) { // standard
// v1 void SetMeasure(cPinML, cRFMeasModeS, cFM   MaxLevel, cFM   Freq, cFM   ResBand, cUS Avg=1, cRFAvgModeS=UTP, cRFSyncModeS=SYNC, cBS SyncDDC=f, cBS UTPSync=f);
//-v2 void SetMeasure(cPinML, cRFMeasModeS, cFM1D MaxLevel, cFM1D Freq, cFM1D ResBand, cUS Avg=1, cRFAvgModeS=UTP, cRFSyncModeS=SYNC, cBS SyncDDC=f, cBS UTPSync=f); // not tested because loop per site thus PinM single value only
                VERBOSE(RF.SetMeasure(pinMsr, testPinPair.measMode, testPinPair.levelMsr, testPinPair.fundamental, band, avgs, avgMode, syncMode, syncDDC, utpSync)); // v1
                // check HUT setup match valid driver setup table in REDDRAGON_DATA::GetMeasureData()
                VERBOSE_CHECK_CLOSE(pinMsr, carrier, RF.GetDigitizerCarrier(pinMsr), 0);
                VERBOSE_CHECK_CLOSE(pinMsr, rate, RF.GetMeasureSampleRate(pinMsr), 0);
                VERBOSE_CHECK_EQUAL(pinMsr, samples, RF.GetMeasureSamples(pinMsr));
            }
            else { // user
//-v1 void SetDigitizer(cPinML, cFS SRate,            cUS Samples,                                        cUS Avg=1, cRFAvgModeS=UTP);                                                                           // v5(cDSPFiltTypeS=DSP_LPF) // not tested because cal requires DSP_BPF
//-v2 void SetDigitizer(cPinML, cFS SRate,            cUS Samples,                cFS FiltFreq, cRFPrecS, cUS Avg  , cRFAvgModeS, cUS Loops, cBS LowSampling,                     cBS SyncDDC=f, cBS UTPSync=f); // v5(cDSPFiltTypeS=DSP_LPF) // not tested because cal requires DSP_BPF
// v3 void SetDigitizer(cPinML, cFS SRate,            cUS Samples, cDSPFiltTypeS, cFS FiltFreq, cRFPrecS, cUS Avg  , cRFAvgModeS, cUS Loops, cBS LowSampling,                     cBS SyncDDC=f, cBS UTPSync=f); // v5
//-v4 void SetDigitizer(cPinML, cFS CRate, cUS Decim, cUS Samples,                cFS FiltFreq, cRFPrecS, cUS Avg  , cRFAvgModeS, cUS Loops, cBS LowSampling,                     cBS SyncDDC=f, cBS UTPSync=f); // v5(cDSPFiltTypeS=DSP_LPF) // not tested because cal requires DSP_BPF
//-v5 void SetDigitizer(cPinML, cFS CRate, cUS Decim, cUS Samples, cDSPFiltTypeS, cFS FiltFreq, cRFPrecS, cUS Avg  , cRFAvgModeS, cUS Loops, cBS LowSampling,                     cBS SyncDDC=f, cBS UTPSync=f); // not tested because RD requires dighb with ddc
//-v6 void SetDigitizer(cPinML, cFS SRate,            cUS Samples,                cFS FiltFreq, cRFPrecS, cUS Avg  , cRFAvgModeS, cUS Loops, cFM Carrier, cRFFreqTypeS, cFM Freq, cBS SyncDDC=f, cBS UTPSync=f); // v9(cDSPFiltTypeS=DSP_LPF) // not tested because cal requires DSP_BPF
// v7 void SetDigitizer(cPinML, cFS SRate,            cUS Samples, cDSPFiltTypeS, cFS FiltFreq, cRFPrecS, cUS Avg  , cRFAvgModeS, cUS Loops, cFM Carrier, cRFFreqTypeS, cFM Freq, cBS SyncDDC=f, cBS UTPSync=f); // v9
//-v8 void SetDigitizer(cPinML, cFS CRate, cUS Decim, cUS Samples,                cFS FiltFreq, cRFPrecS, cUS Avg  , cRFAvgModeS, cUS Loops, cFM Carrier, cRFFreqTypeS, cFM Freq, cBS SyncDDC=f, cBS UTPSync=f); // v9(cDSPFiltTypeS=DSP_LPF) // not tested because cal requires DSP_BPF
// v9 void SetDigitizer(cPinML, cFS CRate, cUS Decim, cUS Samples, cDSPFiltTypeS, cFS FiltFreq, cRFPrecS, cUS Avg  , cRFAvgModeS, cUS Loops, cFM Carrier, cRFFreqTypeS, cFM Freq, cBS SyncDDC=f, cBS UTPSync=f);
                DSPFilterTypeS const dspFilterType(isWDSP ? DSP_FILTER_LOW_PASS : ((dspFilter < 150e6) ? DSP_FILTER_BYPASS : DSP_FILTER_BANDPASS));
                double msbfilterfreq = isWDSP ? ((diplexer == 3200e6) ? 2400e6 : 900e6) : dspFilter;// Set MSB filter frequency for filter combo 13 WDSP
                if (!isDdc())
                    if (isSrate())
                        if (DSP_FILTER_LOW_PASS == dspFilterType) {
                            // TODO v1
                            VERBOSE(RF.SetDigitizer(pinMsr, rate, samples, msbfilterfreq, precision, avgs, avgMode, 1, lowSampling, syncDDC, utpSync)); // v2 // TODO not tested because cal requires DSP_BPF and RD requires dighb with ddc
                        }
                        else
                            VERBOSE(RF.SetDigitizer(pinMsr, rate, samples, dspFilterType, dspFilter, precision, avgs, avgMode, 1, lowSampling, syncDDC, utpSync)); // v3 // TODO not tested because RD requires dighb with ddc
                    else
                        if (DSP_FILTER_LOW_PASS == dspFilterType)
                            VERBOSE(RF.SetDigitizer(pinMsr, rate*decimationRatio, decimationRatio, samples, msbfilterfreq, precision, avgs, avgMode, 1, lowSampling, syncDDC, utpSync)); // v4 // TODO not tested because cal requires DSP_BPF and RD requires dighb with ddc
                        else
                            VERBOSE(RF.SetDigitizer(pinMsr, rate*decimationRatio, decimationRatio, samples, dspFilterType, dspFilter, precision, avgs, avgMode, 1, lowSampling, syncDDC, utpSync)); // v5 // TODO not tested because RD requires dighb with ddc
                else
                    if (isSrate())
                        if (DSP_FILTER_LOW_PASS == dspFilterType)
                            VERBOSE(RF.SetDigitizer(pinMsr, rate, samples, msbfilterfreq, precision, avgs, avgMode, 1, carrier, RF_IF_FREQUENCY, FloatS(0.0), syncDDC, utpSync)); // v6 // TODO not tested because cal requires DSP_BPF
                        else
                            VERBOSE(RF.SetDigitizer(pinMsr, rate, samples, dspFilterType, dspFilter, precision, avgs, avgMode, 1, carrier, RF_IF_FREQUENCY, FloatS(0.0), syncDDC, utpSync)); // v7
                    else
                        if (DSP_FILTER_LOW_PASS == dspFilterType)
                            VERBOSE(RF.SetDigitizer(pinMsr, rate*decimationRatio, decimationRatio, samples, msbfilterfreq, precision, avgs, avgMode, 1, carrier, RF_IF_FREQUENCY, FloatS(0.0), syncDDC, utpSync)); // v8 // TODO not tested because cal requires DSP_BPF
                        else
                            VERBOSE(RF.SetDigitizer(pinMsr, rate*decimationRatio, decimationRatio, samples, dspFilterType, dspFilter, precision, avgs, avgMode, 1, carrier, RF_IF_FREQUENCY, FloatS(0.0), syncDDC, utpSync)); // v9

// v1 void SetMeasureUser(cPinML, cRFMeasModeS, cFM   MaxLevel, cFM   Freq, cFM   LOOffset, cRFFiltTypeS, cFM   IF_FiltFreq, cFM   DiplexerFreq=UTL_VOID, cRFPerfS=LIN, cRFSyncModeS=SYNC, cUM Harmonic=1);
//tv2 void SetMeasureUser(cPinML, cRFMeasModeS, cFM1D MaxLevel, cFM1D Freq, cFM1D LOOffset, cRFFiltTypeS, cFM1D IF_FiltFreq, cFM1D DiplexerFreq=UTL_VOID, cRFPerfS=LIN, cRFSyncModeS=SYNC, cUM Harmonic=1);
//tv3 void SetMeasureUser(cPinML, cRFMeasModeS, cFM   MaxLevel, cFM   Freq, cFM   LOOffset, cFM   OccupiedBw,                                             cRFPerfS=LIN, cRFSyncModeS=SYNC, cUM Harmonic=1); // TODO not tested on RD
//tv4 void SetMeasureUser(cPinML, cRFMeasModeS, cFM1D MaxLevel, cFM1D Freq, cFM1D LOOffset, cFM1D OccupiedBw,                                             cRFPerfS=LIN, cRFSyncModeS=SYNC, cUM Harmonic=1); // TODO not tested on RD
//other 4 versions with DSA params are nh only
                RFFilterTypeS const filterType((filter == 1e6) ? RF_FILTER_BAND_PASS : ((diplexer == 3200e6) ? RF_FILTER_HIGH_PASS : RF_FILTER_LOW_PASS));
                VERBOSE(RF.SetMeasureUser(pinMsr, testPinPair.measMode, testPinPair.levelMsr, testPinPair.fundamental, loOffset, filterType, filter, diplexer, performance, syncMode, testPinPair.harmonic)); // v1
                VERBOSE_CHECK_CLOSE(pinMsr, carrier, RF.GetDigitizerCarrier(pinMsr), 0);
                VERBOSE_CHECK_CLOSE(pinMsr, rate, RF.GetMeasureSampleRate(pinMsr), 0);
                VERBOSE_CHECK_EQUAL(pinMsr, samples, RF.GetMeasureSamples(pinMsr));

                //VERBOSE(RF.SetMeasureEnvelopePower(pinMsr, samples, 0, 1)); // not need to call since on by default. cannot be tested here. should be tested with pulse and modulation
                if (fir)
                    VERBOSE(RF.EnableTimeDomainCalibration(pinMsr));
                else
                    VERBOSE(RF.DisableTimeDomainCalibration(pinMsr));
            }
        }
    };

    void runTestMeasure(TestPinPairList const &testPinPairs, TestMeasureList const &tests, const double testDelta = delta) {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
        StringS const setupName("SetupTest");
        unsigned const testPinPairsLen(testPinPairs.size());
        unsigned const testLen(tests.size());
        
//        int numActiveSites = ActiveSites.GetNumSites();
        Sites allSites(ActiveSites);

        unsigned pdx(1);
        for (auto const &testPinPair : testPinPairs) {              
            std::ostringstream stm;
            PinM const &pinSrc(testPinPair.pinSrc);
            PinM const &pinMsr(testPinPair.pinMsr);
            stm << "Test Pin pair " << (pdx++) << " of " << testPinPairsLen << ":  ";
            testPinPair.print(stm);
            subTestHeader(stm.str().c_str());

            // setup
            VERBOSE(RF.DefineSetup(setupName, pinSrc, RF_SOURCE_CW, RF_GEN_SPLIT));
            VERBOSE(RF.DefineSetup(setupName, pinMsr, RF_MEASURE));
            VERBOSE(RF.ResolveSetup(setupName));
            if (verboseLevel() >= 5)
                UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();
            VERBOSE(RF.SelectSetup(setupName));

            // source
            VERBOSE(RF.SetSource(testPinPair.pinSrc, testPinPair.levelSrc, testPinPair.fundamental * testPinPair.harmonic));

            unsigned tdx(1);
            for (auto const &test : tests) {
                std::ostringstream stm;
                stm << "  Subtest " << (tdx++) << " of " << testLen << ":  ";
                test->print(stm);
                subTestHeader(stm.str().c_str());

                test->setupMeasure(testPinPair);
                VERBOSE(RF.Prepare());
                
                if(!measureAllSites) //Measure for only 1 Site. add && pdx>1 if we want first PinPair to test all Sites regardless
                {
                    RunTime.SetActiveSites(*ActiveSites.Begin());
                }                
                
                for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) 
                {
                    SITE const site(*str);
                    std::ostringstream stm;
                    stm << "    site " << site << " :  Src," << std::setw(13) << std::left << pinSrc.GetChannelName(site) << ", Msr," << std::setw(13) << pinMsr.GetChannelName(site) << std::right;
                    subTestHeader(stm.str().c_str());

                    RunTime.SetActiveSites(site);

                    if (!isSim())
                    {
                        VERBOSE(RF.ConnectAutoCalLoadBoard(pinSrc, pinMsr, testPinPair.connection));
                        TIME.Wait(ALBConnectDelay);
                    }
                    // capture (StartMeasure() waits for all system delays)
                    VERBOSE(RF.StartMeasure(pinMsr));
                    VERBOSE_CHECK_EQUAL(pinMsr, false, RF.Wait(pinMsr));

                    // Could code below be out of site loop (port per site are per module so should be no interaction)?
                    // No.  ALB only has one THRU --> only one site can be active at a time.
                    BoolM1D overangeM1D;
                    VERBOSE(RF.ReadDigitizerOverrangeFlag(pinMsr, overangeM1D, UTL_VOID));
                    VERBOSE_CHECK_EQUAL(pinMsr, false, overangeM1D);

                    test->checkMeasureResults(testPinPair, site, testDelta);
                    BREAKPOINT("AfterTest", stm.str().c_str(), 1);
                }
                RunTime.SetActiveSites(allSites);
            }
            VERBOSE(RF.DeleteSetup(setupName));
        }
    }    

    // fill in tables with input from tables in REDDRAGON_DATA::GetMeasureData()
    // diplexer == 0.0: Measure Standard, else Measure User
    // RD requires dighb using ddc, thus make sure carrier = loOffset (carrier != 0)
    TestMeasureList const testMeasuresStandard_DigHB = {
        // TODO only dspFilter=300e6 (DSP_FILTER_BANDPASS) is tested because cal requires DSP_FILTER_BANDPASS
        // RF.SetMeasure() always using ddc (always Filter Combo 8?)
        //                                                                             exp         exp         exp     exp           exp     exp                                                      exp     exp
        //                       band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,    16, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 1e9), //  1:    0Hz async
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,    16, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), //  2:    0Hz utp
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,    16, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), //  3:    0Hz pwr
        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6, 30000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), //  4:  100Hz utp
        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6, 10000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), //  5:  300Hz pwr
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,  3000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), //  6:   1kHz utp
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,  1000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), //  7:   3kHz pwr
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 6.0000e6,  64,  300e6,   600, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), //  8:  10kHz utp
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 6.0000e6,  64,  300e6,   200, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), //  9:  30kHz pwr
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6,12.0000e6,  32,  300e6,   120, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), // 10: 100kHz utp
    };

    TestMeasureList const testMeasuresUser_DigHB = {
        // RF.SetDigitizer, RF.SetMeasureUser, test using ddc and not using ddc
        // Filter Combo 8
        //                       exp
        //                       band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,    16, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 11: 0Hz utp (user)
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,    16, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 12: 0Hz pwr (user)
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,  3000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 13: 1kHz utp (user)
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,  3000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 14: 1kHz pwr (user)
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,    16, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 15: 0Hz utp high snr (user)
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,    16, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 16: 0Hz pwr high snr (user)
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,  3000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 17: 1kHz utp high snr (user)
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,  3000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 18: 1kHz pwr high snr (user)
    };

    // diplexer == 0.0: Measure Standard, else Measure User
    TestMeasureList const testMeasuresExtraStandard_DigHB = {
        // RF.SetMeasure()  always using ddc (always Filter Combo 8?): test avg, avgMode, performance
        //                                                                             exp         exp         exp     exp           exp     exp                                                      exp     exp
        //                       band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureComplete(  100, RF_HIGH_PRECISION,  8, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6, 30000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), // 19:  100Hz pwr
      //new TestMeasureComplete(  100, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6, 30000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 1e9), //   :  100Hz async // TODO taking too long to complete
        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6, 10000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), // 20:  300Hz utp
        new TestMeasureComplete(  300, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6, 10000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 1e9), // 21:  300Hz async
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 32, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,  3000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), // 22:   1kHz pwr
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,  3000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 1e9), // 23:   1kHz async
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,  1000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), // 24:   3kHz utp
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,  1000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 1e9), // 25:   3kHz async
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 6.0000e6,  64,  300e6,   600, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), // 26:  10kHz pwr
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 6.0000e6,  64,  300e6,   600, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 1e9), // 27:  10kHz async
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 6.0000e6,  64,  300e6,   200, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), // 28:  30kHz utp
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 6.0000e6,  64,  300e6,   200, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 1e9), // 29:  30kHz async
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6,12.0000e6,  32,  300e6,   120, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), // 30: 100kHz pwr
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6,12.0000e6,  32,  300e6,   120, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 1e9), // 31: 100kHz async
    };

    TestMeasureList const testMeasuresExtraUser_DigHB = {
        // RF.SetDigitizer, RF.SetMeasureUser, test using ddc and not using ddc
        // Filter Combo 8
        //                       exp
        //                       band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6, 30000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 32:  100Hz utp (user)
        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6, 30000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 33:  100Hz pwr (user)
        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6, 10000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 34:  300Hz utp (user)
        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6, 10000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 35:  300Hz pwr (user)
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,  1000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 36:   3kHz utp (user)
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,  1000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 37:   3kHz pwr (user)
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 6.0000e6,  64,  300e6,   600, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 38:  10kHz utp (user)
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 6.0000e6,  64,  300e6,   600, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 39:  10kHz pwr (user)
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 6.0000e6,  64,  300e6,   200, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 40:  30kHz utp (user)
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 6.0000e6,  64,  300e6,   200, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 41:  30kHz pwr (user)
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6,12.0000e6,  32,  300e6,   120, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 42: 100kHz utp (user)
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6,12.0000e6,  32,  300e6,   120, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 43: 100kHz pwr (user)
        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6, 30000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 44:  100Hz utp high snr (user)
        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6, 30000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 45:  100Hz pwr high snr (user)
        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6, 10000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 46:  300Hz utp high snr (user)
        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6, 10000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 47:  300Hz pwr high snr (user)
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,  1000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 48:   3kHz utp high snr (user)
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 3.0000e6, 128,  300e6,  1000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 49:   3kHz pwr high snr (user)
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 6.0000e6,  64,  300e6,   600, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 50:  10kHz utp high snr (user)
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 6.0000e6,  64,  300e6,   600, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 51:  10kHz pwr high snr (user)
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 6.0000e6,  64,  300e6,   200, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 52:  30kHz utp high snr (user)
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 6.0000e6,  64,  300e6,   200, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 53:  30kHz pwr high snr (user)
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6,12.0000e6,  32,  300e6,   120, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 54: 100kHz utp high snr (user)
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6,12.0000e6,  32,  300e6,   120, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 55: 100kHz pwr high snr (user)
    };
    
    // fill in tables with input from tables in REDDRAGON_DATA::GetMeasureData()
    // diplexer == 0.0: Measure Standard, else Measure User
    // RD requires dighb using ddc, thus make sure carrier = loOffset (carrier != 0)
    
    TestMeasureList const testMeasuresStandard_WDSP = {
        // TODO only dspFilter=300e6 (DSP_FILTER_BANDPASS) is tested because cal requires DSP_FILTER_BANDPASS
        // RF.SetMeasure() always using ddc (always Filter Combo 8?)
        //                                                                             exp         exp         exp     exp           exp     exp                                                      exp     exp
        //                       band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 1e9), //  1:    0Hz async
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), //  2:    0Hz utp
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), //  3:    0Hz pwr
        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6,  6.000e6, 384,  0.0, 60000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), //  4:  100Hz utp
        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6,  6.000e6, 384,  0.0, 20000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), //  5:  300Hz pwr
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 12.000e6, 192,  0.0, 12000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), //  6:   1kHz utp
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 12.000e6, 192,  0.0,  4000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), //  7:   3kHz pwr
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,  2400, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), //  8:  10kHz utp
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,   800, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), //  9:  30kHz pwr
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 48.000e6,  48,  0.0,   480, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), // 10: 100kHz utp
    };
    
    TestMeasureList const testMeasuresStandard_WDSP_FC17 = {
        // TODO only dspFilter=300e6 (DSP_FILTER_BANDPASS) is tested because cal requires DSP_FILTER_BANDPASS
        // RF.SetMeasure() always using ddc (always Filter Combo 8?)
        //                                                                             exp         exp         exp     exp           exp     exp                                                      exp     exp
        //                       band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,    12, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 5e7), //  1:    0Hz async
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,    12, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 5e7), //  2:    0Hz utp
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,    12, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 5e7), //  3:    0Hz pwr
        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  0.300e6,8192,  0.0,  3008, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 5e7), //  4:  100Hz utp
        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  0.300e6,8192,  0.0,  1008, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 5e7), //  5:  300Hz pwr
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  0.300e6,8192,  0.0,   304, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 5e7), //  6:   1kHz utp
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  0.600e6,4096,  0.0,   208, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 5e7), //  7:   3kHz pwr
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,   240, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 5e7), //  8:  10kHz utp
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,    80, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 5e7), //  9:  30kHz pwr
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,    24, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 5e7), // 10: 100kHz utp
    };
    
    TestMeasureList const testMeasuresUser_WDSP = {
        // RF.SetDigitizer, RF.SetMeasureUser, test using ddc and not using ddc
        // Filter Combo 8
        //                       exp
        //                       band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.00e6,  96,  0.0,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 11: 0Hz utp (user)
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 24.00e6,  96,  0.0,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 12: 0Hz pwr (user)
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 12.00e6, 192,  0.0, 12000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 13: 1kHz utp (user)
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 12.00e6, 192,  0.0, 12000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 14: 1kHz pwr (user)
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.00e6,  96,  0.0,   128, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 15: 0Hz utp high snr (user)
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 24.00e6,  96,  0.0,   128, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 16: 0Hz pwr high snr (user)
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 12.00e6, 192,  0.0, 12000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 17: 1kHz utp high snr (user)
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 12.00e6, 192,  0.0, 12000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 18: 1kHz pwr high snr (user)
    };
    
    TestMeasureList const testMeasuresUser_WDSP_FC17 = {
        // RF.SetDigitizer, RF.SetMeasureUser, test using ddc and not using ddc
        // Filter Combo 8
        //                       exp
        //                       band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  2.40e6,1024,  0.0,    12, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 11: 0Hz utp (user)
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  2.40e6,1024,  0.0,    12, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 12: 0Hz pwr (user)
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  0.30e6,8192,  0.0,   304, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 13: 1kHz utp (user)
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  0.30e6,8192,  0.0,   304, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 14: 1kHz pwr (user)
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  2.40e6,1024,  0.0,    12, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 15: 0Hz utp high snr (user)
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  2.40e6,1024,  0.0,    12, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 16: 0Hz pwr high snr (user)
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  0.30e6,8192,  0.0,   304, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 17: 1kHz utp high snr (user)
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  0.30e6,8192,  0.0,   304, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 18: 1kHz pwr high snr (user)
    };
    
    TestMeasureList const testMeasuresUser_WDSP_FC1 = {
        // RF.SetDigitizer, RF.SetMeasureUser, test using ddc and not using ddc
        // Filter Combo 8
        //                       exp
        //                       band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    900e3,     900e3,  0.30e6,8192,  0.0,   304, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 11: 0Hz utp (user)
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,    900e3,     900e3,  0.30e6,8192,  0.0,   304, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 12: 0Hz pwr (user)
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    900e3,     900e3,  0.30e6,8192,  0.0,   304, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 15: 0Hz utp high snr (user)
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,    900e3,     900e3,  0.30e6,8192,  0.0,   304, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 16: 0Hz pwr high snr (user)
    };
    
    TestMeasureList const testMeasuresUser_WDSP_FC10 = {
        // RF.SetDigitizer, RF.SetMeasureUser, test using ddc and not using ddc
        // Filter Combo 8
        //                       exp
        //                       band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureComplete(  10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    570e6,     570e6,  9.60e6, 256,  0.0,  960, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 800e6, 1e9), // 11: 0Hz utp (user)
        new TestMeasureComplete(  10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,    570e6,     570e6,  9.60e6, 256,  0.0,  960, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 800e6, 1e9), // 12: 0Hz pwr (user)
        new TestMeasureComplete(  10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    570e6,     570e6,  9.60e6, 256,  0.0,  960, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 800e6, 1e9), // 15: 0Hz utp high snr (user)
        new TestMeasureComplete(  10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,    570e6,     570e6,  9.60e6, 256,  0.0,  960, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 800e6, 1e9), // 16: 0Hz pwr high snr (user)
    };

    TestMeasureList const testMeasuresUser_WDSP_FC13 = {
        // RF.SetDigitizer, RF.SetMeasureUser, test using ddc and not using ddc
        // Filter Combo 8
        //                       exp
        //                       band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureComplete(  10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 1843.2e6,  1843.2e6,1.2288e9,   2,  0.0,122880,RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 3.2e9, 1e9), // 11: 0Hz utp (user)
        new TestMeasureComplete(  10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 1843.2e6,  1843.2e6,1.2288e9,   2,  0.0,122880,RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 3.2e9, 1e9), // 12: 0Hz pwr (user)
        new TestMeasureComplete(  10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 1843.2e6,  1843.2e6,1.2288e9,   2,  0.0,122880,RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 3.2e9, 1e9), // 15: 0Hz utp high snr (user)
        new TestMeasureComplete(  10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 1843.2e6,  1843.2e6,1.2288e9,   2,  0.0,122880,RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 3.2e9, 1e9), // 16: 0Hz pwr high snr (user)
    };
 
    TestMeasureList const testMeasuresUser_WDSP_FC7 = {
        // RF.SetDigitizer, RF.SetMeasureUser, 
        // Filter Combo 7
        //                       exp
        //                       band   precision         avg  avgMode     lowSampling  carrier   loOffset   rate   decim dspFilt sample  performance                    syncMode                   diplxr  flt
        new TestMeasureComplete(  10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 135e6,      135e6,  9.60e6, 256,  0.0,      960,  RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 200e6, 200e6),
        new TestMeasureComplete(  10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 135e6,      135e6,  9.60e6, 256,  0.0,      960,  RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 200e6, 200e6),
        new TestMeasureComplete(  10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 135e6,      135e6,  9.60e6, 256,  0.0,      960,  RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 200e6, 200e6),
        new TestMeasureComplete(  10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 135e6,      135e6,  9.60e6, 256,  0.0,      960,  RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 200e6, 200e6),
    };
        
    // diplexer == 0.0: Measure Standard, else Measure User
    TestMeasureList const testMeasuresExtraStandard_WDSP = {
        // RF.SetMeasure()  always using ddc (always Filter Combo 8?): test avg, avgMode, performance
        //                                                                             exp         exp         exp     exp           exp     exp                                                      exp     exp
        //                       band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureComplete(  100, RF_HIGH_PRECISION,  8, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6,  6.000e6, 384,  0.0, 60000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), // 19:  100Hz pwr
      //new TestMeasureComplete(  100, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6,  6.000e6, 384,  0.0, 60000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 1e9), //   :  100Hz async // TODO taking too long to complete
        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6,  6.000e6, 384,  0.0, 20000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), // 20:  300Hz utp
        new TestMeasureComplete(  300, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6,  6.000e6, 384,  0.0, 20000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 1e9), // 21:  300Hz async
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 32, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 12.000e6, 192,  0.0, 12000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), // 22:   1kHz pwr
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 12.000e6, 192,  0.0, 12000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 1e9), // 23:   1kHz async
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 12.000e6, 192,  0.0,  4000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), // 24:   3kHz utp
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 12.000e6, 192,  0.0,  4000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 1e9), // 25:   3kHz async
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,  2400, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), // 26:  10kHz pwr
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,  2400, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 1e9), // 27:  10kHz async
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,   800, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), // 28:  30kHz utp
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,   800, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 1e9), // 29:  30kHz async
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 48.000e6,  48,  0.0,   480, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 1e9), // 30: 100kHz pwr
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 48.000e6,  48,  0.0,   480, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 1e9), // 31: 100kHz async
    };
    
    TestMeasureList const testMeasuresExtraStandard_WDSP_FC17 = {
        // RF.SetMeasure()  always using ddc (always Filter Combo 8?): test avg, avgMode, performance
        //                                                                             exp         exp         exp     exp           exp     exp                                                      exp     exp
        //                       band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureComplete(  100, RF_HIGH_PRECISION,  8, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  0.300e6,8192,  0.0,  3008, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 5e7), // 19:  100Hz pwr
      //new TestMeasureComplete(  100, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  0.300e6,8192,  0.0,  3008, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 5e7), //   :  100Hz async // TODO taking too long to complete
        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  0.300e6,8192,  0.0,  1008, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 5e7), // 20:  300Hz utp
        new TestMeasureComplete(  300, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  0.300e6,8192,  0.0,  1008, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 5e7), // 21:  300Hz async
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION, 32, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  0.300e6,8192,  0.0,   304, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 5e7), // 22:   1kHz pwr
        new TestMeasureComplete(  1e3, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  0.300e6,8192,  0.0,   304, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 5e7), // 23:   1kHz async
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  0.600e6,4096,  0.0,   208, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 5e7), // 24:   3kHz utp
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  0.600e6,4096,  0.0,   208, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 5e7), // 25:   3kHz async
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,   240, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 5e7), // 26:  10kHz pwr
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,   240, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 5e7), // 27:  10kHz async
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,    80, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 5e7), // 28:  30kHz utp
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,    80, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 5e7), // 29:  30kHz async
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,    24, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   0.0, 5e7), // 30: 100kHz pwr
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,    24, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS,   0.0, 5e7), // 31: 100kHz async
    };
    
    TestMeasureList const testMeasuresExtraUser_WDSP = {
        // RF.SetDigitizer, RF.SetMeasureUser, test using ddc and not using ddc
        // Filter Combo 8
        //                       exp
        //                       band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6,  6.000e6, 384,  0.0, 60000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 32:  100Hz utp (user)
        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6,  6.000e6, 384,  0.0, 60000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 33:  100Hz pwr (user)
        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6,  6.000e6, 384,  0.0, 20000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 34:  300Hz utp (user)
        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6,  6.000e6, 384,  0.0, 20000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 35:  300Hz pwr (user)
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 12.000e6, 192,  0.0,  4000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 36:   3kHz utp (user)
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 12.000e6, 192,  0.0,  4000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 37:   3kHz pwr (user)
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,  2400, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 38:  10kHz utp (user)
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,  2400, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 39:  10kHz pwr (user)
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,   800, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 40:  30kHz utp (user)
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,   800, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 41:  30kHz pwr (user)
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 48.000e6,  48,  0.0,   480, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 42: 100kHz utp (user)
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 48.000e6,  48,  0.0,   480, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 43: 100kHz pwr (user)
        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6,  6.000e6, 384,  0.0, 60000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 44:  100Hz utp high snr (user)
        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6,  6.000e6, 384,  0.0, 60000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 45:  100Hz pwr high snr (user)
        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6,  6.000e6, 384,  0.0, 20000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 46:  300Hz utp high snr (user)
        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6,  6.000e6, 384,  0.0, 20000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 47:  300Hz pwr high snr (user)
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 12.000e6, 192,  0.0,  4000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 48:   3kHz utp high snr (user)
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 12.000e6, 192,  0.0,  4000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 49:   3kHz pwr high snr (user)
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,  2400, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 50:  10kHz utp high snr (user)
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,  2400, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 51:  10kHz pwr high snr (user)
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,   800, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 52:  30kHz utp high snr (user)
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 24.000e6,  96,  0.0,   800, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 53:  30kHz pwr high snr (user)
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 48.000e6,  48,  0.0,   480, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 54: 100kHz utp high snr (user)
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false, 288.0000e6, 288.0000e6, 48.000e6,  48,  0.0,   480, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 55: 100kHz pwr high snr (user)
    };
    
    TestMeasureList const testMeasuresExtraUser_WDSP_FC17 = {
        // RF.SetDigitizer, RF.SetMeasureUser, test using ddc and not using ddc
        // Filter Combo 8
        //                       exp
        //                       band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  0.300e6,8192,  0.0,  3008, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 32:  100Hz utp (user)
        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  0.300e6,8192,  0.0,  3008, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 33:  100Hz pwr (user)
        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  0.300e6,8192,  0.0,  1008, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 34:  300Hz utp (user)
        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  0.300e6,8192,  0.0,  1008, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 35:  300Hz pwr (user)
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  0.600e6,4096,  0.0,   208, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 36:   3kHz utp (user)
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  0.600e6,4096,  0.0,   208, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 37:   3kHz pwr (user)
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,   240, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 38:  10kHz utp (user)
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,   240, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 39:  10kHz pwr (user)
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,    80, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 40:  30kHz utp (user)
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,    80, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 41:  30kHz pwr (user)
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,    24, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 42: 100kHz utp (user)
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,    24, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 43: 100kHz pwr (user)
        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  0.300e6,8192,  0.0,  3008, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 44:  100Hz utp high snr (user)
        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  0.300e6,8192,  0.0,  3008, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 45:  100Hz pwr high snr (user)
        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  0.300e6,8192,  0.0,  1008, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 46:  300Hz utp high snr (user)
        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  0.300e6,8192,  0.0,  1008, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 47:  300Hz pwr high snr (user)
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  0.600e6,4096,  0.0,   208, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 48:   3kHz utp high snr (user)
        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  0.600e6,4096,  0.0,   208, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 49:   3kHz pwr high snr (user)
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,   240, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 50:  10kHz utp high snr (user)
        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,   240, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 51:  10kHz pwr high snr (user)
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,    80, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 52:  30kHz utp high snr (user)
        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,    80, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 53:  30kHz pwr high snr (user)
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,    24, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 54: 100kHz utp high snr (user)
        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,      4.8e6,      4.8e6,  2.400e6,1024,  0.0,    24, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 55: 100kHz pwr high snr (user)
    };
    
//    TestMeasureList const testMeasuresExtraUser_WDSP_FC1 = { //TODO: FC1 is only fine tuned for 1kHz RBW, turn on FC1 Extra test when having full DSP Setting.
        // RF.SetDigitizer, RF.SetMeasureUser, test using ddc and not using ddc
        // Filter Combo 8
        //                       exp
        //                       band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
//        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    900.0e3,    900.0e3,  3.600e6, 512,  0.0, 36000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 32:  100Hz utp (user)
//        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,    900.0e3,    900.0e3,  3.600e6, 512,  0.0, 36000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 33:  100Hz pwr (user)
//        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    900.0e3,    900.0e3,  3.600e6, 512,  0.0, 12000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 34:  300Hz utp (user)
//        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,    900.0e3,    900.0e3,  3.600e6, 512,  0.0, 12000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 35:  300Hz pwr (user)
//        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    900.0e3,    900.0e3,  3.600e6, 512,  0.0,  1200, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 36:   3kHz utp (user)
//        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,    900.0e3,    900.0e3,  3.600e6, 512,  0.0,  1200, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 37:   3kHz pwr (user)
//        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    900.0e3,    900.0e3,  7.200e6, 256,  0.0,   720, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 38:  10kHz utp (user)
//        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,    900.0e3,    900.0e3,  7.200e6, 256,  0.0,   720, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 39:  10kHz pwr (user)
//        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    900.0e3,    900.0e3,  7.200e6, 256,  0.0,   240, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 40:  30kHz utp (user)
//        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,    900.0e3,    900.0e3,  7.200e6, 256,  0.0,   240, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 41:  30kHz pwr (user)
//        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    900.0e3,    900.0e3, 14.400e6, 128,  0.0,   144, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 42: 100kHz utp (user)
//        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,    900.0e3,    900.0e3, 14.400e6, 128,  0.0,   144, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 43: 100kHz pwr (user)
//        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    900.0e3,    900.0e3,  3.600e6, 512,  0.0, 36000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 44:  100Hz utp high snr (user)
//        new TestMeasureComplete(  100, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,    900.0e3,    900.0e3,  3.600e6, 512,  0.0, 36000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 45:  100Hz pwr high snr (user)
//        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    900.0e3,    900.0e3,  3.600e6, 512,  0.0, 12000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 46:  300Hz utp high snr (user)
//        new TestMeasureComplete(  300, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,    900.0e3,    900.0e3,  3.600e6, 512,  0.0, 12000, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 47:  300Hz pwr high snr (user)
//        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    900.0e3,    900.0e3,  3.600e6, 512,  0.0,  1200, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 48:   3kHz utp high snr (user)
//        new TestMeasureComplete(  3e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,    900.0e3,    900.0e3,  3.600e6, 512,  0.0,  1200, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 49:   3kHz pwr high snr (user)
//        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    900.0e3,    900.0e3,  7.200e6, 256,  0.0,   720, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 50:  10kHz utp high snr (user)
//        new TestMeasureComplete( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,    900.0e3,    900.0e3,  7.200e6, 256,  0.0,   720, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 51:  10kHz pwr high snr (user)
//        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    900.0e3,    900.0e3,  7.200e6, 256,  0.0,   240, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 52:  30kHz utp high snr (user)
//        new TestMeasureComplete( 30e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,    900.0e3,    900.0e3,  7.200e6, 256,  0.0,   240, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 53:  30kHz pwr high snr (user)
//        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    900.0e3,    900.0e3, 14.400e6, 128,  0.0,   144, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 54: 100kHz utp high snr (user)
//        new TestMeasureComplete(100e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_POWER, false,    900.0e3,    900.0e3, 14.400e6, 128,  0.0,   144, RF_PERFORMANCE_HIGH_SNR      , RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 55: 100kHz pwr high snr (user)
//    };
    
}

//------------------------------------------------------------------------------
// Must be first test and cannot be by-passed.
//------------------------------------------------------------------------------
TEST(LoadBoardCheck)
{
    PrintTestName();

    // Test variables
    bool loadBoardCheck_enableExtendedValidation(false); // Extended validation set to false, RD HUT .err file no longer supported.
    loadBoardCheck_enableExtendedValidation = boolVar("LoadBoardCheck_EnableExtendedValidation", loadBoardCheck_enableExtendedValidation);

    // Set ExtendedValidation so the driver will run Validate
    setExtendedValidation(loadBoardCheck_enableExtendedValidation);

    bool adapterBoardLoadDone(false);

    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    const bool isDmdxTester(testerType == "PHX");
    const char *adapterBoardName(isDmdxTester ? "autocalLB_DMDx" : "autocalLB_xs");

    Adapterboard adapterBoard(adapterBoardName);
    if (adapterBoard.Valid()) {
        BaseSymbol *adapterBoardSymbol = TR_FindSymbol(adapterBoardName);
        if (adapterBoardSymbol != NULL) {
            EV_CURTP -> SetActiveLoadboard(adapterBoardSymbol);
            std::cout << "Setting Adapterboard to " << adapterBoardName << std::endl;
            adapterBoardLoadDone = true;
        }
    }
    CHECK(adapterBoardLoadDone == true);

    UT_LoadBoardInfo(); // display load board info; no pass/fail needed
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Open loadboard
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// This must be the second test and can not be bypassed
TEST(SetupHUT)
{
    PrintTestName();
    static int loopNo = 1, verboseLvl = -1;
    std::cout << "\n###################### Loop " << std::setw(3) << loopNo << " ################################" << std::endl;
    // TODO needed? delta = floatVar("Tolerance", 0.150);
    //std::cout << "Testing with a tolerance offset of " << Cosmos::VoltageValue(delta) << std::endl;
    PinML adapterBoardPins;
    if (loopNo == 1) {
        time_t tm(time(NULL));
        struct utsname uts;
        uname(&uts);
        char hostName[HOST_NAME_MAX] = "Unknown";
        char userName[LOGIN_NAME_MAX] = "Unknown";
        gethostname(hostName, HOST_NAME_MAX);
        getlogin_r(userName, LOGIN_NAME_MAX);
  
        std::cout <<   "Date          = " << asctime(localtime(&tm))
                  <<   "Build         = " << getenv("TARGET_NAME")
                  << "\nSystem        = " << uts.sysname << " " << uts.release
                  << "\nHost          = " << hostName
                  << "\nUser          = " << userName << std::endl;
  
        StringS adapterBoardName(TestProg.GetActiveAdapterboard().GetName());
        adapterBoardPins = TestProg.GetActiveAdapterboard().GetPinList();
        std::cout << "\nAdapter Board = \"" << adapterBoardName << "\"" << std::endl;
        displayPins(adapterBoardPins);
        std::cout << "Simulator     = " << ((isSim()) ? "true" : "false") << std::endl;

        RFSystem::HwConfigTable &rfConfig(RFSystem::HwConfigTable::get());
        if (!rfConfig.isConfigValid()) return;
  
        int prevNumGens = 0;
        bool firstBoard = true;
        utl_IPinML iPins = UTL_GetInternalPinML(adapterBoardPins);
        for(Core::SlotRsrcIter slotItr(iPins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
            const Core::InstrumentInfo &brickInfo(slotItr.getInstrInfo());
            if (brickInfo.getName().find("RED_DRAGON") != std::string::npos) {
                const Core::ResourceItem &slotRItem(slotItr.getFirstResourceItem());        
                const RFSystem::RfConnectionList &rfGens(rfConfig.getBrickGenList(slotRItem));
                //std::cout << "genListCount = " << rfGens.size() << std::endl;
                numGens = rfGens.size();
                if (firstBoard) {
                    prevNumGens = numGens;
                    firstBoard = false;
                }
                if (numGens != prevNumGens)
                    std::cout << "Error: something is wrong with number of generators" << std::endl;
            }
        }
    }
    cout << "Number of Generators (per brick) = " << numGens << std::endl;
    if (verboseLvl != verboseLevel()) {
        verboseLvl = verboseLevel();
        std::cout <<   "Verbose Level = " << verboseLvl << std::endl;
    }
    isSaveToAwav = boolVar("SaveToAwav", false);
    if (isSaveToAwav)
        std::cout <<   "SaveToAwav = " << isSaveToAwav << std::endl;
    isExhaustiveTests = boolVar("ExhaustiveTests", false);
    if (isExhaustiveTests)
        std::cout <<   "ExhaustiveTests = " << isExhaustiveTests << std::endl;
    measureAllSites = boolVar("MeasureAllSites", false);
    if (measureAllSites)
        std::cout <<   "MeasureAllSites = " << measureAllSites << std::endl;

    SetUnitTestCheckAdvisory(true);

    if (loopNo++ == 1) {
        StringS TesterType;
        VERBOSE(TesterType = SYS.GetTestHeadType());
        bool isDMDx("DMDx" == TesterType || "DxV" == TesterType);
        if (isDMDx) {
            // DMDx Turning on Pins for Autocal - Not done in XSeries
            bool isWait(false);
            int const numPins(pwrs.GetNumPins());
            SYSPowerStateM1D pwrStatusM1D(numPins, SYS_POWER_OFF);
            VERBOSE(pwrStatusM1D = SYS.ReadDUTPowerStatus(pwrs));
            if (verboseLevel() >= 5) std::cout <<   "pwrStatusM1D = " << pwrStatusM1D << std::endl;
            for (int pdx(0); pdx < numPins; ++pdx)
                if (pwrStatusM1D[pdx] == SYS_POWER_OFF) {
                    VERBOSE(SYS.EnableDUTPower(pwrs[pdx]));
                    isWait = true;
                }
            if (isWait) {
                subTestHeader("waiting 20 seconds for LoadBoard to power up ....", 1);
                TIME.Wait(20.0);
                VERBOSE_CHECK(checkEqual(pwrs, SYS_POWER_ON, SYS.ReadDUTPowerStatus(pwrs)));
            }
        }        
                
        //Check if RD6
        std::string rdResourceString;
        Core::Resource reddragon6("RED_DRAGON_6G");
        if (reddragon6.any())
        {
            rdVersion = 6;
            rdResourceString = "RED_DRAGON_6G";
            isRD6 = true;
        }
        else
        {
            rdVersion = 8;
            rdResourceString = "RED_DRAGON";
        }
 
        //Check how many Keysight AWG are in config
        Core::Resource KS_AWG("AWGKS", &isKS);
        numAWGKS = KS_AWG.getNumSlots();

        // Find if connected to WDSP by going thru the connection map for RED_DRAGON bricks.
        // There is an error message in the ConnectionMap for mixed digitizers so we don't need to catch that here.
        // When multiple digitizer types are allowed with reddragon then this logic will need to change.
        RFSystem::HwConfigTable &rfConfig(RFSystem::HwConfigTable::get());
        if (rfConfig.isConfigValid()) {
            Core::Resource brickRsrcs(rdResourceString.c_str());
            std::string const wdspInstIdName("WDSP"); 
            for (Core::SlotRsrcIter slotItr(brickRsrcs); !slotItr.atEnd() && !isWDSP; ++slotItr) {
                const Core::ResourceItem &slotRItem(slotItr.getFirstResourceItem());
                RFSystem::RfConnectionList const &digs(rfConfig.getBrickDigList(slotRItem)); // get digs associated to RedDragon brick
                for (unsigned idx(0); idx < digs.size(); ++idx) {
                    Core::InstrumentInfo const &digInfo(digs[idx]->getDest().getInstrInfo());
                    Core::InstrumentId const &digId(digInfo.getId());
                    std::string const &digInstIdName(digId.getName());
                    std::size_t const pos(digInstIdName.find(wdspInstIdName));
                    if (pos != std::string::npos) {
                        isWDSP = true;
                        break;
                    }
                }
            }
            static int gen_slots[] = { 192, 193, 194, 195, 196 };
            BoolS slot_valid;
            BoardInfoStruct bd; 
            //std::cout << __LINE__ << " is6GHzGen = " << is6GHzGen << std::endl;                  
            for (int ii = 0; ii < sizeof(gen_slots)/sizeof(gen_slots[0]) && !is6GHzGen; ii++)
            {
                bd = SYS.TesterBoardInfo(TESTHEAD_CRATE, gen_slots[ii], slot_valid);
              
                if (slot_valid && bd.PartName == "RFE_GEN_SGMA_6G")
                    is6GHzGen = true;
                //std::cout << "slot_valid = " << slot_valid << " genType = " << bd.PartName << std::endl;
            }
            //std::cout << __LINE__ << " is6GHzGen = " << is6GHzGen << std::endl;                  
                    
            // TODO:::            
//            Core::Resource genRsrcs("RFE_GEN_SGMA_6G");
//            utl_IPinML iPins = UTL_GetInternalPinML(adapterBoardPins);
//            for (Core::SlotRsrcIter slotItr(iPins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) { 
//                const Core::ResourceItem &slotRItem(slotItr.getFirstResourceItem());           
//                RFSystem::RfConnectionList const &rfGens(rfConfig.getBrickGenList(slotRItem));
//                std::cout << __LINE__ << " rfGens.size = " << rfGens.size() << std::endl;
//                
//                for (unsigned idx(0); idx < rfGens.size() && !is6GHzGen; ++idx) {
//                    Core::InstrumentInfo const &iInfo(rfGens[idx]->getDest().getInstrInfo());  
//                    std::cout << __LINE__ << " rfGens name = " << iInfo.getId().partName() << std::endl;                                     
//                    if (iInfo.getId().partName() == "RFE_GEN_SGMA_6G")
//                        is6GHzGen = true;
//                }
//                std::cout << __LINE__ << " is6GHzGen = " << is6GHzGen << std::endl;
//            }

            //should we limit all HUTs to 6GHz max frequency?
            limitTo6GHz = is6GHzGen || isRD6;

        }
    }

    if (verboseLevel() >= 2)
    { 
        std::cout << "isWDSP = " << isWDSP << std::endl;
        std::cout << "RD Version " << rdVersion << std::endl;
    }

    // Need to start each loop with the instruments set to a consistent default state
    // so we get the same results each loop; e.g. some cleanups might not have happened
    // if an error was detected.
    VERBOSE(RF.Initialize());

   // open autocal LB
    AutoCalLoadboardOpened = false;
    RFAutoCalTypeS lbType(RF_AUTOCAL_NONE);
    VERBOSE(lbType = RF.GetAutoCalLoadBoardType());
    if (lbType == RF_AUTOCAL_NONE) {
        std::cout << "------------------------------------------------------------\n"
                  << "-----                                                  -----\n"
                  << "----- REQUIRES AUTOCAL LOAD BOARD TO RUN REDDRAGON HUT -----\n"
                  << "-----                                                  -----\n"
                  << "------------------------------------------------------------" << std::endl;
    }
    else {
        // open loadboard
        VERBOSE_CHECK(checkEqual(RF_AUTOCAL_OK, RF.OpenAutoCalLoadBoard(false)));
        AutoCalLoadboardOpened = true;
    }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Config APIs
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Test_Config_APIs)
{
    PrintTestName();
    
    subTestHeader("RF.Terminate");
    
    PinML pins = pina + pinA;
    double level = 5;
    double freq = 3e9;
    
    double error = 2.0;
     
    FloatM power;  
        
    Sites allSites = ActiveSites;
    RunTime.SetActiveSites(allSites);
    
    int numActiveSites = ActiveSites.GetNumSites();
         
    //perform a simple split mode and terminate 1 pin
    VERBOSE(RF.DefineSetup("setup_terminate", pins, RF_SOURCE_CW, RF_GEN_SPLIT));
    VERBOSE(RF.ResolveSetup("setup_terminate"));
    VERBOSE(RF.SelectSetup("setup_terminate"));
    VERBOSE(RF.SetSource(pins, level, freq));
    
    //make sure both our pins measure correctly before termination
    for(int pinIndex = 0; pinIndex < 2; pinIndex++)
    {
        for( int siteIndex = 0; siteIndex < (numActiveSites/2); siteIndex++)
        {
            RunTime.SetActiveSites(buddySites[siteIndex]);
            if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pins[pinIndex], RF_AUTOCAL_POWER_SENSOR));
            if (!isSim()) TIME.Wait(ALBConnectDelay);
            VERBOSE(RF.MeasureAutoCalLoadBoardPower(pins[pinIndex], level, freq, power, FloatM(level)));
        }   
        RunTime.SetActiveSites(allSites);       
        VERBOSE_CHECK_CLOSE(pins[pinIndex], level, power, error);
    }
  
    //terminate 2nd pin
    VERBOSE(RF.Terminate(pins[1]));
    
    /////////////////////////////////////////////////
    //test first pin, should produce normal results
    for( int siteIndex = 0; siteIndex < (numActiveSites/2); siteIndex++)
    {
        RunTime.SetActiveSites(buddySites[siteIndex]);
        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pins[0], RF_AUTOCAL_POWER_SENSOR));
        if (!isSim()) TIME.Wait(ALBConnectDelay);
        VERBOSE(RF.MeasureAutoCalLoadBoardPower(pins[0], level, freq, power, FloatM(level)));
    }
    RunTime.SetActiveSites(allSites);       
    VERBOSE_CHECK_CLOSE(pins[0], level, power, error);
    
    //test second pin, should be terminated, reading very low power
    for( int siteIndex = 0; siteIndex < (numActiveSites/2); siteIndex++)
    {
        RunTime.SetActiveSites(buddySites[siteIndex]);
        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pins[1], RF_AUTOCAL_POWER_SENSOR));
        if (!isSim()) TIME.Wait(ALBConnectDelay);
        VERBOSE(RF.MeasureAutoCalLoadBoardPower(pins[1], level, freq, power, FloatM(-75.0))); 
    }
    RunTime.SetActiveSites(allSites);   
    //if measured power is -75 +/- 50 dBm, we consider the pin terminated
    VERBOSE_CHECK_CLOSE(pins[1], -75, power, 50);
    
    //Set Source Again to return to normal
    VERBOSE(RF.SetSource(pins, level, freq));
    
    for(int pinIndex = 0; pinIndex < 2; pinIndex++)
    {
        for( int siteIndex = 0; siteIndex < (numActiveSites/2); siteIndex++)
        {
            RunTime.SetActiveSites(buddySites[siteIndex]);
            //make sure we are once again seeing good measurements in both pins
            if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pins[pinIndex], RF_AUTOCAL_POWER_SENSOR));
            if (!isSim()) TIME.Wait(ALBConnectDelay);
            VERBOSE(RF.MeasureAutoCalLoadBoardPower(pins[pinIndex], level, freq, power, FloatM(level)));
        }
        RunTime.SetActiveSites(allSites);
        VERBOSE_CHECK_CLOSE(pins[pinIndex], level, power, error);
    }    
          
    //terminate the first pin this time
    VERBOSE(RF.Terminate(pins[0]));
    
    /////////////////////////////////////////////////
    //test first pin, should be terminated
    for( int siteIndex = 0; siteIndex < (numActiveSites/2); siteIndex++)
    {
        RunTime.SetActiveSites(buddySites[siteIndex]);
        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pins[0], RF_AUTOCAL_POWER_SENSOR));
        if (!isSim()) TIME.Wait(ALBConnectDelay);
        VERBOSE(RF.MeasureAutoCalLoadBoardPower(pins[0], level, freq, power, FloatM(-75.0))); 
    }
    RunTime.SetActiveSites(allSites);   
    //if measured power is -75 +/- 50 dBm, we consider the pin terminated
    VERBOSE_CHECK_CLOSE(pins[0], -75, power, 50);
   
    //test second pin, should produce normal results
    for( int siteIndex = 0; siteIndex < (numActiveSites/2); siteIndex++)
    {
        RunTime.SetActiveSites(buddySites[siteIndex]);
        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pins[1], RF_AUTOCAL_POWER_SENSOR));
        if (!isSim()) TIME.Wait(ALBConnectDelay);
        VERBOSE(RF.MeasureAutoCalLoadBoardPower(pins[1], level, freq, power, FloatM(level)));
    }
    RunTime.SetActiveSites(allSites);       
    VERBOSE_CHECK_CLOSE(pins[1], level, power, error);
    
    //Set Source Again to return to normal
    VERBOSE(RF.SetSource(pins, level, freq));
    
    //Perform a final check that both pins are re-enabled
    for(int pinIndex = 0; pinIndex < 2; pinIndex++)
    {
        for( int siteIndex = 0; siteIndex < (numActiveSites/2); siteIndex++)
        {
            RunTime.SetActiveSites(buddySites[siteIndex]);
            //make sure we are once again seeing good measurements in both pins
            if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pins[pinIndex], RF_AUTOCAL_POWER_SENSOR));
            if (!isSim()) TIME.Wait(ALBConnectDelay);
            VERBOSE(RF.MeasureAutoCalLoadBoardPower(pins[pinIndex], level, freq, power, FloatM(level)));
        }
        RunTime.SetActiveSites(allSites);
        VERBOSE_CHECK_CLOSE(pins[pinIndex], level, power, error);
    }    
      
    RF.DeleteSetup("setup_terminate");
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Source
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Test_Source)
{
    PrintTestName();

    // local data
    FloatM power;
    double error = 2.0;
    
    double level[4] = {-30.0, -15.0, 0.0, 5.0};
    double frequency[6] = {1e7, 1e8, 1e9, 3e9, 5e9, 7e9};
    
    PinML pinsUsed = pina + pinA;
        
    if (isExhaustiveTests) {
        pinsUsed = pinsUsed + pinb + pinB + pinc + pinC + pind + pinD; 
    }


    int numActiveSites = ActiveSites.GetNumSites();
    Sites allSites = ActiveSites;

    int endFreqLoop = 6;
    if (limitTo6GHz)
        endFreqLoop = 5;
        
    //loop pins
    for (PinMLIter pinIndex = pinsUsed.Begin(); !pinIndex.End(); ++pinIndex) 
    {
        PinM src = *pinIndex;
        CHECK(src.Valid());
        if (!src.Valid())
            return;
            
        //loop set of frequencies and levels (i = freq, j = level)
        for (int freqIndex = 0; freqIndex < endFreqLoop; freqIndex++)
        {
        
            for (int lvlIndex = 0; lvlIndex < 4; lvlIndex++)
            {
                int testId = 0;
                
                std::ostringstream title;
                title << "\n===================================================================\n";
                char freqAndLevel[100];
                snprintf(freqAndLevel, 100, "==== FREQ: %.1e  LEVEL: %2.1f ==============\n", frequency[freqIndex], level[lvlIndex]);
                
                title << freqAndLevel;
                title << "==== Pins: " << src <<  " ==============" << endl;
                
                subTestHeader(title.str().c_str());
                // Following tests are only applicable to system with 2 generators 
                if (numGens >= 2) {
                    ///////////////////
                    // CW
                    subTestHeader("CW");
                    testId++;
                    if (verboseLevel() >= 3) 
                        std::cout << "    ii: " << testId << ", Gen Per Port High Linearity, Freq: " << frequency[freqIndex] << ", Level: " << level[lvlIndex] << std::endl;
        
                    for( int siteIndex = 0; siteIndex < (numActiveSites/2); siteIndex++)
                    {
                        RunTime.SetActiveSites(buddySites[siteIndex]);
                        if (verboseLevel() >= 3 && numActiveSites > 2) 
                            std::cout << "    Sites " << buddySites[siteIndex] << std::endl;
                        VERBOSE(RF.DefineSetup("setupSimpleCW", src, RF_SOURCE_CW));
                        VERBOSE(RF.ResolveSetup("setupSimpleCW"));
                        VERBOSE(RF.SelectSetup("setupSimpleCW"));
                        VERBOSE(RF.SetSource(src, level[lvlIndex], frequency[freqIndex]));
                        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR));
                        if (!isSim()) TIME.Wait(ALBConnectDelay);
                        VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level[lvlIndex], frequency[freqIndex], power, FloatM(level[lvlIndex])));
                        VERBOSE_CHECK_CLOSE(src, level[lvlIndex], power, error);
                        VERBOSE(RF.DeleteSetup("setupSimpleCW"));

                    }
                    RunTime.SetActiveSites(allSites);
                    
                    ///////////////////
                    // CW High SNR
                    subTestHeader("CW / High SNR");
                    
                    testId++;
                    if (verboseLevel() >= 3) 
                        std::cout << "    ii: " << testId << ",Gen Per Port High SNR, Freq: " << frequency[freqIndex] << ", Level: " << level[lvlIndex] << std::endl;
                    for( int siteIndex = 0; siteIndex < (numActiveSites/2); siteIndex++)
                    {
                        RunTime.SetActiveSites(buddySites[siteIndex]);
                        if (verboseLevel() >= 3 && numActiveSites > 2) 
                            std::cout << "    Sites " << buddySites[siteIndex] << std::endl;
                        VERBOSE(RF.DefineSetup("setupCW_HighSNR", src, RF_SOURCE_CW));
                        VERBOSE(RF.ResolveSetup("setupCW_HighSNR"));
                        VERBOSE(RF.SelectSetup("setupCW_HighSNR"));
                        VERBOSE(RF.SetSource(src, level[lvlIndex], frequency[freqIndex], RF_PERFORMANCE_HIGH_SNR));
                        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR));
                        if (!isSim()) TIME.Wait(ALBConnectDelay);
                        VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level[lvlIndex], frequency[freqIndex], power, FloatM(level[lvlIndex])));
                        VERBOSE_CHECK_CLOSE(src, level[lvlIndex], power, error);
                        VERBOSE(RF.DeleteSetup("setupCW_HighSNR"));

                    }
                    RunTime.SetActiveSites(allSites);   
    
        
                    ///////////////////
                    // level offset
                    subTestHeader("Level Offset");
                    testId++;
                        if (verboseLevel() >= 3)
                            std::cout << "    ii: " << testId << ",Level Offset Test, Freq: " << frequency[freqIndex] << ", Level: " << level[lvlIndex] << std::endl;
                    
                    for (int siteIndex = 0; siteIndex < (numActiveSites/2); siteIndex++)
                    {
                        RunTime.SetActiveSites(buddySites[siteIndex]);
                        if (verboseLevel() >= 3 && numActiveSites > 2) 
                            std::cout << "    Sites " << buddySites[siteIndex] << std::endl;  
                        VERBOSE(RF.DefineSetup("setupCW_levelOffset", src, RF_SOURCE_CW));
                        VERBOSE(RF.ResolveSetup("setupCW_levelOffset"));
                        VERBOSE(RF.SelectSetup("setupCW_levelOffset"));
                        
                        // 3dBm Offset
                        VERBOSE(RF.SetSourceLevelOffset(src, 3.0));
                        VERBOSE(RF.SetSource(src, level[lvlIndex], frequency[freqIndex]));
                        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR));
                        if (!isSim()) TIME.Wait(ALBConnectDelay); 
                        VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level[lvlIndex], frequency[freqIndex], power, FloatM(level[lvlIndex] - 3.0)));
                        VERBOSE_CHECK_CLOSE(src, level[lvlIndex]-3.0, power, error); 
                    }
                    RunTime.SetActiveSites(allSites);       
                       
                    for (int siteIndex = 0; siteIndex < (numActiveSites/2); siteIndex++)
                    {
                        RunTime.SetActiveSites(buddySites[siteIndex]);
                        if (verboseLevel() >= 3 && numActiveSites > 2) 
                            std::cout << "    Sites " << buddySites[siteIndex] << std::endl;  
                        VERBOSE(RF.DefineSetup("setupCW_levelOffset", src, RF_SOURCE_CW));
                        VERBOSE(RF.ResolveSetup("setupCW_levelOffset"));
                        VERBOSE(RF.SelectSetup("setupCW_levelOffset"));
                        
                        //-3dBm Offset
                        VERBOSE(RF.SetSourceLevelOffset(src, -3.0));
                        VERBOSE(RF.SetSource(src, level[lvlIndex], frequency[freqIndex]));
                        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR));
                        if (!isSim()) TIME.Wait(ALBConnectDelay);
                        VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level[lvlIndex], frequency[freqIndex], power, FloatM(level[lvlIndex] + 3.0)));
                        VERBOSE_CHECK_CLOSE(src, level[lvlIndex]+3.0, power, error); 
                        VERBOSE(RF.SetSourceLevelOffset(src, 0.0));
                    }
                    RunTime.SetActiveSites(allSites);       
                    
                    VERBOSE(RF.DeleteSetup("setupCW_levelOffset"));
    
                    //To Test Gen Per Port 2 tone, we need to disable one site so both generators can be used with a single pin                  
                    //loop through sites and activate one at a time
                    for (SiteIter siter(ActiveSites.Begin()); !siter.End(); ++siter) 
                    {
                        RunTime.SetActiveSites(*siter);
                    
                        ///////////////////
                        // 2 Tone Mode, Gen Per Port
                        char headerStr[50];
                        snprintf(headerStr, 50, "2 tone Gen Per Port - Site %d", (int)siter.GetValue());
                        
                        subTestHeader(headerStr);
                
                        testId++;
                        if (verboseLevel() >= 3) 
                            std::cout << "    ii: " << testId << ",Two Tone Gen Per Port, Freq: " << frequency[freqIndex] << ", Level: " << level[lvlIndex] << std::endl;
            
                        double expected = 10.0 * log10(2.0 * pow(10.0, level[lvlIndex] / 10.0));
                        VERBOSE(RF.DefineSetup("setup2tone_GenPerPort", src, RF_SOURCE_2TONE, RF_GEN_PER_PORT));
                        VERBOSE(RF.ResolveSetup("setup2tone_GenPerPort"));
                        VERBOSE(RF.SelectSetup ("setup2tone_GenPerPort"));
                        VERBOSE(RF.SetSource(src, level[lvlIndex], frequency[freqIndex], level[lvlIndex], frequency[freqIndex] + 1e6));
                
                        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR));
                        if (!isSim()) TIME.Wait(ALBConnectDelay);
                        VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, expected, frequency[freqIndex], power, FloatM(expected)));
                        VERBOSE_CHECK_CLOSE(src, expected, power, error);
                        VERBOSE(RF.DeleteSetup("setup2tone_GenPerPort"));
            
            
                        ///////////////////
                        // 2 Tone Mode, Gen Per Port - High SNR  
                        if (level[lvlIndex] == -30 && frequency[freqIndex] == 5e9) // skip level -30 for freq 5e9 since generator level required is above 18dbm
                            continue; 
                                         
                        char headerStrHighSnr[50];
                        snprintf(headerStrHighSnr, 50, "2 tone Gen Per Port High SNR - Site %d", (int)siter.GetValue());
                                          
                        subTestHeader(headerStrHighSnr);
                
                        testId++;
                        if (verboseLevel() >= 3) 
                            std::cout << "    ii: " << testId << ",Two Tone Gen Per Port High SNR, Freq: " << frequency[freqIndex] << ", Level: " << level[lvlIndex] << std::endl;
            
                        expected = 10.0 * log10(2.0 * pow(10.0, level[lvlIndex] / 10.0));
                        VERBOSE(RF.DefineSetup("setup2tone_HighSNR", src, RF_SOURCE_2TONE, RF_GEN_PER_PORT));
                        VERBOSE(RF.ResolveSetup("setup2tone_HighSNR"));
                        VERBOSE(RF.SetSource(src, level[lvlIndex], frequency[freqIndex], level[lvlIndex], frequency[freqIndex] + 1e6, RF_PERFORMANCE_HIGH_SNR));
                
                        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR));
                        if (!isSim()) TIME.Wait(ALBConnectDelay);
                        VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, expected, frequency[freqIndex], power, FloatM(expected)));
                        VERBOSE_CHECK_CLOSE(src, expected, power, error);
                        VERBOSE(RF.DeleteSetup("setup2tone_HighSNR"));
                    }                                                       
                    //restore all sites
                    RunTime.SetActiveSites(allSites);
                }// 2 Gen Tests end
            }//lvlIndex
        }//freqIndex
    }//pinIndex
}

TEST(Test_Source_Papr)
{
    PrintTestName();

    int PARS = 3;

    double level = 0.0;
    double frequency[3] = {8e7, 1e9, 5e9};
    int testFreqs = 3;
    
    PinML pinsUsed = pina + pinA;
    if (isExhaustiveTests) {
        pinsUsed = pinsUsed + pinb + pinB + pinc + pinC + pind + pinD; 
    }

    FloatM power;
    double error = 2.0;
    double errorRel = 1.2;  //should be less but due to large Gen Level steps
    int    testId = 0;
    
    PinM srcPin = pina;
    
    int numActiveSites = ActiveSites.GetNumSites();
    Sites allSites = ActiveSites;

    FloatS1D wavePar(PARS);
    wavePar[0] = 1.0;
    wavePar[1] = 0.0;
    wavePar[2] = 3.0;

    double testLevel = 0.0;

    // Setup AWG
    UnsignedS nAwg = 4096;
    FloatS fsAwg = 102.4e6;
    FloatS1D iAry,qAry;
    iAry.Resize(nAwg);
    qAry.Resize(nAwg);
    iAry = 0.5; //modulated cw setup
    qAry = 0.0;
    
    StringS waveName;
    StringS setupName;
    
    //loop pins     
    for (PinMLIter pinIndex = pinsUsed.Begin(); !pinIndex.End(); ++pinIndex) 
    {
        PinM srcPinz = *pinIndex;
        for (int setupMode = 0; setupMode<3; ++setupMode)
        {
            //Gen Per Port
            //setupMode 0 = buddySites[0], setupMode 1 = buddySites[1]
            // skip these tests for system with 1 generator 
            if (setupMode < 2) 
            {
                if (numGens < 2) 
                    continue; 
                    
                if (numActiveSites <= 2 && setupMode == 1)  //if Dual Site, skip for next 2 Sites                 
                    continue;
                    
                RunTime.SetActiveSites(buddySites[setupMode]);

                setupName = "ModGenPerPort";
                VERBOSE(RF.DeleteSetup( setupName ));
                VERBOSE(RF.DefineSetup ( setupName, srcPinz, RF_SOURCE_MOD, RF_GEN_PER_PORT));
                waveName = "wave0";
                if (numActiveSites > 2) // add suffix if Quad Site
                    waveName = waveName + "_" + IntS(setupMode);
            }
            else
            {   
                RunTime.SetActiveSites(allSites);
                setupName = "ModGenSplit";
                VERBOSE(RF.DeleteSetup( setupName ));
                VERBOSE(RF.DefineSetup ( setupName, srcPinz, RF_SOURCE_MOD, RF_GEN_SPLIT));
                waveName = "wave1";
            }
            VERBOSE(RF.ResolveSetup( setupName ));
            VERBOSE(RF.SelectSetup ( setupName ));

            VERBOSE(RF.DefineWaveform               (waveName, srcPinz, fsAwg, 100e6, RF_MODULATION_I_Q, RF_TONE_1));
            VERBOSE(RF.LoadWaveform                 (waveName, iAry, qAry, false, RF_TONE_1));
            VERBOSE(RF.SetWaveformSampleRate        (waveName, fsAwg, RF_MODULATION_I_Q, RF_TONE_1));
            VERBOSE(RF.SetWaveformFilterFrequency   (waveName, 100e6, RF_MODULATION_I_Q, RF_TONE_1));
            VERBOSE(RF.SetWaveformLoopCount         (waveName, 0, RF_MODULATION_I_Q, RF_TONE_1));       

            FloatM firstPAPRM(wavePar[0]);
            VERBOSE(RF.SetWaveformPAPR(waveName, firstPAPRM));
            
            VERBOSE(RF.SelectWaveform   (waveName, srcPinz, RF_MODULATION_I_Q, RF_TONE_1));
            VERBOSE(RF.ConnectAWG       ( srcPinz, RF_MODULATION_I_Q, RF_TONE_1));
            VERBOSE(RF.EnableModulation ( srcPinz ));

            //SetSource before Prepare so AWG can lookup correct RF Freq from Cache
            //Also using first PaPR set above, to test once that PaPR works before Prepare
            double firstFreq = isExhaustiveTests? frequency[0] : 1e9;
            VERBOSE(RF.SetSource( srcPinz, testLevel, firstFreq, RF_PERFORMANCE_HIGH_SNR));  

            VERBOSE(RF.Prepare());
            
            VERBOSE(RF.StartAWG( srcPinz, RF_MODULATION_I_Q, RF_TONE_1));
        
            //loop set of frequencies
            for (int freqIndex = 0; freqIndex < testFreqs; freqIndex++)
            {
                double rfFreq = frequency[freqIndex];
                
                if (!isExhaustiveTests) { //Only test for 1GHz and stop looping
                    rfFreq = 1e9;
                    testFreqs = 0;
                }
                

                FloatM1D measdVals (PARS);
                for (int parIdx =0; parIdx<PARS; ++parIdx)
                {
                    std::ostringstream title;
                    title << "\n===================================================================\n";
                    char freqAndLevel[100];
                    snprintf(freqAndLevel, 100, "==== FREQ: %.1e  LEVEL: %2.1f ==============\n", rfFreq, testLevel);
                    
                    title << freqAndLevel;
                    title << "==== Pins: " << srcPinz <<  " ==== PAPR: " << wavePar[parIdx] << " ==== Source Mode: " << setupName <<endl;
                    
                    if (setupMode < 2) //Print Sites when Gen Per Port setup
                    {
                        title << "====Sites: " << buddySites[setupMode] << "=====" << endl; 
                    }
                    
                    subTestHeader(title.str().c_str());
        
                    testId++;
                    FloatS paprS(wavePar[parIdx]);
                    FloatM papr(paprS);
                    if (verboseLevel() >= 3) 
                        std::cout << "\t\t" << setupName << ": " << testId << ",1 Tone PAPR Test, Freq: " << rfFreq << ", Level: " << testLevel << ", Papr: " << papr << std::endl;
    
                    //First SetSource(), before Prepare, is already setting first PaPR of first freq (skipping here tests pre-Prepare() PAPR)
                    if (parIdx != 0 || freqIndex != 0)
                    {
                        VERBOSE(RF.SetWaveformPAPR(waveName, papr));
                        VERBOSE(RF.SetSource( srcPinz, testLevel, rfFreq, RF_PERFORMANCE_HIGH_SNR));  //Performance mode is a don't care here, just testing PAPR API
                    }
                    
                    TIME.Wait( 3.0e-3 );
                        
                    FloatM measPower;
                    FloatM msrLvl  (6.0);
                    FloatM defFreq (rfFreq);
                    FloatM freqM1D (defFreq);
                    double absVal = testLevel - 6.0 + wavePar[parIdx];  //6.0dB down due to CW modulation, freqIndex=0.5, q=0.0
                    if (verboseLevel() >= 3) 
                        std::cout << "\t\t AvgPower Expected: " << absVal << std::endl;
                        
                    if (setupMode == 2) // GenMode Split
                    {
                        for (int siteIndex =0; siteIndex < numActiveSites/2; siteIndex++)
                        {   
                            RunTime.SetActiveSites(buddySites[siteIndex]);                  
                            if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard( srcPinz, RF_AUTOCAL_POWER_SENSOR ));
                            if (!isSim()) TIME.Wait(ALBConnectDelay);
                            VERBOSE(RF.MeasureAutoCalLoadBoardPower(srcPinz, msrLvl, freqM1D, measPower, FloatM(absVal)));
                        }
                        RunTime.SetActiveSites(allSites); 
                    }
                    else //Gen Per Port mode
                    {
                        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard( srcPinz, RF_AUTOCAL_POWER_SENSOR ));
                        if (!isSim()) TIME.Wait(ALBConnectDelay);
                        VERBOSE(RF.MeasureAutoCalLoadBoardPower(srcPinz, msrLvl, freqM1D, measPower, FloatM(absVal)));
                    }
                    
                    if (verboseLevel() >= 5) 
                        std::cout << "\t\t Meas: " << measPower << std::endl;
       
                    measdVals.SetValue(parIdx, measPower);

                    //Test absolute power against error
                    VERBOSE_CHECK_CLOSE(srcPinz, absVal, measPower, error);
                    
                    //Test differential power against errorRel
                    FloatM diffRel = 0.0;
                    if ( parIdx )  //Only can compare deltas against previous values, don't test first papr index
                    {
                        diffRel = measdVals[parIdx] - measdVals[parIdx-1];    //difference between consecutive measured vals
                        FloatM targRel = wavePar[parIdx] - wavePar[parIdx-1]; //difference between consecutive papr vals
                        FloatM measRel = diffRel - targRel;                   //difference between measured & paprs; should be 0
                        
                        if (verboseLevel() >= 3) 
                            std::cout << "\t\t Meas, Exp, Delta: " << diffRel << "\t" <<  targRel << "\t" << measRel << std::endl;
                        VERBOSE_CHECK_CLOSE(srcPinz, 0.0, measRel, errorRel);                       
                    }
                    
                } //PAPR loop
        
                //Terminate the source
                VERBOSE(RF.SetSource( srcPinz, -100.0, rfFreq, RF_PERFORMANCE_HIGH_LINEARITY));
                VERBOSE(RF.Terminate( srcPinz ));
                
            } //For freq...
            
            VERBOSE(RF.StopAWG( srcPinz, RF_MODULATION_I_Q, RF_TONE_1));
            VERBOSE(RF.DisableModulation(srcPinz) );
            VERBOSE(RF.Prepare());
            
            VERBOSE(RF.DeleteWaveform(waveName));
            VERBOSE(RF.DeleteSetup( setupName ));

        } //For setupMode...
        
    } //For pins...

}  //Source PAPR <end>


TEST(Test_Source_Split)
{
    PrintTestName(); 

    double level[4] = {-30.0, -15.0, 0.0, 5.0};
    double frequency[6] = {1e7, 1e8, 1e9, 3e9, 5e9, 7e9};
    PinML pins[] = {pina + pinA, pinb + pinB, pinc + pinC, pind + pinD};
    
    int numActiveSites = ActiveSites.GetNumSites();
    Sites allSites = ActiveSites;

    FloatM power;
    double error = 2.0;
    
    int endLoop = 6;
    if (limitTo6GHz)
        endLoop = 5;
        
    int testPins = 4;
    if(!isExhaustiveTests){
        testPins = 1;
    }

    //loop pins
    for (int pinIndex = 0; pinIndex < testPins; pinIndex++)
    {
        PinML srcPins = pins[pinIndex];
        
        //loop set of frequencies and levels: freqIndex loop for freq, lvlIndex loop for levels
        for (int freqIndex = 0; freqIndex < endLoop; freqIndex++)
        {
            double freq = frequency[freqIndex];
            
            if (!isExhaustiveTests) { //Only test all freqs for Exhaustive
                freq = 1e9;
                endLoop = 1; //exit loop after 1 run
            }
                        
            for (int lvlIndex = 0; lvlIndex < 4; lvlIndex++)
            {
                int testId = 7;
    
                std::ostringstream title;
                title << "\n===================================================================\n";
                char freqAndLevel[100];
                snprintf(freqAndLevel, 100, "==== FREQ: %.1e  LEVEL: %2.1f ==============\n", freq, level[lvlIndex]);
                
                title << freqAndLevel;
                title << "==== Pins: " << srcPins <<  " ==============" << endl;
                
                subTestHeader(title.str().c_str());
    
                ///////////////////
                // 1 tone 4 ports split
                subTestHeader("1 tone 4 ports split");
                
                testId++;
                if (verboseLevel() >= 3) 
                    std::cout << "    ii: " << testId << ",1 Tone Split Mode, Freq: " << freq << ", Level: " << level[lvlIndex] << std::endl;
    
                VERBOSE(RF.DefineSetup("setupsplit_1tone4Ports", srcPins, RF_SOURCE_CW, RF_GEN_SPLIT));
                VERBOSE(RF.ResolveSetup("setupsplit_1tone4Ports"));
                VERBOSE(RF.SelectSetup("setupsplit_1tone4Ports"));
                VERBOSE(RF.SetSource(srcPins, level[lvlIndex], freq));
                
                for (short pinIndex = 0 ; pinIndex < 2 ; pinIndex++)
                {
                    for( short siteIndex = 0; siteIndex < (numActiveSites/2); siteIndex++)
                    {
                        RunTime.SetActiveSites(buddySites[siteIndex]);
                        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(srcPins[pinIndex], RF_AUTOCAL_POWER_SENSOR));
                        if (!isSim()) TIME.Wait(ALBConnectDelay);
                        VERBOSE(RF.MeasureAutoCalLoadBoardPower(srcPins[pinIndex], level[lvlIndex],freq, power, FloatM(level[lvlIndex])));
                    }
                    RunTime.SetActiveSites(allSites);
                    VERBOSE_CHECK_CLOSE(srcPins[pinIndex], level[lvlIndex], power, error);
                }
    
                VERBOSE(RF.DeleteSetup("setupsplit_1tone4Ports"));
    
                ///////////////////
                // 1 tone 4 ports split high snr
                subTestHeader("1 tone 4 ports split High SNR");
    
                testId++;
                if (verboseLevel() >= 3) 
                    std::cout << "    ii: " << testId << ",1 Tone Split Mode High SNR, Freq: " << freq << ", Level: " << level[lvlIndex] << std::endl;
    
                VERBOSE(RF.DefineSetup("setupsplit_1tone4Ports_highSNR", srcPins, RF_SOURCE_CW, RF_GEN_SPLIT));
                VERBOSE(RF.ResolveSetup("setupsplit_1tone4Ports_highSNR"));
                VERBOSE(RF.SelectSetup("setupsplit_1tone4Ports_highSNR"));
                VERBOSE(RF.SetSource(srcPins, level[lvlIndex], freq, RF_PERFORMANCE_HIGH_SNR));
    
                for (short pinIndex = 0 ; pinIndex < 2 ; pinIndex++)
                {
                    for( short siteIndex = 0; siteIndex < (numActiveSites/2); siteIndex++)
                    {
                        RunTime.SetActiveSites(buddySites[siteIndex]);
                        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(srcPins[pinIndex], RF_AUTOCAL_POWER_SENSOR));
                        if (!isSim()) TIME.Wait(ALBConnectDelay);
                        VERBOSE(RF.MeasureAutoCalLoadBoardPower(srcPins[pinIndex], level[lvlIndex], freq, power, FloatM(level[lvlIndex])));
                    }
                    RunTime.SetActiveSites(allSites);
                    VERBOSE_CHECK_CLOSE(srcPins[pinIndex], level[lvlIndex], power, error);
                }
    
                VERBOSE(RF.DeleteSetup("setupsplit_1tone4Ports_highSNR"));
    
                ///////////////////
                // 1 tone 4 ports split MaxLevel
                subTestHeader("1 tone 4 ports split MaxLevel");
    
                testId++;
                if (verboseLevel() >= 3) 
                    std::cout << "    ii: " << testId << ",MaxLevel Split Mode, Freq: " << freq << ", Level: " << level[lvlIndex] << std::endl;
    
                VERBOSE(RF.DefineSetup("setupsplit_1tone4Ports_MaxLevel", srcPins, RF_SOURCE_CW, RF_GEN_SPLIT));
                VERBOSE(RF.ResolveSetup("setupsplit_1tone4Ports_MaxLevel"));
                VERBOSE(RF.SelectSetup("setupsplit_1tone4Ports_MaxLevel"));
                VERBOSE(RF.SetSource(srcPins, level[lvlIndex], freq, RF_PERFORMANCE_HIGH_LINEARITY, (FloatS)level[lvlIndex] + 2.0));
                for (short pinIndex = 0 ; pinIndex < 2 ; pinIndex++)
                {
                    for( short siteIndex = 0; siteIndex < (numActiveSites/2); siteIndex++)
                    {
                        RunTime.SetActiveSites(buddySites[siteIndex]);
                        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(srcPins[pinIndex], RF_AUTOCAL_POWER_SENSOR));
                        if (!isSim()) TIME.Wait(ALBConnectDelay);
                        VERBOSE(RF.MeasureAutoCalLoadBoardPower(srcPins[pinIndex], level[lvlIndex], freq, power, FloatM(level[lvlIndex])));
                    }
                    RunTime.SetActiveSites(allSites);
                    VERBOSE_CHECK_CLOSE(srcPins[pinIndex], level[lvlIndex], power, error);
                }
    
                VERBOSE(RF.DeleteSetup("setupsplit_1tone4Ports_MaxLevel"));
                // Following tests are only applicable to system with 2 generators 
                if (numGens >= 2) 
                {
                    ///////////////////
                    // 2 tones 4 ports split
                    subTestHeader("2 tones 4 ports split");
        
                    testId++;
                    if (verboseLevel() >= 3) 
                        std::cout << "    ii: " << testId << ",Two-Tone Split Mode, Freq: " << freq << ", Level: " << level[lvlIndex] << std::endl;
                        
                    double expected = 10.0 * log10(2.0 * pow(10.0, level[lvlIndex] / 10.0));
                    
                    for( short siteIndex = 0; siteIndex < (numActiveSites/2); siteIndex++)
                    {    
                        if (numActiveSites > 2 && verboseLevel() >= 3)
                            std::cout << "Sites: " << buddySites[siteIndex] << endl;
                        RunTime.SetActiveSites(buddySites[siteIndex]);
                        
                        VERBOSE(RF.DefineSetup("setupsplit_2tone4Ports", srcPins, RF_SOURCE_2TONE, RF_GEN_SPLIT));
                        VERBOSE(RF.ResolveSetup("setupsplit_2tone4Ports"));
                        VERBOSE(RF.SelectSetup("setupsplit_2tone4Ports"));
                        VERBOSE(RF.SetSource(srcPins, level[lvlIndex], freq, level[lvlIndex], freq + 1e6));
                        
                        for (short pinIndex = 0 ; pinIndex < 2 ; pinIndex++)
                        {
                            if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(srcPins[pinIndex], RF_AUTOCAL_POWER_SENSOR));
                            if (!isSim()) TIME.Wait(ALBConnectDelay);
                            VERBOSE(RF.MeasureAutoCalLoadBoardPower(srcPins[pinIndex], expected, freq, power, FloatM(expected)));
                            VERBOSE_CHECK_CLOSE(srcPins[pinIndex], expected, power, error);
                        }
                        RunTime.SetActiveSites(allSites);
                    }
                    VERBOSE(RF.DeleteSetup("setupsplit_2tone4Ports"));
                      
                    ///////////////////
                    // 2 tones 4 ports split High SNR 
                    
                    if (freq == 5e9 && level[lvlIndex] == -30) // skip level -30 for freq 5e9 since generator level required is above 18dbm
                        continue;
                    
                    subTestHeader("2 tones 4 ports split High SNR");
        
                    testId++;
                    if (verboseLevel() >= 3) 
                        std::cout << "    ii: " << testId << ",Two-Tone Split Mode High SNR, Freq: " << freq << ", Level: " << level[lvlIndex] << std::endl;
                    
                    expected = 10.0 * log10(2.0 * pow(10.0, level[lvlIndex] / 10.0));
    
                    for( short siteIndex = 0; siteIndex < (numActiveSites/2); siteIndex++)
                    {   
                        if (numActiveSites > 2 && verboseLevel() >= 3)
                                std::cout << "Sites: " << buddySites[siteIndex] << endl;
                       
                        RunTime.SetActiveSites(buddySites[siteIndex]);
                        
                        
                        VERBOSE(RF.DefineSetup("setupsplit_2tone4Ports_highSNR", srcPins, RF_SOURCE_2TONE, RF_GEN_SPLIT));
                        VERBOSE(RF.ResolveSetup("setupsplit_2tone4Ports_highSNR"));
                        VERBOSE(RF.SelectSetup("setupsplit_2tone4Ports_highSNR"));
                        VERBOSE(RF.SetSource(srcPins, level[lvlIndex], freq, level[lvlIndex], freq + 1e6, RF_PERFORMANCE_HIGH_SNR));
                        for (short pinIndex = 0 ; pinIndex < 2 ; pinIndex++)
                        {
                            if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(srcPins[pinIndex], RF_AUTOCAL_POWER_SENSOR));
                            if (!isSim()) TIME.Wait(ALBConnectDelay);
                            VERBOSE(RF.MeasureAutoCalLoadBoardPower(srcPins[pinIndex], expected, freq, power, FloatM(expected)));
                            VERBOSE_CHECK_CLOSE(srcPins[pinIndex], expected, power, error);
    
                        }
                        RunTime.SetActiveSites(allSites);
                    }
                    VERBOSE(RF.DeleteSetup("setupsplit_2tone4Ports_highSNR"));
                }
            }//lvlIndex
        }//freqIndex
    }//pinIndex
}

TEST(Test_Source_Generator)
{
    PrintTestName();
    if (numGens < 2) {
        std::cout << "The test is skipping since there is only one generator available" << std::endl;
        return;
    }
    
    PinM src = pina;
    FloatM error = 2.0;
    
    Sites allSites = ActiveSites;  
    ///////////////////
    //  direct command test- read current gen level, then set the generator 5 dBm less,
    //  then re-read generator level. Uses the PFAST command to get and set level
    subTestHeader("Command Test");

    for (SiteIter sitr(ActiveSites.Begin()); !sitr.End(); ++sitr) 
    {
        SITE site(*sitr);
        RunTime.SetActiveSites(site); 

        if (verboseLevel() >= 3)
            std::cout << "    ii: " << ",Send Command Test " << std::endl;
    
        VERBOSE(RF.DefineSetup("setupGeneratorTest", src, RF_SOURCE_CW));
        VERBOSE(RF.ResolveSetup("setupGeneratorTest"));
        VERBOSE(RF.SelectSetup("setupGeneratorTest"));

        VERBOSE(RF.SetSource(src, 0, 5e9));
        VERBOSE(RF.SendGeneratorCommand(src, ":PFAST?"));
        char str[100];
        double curGenLevel = atof((const char*)(RF.ReadGeneratorResponse(src)[site]));     
        sprintf(str, ":PFAST %.2f", curGenLevel - 5.0);
        VERBOSE(RF.SendGeneratorCommand(src, str));
        VERBOSE(RF.SendGeneratorCommand(src, ":PFAST?"));
        double newGenLevel = atof((const char*)(RF.ReadGeneratorResponse(src)[site]));
        if (!isSim()) VERBOSE_CHECK_CLOSE(src, FloatM(curGenLevel - 5.0), FloatM(newGenLevel), error);
        VERBOSE(RF.DeleteSetup("setupGeneratorTest"));
    }//SiteIter
    RunTime.SetActiveSites(allSites); 
}

TEST (Test_Source_DisabledSites)
{
    PrintTestName();
   
    PinM src = pina;
    FloatM error = 2.0;
    FloatM powerMeasured;
    
    //Site Variables
    Sites allSites = ActiveSites;
    int numActiveSites = ActiveSites.GetNumSites();
  
    FloatM level;
    
    RunTime.SetActiveSites(allSites);
    
    level[SITE_1] = 1.0;
    level[SITE_2] = -4.0;
    if (numActiveSites > 2)
    {
        level[SITE_3] = 5.0;
        level[SITE_4] = -5.5;
    }
    
    FloatS maxLevel = 6.0; //max level purposely much higher to make sure user still gets back requested values    
    FloatM frequency = 3e9;
    FloatM SitesTest_GenLevel;
    
    //test GetSourceLevelRange() API in this block as well
    //if not MaxLvl mode, API just returns instrument source level min and max, according to spec
    FloatM levelRangeMax_NoMaxLvl(19.0);
    FloatM levelRangeMin_NoMaxLvl(-174.0);
    
    //if MaxLvl mode, upper range level returned is MaxLevel, lower range is the lowest level the current MaxLvl setup can reach with first DSA only maxed
    //this varies by calfactor/mode/system. with 6dBm MaxLvl and 3GHz freq, we can estimate the min that can be reached is about -16dBm High SNR, 
    //-6dBm High Lin (High Lin higher because it uses port in DSA first, and port in DSA is only used till 16.25dB)
    FloatM levelRangeMax_MaxLvl(maxLevel);
    FloatM levelRangeMin_MaxLvl_HighSNR(-16.0);
    FloatM levelRangeMin_MaxLvl_HighLin(-6.0);
    
    FloatM levelRangeReadMin (-200);
    FloatM levelRangeReadMax (-200);
            
    //do Max Level ON and OFF 
    for (int i = 0; i < 2; i++)
    {    
        bool isMaxLvl = (i == 0);
        /////////////////////////////////////////////////////////////////////////////////////
        // SPLIT MODE
        // ALL SITES ENABLED
        if (isMaxLvl)
            subTestHeader("Split MaxLevel");
        else
            subTestHeader("Split (No Max Level)");

        VERBOSE(RF.DefineSetup("setupDisableSitesSplit", src, RF_SOURCE_CW, RF_GEN_SPLIT));
        VERBOSE(RF.ResolveSetup("setupDisableSitesSplit"));
        VERBOSE(RF.SelectSetup("setupDisableSitesSplit"));
        
        if (isMaxLvl)
            VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_SNR, maxLevel));
        else
            VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_SNR));
            
        TIME.Wait(.01);
        
        //Test GetSourceLevelRange API with all sites ////////////////
        //Max
        VERBOSE(levelRangeReadMax = RF.GetSourceLevelRange(src, RF_LEVEL_RANGE_UPPER));
        if (isMaxLvl)
            VERBOSE_CHECK_CLOSE(src, levelRangeMax_MaxLvl, levelRangeReadMax, 0.0);
        else
            VERBOSE_CHECK_CLOSE(src, levelRangeMax_NoMaxLvl, levelRangeReadMax, 0.0);
        
        //Min   
        VERBOSE(levelRangeReadMin = RF.GetSourceLevelRange(src, RF_LEVEL_RANGE_LOWER));
        if (isMaxLvl)
            VERBOSE_CHECK_CLOSE(src, levelRangeMin_MaxLvl_HighSNR, levelRangeReadMin, 6.0);
        else
            VERBOSE_CHECK_CLOSE(src, levelRangeMin_NoMaxLvl, levelRangeReadMin, 0.0);
        
        /////////////
     
        //set single site before SendGeneratorComand to avoid double send of command
        for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) 
        {
            RunTime.SetActiveSites(*str);
            VERBOSE(RF.SendGeneratorCommand(src, ":PFAST?"));
            SitesTest_GenLevel = atof((const char*)(RF.ReadGeneratorResponse(src)[*str]));
        }
        RunTime.SetActiveSites(allSites);
    
        //First, check that all sites measure as expected
        for(int siteIndex = 0; siteIndex < numActiveSites/2; siteIndex++)
        {   
            RunTime.SetActiveSites(buddySites[siteIndex]);
            if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR));
            if (!isSim()) TIME.Wait(ALBConnectDelay);
            VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level, frequency, powerMeasured, level));
        }
        RunTime.SetActiveSites(allSites);
        VERBOSE_CHECK_CLOSE(src, level, powerMeasured, error);
        
        //////////////////////////////////////
        //SITE 1 ENABLED, REST DISABLED
        RunTime.SetActiveSites(SITE_1);

        if (isMaxLvl)
            VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_SNR, maxLevel)); 
        else
            VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_SNR));
            
        TIME.Wait(.01);
        
        // see if level is still good on enabled site 1
        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR));
        if (!isSim()) TIME.Wait(ALBConnectDelay);
        VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level, frequency, powerMeasured, level));
        VERBOSE_CHECK_CLOSE(src, level, powerMeasured, error);
        
        VERBOSE(RF.SendGeneratorCommand(src, ":PFAST?"));
        double site1Test_GenLevel = atof((const char*)(RF.ReadGeneratorResponse(src)[SITE_1]));
        
        //If Max Level, check that generator did not move when only Site 1 was enabled
        if (isMaxLvl && !isSim()) VERBOSE_CHECK_CLOSE(src, SitesTest_GenLevel, FloatM(site1Test_GenLevel), FloatM(.01));      
        
        //////////////////////////////////////
        //SITE 2 ENABLED, REST DISABLED
        RunTime.SetActiveSites(SITE_2);
        
        if (isMaxLvl)
            VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_SNR, maxLevel));
        else
            VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_SNR));
            
        TIME.Wait(.01);
        
        // see if level is still good on enabled site 2
        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR));
        if (!isSim()) TIME.Wait(ALBConnectDelay);
        VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level, frequency, powerMeasured, level));
        VERBOSE_CHECK_CLOSE(src, level, powerMeasured, error);
        
        VERBOSE(RF.SendGeneratorCommand(src, ":PFAST?"));
        double site2Test_GenLevel = atof((const char*)(RF.ReadGeneratorResponse(src)[SITE_2]));
        
        //If Max Level, check that generator did not move when only Site 2 was enabled
        if (isMaxLvl && !isSim()) VERBOSE_CHECK_CLOSE(src, SitesTest_GenLevel, FloatM(site2Test_GenLevel), FloatM(.01));
                
        if (numActiveSites  > 2) //For exhaustive Sites test
        {
            //////////////////////////////////////
            //SITES 3 ENABLED, REST DISABLED
            RunTime.SetActiveSites(SITE_3);
        
            if (isMaxLvl)
                VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_SNR, maxLevel));
            else
                VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_SNR));
                
            TIME.Wait(.01);
            
            // see if level is still good on enabled site 3
            if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR));
            if (!isSim()) TIME.Wait(ALBConnectDelay);
            VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level, frequency, powerMeasured, level));
            VERBOSE_CHECK_CLOSE(src, level, powerMeasured, error);
            
            VERBOSE(RF.SendGeneratorCommand(src, ":PFAST?"));
            double site3Test_GenLevel = atof((const char*)(RF.ReadGeneratorResponse(src)[SITE_3]));
            
            //If Max Level, check that generator did not move when only Site 3 was enabled
            if (isMaxLvl && !isSim()) VERBOSE_CHECK_CLOSE(src, SitesTest_GenLevel, FloatM(site3Test_GenLevel), FloatM(.01));
        
            
            //////////////////////////////////////
            //SITES 4 ENABLED, REST DISABLED
            RunTime.SetActiveSites(SITE_4);
        
            if (isMaxLvl)
                VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_SNR, maxLevel));
            else
                VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_SNR));
                
            TIME.Wait(.01);
            
            // see if level is still good on enabled site 4
            if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR));
            if (!isSim()) TIME.Wait(ALBConnectDelay);
            VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level, frequency, powerMeasured, level));
            VERBOSE_CHECK_CLOSE(src, level, powerMeasured, error);
            
            VERBOSE(RF.SendGeneratorCommand(src, ":PFAST?"));
            double site4Test_GenLevel = atof((const char*)(RF.ReadGeneratorResponse(src)[SITE_4]));
            
            //If Max Level, check that generator did not move when only Site 4 was enabled
            if (isMaxLvl && !isSim()) VERBOSE_CHECK_CLOSE(src, SitesTest_GenLevel, FloatM(site4Test_GenLevel), FloatM(.01));
            
            
            FloatM readGenLevel;

            //////////////////////////////////////
            //SITE 12 ENABLED, SITE 34 DISABLED
            RunTime.SetActiveSites(buddySites[0]);
        
            if (isMaxLvl)
                VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_SNR, maxLevel));
            else
                VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_SNR));
                
            TIME.Wait(.01);
            // see if level is still good on enabled sites
            if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR));
            if (!isSim()) TIME.Wait(ALBConnectDelay);
            VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level, frequency, powerMeasured, level));
            VERBOSE_CHECK_CLOSE(src, level, powerMeasured, error);
            for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) 
            {
                RunTime.SetActiveSites(*str);
                VERBOSE(RF.SendGeneratorCommand(src, ":PFAST?"));
                readGenLevel = atof((const char*)(RF.ReadGeneratorResponse(src)[*str]));
            }
            RunTime.SetActiveSites(buddySites[0]);
 
            //If Max Level, check that generator did not move when Sites 3 & 4 were disabled
            if (isMaxLvl && !isSim()) VERBOSE_CHECK_CLOSE(src, SitesTest_GenLevel, readGenLevel, FloatM(.01));
            
            
            //////////////////////////////////////
            //SITE 34 ENABLED, SITE 12 DISABLED
            RunTime.SetActiveSites(buddySites[1]);
        
            if (isMaxLvl)
                VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_SNR, maxLevel));
            else
                VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_SNR));
                
            TIME.Wait(.01);
            
            // see if level is still good on enabled sites
            if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR));
            if (!isSim()) TIME.Wait(ALBConnectDelay);
            VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level, frequency, powerMeasured, level));
            VERBOSE_CHECK_CLOSE(src, level, powerMeasured, error);
            
            for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) 
            {
                RunTime.SetActiveSites(*str);
                VERBOSE(RF.SendGeneratorCommand(src, ":PFAST?"));
                readGenLevel = atof((const char*)(RF.ReadGeneratorResponse(src)[*str]));
            }
            RunTime.SetActiveSites(buddySites[1]);
            
            //If Max Level, check that generator did not move when Sites 1 & 2 were  disabled
            if (isMaxLvl && !isSim()) VERBOSE_CHECK_CLOSE(src, SitesTest_GenLevel, readGenLevel, FloatM(.01));
                       
            
            //////////////////////////////////////
            //SITES 234 ENABLED SITE 1 DISABLED
            Sites testSites = {SITE_2 + SITE_3 + SITE_4};
            RunTime.SetActiveSites(testSites);

            if (isMaxLvl)
                VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_SNR, maxLevel));
            else
                VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_SNR));

            for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) 
            {
                RunTime.SetActiveSites(*str);
                // see if level is still good on enabled sites
                if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR));
                if (!isSim()) TIME.Wait(ALBConnectDelay);
                VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level, frequency, powerMeasured, level));            
            }
            RunTime.SetActiveSites(testSites);
            VERBOSE_CHECK_CLOSE(src, level, powerMeasured, error);

            for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) 
            {
                RunTime.SetActiveSites(*str);
                VERBOSE(RF.SendGeneratorCommand(src, ":PFAST?"));
                readGenLevel = atof((const char*)(RF.ReadGeneratorResponse(src)[*str]));
            }
            RunTime.SetActiveSites(testSites);
            //If Max Level, check that generator did not move when Site 1 was disabled
            if (isMaxLvl && !isSim()) VERBOSE_CHECK_CLOSE(src, SitesTest_GenLevel, FloatM(readGenLevel), FloatM(.01));

            
            //////////////////////////////////////
            //SITES 134 ENABLED SITE 2 DISABLED
            testSites = {SITE_1 + SITE_3 + SITE_4};
            RunTime.SetActiveSites(testSites);
            if (isMaxLvl)
                VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_SNR, maxLevel));
            else
                VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_SNR));
            for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) 
            {
                RunTime.SetActiveSites(*str);                    
                // see if level is still good on enabled sites
                if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR));
                if (!isSim()) TIME.Wait(ALBConnectDelay);
                VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level, frequency, powerMeasured, level));            
            }
            RunTime.SetActiveSites(testSites);
            VERBOSE_CHECK_CLOSE(src, level, powerMeasured, error);
            
            for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) 
            {
                RunTime.SetActiveSites(*testSites.Begin());
                VERBOSE(RF.SendGeneratorCommand(src, ":PFAST?"));
                readGenLevel = atof((const char*)(RF.ReadGeneratorResponse(src)[*testSites.Begin()]));
            }
            RunTime.SetActiveSites(testSites);
            //If Max Level, check that generator did not move when Site 2 was disabled
            if (isMaxLvl && !isSim()) VERBOSE_CHECK_CLOSE(src, SitesTest_GenLevel, FloatM(readGenLevel), FloatM(.01));
        }
        
        VERBOSE(RF.DeleteSetup("setupDisableSitesSplit"));
        RunTime.SetActiveSites(allSites);
        
        /////////////////////////////////////////////////////////////////////////////////////
        // GEN PER PORT
        
        if (isMaxLvl)
            subTestHeader("Gen Per Port MaxLevel");
        else
            subTestHeader("Gen Per Port (No MaxLevel)");
            
        if (numGens < 2) {
            std::cout << "Gen Per Port multi-site cannot be done with a single generator. Skipping this part of test..." << std::endl;
            continue;
        }
        
        RunTime.SetActiveSites(allSites);     
        for (int siteIndex = 0; siteIndex < 4; siteIndex++)
        {
            if (numActiveSites <= 2 && siteIndex != 0) //only run for buddySites[0] if 2 site
                continue;
                
            if ( siteIndex < 2)
            {
                RunTime.SetActiveSites(buddySites[siteIndex]);
            }
            else 
            {
                RunTime.SetActiveSites(crossBrickSites[siteIndex - 2]); //Test GPP with one port each brick
            }         
            VERBOSE(RF.DefineSetup("setupDisableSitesGPP", src, RF_SOURCE_CW, RF_GEN_PER_PORT));
            VERBOSE(RF.ResolveSetup("setupDisableSitesGPP"));
            VERBOSE(RF.SelectSetup("setupDisableSitesGPP"));
            
            if (isMaxLvl)
                VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));
            else
                VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_LINEARITY));
            
            TIME.Wait(.01);
            
            // see if level is good on both sites first
            if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR));
            VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level, frequency, powerMeasured, level));
            VERBOSE_CHECK_CLOSE(src, level, powerMeasured, error);
            
            //Test GetSourceLevelRange API with all sites ////////////////

            //Max
            VERBOSE(levelRangeReadMax = RF.GetSourceLevelRange(src, RF_LEVEL_RANGE_UPPER));
            if (isMaxLvl)
                VERBOSE_CHECK_CLOSE(src, levelRangeMax_MaxLvl, levelRangeReadMax, 0.0);
            else
                VERBOSE_CHECK_CLOSE(src, levelRangeMax_NoMaxLvl, levelRangeReadMax, 0.0);
            
            //Min   
            VERBOSE(levelRangeReadMin = RF.GetSourceLevelRange(src, RF_LEVEL_RANGE_LOWER));
            if (isMaxLvl)
                VERBOSE_CHECK_CLOSE(src, levelRangeMin_MaxLvl_HighLin, levelRangeReadMin, 6.0);
            else
                VERBOSE_CHECK_CLOSE(src, levelRangeMin_NoMaxLvl, levelRangeReadMin, 0.0);  

            /////////////
       
            //////////////////////////////////////
            //BUDDY SITE 1 ENABLED, BUDDY SITE 2 DISABLED
            if ( siteIndex < 2){
                RunTime.SetActiveSites(*buddySites[siteIndex].Begin());
            } else {
                RunTime.SetActiveSites(*crossBrickSites[siteIndex-2].Begin());
            }
            
            if (isMaxLvl)
                VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));
            else
                VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_LINEARITY));
                
            TIME.Wait(.01);
            
            // see if level is still good on enabled site 1
            VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level, frequency, powerMeasured, level));
            VERBOSE_CHECK_CLOSE(src, level, powerMeasured, error);
               
            //////////////////////////////////////
            //BUDDY SITE 1 DISABLED, BUDDY SITE 2 ENABLED
            if ( siteIndex < 2){
                RunTime.SetActiveSites(*buddySites[siteIndex].RBegin());
            } else {
                RunTime.SetActiveSites(*crossBrickSites[siteIndex-2].RBegin());
            }
            
            if (isMaxLvl)
                VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));
            else
                VERBOSE(RF.SetSource(src, level, frequency, RF_PERFORMANCE_HIGH_LINEARITY));
            
            TIME.Wait(.01);
            
            // see if level is still good on enabled site 2
            VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level, frequency, powerMeasured, level));
            VERBOSE_CHECK_CLOSE(src, level, powerMeasured, error);
                      
            VERBOSE(RF.DeleteSetup("setupDisableSitesGPP"));
            RunTime.SetActiveSites(allSites);   
        } // end of siteIndex for loop 
        
    } //end for loop  
}



TEST (Test_Source_2Tone_Extended)
{
    PrintTestName();
    if (numGens < 2) {
        std::cout << "The test is skipping since there is only one generator available" << std::endl;
        return;
    }

    //To Test Gen Per Port 2 tone, we need to enable one site at a time so both generators can be used with a single pin
    Sites allSites = ActiveSites;
                      
    // local data
    FloatM power;
    double error = 2.0;
    int testId = 0;
    
    double level1[4] = {-30.0, -15.0, 0.0, 5.0};
    double level2[4] = {-30.0, -15.0, 0.0, 5.0};
    
    double frequency[6] = {1e7, 1e8, 1e9, 3e9, 5e9, 7e9};
    
    int endLoop = 6;
    if (limitTo6GHz)
        endLoop = 5;
      PinML pinsUsed = pina + pinA;
        
    if (isExhaustiveTests) {
        pinsUsed = pinsUsed + pinb + pinB + pinc + pinC + pind + pinD; 
    }

    //pin loop
    for (PinMLIter pinIndex = pinsUsed.Begin(); !pinIndex.End(); ++pinIndex) 
    {
        PinM src = *pinIndex;
        CHECK(src.Valid());
        if (!src.Valid())
            return;
            
        //frequency loop
        for (int freqIndex = 0; freqIndex < endLoop; freqIndex++)
        {
            double freq = frequency[freqIndex];
            
            if (!isExhaustiveTests) { //Only test all freqs for Exhaustive Tests
                freq = 1e9;
                endLoop = 1;
            }
            
            //level 1 loop
            for (int lvl1Index = 0; lvl1Index < 4; lvl1Index++)
            {
                //level 2 loop
                for (int lvl2Index = 0; lvl2Index < 4; lvl2Index++)
                {
                    std::ostringstream title;
                    title << "\n===================================================================\n";
                    char freqAndLevel[100];
                    sprintf(freqAndLevel, "==== FREQ: %.1e  LEVEL1: %2.1f  LEVEL2: %2.1f ============\n", freq, level1[lvl1Index], level2[lvl2Index]);
                     
                    title << freqAndLevel;
                    title << "==== Pin: " << src <<  " ==============" << endl;
                
                    subTestHeader(title.str().c_str());
    
                    if (verboseLevel() >= 3) 
                        std::cout << "    ii: " << testId << ",Two Tone Gen Per Port, Freq: " << freq << ", Level1: " << level1[lvl1Index] << ", Level2:" << level2[lvl1Index] << std::endl;
        
                    double expected = 10.0 * log10(pow(10.0, level1[lvl1Index] / 10.0) + pow(10.0, level2[lvl2Index] / 10.0));
                    
                    for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) 
                    {  
                        SITE site(*str);
                        RunTime.SetActiveSites(*str);
                        if (verboseLevel() >= 3) 
                            std::cout << "    Site:" << site << std::endl;                 
                        VERBOSE(RF.DefineSetup("setup_2tone_extended", src, RF_SOURCE_2TONE, RF_GEN_PER_PORT));
                        VERBOSE(RF.ResolveSetup("setup_2tone_extended"));
                        VERBOSE(RF.SelectSetup("setup_2tone_extended"));
                        VERBOSE(RF.SetSource(src, level1[lvl1Index], freq, level2[lvl2Index], freq + 1e6));
                    
                        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR));
                        if (!isSim()) TIME.Wait(ALBConnectDelay);
                        VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, expected, freq, power, FloatM(expected)));
                    }//SiteIter
                    RunTime.SetActiveSites(allSites);
                    VERBOSE_CHECK_CLOSE(src, expected, power, error);
                    VERBOSE(RF.DeleteSetup("setup_2tone_extended"));
                }//lvl2Index
            }//lvl1Index
        }//freqIndex
    }//pinIndex
    //restore all sites
    RunTime.SetActiveSites(allSites);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasure
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Test_MeasureIncident)
{
    PrintTestName();

    // ab ok only if 2 digHBs (1 per brick), separate a & b for 1 digHB (shared by both bricks)
    // vary level to test different gain paths and dsa values
    // vary frequency to test different discriminator filters
    // warning: RF_INCIDENT: pinSrc = pinMsr and RF_AUTOCAL_50OHM   ; other: pinPairs [aA] and RF_AUTOCAL_THRU
    // fill in tables with input from tables in REDDRAGON_DATA::GetMeasurePath()
    
    TestPinPairList testPinPairs = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath
        { pina,  pina,    10,    10,  1e9,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 1:   9
        { pinA,  pinA,   -20,   -20,  1e9,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM  }, // 2:   8
    };
    TestPinPairList testPinPairsFC17 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath
        { pina,  pina,    10,    10,  1e8,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 2:   8
        { pinA,  pinA,   -10,   -10,  1e8,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 2:   8
    };
    TestPinPairList testPinPairsFC1 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath
        { pina,  pina,    10,    10,  1e8,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 2:   8
        { pinA,  pinA,   -10,   -10,  1e8,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 2:   8
    };
    TestPinPairList testPinPairsFC10 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath
        { pina,  pina,    10,    10,  2e9,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 2:   8
        { pinA,  pinA,   -10,   -10,  2e9,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 2:   8
    };
    TestPinPairList testPinPairsFC13 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath
        { pina,  pina,    10,    10,  5e9,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 2:   8
        { pinA,  pinA,   -10,   -10,  5e9,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 2:   8
    };
    TestPinPairList testPinPairsFC7 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection    
        { pina,  pina,    10,    10,  6e8,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM },
        { pinA,  pinA,   -10,   -10,  6e8,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM },
    };    
    TestMeasureList tests((isWDSP) ? testMeasuresStandard_WDSP : testMeasuresStandard_DigHB);
    TestMeasureList testsFC17(testMeasuresStandard_WDSP_FC17);
    TestMeasureList testsUser((isWDSP) ? testMeasuresUser_WDSP : testMeasuresUser_DigHB);
    TestMeasureList testsUser_fc17(testMeasuresUser_WDSP_FC17);
    tests.insert(tests.end(), testsUser.begin(), testsUser.end());
    testsFC17.insert(testsFC17.end(), testsUser_fc17.begin(), testsUser_fc17.end());
    TestMeasureList testsFC1(testMeasuresUser_WDSP_FC1);
    TestMeasureList testsFC10(testMeasuresUser_WDSP_FC10);
    TestMeasureList testsFC13(testMeasuresUser_WDSP_FC13);
    TestMeasureList testsFC7(testMeasuresUser_WDSP_FC7);
                             
    if (isExhaustiveTests) {
      testPinPairs.insert(testPinPairs.end(), {
      // pinSrc pinMsr lvlSrc lvlMsr freq harm  measureMode   connection               rcvPath
        { pinb,  pinb,   -20,   -20,  1e9,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 3:   8
        { pinB,  pinB,   -20,   -20,  1e9,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 4:   8
        { pinc,  pinc,   -20,   -20,  1e9,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 5:   8
        { pinC,  pinC,   -20,   -20,  1e9,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 6:   8
        { pind,  pind,   -20,   -20,  1e9,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 7:   8
        { pinD,  pinD,   -20,   -20,  1e9,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 8:   8
      });
      testPinPairsFC17.insert(testPinPairsFC17.end(), {
      // pinSrc pinMsr lvlSrc lvlMsr freq harm  measureMode   connection               rcvPath
        { pinb,  pinb,   -20,   -20,  1e8,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 3:   8
        { pinB,  pinB,   -20,   -20,  1e8,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 4:   8
        { pinc,  pinc,   -20,   -20,  1e8,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 5:   8
        { pinC,  pinC,   -20,   -20,  1e8,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 6:   8
        { pind,  pind,   -20,   -20,  1e8,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 7:   8
        { pinD,  pinD,   -20,   -20,  1e8,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 8:   8
      });
      testPinPairsFC1.insert(testPinPairsFC1.end(), {
      // pinSrc pinMsr lvlSrc lvlMsr freq harm  measureMode   connection               rcvPath
        { pinb,  pinb,   -20,   -20,  1e8,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 3:   8
        { pinB,  pinB,   -20,   -20,  1e8,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 4:   8
        { pinc,  pinc,   -20,   -20,  1e8,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 5:   8
        { pinC,  pinC,   -20,   -20,  1e8,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 6:   8
        { pind,  pind,   -20,   -20,  1e8,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 7:   8
        { pinD,  pinD,   -20,   -20,  1e8,   1, RF_INCIDENT,  RF_AUTOCAL_50OHM }, // 8:   8
      });
      TestMeasureList testsExtraStandard((isWDSP) ? testMeasuresExtraStandard_WDSP : testMeasuresExtraStandard_DigHB);
      TestMeasureList testsExtraUser    ((isWDSP) ? testMeasuresExtraUser_WDSP : testMeasuresExtraUser_DigHB);
      TestMeasureList testsExtraStandard_fc17(testMeasuresExtraStandard_WDSP_FC17);
      TestMeasureList testsExtraUser_fc17    (testMeasuresExtraUser_WDSP_FC17);
      tests.insert(tests.end(), testsExtraStandard.begin(), testsExtraStandard.end());
      tests.insert(tests.end(), testsExtraUser.begin(), testsExtraUser.end());
      testsFC17.insert(testsFC17.end(), testMeasuresExtraStandard_WDSP_FC17.begin(), testMeasuresExtraStandard_WDSP_FC17.end());
      testsFC17.insert(testsFC17.end(), testsExtraUser_fc17.begin(), testsExtraUser_fc17.end());
    }                                                                         

    runTestMeasure(testPinPairs, tests);
    if (isWDSP)
    { 
        runTestMeasure(testPinPairsFC17, testsFC17);
        runTestMeasure(testPinPairsFC10, testsFC10);
        runTestMeasure(testPinPairsFC13, testsFC13);
        runTestMeasure(testPinPairsFC7, testsFC7);
    }              
}   

TEST(Test_MeasureReflected)
{
    PrintTestName();

    // ab ok only if 2 digHBs (1 per brick), separate a & b for 1 digHB (shared by both bricks)
    // vary level to test different gain paths and dsa values
    // vary frequency to test different discriminator filters
    // warning: RF_INCIDENT: pinSrc = pinMsr and RF_AUTOCAL_50OHM   ; other: pinPairs [aA] and RF_AUTOCAL_THRU
    // fill in tables with input from tables in REDDRAGON_DATA::GetMeasurePath()
    TestPinPairList testPinPairs = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath
        { pinA,  pina,    10,    10,  1e9,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 1:   7
        { pinB,  pinb,   -20,   -20,  1e9,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 2:   6
    };
    
    TestPinPairList testPinPairsFC17 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath
        { pinA,  pina,    10,    10,  1e8,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 1:   7
        { pinB,  pinb,   -10,   -10,  1e8,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 2:   6
    };
    TestPinPairList testPinPairsFC1 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath
        { pinA,  pina,    10,    10,  1e8,   1, RF_REFLECTED,  RF_AUTOCAL_THRU }, // 2:   8
        { pinB,  pinb,   -10,   -10,  1e8,   1, RF_REFLECTED,  RF_AUTOCAL_THRU }, // 2:   8
    };
    TestPinPairList testPinPairsFC10 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath
        { pinA,  pina,    10,    10,  2e9,   1, RF_REFLECTED,  RF_AUTOCAL_THRU }, // 2:   8
        { pinB,  pinb,   -10,   -10,  2e9,   1, RF_REFLECTED,  RF_AUTOCAL_THRU }, // 2:   8
    };
    TestPinPairList testPinPairsFC13 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath
        { pinA,  pina,    10,    10,  5e9,   1, RF_REFLECTED,  RF_AUTOCAL_THRU }, // 2:   8
        { pinB,  pinb,   -10,   -10,  5e9,   1, RF_REFLECTED,  RF_AUTOCAL_THRU }, // 2:   8
    };
    TestPinPairList testPinPairsFC7 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection
        { pinA,  pina,    10,    10,  4e8,   1, RF_REFLECTED, RF_AUTOCAL_THRU  },
        { pinB,  pinb,   -10,   -10,  4e8,   1, RF_REFLECTED, RF_AUTOCAL_THRU  },
    };    
    TestMeasureList tests((isWDSP) ? testMeasuresStandard_WDSP : testMeasuresStandard_DigHB);
    TestMeasureList testsUser((isWDSP) ? testMeasuresUser_WDSP : testMeasuresUser_DigHB);
    TestMeasureList testsFC17(testMeasuresStandard_WDSP_FC17);
    TestMeasureList testsUser_fc17(testMeasuresUser_WDSP_FC17);
    TestMeasureList testsFC1(testMeasuresUser_WDSP_FC1);
    TestMeasureList testsFC10(testMeasuresUser_WDSP_FC10);
    TestMeasureList testsFC13(testMeasuresUser_WDSP_FC13);
    TestMeasureList testsFC7(testMeasuresUser_WDSP_FC7);
    tests.insert(tests.end(), testsUser.begin(), testsUser.end());
    testsFC17.insert(testsFC17.end(), testsUser_fc17.begin(), testsUser_fc17.end());
   
    if (isExhaustiveTests) {
      testPinPairs.insert(testPinPairs.end(), {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath
        { pina,  pinA,   -20,   -20,  1e9,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 3:   6
        { pinb,  pinB,   -20,   -20,  1e9,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 4:   6
        { pinC,  pinc,   -20,   -20,  1e9,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 5:   6
        { pinc,  pinC,   -20,   -20,  1e9,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 6:   6
        { pinD,  pind,   -20,   -20,  1e9,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 7:   6
        { pind,  pinD,   -20,   -20,  1e9,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 8:   6
      });
      
      testPinPairsFC17.insert(testPinPairsFC17.end(), {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath
        { pina,  pinA,   -20,   -20,  1e8,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 3:   6
        { pinb,  pinB,   -20,   -20,  1e8,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 4:   6
        { pinC,  pinc,   -20,   -20,  1e8,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 5:   6
        { pinc,  pinC,   -20,   -20,  1e8,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 6:   6
        { pinD,  pind,   -20,   -20,  1e8,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 7:   6
        { pind,  pinD,   -20,   -20,  1e8,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 8:   6
      });
      
      testPinPairsFC1.insert(testPinPairsFC1.end(), {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath
        { pina,  pinA,   -20,   -20,  1e8,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 3:   6
        { pinb,  pinB,   -20,   -20,  1e8,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 4:   6
        { pinC,  pinc,   -20,   -20,  1e8,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 5:   6
        { pinc,  pinC,   -20,   -20,  1e8,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 6:   6
        { pinD,  pind,   -20,   -20,  1e8,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 7:   6
        { pind,  pinD,   -20,   -20,  1e8,   1, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 8:   6
      });
      TestMeasureList testsExtraStandard((isWDSP) ? testMeasuresExtraStandard_WDSP : testMeasuresExtraStandard_DigHB);
      TestMeasureList testsExtraUser    ((isWDSP) ? testMeasuresExtraUser_WDSP : testMeasuresExtraUser_DigHB);
      TestMeasureList testsExtraStandard_fc17(testMeasuresExtraStandard_WDSP_FC17);
      TestMeasureList testsExtraUser_fc17    (testMeasuresExtraUser_WDSP_FC17);
      tests.insert(tests.end(), testsExtraStandard.begin(), testsExtraStandard.end());
      tests.insert(tests.end(), testsExtraUser.begin(), testsExtraUser.end());
      testsFC17.insert(testsFC17.end(), testsExtraStandard_fc17.begin(), testsExtraStandard_fc17.end());
      testsFC17.insert(testsFC17.end(), testsExtraUser_fc17.begin(), testsExtraUser_fc17.end());
    } 

    runTestMeasure(testPinPairs, tests);
    if (isWDSP) 
    {     
        runTestMeasure(testPinPairsFC17, testsFC17);
        runTestMeasure(testPinPairsFC10, testsFC10);
        runTestMeasure(testPinPairsFC13, testsFC13);
        runTestMeasure(testPinPairsFC7, testsFC7);
    }
}

TEST(Test_MeasureScalar)
{
    PrintTestName();
    constexpr double deltaMeasureScalar(2.5);

    // ab ok only if 2 digHBs (1 per brick), separate a & b for 1 digHB (shared by both bricks)
    // vary level to test different gain paths and dsa values
    // vary frequency to test different discriminator filters
    // warning: RF_INCIDENT: pinSrc = pinMsr and RF_AUTOCAL_50OHM   ; other: pinPairs [aA] and RF_AUTOCAL_THRU
    // fill in tables with input from tables in REDDRAGON_DATA::GetMeasurePath()
    TestPinPairList testPinPairsReg = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinA,  pina,    10,    14,  4e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 1:   5      3.2GHz
        { pina,  pinA,     8,     8,2.2e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 2:   4      1.6GHz
        { pinB,  pinb,   -10,   -10,  5e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 3:   2      3.2GHz
        { pinC,  pinc,   -31,   -31,  7e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 4:   1      5GHz
        { pinD,  pind,   -31,   -31,  1e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 5:   1      BYPASS
    };

    TestPinPairList testPinPairs6GHz = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinA,  pina,    10,    14,  4e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 1:   5      3.2GHz
        { pina,  pinA,     8,     8,2.2e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 2:   4      1.6GHz
        { pinB,  pinb,   -10,   -10,  5e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 3:   2      3.2GHz
        { pinC,  pinc,   -31,   -31,  6e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 4:   1      5GHz
        { pinD,  pind,   -31,   -31,  1e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 5:   1      BYPASS
    };
    
    TestPinPairList testPinPairsFC17 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinD,  pind,   -31,   -31,  1e8,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 5:   1      BYPASS
    };
    
    TestPinPairList testPinPairsFC1 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinD,  pind,   -31,   -31,  1e8,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 5:   1      BYPASS
    };
    //SPR186414: Due to source noise, minus 2dBm on source level for FC10 and FC13 to avoid overrange issue.
    TestPinPairList testPinPairsFC10Reg = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinA,  pina,    10,    14,  4e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 1:   5      3.2GHz
        { pina,  pinA,     8,     8,  2e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 2:   4      1.6GHz
        { pinB,  pinb,   -10,   -10,  5e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 3:   2      3.2GHz
        { pinC,  pinc,   -33,   -31,  7e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 4:   1      5GHz
    };
    TestPinPairList testPinPairsFC10Reg_6GHz = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinA,  pina,    10,    14,  4e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 1:   5      3.2GHz
        { pina,  pinA,     8,     8,2.2e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 2:   4      1.6GHz
        { pinB,  pinb,   -10,   -10,  5e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 3:   2      3.2GHz
        { pinC,  pinc,   -33,   -31,  6e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 4:   1      5GHz   //FC10 captures wideband source noise, lower source
        { pinD,  pind,   -33,   -31,  2e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 5:   1      BYPASS //FC10 captures wideband source noise, lower source
    };
    TestPinPairList testPinPairsFC13Reg = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinB,  pinb,   -10,   -10,  5e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 3:   2      3.2GHz
        { pinC,  pinc,   -33,   -31,  7e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 4:   1      5GHz  //FC13 captures wideband source noise, lower source
    };
    TestPinPairList testPinPairsFC13_6GHz = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinB,  pinb,   -10,   -10,  5e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 3:   2      3.2GHz
        { pinC,  pinc,   -33,   -31,  6e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 4:   1      5GHz  //FC13 captures wideband source noise, lower source
    };
    TestPinPairList testPinPairsFC7 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinD,  pind,   -31,   -31,  6e8,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 5:   1      BYPASS
    };
            
    TestPinPairList testPinPairs((limitTo6GHz) ? testPinPairs6GHz : testPinPairsReg);
    TestPinPairList testPinPairsFC10((limitTo6GHz) ? testPinPairsFC10Reg_6GHz : testPinPairsFC10Reg);
    TestPinPairList testPinPairsFC13((limitTo6GHz) ? testPinPairsFC13_6GHz : testPinPairsFC13Reg);
    TestMeasureList tests((isWDSP) ? testMeasuresStandard_WDSP : testMeasuresStandard_DigHB);
    TestMeasureList testsUser((isWDSP) ? testMeasuresUser_WDSP : testMeasuresUser_DigHB);
    TestMeasureList testsFC17(testMeasuresStandard_WDSP_FC17);
    TestMeasureList testsFC1(testMeasuresUser_WDSP_FC1);
    TestMeasureList testsFC10(testMeasuresUser_WDSP_FC10);
    TestMeasureList testsFC13(testMeasuresUser_WDSP_FC13);
    TestMeasureList testsFC7(testMeasuresUser_WDSP_FC7);
    tests.insert(tests.end(), testsUser.begin(), testsUser.end());
    testsFC17.insert(testsFC17.end(), testMeasuresUser_WDSP_FC17.begin(), testMeasuresUser_WDSP_FC17.end());

    if (isExhaustiveTests) {
      testPinPairs.insert(testPinPairs.end(), {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pina,  pinA,    10,    10,  1e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 6:   4      BYPASS
        { pinb,  pinB,    10,    10,  1e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 7:   4      BYPASS
        { pinc,  pinC,    10,    10,  1e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 8:   4      BYPASS
        { pind,  pinD,    10,    10,  1e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 9:   4      BYPASS
      });
      testPinPairsFC17.insert(testPinPairsFC17.end(), {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pina,  pinA,    10,    10,  1e8,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 6:   4      BYPASS
        { pinb,  pinB,    10,    10,  1e8,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 7:   4      BYPASS
        { pinc,  pinC,    10,    10,  1e8,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 8:   4      BYPASS
        { pind,  pinD,    10,    10,  1e8,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 9:   4      BYPASS
      });
      testPinPairsFC1.insert(testPinPairsFC1.end(), {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pina,  pinA,    10,    10,  1e8,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 6:   4      BYPASS
        { pinb,  pinB,    10,    10,  1e8,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 7:   4      BYPASS
        { pinc,  pinC,    10,    10,  1e8,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 8:   4      BYPASS
        { pind,  pinD,    10,    10,  1e8,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 9:   4      BYPASS
      });
      TestMeasureList testsExtraStandard((isWDSP) ? testMeasuresExtraStandard_WDSP : testMeasuresExtraStandard_DigHB);
      TestMeasureList testsExtraUser    ((isWDSP) ? testMeasuresExtraUser_WDSP : testMeasuresExtraUser_DigHB);
      tests.insert(tests.end(), testsExtraStandard.begin(), testsExtraStandard.end());
      tests.insert(tests.end(), testsExtraUser.begin(), testsExtraUser.end());
      testsFC17.insert(testsFC17.end(), testMeasuresExtraStandard_WDSP_FC17.begin(), testMeasuresExtraStandard_WDSP_FC17.end());
      testsFC17.insert(testsFC17.end(), testMeasuresExtraUser_WDSP_FC17.begin(), testMeasuresExtraUser_WDSP_FC17.end());
    } 

    runTestMeasure(testPinPairs, tests, deltaMeasureScalar);
    if (isWDSP) 
    {
        runTestMeasure(testPinPairsFC17, testsFC17, deltaMeasureScalar);
        runTestMeasure(testPinPairsFC10, testsFC10);
        runTestMeasure(testPinPairsFC13, testsFC13);
        runTestMeasure(testPinPairsFC7, testsFC7);
    }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetDigitizer
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace {
    // global TestMeasureList (dynamic objects) to avoid memory leaks
    // TODO This test was never ported for DIGHB.  DIGHB is skipped in the code below
    TestMeasureList const testMeasuresDigitizer_DigHB = {
        // RF.SetDigitizer, RF.SetMeasureUser, test using ddc and not using ddc
        //                     exp
        //                     band  precision         avg  avgMode     lowSampling   carrier   loOffset   rate    decim dspFilt  sample  performance                    syncMode                   diplxr    flt syncDDC utpSync fir
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6,   4.096e6,   1,   50e6,   4096, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), //  1: 4.096MHz 4096 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6,   8.192e6,   1,   50e6,   8192, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), //  2: 8.192MHz 8192 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6,  16.384e6,   1,   50e6,  16384, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), //  3: 16.384MHz 16384 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6,  32.768e6,   1,   50e6,  32768, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), //  4: 32.768MHz 32768 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6,  50.000e6,   1,   50e6,  50000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), //  5: 50MHz 50k samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6,  65.536e6,   1,   50e6,  65536, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), //  6: 65.536MHz 65536 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6, 105.000e6,   1,   50e6, 105000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), //  7: 105MHz 105000 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6, 125.000e6,   1,   50e6, 125000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), //  8: 125MHz 125000 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6, 196.608e6,   1,   50e6,  65536, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), //  9: 196.608MHz 65536 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6, 250.000e6,   1,   50e6, 250000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), // 10: 250MHz 250000 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6, 327.680e6,   1,   50e6,  65536, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), // 11: 327.680MHz 65536 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6, 400.000e6,   1,   50e6,   4000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), // 12: 400MHz 4000 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  1.0920e6, 688.128e6,   1,   50e6,  32768, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), // 13: 688.128MHz 32768 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6,   4.096e6,   1,   50e6,1048576, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), // 14: 1M samples (no utp averaging)
        new TestMeasureComplete(0.0, RF_LOW_PRECISION ,  1, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6,   4.096e6,   1,   50e6,   4096, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), // 15: low precision
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,512, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6,   4.096e6,   1,   50e6,   4096, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), // 16: 512 utp averages
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,128, RF_AVERAGE_POWER, false,      0.0,  1.1010e6, 100.000e6,   1,   50e6, 100000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), // 17: 128 power averages
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6, 125.000e6,   2,   50e6, 125000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), // 18: 125MHz 1 stage decimation
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6,  20.000e6,  16,   50e6, 125000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), // 19: 125MHz 4 stages decimation
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6,   5.000e6,  64,   50e6, 400000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), // 20: 400MHz 6 stages decimation
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  9.5250e6,  1.2288e6,   1,   50e6,  16384, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,  false), // 21: 1.25GHz undersampling
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      0.0,  1.1010e6,   4.096e6,   1,   50e6,   4096, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6, false, false,   true), // 22: FIR Filter
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 1.1010e6,  1.1010e6,   3.072e6,   1,   50e6,   4096, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6,  true,  true,  false), // 23: DDC 3.072MHz
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 1.1010e6,  1.1010e6, 193.216e6,   1,   50e6,   1536, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , UTL_VOID, 1e6,  true,  true,  false), // 24: DDC 193.216MHz
    };
    TestMeasureList const testMeasuresDigitizer_WDSP = {
        // RF.SetDigitizer, RF.SetMeasureUser, test using ddc and not using ddc
        //                     exp
        //                     band  precision         avg  avgMode     lowSampling   carrier   loOffset   rate    decim dspFilt  sample  performance                    syncMode                   diplxr    flt syncDDC utpSync fir

        //TODO Should also be able to test decimation ratio = 0, need to restructure the SetDigitizer()_code in TestMeasureComplete.
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6,   4.096e6,   1,   0.0,   4096, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), //  1: 4.096MHz 4096 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6,   8.192e6,   1,   0.0,   8192, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), //  2: 8.192MHz 8192 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6,  16.384e6,   1,   0.0,  16384, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), //  3: 16.384MHz 16384 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6,  32.768e6,   1,   0.0,  32768, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), //  4: 32.768MHz 32768 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6,  50.000e6,   1,   0.0,  50000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), //  5: 50MHz 50k samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6,  65.536e6,   1,   0.0,  65536, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), //  6: 65.536MHz 65536 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6, 105.000e6,   1,   0.0, 105000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), //  7: 105MHz 105000 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6, 125.000e6,   1,   0.0, 125000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), //  8: 125MHz 125000 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6, 196.608e6,   1,   0.0,  65536, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), //  9: 196.608MHz 65536 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6, 250.000e6,   1,   0.0, 250000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), // 10: 250MHz 250000 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6, 327.680e6,   1,   0.0,  65536, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), // 11: 327.680MHz 65536 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6, 400.000e6,   1,   0.0,   4000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), // 12: 400MHz 4000 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6, 688.128e6,   1,   0.0,  32768, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), // 13: 688.128MHz 32768 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6,   4.096e6,   1,   0.0,1048576, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), // 14: 1M samples (no utp averaging)
        new TestMeasureComplete(0.0, RF_LOW_PRECISION ,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6,   4.096e6,   1,   0.0,   4096, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), // 15: low precision
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,512, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6,   4.096e6,   1,   0.0,   4096, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), // 16: 512 utp averages
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,128, RF_AVERAGE_POWER, false, 288.0000e6,  288.0000e6, 100.000e6,   1,   0.0, 100000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), // 17: 128 power averages
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6, 125.000e6,  20,   0.0, 125000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), // 18: 125MHz 1 stage decimation
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6, 125.000e6,  16,   0.0, 125000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), // 19: 125MHz 4 stages decimation
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6, 250.000e6,   8,   0.0, 400000, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), // 20: 400MHz 6 stages decimation
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6,  1.2288e6,   1,   0.0,  16384, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,  false), // 21: 1.25GHz undersampling
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6,   4.096e6,   1,   0.0,   4096, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9, false, false,   true), // 22: FIR Filter
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6,   3.072e6,   1,   0.0,   4096, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9,  true,  true,  false), // 23: DDC 3.072MHz
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false, 288.0000e6,  288.0000e6, 193.216e6,  10,   0.0,   1536, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9,  true,  true,  false), // 24: DDC 393.216MHz

        // Test various values of dsp filter to be sure msb filter gets set properly
        // TODO uncomment filters >900MHz when calfactors are available
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.00e6,  96,  0.0,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 25: 0Hz filter
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.00e6,  96,  899.0e6, 128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 26: 899MHz filter
        new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.00e6,  96,  900.0e6,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 27: 900MHz filter
        // new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.00e6,  96,  901.0e6,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 28: 901MHz filter
        // new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.00e6,  96,  1899.0e6,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 29: 1899MHz filter
        // new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.00e6,  96,  1900.0e6,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 30: 1900MHz filter
        // new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.00e6,  96,  1901.0e6,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 31: 1901MHz filter
        // new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.00e6,  96,  2399.0e6,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 32: 2399MHz filter
        // new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.00e6,  96,  2400.0e6,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 33: 2400MHz filter
        // new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.00e6,  96,  2401.0e6,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 34: 2401MHz filter
        // new TestMeasureComplete(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 24.00e6,  96,  3000.0e6,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 35: 3000Hz filter (selects msb filter bypass)

    };
    TestMeasureList const testMeasuresDigitizer_WDSP_FC17 = {
        // RF.SetDigitizer, RF.SetMeasureUser, test using ddc and not using ddc
        //                     exp
        //                     band  precision         avg  avgMode     lowSampling   carrier   loOffset   rate    decim dspFilt  sample  performance                    syncMode                   diplxr    flt syncDDC utpSync fir

        //TODO Should also be able to test decimation ratio = 0, need to restructure the SetDigitizer()_code in TestMeasureComplete.
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      4.8e6,       4.8e6,   4.096e6,   1,   0.0,   4096, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 7e6,   5e7, false, false,  false), //  1: 4.096MHz 4096 samples
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      4.8e6,       4.8e6,   4.096e6,   1,   0.0,1048576, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 7e6,   5e7, false, false,  false), //  2: 1M samples (no utp averaging)
        new TestMeasureComplete(0.0, RF_LOW_PRECISION ,  1, RF_AVERAGE_UTP  , false,      4.8e6,       4.8e6,   4.096e6,   1,   0.0,   4096, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 7e6,   5e7, false, false,  false), //  3: low precision
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,512, RF_AVERAGE_UTP  , false,      4.8e6,       4.8e6,   4.096e6,   1,   0.0,   4096, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 7e6,   5e7, false, false,  false), //  4: 512 utp averages
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION,  1, RF_AVERAGE_UTP  , false,      4.8e6,       4.8e6,  1.2288e6,   1,   0.0,  16384, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 7e6,   5e7, false, false,  false), //  5: 1.25GHz undersampling

        // Test various values of dsp filter to be sure msb filter gets set properly
        // TODO uncomment filters >900MHz when calfactors are available
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,       4.8e6, 2.400e6, 1024,      0.0,   12, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 7e6,   5e7), // 24: 0Hz filter
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,       4.8e6, 2.400e6, 1024,  899.0e6,   12, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 7e6,   5e7), // 25: 899MHz filter
        new TestMeasureComplete(0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,       4.8e6, 2.400e6, 1024,  900.0e6,   12, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 7e6,   5e7), // 26: 900MHz filter

    };
    
    TestMeasureList const testMeasuresDigitizer_WDSP_FC1 = {
        // RF.SetDigitizer, RF.SetMeasureUser, test using ddc and not using ddc
        //                     exp
        //                     band  precision         avg  avgMode     lowSampling   carrier   loOffset   rate    decim dspFilt  sample  performance                    syncMode                   diplxr    flt syncDDC utpSync fir
        // Test various values of dsp filter to be sure msb filter gets set properly
        // TODO uncomment filters >900MHz when calfactors are available
        new TestMeasureComplete(1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    900.0e3,     900.0e3, 0.300e6, 8192,      0.0,   304, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 7e6,   1e6), // 24: 0Hz filter
        new TestMeasureComplete(1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    900.0e3,     900.0e3, 0.300e6, 8192,  899.0e6,   304, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 7e6,   1e6), // 25: 899MHz filter
        new TestMeasureComplete(1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    900.0e3,     900.0e3, 0.300e6, 8192,  900.0e6,   304, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 7e6,   1e6), // 26: 900MHz filter

    };

    TestMeasureList const testMeasuresDigitizer_WDSP_FC7 = {
        // RF.SetDigitizer, RF.SetMeasureUser, test using ddc and not using ddcif (!isSim()) TIME.Wait(ALBConnectDelay);
        //                     exp
        //                     band  precision         avg  avgMode     lowSampling     carrier     loOffset   rate    decim dspFilt  sample  performance                    syncMode                   diplxr  flt syncDDC utpSync fir
        // Test various values of dsp filter to be sure msb filter gets set properly
        new TestMeasureComplete(10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    135.0e6,     135.0e6, 9.600e6,  256,      0.0,  960, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 200e6, 200e6), 
        new TestMeasureComplete(10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    135.0e6,     135.0e6, 9.600e6,  256,  899.0e6,  960, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 200e6, 200e6), 
        new TestMeasureComplete(10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    135.0e6,     135.0e6, 9.600e6,  256,  900.0e6,  960, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 200e6, 200e6), 

    };
        
    TestMeasureList const testMeasuresDigitizer_WDSP_FC10 = {
        // RF.SetDigitizer, RF.SetMeasureUser, test using ddc and not using ddcif (!isSim()) TIME.Wait(ALBConnectDelay);
        //                     exp
        //                     band  precision         avg  avgMode     lowSampling   carrier   loOffset   rate    decim dspFilt  sample  performance                    syncMode                   diplxr    flt syncDDC utpSync fir
        // Test various values of dsp filter to be sure msb filter gets set properly
        // TODO uncomment filters >900MHz when calfactors are available
        new TestMeasureComplete(10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    570.0e6,     570.0e6, 9.600e6,  256,      0.0,  960, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 800e6, 1e9), // 24: 0Hz filter
        new TestMeasureComplete(10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    570.0e6,     570.0e6, 9.600e6,  256,  899.0e6,  960, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 800e6, 1e9), // 25: 899MHz filter
        new TestMeasureComplete(10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    570.0e6,     570.0e6, 9.600e6,  256,  900.0e6,  960, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 800e6, 1e9), // 26: 900MHz filter

    };
    TestMeasureList const testMeasuresDigitizer_WDSP_FC13 = {
        // RF.SetDigitizer, RF.SetMeasureUser, test using ddc and not using ddc
        //                     exp
        //                     band  precision         avg  avgMode     lowSampling   carrier   loOffset   rate    decim dspFilt  sample  performance                    syncMode                   diplxr    flt syncDDC utpSync fir
        // Test various values of dsp filter to be sure msb filter gets set properly
        // TODO uncomment filters >900MHz when calfactors are available
        new TestMeasureComplete(10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,   1843.2e6,    1843.2e6,1.2288e9,    2,      0.0,122880, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 3.2e9, 1e9), // 24: 0Hz filter
        new TestMeasureComplete(10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,   1843.2e6,    1843.2e6,1.2288e9,    2,  2.399e9,122880, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 3.2e9, 1e9), // 25: 899MHz filter
        new TestMeasureComplete(10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,   1843.2e6,    1843.2e6,1.2288e9,    2,  2.400e6,122880, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 3.2e9, 1e9), // 26: 900MHz filter

    };
}

TEST(Test_MeasureSetDigitizer)
{
    PrintTestName();

    // ab ok only if 2 digHBs (1 per brick), separate a & b for 1 digHB (shared by both bricks)
    // vary level to test different gain paths and dsa values
    // vary frequency to test different discriminator filters
    // warning: RF_INCIDENT: pinSrc = pinMsr and RF_AUTOCAL_50OHM   ; other: pinPairs [aA] and RF_AUTOCAL_THRU
    // fill in tables with input from tables in REDDRAGON_DATA::GetMeasurePath()
    TestPinPairList testPinPairs = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinD,  pind,   -10,   -10,  1e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 1:   4      BYPASS
    };
    
    TestPinPairList testPinPairsFC17 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinD,  pind,   -10,   -10,  1e8,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 1:   4      BYPASS
    };
    TestPinPairList testPinPairsFC1 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinD,  pind,   -10,   -10,  1e8,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 1:   4      BYPASS
    };
    TestPinPairList testPinPairsFC10 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinD,  pind,   -10,   -10,  2e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 1:   4      BYPASS
    };
    TestPinPairList testPinPairsFC13 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinD,  pind,   -10,   -10,  5e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 1:   4      BYPASS
    };
    TestPinPairList testPinPairsFC7 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund   harm  measureMode   connection
        { pinD,  pind,   -10,   -10,  400e6,   1, RF_SCALAR,    RF_AUTOCAL_THRU  },
    };    
    TestMeasureList tests((isWDSP) ? testMeasuresDigitizer_WDSP : testMeasuresDigitizer_DigHB);
    TestMeasureList testsFC17(testMeasuresDigitizer_WDSP_FC17);
    TestMeasureList testsFC1(testMeasuresDigitizer_WDSP_FC1);
    TestMeasureList testsFC10(testMeasuresDigitizer_WDSP_FC10);
    TestMeasureList testsFC13(testMeasuresDigitizer_WDSP_FC13);
    TestMeasureList testsFC7(testMeasuresDigitizer_WDSP_FC7);
#if 0
    // TODO not sure what these are for since runTestMeasure() will do SetMeasureUser()
    // measure setup
    if (t[i].sample_rate < 2.5e6)
        RF.SetMeasureUser(msr, RF_SCALAR, -10.0, 1e9, t[i].offset, RF_FILTER_LOW_PASS, 25e6); // v1
    else if (t[i].sample_rate > 1e9)
        RF.SetMeasureUser(msr, RF_SCALAR, -10.0, 1e9, t[i].offset, RF_FILTER_LOW_PASS, /*flt*/50e6, /*diplxr*/50e6); // v1
    else
        RF.SetMeasureUser(msr, RF_SCALAR, -10.0, 1e9, t[i].offset, RF_FILTER_BAND_PASS, 1e6); // v1
#endif
    // TODO Only supported for WDSP for now
    if (isWDSP) {
        runTestMeasure(testPinPairs, tests);
        runTestMeasure(testPinPairsFC17, testsFC17);
        runTestMeasure(testPinPairsFC10, testsFC10);
        runTestMeasure(testPinPairsFC13, testsFC13);
        runTestMeasure(testPinPairsFC7, testsFC7);
        subTestHeader("  Warning: filter tests over 900MHz skipped until calfactors are available");
    }
    else
        cout << "SetDigitizer tests not supported for DIGHB" << endl;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasureUser Harmonic
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Test_MeasureUserHarmonic)
{
    PrintTestName();

    // ab ok only if 2 digHBs (1 per brick), separate a & b for 1 digHB (shared by both bricks)
    // vary level to test different gain paths and dsa values
    // vary frequency to test different discriminator filters
    // warning: RF_INCIDENT: pinSrc = pinMsr and RF_AUTOCAL_50OHM   ; other: pinPairs [aA] and RF_AUTOCAL_THRU
    // warning: harmonic accepts mode RF_REFLECTED only
    // fill in tables with input from tables in REDDRAGON_DATA::GetMeasurePath()
    TestPinPairList testPinPairs = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinA,  pina,   -10,   -10,  1e9,   2, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 1:   4      BYPASS
        { pinA,  pina,   -10,   -10,  1e9,   3, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 2:   4      BYPASS
        { pinA,  pina,   -10,   -10,  1e9,   4, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 3:   4      BYPASS
    };
    
    TestPinPairList testPinPairsFC17 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinA,  pina,   -10,   -10,  1e8,   2, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 3:   4      BYPASS
        { pinA,  pina,   -10,   -10,  1e8,   3, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 2:   4      BYPASS
        { pinA,  pina,   -10,   -10,  1e8,   4, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 3:   4      BYPASS
    };
    
    TestPinPairList testPinPairsFC1 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinA,  pina,   -10,   -10,  1e8,   2, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 3:   4      BYPASS
        { pinA,  pina,   -10,   -10,  1e8,   3, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 2:   4      BYPASS
        { pinA,  pina,   -10,   -10,  1e8,   4, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 3:   4      BYPASS
    };
    
    TestPinPairList testPinPairsFC10 = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinA,  pina,   -10,   -10,  2e9,   2, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 3:   4      BYPASS
        { pinA,  pina,   -10,   -10,  2e9,   3, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 2:   4      BYPASS
        { pinA,  pina,   -10,   -10,  2e9,   4, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 3:   4      BYPASS
    };
    
    TestPinPairList testPinPairsFC10_6GHz = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinA,  pina,   -10,   -10, 1.2e9,   2, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 3:   4      BYPASS
        { pinA,  pina,   -10,   -10, 1.2e9,   3, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 2:   4      BYPASS
        { pinA,  pina,   -10,   -10, 1.2e9,   4, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 3:   4      BYPASS
    };
//    TestPinPairList testPinPairsFC13 = {
//      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
//        { pinA,  pina,   -10,   -10,  5e9,   2, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 3:   4      BYPASS
//        { pinA,  pina,   -10,   -10,  5e9,   3, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 2:   4      BYPASS
//        { pinA,  pina,   -10,   -10,  5e9,   4, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 3:   4      BYPASS
//    };
    
    TestMeasureList tests((isWDSP) ? testMeasuresUser_WDSP : testMeasuresUser_DigHB);
    TestMeasureList testsFC17(testMeasuresUser_WDSP_FC17);
    TestMeasureList testsFC1(testMeasuresUser_WDSP_FC1);
    TestMeasureList testsFC10(testMeasuresUser_WDSP_FC10);
//    TestMeasureList testsFC13(testMeasuresUser_WDSP_FC13);

    if (isExhaustiveTests) {
      testPinPairs.insert(testPinPairs.end(), {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pina,  pinA,   -10,   -10,  1e9,   4, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 4:   4      BYPASS
        { pinb,  pinB,   -10,   -10,  1e9,   3, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 5:   4      BYPASS
        { pinc,  pinC,   -10,   -10,  1e9,   2, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 6:   4      BYPASS
        { pind,  pinD,   -10,   -10,  1e9,   2, RF_REFLECTED, RF_AUTOCAL_THRU  }, // 7:   4      BYPASS
      });
      TestMeasureList testsExtraUser((isWDSP) ? testMeasuresExtraUser_WDSP : testMeasuresExtraUser_DigHB);
      tests.insert(tests.end(), testsExtraUser.begin(), testsExtraUser.end());
      testsFC17.insert(testsFC17.end(), testMeasuresExtraUser_WDSP_FC17.begin(), testMeasuresExtraUser_WDSP_FC17.end());
    }

    runTestMeasure(testPinPairs, tests);
    if(isWDSP)
    {
        runTestMeasure(testPinPairsFC17, testsFC17);
        runTestMeasure((limitTo6GHz) ? testPinPairsFC10_6GHz : testPinPairsFC10, testsFC10);    
    }
//    if(isWDSP) runTestMeasure(testPinPairsFC13, testsFC13);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasureHarmonic
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace {
    struct TestMeasureHarmonic : public TestMeasure {
        double const band;
        unsigned const avgs;

        TestMeasureHarmonic(double band, unsigned avgs) :
            band(band), avgs(avgs) {
        }
        virtual ~TestMeasureHarmonic() {}

        bool isUtp() const { return true; }
        bool isDdc() const { return true; }
        bool isAsync() const { return false; }

        std::ostream &print(std::ostream &stm, char sep = ' ') const {
            stm << "band" << sep << Cosmos::FrequencyValue(band);
            if (avgs > 1) stm << sep << "avgs" << sep << avgs;
            return stm;
        }

        void setupMeasure(TestPinPair const &testPinPair) const {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

            // measure
            PinM const &pinMsr(testPinPair.pinMsr);
// void SetMeasureHarmonic(cPinML, cFM   HarmonicLevel, cFM   Frequency, cUS Harmonic, cFM   ResBand, cUS Averages, cRFMeasureModeS mode=RF_REFLECTED);
// void SetMeasureHarmonic(cPinML, cFM1D HarmonicLevel, cFM1D Frequency, cUS Harmonic, cFM1D ResBand, cUS Averages, cRFMeasureModeS mode=RF_REFLECTED);
            VERBOSE(RF.SetMeasureHarmonic(pinMsr, testPinPair.levelMsr, testPinPair.fundamental, testPinPair.harmonic, band, avgs, (testPinPair.harmonic <= 1) ? testPinPair.measMode : RF_REFLECTED));            
        }
    };

    // global TestMeasureList (dynamic objects) to avoid memory leaks
    TestMeasureList const testMeasureHarmonics = {
        //                       band     avg
        new TestMeasureHarmonic(  0.0,      1), // 1:
        new TestMeasureHarmonic(  100,      1), // 2:
        new TestMeasureHarmonic(  300,      1), // 3:
        new TestMeasureHarmonic(  1e3,      1), // 4:
        new TestMeasureHarmonic(  3e3,     16), // 5:
        new TestMeasureHarmonic( 10e3,     16), // 6:
        new TestMeasureHarmonic( 30e3,     16), // 7:
        new TestMeasureHarmonic(100e3,     16), // 8:
    };
}

TEST(Test_MeasureHarmonic)
{
    PrintTestName();

    // ab ok only if 2 digHBs (1 per brick), separate a & b for 1 digHB (shared by both bricks)
    // vary level to test different gain paths and dsa values
    // vary frequency to test different discriminator filters
    // warning: RF_INCIDENT: pinSrc = pinMsr and RF_AUTOCAL_50OHM   ; other: pinPairs [aA] and RF_AUTOCAL_THRU
    // fill in tables with input from tables in REDDRAGON_DATA::GetMeasurePath()
    TestPinPairList testPinPairs = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinA,  pina,   -10,   -10,  1e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 1:   4      BYPASS
        { pinA,  pina,   -10,   -10,  1e9,   2, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 2:   4      BYPASS
        { pinA,  pina,   -10,   -10,  1e9,   3, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 3:   4      BYPASS
        { pinA,  pina,   -10,   -10,  2e8,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 1:   4      BYPASS
        { pinA,  pina,   -10,   -10,  2e8,   2, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 2:   4      BYPASS
        { pinA,  pina,   -10,   -10,  2e8,   3, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 3:   4      BYPASS
    };
    TestMeasureList tests(testMeasureHarmonics);

    if (isExhaustiveTests) {
      testPinPairs.insert(testPinPairs.end(), {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pina,  pinA,   -10,   -10,  1e9,   4, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 4:   4      BYPASS
        { pinb,  pinB,   -10,   -10,  1e9,   3, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 5:   4      BYPASS
        { pinc,  pinC,   -10,   -10,  1e9,   2, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 6:   4      BYPASS
        { pind,  pinD,   -10,   -10,  1e9,   2, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 7:   4      BYPASS
      });
    }

    runTestMeasure(testPinPairs, tests);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetReadbackParameters
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TODO deferred until LPF and non ddc cal are available
namespace {
    struct TestMeasureReadback : public TestMeasure {
        double const srate;
        unsigned const samples;
        unsigned const avgs;
        double const loOffset;
        unsigned const decimationRatio;
        double const carrier;
        unsigned const undersamplingFactor;
        unsigned const resequenceModulo;

        TestMeasureReadback(double srate, unsigned samples, unsigned avgs, double loOffset, unsigned decimationRatio,
                            double carrier, unsigned undersamplingFactor, unsigned resequenceModulo) :
            srate(srate), samples(samples), avgs(avgs), loOffset(loOffset), decimationRatio(decimationRatio),
            carrier(carrier), undersamplingFactor(undersamplingFactor), resequenceModulo(resequenceModulo) {
        }
        virtual ~TestMeasureReadback() {}

        bool isUtp() const { return true; }
        bool isDdc() const { return 0.0 != carrier; }
        bool isAsync() const { return false; }

        std::ostream &print(std::ostream &stm, char sep = ' ') const {
            stm << "srate" << sep << Cosmos::FrequencyValue(srate)
                << sep << "samples" << sep << samples;
            if (isDdc()) stm << sep << "ddc";
            if (decimationRatio > 1) stm << sep << "decim" << sep << decimationRatio;
            if (undersamplingFactor > 1) stm << sep << "undersampling";
            return stm;
        }

        void setupMeasure(TestPinPair const &testPinPair) const {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

            // measure
            PinM const &pinMsr(testPinPair.pinMsr);
// v1 void SetMeasureUser(cPinML, cRFMeasModeS, cFM   MaxLevel, cFM   Freq, cFM   LOOffset, cRFFiltTypeS, cFM   IF_FiltFreq, cFM   DiplexerFreq=UTL_VOID, cRFPerfS=LIN, cRFSyncModeS=SYNC, cUM Harmonic=1);
            if (loOffset < 1.2e6)
                VERBOSE(RF.SetMeasureUser(pinMsr, RF_SCALAR, testPinPair.levelMsr, testPinPair.fundamental, loOffset, RF_FILTER_BAND_PASS, 1e6));
            else if (loOffset < 50e6)
                VERBOSE(RF.SetMeasureUser(pinMsr, RF_SCALAR, testPinPair.levelMsr, testPinPair.fundamental, loOffset, RF_FILTER_LOW_PASS, 50e6, 50e6));

            // digitizer setup
//-v2 void SetDigitizer(cPinML, cFS SRate, cUS Samples, cFS FiltFreq, cRFPrecS, cUS Avg, cRFAvgModeS, cUS Loops, cBS LowSampling, cBS SyncDDC=f, cBS UTPSync=f); // v5(cDSPFiltTypeS=DSP_LPF) // not tested because cal requires DSP_BPF
            VERBOSE(RF.SetDigitizer(pinMsr, srate, samples, 50e6, RF_HIGH_PRECISION, avgs, RF_AVERAGE_UTP, 1, false));

            // envelope power setup
            //VERBOSE(RF.SetMeasureEnvelopePower(pinMsr, samples, 0, 1)); // not need to call since on by default. cannot be tested here. should be tested with pulse and modulation
        }

        void checkMeasureResults(TestPinPair const &testPinPair, SITE site) {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
            // void SetReadbackParameters(cPinML, cUS DecimationRatio, cFS Carrier=0.0, cRFFrequencyTypeS FrequencyType=RF_IF_FREQUENCY, cFS Frequency=0.0, cUS UndersamplingFactor=1, cUS ResequenceModulo=1);
            VERBOSE(RF.SetReadbackParameters(testPinPair.pinMsr, decimationRatio, carrier, RF_IF_FREQUENCY, 0.0, undersamplingFactor, resequenceModulo));
            TestMeasure::checkMeasureResults(testPinPair, site);
        }
    };

    // global TestMeasureList (dynamic objects) to avoid memory leaks
    TestMeasureList const testMeasureReadbacks = {
        // RF.SetDigitizer, RF.SetMeasureUser, test using ddc and not using ddc
        //                      srate      samples avg  loOffset  decim  carrier fac modulo
        new TestMeasureReadback( 32.768e6,   32768,  1, 1.101000e6,   1,     0.0, 1,    1), // 1: 32.768MHz 32768 samples
        new TestMeasureReadback( 32.768e6,   32768,  1, 1.101000e6,   2,     0.0, 1,    1), // 2: 1 stages of decimation
        new TestMeasureReadback( 32.768e6,   32768,  1, 1.101000e6,   4,     0.0, 1,    1), // 3: 2 stages of decimation
        new TestMeasureReadback( 32.768e6,   32768,  1, 1.101000e6,   8,     0.0, 1,    1), // 4: 3 stages of decimation
        new TestMeasureReadback(196.608e6,  524288,  1, 1.101000e6,   1, 1.101e6, 1,    1), // 5: DDC 196.608MHz
        new TestMeasureReadback(393.216e6,  524288,  1, 1.101000e6,   1, 1.101e6, 1,    1), // 6: DDC 393.216MHz
        new TestMeasureReadback(245.760e6,   16384,  1, 9.525000e6,   1,     0.0, 5, 3277), // 7: 1.25GHz undersampling
        new TestMeasureReadback(245.760e6,   16384,  1, 9.525000e6,   1, 9.525e6, 5, 3277), // 8: 1.25GHz undersampling
        new TestMeasureReadback(245.760e6,   16384,  1, 9.525000e6,   2, 9.525e6, 5, 3277), // 9: 1.25GHz undersampling
    };
}

TEST(Test_MeasureSetReadbackParameters)
{
    PrintTestName();

    // Only supported for DIGHB
    if (isWDSP) {
        cout << "SetReadbackParameters tests not supported for WDSP" << endl;
        return;
    }

    // ab ok only if 2 digHBs (1 per brick), separate a & b for 1 digHB (shared by both bricks)
    // vary level to test different gain paths and dsa values
    // vary frequency to test different discriminator filters
    // warning: RF_INCIDENT: pinSrc = pinMsr and RF_AUTOCAL_50OHM   ; other: pinPairs [aA] and RF_AUTOCAL_THRU
    // fill in tables with input from tables in REDDRAGON_DATA::GetMeasurePath()
    TestPinPairList testPinPairs = {
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinA,  pina,   -10,   -10,  1e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 1:   4      BYPASS
    };
    TestMeasureList tests = testMeasureReadbacks;

    runTestMeasure(testPinPairs, tests);
}

TEST(Test_Measure_FIRFilter)
{
    PrintTestName();
    StringS TesterType = SYS.GetTestHeadType();
    // Only supported for WDSP at the moment
    if (!isWDSP) {
        cout << "FIR Filter Support only available when using WDSP" << endl;
        return;
    }
    const int num_filters = 4;
    const int num_loops = 2;
    int filtercombos[num_filters] = {7, 9, 10, 13};
 
    //FIR HUT
    //1. Start filtercombo loop, set frequnecy range and filter frequencies accordingly.
    //2. Start FIR Filter(EnableTimeDomainCalibration) loop. (First loop with FIR filter disabled, second one enabled.)
    //3. Make a reference measurement with the center IF frequency (lo offset)
    //4. Change LO using RF.SetMeasureLOFrequency(), looping many different IF Freqs
    //5. Subtract the difference between the new measurement and the reference, thus calculating the IF response
    //6. Do step 5 with for both FIR filter enabled and disabled, subtract two results, get the difference between two measurements.
    //7. Read IFF calfactor, compare it with the difference from step 6, error should be really small(< 0.5dbm) since FIR filter is built with IFF calfactors.
    
    Sites allSites = ActiveSites;
    if(!measureAllSites && !isExhaustiveTests) //Measure for only 1 Site if not Exhaustive 
    {
        RunTime.SetActiveSites(*ActiveSites.Begin());
    }  

    for (SiteIter sitr(ActiveSites.Begin()); !sitr.End(); ++sitr)
    {
        SITE currSite(*sitr);
        RunTime.SetActiveSites(currSite);
        VERBOSE(RF.DefineSetup("FIR_hut_setup", pinA, RF_SOURCE_CW));
        VERBOSE(RF.DefineSetup("FIR_hut_setup", pina, RF_MEASURE));
        VERBOSE(RF.ResolveSetup("FIR_hut_setup"));
        VERBOSE(RF.SelectSetup("FIR_hut_setup"));
        
        if (!isSim())
            VERBOSE(RF.ConnectAutoCalLoadBoard(pinA, pina, RF_AUTOCAL_THRU));
        VERBOSE(RF.SetTimeout(1));
        VERBOSE(RF.SelectSetup("FIR_hut_setup"));
        double src_level, rf_freq, digSampleRate, digNumSamples, digNumAverages, msrLevel, lo_offset, diplexer_freq, rf_filter_freq, msb_filter_freq;
        double startfreq, stopfreq, stepfreq, error;
        RF_FILTER_TYPE portFilterType;
        
        for (int filter_index : filtercombos) 
        {
            std::ostringstream title;
            title << "Filter Combo: " << filter_index << endl;   
            subTestHeader(title.str().c_str());
        
            if(filter_index == 7)
            {
              src_level = -5;
              rf_freq = 600e6;
              digSampleRate = 2.4576e9;
              digNumSamples = 24576;
              digNumAverages = 10;
              msrLevel = -5;
              lo_offset = 135.0e6;
              diplexer_freq = 200e6;
              rf_filter_freq = 200e6;
              msb_filter_freq = 900e6;
              startfreq = 36e6;
              stopfreq = 190e6;
              stepfreq = 1e6;
              portFilterType = RF_FILTER_LOW_PASS;
              error = 0.8;
            } 
            else if(filter_index == 9)
            {
              src_level = -5;
              rf_freq = 3e9;
              digSampleRate = 2.304e9;
              digNumSamples = 48000;
              digNumAverages = 1;
              msrLevel = -5;
              lo_offset = 288.0e6;
              diplexer_freq = 400e6;
              rf_filter_freq = 1e9;
              msb_filter_freq = 900e6;
              startfreq = 36e6;
              stopfreq = 380e6;
              stepfreq = 2.016e6;
              portFilterType = RF_FILTER_LOW_PASS;
              error = 0.5;
            } 
            else if (filter_index == 10)
            {
              src_level = -5;
              rf_freq = 3e9;
              digSampleRate = 2.4576e9;
              digNumSamples = 245760;
              digNumAverages = 1;
              msrLevel = -5;
              lo_offset = 570.0e6;
              diplexer_freq = 800e6;
              rf_filter_freq = 1e9;
              msb_filter_freq = 900e6;
              startfreq = 50e6;  
              stopfreq = 850e6;  
              stepfreq = 4.0e6;
              portFilterType = RF_FILTER_LOW_PASS;
              error = 0.5;
            }
            else if (filter_index == 13)
            {
              src_level = -5;
              rf_freq = 5.8e9;
              digSampleRate = 2.4576e9;
              digNumSamples = 245760;
              digNumAverages = 1;
              msrLevel = -5;
              lo_offset = 1.8432e9;
              diplexer_freq = 3200e6;
              rf_filter_freq = 1e9;
              msb_filter_freq = 2400e6;
              startfreq = 1.4e9;  
              stopfreq = 2.4e9;  
              stepfreq = 20.0e6;
              portFilterType = RF_FILTER_HIGH_PASS;
              error = 0.8;
            }
    
            int num_freqs = (stopfreq-startfreq)/stepfreq + 1;
            int freqindex;
            FloatM1D result_array(num_freqs);
            
            for(int tdc_enable = 0; tdc_enable < num_loops; tdc_enable++) 
            {
                     
                VERBOSE(RF.SetSource(pinA, src_level, rf_freq));
                VERBOSE(RF.SetDigitizer(pina, digSampleRate, UTL_VOID, digNumSamples, DSP_FILTER_LOW_PASS, msb_filter_freq, RFPrecisionS(RF_HIGH_PRECISION), digNumAverages, RFAverageModeS(RF_AVERAGE_UTP), UnsignedS(1), BoolS(false), BoolS(false), BoolS(false)));
                VERBOSE(RF.SetMeasureUser(pina, RF_SCALAR, msrLevel, rf_freq, lo_offset, portFilterType, rf_filter_freq, diplexer_freq));
    
                freqindex = 0;
                if(tdc_enable) {
                  VERBOSE(RF.EnableTimeDomainCalibration(pina)); 
                }
                VERBOSE(RF.Prepare());
                VERBOSE(RF.SetMeasureLOFrequency(pina, rf_freq, lo_offset));
                TIME.Wait(1e-3);
                VERBOSE(RF.StartMeasure(pina));
                VERBOSE(RF.Wait(pina));
    
                FloatM1D fftArray(digNumSamples / 2 + 1);
                FloatM1D simData(digNumSamples / 2 + 1);
                
                VERBOSE(RF.ReadFrequencyDomain(pina, RF_LOG_DBM, RF_DATA_RAW, fftArray, simData));     
                
                double Nyquist = digSampleRate/2.0;
                double Fourier = digSampleRate/FloatS((double)digNumSamples);
                double aliasfreq;
                int NyquistBand =  ((int)(fabs(lo_offset)/Nyquist));
                if((NyquistBand % 2) == 0)
                  aliasfreq = fabs(lo_offset)-(((double)NyquistBand)*Nyquist);
                else
                  aliasfreq = ( ((double)NyquistBand +1)*Nyquist)-fabs(lo_offset);
    
                IntS binNum = (MATH.Round(FloatS(aliasfreq/Fourier)));
                
                FloatM refValue = fftArray[binNum];
                
                if (verboseLevel() >= 3)
                  cout << endl << "Reference Value (" << lo_offset / 1e6 << "MHz IF): " << refValue << " dBm" << endl;
    
                //loop through some if freqs and make sure the measured value is close to the center if freq reference value
                for (double ifFreq = startfreq; ifFreq < stopfreq; ifFreq += stepfreq)
                {                    
                    subTestHeader("IF Freq: %fMHz", ifFreq / 1e6);
                    FloatM calfactor;
                    RF.ReadCalFactorsIF(pina, (FloatM)ifFreq, calfactor);
                    //change only the IF frequency, everything else is the same
                    VERBOSE(RF.SetMeasureLOFrequency(pina, rf_freq, ifFreq));
                    TIME.Wait(1e-3);
                    VERBOSE(RF.StartMeasure(pina));   
                    VERBOSE(RF.Wait(pina));
    
                    //since we read data as RAW, there is no calfactors applied, only the hardware FIR response
                    VERBOSE(RF.ReadFrequencyDomain(pina, RF_LOG_DBM, RF_DATA_RAW, fftArray, simData));
                          
                    //calculate the right bin for that IF freq
                    Nyquist = digSampleRate/2.0;
                    Fourier = digSampleRate/FloatS((double)digNumSamples);
                    int NyquistBand =  ((int)(fabs(ifFreq)/Nyquist));
                    if((NyquistBand % 2) == 0)
                        aliasfreq = fabs(ifFreq)-(((double)NyquistBand)*Nyquist);
                    else
                        aliasfreq = ( ((double)NyquistBand +1)*Nyquist)-fabs(ifFreq);
                        
                    IntS binNum = (MATH.Round(FloatS(aliasfreq/Fourier)));
    
                    FloatM testVal = fftArray[binNum];
    
//                    if (verboseLevel() >= 3)
//                        cout << "----" << endl << "Measured value for IF " << ifFreq/1e6 << "Mhz: " << testVal << " dBm" << endl;
                        
                    //Compare the difference between the ref measurement and the measurement with one of the other IFs, should be
                    //a small number given the FIR filter is being applied
                    FloatM result(0.0);
                    double resultDbl, delta;
                    if(!tdc_enable) //First loop
                    {
                      result = testVal - refValue;   
                      resultDbl = result[currSite];
                      result_array[currSite][freqindex] = resultDbl;
                      freqindex++;
                      continue; // Only saves result, no dlog.
                    }
                    else {  //Second loop     
                      result = testVal - refValue;
                      resultDbl = result[currSite];
                      delta = resultDbl - result_array[currSite][freqindex];
                      freqindex++;
                    }
//                    if (verboseLevel() >= 3)
//                    {
//                        cout << "Measured Value for IF minus reference: " << result << " dBm" << endl;
//                        cout << "Measured Value for difference between time domain correction on and off: " << delta << " dBm" << endl;
//                    }
    
                    //need pin to be PinML for VERBOSE_CHECK_CLOSE to work for some reason
                    PinML pinMeasure = pina;
                    VERBOSE_CHECK_CLOSE(pinMeasure, calfactor[currSite], delta, error);
                }
                if(tdc_enable) 
                { //clean up by disabling FIR filter and restoring all sites
                  RF.DisableTimeDomainCalibration(pina);
                }
                VERBOSE(RF.SetSource(pinA, -119.0, rf_freq));
            }//tdc_enable
        }//filterIndex
    }//SiteIter
    RunTime.SetActiveSites(allSites);
    RF.Terminate(pinA);
    RF.DeleteSetup("FIR_hut_setup");
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MeasureEnvelope
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Test_MeasureEnvelope)
{
    PrintTestName();

// TODO following APIs are not tested yet
// void SetMeasureEnvelopePower(cPinML, cUS Window, cUS Hold, cUS Ratio);
// void ReadEnvelopePower(cPinM, FM Data, cFM SimData)
// void ReadEnvelopePower(cPinML, FM1D Data, cFM1D SimData)
// void SetEnvelopeTriggerLevel(cPinML, c FM ThresholdLevelInDbm, c FS EnvelopeFilterParam, cDSPTriggerEventS Event, c BS FilterTypeFrequency)
// void ConnectTrigger(cPinML, cDSPTriggerTypeS TriggerType, cDSPTriggerEventS TriggerEvent)
// void DisconnectTrigger
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MeasureMiscellaneous
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace {
    constexpr double deltaMeasureMisc(2.5);
    struct TestMeasureMiscellaneous : public TestMeasureComplete {
        FloatM loLevelOffset; // in dBm

        TestMeasureMiscellaneous(double band, RFPrecisionS const &precision, unsigned avgs, RFAverageModeS const &avgMode,
                                 bool lowSampling, double carrier, double loOffset, double rate, unsigned decimationRatio,
                                 double dspFilter, unsigned samples, RFPerformanceS const &performance, RFSyncModeS const &syncMode,
                                 FloatM const &diplexer, double filter, bool syncDDC = false, bool utpSync = false, bool fir = false) :
            TestMeasureComplete(band, precision, avgs, avgMode, lowSampling, carrier, loOffset, rate, decimationRatio,
                                dspFilter, samples, performance, syncMode, diplexer, filter, syncDDC, utpSync, fir),
            loLevelOffset(6.0) {
            for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) {
                SITE const site(*str);
                if (site % 2)
                    loLevelOffset[site] *= -1.0;
            }
        }
        virtual ~TestMeasureMiscellaneous() {}
        
        static void runTestMeasure_Miscellaneous(TestPinPairList const &testPinPairs, TestMeasureList const &tests) {
          IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
          StringS const setupName("SetupTest");

          Sites allSites(ActiveSites);
          Sites testSites(ActiveSites);
          if(!measureAllSites && !isExhaustiveTests) //Measure for only 1 Site
          {
            testSites = {SITE_1};
          }
              
          
          unsigned pdx(1);
          unsigned const testPinPairsLen(testPinPairs.size());
          unsigned const testLen(tests.size());
          for (auto const &testPinPair : testPinPairs) {
              std::ostringstream stm;
              PinM const &pinSrc(testPinPair.pinSrc);
              PinM const &pinMsr(testPinPair.pinMsr);
              stm << "Test Pin pair " << (pdx++) << " of " << testPinPairsLen << ":  ";
              testPinPair.print(stm);
              subTestHeader(stm.str().c_str());

              // setup
              VERBOSE(RF.DefineSetup(setupName, pinSrc, RF_SOURCE_CW, RF_GEN_SPLIT));
              VERBOSE(RF.DefineSetup(setupName, pinMsr, RF_MEASURE));
              VERBOSE(RF.ResolveSetup(setupName));
              if (verboseLevel() >= 5)
                  UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();
              VERBOSE(RF.SelectSetup(setupName));

              // source
              VERBOSE(RF.SetSource(testPinPair.pinSrc, testPinPair.levelSrc, testPinPair.fundamental * testPinPair.harmonic));
              unsigned tdx(1);
              for (auto const &test : tests) {
                  TestMeasureMiscellaneous *testm(dynamic_cast<TestMeasureMiscellaneous *>(test));
                  std::ostringstream stm;
                  stm << "  Subtest " << (tdx++) << " of " << testLen << ":  ";
                  test->print(stm);
                  subTestHeader(stm.str().c_str());

                  subTestHeader("   SetMeasureLevelOffset");
// v      oid SetMeasureLevelOffset(cPinML, cFM   Level);
// v      oid SetMeasureLevelOffset(cPinML, cFM1D Level);
                  VERBOSE(RF.SetMeasureLevelOffset(pinMsr, testm->loLevelOffset));
                  test->setupMeasure(testPinPair);
                  VERBOSE(RF.Prepare());

                  for (SiteIter str(testSites.Begin()); !str.End(); ++str) {
                      SITE const site(*str);
                      std::ostringstream stm;
                      stm << "    site " << site << " :  Src," << std::setw(13) << std::left << pinSrc.GetChannelName(site) << ", Msr," << std::setw(13) << pinMsr.GetChannelName(site) << std::right;
                      subTestHeader(stm.str().c_str());

                      RunTime.SetActiveSites(site);

                      if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pinSrc, pinMsr, testPinPair.connection));
                      if (!isSim()) TIME.Wait(ALBConnectDelay);
                      // capture (StartMeasure() waits for all system delays)
                      VERBOSE(RF.StartMeasure(pinMsr));
                      VERBOSE_CHECK_EQUAL(pinMsr, false, RF.Wait(pinMsr));

                      // TODO could code below be out of site loop (port per site are per module so should be no interaction)?
                      BoolM1D overangeM1D;
                      VERBOSE(RF.ReadDigitizerOverrangeFlag(pinMsr, overangeM1D, UTL_VOID));
                      VERBOSE_CHECK_EQUAL(pinMsr, false, overangeM1D);

                      test->checkMeasureResults(testPinPair, site, deltaMeasureMisc);
                      BREAKPOINT("AfterTest", stm.str().c_str(), 1);
                  }
                  RunTime.SetActiveSites(allSites);
                  VERBOSE(RF.SetMeasureLevelOffset(pinMsr, 0.0));

                  subTestHeader("   SetMeasureLOFrequency");
// v      oid SetMeasureLOFrequency(cPinML, cFM   Frequency, cFM   Offset);
// v      oid SetMeasureLOFrequency(cPinML, cFM1D Frequency, cFM1D Offset);
                  double const loFreqOffset(10.0 / testm->samples / testm->rate);
                  VERBOSE(RF.SetMeasureLOFrequency(pinMsr, testPinPair.fundamental - loFreqOffset, loFreqOffset));
                  test->setupMeasure(testPinPair);
                  VERBOSE(RF.Prepare());

                  for (SiteIter str(testSites.Begin()); !str.End(); ++str) {
                      SITE const site(*str);
                      std::ostringstream stm;
                      stm << "    site " << site << " :  Src," << std::setw(13) << std::left << pinSrc.GetChannelName(site) << ", Msr," << std::setw(13) << pinMsr.GetChannelName(site) << std::right;
                      subTestHeader(stm.str().c_str());

                      RunTime.SetActiveSites(site);

                      if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pinSrc, pinMsr, testPinPair.connection));
                      if (!isSim()) TIME.Wait(ALBConnectDelay);

                      // capture (StartMeasure() waits for all system delays)
                      VERBOSE(RF.StartMeasure(pinMsr));
                      VERBOSE_CHECK_EQUAL(pinMsr, false, RF.Wait(pinMsr));

                      // TODO could code below be out of site loop (port per site are per module so should be no interaction)?
                      BoolM1D overangeM1D;
                      VERBOSE(RF.ReadDigitizerOverrangeFlag(pinMsr, overangeM1D, UTL_VOID));
                      VERBOSE_CHECK_EQUAL(pinMsr, false, overangeM1D);

                      test->checkMeasureResults(testPinPair, site, deltaMeasureMisc);
                      BREAKPOINT("AfterTest", stm.str().c_str(), 1);
                  }
                  RunTime.SetActiveSites(testSites);
                  VERBOSE(RF.SetMeasureLOFrequency(pinMsr, testPinPair.fundamental, 0.0));

                  subTestHeader("   SetTimeout Wait complete");
// v      oid SetTimeout(cFloatS Timeout)
// B      M Wait(cPinM)
// B      M1D Wait(cPinML)
                  test->setupMeasure(testPinPair);
                  VERBOSE(RF.Prepare());

                  FloatS timeoutS;
                  VERBOSE(timeoutS = RF.GetTimeout());
                  VERBOSE(RF.SetTimeout(timeoutS * 2.0));
                  for (SiteIter str(testSites.Begin()); !str.End(); ++str) {
                      SITE const site(*str);
                      std::ostringstream stm;
                      stm << "    site " << site << " :  Src," << std::setw(13) << std::left << pinSrc.GetChannelName(site) << ", Msr," << std::setw(13) << pinMsr.GetChannelName(site) << std::right;
                      subTestHeader(stm.str().c_str());

                      RunTime.SetActiveSites(site);

                      if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pinSrc, pinMsr, testPinPair.connection));
                      if (!isSim()) TIME.Wait(ALBConnectDelay);

                      // capture (StartMeasure() waits for all system delays)
                      VERBOSE(RF.StartMeasure(pinMsr));
                      VERBOSE_CHECK_EQUAL(pinMsr, false, RF.Wait(pinMsr));

                      BREAKPOINT("AfterTest", stm.str().c_str(), 1);
                  }
                  RunTime.SetActiveSites(testSites);
                  VERBOSE(RF.SetTimeout(timeoutS));

                  subTestHeader("   ReadDigitizerOverrangeFlag");
// v      oid ReadDigitizerOverrangeFlag(cPinM, BM Data, cBM SimData)
// v      oid ReadDigitizerOverrangeFlag(cPinML, BM1D Data, cBM1D SimData)
                  //test->setupMeasure(testPinPair);
                  // Set measure level to source level - 13dB.  Was not reliably overranging for ~10dB difference.
                  VERBOSE(RF.SetMeasure(pinMsr, testPinPair.measMode, testPinPair.levelSrc - 13.0, testPinPair.fundamental, testm->band, testm->avgs, testm->avgMode, testm->syncMode, testm->syncDDC, testm->utpSync)); // v1
                  VERBOSE(RF.Prepare());

                  for (SiteIter str(testSites.Begin()); !str.End(); ++str) {
                      SITE const site(*str);
                      std::ostringstream stm;
                      stm << "    site " << site << " :  Src," << std::setw(13) << std::left << pinSrc.GetChannelName(site) << ", Msr," << std::setw(13) << pinMsr.GetChannelName(site) << std::right;
                      subTestHeader(stm.str().c_str());

                      RunTime.SetActiveSites(site);

                      if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pinSrc, pinMsr, testPinPair.connection));
                      if (!isSim()) TIME.Wait(ALBConnectDelay);

                      // capture (StartMeasure() waits for all system delays)
                      VERBOSE(RF.StartMeasure(pinMsr));
                      VERBOSE_CHECK_EQUAL(pinMsr, false, RF.Wait(pinMsr));

                      // Could code below be out of site loop (port per site are per module so should be no interaction)?
                      // No.  ALB only has one THRU --> only one site can be active at a time.
                      BoolM1D overangeM1D;
                      VERBOSE(RF.ReadDigitizerOverrangeFlag(pinMsr, overangeM1D, UTL_VOID));
                      FloatM maxTimeDomain;
                      if (!isSim() != overangeM1D)
                      {
                          // Detector readings in "diagram" tool not considered accurate - 
                          // look for full-scale readings in time domain data (>=1) for
                          // whether digitizer should be overranged or not.
                          FloatM1D timedomain;
                          RF.ReadTimeDomain(pinMsr, RF_DATA_RAW, timedomain, UTL_VOID);
                          maxTimeDomain = MATH.Max(timedomain);
                          cout << "Max time domain sample = " << maxTimeDomain << " (< 1 --> genuinely not overranged)" << endl;
                      }
                      VERBOSE_CHECK_EQUAL(pinMsr, !isSim(), overangeM1D);
                      BREAKPOINT("AfterTest", stm.str().c_str(), 1);
                  }
                  RunTime.SetActiveSites(testSites);
                  VERBOSE(RF.SetTimeout(timeoutS));
              }
              RunTime.SetActiveSites(allSites);
              VERBOSE(RF.DeleteSetup(setupName));
          }
        }

        void checkMeasureResults(TestPinPair const &testPinPair, SITE site) {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

            PinM const &pinSrc(testPinPair.pinSrc);
            PinM const &pinMsr(testPinPair.pinMsr);

            if (0.0 == RF.GetMeasureLevelOffset(pinMsr)) { // check for LOFrequency test
                TestMeasure::checkMeasureResults(testPinPair, site, deltaMeasureMisc);
                return;
            }
            // else check for LevelOffset test

            // loadboard calfactor
            FloatM1D cf;
            VERBOSE(RF.ReadAutoCalLoadBoardFactors(pinSrc, pinMsr, testPinPair.connection, FloatM(testPinPair.fundamental * testPinPair.harmonic), cf, cfSim));
            FloatM target_td((isSim()) ? 0.0 : testPinPair.levelSrc);
            if (isSim() || RF_INCIDENT != testPinPair.measMode) // no calfactors for incident with 50Ohm termination
                target_td += MATH.Log(cf[2] * cf[2] + cf[3] * cf[3] + 1e-21) * 10.0;
            FloatM target_fd(target_td - ((isAsync() && !isSim()) ? 1.76 : 0.0));
            FloatM target_tdOffseted(target_td - loLevelOffset);
            FloatM target_fdOffseted(target_fd - loLevelOffset);

            // power
            FloatM power;
            VERBOSE(RF.ReadPower(pinMsr, power, UTL_VOID));
            VERBOSE_CHECK_CLOSE(pinMsr, target_tdOffseted, power, deltaMeasureMisc);

            // envelopePower
            FloatM envelopePower;
            VERBOSE(RF.ReadEnvelopePower(pinMsr, envelopePower, UTL_VOID));
            VERBOSE_CHECK_CLOSE(pinMsr, target_tdOffseted, envelopePower, deltaMeasureMisc);

            // power user
            FloatS const if_frequency(RF.GetMeasureIFFrequency(pinMsr)[site]);
            FloatM powerUser;
            VERBOSE(RF.ReadPowerUser(pinMsr, if_frequency, powerUser, UTL_VOID));
            VERBOSE_CHECK_CLOSE(pinMsr, (isSim()) ? target_fd : target_fdOffseted, powerUser, deltaMeasureMisc);

            // calfactors
            FloatM rfc, rfg, ifg;
            VERBOSE(RF.ReadCalFactorsRF(pinMsr, rfc));
            VERBOSE(rfg = RF.GetMeasureRFGain(pinMsr));
            VERBOSE(ifg = RF.GetMeasureIFGain(pinMsr));
            VERBOSE_CHECK_CLOSE(pinMsr, rfc, - rfg - ifg, 1e-3);

            // time domain raw
            FloatM1D tr;
            VERBOSE(RF.ReadTimeDomain(pinMsr, RF_DATA_RAW, tr, UTL_VOID));
            UnsignedS bin = RF.GetMeasureBin(pinMsr)[site];
            FloatM ptr = (isDdc() ? MATH.ComplexPowerFFT(tr)[bin] : MATH.PowerFFT(tr)[bin]);
            ptr = MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfg - ifg;
            VERBOSE_CHECK_CLOSE(pinMsr, target_td, ptr, deltaMeasureMisc);

            // time domain calibrated
            FloatM1D tc;
            VERBOSE(RF.ReadTimeDomain(pinMsr, RF_DATA_CALIBRATED, tc, UTL_VOID));
            FloatM ptc = (isDdc() ? MATH.ComplexPowerFFT(tc)[bin] : MATH.PowerFFT(tc)[bin]);
            ptc = MATH.Log(10.0 * ptc + 1e-21) * 10.0;
            VERBOSE_CHECK_CLOSE(pinMsr, (isSim()) ? target_td : target_tdOffseted, ptc, deltaMeasureMisc);

            if (isUtp() && !isDdc()) {
                // fft raw
                FloatM1D ffr;
                VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_FFT, RF_DATA_RAW, ffr, UTL_VOID));
                FloatM pffr = MATH.Log(10.0 * (ffr[bin*2]*ffr[bin*2] + ffr[bin*2+1]*ffr[bin*2+1]) + 1e-21) * 10.0 - rfg - ifg;
                VERBOSE_CHECK_CLOSE(pinMsr, target_fd, pffr, deltaMeasureMisc);

                // fft calibrated
                FloatM1D ffc;
                VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_FFT, RF_DATA_CALIBRATED, ffc, UTL_VOID));
                FloatM pffc = MATH.Log(10.0 * (ffc[bin*2]*ffc[bin*2] + ffc[bin*2+1]*ffc[bin*2+1]) + 1e-21) * 10.0;
                VERBOSE_CHECK_CLOSE(pinMsr, (isSim()) ? target_fd : target_fdOffseted, pffc, deltaMeasureMisc);
            }

            // power fft raw
            FloatM1D fpr;
            VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_POWER_FFT, RF_DATA_RAW, fpr, UTL_VOID));
            FloatM pfpr = MATH.Log(10.0 * fpr[bin] + 1e-21) * 10.0 - rfg - ifg;
            VERBOSE_CHECK_CLOSE(pinMsr, target_fd, pfpr, deltaMeasureMisc);

            // power fft calibrated
            FloatM1D fpc;
            VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_POWER_FFT, RF_DATA_CALIBRATED, fpc, UTL_VOID));
            FloatM pfpc = MATH.Log(10.0 * fpc[bin] + 1e-21) * 10.0;
            VERBOSE_CHECK_CLOSE(pinMsr, (isSim()) ? target_fd : target_fdOffseted, pfpc, deltaMeasureMisc);

            // log dBm fft raw
            FloatM1D fmr;
            VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_LOG_DBM, RF_DATA_RAW, fmr, UTL_VOID));
            VERBOSE_CHECK_CLOSE(pinMsr, target_fd, fmr[bin] - rfg - ifg, deltaMeasureMisc);

            // log dBm fft calibrated
            FloatM1D fmc;
            VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_LOG_DBM, RF_DATA_CALIBRATED, fmc, UTL_VOID));
            VERBOSE_CHECK_CLOSE(pinMsr, (isSim()) ? target_fd : target_fdOffseted, fmc[bin], deltaMeasureMisc);

            // log dBc fft raw
            FloatM1D fcr;
            VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_LOG_DBC, RF_DATA_RAW, fcr, UTL_VOID));
            VERBOSE_CHECK_CLOSE(pinMsr, 0.0, fcr[bin], 0.0);

            // log dBc fft calibrated
            FloatM1D fcc;
            VERBOSE(RF.ReadFrequencyDomain(pinMsr, RF_LOG_DBC, RF_DATA_CALIBRATED, fcc, UTL_VOID));
            VERBOSE_CHECK_CLOSE(pinMsr, 0.0, fcc[bin], 0.0);
        }
    };

    // global TestMeasureList (dynamic objects) to avoid memory leaks
     TestMeasureList const testMeasureMiscellaneous_DigHB = {
        // Filter Combo 8
        //                            exp
        //                            band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureMiscellaneous(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 6.0000e6,   1,  300e6,    32, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 1: 0Hz utp (user)
     };
     
     TestMeasureList const testMeasureMiscellaneous_WDSP = {
        // Filter Combo 8
        //                            exp
        //                            band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureMiscellaneous(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false, 288.0000e6, 288.0000e6, 6.0000e6,   1,  0.0 ,   128, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 400e6, 1e9), // 1: 0Hz utp (user)
     };
     TestMeasureList const testMeasureMiscellaneous_WDSP_FC17 = {
        // Filter Combo 17
        //                            exp
        //                            band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureMiscellaneous(  0.0, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,      4.8e6,      4.8e6,  2.400e6,   1,  0.0 ,  3008, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 5e7), // 1: 0Hz utp (user)
     };
     TestMeasureList const testMeasureMiscellaneous_WDSP_FC1 = {
        // Filter Combo 1
        //                            exp
        //                            band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureMiscellaneous(  1e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,    900.0e3,    900.0e3,  0.300e6,   1,  0.0 ,   304, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS ,   7e6, 1e6), // 1: 0Hz utp (user)
     };
     TestMeasureList const testMeasureMiscellaneous_WDSP_FC10 = {
        // Filter Combo 10
        //                            exp
        //                            band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureMiscellaneous(  10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,   570.0e6,   570.0e6,   9.600e6,   1,  0.0 ,   960, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 800e6, 1e9), // 1: 0Hz utp (user)
     };
     TestMeasureList const testMeasureMiscellaneous_WDSP_FC13 = {
        // Filter Combo 13
        //                            exp
        //                            band  precision         avg  avgMode     lowSampling  carrier     loOffset    rate    decim dspFilt sample  performance                    syncMode                  diplxr  flt
        new TestMeasureMiscellaneous(  10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,  1843.2e6,  1843.2e6,  1.2288e9,   2,  0.0, 122880, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 3.2e9, 1e9), // 1: 0Hz utp (user)
     };
     TestMeasureList const testMeasureMiscellaneous_WDSP_FC7 = {
        // Filter Combo 7
        //                            exp
        //                            band  precision         avg  avgMode     lowSampling  carrier loOffset rate   decim dspFilt sample  performance                    syncMode                   diplxr flt
        new TestMeasureMiscellaneous( 10e3, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP  , false,  135e6,  135e6,  9.600e6,   1,  0.0,     960, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS , 200e6, 200e6), 
     };
}

TEST(Test_MeasureMiscellaneous)
{
    PrintTestName();

    // ab ok only if 2 digHBs (1 per brick), separate a & b for 1 digHB (shared by both bricks)
    // vary level to test different gain paths and dsa values
    // vary frequency to test different discriminator filters
    // warning: RF_INCIDENT: pinSrc = pinMsr and RF_AUTOCAL_50OHM   ; other: pinPairs [aA] and RF_AUTOCAL_THRU
    // fill in tables with input from tables in REDDRAGON_DATA::GetMeasurePath()
    TestPinPairList testPinPairs = {
      // NOTE: lvlMsr not used in this test.
      // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
        { pinA,  pina,    10,    14,  4e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 1:   5      3.2GHz
//        { pina,  pinA,     8,     8,2.2e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 2:   4      1.6GHz
//        { pinB,  pinb,   -10,   -10,  5e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 3:   2      3.2GHz
//        { pinC,  pinc,   -31,   -31,  7e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 4:   1      5GHz
//        { pinD,  pind,   -31,   -31,  1e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 5:   1      BYPASS

    };
    
    TestPinPairList testPinPairsFC17 = {
        { pinD,  pind,   -10,   -10,  1e8,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 5:   1      BYPASS
    };
    
    TestPinPairList testPinPairsFC1 = {
        { pinD,  pind,   -10,   -10,  1e8,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 5:   1      BYPASS
    };
    TestPinPairList testPinPairsFC10 = {
        { pinD,  pind,   -10,   -10,  2e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 5:   1      BYPASS
    };
    TestPinPairList testPinPairsFC13 = {
        { pinD,  pind,   -10,   -10,  5e9,   1, RF_SCALAR,    RF_AUTOCAL_THRU  }, // 5:   1      BYPASS
    };
    TestPinPairList testPinPairsFC7 = {
        { pinD,  pind,   -10,   -10,  600e6, 1, RF_SCALAR,    RF_AUTOCAL_THRU  }, 
    };
        
    TestMeasureList tests((isWDSP) ? testMeasureMiscellaneous_WDSP : testMeasureMiscellaneous_DigHB);
    TestMeasureList testsFC17(testMeasureMiscellaneous_WDSP_FC17);
    TestMeasureList testsFC1(testMeasureMiscellaneous_WDSP_FC1);
    TestMeasureList testsFC10(testMeasureMiscellaneous_WDSP_FC10);
    TestMeasureList testsFC13(testMeasureMiscellaneous_WDSP_FC13);
    TestMeasureList testsFC7(testMeasureMiscellaneous_WDSP_FC7);
    subTestHeader("TestMeasure_Miscellaneous FilterCombo9");
    TestMeasureMiscellaneous::runTestMeasure_Miscellaneous(testPinPairs, tests);
    subTestHeader("TestMeasure_Miscellaneous FilterCombo17");
    TestMeasureMiscellaneous::runTestMeasure_Miscellaneous(testPinPairsFC17, testsFC17);
    subTestHeader("TestMeasure_Miscellaneous FilterCombo10");
    TestMeasureMiscellaneous::runTestMeasure_Miscellaneous(testPinPairsFC10, testsFC10);
    subTestHeader("TestMeasure_Miscellaneous FilterCombo13");
    TestMeasureMiscellaneous::runTestMeasure_Miscellaneous(testPinPairsFC13, testsFC13);
    subTestHeader("TestMeasure_Miscellaneous FilterCombo7");
    TestMeasureMiscellaneous::runTestMeasure_Miscellaneous(testPinPairsFC7, testsFC7);    
}

//--------------------------------------------------------------------------------------------------
//  Test to make sure negative values passed in carrier, IF and/or LO Frequency when using DDC work as intended
//--------------------------------------------------------------------------------------------------
TEST(Test_Measure_Negative_DDC)
{
    PrintTestName();
    
    if (numGens < 2) {
        std::cout << "The test is skipping as there is only one generator available" << std::endl;
        return;
    }
    
    struct TEST
    {
        double sample_rate;
        double carrier;
        RF_FREQUENCY_TYPE type;
        double frequency;
        short highPowerBin;
        short lowPowerBin;  
        string title;
    } ;
    typedef std::list<TEST> TestList;
    TestList const test_WDSP = 
    {
    //   sample rate  carrier   type           frequency highBin  lowBin  test info
        {   100e6,    300e6,   RF_IF_FREQUENCY,       0,  10000,   9700,  " 300MHz Car,     0MHz IF,    100MHz Fs"},
        {   100e6,    300e6,   RF_LO_FREQUENCY,   300e6,  10000,   9700,  " 300MHz Car,   300MHz LO,    100MHz Fs"},
        {   100e6,   -300e6,   RF_IF_FREQUENCY,       0,  10000,  10300,  "-300MHz Car,     0MHz IF,    100MHz Fs"},
        {   100e6,   -300e6,   RF_LO_FREQUENCY,   300e6,  10000,  10300,  "-300MHz Car,   300MHz LO,    100MHz Fs"},
        {   100e6,   -300e6,   RF_LO_FREQUENCY,  -300e6,  10000,   9700,  "-300MHz Car,  -300MHz LO,    100MHz Fs"},
        {   100e6,    300e6,   RF_LO_FREQUENCY,  -300e6,  10000,  10300,  " 300MHz Car,  -300MHz LO,    100MHz Fs"},
        { 31.25e6,    300e6,   RF_IF_FREQUENCY,       0,  10000,   9040,  " 300MHz Car,     0MHz IF,  31.25MHz Fs"},
        { 31.25e6,    300e6,   RF_LO_FREQUENCY,   300e6,  10000,   9040,  " 300MHz Car,   300MHz LO,  31.25MHz Fs"},
        { 31.25e6,    300e6,   RF_LO_FREQUENCY,  -300e6,  10000,  10960,  " 300MHz Car,  -300MHz LO,  31.25MHz Fs"},
//        { 31.25e6,     50e6,   RF_IF_FREQUENCY,       0,  10000,   9040,  "  50MHz Car,     0MHz IF,  31.25MHz Fs"}, // currently failed
//        {   100e6,    100e6,   RF_IF_FREQUENCY,       0,  10000,  10300,  " 100MHz Car,     0MHz IF,    100MHz Fs"}, // currently failed
//        {   100e6,    100e6,   RF_LO_FREQUENCY,   100e6,  10000,  10300,  " 100MHz Car,   100MHz LO,    100MHz Fs"}, // currently failed
        { 31.25e6,   -300e6,   RF_LO_FREQUENCY,  -300e6,  10000,   9040,  "-300MHz Car, -300 MHz LO,  31.25MHz Fs"},  
            
            //non zero IFs
        {   100e6,    300e6,   RF_IF_FREQUENCY,   15e6,   13000,  12700,  " 300MHz Car,    15MHz IF,    100MHz Fs"},
        {   100e6,   -300e6,   RF_IF_FREQUENCY,   15e6,    7000,   7300,  "-300MHz Car,    15MHz IF,    100MHz Fs"},
        {   100e6,    300e6,   RF_IF_FREQUENCY,  -15e6,    7000,   6700,  " 300MHz Car,   -15MHz IF,    100MHz Fs"},
        {   100e6,   -300e6,   RF_IF_FREQUENCY,  -15e6,   13000,  13300,  "-300MHz Car,   -15MHz IF,    100MHz Fs"},       
        {   100e6,    300e6,   RF_LO_FREQUENCY,   285e6,  13000,  12700,  " 300MHz Car,   285MHz LO,    100MHz Fs"},
        {   100e6,   -300e6,   RF_LO_FREQUENCY,   285e6,   7000,   7300,  "-300MHz Car,   285MHz LO,    100MHz Fs"},
        {   100e6,    300e6,   RF_LO_FREQUENCY,  -285e6,   7000,   7300,  " 300MHz Car,  -285MHz LO,    100MHz Fs"},
        {   100e6,   -300e6,   RF_LO_FREQUENCY,  -285e6,  13000,  12700,  "-300MHz Car,  -285MHz LO,    100MHz Fs"},
//        { 31.25e6,     50e6,   RF_IF_FREQUENCY,   1.5e6,  10960,  10000,  "  50MHz Car,   1.5MHz IF,  31.25MHz Fs"}, // currently failed
//        { 31.25e6,    -50e6,   RF_IF_FREQUENCY,   1.5e6,   9040,  10000,  " -50MHz Car,   1.5MHz IF,  31.25MHz Fs"}, // currently failed
//        { 31.25e6,     50e6,   RF_IF_FREQUENCY,  -1.5e6,   9040,   8080,  "  50MHz Car,  -1.5MHz IF,  31.25MHz Fs"}, // currently failed
//        { 31.25e6,    -50e6,   RF_IF_FREQUENCY,  -1.5e6,  10960,  11920,  " -50MHz Car,  -1.5MHz IF,  31.25MHz Fs"}  // currently failed         
    };

    TestList const test_DIGHB = 
    {
    //   sample rate  carrier   type           frequency highBin  lowBin  test info
        {   100e6,    300e6,   RF_IF_FREQUENCY,       0,  10000,   9700,  " 300MHz Car,     0MHz IF,    100MHz Fs"},
        {   100e6,    300e6,   RF_LO_FREQUENCY,   300e6,  10000,   9700,  " 300MHz Car,   300MHz LO,    100MHz Fs"},
        {   100e6,   -300e6,   RF_IF_FREQUENCY,       0,  10000,  10300,  "-300MHz Car,     0MHz IF,    100MHz Fs"},
        {   100e6,   -300e6,   RF_LO_FREQUENCY,   300e6,  10000,  10300,  "-300MHz Car,   300MHz LO,    100MHz Fs"},
        {   100e6,   -300e6,   RF_LO_FREQUENCY,  -300e6,  10000,   9700,  "-300MHz Car,  -300MHz LO,    100MHz Fs"},
        {   100e6,    300e6,   RF_LO_FREQUENCY,  -300e6,  10000,  10300,  " 300MHz Car,  -300MHz LO,    100MHz Fs"},
        { 31.25e6,    300e6,   RF_IF_FREQUENCY,       0,  10000,   9040,  " 300MHz Car,     0MHz IF,  31.25MHz Fs"},
        { 31.25e6,    300e6,   RF_LO_FREQUENCY,   300e6,  10000,   9040,  " 300MHz Car,   300MHz LO,  31.25MHz Fs"},
        { 31.25e6,    300e6,   RF_LO_FREQUENCY,  -300e6,  10000,  10960,  " 300MHz Car,  -300MHz LO,  31.25MHz Fs"},
        { 31.25e6,     50e6,   RF_IF_FREQUENCY,       0,  10000,   9040,  "  50MHz Car,     0MHz IF,  31.25MHz Fs"}, 
        {   100e6,    100e6,   RF_IF_FREQUENCY,       0,  10000,  10300,  " 100MHz Car,     0MHz IF,    100MHz Fs"}, 
        {   100e6,    100e6,   RF_LO_FREQUENCY,   100e6,  10000,  10300,  " 100MHz Car,   100MHz LO,    100MHz Fs"}, 
        { 31.25e6,   -300e6,   RF_LO_FREQUENCY,  -300e6,  10000,   9040,  "-300MHz Car, -300 MHz LO,  31.25MHz Fs"},  
            
            //non zero IFs
        {   100e6,    300e6,   RF_IF_FREQUENCY,   15e6,   13000,  12700,  " 300MHz Car,    15MHz IF,    100MHz Fs"},
        {   100e6,   -300e6,   RF_IF_FREQUENCY,   15e6,    7000,   7300,  "-300MHz Car,    15MHz IF,    100MHz Fs"},
        {   100e6,    300e6,   RF_IF_FREQUENCY,  -15e6,    7000,   6700,  " 300MHz Car,   -15MHz IF,    100MHz Fs"},
        {   100e6,   -300e6,   RF_IF_FREQUENCY,  -15e6,   13000,  13300,  "-300MHz Car,   -15MHz IF,    100MHz Fs"},       
        {   100e6,    300e6,   RF_LO_FREQUENCY,   285e6,  13000,  12700,  " 300MHz Car,   285MHz LO,    100MHz Fs"},
        {   100e6,   -300e6,   RF_LO_FREQUENCY,   285e6,   7000,   7300,  "-300MHz Car,   285MHz LO,    100MHz Fs"},
        {   100e6,    300e6,   RF_LO_FREQUENCY,  -285e6,   7000,   7300,  " 300MHz Car,  -285MHz LO,    100MHz Fs"},
        {   100e6,   -300e6,   RF_LO_FREQUENCY,  -285e6,  13000,  12700,  "-300MHz Car,  -285MHz LO,    100MHz Fs"},
        { 31.25e6,     50e6,   RF_IF_FREQUENCY,   1.5e6,  10960,  10000,  "  50MHz Car,   1.5MHz IF,  31.25MHz Fs"}, 
        { 31.25e6,    -50e6,   RF_IF_FREQUENCY,   1.5e6,   9040,  10000,  " -50MHz Car,   1.5MHz IF,  31.25MHz Fs"}, 
        { 31.25e6,     50e6,   RF_IF_FREQUENCY,  -1.5e6,   9040,   8080,  "  50MHz Car,  -1.5MHz IF,  31.25MHz Fs"}, 
        { 31.25e6,    -50e6,   RF_IF_FREQUENCY,  -1.5e6,  10960,  11920,  " -50MHz Car,  -1.5MHz IF,  31.25MHz Fs"}   
    };
    
    TestList tests = (isWDSP) ? test_WDSP : test_DIGHB;
    
    PinML spin = "pina";
    PinML mpin = "pinA";    
    Sites allSites = ActiveSites;
    
    if(!measureAllSites && !isExhaustiveTests) //Measure for only 1 Site
    {
        RunTime.SetActiveSites(*ActiveSites.Begin());
    }  
    // and looking that the result FFT has values in the specified bins and perform the correct spectral inversion
    for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) 
    {
        RunTime.SetActiveSites(*str);
        SITE const currSite(*str);
        double level1 = 0.0;
        double level2 = -10.0;
        double frequency = 5e9;
        double offset = 1.5e6;
        double samples = 40000;
        double error = 5.0;
    
        //set a simple 2-tone source setup
        if (!isSim()) RF.ConnectAutoCalLoadBoard(spin, mpin, RF_AUTOCAL_THRU);
        RF.DefineSetup("setupNegativeDDC", spin, RF_SOURCE_2TONE);
        RF.DefineSetup("setupNegativeDDC", mpin, RF_MEASURE);
        RF.ResolveSetup("setupNegativeDDC");
        RF.SelectSetup("setupNegativeDDC");
      
        RF.SetSource(spin, level1, frequency, level2, frequency+offset);
    
        // for each configuration above, do an FFT and check that the signals
        // show in the expected bins, both the higher and lower power tones
        for (auto const &test : tests) { 
            subTestHeader(test.title);     
    
            RF.SetDigitizer
            (mpin,                               //pins
            FloatS(test.sample_rate),            //sample rate 
            UnsignedS(samples/2),                //samples
            (isWDSP == true) ? DSPFilterTypeS(DSP_FILTER_BYPASS) : DSPFilterTypeS(DSP_FILTER_BANDPASS), //FilterType 
            (isWDSP == true) ? FloatS(0.0) : FloatS(300e6),                       //Filter Freq 
            RF_HIGH_PRECISION,                   //Precision 
            UnsignedS(1),                        //Averages
            RF_AVERAGE_UTP,                      //AverageMode 
            UnsignedS(1),                        //loops 
            FloatS(test.carrier),                //carrier
            test.type,                           //FrequencyType 
            FloatS(test.frequency),              //Frequency    
            BoolS(false),                        //SyncDDC
            BoolS(false)                         //UTPSync
            );  
            
            RF.SetMeasureUser
            (   mpin,                          //Pins 
                RF_SCALAR,                     //Mode
                3,                             //Max Level
                5e9,                           //Freq
                300e6,                         //Lo Offset Freq
                RF_FILTER_LOW_PASS,            //FilterType
                1e9,                           //Filter Freq
                400e6,                         //Diplexer Freq
                RF_PERFORMANCE_HIGH_LINEARITY, //Performance
                RF_SYNC_MODE_SYNCHRONOUS,      //syncMode
                1                              //harmonic
            );
    
            RF.Prepare(); 
            RF.StartMeasure(mpin);
            FloatM2D data; 
            RF.ReadFrequencyDomain(mpin, RF_LOG_DBM, RF_DATA_CALIBRATED, data, UTL_VOID);   
    
            FloatM1D data0 = data[0];     
            FloatM1D dataShift;     
    
            //FFT Shift
            if(data0.GetSize() >= 0)
            {
                if(data0.GetSize() != dataShift.GetSize())
                dataShift.Resize(data0.GetSize());
    
                VP.PickElements(data0, data0.GetSize()/2, 1, data0.GetSize()-1, dataShift, 0,1, data0.GetSize());
                data.SetValue(0, dataShift);
            }
           
            //check that the specified bins have the sourced signals
            VERBOSE_CHECK_CLOSE(mpin, level1, data[currSite][0][test.highPowerBin], error);
            VERBOSE_CHECK_CLOSE(mpin, level2, data[currSite][0][test.lowPowerBin],  error);
            TIME.Wait(.2);
    
        }
    }
    //restore back the old active sites
    RunTime.SetActiveSites(allSites);
    RF.DeleteSetup("setupNegativeDDC");
}

//--------------------------------------------------------------------------------------------------
//  MeasureExternal: Test Measure when Vaunix is used, measure up to 8GHz
//--------------------------------------------------------------------------------------------------
TEST(Test_MeasureExternal)
{
    PrintTestName();
    
    if (is6GHzGen && !isRD6) {

      //Lowest test range limited to -25dB because of the -15dB offset.
      TestPinPairList testPinPairs = {
        // pinSrc pinMsr lvlSrc lvlMsr fund harm  measureMode   connection               rcvPath discriminator
          { pinA,  pina,    10,    10,  6e9,   1, RF_SCALAR,    RF_AUTOCAL_EXTERNAL_SOURCE  }, // 1:   5      3.2GHz
          { pinA,  pina,    10,    10,  8e9,   1, RF_SCALAR,    RF_AUTOCAL_EXTERNAL_SOURCE  }, // 1:   5      3.2GHz
      };
      TestMeasureList tests((isWDSP) ? testMeasuresStandard_WDSP : testMeasuresStandard_DigHB);
      TestMeasureList testsUser((isWDSP) ? testMeasuresUser_WDSP : testMeasuresUser_DigHB);
      tests.insert(tests.end(), testsUser.begin(), testsUser.end());

      StringS const setupName("SetupTest");
      unsigned const testPinPairsLen(testPinPairs.size());
      unsigned const testLen(tests.size());

      Sites allSites(ActiveSites);

      unsigned pdx(1);
      for (auto const &testPinPair : testPinPairs) {
          std::ostringstream stm;
          PinM const &pinSrc(testPinPair.pinSrc);
          PinM const &pinMsr(testPinPair.pinMsr);
          stm << "Test Pin pair " << (pdx++) << " of " << testPinPairsLen << ":  ";
          testPinPair.print(stm);
          subTestHeader(stm.str().c_str());

          // setup
          VERBOSE(RF.DefineSetup(setupName, pinSrc, RF_SOURCE_CW, RF_GEN_SPLIT));
          VERBOSE(RF.DefineSetup(setupName, pinMsr, RF_MEASURE));
          VERBOSE(RF.ResolveSetup(setupName));
          if (verboseLevel() >= 5)
              UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();
          VERBOSE(RF.SelectSetup(setupName));

          // source
          RF.SetAutoCalLoadBoardExternalSourceOn();
          RF.SetAutoCalLoadBoardExternalSource (testPinPair.levelSrc, (testPinPair.fundamental * testPinPair.harmonic));
          TIME.Wait(0.1);

          unsigned tdx(1);
          for (auto const &test : tests) {
              std::ostringstream stm;
              stm << "  Subtest " << (tdx++) << " of " << testLen << ":  ";
              test->print(stm);
              subTestHeader(stm.str().c_str());

              test->setupMeasure(testPinPair);
              VERBOSE(RF.Prepare());
              TIME.Wait(1e-3);
              
              if(!measureAllSites && !isExhaustiveTests) // Measure for only 1 Site
              {
                  RunTime.SetActiveSites(*ActiveSites.Begin());
              }  

              for (SiteIter str(allSites.Begin()); !str.End(); ++str) 
              {
                  SITE const site(*str);
                  std::ostringstream stm;
                  stm << "    site " << site << " :  Src," << std::setw(13) << std::left << pinSrc.GetChannelName(site) << ", Msr," << std::setw(13) << pinMsr.GetChannelName(site) << std::right;
                  subTestHeader(stm.str().c_str());

                  RunTime.SetActiveSites(site);
                  
                  if (!isSim())
                      VERBOSE(RF.ConnectAutoCalLoadBoard(pinMsr, testPinPair.connection));

                  TIME.Wait(0.1);
                  // capture (StartMeasure() waits for all system delays)
                  VERBOSE(RF.StartMeasure(pinMsr));
                  VERBOSE_CHECK_EQUAL(pinMsr, false, RF.Wait(pinMsr));

                  // Could code below be out of site loop (port per site are per module so should be no interaction)?
                  // No.  ALB only has one THRU --> only one site can be active at a time.
                  BoolM1D overangeM1D;
                  VERBOSE(RF.ReadDigitizerOverrangeFlag(pinMsr, overangeM1D, UTL_VOID));
                  VERBOSE_CHECK_EQUAL(pinMsr, false, overangeM1D);

                  test->checkMeasureExternalResults(testPinPair, site);

                  BREAKPOINT("AfterTest", stm.str().c_str(), 1);
              }
              RunTime.SetActiveSites(allSites);
          }
          RF.SetAutoCalLoadBoardExternalSourceOff();
          VERBOSE(RF.DeleteSetup(setupName));
      }
    }
}

//--------------------------------------------------------------------------------------------------
//  Vector 1 Port Basic
//--------------------------------------------------------------------------------------------------
TEST(Test_Vector1PortBasic)
{
    /* 
    Tests 1 port vector measurements by comparing results to the 75 ohm autocal standard,
    similar to verify. This test also checks each result type in the RF.Read1PortVector API.
    */
	PrintTestName();
	// define pins
    PinML pins = pina;
    
    //Site Variables
    Sites allSites = ActiveSites;

    for (SiteIter site(ActiveSites.Begin()); !site.End(); ++site) 
    {
        RunTime.SetActiveSites(*site);
        // define setup
        VERBOSE(RF.DefineSetup("Vector1PortBasic", pins, RF_MEASURE_VECTOR));
        VERBOSE(RF.ResolveSetup("Vector1PortBasic"));
        VERBOSE(RF.SelectSetup("Vector1PortBasic"));
        // connect 75Ohm
        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pins, RF_AUTOCAL_75OHM));
        
        for(int freqRange = 0; freqRange < 2; ++freqRange)
        {
            FloatS1D frequencies;
            int numFreq;
            
            //high frequencies
            if(freqRange)
            {
                // build frequency list
                // maxFreq is either 8.5e9 or 6.0e9
                double startFreq = 600e6;
                double stepFreq = 200e6;
                double maxFreq = 8.5e9;
                numFreq = 41;
                if (limitTo6GHz) {
                    maxFreq = 6e9;
                    numFreq = 28;  // stop at 6GHz
                }      
                frequencies.Resize(numFreq); 
                int index = 0;
                for(FloatS freq = startFreq; freq <= maxFreq; freq += stepFreq, ++index)
                {
                    frequencies[index] = freq;
                    //std::cout << "index = " << index << " freq = " << freq << std::endl;
                }
                if (!limitTo6GHz)
                    frequencies[40] = 8.5e9;
            }
            //low freqs
            else
            {
                frequencies = (double[]){300e6, 350e6, 400e6, 450e6, 500e6, 550e6, 599e6};
                numFreq = frequencies.GetSize();
            }     
            //std::cout << "numFreq = " << frequencies.GetSize() << std::endl;
            // perform measurement
            VERBOSE(RF.SetMeasure1PortVector(pins, -5.0, frequencies, 0.0, 1));
            VERBOSE(RF.Prepare());
            VERBOSE(RF.StartMeasure(pins));
            VERBOSE(RF.Wait(pins));
        
            // read back data
            FloatM1D msr;
            FloatM1D msrLogPolar;
            FloatM1D msrPolar;
            FloatM1D msrVSWR;
            FloatM1D msrReturnLoss;
            
            VERBOSE(RF.Read1PortVector(pins[0], RF_VECTOR_CARTESIAN, msr, FloatM1D(frequencies.GetSize()*2, 0.1)));
            VERBOSE(RF.Read1PortVector(pins[0], RF_VECTOR_LOG_POLAR, msrLogPolar, FloatM1D(frequencies.GetSize()*2, 0.1)));
            VERBOSE(RF.Read1PortVector(pins[0], RF_VECTOR_POLAR, msrPolar, FloatM1D(frequencies.GetSize()*2, 0.1)));
            VERBOSE(RF.Read1PortVector(pins[0], RF_VECTOR_VSWR, msrVSWR, FloatM1D(frequencies.GetSize(), 0.1)));
            VERBOSE(RF.Read1PortVector(pins[0], RF_VECTOR_RETURN_LOSS, msrReturnLoss, FloatM1D(frequencies.GetSize(), 0.1)));
            
            VERBOSE_CHECK_EQUAL(pins, frequencies.GetSize()*2, msr.GetSize());
            VERBOSE_CHECK_EQUAL(pins, frequencies.GetSize()*2, msrLogPolar.GetSize());
            VERBOSE_CHECK_EQUAL(pins, frequencies.GetSize()*2, msrPolar.GetSize());
            VERBOSE_CHECK_EQUAL(pins, frequencies.GetSize(), msrVSWR.GetSize());
            VERBOSE_CHECK_EQUAL(pins, frequencies.GetSize(), msrReturnLoss.GetSize());
            
            FloatS1D measPhase2(numFreq);
            
            // for all frequencies
            for (int freqIndex = 0; freqIndex < numFreq; freqIndex++)
            {
                // calculate expected magnitude
                FloatM1D cal;
                VERBOSE(RF.ReadAutoCalLoadBoardFactors(pins[0], RF_AUTOCAL_75OHM, frequencies[freqIndex], cal, FloatM1D(frequencies.GetSize()*2, 0.1)));
                double stdS11mag = cal[*site][0] * cal[*site][0] + cal[*site][1] * cal[*site][1];
        
                // calculate measure magnitude
                FloatS1D S = msr[*site].Slice(freqIndex * 2, freqIndex * 2 + 1);
                double S11mag = S[0] * S[0] + S[1] * S[1];
                
                //calculate measured vs expected impedance
                double Zmeas = 10.0*log10(((1+sqrt(S11mag))/(1-sqrt(S11mag))*50.0)+1e-21);
                double Zstd  = 10.0*log10((1+sqrt(stdS11mag))/(1-sqrt(stdS11mag))*50.0+1e-21);
                
                if(verboseLevel() >= 4)
                    printf("freq = %f\n", frequencies[freqIndex]);
                
                VERBOSE_CHECK_CLOSE(pins, Zmeas, Zstd, 2.0);
    
                
                FloatM1D cal2 = cal.Slice(0, 1);
                FloatS1D s11PhaseComps = MATH.ComplexDivide(S, cal2[*site]); //CDIV in Cartesian pairs to keep phase comparison +/-PI, return m/p
                double s11phaseDelta = (180.0 / M_PI) * MATH.ATan2((FloatS)s11PhaseComps[1], (FloatS)s11PhaseComps[0]);
                measPhase2[freqIndex] = s11phaseDelta;
                
                //CHECK_CLOSE(0.0, S11phasedeg-stdS11phase, 25.0);
                
                //check result types from read        
                /*FloatS1D S11LogPolar = msrLogPolar[*site].Slice(freqIndex * 2, freqIndex * 2 + 1);
                FloatS1D S11Polar = msrPolar[*site].Slice(freqIndex * 2, freqIndex * 2 + 1);        
                FloatS VSWR = msrVSWR[*site][freqIndex];
                FloatS ReturnLoss = msrReturnLoss[*site][freqIndex];
                
                double logmag = 10*log10(S11mag+1e-21);
                double mag = sqrt(S11mag);
                double vswr = (1+sqrt(S11mag))/(1-sqrt(S11mag));
                double returnloss = -logmag;
        
                VERBOSE_CHECK_EQUAL(pins, logmag, S11LogPolar[0]);
                VERBOSE_CHECK_EQUAL(pins, S11phase, S11LogPolar[1]);
                        
                VERBOSE_CHECK_EQUAL(pins, mag, S11Polar[0]);
                VERBOSE_CHECK_EQUAL(pins, S11phase, S11Polar[1]);
                
                VERBOSE_CHECK_EQUAL(pins, vswr, (double)VSWR);
                
                VERBOSE_CHECK_EQUAL(pins, returnloss, (double)ReturnLoss);*/          
            }
            VERBOSE_CHECK_CLOSE(pins, 0.0, measPhase2, 25);
    //      std::cout << "--------------Vector1PortBasic----------------" << std::endl;
    //      std::cout << "    measPhase2         = " << measPhase2        << std::endl;
        }//freqRange
       	RF.DeleteSetup("Vector1PortBasic");
    }//SiteIter
	// clean up
    RunTime.SetActiveSites(allSites);
}

//--------------------------------------------------------------------------------------------------
//  Vector 1 Port Raw measurements
//--------------------------------------------------------------------------------------------------   
TEST(Test_Vector1PortRaw) // Takes very long to run but no failures
{
    /*
    This test makes raw time domain measurements, calculates S parameters by hand, then compares these results to
    uncalibrated vector measurement results. Then, calfactors are applied to the S parameters and these results are compared to 
    calibrated vector measurement results. 
    */
     
    PrintTestName();
    // define pins
	PinML pins = pina;
	
	Sites allSites = ActiveSites;
    for (SiteIter site(ActiveSites.Begin()); !site.End(); ++site) 
    {
        RunTime.SetActiveSites(*site);
        // define setup
        VERBOSE(RF.DefineSetup("Vector1PortRaw", pins, RF_MEASURE_VECTOR));
        VERBOSE(RF.ResolveSetup("Vector1PortRaw"));
        VERBOSE(RF.SelectSetup("Vector1PortRaw"));
        // connect 75Ohm
        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pins, RF_AUTOCAL_75OHM));
        
        for(int freqRange = 0; freqRange < 2; ++freqRange)
        {
        
            // build frequency list 
            FloatS1D frequencies;
            
            if(!freqRange)
                frequencies = (double[]){300e6, 400e6, 500e6, 599e6}; 
            else if(limitTo6GHz)
                frequencies = (double[]){600e6, 1e9, 2e9, 4e9, 6e9};
            else
                frequencies = (double[]){600e6, 1e9, 2e9, 4e9, 6e9, 8e9};
            
            int numFreq = frequencies.GetSize();
            
            FloatS1D resbands = (double[]){0, 300, 1000, 3000, 10000, 30000, 100000};
            
            for(int n = 0; n < resbands.GetSize(); ++n)
            {   
                // perform measurement
                VERBOSE(RF.SetMeasure1PortVector(pins, -10.1, frequencies, resbands[n], 32));
                VERBOSE(RF.Prepare());
                VERBOSE(RF.StartMeasure(pins));
                VERBOSE(RF.Wait(pins));
                
                UnsignedS samples = RF.GetMeasureSamples(pins[0])[*site];
                int coupler = 2;
                int complexnum = 2;
                unsigned int size = (unsigned int)(samples*complexnum*coupler*numFreq);  
                FloatM1D S11;
                FloatM1D S11Raw;
                FloatM1D msrRaw;
                
                VERBOSE(RF.Read1PortVector(pins[0], RF_VECTOR_CARTESIAN, S11, FloatM1D(size, 1))); //calibrated results
                VERBOSE(RF.Read1PortVector(pins[0], RF_VECTOR_CARTESIAN, RF_DATA_RAW, S11Raw, FloatM1D(size, 1))); //raw Sparameters
                VERBOSE(RF.ReadTimeDomain(pins[0], RF_DATA_RAW, msrRaw, FloatM1D(size, 1))); //raw time domain
                
                //data to get the 2.25MHz frequency bin that we'll need to remove from raw data if we use filter combo 1
                FloatS iffreq = RF.GetMeasureIFFrequency(pins[0])[*site];   //if frequency
                FloatS rate = RF.GetMeasureSampleRate(pins[0])[*site];      //sample rate
                FloatS outfreq = iffreq + iffreq;                           //output frequency (1.8MHz)
                FloatS resolution = (rate/samples);                           //actual resolution bandwidth
                UnsignedS outbin = outfreq/resolution;                      //output frequency bin for 1.8MHz
                UnsignedS outbin1 = iffreq/resolution;                      //output frequency bin for 0.9MHz
                
                VERBOSE_CHECK_EQUAL(pins, size, (unsigned int)msrRaw.GetSize());
                
                for (int freqIndex = 0; freqIndex < numFreq; ++freqIndex)
                {
                    if(verboseLevel() >= 3)
                    {
                        std::ostringstream stm;
                        stm << "Test (" << (n + 1) << " of " << resbands.GetSize() << ") band " << std::setw(5) << std::setprecision(0) << Cosmos::FrequencyValue(resbands[n]);
                        stm << ", (" << (freqIndex + 1) << " of " << numFreq << ") frequency " << std::setw(5) << std::setprecision(0) << Cosmos::FrequencyValue(frequencies[freqIndex]);
                        subTestHeader(stm.str().c_str());
                    }
                    
                    //isolate incident and reflect measurements
                    int startIndex = freqIndex*samples*complexnum*coupler;
                    int stopIndex = startIndex + samples*complexnum - 1;
                    FloatS1D incident = msrRaw[*site].Slice(startIndex, stopIndex);
                    FloatS1D reflect = msrRaw[*site].Slice(stopIndex + 1, stopIndex + samples*complexnum);
                    
                    //This inline function searches an array for whether our vector measurements have had the coupler switch halfway through.
                    //When this happens, the data shows one consistent power level (with only noise variation) for an unpredictable set of points. The data then switches to a different consistent
                    //level and remains for the rest of the data set. To know where the switch point occurs, we could search linearly and compare each consecutive point, but this is costly and
                    //we can do better. This function performs a modified binary search to determine if the switch has occured and then return the index of the switch point. 
                    //Runtime = O(logn) for n data points, O(logn) <= O(n). 
                    
                    std::function<int(FloatS1D capture, int lower, int upper)> switchSearch;
                    //find bin in FFT of 2.25
                    //24/samples, res of fft bin
                    switchSearch = [&](FloatS1D capture, int lower, int upper)->int
                    {
                        //if the upper limit to search exceeds the lower, we've already found the switch point, or there is none 
                        if(upper > lower + 1)
                        {   
                            //calculate magnitude of the 2 points
                            double lmag = 10*MATH.Log(capture[lower]*capture[lower] + capture[lower+1]*capture[lower+1] + 1e-21);
                            double umag = 10*MATH.Log(capture[upper]*capture[upper] + capture[upper+1]*capture[upper+1] + 1e-21);                                             
                            bool switched = MATH.Abs(lmag - umag) >= 2;
                            
                            //printf("%f, %f, %d, %d /n", capture[lower], capture[upper], lower, upper);
                            //base case 1, the difference between the two current points is low, no switch found
                            if(!switched)
                                return -1;                            
                            
                            int mid = lower + (upper - lower)/2;
                            int odd = (mid % 2 != 0); //ensure we're only looking at even indices                    
                            
                            //base case 2 we have converged to the switch point, return its real index  
                            if(upper - lower <= 2) 
                                return mid-odd;
                            
                            //recur on the upper bounds
                            int topSearch = switchSearch(capture, mid-odd, upper);
                            
                            //recur on the lower bounds
                            int bottomSearch = switchSearch(capture, lower, mid-odd);
                            
                            //return which search found the switch, -1 if none found
                            if(bottomSearch == -1)
                                return topSearch;
                            else 
                                return bottomSearch;
                        }
                        
                        return -1;
                    };
                   
                    //placeholders for raw data checking
                    FloatS1D idata = incident;
                    FloatS1D rdata = reflect;
                    
                    //will show the index of any bad data for incident and reflect captures
                    int iErrorIndex;
                    int rErrorIndex;
                    
                    //if using low freq filter combo, we have to remove 1.8MHz freq component before checking raw data
                    //TODO: more specific way to determine filter combo 1?
                    if(iffreq == 900.0e3 || iffreq == 1.125e6)
                    {   
                        // get freq domain             
                        idata = MATH.ComplexFFT(idata);
                        rdata = MATH.ComplexFFT(rdata);
                        //remove unwanted freq components -1.8MHz
                        idata[(samples - outbin)*2] = 0;
                        idata[(samples - outbin)*2+1] = 0;
                        rdata[(samples - outbin)*2] = 0;
                        rdata[(samples - outbin)*2+1] = 0;
                        //remove unwanted freq components -0.9MHz         
                        idata[(samples - outbin1)*2] = 0;
                        idata[(samples - outbin1)*2+1] = 0;
                        rdata[(samples - outbin1)*2] = 0;
                        rdata[(samples - outbin1)*2+1] = 0;
                        
                        //go back to time domain
                        idata = MATH.InverseComplexFFT(idata);
                        rdata = MATH.InverseComplexFFT(rdata);
                        iErrorIndex = -1;
                        rErrorIndex = -1;
                        FloatS1D iavg(2, 0);
                        FloatS1D ravg(2, 0);
                        
                        //avg freq removed time domain
                        for(int idx = 0; idx < idata.GetSize(); idx += 2)
                        {
                            iavg[0] += idata[idx];
                            iavg[1] += idata[idx+1];
                            ravg[0] += rdata[idx];
                            ravg[1] += rdata[idx+1];
                        }
                        
                        iavg /= idata.GetSize()/2;
                        ravg /= rdata.GetSize()/2;
                        //magnitude of the averages
                        double imean = 10.0 * MATH.Log(iavg[0]*iavg[0] + iavg[1]*iavg[1] + 1e-21);
                        double rmean = 10.0 * MATH.Log(ravg[0]*ravg[0] + ravg[1]*ravg[1] + 1e-21);
        
                        //linear search for inconsistent data and return index of first inconsistent point
                        for(int idx = 0; idx < idata.GetSize(); idx += 2)
                        {
                            double mag = 10.0 * MATH.Log(idata[idx]*idata[idx] + idata[idx+1]*idata[idx+1] + 1e-21);
                            //if any point differs from the mean by 2 db we'll return its index
                            if(MATH.Abs(imean - mag) >= 2) 
                            {
                                iErrorIndex = idx;
                                break;
                            }
                        }     
                        //same for reflect
                        for(int idx = 0; idx < rdata.GetSize(); idx += 2)
                        {
                            double mag = 10.0 * MATH.Log(rdata[idx]*rdata[idx] + rdata[idx+1]*rdata[idx+1] + 1e-21);
                            if(MATH.Abs(rmean - mag) >= 2) 
                            {
                                rErrorIndex = idx;
                                break;
                            }
                        }               
                    }
                    //otherwise use the binary search to check raw data
                    else
                    {
                        iErrorIndex = switchSearch(idata, 0, idata.GetSize()-2);
                        rErrorIndex = switchSearch(rdata, 0, rdata.GetSize()-2);
                    }
                    
                    //dump raw data on failure
                    if ((verboseLevel() >= 4 && iErrorIndex != -1) || verboseLevel() >= 7) // if ((verboseLevel() >= 4 && rErrorIndex != -1) || verboseLevel() >= 5)
                    {
                        std::cout<<"idx, \tre, \tim"<<std::endl;
                        for (int idx(0); idx < incident.GetSize(); idx+=2) {
                        
                            double lmag(10.0 * MATH.Log(idata[idx]*idata[idx] + idata[idx+1]*idata[idx+1] + 1e-21));
                            double lmag1(10.0 * MATH.Log(idata[idx]*idata[idx] + idata[idx+1]*idata[idx+1] + 1e-21));
                            std::cout << incident[idx] << "\t" << incident[idx+1] << "\t" << lmag << "\t" << lmag1 << std::endl;                                            
                        }
                    }   
                    VERBOSE_CHECK_EQUAL(pins, -1, iErrorIndex);                            
                    
                    //same for reflect data
                    if ((verboseLevel() >= 4 && rErrorIndex != -1) || verboseLevel() >= 7)//if ((verboseLevel() >= 4 && rErrorIndex != -1) || verboseLevel() >= 5)
                    {
                        std::cout<<"idx, \tre, \tim"<<std::endl;
                        for (int idx(0); idx < reflect.GetSize(); idx+=2) {
                        
                            double lmag(10.0 * MATH.Log(reflect[idx]*reflect[idx] + reflect[idx+1]*reflect[idx+1] + 1e-21));
                            double lmag1(10.0 * MATH.Log(rdata[idx]*rdata[idx] + rdata[idx+1]*rdata[idx+1] + 1e-21));
                            std::cout << reflect[idx] << "\t" << reflect[idx+1] << "\t" << lmag << "\t" << lmag1 << std::endl;                                             
                        }
                    }   
                    VERBOSE_CHECK_EQUAL(pins, -1, rErrorIndex);              
                               
                    FloatS1D incidentSum(2);
                    FloatS1D reflectSum(2);
                    FloatS1D gammaMeas(2);
                    
                    //sum over total number of samples
                    for(int j = 0; j < incident.GetSize()/2; ++j)
                    {
                        incidentSum[0] += incident[j*2];
                        incidentSum[1] += incident[j*2+1];
                        reflectSum[0] += reflect[j*2];
                        reflectSum[1] += reflect[j*2+1];
                    }
                    
                    //conjugate imaginary values for hi side LO (subject to change)
                    incidentSum[1] *= -1;
                    reflectSum[1] *= -1;   
                    
                    //compute RF.ReadTimeDomain raw measured S11 and compare to Read1PortVector raw S11    
                    gammaMeas = MATH.ComplexDivide(reflectSum, incidentSum);
                    FloatS1D SRaw = S11Raw[*site].Slice(freqIndex * 2, freqIndex * 2 + 1);
                
                    VERBOSE_CHECK_EQUAL(pins, gammaMeas[0], SRaw[0]);
                    VERBOSE_CHECK_EQUAL(pins, gammaMeas[1], SRaw[1]);
                    
                    //get error terms
                    FloatM1D errors;        
                    VERBOSE(RF.ReadCalFactors1PortVector(pins[0], frequencies[freqIndex], errors));
                
                    FloatS1D e00(2);
                    FloatS1D e11(2);
                    FloatS1D e10e01(2);
                
                    e00[0] = errors[*site][0];
                    e00[1] = errors[*site][1];
                    e11[0] = errors[*site][2];
                    e11[1] = errors[*site][3];
                    e10e01[0] = errors[*site][4];
                    e10e01[1] = errors[*site][5];
                
                    //apply error term calfactors to our RF.ReadTimeDomain raw measurements
                    FloatS1D deltaE = MATH.ComplexMultiply(e00, e11) - e10e01;
                    FloatS1D numerator = gammaMeas - e00;
                    FloatS1D denominator = MATH.ComplexMultiply(gammaMeas, e11) - deltaE;
                    FloatS1D calResult = MATH.ComplexDivide(numerator, denominator);
                    FloatS1D S = S11[*site].Slice(freqIndex * 2, freqIndex * 2 + 1);
                
                    //compare our calfactor applied S11 to Read1PortVector calibrated S11
                    VERBOSE_CHECK_EQUAL(pins, calResult[0], S[0]);
                    VERBOSE_CHECK_EQUAL(pins, calResult[1], S[1]);
                
                } 
            }
        }//freqRange
       	RF.DeleteSetup("Vector1PortRaw");	
	}//SiteIter
    RunTime.SetActiveSites(allSites);
}

//--------------------------------------------------------------------------------------------------
//  Vector 1 Port level measurements
//--------------------------------------------------------------------------------------------------
TEST(Test_Vector1PortLevels)
{
    /*
    Performs similar tests as the basic test/verify, but checks vector measurement results made with a list
    of different levels. This test does reuse some of the same code from the previous, but is necessary to ensure atomicity
    */
    
    PrintTestName();        
    // define pins
	PinML pins = pina;

    Sites allSites = ActiveSites;
    for (SiteIter site(ActiveSites.Begin()); !site.End(); ++site) 
    {
        RunTime.SetActiveSites(*site);
        // define setup
        VERBOSE(RF.DefineSetup("Vector1PortLevels", pins, RF_MEASURE_VECTOR));
        VERBOSE(RF.ResolveSetup("Vector1PortLevels"));
        VERBOSE(RF.SelectSetup("Vector1PortLevels"));
        // connect 75Ohm
        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pins, RF_AUTOCAL_75OHM));
        
        for(int freqRange = 0; freqRange < 2; ++freqRange)
        {
            // build level, frequency, and resband lists
            FloatS1D levels = (double[]){-40.0, -30.0, -20.0, -15.0, -10.0, -7.0, -4.0, 5.0, 9.5};
            FloatS numutps = 1;
            
            FloatS1D frequencies;
            
            if(!freqRange)
                frequencies = (double[]){300e6, 400e6, 500e6, 599e6}; 
            else if(limitTo6GHz)
                frequencies = (double[]){600e6, 1e9, 2e9, 3e9, 4e9, 5e9, 6e9};
            else
                frequencies = (double[]){600e6, 1e9, 2e9, 3e9, 4e9, 5e9, 6e9, 7e9, 8e9, 8.5e9};
            
            int numFreq = frequencies.GetSize();
        
            for(int cur_level = 0; cur_level < levels.GetSize(); ++cur_level)
            {
                if(levels[cur_level] <= -10 ) numutps = 512;           
                
                VERBOSE(RF.SetMeasure1PortVector(pins, levels[cur_level], frequencies, 0.0, numutps));
                VERBOSE(RF.Prepare());
                
                VERBOSE(RF.StartMeasure(pins));
                VERBOSE(RF.Wait(pins));
                
                FloatM1D msr;        
                VERBOSE(RF.Read1PortVector(pins[0], RF_VECTOR_CARTESIAN, msr, FloatM1D(numFreq*2, 0.1)));
                        
                VERBOSE_CHECK_EQUAL(pins, numFreq*2, msr.GetSize());
                
                FloatS1D measPhase2(numFreq);
                // for all frequencies or frequencies6GHz which is a subset of frequencies
                for (int freqIndex = 0; freqIndex < numFreq; freqIndex++)
                {
                    // calculate expected magnitude
                    FloatM1D cal;
                    VERBOSE(RF.ReadAutoCalLoadBoardFactors(pins[0], RF_AUTOCAL_75OHM, frequencies[freqIndex], cal, FloatM1D(numFreq*2, 0.1)));
                    double stdS11mag = cal[*site][0] * cal[*site][0] + cal[*site][1] * cal[*site][1];
            
                    // calculate measure magnitude
                    FloatS1D S = msr[*site].Slice(freqIndex * 2, freqIndex  * 2 + 1);
                    double S11mag = S[0] * S[0] + S[1] * S[1];
                    
                    //calculate measured vs expected impedance
                    double Zmeas = 10.0*log10(((1+sqrt(S11mag))/(1-sqrt(S11mag))*50.0)+1e-21);
                    double Zstd = 10.0*log10((1+sqrt(stdS11mag))/(1-sqrt(stdS11mag))*50.0+1e-21);
                    
                    if(verboseLevel() >= 3)
                        std::cout << "level: " << levels[cur_level] << ", freq: " << frequencies[freqIndex] << std::endl; 
                    
                    VERBOSE_CHECK_CLOSE(pins, Zstd, Zmeas, 2.5);           
    
                    FloatM1D cal2 = cal.Slice(0, 1);
                    FloatS1D s11PhaseComps = MATH.ComplexDivide(S, cal2[*site]); //CDIV in Cartesian pairs to keep phase comparison +/-PI, return m/p
                    double s11phaseDelta = (180.0 / M_PI) * MATH.ATan2((FloatS)s11PhaseComps[1], (FloatS)s11PhaseComps[0]);
                    measPhase2[freqIndex] = s11phaseDelta;
                }
                       
                VERBOSE_CHECK_CLOSE(pins, 0.0, measPhase2, 25);
            }//for level
        }//for freqRange
       	// clean up
        RF.DeleteSetup("Vector1PortLevels");
	}//SiteIter
	RunTime.SetActiveSites(allSites);
}

//--------------------------------------------------------------------------------------------------
//  Vector 1 Port resolution bandwidth measurements
//--------------------------------------------------------------------------------------------------
TEST(Test_Vector1PortResBands)
{
    /*
    Performs similar tests as the basic test/verify, but checks vector measurement results made with a list
    of different resolution bandwidths. 
    */
    PrintTestName();
        
    // define pins
	PinML pins = pina;
	
	Sites allSites = ActiveSites;
    for (SiteIter site(ActiveSites.Begin()); !site.End(); ++site) 
    {
        RunTime.SetActiveSites(*site);
        // define setup
        VERBOSE(RF.DefineSetup("Vector1PortResBands", pins, RF_MEASURE_VECTOR));
        VERBOSE(RF.ResolveSetup("Vector1PortResBands"));
        VERBOSE(RF.SelectSetup("Vector1PortResBands"));
        // connect 75Ohm
        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pins, RF_AUTOCAL_75OHM));
        
        // build frequency and resband lists
        FloatS1D resbands = (double[]){ 0,   100,   300, 1000, 3000, 10000, 30000, 100000};
        
        FloatS numutps = 1;
        
        for(int freqRange = 0; freqRange < 2; ++freqRange)
        {
            // build frequency list 
            FloatS1D frequencies;
            
            if(!freqRange)
                frequencies = (double[]){300e6, 400e6, 500e6, 599e6}; 
            else if(limitTo6GHz)
                frequencies = (double[]){600e6, 1e9, 2e9, 3e9, 4e9, 5e9, 6e9};
            else
                frequencies = (double[]){600e6, 1e9, 2e9, 3e9, 4e9, 5e9, 6e9, 7e9, 8e9, 8.5e9};
            
            int numFreq = frequencies.GetSize();
            
            FloatS1D samples;
            if (isWDSP && !freqRange)
                samples = (double[]) {12, 3008, 1008, 304, 208,  240,   80,  24};
            else if(isWDSP)
                samples = (double[]) {128, 96000, 32000, 9600, 3200,  960,   320,    192};
            else 
                samples = (double[]) {16, 30000, 10000, 3000, 1000,   600,   200,    120};
            
            for(int cur_resband = 0; cur_resband < resbands.GetSize(); ++cur_resband)
            {                
                //std::cout << "\nRESBAND: " << resbands[cur_resband] << ", SAMPLES: " << samples[cur_resband] << "\n \n"; 
                         
                VERBOSE(RF.SetMeasure1PortVector(pins, -5.0, frequencies, resbands[cur_resband], numutps));
                VERBOSE(RF.Prepare());
                VERBOSE(RF.StartMeasure(pins));
                VERBOSE(RF.Wait(pins));
     
                // read back data
                FloatM1D msr;
                VERBOSE(RF.Read1PortVector(pins[0], RF_VECTOR_CARTESIAN, msr, FloatM1D(numFreq*2, 0.1)));
                
                VERBOSE_CHECK_EQUAL(pins, numFreq*2, msr.GetSize());
                //VERBOSE_CHECK_EQUAL(pins, samples[cur_resband]*2*2*numFreq, msrRaw.GetSize());
                VERBOSE_CHECK_EQUAL(pins, samples[cur_resband], RF.GetMeasureSamples(pins[0]));
                
                FloatS1D measPhase2(numFreq);
                // for all frequencies
                for (int i = 0; i < numFreq; i++)
                {                
                    // calculate expected magnitude
                    FloatM1D cal;
                    VERBOSE(RF.ReadAutoCalLoadBoardFactors(pins[0], RF_AUTOCAL_75OHM, frequencies[i], cal, FloatM1D(numFreq*2, 0.1)));
                    double stdS11mag = cal[*site][0] * cal[*site][0] + cal[*site][1] * cal[*site][1];
            
                    // calculate measure magnitude
                    FloatS1D S = msr[*site].Slice(i * 2, i * 2 + 1);
                    double S11mag = S[0] * S[0] + S[1] * S[1];
                    
                    //calculate measured vs expected impedance
                    double Zmeas = 10.0*log10(((1+sqrt(S11mag))/(1-sqrt(S11mag))*50.0)+1e-21);
                    double Zstd = 10.0*log10((1+sqrt(stdS11mag))/(1-sqrt(stdS11mag))*50.0+1e-21);
                    
                    VERBOSE_CHECK_CLOSE(pins, Zstd, Zmeas, 2.0);
    
                    FloatM1D cal2 = cal.Slice(0, 1);
                    FloatS1D s11PhaseComps = MATH.ComplexDivide(S, cal2[*site]); //CDIV in Cartesian pairs to keep phase comparison +/-PI, return m/p
                    double s11phaseDelta = (180.0 / M_PI) * MATH.ATan2((FloatS)s11PhaseComps[1], (FloatS)s11PhaseComps[0]);
                    measPhase2[i] = s11phaseDelta;
                }
          
                VERBOSE_CHECK_CLOSE(pins, 0.0, measPhase2, 25);
            }//resbands
        }//freqRange
    }//SiteIter
	// clean up
	RunTime.SetActiveSites(allSites);
	RF.DeleteSetup("Vector1PortResBands");
} 

//--------------------------------------------------------------------------------------------------
//  Vector 1 Port Pin List
//--------------------------------------------------------------------------------------------------
TEST(Test_Vector1PortList)
{
    /*
    Compares parallel vector 1 port measurements done with a PinML with 2 pins against the same pins measured serially.
    */
    PrintTestName();
    
    // define pins
    PinM pin1 = pina;
    PinM pin2 = pinA;
    PinML pins = pin1 + pin2;
    
    Sites allSites = ActiveSites;
    for (SiteIter site(ActiveSites.Begin()); !site.End(); ++site) 
    {
        RunTime.SetActiveSites(*site); 

        for(int freqRange = 1; freqRange < 2; ++freqRange)
        {
            // build frequency list 
            FloatS1D frequencies;
            
            if(!freqRange)
                frequencies = (double[]){300e6, 400e6, 500e6, 599e6}; 
            else if(limitTo6GHz)
                frequencies = (double[]){600e6, 1e9, 2e9, 3e9, 4e9, 5e9, 6e9};
            else
                frequencies = (double[]){600e6, 1e9, 2e9, 3e9, 4e9, 5e9, 6e9, 7e9, 8e9, 8.5e9};
            
            int numFreq = frequencies.GetSize();        
            
          
            // Skip RF_GEN_PER_PORT tests for system with one generator 
            int modeNumStart = 0;
            if (numGens < 2) modeNumStart = 1;
            
            for(int mode_num = modeNumStart; mode_num < 2; ++mode_num)
            {
                RFResourceModeS mode = (mode_num ? RF_GEN_SPLIT : RF_GEN_PER_PORT);
                
                VERBOSE(RF.DefineSetup("Vector1PortListParallel", pins, RF_MEASURE_VECTOR, mode));
                VERBOSE(RF.ResolveSetup("Vector1PortListParallel"));
                VERBOSE(RF.SelectSetup("Vector1PortListParallel"));
                // connect 75Ohm
                if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pins, RF_AUTOCAL_75OHM));
                
                VERBOSE(RF.SetMeasure1PortVector(pins, 2.0, frequencies, 0, 1));
                VERBOSE(RF.Prepare());
                VERBOSE(RF.StartMeasure(pins));
                VERBOSE(RF.Wait(pins));
                
                // read back data
                FloatM2D msr;
                FloatM2D msrRaw;   
                RF.Read1PortVector(pins, RF_VECTOR_CARTESIAN, msr, FloatM2D(pins.GetNumPins(), numFreq*2, 0.1));
                RF.ReadTimeDomain(pins, RF_DATA_RAW, msrRaw, FloatM2D(pins.GetNumPins(), numFreq*2));
                        
                VERBOSE_CHECK_EQUAL(pins, pins.GetNumPins()*numFreq*2, msr.GetSize());
                
                VERBOSE(RF.DeleteSetup("Vector1PortListParallel"));
                
                for(int cur_pin = 0; cur_pin < pins.GetNumPins(); ++cur_pin)
                {   
                    VERBOSE(RF.DefineSetup("Vector1PortListSerial", pins[cur_pin], RF_MEASURE_VECTOR, mode));
                    VERBOSE(RF.ResolveSetup("Vector1PortListSerial"));
                    VERBOSE(RF.SelectSetup("Vector1PortListSerial"));                    
                    // connect 75Ohm
                    if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pins[cur_pin], RF_AUTOCAL_75OHM));
                
                    VERBOSE(RF.SetMeasure1PortVector(pins[cur_pin], -5.0, frequencies, 0, 1));
                    VERBOSE(RF.Prepare());
                    VERBOSE(RF.StartMeasure(pins[cur_pin]));
                    VERBOSE(RF.Wait(pins[cur_pin]));
                
                    FloatM1D msrPin;   
                    VERBOSE(RF.Read1PortVector(pins[cur_pin], RF_VECTOR_CARTESIAN, msrPin, FloatM1D(numFreq*2, 0.1)));
                    FloatS1D measPhase2(numFreq);
                    FloatS1D serialPhase2(numFreq);
                    
                    for(int freq = 0; freq < numFreq; ++freq)
                    {                                
                        FloatM1D cal;
                        RF.ReadAutoCalLoadBoardFactors(pins[cur_pin], RF_AUTOCAL_75OHM, frequencies[freq], cal, FloatM1D(numFreq*2, 0.1));
                        double stdS11mag = cal[*site][0] * cal[*site][0] + cal[*site][1] * cal[*site][1];
                
                        // calculate measure magnitude
                        FloatS1D S = msr[cur_pin][*site].Slice(freq * 2, freq * 2 + 1);
                        double S11mag = S[0] * S[0] + S[1] * S[1];
                        
                        //calculate measured vs expected impedance
                        double Zmeas = 10.0*log10(((1+sqrt(S11mag))/(1-sqrt(S11mag))*50.0)+1e-21);
                        double Zstd = 10.0*log10((1+sqrt(stdS11mag))/(1-sqrt(stdS11mag))*50.0+1e-21);
                        
                        VERBOSE_CHECK_CLOSE(pins, Zstd, Zmeas, 2.0);                    
    
                        FloatM1D cal2 = cal.Slice(0, 1);
                        FloatS1D s11PhaseComps = MATH.ComplexDivide(S, cal2[*site]); //CDIV in Cartesian pairs to keep phase comparison +/-PI, return m/p
                        double s11phaseDelta = (180.0 / M_PI) * MATH.ATan2((FloatS)s11PhaseComps[1], (FloatS)s11PhaseComps[0]);
                        measPhase2[freq] = s11phaseDelta;
    
                        //calculate each serial measurement and compare to parallel
                        FloatS1D SSerial = msrPin[*site].Slice(freq * 2, freq * 2 + 1);
                           
                        double S11Serialmag = SSerial[0] * SSerial[0] + SSerial[1] * SSerial[1];
    //                  double S11Serialphase = MATH.ATan2((FloatS)SSerial[1], (FloatS)SSerial[0]);
                    
                        VERBOSE_CHECK_CLOSE(pins, S11mag, S11Serialmag, 2.0);                                                        
    
                        FloatS1D s11PhaseSerialComps = MATH.ComplexDivide(SSerial, cal2[*site]) ; //CDIV in Cartesian pairs to keep phase comparison +/-PI, returns m/p
                        double s11phaseSerialDelta = (180.0 / M_PI) * MATH.ATan2((FloatS)s11PhaseSerialComps[1], (FloatS)s11PhaseSerialComps[0]);
                        serialPhase2[freq] = s11phaseSerialDelta;                                                         
    
    //                  std::cout << ">>>>>> cal2[*site].GetSize() = " << cal2[*site].GetSize() << ", cal2 = " << cal2 << std::endl
    //                         << "       S.GetSize() = " << S.GetSize() << ", S = " << S << std::endl
    //                            << "       SSerial.GetSize() = " << SSerial.GetSize() << ", SSerial = " << SSerial << std::endl
    //                            << "       s11phaseDelta       = " << s11phaseDelta << std::endl
    //                            << "       s11phaseSerialDelta = " << s11phaseSerialDelta << std::endl;
                    }
                    
                    
                    for (int freqIndex = 0; freqIndex < numFreq; freqIndex++)
                    {
                        if(verboseLevel() >= 4)
                            std::cout << "freq: " << frequencies[freqIndex] << std::endl;
                            
                        VERBOSE_CHECK_CLOSE((PinML)pins[cur_pin], 0.0, measPhase2[freqIndex],   25);
                        VERBOSE_CHECK_CLOSE((PinML)pins[cur_pin], 0.0, serialPhase2[freqIndex], 25);
    //                  std::cout << "--------------freqIndex = " << freqIndex << "--------------" << std::endl;
    //                  std::cout << "    measPhase2[freqIndex]         = " << measPhase2[freqIndex]        << std::endl;
    //                  std::cout << "    serialPhase2[freqIndex]       = " << serialPhase2[freqIndex]      << std::endl;
                    }
                    VERBOSE(RF.DeleteSetup("Vector1PortListSerial"));
                }
            }
        }
    }
    RunTime.SetActiveSites(allSites);
}

//--------------------------------------------------------------------------------------------------
//  Vector 1 Port multiple sites enabled
//--------------------------------------------------------------------------------------------------
TEST(Test_Vector1PortMultiSite)
{
    /*
    Compares parallel vector 1 port measurements done with multiplie active sites against measurements taken 
    serially with only 1 site enabled at a time.
    */
    PrintTestName();
    
    Sites allSites = ActiveSites;
    Sites currSites = allSites; 
    int numActiveSites = ActiveSites.GetNumSites();

    for(int freqRange = 0; freqRange < 2; ++freqRange)
    {
        // build frequency list 
        FloatS1D frequencies;
        
        if(!freqRange)
            frequencies = (double[]){300e6, 400e6, 500e6, 599e6}; 
        else if(limitTo6GHz)
            frequencies = (double[]){600e6, 1e9, 2e9, 3e9, 4e9, 5e9, 6e9};
        else
            frequencies = (double[]){600e6, 1e9, 2e9, 3e9, 4e9, 5e9, 6e9, 7e9, 8e9, 8.5e9};
        
        int numFreq = frequencies.GetSize();
        
        PinML pins = pina + pinA + pinB;
        FloatM1D msr;
        FloatM1D msrSerial;
        FloatM1D measPhase2(numFreq);
        FloatM1D serialPhase2(numFreq);
        RFResourceModeS mode;
        // Skip RF_GEN_PER_PORT tests for system with one generator  
        int modeNumStart = 0;
        if (numGens < 2) modeNumStart = 2;
        
        for(int cur_pin = 0; cur_pin < pins.GetNumPins(); ++cur_pin)
        {
            for(int mode_num = modeNumStart; mode_num < 3; ++mode_num) // mode_num 0/1 GenPerPort for buddySites[0/1], mode_num 2 for split
            {          
                //do parallel measure first, compare it to cal std
                if (numActiveSites <= 2 && mode_num == 1) //Skip SITE_3 and SITE_4 for 2 Site setup
                    continue;
                if (mode_num == 2) { 
                    mode = RF_GEN_SPLIT;
                    currSites = allSites;
                } else  {
                    mode = RF_GEN_PER_PORT;
                    currSites = buddySites[mode_num]; //GPP for mode_num 0 and 1
                }
                
                RunTime.SetActiveSites(currSites);

                VERBOSE(RF.DefineSetup("Vector1PortMultiSite", pins[cur_pin], RF_MEASURE_VECTOR, mode));
                VERBOSE(RF.ResolveSetup("Vector1PortMultiSite"));
                VERBOSE(RF.SelectSetup("Vector1PortMultiSite"));
                // connect 75Ohm
                if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pins[cur_pin], RF_AUTOCAL_75OHM));
                
                VERBOSE(RF.SetMeasure1PortVector(pins[cur_pin], 2.0, frequencies, 0, 1));
                VERBOSE(RF.Prepare());
                VERBOSE(RF.StartMeasure(pins[cur_pin]));
                VERBOSE(RF.Wait(pins[cur_pin]));
                 
                VERBOSE(RF.Read1PortVector(pins[cur_pin], RF_VECTOR_CARTESIAN, msr, FloatM1D(numFreq*2, 0.1)));             
                
                VERBOSE(RF.Terminate(pins[cur_pin]));                        
                //now do each serial measure, compare it to the parallel    
                for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si)    
                {               
                    RunTime.SetActiveSites(*si);
                                
                    // connect 75Ohm
                    if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard(pins[cur_pin], RF_AUTOCAL_75OHM));
                   
                    VERBOSE(RF.SetMeasure1PortVector(pins[cur_pin], 2.0, frequencies, 0, 1));
                    VERBOSE(RF.Prepare());
                    VERBOSE(RF.StartMeasure(pins[cur_pin]));
                    VERBOSE(RF.Wait(pins[cur_pin]));
                    
                    RunTime.SetActiveSites(currSites);
                }   
                        
                VERBOSE(RF.Read1PortVector(pins[cur_pin], RF_VECTOR_CARTESIAN, msrSerial, FloatM1D(numFreq*2, 0.1)));
                        
                for (int freq = 0; freq < numFreq; freq++)
                {  
                    FloatM1D cal;
                    VERBOSE(RF.ReadAutoCalLoadBoardFactors(pins[cur_pin], RF_AUTOCAL_75OHM, frequencies[freq], cal, FloatM1D(numFreq*2, 0.1)));
                    FloatM stdS11mag = cal[0] * cal[0] + cal[1] * cal[1];
                    FloatM1D cal2 = cal.Slice(0, 1);

                    // calculate measure magnitude
                    FloatM1D S = msr.Slice(freq * 2, freq * 2 + 1);
                    FloatM msrMag = S[0] * S[0] + S[1] * S[1];
        
                    //calculate measured vs expected impedance
                    FloatM Zmeas = 10.0*MATH.Log(((1+MATH.Sqrt(msrMag))/(1-MATH.Sqrt(msrMag))*50.0)+1e-21);
                    FloatM Zstd = 10.0*MATH.Log((1+MATH.Sqrt(stdS11mag))/(1-MATH.Sqrt(stdS11mag))*50.0+1e-21);
                    
                    VERBOSE_CHECK_CLOSE(pins[cur_pin], Zstd, Zmeas, 2.0);
                    
                    // calculate serial measure magnitude
                    FloatM1D SSerial = msrSerial.Slice(freq * 2, freq * 2 + 1);
                    FloatM msrSerialMag = SSerial[0] * SSerial[0] + SSerial[1] * SSerial[1];
                    
                    if(verboseLevel() >= 3)
                        std::cout << "mode: " << mode << ", freq: " << frequencies[freq] << std::endl;
                    
                    VERBOSE_CHECK_CLOSE(pins[cur_pin], msrMag, msrSerialMag, 2.0);
                    
                    //MATH.ATan2 doesnt like multisite arguments for some reason
                    for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
                    {
                        FloatS1D s11PhaseComps = MATH.ComplexDivide(S[*si], cal2[*si]); //CDIV in Cartesian pairs to keep phase comparison +/-PI, return m/p
                        double s11phaseDelta = (180.0 / M_PI) * MATH.ATan2((FloatS)s11PhaseComps[1], (FloatS)s11PhaseComps[0]);
                        measPhase2[*si][freq] = s11phaseDelta;

                        FloatS1D s11PhaseSerialComps = MATH.ComplexDivide(SSerial[*si], cal2[*si]) ; //CDIV in Cartesian pairs to keep phase comparison +/-PI, returns m/p
                        double s11phaseSerialDelta = (180.0 / M_PI) * MATH.ATan2((FloatS)s11PhaseSerialComps[1], (FloatS)s11PhaseSerialComps[0]);
                        serialPhase2[*si][freq] = s11phaseSerialDelta;                                                         
                    }             
                }
                
                VERBOSE_CHECK_CLOSE((PinML)pins[cur_pin], 0.0, measPhase2,   25);
                VERBOSE_CHECK_CLOSE((PinML)pins[cur_pin], 0.0, serialPhase2, 35);
                //    std::cout << "--------------cur_pin = " << cur_pin << ", mode_num = " << mode_num << "--------------" << std::endl;
                //    std::cout << "    measPhase2         = " << measPhase2        << std::endl;
                //    std::cout << "    serialPhase2       = " << serialPhase2      << std::endl;
                VERBOSE(RF.DeleteSetup("Vector1PortMultiSite"));               
            }
        }
    }
    RunTime.SetActiveSites(allSites);
}

//--------------------------------------------------------------------------------------------------
//  Vector 1 Port 4 port parallel measurments
//--------------------------------------------------------------------------------------------------
TEST(Test_Vector1Port4Parallel)
{
    /*
    TODO: tests 1 port measurements with 4 ports measuring in parallel. Need dual brick to use.
    */    
    PrintTestName();

    PinM pin1 = pina;
	PinM pin3 = pinA;
	PinM pin5 = pinb;
	PinM pin7 = pinB;	

	PinML pins = pin1 + pin3 + pin5 + pin7;
	//PinML pins15 = pin1 + pin3;
	//PinML pins37 = pin5 + pin7;
	
    //Site Variables
    Sites allSites = ActiveSites;
	
    //RF.DefineSetup("setup1", pins15, RF_MEASURE_VECTOR, RF_GEN_SPLIT);
    //RF.ResolveSetup("setup1");
    for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) 
    {
        SITE currSite(*str);
        RunTime.SetActiveSites(currSite);

        RF.DefineSetup("setup1", pins, RF_MEASURE_VECTOR, RF_GEN_SPLIT);
        RF.ResolveSetup("setup1");
        
        RF.SelectSetup("setup1");
        //RF.SelectSetup("setup2");
        
        //PinML pins = pins15 + pins37;
        
        // connect 75Ohm
        if (!isSim()) RF.ConnectAutoCalLoadBoard(pins, RF_AUTOCAL_75OHM);
        if (!isSim()) TIME.Wait(ALBConnectDelay);
        // maxFreq is either 8.5e9 or 6.0e9
        double startFreq = 600e6;
        double stepFreq = 200e6;
        double maxFreq = 8.5e9;
        int numFreq = 41;
        if (limitTo6GHz) {
            maxFreq = 6e9;
            numFreq = 28;  // stop at 6GHz
        }      
        FloatS1D frequencies(numFreq); 
        int index = 0;
        for(FloatS freq = startFreq; freq <= maxFreq; freq += stepFreq, ++index)
        {
            frequencies[index] = freq;
        }
        if (!limitTo6GHz)
        frequencies[40] = 8.5e9;
        
        RF.SetMeasure1PortVector(pins, -5.0, frequencies, 0, 1);
        RF.Prepare();
        RF.StartMeasure(pins);
        RF.Wait(pins);
        
        // read back data
        FloatM2D msr;   
        RF.Read1PortVector(pins, RF_VECTOR_CARTESIAN, msr, UTL_VOID);
                
        CHECK_EQUAL(pins.GetNumPins()*frequencies.GetSize()*2, msr.GetSize());
        
        RF.DeleteSetup("setup1");
        RF.DeleteSetup("setup2");
        
        for (int cur_pin = 0; cur_pin < pins.GetNumPins(); ++cur_pin)
        {           
            RF.DefineSetup("setup", pins[cur_pin], RF_MEASURE_VECTOR);
            RF.ResolveSetup("setup");
            RF.SelectSetup("setup");
            // connect 75Ohm
            if (!isSim()) RF.ConnectAutoCalLoadBoard(pins[cur_pin], RF_AUTOCAL_75OHM);
            if (!isSim()) TIME.Wait(ALBConnectDelay);
        
            RF.SetMeasure1PortVector(pins[cur_pin], -5.0, frequencies, 0, 16);
            RF.Prepare();
            RF.StartMeasure(pins[cur_pin]);
            RF.Wait(pins[cur_pin]);
        
            FloatM1D msrPin;   
            RF.Read1PortVector(pins[cur_pin], RF_VECTOR_CARTESIAN, msrPin, UTL_VOID);
        
            for(int freq = 0; freq < numFreq; ++freq)
            {
                printf("freq, level, pin, mode----- %5.3fGHz ---------------*%fdB*---------------------", 
                    frequencies[freq]/1e9, -5.0);
                std::cout << pins[cur_pin].GetText() << "-----" << std::endl;   
                // calculate expected magnitude
                FloatM1D cal;
                RF.ReadAutoCalLoadBoardFactors(pins[cur_pin], RF_AUTOCAL_75OHM, frequencies[freq], cal, UTL_VOID);
                double stdS11mag = cal[currSite][0] * cal[currSite][0] + cal[currSite][1] * cal[currSite][1];
        
                // calculate measure magnitude
                FloatS1D S = msr[currSite][cur_pin].Slice(freq * 2, freq * 2 + 1);
                double S11mag = S[0] * S[0] + S[1] * S[1];
                
                //calculate measured vs expected impedance
                double Zmeas = 10.0*log10(((1+sqrt(S11mag))/(1-sqrt(S11mag))*50.0)+1e-21);
                double Zstd = 10.0*log10((1+sqrt(stdS11mag))/(1-sqrt(stdS11mag))*50.0+1e-21);
                
                CHECK_CLOSE(0.0, Zmeas-Zstd, 1.0);
                
                //calculate measured vs expected phase
                double S11phase = MATH.ATan2((FloatS)S[1], (FloatS)S[0]);
                double S11phasedeg = S11phase*(180/3.14159269);
                double stdS11phase = MATH.ATan2((FloatS)cal[currSite][1], (FloatS)cal[currSite][0])*(180/3.14159269);
                
                CHECK_CLOSE(0.0, S11phasedeg-stdS11phase, 25.0);
                
                //calculate each serially measurement and compare to parallel
                FloatS1D SSerial = msrPin[currSite].Slice(freq * 2, freq * 2 + 1);
                   
                double S11Serialmag = SSerial[0] * SSerial[0] + SSerial[1] * SSerial[1];
                double S11Serialphase = MATH.ATan2((FloatS)SSerial[1], (FloatS)SSerial[0]);
                double S11Serialphasedeg = S11Serialphase*(180/3.14159269);
                
                CHECK_CLOSE(0.0, S11mag-S11Serialmag, 0.2);
                CHECK_CLOSE(0.0, S11phasedeg-S11Serialphasedeg, 5.0);
                                         
            }
            RF.DeleteSetup("setup");
        }
    }//SiteIter
    RunTime.SetActiveSites(allSites);
}

//--------------------------------------------------------------------------------------------------
//  Vector 2 Port Basic
//--------------------------------------------------------------------------------------------------
TEST(Test_Vector2PortAPI)
{
    /* 
    Tests 2 port vector measurements by comparing results to the 10 dB autocal standard,
    similar to verify, using different combinations of arguments in the RF.Read2PortVector API.
    */
	PrintTestName();
    if (numGens < 2) {
        std::cout << "The test is skipping as there is only one generator available" << std::endl;
        return;
    }
    if (isSim()) return;  // will be enable when SPR for sim support is ready
        
    Sites allSites = ActiveSites;
    
    if (!isExhaustiveTests) { //Only test 1st site unless exhaustive
        RunTime.SetActiveSites(*ActiveSites.Begin());
    }
    for (SiteIter site(ActiveSites.Begin()); !site.End(); ++site) 
    {
        RunTime.SetActiveSites(*site);
        SITE const currSite(*site);
        
        //the verify lambda function mimics what 2 port verify does in dcv. This will be called with various combinations of arguments to verify 
        //functionality of each argument that's not checked in dcv.
        std::function<void(PinML pin1, PinML pin2, FloatS level, FloatS DUTGain, FloatS1D frequencies, FloatS resBand, FloatS wait, StringS testName, RFResourceModeS ResourceMode)> verify;
                    
        verify = [&](PinML pin1, PinML pin2, FloatS level, FloatS DUTGain, FloatS1D frequencies, FloatS resBand, FloatS wait, StringS testName, RFResourceModeS ResourceMode = RF_GEN_PER_PORT)->void
        {    
            if(verboseLevel() >= 3)
                std::cout << "Vector 2 port subtest: " << testName << " START" << std::endl;
            
            int numFreq = frequencies.GetSize();
            
            // define setup
            VERBOSE(RF.DefineSetup("Vector2PortBasic", pin1, pin2, RF_MEASURE_VECTOR, ResourceMode));
            VERBOSE(RF.ResolveSetup("Vector2PortBasic"));
            VERBOSE(RF.SelectSetup("Vector2PortBasic"));
            // connect 10dB
            VERBOSE(RF.ConnectAutoCalLoadBoard(pin1, pin2, RF_AUTOCAL_THRU_10DB));
            TIME.Wait(0.1);//Switch settling
                    
            // perform measurement
            VERBOSE(RF.SetMeasure2PortVector(pin1, pin2, level, DUTGain, frequencies, resBand, 1, wait));
            VERBOSE(RF.Prepare());
            VERBOSE(RF.StartMeasure(pin1));
            VERBOSE(RF.Wait(pin1));

            //autocal cant support parallel measurements so just make sure a measurement can be made and exit
            if(testName == "List" || testName == "Low freq List")
            {
                FloatM2D msr;
                VERBOSE(RF.Read2PortVector(pin1, pin2, RF_VECTOR_CARTESIAN, msr, UTL_VOID));
                VERBOSE_CHECK_EQUAL(pin1, 2 * frequencies.GetSize() * 8, msr.GetSize());
                RF.DeleteSetup("Vector2PortBasic");
                return;
            }
            
            // read back data
            FloatM1D msr;
            FloatM1D msrLogPolar;
            FloatM1D msrPolar;
            
            VERBOSE(RF.Read2PortVector(pin1[0], pin2[0], RF_VECTOR_CARTESIAN, msr, UTL_VOID));
    
            VERBOSE_CHECK_EQUAL(pin1, frequencies.GetSize()*8, msr.GetSize());   
            
            //autocal doesnt support parallel measurements so just make sure a measurement can be made and exit
            if(testName == "Multisite" || testName == "Low freq Multisite")
            {
                RF.DeleteSetup("Vector2PortBasic");
                return;
            }
            
            //only check the different data types once for the basic verify measurement
            if(testName == "Basic" || testName == "Low freq Basic")
            {
                VERBOSE(RF.Read2PortVector(pin1[0], pin2[0], RF_VECTOR_LOG_POLAR, msrLogPolar, UTL_VOID));
                VERBOSE(RF.Read2PortVector(pin1[0], pin2[0], RF_VECTOR_POLAR, msrPolar, UTL_VOID));           
                VERBOSE_CHECK_EQUAL(pin1, frequencies.GetSize()*8, msrLogPolar.GetSize());
                VERBOSE_CHECK_EQUAL(pin1, frequencies.GetSize()*8, msrPolar.GetSize());          
            }
    
            FloatS1D measphase21_2(numFreq);
            FloatS1D measphase12_2(numFreq);
            
            // for all frequencies
            for (int freqIndex = 0; freqIndex < numFreq; freqIndex++)
            {
            
                if(verboseLevel() >= 4)
                    printf("2 port basic test, freq = %f\n", frequencies[freqIndex]);
                // calculate expected magnitude
                FloatM1D cal;
                                        
                VERBOSE(RF.ReadAutoCalLoadBoardFactors(pin1[0], pin2[0], RF_AUTOCAL_THRU_10DB, frequencies[freqIndex], cal, UTL_VOID));
                double stdS11mag = cal[currSite][0] * cal[currSite][0] + cal[currSite][1] * cal[currSite][1];
                double stdS21mag = cal[currSite][2] * cal[currSite][2] + cal[currSite][3] * cal[currSite][3];
                double stdS12mag = cal[currSite][4] * cal[currSite][4] + cal[currSite][5] * cal[currSite][5];
                double stdS22mag = cal[currSite][6] * cal[currSite][6] + cal[currSite][7] * cal[currSite][7];
        
                // calculate measure magnitude
                FloatS1D S = msr[currSite].Slice(freqIndex * 8, freqIndex * 8 + 7);
                double S11mag = S[0] * S[0] + S[1] * S[1];
                double S21mag = S[2] * S[2] + S[3] * S[3];
                double S12mag = S[4] * S[4] + S[5] * S[5];
                double S22mag = S[6] * S[6] + S[7] * S[7];
                        
                //calculate measured vs expected impedance as a Figure of Merit
                //  (return loss can't just use dB delta as too small to be meaningful)
                double Zmeas11 = 10.0*log10(((1+sqrt(S11mag))/(1-sqrt(S11mag))*50.0)+1e-21);
                double Zstd11  = 10.0*log10((1+sqrt(stdS11mag))/(1-sqrt(stdS11mag))*50.0+1e-21);        
                double Zmeas22 = 10.0*log10(((1+sqrt(S22mag))/(1-sqrt(S22mag))*50.0)+1e-21);
                double Zstd22  = 10.0*log10((1+sqrt(stdS22mag))/(1-sqrt(stdS22mag))*50.0+1e-21);
    
                //calculate insertion loss vs expected deltas in dB
                double SdBmeas21 = 10.0*log10(S21mag    +1e-21);
                double SdBstd21  = 10.0*log10(stdS21mag +1e-21);
                double SdBmeas12 = 10.0*log10(S12mag    +1e-21);
                double SdBstd12  = 10.0*log10(stdS12mag +1e-21);
                
                //check measured vs expected impedance
                VERBOSE_CHECK_CLOSE(pin1, Zstd11, Zmeas11, 2.0 );
                VERBOSE_CHECK_CLOSE(pin1, SdBstd21, SdBmeas21, 1.25 );
                VERBOSE_CHECK_CLOSE(pin2, SdBstd12, SdBmeas12, 1.25 );
                VERBOSE_CHECK_CLOSE(pin2, Zstd22, Zmeas22, 2.0 );
                
                //calculate measured vs expected phase        
                double S21phase    = MATH.ATan2((FloatS)S[3], (FloatS)S[2]);
                double stdS21phase = MATH.ATan2((FloatS)cal[currSite][3], (FloatS)cal[currSite][2]);//*(180/3.14159269);
                double S12phase    = MATH.ATan2((FloatS)S[5], (FloatS)S[4]);
                double stdS12phase = MATH.ATan2((FloatS)cal[currSite][5], (FloatS)cal[currSite][4]);//*(180/3.14159269);
    
                FloatM1D cal8 = cal.Slice(0, 7);
                FloatS1D sPhaseComps = MATH.ComplexDivide(S, cal8[*site]); //CDIV in Cartesian pairs to keep phase comparison +/-PI, return m/p
                double s21phaseDelta = (180.0 / M_PI) * MATH.ATan2((FloatS)sPhaseComps[3], (FloatS)sPhaseComps[2]);
                double s12phaseDelta = (180.0 / M_PI) * MATH.ATan2((FloatS)sPhaseComps[5], (FloatS)sPhaseComps[4]);
                measphase21_2[freqIndex] = s21phaseDelta;
                measphase12_2[freqIndex] = s12phaseDelta;   
    
                //check result types of read against hand calculations
                if(testName == "Basic" || testName == "Low freq Basic")
                {        
                    FloatS1D SLogPolar = msrLogPolar[currSite].Slice(freqIndex * 8, freqIndex * 8 + 7);
                    FloatS1D SPolar    = msrPolar[currSite].Slice(freqIndex * 8, freqIndex * 8 + 7);        
                    
                    double logmag11 = 10*log10(S11mag+1e-21);
                    double mag11 = sqrt(S11mag);
                    double logmag21 = 10*log10(S21mag+1e-21);
                    double mag21 = sqrt(S21mag);              
                    double logmag12 = 10*log10(S12mag+1e-21);
                    double mag12 = sqrt(S12mag);   
                    double logmag22 = 10*log10(S22mag+1e-21);
                    double mag22 = sqrt(S22mag);            
                    
                    //check hand calculated Log_Magnitude and phase are the same as read back from RF_VECTOR_LOG_POLAR
                    VERBOSE_CHECK_EQUAL(pin1, logmag11, SLogPolar[0]);
                    VERBOSE_CHECK_EQUAL(pin1, logmag21, SLogPolar[2]);
                    VERBOSE_CHECK_EQUAL(pin1, S21phase, SLogPolar[3]);                       
                    VERBOSE_CHECK_EQUAL(pin2, logmag12, SLogPolar[4]);
                    VERBOSE_CHECK_EQUAL(pin2, S12phase, SLogPolar[5]);
                    VERBOSE_CHECK_EQUAL(pin2, logmag22, SLogPolar[6]);
                    
                    //check hand calculated Magnitude and phase are the same as read back from RF_VECTOR_POLAR
                    VERBOSE_CHECK_EQUAL(pin1, mag11, SPolar[0]);
                    VERBOSE_CHECK_EQUAL(pin1, mag21, SPolar[2]);
                    VERBOSE_CHECK_EQUAL(pin1, S21phase, SPolar[3]);                       
                    VERBOSE_CHECK_EQUAL(pin2, mag12, SPolar[4]);
                    VERBOSE_CHECK_EQUAL(pin2, S12phase, SPolar[5]);
                    VERBOSE_CHECK_EQUAL(pin2, mag22, SPolar[6]);             
                }         
            }
            
            VERBOSE_CHECK_CLOSE(pin1, 0.0, measphase21_2, 30);
    //      std::cout << "--------------Test_Vector2PortAPI, testName = " << testName << "----------------" << std::endl;
    //      std::cout << "    measphase21_2      = " << measphase21_2     << std::endl;
            
            VERBOSE_CHECK_CLOSE(pin2, 0.0, measphase12_2, 10);
    //      std::cout << "--------------Test_Vector2PortAPI, testName = " << testName << "----------------" << std::endl;
    //      std::cout << "    measphase12_2      = " << measphase12_2     << std::endl;
    
            // clean up
            RF.DeleteSetup("Vector2PortBasic");
    
            if(verboseLevel() >= 3)
                std::cout << "Vector 2 port subtest: " << testName << " END" << std::endl;
        };
        
        //lambda signature for reference
        //verify (PinML pin1, PinML pin2, FloatS level, FloatS DUTGain, FloatS1D frequencies, FloatS resBand, FloatS wait, StringS testName)
        
        //declare general use frequency data structures
        FloatS1D frequencies = (double[]){6e8, 1e9, 2e9, 4e9, 6e9, 8e9};
        FloatS1D reverseFrequencies = (double[]){8e9, 6e9, 4e9, 2e9, 1e9, 6e8};
        FloatS1D frequencies6GHz = (double[]){6e8, 1e9, 2e9, 4e9, 6e9};
        FloatS1D reverseFrequencies6GHz = (double[]){6e9, 4e9, 2e9, 1e9, 6e8};
        FloatS1D lowFrequencies = (double[]){300e6, 350e6, 400e6, 450e6, 500e6, 550e6, 599e6};
        
        FloatS1D shortFrequencies = (double[]){2e9, 4e9};
        
        //declare frequency list to be the same as the standard DCV list
        // maxFreq is either 8.5e9 or 6.0e9
        double startFreq = 600e6;
        double stepFreq = 200e6;
        double maxFreq = 8.5e9;
        int numFreq = 41;
        if (limitTo6GHz) {
            maxFreq = 6e9;
            numFreq = 28;  // stop at 6GHz
        }      
        FloatS1D longFrequencies(numFreq); 
        int index = 0;
        for(FloatS freq = startFreq; freq <= maxFreq; freq += stepFreq, ++index)
        {
            longFrequencies[index] = freq;
        }
        if (!limitTo6GHz)
            longFrequencies[40] = 8.5e9;  
            
        double runtime = 0.0;  
        
    //  double freq = 600e6;
    //  for(int i = 0; i < numFreq; ++i)
    //  {
    //        longFrequencies[i] = freq;
    //        i == numFreq - 2 ? freq += 100e6 : freq += 200e6;
    //  }
        
        //basic 2 port verify measuremnts, one forward and one reverse
        if(verboseLevel() >= 4)
            printf("2 port basic test, Gen Per Port\n");
        verify(pina, pinA, -5, 0.0, longFrequencies, 0, 0.0, "Basic", RF_GEN_PER_PORT);
        verify(pina, pinA, -5, 0.0, lowFrequencies, 0, 0.0, "Basic low freqs", RF_GEN_PER_PORT);
        verify(pina, pinA, -5, 0.0, (limitTo6GHz) ? reverseFrequencies6GHz : reverseFrequencies, 0, 0.0, "Basic Reverse", RF_GEN_PER_PORT);
    
        //verify multiple levels
        if(verboseLevel() >= 4)
            printf("2 port multiple levels, Gen Per Port\n");
        FloatS1D levels = (double[]){-25.0, -10.0, -7.0, -4.0, 5.0};
        for(int i = 0; i < levels.GetSize(); ++i)
        {   
            verify(pina, pinA, levels[i], 0.0, (limitTo6GHz) ? frequencies6GHz : frequencies, 0, 0.0, "Level " + ((FloatS)levels[i]).GetText(), RF_GEN_PER_PORT);
            verify(pina, pinA, levels[i], 0.0, lowFrequencies, 0, 0.0, "Low freq Level " + ((FloatS)levels[i]).GetText(), RF_GEN_PER_PORT);
        }
        
        //verify each resolution bandwidth
        if(verboseLevel() >= 4)
            printf("2 port RBWs, Gen Per Port\n");
        FloatS1D resbands = (double[]){0, 100000, 30000, 10000, 3000, 1000, 300, 100};    
        for(int i = 0; i < resbands.GetSize(); ++i)
        { 
            verify(pina, pinA, -5, 0.0, shortFrequencies, resbands[i], 0.0, "ResBand " + ((FloatS)resbands[i]).GetText(), RF_GEN_PER_PORT);
            verify(pina, pinA, -5, 0.0, lowFrequencies, resbands[i], 0.0, "Low freq ResBand " + ((FloatS)resbands[i]).GetText(), RF_GEN_PER_PORT);
        }
        
        //verify various dut gain values; values that will result various combinations of measurement pathsin the driver.   
        if(verboseLevel() >= 4)
            printf("2 port Ranging & DUT Gainst\n");
        verify(pina, pinA, -10, 3.0, FloatS1D(1, 2e9), 0, 0.0, "DUTGain 3.0, path 7-7", RF_GEN_PER_PORT);
        verify(pina, pinA, -10, 3.0, FloatS1D(1, 3e9), 0, 0.0, "DUTGain 3.0, path 6-7", RF_GEN_PER_PORT);
        verify(pina, pinA, -7, -3.0, FloatS1D(1, 3e9), 0, 0.0, "DUTGain -3.0, path 7-6", RF_GEN_PER_PORT);
        verify(pina, pinA, -7, -3.0, FloatS1D(1, 4e9), 0, 0.0, "DUTGain -3.0, path 6-6", RF_GEN_PER_PORT);
        verify(pina, pinA, -10, 3.0, lowFrequencies, 0, 0.0, "Low freq DUTGain 3.0, path 6-7", RF_GEN_PER_PORT);
        verify(pina, pinA, -7, -3.0, lowFrequencies, 0, 0.0, "Low freq DUTGain -3.0, path 7-6", RF_GEN_PER_PORT);    
        verify(pina, pinA, -16, 10.0, (limitTo6GHz) ? frequencies6GHz : frequencies, 0, 0.0, "DUTGain 10.0, sweep up", RF_GEN_PER_PORT); 
        verify(pina, pinA, 0, -10.0, (limitTo6GHz) ? reverseFrequencies6GHz : reverseFrequencies, 0, 0.0, "DUTGain -10.0, sweep down", RF_GEN_PER_PORT);
        
        //verify wait time. Time each measurement and check that the sum off additional wait times matches measured time.
        double baseTime;
        double waitTime;
        TIME.StartTimer();
        verify(pina, pinA, -5, 0.0, (limitTo6GHz) ? frequencies6GHz : frequencies, 0, 0, "Wait 0", RF_GEN_PER_PORT);     
        baseTime = TIME.StopTimer();
        FloatS1D waits = (double[]){0.2, 0.4, 0.6, 0.8, 1};
            
        for(int i = 0; i < waits.GetSize(); ++i)
        {
            TIME.StartTimer(); 
            verify(pina, pinA, -5, 0.0, (limitTo6GHz) ? frequencies6GHz : frequencies, 0, waits[i], "Wait " + ((FloatS)waits[i]).GetText(), RF_GEN_PER_PORT);
            waitTime = TIME.StopTimer();
            VERBOSE_CHECK_CLOSE((PinML)pina, waits[i] * ((limitTo6GHz) ? frequencies6GHz.GetSize() : frequencies.GetSize()), waitTime - baseTime, 12e-3);    
        }
              
        //verify a split mode measurement
        if(verboseLevel() >= 4)
            printf("2 port Split Modet\n");
        verify(pina, pinA, -5, 0.0, longFrequencies, 0, 0.0, "Split mode", RF_GEN_SPLIT);
        verify(pina, pinA, -5, 0.0, lowFrequencies, 0, 0.0, "Low freq Split mode", RF_GEN_SPLIT);
        
        //make sure we can make a measurement with lists of pins in parallel
        PinML pin1 = pina + pinc;
        PinML pin2 = pinA + pinC;
        //verify(pin1, pin2, -5, 0.0, (limitTo6GHz) ? frequencies6GHz : frequencies, 0, 0.0, "List", RF_GEN_SPLIT);
        verify(pin1, pin2, -5, 0.0, lowFrequencies, 0, 0.0, "Low freq List", RF_GEN_SPLIT);
     
         if(verboseLevel() >= 4)
            printf("2 port Gen Split Vector\n");
        verify(pin1, pin2, -5, 0.0, (limitTo6GHz) ? frequencies6GHz : frequencies, 0, 0.0, "List", RF_GEN_SPLIT_VECTOR);
        verify(pin1, pin2, -5, 0.0, lowFrequencies, 0, 0.0, "Low freq List", RF_GEN_SPLIT_VECTOR);
    
        //RF_GEN_SPLIT_VECTOR
        verify(pina, pinA, -5, 0.0, longFrequencies, 0, 0.0, "Basic", RF_GEN_SPLIT_VECTOR);
        verify(pina, pinA, -5, 0.0, lowFrequencies, 0, 0.0, "Low freq Basic", RF_GEN_SPLIT_VECTOR);
        
        //make sure we can make a measurement with multisite pins in parallel
        //more site testing may be needed later once dual brick support is available
        RunTime.SetActiveSites(buddySites[0]);
        verify(pina, pinA, -5, 0.0, (limitTo6GHz) ? frequencies6GHz : frequencies, 0, 0.0, "Multisite", RF_GEN_SPLIT);
        verify(pina, pinA, -5, 0.0, lowFrequencies, 0, 0.0, "Low freq Multisite", RF_GEN_SPLIT);    
    } 
    RunTime.SetActiveSites(allSites);
}

TEST(Test_Vector2PortRaw)
{
    PrintTestName();
    if (isSim()) return;   // will be enable when SPR for sim support is ready
    /* 
    This test makes raw S parameter measurements using RF.Read2PortVector
    and calculates applies calfactors to them using hand calculations, then 
    these results are compared to calibrated vector measurement results from RF.Read2PortVector. 
    */
      
    Sites allSites = ActiveSites;
        
    // define pins
    PinML pin1 = pina;
    PinML pin2 = pinA;
    
    for (SiteIter site(ActiveSites.Begin()); !site.End(); ++site) 
    {
        RunTime.SetActiveSites(*site);
        RFResourceModeS ResourceMode;
        
        if(numGens < 2)
            ResourceMode = RF_GEN_SPLIT_VECTOR;
        else
            ResourceMode = RF_GEN_PER_PORT;
        
        for(int freqRange = 0; freqRange < 2; ++freqRange)
        {
            // build frequency list 
            FloatS1D frequencies;
            
            if(!freqRange)
                frequencies = (double[]){300e6, 350e6, 400e6, 450e6, 500e6, 550e6, 599e6}; 
            else if(limitTo6GHz)
                frequencies = (double[]){600e6, 1e9, 2e9, 3e9, 4e9, 5e9, 6e9};
            else
                frequencies = (double[]){600e6, 1e9, 2e9, 3e9, 4e9, 5e9, 6e9, 7e9, 8e9, 8.5e9};
            
            int numFreq = frequencies.GetSize();
            
            // define setup
            VERBOSE(RF.DefineSetup("Vector2PortBasic", pin1, pin2, RF_MEASURE_VECTOR, ResourceMode));
            VERBOSE(RF.ResolveSetup("Vector2PortBasic"));
            VERBOSE(RF.SelectSetup("Vector2PortBasic"));
            // connect 75Ohm
            VERBOSE(RF.ConnectAutoCalLoadBoard(pin1, pin2, RF_AUTOCAL_THRU_10DB)); 
            
            VERBOSE(RF.SetMeasure2PortVector(pin1, pin2, -5, frequencies, 0, 1));
            VERBOSE(RF.Prepare());
            VERBOSE(RF.StartMeasure(pin1));
            VERBOSE(RF.Wait(pin1));
            
            // read back data
            FloatM1D msr;
            FloatM1D msrRaw;        
            VERBOSE(RF.Read2PortVector(pin1[0], pin2[0], RF_VECTOR_CARTESIAN, msr, UTL_VOID));
            VERBOSE(RF.Read2PortVector(pin1[0], pin2[0], RF_VECTOR_CARTESIAN, RF_DATA_RAW, msrRaw, UTL_VOID));
            
            VERBOSE_CHECK_EQUAL(pin1, msr.GetSize(), msrRaw.GetSize());
            
            // loop all frequencies
            for (int freq = 0; freq < numFreq; freq++)
            {                     
                //data structures for the 12 error terms                         
                FloatM1D calValues;
                FloatS1D e00(2, 0.0);
                FloatS1D e11(2, 0.0);
                FloatS1D e10e01(2, 0.0);
                FloatS1D e10e32(2, 0.0);
                FloatS1D e30(2, 0.0);
                FloatS1D e22(2, 0.0);
                FloatS1D e33(2, 0.0);
                FloatS1D e22r(2, 0.0);
                FloatS1D e23e32(2, 0.0);
                FloatS1D e11r(2, 0.0);
                FloatS1D e23e01(2, 0.0);
                FloatS1D e03(2, 0.0);
                
                //data structures for S parameters with applied calfactors (calfactors are the error terms)
                FloatS1D S11act(2, 0.0);
                FloatS1D S21act(2, 0.0);
                FloatS1D S12act(2, 0.0);
                FloatS1D S22act(2, 0.0);
                
                //data structures for raw S parameters
                FloatS1D S11meas = msrRaw[*site].Slice(freq * 8, freq * 8 + 1);
                FloatS1D S21meas = msrRaw[*site].Slice(freq * 8 + 2, freq * 8 + 3);
                FloatS1D S12meas = msrRaw[*site].Slice(freq * 8 + 4, freq * 8 + 5);
                FloatS1D S22meas = msrRaw[*site].Slice(freq * 8 + 6, freq * 8 + 7);
                
                //read back the calfactors based on pins and frequency
                VERBOSE(RF.ReadCalFactors2PortVector(pin1[0], pin2[0], frequencies[freq], calValues));
                
                //populate error term structures accordingly
                e00[0] = calValues[*site][0];     e00[1] = calValues[*site][1];
                e11[0] = calValues[*site][2];     e11[1] = calValues[*site][3];
                e10e01[0] = calValues[*site][4];  e10e01[1] = calValues[*site][5];
                e33[0] = calValues[*site][6];     e33[1] = calValues[*site][7];
                e11r[0] = calValues[*site][8];    e11r[1] = calValues[*site][9];
                e23e32[0] = calValues[*site][10]; e23e32[1] = calValues[*site][11];
                e30[0] = calValues[*site][12];    e30[1] = calValues[*site][13];
                e03[0] = calValues[*site][14];    e03[1] = calValues[*site][15];
                e22[0] = calValues[*site][16];    e22[1] = calValues[*site][17];
                e10e32[0] = calValues[*site][18]; e10e32[1] = calValues[*site][19];
                e22r[0] = calValues[*site][20];   e22r[1] = calValues[*site][21];
                e23e01[0] = calValues[*site][22]; e23e01[1] = calValues[*site][23];
               
                // calculate actual S-parameters
                FloatS1D s11 = MATH.ComplexDivide(S11meas - e00, e10e01);   // (S11m - e00) / e10e01
                FloatS1D s22 = MATH.ComplexDivide(S22meas - e33, e23e32);   // (S22m - e33) / e23e32
                FloatS1D s21 = MATH.ComplexDivide(S21meas - e30, e10e32);   // (S21m - e30) / e10e32
                FloatS1D s12 = MATH.ComplexDivide(S12meas - e03, e23e01);   // (S12m - e03) / e23e01
                
                //array to add 1 to each real value, 0 to each imaginary value
                FloatS1D one = (double[]){1, 0};
                // Calculate Denominator
                FloatS1D td1 = one + MATH.ComplexMultiply(s11, e11);            // 1 + e11 * (S11m - e00) / e10e01
                FloatS1D td2 = one + MATH.ComplexMultiply(s22, e22r);           // 1 + e22r * (S22m - e33) / e23e32
                FloatS1D td3 = MATH.ComplexMultiply(e22, e11r);                 // e22 * e11r
                td3 = MATH.ComplexMultiply(td3, s12);                                           // e22 * e11r * (S12m-e03) / e23e01
                td3 = MATH.ComplexMultiply(td3, s21);                                           // e22 * e11r * (S12m-e03) / e23e01 * (S21m - e30) / e10e32
                FloatS1D den = MATH.ComplexMultiply(td1, td2) - td3;            // [1 + e11 * (S11m - e00) / e10e01] * [1 + e22r * (S22m - e33) / e23e32] - e22 * e11r * (S21m - e30) / e10e32 * (S12m - e03) / e23e01
                
                // Calculate S11act (S11 with calfactors applied)
                FloatS1D t1 = MATH.ComplexMultiply(s11, td2);                           // (S11m - e00) / e10e01 * (1 + e22r * (S22m - e33) / e23e32)
                FloatS1D t2 = MATH.ComplexMultiply(e22, s21);                           // e22 * (S21m - e30) / e10e32
                t2 = MATH.ComplexMultiply(t2, s12);                                             // e22 * (S21m - e30) / e10e32 * (S12m - e03) / e23e01
                S11act = MATH.ComplexDivide(t1 - t2, den);                              // ((S11m - e00) / e10e01 * (1 + e22r * (S22m - e33) / e23e32) - e22 * (S21m - e30) / e10e32 * (S12m - e03) / e23e01) / den
                
                // Calculate S21act (S21 with calfactors applied)
                S21act = one + MATH.ComplexMultiply(e22r - e22, s22);           // 1 + (e22r - e22) * (S22m-e33) / e23e32)
                S21act = MATH.ComplexMultiply(S21act, s21);                             // (1 + (e22r - e22) * (S22m-e33) / e23e32)) * (S21m - e30) / e10e32
                S21act = MATH.ComplexDivide(S21act, den);                                   // ((1 + (e22r - e22) * (S22m-e33) / e23e32)) * (S21m - e30) / e10e32) / den
                
                // Calculate S22act (S22 with calfactors applied)
                t1 = MATH.ComplexMultiply(s22, td1);                                            // (S22m - e33) / e23e32 * (1 + e11 * (S11m - e00) / e10e01)
                t2 = MATH.ComplexMultiply(e11r, s21);                                           // e11r * (S21m - e30) / e10e32
                t2 = MATH.ComplexMultiply(t2, s12);                                             // e11r * (S21m - e30) / e10e32 * (S12m - e03) / e23e01
                S22act = MATH.ComplexDivide(t1 - t2, den);                              // ((S22m - e33) / e23e32 * (1 + e11 * (S11m - e00) / e10e01) - e11r * (S21m - e30) / e10e32 * (S12m - e03) / e23e01) / den
                
                // Calculate S12act (S12 with calfactors applied)
                S12act = one + MATH.ComplexMultiply(e11 - e11r, s11);           // 1 + (e11 - e11r) * (S11m - e00) / e10e01
                S12act = MATH.ComplexMultiply(S12act, s12);                             // (1 + (e11 - e11r) * (S11m - e00) / e10e01) * (S12m - e03) / e23e01
                S12act = MATH.ComplexDivide(S12act, den);
                
                //extract S parameters from RF.Read2PortVector which automatically calculated calfactor application
                FloatS1D S11 = msr[*site].Slice(freq * 8, freq * 8 + 1);
                FloatS1D S21 = msr[*site].Slice(freq * 8 + 2, freq * 8 + 3);
                FloatS1D S12 = msr[*site].Slice(freq * 8 + 4, freq * 8 + 5);
                FloatS1D S22 = msr[*site].Slice(freq * 8 + 6, freq * 8 + 7);
                
                //compare hand calculated calibrated measurement to RF.Read2PortVecotr calibrated measurement
                VERBOSE_CHECK_EQUAL(pin1, S11[0], S11act[0]);
                VERBOSE_CHECK_EQUAL(pin1, S11[1], S11act[1]);
                VERBOSE_CHECK_EQUAL(pin1, S21[0], S21act[0]);
                VERBOSE_CHECK_EQUAL(pin1, S21[1], S21act[1]);
                VERBOSE_CHECK_EQUAL(pin1, S12[0], S12act[0]);
                VERBOSE_CHECK_EQUAL(pin1, S12[1], S12act[1]);
                VERBOSE_CHECK_EQUAL(pin1, S22[0], S22act[0]);
                VERBOSE_CHECK_EQUAL(pin1, S22[1], S22act[1]);
                 
            }
            VERBOSE(RF.DeleteSetup("Vector2PortBasic"));
        }
    }
    RunTime.SetActiveSites(allSites);
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SweptS Common Data
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace
{
    
    class SweptTest
    {
    public:
        
        std::string     subTestHeader;
        double          level;
        double          startFrequency;
        double          stopFrequency;
        double          stepFrequency;
        int             averages;
        double          DUTGain;  // 2-port only
        double          wait;  // 2-port only
        
        //constructor
        SweptTest(std::string subTestHeader, double level, double startFrequency, double stopFrequency, double stepFrequency, int averages, double DUTGain, double wait)
        {
            this->subTestHeader = subTestHeader;
            this->level = level;
            this->startFrequency = startFrequency;
            this->stopFrequency = stopFrequency;
            this->stepFrequency = stepFrequency;
            this->averages = averages;
            this->DUTGain = DUTGain;
            this->wait = wait;
        }
                
        //this is just to make checking each sweep name more readable
        bool headerContains(std::string sweepNameSubstring)
        {
            return subTestHeader.find(sweepNameSubstring) != string::npos;
        }
        
    };
    
    typedef std::list<SweptTest *> SweptTestList;
    
    void initList(SweptTestList& sweptTestData)
    {
        sweptTestData = {
            //            ---------------------------------- Input parameters -------------------------------------------, --- Output parameters ---
            //              subTestHeader,           level,  startFreq, stopFreq,       stepFreq, averages, DUTGain, wait
            
            //sweeps that naturally fall on the user grid we'll use user mode with
            new SweptTest( "UserCalSweep1",                0.0,   .600e9,    0.79e9,          5e6,        16,    0.0,     0.0),    
            new SweptTest( "UserCalSweep2",                0.0,   .600e9,    1.57e9,          5e6,        16,    0.0,     0.0),
            new SweptTest( "UserCalSweep3",                0.0,   .600e9,    1.96e9,          5e6,        16,    0.0,     0.0),
            new SweptTest( "UserCalSweep4",                0.0,   .600e9,    2.935e9,         5e6,        16,    0.0,     0.0),
            new SweptTest( "UserCalSweep5",                0.0,   .600e9,    5.08e9,          5e6,        16,    0.0,     0.0),
            
            //sweeps outside the default grid that we have calcfg entries to use actual user calibration on
            new SweptTest( "RealUserCalSweep1",               -11,     2e9,        2.2e9,              1e6,       16,   11.0,     0.0 ),
            new SweptTest( "RealUserCalSweep2",               0.0,     3e9,       3.19e9,            250e3,       16,    0.0,     0.0 ),
            new SweptTest( "RealUserCalSweep3",               0.0,     4e9,       4.04e9,            125e3,       16,    0.0,     0.0 ),
            new SweptTest( "RealUserCalSweep4",               0.0,     5e9,       5.01e9,             10e3,       16,    0.0,     0.0 ),
            
            //sweeps outside the default grid that we dont have calibration for. We can run these raw in user mode using an environment variable,
            //and test default grid mode on calibrated data to test interpolation
            new SweptTest( "CalSweep1",                0.0,  .600e9,    .640e9,         250e3,       16,    0.0,     0.0), 
            new SweptTest( "CalSweep2",                0.0,  .640e9,    .680e9,         125e3,       16,    0.0,     0.0),
            new SweptTest( "CalSweep3",                0.0,  .680e9,    .720e9,          50e3,       16,    0.0,     0.0),
            new SweptTest( "CalSweep4",                0.0,  .760e9,    .780e9,          25e3,       16,    0.0,     0.0),
            new SweptTest( "CalSweep5",                0.0,  .800e9,    .820e9,          10e3,       16,    0.0,     0.0),
            new SweptTest( "CalSweep6",                0.0,  .600e9,    .790e9,         500e3,       16,    0.0,     0.0),
            new SweptTest( "CalSweep7",                0.0,  .600e9,  .78975e9,         750e3,       16,    0.0,     0.0),
            new SweptTest( "CalSweep8",                0.0,     1e9,    1.19e9,         250e3,       16,    0.0,     0.0), 
            new SweptTest( "CalSweep9",                0.0,  1.19e9,    1.38e9,         125e3,       16,    0.0,     0.0),
            new SweptTest( "CalSweepA",                0.0,  1.38e9,    1.57e9,          50e3,       16,    0.0,     0.0),
            new SweptTest( "CalSweepB",                0.0,  1.57e9,    1.6e9,           25e3,       16,    0.0,     0.0),
            new SweptTest( "CalSweepC",               0.0,     2e9,    2.23e9,            1e6,       16,    0.0,     0.0),
            new SweptTest( "CalSweepD",               0.0,     3e9,    3.38e9,            1e6,       16,    0.0,     0.0),
            new SweptTest( "CalSweepE",               0.0,     4e9,       5e9,            1e6,       16,    0.0,     0.0),
            
            //2 port only sweeps to test dut gain parameter
            new SweptTest( "DUTGainSweep1",                -10,   .600e9,    (limitTo6GHz)? 6e9 : 8.50e9,          5e6,        16,    3.0,     0.0 ),
            new SweptTest( "DUTGainSweep2",                 -7,   .600e9,    (limitTo6GHz)? 6e9 : 8.50e9,          5e6,        16,   -3.0,     0.0),
            new SweptTest( "DUTGainSweep3",                -16,   .600e9,    (limitTo6GHz)? 6e9 : 8.50e9,          5e6,        16,   10.0,     0.0),
            new SweptTest( "DUTGainSweep4",                0.0,   .600e9,    (limitTo6GHz)? 6e9 : 8.50e9,          5e6,        16,  -10.0,     0.0),
            
            //small sweep sets
            new SweptTest( "SmallSweep1",                0.0,  5e9,    5.0005e9,         250e3,       16,    0.0,     0.0),
            new SweptTest( "SmallSweep2",                0.0,  5e9,    5.0005e9,         125e3,       16,    0.0,     0.0),
            new SweptTest( "SmallSweep3",                0.0,  5e9,    5.0005e9,          50e3,       16,    0.0,     0.0),
            new SweptTest( "SmallSweep4",                0.0,  5e9,    5.0005e9,          25e3,       16,    0.0,     0.0),
            new SweptTest( "SmallSweep5",                0.0,  5e9,    5.0005e9,          10e3,       16,    0.0,     0.0), 
            new SweptTest( "SmallSweep6",                0.0,  5e9,     5.001e9,         250e3,       16,    0.0,     0.0),
            new SweptTest( "SmallSweep7",                0.0,  5e9,     5.001e9,         125e3,       16,    0.0,     0.0),
            new SweptTest( "SmallSweep8",                0.0,  5e9,     5.001e9,          50e3,       16,    0.0,     0.0),
            new SweptTest( "SmallSweep9",                0.0,  5e9,     5.001e9,          25e3,       16,    0.0,     0.0),
            new SweptTest( "SmallSweepA",                0.0,  5e9,     5.001e9,          10e3,       16,    0.0,     0.0), 
            
            //minimum sweep sizes    
            new SweptTest( "MinSweep1",                  0.0,  5e9,     5.00025e9,         250e3,       16,    0.0,     0.0),
            new SweptTest( "MinSweep2",                  0.0,  5e9,    5.000125e9,         125e3,       16,    0.0,     0.0),
            new SweptTest( "MinSweep3",                  0.0,  5e9,     5.00005e9,          50e3,       16,    0.0,     0.0),
            new SweptTest( "MinSweep4",                  0.0,  5e9,    5.000025e9,          25e3,       16,    0.0,     0.0),
            new SweptTest( "MinSweep5",                  0.0,  5e9,     5.00001e9,          10e3,       16,    0.0,     0.0), 
            
            //various corner cases
            new SweptTest( "Simple Test",              0.0,   3.0e9,     3.250e9,        250e6,        8,    0.0,     0.0 ), 
            new SweptTest( "Step Size >250KHz",        0.0,   3.0e9,     3.005e9,        500e3,       25,    5.0,     0.1),
            new SweptTest( "Step Size =250KHz",        0.0,   3.0e9,     3.001e9,        250e3,       25,    5.0,     0.1),
            new SweptTest( "Step Size <250KHz",       -2.0,   3.0e9,     3.001e9,         50e3,       16,   -1.0,   0.001 ),
            new SweptTest( "190MHz Span",             -2.0,   3.0e9,     3.190e9,         95e6,       12,    1.0,     1.0),
            new SweptTest( ">190MHz Span",            -2.0,   4.0e9,     4.285e9,         95e6,       12,    2.0,     1.0 ),
            new SweptTest( "<190MHz Span",            -2.0,   4.0e9,     4.095e9,         95e6,       12,    2.0,     1.0), 
            new SweptTest( "Min Start Freq",          -2.0, 600.0e6,     3.0e9,          100e6,        8,   -5.0,     0.0 ), 
            new SweptTest( "Max Start Freq",           0.0, ( (limitTo6GHz)? 5.99999e9 : 8.49999e9), ((limitTo6GHz)? 6e9 : 8.5e9),  10e3, 8, 0.0, 0.0), 
            new SweptTest( "Min Stop Freq",           -2.0, 600.0e6,   600.010e6,         10e3,       16,    0.0,     0.0),
            new SweptTest( "Max Stop Freq",           -2.0, ( (limitTo6GHz)? 5.5e9 : 8e9), ((limitTo6GHz)? 6e9 : 8.5e9), 100e6, 2, 0.0, 0.0),
            new SweptTest( "Full Freq Range",         -2.0, 600.0e6, ( (limitTo6GHz)? 6e9 : 8.5e9), 100e6,  2,    0.0,     0.0 ),
            new SweptTest( "Min Step Freq",           -2.0,   2.0e9,     2.001e9,         10e3,        5,    0.0,     0.0),
            
            new SweptTest( "Max Step Freq",           -2.0, 600.0e6, ( (limitTo6GHz)? 6e9 : 8.5e9), ( (limitTo6GHz)? 5.4e9 : 7.9e9),  7,    0.0,     0.0),
            
            new SweptTest( "Min Averages",            -2.0,   3.0e9,     3.250e9,        250e6,        1,    0.0,     0.0),
            new SweptTest( "Max Averages",            -2.0,   3.0e9,     3.250e9,        250e6,      512,    0.0,     0.0),
            new SweptTest( "Min Level",              -30.0,   3.0e9,     3.250e9,        250e6,        1,    0.0,     0.0), 
            new SweptTest( "Max Level",               18.0,   3.0e9,     3.250e9,        250e6,        1,    0.0,     0.0),
            new SweptTest( "VectorWait",               0.0,   3.0e9,     3.250e9,        250e6,        1,    0.0,     5.0),
       
        };
    }
     
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SweptS Tests
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SweptS 1 Port
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Test_Swept1Port)
{
    PrintTestName();
    
	PinML allPins = pinSwept; 
    // PinML allPins = pinsab; //TODO 2 pins, 1 site works, do we need to test?
	int numPins = allPins.GetNumPins();

    Sites allSites = ActiveSites;  // save this away, restore at end of test
    int numActiveSites = ActiveSites.GetNumSites();

	if (numGens < 2 || numActiveSites > 2)
        VERBOSE(RF.DefineSetup("SetupSwept", allPins, RF_MEASURE_SWEPT, RF_GEN_SPLIT));
    else
        VERBOSE(RF.DefineSetup("SetupSwept", allPins, RF_MEASURE_SWEPT));
	VERBOSE(RF.ResolveSetup("SetupSwept"));
	VERBOSE(RF.SelectSetup("SetupSwept"));
    
    SweptTestList sweptTestData;
    initList(sweptTestData);
    
	// Run through all the tests in the table
	for (auto const &curSweep : sweptTestData)
	{
        
        if(curSweep->headerContains("DUTGain"))
            continue;
        
		subTestHeader(curSweep->subTestHeader);
    
		// Loop through all the pins. The test sets up and starts the measurement on all pins, but reads back
		// the pin of interest.
		int pinIdx = 0;
		for (PinMLIter pinIter = allPins.Begin(); !pinIter.End(); ++pinIter,++pinIdx) 
		{
			// pin1 is the pin we will be measuring
			PinM pin1 = *pinIter;
			
			RF_DATA_MODE const dataModes[] = { RF_DATA_RAW, RF_DATA_CALIBRATED };
			
			for (auto const &dataMode : dataModes) 
            {  
        
                if (!isExhaustiveTests) { //Only test 1st site unless exhaustive
                    RunTime.SetActiveSites(*ActiveSites.Begin());
                }
            
                for (SiteIter siter(ActiveSites.Begin()); !siter.End(); ++siter) 
                {
                    RunTime.SetActiveSites(*siter);
                    SITE const site(*siter);
                
                    // Connect the loadboard to the pin we are testing.  Use 75 ohm standard.
                    VERBOSE(RF.ConnectAutoCalLoadBoard(pin1, RF_AUTOCAL_75OHM));  
                    std::string gridMode;
                    
                    //for any test that's not a user test, and is using calibrated data, use the DEFAULT_GRID API
                    if(!curSweep->headerContains("User") && dataMode != RF_DATA_RAW)
                    {
                        gridMode = "RF_SWEPT_DEFAULT_FREQ_GRID";
                         
                        VERBOSE(RF.SetMeasure1PortSwept(/*Pins=*/ allPins, /*Level=*/ curSweep->level, /*StartFrequency=*/ curSweep->startFrequency, /*StopFrequency=*/ curSweep->stopFrequency, /*StepFrequency=*/ curSweep->stepFrequency, /*Averages=*/ curSweep->averages));
                    }
                    else
                    {
                        gridMode = "RF_SWEPT_USER_FREQ_GRID";
                        
                        //This env variable lets us skip the initial hasCalfactors check in the driver.
                        //so we can check any user swept setup as long as we dont also read back calibrated data
                        if(!curSweep->headerContains("User"))
                            setenv("REDDRAGON_DEBUG_SWEPT_RAW", "xxx", 1);
                        
                        VERBOSE(RF.SetMeasure1PortSweptUser(/*Pins=*/ allPins, /*Level=*/ curSweep->level, /*StartFrequency=*/ curSweep->startFrequency, /*StopFrequency=*/ curSweep->stopFrequency, /*StepFrequency=*/ curSweep->stepFrequency, /*Averages=*/ curSweep->averages));
                        
                        if(!curSweep->headerContains("User"))
                            unsetenv("REDDRAGON_DEBUG_SWEPT_RAW");
                    }
                    
                    unsigned int userFreqs = 1 + (unsigned)((curSweep->stopFrequency - curSweep->startFrequency)/curSweep->stepFrequency);
                    
                    FloatS1D frequencies(userFreqs);
                    for(int i = 0; i < userFreqs; ++i)
                        frequencies[i] = curSweep->startFrequency + curSweep->stepFrequency * i;
                    
                    FloatS1D measureFreqs = RF.GetSweptMeasureFrequencies();
                    FloatS1D mod(measureFreqs.GetSize());
                    FloatS1D zero(measureFreqs.GetSize(), 0);
                    
                    for(int i = 0; i < measureFreqs.GetSize(); ++i)
                        mod[i] = fmod(measureFreqs[i], 5e6);
                    
                    if(curSweep->headerContains("User") || dataMode == RF_DATA_RAW)
                         VERBOSE_CHECK_CLOSE(pin1, measureFreqs, frequencies, 0);
                         
                    if((curSweep->stepFrequency <= 5e6) && !curSweep->headerContains("Real") && (curSweep->headerContains("User") || dataMode != RF_DATA_RAW))
                    {
                        //get swept measure freqs will always have the default step size, since our user cal tests also only match the default grid                   
                        VERBOSE_CHECK_EQUAL(measureFreqs[1] - measureFreqs[0], 5e6);
                        //every freq in the measureFreqs should be a multiple of 5MHz
                        VERBOSE_CHECK_CLOSE(pin1, mod, zero, 0);
                    }
                    
                    VERBOSE(RF.Prepare());
                    VERBOSE(RF.StartMeasure(allPins));
                    VERBOSE(RF.Wait(allPins));
                        
                    // Test all of the APIS.  There are 3 nested loops: API, data mode, and result type, i.e. all permutations of the 3 are tested. 
                    RF_VECTOR_RESULT_TYPE const resultTypes[] = { RF_VECTOR_CARTESIAN, RF_VECTOR_LOG_POLAR, RF_VECTOR_POLAR, RF_VECTOR_VSWR, RF_VECTOR_RETURN_LOSS };
    
                    for (int readapi = 0; readapi < 4; readapi++) 
                    {
                        FloatM1D rawCartesian; // needed to test readback for raw
                        
                        FloatM1D phase(frequencies.GetSize());
                        FloatM1D logPhase(frequencies.GetSize());
                        FloatM1D autocalPhase(frequencies.GetSize());
    
                        for (auto const &resultType : resultTypes) 
                        {
                            // For the two APIs that don't have data mode as an argument, only test calibrated data 
                            if ((readapi < 2) && (dataMode == RF_DATA_RAW))
                                continue;
                            //if one of the calsweeps except the first ones, skip all readmodes except cartesian    
                            if(!curSweep->headerContains("CalSweep1")
                                && (resultType != RF_VECTOR_CARTESIAN || readapi != 2 || (dataMode != RF_DATA_CALIBRATED && curSweep->headerContains("User"))))
                                continue;
                            
                            std::string resultTypeStr;
                            if (resultType == RF_VECTOR_CARTESIAN) resultTypeStr = "RF_VECTOR_CARTESIAN";
                            else if (resultType == RF_VECTOR_LOG_POLAR) resultTypeStr = "RF_VECTOR_LOG_POLAR";
                            else if (resultType == RF_VECTOR_POLAR) resultTypeStr = "RF_VECTOR_POLAR";
                            else if (resultType == RF_VECTOR_VSWR) resultTypeStr = "RF_VECTOR_VSWR";
                            else if (resultType == RF_VECTOR_RETURN_LOSS) resultTypeStr = "RF_VECTOR_RETURN_LOSS";
                            
                            std::string dataModeStr;
                            if (readapi < 2) dataModeStr = "no DataMode";
                            else if (dataMode == RF_DATA_CALIBRATED) dataModeStr = "RF_DATA_CALIBRATED";
                            else if (dataMode == RF_DATA_RAW) dataModeStr = "RF_DATA_RAW";
                            
                            if(verboseLevel() >= 3)
                                std::cout << "       ---- Pin " << pin1 << " API " << readapi
                                     << " " << resultTypeStr << " " << dataModeStr << " " << gridMode << " ---- " << std::endl;
    
                            // Arrays to hold measure data.  Two read APIs use M1D, two use M2D, handled below.
                            // TODO move these into the loop to test that the array sizing works, see EUT
                            FloatM1D msrDataM1D;
                            FloatM2D msrDataM2D;
                            
                            if (readapi == 0) // PinM, DataM1D, no DataMode 
                            {
                                VERBOSE(RF.Read1PortSwept(pin1, resultType, msrDataM1D, UTL_VOID));
                            }
                            else if (readapi == 1) // PinML, DataM2D, no DataMode
                            {
                                VERBOSE(RF.Read1PortSwept(allPins, resultType, msrDataM2D, UTL_VOID));
                            }
                            else if (readapi == 2) // PinM, DataM1D, DataMode
                            { 
                                VERBOSE(RF.Read1PortSwept(pin1, resultType, dataMode, msrDataM1D, UTL_VOID));
                            }
                            else // PinML, DataM2D, DataMode
                            { 
                                VERBOSE(RF.Read1PortSwept(allPins, resultType, dataMode, msrDataM2D, UTL_VOID));
                            }
    
                            // Check the size of the data array filled in by the read API.  Some result types have 2 data
                            // elements per frequency, some have 1
                            double resultSize;
                            if ((resultType == RF_VECTOR_CARTESIAN) || (resultType == RF_VECTOR_LOG_POLAR) || (resultType == RF_VECTOR_POLAR))
                                resultSize = 2;
                            else
                                resultSize = 1;
    
                            if ((readapi == 1) || (readapi == 3)) 
                            {
                                VERBOSE_CHECK_EQUAL(numPins*frequencies.GetSize()*resultSize, msrDataM2D.GetSize());
                                msrDataM1D = msrDataM2D[pinIdx]; // Grab the array for the pin of interest out of the FloatM2D
                            }
                            else // PinM
                                VERBOSE_CHECK_EQUAL(frequencies.GetSize()*resultSize, msrDataM1D.GetSize());
    
                            // To test raw data, we keep the raw cartesian data and use it to calculate the other expected values.
                            // If we test against the loadboard values, the tolerances would be too wide for the test to be useful.
                            // would have to be too wide
                            if (resultType == RF_VECTOR_CARTESIAN)
                                rawCartesian = msrDataM1D;
                            
                                
                            if(verboseLevel() >= 4)
                                std::cout << "---SITE: " << site << "---" << std::endl;
                            
                            // Loop through all the sweep frequencies and test the measurement results
                            for (int f = 0; f < frequencies.GetSize(); f++)
                            {
                                // Set Verbose to 3 to display frequencies as the test runs
                                if(verboseLevel() >= 4) 
                                    std::cout << "            ---- " << (float)frequencies[f]/1e6 << "MHz ---- " << std::endl;
                                
                                // calculate expected values
                                FloatM1D cal;
                                VERBOSE(RF.ReadAutoCalLoadBoardFactors(pin1, RF_AUTOCAL_75OHM, frequencies[f], cal, UTL_VOID));

                                // cartesian
                                double expReal = cal[site][0];
                                double expImag = cal[site][1];

                                // For the other result types, use the read back cartesian values (previously tested
                                // and stored away) as expect data.  If calibrated mode, use the loadboard cal factors.
                                FloatS1D rc(2, 0); 
                                if (resultType != RF_VECTOR_CARTESIAN)
                                {
                                    rc = rawCartesian[site].Slice(f * 2, (f * 2) + 1);
                                    expReal = rc[0];
                                    expImag = rc[1];
                                }

                                // calculate expect values for other result types
                                double expSS = (expReal * expReal) + (expImag * expImag);
                                double expMag = sqrt(expSS);
                                double expLogMag = 10 * log10(expSS);
                                double expPhase = MATH.ATan2(FloatS(expImag), FloatS(expReal));
                                
                                // extract the data for this frequency
                                FloatS1D S = msrDataM1D[site].Slice(f * resultSize, f * resultSize + (resultSize - 1));

                                // VERBOSE_CHECK_CLOSE wants a FloatM
                                FloatM S0(S[0]);
                                FloatM S1;
                                if (resultSize == 2) 
                                    S1 = S[1];
                            
                                // do the actual compare
                                switch (resultType)
                                {
                                case RF_VECTOR_CARTESIAN:
                                {
                                    //use the figure of merit for return loss
                                    double Zstd = ((1 + expMag)/(1 - expMag)) * 50;
                                    FloatM Zact = ((1 + MATH.Sqrt(S0 * S0 + S1 * S1))/(1 - MATH.Sqrt(S0 * S0 + S1 * S1))) * 50;
                                    FloatM error = 10 * log10(Zact[site]/Zstd);
                                    
                                    VERBOSE_CHECK_CLOSE(pin1, 0, error, (dataMode == RF_DATA_CALIBRATED) ? 2.0 : 20.0);
                                    break;
                                }
                                case RF_VECTOR_LOG_POLAR:
                                {

                                   VERBOSE_CHECK(checkEqual(expLogMag, S0[site]));
                                    if(dataMode == RF_DATA_CALIBRATED)
                                    {
                                        logPhase[site][f] = S1[site];
                                        autocalPhase[site][f] = expPhase;
                                    }
                                    break;
                                }
                                case RF_VECTOR_POLAR:
                                {
                                    VERBOSE_CHECK(checkEqual(expMag, S0[site]));
                                    if(dataMode == RF_DATA_CALIBRATED)
                                        phase[site][f] = S1[site];
                                    break;
                                }
                                case RF_VECTOR_VSWR:
                                {
                                    double expVSWR = (1 + expMag) / (1 - expMag);
                                    VERBOSE_CHECK(checkEqual(expVSWR, S0[site]));
                                                    
                                    break;
                                }
                                case RF_VECTOR_RETURN_LOSS:
                                {
                                    // SPR 180417 issues in 2 frequency ranges, limits artificially widened
                                    VERBOSE_CHECK(checkEqual(-expLogMag, S0[site]));
                                    break;
                                }
                                } // switch (resultType)
                                
                            } // frequencies
                            
                        } //resultType  
                        
                        VP.PhaseUnwrapRad(M_PI, logPhase, 1, logPhase, 1, frequencies.GetSize());
                        VP.PhaseUnwrapRad(M_PI, phase, 1, phase, 1, frequencies.GetSize());
                        
                        for (int f = 0; f < frequencies.GetSize(); f++)
                            VERBOSE_CHECK(checkEqual(logPhase[f], phase[f]));
                        
                        if(dataMode == RF_DATA_CALIBRATED)
                        {    
                            VP.PhaseUnwrapRad(M_PI, autocalPhase, 1, autocalPhase, 1, frequencies.GetSize());
                            
                            VERBOSE_CHECK_CLOSE(pin1, autocalPhase, logPhase, 5*(M_PI/180));
                            VERBOSE_CHECK_CLOSE(pin1, autocalPhase, phase, 5*(M_PI/180));
                        } 
                        
                    }  //readapi 
                
                }//SiteIter    
	
			} // dataMode
			
		} // pinIter
		
	}  // SweptTest

    RunTime.SetActiveSites(allSites);
    VERBOSE(RF.DeleteSetup("SetupSwept"));
    
} // TEST(Swept1Port)

#if 0
TEST(Swept1PortRaw)
{
// This is a code fragment, pending review and possible revamp of the ReadCalFactors API.
// Just showing how they're read back and how a calibrated result would be calculated.
	
    // For raw measurements, get the calfactors and apply them, then test the final result
	if (dataMode == RF_DATA_RAW)
	{
		
		// Get Cartesian readback here
		
		// Read the calfactors
		FloatM1D calFactors(6, 0.0);
		RF.ReadCalFactors1PortSwept(pin1, frequencies[f], calFactors);
		
		// Parse the returned array
		FloatS1D e00(2);
		FloatS1D e11(2);
		FloatS1D e10e01(2);
		e00[0] = calFactors[0];
		e00[1] = calFactors[1];
		e11[0] = calFactors[2];
		e11[1] = calFactors[3];
		e10e01[0] = calFactors[4];
		e10e01[1] = calFactors[5];

		// Get the raw data for this frequency
		FloatS1D S = msrDataM1D[site].Slice(f * resultSize, f * resultSize + (resultSize - 1));
												
		// Calculate the calibrated result
		FloatS1D deltaE = MATH.ComplexMultiply(e00, e11) - e10e01;
		FloatS1D numerator = S - e00;
		FloatS1D denominator = MATH.ComplexMultiply(S, e11) - deltaE;
		FloatS1D calResult = MATH.ComplexDivide(numerator, denominator);
		
		Scalibrated = calResult;
	}
} // Swept1PortRaw
#endif

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SweptS 2 Port
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Test_Swept2Port)
{
    PrintTestName();
    
	PinML allPins1 = pinSwept; 
	PinML allPins2 = pinSwept2;
	
	int numPins = allPins1.GetNumPins();
	
    Sites allSites = ActiveSites;  // save this away, restore at end of test
    
    SweptTestList sweptTestData;
    initList(sweptTestData);
    
	for (auto const &curSweep : sweptTestData)
	{
        //for 2 port only, lower the max level test - it will overrange the dig on transmission terms
        if(curSweep->headerContains("Max Level"))
            curSweep->level = 8;
	
		subTestHeader(curSweep->subTestHeader);

		// Loop through all the pins. The test sets up and starts the measurement on all pins, but reads back
		// the pin of interest.
		int pinIdx = 0;
		for (PinMLIter pinIter1 = allPins1.Begin(), pinIter2 = allPins2.Begin(); !pinIter1.End(); ++pinIter1,++pinIter2,++pinIdx) 
		{
			PinM pin1 = *pinIter1;
			PinM pin2 = *pinIter2;
			
            if (!isExhaustiveTests) { //Only test 1st site unless exhaustive
                RunTime.SetActiveSites(*ActiveSites.Begin());
            }
			// Loop through all active sites.  We can only test one site at a time.
			for (SiteIter si(ActiveSites.Begin()); !si.End(); ++si) 
			{
 				SITE const site(*si);
				RunTime.SetActiveSites(site);
				
				VERBOSE(RF.DefineSetup("SetupSwept", allPins1, allPins2, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR));
                VERBOSE(RF.ResolveSetup("SetupSwept"));
                VERBOSE(RF.SelectSetup("SetupSwept"));

				// Connect the loadboard to the pins we are testing.
				VERBOSE(RF.ConnectAutoCalLoadBoard(pin1, pin2, RF_AUTOCAL_THRU_10DB)); 
                RF_DATA_MODE const dataModes[] = { RF_DATA_RAW, RF_DATA_CALIBRATED };
                
                for (auto const &dataMode : dataModes) 
                {
                    
                    // Run all the pins in the Set, and look at the ones we want later in the Read.
                    for (int setapi = 2; setapi >= 0; setapi--) 
                    {
                        //only run the dut gain tests on api 0
                        if(curSweep->headerContains("DUTGain") && setapi != 0)
                            continue;
                        //only run the cal sweeps on api 0, except for the first ones (Calsweep1 and UserCalsweep1)
                        if(curSweep->headerContains("CalSweep") && !curSweep->headerContains("1") && setapi != 0)
                            continue;
                        
                        std::string gridMode;
                        
                        //for any test that's not a user test, and is using calibrated data, use the DEFAULT_GRID API
                        if(!curSweep->headerContains("User") && dataMode != RF_DATA_RAW)
                        {
                            gridMode = "RF_SWEPT_DEFAULT_FREQ_GRID";
                            
                            if (setapi == 0)  // Full parameter list
                                VERBOSE(RF.SetMeasure2PortSwept(/*Pins1=*/ allPins1, /*Pins2=*/ allPins2, /*Level=*/ curSweep->level, /*DUTGain=*/ curSweep->DUTGain, /*StartFrequency=*/ curSweep->startFrequency, /*StopFrequency=*/ curSweep->stopFrequency, /*StepFrequency=*/ curSweep->stepFrequency, /*Averages=*/ curSweep->averages, /*Wait=*/curSweep->wait));
                            else if (setapi == 1) // DUTGain, no Wait
                                VERBOSE(RF.SetMeasure2PortSwept(/*Pins1=*/ allPins1, /*Pins2=*/ allPins2, /*Level=*/ curSweep->level, /*DUTGain=*/ curSweep->DUTGain, /*StartFrequency=*/ curSweep->startFrequency, /*StopFrequency=*/ curSweep->stopFrequency, /*StepFrequency=*/ curSweep->stepFrequency, /*Averages=*/ curSweep->averages));
                            else // no DUTGain or Wait
                                VERBOSE(RF.SetMeasure2PortSwept(/*Pins1=*/ allPins1, /*Pins2=*/ allPins2, /*Level=*/ curSweep->level, /*StartFrequency=*/ curSweep->startFrequency, /*StopFrequency=*/ curSweep->stopFrequency, /*StepFrequency=*/ curSweep->stepFrequency, /*Averages=*/ curSweep->averages));
                        }
                        else
                        {
                            gridMode = "RF_SWEPT_USER_FREQ_GRID";
                            
                            //This env variable lets us skip the initial hasCalfactors check in the driver,
                            //so we can check any user swept setup as long as we dont also read back calibrated data
                            if(!curSweep->headerContains("User"))
                                setenv("REDDRAGON_DEBUG_SWEPT_RAW", "xxx", 1);
                            
                            if (setapi == 0)  // Full parameter list
                                VERBOSE(RF.SetMeasure2PortSweptUser(/*Pins1=*/ allPins1, /*Pins2=*/ allPins2, /*Level=*/ curSweep->level, /*DUTGain=*/ curSweep->DUTGain, /*StartFrequency=*/ curSweep->startFrequency, /*StopFrequency=*/ curSweep->stopFrequency, /*StepFrequency=*/ curSweep->stepFrequency, /*Averages=*/ curSweep->averages, /*Wait=*/curSweep->wait));
                            else if (setapi == 1) // DUTGain, no Wait
                                VERBOSE(RF.SetMeasure2PortSweptUser(/*Pins1=*/ allPins1, /*Pins2=*/ allPins2, /*Level=*/ curSweep->level, /*DUTGain=*/ curSweep->DUTGain, /*StartFrequency=*/ curSweep->startFrequency, /*StopFrequency=*/ curSweep->stopFrequency, /*StepFrequency=*/ curSweep->stepFrequency, /*Averages=*/ curSweep->averages));
                            else // no DUTGain or Wait
                                VERBOSE(RF.SetMeasure2PortSweptUser(/*Pins1=*/ allPins1, /*Pins2=*/ allPins2, /*Level=*/ curSweep->level, /*StartFrequency=*/ curSweep->startFrequency, /*StopFrequency=*/ curSweep->stopFrequency, /*StepFrequency=*/ curSweep->stepFrequency, /*Averages=*/ curSweep->averages));
                        
                            if(!curSweep->headerContains("User"))
                                unsetenv("REDDRAGON_DEBUG_SWEPT_RAW");
                        }
                        
                        unsigned int userFreqs = 1 + (unsigned)((curSweep->stopFrequency - curSweep->startFrequency)/curSweep->stepFrequency);
                    
                        FloatS1D frequencies(userFreqs);
                        for(int i = 0; i < userFreqs; ++i)
                            frequencies[i] = curSweep->startFrequency + curSweep->stepFrequency * i;
                        
                        FloatS1D measureFreqs = RF.GetSweptMeasureFrequencies();
                        FloatS1D mod(measureFreqs.GetSize());
                        FloatS1D zero(measureFreqs.GetSize(), 0);
                        
                        for(int i = 0; i < measureFreqs.GetSize(); ++i)
                            mod[i] = fmod(measureFreqs[i], 5e6);
                        
                        if(curSweep->headerContains("User") || dataMode == RF_DATA_RAW)
                             VERBOSE_CHECK_CLOSE(pin1, measureFreqs, frequencies, 0);
                             
                        if((curSweep->stepFrequency <= 5e6) && !curSweep->headerContains("Real") && (curSweep->headerContains("User") || dataMode != RF_DATA_RAW))
                        {
                            //get swept measure freqs will always have the default step size, since our user cal tests also only match the default grid                   
                            VERBOSE_CHECK_EQUAL(measureFreqs[1] - measureFreqs[0], 5e6);
                            //every freq in the measureFreqs should be a multiple of 5MHz
                            VERBOSE_CHECK_CLOSE(pin1, mod, zero, 0);
                        }
                        
                        VERBOSE(RF.Prepare());
                        VERBOSE(RF.StartMeasure(allPins1));
                        VERBOSE(RF.Wait(allPins1));
                        
                        // Test readback of vector wait time
                        double wait = (setapi == 0) ? curSweep->wait : 0.0;  // only supported for api0
                        FloatM vectorWaitM = RF.GetMeasureVectorWait(pin1);
                        
                        VERBOSE_CHECK_CLOSE(pin1, FloatM(wait), vectorWaitM, 0.0);

                        FloatM1D vectorWaitM1D = RF.GetMeasureVectorWait(allPins1);
                        
                        VERBOSE_CHECK_CLOSE(allPins1, FloatM1D(numPins, wait), vectorWaitM1D, 0.0);
        
                        // Test all of the APIS.  There are 3 nested loops: API, data mode, and result type, i.e. all permutations of the 3 are tested.
                        
                        RF_VECTOR_RESULT_TYPE const resultTypes[] = { RF_VECTOR_CARTESIAN, RF_VECTOR_POLAR, RF_VECTOR_LOG_POLAR };
        
                        // Arrays to hold measure data.  Two read APIs use M1D, two use M2D, handled below.
                        FloatM1D msrDataM1D;
                        FloatM2D msrDataM2D;
        
                        for (int readapi = 0; readapi < 4; readapi++) 
                        { 
                            
                            FloatM1D rawCartesian; // needed to test readback for raw
                            
                            FloatS1D logPhaseS21(frequencies.GetSize());
                            FloatS1D logPhaseS12(frequencies.GetSize());
                            FloatS1D autocalPhaseS21(frequencies.GetSize());
                            FloatS1D autocalPhaseS12(frequencies.GetSize());
    
                            for (auto const &resultType : resultTypes) 
                            {
                                // For the two APIs that don't have data mode as an argument, only test calibrated data 
                                if ((readapi < 2) && (dataMode == RF_DATA_RAW))
                                    continue;
                                //if one of the calsweeps (except the first ones), skip all readmodes except cartesian    
                                if(!curSweep->headerContains("CalSweep1")
                                    && (resultType != RF_VECTOR_CARTESIAN || readapi != 2 || (dataMode != RF_DATA_CALIBRATED && curSweep->headerContains("User"))))
                                    continue;
                                // For the two Set APIs that aren't the full parameter list, we don't need to run all of this, 
                                // so just run one test with calibrated data and Cartesian readback.
                                if ((setapi > 0) && (dataMode != RF_DATA_CALIBRATED) && (resultType != RF_VECTOR_CARTESIAN))
                                    continue;
                                
                                // Name this loop iteration
                                std::string resultTypeStr;
                                if (resultType == RF_VECTOR_CARTESIAN) resultTypeStr = "RF_VECTOR_CARTESIAN";
                                else if (resultType == RF_VECTOR_LOG_POLAR) resultTypeStr = "RF_VECTOR_LOG_POLAR";
                                else if (resultType == RF_VECTOR_POLAR) resultTypeStr = "RF_VECTOR_POLAR";
                                
                                std::string dataModeStr;
                                if (readapi < 2) dataModeStr = "no DataMode";
                                else if (dataMode == RF_DATA_CALIBRATED) dataModeStr = "RF_DATA_CALIBRATED";
                                else if (dataMode == RF_DATA_RAW) dataModeStr = "RF_DATA_RAW";
                                
                                if(verboseLevel() >= 3)
                                    std::cout << "       ---- Pin1 " << pin1 << " Pin2 " << pin2 << " Site " << site << " SETAPI " << setapi << " READAPI " << readapi 
                                    << ", " << resultTypeStr << ", " << dataModeStr << ", " << gridMode << " ---- " << std::endl;
    
                                if (readapi == 0)  // PinM, DataM1D, no DataMode
                                {
                                    VERBOSE(RF.Read2PortSwept(pin1, pin2, resultType, msrDataM1D, UTL_VOID));
                                }
                                else if (readapi == 1)  // PinML, DataM2D, no DataMode
                                {
                                    VERBOSE(RF.Read2PortSwept(allPins1, allPins2, resultType, msrDataM2D, UTL_VOID));
                                }
                                else if (readapi == 2)  // PinM, DataM1D, DataMode
                                { 
                                    VERBOSE(RF.Read2PortSwept(pin1, pin2, resultType, dataMode, msrDataM1D, UTL_VOID));
                                }
                                else  // PinML, DataM2D, DataMode 
                                { 
                                    VERBOSE(RF.Read2PortSwept(allPins1, allPins2, resultType, dataMode, msrDataM2D, UTL_VOID));
                                }
    
                                // Check the size of the data array filled in by the read API.
                                const double resultSize = 8;
                                if ((readapi == 1) || (readapi == 3)) {//PinML
                                    VERBOSE_CHECK_EQUAL(numPins*frequencies.GetSize()*resultSize, msrDataM2D.GetSize());
                                    msrDataM1D = msrDataM2D[pinIdx]; // Grab the array for the pin of interest out of the FloatM2D
                                }
                                else // PinM
                                    VERBOSE_CHECK_EQUAL(frequencies.GetSize()*resultSize, msrDataM1D.GetSize());
    
                                // To test raw data, we keep the raw cartesian data and use it to calculate the other expected values.
                                // If we test against the loadboard values, the tolerances would be too wide for the test to be useful.
                                // would have to be too wide
                                if (resultType == RF_VECTOR_CARTESIAN)
                                    rawCartesian = msrDataM1D;
    
                                // Loop through all the sweep frequencies and test the measurement results
                                for (int f = 0; f < frequencies.GetSize(); f++)
                                {
                                    // Set Verbose to 3 to display frequencies as the test runs
                                    if(verboseLevel() >= 4) 
                                        std::cout << "            ---- " << (float)frequencies[f]/1e6 << "MHz ---- " << std::endl;
                                    
                                    // calculate expected values
                                    FloatM1D cal;
                                    VERBOSE(RF.ReadAutoCalLoadBoardFactors(pin1, pin2, RF_AUTOCAL_THRU_10DB, frequencies[f], cal, UTL_VOID));
    
                                    // Array is (real, imag) in order, S11, S21, S12, S22
    
                                    // There must be a more elegant way to do this, though it might not be as clear
                                    double expS11Real = cal[site][0];
                                    double expS11Imag = cal[site][1];
                                    double expS21Real = cal[site][2];
                                    double expS21Imag = cal[site][3];
                                    double expS12Real = cal[site][4];
                                    double expS12Imag = cal[site][5];
                                    double expS22Real = cal[site][6];
                                    double expS22Imag = cal[site][7];
    
                                    // For the other result types, use the read back cartesian values (previously tested
                                    // and stored away) as expect data.  If calibrated mode, use the loadboard cal factors.
                                    if (resultType != RF_VECTOR_CARTESIAN)
                                    {
                                        FloatS1D rc = rawCartesian[site].Slice(f * resultSize, f * resultSize + (resultSize - 1));
                                        expS11Real = rc[0];
                                        expS11Imag = rc[1];
                                        expS21Real = rc[2];
                                        expS21Imag = rc[3];
                                        expS12Real = rc[4];
                                        expS12Imag = rc[5];
                                        expS22Real = rc[6];
                                        expS22Imag = rc[7];
                                    }
    
                                    // calculate expect values for other result types
                                    double expS11SS = (expS11Real * expS11Real) + (expS11Imag * expS11Imag);
                                    double expS21SS = (expS21Real * expS21Real) + (expS21Imag * expS21Imag);
                                    double expS12SS = (expS12Real * expS12Real) + (expS12Imag * expS12Imag);
                                    double expS22SS = (expS22Real * expS22Real) + (expS22Imag * expS22Imag);
    
                                    double expS11Mag = sqrt(expS11SS);
                                    double expS21Mag = sqrt(expS21SS);
                                    double expS12Mag = sqrt(expS12SS);
                                    double expS22Mag = sqrt(expS22SS);
    
                                    double expS11LogMag = 10 * log10(expS11SS);
                                    double expS21LogMag = 10 * log10(expS21SS);
                                    double expS12LogMag = 10 * log10(expS12SS);
                                    double expS22LogMag = 10 * log10(expS22SS);
    
                                    double expS21Phase = MATH.ATan2(FloatS(expS21Imag), FloatS(expS21Real));
                                    double expS12Phase = MATH.ATan2(FloatS(expS12Imag), FloatS(expS12Real));
                                    
                                    // extract the data for this frequency
                                    FloatS1D S = msrDataM1D[site].Slice(f * resultSize, f * resultSize + (resultSize - 1));
    
                                    // // VERBOSE_CHECK_CLOSE wants a FloatM.
                                    FloatM S11S0(S[0]);
                                    FloatM S11S1(S[1]);
                                    FloatM S21S0(S[2]);
                                    FloatM S21S1(S[3]);
                                    FloatM S12S0(S[4]);
                                    FloatM S12S1(S[5]);
                                    FloatM S22S0(S[6]);
                                    FloatM S22S1(S[7]);
    
                                    // do the actual compare
                                    switch (resultType)
                                    {
                                    case RF_VECTOR_CARTESIAN:
                                    {
                                        double tol1 = (dataMode == RF_DATA_CALIBRATED) ? 2.0 : 20.0;
                                        double tol2 = (dataMode == RF_DATA_CALIBRATED) ? 2.0 :25.0;
                                        double tol3 = (dataMode == RF_DATA_CALIBRATED) ? 10 : 200.0;
                                        
                                        //use the figure of merit for return loss
                                        double ZstdS11 = ((1 + expS11Mag)/(1 - expS11Mag)) * 50;
                                        FloatM ZactS11 = ((1 + MATH.Sqrt(S11S0 * S11S0 + S11S1 * S11S1))/(1 - MATH.Sqrt(S11S0 * S11S0 + S11S1 * S11S1))) * 50;
                                        FloatM errorS11 = 10 * log10(ZactS11[site]/ZstdS11);
                                        
                                        //use the complex ratio for transmission loss
                                        FloatS1D measS21(2);
                                        measS21[0] = S21S0[site];
                                        measS21[1] = S21S1[site];
                                        FloatS1D stdS21(2);
                                        stdS21[0] = expS21Real;
                                        stdS21[1] = expS21Imag;
                                        
                                        FloatS1D ratioS21 = MATH.ComplexDivide(measS21, stdS21);    
                                        FloatM magErrorS21 = 10 * log10(ratioS21[0] * ratioS21[0] + ratioS21[1] * ratioS21[1]);
                                        FloatM phaseErrorS21 = (180/M_PI) * MATH.ATan2((FloatM)ratioS21[1], (FloatM)ratioS21[0]);
                                        
                                        FloatS1D measS12(2);
                                        measS12[0] = S12S0[site];
                                        measS12[1] = S12S1[site];
                                        FloatS1D stdS12(2);
                                        stdS12[0] = expS12Real;
                                        stdS12[1] = expS12Imag;
                                        
                                        FloatS1D ratioS12 = MATH.ComplexDivide(measS12, stdS12);    
                                        FloatM magErrorS12 = 10 * log10(ratioS12[0] * ratioS12[0] + ratioS12[1] * ratioS12[1]);
                                        FloatM phaseErrorS12 = (180/M_PI) * MATH.ATan2((FloatM)ratioS12[1], (FloatM)ratioS12[0]);
                                        
                                        double ZstdS22 = ((1 + expS22Mag)/(1 - expS22Mag)) * 50;
                                        FloatM ZactS22 = ((1 + MATH.Sqrt(S22S0 * S22S0 + S22S1 * S22S1))/(1 - MATH.Sqrt(S22S0 * S22S0 + S22S1 * S22S1))) * 50;
                                        FloatM errorS22 = 10 * log10(ZactS22[site]/ZstdS22);
                                        
                                        VERBOSE_CHECK_CLOSE(pin1, 0, errorS11, tol1);
                                        VERBOSE_CHECK_CLOSE(pin1, 0, magErrorS21, tol2);
                                        VERBOSE_CHECK_CLOSE(pin1, 0, phaseErrorS21, tol3);
                                        VERBOSE_CHECK_CLOSE(pin1, 0, magErrorS12, tol2);
                                        VERBOSE_CHECK_CLOSE(pin1, 0, phaseErrorS12, tol3);
                                        VERBOSE_CHECK_CLOSE(pin1, 0, errorS22, tol1);
                                        
                                        if(dataMode == RF_DATA_CALIBRATED)
                                        {
                                            logPhaseS21[f] =  MATH.ATan2(S21S1[site], S21S0[site]);
                                            logPhaseS12[f] =  MATH.ATan2(S12S1[site], S12S0[site]);
                                            
                                            autocalPhaseS21[f] = expS21Phase;
                                            autocalPhaseS12[f] = expS12Phase;
                                        }
                                        
                                        break;
                                    }
                                    case RF_VECTOR_LOG_POLAR:
                                    {
                                        VERBOSE_CHECK(checkEqual(expS11LogMag, S11S0[site]));
                                        VERBOSE_CHECK(checkEqual(expS21LogMag, S21S0[site]));
                                        VERBOSE_CHECK(checkEqual(expS12LogMag, S12S0[site]));
                                        VERBOSE_CHECK(checkEqual(expS22LogMag, S22S0[site]));
                                        
                                        VERBOSE_CHECK(checkEqual(expS21Phase, S21S1[site]));
                                        VERBOSE_CHECK(checkEqual(expS12Phase, S12S1[site]));
                                        
                                        break;
                                    }
                                    case RF_VECTOR_POLAR:
                                    {
                                        VERBOSE_CHECK(checkEqual(expS11Mag, S11S0[site]));
                                        VERBOSE_CHECK(checkEqual(expS21Mag, S21S0[site]));
                                        VERBOSE_CHECK(checkEqual(expS12Mag, S12S0[site]));
                                        VERBOSE_CHECK(checkEqual(expS22Mag, S22S0[site]));
                                        
                                        VERBOSE_CHECK(checkEqual(expS21Phase, S21S1[site]));
                                        VERBOSE_CHECK(checkEqual(expS12Phase, S12S1[site]));
    
                                        break;
                                    }
                                    } // switch (resultType)
                                    
                                } // frequencies
                                
                            } //resultType
                            //check phase after unwrapping
                            if(dataMode == RF_DATA_CALIBRATED)
                            {  
                                VP.PhaseUnwrapRad(M_PI, logPhaseS21, 1, logPhaseS21, 1, frequencies.GetSize());
                                VP.PhaseUnwrapRad(M_PI, logPhaseS12, 1, logPhaseS12, 1, frequencies.GetSize());                       
                                VP.PhaseUnwrapRad(M_PI, autocalPhaseS21, 1, autocalPhaseS21, 1, frequencies.GetSize());
                                VP.PhaseUnwrapRad(M_PI, autocalPhaseS12, 1, autocalPhaseS12, 1, frequencies.GetSize());
                                
                                VERBOSE_CHECK_CLOSE(pin1, autocalPhaseS21, logPhaseS21, 30*(M_PI/180));
                                VERBOSE_CHECK_CLOSE(pin1, autocalPhaseS12, logPhaseS12, 30*(M_PI/180));                      
                            }
                            
                        } //readapi
                        
                    }  // setapi         

				}  // dataMose
				
                VERBOSE(RF.DeleteSetup("SetupSwept"));
			
			} // SiteIter
			
			RunTime.SetActiveSites(allSites);  // put the sites back
		} // pinIter
		
	}  // SweptTest	

} // TEST(Swept2Port)

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SweptS ReadCalfactors*PortSwept APIs
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Test_SweptReadCalfactors)
{
    PrintTestName();
    
	PinML allPins1 = pinSwept; 
	PinML allPins2 = pinSwept2; 

    Sites allSites = ActiveSites;  

    ////////////////////////////////
    //ReadCalfactors1PortSwept 

    for (SiteIter si(ActiveSites.Begin()); !si.End(); ++si) 
	{
        SITE const site(*si);
        RunTime.SetActiveSites(site);
    
        VERBOSE(RF.DefineSetup("SetupSwept", allPins1, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR));
        VERBOSE(RF.ResolveSetup("SetupSwept"));
        VERBOSE(RF.SelectSetup("SetupSwept"));
        
        VERBOSE(RF.SetMeasure1PortSweptUser(allPins1, -10.0, 2.0e9, 2.2e9, 1e6, 4));
                      
        FloatM1D dataM1D = UTL_VOID;
        VERBOSE(RF.ReadCalFactors1PortSwept(allPins1[0], 2.001e9, dataM1D));
        VERBOSE_CHECK(checkEqual(6, dataM1D.GetSize()));
            
         //no frequency version returns array of [freq1, calfactor1, ..., calfactor24, freq2, calfactor1, ..., calfactor24, last freq, calfactor1,...,calfactor24]
        FloatM1D dataM1D2 = UTL_VOID;
        VERBOSE(RF.ReadCalFactors1PortSwept(allPins1[0], dataM1D2));
        VERBOSE_CHECK(checkEqual(7 * 201 , dataM1D2.GetSize()));
    
        //see that result array has lined up frequency / calfactor pairs
        VERBOSE_CHECK_EQUAL(allPins1, 2e9, dataM1D2[0]);
        VERBOSE_CHECK_EQUAL(allPins1, 2.001e9, dataM1D2[7]);
        VERBOSE_CHECK_EQUAL(allPins1, 2.002e9, dataM1D2[14]);
        VERBOSE_CHECK_EQUAL(allPins1, 2.003e9, dataM1D2[21]);
        
        //see that value retrieved for single frequency matches the version with all frequencies
        VERBOSE_CHECK_CLOSE(allPins1, dataM1D[(site)][0], dataM1D2[(site)][8], .0001);
        VERBOSE_CHECK_CLOSE(allPins1, dataM1D[(site)][1], dataM1D2[(site)][9], .0001);
        VERBOSE_CHECK_CLOSE(allPins1, dataM1D[(site)][2], dataM1D2[(site)][10], .0001);
        
        //possible future improvement: apply calfactors to RAW measurement and make sure it matches CALIBRATED
       
        VERBOSE(RF.DeleteSetup("SetupSwept"));
    
        ////////////////////////////////
        //ReadCalfactors2PortSwept 
        
        VERBOSE(RF.DefineSetup("SetupSwept", allPins1, allPins2, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR));
        VERBOSE(RF.ResolveSetup("SetupSwept"));
        VERBOSE(RF.SelectSetup("SetupSwept"));
        
        VERBOSE(RF.SetMeasure2PortSweptUser(allPins1, allPins2, -10.0, 6.0, 2e9, 2.2e9, 1e6, 4, 1e-6)); 
    
        FloatM1D dataM1D3 = UTL_VOID;
        VERBOSE(RF.ReadCalFactors2PortSwept(allPins1[0], allPins2[0], 2.001e9, dataM1D3));
        VERBOSE_CHECK(checkEqual(24, dataM1D3.GetSize()));
    
            
         //no frequency version returns array of [freq1, calfactor1, ..., calfactor24, freq2, calfactor1, ..., calfactor24, last freq, calfactor1,...,calfactor24]
        FloatM1D dataM1D4 = UTL_VOID;
        VERBOSE(RF.ReadCalFactors2PortSwept(allPins1[0], allPins2[0], dataM1D4));
        VERBOSE_CHECK(checkEqual(25 * 201 , dataM1D4.GetSize()));
        VERBOSE(RF.Prepare());
        VERBOSE(RF.StartMeasure(allPins1[0]));
        VERBOSE(RF.Wait(allPins1[0]));
    
        //see that result array has lined up frequency / calfactor pairs
        VERBOSE_CHECK_EQUAL(allPins1, 2e9, dataM1D4[0]);
        VERBOSE_CHECK_EQUAL(allPins1, 2.001e9, dataM1D4[25]);
        VERBOSE_CHECK_EQUAL(allPins1, 2.002e9, dataM1D4[50]);
        VERBOSE_CHECK_EQUAL(allPins1, 2.003e9, dataM1D4[75]);
        
        //see that value retrieved for single frequency matches the version with all frequencies
        VERBOSE_CHECK_CLOSE(allPins1, dataM1D3[(site)][2], dataM1D4[(site)][28], .0001);
        VERBOSE_CHECK_CLOSE(allPins1, dataM1D3[(site)][4], dataM1D4[(site)][30], .0001);
        VERBOSE_CHECK_CLOSE(allPins1, dataM1D3[(site)][6], dataM1D4[(site)][32], .0001);
        VERBOSE_CHECK_CLOSE(allPins1, dataM1D3[(site)][8], dataM1D4[(site)][34], .0001);
       
        //possible future improvement: apply calfactors to RAW measurement and make sure it matches CALIBRATED
       
        VERBOSE(RF.DeleteSetup("SetupSwept"));
    
    }
    
    RunTime.SetActiveSites(allSites);  // put the sites back

} // TEST(Test_ReadCalfactorsSwept)


//----------------------------------------------------------------------------
class KillCout
{
public:
    KillCout() { std::cout.setstate(std::ios_base::badbit); }
    ~KillCout() { std::cout.clear(); }
};

//----------------------------------------------------------------------------
void ClearEvents()
{
    KillCout kc;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
}

//--------------------------------------------------------------------------------------------------
// Source Triggered Measure Split
//--------------------------------------------------------------------------------------------------
TEST(Test_SourceTriggeredMeasureSplit)
{
    PrintTestName();

    // Execcute sync table
    UnitTestSetupObjects setupObjects("MySyncTable");
    VERBOSE_CHECK(checkEqual(pinsaA, true, setupObjects.Valid()));

    // pins
    PinM spin = pina;
    PinM mpin = pinA;

    // loopback
    if (!isSim())
        RF.ConnectAutoCalLoadBoard(spin, mpin, RF_AUTOCAL_THRU);

    // RF setup
    RF.DefineSetup("setup", spin, RF_SOURCE_MOD, RF_GEN_SPLIT);
    RF.DefineSetup("setup", mpin, RF_MEASURE);
    RF.ResolveSetup("setup");
    RF.SelectSetup("setup");

    // setup src and msr
    RF.SetSource(spin, -10.0, 1e9);
    RF.DefineWaveform("dummy", spin, 65.536e6, 50e6, RF_MODULATION_I, RF_TONE_1);
    RF.LoadWaveform("dummy", FloatM1D(32, 0.0), UTL_VOID, RF_TONE_1);
    RF.LoadAWGMarkers("dummy", spin, UnsignedM2D(1, 1, 1), RF_MODULATION_I, RF_TONE_1);
    RF.SelectWaveform("dummy", spin, RF_MODULATION_I);
    RF.SetMeasure(mpin, RF_SCALAR, -10.0, 1e9, 1e3);

    // run
    // ClearEvents();
    RF.Prepare();
    RF.SetTimeout(2.0);
    RF.StartMeasure(mpin);
    RF.StartAWG(spin, RF_MODULATION_I, RF_TONE_1);
    TIME.Wait(0.1);
    BoolM timeout = RF.Wait(mpin);
    CHECK_EQUAL(BoolM(false), timeout);
    FloatM power;
    if (!timeout.AnyEqual(true))
    {
        RF.ReadPower(mpin, power, UTL_VOID);
        CHECK_CLOSE(FloatM(-10.0), power, 2.0);
    }
    RF.StopAWG(spin, RF_MODULATION_I);

    // setup src and msr (triggered)
    RF.SetSource(spin, -20.0, 1e9);
    RF.SelectWaveform("dummy", spin, RF_MODULATION_I);
    RF.ConnectTrigger(mpin, DSP_TRIGGER_START,    "SyncRef_SrcToMsr");
    RF.SetMeasure(mpin, RF_SCALAR, -20.0, 1e9, 1e3);
    RF.ConnectTrigger(spin, DSP_TRIGGER_MARKER_1, "SyncRef_SrcToMsr", RF_MODULATION_I, RF_TONE_1);

    // run (triggered)
    RF.Prepare();
    RF.SetTimeout(2.0);
    RF.StartMeasure(mpin);
    timeout = RF.Wait(mpin);
    CHECK_EQUAL(BoolM(true), timeout); // should timeout waiting for AWG
    RF.StartAWG(spin, RF_MODULATION_I, RF_TONE_1);
    TIME.Wait(0.1);
    timeout = RF.Wait(mpin);
    // std::cout << "Timeout: "; timeout.Print();
    CHECK_EQUAL(BoolM(false), timeout);
    if (!timeout.AnyEqual(true))
    {
        RF.ReadPower(mpin, power, UTL_VOID);
        CHECK_CLOSE(FloatM(-20.0), power, 2.0);
        // std::cout << "PWR: "; power.Print();
    }
    RF.StopAWG(spin, RF_MODULATION_I);

    // LTXC::Core::TesterBusIf().displayEvents(std::cout);

    RF.DisconnectTrigger(spin, DSP_TRIGGER_MARKER_1, RF_MODULATION_I, RF_TONE_1);
    RF.DisconnectTrigger(mpin, DSP_TRIGGER_START);

    // clean up
    RF.DeleteWaveform("dummy");
    RF.DeleteSetup("setup");
}

TEST(Test_Source_SharedPins)
{
    PrintTestName();
    
    // pinShared => (SITE_1 = RF1, SITE_2 = RF1, SITE_3 = RF4, SITE_4 = RF4)
    PinM src = pinShared;

    FloatM level1 = -20.0;
    FloatM level2 = -10.0;
    FloatM level3 = 0.0;
    FloatM rfFreq = 1e9;
    
    FloatM error = 2.0;
    
    FloatM measuredPower;
    
    //Site Variables
    Sites allSites = ActiveSites;
    int numActiveSites = ActiveSites.GetNumSites();

    for( int siteIndex = 0; siteIndex < (numActiveSites/2); siteIndex++)
    {
        Sites siteGroup = buddySites[siteIndex]; //first SITE_1 and _2, then SITE_3 and _4 (if dual brick)
        RunTime.SetActiveSites(siteGroup);
        
        //resolve shared pins Setup 
        RF.DefineSetup("setup", src, RF_SOURCE_CW, RF_GEN_SPLIT);
        RF.ResolveSetup("setup");
        
        //SetSource first called with both sites enabled containing same RF1 pin
        RF.SetSource(src, level1, rfFreq);
        TIME.Wait(.1);

        //do ALB Connect and Measure calls single site, ALB driver errors when trying to connect same pin twice
        RunTime.SetActiveSites(*siteGroup.Begin());
        
        if (!isSim())
        {
            VERBOSE(RF.ConnectAutoCalLoadBoard( src, RF_AUTOCAL_POWER_SENSOR ));
            TIME.Wait(ALBConnectDelay);
        }
        
        ////////////////////////////////////////
        //first, SetSource ran with both shared pin sites enabled, make sure we get a signal
        VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level1, rfFreq, measuredPower, level1)); 
        
        VERBOSE_CHECK_CLOSE(src, level1, measuredPower, error);
        
        ////////////////////////////////////////
        // Then enable first site only for SetSource, see if running with SITE_1 works
        RunTime.SetActiveSites(*siteGroup.Begin());
        
        RF.SetSource(src, level2, rfFreq);
        TIME.Wait(.1);
        
        VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level2, rfFreq, measuredPower, level2)); 
        
        VERBOSE_CHECK_CLOSE(src, level2, measuredPower, error);
        
        ////////////////////////////////////////
        //Then enable second site only for SetSource, see if running with SITE_2 works
        RunTime.SetActiveSites(*siteGroup.RBegin());
        
        RF.SetSource(src, level3, rfFreq);
        TIME.Wait(.1);

        // set back to Site1 to measure RF1
        RunTime.SetActiveSites(*siteGroup.Begin());
        VERBOSE(RF.MeasureAutoCalLoadBoardPower(src, level2, rfFreq, measuredPower, level3)); 

        VERBOSE_CHECK_CLOSE(src, level3, measuredPower, error);
        
        RF.DeleteSetup("setup");
    }
    RunTime.SetActiveSites(allSites);       
}

TEST(Test_SPR162564)
{
    PrintTestName();
    //Site Variables
    Sites allSites = ActiveSites;
    int numActiveSites = ActiveSites.GetNumSites();
    for( int siteIndex = 0; siteIndex < (numActiveSites/2); siteIndex++)
    {
        RunTime.SetActiveSites(buddySites[siteIndex]);
        RF.DefineSetup("setup", pina, RF_MEASURE);
        RF.ResolveSetup("setup");
        FloatM level(0.0);
        level[*buddySites[siteIndex].RBegin()] = -2.0;
        RF.SetDigitizer(pina, 200e6, 65000);
        RF.SetMeasureUser(pina, RF_SCALAR, level, 1e9, 1.101e6, RF_FILTER_BAND_PASS, 1e6);
        RF.Prepare();
        FloatM gain1 = RF.GetMeasureRFGain(pina);
        level += 1.5;
        RF.SetDigitizer(pina, 200e6, 65000);
        RF.SetMeasureUser(pina, RF_SCALAR, level, 1e9, 1.101e6, RF_FILTER_BAND_PASS, 1e6);
        RF.Prepare();
        FloatM gain2 = RF.GetMeasureRFGain(pina);
        CHECK(gain1[*buddySites[siteIndex].Begin()] != gain2[*buddySites[siteIndex].Begin()]);
    }
    RunTime.SetActiveSites(allSites);       
}

TEST(Test_SPR180251)
{
    PrintTestName();

    if (numGens < 2) {
        std::cout << "Warning: There is only one generator available..." << std::endl;
        //std::cout << "The test is skipping since there is only one generator available" << std::endl;
        //return;
    }

    //To Test Gen Per Port, we need to disable all except one site so both generators can be used with a single pin
    Sites allSites = ActiveSites;
    SiteIter oneSite = ActiveSites.Begin(); 
    RunTime.SetActiveSites(*oneSite);

    PinM src = pina;
    PinM msr = pinA;

    //params to be set for the tester hardware to make RF work: 
    StringS srcSetupStr = "SourceRf";
    StringS msrSetupStr = srcSetupStr;  // "MeasureRf"; if from one port to the other
    StringS IDString = "one";
    PinM srcPort = src; //"rf_source" RF_1;
    //PinM srcPort = "rf_measure";
    PinM msrPort = msr; //"rf_measure" RF_3;
    msrPort = srcPort; // for the RF_INCIDENT setup. Reading on the same port. 

    const BoolS &highSideInjection = false;
    //BoolS splitMode = false; 

    FloatS rfFreq = 5.8e09;
    FloatS ifFreq = 3e08;
    FloatS moFreq = 1500;
    FloatS bbFilterFreq = 1e09;
    FloatS srcFiltFreq = 1e08;
    //DSPFilterTypeS dspFilter = DSP_FILTER_BYPASS;
    FloatS srcRate = 2.4e08;
    FloatS msrRate = 2e08;
    //FloatS decRatio = 10;  // 12;
    FloatM srcLevel = -7;
    FloatM msrLevel = -20;

    // N.B. if utp average count is 1 then the modulus check of the capture size is skipped.
    // capSz must be a valid mod 16 number of complex samples when utp average capture performed of more than 1 utp;
    IntS capSz = 25120;

    // from line 594 in IQModulatorCalV3.cpp
    RFFilterTypeS rfFilter = RF_FILTER_LOW_PASS;
    FloatS diplexFilter = 400e6;
    FloatS digFilt = 900e6;

    // Set location and name of the time domain files
    // load the waveform : name: 80211ac_160M_cplxRef_Fs_240Mhz_48024_x3_d2_win
    // path to the files: 
    StringS path = SYS.GetProgramPath();
    StringS fileNameI = "iSrcData.bin";
    StringS fileNameQ = "qSrcData.bin";
    //std::cout << "The path for time domain files: " << std::endl;
    //path.Print();
    //std::cout << "The time domain file for I and Q: " << std::endl;
    //fileNameI.Print();
    //fileNameQ.Print();
    StringS fileI = path + fileNameI;
    StringS fileQ = path + fileNameQ;

    // Read the iAry and qAry from a file
    FloatS1D iAry(30144), qAry(30144);
    VERBOSE_CHECK_EQUAL(true, GetFloatArrayBin( fileI, iAry ));
    VERBOSE_CHECK_EQUAL(true, GetFloatArrayBin( fileQ, qAry ));
 
    // creating 
    FloatM1D iAryM(iAry);
    FloatM1D qAryM(qAry);
 
    FloatM pwrDbUtpFirst, pwrDbUtpSecond;
    std::vector<int> numUtpAverages = { 1, 510 };

    for ( int n : numUtpAverages ) {
        IntS averages = n;

        RF.SetTimeout(6.0);
 
        // -----> Set Source Setup < -------------
        RF.DeleteSetup(srcSetupStr);
        RF.DefineSetup(srcSetupStr, srcPort, RF_SOURCE_MOD, RF_GEN_PER_PORT);
        //RF.ResolveSetup(srcSetupStr);
        //RF.SelectSetup(srcSetupStr);
        //RF.Prepare();
        TIME.Wait(2e-3);

        // -----> Set Measure Setup < -------------
        RF.DefineSetup      ( msrSetupStr , msrPort , RF_MEASURE );
        RF.ResolveSetup     ( msrSetupStr );
        RF.SelectSetup      ( msrSetupStr );        

        RF.DefineWaveform   ( IDString , srcPort , srcRate , srcFiltFreq , RF_SAMPLING_AUTO , RF_MODULATION_I_Q , RF_TONE_1 );
        RF.LoadWaveform     ( IDString , iAryM , qAryM , RF_TONE_1 );

        RF.SetSource        ( srcPort , srcLevel , rfFreq ); //srcPort == msrPort ? RF_PERFORMANCE_HIGH_SNR : RF_PERFORMANCE_HIGH_LINEARITY );

        RF.SelectWaveform   ( IDString , srcPort , RF_MODULATION_I_Q, RF_TONE_1 );
        RF.EnableModulation ( srcPort );
        //RF.DisableModulation ( srcPort );
        RF.ConnectAWG       ( srcPort , RF_MODULATION_I_Q, RF_TONE_1 );
        RF.SetPathMode      ( msrPort , RF_PATH_NORMAL);

        FloatS ifFrequency = highSideInjection ? ifFreq + moFreq : -ifFreq - moFreq;

        RF.SetDigitizer     ( msrPort , msrRate , capSz , digFilt, RF_HIGH_PRECISION, averages, RF_AVERAGE_UTP, 1, MATH.Abs(ifFrequency), RF_LO_FREQUENCY, MATH.Abs(ifFrequency) );  // utpsync default is false
        //RF.SetDigitizer     ( msrPort , msrRate , capSz , digFilt, RF_HIGH_PRECISION, averages, RF_AVERAGE_UTP, 1, MATH.Abs(ifFrequency), RF_LO_FREQUENCY, MATH.Abs(ifFrequency) , true, true );  // force utpsync to true

        RF.SetMeasureUser   ( msrPort , RF_INCIDENT, msrLevel , rfFreq , ifFrequency , rfFilter , bbFilterFreq , diplexFilter , srcPort == msrPort ? RF_PERFORMANCE_HIGH_SNR : RF_PERFORMANCE_HIGH_LINEARITY );

        RF.Prepare();

        RF.StartAWG         ( srcPort , RF_MODULATION_I_Q , RF_TONE_1 );
        TIME.Wait(22e-3);// first measure

        RF.StartMeasure     ( msrPort );
        RF.Wait ( msrPort );

        FloatM1D capAry;

        // note from CORINA: 
        // if you plot the capAry after ReadTimeDomain, you will notice the difference in the shape of the waveform when going from 1 UTP average to 510 utp averages
        RF.ReadTimeDomain( msrPort , RF_DATA_RAW , capAry , UTL_VOID );
        BREAKPOINT("AfterCapture", "Test_SPR180251", 1);  // can use the WDSP dumper to dump and/or plot the captured values when paused at this BREAKPOINT

        FloatM1D envelope(capAry.GetSize()/2);
        VP.Mgsq(capAry, 1, envelope, 0, capAry.GetSize()/2);
        FloatM pwrAvg = MATH.Average(envelope);
        if ( isSim() )
            pwrAvg = 0.0152;  // This is an expected approximate value measured on H/W

        FloatM pwrDb = CONV.VoltsTodBm(MATH.Sqrt(pwrAvg/2.0), 50.0);
        if (verboseLevel() >= 3) {
          std::cout << "Num Averages = " << averages << "; pwrAvg = " << pwrAvg << "; pwrDb = " << pwrDb << std::endl;
        }

        if ( 1 == n )
            pwrDbUtpFirst = pwrDb;
        else
            pwrDbUtpSecond = pwrDb;

        // disconnect        
        RF.DisableModulation    ( srcPort );
        RF.StopAWG              ( srcPort, RF_MODULATION_I_Q , RF_TONE_1 );
        RF.SetSource            ( srcPort , -119.0/*dBm*/ , 1.3e9 , RF_PERFORMANCE_HIGH_LINEARITY );  //avoid interfere
        RF.Prepare              ( ); 
        RF.Terminate            ( srcPort );
        RF.Terminate            ( msrPort );

        RF.DeleteWaveform(IDString);

    //8    DSP.DeleteAllWaveforms  ( );
    //9    RF.Initialize( );      
    }

    VERBOSE_CHECK_CLOSE(msrPort, pwrDbUtpFirst , pwrDbUtpSecond , 0.5);

    RF.DeleteSetup(srcSetupStr);
    
    //restore all sites
    RunTime.SetActiveSites(allSites);
}

TEST(Test_TriggerDelaysRev1)
{
    PrintTestName();

    // Only supported for WDSP
    if (!isWDSP) {
        cout << "Test_TriggerDelaysRev1 only available when using WDSP" << endl;
        return;
    }

    //--------------------------------------------------------------------------
    // Operator Variables
    bool test_TriggerDelaysRev1_ExtendedCoverage(false);
    test_TriggerDelaysRev1_ExtendedCoverage = boolVar("Test_TriggerDelaysRev1_ExtendedCoverage", test_TriggerDelaysRev1_ExtendedCoverage);

    //--------------------------------------------------------------------------
    // Test variables
    PinM srcMsrPin("pinA");
    PinM trigPin("sysTrigOut");

    StringS setupName("Test_TriggerDelaysRev1");
    StringS startSyncRef("SyncRow_SysToRf");
 
    SITE firstActiveSite = UTL_SiteInfo::GetFirstActiveSite();

    FloatS msrRfFreq(2.4e+09); // Arbitrary RF frequency
    FloatM srcRfFreq(msrRfFreq);
    FloatS digFilterFreq(300e6);
    FloatM carrierFreq(300.001e6);
    FloatM ifFreq(0e6);
    FloatM loOffset(-300.001e6);
    FloatM ifFilterFreq(1000e6);
    FloatM diplexerFreq(400e6);
    FloatS awgFilterFreq(50e6);
    FloatS awgSampleRate(100e6);
    FloatS fixedSampleRate = 1200e6; // Must be greater than highest sample rate
    BoolS  scaling(true);
    BoolS  singleShot(false);
    BoolS  isComplex(true);

    FloatS maxSrcLeveldBm(5.0);
    FloatS maxMsrLeveldBm(maxSrcLeveldBm + 3.0); // add 3dB to avoid clipping

    UnsignedS digitizerLoops(1);
    UnsignedM waveformLoopForever(0); // 0 causes the waveform to loop forever
    UnsignedS utpAvg(128);

    // Load I and Q data for modulated CW
    FloatS1D iArray(10000, 1);
    FloatS1D qArray(10000, 0);

    FloatS triggerDelay(-10e-6);

    UnsignedS powerRampSamples(4000);
    FloatS symbolPeriod = 1e-6;
    FloatS thresholdRelativeToPeakdB(20);

    FloatS expMeasDelay(18.5); // Derived from empirical results on nw-raven and nw-pax-sky2
    int debugVerboseLevel(test_TriggerDelaysRev1_ExtendedCoverage ? 2 : 3);

    //--------------------------------------------------------------------------
    struct DelayStruct
    {
        // Control variables
        FloatS sampleRate;
        bool alwaysTest;
        unsigned numLoops;
        FloatS converterRate;
        UnsignedS decimationRatio;
        UnsignedS captureSamples;
        UnsignedS readbackSamples;

        // Measurements
        UnsignedS measIndex;
        FloatM1D measDelays;

        // Check variables
        FloatS tolerance;

        DelayStruct(double sampleRate, bool alwaysTest, unsigned numLoops, double tolerance) 
            : sampleRate(sampleRate), alwaysTest(alwaysTest), numLoops(numLoops), tolerance(tolerance)
        {
            measDelays.Resize(numLoops);
        }

        void AddMeasDelay(FloatM measDelay)
        {
            measDelays.SetValue(measIndex,measDelay);
            ++measIndex;
        }

        FloatM GetMeasDelayAverage()
        {
            return MATH.Average(measDelays);
        }

        void Display() 
        {          
            std::cout 
                << "DelayStruct"
                << ",sampleRate," << sampleRate
                << ",alwaysTest," << alwaysTest
                << ",numLoops," << numLoops
                << ",converterRate," << converterRate
                << ",decimationRatio," << decimationRatio
                << ",captureSamples," << captureSamples
                << ",readbackSamples," << readbackSamples
                << ",measCount," << measIndex
                << ",avgMeasDelay," << MATH.Average(measDelays)
                << ",sigMeasDelay," << MATH.Sigma(measDelays)
                << ",minMeasDelay," << MATH.Min(measDelays)
                << ",maxMeasDelay," << MATH.Max(measDelays)
                << ",tolerance," << tolerance
                << std::endl;
        }
    };

    std::vector<DelayStruct> delayStructs = 
    {
        // The sampleRates were picked to test frequencies where the decimation ratio changed.
        // The tolerances were derived from empirical results on nw-raven and nw-pax-sky2.
        //
        // sampleRate, alwaysTest,numLoops,tolerance
        //-----------,-----------,--------,---------
        {     1.870e7,       true,       5,   1.5e-1 }, // Test with reduced numLoops
        {     8.955e8,       true,       5,   1.5e-1 },
        {    1.1905e9,       true,       5,   1.5e-1 },
        {     2.200e5,      false,     300,   8.5e+0 }, // Test with larger numLoops for engineering characterization
        {     2.900e5,      false,     300,   6.7e+0 },
        {     3.000e5,      false,     300,   6.0e+0 },
        {     3.500e5,      false,     300,   4.6e+0 },
        {     3.600e5,      false,     300,   4.6e+0 },
        {     4.300e5,      false,     300,   4.2e+0 },
        {     4.400e5,      false,     300,   4.0e+0 },
        {     5.800e5,      false,     300,   3.0e+0 },
        {     5.900e5,      false,     300,   3.0e+0 },
        {     7.000e5,      false,     300,   2.4e+0 },
        {     7.100e5,      false,     300,   2.2e+0 },
        {     8.700e5,      false,     300,   2.2e+0 },
        {     8.800e5,      false,     300,   2.2e+0 },
        {     1.170e6,      false,     300,   1.5e+0 },
        {     1.180e6,      false,      30,   1.5e+0 },
        {     1.400e6,      false,      30,   1.4e+0 },
        {     1.410e6,      false,      30,   1.4e+0 },
        {     1.750e6,      false,      30,   1.0e+0 },
        {     1.760e6,      false,      30,   9.0e-1 },
        {     2.340e6,      false,      30,   8.0e-1 },
        {     2.350e6,      false,      30,   8.0e-1 },
        {     2.800e6,      false,      30,   7.0e-1 },
        {     2.900e6,      false,      30,   6.0e-1 },
        {     3.500e6,      false,      30,   6.0e-1 },
        {     3.600e6,      false,      30,   6.0e-1 },
        {     4.600e6,      false,      30,   4.0e-1 },
        {     4.700e6,      false,      30,   4.0e-1 },
        {     5.600e6,      false,      30,   4.0e-1 },
        {     5.700e6,      false,      30,   4.0e-1 },
        {     7.000e6,      false,      30,   3.0e-1 },
        {     7.100e6,      false,      30,   3.0e-1 },
        {     9.300e6,      false,      30,   2.0e-1 },
        {     9.400e6,      false,      30,   2.0e-1 },
        {     1.120e7,      false,      30,   1.5e-1 },
        {     1.130e7,      false,      30,   1.5e-1 },
        {     1.400e7,      false,      30,   1.5e-1 },
        {     1.410e7,      false,      30,   1.5e-1 },
        {     1.870e7,      false,      30,   1.5e-1 },
        {     1.880e7,      false,      30,   1.5e-1 },
        {     2.240e7,      false,      30,   1.5e-1 },
        {     2.250e7,      false,      30,   1.5e-1 },
        {     2.800e7,      false,      30,   1.5e-1 },
        {     2.825e7,      false,      30,   1.5e-1 },
        {     3.725e7,      false,      30,   1.5e-1 },
        {     3.750e7,      false,      30,   1.5e-1 },
        {     4.475e7,      false,      30,   1.5e-1 },
        {     4.500e7,      false,      30,   1.5e-1 },
        {     5.600e7,      false,      30,   1.5e-1 },
        {     5.650e7,      false,      30,   1.5e-1 },
        {     7.450e7,      false,      30,   1.5e-1 },
        {     7.500e7,      false,      30,   1.5e-1 },
        {     8.950e7,      false,      30,   1.5e-1 },
        {     9.000e7,      false,      30,   1.5e-1 },
        {     1.120e8,      false,      30,   1.5e-1 },
        {     1.125e8,      false,      30,   1.5e-1 },
        {     1.495e8,      false,      30,   1.5e-1 },
        {     1.500e8,      false,      30,   1.5e-1 },
        {     1.780e8,      false,      30,   1.5e-1 },
        {     1.805e8,      false,      30,   1.5e-1 },
        {     2.230e8,      false,      30,   1.5e-1 },
        {     2.255e8,      false,      30,   1.5e-1 },
        {     2.980e8,      false,      30,   1.5e-1 },
        {     3.005e8,      false,      30,   1.5e-1 },
        {     4.455e8,      false,      30,   1.5e-1 },
        {     4.505e8,      false,      30,   1.5e-1 },
        {     5.955e8,      false,      30,   1.5e-1 },
        {     6.005e8,      false,      30,   1.5e-1 },
        {     8.955e8,      false,      30,   1.5e-1 },
        {     9.005e8,      false,      30,   1.5e-1 },
        {    1.1905e9,      false,      30,   1.5e-1 },
    };

    //--------------------------------------------------------------------------
    // Test setup
    UnitTestSetupObjects setupObjects("SyncTable_SysToRf");
    VERBOSE_CHECK(checkEqual(pinA, true, setupObjects.Valid()));

    VERBOSE(RF.DeleteSetup(setupName));
    VERBOSE(RF.DefineSetup(setupName, srcMsrPin, RF_SOURCE_MOD, RF_GEN_SPLIT));
    VERBOSE(RF.DefineSetup(setupName, srcMsrPin, RF_MEASURE));
    VERBOSE(RF.ResolveSetup(setupName));
    VERBOSE(RF.SelectSetup(setupName));

    VERBOSE(UTL::APPS::MD_MATH.BuildBurstTaperWindow(iArray.GetSize(), powerRampSamples, UTL::APPS::TAPER_COSINE, iArray));
    VERBOSE(RF.DefineWaveform(setupName, srcMsrPin, awgSampleRate, awgFilterFreq, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.LoadWaveform(setupName, iArray, qArray, scaling,  RF_TONE_1));
    VERBOSE(RF.LoadAWGMarkers(setupName, srcMsrPin, UnsignedM2D(1,1,1), singleShot, RF_MODULATION_I, RF_TONE_1));
    VERBOSE(RF.SetWaveformSampleRate(setupName, awgSampleRate, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.SetWaveformFilterFrequency(setupName, awgFilterFreq, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.SelectSetup(setupName));
    VERBOSE(RF.ConnectAWG(srcMsrPin, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.EnableAWGMarker(srcMsrPin,DSP_MARKER_1,RF_MODULATION_I,RF_TONE_1));
    VERBOSE(RF.SetSourceAlcMode(srcMsrPin, RF_ALC_OFF,RF_TONE_1));
    VERBOSE(RF.EnableModulation(srcMsrPin));
    VERBOSE(RF.SelectWaveform(setupName, srcMsrPin, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.SetWaveformLoopCount(setupName, waveformLoopForever, RF_MODULATION_I_Q, RF_TONE_1));

    VERBOSE(RF.ConnectTrigger(srcMsrPin, DSP_TRIGGER_START, startSyncRef, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.Prepare());

    //--------------------------------------------------------------------------
    // Test execution
    for(int ds(0); ds<delayStructs.size(); ++ds)
    {
        DelayStruct &delayStruct(delayStructs[ds]);
        if((test_TriggerDelaysRev1_ExtendedCoverage == false) && (delayStruct.alwaysTest == false))
            continue;

        for(int loop(1); loop <= delayStruct.numLoops; ++loop)
        {
            FloatS sampleRate = delayStruct.sampleRate;
            UnsignedS captureSamples = unsigned(16*sampleRate*100e-6); // FIXME reduce with mod2
            UnsignedS readbackSamples = captureSamples/16;

            VERBOSE(RF.SetTimeout(1.05*(((captureSamples*2)/sampleRate)*utpAvg)));

            VERBOSE(RF.SetSource(srcMsrPin, maxSrcLeveldBm, srcRfFreq, RF_PERFORMANCE_HIGH_SNR, maxSrcLeveldBm));
            VERBOSE(RF.SetDigitizer(srcMsrPin, sampleRate, captureSamples, digFilterFreq,  RF_HIGH_PRECISION,
                         utpAvg, RF_AVERAGE_UTP, digitizerLoops, carrierFreq, RF_IF_FREQUENCY, ifFreq));
            VERBOSE(RF.SetMeasureUser(srcMsrPin, RF_INCIDENT, maxMsrLeveldBm, msrRfFreq, loOffset, RF_FILTER_LOW_PASS, 
                         ifFilterFreq, diplexerFreq, RF_PERFORMANCE_HIGH_SNR));

            // Setup Trigger Connections
            VERBOSE(SYS.ConnectSyncRef(trigPin, startSyncRef, SYNC_REF_SOURCE_CPU));

            // Prepare Hardware
            VERBOSE(RF.SetTriggerDelay(srcMsrPin, triggerDelay));
            VERBOSE(RF.ConnectTrigger(srcMsrPin, DSP_TRIGGER_START, startSyncRef));
            VERBOSE(RF.Prepare());

            // Arm the Source
            VERBOSE(RF.StartAWG(srcMsrPin, RF_MODULATION_I_Q, RF_TONE_1));
            VERBOSE(RF.StartMeasure(srcMsrPin));

            // Generate the Trigger
            VERBOSE(SYS.GenerateTrigger(trigPin));

            // Wait for the Measure to complete
            BoolM timeout = RF.Wait(srcMsrPin);
            VERBOSE_CHECK_EQUAL(srcMsrPin, FALSE, timeout);
            if(timeout.AnyEqual(true))
                continue;
            VERBOSE(RF.StopAWG(srcMsrPin, RF_MODULATION_I_Q, RF_TONE_1));

            FloatM1D timeDomainData;
            VERBOSE(RF.ReadTimeDomain(srcMsrPin, 0, readbackSamples, RF_DATA_RAW, timeDomainData, UTL_VOID));

            BoolM1D overRangeFlag;
            VERBOSE(RF.ReadDigitizerOverrangeFlag(srcMsrPin, overRangeFlag, UTL_VOID));
            CHECK_EQUAL(FALSE, overRangeFlag[0].AnyEqual(true));
            if(overRangeFlag[0].AnyEqual(true))
                continue;

            UTL::APPS::Channelizer mychan(sampleRate,  isComplex);
            IntS chanId = mychan.AddChannel(0.0, sampleRate, fixedSampleRate);
            mychan.Channelize(timeDomainData);

            FloatM1D resampTimeDomain;
            mychan.RetrieveTimeDomain(chanId, resampTimeDomain);
            resampTimeDomain/=timeDomainData.GetSize();

            UTL::APPS::RfEnvelope envelope;
            envelope.CreateFromCplxTime(resampTimeDomain, fixedSampleRate);
            UnsignedM burstStartIndex = envelope.GetBurstStartIndex(symbolPeriod, thresholdRelativeToPeakdB);
            FloatM measDelay(envelope.GetSampleInterval()*burstStartIndex/1e-6);

            if (verboseLevel() >= debugVerboseLevel) {
                std::ostringstream stm;
                stm << "Results"
                    << ",loop, " << loop
                    << ",sampleRate, " << sampleRate
                    << ",converterRate, " << RF.GetDigitizerConverterRate(srcMsrPin)[firstActiveSite]
                    << ",decimationRatio, " <<  RF.GetDigitizerDecimationRatio(srcMsrPin)[firstActiveSite]
                    << ",captureSamples, " << captureSamples
                    << ",readbackSamples, " << readbackSamples
                    << ",burstStartIndex, " << burstStartIndex
                    << ",measDelay, " << measDelay;
                subTestHeader(stm.str().c_str());
            }

            if(delayStruct.measIndex == 0) 
            {
                // Only need once for each sampleRate
                delayStruct.converterRate   = RF.GetDigitizerConverterRate(srcMsrPin)[firstActiveSite];
                delayStruct.decimationRatio = RF.GetDigitizerDecimationRatio(srcMsrPin)[firstActiveSite];
                delayStruct.captureSamples  = captureSamples;
                delayStruct.readbackSamples = readbackSamples;
            }
            delayStruct.AddMeasDelay(measDelay); // Will increment measIndex
        }

        if (verboseLevel() >= debugVerboseLevel) 
            delayStruct.Display();
        CHECK_CLOSE(expMeasDelay, delayStruct.GetMeasDelayAverage(), delayStruct.tolerance);
    }
}

TEST(Test_TriggerDelaysRev2)
{
    PrintTestName();

    // Only supported for WDSP
    if (!isWDSP) {
        cout << "Test_TriggerDelaysRev2 only available when using WDSP" << endl;
        return;
    }

    //--------------------------------------------------------------------------
    // Operator Variables
    bool test_TriggerDelaysRev2_ExtendedCoverage(false);
    test_TriggerDelaysRev2_ExtendedCoverage = boolVar("Test_TriggerDelaysRev2_ExtendedCoverage", test_TriggerDelaysRev2_ExtendedCoverage);
    int debugVerboseLevel(test_TriggerDelaysRev2_ExtendedCoverage ? 2 : 3);

    //--------------------------------------------------------------------------
    // Test variables
    PinM srcMsrPin("pinA");
    PinM trigPin("sysTrigOut");

    StringS setupName("Test_TriggerDelaysRev2");
    StringS startSyncRef("SyncRow_SysToRf");

    FloatS maxLevel(5.0);
    FloatS msrRfFreq(2.4e+09);
    FloatM srcRfFreq(msrRfFreq);
    FloatS maxExpectedLevel(maxLevel + 6_dB); // add 6dB to avoid clipping
    FloatS digFilterFreq(300e6);
    UnsignedS loops(1);
    FloatM carrierFreq(300.001e6);
    FloatM ifFreq(0e6);
    FloatM loOffset(-300.001e6);
    FloatM ifFilterFreq(1000e6);
    FloatM diplexerFreq(400e6);

    FloatS sampleRate(24e6); // will be overidden by struct
    FloatS awgSampleRate(100e6);
    UnsignedS utpAvg(1); 
    FloatS awgFilterFreq(50e6);
    UnsignedS captureSamples;
    UnsignedS readbackSamples;

    // Load I and Q data for modulated CW
    FloatS1D iArray(10000, 1);
    FloatS1D qArray(10000, 0);

    FloatM1D timeDomainData;
    BoolM timeout;
    BoolM1D overRangeFlag;

    UnsignedS tmpDecimation = 0;
    FloatS tmpTotalDelay = 0.0;
    IntS tmpAvgCnt = 0;
    IntS decCnt = 0;
    FloatS1D avgDelays(100);
    IntS1D decimations(100);
    static FloatS1D totalAvgDelays(100);
    static BoolS firstRun = true;
    static IntS totalRuns = 0;
    StringS vRFS_object_id("BakerCode"); 
    static IntS numSamplesRef;
    static FloatS1D timeDomainDataRef_s;
    static FloatS sampleRateRef;
    static UnsignedS l_size;
    FloatM totalDelay;
    FloatM averageDelay;
    IntS averages;
    FloatS triggerDelay(4e-3); 
  
    // Expected value is derived from empirical results on 5 different in-house
    // testers. Absolute tolerance, calculated as 6*sigma from the measured mean  
    // See SPR183359 for characterization data
    const double expected(2.318971e6);
    const double tolerance(5.63188e6);

    // Relative tolerance calculated from the first measurement.
    // Relative tolerance is 2uS (calculated from characterization data)
    FloatM1D relativeExpected(1,expected);
    const double relativeTolerance(2e6);

    //--------------------------------------------------------------------------
    struct DelayStruct
    {
        // Control variables
        FloatS sampleRate;
        bool alwaysTest;
        unsigned numLoops;
        FloatS converterRate;
        UnsignedS decimationRatio;
        UnsignedS captureSamples;
        UnsignedS readbackSamples;

        DelayStruct(double sampleRate, bool alwaysTest, unsigned numLoops) 
            : sampleRate(sampleRate), alwaysTest(alwaysTest), numLoops(numLoops)
        {
        }

    };

    std::vector<DelayStruct> delayStructs = 
        {
            // The sampleRates were picked to test frequencies where the decimation ratio changed.
            // The tolerances were derived from empirical results on nw-raven and nw-pax-sky2.
            //
            // sampleRate, alwaysTest,numLoops
            //-----------,-----------,--------
            {     1.870e7,       true,       3}, 
            {     8.955e8,       true,       3},
            {    1.1905e9,       true,       3},
            {     2.200e5,      false,      16}, 
            {     2.900e5,      false,      16},
            {     3.000e5,      false,      16},
            {     3.500e5,      false,      16},
            {     3.600e5,      false,      16},
            {     4.300e5,      false,      16},
            {     4.400e5,      false,      16},
            {     5.800e5,      false,      16},
            {     5.900e5,      false,      16},
            {     7.000e5,      false,      16},
            {     7.100e5,      false,      16},
            {     8.700e5,      false,       3},
            {     8.800e5,      false,       3},
            {     1.170e6,      false,       3},
            {     1.180e6,      false,       3},
            {     1.400e6,      false,       3},
            {     1.410e6,      false,       3},
            {     1.750e6,      false,       3},
            {     1.760e6,      false,       3},
            {     2.340e6,      false,       3},
            {     2.350e6,      false,       3},
            {     2.800e6,      false,       3},
            {     2.900e6,      false,       3},
            {     3.500e6,      false,       3},
            {     3.600e6,      false,       3},
            {     4.600e6,      false,       3},
            {     4.700e6,      false,       3},
            {     5.600e6,      false,       3},
            {     5.700e6,      false,       3},
            {     7.000e6,      false,       3},
            {     7.100e6,      false,       3},
            {     9.300e6,      false,       3},
            {     9.400e6,      false,       3},
            {     1.120e7,      false,       3},
            {     1.130e7,      false,       3},
            {     1.400e7,      false,       3},
            {     1.410e7,      false,       3},
            {     1.870e7,      false,       3},
            {     1.880e7,      false,       3},
            {     2.240e7,      false,       3},
            {     2.250e7,      false,       3},
            {     2.800e7,      false,       3},
            {     2.825e7,      false,       3},
            {     3.725e7,      false,       3},
            {     3.750e7,      false,       3},
            {     4.475e7,      false,       3},
            {     4.500e7,      false,       3},
            {     5.600e7,      false,       3},
            {     5.650e7,      false,       3},
            {     7.450e7,      false,       3},
            {     7.500e7,      false,       3},
            {     8.950e7,      false,       3},
            {     9.000e7,      false,       3},
            {     1.120e8,      false,       3},
            {     1.125e8,      false,       3},
            {     1.495e8,      false,       3},
            {     1.500e8,      false,       3},
            {     1.780e8,      false,       3},
            {     1.805e8,      false,       3},
            {     2.230e8,      false,       3},
            {     2.255e8,      false,       3},
            {     2.980e8,      false,       3},
            {     3.005e8,      false,       3},
            {     4.455e8,      false,       3},
            {     4.505e8,      false,       3},
            {     5.955e8,      false,       3},
            {     6.005e8,      false,       3},
            {     8.955e8,      false,       3},
            {     9.005e8,      false,       3},
            {    1.1905e9,      false,       3},
        };

    // Test setup
    UnitTestSetupObjects setupObjects("SyncTable_SysToRf");
    VERBOSE_CHECK(checkEqual(pinA, true, setupObjects.Valid()));

    TIME.EnableSystemDelays();
    RF.DeleteSetup(setupName);
    RF.DefineSetup(setupName, srcMsrPin, RF_SOURCE_MOD, RF_GEN_SPLIT);
    RF.DefineSetup(setupName, srcMsrPin, RF_MEASURE);
    RF.ResolveSetup(setupName);
    RF.SelectSetup(setupName);

    UTL::APPS::RfWaveform rfWaveform;
    StringS path = SYS.GetProgramPath();
    StringS filename = "BarkerBaseband_100MHz.urf";
    StringS file = path + filename;
    rfWaveform.LoadWaveformFile(vRFS_object_id, file);
    l_size = rfWaveform.GetBasebandSamples(vRFS_object_id);
    FloatS vRFS_IQ_orig_sample_rate = rfWaveform.GetBasebandSampleRate(vRFS_object_id);
    sampleRateRef = rfWaveform.GetReferenceSampleRate(vRFS_object_id);
    rfWaveform.GetCplxReferenceArray(vRFS_object_id, timeDomainDataRef_s);
    numSamplesRef = timeDomainDataRef_s.GetSize();

    //Read the baseband arrays and store in the original arrays
    FloatS1D l_tempI(1,SV_CONTENT_LOSE);
    FloatS1D l_tempQ(1,SV_CONTENT_LOSE);
    rfWaveform.GetBasebandArrays(vRFS_object_id,l_tempI,l_tempQ);
    iArray.Resize(l_size);
    qArray.Resize(l_size);
    awgSampleRate = vRFS_IQ_orig_sample_rate;
    iArray = l_tempI;
    qArray = l_tempQ;

    RF.DefineWaveform(setupName, srcMsrPin, awgSampleRate, awgFilterFreq, RF_MODULATION_I_Q, RF_TONE_1);
    RF.LoadWaveform(setupName, iArray, qArray, false, RF_TONE_1);
    RF.LoadAWGMarkers(setupName, srcMsrPin, UnsignedM2D(1, 1, 1), false, RF_MODULATION_I, RF_TONE_1);
    RF.SetWaveformSampleRate(setupName, awgSampleRate, RF_MODULATION_I_Q, RF_TONE_1);
    RF.SetWaveformFilterFrequency(setupName, awgFilterFreq, RF_MODULATION_I_Q, RF_TONE_1);
    RF.SelectSetup(setupName);
    RF.ConnectAWG(srcMsrPin, RF_MODULATION_I_Q, RF_TONE_1);
    RF.EnableAWGMarker(srcMsrPin, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1);
    RF.SetSourceAlcMode(srcMsrPin, RF_ALC_OFF, RF_TONE_1);
    RF.EnableModulation(srcMsrPin);
    RF.SelectWaveform(setupName, srcMsrPin, RF_MODULATION_I_Q, RF_TONE_1);
    RF.SetWaveformLoopCount(setupName, 3, RF_MODULATION_I_Q, RF_TONE_1);
    RF.ConnectTrigger(srcMsrPin, DSP_TRIGGER_START, startSyncRef, RF_MODULATION_I_Q, RF_TONE_1);
    RF.Prepare(); 

    //--------------------------------------------------------------------------
    // Test execution
    for(int ds(0); ds<delayStructs.size(); ++ds)
    {
        DelayStruct &delayStruct(delayStructs[ds]);
        if((test_TriggerDelaysRev2_ExtendedCoverage == false) && (delayStruct.alwaysTest == false))
            continue;

        averages = delayStruct.numLoops;
        sampleRate = delayStruct.sampleRate;
        FloatS samlplingRatio = sampleRate / awgSampleRate;
        FloatS multFact = (sampleRate / awgSampleRate);
        captureSamples = (unsigned)((double)l_size*multFact); // *3 and slice for middle burst

        readbackSamples = captureSamples;

        RF.SetTimeout(1.05 * (((captureSamples * 2) / sampleRate) * utpAvg));
        RF.SetSource(srcMsrPin, maxLevel, srcRfFreq, RF_PERFORMANCE_HIGH_SNR);
        RF.SetDigitizer(srcMsrPin, sampleRate, captureSamples, digFilterFreq, RF_HIGH_PRECISION, utpAvg, RF_AVERAGE_UTP, loops, carrierFreq, RF_IF_FREQUENCY, ifFreq);
        RF.SetMeasureUser(srcMsrPin, RF_INCIDENT, maxExpectedLevel, msrRfFreq, loOffset, RF_FILTER_LOW_PASS, ifFilterFreq, diplexerFreq, RF_PERFORMANCE_HIGH_SNR);

        RF.SetTriggerDelay(srcMsrPin, triggerDelay);
        for(int avgLoop = 0; avgLoop < averages; ++avgLoop)
        {
            RF.ConnectTrigger(srcMsrPin, DSP_TRIGGER_START, startSyncRef);
            RF.Prepare();
            SYS.ConnectSyncRef(trigPin, startSyncRef, SYNC_REF_SOURCE_CPU); // Setup SysTrig Trigger Connections
            RF.StartAWG(srcMsrPin, RF_MODULATION_I_Q, RF_TONE_1);  // Arm the Source
            RF.StartMeasure(srcMsrPin); // Generate the Trigger
            TIME.Wait(10_ms);
            SYS.GenerateTrigger(trigPin); // Wait for the Measure to complete, then calculate power
            timeout = RF.Wait(srcMsrPin);
            RF.StopAWG(srcMsrPin, RF_MODULATION_I_Q, RF_TONE_1);
            timeDomainData.Clear();
            if (timeout.AnyEqual(true)) {
                std::cout << "Test_TriggerDelaysRev2::Digitizer Timeout! " << timeout << std::endl; 
            } 
            else {
                RF.ReadTimeDomain(srcMsrPin, 0, readbackSamples, RF_DATA_RAW, timeDomainData, UTL_VOID);
                RF.ReadDigitizerOverrangeFlag(srcMsrPin, overRangeFlag, UTL_VOID); 
                if (overRangeFlag[0].AnyEqual(true))
                    std::cout << "Test_TriggerDelaysRev2::Digitizer Clipping! " << overRangeFlag[0] << std::endl;
        
                FloatS fixedSampleRate = 100e6;
                FloatM1D timeDomainDataRef;
                UTL::APPS::Channelizer mychan(sampleRate, true);
                IntS chanId = mychan.AddChannel(0.0, 250_KHz, fixedSampleRate);
                mychan.Channelize(timeDomainData);
                FloatM1D resampTimeDomain;
                mychan.RetrieveTimeDomain(chanId, resampTimeDomain);
                resampTimeDomain /= timeDomainData.GetSize();

                timeDomainDataRef = timeDomainDataRef_s/2000;

                UTL::APPS::Channelizer mychanref(sampleRateRef, true);

                IntS chanIdref = mychanref.AddChannel(0.0, sampleRateRef, fixedSampleRate);
                mychanref.Channelize(timeDomainDataRef);
                FloatM1D resampTimeDomainRef;
                mychanref.RetrieveTimeDomain(chanId, resampTimeDomainRef);
                resampTimeDomainRef /= timeDomainDataRef.GetSize();

                FloatM1D pprof;
                FloatM1D pprofref, pprofcap;
                UTL::APPS::ModDemodMath modDemodMath;
                modDemodMath.PhaseProfile(resampTimeDomainRef, UTL::APPS::PHASE_DEG, pprofref); // reference array
                modDemodMath.PhaseProfile(resampTimeDomain, UTL::APPS::PHASE_DEG, pprofcap); // capture arrays

                FloatS1D reference = pprofref[SITE_1];
                FloatM1D capture = pprofcap;
                FloatM1D correl;
                modDemodMath.Correlate(reference, capture, correl);
                FloatM1D indicesArray = MATH.Xtrm(correl);

                if(indicesArray[1] > correl.GetSize()/2)
                    indicesArray.SetValue(1,correl.GetSize() - indicesArray[1]);

                totalDelay += (indicesArray[1]*(1/fixedSampleRate));
            }
            TIME.Wait(1_ms);
        } // AverageLoop
    
        averageDelay=(totalDelay/averages)-triggerDelay;

        if (verboseLevel() >= debugVerboseLevel) {
            if (ds == 0)
                IO.Print(IO.Stdout, "MeasDelay:sampleRate,convRateS1,convRateS2,decimationS1,decimationS2,averages,averageDelayS1,averageDelayS2\n");
            IO.Print(IO.Stdout, "MeasDelay: %9f, %9f, %i, %i, %0.9f\n", sampleRate, RF.GetDigitizerConverterRate(srcMsrPin), RF.GetDigitizerDecimationRatio(srcMsrPin), averages, averageDelay);
        }
        totalDelay = 0.0;        

        // Set the first measured val as the reference for the relative measurements
        if(ds == 0)
            relativeExpected = averageDelay;
    
        // Check absolute measured delay is within the expected tolerance
        //std::cout << "expected: " << expected << " +/- " << tolerance << " Actual: " << averageDelay << std::endl;
        CHECK_CLOSE(expected, averageDelay, tolerance);

        // Check for trigger delay "flatness" across decimations
        // There is an offset between testers, so to test with tighter limits, the
        // relative difference from the first measurement will be verified across all 
        // the different decimations 
        //std::cout << "relativeExpected: " << relativeExpected << " +/- " << relativeTolerance << " Actual: " << averageDelay << std::endl;
        CHECK_CLOSE(relativeExpected, averageDelay, relativeTolerance);
    } // delayStruct Loop
    
    //MK clean up to fix spr184451
    VERBOSE(RF.Initialize() );
//            //VERBOSE(RF.StopAWG( srcMsrPin, RF_MODULATION_I_Q, RF_TONE_1)); //already stopped
//            VERBOSE(RF.DisableModulation(srcMsrPin) );
//            //VERBOSE(RF.SetTriggerDelay(srcMsrPin, 0.0));
//            VERBOSE(RF.DisconnectTrigger(srcMsrPin, DSP_TRIGGER_START));
//            VERBOSE(RF.Prepare());
//            VERBOSE(SYS.DisconnectSyncRef(trigPin)); // Setup SysTrig Trigger Connections                        
//            VERBOSE(RF.DeleteWaveform(setupName));
//            VERBOSE(RF.DeleteSetup( setupName ));                
}

void CheckNoise(PinM msrPin, string comment)
{ 
    IMPORT_UT_CONTEXT(); 
    FloatM1D noise(5, 0), noiseSim(5, 0);
    VERBOSE(RF.Prepare());
    VERBOSE(RF.StartMeasure(msrPin));
    VERBOSE(RF.Wait(msrPin));
    VERBOSE(RF.ReadNoise(msrPin, noise, noiseSim));


    
    VERBOSE_CHECK_CLOSE(msrPin, 5, noise[1], 5); // NFSys
    VERBOSE_CHECK_CLOSE(msrPin,  -3 , noise[2], 5);
    VERBOSE_CHECK_CLOSE(msrPin, 1.5e-5, noise[3],1e-2); 
    VERBOSE_CHECK_CLOSE(msrPin, 7e-5, noise[4], 1e-2);
}


//--------------------------------------------------------------------------------------------------
//  Noise  PinM pin list
//--------------------------------------------------------------------------------------------------
TEST(Test_Noise)
{

    PrintTestName();

    Sites allSites = ActiveSites;
    for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) 
    {    
        RunTime.SetActiveSites(*str);
        FloatS1D frequencies = (double[]) {600e6, 1e9, 4e9, 6e9, 8e9};
        int numFreq = 4;
        if (!is6GHzGen)
            numFreq = 5;
        
        if(isExhaustiveTests){
            frequencies = (double[]) {600e6, 1e9, 2e9, 3e9, 4e9, 5e9, 6e9, 7e9, 8e9, 8.5e9 };
            numFreq = 7;
            if (!is6GHzGen)
                numFreq = 10;
        }
        double pcold_exp_array[4] = {1.6e-5, 1.3e-4, 2.5e-4, 5.0e-4};
        double pcold_error_array[4] = {4e-5, 3e-4, 5e-4, 1e-3};
        double GBW_exp_array[4] = {6.3e-9, 1e-7, 2e-7, 4e-7}; 
        double GBW_error_array[4] = {2e-8, 4e-7, 7e-7, 1.3e-6}; 
    
        // *************************************************************************************************************
        //PinM Version
        PinM srcPin = pina;
        PinM msrPin = pinA;
    
        VERBOSE_CHECK_EQUAL(srcPin, CONNECT_OFF, RF.GetSourceNoiseConnectState(srcPin));
        for (int freqIndex = 0; freqIndex < numFreq; ++freqIndex)
        {
            FloatM msrFrequency = frequencies[freqIndex];
            FloatM srcFrequency = msrFrequency;
    
            //Set and Get Noise Source Frequency M Version
            VERBOSE(RF.DefineSetup("Noise", srcPin, RF_SOURCE_NOISE));
            VERBOSE(RF.ResolveSetup("Noise"));
            VERBOSE(RF.SelectSetup("Noise"));
    
            VERBOSE(RF.SetSourceNoise(srcPin, srcFrequency));
    
            //Set and Get Noise Source Mode
            VERBOSE(RF.SetNoiseSource(srcPin, RF_NOISE_OFF));
            VERBOSE_CHECK_EQUAL(srcPin, RF_NOISE_OFF, RF.GetNoiseSource(srcPin));
    
            VERBOSE(RF.SetNoiseSource(srcPin, RF_NOISE_ON));
            VERBOSE_CHECK_EQUAL(srcPin, RF_NOISE_ON, RF.GetNoiseSource(srcPin));
    
            VERBOSE_CHECK_EQUAL(srcPin, CONNECT_ON, RF.GetSourceNoiseConnectState(srcPin));
    
    
            VERBOSE(RF.DeleteSetup("Noise"));
        } //For FreqIndex
    
        if (!isSim())
        {
            RF.ConnectAutoCalLoadBoard(srcPin, msrPin, RF_AUTOCAL_THRU);
            TIME.Wait(0.05);
        }
    
        VERBOSE(RF.DefineSetup("NoiseSrc", srcPin, RF_SOURCE_NOISE));
        VERBOSE(RF.ResolveSetup("NoiseSrc"));
        VERBOSE(RF.SelectSetup("NoiseSrc"));
    
        VERBOSE(RF.DefineSetup("NoiseMsr", msrPin, RF_MEASURE));
        VERBOSE(RF.ResolveSetup("NoiseMsr"));
        VERBOSE(RF.SelectSetup("NoiseMsr"));
    
        for (int freqIndex = 0; freqIndex < numFreq;  ++freqIndex)
        {
            FloatS msrFrequencyS = frequencies[freqIndex];
            FloatS srcFrequencyS = msrFrequencyS;
    
            FloatM msrFrequencyM = frequencies[freqIndex];
            FloatM srcFrequencyM = msrFrequencyM;
    
            FloatM1D lbSim(8, 0.0);
            FloatM1D lbCalFactors(8, 0.0);
            VERBOSE(RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU, msrFrequencyM, lbCalFactors, lbSim));
            FloatM DUTGain = 10 * MATH.Log(lbCalFactors[2] * lbCalFactors[2] + lbCalFactors[3] * lbCalFactors[3] + 1e-21);
    
            FloatM1D noise(5, 0), noiseSim(5, 0);
            UnsignedS averages = 64;
            string comment = "COMMENT";
    
    
            //ReadCalFactorsNoise
            FloatM ENRCF, PCOLD, GBW, NFSYS, PDSA;
    
            VERBOSE(RF.SetSourceNoise(srcPin, srcFrequencyS));
            VERBOSE(RF.SetMeasureNoiseYFactor(msrPin, msrFrequencyS, srcPin, averages));
            CheckNoise(msrPin, "YFactor");
              
            VERBOSE_CHECK_EQUAL(srcPin, srcFrequencyM, RF.GetMeasureNoiseSourceFrequency(srcPin));
            VERBOSE_CHECK_CLOSE(msrPin, 0, RF.GetMeasureNoiseDUTGain(msrPin), 10);
                
            VERBOSE(RF.SetMeasureNoiseYFactor(msrPin, msrFrequencyS, srcFrequencyS, srcPin, averages));
            CheckNoise(msrPin,comment);
    
            VERBOSE(RF.SetMeasureNoiseYFactor(msrPin, msrFrequencyS, srcPin, DUTGain, averages));
            CheckNoise(msrPin,comment);
    
            VERBOSE(RF.SetMeasureNoiseYFactor(msrPin, msrFrequencyS, srcFrequencyS, srcPin,  DUTGain, averages));
            CheckNoise(msrPin,comment);
            
            for (int LOMode = 0; LOMode <= 1; ++LOMode)
            {
              //LOMODE                            
              VERBOSE(RF.SetMeasureNoiseYFactor(msrPin, msrFrequencyS, srcPin, averages, RF_LO_MODE(LOMode)));
              CheckNoise(msrPin, comment);
    
              VERBOSE(RF.SetMeasureNoiseYFactor(msrPin, msrFrequencyS, srcFrequencyS, srcPin, averages, RF_LO_MODE(LOMode)));
              CheckNoise(msrPin, comment);
        
              VERBOSE(RF.SetMeasureNoiseYFactor(msrPin, msrFrequencyS, srcPin,  DUTGain, averages, RF_LO_MODE(LOMode)));
              CheckNoise(msrPin, comment);
        
              VERBOSE(RF.SetMeasureNoiseYFactor(msrPin, msrFrequencyS, srcFrequencyS, srcPin, DUTGain, averages, RF_LO_MODE(LOMode)));
              CheckNoise(msrPin, comment);
              //Cold Term
              VERBOSE(RF.SetMeasureNoiseTermination(msrPin, msrFrequencyS, srcPin,DUTGain, averages));
              CheckNoise(msrPin, comment);
        
              VERBOSE(RF.SetMeasureNoiseTermination(msrPin, msrFrequencyS, srcPin, DUTGain, averages,RF_LO_MODE(LOMode)));
              CheckNoise(msrPin, comment);
              //BandWidth
              for (int noiseMode = 0; noiseMode<4; ++noiseMode)
              {
                double pcold_exp = pcold_exp_array[noiseMode];
                double GBW_exp = GBW_exp_array[noiseMode];
                double pcold_err = pcold_error_array[noiseMode];
                double GBW_err = GBW_error_array[noiseMode];
        
                //Noise BandWidth       
                VERBOSE(RF.SetMeasureNoiseYFactor(msrPin, msrFrequencyS, srcFrequencyS, srcPin, DUTGain, averages, RF_LO_MODE(LOMode), RF_NOISE_BW(noiseMode)));
                CheckNoise(msrPin,comment);
        
                //Noise BW
                VERBOSE(RF.SetMeasureNoiseTermination(msrPin, msrFrequencyS, srcPin, DUTGain, averages,RF_LO_MODE(LOMode), RF_NOISE_BW(noiseMode)));
                CheckNoise(msrPin, comment);   
    
                RF.ReadCalFactorsNoise(srcPin, RF_CALFACTOR_NOISE_PCOLD, srcFrequencyS, PCOLD);
                VERBOSE_CHECK_CLOSE(srcPin, pcold_exp, PCOLD, pcold_err);  
                                                              
                RF.ReadCalFactorsNoise(msrPin, RF_CALFACTOR_NOISE_GAIN_BANDWIDTH, srcFrequencyS, GBW);
                VERBOSE_CHECK_CLOSE(srcPin, GBW_exp, GBW, GBW_err);  
                RF.ReadCalFactorsNoise(msrPin, RF_CALFACTOR_NOISE_NFSYS, srcFrequencyS, NFSYS);
                VERBOSE_CHECK_CLOSE(srcPin, 10.0, NFSYS, 4.0);
        
                RF.ReadCalFactorsNoise(srcPin, RF_CALFACTOR_NOISE_PORT_DSA, srcFrequencyS, PDSA);
                VERBOSE_CHECK_CLOSE(srcPin, 15.0, PDSA, 15.0);
        
                RF.ReadCalFactorsNoise(srcPin, RF_CALFACTOR_NOISE_ENR, srcFrequencyS, ENRCF); 
                VERBOSE_CHECK_CLOSE(srcPin, 15, ENRCF, 2);
            
            }
          }  
        } //For freqIndex   
    
        // *************************************************************************************************************
        //PinML Version
        //define pins
        PinML srcPins = pina + pinb;
        PinML msrPins = pinA + pinB;
    
        for (int freqIndex = 0; freqIndex < numFreq; ++freqIndex)
        {
            PinML srcPins = pina + pinA;
            PinML msrPins = pinb + pinB;
    
    
            FloatM msrFrequency = frequencies[freqIndex];
            FloatM srcFrequency = msrFrequency;
            //Set and Get Noise Source Frequency M Version
    
            VERBOSE(RF.DefineSetup("Noise", srcPins, RF_SOURCE_NOISE));
            VERBOSE(RF.ResolveSetup("Noise"));
            VERBOSE(RF.SelectSetup("Noise"));
    
            VERBOSE(RF.SetSourceNoise(srcPins, srcFrequency));
    
            //Set and Get Noise Source Mode
            VERBOSE(RF.SetNoiseSource(srcPins, RF_NOISE_OFF));
            VERBOSE_CHECK_EQUAL(srcPins, RF_NOISE_OFF, RF.GetNoiseSource(srcPins));
            VERBOSE(RF.DeleteSetup("Noise"));
        } //For FreqIndex
    
        for (int pinIndex = 0; pinIndex < srcPins.GetNumPins(); ++pinIndex  )
        {
            VERBOSE(RF.DefineSetup("NoiseSrc", srcPins, RF_SOURCE_NOISE));
            VERBOSE(RF.ResolveSetup("NoiseSrc"));
            VERBOSE(RF.SelectSetup("NoiseSrc"));
    
            VERBOSE(RF.DefineSetup("NoiseMsr", msrPins, RF_MEASURE));
            VERBOSE(RF.ResolveSetup("NoiseMsr"));
            VERBOSE(RF.SelectSetup("NoiseMsr"));
            if (!isSim())
            {
                RF.ConnectAutoCalLoadBoard( srcPins[pinIndex],  msrPins[pinIndex], RF_AUTOCAL_THRU);
                TIME.Wait(0.05);
            }
    
            for (int freqIndex = 0; freqIndex < numFreq;  ++freqIndex)
            {
                FloatS msrFrequencyS = frequencies[freqIndex];
                FloatS srcFrequencyS = msrFrequencyS;
    
                FloatM msrFrequencyM = frequencies[freqIndex];
                FloatM srcFrequencyM = msrFrequencyM;
    
                FloatM1D noise(5, 0), noiseSim(5, 0);
    
                UnsignedS averages = 64;
    
                FloatM1D lbSim(8, 0.0);
                FloatM1D lbCalFactors(8, 0.0);
    
                VERBOSE(RF.ReadAutoCalLoadBoardFactors( srcPins[pinIndex],  msrPins[pinIndex], RF_AUTOCAL_THRU, msrFrequencyM, lbCalFactors, lbSim));
                FloatM DUTGain = 10 * MATH.Log(lbCalFactors[2] * lbCalFactors[2] + lbCalFactors[3] * lbCalFactors[3] + 1e-21);
                //cout<<"Src: " << srcPins[pinIndex]   <<  "\tMsr: "<< msrPins[pinIndex]   <<"\tLBLoss: "  << DUTGain  <<endl;
    
                //ReadCalFactorsNoise
                FloatM ENRCF, PCOLD, GBW, NFSYS, PDSA;
                string comment = "PinML";
    
                VERBOSE(RF.SetSourceNoise(srcPins, srcFrequencyM));
                VERBOSE(RF.SetMeasureNoiseYFactor(msrPins, msrFrequencyM, srcPins, averages));
                VERBOSE(CheckNoise( msrPins[pinIndex], comment));
    
                VERBOSE_CHECK_CLOSE(msrPins[pinIndex], 0, RF.GetMeasureNoiseDUTGain(msrPins[pinIndex]), 10);
    
                VERBOSE(RF.SetMeasureNoiseYFactor(msrPins, msrFrequencyM, srcFrequencyM, srcPins, averages));
                VERBOSE(CheckNoise( msrPins[pinIndex], comment));
    
                VERBOSE(RF.SetMeasureNoiseYFactor(msrPins, msrFrequencyM, srcPins, DUTGain, averages));
                VERBOSE(CheckNoise( msrPins[pinIndex], comment));
    
                VERBOSE(RF.SetMeasureNoiseYFactor(msrPins, msrFrequencyM, srcFrequencyM, srcPins,  DUTGain, averages));
                VERBOSE(CheckNoise( msrPins[pinIndex], comment));
                
                for (int LOMode = 0; LOMode <= 1; ++LOMode)
                {                    
                  //LOMODE
                  VERBOSE(RF.SetMeasureNoiseYFactor(msrPins, msrFrequencyM, srcPins, averages, RF_LO_MODE(LOMode)));
                  VERBOSE(CheckNoise( msrPins[pinIndex], comment));
        
                  VERBOSE(RF.SetMeasureNoiseYFactor(msrPins, msrFrequencyM, srcFrequencyM, srcPins, averages, RF_LO_MODE(LOMode)));
                  VERBOSE(CheckNoise( msrPins[pinIndex], comment));
        
        
                  VERBOSE(RF.SetMeasureNoiseYFactor(msrPins, msrFrequencyM, srcPins,  DUTGain, averages, RF_LO_MODE(LOMode)));
                  VERBOSE(CheckNoise( msrPins[pinIndex], comment));
        
        
                  VERBOSE(RF.SetMeasureNoiseYFactor(msrPins, msrFrequencyM, srcFrequencyM, srcPins, DUTGain, averages, RF_LO_MODE(LOMode)));
                  VERBOSE(CheckNoise( msrPins[pinIndex], comment));
                    
                  //Cold Term
                  VERBOSE(RF.SetMeasureNoiseTermination(msrPins, msrFrequencyM, srcPins, DUTGain, averages));
                  VERBOSE(CheckNoise( msrPins[pinIndex], comment));
        
                    
                  VERBOSE(RF.SetMeasureNoiseTermination(msrPins, msrFrequencyM, srcPins, DUTGain, averages,RF_LO_MODE(LOMode)));
                  VERBOSE(CheckNoise( msrPins[pinIndex], comment));
                  //BandWidth 
                  for (int noiseMode = 0; noiseMode<4; ++noiseMode)
                  {
        
                    //Noise BandWidth        
                    VERBOSE(RF.SetMeasureNoiseYFactor(msrPins, msrFrequencyM, srcFrequencyM, srcPins, DUTGain, averages, RF_LO_MODE(LOMode), RF_NOISE_BW(noiseMode)));
                    VERBOSE(CheckNoise( msrPins[pinIndex], comment));   
        
                    //Noise BW
                    VERBOSE(RF.SetMeasureNoiseTermination(msrPins, msrFrequencyM, srcPins, DUTGain, averages, RF_LO_MODE(LOMode), RF_NOISE_BW(noiseMode)));
                    VERBOSE(CheckNoise( msrPins[pinIndex], comment));
                }    
              }
            } //For freqIndex
        }//For Pin Index.  LB connection
    }//SiteIter
    RunTime.SetActiveSites(allSites);
}

//tests a specific duty cycle modulated waveform 
//unit test is specifically for the new overload of 
//power meter measure to support modulation
//will pass with the overload, will not pass with the old api
TEST(Test_Power_Meter)
{
    PrintTestName();

    double level = 0.0;
    double frequency[2] = {1e9, 6e9};

    FloatM power;
    double error = 2.0;
    double errorRel = 1;  //should be less but due to large Gen Level steps
    int    testId = 0;
    
    PinM srcPin = pina;

    FloatS rfFreq = 1.0e9;
    
    //Site Variables
    Sites allSites = ActiveSites;
    int numActiveSites = ActiveSites.GetNumSites();
    
    if (numActiveSites > 2) {
        RunTime.SetActiveSites(buddySites[0]); // only run for 2 SITES
    }
    else {
        RunTime.SetActiveSites(allSites);
    }


    // Setup AWG
    UnsignedS nAwg = 810000;
    FloatS fsAwg = 90e6;
    FloatS1D iAry(nAwg/9, 1),qAry(nAwg, 0);
    iAry.Resize(nAwg);
    
    StringS waveName;
    StringS setupName;
    
    setupName = "ModPowerMeter";
    VERBOSE(RF.DeleteSetup( setupName ));
    if (numGens < 2)
        VERBOSE(RF.DefineSetup ( setupName, srcPin, RF_SOURCE_MOD, RF_GEN_SPLIT));
    else
        VERBOSE(RF.DefineSetup ( setupName, srcPin, RF_SOURCE_MOD, RF_GEN_PER_PORT));
    waveName = "wave0";

    VERBOSE(RF.ResolveSetup( setupName ));
    VERBOSE(RF.SelectSetup ( setupName ));

    VERBOSE(RF.DefineWaveform               (waveName, srcPin, fsAwg, 10e6, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.LoadWaveform                 (waveName, iAry, qAry, false, RF_TONE_1));
    VERBOSE(RF.SetWaveformSampleRate        (waveName, fsAwg, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.SetWaveformFilterFrequency   (waveName, 10e6, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.SetWaveformLoopCount         (waveName, 0, RF_MODULATION_I_Q, RF_TONE_1));
    
    VERBOSE(RF.SelectWaveform   (waveName, srcPin, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.ConnectAWG       ( srcPin, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.EnableModulation ( srcPin ));
    
    if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard( srcPin, RF_AUTOCAL_POWER_SENSOR ));
    TIME.Wait(1.0);

    //loop set of frequencies
    for (int freqIndex = 0; freqIndex < 2; freqIndex++)
    {
        double rfFreq = frequency[freqIndex];
        
        double testLevel = 0.0;
        std::ostringstream title;
        title << "\n===================================================================\n";
        char freqAndLevel[100];
        snprintf(freqAndLevel, 100, "==== FREQ: %.1e  LEVEL: %2.1f ==============\n", rfFreq, testLevel);
        
        title << freqAndLevel;
        title << "==== Pins: " << srcPin << " ==== Source Mode: " << setupName <<endl;
        
        subTestHeader(title.str().c_str());

        testId++;
        if (verboseLevel() >= 3) 
            std::cout << "\t\t" << setupName << ": " << testId << ",Power Meter Test, Freq: " << rfFreq << ", Level: " << testLevel << std::endl;

        VERBOSE(RF.SetSource( srcPin, -40.0, rfFreq, RF_PERFORMANCE_HIGH_SNR));  //Call SetSource so AWG can lookup correct RF Freq from Cache
        VERBOSE(RF.Prepare());
            
            VERBOSE(RF.StartAWG( srcPin, RF_MODULATION_I_Q, RF_TONE_1));

        VERBOSE(RF.SetSource( srcPin, testLevel, rfFreq, RF_PERFORMANCE_HIGH_SNR));  
        TIME.Wait( 3.0e-3 );
            
        FloatM measPower;
        FloatM msrLvl  (6.0);
        FloatM defFreq (rfFreq);
        FloatM freqM1D (defFreq);
        IntS avg       (10);
        FloatS aperture = nAwg/fsAwg;
        FloatS dutyCycle (0.1111);
        double absVal = testLevel; 
        if (verboseLevel() >= 3) 
            std::cout << "\t\t AvgPower Expected: " << absVal << std::endl;
            
        FloatM1D powerResults(30);
        for (int j=0; j < 30; ++j){
            VERBOSE(RF.MeasureAutoCalLoadBoardPower(srcPin, msrLvl, freqM1D, avg, aperture, dutyCycle, measPower, FloatM(absVal)));
            powerResults.SetValue(j, measPower);
            if (verboseLevel() >= 5) 
                std::cout << "\t\t Meas: " << measPower << std::endl;
        }
        
        FloatM1D measureLin = CONV.dBToPowerRatio(powerResults);
        FloatM measureAverage = MATH.Average(measureLin);
        //measureAverage *= 9; //correct for duty cycle
        FloatM averagePowerdB = CONV.PowerRatioTodB(measureAverage);
        FloatM range = MATH.Max(powerResults) - MATH.Min(powerResults);
        

        //Test absolute power against error
        VERBOSE_CHECK_CLOSE(srcPin, absVal, averagePowerdB, error);
        
        //checking the repeatibility
        VERBOSE_CHECK_CLOSE(srcPin, 0.0, range, errorRel);

        //Terminate the source
        VERBOSE(RF.SetSource( srcPin, -100.0, rfFreq, RF_PERFORMANCE_HIGH_LINEARITY));
        VERBOSE(RF.Terminate( srcPin ));
        
    } //For freq...
    
    VERBOSE(RF.StopAWG( srcPin, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.DisableModulation(srcPin) );
    VERBOSE(RF.Prepare()); 
    VERBOSE(RF.DeleteSetup( setupName ));
    //restore all sites
    RunTime.SetActiveSites(allSites);           

}  

//------------------------------------------------------------------------------------------
// Modulated Tone, Carrier Suppresion and Sideband Suppression in GenPerPort and Split mode
//------------------------------------------------------------------------------------------
TEST(Test_Source_Modulated) 
{
    PrintTestName();

    double level[3] = {-10.0, 0.0, 10.0};
    FloatS1D levels(level);
    double frequency[4] = {0.6e9, 2e9, 5e9, 8e9};
    FloatS1D freqs(frequency);
    
    PinML pinsUsed = pina + pinA;
    if (isExhaustiveTests) {
        pinsUsed = pinsUsed + pinb + pinB + pinc + pinC + pind + pinD; 
    }
    
    FloatM power;
    double error = 2.0;     //wanted tone level error w. power meter
    double errorDig = 4.0;  //wanted tone level error over coupler inc
    double errorFc  = 50;   //carrier suppression error on 90dBc expected (min 40dB carrier suppr)
    double errorSSB = 20;   //unwanted sideband suppression error: wide open up since we don't cal I/Q skew
    int    testId = 0;
    
    Sites allSites = ActiveSites;
    int numActiveSites = ActiveSites.GetNumSites();

    // Setup AWG
    UnsignedS nAwg = 1024;
    FloatS fsAwg = 102.4e6;
    FloatS1D iAry,qAry;
    iAry.Resize(nAwg);
    qAry.Resize(nAwg);
    FloatS bbFreq(1_MHz);
    //modulated cw:
    iAry = MATH.SineFrequency(fsAwg, nAwg, 1.0, bbFreq, 90.0); //89.5  I/Q phase imbal isn't calibrated: poor sideband suppr 
    qAry = MATH.SineFrequency(fsAwg, nAwg, 1.0, bbFreq);

    StringS waveName;
    StringS setupName;
    
    //loop pins
    for (PinMLIter pinIndex = pinsUsed.Begin(); !pinIndex.End(); ++pinIndex) 
    {
        PinM srcPinz = *pinIndex;
        
        for (int genMode = 0; genMode<6; ++genMode)
        {
            //Gen Per Port
            // skip these tests for system with 1 generator 
            if (genMode == 0 || genMode == 1) //GenMode 0 for buddySites[0], GenMode 1 for buddySites[1]
            {
                if (numGens < 2) 
                    continue;  
                    
                if (numActiveSites <= 2 && genMode == 1)                     
                    continue;
                    
                RunTime.SetActiveSites(buddySites[genMode]);

                setupName = "ModGenPerPort";
                waveName = "wave1MHz";
                VERBOSE(RF.DeleteSetup( setupName ));
                VERBOSE(RF.DefineSetup ( setupName, srcPinz, RF_SOURCE_MOD, RF_GEN_PER_PORT));
                if (numActiveSites > 2) // add suffix if Quad Site
                    waveName = waveName + "_" + IntS(genMode);
            }
            else if (genMode == 2)
            {
                RunTime.SetActiveSites(allSites); //allSites
                setupName = "ModGenSplit";
                waveName = "wave1MHz_split";
                VERBOSE(RF.DeleteSetup( setupName ));
                VERBOSE(RF.DefineSetup ( setupName, srcPinz, RF_SOURCE_MOD, RF_GEN_SPLIT));
            }
            else if (genMode == 3)
            {
                if (!isKS)
                    continue;
                    
                // if only one KS, can only run 1 brick (since only one gen can be modulated with KS)
                if (numAWGKS < 2)
                    RunTime.SetActiveSites(buddySites[0]);
                else
                    RunTime.SetActiveSites(allSites); //allSites
         
                setupName = "ModGenSplitKSawg";
                waveName = "wave1MHz_KSsplit";
                VERBOSE(RF.DeleteSetup( setupName ));
                VERBOSE(RF.DefineSetup ( setupName, srcPinz, RF_SOURCE_MOD, RF_GEN_SPLIT_EXTERNAL));
            }
            else
            {
                if (numGens < 2 || !isKS || numAWGKS < 2)
                    continue;                          
             
                if (numActiveSites <= 2 && genMode == 5)                     
                    continue;
                    
                RunTime.SetActiveSites(buddySites[(genMode-4)]);
                
                setupName = "ModGenPerPortKSawg";
                waveName = "wave1MHz_KS";
                VERBOSE(RF.DeleteSetup( setupName ));
                VERBOSE(RF.DefineSetup ( setupName, srcPinz, RF_SOURCE_MOD, RF_EXTERNAL));
                if (numActiveSites > 2) // add suffix if Quad Site
                    waveName = waveName + "_" + IntS(genMode-4);
            
            }            
            VERBOSE(RF.DefineSetup ( setupName, srcPinz, RF_MEASURE));
            VERBOSE(RF.ResolveSetup( setupName ));
            VERBOSE(RF.SelectSetup ( setupName ));

            VERBOSE(RF.DefineWaveform               (waveName, srcPinz, fsAwg, 50e6, RF_MODULATION_I_Q, RF_TONE_1));
            VERBOSE(RF.LoadWaveform                 (waveName, iAry, qAry, false, RF_TONE_1));
            VERBOSE(RF.SetWaveformSampleRate        (waveName, fsAwg, RF_MODULATION_I_Q, RF_TONE_1));
            VERBOSE(RF.SetWaveformFilterFrequency   (waveName, 50e6, RF_MODULATION_I_Q, RF_TONE_1));
            VERBOSE(RF.SetWaveformLoopCount         (waveName, 0, RF_MODULATION_I_Q, RF_TONE_1));
            
            VERBOSE(RF.SelectWaveform   (waveName, srcPinz, RF_MODULATION_I_Q, RF_TONE_1));
            VERBOSE(RF.ConnectAWG       ( srcPinz, RF_MODULATION_I_Q, RF_TONE_1));
            VERBOSE(RF.EnableModulation ( srcPinz ));
            
            //loop set of frequencies
            for (int freqIndex = 0; freqIndex < freqs.GetSize(); freqIndex++)
            {
                double rfFreq = freqs[freqIndex];  
                                       
                if ((rdVersion<8 || is6GHzGen) && rfFreq>6.0e9) continue;              
                for (int levIdx =0; levIdx<levels.GetSize(); ++levIdx)
                {
                    double testLevel = levels[levIdx];
                    
                    // Skip test for 10dbm and 8GHz for GPP setups
                    // (This setup requires the generator to be above the max generator level permitted (18dbm))
                    if (testLevel == 10 && rfFreq == 8e9 && (genMode != 2 && genMode != 3)) 
                        continue;
                        
                    std::ostringstream title;
                    title << "\n===================================================================\n";
                    char freqAndLevel[100];
                    snprintf(freqAndLevel, 100, "==== FREQ: %.1e  LEVEL: %2.1f ==============\n", rfFreq, testLevel);
                    
                    title << freqAndLevel;
                    title << "==== Pins: " << srcPinz << " ==== Source Mode: " << setupName <<endl;
                    
                    subTestHeader(title.str().c_str());
        
                    testId++;

                    if (verboseLevel() >= 3) 
                        std::cout << "\t\t" << setupName << ": " << testId << ",1 Tone Modulated Test, Freq: " << rfFreq << ", Level: " << testLevel << std::endl;

                    if (genMode < 2 && verboseLevel() >= 3) //Print Sites when Gen Per Port setup
                    {
                        std::cout << "\t\t Sites: " << buddySites[genMode] << std::endl; 
                    }
                    VERBOSE(RF.SetSource( srcPinz, -40.0, rfFreq, RF_PERFORMANCE_HIGH_SNR));  //Call SetSource so AWG can lookup correct RF Freq from Cache
                    VERBOSE(RF.SetMeasure(srcPinz, RF_INCIDENT, testLevel, rfFreq+bbFreq, 100_kHz, 4)); //wanted tone
                    VERBOSE(RF.Prepare()); //now that RF freq is given, can apply proper awg I/Q calfactors, etc.
                        
//                 FloatM1D cal2 = cal.Slice(0, 1);
                    if (!levIdx)
                        VERBOSE(RF.StartAWG( srcPinz, RF_MODULATION_I_Q, RF_TONE_1));
        
                    VERBOSE(RF.SetSource( srcPinz, testLevel, rfFreq, RF_PERFORMANCE_HIGH_SNR));  //Performance mode is a don't care here, just testing PAPR API
                    TIME.Wait( 3.0e-3 );
                        
                    FloatM measPower;
                    if (verboseLevel() >= 3) 
                        std::cout << "\t\t AvgPower Expected: " << testLevel << std::endl;
                        
                    if (genMode == 2 || (genMode == 3 && numAWGKS > 1)) // 2 Sites at a time for Split mode setups
                    {
                        for (int j = 0; j < (numActiveSites/2); j++)
                        {
                            RunTime.SetActiveSites(buddySites[j]);
                            if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard( srcPinz, RF_AUTOCAL_POWER_SENSOR ));
                            if (!isSim()) TIME.Wait(ALBConnectDelay);
                            VERBOSE(RF.MeasureAutoCalLoadBoardPower(srcPinz, testLevel, rfFreq, measPower, FloatM(testLevel)));                     
                        } 
                        RunTime.SetActiveSites(allSites);                       
                    }
                    else
                    {
                        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard( srcPinz, RF_AUTOCAL_POWER_SENSOR ));
                        if (!isSim()) TIME.Wait(ALBConnectDelay);
                        VERBOSE(RF.MeasureAutoCalLoadBoardPower(srcPinz, testLevel, rfFreq, measPower, FloatM(testLevel)));  
                    }
                    
                    if (verboseLevel() >= 5) 
                        std::cout << "\t\t Meas: " << measPower << std::endl;

                    //Test absolute power w. power meter against error
                    VERBOSE_CHECK_CLOSE(srcPinz, testLevel, measPower, error);
                    
                    //digitize wanted tone
                    VERBOSE(RF.StartMeasure(srcPinz));
                    FloatM digPower, digPowerUnwanted, digPowerFc;
                    VERBOSE(RF.ReadPower(srcPinz, digPower, FloatM(testLevel)));
                    //Test tone level against error
                    //VERBOSE_CHECK_CLOSE(srcPinz, testLevel, digPower, errorDig); //don't care about abs level over inc coupler path, only relative: 
                    
                    //unwanted sideband level depends on raw I/Q time skew (we don't cal phase imbalance)
                    VERBOSE(RF.SetMeasure(srcPinz, RF_INCIDENT, testLevel, rfFreq-bbFreq, 100_kHz, 16));
                    VERBOSE(RF.Prepare());
                    TIME.Wait( 3.0e-3 );   
                    VERBOSE(RF.StartMeasure(srcPinz));
                    VERBOSE(RF.ReadPower(srcPinz, digPowerUnwanted, FloatM(-99.0)));                
                    //Carrier should be low ~50dB down from wanted SB since we cal IQ offset
                    VERBOSE(RF.SetMeasure(srcPinz, RF_INCIDENT, testLevel, rfFreq, 100_kHz, 16));
                    VERBOSE(RF.Prepare());
                    TIME.Wait( 3.0e-3 );   
                    VERBOSE(RF.StartMeasure(srcPinz));
                    VERBOSE(RF.ReadPower(srcPinz, digPowerFc, FloatM(-99.0)));
                    FloatM sideBandSupr = digPower - digPowerUnwanted;  //sideBandSupr.Print();
                    FloatM carrierSupr = digPower - digPowerFc;         //carrierSupr.Print();                
                    //Test carrier suppresion against error
                    VERBOSE_CHECK_CLOSE(srcPinz, 90, carrierSupr, errorFc);
                    //VERBOSE(checkGreater(carrierSupr, 65.0)); //this won't update final test result correctly
                      
                    //Test sideBandSupr against error (poor since we don't cal I/Q phase imb)
                    VERBOSE_CHECK_CLOSE(srcPinz, 25, sideBandSupr, errorSSB); 
                    //VERBOSE(checkGreater(sideBandSupr, 9.0)); //this won't update final test result correctly                                        
                } //level loop
        
                //Terminate the source
                VERBOSE(RF.SetSource( srcPinz, -100.0, rfFreq, RF_PERFORMANCE_HIGH_LINEARITY));
                VERBOSE(RF.Terminate( srcPinz ));
                
            } //For freq...
            //clean up
            VERBOSE(RF.StopAWG( srcPinz, RF_MODULATION_I_Q, RF_TONE_1));
            VERBOSE(RF.DisableModulation(srcPinz) );
            VERBOSE(RF.Prepare());            
            VERBOSE(RF.DeleteSetup( setupName ));
            
        } //For genMode...
        
        RunTime.SetActiveSites(allSites);    
        
    } //For pins...

}  //Source Modulated <end>

// routines for overshoot test below
FloatM1D FindMaxOvershootFromRFenv(FloatM1D RFenv, FloatS lowestSweepLevel_dBm, BoolS debug, SITE site)
{   //return max overshoot in dB, its index in td array, startSweepLevelMeasured, stopSweepLevelMeasured
    FloatM1D overshoot(4,0);
    BoolS firstBurstFound(true);

    FloatS ovrshoot(0), startSweepLevel(0), stopSweepLevel(0);
    IntS ovrshootIdx(0);
    FloatS1D env = RFenv[site];
    IntS startBurstIndx= 0;
    IntS stopBurstIndx = 0;
    bool startBurstIndxFound = false;
    bool stopBurstIndxFound = false;
    FloatS deadSpace = 20_dB;
    FloatS envThreshold = lowestSweepLevel_dBm - deadSpace;
    FloatS startBurstTol = 4_dB;
    FloatS startBurstMin = lowestSweepLevel_dBm - startBurstTol;
    for (int i=1; i<env.GetSize(); i++)
    {            
        //if not deadspace, look for burst start
        FloatS sample_dBm = env[i];//10*MATH.Log(td[i]*td[i]*10+1e-12);
        //grab start/stopSweepLevel
        if (i==1)
        {   //low level is noisy - should be averaged
            startSweepLevel = MATH.Average(env.Slice(i, i+100));               
        }    
        if (i==(env.GetSize()-1))  
            stopSweepLevel = sample_dBm; 
        FloatS prevSample_dBm = env[i-1];
        if (sample_dBm > startBurstMin && prevSample_dBm < startBurstMin)
        {
            startBurstIndxFound = true;
            startBurstIndx = i; 
            if (debug)
            {
                StringS startIdx("MK last startBurstIndx:"+startBurstIndx.GetText());
                startIdx.Print();
            }                  
        }    
        
        if (startBurstIndxFound)
        {
            //look for burst start 
            if ((sample_dBm <  envThreshold && prevSample_dBm > envThreshold) || i==(env.GetSize()-1))
            {
                stopBurstIndxFound = true;
                stopBurstIndx = i; 
                envThreshold = envThreshold + 1;  
                startBurstMin = startBurstMin + 1;
                if (debug)
                {
                    StringS stopIdx("MK last stopBurstIndx:"+stopBurstIndx.GetText());
                    stopIdx.Print();
                }    
            }
            if (stopBurstIndxFound)
            { //check that start and stop isn't in the dead zone:                     
                if(debug) 
                {
                    startBurstIndx.Print();
                    stopBurstIndx.Print(); 
                }    
                FloatS start_dBm = env[startBurstIndx];

                if ((start_dBm>startBurstMin ) && ((stopBurstIndx-startBurstIndx)>800))//|| (i==(td.GetSize()-1)))
                {  
                    FloatS1D dBmSlice = env.Slice(startBurstIndx, stopBurstIndx-1);
                    FloatS1D midHalfSlice = dBmSlice.Slice(dBmSlice.GetSize()/4, 3*dBmSlice.GetSize()/4);
                    FloatS1D tenS1D(midHalfSlice.GetSize(),10);
                    FloatS avgmW = MATH.Average( MATH.Pow(tenS1D, midHalfSlice/10.0) );//stopBurstIndx-1));
   
                    FloatS1D max_min=MATH.Xtrm(dBmSlice);//Return  An array of 4 elements containing the maximum value, its index, the minimum value and its index
                    FloatS max_dBm = max_min[0];
                    IntS maxIdx = max_min[1]+startBurstIndx;
                    FloatS avg_dBm = 10*MATH.Log(avgmW+1e-12);
                    FloatS ovrshtTemp = max_dBm - avg_dBm; 
                    if (firstBurstFound)
                    {
                        firstBurstFound = false;
                        startSweepLevel = avg_dBm;
                    }                        
                    if (debug)
                    {
                        max_dBm.Print();
                        avg_dBm.Print();
                        ovrshtTemp.Print();
                    }
                    if (ovrshtTemp>ovrshoot && max_dBm>lowestSweepLevel_dBm)
                    {
                        ovrshoot = ovrshtTemp;
                        ovrshootIdx = maxIdx;
                    }
                }//end if (start_dBm>startBurstMin )
                startBurstIndxFound = false;
                stopBurstIndxFound = false;                                        
            } //end if (stopBurstIndxFound)             
        } //end if (startBurstIndxFound) 
    } //for i td[i]
    if (debug)
    {
        StringS overshootResutls(" overshootResutls[0..3]:");
        overshootResutls.Print();
        ovrshoot.Print();
        ovrshootIdx.Print();
        startSweepLevel.Print();
        stopSweepLevel.Print();
    }    
    overshoot[site][0] = ovrshoot;
    overshoot[site][1] = ovrshootIdx;
    overshoot[site][2] = startSweepLevel;
    overshoot[site][3] = stopSweepLevel;
    return overshoot;
} //end of FindMaxOvershootFromRFenv()

FloatM1D ComplexToReal(FloatM1D cmplx_td)
{
    FloatM1D real_td(cmplx_td.GetSize()/2,0);
    for (int i=0; i<cmplx_td.GetSize(); i=i+2)
    {
        real_td.SetValue(i/2, MATH.Sqrt(cmplx_td[i]*cmplx_td[i]+cmplx_td[i+1]*cmplx_td[i+1]));
    }
    return real_td;
} //end of ComplexToReal()

FloatM1D ComplexToEnv(FloatM1D cmplx_td)
{   //take calibrated cmplx time domain and return RF envelope in dBm
    FloatM1D RFenv(cmplx_td.GetSize()/2,0), real_td(cmplx_td.GetSize()/2,0);
    for (int i=0; i<cmplx_td.GetSize(); i=i+2)
    {
        RFenv.SetValue(i/2, 10*MATH.Log((cmplx_td[i]*cmplx_td[i]+cmplx_td[i+1]*cmplx_td[i+1])*10+1e-12));
    }
    return RFenv;
}

//------------------------------------------------------------------------------------------
// Overshoot regression sweep (spr185514) in GenPerPort/Split and normal/maxLevel modes
//------------------------------------------------------------------------------------------
TEST(Test_Source_Overshoot)
{
    PrintTestName();
    //test params
    FloatS LevelStart = -40_dBm; //unless in maxLevelMode
    FloatS LevelStop = 10_dBm;
    FloatS LevelStep = 1_dB;
    
    BoolS debugFlag = false;
    BoolS UseSplitMode = false; 
    BoolS UseMaxLevel = false;
    
    double frequency[4] = {0.6e9, 2e9, 5e9, 8e9};
    FloatS1D freqs(frequency);


    double errorLim = 1;     // ~2dB max overshoot 
    double levelLim = 2;     // +/-2dB programmed stop level
    double stepLim = 0.1;     // +/-0.1dB avg step error
    
    int    testId = 0;

    //msr setup       
    FloatS msrLevel = LevelStop;
    FloatS loOffset = 250_MHz;
    FloatS digFs = 1_MHz;
    UnsignedS digN = 150_ms*digFs;
      
    RF.Initialize();            
    UTL::APPS::ModDemodHw VSA;  
    Sites allSites = ActiveSites;
    
    int loopPins = 4;
    if (!isExhaustiveTests) {
        RunTime.SetActiveSites(*ActiveSites.Begin());
        loopPins = 1;
    }

    // Loop sites.  We can only test one site at a time in ALB loopback.
    for (SiteIter si(ActiveSites.Begin()); !si.End(); ++si) 
    {
        SITE const site(*si);
        RunTime.SetActiveSites(site); 
        
        PinM fourpinsToTest[] = {pina, pinb, pinc, pind};//source
        PinM fourpinsToMsr[] = {pinA, pinB, pinC, pinD}; //measure   
        //loop pins
        for (int pinIter = 0; pinIter < loopPins; pinIter++)
        {
            PinM srcPinz = fourpinsToTest[pinIter];
            PinM msrPinz = fourpinsToMsr[pinIter];
                                            
            if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard( srcPinz, msrPinz, RF_AUTOCAL_THRU_10DB));
                TIME.Wait(ALBConnectDelay);

            //loop genMode GPP(0) or split(1)
            for (int genMode = 0; genMode<2; ++genMode) 
            { 
                //no need to skip these tests for system with 1 generator since we are in a site/pin loop
//                if ( (genMode == 0)&&(numGens < 2) ) 
//                        continue;   
                //Gen Per Port
                UseSplitMode = genMode; 
                if (genMode == 0)
                    VERBOSE(RF.DefineSetup("setup_overshoot", srcPinz, RF_SOURCE_CW));  
                else
                    VERBOSE(RF.DefineSetup("setup_overshoot", srcPinz, RF_SOURCE_CW, RF_GEN_SPLIT));

                VERBOSE(RF.DefineSetup("setup_overshoot", msrPinz, RF_MEASURE));
                VERBOSE(RF.ResolveSetup("setup_overshoot"));
                VERBOSE(RF.SelectSetup("setup_overshoot"));                                                        

                //loop maxMode 0= normal mode, 1=maxLevelMode
                for (int maxMode = 0; maxMode < 2; maxMode++) 
                {                        
                    UseMaxLevel = maxMode;
                    if (UseMaxLevel) 
                    {
                        LevelStart = -25;
                        LevelStop  = 5;
                    }
                    else
                    {
                        LevelStart = -40;
                        LevelStop  = 10;                    
                    }  
                    //loop set of frequencies
                    for (int freqIndex = 0; freqIndex < freqs.GetSize(); freqIndex++)
                    {    
                        FloatS freq = freqs[freqIndex];
                        
                        if (!isExhaustiveTests && freqIndex == 0) { //Only test all freqs for Exhaustive
                            freq = 1e9;
                        } else if (!isExhaustiveTests && freqIndex != 0) {
                            continue;
                        }
                                                                                           
                        if ((rdVersion<8 || is6GHzGen) && freq>6.0e9) 
                            continue; 
                          
                        FloatM ALBgain(0);                           
                        if (UseMaxLevel)
                            RF.SetSource( srcPinz, LevelStart, freq, RF_PERFORMANCE_HIGH_LINEARITY, LevelStop);
                        else
                            RF.SetSource( srcPinz, LevelStart, freq );
                                                         
                        //setup measure using VSA lib  - allow 3dB overshoot enough to fail HUT at maxLevel            
                        VSA.MeasureSetup(msrPinz, msrLevel-7, freq, -loOffset, digFs, digN, 1, 900_MHz, 1_GHz, loOffset);
                    
                        TIME.Wait(10_ms);
                        
                        VSA.StartMeasure();
                        // start level sweep
                        for(double lvl = LevelStart; lvl<=LevelStop; lvl+=LevelStep)
                        {                                    
                            if (UseMaxLevel)
                                RF.SetSource( srcPinz, lvl, freq, RF_PERFORMANCE_HIGH_LINEARITY, LevelStop);
                            else
                                RF.SetSource( srcPinz, lvl, freq );
                            
                            if (debugFlag)
                            {
                                std::cout << "\t\t RFfreq:" << freq <<  ", Level: " << lvl << std::endl;
                            }    
                            TIME.Wait(1000_us);
                        } //for lvl                   
                        VSA.WaitForMeasure(5_s);
                                                     
                        // grab ALB losses
                        FloatM1D lbCalFactors(8, 0.0);
                        VERBOSE(RF.ReadAutoCalLoadBoardFactors( srcPinz, msrPinz, RF_AUTOCAL_THRU_10DB, freq, lbCalFactors, lbCalFactors));
                        ALBgain = 10 * MATH.Log(lbCalFactors[2] * lbCalFactors[2] + lbCalFactors[3] * lbCalFactors[3] + 1e-21);                                                                             
                        
                        FloatM1D td_cmplx = VSA.GetMeasureTimeDomain(true);
                        FloatM1D RFenv = ComplexToEnv(td_cmplx);
                        double gainThru = ALBgain[site];
                        // process env to catch max overshoot:
                        FloatM1D overshoot = FindMaxOvershootFromRFenv(RFenv, LevelStart+gainThru, debugFlag, site);
                        //TODO: change TestTool plots to gnuPlots maybe:
                        if (debugFlag)
                        {
                            UTL::APPS::RfEnvelope envel; 
                            envel.CreateFromCplxTime(td_cmplx, digFs);    
                            envel.Plot();
                        
                            UnsignedS Month, Day, Year;
                            TIME.GetDate(Month, Day, Year); 
                            StringS DateTimeStamp           = CONV.UnsignedToString(Year)+CONV.UnsignedToString(Month)+CONV.UnsignedToString(Day);
                            FloatM1D td_real = ComplexToReal(td_cmplx);
                            UTL::APPS::VSAPlotter::PLOT.BasicLine ("RfEnvelope_", "TimeDomain "+DateTimeStamp, "timeDomain", td_real);
                            std::cout << "\t\t MaxOvershoot:" << overshoot[0] <<  ", MaxOvershootIndex: " << overshoot[1] << std::endl;
                        }
                        
                        //dlog
                        std::ostringstream title;
                        title << "\n===================================================================\n";
                        char freqAndMode[100];
                        snprintf(freqAndMode, 100, "==== FREQ: %.1e  SplitMode: %d   MaxLevelMode: %d ==============\n", double(freq), genMode, maxMode);
                            
                        title << freqAndMode;
                        title << "==== Pins: " << srcPinz << "==== Site: " << site <<endl;
                            
                        subTestHeader(title.str().c_str());
                
                        testId++;                     
                        //Test overshoot level against errorLim
                        VERBOSE_CHECK_CLOSE(srcPinz, 1, overshoot[0], errorLim); //~1dB max overshoot
                        //Test levelStep against programmed
                        IntS   numSteps = (LevelStop - LevelStart)/LevelStep;
                        FloatM levelStepMsr = (overshoot[3]-overshoot[2])/numSteps;//levelStepMsr.Print();
                        VERBOSE_CHECK_CLOSE(srcPinz, double(LevelStep), levelStepMsr, stepLim); //1dB steps
                        //Test stopSweep level against maxLevel
                        VERBOSE_CHECK_CLOSE(srcPinz, double(LevelStop)+gainThru, overshoot[3], levelLim); //10dBm levelStop 
                            
                        if (debugFlag)
                            cout<<"Src: " << srcPinz   <<  "\tMsr: "<< msrPinz   <<"\tLBLoss: "  << gainThru  <<endl;
                          
                    } //For freq...
      
                } // for maxMode 
                
                VERBOSE(RF.DeleteSetup( "setup_overshoot" ));

            } // For genMode(gpp/split)
            
            //Terminate source+measure ports            
            VERBOSE(RF.Terminate( srcPinz+msrPinz ));            
        } //For pins...        
    } // For SITE

    RunTime.SetActiveSites(allSites);    
} //Test Overshoot <end>


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Test 8 ports 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Test_Source_OctalSite)
{
    PrintTestName();
    
    int numActiveSites = ActiveSites.GetNumSites();
    Sites allSites = ActiveSites;
        
    // Only supported for Quad Site
    if (numActiveSites < 4)
    {
        cout << "Test_Souce_OctalSite only available on dual brick testers" << endl;
        return;
    }
   
    PinML srcPins = pinOctalSrc1 + pinOctalSrc2;
    PinML msrPins = pinOctalMsr1 + pinOctalMsr2;
    
    FloatM level;
    level[SITE_1] = 1.0;
    level[SITE_2] = -4.0;
    level[SITE_3] = 5.0;
    level[SITE_4] = -9.0;
    
    double frequency = 4e9;    
    double error = 2.0;
    double MaxLevel = 10.0;
    double ResBand = 10e3;
    
    FloatM1D measuredPower;
    FloatM power; 
    FloatM MsrPower; 
    FloatM srcPow;
    FloatM ALBgain;
    FloatM1D lbCalFactors(8, 0.0);
             
    // setup
    VERBOSE(RF.DefineSetup("setup_octal", srcPins, RF_SOURCE_CW, RF_GEN_SPLIT));
    VERBOSE(RF.DefineSetup("setup_octal", msrPins, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("setup_octal"));
    VERBOSE(RF.SelectSetup("setup_octal"));
    VERBOSE(RF.SetMeasure(msrPins, RF_SCALAR, MaxLevel, frequency, ResBand));
    
    VERBOSE(RF.SetSource(srcPins, level, frequency));
    TIME.Wait(1e-3);
    
    VERBOSE(RF.Prepare());

    
    for(int pinIndex = 0; pinIndex < 2; pinIndex++)
    {
        for (SiteIter str(allSites.Begin()); !str.End(); ++str) 
        {
            SITE const site(*str);
            RunTime.SetActiveSites(site);
            
            VERBOSE(RF.ReadAutoCalLoadBoardFactors(srcPins[pinIndex],  msrPins[pinIndex], RF_AUTOCAL_THRU, frequency, lbCalFactors, UTL_VOID));
            ALBgain = 10 * MATH.Log(lbCalFactors[2] * lbCalFactors[2] + lbCalFactors[3] * lbCalFactors[3] + 1e-21);
            
            if (!isSim())
            {
                VERBOSE(RF.ConnectAutoCalLoadBoard(srcPins[pinIndex], msrPins[pinIndex], RF_AUTOCAL_THRU));
                TIME.Wait(ALBConnectDelay);
            }
                          
            // capture (StartMeasure() waits for all system delays)
            VERBOSE(RF.StartMeasure(msrPins[pinIndex]));
            VERBOSE_CHECK_EQUAL(msrPins[pinIndex], false, RF.Wait(msrPins[pinIndex]));

            BoolM1D overangeM1D;
            VERBOSE(RF.ReadDigitizerOverrangeFlag(msrPins[pinIndex], overangeM1D, UTL_VOID));
            VERBOSE_CHECK_EQUAL(msrPins[pinIndex], false, overangeM1D);
            
            //ReadPower 
            VERBOSE(RF.ReadPower(msrPins[pinIndex], MsrPower, UTL_VOID));
                                    
        }//SiteIter 
        RunTime.SetActiveSites(allSites);
        VERBOSE_CHECK_CLOSE(msrPins[pinIndex], level + ALBgain, MsrPower, error);
        
    }//pinIndex
    VERBOSE(RF.DeleteSetup( "setup_octal" ));
    
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Test ReadTemperature 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Test_ReadTemperature)
{
    PrintTestName();
    StringS setupName("ReadTemperature");
    
    double error = 20;
    
    FloatM temp, tempSim(40);
    Sites allSites = ActiveSites;
    for (SiteIter str(allSites.Begin()); !str.End(); ++str) 
    {
        SITE const site(*str);
        RunTime.SetActiveSites(site);

        if (numGens >= 2) 
        {        
            VERBOSE(RF.DefineSetup(setupName, pina, RF_SOURCE_2TONE, RF_GEN_SPLIT));       
            VERBOSE(RF.ResolveSetup(setupName));
            VERBOSE(RF.SelectSetup(setupName));            
            // valid loc 0..9 on RD
            for (int locInt = 0; locInt <= 9; locInt++)
            {
                VERBOSE(RF.ReadTemperature(pina, locInt, temp, tempSim));
                VERBOSE_CHECK_CLOSE(pina, tempSim, temp, error);
            }
        }
        else
        {
            VERBOSE(RF.DefineSetup(setupName, pina, RF_SOURCE_CW, RF_GEN_SPLIT));
            VERBOSE(RF.ResolveSetup(setupName));
            VERBOSE(RF.SelectSetup(setupName));
            for (int locInt = 0; locInt <= 9; locInt++)
            {
                if (locInt!=3 && locInt!= 7)
                {   // there is no RF gen 2, so skip location 7 (RF source generator tone 2)
                    // as well as location 3 (mux B src, since this module is not used at all with single gen)
                    VERBOSE(RF.ReadTemperature(pina, locInt, temp, tempSim));
                    VERBOSE_CHECK_CLOSE(pina, tempSim, temp, error);
                }
            }
        } //end if numGens
        RF.DeleteSetup(setupName); 
    } //end for SiteIter     

    RunTime.SetActiveSites(allSites);   
    
} //end of Test ReadTemperature 

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Test SetDigitizerLoFrequency 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Test_SetDigitizerLoFrequency)
{
    PrintTestName();
    // pins
    PinM SourcePin  = pina;
    PinM measPin    = pinA;
    PinM trigPin("sysTrigOut");
    StringS startSyncRef("SyncRow_SysToRf");

    // Execute sync table
    UnitTestSetupObjects setupObjects("SyncTable_SysToRf");
    VERBOSE_CHECK(checkEqual(measPin, true, setupObjects.Valid()));
   
    UTL::APPS::ModDemodHw VSA;
    StringS setupName("SetDigitizerLoFrequency");
 
    FloatS frequency = 5_GHz;
    FloatS level     = 0.0;
    FloatS lvlStep   = 3.0;
    FloatS  measSampleRate  = 3.2_MHz;
    FloatS  period          = 40_us;
    FloatS  samples         = MATH.Round(period*measSampleRate); 
    FloatS  LOOffset        = -250_MHz;
    FloatS  utpAverages     = 1;

    std::vector<FloatS> sourceFrequencies { frequency, frequency+10_MHz, frequency+30_MHz, frequency+50_MHz };
    std::vector<FloatS> measureFrequencies = sourceFrequencies;
    //measure setup
    FloatS capturePeriod = samples/measSampleRate;
    APPS::MeasureFilterCombo filters(900_MHz, 1_GHz, 400_MHz);
    FloatS loOffset  ( 250_MHz );
    double error = 2;
    
    Sites allSites = ActiveSites;
    for (SiteIter str(allSites.Begin()); !str.End(); ++str) 
    {
        SITE const site(*str);
        RunTime.SetActiveSites(site);
        // setup loopback/msr                                    
        if (!isSim()) VERBOSE(RF.ConnectAutoCalLoadBoard( SourcePin, measPin, RF_AUTOCAL_THRU));
        TIME.Wait(ALBConnectDelay);    
        VERBOSE(RF.DefineSetup(setupName, measPin, RF_MEASURE));
        RF.ResolveSetup(setupName);
        RF.SelectSetup(setupName);        
        RF.SetDigitizer(measPin, measSampleRate, samples, DSPFilterTypeS(DSP_FILTER_LOW_PASS), 900_MHz, RF_HIGH_PRECISION, utpAverages, RF_AVERAGE_UTP, sourceFrequencies.size(), MATH.Abs(loOffset), RF_LO_FREQUENCY, loOffset, false, false);
        RF.SetMeasureUser(measPin, RF_SCALAR, level+3.0, frequency, -loOffset, RF_FILTER_LOW_PASS, 1_GHz, 400_MHz, RF_PERFORMANCE_HIGH_SNR);
        RF.EnableTimeDomainCalibration(measPin);
        RF.ConnectTrigger(measPin, DSP_TRIGGER_START, startSyncRef);
        RF.Prepare();
        // set src
        VSA.SetSourceSplitMode(true);
        VSA.SourceCw(SourcePin, level, sourceFrequencies[0]);        
        // setup calc
        StringS calcName= "specMultiLoop";
        APPS::SpectrumCalc spurCalc(calcName, measPin);      
        spurCalc.ComplexSetup(samples, measSampleRate, 1/capturePeriod, frequency);       
        spurCalc.SetupBandMeasure("bandpow", frequency, 500_kHz);
        spurCalc.SetNumCaptures(sourceFrequencies.size());        
        // Setup SysTrigOut Connections
        VERBOSE(SYS.ConnectSyncRef(trigPin, startSyncRef, SYNC_REF_SOURCE_CPU));
        RF.StartMeasure(measPin);
        // loop thru freqs/levels
        auto srcLvl = level;
        for(auto &freq : sourceFrequencies)
        {
            VERBOSE(VSA.SetSource(srcLvl, freq));
            auto ddc = loOffset - (frequency - freq);
            VERBOSE(RF.SetDigitizerLOFrequency(measPin, ddc));
            TIME.Wait(1_ms);
            SYS.GenerateTrigger(trigPin);
            TIME.Wait(capturePeriod*utpAverages);
            srcLvl -= lvlStep;
        }
        auto timeout = RF.Wait(measPin);
        if (timeout.AnyEqual(true)) 
            std::cout << "Test_SetDigitizerLoFrequency::Digitizer Timeout! Check Triggers!" << timeout << std::endl; 
         
        FloatM1D simData(UTL_VOID);
        VSA.StartCalcs(spurCalc, RF_DATA_RAW, simData);
        // get the results and dlog
        APPS::SpectrumResults results(calcName, measPin);
        FloatS levelPerFreq = level;
        for(unsigned i = 0; i < sourceFrequencies.size(); ++i)
        {
            // apply IF and RF calfactors at the exact freq
            FloatM ifCalfactor, rfCalfactor, ALBgain;
            VERBOSE(RF.ReadCalFactorsIF(measPin, loOffset - (frequency - sourceFrequencies[i]), ifCalfactor));
            VERBOSE(RF.ReadCalFactorsRF(measPin, sourceFrequencies[i], rfCalfactor));
            auto power = results.GetBandPower("bandpow", i) + ifCalfactor + rfCalfactor;
            FloatM1D lbCalFactors(8, 0.0);
            VERBOSE(RF.ReadAutoCalLoadBoardFactors(SourcePin,  measPin, RF_AUTOCAL_THRU, sourceFrequencies[i], lbCalFactors, UTL_VOID));
            ALBgain = 10 * MATH.Log(lbCalFactors[2] * lbCalFactors[2] + lbCalFactors[3] * lbCalFactors[3] + 1e-21);                       
            // std::cout << "Peak Power = " << power << " found at capture [ " << i << " ] " << std::endl;            
            std::ostringstream title;
            title << "\n===================================================================\n";
            char freqAndMode[100];
            snprintf(freqAndMode, 100, "==== FREQ: %.3e     Level: %f ==============\n", double(sourceFrequencies[i]), double(levelPerFreq));                           
            title << freqAndMode;
            title << "==== Pins: " << SourcePin+measPin << "==== Site: " << site <<endl;
            subTestHeader(title.str().c_str());
            // pass/fail
            VERBOSE_CHECK_CLOSE(measPin, levelPerFreq + ALBgain, power, error);
            levelPerFreq -= lvlStep;
        }
        //clean up
        RF.DisconnectTrigger(measPin, DSP_TRIGGER_START);
        VERBOSE(SYS.DisconnectSyncRef(trigPin));
        VERBOSE(RF.DeleteSetup(setupName)); 
    } //end for SiteIter     

    RunTime.SetActiveSites(allSites);   
    
} //end of Test_SetDigitizerLoFrequency 

namespace {
  StringS const setupSwg("ModGenSplitSwg"), setupKs("ModGenSplitKs"), setupMsr("setupMsr");
  StringS const waveSwg("wave1MHzSplitSwg"), waveKs("wave2MHzSplitKs"), waveDsp("waveDspDCSwg");
  double const rfSwgLevel(0.0), rfKsLevel(0.0);
  double const rfMsrLevel((rfSwgLevel > rfKsLevel) ? rfSwgLevel : rfKsLevel);
  FloatM const rfNoiseLevel(-75.0);
  double const rfCarrierFreq(2e9);
  UnsignedS const points(1024);
  FloatM const awgFs(102.4e6), awgFilter(50e6);
  FloatM const swgAmpl(1.0), ksAmpl(0.8);
  double const rfSwgLevelExp(rfSwgLevel), rfKsLevelExp(-1.0); // exp=f(rfLevel, Ampl)
  double const rfSwgTone(1_MHz), rfKsTone(2_MHz); // modulated freqs
  double const resBW(100_kHz);
  // using wdsp FC9: rbw=100kHz -> 480 samples, BW=48MHz which covers our tones rf*Tone
  int const binSwg(rfSwgTone / resBW),  binKs(rfKsTone / resBW); // binSwg=10, binKs=20
  FloatM1D const rfSwgWaveI(MATH.SineFrequency(awgFs, points, swgAmpl, rfSwgTone));
  FloatM1D const rfSwgWaveQ(MATH.SineFrequency(awgFs, points, swgAmpl, rfSwgTone, 90.0));
  FloatM1D const rfKsWaveI (MATH.SineFrequency(awgFs, points, ksAmpl,  rfKsTone));
  FloatM1D const rfKsWaveQ (MATH.SineFrequency(awgFs, points, ksAmpl,  rfKsTone, 90.0));
  double digTol(4.0); // tone level error over coupler incident

  // bin >= binMax: error
  // bin < 0: check [0, binMax[ <= noiseLevel
  // 0 <= bin < size: check [bin] == binLevel, check ([0, bin[,]bin,binMax[) <= noiseLevel
  // wdsp DC can get really high (ie -36) so either set noiseLevel=-30.0 or ignore bin0
  void measureAndCheckPower(PinM const &rfPins, int bin = -1, double binLevel = 0.0, double noiseLevel = -30.0) {
    IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
    VERBOSE(RF.StartMeasure(rfPins));
    FloatM1D spectrum, spectrumExp(480, noiseLevel * 2.0);
    if (bin >= 0)
      spectrumExp.SetValue(bin, binLevel);
    // RF_LOG_DBM = 10*MATH.Log(10*RF_POWER_FFT), all in complex (I/Q)
    VERBOSE(RF.ReadFrequencyDomain(rfPins, RF_LOG_DBM, RF_DATA_CALIBRATED, spectrum, spectrumExp));
    FloatM1D const spectrumOri(spectrum);
    int const binMax(spectrum.GetSize() - 1);
    bool isDumpSpectrum(false);
    if (bin > binMax) {
      VERBOSE_CHECK(bin <= binMax); // error
    }
    else if (bin < 0) {
      VERBOSE_CHECK(spectrum <= noiseLevel); // [0, binMax[ <= noiseLevel
      isDumpSpectrum |= !(spectrum <= noiseLevel);
    }
    else {
      spectrum.SetValue(spectrum.GetSize() - bin, -99.0); // ignore effect unsuppressed sideband
      VERBOSE_CHECK_CLOSE(rfPins, binLevel, spectrum[bin], digTol); // [bin] == binLevel
      isDumpSpectrum |= (spectrum[bin] < binLevel - digTol || spectrum[bin] > binLevel + digTol);
      if (bin > 0) { // [0, bin[ <= noiseLevel
        VERBOSE_CHECK(spectrum.Slice(0, bin - 1) <= noiseLevel);
        isDumpSpectrum |= !(spectrum.Slice(0, bin - 1) <= noiseLevel);
      }
      if (bin < binMax) { // ]bin,binMax[ <= noiseLevel
        VERBOSE_CHECK(spectrum.Slice(bin + 1, binMax) <= noiseLevel);
        isDumpSpectrum |= !(spectrum.Slice(bin + 1, binMax) <= noiseLevel);
      }
    }
    if (verboseLevel() >= 3 && isDumpSpectrum) {
      double lvlTreshold((verboseLevel() >= 5) ? -65 : noiseLevel);
      bool isPrintTitle(true);
      for (int idx(0); idx < spectrumOri.GetSize(); ++idx)
        if (spectrumOri[idx] > lvlTreshold) {
          if (isPrintTitle) {
            std::cout<<"bin: dBm SITE_1, SITE_2 (>"<<lvlTreshold<<"dBm)"<<std::endl;
            isPrintTitle = false;
          }
          std::cout<<idx<<": "<<spectrumOri[idx]<<std::endl;
        }
    }
  }
}

TEST(Test_SPR186617_StopAwg)
{
  PrintTestName();

  PinM rfPins(pina);

  subTestHeader("RfSetups");
  // Setup rf msr
  VERBOSE(RF.DefineSetup (setupMsr, rfPins, RF_MEASURE));
  VERBOSE(RF.ResolveSetup(setupMsr));
  VERBOSE(RF.SelectSetup (setupMsr));

  // Setup rf src ks
  VERBOSE(RF.DefineSetup (setupKs , rfPins, RF_SOURCE_MOD, RF_GEN_SPLIT_EXTERNAL));
  VERBOSE(RF.ResolveSetup(setupKs));

  // Setup rf src swg
  VERBOSE(RF.DefineSetup (setupSwg, rfPins, RF_SOURCE_MOD, RF_GEN_SPLIT));
  VERBOSE(RF.ResolveSetup(setupSwg));
  if (verboseLevel() >= 5) UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();

  VERBOSE(RF.DefineWaveform      (waveSwg, rfPins, awgFs, awgFilter, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.LoadWaveform        (waveSwg, rfSwgWaveI, rfSwgWaveQ, false, RF_TONE_1));
  VERBOSE(RF.SetWaveformLoopCount(waveSwg, 0, RF_MODULATION_I_Q, RF_TONE_1));

  subTestHeader("RfSwg ConnectAWG Prepare");
  VERBOSE(RF.SelectSetup(setupSwg));
  VERBOSE(RF.SelectWaveform(waveSwg, rfPins, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.ConnectAWG(rfPins, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.EnableModulation(rfPins));

  VERBOSE(RF.SetSource(rfPins, -40.0, rfCarrierFreq, RF_PERFORMANCE_HIGH_SNR)); // call SetSource so AWG can lookup correct RF Freq from Cache
  VERBOSE(RF.SetMeasure(rfPins, RF_INCIDENT, rfMsrLevel, rfCarrierFreq, resBW, 4)); // 48MHz is enough bandwidth to capture both tones rfSwgTone and rfKsTone
  VERBOSE(RF.Prepare()); // now that RF freq is given, can apply proper awg I/Q calfactors, etc.

  VERBOSE(RF.SetSource(rfPins, rfSwgLevel, rfCarrierFreq, RF_PERFORMANCE_HIGH_SNR)); // performance mode is a don't care here
  VERBOSE(TIME.Wait(3.0e-3));
  VERBOSE(measureAndCheckPower(rfPins));

  subTestHeader("RfSwg StartAWG");
  VERBOSE(RF.StartAWG(rfPins, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(measureAndCheckPower(rfPins, binSwg, rfSwgLevelExp));

  subTestHeader("RfSwg StopAWG");
  VERBOSE(RF.StopAWG(rfPins, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(measureAndCheckPower(rfPins));

  subTestHeader("RfSwg ConnectAWG StartAWG: reconnect swg->swg (no switch): no stop");
  // warning: restart after stop requires SelectWaveform,Prepare which sounds wrong
  VERBOSE(RF.ConnectAWG(rfPins, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.SelectWaveform(waveSwg, rfPins, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.Prepare());
  VERBOSE(RF.StartAWG(rfPins, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(measureAndCheckPower(rfPins, binSwg, rfSwgLevelExp));

  subTestHeader("RfKs ConnectAWG: swg->awgks: stop swg");
  VERBOSE(RF.SelectSetup(setupKs));
  VERBOSE(RF.ConnectAWG(rfPins, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(measureAndCheckPower(rfPins)); // SelectWaveform waveKs after this line (StartMeasure) otherwise throw wf not prepared, why?

  subTestHeader("RfKs Prepare: no started: no stop");
  VERBOSE(RF.DefineWaveform            (waveKs, rfPins, awgFs, awgFilter, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.LoadWaveform              (waveKs, rfKsWaveI, rfKsWaveQ, false, RF_TONE_1));
  VERBOSE(RF.SetWaveformLoopCount      (waveKs, 0, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.SelectWaveform(waveKs, rfPins, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.EnableModulation(rfPins));
  VERBOSE(RF.SetSource(rfPins, -40.0, rfCarrierFreq, RF_PERFORMANCE_HIGH_SNR)); // call SetSource so AWG can lookup correct RF Freq from Cache
  VERBOSE(RF.Prepare()); // now that RF freq is given, can apply proper awg I/Q calfactors, etc.
  VERBOSE(RF.SetSource(rfPins, rfKsLevel, rfCarrierFreq, RF_PERFORMANCE_HIGH_SNR)); // performance mode is a don't care here
  VERBOSE(TIME.Wait(3.0e-3));
  VERBOSE(measureAndCheckPower(rfPins));

  subTestHeader("RfKs StartAWG");
  VERBOSE(RF.StartAWG(rfPins, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(measureAndCheckPower(rfPins, binKs, rfKsLevelExp));

  subTestHeader("RfSwg ConnectAWG: awgks->swg: stop awgks");
  VERBOSE(RF.SelectSetup(setupSwg));
  VERBOSE(RF.ConnectAWG(rfPins, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(measureAndCheckPower(rfPins));

  subTestHeader("RfSwg StartAWG 2");
  VERBOSE(RF.SelectWaveform(waveSwg, rfPins, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.Prepare()); // prepare again after stop does not help to restart
  VERBOSE(RF.StartAWG(rfPins, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(measureAndCheckPower(rfPins, binSwg, rfSwgLevelExp));

  subTestHeader("DspSetups");
  PinML dspPins(pinRfSwg+pinDspSwg);
  VERBOSE(DSP.DefineWaveform(waveDsp, dspPins));
  VERBOSE(DSP.LoadWaveform(waveDsp, FloatM1D(points, 1.0))); // DC 1V to be measured by DMM
  VERBOSE(DSP.SetSampleRate(waveDsp, 1e6));
  VERBOSE(DSP.SetRange(waveDsp, 1.0));
  VERBOSE(DSP.SetLoopCount(waveDsp, 0));
  VERBOSE(DMM.Initialize(pinDmm));
  FloatM valDsp, valDspExp(1.0);
  Sites allSites(ActiveSites);
  SITE firstSite(*(allSites.Begin())); // single site test dsp to dmm via abus

  for (PinMLIter ptr(dspPins.Begin()); !ptr.End(); ++ptr) {
    PinM const &pinDsp(*ptr);
    std::string const pinName(pinDsp.GetName());
    subTestHeader(pinName + ": rfswg->" + pinName);
    VERBOSE(RF.DisconnectAWG(rfPins, RF_MODULATION_I_Q, RF_TONE_1)); // required when switching from rf to dsp
    VERBOSE(RunTime.SetActiveSites(firstSite));
    VERBOSE(DSP.Select(waveDsp, pinDsp));
    VERBOSE(SYS.Connect(pinDsp, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF,
                        pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.Start(pinDsp));
    // meas DC
    VERBOSE(DMM.Measure(pinDmm, 2.0, 1e-6, valDsp, valDspExp));
    VERBOSE_CHECK_CLOSE(pinDmm, valDspExp, valDsp, 0.1);
    VERBOSE(RunTime.SetActiveSites(allSites));

    subTestHeader("RfKs ConnectAWG: ->awgks: no stop " + pinName);
    VERBOSE(RF.SelectSetup(setupKs));
    VERBOSE(RF.ConnectAWG(rfPins, RF_MODULATION_I_Q, RF_TONE_1));
    // meas DC
    VERBOSE(RunTime.SetActiveSites(firstSite));
    VERBOSE(DMM.Measure(pinDmm, 2.0, 1e-6, valDsp, valDspExp));
    VERBOSE_CHECK_CLOSE(pinDmm, valDspExp, valDsp, 0.1);
    VERBOSE(DSP.Stop(pinDsp)); // required at end of dsp test
    VERBOSE(SYS.Disconnect(pinDsp, pinDmm)); // required at end of dsp test
    VERBOSE(RunTime.SetActiveSites(allSites));

    subTestHeader("RfSwg: " + pinName + "->rfswg");
    VERBOSE(RF.SelectSetup(setupSwg));
    VERBOSE(RF.ConnectAWG(rfPins, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.SelectWaveform(waveSwg, rfPins, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.Prepare());
    VERBOSE(RF.StartAWG(rfPins, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(TIME.Wait(3.0e-3));
    VERBOSE(measureAndCheckPower(rfPins, binSwg, rfSwgLevelExp));
  }

  // rfswg: cleanup and terminate the source
  VERBOSE(RF.StopAWG(rfPins, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.DisconnectAWG(rfPins, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.DisableModulation(rfPins));
  VERBOSE(RF.SetSource(rfPins, -100.0, rfCarrierFreq, RF_PERFORMANCE_HIGH_LINEARITY));
  VERBOSE(RF.Terminate(rfPins));
  // rfks: cleanup and terminate the source
  VERBOSE(RF.SelectSetup(setupKs));
  VERBOSE(RF.StopAWG(rfPins, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.DisconnectAWG(rfPins, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.DisableModulation(rfPins));
  VERBOSE(RF.SetSource(rfPins, -100.0, rfCarrierFreq, RF_PERFORMANCE_HIGH_LINEARITY));
  VERBOSE(RF.Terminate(rfPins));
  // cleanup
  VERBOSE(RF.DeleteSetup(setupSwg));
  VERBOSE(RF.DeleteSetup(setupKs));
  VERBOSE(RF.DeleteSetup(setupMsr));
}

TEST(Test_SetWidebandIQMode)
{
  PrintTestName();
  PinML pins = pina;
  double rfCarrierFreq;
  StringM1D genStatus;
  BoolS WBIQmode;
    
  StringS const cmd(":SOUR:IQ:WBST?");
  StringS const setupName("WidebandModeTest");
  SiteIter oneSite = ActiveSites.Begin(); 
  RunTime.SetActiveSites(*oneSite);
  VERBOSE(RF.DefineSetup(setupName, pins, RF_SOURCE_MOD, RF_GEN_SPLIT));
  VERBOSE(RF.ResolveSetup(setupName));
  VERBOSE(RF.SelectSetup(setupName));
     
  subTestHeader("Set Wideband IQ Mode off");
  rfCarrierFreq = 800e6;
  VERBOSE(RF.EnableModulation(pins));
  VERBOSE(RF.SetSource(pins, -3.0, rfCarrierFreq));
  TIME.Wait(1e-3);
  VERBOSE(RF.SetWidebandIQMode(false));
  VERBOSE(RF.SendGeneratorCommand(pins, cmd));
  VERBOSE(genStatus = RF.ReadGeneratorResponse(pins));
  VERBOSE_CHECK_EQUAL(pins, false, atoi((const char*)(genStatus[*oneSite][0])));
  RF.GetWidebandIQMode(WBIQmode);
  VERBOSE_CHECK_EQUAL(pins, false, (bool)WBIQmode);
  
  subTestHeader("Set Wideband IQ Mode on");
  rfCarrierFreq = 2e9;  
  VERBOSE(RF.EnableModulation(pins));
  VERBOSE(RF.SetSource(pins, -3.0, rfCarrierFreq));
  TIME.Wait(1e-3);
  VERBOSE(RF.SetWidebandIQMode(true));
  VERBOSE(RF.SendGeneratorCommand(pins, cmd));
  VERBOSE(genStatus = RF.ReadGeneratorResponse(pins));
  VERBOSE_CHECK_EQUAL(pins, true, atoi((const char*)(genStatus[*oneSite][0])));
  RF.GetWidebandIQMode(WBIQmode);
  VERBOSE_CHECK_EQUAL(pins, true, (bool)WBIQmode);

  VERBOSE(RF.DeleteSetup(setupName));

}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Test Test_WDSP_Xsegment
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Test_WDSP_Xsegment)
{
    PrintTestName();

    BoolS       enableDebug     = false;
    StringS     waveFile        = "dot11ax_hesu_mcs0_bw20MHz_ltf4x_gi0p8us_fs250MHz_ref1GHz_seed1_90.4us_200us_cp40.urf";
    StringS     progPath        = SYS.GetProgramPath();
    StringS     waveformPath    = progPath + waveFile;
    StringS     waveformName    = "myWvform";

    // static BoolS firstRun = true;                               // control variable to load the waveform only on the first run when on a tester
    BoolS firstRun = true;                               // control variable to load the waveform only on the first run when on a tester
    static Dot11AxWaveformData waveformObj; 

    // load the waveform
    if ( firstRun )                                         // load the waveform only on the first run 
        waveformObj.LoadFromFile(waveformName, waveformPath);

    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = pinA;
    FloatS frequency        = 5.8_GHz;
    FloatS level            = 0.0;

    // Setup trigger
    UnitTestSetupObjects setupObjects("SyncTable_SysToRf");
    VERBOSE_CHECK(checkEqual(SourcePin, true, setupObjects.Valid()));
    CpuTriggerSource trig("sysTrigOut", "SyncRow_SysToRf");
    RfTriggerSource* trigPtr = &trig;

    VSA.HW.SetSourcePowerMode(RF_POWER_AVERAGE);
    VSA.HW.SetSourceSplitMode(true);
    VSA.HW.EnableSourceIqCorrection();                      // Enable the IQ correction of the waveform. It can be disabled in the program using VSA.HW.DisableSourceIqCorrection().
    VSA.HW.SourceWaveform(SourcePin, waveformName, waveformObj,  frequency, level, false, trig);   // Load the waveform into the memory only once on the first run.

    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM        MeasurePin      = SourcePin;
    FloatS      measSampleRate  = waveformObj.refSampleRate; 
    FloatS      period          = waveformObj.bbSamples/waveformObj.bbSampleRate;
    UnsignedS   samples         = MATH.Round(period*measSampleRate); 
    FloatS      LOOffset        = -250_MHz;
    FloatS      utpAverages     = 1;
    FloatS      digFilter       = 900_MHz;
    FloatS      ifFilter        = 1000_MHz;
    FloatS      digLO           = MATH.Abs(LOOffset);
    DSPSyncModeS sync           = DSP_SYNC_CHANNEL_OFF;

    RF.DefineSetup("MeasureWlan", MeasurePin, RF_MEASURE);
    RF.ResolveSetup("MeasureWlan");
    RF.SelectSetup("MeasureWlan");

    VERBOSE(RF.SetDigitizer(MeasurePin, 2*measSampleRate, 2, samples, DSPFilterTypeS(DSP_FILTER_LOW_PASS), 900_MHz, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, -LOOffset, RF_LO_FREQUENCY, -LOOffset, sync, false, false));
    RF.SetMeasureUser(MeasurePin, RF_INCIDENT, level+waveformObj.bbPeakToAverage, frequency, LOOffset, RF_FILTER_LOW_PASS, 1_GHz, 400_MHz, RF_PERFORMANCE_HIGH_SNR);
    trig.ExecBeforeMeasurePrepare(MeasurePin);
    RF.Prepare();
    trig.ExecAfterPrepare();

    RF.StartMeasure(MeasurePin);
    VSA.HW.StartSource();
    trig.Generate();

    // =============== Backgrounded Demodulator ===================================================
    StringS calcName = "wlanBuffCalc";
    WlanCalc calcObj (calcName, MeasurePin );                   // Create a calculation object for the WLAN measurement
    // =============== Set Signal Options =====================================================
    calcObj.DemodLoadReferenceData(waveformObj, firstRun);      // Load the reference data only when on the first run.
    calcObj.SignalDescribeFromWaveform(waveformObj);            // Load the information about the waveform from the .urf object directly
    calcObj.SignalSetSampleRate(measSampleRate);                // Set the sample rate of the measure    
    calcObj.DemodEnable(true);                                  // This is enabled by default
    calcObj.DemodSetSynchronizationMode(DOT11_TRIGGERED);        // Other options: DOT11_TRIGGERED, DOT11_TRIGGERED_BURST
     
    FloatM1D timeDomainM(UTL_VOID);  
    if(SYS.TesterSimulated())                                   // If on a simulator use the reference time domain as the input to the demodulator
    {
        timeDomainM = waveformObj.refArray;
        timeDomainM.Resize(samples*2);                          // *2 because on a tester we are retrieving a complex measurement
    }
    // ============== Start the calculations =================================================
    VSA.HW.StartCalcs( calcObj, RF_DATA_CALIBRATED, timeDomainM);  // Start the calculation from the calcObj. It accepts up to two calc objects as inputs.


    // ============== Setup 2nd Capture =================================================
    sync = DSP_SYNC_CHANNEL_ON;
    VERBOSE(RF.SetDigitizer(MeasurePin, 2*measSampleRate, 2, samples, DSPFilterTypeS(DSP_FILTER_LOW_PASS), 900_MHz, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, -LOOffset, RF_LO_FREQUENCY, -LOOffset, sync, false, false));
    RF.SetMeasureUser(MeasurePin, RF_INCIDENT, level+waveformObj.bbPeakToAverage, frequency, LOOffset, RF_FILTER_LOW_PASS, 1_GHz, 400_MHz, RF_PERFORMANCE_HIGH_SNR);
    trig.ExecBeforeMeasurePrepare(MeasurePin);
    RF.Prepare();
    trig.ExecAfterPrepare();

    RF.StartMeasure(MeasurePin);
    VSA.HW.StartSource();
    trig.Generate();

    // =============== Backgrounded Demodulator ===================================================
    StringS calcName2 = "wlanBuffCalc2";
    WlanCalc calcObj2 (calcName2, MeasurePin );                   // Create a calculation object for the WLAN measurement
    // =============== Set Signal Options =====================================================
    calcObj2.DemodLoadReferenceData(waveformObj, firstRun);      // Load the reference data only when on the first run.
    calcObj2.SignalDescribeFromWaveform(waveformObj);            // Load the information about the waveform from the .urf object directly
    calcObj2.SignalSetSampleRate(measSampleRate);                // Set the sample rate of the measure    
    calcObj2.DemodEnable(true);                                  // This is enabled by default
    calcObj2.DemodSetSynchronizationMode(DOT11_TRIGGERED);        // Other options: DOT11_TRIGGERED, DOT11_TRIGGERED_BURST
     
    if(SYS.TesterSimulated())                                   // If on a simulator use the reference time domain as the input to the demodulator
    {
        timeDomainM = waveformObj.refArray;
        timeDomainM.Resize(samples*2);                          // *2 because on a tester we are retrieving a complex measurement
    }
    // ============== Start the calculations =================================================
    VSA.HW.StartCalcs( calcObj2, RF_DATA_CALIBRATED, timeDomainM);  // Start the calculation from the calcObj. It accepts up to two calc objects as inputs.

                                                               
    // ============== Retrieve the results ===================================================
    WlanResults wlanRes(calcName, MeasurePin);      // Create a results object (WlanResults) to retrieve and store the results from the demodulation calculation 
    wlanRes.SetDataTimeOut(1_s);                     // Extend the time to wait for the results (if needed). 
    if (enableDebug)
    {  
        calcObj.Print();                            // Prints out all the settings of the WlanCalc object on the Dataviewer 
        wlanRes.Print();                            // Prints out the demodulation calculation results, including the EVM, on the Dataviewer 
        wlanRes.Plot();                             // Plots the measured waveform time domain and displays the 'Summary' demodulation results, inlcuding EVM results, on the DataAnalysis tab
        FloatM1D data;
        RF.ReadTimeDomain(MeasurePin, RF_DATA_RAW, data, data);
        VSAPlotter::PLOT.BasicLine("TimeDomain", "TimeDomain", "TimeDomain", data);
    }
    // Individual EVM results
    auto syncLoc = wlanRes.DemodGetSyncSampleLocation()/2;
    // conv samples to time
    FloatM timeLoc = syncLoc/measSampleRate;
    // conv in terms of nsec
    timeLoc *= 1e9;

    // ============== Retrieve the 2nd results ===================================================
    WlanResults wlanRes2(calcName2, MeasurePin);      // Create a results object (WlanResults) to retrieve and store the results from the demodulation calculation 
    wlanRes2.SetDataTimeOut(1_s);                     // Extend the time to wait for the results (if needed). 
    if (enableDebug)
    {  
        calcObj2.Print();                            // Prints out all the settings of the WlanCalc object on the Dataviewer 
        wlanRes2.Print();                            // Prints out the demodulation calculation results, including the EVM, on the Dataviewer 
        wlanRes2.Plot();                             // Plots the measured waveform time domain and displays the 'Summary' demodulation results, inlcuding EVM results, on the DataAnalysis tab
        FloatM1D data;
        RF.ReadTimeDomain(MeasurePin, RF_DATA_RAW, data, data);
        VSAPlotter::PLOT.BasicLine("TimeDomain", "TimeDomain", "TimeDomain", data);
    }
    // Individual EVM results
    auto syncLoc2 = wlanRes2.DemodGetSyncSampleLocation()/2;
    // conv samples to time
    FloatM timeLoc2 = syncLoc2/measSampleRate;
    // conv in terms of nsec
    timeLoc2 *= 1e9;

    double min = 60.0;
    double max = 120.0;

    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    const bool isDmdxTester(testerType == "PHX");
    if (isDmdxTester) {
        min = 320.0;
        max = 400.0;
    }


    VERBOSE_CHECK_CLOSE(MeasurePin, min, timeLoc,  max);
    VERBOSE_CHECK_CLOSE(MeasurePin, min, timeLoc2, max);
    // DLOG.Value(syncLoc,  min, max, UTL_VOID, "xseg_off");
    // DLOG.Value(syncLoc2, min, max, UTL_VOID, "xseg_on");

    std::cout << "\n===================================================================\n";
    std::cout << "==== X-Seg OFF - trigger delay: " << timeLoc  << "nsec ==============\n";
    std::cout << "==== X-Seg ON  - trigger delay: " << timeLoc2 << "nsec ==============" << std::endl;
    firstRun = false;

} 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Clean up after hut
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(CleanUP)
{
    PrintTestName();

    if (AutoCalLoadboardOpened)
    {
        VERBOSE(RF.CloseAutoCalLoadBoard(false));
        AutoCalLoadboardOpened = false;
    } 
    // Set ExtendedValidation back to false
    setExtendedValidation(false);
}



