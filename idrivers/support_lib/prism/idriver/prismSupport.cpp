/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// common helpers to AWGPRISM, DIGPRISM and MTXPRISM physical idrivers for PHX_PRISM

#include "prismSupport.h"
#include "config/phx_prism/PRISMGlobals.h"               // for MAX_RESOURCES_PER_SEGMENT,UTL_DRIVER_NAME_AWGPRISM
#include "dev/UTL_LevelsSupport.h"
#include "support_lib/prism/config/prismConfigSupport.h" // for getDspRelChannelId()
#include <iomanip>                                       // for setw
#include <mutex>
#include "testerbus/resource/SlotRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"

using namespace LTXC;
using namespace PHX_PRISM;

#define UTL_ERR_UNSUPPORTED_API UTL_ERR_INVALID_PARAMETER

namespace {
    std::recursive_mutex &mtx()
    {
        static std::recursive_mutex *instance(new std::recursive_mutex);
        return *instance;
    }
    bool detectHotSwitching(false);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// class PrismWaveformSupport
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

PrismWaveformSupport *PrismWaveformSupport::getAwgInstance()
{
    static PrismWaveformSupport *supportObject = new PrismWaveformSupport();
    return supportObject;
}

PrismWaveformSupport *PrismWaveformSupport::getDigInstance()
{
    static PrismWaveformSupport *supportObject = new PrismWaveformSupport();
    return supportObject;
}

PrismWaveformSupport::PrismWaveformSupport()
{
    /* Intentionally left blank */
}

void PrismWaveformSupport::setChannelSettings(const int resId, const ChannelSetting &setting)
{
      std::unique_lock<std::recursive_mutex> lock(mtx());
      channelSettings[resId] = setting;
      lock.unlock();
}

void PrismWaveformSupport::deleteChannelSetting(const int resId)
{
    std::unique_lock<std::recursive_mutex> lock(mtx());
    channelSettings.erase(resId);
    lock.unlock();
}

void PrismWaveformSupport::updateChannelSettingsPrepared(const int resId, const bool isPrepared)
{
    std::unique_lock<std::recursive_mutex> lock(mtx());
    ChannelSettingMap::iterator setting = channelSettings.find(resId);
    if (setting != channelSettings.end())
        setting->second.isPrepared = isPrepared;
    lock.unlock();
}

void PrismWaveformSupport::updateChannelSettingsAmplitude(const int resId, const unsigned waveletIdx, const double amplitudeHw)
{
    std::unique_lock<std::recursive_mutex> lock(mtx());
    ChannelSettingMap::iterator setting = channelSettings.find(resId);
    if (setting != channelSettings.end())
        if (waveletIdx < setting->second.ddsSettings.size())
            setting->second.ddsSettings[waveletIdx].amplitudeHw = amplitudeHw;
    lock.unlock();
}

std::ostream &operator<<(std::ostream &out, DdsSetting const &self) {
    out<<"DdsSetting  tone="<<self.tone<<", phase="<<self.phase<<", amplitude="<<self.amplitude<<", amplitudeHw="<<self.amplitudeHw;
    return out;
}

void PrismWaveformSupport::dumpChannelSetting(const int resId) const
{
    ChannelSettingMap::const_iterator setting = channelSettings.find(resId);
    if (setting == channelSettings.end()) {
        std::cout << "---------------------------------------------" << std::endl
                  << "--- ChannelSetting not found for resourceId " << resId << " ---" << std::endl
                  << "---------------------------------------------" << std::endl;
    }
    else {
        std::cout << "---------------------------------------------" << std::endl
                  << "--- ChannelSetting dump for resourceId " << resId << " ---" << std::endl;
        if (setting->second.isAwg) { // AWG information
            std::cout <<"offsetDc="<<setting->second.offsetDc<<", impedance="<<setting->second.impedance
                      <<", impedanceFactor="<<setting->second.impedanceFactor<<", offsetCm="<<setting->second.offsetCm<<", offsetMode="<<setting->second.offsetMode
                      <<", (size="<<setting->second.ddsSettings.size()<<")"<<std::endl;
            int idx(-1);
            for (auto const &ddsSetting : setting->second.ddsSettings)
                std::cout <<"  ["<<std::setw(3)<<(++idx)<<"]="<<ddsSetting<<std::endl;
        }
        else { // DIG information
            std::cout <<"points="<<setting->second.points<<", utpAvg="<<setting->second.utpAvg<<", loops="<<setting->second.loops
                      <<", decimRatio="<<setting->second.decimRatio<<", srate="<<setting->second.srate << std::endl;
        }
        // AWG & DIG information
        std::cout <<((setting->second.isSequence)?"sequence name=":"waveform name=")
                  <<setting->second.waveformOrSequenceName<<", range="<<setting->second.range
                  <<((setting->second.isPrepared)?",     prepared":", not prepared")<<std::endl;
        std::cout << "---------------------------------------------" << std::endl;
    }
}

void PrismWaveformSupport::dumpAllChannelSettings() const
{
    std::cout << " ChannelSettingMap (size=" << channelSettings.size() << ")" << std::endl;
    Core::ResourceManager &tbRsrcMgr(Core::ResourceManager::Reference());
    for (auto const &setting : channelSettings) {
        Core::ResourceItem const &rItem(tbRsrcMgr.getResourceItem(setting.first));
        std::cout << "[ hwId=" << setting.first << ", slot=" << rItem.getSlotId() << ", channel=" << (1+PrismConfigSupport::getDspRelChannelId(rItem)) << " ]=" << std::endl;
        dumpChannelSetting(setting.first);
    }
}

ChannelSetting const &PrismWaveformSupport::getChannelSetting(const int resId) const
{
    ChannelSettingMap::const_iterator mapItr = channelSettings.find(resId);
    if (mapItr != channelSettings.end())
        return mapItr->second;
    static ChannelSetting nullSetting;
    return nullSetting;
}

bool PrismWaveformSupport::isChannelPrepared(const int resId) const
{
    std::unique_lock<std::recursive_mutex> lock(mtx());
    ChannelSettingMap::const_iterator mapItr = channelSettings.find(resId);
    bool prepared = (mapItr != channelSettings.end());
    if (prepared) prepared = mapItr->second.isPrepared;
    lock.unlock();
    return prepared;
}


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// class PrismSupport
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// support service to convert the floating-point value to corresponding binary DAC value
//     fval: floating point value to convert
//     lsb : LSB value to use for conversion
// Note: Adds 1/2 LSB to fval to round the value to always +ve side.
// ---------------------------------------------------------------------------
unsigned PrismSupport::convertDouble2Int(double fval, double lsb)
{
    return static_cast<unsigned>(static_cast<int>((fval / lsb) + ((fval < 0.0)? -0.5 : 0.5)));
}

// ---------------------------------------------------------------------------
// support service to convert the floating-point value to corresponding binary DAC value
//     dac_value: floating point value to convert
//     dac_lsb  : LSB value to use for conversion
// Note: Uses round() method to round the dac_value, so operates on both +ve and -ve conversion.
// ---------------------------------------------------------------------------
unsigned int PrismSupport::encodeDAC(double dac_value, double dac_lsb)
{
    return (round(dac_value / dac_lsb));
}

// ---------------------------------------------------------------------------
// support service to convert the binary ADC value to corresponding floating-point value
//     adc_value: ADC binary value read from hardware
//     lshift   : Position of the sign-bit (used for moving adc_value left to make it signed value)
//     rshift   : How much to shift right once sign-bit extension has occured (typically sign-bit + offset)
//     adc_lsb  : LSB value to use for conversion
// ---------------------------------------------------------------------------
double PrismSupport::decodeADC(int adc_value, unsigned int lshift, unsigned int rshift, double adc_lsb)
{
    return ((((signed int)adc_value << (32 - lshift)) >> (32 - rshift)) * adc_lsb);
}

// ---------------------------------------------------------------------------
// returns true if the instance refers to a P-sided resource (instance%2 == 0)
// ---------------------------------------------------------------------------
bool PrismSupport::isPpin(int instance)
{
    return ((instance & 0x1) == 0x0);
}

// ---------------------------------------------------------------------------
// returns true if the instance refers to a N-sided resource (instance%2 == 1)
// ---------------------------------------------------------------------------
bool PrismSupport::isNpin(int instance)
{
    return ((instance & 0x1) == 0x1);
}

// ---------------------------------------------------------------------------
// returns true if the instance refers to an AP resource (instance%4 == 0)
// ---------------------------------------------------------------------------
bool PrismSupport::isAPpin(int instance)
{
    return ((instance & 0x3) == 0x0);
}

// ---------------------------------------------------------------------------
// returns true if the instance refers to an AN resource (instance%4 == 1)
// ---------------------------------------------------------------------------
bool PrismSupport::isANpin(int instance)
{
    return ((instance & 0x3) == 0x1);
}

// ---------------------------------------------------------------------------
// returns true if the instance refers to an BP resource (instance%4 == 2)
// ---------------------------------------------------------------------------
bool PrismSupport::isBPpin(int instance)
{
    return ((instance & 0x3) == 0x2);
}

// ---------------------------------------------------------------------------
// returns true if the instance refers to an BN resource (instance%4 == 3)
// ---------------------------------------------------------------------------
bool PrismSupport::isBNpin(int instance)
{
    return ((instance & 0x3) == 0x3);
}

// ---------------------------------------------------------------------------
// converts internal UTL_WAVEFORM_TYPE to user DSP_WAVEFORM_TYPE
// ---------------------------------------------------------------------------
DSPWaveformTypeS PrismSupport::UTL2DSPWaveformType(UTL_WAVEFORM_TYPE utlType)
{
    DSP_WAVEFORM_TYPE dspType(DSP_WAVEFORM_REAL); // defaults to DSP_WAVEFORM_REAL
    switch (utlType) {
        case UTL_WAVEFORM_TYPE_ARBITRARY:
            dspType = DSP_WAVEFORM_REAL; // complex type not supported in prism
            break;
        case UTL_WAVEFORM_TYPE_SINE:
            dspType = DSP_WAVEFORM_SINEWAVE;
            break;
        case UTL_WAVEFORM_TYPE_NULL_SINE:
            dspType = DSP_WAVEFORM_NULL_SINEWAVE;
            break;
        case UTL_WAVEFORM_TYPE_RAMP:
            dspType = DSP_WAVEFORM_RAMP;
            break;
        case UTL_WAVEFORM_TYPE_TRIANGLE:
            dspType = DSP_WAVEFORM_TRIANGLE;
            break;
        default:
            break; // should never be here
    }
    return DSPWaveformTypeS(dspType);
}

// ---------------------------------------------------------------------------
// returns maximum variation of PRISM instrument installed is the system
// ---------------------------------------------------------------------------
int PrismSupport::MaxPrismVariation()
{
    static int maxPrismVariation = -1;
    if (maxPrismVariation == -1) {
        Core::Resource awgprism_rsrc("AWGPRISM"); // Note: it could be either of the resource types
        for (Core::SlotRsrcIter sItr(awgprism_rsrc); !sItr.atEnd(); ++sItr) {
            int slotVar = atoi(sItr.getInstrument().getId().variationId().c_str());
            if (slotVar > maxPrismVariation) {
                maxPrismVariation = slotVar;
            }
        }
    }
    return (maxPrismVariation);
}

// ---------------------------------------------------------------------------
// returns string representing decoded Propperty Descriptor value
// ---------------------------------------------------------------------------
std::string PrismSupport::DecodePropDesc(int desc)
{
    std::string propDesc;
    propDesc += "[ ";
    if (desc == 0) {
        propDesc += "Normal";
    }
    else {
        if (desc & UTL_PROPERTY_WITHOUT_CACHE)                propDesc += "WO_Cache, ";
        if (desc & UTL_PROPERTY_WITHOUT_VALIDATE)             propDesc += "WO_Validate, ";
        if (desc & UTL_PROPERTY_WITHOUT_WRITE)                propDesc += "WO_Write, ";
        if (desc & UTL_PROPERTY_WITHOUT_READ)                 propDesc += "WO_Read, ";
        if (desc & UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS) propDesc += "WO_ConstConstr, ";
        if (desc & UTL_PROPERTY_WITHOUT_GLOBAL_SS)            propDesc += "WO_GSS, ";
        if (desc & UTL_PROPERTY_WITHOUT_LOCAL_SS)             propDesc += "WO_LSS, ";
        if (desc & UTL_PROPERTY_WITH_PARAMCHECK_SUPPORT)      propDesc += "PARAMCHK, ";
        if (desc & UTL_PROPERTY_WITH_CONCURRENT_CACHE)        propDesc += "CONCACHE, ";
        if (desc & UTL_PROPERTY_BACKGROUND_READ)              propDesc += "BGREAD, ";
        if (desc & UTL_PROPERTY_BACKGROUND_WRITE)             propDesc += "BGWRITE, ";
        if (desc & UTL_PROPERTY_THREAD_SAFE)                  propDesc += "THRDSAFE, ";
    }
    propDesc += " ]";
    return (propDesc);
}

// ---------------------------------------------------------------------------
// returns string representing decoded Propperty ValueType value
// ---------------------------------------------------------------------------
std::string PrismSupport::DecodeValueType(int value_type)
{
    std::string valueTypeDesc;
    valueTypeDesc += "[ ";
    if (value_type == 0) {
        valueTypeDesc += "Invalid";
    }
    else {
        if (value_type & UTL_PROPERTY_VALUE_S)             valueTypeDesc += "S, ";
        if (value_type & UTL_PROPERTY_VALUE_S1D)           valueTypeDesc += "S1D, ";
        if (value_type & UTL_PROPERTY_VALUE_S2D)           valueTypeDesc += "S2D, ";
        if (value_type & UTL_PROPERTY_VALUE_M)             valueTypeDesc += "M, ";
        if (value_type & UTL_PROPERTY_VALUE_M1D)           valueTypeDesc += "M1D, ";
        if (value_type & UTL_PROPERTY_VALUE_M2D)           valueTypeDesc += "M2D, ";
        if (value_type & UTL_PROPERTY_VALUE_PM1D)          valueTypeDesc += "PM1D, ";
        if (value_type & UTL_PROPERTY_VALUE_PM2D)          valueTypeDesc += "PM2D, ";
        if (value_type & UTL_PROPERTY_VALUE_GENERIC)       valueTypeDesc += "GEN, ";
        if (value_type & UTL_PROPERTY_VALUE_GENERIC_PINML) valueTypeDesc += "GENPINML,";
        if (value_type & UTL_PROPERTY_VALUE_INT)           valueTypeDesc += "INT, ";
        if (value_type & UTL_PROPERTY_VALUE_UNSIGNED)      valueTypeDesc += "UINT, ";
        if (value_type & UTL_PROPERTY_VALUE_FLOAT)         valueTypeDesc += "FLOAT, ";
        if (value_type & UTL_PROPERTY_VALUE_BOOL)          valueTypeDesc += "BOOL, ";
        if (value_type & UTL_PROPERTY_VALUE_STRING)        valueTypeDesc += "STR, ";
        if (value_type & UTL_PROPERTY_VALUE_ENUM)          valueTypeDesc += "ENUM, ";
        if (value_type & UTL_PROPERTY_VALUE_STRUCT)        valueTypeDesc += "STRUCT, ";
        if (value_type & UTL_PROPERTY_VALUE_PIN)           valueTypeDesc += "PIN, ";
        if (value_type & UTL_PROPERTY_VALUE_PINML)         valueTypeDesc += "PINML, ";
        if (value_type & UTL_PROPERTY_VALUE_BASICVAR)      valueTypeDesc += "BVAR, ";
    }
    valueTypeDesc += " ]";
    return (valueTypeDesc);
}

// ---------------------------------------------------------------------------
// Dumps basic property information (Id, Name, Desc, ValueType)
// ---------------------------------------------------------------------------
void PrismSupport::DumpBasicPropInfo(UTL_PROPERTY *prop)
{
    if (prop) {
        int id = prop->GetID(), descriptor = prop->GetDescription(), value_type = prop->GetValueType();
        std::cout << "Id: " << std::setw(3) << id
                  << ", Name: " << std::setw(32) << ((id > 0) ? prop->GetName() : "")
                  << ", Desc: " << PrismSupport::DecodePropDesc(descriptor)
                  << ", ValueType: " << PrismSupport::DecodeValueType(value_type)
                  << std::endl;
    }
}

// ---------------------------------------------------------------------------
// Dump property information (Basic + additional supported)
// ---------------------------------------------------------------------------
void PrismSupport::DumpPropInfo(UTL_PROPERTY *prop)
{
    if (prop) {
        PrismSupport::DumpBasicPropInfo(prop);
        std::cout << "    HasCache(): " << prop->HasCache()
                  << ", HasConcurrentCache(): "     << prop->HasConcurrentCache()
                  << ", HasConstantConstraints(): " << prop->HasConstantConstraints()
                  << ", HasParamCheckSupport(): "   << prop->HasParamCheckSupport()
                  << std::endl
                  << "    HasGlobalStoredStateSupport(): "  << prop->HasGlobalStoredStateSupport()
                  << ", HasLocalStoredStateSupport(): " << prop->HasLocalStoredStateSupport()
                  << std::endl
                  << "    HasRead(): "       << prop->HasRead()
                  << ", HasWrite(): "    << prop->HasWrite()
                  << ", HasValidate(): " << prop->HasValidate()
                  << std::endl
                  << "    IsThreadSafe(): "       << prop->IsThreadSafe()
                  << ", GetSectionNum(): "    << prop->GetSectionNum()
                  << std::endl;
    }
}

// ---------------------------------------------------------------------------
// Enable warning messages for changing MEMs switches while DACs are non-zero
// ---------------------------------------------------------------------------
void PrismSupport::EnableHotSwitchDetection()
{
    std::cout << "Hot switch detection was previously " << (detectHotSwitching ? "enabled." : "disabled.") << std::endl;
    detectHotSwitching = true;
    std::cout << "Hot switch detection is now enabled." << std::endl;
}

// ---------------------------------------------------------------------------
// Disable warning messages for changing MEMs switches while DACs are non-zero
// ---------------------------------------------------------------------------
void PrismSupport::DisableHotSwitchDetection()
{
    std::cout << "Hot switch detection was previously " << (detectHotSwitching ? "enabled." : "disabled.") << std::endl;
    detectHotSwitching = false;
    std::cout << "Hot switch detection is now disabled." << std::endl;
}

// ---------------------------------------------------------------------------
// Read the values of AWG VCM, VOS, and ASF DACs and give warning if non-zero
// ---------------------------------------------------------------------------
void PrismSupport::CheckAwgDacs(Core::Register &reg, const std::string &method)
{
    if (!detectHotSwitching)
        return;
    using namespace SEG1::PRISM;
    const double curVcm = (((reg.read(SRC_VCM_DAC_REF1) >> SRC_VCM_DAC_REF1_VAL_OFFSET) & SRC_VCM_DAC_REF1_VAL) * SRC_VCM_DAC_REF1_VAL_LSB);
    const double curVos = (((reg.read(SRC_VOS_DAC_REF) >> SRC_VOS_DAC_REF_VAL_OFFSET) & SRC_VOS_DAC_REF_VAL) * SRC_VOS_DAC_REF_VAL_LSB);
    const double curAmp = (((reg.read(SRC_TONE_CUR_PROF0_H) >> SRC_TONE_CUR_PROF0_H_ASF_OFFSET) & SRC_TONE_CUR_PROF0_H_ASF) * SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
    const unsigned int vcmMode = ((reg.read(VCM_CONNECT) >> VCM_CONNECT_VCM_CON_OFFSET) & VCM_CONNECT_VCM_CON);
    if ((curVcm != 0) && (vcmMode != 0))
        std::cout << method << ": You are attempting to connect/disconnect while AWG VCM value is " << curVcm << std::endl;
    if (curVos != 0)
        std::cout << method << ": You are attempting to connect/disconnect while AWG VOS value is " << curVos << std::endl;
    if (curAmp != 0)
        std::cout << method << ": You are attempting to connect/disconnect while AWG ASF value is " << curAmp << std::endl;
}

// ---------------------------------------------------------------------------
// Read the value of DIG VCM DAC and give warning if non-zero
// ---------------------------------------------------------------------------
void PrismSupport::CheckDigDacs(Core::Register &reg, const std::string &method)
{
    if (!detectHotSwitching)
        return;
    using namespace SEG1::PRISM;
    const double curVcm = (((reg.read(DIG_VCM_DAC_REF1) >> DIG_VCM_DAC_REF1_VAL_OFFSET) & DIG_VCM_DAC_REF1_VAL) * DIG_VCM_DAC_REF1_VAL_LSB);
    const unsigned int vcmMode = ((reg.read(VCM_CONNECT) >> VCM_CONNECT_VCM_CON_OFFSET) & VCM_CONNECT_VCM_CON);
    if ((curVcm != 0) && (vcmMode != 0))
        std::cout << method << ": You are attempting to connect/disconnect while DIG VCM value is " << curVcm << std::endl;
}

// ---------------------------------------------------------------------------
// Read either AWG or DIG DACs, based on the hardware type of the pin passed
// ---------------------------------------------------------------------------
void PrismSupport::CheckDacs(Core::Register &reg, const utl_PinSRec& pin, const int hwTypeAwg, const std::string &method)
{
    if (!detectHotSwitching)
        return;
    if (pin.GetHardwareType() == hwTypeAwg)
        CheckAwgDacs(reg, method);
    else
        CheckDigDacs(reg, method);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// class PrismAdapterboardSupport
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// -----------------------------------------------------------------
// Private Constructor
// -----------------------------------------------------------------
PrismAdapterboardSupport::PrismAdapterboardSupport()
{
    /* Intentionally left blank */
}

// -----------------------------------------------------------------
// One-time instantiator
// -----------------------------------------------------------------
PrismAdapterboardSupport *PrismAdapterboardSupport::getInstance()
{
    static PrismAdapterboardSupport *supportObject = new PrismAdapterboardSupport();
    return supportObject;
}

// -----------------------------------------------------------------
// Goes through all adapterboard pins and for each channel, assigns
// each resource (AP/AN/BP/etc...) to an adapterboard pin name
// -----------------------------------------------------------------
void PrismAdapterboardSupport::InitializePinMap(const int hwTypeAwg, const int hwTypeDig, const int hwTypeAwgAlt, const int hwTypeDigAlt, const int hwTypeAwgVcm, const int hwTypeDigVcm, const int hwTypeAwgVcmAlt, const int hwTypeDigVcmAlt)
{
    const std::vector<int> hwTypes = {hwTypeAwg, hwTypeDig, hwTypeAwgAlt, hwTypeDigAlt, hwTypeAwgVcm, hwTypeDigVcm, hwTypeAwgVcmAlt, hwTypeDigVcmAlt};
    PinML const &allPins(TestProg.GetActiveAdapterboard().GetPinList());
    if (allPins.Valid()) {
        utl_IPinML iPins(UTL_GetInternalPinML(allPins));
        iPins.DisableInvalidPins();
        iPins.SetFilter(hwTypes);

        for (utl_IPinMLIter iter = iPins.Begin(); !iter.End(); iter++) {
            const utl_PinSRec &pinSRec(*iter);
            int const myHwType = pinSRec.GetHardwareType();
            int const instance = pinSRec.GetInstance();
            int const resId(PrismConfigSupport::getChannelFirstRsrcItem(pinSRec.GetTesterBusResourceItem()).getRsrcNum());
            StringS pinName = pinSRec.GetPinName();
            ChannelResources &chanRes = channelResourcesMap[resId];

            if (myHwType == hwTypeAwg || myHwType == hwTypeDig) {
                if (PrismSupport::isAPpin(instance))
                    chanRes.APpin = pinName;
                else if (PrismSupport::isANpin(instance))
                    chanRes.ANpin = pinName;
                else if (PrismSupport::isBPpin(instance))
                    chanRes.BPpin = pinName;
                else if (PrismSupport::isBNpin(instance))
                    chanRes.BNpin = pinName;
            }
            else if (myHwType == hwTypeAwgAlt || myHwType == hwTypeDigAlt) {
                if (PrismSupport::isPpin(instance)) // returns true if instance is even
                    chanRes.ALTPpin = pinName;
                else if (PrismSupport::isNpin(instance)) // returns true if instance is odd
                    chanRes.ALTNpin = pinName;
            }
            else if (myHwType == hwTypeAwgVcm || myHwType == hwTypeDigVcm) {
                if (PrismSupport::isPpin(instance)) // returns true if instance is even
                    chanRes.VCM1pin = pinName;
                else if (PrismSupport::isNpin(instance)) // returns true if instance is odd
                    chanRes.VCM2pin = pinName;
            }
            else if (myHwType == hwTypeAwgVcmAlt || myHwType == hwTypeDigVcmAlt) {
                chanRes.VCMALTpin = pinName; // only 1 VCM_ALT resource per channel
            }
        }
    }
}

// ---------------------------------------------------------------------------
// Returns the adapterboard rsrc names (AP/AN/BP/etc...) for the given channel
// ---------------------------------------------------------------------------
const ChannelResources &PrismAdapterboardSupport::GetChannelResources(const utl_PinSRec &pin) const
{
    int const resId(PrismConfigSupport::getChannelFirstRsrcItem(pin.GetTesterBusResourceItem()).getRsrcNum());
    std::map<int, ChannelResources>::const_iterator myChannelResources = channelResourcesMap.find(resId);
    bool const channelFound(myChannelResources != channelResourcesMap.end());
    if (channelFound)
        return myChannelResources->second;
    static ChannelResources nullRsrcs;
    return nullRsrcs;
}

// ---------------------------------------------------------------------------
// Dumper that displays all channel resources
// ---------------------------------------------------------------------------
void PrismAdapterboardSupport::DumpChannelResources() const
{
    std::map<int, ChannelResources>::const_iterator mapItr;
    std::cout << "-----------------------------------------\n"
              << "---- Adapterboard resource name dump ----\n";
    for (mapItr = channelResourcesMap.begin(); mapItr != channelResourcesMap.end(); ++mapItr) {
        const ChannelResources rsrcs = mapItr->second;
        std::cout << "Channel ID [" << mapItr->first << "]: AP = " << rsrcs.APpin
                  << "\n                  AN = " << rsrcs.ANpin
                  << "\n                  BP = " << rsrcs.BPpin
                  << "\n                  BN = " << rsrcs.BNpin
                  << "\n                ALTP = " << rsrcs.ALTPpin
                  << "\n                ALTN = " << rsrcs.ALTNpin
                  << "\n                VCM1 = " << rsrcs.VCM1pin
                  << "\n                VCM2 = " << rsrcs.VCM2pin
                  << "\n             VCM_ALT = " << rsrcs.VCMALTpin
                  << "\n-----------------------------------------\n";
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

PTConstraintHelper::PTConstraintHelper()
{
    // Intentionally left blank
}

PTConstraintHelper::~PTConstraintHelper()
{
    // Intentionally left blank
}

// get user pin type constraints (defaulted to UTL_VOID)
void PTConstraintHelper::getPTConstraints(utl_PinSRec const &pinSRec, FloatS &csmin, FloatS &csmax)
{
    // initialize to default = no user pt constraints
    csmin = UTL_VOID;
    csmax = UTL_VOID;

    // get user constraints
    unsigned const pinTypeId(pinSRec.GetPinTypeID());
    ConstraintMap::const_iterator ctr(constraints.find(pinTypeId));
    if (ctr == constraints.end()) {
        if (utl_PinSRec::MaxPinTypeID > pinTypeId) {
            UTLPinType pinType(pinTypeId);
            if (pinType.Valid() && pinType.GetUserConstraints(PINTYPE_VOLTAGE, csmin, csmax))
                ctr = constraints.insert(ctr, std::make_pair(pinTypeId, Constraint(csmin, csmax)));
        }
    }
    else {
        csmin = ctr->second.csmin;
        csmax = ctr->second.csmax;
    }
}

// ---------------------------------------------------------------------------
// PRISMIndexer class: allows PrismConnectState cache to be per-channel
// ---------------------------------------------------------------------------
PRISMIndexer::PRISMIndexer(Core::InstrumentTypeInfo const &tInfoPRISM) :
    slotOffset(tInfoPRISM.getSlotList().last() + 1, -1),
    itemsPerInstr(PHX_PRISM::MAX_RESOURCES_PER_SEGMENT_AWGPRISM + PHX_PRISM::MAX_RESOURCES_PER_SEGMENT_DIGPRISM),
    HwTypeAwg(-1), HwTypeDig(-1), HwTypeAwgAlt(-1), HwTypeDigAlt(-1), HwTypeAwgVcm(-1), HwTypeDigVcm(-1), HwTypeAwgVcmAlt(-1), HwTypeDigVcmAlt(-1)
{
    // DIG channel caches followed by AWG channel caches
    int cacheOffs(0);
    for (Cosmos::BitMask::iterator itr(tInfoPRISM.getSlotList().begin()); !itr.atEnd(); ++itr, cacheOffs += itemsPerInstr)
        slotOffset[*itr] = cacheOffs;

    cacheSize = cacheOffs;
#ifdef PRISM_DEBUG_INDEXER
    std::cout<<"PRISMIndexer: cacheSize=" << cacheSize << ", slotOffset size=" << slotOffset.size() <<std::endl;
    int idx(0);
    for (IndexOffsetBySlot::const_iterator gtr(slotOffset.begin()), gEnd(slotOffset.end()); gtr != gEnd; ++gtr, ++idx) {
        if ((*gtr) != -1) std::cout<<"    Slot["<<std::setw(2)<<idx<<"]="<<(*gtr)<<std::endl;
    }
#endif
}

// ---------------------------------------------------------------------------

PRISMIndexer::~PRISMIndexer()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

int PRISMIndexer::GetPinInstance(utl_PinSRec const &pinSRec) const
{
    int instance = pinSRec.GetInstance();
    int chInstance = instance;
    int pinHwType = pinSRec.GetHardwareType();
    if      (pinHwType == HwTypeAwg      ) { chInstance = ((instance & 0x1F) >> 2) + 0; } // (instance % 32) / 4 + 0
    else if (pinHwType == HwTypeDig      ) { chInstance = ((instance & 0x1F) >> 2) + 8; } // (instance % 32) / 4 + 8
    else if (pinHwType == HwTypeAwgAlt   ) { chInstance = ((instance & 0x0F) >> 1) + 0; } // (instance % 16) / 2 + 0
    else if (pinHwType == HwTypeDigAlt   ) { chInstance = ((instance & 0x0F) >> 1) + 8; } // (instance % 16) / 2 + 8
    else if (pinHwType == HwTypeAwgVcm   ) { chInstance = ((instance & 0x0F) >> 1) + 0; } // (instance % 16) / 2 + 0
    else if (pinHwType == HwTypeDigVcm   ) { chInstance = ((instance & 0x0F) >> 1) + 8; } // (instance % 16) / 2 + 8
    else if (pinHwType == HwTypeAwgVcmAlt) { chInstance = ((instance & 0x07) >> 0) + 0; } // (instance %  8) / 1 + 0
    else if (pinHwType == HwTypeDigVcmAlt) { chInstance = ((instance & 0x07) >> 0) + 8; } // (instance %  8) / 1 + 8
#ifdef PRISM_DEBUG_INDEXER
    std::cout << "PRISMIndexer::GetPinInstance(S" <<std::setw(2) << pinSRec.GetBoardSlot() << ".C" <<std::setw(2) << pinSRec.GetBoardChannel() << ".Name:" << pinSRec.GetResourceName() << ") = "
              << std::setw(4) << slotOffset[pinSRec.GetBoardSlot()] + chInstance
              << " vs "
              <<std::setw(4) << UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer().GetPinInstance(pinSRec)
              <<std::endl;
#endif
    // find out which relative location of the channel in the cache depending on how many itemsPerInstr
    return slotOffset[pinSRec.GetBoardSlot()] + chInstance;
}

// ---------------------------------------------------------------------------

int PRISMIndexer::GetNumInstances(int numInstances) const
{
#ifdef PRISM_DEBUG_INDEXER
    std::cout << "PRISMIndexer::GetNumInstances(" << numInstances << ") "
              << ((!numInstances) ? numInstances : cacheSize)
              << " vs "
              << UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer().GetNumInstances(numInstances)
              << std::endl;
#endif
    return (!numInstances) ? numInstances : cacheSize;
}

// ---------------------------------------------------------------------------

void PRISMIndexer::RegisterHwTypes(int hwTypeAwg, int hwTypeDig, int hwTypeAwgAlt, int hwTypeDigAlt, int hwTypeAwgVcm, int hwTypeDigVcm, int hwTypeAwgVcmAlt, int hwTypeDigVcmAlt)
{
    HwTypeAwg       = hwTypeAwg;
    HwTypeDig       = hwTypeDig;
    HwTypeAwgAlt    = hwTypeAwgAlt;
    HwTypeDigAlt    = hwTypeDigAlt;
    HwTypeAwgVcm    = hwTypeAwgVcm;
    HwTypeDigVcm    = hwTypeDigVcm;
    HwTypeAwgVcmAlt = hwTypeAwgVcmAlt;
    HwTypeDigVcmAlt = hwTypeDigVcmAlt;
#ifdef PRISM_DEBUG_INDEXER
    std::cout << "PRISMIndexer::RegisterHwTypes():"
              << "    HwTypeAwg:       " << HwTypeAwg << std::endl
              << "    HwTypeDig:       " << HwTypeDig << std::endl
              << "    HwTypeAwgAlt:    " << HwTypeAwgAlt << std::endl
              << "    HwTypeDigAlt:    " << HwTypeDigAlt << std::endl
              << "    HwTypeAwgVcm:    " << HwTypeAwgVcm << std::endl
              << "    HwTypeDigVcm:    " << HwTypeDigVcm << std::endl
              << "    HwTypeAwgVcmAlt: " << HwTypeAwgVcmAlt << std::endl
              << "    HwTypeDigVcmAlt: " << HwTypeDigVcmAlt << std::endl;
#endif
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

bool PRISM_PR_TRIGGER_SYNCLINE::Validate(const utl_IPinML& pins, const IntM1D& syncRefLine) const
{
    utl_IPinMLIter pinItr;
    utl_IRIntM1DIter syncRefLineItr(syncRefLine, pinItr);

    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int const syncRefNum(*syncRefLineItr);
        if(syncRefNum == -1)
            return false;
    }
    return true;
}

// ---------------------------------------------------------------------------

UNSUPPORTED_PR_STRUCT_PINML::UNSUPPORTED_PR_STRUCT_PINML(int property_id, char const *boardName, char const *apiName) :
    UTL_PROPERTY_STRUCT_PINML(property_id, UTL_PROPERTY_WRITE_ONLY),
    boardName(boardName), apiName(apiName)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

bool UNSUPPORTED_PR_STRUCT_PINML::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
    std::ostringstream stm;
    stm << boardName << ": " << apiName << " is not supported.";
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, stm.str().c_str());
    return false;
}

// ---------------------------------------------------------------------------

UNSUPPORTED_PR_FLOAT_PM1D::UNSUPPORTED_PR_FLOAT_PM1D(int property_id, int maxRsrcPerBucket, double init, char const *boardName, char const *apiName) :
    UTL_PROPERTY_FLOAT_PM1D(property_id, UTL_PROPERTY_WRITE_ONLY, maxRsrcPerBucket, init),
    boardName(boardName), apiName(apiName)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

bool UNSUPPORTED_PR_FLOAT_PM1D::Validate(utl_IPinML const &pins, FloatM1D const &value) const
{
    std::ostringstream stm;
    stm << boardName << ": " << apiName << " is not supported.";
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, stm.str().c_str());
    return false;
}

// ---------------------------------------------------------------------------

void UNSUPPORTED_PR_FLOAT_PM1D::GetConstraints(double &min, double &max) const
{
    min = UTL_VOID_VALUE;
    max = UTL_VOID_VALUE;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
