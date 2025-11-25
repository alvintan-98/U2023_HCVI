// Copyright 2022 Cohu
#include "UTL_ModDemodModulatedWaveformInfo.h"
#include "WaveformSupport.h"
#include "dev/UnisonErrors.h"

namespace UTL
{
    namespace APPS
    {
        namespace RfModulation
        {
            class WlanWaveformInfo::WlanWaveformInfoImpl
            {
            public:
                explicit WlanWaveformInfoImpl(const StringS &waveId)
                    : m_waveId(waveId),
                      m_search(searchType::first_available),
                      m_row(0) {}

                // Use this to access the specific get functions for this class
                Dot11Info *getInfoPtr() { return static_cast<Dot11Info *>(waveHandle()->GetInfo(InfoType::WLAN, m_row, m_search)); }

                WaveConfig* waveHandle() { return GetDefaultWaveLibrary().GetConfig(static_cast<std::string>(m_waveId)); }

                StringS m_waveId;
                searchType m_search;
                unsigned m_row;
            };

            WlanWaveformInfo::WlanWaveformInfo(const RfWaveformInfo &BasicInfo)
                : m_info(std::unique_ptr<WlanWaveformInfoImpl>(new WlanWaveformInfoImpl(BasicInfo.GetWaveId())))
            {

                m_info->m_search = searchType::first_available;

                if (!m_info->waveHandle())
                {
                    return;
                }

                if (m_info->getInfoPtr() == nullptr)
                {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Error::Waveform does not have any carriers with wlan info", NO_SITES,
                        m_info->m_waveId, __FILE__, __LINE__);
                }
            }

            WlanWaveformInfo::WlanWaveformInfo(const RfWaveformInfo &BasicInfo, const UnsignedS &Carrier)
                : m_info(std::unique_ptr<WlanWaveformInfoImpl>(new WlanWaveformInfoImpl(BasicInfo.GetWaveId())))
            {

                m_info->m_search = searchType::exact_row;
                m_info->m_row = Carrier;

                if (!m_info->waveHandle())
                {
                    return;
                }

                if (m_info->getInfoPtr() == nullptr)
                {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Error::Waveform does not have any carriers with wlan info", NO_SITES,
                        m_info->m_waveId, __FILE__, __LINE__);
                }
            }

            StringS WlanWaveformInfo::GetWaveId() const { return m_info->m_waveId; }

            FloatM1D WlanWaveformInfo::GetRefArray() const
            {
                if (!m_info->waveHandle())
                {
                    return FloatM1D(0.0); // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return FloatM1D(0.0);
                }

                return infoPtr->GetRefArray();
            }
            
            UnsignedM WlanWaveformInfo::GetRefArrayHash() const
            {
                if (!m_info->waveHandle())
                {
                    return UnsignedM(0); // TODO(nperiasamy) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return UnsignedM(0);
                }
                return infoPtr->GetRefArrayHash();
            }

            FloatS WlanWaveformInfo::GetRefSampleRate() const
            {
                if (!m_info->waveHandle())
                {
                    return 0.0; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0.0;
                }
                return infoPtr->GetRefSampleRate();
            }

            DOT11AX_CYCLIC_PREFIX_INTERVAL WlanWaveformInfo::GetCyclicPrefix() const
            {
                if (!m_info->waveHandle())
                {
                    return CP_1_4TH; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return CP_1_4TH;
                }

                return infoPtr->GetPrefixInterval();
            }

            DOT11AX_PPDU_FORMAT WlanWaveformInfo::GetPpduFormat() const
            {
                if (!m_info->waveHandle())
                {
                    return NON_HT; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return NON_HT;
                }

                return infoPtr->GetPpduFormat();
            }

            DOT11AX_SIGNAL_BANDWIDTH WlanWaveformInfo::GetChannelBandwidth() const
            {
                if (!m_info->waveHandle())
                {
                    return BW_20; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return BW_20;
                }

                return infoPtr->GetSignalBandwidth();
            }

            DOT11AX_HE_LTF_LENGTH WlanWaveformInfo::GetLtfLength() const
            {
                if (!m_info->waveHandle())
                {
                    return HE_LTF_1X; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return HE_LTF_1X;
                }

                return infoPtr->GetLtfLength();
            }

            // define all these operations in the cpp in case we need
            // to enable at some point but keep abi
            WlanWaveformInfo::~WlanWaveformInfo() = default;

            WlanWaveformInfo::WlanWaveformInfo(WlanWaveformInfo &&other) noexcept = default;
            WlanWaveformInfo &WlanWaveformInfo::operator=(WlanWaveformInfo &&other) noexcept = default;

            class Nr5gWaveformInfo::Nr5gWaveformInfoImpl
            {
            public:
                explicit Nr5gWaveformInfoImpl(const StringS &waveId)
                    : m_waveId(waveId),
                      m_search(searchType::first_available),
                      m_row(0) {}

                // Use this to access the specific get functions for this class
                Nr5gInfo *getInfoPtr() { return static_cast<Nr5gInfo *>(waveHandle()->GetInfo(InfoType::NR5G, m_row, m_search)); }

                WaveConfig* waveHandle() { return GetDefaultWaveLibrary().GetConfig(static_cast<std::string>(m_waveId)); }

                StringS m_waveId;
                searchType m_search;
                unsigned m_row;
            };

            Nr5gWaveformInfo::Nr5gWaveformInfo(const RfWaveformInfo &BasicInfo)
                : m_info(std::unique_ptr<Nr5gWaveformInfoImpl>(new Nr5gWaveformInfoImpl(BasicInfo.GetWaveId())))
            {

                m_info->m_search = searchType::first_available;

                if (!m_info->waveHandle())
                {
                    return;
                }

                if (m_info->getInfoPtr() == nullptr)
                {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Error::Waveform does not have any carriers with nr5g info", NO_SITES,
                        m_info->m_waveId, __FILE__, __LINE__);
                }
            }

            Nr5gWaveformInfo::Nr5gWaveformInfo(const RfWaveformInfo &BasicInfo, const UnsignedS &Carrier)
                : m_info(std::unique_ptr<Nr5gWaveformInfoImpl>(new Nr5gWaveformInfoImpl(BasicInfo.GetWaveId())))
            {

                m_info->m_search = searchType::exact_row;
                m_info->m_row = Carrier;

                if (!m_info->waveHandle())
                {
                    return;
                }

                if (m_info->getInfoPtr() == nullptr)
                {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Error::Waveform does not have any carriers with nr5g info", NO_SITES,
                        m_info->m_waveId, __FILE__, __LINE__);
                }
            }

            StringS Nr5gWaveformInfo::GetWaveId() const { return m_info->m_waveId; }

            FloatS Nr5gWaveformInfo::GetRefSampleRate() const
            {
                if (!m_info->waveHandle())
                {
                    return 0.0; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0.0;
                }
                return infoPtr->GetRefSampleRate();
            }

            FloatM1D Nr5gWaveformInfo::GetRefArray() const
            {
                if (!m_info->waveHandle())
                {
                    return FloatM1D(0.0); // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return FloatM1D(0.0);
                }
                return infoPtr->GetRefArray();
            }
            
            UnsignedM Nr5gWaveformInfo::GetRefArrayHash() const
            {
                if (!m_info->waveHandle())
                {
                    return UnsignedM(0); // TODO(nperiasamy) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return UnsignedM(0);
                }
                return infoPtr->GetRefArrayHash();
            }

            NR5G_BANDWIDTH Nr5gWaveformInfo::GetChannelBandwidth() const
            {
                if (!m_info->waveHandle())
                {
                    return NR5G_BW_100MHZ; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return NR5G_BW_100MHZ;
                }
                return infoPtr->GetChannelBandwidth();
            }

            NR5G_FREQ_RANGE Nr5gWaveformInfo::GetFrequencyRange() const
            {
                if (!m_info->waveHandle())
                {
                    return NR5G_FR1; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return NR5G_FR1;
                }
                return infoPtr->GetFrequencyRange();
            }

            NR5G_NUMEROLOGY Nr5gWaveformInfo::GetNumerology() const
            {
                if (!m_info->waveHandle())
                {
                    return NR5G_30KHZ_SCS; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return NR5G_30KHZ_SCS;
                }
                return infoPtr->GetNumerology();
            }

            NR5G_PUSCH_MAPPING_TYPE Nr5gWaveformInfo::GetPuschType() const
            {
                if (!m_info->waveHandle())
                {
                    return NR5G_PUSCH_TYPEA; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return NR5G_PUSCH_TYPEA;
                }
                return infoPtr->GetPuschType();
            }

            NR5G_DMRS_DURATION Nr5gWaveformInfo::GetDmrsDuration() const
            {
                if (!m_info->waveHandle())
                {
                    return NR5G_DMRS_SINGLE_SYMBOL; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return NR5G_DMRS_SINGLE_SYMBOL;
                }
                return infoPtr->GetDmrsDuration();
            }

            NR5G_DMRS_TYPEA_POS Nr5gWaveformInfo::GetDmrsPosition() const
            {
                if (!m_info->waveHandle())
                {
                    return NR5G_DMRS_POS2; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return NR5G_DMRS_POS2;
                }
                return infoPtr->GetDmrsPosition();
            }

            NR5G_DMRS_CONFIG Nr5gWaveformInfo::GetDmrsConfiguration() const
            {
                if (!m_info->waveHandle())
                {
                    return NR5G_DMRS_CONFIG_TYPE1; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return NR5G_DMRS_CONFIG_TYPE1;
                }
                return infoPtr->GetDmrsConfiguration();
            }

            IntS Nr5gWaveformInfo::GetDmrsAddPosition() const
            {
                if (!m_info->waveHandle())
                {
                    return 0; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0;
                }
                return infoPtr->GetDmrsAddPos();
            }

            BoolS Nr5gWaveformInfo::GetTransformPrecoding() const
            {
                if (!m_info->waveHandle())
                {
                    return true; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return true;
                }
                return infoPtr->GetTransformPrecoding();
            }

            Nr5gWaveformInfo::~Nr5gWaveformInfo() = default;

            Nr5gWaveformInfo::Nr5gWaveformInfo(Nr5gWaveformInfo &&other) noexcept = default;
            Nr5gWaveformInfo &Nr5gWaveformInfo::operator=(Nr5gWaveformInfo &&other) noexcept = default;

            class LteWaveformInfo::LteWaveformInfoImpl
            {
            public:
                explicit LteWaveformInfoImpl(const StringS &waveId)
                    : m_waveId(waveId),
                      m_search(searchType::first_available),
                      m_row(0) {}

                // Use this to access the specific get functions for this class
                LteInfo *getInfoPtr() { return static_cast<LteInfo *>(waveHandle()->GetInfo(InfoType::LTE, m_row, m_search)); }

                WaveConfig* waveHandle() { return GetDefaultWaveLibrary().GetConfig(static_cast<std::string>(m_waveId)); }

                StringS m_waveId;
                searchType m_search;
                unsigned m_row;
            };

            LteWaveformInfo::LteWaveformInfo(const RfWaveformInfo &BasicInfo) : m_info(std::unique_ptr<LteWaveformInfoImpl>(new LteWaveformInfoImpl(BasicInfo.GetWaveId())))
            {

                if (!m_info->waveHandle())
                {
                    return;
                }

                if (m_info->getInfoPtr() == nullptr)
                {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Error::Waveform does not have any carriers with lte info", NO_SITES,
                        m_info->m_waveId, __FILE__, __LINE__);
                }
            }

            LteWaveformInfo::LteWaveformInfo(const RfWaveformInfo &BasicInfo, const UnsignedS &Carrier) : m_info(std::unique_ptr<LteWaveformInfoImpl>(new LteWaveformInfoImpl(BasicInfo.GetWaveId())))
            {

                m_info->m_search = searchType::exact_row;
                m_info->m_row = Carrier;

                if (!m_info->waveHandle())
                {
                    return;
                }

                if (m_info->getInfoPtr() == nullptr)
                {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Error::Waveform does not have any carriers with lte info", NO_SITES,
                        m_info->m_waveId, __FILE__, __LINE__);
                }
            }

            StringS LteWaveformInfo::GetWaveId() const { return m_info->m_waveId; }

            FloatS LteWaveformInfo::GetRefSampleRate() const
            {
                if (!m_info->waveHandle())
                {
                    return 0.0; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0.0;
                }
                return infoPtr->GetRefSampleRate();
            }

            FloatM1D LteWaveformInfo::GetRefArray() const
            {
                if (!m_info->waveHandle())
                {
                    return FloatM1D(0.0); // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return FloatM1D(0.0);
                }
                return infoPtr->GetRefArray();
            }
            
            UnsignedM LteWaveformInfo::GetRefArrayHash() const
            {
                if (!m_info->waveHandle())
                {
                    return UnsignedM(0); // TODO(nperiasamy) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return UnsignedM(0);
                }
                return infoPtr->GetRefArrayHash();
            }

            LteBandwidth LteWaveformInfo::GetChannelBandwidth() const
            {
                if (!m_info->waveHandle())
                {
                    return LTE_BW_UNDEFINED; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return LTE_BW_UNDEFINED;
                }
                return infoPtr->GetChannelBandwidth();
            }

            LteCpType LteWaveformInfo::GetCpType() const
            {
                if (!m_info->waveHandle())
                {
                    return LTE_CP_UNDEFINED; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return LTE_CP_UNDEFINED;
                }
                return infoPtr->GetCpType();
            }

            LteLinkDirection LteWaveformInfo::GetLinkDirection() const
            {
                if (!m_info->waveHandle())
                {
                    return LTE_LINK_UNDEFINED; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return LTE_LINK_UNDEFINED;
                }
                return infoPtr->GetLinkDirection();
            }

            LteUdConfig LteWaveformInfo::GetUdConfig() const
            {
                if (!m_info->waveHandle())
                {
                    return LTE_TDD_UD_CONFIG_NONE; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return LTE_TDD_UD_CONFIG_NONE;
                }
                return infoPtr->GetUdConfig();
            }

            LteFrameStructure LteWaveformInfo::GetFrameStructure() const
            {
                if (!m_info->waveHandle())
                {
                    return LTE_FRAME_UNDEFINED; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return LTE_FRAME_UNDEFINED;
                }
                return infoPtr->GetFrameStructure();
            }
            
            LteSubcarrierSpacing LteWaveformInfo::GetSubcarrierSpacing() const
            {
                if (!m_info->waveHandle())
                {
                    return LTE_SUBCARRIER_SPACING_15kHz; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return LTE_SUBCARRIER_SPACING_15kHz;
                }
                return infoPtr->GetSubcarrierSpacing();
            }

            LteWaveformInfo::~LteWaveformInfo() = default;

            LteWaveformInfo::LteWaveformInfo(LteWaveformInfo &&other) noexcept = default;
            LteWaveformInfo &LteWaveformInfo::operator=(LteWaveformInfo &&other) noexcept = default;

            class BluetoothWaveformInfo::BluetoothWaveformInfoImpl
            {
            public:
                explicit BluetoothWaveformInfoImpl(const StringS &waveId) : m_waveId(waveId),
                                                                            m_search(searchType::first_available),
                                                                            m_row(0) {}

                // Use this to access the specific get functions for this class
                BluetoothInfo *getInfoPtr() { return static_cast<BluetoothInfo *>(waveHandle()->GetInfo(InfoType::BLUETOOTH, m_row, m_search)); }

                WaveConfig* waveHandle() { return GetDefaultWaveLibrary().GetConfig(static_cast<std::string>(m_waveId)); }

                StringS m_waveId;
                searchType m_search;
                unsigned m_row;
            };

            BluetoothWaveformInfo::BluetoothWaveformInfo(const RfWaveformInfo &BasicInfo)
                : m_info(std::unique_ptr<BluetoothWaveformInfoImpl>(new BluetoothWaveformInfoImpl(BasicInfo.GetWaveId())))
            {

                if (!m_info->waveHandle())
                {
                    return;
                }

                if (m_info->getInfoPtr() == nullptr)
                {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Error::Waveform does not have any carriers with bluetooth info", NO_SITES,
                        m_info->m_waveId, __FILE__, __LINE__);
                }
            }

            BluetoothWaveformInfo::BluetoothWaveformInfo(const RfWaveformInfo &BasicInfo, const UnsignedS &Carrier)
                : m_info(std::unique_ptr<BluetoothWaveformInfoImpl>(new BluetoothWaveformInfoImpl(BasicInfo.GetWaveId())))
            {
                m_info->m_search = searchType::exact_row;
                m_info->m_row = Carrier;

                if (!m_info->waveHandle())
                {
                    return;
                }

                if (m_info->getInfoPtr() == nullptr)
                {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Error::Waveform does not have any carriers with bluetooth info", NO_SITES,
                        m_info->m_waveId, __FILE__, __LINE__);
                }
            }

            StringS BluetoothWaveformInfo::GetWaveId() const { return m_info->m_waveId; }

            BluetoothWaveformInfo::~BluetoothWaveformInfo() = default;

            BluetoothWaveformInfo::BluetoothWaveformInfo(BluetoothWaveformInfo &&other) noexcept = default;
            BluetoothWaveformInfo &BluetoothWaveformInfo::operator=(BluetoothWaveformInfo &&other) noexcept = default;

            class CdmaWaveformInfo::CdmaWaveformInfoImpl
            {
            public:
                explicit CdmaWaveformInfoImpl(const StringS &waveId) : m_waveId(waveId),
                                                                       m_search(searchType::first_available),
                                                                       m_row(0) {}

                // Use this to access the specific get functions for this class
                CdmaInfo *getInfoPtr() { return static_cast<CdmaInfo *>(waveHandle()->GetInfo(InfoType::CDMA, m_row, m_search)); }

                WaveConfig* waveHandle() { return GetDefaultWaveLibrary().GetConfig(static_cast<std::string>(m_waveId)); }

                StringS m_waveId;
                searchType m_search;
                unsigned m_row;
            };

            CdmaWaveformInfo::CdmaWaveformInfo(const RfWaveformInfo &BasicInfo)
                : m_info(std::unique_ptr<CdmaWaveformInfoImpl>(new CdmaWaveformInfoImpl(BasicInfo.GetWaveId())))
            {

                if (!m_info->waveHandle())
                {
                    return;
                }

                if (m_info->getInfoPtr() == nullptr)
                {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Error::Waveform does not have any carriers with cdma info", NO_SITES,
                        m_info->m_waveId, __FILE__, __LINE__);
                }
            }

            CdmaWaveformInfo::CdmaWaveformInfo(const RfWaveformInfo &BasicInfo, const UnsignedS &Carrier)
                : m_info(std::unique_ptr<CdmaWaveformInfoImpl>(new CdmaWaveformInfoImpl(BasicInfo.GetWaveId())))
            {
                m_info->m_search = searchType::exact_row;
                m_info->m_row = Carrier;

                if (!m_info->waveHandle())
                {
                    return;
                }

                if (m_info->getInfoPtr() == nullptr)
                {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Error::Waveform does not have any carriers with cdma info", NO_SITES,
                        m_info->m_waveId, __FILE__, __LINE__);
                }
            }

            StringS CdmaWaveformInfo::GetWaveId() const { return m_info->m_waveId; }

            FloatM1D CdmaWaveformInfo::GetRefSpectrum() const
            {
                if (!m_info->waveHandle())
                {
                    return FloatM1D(0.0);
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return FloatM1D(0.0);
                }

                return infoPtr->GetRefSpectrum();
            }

            FloatS CdmaWaveformInfo::GetReferenceSampleRate() const
            {
                if (!m_info->waveHandle())
                {
                    return 0.0;
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0.0;
                }

                return infoPtr->GetReferenceSampleRate();
            }

            FloatM1D CdmaWaveformInfo::GetFilter() const
            {
                if (!m_info->waveHandle())
                {
                    return FloatM1D(0.0);
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return FloatM1D(0.0);
                }

                return infoPtr->GetFilter();
            }

            FloatM1D CdmaWaveformInfo::GetIdealI() const
            {
                if (!m_info->waveHandle())
                {
                    return FloatM1D(0.0);
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return FloatM1D(0.0);
                }

                return infoPtr->GetIdealI();
            }

            FloatM1D CdmaWaveformInfo::GetIdealQ() const
            {
                if (!m_info->waveHandle())
                {
                    return FloatM1D(0.0);
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return FloatM1D(0.0);
                }

                return infoPtr->GetIdealQ();
            }

            FloatS CdmaWaveformInfo::GetChipRate() const
            {
                if (!m_info->waveHandle())
                {
                    return 0.0;
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0.0;
                }

                return infoPtr->GetChipRate();
            }

            IntS CdmaWaveformInfo::GetOversamplingRatio() const
            {
                if (!m_info->waveHandle())
                {
                    return 0;
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0;
                }

                return infoPtr->GetOversamplingRatio();
            }

            UnsignedS CdmaWaveformInfo::GetNumSlots() const
            {
                if (!m_info->waveHandle())
                {
                    return 0;
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0;
                }

                return infoPtr->GetNumSlots();
            }

            CdmaWaveformInfo::~CdmaWaveformInfo() = default;

            CdmaWaveformInfo::CdmaWaveformInfo(CdmaWaveformInfo &&other) noexcept = default;
            CdmaWaveformInfo &CdmaWaveformInfo::operator=(CdmaWaveformInfo &&other) noexcept = default;

            class EdgeWaveformInfo::EdgeWaveformInfoImpl
            {
            public:
                explicit EdgeWaveformInfoImpl(const StringS &waveId) : m_waveId(waveId),
                                                                       m_search(searchType::first_available),
                                                                       m_row(0) {}

                // Use this to access the specific get functions for this class
                EdgeInfo *getInfoPtr() { return static_cast<EdgeInfo *>(waveHandle()->GetInfo(InfoType::EDGE, m_row, m_search)); }

                WaveConfig* waveHandle() { return GetDefaultWaveLibrary().GetConfig(static_cast<std::string>(m_waveId)); }

                StringS m_waveId;
                searchType m_search;
                unsigned m_row;
            };

            EdgeWaveformInfo::EdgeWaveformInfo(const RfWaveformInfo &BasicInfo)
                : m_info(std::unique_ptr<EdgeWaveformInfoImpl>(new EdgeWaveformInfoImpl(BasicInfo.GetWaveId())))
            {

                if (!m_info->waveHandle())
                {
                    return;
                }

                if (m_info->getInfoPtr() == nullptr)
                {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Error::Waveform does not have any carriers with edge info", NO_SITES,
                        m_info->m_waveId, __FILE__, __LINE__);
                }
            }

            EdgeWaveformInfo::EdgeWaveformInfo(const RfWaveformInfo &BasicInfo, const UnsignedS &Carrier)
                : m_info(std::unique_ptr<EdgeWaveformInfoImpl>(new EdgeWaveformInfoImpl(BasicInfo.GetWaveId())))
            {
                m_info->m_search = searchType::exact_row;
                m_info->m_row = Carrier;

                if (!m_info->waveHandle())
                {
                    return;
                }

                if (m_info->getInfoPtr() == nullptr)
                {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Error::Waveform does not have any carriers with edge info", NO_SITES,
                        m_info->m_waveId, __FILE__, __LINE__);
                }
            }

            StringS EdgeWaveformInfo::GetWaveId() const { return m_info->m_waveId; }

            FloatM1D EdgeWaveformInfo::GetRefSpectrum() const
            {
                if (!m_info->waveHandle())
                {
                    return FloatM1D(0.0);
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return FloatM1D(0.0);
                }

                return infoPtr->GetRefSpectrum();
            }

            FloatS EdgeWaveformInfo::GetReferenceSampleRate() const
            {
                if (!m_info->waveHandle())
                {
                    return 0.0;
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0.0;
                }

                return infoPtr->GetReferenceSampleRate();
            }

            FloatM1D EdgeWaveformInfo::GetFilter() const
            {
                if (!m_info->waveHandle())
                {
                    return FloatM1D(0.0);
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return FloatM1D(0.0);
                }

                return infoPtr->GetFilter();
            }

            FloatM1D EdgeWaveformInfo::GetIdealI() const
            {
                if (!m_info->waveHandle())
                {
                    return FloatM1D(0.0);
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return FloatM1D(0.0);
                }

                return infoPtr->GetIdealI();
            }

            FloatM1D EdgeWaveformInfo::GetIdealQ() const
            {
                if (!m_info->waveHandle())
                {
                    return FloatM1D(0.0);
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return FloatM1D(0.0);
                }

                return infoPtr->GetIdealQ();
            }

            FloatS EdgeWaveformInfo::GetChipRate() const
            {
                if (!m_info->waveHandle())
                {
                    return 0.0;
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0.0;
                }

                return infoPtr->GetChipRate();
            }

            IntS EdgeWaveformInfo::GetOversamplingRatio() const
            {
                if (!m_info->waveHandle())
                {
                    return 0;
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0;
                }

                return infoPtr->GetOversamplingRatio();
            }

            UnsignedS EdgeWaveformInfo::GetSliceSize() const
            {
                if (!m_info->waveHandle())
                {
                    return 0;
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0;
                }

                return infoPtr->GetSliceSize();
            }

            EdgeWaveformInfo::~EdgeWaveformInfo() = default;

            EdgeWaveformInfo::EdgeWaveformInfo(EdgeWaveformInfo &&other) noexcept = default;
            EdgeWaveformInfo &EdgeWaveformInfo::operator=(EdgeWaveformInfo &&other) noexcept = default;

        } // namespace RfModulation
    }     // namespace APPS
} // namespace UTL
