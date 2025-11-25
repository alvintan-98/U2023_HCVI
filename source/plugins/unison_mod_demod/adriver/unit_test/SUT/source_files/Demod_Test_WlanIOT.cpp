#include "Demod_Test_WlanIOT.h"
#include "../../../user_api/WlanIotDsp.h"
#include "../../../user_api/FftwImpl.h"
#include "../../../user_api/WlanIotFrameParams.h"
#include "UTL_ModDemod.h"

const double timeoutWlanTxCalc = (IsLongRunEnvBuild() ? (1000) : 10); //seconds

class WlanTestSignalInfo
{
    public: 
        WlanTestSignalInfo(std::string waveName, std::string filePathName, 
                            double sampleRate, DOT11_FORMAT frameBwType, DOT11_GUARD guard,
                            DOT11_MAPPING mappingType, bool pilotAmpTrack, bool pilotPhaseTrack,
                            bool pilotTimingTrack, bool pulseSearch, bool cfoCorrection,
                            FileDataFormat format, double targetEvm,  
                            DOT11AX_CYCLIC_PREFIX_INTERVAL cpSize=CP_1_16TH,  DOT11AX_HE_LTF_LENGTH ltfLength=HE_LTF_4X, bool equalizerSmoothing=false, size_t equalizerSmoothingWindowSize=0)
                            {
                                m_WaveName = waveName;
                                m_FilePath = filePathName;
                                m_SampleRate = sampleRate;
                                m_FrameBwType = frameBwType;
                                m_Guard = guard;
                                m_Mapping = mappingType;
                                m_pilotAmpTrack = pilotAmpTrack;
                                m_pilotPhaseTrack = pilotPhaseTrack;
                                m_pilotTimingTrack = pilotTimingTrack;
                                m_pulseSearch = pulseSearch;
                                m_cfoCorrection = cfoCorrection;
                                m_dataFormat = format;
                                m_targetEvm = targetEvm;
                                m_cpSize = cpSize;
                                m_ltfLength = ltfLength;
                                m_equalizerSmoothing = equalizerSmoothing;
                                m_equalizerSmoothingWindowSize = equalizerSmoothingWindowSize;
                            };
        WlanTestSignalInfo() = delete;
        virtual ~WlanTestSignalInfo(){};
        
        std::string GetName(){return(m_WaveName);};

        Dot11Settings* GetParamPtr()
        {
            Dot11Settings* pp = Dot11Settings::prepareSettingsWlanIot(m_FrameBwType); 
            pp->setAmplitudeTracking(m_pilotAmpTrack);
            pp->setPhaseTracking(m_pilotPhaseTrack);
            pp->setTimingTracking(m_pilotTimingTrack);
            pp->setFrequencyCorrection(m_cfoCorrection);
            pp->setPulseSearch(m_pulseSearch);
            pp->setGuardType(m_Guard);
            pp->setDataMapping(m_Mapping);
            pp->setSampleRate(m_SampleRate);
            pp->setDataEqualizer(false);
            pp->setSpectralInversion(false);
            pp->setCpSize(m_cpSize);
            pp->setLtfLength(m_ltfLength);
            pp->enableEqualizerSmoothing(m_equalizerSmoothing);
            pp->setEqualizerSmoothingWindowSize(m_equalizerSmoothingWindowSize);
            return(pp);
        }
        std::vector<std::complex<double> > GetData()
        {
            FloatS1D cplxS;
            VSA.Math.GetFloatArray(StringS(m_FilePath.c_str()), cplxS, m_dataFormat);
            std::vector< std::complex<double> > data(cplxS.GetSize()/2);
            for(auto i = 0;i<data.size();++i)
            {
                data[i] = std::complex<double>(cplxS[i+i], cplxS[i+i + 1]);
            }
            return(data);
        }
        
        double GetExpectedDataEvm()
        {
            return(m_targetEvm);
        }

    private:
        std::string m_WaveName;
        std::string m_FilePath;
        double m_SampleRate;
        DOT11_FORMAT m_FrameBwType;
        DOT11_GUARD m_Guard;
        DOT11_MAPPING m_Mapping;
        bool m_pilotAmpTrack;
        bool m_pilotPhaseTrack;
        bool m_pilotTimingTrack;
        bool m_pulseSearch;
        bool m_cfoCorrection;
        FileDataFormat m_dataFormat;
        double m_targetEvm;
        DOT11AX_CYCLIC_PREFIX_INTERVAL m_cpSize;
        DOT11AX_HE_LTF_LENGTH m_ltfLength;
        bool m_equalizerSmoothing;
        size_t m_equalizerSmoothingWindowSize;
};

void printResults(double evm, double targetEvm, double tolerance, double stopt, TMResultM &localTMResult, const string inputTag)
{
    //In case EVM is expected to be bad, it should be bad because we set the frame type and bandwidth to wrong values on purpose
    //EVM test logic below allows better than expected EVM (ie, EVM lower than expected) to pass the tests
    if(evm > targetEvm + tolerance || std::isnan(evm)) 
    {       
        localTMResult|=TM_FAIL;
        if(std::isnan(evm))
            std::cout<<"    Test FAILS! >>>>>"<< inputTag <<" Measured EVM = NaN ---- Expected EVM = "<<targetEvm<<" [%] | "<<20.0*MATH.Log((targetEvm+1e-20)/100.0)<<" [dB]"<<std::endl;    
        else{
            std::cout<<"    Test FAILS! >>>>>"<< inputTag <<std::endl;
            std::cout<<"            Measured EVM = "<<evm<<" [%] | "<<20.0*MATH.Log((evm+1e-20)/100.0)<<" [dB] ---- Expected EVM = "<<targetEvm<<" [%] | "<<20.0*MATH.Log((targetEvm+1e-20)/100.0)<<" [dB]"<<std::endl;

        }
    }
    // std::cout<<"Measured EVM = "<<evm<<" [%] | "<<20.0*MATH.Log((evm+1e-20)/100.0)<<" [dB] ---- Expected EVM = "<<targetEvm<<" [%] | "<<20.0*MATH.Log((targetEvm+1e-20)/100.0)<<" [dB] --- Exec Time = "<<stopt<<" [secs]"<<std::endl;
}

void BuildTestSignalList( std::vector<WlanTestSignalInfo> &testSignalsList)
{
    testSignalsList.clear();
    
    testSignalsList.push_back(WlanTestSignalInfo("160MHz_AC_SWG_BAD_SUPPLY", 
                                                "./waveforms/rawData/dot11ac_test_swg_300usbad_supply.bin", 
                                                200e6,
                                                VHT_160, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                false, //cfo correction
                                                BigEndianSingle, 
                                                0.266520));   //expected EVM result
                                                  
    testSignalsList.push_back(WlanTestSignalInfo("160MHz_AC_SWG_BAD_SUPPLY No Timing Track", 
                                                "./waveforms/rawData/dot11ac_test_swg_300usbad_supply.bin", 
                                                200e6,
                                                VHT_160, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                false, //timing track
                                                true, //pulse search
                                                false, //cfo correction
                                                BigEndianSingle, 
                                                0.738546));   //expected EVM result

    testSignalsList.push_back(WlanTestSignalInfo("160MHz_AC_SWG_BAD_SUPPLY No Timing Track no pilot phase", 
                                                "./waveforms/rawData/dot11ac_test_swg_300usbad_supply.bin", 
                                                200e6,
                                                VHT_160, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                false, //phase track
                                                false, //timing track
                                                true, //pulse search
                                                false, //cfo correction
                                                BigEndianSingle, 
                                                1.802923));   //expected EVM result
  
    testSignalsList.push_back(WlanTestSignalInfo("AC160_180us_qorvo_ideal", 
                                                "./waveforms/rawData/ac160m9w8_180us_250_v4mp_New11Jan2017_cplxRef_200MHzSampleRate.txt", 
                                                200e6,
                                                VHT_160, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                false, //phase track
                                                false, //timing track
                                                false, //pulse search
                                                false, //cfo correction
                                                Ascii, 
                                                0.000052));   //expected EVM result                                                
                                                  
    testSignalsList.push_back(WlanTestSignalInfo("HT20MHz Bad EVM", 
                                                "./waveforms/rawData/BAD_7pct_80211_20MHz_EVM_Site1_Dual_25MHzFs.txt", 
                                                25e6,
                                                HT_20, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                Ascii, 
                                                7.809620));   //expected EVM result    
                                                  
    testSignalsList.push_back(WlanTestSignalInfo("HT20MHz GOOD EVM", 
                                                "./waveforms/rawData/GOOD_80211_20MHz_EVM_Site1_Dual_25MHzFs.txt", 
                                                25e6,
                                                HT_20, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                Ascii, 
                                                0.729428));   //expected EVM result    
                                                  
    testSignalsList.push_back(WlanTestSignalInfo("HT20MHz Greenfield Run1", 
                                                "./waveforms/rawData/Cap_dot11n_gf_mcs7_8192_x4_40Mhz_04.bin_SITE_1.bin", 
                                                40e6,
                                                HT_GF_20, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                8.801426));   //expected EVM result 
                                                  
    testSignalsList.push_back(WlanTestSignalInfo("HT20MHz Greenfield Run2", 
                                                "./waveforms/rawData/Cap_dot11n_gf_mcs7_8192_x4_40Mhz_08.bin_SITE_1.bin", 
                                                40e6,
                                                HT_GF_20, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                9.529089));   //expected EVM result 
                                                                      
    testSignalsList.push_back(WlanTestSignalInfo("BCM4350 80MHz VHT", 
                                                "./waveforms/rawData/EVM_TX5G_5530_40_80_C0_SITE_6_1000.bin", 
                                                100e6,
                                                VHT_80, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                2.537615));   //expected EVM result 
                                                  
    testSignalsList.push_back(WlanTestSignalInfo("BCM4350 20MHz HT", 
                                                "./waveforms/rawData/TesterDataEVM_TX2G_2442_20_20_C1_SITE_4_Run1.bin", 
                                                40e6,
                                                HT_20, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                1.814883));   //expected EVM result 
                                                  
                                                  
    testSignalsList.push_back(WlanTestSignalInfo("BCM4350 40MHz VHT", 
                                                "./waveforms/rawData/TesterDataEVM_TX5G_5190_40_40_C0_SITE_4_Run17.bin", 
                                                60e6,
                                                VHT_40, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                1.530381));   //expected EVM result 
                                                  
    testSignalsList.push_back(WlanTestSignalInfo("BCM4350 40MHz VHT run2", 
                                                "./waveforms/rawData/Tester_TEST_TX5G_5190_40_40_C0_Run120data.bin", 
                                                60e6,
                                                VHT_40, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                1.832787));   //expected EVM result 
                                                  
    testSignalsList.push_back(WlanTestSignalInfo("BCM4350 20MHz VHT", 
                                                "./waveforms/rawData/Tester_TEST_TX5G_5805_20_20_C0_Run117data.bin", 
                                                40e6,
                                                VHT_20, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                2.851479));   //expected EVM result 
                                                  
    testSignalsList.push_back(WlanTestSignalInfo("Legacy 20MHz with 10K CFO", 
                                                "./waveforms/rawData/leg20_QPSK_40MFS_UL_11_nofilter5_10kOff.bin", 
                                                40e6,
                                                NON_HT_20, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.716789));   //expected EVM result 
                                                  
    testSignalsList.push_back(WlanTestSignalInfo("Legacy 20MHz with -10K CFO", 
                                                "./waveforms/rawData/leg20_QPSK_40MFS_UL_11_nofilter7_n10kOff.bin", 
                                                40e6,
                                                NON_HT_20, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.730007));   //expected EVM result 
                                                  
    testSignalsList.push_back(WlanTestSignalInfo("Legacy 20MHz with -1K CFO and noise", 
                                                "./waveforms/rawData/leg20_QPSK_40MFS_UL_11_nofilter7_n1kOff_impaired.bin", 
                                                40e6,
                                                NON_HT_20, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                3.00045));   //expected EVM result 
                                                  
    testSignalsList.push_back(WlanTestSignalInfo("Legacy 20MHz with noise", 
                                                "./waveforms/rawData/leg20_16qam_40MFS_UL_11_35dBNoise.bin", 
                                                40e6,
                                                NON_HT_20, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                2.570018));   //expected EVM result 
                                                  
    testSignalsList.push_back(WlanTestSignalInfo("Novatek 20MHz HT Greenfield", 
                                                "./waveforms/rawData/novatek_timeDomain_htgreenfield_20MHzCBW_40MFS.txt", 
                                                40e6,
                                                HT_GF_20, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                Ascii, 
                                                3.302852));   //expected EVM result 
                                                  
    testSignalsList.push_back(WlanTestSignalInfo("Ozmo Legacy 20MHz", 
                                                "./waveforms/rawData/ozmo_EVM_G_Capt1.bin", 
                                                40e6,
                                                NON_HT_20, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                19.906904));   //expected EVM result 
                                                  
    testSignalsList.push_back(WlanTestSignalInfo("HT MM 20", 
                                                "./waveforms/rawData/Wave_MM_MCS7_FrameBW20_DeviceBW20_ShortGI0_MPDU_Regenerated.txt", 
                                                40e6,
                                                HT_20, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                Ascii, 
                                                0.000050));   //expected EVM result 
    
    //// HESU 20M -- all combinations HE-LTF/CP
    testSignalsList.push_back(WlanTestSignalInfo("HESU 20 CP1__16th HELTF_4x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw20MHz_ltf4x_gi0p8us_fs80MHz_ref20MHz_seed1_90.4us_100us_cp40.bin", 
                                                80e6,
                                                HESU_20, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_4X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 20 CP1__16th HELTF_1x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw20MHz_ltf1x_gi0p8us_fs80MHz_ref20MHz_seed1_80.8us_100us_cp40.bin", 
                                                80e6,
                                                HESU_20, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_1X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 20 CP1__16th HELTF_2x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw20MHz_ltf2x_gi0p8us_fs80MHz_ref20MHz_seed1_84us_100us_cp40.bin", 
                                                80e6,
                                                HESU_20, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_2X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 20 CP1__4th HELTF_4x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw20MHz_ltf4x_gi3p2us_fs80MHz_ref20MHz_seed1_100us_100.325us_cp40.bin", 
                                                80e6,
                                                HESU_20, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_4TH,      //CP size
                                                HE_LTF_4X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 20 CP1__8th HELTF_2x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw20MHz_ltf2x_gi1p6us_fs80MHz_ref20MHz_seed1_87.2us_104us_cp40.bin", 
                                                80e6,
                                                HESU_20, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_8TH,      //CP size
                                                HE_LTF_2X));    //LTF length

    // //// HESU 40M -- all combinations HE-LTF/CP
    testSignalsList.push_back(WlanTestSignalInfo("HESU 40 CP1__16th HELTF_4x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw40MHz_ltf4x_gi0p8us_fs80MHz_ref40MHz_seed1_90.4us_100us_cp40.bin", 
                                                80e6,
                                                HESU_40, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_4X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 40 CP1__16th HELTF_1x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw40MHz_ltf1x_gi0p8us_fs80MHz_ref40MHz_seed1_80.8us_100us_cp40.bin", 
                                                80e6,
                                                HESU_40, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_1X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 40 CP1__16th HELTF_2x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw40MHz_ltf2x_gi0p8us_fs80MHz_ref40MHz_seed1_84us_100us_cp40.bin", 
                                                80e6,
                                                HESU_40, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_2X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 40 CP1__4th HELTF_4x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw40MHz_ltf4x_gi3p2us_fs80MHz_ref40MHz_seed1_100us_100.325us_cp40.bin", 
                                                80e6,
                                                HESU_40, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_4TH,      //CP size
                                                HE_LTF_4X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 40 CP1__8th HELTF_2x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw40MHz_ltf2x_gi1p6us_fs80MHz_ref40MHz_seed1_87.2us_104us_cp40.bin", 
                                                80e6,
                                                HESU_40, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_8TH,      //CP size
                                                HE_LTF_2X));    //LTF length

    // //// HESU 80M -- all combinations HE-LTF/CP
    testSignalsList.push_back(WlanTestSignalInfo("HESU 80 CP1__16th HELTF_4x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw80MHz_ltf4x_gi0p8us_fs120MHz_ref80MHz_seed1_90.4us_100us_cp40.bin", 
                                                120e6,
                                                HESU_80, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_4X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 80 CP1__16th HELTF_1x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw80MHz_ltf1x_gi0p8us_fs120MHz_ref80MHz_seed1_80.8us_100us_cp40.bin", //  NOT WORKING 80M
                                                120e6,
                                                HESU_80, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_1X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 80 CP1__16th HELTF_2x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw80MHz_ltf2x_gi0p8us_fs120MHz_ref80MHz_seed1_84us_100us_cp40.bin",   //NOT WORKING 80M
                                                120e6,
                                                HESU_80, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_2X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 80 CP1__4th HELTF_4x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw80MHz_ltf4x_gi3p2us_fs120MHz_ref80MHz_seed1_100us_100.317us_cp40.bin", 
                                                120e6,
                                                HESU_80, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_4TH,      //CP size
                                                HE_LTF_4X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 80 CP1__8th HELTF_2x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw80MHz_ltf2x_gi1p6us_fs120MHz_ref80MHz_seed1_87.2us_104us_cp40.bin",  
                                                120e6,
                                                HESU_80, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_8TH,      //CP size
                                                HE_LTF_2X));    //LTF length

    // // HESU 160M -- all combinations HE-LTF/CP
    testSignalsList.push_back(WlanTestSignalInfo("HESU 160 CP1__16th HELTF_4x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref160MHz_seed1_90.4us_200us_cp40.bin",  
                                                250e6,
                                                HESU_160, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_4X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 160 CP1__16th HELTF_1x", //this causes CFO issues in another 160M with CFO test below.....
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw160MHz_ltf1x_gi0p8us_fs250MHz_ref160MHz_seed1_80.8us_200us_cp40.bin",  
                                                250e6,
                                                HESU_160, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_1X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 160 CP1__16th HELTF_2x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw160MHz_ltf2x_gi0p8us_fs250MHz_ref160MHz_seed1_84us_200us_cp40.bin",  
                                                250e6,
                                                HESU_160, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_2X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 160 CP1__4th HELTF_4x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi3p2us_fs250MHz_ref160MHz_seed1_100us_200us_cp40.bin",  
                                                250e6,
                                                HESU_160, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_4TH,      //CP size
                                                HE_LTF_4X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 160 CP1__8th HELTF_2x", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw160MHz_ltf2x_gi1p6us_fs250MHz_ref160MHz_seed1_87.2us_200us_cp40.bin",  
                                                250e6,
                                                HESU_160, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                false, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_8TH,      //CP size
                                                HE_LTF_2X));    //LTF length

    // CFO
    testSignalsList.push_back(WlanTestSignalInfo("HESU 160 CP1__8th HELTF_1x with CFO", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw160MHz_ltf1x_gi0p8us_fs250MHz_ref160MHz_seed1_80.8us_100us_cp40_CFO1543Hz.bin",
                                                250e6,
                                                HESU_160, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_1X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 80 CP1__4th HELTF_4x with CFO", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs9_bw80MHz_ltf4x_gi3p2us_fs120MHz_ref160MHz_seed1_100us_108us_cp40_CFO8917Hz.bin",
                                                120e6,
                                                HESU_80, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_4TH,      //CP size
                                                HE_LTF_4X));    //LTF length

    //// Customer JK
    testSignalsList.push_back(WlanTestSignalInfo("HESU 160 CP1__16th HELTF_2x", 
                                                "./waveforms/rawData/dot11axBw160_MCS11_gi1_16th_ltf2_250MFs_302us_win.bin",
                                                250e6,
                                                HESU_160, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                4.32135e-05,    //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_2X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 80 CP1__4th HELTF_4x capture", 
                                                "./waveforms/rawData/Capture_ax80m11g44w13_180us_200_v6.txt",
                                                200e6,
                                                HESU_80, 
                                                NORMAL_CP,
                                                MOD_UNKNOWN,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                false, //pulse search
                                                true, //cfo correction
                                                Ascii, 
                                                0.49981,            //expected EVM result 
                                                CP_1_4TH,      //CP size
                                                HE_LTF_4X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 80 CP1__16th HELTF_2x -- capture Amp Tracking OFF", 
                                        "./waveforms/rawData/TimeDomain__cap_site1_HESU_bw80MHz_1024qam_LTF2x_CP1_16th_Fs100MHz.txt",
                                        100e6,
                                        HESU_80, 
                                        NORMAL_CP,
                                        MOD_QAM1024,
                                                                false, //amp track
                                        true, //phase track
                                        true, //timing track
                                        true, //pulse search
                                        true, //cfo correction
                                        Ascii, 
                                        0.845,            //expected EVM result 
                                        CP_1_16TH,      //CP size
                                        HE_LTF_2X,           //LTF length
                                        false,     //EqualizerSmoothing
                                        0  ));     //EqualizerSmoothingWindowSize
    testSignalsList.push_back(WlanTestSignalInfo("VHT 80-- DEBUGGING ..... Amp Tracking OFF", 
                                        "./waveforms/rawData/dot11ac_vht_mcs9_bw80MHz_fs120MHz_ref80MHz_seed1_300us_50pct_cp40.bin",
                                        120e6,
                                        VHT_80, 
                                        NORMAL_CP,
                                        MOD_QAM256,
                                                                false, //amp track
                                        true, //phase track
                                        true, //timing track
                                        true, //pulse search
                                        true, //cfo correction
                                        BigEndianSingle, 
                                        0.0            //expected EVM result 
                                         ));     //EqualizerSmoothingWindowSize

// testSignalsList.push_back(WlanTestSignalInfo("HESU ---- CP1__16th HELTF_4x", 
//                                             // "./waveforms/rawData/dot11ax_hesu_mcs9_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref160MHz_seed1_90.4us_200us_cp40.bin",  
//                                             // "./waveforms/rawData/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref160MHz_seed1_90.4us_200us_cp40.bin",  
//                                             // "./waveforms/rawData/dot11ax_hesu_mcs11_bw160MHz_ltf2x_gi0p8us_fs250MHz_ref160MHz_seed1_84us_200us_cp40.bin",  
//                                             // "./waveforms/rawData/dot11ax_hesu_mcs11_bw160MHz_ltf1x_gi0p8us_fs250MHz_ref160MHz_seed1_80.8us_200us_cp40.bin",  
                                            
//                                             // "./waveforms/rawData/dot11ax_hesu_mcs11_bw80MHz_ltf4x_gi0p8us_fs120MHz_ref80MHz_seed1_90.4us_100us_cp40.bin", 
//                                             // "./waveforms/rawData/dot11ax_hesu_mcs11_bw80MHz_ltf2x_gi0p8us_fs120MHz_ref80MHz_seed1_84us_100us_cp40.bin",
//                                             "./waveforms/rawData/dot11ax_hesu_mcs11_bw80MHz_ltf1x_gi0p8us_fs120MHz_ref80MHz_seed1_80.8us_100us_cp40.bin",
//                                             120e6,
//                                             HESU_80, 
//                                             NORMAL_CP,
//                                             MOD_UNKNOWN,
//                                                                         false, //amp track
//                                             true, //phase track
//                                             true, //timing track
//                                             false, //pulse search
//                                             true, //cfo correction
//                                             BigEndianSingle, 
//                                             0.0,                            //expected EVM result 
//                                             CP_1_16TH,                      //CP size
//                                             HE_LTF_1X)); //HE_LTF_4X));    //LTF length

    //// Customer - Realtek
    testSignalsList.push_back(WlanTestSignalInfo("HESU 160 CP1__4th HELTF_4x -- Realtek", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi3p2us_fs200MHz_ref160MHz_seed1_1.012ms_2ms_cp40.bin",
                                                200e6,
                                                HESU_160, 
                                                NORMAL_CP,
                                                MOD_QAM1024,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_4TH,      //CP size
                                                HE_LTF_4X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 160 CP1__16th HELTF_1x -- Realtek", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw160MHz_ltf1x_gi0p8us_fs200MHz_ref160MHz_seed1_856us_2ms_cp40.bin",
                                                200e6,
                                                HESU_160, 
                                                NORMAL_CP,
                                                MOD_QAM1024,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,            //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_1X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("VHT 80 -- Realtek", 
                                                "./waveforms/rawData/dot11ac_vht_mcs9_bw80MHz_fs100MHz_ref80MHz_seed1_325us_50pct_cp40.bin",
                                                100e6,
                                                VHT_80, 
                                                NORMAL_CP,
                                                MOD_QAM256,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0            //expected EVM result 
                                                ));
    testSignalsList.push_back(WlanTestSignalInfo("VHT 40 -- Realtek", 
                                                "./waveforms/rawData/dot11ac_vht_mcs9_bw40MHz_fs50MHz_ref80MHz_seed1_325us_50pct_cp40.bin",
                                                50e6,
                                                VHT_40, 
                                                NORMAL_CP,
                                                MOD_QAM256,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0            //expected EVM result 
                                                ));
    testSignalsList.push_back(WlanTestSignalInfo("HT 40 -- Realtek", 
                                                "./waveforms/rawData/dot11ac_ht-mixed_mcs7_bw40MHz_fs50MHz_ref80MHz_seed1_300us_50pct_cp40.bin",
                                                50e6,
                                                HT_40, 
                                                NORMAL_CP,
                                                MOD_QAM64,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0            //expected EVM result 
                                                ));
    
    //// NOISY waves
    testSignalsList.push_back(WlanTestSignalInfo("HESU 160 CP1__16th HELTF_4x -- Noisy 13dB CNR", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref160MHz_seed1_267.2us_300us_cp40_Noise_13dB.bin",
                                                250e6,
                                                HESU_160, 
                                                NORMAL_CP,
                                                MOD_QAM1024,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                8.22746,            //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_4X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 160 CP1__16th HELTF_4x -- Noisy 20dB CNR", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref160MHz_seed1_267.2us_300us_cp40_Noise_20dB.bin",
                                                250e6,
                                                HESU_160, 
                                                NORMAL_CP,
                                                MOD_QAM1024,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                3.82108,            //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_4X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 160 CP1__16th HELTF_4x -- Noisy 35dB CNR", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref160MHz_seed1_267.2us_300us_cp40_Noise_35dB.bin",
                                                250e6,
                                                HESU_160, 
                                                NORMAL_CP,
                                                MOD_QAM1024,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                2.11058,            //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_4X));    //LTF length
    testSignalsList.push_back(WlanTestSignalInfo("HESU 160 CP1__16th HELTF_4x -- Noisy 60dB CNR", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref160MHz_seed1_267.2us_300us_cp40_Noise_60dB.bin",
                                                250e6,
                                                HESU_160, 
                                                NORMAL_CP,
                                                MOD_QAM1024,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.100795,            //expected EVM result 
                                                CP_1_16TH,      //CP size
                                                HE_LTF_4X));    //LTF length

    
    ////EQ SMOOTHING
    testSignalsList.push_back(WlanTestSignalInfo("HESU 160 CP1__4th HELTF_4x USING EQUALIZER SMOOTHING", 
                                                "./waveforms/rawData/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi3p2us_fs250MHz_ref160MHz_seed1_100us_200us_cp40.bin",   //"./waveforms/rawData/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref160MHz_seed1_267.2us_300us_cp40_Noise_13dB.bin",
                                                250e6,
                                                HESU_160, 
                                                NORMAL_CP,
                                                MOD_QAM1024,
                                                true, //amp track
                                                true, //phase track
                                                true, //timing track
                                                true, //pulse search
                                                true, //cfo correction
                                                BigEndianSingle, 
                                                0.0,                                //8.22746,  //expected EVM result 
                                                CP_1_4TH,          //CP size
                                                HE_LTF_4X,           //LTF length
                                                true,       //EqualizerSmoothing
                                                13  ));     //EqualizerSmoothingWindowSize
    testSignalsList.push_back(WlanTestSignalInfo("HESU 160 CP1__16th HELTF_4x -- Noisy 35dB CNR USING EQUALIZER SMOOTHING", 
                                            "./waveforms/rawData/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref160MHz_seed1_267.2us_300us_cp40_Noise_35dB.bin",
                                            250e6,
                                            HESU_160, 
                                            NORMAL_CP,
                                            MOD_QAM1024,
                                            true, //amp track
                                            true, //phase track
                                            true, //timing track
                                            true, //pulse search
                                            true, //cfo correction
                                            BigEndianSingle, 
                                            1.80977,            //expected EVM result 
                                            CP_1_16TH,      //CP size
                                            HE_LTF_4X,           //LTF length
                                            true,       //EqualizerSmoothing
                                            13  ));     //EqualizerSmoothingWindowSize


                                                    

}





TMResultM WlanIotDSPTest()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  localTMResultEvmRms(TM_PASS);

    std::vector<WlanTestSignalInfo> testSignalsList;
    BuildTestSignalList(testSignalsList);
                                       
    // const double tolerance(0.00001);
    const double tolerance(1e-5);
    wFft mFft;
    for(int i=0; i<(int)testSignalsList.size(); i++)
    {
        // std::cout<<std::endl<<"Begin running test "<<testSignalsList[i].GetName()<<std::endl;
    
        Dot11Settings *settings = testSignalsList[i].GetParamPtr();

        FloatS sampleRate = settings->getSampleRate();

        std::vector<std::complex<double> > dataToTest(testSignalsList[i].GetData());
        Dot11Dsp wlanDsp(&mFft, settings);
        wlanDsp.SetTimeDomain(dataToTest, sampleRate);
        TIME.StartTimer();
        wlanDsp.RunCalc();
        FloatS stopt = TIME.StopTimer();
      
        double evm = wlanDsp.GetDataEvm();
        printResults(evm, testSignalsList[i].GetExpectedDataEvm(), tolerance, stopt, localTMResult, "WlanIotDSPTest() :: "+testSignalsList[i].GetName()+" ");

        delete settings;
    }
    return(localTMResult);
}

std::vector<std::complex<double> > GetData(std::string filePath, FileDataFormat dataFormat)
{
    FloatS1D cplxS;
    VSA.Math.GetFloatArray(StringS(filePath.c_str()), cplxS, dataFormat);
    std::vector< std::complex<double> > data(cplxS.GetSize()/2);
    for(auto i = 0;i<data.size();++i)
    {
        data[i] = std::complex<double>(cplxS[i+i], cplxS[i+i + 1]);
    }
    return(data);
}
TMResultM WlanIotDSPTestReusingCalcs()
{
    ////This emulates a user switching parameters in a GUI while using the same waveform (ie not reloading)
    TMResultM  localTMResult(TM_PASS);
    TMResultM  localTMResultEvmRms(TM_PASS);                                       
    const double tolerance(0.00001);
    wFft mFft;

    std::string waveName;
    std::string filePath;
    double sampleRate;
    DOT11_FORMAT frameBwType;
    DOT11_GUARD guard;
    DOT11_MAPPING mapping;
    bool pilotAmpTrack;
    bool pilotPhaseTrack;
    bool pilotTimingTrack;
    bool pulseSearch;
    bool cfoCorrection;
    FileDataFormat dataFormat;
    double targetEvm;
    DOT11AX_CYCLIC_PREFIX_INTERVAL cpSize;
    DOT11AX_HE_LTF_LENGTH ltfLength;

    ////////////////////////////////////////////////////////////////////////
    ////// First Run ---- Normal setup, should run just fine :)
    waveName            = "HESU 80 CP1__4th HELTF_4x with CFO --- Run 1", 
    filePath            = "./waveforms/rawData/dot11ax_hesu_mcs9_bw80MHz_ltf4x_gi3p2us_fs120MHz_ref160MHz_seed1_100us_108us_cp40_CFO8917Hz.bin",
    sampleRate          = 120e6,
    frameBwType         = HESU_80, 
    guard               = NORMAL_CP,
    mapping             = MOD_UNKNOWN,
    pilotAmpTrack       = true, //amp track
    pilotPhaseTrack     = true, //phase track
    pilotTimingTrack    = true, //timing track
    pulseSearch         = false, //pulse search
    cfoCorrection       = true, //cfo correction
    dataFormat          = BigEndianSingle, 
    targetEvm           = 0.0,            //expected EVM result 
    cpSize              = CP_1_4TH,      //CP size
    ltfLength           = HE_LTF_4X;    //LTF length

    Dot11Settings* settings = Dot11Settings::prepareSettingsWlanIot(frameBwType); 
    settings->setAmplitudeTracking(pilotAmpTrack);
    settings->setPhaseTracking(pilotPhaseTrack);
    settings->setTimingTracking(pilotTimingTrack);
    settings->setFrequencyCorrection(cfoCorrection);
    settings->setPulseSearch(pulseSearch);
    settings->setGuardType(guard);
    settings->setDataMapping(mapping);
    settings->setSampleRate(sampleRate);
    settings->setDataEqualizer(false);
    settings->setSpectralInversion(false);
    settings->setCpSize(cpSize);
    settings->setLtfLength(ltfLength);

    std::vector<std::complex<double> > dataToTest(GetData(filePath, dataFormat));

    Dot11Dsp wlanDsp(&mFft, settings);
    wlanDsp.SetTimeDomain(dataToTest, sampleRate);
    
    TIME.StartTimer();
    wlanDsp.RunCalc();
    FloatS stopt = TIME.StopTimer();
    
    double evm = wlanDsp.GetDataEvm();

    // std::cout<<"First Run results ----"<<std::endl;
    printResults(evm, targetEvm, tolerance, stopt, localTMResult, "First Run results ----");
    
    ////////////////////////////////////////////////////////////////////////
    ////// Second Run ---- Reusing DSP calc object... (using same waveform, select a different input settings paparemeter)
    settings->setFrameBwType(VHT_20); // setting the frame type and bw to something else, goal is to get bad evm using wrong parameters
    wlanDsp.updateSettings(settings);

    TIME.StartTimer();
    wlanDsp.RunCalc();
    stopt = TIME.StopTimer();
    evm = wlanDsp.GetDataEvm();

    targetEvm = 142.493;

    // std::cout<<"Second Run results ----"<<std::endl;
    printResults(evm, targetEvm, 1e-3, stopt, localTMResult, "Second Run results ----");

    ////////////////////////////////////////////////////////////////////////
    ////// Third Run ---- Reusing DSP calc object... (loading a different waveform)
    settings->setFrameBwType(HESU_80); // back to the right values!
    wlanDsp.updateSettings(settings);

    TIME.StartTimer();
    wlanDsp.RunCalc();
    stopt = TIME.StopTimer();
    evm = wlanDsp.GetDataEvm();

    targetEvm = 0;

    // std::cout<<"Third Run results ----"<<std::endl;
    printResults(evm, targetEvm, tolerance, stopt, localTMResult, "Third Run results ----");

    ////////////////////////////////////////////////////////////////////////
    ////// Fourth Run ---- Reusing DSP calc object... (This emulates a user switching parameters in a GUI while using different waveforms)
    waveName            = "HESU 20 CP1__16th HELTF_1x", 
    filePath            = "./waveforms/rawData/dot11ax_hesu_mcs11_bw20MHz_ltf1x_gi0p8us_fs80MHz_ref20MHz_seed1_80.8us_100us_cp40.bin", 
    sampleRate          = 80e6,
    frameBwType         = HESU_20, 
    guard               = NORMAL_CP,
    mapping             = MOD_UNKNOWN,
    pilotAmpTrack       = true, //amp track
    pilotPhaseTrack     = true, //phase track
    pilotTimingTrack    = true, //timing track
    pulseSearch         = false, //pulse search
    cfoCorrection       = true, //cfo correction
    dataFormat          = BigEndianSingle, 
    targetEvm           = 0.0,            //expected EVM result 
    cpSize              = CP_1_16TH,      //CP size
    ltfLength           = HE_LTF_1X;    //LTF length

    settings->setFrameBwType(frameBwType); // back to the right values!
    settings->setAmplitudeTracking(pilotAmpTrack);
    settings->setPhaseTracking(pilotPhaseTrack);
    settings->setTimingTracking(pilotTimingTrack);
    settings->setFrequencyCorrection(cfoCorrection);
    settings->setPulseSearch(pulseSearch);
    settings->setGuardType(guard);
    settings->setDataMapping(mapping);
    settings->setSampleRate(sampleRate);
    settings->setDataEqualizer(false);
    settings->setSpectralInversion(false);
    settings->setCpSize(cpSize);
    settings->setLtfLength(ltfLength);
    
    wlanDsp.updateSettings(settings);

    dataToTest = GetData(filePath, dataFormat);
    wlanDsp.SetTimeDomain(dataToTest, sampleRate);

    TIME.StartTimer();
    wlanDsp.RunCalc();
    stopt = TIME.StopTimer();
    evm = wlanDsp.GetDataEvm();

    // std::cout<<"Fourth Run results ----"<<std::endl;
    printResults(evm, targetEvm, tolerance, stopt, localTMResult, "Fourth Run results ----");

    //bye-bye
    delete settings;
    return(localTMResult);
}

void evalTestResults(const FloatM resultM, const FloatS expectedResultM, const FloatS expectedResultDeltaM, TMResultM &localTMResult, const string testTag)
{
    TMResultM tempTMResult = DLOG.Value(UTL_VOID, resultM, expectedResultM - expectedResultDeltaM, expectedResultM + expectedResultDeltaM);
    
    if(tempTMResult == TM_FAIL)
    {
        std::cout << "    FAILED ... "<< testTag <<": Expected result: " << expectedResultM << " Result "<<  resultM << std::endl;
    }
    localTMResult |= tempTMResult;
}

TMResultM WlanTxCalcUnisonBasicTest()
{
    TMResultM  localTMResult(TM_PASS);

    StringS fileName = "./waveforms/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref160MHz_seed1_267.2us_300us_cp40.urf";

    Dot11AxWaveformData wave;
    wave.LoadFromFile("wave", fileName);
    FloatM1D simDataM;
    VSA.Math.InterleaveComplex(wave.iArray, wave.qArray, simDataM);

    // //-- Source Setup --//     
    FloatS frequency(5GHz);
    FloatS level(0.0);
    
    //-- Measure Setup --//
    PinM Measure("RfMeasure");
    FloatS measSampleRate      = wave.bbSampleRate; 
    FloatS period              = wave.bbSamples/wave.bbSampleRate;
    IntS samples = (int)MATH.Round(wave.GetBaseBandPeriodMax() * measSampleRate);

    FloatS LOOffset            = -250MHz;
    FloatS utpAverages         (1);
    FloatS digFilter           (900MHz);
    FloatS ifFilter            (1000MHz);
    FloatS digLO               (MATH.Abs(LOOffset));
    
    StringS setup("rfSetup");
    RF.DefineSetup(setup, Measure, RF_MEASURE);
    RF.ResolveSetup(setup);
    RF.SelectSetup(setup);
    
    RF.SetDigitizer(Measure, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                                RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);
                                
    RF.SetMeasureUser(Measure, RF_SCALAR, level, frequency, LOOffset, RF_FILTER_LOW_PASS,
                          1GHz, 400MHz, RF_PERFORMANCE_HIGH_SNR);
    RF.Prepare();
    
    //-- Buffered Calc --- Demodulator --//
    VSA.HW.ClearCalcs();

    //Create demodulator Calc object
    WlanTxCalc wlanMeas("wlanBuff", Measure);

    //Setup waveform parameters
    wlanMeas.SignalSetSampleRate(measSampleRate);
    
    // wlanMeas.SignalDescribeFromWaveform(wave);
    wlanMeas.SignalSetDataCyclicPrefix(CP_1_16TH);
    wlanMeas.SignalSetPpduFormat(HE_SU);
    wlanMeas.SignalSetLtfLegnth(HE_LTF_4X);
    wlanMeas.SignalSetBandwidth(BW_160);
    wlanMeas.SignalSetModMapping(MOD_UNKNOWN);

    //Set Demodulator options
    wlanMeas.DemodSetDataEqualizer(true);
    wlanMeas.DemodSetPhaseTracking(true);
    wlanMeas.DemodSetMagTracking(true);
    wlanMeas.DemodSetTimingTracking(true);
    wlanMeas.DemodSetPulseSearch(true);
    wlanMeas.DemodSetCfoCorrection(true);
    wlanMeas.DemodSetSpectralInversion(false);
    wlanMeas.DemodEnableTimeDelayResult(true);
    wlanMeas.DemodEnableSymClockErrorResult(true);
    wlanMeas.DemodEnableIqErrorsResult(true);

    //Enable Demodulator (enables the demodulator for EVM measurement )
    wlanMeas.DemodEnable(true);
    wlanMeas.DemodSetDebug(0);

    //Select which Results to compute/plot
    wlanMeas.DemodEnableConstellationResult(true);      //Constellation
    wlanMeas.DemodEnableEvmVsSymbolResult(true);        //EVM Vs. Symbol //average for unit test
    wlanMeas.DemodEnablePilotMagVsSymbolResult(true);   //PilotMag Vs. Symbol
    wlanMeas.DemodEnablePilotPhaseVsSymbolResult(true); //PilotPhase Vs. Symbol
    wlanMeas.DemodEnableChannelMagResponseResult(true); //ChannelMag response
    
    //Start Calculation
    VSA.HW.StartCalcs(wlanMeas, RF_DATA_RAW,  simDataM);

    // //-- Buffered Calc --- Results --//
    
    //Create Results object
    WlanTxResults wlanEvm("wlanBuff", Measure);
    wlanEvm.SetDataTimeOut(timeoutWlanTxCalc);

    FloatM rmsEvmPercent = wlanEvm.DemodGetRmsEvmPercent();
    FloatM rmsEvmDb = wlanEvm.DemodGetRmsEvmDb();
    FloatM peakSymbolEvm = wlanEvm.DemodGetPeakSymbolEvm();
    FloatM peakSymbolEvmDb = wlanEvm.DemodGetPeakSymbolEvmDb();
    FloatM peakSymbolEvmLoc = wlanEvm.DemodGetPeakSymbolEvmLoc();
    FloatM pilotEvmRmsDb = wlanEvm.DemodGetRmsPilotEvmDb();
    FloatM dataEvmRmsDb = wlanEvm.DemodGetRmsDataEvmDb();
    FloatM burstStart = wlanEvm.DemodGetBurstStart();
    FloatM frameStart = wlanEvm.DemodGetFrameStart();
    FloatM frameStop = wlanEvm.DemodGetFrameStop();
    FloatM frameDuration = wlanEvm.DemodGetFrameDurationSamples();
    FloatM syncPeakLoc = wlanEvm.DemodGetSyncSampleLocation();
    FloatM syncCorrelationPercentage = wlanEvm.DemodGetFrameSyncCorr()*100;
    FloatM numSymbolsTotal = wlanEvm.DemodGetNumSymbolsTotal();
    FloatM numPreambleSymbols = wlanEvm.DemodGetNumSymbolsPreamble();
    FloatM numDataSymbols = wlanEvm.DemodGetNumSymbolsData();
    FloatM freqError = wlanEvm.DemodGetFrequencyError();
    FloatM symbolClockError = wlanEvm.DemodGetSymbolClockError();
    FloatM quadratureError = wlanEvm.DemodGetQuadratureError();
    FloatM gainImbalanceError = wlanEvm.DemodGetGainImbalanceDb();
    FloatM timeDelay = wlanEvm.DemodGetTimeDelay();
    FloatM1D evmVsSymbol = wlanEvm.DemodGetEvmVsSymbol(); //EVM Vs. Symbol
    FloatM1D constellation = wlanEvm.DemodGetConstellation(); //Constellation
    FloatM1D pilotMagVsSymbol = wlanEvm.DemodGetPilotMagVsSymbol(); //PilotMag Vs. Symbol
    FloatM1D pilotPhaseVsSymbolResult = wlanEvm.DemodGetPilotPhaseVsSymbol(); //PilotPhase Vs. Symbol
    FloatM1D channelMagResponseResultResult = wlanEvm.DemodGetChannelMagResponse(); //ChannelMag Response
    FloatM evmVsSymbolSize = evmVsSymbol.GetSize();
    FloatM constellationSize = constellation.GetSize();
    FloatM pilotMagVsSymbolSize = pilotMagVsSymbol.GetSize();
    FloatM pilotPhaseVsSymbolResultSize = pilotPhaseVsSymbolResult.GetSize();
    FloatM channelMagResponseResultSize = channelMagResponseResultResult.GetSize();

    FloatM evmVsSymbolDotProduct;
    evmVsSymbolDotProduct = VSA.Math.DotProduct(evmVsSymbol, evmVsSymbol);

    FloatM constellationDotProduct;
    constellationDotProduct = VSA.Math.DotProduct(constellation, constellation);

    FloatM pilotMagVsSymbolDotProduct;
    pilotMagVsSymbolDotProduct = VSA.Math.DotProduct(pilotMagVsSymbol, pilotMagVsSymbol);

    FloatM pilotPhaseVsSymbolResultDotProduct;
    pilotPhaseVsSymbolResultDotProduct = VSA.Math.DotProduct(pilotPhaseVsSymbolResult, pilotPhaseVsSymbolResult);

    FloatM channelMagResponseResultSizeDotProduct;
    channelMagResponseResultSizeDotProduct = VSA.Math.DotProduct(channelMagResponseResultResult, channelMagResponseResultResult);

    const FloatS expectedrmsEvmPercent = 2.16899e-06; const FloatS expectedrmsEvmPercentDelta = 0.01;
    const FloatS expectedrmsEvmDb = -153.275; const FloatS expectedrmsEvmDbDelta = 0.5;
    const FloatS expectedpeakSymbolEvm = 2.29647e-06; const FloatS expectedpeakSymbolEvmDelta = 0.01;
    const FloatS expectedpeakSymbolEvmDb = -152.779; const FloatS expectedpeakSymbolEvmDbDelta = 0.5;
    const FloatS expectedevmVsSymbolSize = 16; const FloatS expectedevmVsSymbolSizeDelta = 0.01; 
    const FloatS expectedconstellationSize = 64800; const FloatS expectedconstellationSizeDelta = 0.01;
    const FloatS expectedpilotMagVsSymbolSize = 16; const FloatS expectedpilotMagVsSymbolSizeDelta = 0.01;
    const FloatS expectedpilotPhaseVsSymbolResultSize = 16; const FloatS expectedpilotPhaseVsSymbolResultSizeDelta = 0.01;
    const FloatS expectedchannelMagResponseResultSize = 2024; const FloatS expectedchannelMagResponseResultSizeDelta = 0.01;
    const FloatS expectedpeakSymbolEvmLoc = 1; const FloatS expectedpeakSymbolEvmLocDelta = 1;
    const FloatS expectedBurstStart = 12842; const FloatS expectedBurstStartDelta = 0;
    const FloatS expectedFrameStart = 12500; const FloatS expectedFrameStartDelta = 0;
    const FloatS expectedFrameStop =  79300; const FloatS expectedFrameStopDelta = 0;
    const FloatS expectedFrameDuration =  66800; const FloatS expectedFrameDurationDelta = 0;
    const FloatS expectedSyncPeakLoc = 14900; const FloatS expectedSyncPeakLocDelta = 0;
    const FloatS expectedSyncCorrelationPercentage = 100.0; const FloatS expectedSyncCorrelationPercentageDelta = 0;
    const FloatS expectedNumSymbolsTotal = 26; const FloatS expectedNumSymbolsTotalDelta = 0;
    const FloatS expectedNumPreambleSymbols = 10; const FloatS expectedNumPreambleSymbolsDelta = 0;
    const FloatS expectedNumDataSymbols = 16; const FloatS expectedNumDataSymbolsDelta = 0;
    const FloatS expectedFreqError = 1.04305e-05; const FloatS expectedFreqErrorDelta = 0.001;
    const FloatS expectedSymbolClockError = -4.6325e-08; const FloatS expectedSymbolClockErrorDelta = 0.001;
    const FloatS expectedQuadratureError = 1.18453e-08; const FloatS expectedQuadratureErrorDelta = 0.001;
    const FloatS expectedGainImbalanceError = -8.67895e-15; const FloatS expectedGainImbalanceErrorDelta = 0.001;
    const FloatS expectedTimeDelay = 0.0000868; const FloatS expectedTimeDelayDelta = 0;
    const FloatS expectedPilotEvmRmsDb = -153.553; const FloatS expectedPilotEvmRmsDbDelta = 0.001;
    const FloatS expectedDataEvmRmsDb = -152.829; const FloatS expectedDataEvmRmsDbDelta = 0.001;
    const FloatS expectedEvmVsSymbolDotProduct = 0.347698; const FloatS evmVsSymbolDotProductDelta = 0.1;
    const FloatS expectedConstellationDotProduct = 31874.8; const FloatS constellationDotProductDelta = 0.1;
    const FloatS expectedPilotMagVsSymbolDotProduct = 16; const FloatS pilotMagVsSymbolDotProductDelta = 0.1;
    const FloatS expectedPilotPhaseVsSymbolResultDotProduct = 2.97022e-13; const FloatS pilotPhaseVsSymbolResultDotProductDelta = 0.01;
    const FloatS expectedChannelMagResponseResultSizeDotProduct = 8.49112e+06; const FloatS channelMagResponseResultSizeDotProductDelta = 10;

    evalTestResults(rmsEvmPercent, expectedrmsEvmPercent, expectedrmsEvmPercentDelta, localTMResult, "rmsEvmPercent");
    evalTestResults(rmsEvmDb, expectedrmsEvmDb, expectedrmsEvmDbDelta, localTMResult, "rmsEvmDb");
    evalTestResults(peakSymbolEvm, expectedpeakSymbolEvm, expectedpeakSymbolEvmDelta, localTMResult, "peakSymbolEvm");
    evalTestResults(peakSymbolEvmDb, expectedpeakSymbolEvmDb, expectedpeakSymbolEvmDbDelta, localTMResult, "peakSymbolEvmDb");
    evalTestResults(evmVsSymbolSize, expectedevmVsSymbolSize, expectedevmVsSymbolSizeDelta, localTMResult, "evmVsSymbolSize");
    evalTestResults(constellationSize, expectedconstellationSize, expectedconstellationSizeDelta, localTMResult, "constellationSize");
    evalTestResults(pilotMagVsSymbolSize, expectedpilotMagVsSymbolSize, expectedpilotMagVsSymbolSizeDelta, localTMResult, "pilotMagVsSymbolSize");
    evalTestResults(pilotPhaseVsSymbolResultSize, expectedpilotPhaseVsSymbolResultSize, expectedpilotPhaseVsSymbolResultSizeDelta, localTMResult, "pilotPhaseVsSymbolResultSize");
    evalTestResults(channelMagResponseResultSize, expectedchannelMagResponseResultSize, expectedchannelMagResponseResultSizeDelta, localTMResult, "channelMagResponseResultSize");
    evalTestResults(peakSymbolEvmLoc, expectedpeakSymbolEvmLoc, expectedpeakSymbolEvmLocDelta, localTMResult, "peakSymbolEvmLoc");
    evalTestResults(burstStart, expectedBurstStart, expectedBurstStartDelta, localTMResult, "burstStart");
    evalTestResults(frameStart, expectedFrameStart, expectedFrameStartDelta, localTMResult, "frameStart");
    evalTestResults(frameStop, expectedFrameStop, expectedFrameStopDelta, localTMResult, "frameStop");
    evalTestResults(frameDuration, expectedFrameDuration, expectedFrameDurationDelta, localTMResult, "frameDuration");
    evalTestResults(syncPeakLoc, expectedSyncPeakLoc, expectedSyncPeakLocDelta, localTMResult, "syncPeakLoc");
    evalTestResults(syncCorrelationPercentage, expectedSyncCorrelationPercentage, expectedSyncCorrelationPercentageDelta, localTMResult, "syncCorrelationPercentage");
    evalTestResults(numSymbolsTotal, expectedNumSymbolsTotal, expectedNumSymbolsTotalDelta, localTMResult, "numSymbolsTotal");
    evalTestResults(numPreambleSymbols, expectedNumPreambleSymbols, expectedNumPreambleSymbolsDelta, localTMResult, "numPreambleSymbols");
    evalTestResults(numDataSymbols, expectedNumDataSymbols, expectedNumDataSymbolsDelta, localTMResult, "numDataSymbols");
    evalTestResults(freqError, expectedFreqError, expectedFreqErrorDelta, localTMResult, "freqError");
    evalTestResults(symbolClockError, expectedSymbolClockError, expectedSymbolClockErrorDelta, localTMResult, "symbolClockError");
    evalTestResults(quadratureError, expectedQuadratureError, expectedQuadratureErrorDelta, localTMResult, "quadratureError");
    evalTestResults(gainImbalanceError, expectedGainImbalanceError, expectedGainImbalanceErrorDelta, localTMResult, "gainImbalanceError");
    evalTestResults(timeDelay, expectedTimeDelay, expectedTimeDelayDelta, localTMResult, "timeDelay");
    evalTestResults(pilotEvmRmsDb, expectedPilotEvmRmsDb, expectedPilotEvmRmsDbDelta, localTMResult, "pilotEvmRmsDb");
    evalTestResults(dataEvmRmsDb, expectedDataEvmRmsDb, expectedDataEvmRmsDbDelta, localTMResult, "dataEvmRmsDb");
    evalTestResults(evmVsSymbolDotProduct, expectedEvmVsSymbolDotProduct, evmVsSymbolDotProductDelta, localTMResult, "evmVsSymbolDotProduct");
    evalTestResults(constellationDotProduct, expectedConstellationDotProduct, constellationDotProductDelta, localTMResult, "constellationDotProduct");
    evalTestResults(pilotMagVsSymbolDotProduct, expectedPilotMagVsSymbolDotProduct, pilotMagVsSymbolDotProductDelta, localTMResult, "pilotMagVsSymbolDotProduct");
    evalTestResults(pilotPhaseVsSymbolResultDotProduct, expectedPilotPhaseVsSymbolResultDotProduct, pilotPhaseVsSymbolResultDotProductDelta, localTMResult, "pilotPhaseVsSymbolResultDotProduct");
    evalTestResults(channelMagResponseResultSizeDotProduct, expectedChannelMagResponseResultSizeDotProduct, channelMagResponseResultSizeDotProductDelta, localTMResult, "channelMagResponseResultSizeDotProduct");

    //Reusing UNISON calcs 
    VSA.HW.ClearCalcsResults();

    //rerun using same calc object but using a regen waveform
    fileName = "./waveforms/wlan-regen_hesu_bw160MHz_1024-qam_ltf4x_gi0p8us_fs250MHz_ref160MHz_b267.52us_t350.4us_cp0.4_cpb0.5.urf";

    wave.LoadFromFile("wave", fileName);
    FloatM1D simDataMNew;
    VSA.Math.InterleaveComplex(wave.iArray, wave.qArray, simDataMNew);

    //reusing calc obj
    VSA.HW.StartCalcs(wlanMeas, RF_DATA_RAW,  simDataMNew); 

    rmsEvmPercent = wlanEvm.DemodGetRmsEvmPercent();
    rmsEvmDb = wlanEvm.DemodGetRmsEvmDb();
    peakSymbolEvm = wlanEvm.DemodGetPeakSymbolEvm();
    peakSymbolEvmDb = wlanEvm.DemodGetPeakSymbolEvmDb();
    peakSymbolEvmLoc = wlanEvm.DemodGetPeakSymbolEvmLoc();
    pilotEvmRmsDb = wlanEvm.DemodGetRmsPilotEvmDb();
    dataEvmRmsDb = wlanEvm.DemodGetRmsDataEvmDb();
    burstStart = wlanEvm.DemodGetBurstStart();
    frameStart = wlanEvm.DemodGetFrameStart();
    frameStop = wlanEvm.DemodGetFrameStop();
    frameDuration = wlanEvm.DemodGetFrameDurationSamples();
    syncPeakLoc = wlanEvm.DemodGetSyncSampleLocation();
    syncCorrelationPercentage = wlanEvm.DemodGetFrameSyncCorr()*100;
    numSymbolsTotal = wlanEvm.DemodGetNumSymbolsTotal();
    numPreambleSymbols = wlanEvm.DemodGetNumSymbolsPreamble();
    numDataSymbols = wlanEvm.DemodGetNumSymbolsData();
    freqError = wlanEvm.DemodGetFrequencyError();
    symbolClockError = wlanEvm.DemodGetSymbolClockError();
    quadratureError = wlanEvm.DemodGetQuadratureError();
    gainImbalanceError = wlanEvm.DemodGetGainImbalanceDb();
    timeDelay = wlanEvm.DemodGetTimeDelay();
    evmVsSymbol = wlanEvm.DemodGetEvmVsSymbol(); //EVM Vs. Symbol
    constellation = wlanEvm.DemodGetConstellation(); //Constellation
    pilotMagVsSymbol = wlanEvm.DemodGetPilotMagVsSymbol(); //PilotMag Vs. Symbol
    pilotPhaseVsSymbolResult = wlanEvm.DemodGetPilotPhaseVsSymbol(); //PilotPhase Vs. Symbol
    channelMagResponseResultResult = wlanEvm.DemodGetChannelMagResponse(); //ChannelMag Response
    evmVsSymbolSize = evmVsSymbol.GetSize();
    constellationSize = constellation.GetSize();
    pilotMagVsSymbolSize = pilotMagVsSymbol.GetSize();
    pilotPhaseVsSymbolResultSize = pilotPhaseVsSymbolResult.GetSize();
    channelMagResponseResultSize = channelMagResponseResultResult.GetSize();

    evmVsSymbolDotProduct = VSA.Math.DotProduct(evmVsSymbol, evmVsSymbol);
    constellationDotProduct = VSA.Math.DotProduct(constellation, constellation);
    pilotMagVsSymbolDotProduct = VSA.Math.DotProduct(pilotMagVsSymbol, pilotMagVsSymbol);
    pilotPhaseVsSymbolResultDotProduct = VSA.Math.DotProduct(pilotPhaseVsSymbolResult, pilotPhaseVsSymbolResult);
    channelMagResponseResultSizeDotProduct = VSA.Math.DotProduct(channelMagResponseResultResult, channelMagResponseResultResult);

    const FloatS reusedExpectedrmsEvmPercent = 4.75754e-05; 
    const FloatS reusedExpectedrmsEvmDb = -126.452; 
    const FloatS reusedExpectedpeakSymbolEvm =  4.84039e-05; 
    const FloatS reusedExpectedpeakSymbolEvmDb = -126.302; 
    const FloatS reusedExpectedpeakSymbolEvmLoc = 9; 
    const FloatS reusedExpectedPilotEvmRmsDb = -154.17; 
    const FloatS reusedExpectedDataEvmRmsDb = -126.784; 
    const FloatS reusedExpectedBurstStart = 0; 
    const FloatS reusedExpectedFrameStart = 0; 
    const FloatS reusedExpectedFrameStop =  66800; 
    const FloatS reusedExpectedFrameDuration =  66800; 
    const FloatS reusedExpectedSyncPeakLoc = 2400; 
    const FloatS reusedExpectedSyncCorrelationPercentage = 100.0; 
    const FloatS reusedExpectedNumSymbolsTotal = 26; 
    const FloatS reusedExpectedNumPreambleSymbols = 10; 
    const FloatS reusedExpectedNumDataSymbols = 16; 
    const FloatS reusedExpectedFreqError = -3.14407e-06; 
    const FloatS reusedExpectedSymbolClockError = -4.18405e-08; 
    const FloatS reusedExpectedQuadratureError = -5.38993e-16; 
    const FloatS reusedExpectedGainImbalanceError = 1.9119e-08; 
    const FloatS reusedExpectedTimeDelay = 3.68e-05; 
    const FloatS reusedExpectedevmVsSymbolSize = 16; 
    const FloatS reusedExpectedconstellationSize = 64800; 
    const FloatS reusedExpectedpilotMagVsSymbolSize = 16; 
    const FloatS reusedExpectedpilotPhaseVsSymbolResultSize = 16; 
    const FloatS reusedExpectedchannelMagResponseResultSize = 2024; 
    const FloatS reusedExpectedEvmVsSymbolDotProduct = 7.32681; 
    const FloatS reusedExpectedConstellationDotProduct = 31874.8; 
    const FloatS reusedExpectedPilotMagVsSymbolDotProduct = 16; 
    const FloatS reusedExpectedPilotPhaseVsSymbolResultDotProduct = 2.33302e-13; 
    const FloatS reusedExpectedChannelMagResponseResultSizeDotProduct = 8.49112e+06; 

    evalTestResults(rmsEvmPercent, reusedExpectedrmsEvmPercent, expectedrmsEvmPercentDelta, localTMResult, "rmsEvmPercent");
    evalTestResults(rmsEvmDb, reusedExpectedrmsEvmDb, expectedrmsEvmDbDelta, localTMResult, "rmsEvmDb");
    evalTestResults(peakSymbolEvm, reusedExpectedpeakSymbolEvm, expectedpeakSymbolEvmDelta, localTMResult, "peakSymbolEvm");
    evalTestResults(peakSymbolEvmDb, reusedExpectedpeakSymbolEvmDb, expectedpeakSymbolEvmDbDelta, localTMResult, "peakSymbolEvmDb");
    evalTestResults(evmVsSymbolSize, reusedExpectedevmVsSymbolSize, expectedevmVsSymbolSizeDelta, localTMResult, "evmVsSymbolSize");
    evalTestResults(constellationSize, reusedExpectedconstellationSize, expectedconstellationSizeDelta, localTMResult, "constellationSize");
    evalTestResults(pilotMagVsSymbolSize, reusedExpectedpilotMagVsSymbolSize, expectedpilotMagVsSymbolSizeDelta, localTMResult, "pilotMagVsSymbolSize");
    evalTestResults(pilotPhaseVsSymbolResultSize, reusedExpectedpilotPhaseVsSymbolResultSize, expectedpilotPhaseVsSymbolResultSizeDelta, localTMResult, "pilotPhaseVsSymbolResultSize");
    evalTestResults(channelMagResponseResultSize, reusedExpectedchannelMagResponseResultSize, expectedchannelMagResponseResultSizeDelta, localTMResult, "channelMagResponseResultSize");
    evalTestResults(peakSymbolEvmLoc, reusedExpectedpeakSymbolEvmLoc, expectedpeakSymbolEvmLocDelta, localTMResult, "peakSymbolEvmLoc");
    evalTestResults(burstStart, reusedExpectedBurstStart, expectedBurstStartDelta, localTMResult, "burstStart");
    evalTestResults(frameStart, reusedExpectedFrameStart, expectedFrameStartDelta, localTMResult, "frameStart");
    evalTestResults(frameStop, reusedExpectedFrameStop, expectedFrameStopDelta, localTMResult, "frameStop");
    evalTestResults(frameDuration, reusedExpectedFrameDuration, expectedFrameDurationDelta, localTMResult, "frameDuration");
    evalTestResults(syncPeakLoc, reusedExpectedSyncPeakLoc, expectedSyncPeakLocDelta, localTMResult, "syncPeakLoc");
    evalTestResults(syncCorrelationPercentage, reusedExpectedSyncCorrelationPercentage, expectedSyncCorrelationPercentageDelta, localTMResult, "syncCorrelationPercentage");
    evalTestResults(numSymbolsTotal, reusedExpectedNumSymbolsTotal, expectedNumSymbolsTotalDelta, localTMResult, "numSymbolsTotal");
    evalTestResults(numPreambleSymbols, reusedExpectedNumPreambleSymbols, expectedNumPreambleSymbolsDelta, localTMResult, "numPreambleSymbols");
    evalTestResults(numDataSymbols, reusedExpectedNumDataSymbols, expectedNumDataSymbolsDelta, localTMResult, "numDataSymbols");
    evalTestResults(freqError, reusedExpectedFreqError, expectedFreqErrorDelta, localTMResult, "freqError");
    evalTestResults(symbolClockError, reusedExpectedSymbolClockError, expectedSymbolClockErrorDelta, localTMResult, "symbolClockError");
    evalTestResults(quadratureError, reusedExpectedQuadratureError, expectedQuadratureErrorDelta, localTMResult, "quadratureError");
    evalTestResults(gainImbalanceError, reusedExpectedGainImbalanceError, expectedGainImbalanceErrorDelta, localTMResult, "gainImbalanceError");
    evalTestResults(timeDelay, reusedExpectedTimeDelay, expectedTimeDelayDelta, localTMResult, "timeDelay");
    evalTestResults(pilotEvmRmsDb, reusedExpectedPilotEvmRmsDb, expectedPilotEvmRmsDbDelta, localTMResult, "pilotEvmRmsDb");
    evalTestResults(dataEvmRmsDb, reusedExpectedDataEvmRmsDb, expectedDataEvmRmsDbDelta, localTMResult, "dataEvmRmsDb");
    evalTestResults(evmVsSymbolDotProduct, reusedExpectedEvmVsSymbolDotProduct, evmVsSymbolDotProductDelta, localTMResult, "evmVsSymbolDotProduct");
    evalTestResults(constellationDotProduct, reusedExpectedConstellationDotProduct, constellationDotProductDelta, localTMResult, "constellationDotProduct");
    evalTestResults(pilotMagVsSymbolDotProduct, reusedExpectedPilotMagVsSymbolDotProduct, pilotMagVsSymbolDotProductDelta, localTMResult, "pilotMagVsSymbolDotProduct");
    evalTestResults(pilotPhaseVsSymbolResultDotProduct, reusedExpectedPilotPhaseVsSymbolResultDotProduct, pilotPhaseVsSymbolResultDotProductDelta, localTMResult, "pilotPhaseVsSymbolResultDotProduct");
    evalTestResults(channelMagResponseResultSizeDotProduct, reusedExpectedChannelMagResponseResultSizeDotProduct, channelMagResponseResultSizeDotProductDelta, localTMResult, "channelMagResponseResultSizeDotProduct");

    if(localTMResult == TM_FAIL)
        std::cout<<"WlanTxCalcUnisonBasicTest() FAILED!"<<std::endl;

    VSA.HW.ClearCalcs();

    return(localTMResult);
}

enum WLANTXRESULTSENUM{RMS_EVM_DB, FREQ_ERROR, GAIN_IMBALANCE_ERROR, QUADRATURE_ERROR, IQ_SKEW, RMS_EVM_PERCENT, PEAK_SYMBOL_EVM, 
    PEAK_SYMBOL_EVM_DB, PEAK_SYMBOL_EVM_LOC, PILOT_EVM_RMS_DB, DATA_EVM_RMS_DB, BURST_START, FRAME_START, FRAME_STOP, FRAME_DURATION, 
    SYNC_PEAK_LOC, SYNC_CORRELATION_PERCENTAGE, NUM_SYMBOLS_TOTAL, NUM_PREAMBLE_SYMBOLS, NUM_DATA_SYMBOLS, SYMBOL_CLOCK_ERROR, TIME_DELAY, 
    EVM_VS_SYMBOL_SIZE, CONSTELLATION_SIZE, PILOT_MAG_VS_SYMBOL_SIZE, PILOT_PHASE_VS_SYMBOL_SIZE, CHANNEL_MAG_RESPONSE_SIZE,
    EVM_VS_SYMBOL_DOT_PRODUCT, CONSTELLATION_DOT_PRODUCT, PILOT_MAG_VS_SYMBOL_DOT_PRODUCT, PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT, CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT, MOD_SCHEME};

void evalTestResultsUsingMaps(const std::map<WLANTXRESULTSENUM, FloatM> resultsMap, 
                        const std::map<WLANTXRESULTSENUM, FloatS>  expectedResultsMap, 
                        const std::map<WLANTXRESULTSENUM, FloatS>  expectedDeltaResultsMap, 
                        TMResultM &localTMResult,
                        const std::vector<std::string> &wlanTxEnumTagsVec){
        std::streamsize originalPrecision = std::cout.precision();
        std::cout<<std::setprecision(10);
        
        for(auto const &result : resultsMap){
            evalTestResults(result.second, expectedResultsMap.at(result.first), expectedDeltaResultsMap.at(result.first), localTMResult, wlanTxEnumTagsVec.at(result.first));

            //debug (use these to print results when adding new waveforms to this unit test)
            // std::cout<<"Result ["<<wlanTxEnumTagsVec[result.first]<<"]: "<<result.second<<" Expected: "<<expectedResultsMap.at(result.first)<<" Delta: "<<expectedDeltaResultsMap.at(result.first)<<std::endl;
            // std::cout<<"expectedResultsMap["<< wlanTxEnumTagsVec[result.first] <<"] = "<< result.second[SITE_1] <<"; deltaExpectedResultsMap["<< wlanTxEnumTagsVec[result.first] <<"] = 0.001 ;"<<std::endl;
        }
        std::cout<<std::setprecision(originalPrecision); //restoring precision
}


TMResultM WlanIot_Test_WlanTxCalcUnisonIqImpairments(){
   TMResultM  globalTMResult(TM_PASS); 
   TMResultM  localTMResult(TM_PASS); 

    std::vector<StringS> tempWaveNameVec;
    std::vector<DOT11AX_PPDU_FORMAT>tempFrameType;
    std::vector<DOT11AX_SIGNAL_BANDWIDTH>tempBw;
    std::vector<DOT11_MAPPING>modScheme;
    std::vector<DOT11AX_CYCLIC_PREFIX_INTERVAL>cpLength;
    std::vector<DOT11AX_HE_LTF_LENGTH>ltfLength;

    std::map<WLANTXRESULTSENUM, FloatM>              resultsMap;
    std::map<WLANTXRESULTSENUM, FloatS>      expectedResultsMap;
    std::map<WLANTXRESULTSENUM, FloatS> deltaExpectedResultsMap;
    
    std::vector<std::map<WLANTXRESULTSENUM, FloatS>>tempExpectedResultsMapVec;
    std::vector<std::map<WLANTXRESULTSENUM, FloatS>>tempDeltaExpectedResultsMapVec;

    std::vector<std::string> wlanTxEnumTagsVec = {"RMS_EVM_DB", "FREQ_ERROR", "GAIN_IMBALANCE_ERROR", "QUADRATURE_ERROR", "IQ_SKEW", "RMS_EVM_PERCENT", "PEAK_SYMBOL_EVM",
    "PEAK_SYMBOL_EVM_DB", "PEAK_SYMBOL_EVM_LOC", "PILOT_EVM_RMS_DB", "DATA_EVM_RMS_DB", "BURST_START", "FRAME_START", "FRAME_STOP", "FRAME_DURATION",
    "SYNC_PEAK_LOC", "SYNC_CORRELATION_PERCENTAGE", "NUM_SYMBOLS_TOTAL", "NUM_PREAMBLE_SYMBOLS", "NUM_DATA_SYMBOLS", "SYMBOL_CLOCK_ERROR", "TIME_DELAY",
    "EVM_VS_SYMBOL_SIZE", "CONSTELLATION_SIZE", "PILOT_MAG_VS_SYMBOL_SIZE", "PILOT_PHASE_VS_SYMBOL_SIZE", "CHANNEL_MAG_RESPONSE_SIZE",
    "EVM_VS_SYMBOL_DOT_PRODUCT", "CONSTELLATION_DOT_PRODUCT", "PILOT_MAG_VS_SYMBOL_DOT_PRODUCT", "PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT", "CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT", "MOD_SCHEME"};

    // Modulation Scheme results: 0 = QBPSK / 1 = BPSK / 2 = QPSK / 3 = 16QAM / 4 = 64QAM / 5 = 256QAM / 6 = 1024QAM

    /// ### waveform list ### ///
    // Legacy 20M
    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/noImpairments/dot11ac_legacy_mcs0_bw20MHz_fs250MHz_ref20MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(NON_HT); tempBw.emplace_back(BW_20); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -160.907; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 2.17421e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = -1.73489e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -1.72484e-16; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -2.94667e-13; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 9.00803e-07; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 1.20305e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -158.394; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -163.069; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -160.768; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 5; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 20; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.69818e-14; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 9.6e-06; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 2120; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 52; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.181688; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1040; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 20; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.79629e-28; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 183261.6547; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);


    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ac_legacy_mcs0_bw20MHz_fs250MHz_ref20MHz_seed1_100us_90pct_cp40_Ferr2000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(NON_HT); tempBw.emplace_back(BW_20); modScheme.emplace_back(MOD_BPSK);cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -20.8401; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 64.8522; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 9.07807; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.73699; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.2315; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 13; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -18.2254; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.1498; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 5; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 20; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.34823e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 9.60002e-06; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 2120; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 52; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1745787.547; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1052.118793; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 20.2978; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.12644e-11; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 184808.3569; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/freqErrOnly/dot11ac_legacy_mcs0_bw20MHz_fs250MHz_ref20MHz_seed1_100us_90pct_cp40_Ferr2000_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(NON_HT); tempBw.emplace_back(BW_20); modScheme.emplace_back(MOD_BPSK);cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -157.566; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = -3.02157e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -1.15813e-08; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -1.48038e-05; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 1.32339e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 1.69751e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -155.404; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -160.59; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -157.388; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 5; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 20; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.35811e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 9.6e-06; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 2120; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 52; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.269141; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1040; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 20; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 6.77212e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 183261.6552; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/gainImbOnly/dot11ac_legacy_mcs0_bw20MHz_fs250MHz_ref20MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1.1294625_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(NON_HT); tempBw.emplace_back(BW_20); modScheme.emplace_back(MOD_BPSK);cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -20.8685; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 1.92499e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05744; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 2.84043e-16; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 9.07903e-13; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 9.04842; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.7051; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.26; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 13; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -18.2537; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.1782; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 5; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 20; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -2.00155e-14; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 9.6e-06; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 2120; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 52; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1740084.701; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1052.121312; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 20.2979; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.5857e-28; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 184808.5916; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/quadErrOnly/dot11ac_legacy_mcs0_bw20MHz_fs250MHz_ref20MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0.5_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(NON_HT); tempBw.emplace_back(BW_20); modScheme.emplace_back(MOD_BPSK);cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -43.7795; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 1.67641e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = -4.58198e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.5; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 6.04996e-06; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.647183; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.6899; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -43.2243; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 13; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -41.1831; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -44.0861; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 5; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 20; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.01515e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 9.6e-06; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 2120; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 52; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 124524.5037; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1040; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 20; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 2.96691e-13; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 183261.6547; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/skewOnly/dot11ac_legacy_mcs0_bw20MHz_fs250MHz_ref20MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(NON_HT); tempBw.emplace_back(BW_20); modScheme.emplace_back(MOD_BPSK);cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -58.0056; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -1.67585e-06; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = -8.59435e-09; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 8.4227e-08; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 64.8522; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.125812; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.141418; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -56.9899; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 19; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -55.4398; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -58.3073; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 5; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 20; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -2.89765e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 9.60002e-06; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 2120; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 52; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 24148.4048; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1040; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 20; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.13723e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 183261.6574; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);
    
    // // HT_MM 40M
    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/noImpairments/dot11ac_ht-mixed_mcs0_bw40MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HT_MM); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_QBPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -157.17; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -1.31553e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 8.26276e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -5.62175e-07; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 1.38511e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 1.61996e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -155.81; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 8; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -158.819; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -157.095; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24997; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24997; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 9; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 16; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -9.00413e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.2776e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 16; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 3744; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 16; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 16; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 116; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.223004; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1824; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 16; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 8.35097e-13; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 553043.1087; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 0; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ac_ht-mixed_mcs0_bw40MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr2000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HT_MM); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_QBPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -20.7397; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 50.2493; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 9.18369; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 10.6953; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -19.4162; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 15; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -24.7881; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -20.5958; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24997; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24997; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 9; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 16; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.00022587; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.2776e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 16; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 3744; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 16; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 16; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 116; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1488712.216; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1823.637229; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15.9616; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 86.0667; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 552345; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 0; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/freqErrOnly/dot11ac_ht-mixed_mcs0_bw40MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr2000_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HT_MM); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_QBPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -154.026; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.0599e-07; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 7.12695e-06; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 1.98938e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 2.59889e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -151.704; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 14; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -157.18; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -153.903; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24997; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24997; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 9; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 16; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -6.02731e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.2776e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 16; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 3744; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 16; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 16; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 116; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.321239; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1824; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 16; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.15333e-11; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 553043.1091; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 0; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/gainImbOnly/dot11ac_ht-mixed_mcs0_bw40MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1.1294625_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HT_MM); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_QBPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -20.7542; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -1.49145e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05744; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -2.25944e-06; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 9.16833; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 10.7003; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -19.412; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 15; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -24.8465; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -20.6094; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24997; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24997; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 9; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 16; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -2.03527e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.2776e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 16; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 3744; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 16; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 16; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 116; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1486234.145; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1824; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 16; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 86.0721; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 552691.951; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 0; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/quadErrOnly/dot11ac_ht-mixed_mcs0_bw40MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0.5_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HT_MM); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_QBPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -44.4898; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -1.31132e-16; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 8.19224e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.5; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 8.47872e-06; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.596359; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.703024; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -43.0606; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -45.9398; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -44.4219; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24997; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24997; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 9; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 16; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -4.48497e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.2776e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 16; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 3744; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 16; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 16; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 116; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 95737.92422; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1823.641049; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15.9656; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 8.2628e-13; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 552758.2419; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 0; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/skewOnly/dot11ac_ht-mixed_mcs0_bw40MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HT_MM); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_QBPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -52.1291; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 1.19001e-05; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 8.34203e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.021559; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 49.0152; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.247483; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.293538; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -50.6467; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 2; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -53.6163; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -52.0597; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24997; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24997; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 9; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 16; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -6.38476e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.2776e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 16; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 3744; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 16; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 16; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 116; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 39636.31962; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1824.022345; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 16.0001; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 8.07749e-13; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 553015.4788; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 0; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);
    
    // //HT_GF 40M 
    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/noImpairments/dot11ac_ht-greenfield_mcs0_bw40MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HT_GF); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_QBPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -155.908; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 2.32778e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 7.32446e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -3.2218e-06; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 1.60173e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 1.97034e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -154.109; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 5; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -158.862; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -155.791; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24997; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24997; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 6; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 19; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -2.16321e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 9.57598e-06; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 19; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 4446; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 19; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 19; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 116; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.307194; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 2166; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 19; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 3.69852e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 534345.1286; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 0; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ac_ht-greenfield_mcs0_bw40MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr2000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HT_GF); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_QBPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -20.4698; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 55.1954; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 9.47345; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 10.9904; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -19.1798; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 2; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -24.7911; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -20.3204; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24997; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24997; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 6; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 19; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.17627e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 9.576e-06; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 19; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 4446; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 19; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 19; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 116; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1827571.139; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 2165.492689; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 18.9683; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 102.204; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 535554.3947; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 0; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/freqErrOnly/dot11ac_ht-greenfield_mcs0_bw40MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr2000_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HT_GF); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_QBPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -152.723; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 6.79791e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -1.16833e-05; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 2.31129e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 2.95989e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -150.574; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 10; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -155.598; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -152.608; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24997; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24997; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 6; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 19; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -2.90179e-08; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 9.57598e-06; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 19; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 4446; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 19; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 19; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 116; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.442599; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 2166; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 19; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 4.2029e-11; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 534345.1288; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 0; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/gainImbOnly/dot11ac_ht-greenfield_mcs0_bw40MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1.1294625_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HT_GF); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_QBPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -20.4884; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 9.66676e-15; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05744; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 1.02559e-06; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 9.45325; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 10.9936; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -19.1772; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 2; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -24.8465; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -20.3382; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24997; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24997; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 6; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 19; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.25634e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 9.57598e-06; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 19; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 4446; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 19; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 19; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 116; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1823746.628; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 2166; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 19; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 102.211; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 535316.8786; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 0; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/quadErrOnly/dot11ac_ht-greenfield_mcs0_bw40MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0.5_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HT_GF); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_QBPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -44.1824; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2.44235e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 7.78829e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.5; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 6.80683e-06; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.617848; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.702148; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -43.0714; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 2; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -45.944; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -44.1026; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24997; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24997; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 6; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 19; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.54222e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 9.57598e-06; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 19; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 4446; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 19; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 19; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 116; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 118260.7101; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 2165.502155; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 18.9716; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 7.25118e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 534404.8926; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 0; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/skewOnly/dot11ac_ht-greenfield_mcs0_bw40MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HT_GF); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_QBPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -51.7711; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -1.75992e-06; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 6.8626e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.004439; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 53.7708; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.257895; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.30802; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -50.2284; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 13; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -53.4748; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -51.6936; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24997; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24997; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 6; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 19; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -2.49852e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 9.57601e-06; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 19; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 4446; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 19; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 19; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 116; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 49257.1811; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 2166.028815; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 19.0001; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 4.3708e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 534344.6843; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 0; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);
    
    // //VHT20
    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/noImpairments/dot11ac_vht_mcs0_bw20MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_20); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -160.267; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 2.99303e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = -4.55153e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -7.12594e-33; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 1.74418e-15; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 9.6973e-07; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 1.14494e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -158.824; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 13; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -160.118; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -160.279; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -2.14548e-14; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.28e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 1710; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 56; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.14462; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 840; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.95988e-28; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 200865.1168; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ac_vht_mcs0_bw20MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr2000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_20); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -21.0408; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 54.0811; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.87079; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.81272; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.1642; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 11; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.5353; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.0049; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.157156; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.28e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 1710; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 56; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1331445.876; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 867.619; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15.1042; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 7.96531e-13; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 202862.5425; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/freqErrOnly/dot11ac_vht_mcs0_bw20MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr2000_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_20); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -157.447; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = -8.3312e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 4.18962e-08; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 9.2404e-06; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 1.34166e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 1.57655e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -156.046; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 2; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -157.453; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -157.447; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -5.6786e-09; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.28e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 1710; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 56; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.200743; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 840; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.23164e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 200865.1169; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/gainImbOnly/dot11ac_vht_mcs0_bw20MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1.1294625_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_20); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -21.0692; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 2.64996e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05744; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 3.35109e-16; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 9.86362e-13; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.84176; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.78044; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.1928; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 11; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.5637; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.0334; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -2.09537e-14; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.28e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 1710; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 56; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1327087.77; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 867.623; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15.1043; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 2.2658e-28; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 202862.6718; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/quadErrOnly/dot11ac_vht_mcs0_bw20MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0.5_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_20); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -44.071; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 5.01516e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = -6.29547e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.5; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 2.68416e-06; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.625818; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.705641; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -43.0283; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 11; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -44.493; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -44.0402; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -2.49618e-06; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.28e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 1710; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 56; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 93848.88787; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 840; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.75325e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 200865.1167; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/skewOnly/dot11ac_vht_mcs0_bw20MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_20); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -57.9951; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -1.05387e-06; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = -3.99314e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 6.56484e-08; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 54.0811; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.125964; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.151363; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -56.3996; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -58.7498; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -57.9421; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.157155; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.28e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 1710; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 56; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 18796.93868; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 840; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.28404e-13; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 200865.1172; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);
    
    // // VHT40
    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/noImpairments/dot11ac_vht_mcs0_bw40MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_QBPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -156.701; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -1.48945e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 5.67178e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -1.04359e-05; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 1.46193e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 1.7307e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -155.236; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 5; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -157.63; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -156.655; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24997; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24997; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.20078e-06; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.2776e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 3510; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 116; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.220049; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1710; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 8.04806e-13; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 541285.5278; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 0; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ac_vht_mcs0_bw40MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr2000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_QBPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -20.4691; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 55.086; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 9.47427; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 10.9903; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -19.1798; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 2; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -24.7899; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -20.3196; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24997; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24997; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -7.06832e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.2776e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 3510; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 116; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1442197.433; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1709.521169; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 14.9681; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 80.6874; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 543965.9385; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 0; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/freqErrOnly/dot11ac_vht_mcs0_bw40MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr2000_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_QBPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -154.41; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 6.68257e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -6.74705e-06; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 1.9033e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 2.05394e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -153.748; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 14; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -157.367; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -154.292; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24997; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24997; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -9.40783e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.2776e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 3510; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 116; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.289242; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1710; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 3.19623e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 541285.5264; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 0; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/gainImbOnly/dot11ac_vht_mcs0_bw40MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1.1294625_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_QBPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -20.4852; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -1.71001e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05744; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -2.07377e-05; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 9.45676; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 10.9936; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -19.1772; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 2; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -24.8465; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -20.3349; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24997; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24997; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.06519e-06; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.2776e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 3510; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 116; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1439538.376; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1710; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 80.6926; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 543906.8922; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 0; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/quadErrOnly/dot11ac_vht_mcs0_bw40MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0.5_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_QBPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -44.1793; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 5.82425e-15; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 7.99689e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.5; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -2.00614e-05; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.618063; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.702148; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -43.0714; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 2; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -45.9413; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -44.0996; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24997; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24997; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.67349e-06; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.2776e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 3510; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 116; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 93382.87058; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1709.537241; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 14.9714; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 2.30975e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 541406.1002; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 0; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/skewOnly/dot11ac_vht_mcs0_bw40MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_QBPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -51.7989; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2.00722e-07; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 7.04468e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.004795; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 53.6721; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.257071; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.30802; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -50.2284; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 13; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -54.0775; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -51.7015; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24997; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24997; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -9.34121e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.2776e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 3510; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 116; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 38811.58927; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1710.022597; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15.0001; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.17786e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 541290.1588; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 0; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);
    
    // //VHT80
    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/noImpairments/dot11ac_vht_mcs0_bw80MHz_fs250MHz_ref80MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_80); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -154.426; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 4.23399e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.62023e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 4.61354e-15; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -1.80296e-12; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 1.89976e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 2.08395e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -153.622; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 8; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -154.042; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -154.44; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24998; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24998; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2398; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -9.04443e-16; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.2784e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 7350; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 244; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.284193; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 3630; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 3.36078e-28; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 729016.9765; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ac_vht_mcs0_bw80MHz_fs250MHz_ref80MHz_seed1_100us_90pct_cp40_Ferr2000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_80); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -21.0964; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 56.5219; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.8141; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.38752; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.549; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 14; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.1895; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.0933; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24998; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24998; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2398; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.241543; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.2784e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 7350; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 244; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1321407.07; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 3678.751506; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15.0151; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.558105; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 732892.4607; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/freqErrOnly/dot11ac_vht_mcs0_bw80MHz_fs250MHz_ref80MHz_seed1_100us_90pct_cp40_Ferr2000_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_80); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -150.995; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 8.37322e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -1.30485e-07; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -6.51239e-07; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 2.82004e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 3.03159e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -150.367; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 8; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -149.931; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -151.036; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24998; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24998; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2398; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -2.87015e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.2784e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 7350; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 244; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.420465; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 3630; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.0817e-11; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 729016.9772; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/gainImbOnly/dot11ac_vht_mcs0_bw80MHz_fs250MHz_ref80MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1.1294625_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_80); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -21.1469; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 3.74867e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05744; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 6.63433e-15; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -8.31004e-13; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.76302; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.33786; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.5951; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 14; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.2291; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.1441; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24998; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24998; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2398; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.76853e-15; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.2784e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 7350; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 244; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1313685.619; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 3678.76; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15.0151; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 2.07026e-28; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 732347.9574; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/quadErrOnly/dot11ac_vht_mcs0_bw80MHz_fs250MHz_ref80MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0.5_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_80); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -43.2229; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 1.21983e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = -6.95773e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.5; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 2.87077e-06; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.690013; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.811801; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -41.811; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 1; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -45.3473; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -43.1658; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24998; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24998; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2398; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -4.74666e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.2784e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 7350; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 244; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 103641.3614; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 3630; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.4375; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 729620.2682; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);
    
    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/skewOnly/dot11ac_vht_mcs0_bw80MHz_fs250MHz_ref80MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_80); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -45.2042; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 2.54404e-05; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = -7.88896e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -1.85687e-07; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 56.5219; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.549273; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.612231; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -44.2617; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 5; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -44.7018; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -45.2225; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 24998; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 24998; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2398; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.241543; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.2784e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 7350; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 244; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 82043.36762; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 3630; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 3.62023e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 728889.3138; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);
    
    // //VHT160
    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/noImpairments/dot11ac_vht_mcs0_bw160MHz_fs250MHz_ref160MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_160); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -151.191; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 2.71384e-15; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.56773e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -2.3716e-15; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -2.09051e-14; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 2.75721e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 2.93408e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -150.651; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -150.821; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -151.204; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.77443e-15; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.28e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 15030; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 500; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.412734; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 7260; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 6.62279e-29; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 3133542.364; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ac_vht_mcs0_bw160MHz_fs250MHz_ref160MHz_seed1_100us_90pct_cp40_Ferr2000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_160); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -21.241; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 53.549; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.66858; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.42533; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.5141; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 9; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.1345; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.2447; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.206108; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.28e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 15030; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 500; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1298677.95; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 7369.964095; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15.0151; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.558102; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 3145469.783; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/freqErrOnly/dot11ac_vht_mcs0_bw160MHz_fs250MHz_ref160MHz_seed1_100us_90pct_cp40_Ferr2000_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_160); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X);
    expectedResultsMap[RMS_EVM_DB] = -148.26; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 5.39147e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -3.19481e-07; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -5.77876e-07; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 3.8636e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 4.01869e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -147.918; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 9; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -147.655; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -148.282; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.09372e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.28e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 15030; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 500; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.577885; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 7260; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 8.65434e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 3133542.36; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/gainImbOnly/dot11ac_vht_mcs0_bw160MHz_fs250MHz_ref160MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1.1294625_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_160); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -21.3462; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 2.40277e-15; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05744; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -3.33267e-15; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -9.74143e-15; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.56423; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.29942; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.6309; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 9; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.2291; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.3503; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -3.89759e-15; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.28e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 15030; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 500; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1282996.093; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 7369.982814; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15.0151; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.53587e-28; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 3146560.291; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/quadErrOnly/dot11ac_vht_mcs0_bw160MHz_fs250MHz_ref160MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0.5_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_160); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -43.4126; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 4.29696e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.92615e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.5; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 1.46473e-06; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.675106; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.799684; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -41.9416; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 9; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -45.3473; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -43.3595; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -3.87361e-08; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.28e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 15030; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 500; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 101220.2281; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 7260; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.4375; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 3132492.2; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/skewOnly/dot11ac_vht_mcs0_bw160MHz_fs250MHz_ref160MHz_seed1_100us_90pct_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_160); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -39.142; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -0.000165499; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = -1.94055e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -5.85074e-08; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 53.549; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 1.10382; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 1.20882; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -38.3527; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 9; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -38.8801; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -39.1513; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.206108; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.28e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 15030; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 500; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 165243.5322; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 7260; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.07746e-10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 3133558.477; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);
    
    // //HE20
    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/noImpairments/dot11ax_hesu_mcs0_bw20MHz_ltf4x_gi0p8us_fs250MHz_ref20MHz_seed1_185.6us_200us_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_20); modScheme.emplace_back(MOD_BPSK);cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -160.074; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -1.76439e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = -1.85855e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -1.61137e-15; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -9.08777e-12; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 9.91521e-07; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 1.09267e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -159.23; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 6; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -160.292; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -160.067; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 46400; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 46400; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.7224e-15; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 4900; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 244; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.0990477; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 2420; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 4.73245e-29; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 703425.2462; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ax_hesu_mcs0_bw20MHz_ltf4x_gi0p8us_fs250MHz_ref20MHz_seed1_185.6us_200us_cp40_Ferr2000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_20); modScheme.emplace_back(MOD_BPSK);cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -21.1297; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 57.9693; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.78041; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.33545; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.5973; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 5; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -20.684; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.1458; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 46400; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 46400; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.0380018; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68001e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 4900; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 244; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 875574.4283; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 2467.08; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 9.72555; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.239186; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 711992.4275; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/freqErrOnly/dot11ax_hesu_mcs0_bw20MHz_ltf4x_gi0p8us_fs250MHz_ref20MHz_seed1_185.6us_200us_cp40_Ferr2000_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_20); modScheme.emplace_back(MOD_BPSK);cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -157.121; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = -5.12485e-09; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 1.25955e-07; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 2.94745e-06; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 1.39299e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 1.49786e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -156.491; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 6; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -157.869; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -157.098; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 46400; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 46400; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -3.53008e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 4900; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 244; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.139499; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 2420; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.50682e-13; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 703425.2471; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/gainImbOnly/dot11ax_hesu_mcs0_bw20MHz_ltf4x_gi0p8us_fs250MHz_ref20MHz_seed1_185.6us_200us_cp40_Ferr0_snr100_magslope0_gainImb1.1294625_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_20); modScheme.emplace_back(MOD_BPSK);cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -21.1609; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -1.56215e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05744; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -1.48381e-15; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -8.03996e-12; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.74897; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.30464; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.626; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 5; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -20.7089; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.1772; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 46400; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 46400; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.54924e-15; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 4900; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 244; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 872416.2203; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 2467.087157; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 9.72553; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 4.45499e-29; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 711914.5095; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/quadErrOnly/dot11ax_hesu_mcs0_bw20MHz_ltf4x_gi0p8us_fs250MHz_ref20MHz_seed1_185.6us_200us_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0.5_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_20); modScheme.emplace_back(MOD_BPSK);cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -43.6114; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 1.30137e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.28528e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.5; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 9.52429e-07; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.659823; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.795604; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -41.9861; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -44.4161; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -43.5864; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 46400; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 46400; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -3.47406e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 4900; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 244; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 65835.49086; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 2420; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.1875; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 703508.1347; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/skewOnly/dot11ax_hesu_mcs0_bw20MHz_ltf4x_gi0p8us_fs250MHz_ref20MHz_seed1_185.6us_200us_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_20); modScheme.emplace_back(MOD_BPSK);cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -57.0828; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -6.07578e-06; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = -1.29353e-07; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -5.48707e-08; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 57.9693; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.139913; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.144292; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -56.8152; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 4; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -55.1091; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -57.1691; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 46400; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 46400; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.0380021; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68001e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 4900; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 244; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 13848.09848; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 2420; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 4.96745e-13; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 703431.3258; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);
    
    // //HE40
    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/noImpairments/dot11ax_hesu_mcs0_bw40MHz_ltf4x_gi0p8us_fs250MHz_ref40MHz_seed1_185.6us_200us_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -156.816; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 3.91878e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 2.82709e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -7.85823e-16; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 4.41439e-13; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 1.44279e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 1.48574e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -156.561; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 1; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -157.697; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -156.789; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 46397; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 46397; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -7.88041e-16; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.6776e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 9780; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 488; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.144705; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 4840; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 6.86363e-29; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 1374451.388; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ax_hesu_mcs0_bw40MHz_ltf4x_gi0p8us_fs250MHz_ref40MHz_seed1_185.6us_200us_cp40_Ferr2000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -21.2602; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 54.2198; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.64948; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.14669; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.7747; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 2; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.083; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.2664; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 46397; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 46397; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.0119627; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.6776e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 9780; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 488; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 863587.8952; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 4926.114312; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 9.71804; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.239187; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 1382340.207; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/freqErrOnly/dot11ax_hesu_mcs0_bw40MHz_ltf4x_gi0p8us_fs250MHz_ref40MHz_seed1_185.6us_200us_cp40_Ferr2000_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -153.863; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 5.81026e-09; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -2.9381e-08; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -1.69866e-06; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 2.02697e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 2.11058e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -153.512; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 2; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -153.985; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -153.859; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 46397; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 46397; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.71831e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.6776e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 9780; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 488; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.202754; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 4840; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.49746e-13; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 1374451.387; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/gainImbOnly/dot11ax_hesu_mcs0_bw40MHz_ltf4x_gi0p8us_fs250MHz_ref40MHz_seed1_185.6us_200us_cp40_Ferr0_snr100_magslope0_gainImb1.1294625_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -21.2942; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2.27876e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05744; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 1.60958e-15; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 8.22012e-13; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.61572; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.11333; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.8065; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 2; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.109; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.3006; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 46397; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 46397; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.59474e-15; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.6776e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 9780; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 488; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 860194.9141; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 4926.127983; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 9.71802; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.58058e-29; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 1381003.009; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/quadErrOnly/dot11ax_hesu_mcs0_bw40MHz_ltf4x_gi0p8us_fs250MHz_ref40MHz_seed1_185.6us_200us_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0.5_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -43.7616; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 1.49797e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 3.81026e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.5; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -1.35243e-07; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.648519; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.77907; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -42.1685; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 4; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -44.8992; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -43.7275; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 46397; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 46397; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -3.05501e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.6776e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 9780; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 488; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 64765.97617; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 4840; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.1875; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 1375741.651; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/skewOnly/dot11ax_hesu_mcs0_bw40MHz_ltf4x_gi0p8us_fs250MHz_ref40MHz_seed1_185.6us_200us_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_40); modScheme.emplace_back(MOD_BPSK); cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -51.4397; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 3.11687e-05; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = -1.54695e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -7.60449e-08; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 54.2198; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.267927; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.283658; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -50.9441; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 2; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -52.2471; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -51.4146; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 46397; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 46397; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2397; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.0119628; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.6776e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 9780; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 488; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 26846.75082; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 4840; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 8.71471e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 1374371.133; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);
    
    // // HE80
    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/noImpairments/dot11ax_hesu_mcs9_bw80MHz_ltf1x_gi0p8us_fs250MHz_ref80MHz_seed1_176us_200us_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_80); modScheme.emplace_back(MOD_QAM256); cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_1X); 
    expectedResultsMap[RMS_EVM_DB] = -154.453; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 2.92193e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = -1.8237e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 2.35502e-16; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 2.21071e-14; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 1.89384e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 1.98304e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -154.053; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 6; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -155.159; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -154.443; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 44000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 44000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -2.01027e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 20020; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 1000; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.189559; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 9992.235333; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.83161e-13; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 1865963.388; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 5; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ax_hesu_mcs9_bw80MHz_ltf1x_gi0p8us_fs250MHz_ref80MHz_seed1_176us_200us_cp40_Ferr2000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_80); modScheme.emplace_back(MOD_QAM256); cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_1X); 
    expectedResultsMap[RMS_EVM_DB] = -23.4807; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 55.0002; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 6.69831; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 6.82769; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -23.3145; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 8; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.6332; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -23.5185; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 44000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 44000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.0136128; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 20020; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 1000; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 666846.5343; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 10155.83008; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 9.69975; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.239188; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 1860638.056; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 5; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/freqErrOnly/dot11ax_hesu_mcs9_bw80MHz_ltf1x_gi0p8us_fs250MHz_ref80MHz_seed1_176us_200us_cp40_Ferr2000_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_80); modScheme.emplace_back(MOD_QAM256); cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_1X); 
    expectedResultsMap[RMS_EVM_DB] = -151.488; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.11311e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 4.32013e-08; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -1.51951e-05; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 2.66438e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 2.76707e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -151.16; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 6; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -153.401; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -151.463; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 44000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 44000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -6.7959e-08; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 20020; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 1000; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.267166; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 9992.235338; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.67031e-11; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 1865963.408; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 5; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/gainImbOnly/dot11ax_hesu_mcs9_bw80MHz_ltf1x_gi0p8us_fs250MHz_ref80MHz_seed1_176us_200us_cp40_Ferr0_snr100_magslope0_gainImb1.1294625_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_80); modScheme.emplace_back(MOD_QAM256); cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_1X); 
    expectedResultsMap[RMS_EVM_DB] = -23.4876; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 2.58701e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05744; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 3.83736e-16; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 1.89538e-14; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 6.693; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 6.83533; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -23.3048; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 8; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.6672; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -23.5247; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 44000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 44000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -3.14481e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 20020; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 1000; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 666376.1193; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 10155.58908; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 9.69973; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 2.65045e-13; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 1857370.427; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 5; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/quadErrOnly/dot11ax_hesu_mcs9_bw80MHz_ltf1x_gi0p8us_fs250MHz_ref80MHz_seed1_176us_200us_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0.5_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_80); modScheme.emplace_back(MOD_QAM256); cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_1X); 
    expectedResultsMap[RMS_EVM_DB] = -44.1033; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 5.58952e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 6.11825e-09; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.5; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -2.17913e-06; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.623494; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.737415; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -42.6458; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 8; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -45.59; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -44.0828; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 44000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 44000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -2.09559e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 20020; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 1000; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 62095.5; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 9992.31; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.1875; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 1868966.934; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 5; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/skewOnly/dot11ax_hesu_mcs9_bw80MHz_ltf1x_gi0p8us_fs250MHz_ref80MHz_seed1_176us_200us_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_80); modScheme.emplace_back(MOD_QAM256); cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_1X); 
    expectedResultsMap[RMS_EVM_DB] = -45.6829; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 1.75027e-05; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = -2.47634e-07; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 1.52591e-07; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 55.0002; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.51982; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.539919; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -45.3534; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 8; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -47.1339; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -45.6628; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 44000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 44000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.013613; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 20020; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 1000; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 52090.77764; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 9992.235316; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.68911e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 1866144.117; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 5; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);
    
    // //HE160
    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/noImpairments/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi3p2us_fs250MHz_ref160MHz_seed1_212us_232us_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_160); modScheme.emplace_back(MOD_QAM1024); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -151.066; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 8.70313e-15; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 2.34146e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 3.50818e-16; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 2.88982e-14; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 2.79691e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 2.85084e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -150.901; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 1; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -151.117; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -151.066; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 53000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 53000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -7.17805e-08; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 40500; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 2024; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.279703; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 19912.29324; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.19601e-13; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 8721497.255; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 6; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi3p2us_fs250MHz_ref160MHz_seed1_212us_232us_cp40_Ferr2000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_160); modScheme.emplace_back(MOD_QAM1024); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -27.9243; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 55.0019; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 4.0159; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 4.01836; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -27.919; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 9; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.014; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -28.2108; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 53000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 53000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.0270952; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 40500; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 2024; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 388497.8466; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 20228.76371; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 9.71804; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.23918; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 8683411.895; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 6; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/freqErrOnly/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi3p2us_fs250MHz_ref160MHz_seed1_212us_232us_cp40_Ferr2000_snr100_magslope0_gainImb1_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_160); modScheme.emplace_back(MOD_QAM1024); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -148.042; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -2000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 3.17517e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -1.17386e-07; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -6.47136e-06; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 3.96168e-06; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 4.04296e-06; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -147.866; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 1; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -148.026; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -148.043; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 53000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 53000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.32142e-08; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 40500; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 2024; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.396133; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 19912.29326; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 6.55365e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 8721497.256; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 6; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/gainImbOnly/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi3p2us_fs250MHz_ref160MHz_seed1_212us_232us_cp40_Ferr0_snr100_magslope0_gainImb1.1294625_quadErr0_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_160); modScheme.emplace_back(MOD_QAM1024); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -27.9644; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 7.70555e-15; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05744; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -1.17717e-15; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 8.77795e-14; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 3.9974; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 3.97039; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -28.0233; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 9; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.109; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -28.2462; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 53000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 53000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -7.02568e-08; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 40500; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 2024; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 386934.467; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 20227.9218; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 9.71802; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 3.53538e-13; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 8681788.134; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 6; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/quadErrOnly/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi3p2us_fs250MHz_ref160MHz_seed1_212us_232us_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0.5_iqSkew0FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_160); modScheme.emplace_back(MOD_QAM1024); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -43.6592; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = 4.42534e-14; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 2.45441e-08; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.5; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 2.84861e-06; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 0.656203; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 0.74977; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -42.5014; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 8; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -44.8992; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -43.6417; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 53000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 53000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -1.37709e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 40500; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 2024; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 65494.51577; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 19912.88903; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.1875; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 8722311.907; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 6; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/skewOnly/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi3p2us_fs250MHz_ref160MHz_seed1_212us_232us_cp40_Ferr0_snr100_magslope0_gainImb1_quadErr0_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_160); modScheme.emplace_back(MOD_QAM1024); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); 
    expectedResultsMap[RMS_EVM_DB] = -39.0433; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -0.000123522; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = -1.84377e-07; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -1.4769e-08; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 55.0019; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 1.11644; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 1.15966; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -38.7134; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 9; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -39.0312; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -39.0435; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 53000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 53000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.0270953; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 40500; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 2024; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 111625.6252; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 19912.29325; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.86234e-10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 8731719.758; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 6; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    // High CFO + all impairments
    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi3p2us_fs250MHz_ref160MHz_seed1_212us_232us_cp40_Ferr300000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_160); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); modScheme.emplace_back(MOD_QAM1024); 
    expectedResultsMap[RMS_EVM_DB] = -27.8595; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -300384.8795; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.07008; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.649632; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 52.6282; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 4.04601; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 4.02636; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -27.9017; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 8; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -20.5546; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -28.1814; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 53000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 53000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.00901202; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 40500; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 2024; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 389820.5685; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 20236.45406; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 9.57543; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1853.498531; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 8683522.874; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 6; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi3p2us_fs250MHz_ref160MHz_seed1_212us_232us_cp40_Ferr200000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_160); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); modScheme.emplace_back(MOD_QAM1024); 
    expectedResultsMap[RMS_EVM_DB] = -27.9243; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -200000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564728; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 55.0019; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 4.0159; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 4.01836; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -27.919; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 9; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.014; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -28.2108; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 53000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 53000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.0270953; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 40500; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 2024; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 388497.8432; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 20228.76371; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 9.71804; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.239178; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 8683411.924; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 6; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ax_hesu_mcs11_bw160MHz_ltf4x_gi3p2us_fs250MHz_ref160MHz_seed1_212us_232us_cp40_Ferr100000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_160); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); modScheme.emplace_back(MOD_QAM1024); 
    expectedResultsMap[RMS_EVM_DB] = -27.9243; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -100000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 55.0019; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 4.0159; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 4.01836; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -27.919; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 9; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.014; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -28.2108; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 53000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 53000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.0270951; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 40500; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 2024; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 388497.8447; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 20228.76373; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 9.71804; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.23918; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 8683411.959; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 6; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ax_hesu_mcs0_bw20MHz_ltf4x_gi0p8us_fs250MHz_ref20MHz_seed1_185.6us_200us_cp40_Ferr300000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_20); cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_4X); modScheme.emplace_back(MOD_BPSK); 
    expectedResultsMap[RMS_EVM_DB] = -21.1297; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -300000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 57.9693; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.78041; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.33545; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.5973; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 5; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -20.684; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.1458; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 46400; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 46400; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.0380019; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68001e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 4900; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 244; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 875574.4304; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 2467.08; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 9.72555; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.239188; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 711992.4298; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ax_hesu_mcs0_bw20MHz_ltf4x_gi0p8us_fs250MHz_ref20MHz_seed1_185.6us_200us_cp40_Ferr200000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_20); cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_4X); modScheme.emplace_back(MOD_BPSK); 
    expectedResultsMap[RMS_EVM_DB] = -21.1297; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -200000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 57.9693; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.78041; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.33545; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.5973; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 5; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -20.684; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.1458; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 46400; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 46400; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.0380018; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68001e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 4900; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 244; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 875574.4281; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 2467.08; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 9.72555; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.239187; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 711992.4243; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ax_hesu_mcs0_bw20MHz_ltf4x_gi0p8us_fs250MHz_ref20MHz_seed1_185.6us_200us_cp40_Ferr100000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_20); cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_4X); modScheme.emplace_back(MOD_BPSK); 
    expectedResultsMap[RMS_EVM_DB] = -21.1297; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -100000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 57.9693; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.78041; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.33545; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.5973; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 5; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -20.684; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.1458; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 46400; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 46400; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.0380019; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.68001e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 4900; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 244; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 875574.4313; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 2467.08; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 9.72555; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.239188; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 711992.4231; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ac_vht_mcs0_bw160MHz_fs250MHz_ref160MHz_seed1_100us_90pct_cp40_Ferr300000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_160); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); modScheme.emplace_back(MOD_BPSK); 
    expectedResultsMap[RMS_EVM_DB] = -21.241; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -300000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 53.549; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.66858; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.42533; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.5141; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 9; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.1345; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.2447; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.206108; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.28e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 15030; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 500; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1298677.953; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 7369.964128; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15.0151; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.558102; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 3145469.788; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ac_vht_mcs0_bw160MHz_fs250MHz_ref160MHz_seed1_100us_90pct_cp40_Ferr200000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_160); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); modScheme.emplace_back(MOD_BPSK); 
    expectedResultsMap[RMS_EVM_DB] = -21.241; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -200000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 53.549; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.66858; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.42533; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.5141; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 9; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.1345; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.2447; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.206109; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.28e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 15030; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 500; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1298677.944; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 7369.964111; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15.0151; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.558102; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 3145469.777; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ac_vht_mcs0_bw160MHz_fs250MHz_ref160MHz_seed1_100us_90pct_cp40_Ferr100000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_160); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); modScheme.emplace_back(MOD_BPSK); 
    expectedResultsMap[RMS_EVM_DB] = -21.241; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -100000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 53.549; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.66858; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.42533; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.5141; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 9; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.1345; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.2447; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.206109; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.28e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 15030; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 500; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1298677.969; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 7369.964084; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15.0151; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.558102; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 3145469.789; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ac_vht_mcs0_bw20MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr300000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_20); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); modScheme.emplace_back(MOD_BPSK); 
    expectedResultsMap[RMS_EVM_DB] = -21.0408; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -300000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 54.0811; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.87079; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.81272; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.1642; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 11; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.5353; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.0049; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.157156; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.28e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 1710; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 56; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1331445.857; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 867.619; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15.1042; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.62415e-11; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 202862.5432; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ac_vht_mcs0_bw20MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr200000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_20); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); modScheme.emplace_back(MOD_BPSK); 
    expectedResultsMap[RMS_EVM_DB] = -21.0408; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -200000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564728; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 54.0811; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.87079; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.81272; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.1642; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 11; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.5353; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.0049; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.157153; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.28e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 1710; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 56; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1331445.859; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 867.619; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15.1042; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 1.56106e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 202862.5429; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ac_vht_mcs0_bw20MHz_fs250MHz_ref40MHz_seed1_100us_90pct_cp40_Ferr100000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(VHT); tempBw.emplace_back(BW_20); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); modScheme.emplace_back(MOD_BPSK); 
    expectedResultsMap[RMS_EVM_DB] = -21.0408; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -100000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564728; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 54.0811; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 8.87079; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.81272; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.1642; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 11; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.5353; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.0049; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 15; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.157155; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.28e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 1710; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 15; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 56; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1331445.879; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 867.619; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 15.1042; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 5.29456e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 202862.5426; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);


    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ac_legacy_mcs0_bw20MHz_fs250MHz_ref20MHz_seed1_100us_90pct_cp40_Ferr300000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(NON_HT); tempBw.emplace_back(BW_20); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); modScheme.emplace_back(MOD_BPSK); 
    expectedResultsMap[RMS_EVM_DB] = -20.8401; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -300000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 64.8522; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 9.07807; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.73699; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.2315; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 13; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -18.2254; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.1498; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 5; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 20; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -4.01581e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 9.60002e-06; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 2120; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 52; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1745787.557; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1052.118792; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 20.2978; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 6.68244e-13; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 184808.3563; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ac_legacy_mcs0_bw20MHz_fs250MHz_ref20MHz_seed1_100us_90pct_cp40_Ferr200000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(NON_HT); tempBw.emplace_back(BW_20); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); modScheme.emplace_back(MOD_BPSK); 
    expectedResultsMap[RMS_EVM_DB] = -20.8401; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -200000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 64.8522; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 9.07807; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.73699; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.2315; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 13; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -18.2254; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.1498; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 5; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 20; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -3.04342e-07; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 9.60002e-06; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 2120; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 52; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1745787.545; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1052.118793; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 20.2978; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 8.84147e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 184808.3571; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ac_legacy_mcs0_bw20MHz_fs250MHz_ref20MHz_seed1_100us_90pct_cp40_Ferr100000_snr100_magslope0_gainImb1.1294625_quadErr0.5_iqSkew5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(NON_HT); tempBw.emplace_back(BW_20); cpLength.emplace_back(CP_1_4TH); ltfLength.emplace_back(HE_LTF_4X); modScheme.emplace_back(MOD_BPSK); 
    expectedResultsMap[RMS_EVM_DB] = -20.8401; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = -100000; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.05735; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = 0.564727; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = 64.8522; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 9.07807; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 9.73699; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -20.2315; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 13; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -18.2254; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -21.1498; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 25000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 25000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 25; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 5; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 20; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -7.16889e-08; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 9.60002e-06; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 2120; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 20; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 52; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 1745787.557; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 1052.118792; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 20.2978; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 3.81257e-12; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 184808.3569; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 1; deltaExpectedResultsMap[MOD_SCHEME] = 0;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    //changing sign of impairments (freq error, quadrature error, iq skew)
    tempWaveNameVec.emplace_back("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/wlanTx/allImpairments/dot11ax_hesu_mcs9_bw80MHz_ltf1x_gi0p8us_fs250MHz_ref80MHz_seed1_176us_200us_cp40_Ferr-2000_snr100_magslope0_gainImb1.1294625_quadErr-0.5_iqSkew-5.5e-11FS2.5e+08.txt.bin");
    tempFrameType.emplace_back(HE_SU); tempBw.emplace_back(BW_80); modScheme.emplace_back(MOD_QAM256); cpLength.emplace_back(CP_1_16TH); ltfLength.emplace_back(HE_LTF_1X); 
    expectedResultsMap[RMS_EVM_DB] = -23.48077744; deltaExpectedResultsMap[RMS_EVM_DB] = 0.001 ;
    expectedResultsMap[FREQ_ERROR] = +1999.999987; deltaExpectedResultsMap[FREQ_ERROR] = 0.001 ;
    expectedResultsMap[GAIN_IMBALANCE_ERROR] = 1.057345125; deltaExpectedResultsMap[GAIN_IMBALANCE_ERROR] = 0.001 ;
    expectedResultsMap[QUADRATURE_ERROR] = -0.5647274094; deltaExpectedResultsMap[QUADRATURE_ERROR] = 0.001 ;
    expectedResultsMap[IQ_SKEW] = -55.00016306; deltaExpectedResultsMap[IQ_SKEW] = 0.001 ;
    expectedResultsMap[RMS_EVM_PERCENT] = 6.698246537; deltaExpectedResultsMap[RMS_EVM_PERCENT] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM] = 6.85023069; deltaExpectedResultsMap[PEAK_SYMBOL_EVM] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_DB] = -23.28589606; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_DB] = 0.001 ;
    expectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 8; deltaExpectedResultsMap[PEAK_SYMBOL_EVM_LOC] = 0.001 ;
    expectedResultsMap[PILOT_EVM_RMS_DB] = -21.63316467; deltaExpectedResultsMap[PILOT_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[DATA_EVM_RMS_DB] = -23.51853834; deltaExpectedResultsMap[DATA_EVM_RMS_DB] = 0.001 ;
    expectedResultsMap[BURST_START] = 0; deltaExpectedResultsMap[BURST_START] = 0.001 ;
    expectedResultsMap[FRAME_START] = 0; deltaExpectedResultsMap[FRAME_START] = 0.001 ;
    expectedResultsMap[FRAME_STOP] = 44000; deltaExpectedResultsMap[FRAME_STOP] = 0.001 ;
    expectedResultsMap[FRAME_DURATION] = 44000; deltaExpectedResultsMap[FRAME_DURATION] = 0.001 ;
    expectedResultsMap[SYNC_PEAK_LOC] = 2400; deltaExpectedResultsMap[SYNC_PEAK_LOC] = 0.001 ;
    expectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 100; deltaExpectedResultsMap[SYNC_CORRELATION_PERCENTAGE] = 0.001 ;
    expectedResultsMap[NUM_SYMBOLS_TOTAL] = 20; deltaExpectedResultsMap[NUM_SYMBOLS_TOTAL] = 0.001 ;
    expectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_PREAMBLE_SYMBOLS] = 0.001 ;
    expectedResultsMap[NUM_DATA_SYMBOLS] = 10; deltaExpectedResultsMap[NUM_DATA_SYMBOLS] = 0.001 ;
    expectedResultsMap[SYMBOL_CLOCK_ERROR] = -0.01361320813; deltaExpectedResultsMap[SYMBOL_CLOCK_ERROR] = 0.001 ;
    expectedResultsMap[TIME_DELAY] = 3.67999679e-05; deltaExpectedResultsMap[TIME_DELAY] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[EVM_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CONSTELLATION_SIZE] = 20020; deltaExpectedResultsMap[CONSTELLATION_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 10; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_SIZE] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 1000; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE] = 0.001 ;
    expectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 666844.878; deltaExpectedResultsMap[EVM_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 10155.30449; deltaExpectedResultsMap[CONSTELLATION_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 9.699748788; deltaExpectedResultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.2391887324; deltaExpectedResultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 1860638.057; deltaExpectedResultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = 0.001 ;
    expectedResultsMap[MOD_SCHEME] = 5; deltaExpectedResultsMap[MOD_SCHEME] = 0.001 ;
    tempExpectedResultsMapVec.push_back(expectedResultsMap);
    tempDeltaExpectedResultsMapVec.push_back(deltaExpectedResultsMap);

    /// ### end of waveform list ### ///


    /// ### Main Test ### ///
    for(int waveNameId = 0; waveNameId<tempWaveNameVec.size(); waveNameId++){
        StringS fileName = tempWaveNameVec[waveNameId];

        IntS timeVal(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::time_point_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now()).time_since_epoch()).count());
        StringS setupName   = "rfSetup"+ CONV.IntToString(timeVal);
        StringS calcName    = "wlanBuff"+ CONV.IntToString(timeVal);
        
        FloatS1D simDataM;
        VSA.Math.GetFloatArray(fileName, simDataM);
        IntS samples = (int)simDataM.GetSize()/2; 

        FloatS measSampleRate      = 250e6; 

        // //-- Source Setup --//     
        FloatS frequency(5GHz);
        FloatS level(0.0);
        
        //-- Measure Setup --//
        PinM Measure("RfMeasure");
        FloatS LOOffset            = -250MHz;
        FloatS utpAverages         (1);
        FloatS digFilter           (900MHz);
        FloatS ifFilter            (1000MHz);
        FloatS digLO               (MATH.Abs(LOOffset));
        StringS setup(setupName);
        RF.DefineSetup(setup, Measure, RF_MEASURE);
        RF.ResolveSetup(setup);
        RF.SelectSetup(setup);
        RF.SetDigitizer(Measure, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                                    RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);              
        RF.SetMeasureUser(Measure, RF_SCALAR, level, frequency, LOOffset, RF_FILTER_LOW_PASS,
                            1GHz, 400MHz, RF_PERFORMANCE_HIGH_SNR);
        RF.Prepare();
    
        //-- Buffered Calc --- Demodulator --//
        VSA.HW.ClearCalcs();
        WlanTxCalc wlanMeas(calcName, Measure);

        //Setup waveform parameters
        wlanMeas.SignalSetSampleRate(measSampleRate);
        wlanMeas.SignalSetModMapping(modScheme[waveNameId]);
        wlanMeas.SignalSetDataCyclicPrefix(cpLength[waveNameId]);
        wlanMeas.SignalSetLtfLegnth(ltfLength[waveNameId]);
        wlanMeas.SignalSetPpduFormat(tempFrameType[waveNameId]);   
        wlanMeas.SignalSetBandwidth(tempBw[waveNameId]);

        //Set Demodulator options
        wlanMeas.DemodSetPhaseTracking(true);
        wlanMeas.DemodSetPulseSearch(true);
        wlanMeas.DemodSetCfoCorrection(true);
        wlanMeas.DemodEnableTimeDelayResult(true);
        wlanMeas.DemodEnableSymClockErrorResult(true);
        wlanMeas.DemodEnableIqErrorsResult(true);

        wlanMeas.DemodSetDataEqualizer(false);
        wlanMeas.DemodSetMagTracking(false);
        wlanMeas.DemodSetTimingTracking(false);
        wlanMeas.DemodSetSpectralInversion(false);

        //Enable Demodulator (enables the demodulator for EVM measurement )
        wlanMeas.DemodEnable(true);
        wlanMeas.DemodSetDebug(0);

        //Select which Results to compute
        wlanMeas.DemodEnableConstellationResult(true);      //Constellation
        wlanMeas.DemodEnableEvmVsSymbolResult(true);        //EVM Vs. Symbol //average for unit test
        wlanMeas.DemodEnablePilotMagVsSymbolResult(true);   //PilotMag Vs. Symbol
        wlanMeas.DemodEnablePilotPhaseVsSymbolResult(true); //PilotPhase Vs. Symbol
        wlanMeas.DemodEnableChannelMagResponseResult(true); //ChannelMag response

        wlanMeas.DemodEnableMeasuredTimeDomainResult(false);
        wlanMeas.DemodEnableFrameSpectrumeResult(false);

        //Start Calculation
        VSA.HW.StartCalcs(wlanMeas, RF_DATA_RAW,  simDataM);

        // //-- Buffered Calc --- Results --//
        WlanTxResults wlanEvm(calcName, Measure);
        wlanEvm.SetDataTimeOut(timeoutWlanTxCalc);

        FloatM1D evmVsSymbol = wlanEvm.DemodGetEvmVsSymbol(); //EVM Vs. Symbol
        FloatM1D constellation = wlanEvm.DemodGetConstellation(); //Constellation
        FloatM1D pilotMagVsSymbol = wlanEvm.DemodGetPilotMagVsSymbol(); //PilotMag Vs. Symbol
        FloatM1D pilotPhaseVsSymbolResult = wlanEvm.DemodGetPilotPhaseVsSymbol(); //PilotPhase Vs. Symbol
        FloatM1D channelMagResponseResultResult = wlanEvm.DemodGetChannelMagResponse(); //ChannelMag Response

        resultsMap[RMS_EVM_DB]                            = wlanEvm.DemodGetRmsEvmDb();
        resultsMap[FREQ_ERROR]                            = wlanEvm.DemodGetFrequencyError();
        resultsMap[GAIN_IMBALANCE_ERROR]                  = wlanEvm.DemodGetGainImbalanceDb();
        resultsMap[QUADRATURE_ERROR]                      = wlanEvm.DemodGetQuadratureError();
        resultsMap[IQ_SKEW]                               = wlanEvm.DemodGetIqSkew() / (1e-12);
        resultsMap[RMS_EVM_PERCENT]                       = wlanEvm.DemodGetRmsEvmPercent();
        resultsMap[PEAK_SYMBOL_EVM]                       = wlanEvm.DemodGetPeakSymbolEvm();
        resultsMap[PEAK_SYMBOL_EVM_DB]                    = wlanEvm.DemodGetPeakSymbolEvmDb();
        resultsMap[PEAK_SYMBOL_EVM_LOC]                   = wlanEvm.DemodGetPeakSymbolEvmLoc();
        resultsMap[PILOT_EVM_RMS_DB]                      = wlanEvm.DemodGetRmsPilotEvmDb();
        resultsMap[DATA_EVM_RMS_DB]                       = wlanEvm.DemodGetRmsDataEvmDb();
        resultsMap[BURST_START]                           = wlanEvm.DemodGetBurstStart();
        resultsMap[FRAME_START]                           = wlanEvm.DemodGetFrameStart();
        resultsMap[FRAME_STOP]                            = wlanEvm.DemodGetFrameStop();
        resultsMap[FRAME_DURATION]                        = wlanEvm.DemodGetFrameDurationSamples();
        resultsMap[SYNC_PEAK_LOC]                         = wlanEvm.DemodGetSyncSampleLocation();
        resultsMap[SYNC_CORRELATION_PERCENTAGE]           = wlanEvm.DemodGetFrameSyncCorr()*100;
        resultsMap[NUM_SYMBOLS_TOTAL]                     = wlanEvm.DemodGetNumSymbolsTotal();
        resultsMap[NUM_PREAMBLE_SYMBOLS]                  = wlanEvm.DemodGetNumSymbolsPreamble();
        resultsMap[NUM_DATA_SYMBOLS]                      = wlanEvm.DemodGetNumSymbolsData();
        resultsMap[SYMBOL_CLOCK_ERROR]                    = wlanEvm.DemodGetSymbolClockError();
        resultsMap[TIME_DELAY]                            = wlanEvm.DemodGetTimeDelay();
        resultsMap[EVM_VS_SYMBOL_SIZE]                    = wlanEvm.DemodGetEvmVsSymbol().GetSize();
        resultsMap[CONSTELLATION_SIZE]                    = wlanEvm.DemodGetConstellation().GetSize();
        resultsMap[PILOT_MAG_VS_SYMBOL_SIZE]              = wlanEvm.DemodGetPilotMagVsSymbol().GetSize();
        resultsMap[PILOT_PHASE_VS_SYMBOL_SIZE]            = wlanEvm.DemodGetPilotPhaseVsSymbol().GetSize();
        resultsMap[CHANNEL_MAG_RESPONSE_SIZE]             = wlanEvm.DemodGetChannelMagResponse().GetSize();
        resultsMap[EVM_VS_SYMBOL_DOT_PRODUCT]             = VSA.Math.DotProduct(evmVsSymbol, evmVsSymbol);
        resultsMap[CONSTELLATION_DOT_PRODUCT]             = VSA.Math.DotProduct(constellation, constellation);
        resultsMap[PILOT_MAG_VS_SYMBOL_DOT_PRODUCT]       = VSA.Math.DotProduct(pilotMagVsSymbol, pilotMagVsSymbol);
        resultsMap[PILOT_PHASE_VS_SYMBOL_DOT_PRODUCT]     = VSA.Math.DotProduct(pilotPhaseVsSymbolResult, pilotPhaseVsSymbolResult);
        resultsMap[CHANNEL_MAG_RESPONSE_SIZE_DOT_PRODUCT] = VSA.Math.DotProduct(channelMagResponseResultResult, channelMagResponseResultResult);
        resultsMap[MOD_SCHEME]                            = wlanEvm.DemodGetDetectedModMapping();

        localTMResult = TM_PASS;
        evalTestResultsUsingMaps(resultsMap, tempExpectedResultsMapVec[waveNameId], tempDeltaExpectedResultsMapVec[waveNameId], localTMResult, wlanTxEnumTagsVec);

        if(localTMResult == TM_FAIL){
            std::cout<<"    FAILED! Waveform: "<<fileName<<std::endl;
            std::cout<<std::endl;
        }

        globalTMResult |= localTMResult;

        VSA.HW.ClearCalcs();
    }// for loop waveform list

    if(globalTMResult == TM_FAIL)
        std::cout<<"ERROR!!! WlanIot_Test_WlanTxCalcUnisonIqImpairments() FAILED! "<<std::endl;

    return(globalTMResult);
}
