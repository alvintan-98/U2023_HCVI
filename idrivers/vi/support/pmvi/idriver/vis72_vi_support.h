/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
*  PMVI Support Library header file (General Driver and DCV functions)    *
*  2021-12-16 ADo                                                         *
\*************************************************************************/
#pragma once
#include "support_lib/include/vis72/vis72.h"
#include "vis72_vi_admin.h"
#include "UnisonDriver.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "XDB/Phoenix/derived/registers/PHX_VIS72.h"

class VIS72_VI_PR_FORCE_MODE;

namespace VIS72_VI
{
    // VIS72_VI properties
    enum VIS72_VI_PR
    {
        VIS72_VI_PR_VFORCE_ID,
        VIS72_VI_PR_VRANGE_ID,
        VIS72_VI_PR_IFORCE_ID,
        VIS72_VI_PR_IRANGE_ID,
        NUM_VIS72_VI_PROPS          //  total number of VIS72_VI properties
    };

    enum VIS72_VI_FORCE_MODE
    {
        VIS72_VI_FV0,   // (-2.5V/-0.1A ... +2.5V / 1A)
        VIS72_VI_FV1,   // (-2.5V/-0.1A ... +6V / 0.5A)
        VIS72_VI_FV2,   // (-2.5V/-25mA ... +20V / 25mA)
        VIS72_VI_FV3,   // (-2.5V/-2.5mA ... +20V / 2.5mA)
        VIS72_VI_FV4,   // (-2.5V/-250uA ... +20V / 250uA)
        VIS72_VI_FV5,   // (-2.5V/-25uA ... +20V / 25uA)
        VIS72_VI_FV6,   // (-2.5V/-5uA ... +20V / 5uA)
        VIS72_VI_FI0,   // 2.5V -1000mA
        VIS72_VI_FI1,   // 8V -200mA
        VIS72_VI_FI2    // -2V 200mA
    };

    typedef UTL::EnumM1D<VIS72_VI_FORCE_MODE>        VIS72_VIForceModeM1D;
}

class PowerOverload
{
    public:
        PowerOverload(VIS72_VI_ADMIN* admin, VIS72_VI_PR_FORCE_MODE* prForceMode);
        void check(const utl_IPinML& pins, const std::string& functionName);
    private:
        VIS72_VI_ADMIN* pAdmin;
        VIS72_VI_PR_FORCE_MODE* prForceMode;
};

class VIS72_VI_SUPPORT
{
public:
    struct CHANNEL_CONFIG_STRUCT
    {
        VIS72::VI::QUADRANT_TYPE quadrant;
        VIS72::VI::OUTPUT_TYPE   output;
        unsigned int             gang;
        double                   iClampMax;
        double                   iClampMin;
    };
    

    struct PROP_REG_CONTENT_STRUCT
    {
        double                propIClampMin;
        double                propIClampMax;
        double                propVForceRange;
        double                propIForceRange;
        double                propMeasureIRange;
        double                propMeasureVRangeADC;
        double                propMeasureVRangePVM;
        VI_FORCE_TYPE         propForceType;
        double                propIForce;
        double                propVForce;
        unsigned int          regAD5560_SYS_CTRL;
        unsigned int          regAD5560_DPS_REG1_slave;
        unsigned int          regAD5560_DPS_REG1_master;
        unsigned int          regAD5560_DPS_REG2;
        unsigned int          regAD5560_FIN_DAC_X1;
        unsigned int          regAD5560_CLL_DAC_X1;
        unsigned int          regAD5560_CLH_DAC_X1;
        unsigned int          regPCL_CONNECT;
        unsigned int          regPCL_SET_CURRENT;
    };

    struct PROP_STRUCT
    {
        double                propConfigV;
        double                propConfigI;
        VIS72_VI::VIS72_VI_FORCE_MODE   propForceMode;
        unsigned int          propNumSlaves;
    };

    struct COMP_REG_CONTENT_STRUCT
    {
        unsigned int          regAD5560_COMP_REG1;
        unsigned int          regAD5560_COMP_REG2;
        unsigned int          regAD5560_DPS_REG2;
    };
    
    static unsigned int ICLAMP2HEX(double IClamp, double rSense);
    static unsigned int FORCEV2HEX(double ForceV); 
    static unsigned int FORCEI2HEX(double ForceI);
    static unsigned int PCLLEV2HEX(double vlevel);
    static inline double MEAS_DELAY(unsigned int os, unsigned int sample, unsigned int delay, unsigned int avg)
    {
        return ((((0x01<<os) * 5.04e-6) + (sample) * 0.96e-6) * (delay + 1 + avg) + 18.8e-6);
    }
    static inline double MEAS_DELAY_DPS(unsigned int avg) 
    {
        return MEAS_DELAY(VIS72::VI::DPS_OS, VIS72::VI::DPS_MEASURE_CONFIG_DEFAULT, (VIS72::VI::DPS_SETTLING_DELAY_DEFAULT&LTXC::PHX_VIS72::SEG1::HAWK::DPS_SETTLING_DELAY_DELAY), avg);
    }
    static inline double MEAS_DELAY_PCL(unsigned int avg)
    {
        return MEAS_DELAY(VIS72::VI::PCL_OS, VIS72::VI::PCL_MEASURE_CONFIG_DEFAULT, (VIS72::VI::PCL_SETTLING_DELAY_DEFAULT&LTXC::PHX_VIS72::SEG1::HAWK::PCL_SETTLING_DELAY_VAL), avg);
    }
    static inline double MEAS_DELAY_PVM(unsigned int avg)
    {
        return ((((VIS72::VI::PVM_SETTLING_DELAY_DEFAULT & LTXC::PHX_VIS72::SEG1::HAWK::PVM_SETTLING_DELAY_VAL) * 16) + avg + 1) * (4 + (VIS72::VI::PVM_MEASURE_CONFIG_DEFAULT & LTXC::PHX_VIS72::SEG1::HAWK::PVM_MEASURE_CONFIG_SAMPLE_PERIOD))*1e-6) + 18.4e-6;
    }
    
    static DSPWaveformTypeS UTL2DSPWaveformType(UTL_WAVEFORM_TYPE utlType);
    static bool isAnyFilteredPin(utl_IPinML const &pins); 
    static bool DetermineChannelConfiguration (const double maxV, const double maxI, CHANNEL_CONFIG_STRUCT& configStruct, bool modelInterface=false);
    static void DeterminePropertyAndRegisterSettings (VIS72_VI::VIS72_VI_FORCE_MODE forceMode, unsigned int numSlaves, PROP_REG_CONTENT_STRUCT& propReg);
    static void DetermineMainProperties (CHANNEL_CONFIG_STRUCT& channelConfig, PROP_STRUCT& propReg);
    static void DetermineCompRegisterSettings (int forceMode, int numSlaves, int compType, double cLoad, COMP_REG_CONTENT_STRUCT& propReg);
    static bool PromoteForceRange(
        const VI_FORCE_TYPE forceType,
        double & range,
        double & actualRangeMax,
        double & actualRangeMin,
        const unsigned int gangMultiplier = 1);
    static bool PromoteMeasureVoltageRange(
        const bool highaccuracy,
        const double range,
        double & actualRange);
    static bool PromoteMeasureCurrentRange(
        const VI_FORCE_TYPE forceType,
        const double range,
        double & actualRange,
        const unsigned int gangMultiplier = 1);
    static VIS72_VI::VIS72_VI_FORCE_MODE GetForceMode(const double rangeMax);
    static VIS72_VI::VIS72_VI_FORCE_MODE GetForceModeByIRange(
        const VI_FORCE_TYPE forceType, 
        const double irange,
        const unsigned int gangMultiplier = 1);
    static void CalculateClamps(
        const double minClamp, const double maxClamp,
        const int numSlaves, const int forceMode,
        unsigned int & minClampRegVal, unsigned int & maxClampRegVal);
    static void getFvSettlingTime(
        const double vStart,
        const double vStop,
        const VIS72_VI::VIS72_VI_FORCE_MODE forceMode,
        const double cLoad,
        const VI_COMPENSATION_TYPE compType,
        double & accumTime);
    static bool WaitForReady(
        const utl_IPinML&                           pins,
        const VIS72::VI::VIS72_BUSY_FLAGS&          flags = VIS72::VI::FLAG_BUSY,
        const double                                timeout_us = 0.0);
    static int GetInstanceFromRsrcIter(
        const LTXC::Core::RsrcItemIter              rsrciter);
    static int GetPgIdFromRsrcIter(
        const LTXC::Core::RsrcItemIter              rsrciter);

    static unsigned int GetPclGangMultiplier(
        unsigned int                                gangMultiplier);
    
    static double DPSMVHexToResult(const unsigned int value, const int mv_range_index, LTXC::Cosmos::ArrayOfDouble& correction_values, bool applyCal);
    static double DPSMIHexToResult(const unsigned int value, const int mi_range_index, LTXC::Cosmos::ArrayOfDouble& correction_values, bool applyCal);
    static double PVMMVHexToResult(const unsigned int value, const int mv_range_index, LTXC::Cosmos::ArrayOfDouble& correction_values, bool applyCal);
    static double PCLMIHexToResult(const unsigned int value, const int mi_range_index, LTXC::Cosmos::ArrayOfDouble& correction_values, bool applyCal);
    
    static void MeasHexArrayToResults(
                        const int slot, 
                        const int channel, 
                        const LTXC::Cosmos::ArrayOfInt& hexvals, 
                        const int p_results_count,
                        const int measure_count,
                        const double invalid_result,
                        double& avarage_result,
                        double* p_results,
                        bool add2result);
    static void MeasHexToResult(
                        const int slot, 
                        const int channel, 
                        const unsigned int hexval, 
                        const double invalid_result,
                        double& result,
                        bool add2result);

    static void CheckPowerOverload(const utl_IPinML& ipins, const std::string& functionName);
    static void HwInitialize(LTXC::Core::Resource);
    static void ReportAdmin(int hwType, VIS72_VI_ADMIN* admin);
    static VIS72_VI_ADMIN* GetAdmin(const utl_IPinML& pins);
    static VIS72_VI_ADMIN* GetAdmin(const utl_HWAttr& pinHwAttr);
    static void ReportHardwareType(int hwType, const char* hwTypeName);
    static const std::string GetHardwareTypeName(const utl_IPinML& pins);
    static const std::string GetHardwareTypeName(const utl_HWAttr& pinHwAttr);
    static void CreatePowerOverload(int hwType, VIS72_VI_PR_FORCE_MODE* prForceMode);
    static bool IsSim();
    static void RegWrite(
        const LTXC::Core::Resource& resources, 
        const UTL::IntS& address, 
        const UTL::IntS& data);
    static void ReadDMA(
        const utl_IPinML& pins,                         // pin selection
        const unsigned int read_address,                // address to read from
        std::map<int,unsigned int>& map);               // result map
    static void ReadDMA(
        const LTXC::Core::Resource& resources,          // pin selection
        const unsigned int read_address,                // address to read from
        std::map<int,unsigned int>& map);               // result map
    static void ReadDMA_Hydrant(
        const LTXC::Core::Resource& resources,          // resources
        const unsigned int read_address,                // address to read from
        const unsigned int elements,                    // number of values to read
        std::map<int,LTXC::Cosmos::ArrayOfInt>& map);   // results map
    static void setCalRelay(
        const utl_IPinML&                           pins, 
        const VIS72::VI::VIS72_CALIBRATION_RELAYS&  relays, 
        const bool&                                 relclose);
    static bool isPowerOverload(
        const utl_IPinML&                           pins);
    static bool isPowerOverload(
        const LTXC::Core::Resource&                 rsrc);
    static const LTXC::Core::Resource & GetAllResources();
};
