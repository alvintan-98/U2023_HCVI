/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "hmm_props.h" // First include to assure can compile standalone.
#include "hmm_driver.h" 
#include "hmm_cache_manager.h" 
#include "hmm_constants.h" // for HMM_FILTER_SAMPLES
#include "hmm_hardware.h"
#include "hmm_module.h"
#include "dev/UTLSerMapIterSupport.h" 
#include "dev/UTL_ModelSupport.h" // licensing
#include "support_lib/rf_config/RFConfigManager.h" // for RFSystem
#include "testerbus/resource/RsrcItemIter.h"
#include "fftw/mathConstants.h" // for ArrayMultiply, ArrayShift
#include "config/xseries_hmm/HMM_HardwareDefines.h"
#include "instrument_generic/caldata/CalDataCharacterizer.h"
#include "support_lib/rf/rf_math.h"
#include "stgcore/licensing/server/InstanceContext.h"

using namespace UTL;
using namespace LTXC;
using namespace mmWave_HMM;
using namespace LTXC::Xseries;


namespace {
    class GlobalInit { 
    public:
        UTL_WAVEFORM_MANAGER *waveformMgr;
        UTL_DELAY_MANAGER* delayMgr;
        UTL_PROPERTY_MANAGER *dspPM;
	UTL_RF_SETUP_MANAGER *setupMgr;

        static const GlobalInit &get() {
            static GlobalInit* self (new GlobalInit()); // Compiler assures one time thread-safe instantiation
            return *self;
        }

    private:
        GlobalInit() : waveformMgr(UTL_WAVEFORM_MANAGER::GetDSPInstance()), 
                       delayMgr(UTL_DELAY_MANAGER::GetDelayManager()),
                       dspPM(UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp")),
                       setupMgr(UTL_RF_SETUP_MANAGER::GetRFSetupManager())
        {}
        ~GlobalInit() {}
    };

    // Private helper objects: 
    //---------------------------------------------------------------------------------------------
    // HMM DigResourceMap: Used before TestProgram / PinMap are setup.   
    class HmmDigResourceMap { // HMM DigResourceMap is static-const.  It is built upon access (1st time).
        typedef std::pair<int, bool> RsrcAndCDflag;
        typedef std::map<int, RsrcAndCDflag> URsrcMap;
        URsrcMap m_map;  // UTL::Resource to UTL::Resource.  [hmm] = dig, path
        Cosmos::BitMask m_hmmRsrcs;   // These are the HMM UTL::Resource's
        std::string digTypeName;
        int digHwType; 
       
        HmmDigResourceMap();
        ~HmmDigResourceMap() {}
    public:
        static const HmmDigResourceMap &get() {
            static HmmDigResourceMap *self(new HmmDigResourceMap); // Compiler assures one time thread-safe instantiation.
            return *self;
        }
        
        bool isHmmId (int rsrcId) const { return m_hmmRsrcs[rsrcId]; }		
        int getMappedRsrcId(int rsrcId, bool &CDflag) const {
            URsrcMap::const_iterator itr(m_map.find(rsrcId));
            RsrcAndCDflag digInfo(itr != m_map.end() ? itr->second : std::pair<int, bool>(-1, false));
            CDflag = digInfo.second;
            return digInfo.first;
        }

        void dumpResourceMap() const {
            URsrcMap::const_iterator itr;
            for (itr = m_map.begin(); itr != m_map.end(); ++itr) {
                RsrcAndCDflag digInfo(itr->second);
                std::cout << "HMM Resource = " << itr->first << ", "
                          << "DIG Resource = " << digInfo.first << ", "
                          << "C/D Flag = " << (digInfo.second ? "True" : "False") << std::endl;
            }
        }
        
        const std::string &digHwTypeName() const { return digTypeName; }
        int digHwTypeNum() const { return digHwType; }

        HmmDigResourceMap(const HmmDigResourceMap&) = delete;
        HmmDigResourceMap &operator=(const HmmDigResourceMap&) = delete;
    };

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    signed int BinData(const unsigned int samples, const double rate, const double if_frequency, const double lo_frequency)
    {
            double frequency = if_frequency - lo_frequency;
            signed int bin = (signed int)(fmod(fabs(frequency), rate / 2.0) / (rate / samples));
            if ((signed int)(fabs(frequency) / (rate / 2.0)) % 2)
                    bin = samples / 2 - bin;
            bin *= (signed int)(frequency / fabs(frequency));
            return bin;
    }

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    unsigned short UndersamplingFactor(const double rate, const double max_rate)
    {
            return ((int)(((int)((rate - 1e-6) / max_rate) + 1) / 2) * 2 + 1);
    }

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    unsigned int ResequencingModulo(const double rate, const double max_rate, const unsigned int samples, const bool bcomplex)
    {
        // check for undersampling
        if (rate > max_rate && !bcomplex) {
            unsigned short undersampling_factor = UndersamplingFactor(rate, max_rate);
            for (unsigned int step = 1 ; step <= ((undersampling_factor - 1) * samples + 1) ; step += samples) {
                if (step % undersampling_factor == 0) {
                    if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO))
                        HMM_DRIVER::GetDebugLog() << "RESEQUENCE: FACTOR=" << undersampling_factor << " MODULO=" << (step / undersampling_factor) << std::endl;
                    return (step / undersampling_factor);
                }
            }
        }

        // default
        return 1;
    }

    void ResequenceData(const unsigned int modulo, const unsigned int size, FloatM1D& data)
    {
        // resequence data
        FloatM1D t_data(size);
        FloatM t_0 = data[0];
        t_data.SetValue(0, data[0]);
        for (unsigned int i = 1 ; i < size ; ++i)
            t_data.SetValue(i, data[((unsigned long long)i * (unsigned long long)modulo) % (unsigned long long)size]);
        data = t_data;
        data.SetValue(0, t_0);
        //if (RF32DebugActive) RF32_MATH::ArrayDump("TD:RES", data);
    }

    FloatM1D FFT(const bool power, const bool bcomplex, const FloatM1D& td_data)
    {
        // perform fft
        if (power) {
            if (bcomplex)
                return UTL_MATH::ComplexPowerFFT(td_data);
            else
                return UTL_MATH::PowerFFT(td_data);
        }
        else {
            if (bcomplex)
                return UTL_MATH::ComplexFFT(td_data);
            else
                return UTL_MATH::FFT(td_data);
        }
    }

    double* S1DRef(FloatS1DRef data)
    {
        double *p_s1d, *dummy;
        data.GetPointers(p_s1d, dummy);
        return p_s1d;
    }

    void ArrayDump(const char* name, const unsigned int samples, double* data)
    {
        double array_min = +1e20;
        double array_max = -1e20;
        for (unsigned int i = 0 ; i < samples ; i++) {
            if (data[i] < array_min)
                array_min = data[i];
            if (data[i] > array_max)
                array_max = data[i];
        }
        if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO)) 
            HMM_DRIVER::GetDebugLog() << name << "[" << samples << "]=" << array_min << "/" << array_max << " [" << data[0] << " " << data[1] << " " << data[2];
            if (samples >= 6)
                HMM_DRIVER::GetDebugLog() << "..." << data[samples-3] << " " << data[samples-2] << " " << data[samples-1] << "]" << std::endl;
            else
                HMM_DRIVER::GetDebugLog() << "]" << std::endl;
    }

    void ComplexAverage(const unsigned int samples, const double* data, double& real, double& imag)
    {
        // calculate real and imaginary
        for (unsigned int i = 0 ; i < samples ; i++) {
            real += data[i*2];
            imag += data[i*2+1];
        }
        real /= (double)(samples);
        imag /= (double)(samples);
    }

    void DFT(const unsigned int samples, const double* data, const double frequency, const double rate, double& real, double& imag)
    {
        // calculate real and imaginary
        const double theta(M_PI * 2.0 * frequency / rate);
        const double wpreal(cos(theta)), wpimag(sin(theta));
        double wreal(1.0), wimag(0.0);
        for (unsigned int i = 0 ; i < samples ; i++) {
            real += wreal * data[i];
            imag -= wimag * data[i];
            double temp = wimag;
            wimag = wreal * wpimag + wimag * wpreal;
            wreal = wreal * wpreal - temp * wpimag;
        }
        real *= 2.0 / (double)samples;
        imag *= 2.0 / (double)samples;
    }

    struct HMM_MEASURE_DATA
    {
        double sampleRate;
        unsigned int samples;
        unsigned short bin;
        double ifFrequency;
    };
    const unsigned short HMM_RESOLUTION_BANDWIDTHS(8);

    // digitizer data per resolution bandwidth
    // sample frequencies updated to not involve PointClock Divider for vector
    constexpr HMM_MEASURE_DATA hmmMeasData[HMM_RESOLUTION_BANDWIDTHS] = 
        // sampleRate  samples  bin   ifFreq
        { { 3.5232e6,    16,      0, 1.101e6  },   // 0Hz (uses down conversion)
          { 3.2768e6, 32768,  11013, 1.1013e6 },   // 100Hz
          { 4.9152e6, 16384,   3671, 1.1013e6 },   // 300Hz
          { 4.096e6,   4096,   1101, 1.101e6  },   // 1kHz
          { 6.144e6,   2048,    367, 1.101e6  },   // 3kHz
          { 5.12e6,     512,    111, 1.11e6   },   // 10kHz
          { 3.84e6,     128,     37, 1.11e6   },   // 30kHz
          { 3.2e6,       32,     11, 1.1e6    }    // 100kHz
        };

    // scalar measure resolution bandwidths (Hz)
    constexpr double hmmBandwidths[HMM_RESOLUTION_BANDWIDTHS] = { 0.0, 100.0, 300.0, 1000.0, 3000.0, 10000.0, 30000.0, 100000.0 };

    // returns measure settings based on resolution bandwidth
    HMM_MEASURE_DATA GetMeasureData(const double band)
    {
        // look for bandwidth index and save it
        unsigned short index;
        for (index = 0 ; index < HMM_RESOLUTION_BANDWIDTHS ; index++)
            if (band <= hmmBandwidths[index])
                break;
        if (index == HMM_RESOLUTION_BANDWIDTHS)
            index--;

        // get data for resolution bandwidth
        HMM_MEASURE_DATA measData = hmmMeasData[index];

        // return digitizer data
        return measData;
    }

    unsigned int FFTSize(const unsigned int samples, const bool bcomplex, const bool power)
    {
        return samples * (bcomplex ? 2 : 1) / (power ? 2 : 1) + (power && !bcomplex ? 1 : 0);
    }

    static double* HmmHannWindow = NULL;
    static unsigned int HmmHannWindowSize = 0;

    void ApplyHannWindow(const unsigned int size, const bool bcomplex, FloatM1D& data)
    {
        // build window if needed
        if (HmmHannWindowSize != size) {
            if (HmmHannWindow)
                delete [] HmmHannWindow;
            HmmHannWindow = new double[size];
            double power_scale = 0.0;
            double arg = 2.0 * MLIB_PI / (double)size;
            for(unsigned int i = 0 ; i < size ; ++i) {
                HmmHannWindow[i] = 0.5 - 0.5 * cos(arg * (double)i);
                power_scale += HmmHannWindow[i] * HmmHannWindow[i];
            }
            power_scale = sqrt((double)size / power_scale);
            for(unsigned int i = 0 ; i < size ; ++i)
                HmmHannWindow[i] *= power_scale;
            //if (RF32DebugActive) RF32_MATH::ArrayDump("HANN", size, HmmHannWindow);
        }

        // apply it
        unsigned int complex_factor = bcomplex ? 2 : 1;
        for (unsigned int i = 0 ; i < size ; ++i)
            data.SetValue(i, data[i] * HmmHannWindow[i / complex_factor]);
        //if (RF32DebugActive) RF32_MATH::ArrayDump("TD:HAN", data);
    }

    void ApplyHannWindow(const unsigned int size, const bool bcomplex, FloatM2D& data)
    {
        // build window if needed
        if (HmmHannWindowSize != size) {
            if (HmmHannWindow)
                delete [] HmmHannWindow;
            HmmHannWindow = new double[size];
            double power_scale = 0.0;
            double arg = 2.0 * MLIB_PI / (double)size;
            for(unsigned int i = 0 ; i < size ; ++i) {
                HmmHannWindow[i] = 0.5 - 0.5 * cos(arg * (double)i);
                power_scale += HmmHannWindow[i] * HmmHannWindow[i];
            }
            power_scale = sqrt((double)size / power_scale);
            for(unsigned int i = 0 ; i < size ; ++i)
                HmmHannWindow[i] *= power_scale;
            //if (RF32DebugActive) RF32_MATH::ArrayDump("HANN", size, HmmHannWindow);
        }

        // apply it
        unsigned int complex_factor = bcomplex ? 2 : 1;
        for (unsigned int i = 0 ; i < size ; ++i)
            data.SetValue(0, i, data[0][i] * HmmHannWindow[i / complex_factor]);
        //if (RF32DebugActive) RF32_MATH::ArrayDump("TD:HAN", data[0]);
    }
} // end namespace

HmmDigResourceMap::HmmDigResourceMap() : digHwType(-1)
{
    RFSystem::HwConfigTable &rfConfig(RFSystem::HwConfigTable::get());
    if (!rfConfig.isConfigValid()) return;
    UTL_RESOURCE_MANAGER *utlRMgr(UTL_RESOURCE_MANAGER::GetResourceManager());
    Core::Resource hmmRsrcs("HMM"); 
    const RFSystem::RfConnectionList &cList(rfConfig.getBrickDigList(hmmRsrcs.getFirstResourceItem()));
    for(int itr(0); itr < cList.size(); ++itr) {
        const RFSystem::RfConnection *rfCon(cList[itr]);
        if (rfCon != 0) {
            int cSeqSize(rfCon->getConnectionSequence().size());
            int hmmURnum(-1), digURnum(-1);
            bool isUser(false);
            if (cSeqSize > 0)
                hmmURnum = utlRMgr->GetResource(rfCon->getConnectionSequence()[0].cString());

            RFSystem::HwConfigTable::InstrHelper *dHlp(rfConfig.getHelper(rfCon->getDest()));
            if (dHlp) {
                const utl_PinSRec &sRec(utl_PinSRec::Lookup(dHlp->getIDriverRsrcItem(*rfCon, false)));
                digURnum = sRec.GetResource();
                if (digHwType == -1) digHwType = sRec.GetHardwareType();
                static Cosmos::PooledString psUser("USER");
                isUser = dHlp->getConnectionType(*rfCon, false) == psUser;
            }
            if (hmmURnum < 0 || digURnum < 0) {
                std::cout << "**** HMM - Dig mapping did not resolve to valid UTL_Resources:"
                          << " Num=" << hmmURnum << " name=" << rfCon->getSrc().getName()
                          << " Num=" << digURnum << " name=" << rfCon->getDest().getName();
                std::cout << std::endl;
                m_map.clear(); // clearmap and stop.
                return; 
            }

            // Example of what the ConfigTable may give us on an RF32 HMM with DIGHB
            //
            // always use DIGHB C inputs (true) for HMM if there is more than one DIGHB
            // single DIGHB config EVEN RF Ports map to D path (false)
            // 
            // The port mapping scheme is changing to accomodate two port HB Dig licensing
            // New port mapping/path             return value
            // 			Single Dig	Dual Dig
            // 9		1C				             true
            // 11		2C				             true
            // 13		1D			1D	             false
            // 15		2D			2D	             false
            // 
            // 10		3C			                 true
            // 12		4C			                 true
            // 14		3D			3D               false
            // 16		4D			4D               false

            // map HMM unison resource number to DIG unison resource number
            RsrcAndCDflag digInfo(digURnum, isUser);
            m_map[hmmURnum] = digInfo;
            m_hmmRsrcs += hmmURnum;
        }
    }
    if (digHwType != -1) digTypeName = utlRMgr->GetHardwareTypeName(digHwType);
}

//----------------------------------------------------------------------------------------------------------------------------------

void UTL_HMM_PR_INITIALIZE::Write(const int& value)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

  HMM_HARDWARE &hardware(HMM_HARDWARE::get());
  HMM_BRICK *hmmBrick = hardware.getHmm();

  hmmBrick->reset(hwc, !value);
  
  // initialize cache
  if (!value)
    HMM_DRIVER::get().InitializeEntirePropertyCache();

}

//----------------------------------------------------------------------------------------------------------------------------------

void UTL_HMM_PR_PREPARE::Write(const int& value)
{
    // Get setup from the system setupManager.
    UTL_RF_SETUP *curSetup(GlobalInit::get().setupMgr->GetSetupToResolve());
    if (!curSetup || (!curSetup->IsHWTypeValid(HMM_DRIVER::GetHardwareType())))
        return; // Invalid setup or setup does not have HMM channels, skip any further processing.

    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false) // already verified no mixed measure setup, and we don't need to process source pins
        return;

    if (HMM_DRIVER::IsDebugActive()) {
        UTL_RF_SETUP_PIN *pin = curSetup->FirstPin();
        HMM_DRIVER::GetDebugLog() << " HMM_DoPrepare Got Here: val" << value << " curSetupName=" << curSetup->GetSetupName()
                                  << " First OverlayPin=" << pin->GetOverlayPins() << " / BaseRFPin=" << pin->GetPins() << std::endl;
    }

    // The RFBase does the Digitizer / Generator-AWG assignment.
    // HMM cannot depend on the Digitizer / Gen-Awg assignment 
    // because we do not know what order the drivers will process the prepare.

    HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());
    const bool isNominalCalFactorAllMsr(cacheMan.NominalCalFactor->GetCache() & RF_NOMINAL_CAL_FACTOR_ALL_MSR);
    const bool isUserMeasureSetup(cacheMan.MeasureStart->GetTask() == UTL_RF_USER_MEASURE_SETUP_TASK);
    const bool isMeasureSetup(cacheMan.MeasureStart->GetTask() == UTL_RF_MEASURE_SETUP_TASK);
    const bool isHarmSetupTask(cacheMan.MeasureStart->GetTask() == UTL_RF_HARMONICS_MEASURE_SETUP_TASK);
    if (!isNominalCalFactorAllMsr && (isUserMeasureSetup || isMeasureSetup || isHarmSetupTask)) {

        // turn on SBC Clock
        HMM_HARDWARE &hardware(HMM_HARDWARE::get());
        hardware.EnableSBCClock();

        // loop setup pins
        UTL_RF_SETUP_PIN* setupPin(GlobalInit::get().setupMgr->FirstPin());
        do {
            // check for measure only
            if (setupPin->IsMeasureExtended()) {
                // loop selected waveforms, check if dig pin has been selected
                const PinML digPins(setupPin->GetDIGPins());
                UTL_CONST_WAVEFORM_ITERATOR iWaveform;
                UTL_WAVEFORM *waveform(GlobalInit::get().waveformMgr->GetFirstSelectedWaveform(iWaveform));
                bool selected(false);
                while (waveform) {
                    if (waveform->GetSelectedPins() == digPins) {
                        selected = true;
                        break;
                    }
                    waveform = GlobalInit::get().waveformMgr->GetNextSelectedWaveform(iWaveform);
                }

                // if dig pin belongs to a selected waveform
                if (selected) {
                    // loop pins
                    utl_IPinML iSetupPins(UTL_GetInternalPinML(setupPin->GetOverlayPins()));
                    utl_IPinML iDigPins(UTL_GetInternalPinML(digPins));
                    const int numDigPins(iDigPins.GetNumPins());
                    utl_IPinMLIter iPin, iDigPin;
                    cacheMan.TimeDomainRead->firFilter.Resize(numDigPins, HMM_FILTER_SAMPLES);
                    for (iPin = iSetupPins.Begin(), iDigPin = iDigPins.Begin(); !iPin.End(); iPin++, iDigPin++) {
                        int instance(iPin->GetInstance());
                        int calIndex(HMM_HARDWARE::hmmPinToCalPort(*iPin)); // HMM uses RF32 cal to maintain compatibility with U4.4/U1709

                        // rf hardware settings
                        const double filterFrequency(cacheMan.FilterFrequency->GetCache(instance));
                        const RF_PORT_FILTER filter(HMM_HARDWARE::GetRcvFilter(filterFrequency));
                        const double ifFrequency(cacheMan.IFFrequency->GetCache(instance));
                        const double msrFrequency(cacheMan.MeasureFrequency->GetCache(instance) * cacheMan.Harmonic->GetCache(instance));
                        if (HMM_DRIVER::IsDebugActive()) 
                            HMM_DRIVER::GetDebugLog() << "RF: IF frequency = " << (ifFrequency/1e6) << " MHz, Filter frequency = " << (filterFrequency/1e6) << " MHz" << std::endl;

                        // digitizer hardware settings
                        const bool digHiAdc(cacheMan.ConverterRate->GetCache(instance) > 250e6);
                        if (HMM_DRIVER::IsDebugActive()) 
                            HMM_DRIVER::GetDebugLog() << "DIG: ADC=" << (digHiAdc ? "YES" : "NO") << std::endl;

                        // setup RF hardware (user measure only)
                        if (cacheMan.MeasureStart->GetTask() == UTL_RF_USER_MEASURE_SETUP_TASK) {
                            double ifGain(0.0), ifResponse(0.0), ifDsaGain(0.0); // calfactors

                            // retrieve calibration factors
                            double* hmmHarmRf = cacheMan.ReadCalFactors->Get(HMM_HARMONIC_MEASURE_RF_PATH_GAIN, calIndex, 0, 0, 0, 0, 0, 0, 0, msrFrequency);
                            double* hmmPathDelta = cacheMan.ReadCalFactors->Get(HMM_HARMONIC_MEASURE_IF_PATH_DELTA_GAIN, calIndex, RF_DSA_0_00_dB, filter, 0, 0, 0, 0, 0, 0.0); //Initial with DSA 0. We will read again after computing nominal DSA setting
                            double* hmmFreqDelta = cacheMan.ReadCalFactors->Get(HMM_HARMONIC_MEASURE_IF_FREQUENCY_DELTA_GAIN, calIndex, filter, digHiAdc ? 1 : 0, 0, 0, 0, 0, 0, ifFrequency);

                            // check for valid calfactors
                            if (hmmHarmRf && hmmPathDelta && hmmFreqDelta) {
                                // IF response and DSA gains
                                ifResponse = hmmFreqDelta[0];
                                ifDsaGain =  cacheMan.IFDSAGain->GetCache(instance) - hmmPathDelta[0] - ifResponse;
                                ifDsaGain = (ifDsaGain > -1.0 ? -1.0 : (ifDsaGain < -31.75 ? -31.75 : ifDsaGain));
                                RF_DSA dsa = (RF_DSA)((unsigned short)(-ifDsaGain * 4.0));
                                if (HMM_DRIVER::IsDebugActive()) 
                                    HMM_DRIVER::GetDebugLog() << "CF HMM dsa: cached IF DSA " << cacheMan.IFDSAGain->GetCache(instance) << ", path_delta " << hmmPathDelta[0] << ", ifResponse " << ifResponse << ", ifDsaGain " << ifDsaGain << std::endl;

                                // path delta calfactor
                                hmmPathDelta = cacheMan.ReadCalFactors->Get(HMM_HARMONIC_MEASURE_IF_PATH_DELTA_GAIN, calIndex, dsa, filter, 0, 0, 0, 0, 0, 0.0);
                                ifGain = hmmPathDelta[0];
                                if (HMM_DRIVER::IsDebugActive()) 
                                    HMM_DRIVER::GetDebugLog() << "CALFACTOR HMM MSR: PATH(RF CalIndex " << calIndex << ", dsa " << dsa << ", filter " << filter << ", if frequency " << ifFrequency << ", dig_hi " << (digHiAdc ? "true" : "false") << "), ifGain=" << ifGain << ", ifResponse" << ifResponse << std::endl;
                            }

                            // setup rf hardware
                            const HMM_BRICK *hmmBrick = hardware.getHmm();
                            RF_PORT modId((RF_PORT)HMM_HARDWARE_DEFINES::instanceToHwModIdx(instance));
                            if (HMM_DRIVER::IsDebugActive()) 
                                HMM_DRIVER::GetDebugLog() << "Module ID=" << modId << std::endl;
                            HMM_MODULE *module = hmmBrick->getPortModule(modId);
                            module->SetIFDSA(-ifDsaGain, (RF_PORT)HMM_HARDWARE_DEFINES::instanceToHwModChan(instance));

                            // cache cal factors
                            cacheMan.CalFactor->SetCache(instance, -(cacheMan.Gain->GetCache(instance) + ifGain));
                            cacheMan.IFGain->SetCache(instance, ifGain);
                            cacheMan.IFResponse->SetCache(instance, ifResponse);
                        }

                        // build FIR filter
                        cacheMan.TimeDomainRead->BuildFIRFilter(iPin, cacheMan.FIRFilter->GetCache(instance) ? cacheMan.SampleRate->GetCache(instance)*cacheMan.DecimationRatio->GetCache(instance) : cacheMan.SampleRate->GetCache(instance));
                    }

                    // TODO disable (from previous run) and load new FIR filter
                }
            }
        }
        while ((setupPin = GlobalInit::get().setupMgr->NextPin()));

        // turn off SBC Clock
        hardware.DisableSBCClock();
    }
}

// mark port modules used for measure
bool UTL_HMM_PR_SETUP::CheckPortModuleConstraint(UTL_RF_SETUP *curSetup)
{
    bool isMeasExtendedUsed(false), isFirstMeasure(true);
    PinML pins;
    UTL_RF_SETUP_PIN* setupPin = curSetup->FirstPin();
    do {
        if (setupPin->IsMeasure()) {
            if (isFirstMeasure) {
                isMeasExtendedUsed = setupPin->IsMeasureExtended();
                isFirstMeasure = false;
            }
            else {
                if (setupPin->IsMeasureExtended() != isMeasExtendedUsed) {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Mixed measure setup with different extended modes ", UTL_VOID, NO_SITES, "Setup", curSetup->GetSetupName(), __FILE__, __LINE__); // TODO expand error message with pin groups
                    return false;
                }
            }
        }
    }
    while ( (setupPin = curSetup->NextPin()) );

    // if we got here we are good
    return true;
}

bool UTL_HMM_PR_SETUP::ResolveMeasure(UTL_RF_SETUP *curSetup)
{
    HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());
    Cosmos::BitMask usedDig;
    UTL_RF_SETUP_PIN* setupPin = curSetup->FirstPin();
    PinML pins;
    do {
        if (setupPin->IsMeasureExtended()) {
            // get HMM pins
            pins = setupPin->GetOverlayPins();
            // get internal version of the pin (and filter it by hardware type)
            utl_IPinML ipins = UTL_GetInternalPinML(pins);

            ipins.SetFilter(utl_HWAttr(HMM_DRIVER::GetHardwareType()));
            int numPins = ipins.GetNumPins();
            const HmmDigResourceMap &resMap(HmmDigResourceMap::get());

            // loop pins
            utl_IPinMLIter ipin;
            UnsignedM1D digRsrc(numPins);
            utl_IRWUnsignedM1DIter iDigRsrc(digRsrc, ipin);
            BoolM1D digPath(numPins);
            utl_IRWBoolM1DIter iDigPath(digPath, ipin);
            for (ipin = ipins.Begin(); !ipin.End(); ipin++) {
                bool digitizerPath(false); // updated in getMappedRsrcId
                int digitizerRsrc(resMap.getMappedRsrcId(ipin->GetResource(), digitizerPath));
                *iDigRsrc = digitizerRsrc;
                *iDigPath = digitizerPath;
                if (usedDig[digitizerRsrc]) {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup: Digitizer channel already used in setup, need to serialize", UTL_VOID, NO_SITES, "Setup", curSetup->GetSetupName(), __FILE__, __LINE__);
                    return false;
                }
                usedDig += digitizerRsrc;
            }

            // add digitizer pin and path to setup
            setupPin->SetDIGPins(digRsrc, digPath);
        }
    }
    while ( (setupPin = curSetup->NextPin()) );

    int numDigs(usedDig.numBits());
    static int dig_C4_license(0); // the number of 4-channel digitizers that we have licensed. default is 2-channel (0)
    stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
    if (numDigs > 4 && dig_C4_license < 2) {
        if (!UTLRuntimeSupport::TestAndCheckoutLicense("HBC4", 2)) {		
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup: Not enough digitizer channels available and/or licensed", UTL_VOID, NO_SITES, "Setup", curSetup->GetSetupName(), 
                                                       "Channels Required", IntS(numDigs), __FILE__, __LINE__);
            return false;
        }
        else {
            dig_C4_license = 2;     
        }
    }
    else if (numDigs > 2 && numDigs < 5 && dig_C4_license < 1) {
        if (!UTLRuntimeSupport::TestAndCheckoutLicense("HBC4", 1)) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup: Not enough digitizer channels available and/or licensed", UTL_VOID, NO_SITES, "Setup", curSetup->GetSetupName(), 
                                                       "Channels Required", IntS(numDigs), "Channels Available", IntS(2), __FILE__, __LINE__);
            return false;
        }
        else {
            dig_C4_license = 1;     
        }
    }
    cacheMan.DigMeasureSetup->m_st.Clear(); 
    return true;
}

//----------------------------------------------------------------------------------------------------------------------------------
void UTL_HMM_PR_SETUP::Write(const StringS& value)
{
    // Get setup from the system setupManager.
    UTL_RF_SETUP *curSetup(GlobalInit::get().setupMgr->GetSetupToResolve());
    if (!curSetup || (!curSetup->IsHWTypeValid(HMM_DRIVER::GetHardwareType())))
        return; // Invalid setup or setup does not have HMM channels, skip any further processing.

    UTL_RF_SETUP_PIN *setupPin= curSetup->FirstPin();
    if (HMM_DRIVER::IsDebugActive()) {
        HMM_DRIVER::GetDebugLog() << " HMM_DoSetup Got Here: name=" << value
                                  << " curSetupName=" << curSetup->GetSetupName()
                                  << " First OverlayPin=" << setupPin->GetOverlayPins()
                                  << " / BaseRFPin=" << setupPin->GetPins()
                                  << std::endl;
    }

    // HMM Setup, do what is needed here.   Cannot depend on BaseRF being setup at this point
    // because we do not know what order the drivers will process the prepare.

    StringS value_setup(curSetup->GetSerialMapName());
    int serMapSize = curSetup->GetSerialMapSize();
    bool status(false);

    // Check for a valid Serial Map name
    if (value_setup == UTL_VOID) { // Old code without serial map
        // Setup the correct map sizes.  Size of 1 for no serial map
        do {
            setupPin->AllocMaps(1);
        }
        while ( (setupPin = curSetup->NextPin()) );

        // mark port modules used for measure, rejecting multiple ports used per port module
        status = CheckPortModuleConstraint(curSetup);

        // resolve digitizers
        if (status)
            status = ResolveMeasure(curSetup);
        
        // save resolved status
        GlobalInit::get().setupMgr->SetResolved(status);
    }
    else { // New code with serial map
        if (!value_setup.Valid()) { // If it's not UTL_VOID it had better be valid
            std::cout << "In UTL_HMM_PR_SETUP::Write with invalid map = " << value_setup << std::endl;
            return;
        }
        SerMap smap = value_setup;
        SerMapIter smap_iter(smap);
        
        // Setup the correct map sizes
        do {
            setupPin->AllocMaps(serMapSize);
        }
        while ( (setupPin = curSetup->NextPin()) );
        
        for (smap_iter.Begin(); !smap_iter.End(); smap_iter++) {
            int lpc = UTLSerMapIterSupport::GetSerMapIterCurrentLoopIndex();
            if (lpc == -1) lpc = 1;

            // Setup the correct maps
            UTL_RF_SETUP_PIN* setupPin = curSetup->FirstPin();
            do {
                setupPin->SetMaps(lpc-1);  // Set the current map to the correctly indexed map (0 based)
            }
            while ( (setupPin = curSetup->NextPin()) );
            
            // mark port modules used for source and measure, rejecting multiple ports used per port module
            status = CheckPortModuleConstraint(curSetup);
            
            // resolve digitizers
            if (status)
                status = ResolveMeasure(curSetup);
        }
        // save resolved status
        GlobalInit::get().setupMgr->SetResolved(status);
    } // end if serial map
}

//----------------------------------------------------------------------------------------------------------------------------------
bool UTL_HMM_PR_DIG_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    UTL_PROPERTY_MANAGER *rfPM(HMM_DRIVER::GetRFPropManager());
    HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());

    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false)
        return XferPinBaseType::Validate(pins, value);

    // get reference to struct
    const UTL_RF_DIG_MEASURE_STRUCT& st = (const UTL_RF_DIG_MEASURE_STRUCT&) value;

    // get # of pins
    int num_pins = pins.GetNumPins();

    // validate samples
    if (!(cacheMan.Samples->Validate(pins, UnsignedM1D(num_pins, UnsignedM(st.Samples)))))
            return false;

    // validate filter type
    if (GlobalInit::get().setupMgr->IsMeasureExtended() && st.FilterType == DSP_FILTER_BANDPASS) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid filter type (DSP BANDPASS is not valid for Extended Measure)", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
        return false;
    }

    // validate filter frequency
    if (!(cacheMan.DigFilterFrequency->Validate(pins, FloatM1D(num_pins, FloatM(st.FilterFrequency)))))
        return false;

    // validate averages
    if (!(cacheMan.Averages->Validate(pins, UnsignedM1D(num_pins, UnsignedM(st.Averages)))))
        return false;

    // validate precision
    if (!(st.Precision == UTL_VOID))
        if (!(cacheMan.Precision->Validate(pins, RFPrecisionM1D(pins.GetNumPins(), RFPrecisionM(st.Precision)))))
            return false;

    // validate loops
    if (!(cacheMan.Loops->Validate(pins, UnsignedM1D(num_pins, UnsignedM(st.Loops)))))
        return false;

    // down conversion
    if (st.Task == UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK) {
        // validate carrier
        if (!(cacheMan.Carrier->Validate(pins, FloatM1D(num_pins, FloatM(st.Carrier)))))
            return false;

        // validate frequency type
        if (!(rfPM->ValidateProperty(UTL_RF_PR_FREQUENCY_TYPE, pins, RFFrequencyTypeM1D(pins.GetNumPins(), RFFrequencyTypeM(st.FrequencyType)))))
            return false;

    }

    // otherwise return valid
    return true;
}


void UTL_HMM_PR_DIG_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());

    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false) {
        // let RF handle it
        Xfer_PROPERTY_STRUCT_PINML::Write(pins, value);
        return;
    }

    // get reference to struct
    const UTL_RF_DIG_MEASURE_STRUCT& st = (const UTL_RF_DIG_MEASURE_STRUCT&)value;

    // get dig pins
    PinML dig_pins = GlobalInit::get().setupMgr->GetDIGPins();
    unsigned short num_pins = dig_pins.GetNumPins();
    //unsigned short num_channels = num_pins * ActiveSites.GetNumSites();
    
    bool ddc = (st.Task == UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK);
    UTL_DSP_CLOCK_PARAMS_STRUCT st_clock_params(st.SampleRate, st.DecimationRatio, st.Samples, ddc, GlobalInit::get().setupMgr->IsSwept());
    GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, dig_pins, st_clock_params);

    // redundancy check
    if (m_st.RedundantButAverages(st, dig_pins)) {
        StringM1D waves(num_pins);
        for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++) {
            StringS wavename = "__HMM_" + dig_pins[pin_index].GetName();
            UTL_DSP_ARBITRARY_WAVEFORM* waveform = dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM*>(GlobalInit::get().waveformMgr->FindWaveform(wavename));
            if (waveform) {
                waveform->SetUTPAverages(st.Averages);
                waveform->SetRedundantButAverages(true);
                waveform->SetSelection(0, 0);
                GlobalInit::get().waveformMgr->Select(waveform, dig_pins[pin_index]);
                waves.SetValue(pin_index, wavename);
            }
            else
                printf("uexpected error\n");
        }
        GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, dig_pins, waves);
        bool low_precision = (st.Precision == RF_LOW_PRECISION || st.Precision == UTL_VOID);
        if (st.Precision == UTL_VOID && st.AverageMode == RF_AVERAGE_UTP && st.Averages > 1)
            low_precision = false;
        GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_LOW_PRECISION_MODE, dig_pins, BoolM1D(num_pins, low_precision));
        for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++) {
            cacheMan.Averages->SetCache((*i_pin).GetInstance(), st.Averages);
            cacheMan.Precision->SetCache((*i_pin).GetInstance(), low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION);
        }
        m_st.Averages = st.Averages;
        return;
    }

    // check for down conversion
    bool bcomplex = (st.Task == UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK);

    // calculate actual sample rate
    unsigned int modulo = 1;
    FloatM sample_rate, converter_rate;
    UnsignedM decimation_ratio;
    double min_rate, max_rate;
    cacheMan.ConverterRate->GetConstraints(min_rate, max_rate);
    if (st.DecimationRatio == UTL_VOID) {
        //ProfilerContext pc( "NoTest" );
        sample_rate = st.SampleRate;
        {
            //ProfilerContext	pc( "NoTest" );
            UnsignedM decimation_stages = sample_rate >= min_rate ? 0 : MATH.Log(min_rate * 2.0 / sample_rate) / MATH.Log(2.0);
            decimation_ratio = MATH.Pow(2, decimation_stages);
        }
        converter_rate =  sample_rate * decimation_ratio / UndersamplingFactor(st.SampleRate, max_rate);
        modulo = ResequencingModulo(st.SampleRate, max_rate, st.Samples, bcomplex);
    }
    else {
        decimation_ratio = (int)st.DecimationRatio;
        converter_rate =  st.SampleRate;
        sample_rate = converter_rate / decimation_ratio;
        modulo = ResequencingModulo(st.SampleRate/st.DecimationRatio, max_rate, st.Samples, bcomplex);
    }

    // clear readback parameters (HB only)
    if (HmmDigResourceMap::get().digHwTypeName() == "DIGHB") {
        GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_READ_SETUP, dig_pins, UTL_DSP_READ_SETUP_STRUCT(UTL_DSP_READ_SETUP_TASK, 1, 0.0, 0.0, 1, modulo));
    }
    
    // loop pins and create waveforms
    FloatM filter_frequency = st.FilterFrequency;
    StringM1D waves(num_pins);
    for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++) {
        // look for waveform, if not found, create one
        StringS wave = "__HMM_" + dig_pins[pin_index].GetName();
        UTL_DSP_ARBITRARY_WAVEFORM *waveform = new UTL_DSP_ARBITRARY_WAVEFORM(wave, dig_pins[pin_index], bcomplex ? UTL_COMPLEX : UTL_REAL);
        GlobalInit::get().waveformMgr->Add(waveform);

        // set waveform parameters
        waveform->SetSampleRate(sample_rate);
        waveform->SetPoints(st.Samples);
        waveform->SetUTPAverages(st.AverageMode == RF_AVERAGE_UTP ? st.Averages : UnsignedM(1));
        waveform->SetLoopCount(st.Loops);
        waveform->SetRange(1.0);
        filter_frequency = st.FilterFrequency;
        waveform->SetFilterFrequency(st.FilterFrequency);
        waveform->SetFilter(st.FilterType == DSP_FILTER_LOW_PASS ? DSP_FILTER_BYPASS : (DSP_FILTER_TYPE)st.FilterType);
        waveform->SetDecimationRatio(!st.LowSampling && st.DecimationRatio != UTL_VOID ? st.DecimationRatio : UTL_VOID);
        waveform->SetRedundantButAverages(false);
        waveform->SetSelection(0, 0);

        // select waveform
        GlobalInit::get().waveformMgr->Select(waveform, dig_pins[pin_index]);

        // save waveform name
        waves.SetValue(pin_index, wave);
    }

    // send selected waveform names to the physical driver
    GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, dig_pins, waves);

    // set precision
    bool low_precision = (st.Precision == RF_LOW_PRECISION || st.Precision == UTL_VOID);
    if (st.Precision == UTL_VOID && st.AverageMode == RF_AVERAGE_UTP && st.Averages > 1)
        low_precision = false;
    GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_LOW_PRECISION_MODE, dig_pins, BoolM1D(num_pins, low_precision));

    // set under sampling
    GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_LOW_SAMPLING_MODE, dig_pins, BoolM1D(num_pins, BoolM(st.LowSampling)));

    // set down conversion
    FloatM if_frequency = (bcomplex ? (st.FrequencyType == RF_IF_FREQUENCY ? st.Frequency : st.Carrier - st.Frequency) : FloatM(0.0));
    FloatM lo_frequency = (bcomplex ? (st.FrequencyType == RF_LO_FREQUENCY ? st.Frequency : st.Carrier - st.Frequency) : FloatM(0.0));
    GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, dig_pins, UTL_DSP_DOWNCONVERSION_STRUCT(bcomplex ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK : UTL_DSP_DOWNCONVERSION_DISABLE_TASK,
                                                                                                     FloatM1D(num_pins, st.Carrier), FloatM1D(num_pins, if_frequency)));

    // set UTP sync mode
    GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, dig_pins, BoolM1D(num_pins, BoolM(st.UTPSync)));

    // set DDC sync mode
    GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC, dig_pins, BoolM1D(num_pins, BoolM(bcomplex && st.SyncDDC)));

    // set internal trigger
    UTL_DSP_TRIGGER_CONNECT_TASK_ENUM task = (st.UseInternalTrigger && st.Loops > 1 ? UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK : UTL_DSP_TRIGGER_DISCONNECT_TASK);
    GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, dig_pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(task, DSP_TRIGGER_START, DSP_TRIGGER_RISING, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));

    // connect to coax
    BoolM1D system_coax = GlobalInit::get().setupMgr->GetDIGSystemCoax();
    utl_IPinMLIter i_dig_pin;
    utl_IPinML idig_pins = UTL_GetInternalPinML(dig_pins);
    DSPConnectPathM1D connect_path(num_pins);
    utl_IRWEnumM1DIter i_connect_path(connect_path, i_dig_pin);
    utl_IRBoolM1DIter i_system_coax(system_coax, i_dig_pin);
    for (i_dig_pin = idig_pins.Begin(); !i_dig_pin.End(); i_dig_pin++)
        *i_connect_path = (*i_system_coax ? DSP_TO_COAX2 : DSP_TO_COAX1);
    UTL_DSP_CONNECT_TASK_ENUM conn_task(UTL_DSP_CONNECT_TASK);
    if (HmmDigResourceMap::get().digHwTypeName() == "DIGHB")
        conn_task = UTL_DSP_CONNECT_ALT_TASK;
    GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_CONNECT, dig_pins, UTL_DSP_CONNECT_STRUCT(conn_task, connect_path, DSPConnectModeS(DSP_MODE_SE), ConnectMethodS(CONNECT_REPLACE)));        

    // force converter
    // based on generic RF, ConverterSelection will always equal DSP_CONVERTER_AUTO
    if (st.ConverterSelection != DSP_CONVERTER_AUTO)
        GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_CONVERTER_SELECTION, dig_pins, DSPConverterSelectionM1D(num_pins, DSPConverterSelectionM(st.ConverterSelection)));

    // loop pins
    for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++) {
        // get pin info
        SITE site = (*i_pin).GetSite();
        int instance = (*i_pin).GetInstance();

        // cache data
        cacheMan.SampleRate->SetCache(instance, sample_rate[site]);
        cacheMan.Samples->SetCache(instance, st.Samples);
        cacheMan.ResolutionBandwidth->SetCache(instance, sample_rate[site] / st.Samples);
        cacheMan.DigFilterFrequency->SetCache(instance, filter_frequency[site]);
        cacheMan.Averages->SetCache(instance, st.Averages);
        cacheMan.AverageMode->SetCache(instance, st.AverageMode);
        cacheMan.Precision->SetCache(instance, low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION);
        cacheMan.DownConversion->SetCache(instance, bcomplex);
        cacheMan.LowSampling->SetCache(instance, st.LowSampling);
        cacheMan.Carrier->SetCache(instance, bcomplex ? (double)st.Carrier[site] : 0.0);
        cacheMan.Loops->SetCache(instance, st.Loops);
        cacheMan.DigLOFrequency->SetCache(instance, lo_frequency[site]);
        cacheMan.DigIFFrequency->SetCache(instance, if_frequency[site]);
        cacheMan.ConverterRate->SetCache(instance, converter_rate[site]);
        cacheMan.DecimationRatio->SetCache(instance, decimation_ratio[site]);
        cacheMan.Bin->SetCache(instance, bcomplex ? 0 : BinData(st.Samples, sample_rate[site], cacheMan.IFFrequency->GetCache(instance), lo_frequency[site]));
    }

    // save local data
    m_averages = st.Averages;

    // copy structure for redundancy check
    m_st.Copy(st, dig_pins);
}

//----------------------------------------------------------------------------------------------------------------------------------
void UTL_HMM_PR_MEASURE_START::StartScalar(const utl_IPinML &pins)
{
    // trace
    if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO)) 
        HMM_DRIVER::GetDebugLog() << "StartScalar()" << std::endl;

    HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());

    // look for mixed averaging modes
    unsigned short num_pins = pins.GetNumPins();
    bool all_utp = true, all_pwr = true;
    bool utp[num_pins];
    unsigned int averages[num_pins];
    unsigned int max_pwr_averages(0);
    for (utl_IPinMLIter i_pin = pins.Begin(NO_SITES); !i_pin.End(); i_pin++) {
        // get average modes and averages
        int instance = (*i_pin).GetInstance();
        int pin_index = (*i_pin).GetPinIndex();
        averages[pin_index] = cacheMan.Averages->GetCache(instance);
        utp[pin_index] = (cacheMan.AverageMode->GetCache(instance) == RF_AVERAGE_UTP || averages[pin_index] == 1);
        if (utp[pin_index])
            all_pwr = false;
        else
            all_utp = false;
        if (!utp[pin_index] && averages[pin_index] > max_pwr_averages)
            max_pwr_averages = averages[pin_index];
    }
    if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO)) 
        HMM_DRIVER::GetDebugLog() << "  UTP AVERAGE=" << (all_utp ? "YES" : "NO") << std::endl << "    POWER AVERAGE=" << (all_pwr ? "YES" : "NO") << "  MAX AVERAGES=" << max_pwr_averages << std::endl;

    // if utp averaging on some pins (or no averaging)
    PinML dig_pins = GlobalInit::get().setupMgr->GetDIGPins();
    PinML utp_dig_pins, pwr_dig_pins;
    if (!all_utp && !all_pwr) {
        for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++) {
            if (utp[pin_index])
                utp_dig_pins += dig_pins[pin_index];
            else
                pwr_dig_pins += dig_pins[pin_index];
        }
    }

    // if utp averaging on all pins (or no averaging)
    else if (all_utp)
        utp_dig_pins = dig_pins;

    // if utp averaging on all pins (or no averaging)
    else if (all_pwr)
        pwr_dig_pins = dig_pins;

    // enable FIR filter
    BoolM1D enable_fir(num_pins, false);
    utl_IPinMLIter i_pin;
    utl_IRWBoolM1DIter i_enable_fir(enable_fir, i_pin);
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++) {
        int instance = (*i_pin).GetInstance();
        *i_enable_fir = cacheMan.FIRFilter->GetCache(instance); 
        cacheMan.FIRFilterCopy->SetCache(instance, *i_enable_fir);
        cacheMan.FIRFilter->SetCache(instance, false);
    }
    GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, dig_pins, enable_fir);
    if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO)) 
        HMM_DRIVER::GetDebugLog() << "  FIR FILTER: " << (enable_fir.AnyEqual(true) ? "ENABLED" : "DISABLED") << std::endl;

    // wait for hardware to be ready
    GlobalInit::get().delayMgr->WaitForSystem();

    // if utp averaging (or no averaging)
    if (!all_pwr)
        GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_START, dig_pins, 1);

    // if power averaging
    if (!all_utp) {
        // get # of pins
        unsigned short pwr_num_pins = pwr_dig_pins.GetNumPins();

        // waveform (make sure pointer is NULL)
        UTL_DSP_WAVEFORM* waveform[pwr_num_pins];
        for (unsigned short pin_index = 0 ; pin_index < pwr_num_pins ; pin_index++)
            waveform[pin_index] = NULL;

        // local storage per pin
        double sample_rate[pwr_num_pins];
        bool bcomplex[pwr_num_pins];
        unsigned int samples[pwr_num_pins];
        unsigned int td_size[pwr_num_pins];
        unsigned int fd_size[pwr_num_pins];
        unsigned int modulo[pwr_num_pins];

        // average averages
        for (unsigned int average = 0; average < max_pwr_averages; average++) {
            // start capture
            GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_START, pwr_dig_pins, 1);

            // wait for capture to finish
            BoolM1D timeout(pwr_num_pins);
            GlobalInit::get().dspPM->GetProperty(UTL_DSP_PR_WAIT, pwr_dig_pins, timeout);
            if (timeout.AnyEqual(true)) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
                return;
            }

            // get internal version of dig pins
            utl_IPinML i_dig_pins = UTL_GetInternalPinML(dig_pins);

            // average all pins
            for (utl_IPinMLIter i_pin = pins.Begin(NO_SITES), i_dig_pin = i_dig_pins.Begin() ; !i_pin.End() ; i_pin++, i_dig_pin++) {
                // get pin info
                int instance = (*i_pin).GetInstance();
                int pin_index = (*i_pin).GetPinIndex();

                // get info for each pin (only once)
                if (average == 0) {
                    // get waveform
                    StringS wave = "__HMM_" + dig_pins[pin_index].GetName();
                    waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(GlobalInit::get().waveformMgr->FindWaveform(wave));
                    if (!waveform[pin_index]) {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
                        return;
                    }

                    // get data from cache
                    sample_rate[pin_index] = cacheMan.SampleRate->GetCache(instance);
                    bcomplex[pin_index] = cacheMan.DownConversion->GetCache(instance);
                    samples[pin_index] = cacheMan.Samples->GetCache(instance);

                    // calculate actual capture offset and td_size
                    td_size[pin_index] = samples[pin_index] * (bcomplex[pin_index] ? 2 : 1);
                    fd_size[pin_index] = td_size[pin_index] / 2 + (bcomplex[pin_index] ? 0 : 1);

                    // get undersampling factor
                    double min_rate, max_rate;
                    cacheMan.ConverterRate->GetConstraints(min_rate, max_rate);
                    modulo[pin_index] = ResequencingModulo(sample_rate[pin_index], max_rate, samples[pin_index], bcomplex[pin_index]);

                    // resize internal fft storage and clear it for summing
                    cacheMan.FrequencyDomainRead->m_fd_data_m1d[pin_index].Resize(fd_size[pin_index]);
                    cacheMan.FrequencyDomainRead->m_fd_data_m1d[pin_index] = 0.0;

                    if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO)) 
                        HMM_DRIVER::GetDebugLog() << "  INDEX=" << pin_index << " WAVE=" << (const char*)wave << " RATE=" << sample_rate[pin_index] << " COMPLEX=" << bcomplex[pin_index] << " SAMPLES=" << samples[pin_index] << " SIZE=" << td_size[pin_index] << " MODULO=" << modulo[pin_index] << std::endl;
                }

                // read data from digitizer
                m_td_data.Resize(1, td_size[pin_index]);
                cacheMan.TimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, td_size[pin_index], m_td_data);

                // resequence data if undersampling
                if (modulo[pin_index] > 1) {
                    FloatM1D m1d = m_td_data[0];
                    ResequenceData(modulo[pin_index], td_size[pin_index], m1d);
                    m_td_data.SetValue(0, m1d);
                }

                // apply hann window if asynchronous
                if (cacheMan.SyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS) {
                    FloatM1D m1d = m_td_data[0];
                    ApplyHannWindow(td_size[pin_index], bcomplex[pin_index], m1d);
                    m_td_data.SetValue(0, m1d);
                }

                // perform fft and sum it (into internal storage)
                cacheMan.FrequencyDomainRead->m_fd_data_m1d[pin_index] += FFT(true, bcomplex[pin_index], m_td_data[0]);
            }
        }

        // average all pins
        for (unsigned short pin_index = 0 ; pin_index < num_pins ; ++pin_index) {
            cacheMan.FrequencyDomainRead->m_fd_data_m1d[pin_index] /= FloatM(averages[pin_index]);
        }
    }
}

//----------------------------------------------------------------------------------------------------------------------------------
void UTL_HMM_PR_MEASURE_START::Write(utl_IPinML const &pins, int const &value)
{
    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false) {
        // let RF handle it
        Xfer_PROPERTY_INT_PINML::Write(pins, value);
        return;
    }

    if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog() << "UTL_HMM_PR_MEASURE_START::Write()" << std::endl;

    // check measure type
    switch (m_task) {
        case UTL_RF_MEASURE_SETUP_TASK:              StartScalar(pins);    break;
        case UTL_RF_USER_MEASURE_SETUP_TASK:         StartScalar(pins);    break;
        case UTL_RF_HARMONICS_MEASURE_SETUP_TASK:    StartScalar(pins);    break;
        default:                                                           break;
    }
}

//----------------------------------------------------------------------------------------------------------------------------------
void UTL_HMM_PR_TIME_DOMAIN_READ_DATA::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false) {
        // let RF handle it
        Xfer_PROPERTY_STRUCT_PINML::Write(pins, value);
        return;
    }

    // get reference to struct
    const UTL_RF_TIME_DOMAIN_STRUCT& st =(const UTL_RF_TIME_DOMAIN_STRUCT&) value;

      // save offset and samples
    offset = st.Offset;
    samples = st.Samples;
    dataMode = st.DataMode;
}

//----------------------------------------------------------------------------------------------------------------------------------
double UTL_HMM_PR_TIME_DOMAIN_READ::Interpolation(double* frequencies, double* factors, unsigned short num_factors, double frequency, double factor, double low, double high)
{
    if (num_factors > 0 && frequency >= frequencies[0] && frequency >= low && frequency <= frequencies[num_factors-1] && frequency <= high) {
        unsigned short n;
        for (n = 0 ; n < num_factors ; n++)
            if (frequencies[n] >= frequency)
                break;
        if (n == 0)
            n++;
        double factor1 = factor / pow(10.0, factors[n-1] / 20.0);
        double factor2 = factor / pow(10.0, factors[n] / 20.0);
        factor = factor1 + (factor2 - factor1) / (frequencies[n] - frequencies[n-1]) * (frequency - frequencies[n-1]);
    }
    return factor;
}

//----------------------------------------------------------------------------------------------------------------------------------
void UTL_HMM_PR_TIME_DOMAIN_READ::TimeDomainFilter (double* frequencies, double* factors, unsigned short num_factors, unsigned short zone, double rate, double* data, double low, double high)
{
    // define # of taps
    unsigned short taps = HMM_FILTER_SAMPLES;

    // calculate the fourier frequency and nyquist
    double fourier = rate / (double)taps;
    double nyquist = rate / 2;

    // build filter
    using namespace dpFFTW;
    fftw_complex t_data1[taps];
    for (unsigned short i = 0 ; i < taps ; i++) {
        t_data1[i].re = 1.0;
        t_data1[i].im = 0.0;
    }
    for (unsigned short i = 1 ; i < (taps / 2) ; i++) {
        double frequency = (zone % 2 ? (zone + 1) * nyquist - i * fourier : zone * nyquist + i * fourier);
        if (frequency >= (zone * nyquist) && frequency <= ((zone + 1) * nyquist))
            t_data1[i].re = t_data1[taps-i].re = Interpolation(frequencies, factors, num_factors, frequency, 1.0, low, high);
    }
    fftw_plan plan = fftw_create_plan(taps, FFTW_BACKWARD, FFTW_ESTIMATE);
    fftw_complex t_data2[taps];
    fftw_one(plan, t_data1, t_data2);
    fftw_destroy_plan(plan);
    double t_data3[HMM_FILTER_SAMPLES];
    for (unsigned short i = 0 ; i < taps ; i++)
        t_data3[i] = t_data2[i].re / (double)taps;
    ArrayShift(taps, -1 * (signed int)taps / 2, t_data3, t_data3);
    ArrayMultiply(HMM_FILTER_SAMPLES, HMM_HARDWARE::get().GetBlackmanWindow(0), t_data3, data);
}

//----------------------------------------------------------------------------------------------------------------------------------
void UTL_HMM_PR_TIME_DOMAIN_READ::BuildFIRFilter (const utl_IPinMLIter i_pin, const double rate)
{
    if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO)) 
        HMM_DRIVER::GetDebugLog() << "BuildFIRFilter(rate=" << rate << ")" << std::endl;

    // pin and hardware info
    int calIndex(HMM_HARDWARE::hmmPinToCalPort(*i_pin));
    int instance = (*i_pin).GetInstance();

    // load cal factors
    int num_factors = 0;
    HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());
    double* p_factors = cacheMan.ReadCalFactors->ReadIFFrequency(instance, calIndex, -1.0, &num_factors);
    if (p_factors) {
        // build list of cal factors
        const int num_values_per_factor(2);
        double frequencies[num_factors];
        double factors[num_factors];
        for (int i = 0 ; i < num_factors ; i++) {
            int factor_offset = i * num_values_per_factor;
            frequencies[i] = p_factors[factor_offset];
            factors[i] = p_factors[factor_offset+1];
        }
        if (HMM_DRIVER::IsDebugActive()) {
            ArrayDump("  FREQUENCIES", num_factors, frequencies);
            ArrayDump("  FACTORS", num_factors, factors);
        }

        // get pointer to filter M2D array
        double* p_fir = S1DRef(firFilter[(*i_pin).GetSite()][(*i_pin).GetPinIndex()]);

        // bandpass ?
        double low = frequencies[0];
        double high = frequencies[num_factors-1];
        TimeDomainFilter(frequencies, factors, num_factors, floor(fabs(cacheMan.LOOffset->GetCache(instance)) / (rate / 2)), rate, p_fir, low, high);
        if (HMM_DRIVER::IsDebugActive()) 
            ArrayDump("  FIR", HMM_FILTER_SAMPLES, p_fir);
    }
}

//----------------------------------------------------------------------------------------------------------------------------------
void UTL_HMM_PR_TIME_DOMAIN_READ::ReadRaw (const PinM& pin, UTL_DSP_WAVEFORM* waveform, const UnsignedM& offset, const unsigned int size, FloatM2D& data, const short pinIndex, const bool enableFir)
{
    // TODO load FIR filter (if applicable)
    //if (enableFir)
    //    GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pin, firFilter);

    // create M1D versions of data passed to struct
    UnsignedM1D offsetM1D(1, offset);
    UnsignedM1D sizeM1D(1, size);

    // read time domain data when 1 pin only
    if (pinIndex == -1) {
        // pass data to dsp driver
        UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offsetM1D, sizeM1D, data, DSP_DATA_TYPE_ALL, BoolS(enableFir));
        GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, st);

        // read back data from dsp driver
        GlobalInit::get().dspPM->ReadProperty(UTL_DSP_PR_WAVEFORM_DATA, pin, data, UTL_VOID);
    }

    // read time domain data when multiple pins
    else {
        // create temporary M2D data storage
        timeDomainData.Resize(1, size);
        if (Core::TesterBus::TesterItf::isSimMode())
            timeDomainData.SetValue(0, data[pinIndex]);

        // pass data to dsp driver
        UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offsetM1D, sizeM1D, timeDomainData, DSP_DATA_TYPE_ALL, enableFir);
        GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, st);    

        // read back data from dsp driver
        GlobalInit::get().dspPM->ReadProperty(UTL_DSP_PR_WAVEFORM_DATA, pin, timeDomainData, UTL_VOID);

        // copy into user space
        data.SetValue(pinIndex, timeDomainData[0]);
    }
}

//----------------------------------------------------------------------------------------------------------------------------------
void UTL_HMM_PR_TIME_DOMAIN_READ::Read (const utl_IPinML& pins, FloatM2D& value)
{
    HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());

    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false) {
        // let RF handle it
        Xfer_PROPERTY_FLOAT_PM2D::Read(pins, value);
        return;
    }

    // pin information
    unsigned short numPins = pins.GetNumPins();
    PinML digPins = GlobalInit::get().setupMgr->GetDIGPins();
    utl_IPinML iDigPins = UTL_GetInternalPinML(digPins);

    // wait for capture to finish
    BoolM1D timeout(digPins.GetNumPins());
    GlobalInit::get().dspPM->GetProperty(UTL_DSP_PR_WAIT, digPins, timeout);
    if (timeout.AnyEqual(true)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
        return;
    }

    // calibrated data requested 
    bool calibrated = (cacheMan.TimeDomainReadData->dataMode == RF_DATA_CALIBRATED);

    // loop pins
    UTL_DSP_WAVEFORM* waveform[numPins];
    for (unsigned short pinIndex = 0 ; pinIndex < numPins ; pinIndex++)
        waveform[pinIndex] = NULL;
    double sampleRate[numPins];
    bool capt_ddc[numPins], read_ddc[numPins];
    unsigned int samples[numPins];
    unsigned int loops[numPins];
    unsigned long raw_size[numPins];
    unsigned int timeDomainSize = 0;
    bool enableFir[numPins];
    firFilter.Resize(digPins.GetNumPins(), HMM_FILTER_SAMPLES);
 
    for (utl_IPinMLIter iPin = pins.Begin(), iDigPin = iDigPins.Begin() ; !iPin.End(); iPin++, iDigPin++) {
        // get pin info
        int instance = (*iPin).GetInstance();
        SITE site = (*iPin).GetSite();
        int pinIndex = (*iPin).GetPinIndex();

        // get info for each pin (no sites)
        if (!waveform[pinIndex]) {
            // get waveform
            StringS wave = "__HMM_" + digPins[pinIndex].GetName();
            waveform[pinIndex] = dynamic_cast<UTL_DSP_WAVEFORM*>(GlobalInit::get().waveformMgr->FindWaveform(wave));
            if (!waveform[pinIndex]) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
                return;
            }

            // get data from cache
            sampleRate[pinIndex] = cacheMan.SampleRate->GetCache(instance);
            capt_ddc[pinIndex] = cacheMan.DownConversion->GetCache(instance);
            read_ddc[pinIndex] = cacheMan.DownConversionRead->GetCache(instance);
            samples[pinIndex] = cacheMan.Samples->GetCache(instance);
            loops[pinIndex] = cacheMan.Loops->GetCache(instance);

            enableFir[pinIndex] = (calibrated && !cacheMan.FIRFilterCopy->GetCache(instance) && !capt_ddc[pinIndex]);
            if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO)) 
                HMM_DRIVER::GetDebugLog() << "SAMPLES=" << samples[pinIndex] << " RATE=" << sampleRate[pinIndex] << " COMPLEX=" << (capt_ddc[pinIndex] ? 'T' : 'F') << "/" << (read_ddc[pinIndex] ? 'T' : 'F') << " RATIO=" << cacheMan.DecimationRatioRead->GetCache(instance) << " LOOPS=" << loops[pinIndex] << " FIR=" << (enableFir[pinIndex] ? 'T' : 'F') << std::endl;
            // read raw data from digitizer
            UnsignedM offset(0);
            timeDomainSize = samples[pinIndex] * (capt_ddc[pinIndex] || read_ddc[pinIndex] ? 2 : 1);
            raw_size[pinIndex] = timeDomainSize * loops[pinIndex];
            if (cacheMan.TimeDomainReadData->samples > 0) {
                timeDomainSize = cacheMan.TimeDomainReadData->samples * (capt_ddc[pinIndex] || read_ddc[pinIndex] ? 2 : 1);
                raw_size[pinIndex] = timeDomainSize;
                offset = cacheMan.TimeDomainReadData->offset * (capt_ddc[pinIndex] || read_ddc[pinIndex] ? 2 : 1);
            }
            ReadRaw(digPins[pinIndex], waveform[pinIndex], offset, raw_size[pinIndex], value, numPins == 1 ? -1 : pinIndex, enableFir[pinIndex]);

        }

        double *destPtr(RFS::MATH::S1DRef(value[site][pinIndex]));

        bool usingFIR = cacheMan.FIRFilterCopy->GetCache(instance);

        // calibration
		if (calibrated && HmmDigResourceMap::get().digHwTypeName() == "WDSPDIG")
		{
			// apply calfactors
			double rf_gain = cacheMan.Gain->GetCache(instance);
			double if_gain = cacheMan.IFGain->GetCache(instance);
			double level_offset = cacheMan.MeasureLevelOffset->GetCache(instance);	

			//if FIR filter enabled, apply FIR scale but not if_response. If FIR filter disabled, apply IF response but no FIR scale
            double if_response = usingFIR ? 0.0 : cacheMan.IFResponse->GetCache(instance);
            double fir_filter_scale = usingFIR? cacheMan.FIRFilter->GetCache(instance) * -1 : 0.0;

			double calfactor = 1 / (pow(10.0, (rf_gain + if_gain + level_offset + if_response + fir_filter_scale) / 20.0));
			for (unsigned long idx(0); idx < raw_size[pinIndex]; ++idx) // apply cal only to captured data
				destPtr[idx] *= calfactor;

			if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO))
				HMM_DRIVER::GetDebugLog() << "CALFACTOR= " << calfactor << " (RF GAIN= " << rf_gain << " IF GAIN= " << if_gain << " IF_RESPONSE= " << if_response 
                    << ", FIR_SCALE= " << fir_filter_scale << " LEVEL OFFSET= " << level_offset << std::endl;
			if (HMM_DRIVER::IsDebugActive())
				RFS::MATH::ArrayDump("TD:CAL", raw_size[pinIndex], destPtr);
		}
		else if (usingFIR) //not calibrated but FIR filter enabled? still need to apply FIR scale factor since FIR filtering was performed in the dig
		{
            double fir_filter_scale = cacheMan.FIRFilter->GetCache(instance) * -1;
            double calfactor = 1 / (pow(10.0, fir_filter_scale / 20.0));

            for (unsigned long idx(0); idx < raw_size[pinIndex]; ++idx) // apply cal only to captured data
                destPtr[idx] *= calfactor;

            if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO))
                HMM_DRIVER::GetDebugLog() << "(UNCALIBRATED) FIR SCALE CALFACTOR= " << calfactor << " (FIR_SCALE IN DBM= " << fir_filter_scale << " )\n" << std::endl;
		}
    }
}

void UTL_HMM_PR_FREQUENCY_DOMAIN_READ_DATA::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
    if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog() << "UTL_HMM_PR_FREQUENCY_DOMAIN_READ_DATA::Write()" << std::endl;
    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false) {
        Xfer_PROPERTY_STRUCT_PINML::Write(pins, value); // let RF handle it
        return;
    }

    // get reference to struct
    const UTL_RF_FREQUENCY_DOMAIN_STRUCT& st =(const UTL_RF_FREQUENCY_DOMAIN_STRUCT&) value;
  
    // save frequency domain mode and data mode
    m_fft_type = st.Mode;
    m_data_mode = st.DataMode;
}

void UTL_HMM_PR_FREQUENCY_DOMAIN_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
    if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog() << "UTL_HMM_PR_FREQUENCY_DOMAIN_READ::Read()" << std::endl;
    HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());

    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false) {
        Xfer_PROPERTY_FLOAT_PM2D::Read(pins, value); // let RF handle it
        return;
    }

    // get pin information
    const unsigned short numPins(pins.GetNumPins());
    const PinML digPins(GlobalInit::get().setupMgr->GetDIGPins());
    const utl_IPinML iDigPins(UTL_GetInternalPinML(digPins));

    // wait for capture to finish
    BoolM1D timeout(digPins.GetNumPins());
    GlobalInit::get().dspPM->GetProperty(UTL_DSP_PR_WAIT, digPins, timeout);
    if (timeout.AnyEqual(true)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
        return;
    }

    // initial parameters
    const unsigned long dataSize(value.GetSize(1));
    const bool powerFFT(cacheMan.FrequencyDomainReadData->m_fft_type != RF_FFT);
    const bool calibrated(cacheMan.FrequencyDomainReadData->m_data_mode == RF_DATA_CALIBRATED);
    if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO)) 
        HMM_DRIVER::GetDebugLog() << "BUFFER=" << dataSize << " CALIBRATED=" << (calibrated ? "T" : "F") << " POWER=" << (powerFFT ? "T" : "F") << std::endl;

    // local storage for waveform (make sure pointer is NULL)
    UTL_DSP_WAVEFORM* waveform[numPins];
    for (unsigned short pinIndex = 0; pinIndex < numPins; pinIndex++)
        waveform[pinIndex] = NULL;

    // loop both rf and dig pins
    double sampleRate[numPins];
    bool ddc[numPins], capt_ddc[numPins], read_ddc[numPins];
    unsigned int samples[numPins];
    unsigned int loops[numPins];
    unsigned int fd_size[numPins];
    bool enableFir[numPins];
    cacheMan.TimeDomainRead->firFilter.Resize(digPins.GetNumPins(), HMM_FILTER_SAMPLES);
    for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = iDigPins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++) {
        int instance(i_pin->GetInstance());
        SITE site(i_pin->GetSite());
        unsigned short pinIndex(i_pin->GetPinIndex());

        // get info for each pin (no sites)
        if (!waveform[pinIndex]) {
            // get waveform
            StringS wave = "__HMM_" + digPins[pinIndex].GetName();
            waveform[pinIndex] = dynamic_cast<UTL_DSP_WAVEFORM*>(GlobalInit::get().waveformMgr->FindWaveform(wave));
            if (!waveform[pinIndex]) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
                return;
            }

            // get data from cache and calculate array sizes
            sampleRate[pinIndex] = cacheMan.SampleRate->GetCache(instance);
            capt_ddc[pinIndex] = cacheMan.DownConversion->GetCache(instance);
            read_ddc[pinIndex] = cacheMan.DownConversionRead->GetCache(instance);
            ddc[pinIndex] = capt_ddc[pinIndex] || read_ddc[pinIndex];
            samples[pinIndex] = cacheMan.Samples->GetCache(instance);
            loops[pinIndex] = cacheMan.Loops->GetCache(instance);
            enableFir[pinIndex] = (calibrated && !cacheMan.FIRFilterCopy->GetCache(instance) && !capt_ddc[pinIndex]);
            bool utp = (cacheMan.AverageMode->GetCache(instance) == RF_AVERAGE_UTP || cacheMan.Averages->GetCache(instance) == 1);
            fd_size[pinIndex] = FFTSize(samples[pinIndex], ddc[pinIndex], powerFFT);
            if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO)) {
                HMM_DRIVER::GetDebugLog() << "INDEX=" << pinIndex << " WAVE=" << (const char*)wave << " RATE=" << sampleRate[pinIndex] 
                                          << " COMPLEX=" << (capt_ddc[pinIndex] ? "T" : "F") << "/" << (read_ddc[pinIndex] ? "T" : "F") 
                                          << " SAMPLES=" << samples[pinIndex] << " LOOPS=" << loops[pinIndex] << " UTP=" << (utp ? "T" : "F") 
                                          << " FFT=" << fd_size[pinIndex] << " FFT=" << (enableFir[pinIndex] ? "T" : "F") << std::endl;
            }

            // utp averaging
            if (utp) {
                // read data from digitizer
                unsigned long td_size = samples[pinIndex] * (ddc[pinIndex] ? 2 : 1);
                unsigned long raw_size = td_size * loops[pinIndex];
                m_td_data.Resize(1, raw_size);
                cacheMan.TimeDomainRead->ReadRaw(digPins[pinIndex], waveform[pinIndex], 0, raw_size, m_td_data, -1, enableFir[pinIndex]);

                if (loops[pinIndex] == 1) { // no loops
                    // apply hann window (if applicable)
                    if (cacheMan.SyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS)
                        ApplyHannWindow(td_size, ddc[pinIndex], m_td_data);

                    // perform fft
                    if (dataSize == fd_size[pinIndex])
                        value.SetValue(pinIndex, FFT(powerFFT, ddc[pinIndex], m_td_data[0]));
                    else if (dataSize > fd_size[pinIndex]) {
                        value[pinIndex].Slice(0, fd_size[pinIndex] - 1) = FFT(powerFFT, ddc[pinIndex], m_td_data[0]);
                        value[pinIndex].Slice(fd_size[pinIndex], dataSize - 1) = cacheMan.InvalidMeasureValue->GetCache(instance);
                    }
                    else {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Data container not large enough to hold FFT", UTL_VOID, NO_SITES, "User size", IntS(dataSize), "Data size", IntS(fd_size[pinIndex]),  __FILE__, __LINE__);
                        return;
                    }
                }
                else { // multiple loops
                    // perform fft (on each slice)
                    for (unsigned int loop = 0 ; loop < loops[pinIndex] ; loop++) {
                        // get time domain slice
                        FloatM1D td_data_m1d = m_td_data[0].Slice(loop * td_size, (loop + 1) * td_size - 1);

                        // apply hann window (if applicable)
                        if (cacheMan.SyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS)
                            ApplyHannWindow(td_size, ddc[pinIndex], td_data_m1d);

                        // perform fft
                        value[pinIndex].Slice(loop * fd_size[pinIndex], (loop + 1) * fd_size[pinIndex] - 1) = FFT(powerFFT, ddc[pinIndex], td_data_m1d);
                    }
                }
            }
            else { // power averaging
                // copy fft to user space
                if (dataSize == fd_size[pinIndex])
                    value.SetValue(pinIndex, m_fd_data_m1d[pinIndex]);
                else if (dataSize > fd_size[pinIndex]) {
                    value[pinIndex].Slice(0, fd_size[pinIndex] - 1) = m_fd_data_m1d[pinIndex];
                    value[pinIndex].Slice(fd_size[pinIndex], dataSize-1) = cacheMan.InvalidMeasureValue->GetCache(instance);
                }
                else {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Data container not large enough to hold FFT", UTL_VOID, NO_SITES, "User size", IntS(dataSize), "Data size", IntS(fd_size[pinIndex]), __FILE__, __LINE__);
                    return;
                }
            }
        }

        // calibration
        if (cacheMan.FrequencyDomainReadData->m_data_mode == RF_DATA_CALIBRATED) {
            // calculate cal factor to be applied to data
            const double calfactor(pow(10.0, (cacheMan.Gain->GetCache(instance) + cacheMan.IFGain->GetCache(instance)) / (powerFFT ? 10.0 : 20.0)) * pow(10.0, cacheMan.MeasureLevelOffset->GetCache(instance) / (powerFFT ? 10.0 : 20.0)));
            if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO)) 
                HMM_DRIVER::GetDebugLog() << " CALFACTOR=" << calfactor << std::endl;

            value[site][pinIndex] /= calfactor;
        }
    }

    // post processing for log versions
    if (cacheMan.FrequencyDomainReadData->m_fft_type == RF_LOG_DBM || cacheMan.FrequencyDomainReadData->m_fft_type == RF_LOG_DBC) {
        value = UTL_MATH::Log(value * 10.0 + 1e-21) * 10.0;
        if (cacheMan.FrequencyDomainReadData->m_fft_type == RF_LOG_DBC) {
            for (short i = 0; i < numPins; ++i) {
                value.SetValue(i, value[i] - UTL_MATH::Max(value[i]));
            }
        }
    }
}

//----------------------------------------------------------------------------------------------------------------------------------
void UTL_HMM_PR_LO_FREQUENCY::GetConstraints(double& mini, double& maxi) const
{
    mini = 500.0e6;
    maxi = 18.0e9;
}

//----------------------------------------------------------------------------------------------------------------------------------
void UTL_HMM_PR_MEASURE_FREQUENCY::GetConstraints(double& mini, double& maxi) const
{
    mini = 10.0e6; // for harmonic extended measures, the fund freq can be much less than 8GHz. Since we can't check (fund * harm) here we set the lower limit very low.
    maxi = 18.0e9;
}

//----------------------------------------------------------------------------------------------------------------------------------
bool UTL_HMM_PR_MEASURE_FREQUENCY::Validate (const utl_IPinML& pins, const FloatM1D& value) const
{
    //perform base class validate to check constraints
    if (!UTL_PROPERTY_FLOAT_PM1D::Validate(pins, value))
        return false;

    if (value.GetDataConfig() == UTL::SV_SCALAR_S)
        return true;
    else {
        //since HMM only supports one measurement frequency, we will check here if all the values in this FloatM1D are the same
        utl_IPinMLIter iPin = pins.Begin();
        utl_IRFloatM1DIter iFreq (value, iPin);
                
        double freqValue = *iFreq;
        iPin++;
                
        for (; !iPin.End(); iPin++) {
            if (*iFreq != freqValue) {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Measure Frequency- HMM only accepts a single value for this property", UTL_VOID, NO_SITES, "Property", this->GetName(), "Frequency", value, __FILE__, __LINE__);
                    return false;
            }
        }
     }
     return true;
}

UTL_HMM_PR_READ_CALFACTORS::UTL_HMM_PR_READ_CALFACTORS( UTL_RF_PR prop_id, UTL_PROPERTY_DESCRIPTION desc, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT_PINML(prop_id, desc, xfrHlpr)
                                                                                                          , m_frequency(0.0)
                                                                                                          , m_noiseFactorType()
                                                                                                          , m_vector2ndPort()
                                                                                                          , m_if_frequencies()
                                                                                                          , m_bandwidths()
                                                                                                          {}

void UTL_HMM_PR_READ_CALFACTORS::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false) {
        Xfer_PROPERTY_STRUCT_PINML::Write(pins, value); // let RF handle it
        return;
    }

    // get reference to struct
    const UTL_RF_READ_CALFACTOR_STRUCT& st = (const UTL_RF_READ_CALFACTOR_STRUCT&) value;

    // save data
    switch (st.Task)
    {
    case UTL_RF_PR_READ_NOISE_CALFACTOR_TASK:
        m_frequency = st.Frequency;
        m_noiseFactorType = st.NoiseCalfactorType;
        break;

    case UTL_RF_PR_READ_1PORTVECTOR_CALFACTOR_TASK:
        m_frequency = st.Frequency;
        break;

    case UTL_RF_PR_READ_2PORTVECTOR_CALFACTOR_TASK:
        m_frequency = st.Frequency;
        m_vector2ndPort = st.Pin2;
        break;

    case UTL_RF_PR_READ_IF_CALFACTOR_TASK:
        m_if_frequencies = st.Frequencies;
        m_bandwidths = st.Bandwidths;
        break;
    default:
        break;
    }
}

double* UTL_HMM_PR_READ_CALFACTORS::ReadIFFrequency(const int instance, const int port, const double frequency, int* num_factors)
{
    HMM_DRIVER &driver(HMM_DRIVER::get());
    HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());

    // debug
    if (driver.IsDebugActive()) driver.GetDebugLog()<<"ReadIFFrequency(port="<<port<<", instance="<<instance<<", frequency="<<frequency<<")"<<std::endl;

    // filter
    double filter_frequency = cacheMan.FilterFrequency->GetCache(instance);
    RF_PORT_FILTER filter = HMM_HARDWARE::GetRcvFilter(filter_frequency);

    // adc
    bool dig_hi_adc = cacheMan.ConverterRate->GetCache(instance) > 250e6;

    // factors
    double* p_factor = NULL;

    p_factor = Get(HMM_HARMONIC_MEASURE_IF_FREQUENCY_DELTA_GAIN, port, filter, dig_hi_adc ? 1 : 0, 0, 0, 0, 0, 0, frequency, false, NULL, false, num_factors);

    return p_factor;
}

FACTOR_TYPE* UTL_HMM_PR_READ_CALFACTORS::Get(const RF_CALIBRATION_COEFFICIENT_TYPE factor, const int key1, const int key2, const int key3, const int key4, const int key5, const int key6, const int key7, const int key8, const double frequency, const bool interpolate, FACTOR_TYPE* offset, const bool error, int* num_factors)
{

    HMM_HARDWARE &hw(HMM_HARDWARE::get());
    // get calfactor from cal object
	FACTOR_TYPE* factors(NULL);
    
    if (factor < HMM_COEFFICIENTS_BASE + HMM_CALIBRATION_COEFFICIENT_NUM)
	{
        factors = hw.getCalObject()->Get(factor, key1, key2, key3, key4, key5, key6, key7, key8, frequency, interpolate, offset, num_factors);
	}

	// check if valid
	if (!factors && error && !using_sim)
	{
		char key[100]; 
		sprintf(key,"%d:%d:%d:%d:%d:%d:%d:%d", key1, key2, key3, key4, key5, key6, key7, key8);
		switch(factor)
		{
		case HMM_FUNDAMENTAL_MEASURE_RF_PATH_GAIN:
    		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure HMM Fundamental RF path gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1),
											"Frequency", FloatS(frequency), __FILE__, __LINE__);
			break;

		case HMM_HARMONIC_MEASURE_RF_PATH_GAIN:
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure HMM Harmonic RF path gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1),
											"Frequency", FloatS(frequency), __FILE__, __LINE__);
			break;

		case HMM_HARMONIC_MEASURE_IF_PATH_DELTA_GAIN:
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure HMM Harmonic IF path delta gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "IFDSACode", IntS(key2), 
                                            "IFFilterCode", IntS(key3), __FILE__, __LINE__);
			break;

		case HMM_HARMONIC_MEASURE_IF_FREQUENCY_DELTA_GAIN:
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure HMM Harmonic IF frequency response delta gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), 
											"IFFilterCode", IntS(key2), "IFFrequency", FloatS(frequency), __FILE__, __LINE__);
			break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid measure type calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), 
											"IFFilterCode", IntS(key2), "IFFrequency", FloatS(frequency), __FILE__, __LINE__);
            break;
		}
	}

	// return factor (or NULL if not found)
	return factors;
}

void UTL_HMM_PR_MEASURE_READ::Read(const utl_IPinML& pins, FloatM1D& value)
{
    if (HMM_DRIVER::IsDebugActive()) 
        HMM_DRIVER::GetDebugLog() << "UTL_HMM_PR_MEASURE_READ::Read()" << std::endl;

    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false) {
        // let RF handle it
        Xfer_PROPERTY_FLOAT_PM1D::Read(pins, value);
        return;
    }

    HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());

    // get digitizer pins
    const unsigned short numPins(pins.GetNumPins());
    const PinML digPins(GlobalInit::get().setupMgr->GetDIGPins());
    utl_IPinML iDigPins = UTL_GetInternalPinML(digPins);

    // wait for capture to finish
    BoolM1D timeout(digPins.GetNumPins());
    GlobalInit::get().dspPM->GetProperty(UTL_DSP_PR_WAIT, digPins, timeout);
    if (timeout.AnyEqual(true)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture timed out", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
        return;
    }

    // storage for pin based data
    UTL_DSP_WAVEFORM* waveform[numPins];
    for (unsigned short pinIndex = 0; pinIndex < numPins; pinIndex++)
        waveform[pinIndex] = NULL;
    double sampleRate[numPins];
    unsigned long samples[numPins], bin[numPins];
    bool utp[numPins], capt_ddc[numPins], read_ddc[numPins];

    utl_IPinMLIter iPin, iDigPin;
    utl_IRWFloatM1DIter iValue(value, iPin);
    for (iPin = pins.Begin(), iDigPin = iDigPins.Begin(); !iPin.End(); iPin++, iDigPin++) {
        // get pin info
        int instance(iPin->GetInstance());
        SITE site(iPin->GetSite());
        int pinIndex(iPin->GetPinIndex());

        // process waveform
        if (!waveform[pinIndex]) {
            // get waveform
            StringS wave = "__HMM_" + digPins[pinIndex].GetName();
            waveform[pinIndex] = dynamic_cast<UTL_DSP_WAVEFORM*>(GlobalInit::get().waveformMgr->FindWaveform(wave));
            if (!waveform[pinIndex]) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
                return;
            }

            // get data from cache
            unsigned short read_dec = cacheMan.DecimationRatioRead->GetCache(instance);
            capt_ddc[pinIndex] = cacheMan.DownConversion->GetCache(instance);
            read_ddc[pinIndex] = cacheMan.DownConversionRead->GetCache(instance);
            samples[pinIndex] = cacheMan.Samples->GetCache(instance);
            sampleRate[pinIndex] = cacheMan.SampleRate->GetCache(instance);
            utp[pinIndex] = (cacheMan.AverageMode->GetCache(instance) == RF_AVERAGE_UTP || cacheMan.Averages->GetCache(instance) == 1);
            bin[pinIndex] = cacheMan.Bin->GetCache(instance);
            if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO))
                HMM_DRIVER::GetDebugLog() << "DIGITIZER: SAMPLES=" << samples[pinIndex] << " RATE=" << sampleRate[pinIndex] << " UTP=" << utp[pinIndex] << " BIN=" << bin[pinIndex] << " DDC=" << (capt_ddc[pinIndex] ? 'T' : 'F') << "/" << (read_ddc[pinIndex] ? 'T' : 'F') << " DEC=" << read_dec << std::endl; 

            // utp averaging
            if (utp[pinIndex]) {
                // read raw data
                unsigned int raw_size = samples[pinIndex] * (capt_ddc[pinIndex] || read_ddc[pinIndex]? 2 : 1);
                m_td_data.Resize(1, raw_size);
                cacheMan.TimeDomainRead->ReadRaw(digPins[pinIndex], waveform[pinIndex], 0, raw_size, m_td_data);
            }
        }

        // utp averaging power calculation
        double power(0.0); // in dBm
        if (utp[pinIndex]) {
            // get native pointer to time domain data
            double* p_td = S1DRef(m_td_data[site][0]);

            // calculate power
            double real(0.0), imag(0.0);
            if (capt_ddc[pinIndex] || read_ddc[pinIndex])
                ComplexAverage(samples[pinIndex], p_td, real, imag);
            else
                DFT(samples[pinIndex], p_td, cacheMan.LOOffset->GetCache(instance), sampleRate[pinIndex], real, imag);
            power = (real * real + imag * imag);
        }
        else // power averaging
            power = cacheMan.FrequencyDomainRead->m_fd_data_m1d[pinIndex][site][bin[pinIndex]];

        // convert to dBm
        power = 10.0 * log10(power * 10.0 + 1e-21);

        // get calibration factors
        const double rf_gain(cacheMan.Gain->GetCache(instance));
        const double if_gain(cacheMan.IFGain->GetCache(instance));
        const double if_response((GlobalInit::get().setupMgr->UseDigitizer() && cacheMan.FIRFilterCopy->GetCache(instance) ? 0.0 : cacheMan.IFResponse->GetCache(instance)));
        const double level_offset(cacheMan.MeasureLevelOffset->GetCache(instance));
        double user_offset(0.0);
        RFUserCal* user_cal = cacheMan.SetUserCal->getUserCal();
        if (user_cal) {
            FloatS1D s21 = user_cal->GetRIPair(site, pinIndex, cacheMan.MeasureFrequency->GetCache(instance), RF_S21);
            user_offset = 10.0 * log10(s21[0] * s21[0] + s21[1] * s21[1]);
        }

        // apply calibration factors
        *iValue = power - (rf_gain + if_gain + if_response + level_offset + user_offset);
        if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO)) {
            HMM_DRIVER::GetDebugLog() << "CALFACTORS: RF=" << rf_gain << " IF=" << if_gain << " IFF=" << if_response << " LEVEL OFFSET=" << level_offset << " USER OFFSET=" << user_offset << std::endl; 
            HMM_DRIVER::GetDebugLog() << "POWER: RAW=" << power << " CAL=" << *iValue << std::endl;
        }
    }
}

bool UTL_HMM_PR_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false)
        return XferPinBaseType::Validate(pins, value);

    // get reference to struct
    const UTL_RF_MEASURE_STRUCT& st = (const UTL_RF_MEASURE_STRUCT&) value;
    HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());
    const int numPins(pins.GetNumPins());

    // validate task
    if (st.Task != UTL_RF_MEASURE_SETUP_TASK && st.Task != UTL_RF_HARMONICS_MEASURE_SETUP_TASK) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
        return false;
    }

    // validate mode
    if (!(cacheMan.MeasureMode->Validate(pins, RFMeasureModeM1D(numPins, RFMeasureModeM(st.Mode)))))
        return false;

    // validate level
    if (!(cacheMan.MeasureLevel->Validate(pins, st.Level)))
        return false;

    // validate frequency
    if (!(cacheMan.MeasureFrequency->Validate(pins, st.Frequency)))
        return false;

    // validate resolution bandwidth
    if (!(cacheMan.ResolutionBandwidth->Validate(pins, st.ResolutionBandwidth)))
        return false;

    // validate averages
    if (!(cacheMan.Averages->Validate(pins, UnsignedM1D(numPins, UnsignedM(st.Averages)))))
        return false;

    // validate average mode
    if (!(cacheMan.AverageMode->Validate(pins, RFAverageModeM1D(numPins, RFAverageModeM(st.AverageMode)))))
        return false;

    // validate harmonic against measure mode
    if (st.Mode != RF_REFLECTED && st.Harmonic > 1) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Harmonic measurements only valid with RF_REFLECTED measure mode", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
        return false;
    }

    //validate measurement freq vs setup type
    if ((st.Harmonic * st.Frequency) > 18e9) { // no configs handle measures over 18GHz
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF.SetMeasureHarmonic: RF measurements over 18GHz are not supported with setup RF_MEASURE_EXTENDED", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
        return false;
    }
    
    if ((st.Harmonic * st.Frequency) < 8e9) { // Extended measures are not valid < 8GHz
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF.SetMeasureHarmonic: RF measurements under 8GHz are not supported with setup RF_MEASURE_EXTENDED", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
        return false;
    }

    // otherwise return valid
    return true;
}

void UTL_HMM_PR_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
    if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog() << "UTL_HMM_PR_MEASURE_SETUP::Write()" << std::endl;

    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false) {
        Xfer_PROPERTY_STRUCT_PINML::Write(pins, value); // let RF handle it
        return;
    }

    // get reference to struct
    const UTL_RF_MEASURE_STRUCT& st =(const UTL_RF_MEASURE_STRUCT&) value;
    HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());

    // save resolution bandwidth and frequency (scalar values)
    const double band(st.ResolutionBandwidth.GetScalarValue());
    
    // get measure setup based on resolution bandwidth
    const HMM_MEASURE_DATA measData(GetMeasureData(band));

    // get number of pins
    const unsigned short numPins(pins.GetNumPins());

    // setup digitizer (if not log amp measure)
    if (GlobalInit::get().setupMgr->UseDigitizer()) {
        UTL_RF_DIG_MEASURE_TASK_ENUM task = (band == 0.0 ? UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK : UTL_RF_DIG_MEASURE_TASK);
        cacheMan.DigMeasureSetup->Write(pins, UTL_RF_DIG_MEASURE_STRUCT(task, measData.samples, measData.sampleRate, UTL_VOID, DSP_FILTER_LOW_PASS, 1e9, st.Averages, st.AverageMode, UTL_VOID, 1, false, measData.ifFrequency, RF_IF_FREQUENCY, 0.0, false, false, true, DSP_CONVERTER_AUTO));
    }

    // setup measure
    cacheMan.UserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT (st.Task, st.Mode, st.Level, st.Frequency, UnsignedM1D(numPins, UnsignedM(st.Harmonic)), FloatM1D(numPins, measData.ifFrequency), RF_FILTER_BAND_PASS, FloatM1D(numPins, 1e6), FloatM1D(numPins, 7e6), UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, st.SyncMode, RF_IF_PATH_AUTO, RF_RCV_PATH_UNKNOWN, true));
}

void UTL_HMM_PR_SET_USERCAL::Write (const UTL_GENERIC_STRUCT& value) 
{
    if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog() << "UTL_HMM_PR_SET_USERCAL::Write()" << std::endl;
    //converts the given generic struct value into the USERCAL_STRUCT, then extracts the RFUserCal data
    userCal = ((const UTL_RF_SET_USERCAL_STRUCT&)value).data;
    return;
}

// RF.ReadPowerUser()
void UTL_HMM_PR_USER_MEASURE_READ_DATA::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
    if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog() << "UTL_HMM_PR_USER_MEASURE_READ_DATA::Write()" << std::endl;
    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false) {
        Xfer_PROPERTY_STRUCT_PINML::Write(pins, value); // let RF handle it
        return;
    }

    // get reference to struct
    const UTL_RF_USER_MEASURE_READ_STRUCT& st = (const UTL_RF_USER_MEASURE_READ_STRUCT&) value;

    // save frequencies and bandwidths
    m_bandwidths = st.Bandwidths;
    m_frequencies = st.Frequencies;
}

// RF.ReadPowerUser()
void UTL_HMM_PR_USER_MEASURE_READ::Read (const utl_IPinML& pins, FloatM2D& value) 
{
    if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog() << "UTL_HMM_PR_USER_MEASURE_READ::Read()" << std::endl;
    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false) {
        Xfer_PROPERTY_FLOAT_PM2D::Read(pins, value); // let RF handle it
        return;
    }
    HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());
    const unsigned short numPins(pins.GetNumPins());

    // get internal digitizer pins
    PinML digPins(GlobalInit::get().setupMgr->GetDIGPins());
    utl_IPinML iDigPins(UTL_GetInternalPinML(digPins));

    // wait for capture to finish
    BoolM1D timeout(digPins.GetNumPins());
    GlobalInit::get().dspPM->GetProperty(UTL_DSP_PR_WAIT, digPins, timeout);
    if (timeout.AnyEqual(true)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
        return;
    }

    // temporary storage
    UTL_DSP_WAVEFORM* waveform[numPins];
    for (unsigned short pinIndex = 0 ; pinIndex < numPins ; pinIndex++)
        waveform[pinIndex] = NULL;
    double sampleRate[numPins];
    bool ddc[numPins], capt_ddc[numPins], read_ddc[numPins];
    unsigned int samples[numPins];
    double dig_lo_frequency[numPins];

    // resize FIR filter internal storage
    cacheMan.TimeDomainRead->firFilter.Resize(digPins.GetNumPins(), HMM_FILTER_SAMPLES);

    // loop both rf and dig pins
    for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = iDigPins.Begin() ; !i_pin.End(); i_pin++, i_dig_pin++) {
        const int instance(i_pin->GetInstance());
        const SITE site(i_pin->GetSite());
        const unsigned short pinIndex(i_pin->GetPinIndex());

        // get info for each pin (no sites)
        if (!waveform[pinIndex]) {
            // get waveform
            StringS wave = "__HMM_" + digPins[pinIndex].GetName();
            waveform[pinIndex] = dynamic_cast<UTL_DSP_WAVEFORM*>(GlobalInit::get().waveformMgr->FindWaveform(wave));
            if (!waveform[pinIndex]) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
                return;
            }

            // get data from cache
            sampleRate[pinIndex] = cacheMan.SampleRate->GetCache(instance);
            ddc[pinIndex] = cacheMan.DownConversion->GetCache(instance);
            samples[pinIndex] = cacheMan.Samples->GetCache(instance);
            bool utp = (cacheMan.AverageMode->GetCache(instance) == RF_AVERAGE_UTP || cacheMan.Averages->GetCache(instance) == 1);
            dig_lo_frequency[pinIndex] = cacheMan.DigLOFrequency->GetCache(instance);
            capt_ddc[pinIndex] = cacheMan.DownConversion->GetCache(instance);
            read_ddc[pinIndex] = cacheMan.DownConversionRead->GetCache(instance);
            ddc[pinIndex] = capt_ddc[pinIndex] || read_ddc[pinIndex];
            unsigned int fd_size  = FFTSize(samples[pinIndex], ddc[pinIndex], true);
            if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO)) 
                HMM_DRIVER::GetDebugLog() << "INDEX=" << pinIndex << " WAVE=" << (const char*)wave << " RATE=" << sampleRate[pinIndex] 
                                          << " COMPLEX=" << capt_ddc[pinIndex] << "/" << read_ddc[pinIndex] << " SAMPLES=" << samples[pinIndex] 
                                          << "d UTP=" << (utp ? "T" : "F") << " FFT=" << fd_size << std::endl; 

            // if utp averaging
            if (utp) {
                // check if FIR filter should be enabled
                bool enable_fir = !cacheMan.FIRFilterCopy->GetCache(instance) && !capt_ddc[pinIndex] && !(cacheMan.NominalCalFactor->GetCache() & RF_NOMINAL_CAL_FACTOR_ALL_MSR);

                // read data from digitizer 
                unsigned long raw_size = samples[pinIndex] * (ddc[pinIndex] ? 2 : 1);
                m_td_data.Resize(1, raw_size);
                cacheMan.TimeDomainRead->ReadRaw(digPins[pinIndex], waveform[pinIndex], 0, raw_size, m_td_data, -1, enable_fir);

                //s2p user cal factors
                double userCal = 1.0; 
                RFUserCal* uCal = cacheMan.SetUserCal->getUserCal();
                if (uCal) {
                    double frequency = cacheMan.MeasureFrequency->GetCache(instance);
                    double s21real = uCal->GetReal(site, pinIndex, frequency, RF_S21);
                    double s21imag = uCal->GetImaginary(site, pinIndex, frequency, RF_S21);
    
                    userCal = s21real * s21real + s21imag * s21imag;

                    //we gonna multiply this factor into the total offset
                    //if we can't retrieve the ucal factors and userCal =0, make it 1
                    // Factor * 1 = Factor (therefore unchanged)
                    if (userCal == 0) {
                        userCal = 1.0;
                    }
                }

                // apply hann window (if applicable)
                if (cacheMan.SyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS)
                    ApplyHannWindow(raw_size, ddc[pinIndex], m_td_data);

                // perform a power fft (using internal storage)
                cacheMan.FrequencyDomainRead->m_fd_data_m1d[pinIndex].Resize(fd_size);
                cacheMan.FrequencyDomainRead->m_fd_data_m1d[pinIndex] = FFT(true, ddc[pinIndex], m_td_data[0]);
            }
        }

        // calculate cal factor to be applied to data
        double calfactor = pow(10.0, (cacheMan.Gain->GetCache(instance) + cacheMan.IFGain->GetCache(instance)) / 10.0) * pow(10.0, cacheMan.MeasureLevelOffset->GetCache(instance) / 10.0);

        // get native pointer to frequency domain data
        double* p_fd = S1DRef(cacheMan.FrequencyDomainRead->m_fd_data_m1d[pinIndex][site]);

        // loop user frequencies
        for (unsigned int index = 0 ; index < cacheMan.UserMeasureReadData->m_frequencies.GetSize() ; index++) {
            // get frequency and bandwidth
            double frequency = cacheMan.UserMeasureReadData->m_frequencies[index];
            double bandwidth = (cacheMan.UserMeasureReadData->m_bandwidths == UTL_VOID ? 0.0 : cacheMan.UserMeasureReadData->m_bandwidths[index]);

            // calculate bin start and stop
            signed int binStart = BinData(samples[pinIndex], sampleRate[pinIndex], frequency - bandwidth / 2.0, dig_lo_frequency[pinIndex]);
            signed int binStop = BinData(samples[pinIndex], sampleRate[pinIndex], frequency + bandwidth / 2.0, dig_lo_frequency[pinIndex]);

            // apply calfactors over bandwidth
            double power = 0.0;
            for (signed int bin = binStart; bin <= binStop; ++bin) {
                power += p_fd[bin] / calfactor;
                if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO)) 
                    HMM_DRIVER::GetDebugLog() << "BIN=" << bin << " RAW=" << p_fd[bin] << " CAL=" << power << std::endl;
            }

            // convert to dBm adding to result array
            value[site][pinIndex][index] = 10.0 * log10(power * 10.0 + 1e-21);
            if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO)) 
                HMM_DRIVER::GetDebugLog() << "FREQ=" << frequency << " CAL=" << value[site][pinIndex][index] << std::endl;
        }
    }
}

bool UTL_HMM_PR_ENVELOPE_POWER::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    return true;
}

// RF.SetMeasureEnvelopePower()
void UTL_HMM_PR_ENVELOPE_POWER::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
    if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog() << "UTL_HMM_PR_ENVELOPE_POWER::Write()";
    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false) {
        Xfer_PROPERTY_STRUCT_PINML::Write(pins, value); // let RF handle it
        return;
    }

    // get reference to struct
    const UTL_RF_ENVELOPE_POWER_STRUCT& st =(const UTL_RF_ENVELOPE_POWER_STRUCT&) value;

    PinML digPins = GlobalInit::get().setupMgr->GetDIGPins();
    const unsigned short numPins = digPins.GetNumPins();

    // send to digitizer
    GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_WINDOW, digPins, st.Window);
    GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_HOLD, digPins, st.Hold);
    GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_RATIO, digPins, st.Ratio);
    GlobalInit::get().dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET, digPins, BoolM1D(numPins, true));
    if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO)) 
        HMM_DRIVER::GetDebugLog() << "UTL_HMM_PR_ENVELOPE_POWER::Write()  WINDOW:" << st.Window << " HOLD:" << st.Hold << " RATIO:" << st.Ratio << std::endl;
}

// RF.ReadEnvelopePower()
void UTL_HMM_PR_ENVELOPE_POWER_READ::Read(const utl_IPinML& pins, FloatM1D& value)
{
    if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog() << "UTL_HMM_PR_ENVELOPE_POWER_READ::Read()" << std::endl;
    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false) {
        Xfer_PROPERTY_FLOAT_PM1D::Read(pins, value); // let RF handle it
        return;
    }
    HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());

    // get digitizer pins from setup manager and internal version
    unsigned short num_pins = pins.GetNumPins();
    PinML dig_pins = GlobalInit::get().setupMgr->GetDIGPins();
    utl_IPinML dig_pins_int = UTL_GetInternalPinML(dig_pins);

    // wait for capture to finish
    BoolM1D timeout(dig_pins.GetNumPins());
    GlobalInit::get().dspPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
    if (timeout.AnyEqual(true)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
        return;
    }

    // read accumulated power
    FloatM1D power(num_pins), power_sim(num_pins);
    GlobalInit::get().dspPM->ReadProperty(UTL_DSP_PR_ENVELOPE_POWER, dig_pins, power, power_sim);

    // loop pins
    utl_IPinMLIter i_pin, i_dig_pin;
    utl_IRWFloatM1DIter i_value(value, i_pin);
    for (i_pin = pins.Begin(), i_dig_pin = dig_pins_int.Begin(); !i_pin.End(); i_pin++, i_dig_pin++) {
        const int instance(i_pin->GetInstance());
        const SITE site(i_pin->GetSite());
        const int pin_index(i_pin->GetPinIndex());

        // convert to dBm
        double power_raw = 10.0 * log10(power[site][pin_index] * 20.0 + 1e-21);

        //get s2p cal values
        double uCalOffset = 0.0;
        RFUserCal* uCal = cacheMan.SetUserCal->getUserCal();
        if (uCal) {
            FloatS1D s21Pair = uCal->GetRIPair(site, pin_index, cacheMan.MeasureFrequency->GetCache(instance), RF_S21);
            uCalOffset = 10.0 * log10(s21Pair[0] * s21Pair[0] + s21Pair[1] * s21Pair[1]);
        }

        // apply calfactors
        double if_response = (cacheMan.FIRFilterCopy->GetCache(instance) ? 0.0 : cacheMan.IFResponse->GetCache(instance));
        double power_cal = power_raw - (cacheMan.Gain->GetCache(instance) + cacheMan.IFGain->GetCache(instance) + if_response + cacheMan.MeasureLevelOffset->GetCache(instance) + uCalOffset);
        *i_value = power_cal;
        if (HMM_DRIVER::IsDebugActive(RF_DEBUG_INFO)) 
            HMM_DRIVER::GetDebugLog() << "  POWER: RAW=" << power_raw << " CAL=" << power_cal << std::endl;
    }
}

// RF.SetMeasureLOFrequency()
bool UTL_HMM_PR_MEASURE_LO_FREQUENCY::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    // get reference to struct
    const UTL_RF_MEASURE_LO_FREQUENCY_STRUCT &st = (const UTL_RF_MEASURE_LO_FREQUENCY_STRUCT &) value;
    HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());

    // No transfer in Validate because the underlying drivers are registered without validate (we validate everything localy)

    // validate task
    if (st.Task != UTL_RF_MEASURE_LO_FREQUENCY_TASK ) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
        return false;
    }

    // Verify frequency is scalar
    if (st.Frequency.GetDataConfig() != SV_SCALAR_S) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF.SetMeasureLOFrequency: Non scalar frequency detected. Frequency parameter must be scalar.", UTL_VOID, NO_SITES, "Frequency", st.Frequency, __FILE__, __LINE__);
        return false;
    }

    // Verify offset is scalar
    if (st.Offset.GetDataConfig() != SV_SCALAR_S) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF.SetMeasureLOFrequency: Non scalar offset detected. Offset parameter must be scalar.", UTL_VOID, NO_SITES, "Offset", st.Offset, __FILE__, __LINE__);
        return false;
    }

    if (!(cacheMan.LOFrequency->Validate(pins, st.Frequency)))
        return false;
    
    if (!(cacheMan.LOOffset->Validate(pins, st.Offset)))
        return false;

    return true;
}

void UTL_HMM_PR_MEASURE_LO_FREQUENCY::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false) {
        Xfer_PROPERTY_STRUCT_PINML::Write(pins, value); // let RF handle it
        return;
    }
    // get reference to struct
    const UTL_RF_MEASURE_LO_FREQUENCY_STRUCT& st =(const UTL_RF_MEASURE_LO_FREQUENCY_STRUCT&) value;
    HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());
    const FloatS freqScalar(st.Frequency.GetScalarValue()), offsetScalar(st.Offset.GetScalarValue());

    HMM_LO_DATA lo_data;
    lo_data = HMM_HARDWARE::get().getLoGenerator()->SetupLOGenerator(offsetScalar, freqScalar);

    utl_IPinMLIter i_pin;
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++) {
        const int instance(i_pin->GetInstance());
        cacheMan.IFFrequency->SetCache(instance, lo_data.if_frequency);
        cacheMan.LOFrequency->SetCache(instance, lo_data.frequency);
        cacheMan.LOOffset->SetCache(instance, lo_data.offset);
    }
}

void UTL_HMM_PR_READ_IF_CALFACTORS::Read(const utl_IPinML& pins, FloatM1D& results)
{
    if (HMM_DRIVER::IsDebugActive()) 
        HMM_DRIVER::GetDebugLog() << "UTL_HMM_PR_READ_IF_CALFACTORS::Read()" << std::endl;

    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false) {
        // let RF handle it
        Xfer_PROPERTY_FLOAT_PM1D::Read(pins, results);
        return;
    }

    HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());
    
    // get pins
    PinML dig_pins = GlobalInit::get().setupMgr->GetDIGPins();
    utl_IPinML i_dig_pins(UTL_GetInternalPinML(dig_pins));

    // check array size
    unsigned int elements = 0;
    elements = (cacheMan.ReadCalFactors->m_if_frequencies == UTL_VOID ? 76 : cacheMan.ReadCalFactors->m_if_frequencies.GetSize(1));

    if (results.GetSize() < elements)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Data container not large enough.", UTL_VOID, NO_SITES, "Property", this->GetName(), "Actual", IntS(results.GetSize()), "Required", IntS(elements), 
                                                                        __FILE__,  __LINE__);
        return;
    }

    // loop pins
    utl_IPinMLIter i_pin, i_dig_pin;
    for (i_pin = pins.Begin(), i_dig_pin = i_dig_pins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
    {
        // get pin data
        SITE site = (*i_pin).GetSite();
        RF_PORT port = (RF_PORT)(HMM_HARDWARE::hmmPinToCalPort(*i_pin)); // HMM uses RF32 cal to maintain compatibility with U4.4/U1709
        int		instance = (*i_pin).GetInstance();
        int dig = HMM_HARDWARE_DEFINES::instanceToHwModChan(instance);

        // get filter data
        double filter_frequency(cacheMan.FilterFrequency->GetCache(instance));
        RF_PORT_FILTER filter(HMM_HARDWARE::GetRcvFilter(filter_frequency));
        bool dig_hi_adc(cacheMan.ConverterRate->GetCache(instance) > 250e6);

        // get full list of calfactors
        double* factors = 0;
        factors = cacheMan.ReadCalFactors->Get(HMM_HARMONIC_MEASURE_IF_FREQUENCY_DELTA_GAIN, port, filter, dig_hi_adc ? 1 : 0, 0, 0, 0, 0, 0, -1.0);
        if (!factors)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to obtain IF calibration factors", UTL_VOID, NO_SITES, "Property", this->GetName(), "Port", IntS(port), "Digitizer", IntS(dig), __FILE__,  
                                                                            __LINE__);
            return;
        }

        // full list
        if (cacheMan.ReadCalFactors->m_if_frequencies == UTL_VOID)
        {
            for (int i = 0 ; i < elements ; i++)
            {
                results[site][i*2] = -factors[i*2];	    //freq
                results[site][i*2+1] = factors[i*2+1];	    //cf
            }
        }

        // frequency based
        else
        {
            // loop frequencies
            for (short f = 0 ; f < elements ; f++)
            {
                 // frequency based
                if (cacheMan.ReadCalFactors->m_bandwidths[site][f] == 0.0)
                {
                    double* factor;
                    factor = cacheMan.ReadCalFactors->Get(HMM_HARMONIC_MEASURE_IF_FREQUENCY_DELTA_GAIN, port, filter, dig_hi_adc ? 1 : 0, 0, 0, 0, 0, 0, fabs(cacheMan.ReadCalFactors->m_if_frequencies[site][f]));
                    if (!factor)
                    {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to obtain IF calibration factor", UTL_VOID, NO_SITES, "Frequency", FloatS(cacheMan.ReadCalFactors->m_if_frequencies[site][f]), 
                                                                                        "Port", IntS(port), "Digitizer", IntS(dig), __FILE__,	__LINE__);
                        return;
                    }
                    results[site][f] = -factor[0];
                }

                // frequency/bandwidth based
                else
                {
                    for (short f = 0 ; f < elements ; f++)
                    {
                        double half_band = cacheMan.ReadCalFactors->m_bandwidths[site][f] / 2.0;
                        double f1 = fabs(cacheMan.ReadCalFactors->m_if_frequencies[site][f]) - half_band;
                        double f2 = fabs(cacheMan.ReadCalFactors->m_if_frequencies[site][f]) + half_band;
                        unsigned short i_f1, i_f2;
                        for (i_f1 = 0 ; i_f1 < 384 ; i_f1 += 3)
                            if (f1 < factors[i_f1])
                                break;
                        if (fabs(f1-factors[i_f1-3]) < fabs(f1-factors[i_f1]))
                                i_f1-=3;
                        for (i_f2 = i_f1 ; i_f2 < 384 ; i_f2 += 3)
                            if (f2 < factors[i_f2])
                                break;
                        if (fabs(f2-factors[i_f2-3]) < fabs(f2-factors[i_f2]))
                            i_f2-=3;
                        results[site][f] = 0.0;
                        for (short i = i_f1 ; i <= i_f2  ; i+=3)
                            results[site][f] += pow(10, -factors[i+1] / 10);
                        results[site][f] = 10.0 * log10(results[site][f] / ((i_f2 - i_f1) / 3 + 1) + 1e-21);
                    }
                }
            }
        }
    } 
}


void UTL_HMM_PR_TERMINATION::Write(const utl_IPinML& pins, const int& value)
{
    if (GlobalInit::get().setupMgr->IsMeasureExtended() == false) {
        Xfer_PROPERTY_INT_PINML::Write(pins, value);
        return;
    }

    // debug
    if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog() << __FUNCTION__ << std::endl;

    // turn on SBC Clock
    HMM_HARDWARE &hardware(HMM_HARDWARE::get());
    hardware.EnableSBCClock();
    // loop pins
    utl_IPinMLIter i_pin;
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        // get pin info
        const int instance(i_pin->GetInstance());
        RF_PORT modId((RF_PORT)HMM_HARDWARE_DEFINES::instanceToHwModIdx(instance));

        // reset port
        hardware.getHmm()->getPortModule(modId)->ResetPort();
    }

    // turn off SBC Clock
    hardware.DisableSBCClock();

    // hardware dump
    if (HMM_DRIVER::IsDebugActive())
    {
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        hardware.dump(hwc, HMM_DRIVER::GetDebugLog());
    }

}

void UTL_HMM_PR_OVERLAY_CONTROL::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    Xfer_PROPERTY_STRUCT_PINML::Write(pins, value); // currently always transfer
    UTL_RF_OVERLAY_CONTROL_STRUCT &overlayStruct((UTL_RF_OVERLAY_CONTROL_STRUCT &)value);

    if ((overlayStruct.Task == UTL_RF_OVERLAY_CAL_CHECK_TASK) && (overlayStruct.TaskFlag == true)) // TaskFlags == true means inlude us in cal validation check
    {
        // figure out if we have up to date cal for each pin passed in
        utl_IPinMLIter iPin;
        int hmmSlot(-1);
        bool slotIsValid(false);
        utl_IRWBoolM1DIter iValue(overlayStruct.CalIsValid, iPin);
        for (iPin = pins.Begin(); !iPin.End(); ++iPin)
        {
            if (iPin->GetBoardSlot() != hmmSlot)
            {
                hmmSlot = iPin->GetBoardSlot();
                Core::InstrCal *hmmCal(Core::InstrCal::findCalTable(hmmSlot));
                slotIsValid = (hmmCal != 0) ? hmmCal->isValid() : false;
            }

            *(iValue) &= slotIsValid;
        }
    }
}
