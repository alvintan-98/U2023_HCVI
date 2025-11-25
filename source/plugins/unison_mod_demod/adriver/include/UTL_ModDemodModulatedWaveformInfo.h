// Copyright 2023 Cohu

#pragma once
#include <Unison.h>

#include <memory>

#include "UTL_ModDemod5GNR.h"
#include "UTL_ModDemodDot11axEnums.h"
#include "UTL_ModDemodLte.h"
#include "UTL_ModDemodRfWaveformInfo.h"

namespace UTL {
namespace APPS {
namespace RfModulation {

/**
 * @brief Class used to access Wlan specific data from an existing waveform in memory.
 * 
 * This class can only be used to access the Wlan data from waveform data that has been previously loaded using RfWaveformInfo.
 * Additionally the requested carrier must be of type InfoType::WLAN to be able to access Wlan specific data.
 * 
 */
class WlanWaveformInfo {
   public:

    /**
     * @brief Construct a new Wlan Waveform Info accessor using an existing RfWaveformInfo object.
     * 
     * Will grab the first carrier in the waveform that has type InfoType::WLAN.
     * 
     * @param BasicInfo 
     */
    explicit WlanWaveformInfo(const RfWaveformInfo& BasicInfo);

    /**
     * @brief Construct a new Wlan Waveform Info accessor using an existing RfWaveformInfo object.
     * 
     * Specificy the carrier to retreive the info type from. The user can retrieve the the carrier type of each carrier using RfWaveformInfo::GetWaveformInfo()
     * 
     * @param BasicInfo 
     * @param Carrier 
     */
    explicit WlanWaveformInfo(const RfWaveformInfo& BasicInfo, const UnsignedS& Carrier);


    StringS GetWaveId() const;

    FloatM1D GetRefArray() const;
    
    UnsignedM GetRefArrayHash() const;

    FloatS GetRefSampleRate() const;

    DOT11AX_CYCLIC_PREFIX_INTERVAL GetCyclicPrefix() const;

    DOT11AX_PPDU_FORMAT GetPpduFormat() const;

    DOT11AX_SIGNAL_BANDWIDTH GetChannelBandwidth() const;

    DOT11AX_HE_LTF_LENGTH GetLtfLength() const;

/// @cond INTERNAL
    ~WlanWaveformInfo();
    WlanWaveformInfo(const WlanWaveformInfo& other) = delete;
    WlanWaveformInfo& operator=(WlanWaveformInfo const& other) = delete;

    WlanWaveformInfo(WlanWaveformInfo&& other) noexcept;
    WlanWaveformInfo& operator=(WlanWaveformInfo&& other) noexcept;

   private:
    class WlanWaveformInfoImpl;
    std::unique_ptr<WlanWaveformInfoImpl> m_info;
/// @endcond 
};

/**
 * @brief Class used to access Nr5g specific data from an existing waveform in memory.
 * 
 * This class can only be used to access the Nr5g data from waveform data that has been previously loaded using RfWaveformInfo.
 * Additionally the requested carrier must be of type InfoType::NR5G to be able to access NR5G specific data.
 * 
 */
class Nr5gWaveformInfo {
   public:
    explicit Nr5gWaveformInfo(const RfWaveformInfo& BasicInfo);
    explicit Nr5gWaveformInfo(const RfWaveformInfo& BasicInfo, const UnsignedS& Carrier);

    StringS GetWaveId() const;

    FloatS GetRefSampleRate() const;

    FloatM1D GetRefArray() const;
    
    UnsignedM GetRefArrayHash() const;

    NR5G_BANDWIDTH GetChannelBandwidth() const;

    NR5G_FREQ_RANGE GetFrequencyRange() const;

    NR5G_NUMEROLOGY GetNumerology() const;

    NR5G_PUSCH_MAPPING_TYPE GetPuschType() const;

    NR5G_DMRS_DURATION GetDmrsDuration() const;

    NR5G_DMRS_TYPEA_POS GetDmrsPosition() const;

    NR5G_DMRS_CONFIG GetDmrsConfiguration() const;

    IntS GetDmrsAddPosition() const;

    BoolS GetTransformPrecoding() const;

/// @cond INTERNAL
    ~Nr5gWaveformInfo();
    Nr5gWaveformInfo(const Nr5gWaveformInfo& other) = delete;
    Nr5gWaveformInfo& operator=(Nr5gWaveformInfo const& other) = delete;
    Nr5gWaveformInfo(Nr5gWaveformInfo&& other) noexcept;
    Nr5gWaveformInfo& operator=(Nr5gWaveformInfo&& other) noexcept;

   private:
    class Nr5gWaveformInfoImpl;
    std::unique_ptr<Nr5gWaveformInfoImpl> m_info;
/// @endcond 
};

/**
 * @brief Class used to access Lte specific data from an existing waveform in memory.
 * 
 * This class can only be used to access the Lte data from waveform data that has been previously loaded using RfWaveformInfo.
 * Additionally the requested carrier must be of type InfoType::LTE to be able to access Lte specific data.
 * 
 */
class LteWaveformInfo {
   public:
    explicit LteWaveformInfo(const RfWaveformInfo& BasicInfo);
    explicit LteWaveformInfo(const RfWaveformInfo& BasicInfo, const UnsignedS& Carrier);

    StringS GetWaveId() const;

    FloatS GetRefSampleRate() const;

    FloatM1D GetRefArray() const;
    
    UnsignedM GetRefArrayHash() const;

    LteBandwidth GetChannelBandwidth() const;

    LteCpType GetCpType() const;

    LteLinkDirection GetLinkDirection() const;

    LteUdConfig GetUdConfig() const;

    LteFrameStructure GetFrameStructure() const;
    
    LteSubcarrierSpacing GetSubcarrierSpacing() const;

/// @cond INTERNAL
    ~LteWaveformInfo();
    LteWaveformInfo(const LteWaveformInfo& other) = delete;
    LteWaveformInfo& operator=(LteWaveformInfo const& other) = delete;
    LteWaveformInfo(LteWaveformInfo&& other) noexcept;
    LteWaveformInfo& operator=(LteWaveformInfo&& other) noexcept;

   private:
    class LteWaveformInfoImpl;
    std::unique_ptr<LteWaveformInfoImpl> m_info;
/// @endcond 
};

/**
 * @brief Class used to access Bluetooth specific data from an existing waveform in memory.
 * 
 * This class can only be used to access the Bluetooth data from waveform data that has been previously loaded using RfWaveformInfo.
 * Additionally the requested carrier must be of type InfoType::BLUETOOTH to be able to access Bluetooth specific data.
 * 
 */
class BluetoothWaveformInfo {
   public:
    explicit BluetoothWaveformInfo(const RfWaveformInfo& BasicInfo);
    explicit BluetoothWaveformInfo(const RfWaveformInfo& BasicInfo, const UnsignedS& Carrier);

    StringS GetWaveId() const;

/// @cond INTERNAL
    ~BluetoothWaveformInfo();
    BluetoothWaveformInfo(const BluetoothWaveformInfo& other) = delete;
    BluetoothWaveformInfo& operator=(BluetoothWaveformInfo const& other) = delete;
    BluetoothWaveformInfo(BluetoothWaveformInfo&& other) noexcept;
    BluetoothWaveformInfo& operator=(BluetoothWaveformInfo&& other) noexcept;

   private:
    class BluetoothWaveformInfoImpl;
    std::unique_ptr<BluetoothWaveformInfoImpl> m_info;
/// @endcond
};

/**
 * @brief Class used to access Cdma specific data from an existing waveform in memory.
 * 
 * This class can only be used to access the Cdma data from waveform data that has been previously loaded using RfWaveformInfo.
 * Additionally the requested carrier must be of type InfoType::CDMA to be able to access Cdma specific data.
 * 
 */
class CdmaWaveformInfo {
    public:
    explicit CdmaWaveformInfo(const RfWaveformInfo& BasicInfo);
    explicit CdmaWaveformInfo(const RfWaveformInfo& BasicInfo, const UnsignedS& Carrier);

    StringS GetWaveId() const;

    FloatM1D GetRefSpectrum() const;

    FloatS GetReferenceSampleRate() const;

    FloatM1D GetFilter() const;

    FloatM1D GetIdealI() const;

    FloatM1D GetIdealQ() const;

    FloatS GetChipRate() const;

    IntS GetOversamplingRatio() const;

    UnsignedS GetNumSlots() const;

/// @cond INTERNAL
    ~CdmaWaveformInfo();
    CdmaWaveformInfo(const CdmaWaveformInfo& other) = delete;
    CdmaWaveformInfo& operator=(CdmaWaveformInfo const& other) = delete;
    CdmaWaveformInfo(CdmaWaveformInfo&& other) noexcept;
    CdmaWaveformInfo& operator=(CdmaWaveformInfo&& other) noexcept;

    private:
    class CdmaWaveformInfoImpl;
    std::unique_ptr<CdmaWaveformInfoImpl> m_info;
/// @endcond 
};

/**
 * @brief Class used to access Edge specific data from an existing waveform in memory.
 * 
 * This class can only be used to access the Edge data from waveform data that has been previously loaded using RfWaveformInfo.
 * Additionally the requested carrier must be of type InfoType::EDGE to be able to access Edge specific data.
 * 
 */
class EdgeWaveformInfo {
    public:
    explicit EdgeWaveformInfo(const RfWaveformInfo& BasicInfo);
    explicit EdgeWaveformInfo(const RfWaveformInfo& BasicInfo, const UnsignedS& Carrier);

    StringS GetWaveId() const;

    FloatM1D GetRefSpectrum() const;

    FloatS GetReferenceSampleRate() const;

    FloatM1D GetFilter() const;

    FloatM1D GetIdealI() const;

    FloatM1D GetIdealQ() const;

    FloatS GetChipRate() const;

    IntS GetOversamplingRatio() const;
    
    UnsignedS GetSliceSize() const;

/// @cond INTERNAL
    ~EdgeWaveformInfo();
    EdgeWaveformInfo(const EdgeWaveformInfo& other) = delete;
    EdgeWaveformInfo& operator=(EdgeWaveformInfo const& other) = delete;
    EdgeWaveformInfo(EdgeWaveformInfo&& other) noexcept;
    EdgeWaveformInfo& operator=(EdgeWaveformInfo&& other) noexcept;

    private:
    class EdgeWaveformInfoImpl;
    std::unique_ptr<EdgeWaveformInfoImpl> m_info;
/// @endcond 
};

}  // namespace RfModulation
}  // namespace APPS
}  // namespace UTL
