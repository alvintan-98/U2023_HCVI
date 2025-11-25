// Copyright 2022 Cohu
#include "WaveformSupport.h"

#include <algorithm>
#include <boost/functional/hash.hpp>

#include "RfConfiguration.h"
#include "UTL_ModDemodDot11Ofdm.h"
#include "WaveformFormatReader.h"

namespace UTL
{
    namespace APPS
    {
        namespace RfModulation
        {

            WaveInfo *WaveConfig::GetInfo(const InfoType &type, unsigned settingsRow, searchType search)
            {
                auto existingInfo = m_attributes.end();
                if (search == searchType::first_available)
                {
                    auto isSameType = [&type](const std::pair<unsigned, WaveInfoPtr> &info)
                    { return info.second->GetType() == type; };
                    existingInfo = std::find_if(m_attributes.begin(), m_attributes.end(), isSameType);
                }
                else
                {
                    auto isSameType = [&type, &settingsRow](const std::pair<unsigned, WaveInfoPtr> &info)
                    {
                        return (info.second->GetType() == type) &&
                               (info.first == settingsRow);
                    };
                    existingInfo = std::find_if(m_attributes.begin(), m_attributes.end(), isSameType);
                }

                if (existingInfo != m_attributes.end())
                {
                    return (*existingInfo).second.get();
                }

                return nullptr;
            }

            void WaveConfig::SetInfo(WaveInfoPtr &input, unsigned settingsRow)
            {
                auto isSameType = [&input, &settingsRow](const std::pair<unsigned, WaveInfoPtr> &info)
                {
                    return (info.first == settingsRow) &&
                           (info.second->GetType() == input->GetType());
                };
                auto existingInfo = std::find_if(m_attributes.begin(), m_attributes.end(), isSameType);

                if (existingInfo == m_attributes.end())
                {
                    m_attributes.push_back(std::make_pair(settingsRow, std::move(input)));
                }
                else
                {
                    *existingInfo = std::make_pair(settingsRow, std::move(input));
                }
            }

            void WaveConfig::SetBasicInfo(WaveInfoPtr &input)
            {
                m_basicWaveInfo = std::move(input);
            }

            InfoType WaveConfig::GetType(unsigned rowNum)
            {
                auto locRow = std::find_if(m_attributes.begin(), m_attributes.end(), [&rowNum](const std::pair<unsigned, WaveInfoPtr> &in) {
                    return in.first == rowNum;
                });

                if( locRow == m_attributes.end() )
                {
                    return InfoType::UNKNOWN;
                }
                return (*locRow).second->GetType();
            }

            WaveConfig* WaveLibrary::GetConfig(const std::string &name)
            {
                auto location = m_waves.find(name);
                if (location != m_waves.end())
                {
                    return &location->second;
                }

                return nullptr;
            }

            void BasicInfo::Load(const std::string &waveId, const WaveformFormatReader &waveAccess)
            {
                SitesContext cxt(LOADED_SITES_TYPE);
                StringS waveIdLocal(waveId.c_str());
                auto config = waveAccess.GetGenericConfig(waveId);
                FloatS1D tempI, tempQ;

                // access variables already provided by RfWaveform Interface
                m_bbSampleRate = RfModulation::GetBasebandSampleRate(waveIdLocal, waveAccess);
                m_peakToAverage = RfModulation::GetBasebandPeakToAverage(waveIdLocal, waveAccess);
                m_period = RfModulation::GetBasebandPeriod(waveIdLocal, waveAccess);
                m_samples = RfModulation::GetBasebandSamples(waveIdLocal, waveAccess);

                FloatS obw, centroid;
                RfModulation::GetBasebandBandwidth(waveIdLocal, waveAccess, obw, centroid);
                m_bbBandwidth = obw;
                m_centroid = centroid;
                m_realChannelBandwidth = (obw/2 + abs(centroid));

                GetBasebandArrays(waveIdLocal, tempI, tempQ, waveAccess);

                if (m_samples != 0 && m_samples > tempI.GetSize())
                {
                    tempI.Resize(m_samples, SV_CONTENT_KEEP);
                    tempQ.Resize(m_samples, SV_CONTENT_KEEP);
                }
                m_iArray = tempI;
                m_qArray = tempQ;

                // access variables created more recently
                if (config.DoesTagExist("BBSourceBurstSampleStart"))
                {
                    auto value = std::vector<double>();
                    config.GetVectorPropertyValue("BBSourceBurstSampleStart", value);
                    m_burstStart.Resize(value.size());
                    for(int i = 0; i < value.size(); ++i) { m_burstStart.SetValue(i , value[i]); }
                }
                if (config.DoesTagExist("BBSourceBurstSampleStop"))
                {
                    auto value = std::vector<double>();
                    config.GetVectorPropertyValue("BBSourceBurstSampleStop", value);
                    m_burstStop.Resize(value.size());
                    for(int i = 0; i < value.size(); ++i) { m_burstStop.SetValue(i, value[i]); }
                }
            }

            void Dot11Info::Load(const std::string &waveId, const WaveformFormatReader &waveAccess)
            {
                SitesContext cxt(LOADED_SITES_TYPE);
                StringS waveIdLocal(waveId.c_str());
                auto config = waveAccess.GetPluginConfig(waveId);

                // this translates older dot11 waveforms to newer param types
                if (config.DoesTagExist("Dot11ChannelType"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("Dot11ChannelType", value);
                    Dot11ChannelType type = static_cast<Dot11ChannelType>(value);

                    m_cyclicPrefix = CP_1_4TH;
                    m_ltfLength = HE_LTF_1X;
                    m_signalBandwidth = BW_20;

                    if (type == CHAN_HT_40MHZ || type == CHAN_NON_HT_40MHZ || type == CHAN_HT_GF_40MHZ)
                        m_signalBandwidth = BW_40;
                    if (type == CHAN_HT_80MHZ)
                        m_signalBandwidth = BW_80;
                    if (type == CHAN_HT_160MHZ)
                        m_signalBandwidth = BW_160;

                    m_ppduFormat = NON_HT;
                    if (type == CHAN_HT_20MHZ || type == CHAN_HT_40MHZ)
                        m_ppduFormat = HT_MM;

                    if (type == CHAN_HT_GF_20MHZ || type == CHAN_HT_GF_40MHZ)
                        m_ppduFormat = HT_GF;

                    if (type == CHAN_NON_HT_40MHZ || type == CHAN_HT_80MHZ || type == CHAN_HT_160MHZ)
                        m_ppduFormat = VHT;
                }

                if (config.DoesTagExist("Dot11AxPpduFormat"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("Dot11AxPpduFormat", value);
                    m_ppduFormat = static_cast<DOT11AX_PPDU_FORMAT>(value - 1);
                }

                if (config.DoesTagExist("Dot11AxSignalBandwidth"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("Dot11AxSignalBandwidth", value);
                    m_signalBandwidth = static_cast<DOT11AX_SIGNAL_BANDWIDTH>(value - 1);
                }

                if (config.DoesTagExist("Dot11AxCyclicPrefix"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("Dot11AxCyclicPrefix", value);
                    m_cyclicPrefix = static_cast<DOT11AX_CYCLIC_PREFIX_INTERVAL>(value - 1);
                }

                if (config.DoesTagExist("Dot11AxHeLtfLength"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("Dot11AxHeLtfLength", value);
                    m_ltfLength = static_cast<DOT11AX_HE_LTF_LENGTH>(value - 1);
                }

                FloatS1D tempRef;
                RfModulation::GetCplxReferenceArray(waveIdLocal, tempRef, waveAccess);
                m_refArray = tempRef;
                
                unsigned      refHashVal(0);      // type matched with RfProperty u_data
                size_t        refHashValBoost(0); // type supported by boost::hash_combine
                for(UnsignedS i=0; i<tempRef.GetSize(); ++i)
                {
                    boost::hash_combine(refHashValBoost, tempRef[i]);
                }
                refHashVal = (unsigned)refHashValBoost;
                m_refArrayHash = UnsignedM(refHashVal);
                //std::string RefArrayHashTag("RefArrayHash");
                //RF_CONFIG.SetScalarPropertyValue(waveId, RefArrayHashTag, refHashVal); // Tag will be added if it doesn't exist                
            
                m_refSampleRate = GetReferenceSampleRate(waveIdLocal, waveAccess);
            }

            void Nr5gInfo::Load(const std::string &waveId, const WaveformFormatReader &waveAccess)
            {
                SitesContext cxt(LOADED_SITES_TYPE);
                StringS waveIdLocal = waveId.c_str();
                auto config = waveAccess.GetPluginConfig(waveId);

                if (config.DoesTagExist("NR5GChannelBW"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("NR5GChannelBW", value);
                    m_channelBandwidth = static_cast<NR5GBandwidth>(value);
                }

                if (config.DoesTagExist("NR5GFrequencyRange"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("NR5GFrequencyRange", value);
                    m_frequencyRange = static_cast<NR5G_FREQ_RANGE>(value);
                }

                if (config.DoesTagExist("NR5GNumerology"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("NR5GNumerology", value);
                    m_numerology = static_cast<NR5G_NUMEROLOGY>(value);
                }

                if (config.DoesTagExist("NR5GPuschDmrsCombined"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("NR5GPuschDmrsCombined", value);
                    if (value == 0)
                    {
                        m_puschMappingType = NR5G_PUSCH_TYPEA;
                        m_dmrsPosition = NR5G_DMRS_POS2;
                    }
                    if (value == 1)
                    {
                        m_puschMappingType = NR5G_PUSCH_TYPEA;
                        m_dmrsPosition = NR5G_DMRS_POS3;
                    }
                    if (value == 2)
                    {
                        m_puschMappingType = NR5G_PUSCH_TYPEB;
                        m_dmrsPosition = NR5G_DMRS_POS2;
                    }
                }

                if (config.DoesTagExist("NR5GDmrsDuration"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("NR5GDmrsDuration", value);
                    m_dmrsDuration = static_cast<NR5G_DMRS_DURATION>(value);
                }

                if (config.DoesTagExist("NR5GDmrsConfigType"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("NR5GDmrsConfigType", value);
                    m_dmrsConfiguration = static_cast<NR5G_DMRS_CONFIG>(value);
                }

                if (config.DoesTagExist("NR5GDmrsAdditionalPos"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("NR5GDmrsAdditionalPos", value);
                    m_dmrsAddPos = value;
                }

                if (config.DoesTagExist("NR5GTransformPrecoder"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("NR5GTransformPrecoder", value);
                    m_transformPrecodingEnabled = value;
                }

                FloatS1D tempRef;
                RfModulation::GetCplxReferenceArray(waveIdLocal, tempRef, waveAccess);
                m_refArray = tempRef;
                
                unsigned      refHashVal(0);      // type matched with RfProperty u_data
                size_t        refHashValBoost(0); // type supported by boost::hash_combine
                for(UnsignedS i=0; i<tempRef.GetSize(); ++i)
                {
                    boost::hash_combine(refHashValBoost, tempRef[i]);
                }
                refHashVal = (unsigned)refHashValBoost;
                m_refArrayHash = UnsignedM(refHashVal);
                //std::string RefArrayHashTag("RefArrayHash");
                //RF_CONFIG.SetScalarPropertyValue(waveId, RefArrayHashTag, refHashVal); // Tag will be added if it doesn't exist  
                
                m_refSampleRate = GetReferenceSampleRate(waveIdLocal, waveAccess);
            }

            void LteInfo::Load(const std::string &waveId, const WaveformFormatReader &waveAccess)
            {
                SitesContext cxt(LOADED_SITES_TYPE);
                StringS waveIdLocal = waveId.c_str();
                auto config = waveAccess.GetPluginConfig(waveId);

                if (config.DoesTagExist("LteBandwidth"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("LteBandwidth", value);
                    m_channelBandwidth = static_cast<LteBandwidth>(value);
                }

                if (config.DoesTagExist("LteCpType"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("LteCpType", value);
                    m_cyclicPrefixType = static_cast<LteCpType>(value);
                }

                if (config.DoesTagExist("LteLinkDirection"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("LteLinkDirection", value);
                    m_linkDirection = static_cast<LteLinkDirection>(value);
                }

                if (config.DoesTagExist("LteUDConfig"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("LteUDConfig", value);
                    m_udConfig = static_cast<LteUdConfig>(value);
                }

                if (config.DoesTagExist("LteFrameStructure"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("LteFrameStructure", value);
                    m_frameStructure = static_cast<LteFrameStructure>(value);
                }

                //NBIOT
                if (config.DoesTagExist("LtemBandwidth"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("LtemBandwidth", value);
                    m_channelBandwidth = static_cast<LteBandwidth>(value);
                }

                if (config.DoesTagExist("LtemCpType"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("LtemCpType", value);
                    m_cyclicPrefixType = static_cast<LteCpType>(value);
                }

                if (config.DoesTagExist("LtemLinkDirection"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("LtemLinkDirection", value);
                    m_linkDirection = static_cast<LteLinkDirection>(value);
                }

                if (config.DoesTagExist("LtemUDConfig"))
                {
                    auto value = unsigned();
                    config.GetScalarPropertyValue("LtemUDConfig", value);
                    m_udConfig = static_cast<LteUdConfig>(value);
                }

                if (config.DoesTagExist("NpuschSubCarrierSpacing"))
                {
                    auto value = std::string();
                    int testnum = config.GetScalarPropertyValue("NpuschSubCarrierSpacing", value);
                    m_subcarrierSpacing = value == std::string("3.75KHz") ? LTE_SUBCARRIER_SPACING_3p75kHz : LTE_SUBCARRIER_SPACING_15kHz ;
                }


                
                FloatS1D tempRef;
                RfModulation::GetCplxReferenceArray(waveIdLocal, tempRef, waveAccess);
                m_refArray = tempRef;
                
                unsigned      refHashVal(0);      // type matched with RfProperty u_data
                size_t        refHashValBoost(0); // type supported by boost::hash_combine
                for(UnsignedS i=0; i<tempRef.GetSize(); ++i)
                {
                    boost::hash_combine(refHashValBoost, tempRef[i]);
                }
                refHashVal = (unsigned)refHashValBoost;
                m_refArrayHash = UnsignedM(refHashVal);
                //std::string RefArrayHashTag("RefArrayHash");
                //RF_CONFIG.SetScalarPropertyValue(waveId, RefArrayHashTag, refHashVal); // Tag will be added if it doesn't exist                            
                              
                m_refSampleRate = RfModulation::GetReferenceSampleRate(StringS(waveId.c_str()), waveAccess);
            }

            void CdmaInfo::Load(const std::string& waveId, const WaveformFormatReader& waveAccess)
            {
                SitesContext cxt(LOADED_SITES_TYPE);
                auto config = waveAccess.GetPluginConfig(waveId);
                StringS waveIdLocal = waveId.c_str();

                FloatS1D filterRes, ichip, qChip, ref;
                GetFilterFreqResponse(waveIdLocal, filterRes, waveAccess);
                GetReferenceArray(waveIdLocal, ref, waveAccess);

                GetIdealIChips(waveIdLocal, ichip, waveAccess);
                GetIdealQChips(waveIdLocal, qChip, waveAccess);

                m_filter = filterRes;
                m_refSpectrum = ref;
                m_iIdeal = ichip;
                m_qIdeal = qChip;

                if (config.DoesTagExist("RawChipSampleRate"))
                {
                    auto value = double();
                    config.GetScalarPropertyValue("RawChipSampleRate", value);
                    m_chipRate = static_cast<FloatS>(value);
                }

                if (config.DoesTagExist("RefWaveSampleRate"))
                {
                    auto value = double();
                    config.GetScalarPropertyValue("RefWaveSampleRate", value);
                    m_refSampleRate = static_cast<FloatS>(value);
                }

                m_oversamplingRatio =  IntS(static_cast<int>(MATH.Round(m_refSampleRate / m_chipRate)));

                auto bbSamples = GetBasebandSamples(waveIdLocal, waveAccess);
                m_numSlots = (bbSamples / m_oversamplingRatio) / 2560;

            }

            void EdgeInfo::Load(const std::string& waveId, const WaveformFormatReader& waveAccess)
            {
                SitesContext cxt(LOADED_SITES_TYPE);
                auto config = waveAccess.GetPluginConfig(waveId);
                StringS waveIdLocal = waveId.c_str();

                FloatS1D filterRes, ichip, qChip, ref;
                GetFilterFreqResponse(waveIdLocal, filterRes, waveAccess);
                GetReferenceArray(waveIdLocal, ref, waveAccess);

                GetIdealIChips(waveIdLocal, ichip, waveAccess);
                GetIdealQChips(waveIdLocal, qChip, waveAccess);

                m_filter = filterRes;
                m_refSpectrum = ref;
                m_iIdeal = ichip;
                m_qIdeal = qChip;

                if (config.DoesTagExist("RawChipSampleRate"))
                {
                    auto value = double();
                    config.GetScalarPropertyValue("RawChipSampleRate", value);
                    m_chipRate = static_cast<FloatS>(value);
                }

                if (config.DoesTagExist("RefWaveSampleRate"))
                {
                    auto value = double();
                    config.GetScalarPropertyValue("RefWaveSampleRate", value);
                    m_refSampleRate = static_cast<FloatS>(value);
                }

                m_sliceSize =  m_refSpectrum.GetSize();
                m_oversamplingRatio = m_sliceSize / m_iIdeal.GetSize();

            }

            WaveLibrary::WaveLibrary()
            {

                m_waveformsData.AddPropertyTag("PluginName", RF_STRING);
                // needed to determine if waveform was created with Waveform Studio
                m_waveformsData.AddPropertyTag("Version", RF_UNSIGNED);
                // basic waveform parameters
                m_waveformsData.AddPropertyTag("BBSourceBurstSampleStart", RF_FLOAT_ARRAY);
                m_waveformsData.AddPropertyTag("BBSourceBurstSampleStop", RF_FLOAT_ARRAY);

                m_waveformsData.AddPropertyTag("Dot11ChannelType", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("Dot11AxPpduFormat", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("Dot11AxSignalBandwidth", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("Dot11AxCyclicPrefix", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("Dot11AxHeLtfLength", RF_UNSIGNED);

                m_waveformsData.AddPropertyTag("NR5GChannelBW", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("NR5GFrequencyRange", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("NR5GNumerology", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("NR5GPuschDmrsCombined", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("NR5GDmrsDuration", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("NR5GDmrsConfigType", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("NR5GDmrsAdditionalPos", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("NR5GTransformPrecoder", RF_UNSIGNED);

                m_waveformsData.AddPropertyTag("LteBandwidth", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("LteCpType", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("LteLinkDirection", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("LteFrameStructure", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("LteUDConfig", RF_UNSIGNED);
                
                m_waveformsData.AddPropertyTag("LtemBandwidth", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("LtemCpType", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("LtemLinkDirection", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("LtemUDConfig", RF_UNSIGNED);
                m_waveformsData.AddPropertyTag("NpuschSubCarrierSpacing", RF_STRING);

                
            }

            WaveConfig* WaveLibrary::LoadConfig(const std::string &name, const std::string &filePath)
            {
                // Need to load the config first
                LoadFromFile(name, filePath);

                std::unique_ptr<WaveformFormatReader> reader =  GetPluginReader(name);
                //WsReader reader(m_waveformsData);
                 auto allInfo = reader->GetPluginTypes(name);

                WaveConfig config;
                WaveInfoPtr basicWaveInfo = WaveInfoFactory(InfoType::BASIC);
                basicWaveInfo->Load(name, *reader);
                config.SetBasicInfo(basicWaveInfo);

                for (auto &info : allInfo)
                {
                    WaveInfoPtr newInfo = WaveInfoFactory(info.second /*infotype*/);
                    if (newInfo != nullptr)
                    {
                        reader->SetPluginNum(info.first);
                        newInfo->Load(name, *reader.get());
                        config.SetInfo(newInfo, info.first /*row num*/);
                    }
                }
                m_waves[name] = std::move(std::move(config));

                return GetConfig(name);
            }

            std::unique_ptr<WaveformFormatReader> WaveLibrary::GetPluginReader(const std::string &idName)
            {
                ConfigProperties baseProperties = m_waveformsData.GetGenericConfig(idName);
                if( baseProperties.DoesTagExist("Version") ) 
                {
                    return std::unique_ptr<WsReader>(new WsReader(m_waveformsData));
                }
                
                // was not created in Waveform Studio, use legacy reader
                return std::unique_ptr<LegacyReader>(new LegacyReader(m_waveformsData));
            }

            WaveConfig* WaveLibrary::CreateConfig(const std::string &name)
            {
                m_waves[name] = WaveConfig{};
                return GetConfig(name);
            }

            void WaveLibrary::LoadFromFile(const std::string &name, const std::string &filePath)
            {
                m_waveformsData.Load(name.c_str(), filePath.c_str());
            }

            WaveInfoPtr WaveInfoFactory(const InfoType &type)
            {
                switch (type)
                {
                case InfoType::BASIC:
                    return std::unique_ptr<BasicInfo>(new BasicInfo);
                    break;
                case InfoType::WLAN:
                    return std::unique_ptr<Dot11Info>(new Dot11Info);
                    break;
                case InfoType::NR5G:
                    return std::unique_ptr<Nr5gInfo>(new Nr5gInfo);
                    break;
                case InfoType::LTE:
                    return std::unique_ptr<LteInfo>(new LteInfo);
                    break;
                case InfoType::BLUETOOTH :
                    return std::unique_ptr<BluetoothInfo>(new BluetoothInfo);
                    break;
                case InfoType::CDMA :
                    return std::unique_ptr<CdmaInfo>(new CdmaInfo);
                    break;
                case InfoType::EDGE :
                    return std::unique_ptr<EdgeInfo>(new EdgeInfo);
                    break;
                default:
                    break;
                }
                return std::unique_ptr<UnknownInfo>(new UnknownInfo);
            }

            WaveLibrary &GetDefaultWaveLibrary()
            {
                static WaveLibrary lib;
                return lib;
            }

        } // namespace RfModulation
    }     // namespace APPS
} // namespace UTL
