#pragma once

#include <Unison.h>
#include <iostream>
#include <UTL_ModDemod.h>
#include "DlogMod.h"
#include "Routines.h"

enum  LteWave 
{
lteUplink_bw_5MHz_CP_NCP_RB_1_RBOffset_0_SF_1_FDD           = 0,
lteUplink_bw_5MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD          = 1,
lteUplink_bw_5MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD           = 2,
lteUplink_bw_5MHz_CP_NCP_RB_8_RBOffset_17_SF_1_FDD          = 3,

lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_0_SF_4_TDD_UDC1     = 4,
lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD         = 5,
lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_24_SF_4_TDD         = 6,
lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_25_SF_1_FDD         = 7,

lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_49_SF_4_TDD_UDC1    = 8,
lteUplink_bw_10MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD          = 9,
lteUplink_bw_10MHz_CP_NCP_RB_8_RBOffset_42_SF_1_FDD         = 10,
lteUplink_bw_10MHz_CP_NCP_RB_12_RBOffset_19_SF_1_FDD        = 11,
lteUplink_bw_10MHz_CP_NCP_RB_12_RBOffset_19_SF_4_TDD        = 12,

LTE_1p4Mhz_UL_ECP_QPSK_FRB_2SLOT                            =13,
LTE_1p4Mhz_UL_ECP_QPSK_L1RB_2SLOT                           =14,
LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT                           =15,

LTE_CA40MHz_2x20MHz_9p9MHzOffs_NCP_20Slot_qpsk_FDD_CC0Ref_HiSilicon =16,

lte_fdd_15MHz_UL_NCP_75rb_2slot_122p88MHzSrc_23p04MHzMsr = 17,
lteUplink_bw_15MHz_CP_NCP_RB_75_RBOffset_0_SF_4_TDD =18,

lteUplink_fdd_1p4MHz_rb6_rboff0_ncp_fs21p12MHz_ref21p12MHz = 19,
lteUplink_fdd_20MHz_rb100_rboff0_ncp_fs59p52MHz_ref59p52MHz = 20


}; 
typedef  EnumS <LteWave> LTEWAVE;


class LteTest
{
public:
    enum  LteCorruption
    {
    ZEROS                            = 0,
    TRIGGER_FAILURE                  = 1,
    NO_BURST                         = 2,
    EVM_ARRAY_MATCH_ERR              = 3,
    SAMPLE_RATE                      = 4,
    GAUSS_NOISE_TEST                 = 5,
    CARRIER_ROTATION_CHECK           = 6,
    };

    LteTest(){};
    ~LteTest(){};
    
    void addOffset(FloatS amount);
    void addNoise(FloatS sigma);
    void addNoise(FloatS sigma, unsigned Seed);
    void addCarrierRotationError(FloatS phaseShift);
    void addIqimbalance(BoolS idata); //
    void addPhaseError(FloatS phaseShift);
    void setOptions(BoolS DcOffsetCorrection, BoolS DataEqualizer, BoolS IqImbalanceCalc);
    
    void prepareTimeDomainWaveData(LTEWAVE lteWave);
    
    FloatM LteEvmTest(LTE_BANDWIDTH Bw, LTE_CP_TYPE CPtype, LTE_TRIGGER Trigger);
    FloatM LteiqOffsetdata(LTE_BANDWIDTH Bw, LTE_CP_TYPE CPtype, LTE_TRIGGER Trigger);
    FloatM Ltegainimbalancedata(LTE_BANDWIDTH Bw, LTE_CP_TYPE CPtype, LTE_TRIGGER Trigger);
    FloatM LtequadratureErrordegdata(LTE_BANDWIDTH Bw, LTE_CP_TYPE CPtype, LTE_TRIGGER Trigger);
    
    BoolS LteBackgroundCalcsTest(const LTE_BANDWIDTH Bw, const LTE_CP_TYPE CPtype, const LTE_TRIGGER Trigger,
                                 const LtemDemodOptions& opts, const UnsignedS measOverSamplingRatio = 1);
    
    BoolS LteBackgroundCalcsAclrTest(StringS captureFilePath, const LTE_BANDWIDTH Bw, const LTE_CP_TYPE CPtype, const LTE_TRIGGER Trigger,
                                 const LtemDemodOptions& opts, const FloatM1D &aclrRefData);
                                     
    BoolS LteBackgroundCalcsCaptureTest(const StringS captureWaveformPath, const StringS refWaveformPath, const FloatS sampleRate, 
                                        const LTE_BANDWIDTH Bw, const LTE_CP_TYPE CPtype, const LTE_TRIGGER Trigger, 
                                        const LtemDemodOptions& opts, const UnsignedS measOverSamplingRatio = 1);
    
    /*                                    
    BoolS LteReferenceResamplerTest(const StringS noResampleCapturePath, const StringS resampleCapturePath, const FloatS noResampleCaptureSampleRate,
                                    const FloatS resampleCaptureSampleRate, const StringS noResampleRefWvfPath, const StringS resampleRefWvfPath,
                                    const LTE_BANDWIDTH Bw, const LTE_CP_TYPE CPtype, const LTE_TRIGGER Trigger);
    */   

    FloatM corruptWaveform(LteCorruption errType,LTEWAVE LteWave);
    
    void PlotAll();
    
    void urffixer(LTEWAVE ltewave);
    
    
    
private:
    FloatM1D                            MeasuredTimeDomainWaveform;
    FloatM1D                            BBTimeDomainWaveform;
    LteWaveformData                     myWaveform;
    LteEvmData                          results;
    LteDemodOptions                     options;
    StringS                             name;

};

struct CalcResults
{
    LteResampleMode resampleMode;
    
    FloatM      evm = 999.99;            ///< Overall RMS Error Vector Magnitude in percent. If the enableEvmWindow option of the demodulator is enabled this value is calculated at the end of the EVM window, otherwise it is taken in the center. 
    FloatM      dataEvm = 999.99;        ///<  RMS Error Vector Magnitude of the data portions of the signal only. If the enableEvmWindow option of the demodulator is enabled this value is calculated at the end of the EVM window, otherwise it is taken in the center. 
    FloatM      iqOffsetdB = 999.99;     ///< IQ Offset in dB. Represents the magnitude of the carrier leakage. Note: This result is only available when DC offset correction is enabled for uplink signals. 
    FloatM      gainImbalancedB = 999.99; ///< IQ Gain imbalance in dB. Represents the magnitude imbalance between I and Q. Note: This result is only available when IQ imbalance calculation is enabled for uplink signals;
    FloatM      quadratureErrorDeg = 999.99; ///< IQ Quadrature Error in Degrees. Represents the phase imbalance between I and Q. Note: This result is only available when IQ imbalance calculation is enabled for uplink signals;
    FloatM      frequencyError = 999.99;  ///< Carrier frequency offset in Hz
    
    FloatM      phaseErrorRmsDeg = 999.99;   ///<RMS constellation phase error in degrees. If the enableEvmWindow option of the demodulator is enabled this value is calculated at the end of the EVM window, otherwise it is taken in the center. 
    FloatM      magErrorRmsPct = 999.99;     ///<RMS constellation magnitude error in degrees. If the enableEvmWindow option of the demodulator is enabled this value is calculated at the end of the EVM window, otherwise it is taken in the center. 
     
    FloatM      evmRmsHi = 999.99; ///< Overall RMS EVM in percent measured at the beginning of the 3GPP EVM timing window. Is populated only if the EVM window is enabled. 
    FloatM      evmRmsLo = 999.99; ///< Overall RMS EVM in percent measured at the end of the 3GPP EVM timing window. Is populated only if the EVM window is enabled.
    FloatM      phaseErrorRmsDegHi = 999.99; ///< RMS phase error in degrees measured at the beginning of the 3GPP evm window. Is populated only if the EVM window is enabled.
    FloatM      phaseErrorRmsDegLo = 999.99; ///< RMS phase error in degrees measured at the end of the 3GPP evm window. Is populated only if the EVM window is enabled.
    FloatM      magErrorRmsPctHi = 999.99; ///< RMS Mag error measured at the beginning of the 3GPP evm window.Is populated only if the EVM window is enabled.
    FloatM      magErrorRmsPctLo = 999.99; ///< RMS Mag error measured at the end of the 3GPP evm window. Is populated only if the EVM window is enabled.
    
    FloatM      maxDataEvm = 999.99;  ///< Maximum RMS Error Vector Magnitude in percent of data symbols only
    FloatM      maxDataEvmSymbol = 999.99; ///< Symbol number at which maximum EVM occurs
    //FloatM1D    constellation;  ///< Constellation array
    
    FloatM MainChannelAbsolutePower = 999.99; ///<Absolute power of the Main channel in dBm
    FloatM UpperEutraAclr1 = 999.99;          ///<Power of the upper adjacent LTE channel relative to the absolute power of the main channel (dB)
    FloatM LowerEutraAclr1 = 999.99;         ///<Power of the lower adjacent LTE channel relative to the absolute power of the main channel (dB)
    FloatM UpperUtraAclr1 = 999.99;          ///<Power of the upper adjacent UTRA channel relative to the absolute power of the main channel (dB)
    FloatM LowerUtraAclr1 = 999.99;          ///<Power of the lower adjacent UTRA channel relative to the absolute power of the main channel (dB)
    FloatM UpperUtraAclr2 = 999.99;          ///<Power of the upper alternate UTRA channel relative to the absolute power of the main channel (dB)
    FloatM LowerUtraAclr2 = 999.99;          ///<Power of the lower alternate UTRA channel relative to the absolute power of the main channel (dB)
    
};

BoolS LteReferenceResamplerTest(const StringS noResampleCapturePath, const StringS resampleCapturePath, const FloatS noResampleCaptureSampleRate,
                                    const FloatS resampleCaptureSampleRate, const StringS refWaveformPath,
                                    const LTE_BANDWIDTH Bw, const LTE_CP_TYPE CPtype, const LTE_TRIGGER Trigger, const BoolS loadRefFromArray = false, const BoolS isNegTest = false);                                    

const CalcResults LteResamplerTestSetup(const StringS capturePath, const FloatS captureSampleRate, const StringS refWaveformPath,
          const LTE_BANDWIDTH Bw, const LTE_CP_TYPE CPtype, const LTE_TRIGGER Trigger, const LTE_RESAMPLE_MODE ResampleMode, const BoolS loadRefFromArray = false, const BoolS isNegTest = false);