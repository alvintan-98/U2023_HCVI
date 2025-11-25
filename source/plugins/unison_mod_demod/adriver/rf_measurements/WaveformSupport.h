// Copyright 2022 Cohu
#pragma once

#include <Unison.h>

#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "RfConfiguration.h"
#include "UTL_ModDemodDot11axEnums.h"
#include "UTL_ModDemod5GNR.h"
#include "UTL_ModDemodLte.h"
#include "UTL_ModDemodBluetooth.h"
#include "UTL_ModDemodWaveform.h"
#include "WaveformFormatReader.h"

namespace UTL
{
    namespace APPS
    {
        namespace RfModulation
        {

            class WaveInfo
            {
            public:
                virtual InfoType GetType() const = 0;
                virtual void Load(const std::string &waveId, const WaveformFormatReader &waveAccess) = 0;
                virtual ~WaveInfo() = default;
            };

            using WaveInfoPtr = std::unique_ptr<WaveInfo>;

            class BasicInfo : public WaveInfo
            {
            public:
                InfoType GetType() const override { return InfoType::BASIC; }
                void Load(const std::string &waveId, const WaveformFormatReader &waveAccess) override;

                void SetIArray(const FloatM1D &value) { m_iArray = value; }
                void SetQArray(const FloatM1D &value) { m_qArray = value; }
                void SetBasebandSampleRate(const FloatS &value) { m_bbSampleRate = value; }
                void SetBasebandBandwidth(const FloatM &value) { m_bbBandwidth = value; }
                void SetBasebandSamples(const UnsignedS &value) { m_samples = value; }
                void SetPeakToAverage(const FloatM &value) { m_peakToAverage = value; }
                void SetPeriod(const FloatM &value) { m_period = value; }
                void SetBurstStart(const UnsignedM &value) { m_burstStart = value; }
                void SetBurstStop(const UnsignedM &value) { m_burstStop = value; }
                void SetCentroid(const FloatM &value) { m_centroid = value; }
                void SetSingleChannelBandwidth(const FloatM &value) { m_realChannelBandwidth = value; }

                FloatM1D GetIArray() const { return m_iArray; } // TODO(lzakrajs) make multisite
                FloatM1D GetQArray() const { return m_qArray; } // TODO(lzakrajs) make multisite
                FloatS GetBasebandSampleRate() const { return m_bbSampleRate; }
                FloatM GetBasebandBandwidth() const { return m_bbBandwidth; }
                UnsignedS GetBasebandSamples() const { return m_samples; }
                FloatM GetPeakToAverage() const { return m_peakToAverage; }
                FloatM GetPeriod() const { return m_period; }
                UnsignedM1D GetBurstStart() const { return m_burstStart; }
                UnsignedM1D GetBurstStop() const { return m_burstStop; }
                FloatM GetCentroid() const { return m_centroid; }
                FloatM GetSingleChannelBandwidth() const { return m_realChannelBandwidth; }

            private:
                FloatM1D m_iArray;
                FloatM1D m_qArray;
                FloatS m_bbSampleRate;
                FloatM m_bbBandwidth;
                FloatM m_peakToAverage;
                FloatM m_period;
                UnsignedS m_samples;
                UnsignedM1D m_burstStart;
                UnsignedM1D m_burstStop;
                FloatM m_centroid;
                FloatM m_realChannelBandwidth;
            };

            class Dot11Info : public WaveInfo
            {
            public:
                Dot11Info() : m_ppduFormat(NON_HT),
                              m_cyclicPrefix(CP_1_4TH),
                              m_signalBandwidth(BW_20),
                              m_ltfLength(HE_LTF_1X),
                              m_refSampleRate(0),
                              m_refArray(0.0),
                              m_refArrayHash(0) {}
                InfoType GetType() const override { return InfoType::WLAN; };
                void Load(const std::string &waveId, const WaveformFormatReader &waveAccess) override;

                DOT11AX_PPDU_FORMAT GetPpduFormat() const { return m_ppduFormat; }
                DOT11AX_CYCLIC_PREFIX_INTERVAL GetPrefixInterval() const { return m_cyclicPrefix; }
                DOT11AX_SIGNAL_BANDWIDTH GetSignalBandwidth() const { return m_signalBandwidth; }
                DOT11AX_HE_LTF_LENGTH GetLtfLength() const { return m_ltfLength; }
                FloatS GetRefSampleRate() const { return m_refSampleRate; }
                FloatM1D GetRefArray() const { return m_refArray; }
                UnsignedM GetRefArrayHash() const { return m_refArrayHash; }

            private:
                DOT11AX_PPDU_FORMAT m_ppduFormat;
                DOT11AX_CYCLIC_PREFIX_INTERVAL m_cyclicPrefix;
                DOT11AX_SIGNAL_BANDWIDTH m_signalBandwidth;
                DOT11AX_HE_LTF_LENGTH m_ltfLength;
                FloatS m_refSampleRate;
                FloatM1D m_refArray;
                UnsignedM m_refArrayHash; 
            };

            class Nr5gInfo : public WaveInfo
            {
            public:
                Nr5gInfo() :
                    m_refSampleRate(0),
                    m_refArray(0),
                    m_refArrayHash(0),
                    m_channelBandwidth(NR5G_BW_100MHZ),
                    m_frequencyRange(NR5G_FR1),
                    m_numerology(NR5G_30KHZ_SCS),
                    m_puschMappingType(NR5G_PUSCH_TYPEA),
                    m_dmrsDuration(NR5G_DMRS_SINGLE_SYMBOL),
                    m_dmrsPosition(NR5G_DMRS_POS2),
                    m_dmrsConfiguration(NR5G_DMRS_CONFIG_TYPE1),
                    m_dmrsAddPos(0),
                    m_transformPrecodingEnabled(true) {}

                InfoType GetType() const override { return InfoType::NR5G; };
                void Load(const std::string &waveId, const WaveformFormatReader &waveAccess) override;

                FloatS GetRefSampleRate() const { return m_refSampleRate; }
                FloatM1D GetRefArray() const { return m_refArray; }
                UnsignedM GetRefArrayHash() const { return m_refArrayHash; }
                NR5G_BANDWIDTH GetChannelBandwidth() const { return m_channelBandwidth; }
                NR5G_FREQ_RANGE GetFrequencyRange() const { return m_frequencyRange; }
                NR5G_NUMEROLOGY GetNumerology() const { return m_numerology; }
                NR5G_PUSCH_MAPPING_TYPE GetPuschType() const { return m_puschMappingType; }
                NR5G_DMRS_DURATION GetDmrsDuration() const { return m_dmrsDuration; }
                NR5G_DMRS_TYPEA_POS GetDmrsPosition() const { return m_dmrsPosition; }
                NR5G_DMRS_CONFIG GetDmrsConfiguration() const { return m_dmrsConfiguration; }
                IntS GetDmrsAddPos() const { return m_dmrsAddPos; }
                BoolS GetTransformPrecoding() const { return m_transformPrecodingEnabled; }

            private:
                FloatS m_refSampleRate;
                FloatM1D m_refArray;
                UnsignedM m_refArrayHash; 
                NR5G_BANDWIDTH m_channelBandwidth;
                NR5G_FREQ_RANGE m_frequencyRange;
                NR5G_NUMEROLOGY m_numerology;
                NR5G_PUSCH_MAPPING_TYPE m_puschMappingType;
                NR5G_DMRS_DURATION m_dmrsDuration;
                NR5G_DMRS_TYPEA_POS m_dmrsPosition;
                NR5G_DMRS_CONFIG m_dmrsConfiguration;
                IntS m_dmrsAddPos;
                BoolS m_transformPrecodingEnabled;
            };

            class LteInfo : public WaveInfo
            {
            public:
                LteInfo() :
                    m_refArray(),
                    m_refArrayHash(0),
                    m_refSampleRate(0),
                    m_channelBandwidth(LTE_BW_UNDEFINED),
                    m_cyclicPrefixType(LTE_CP_UNDEFINED),
                    m_linkDirection(LTE_LINK_UNDEFINED),
                    m_udConfig(LTE_TDD_UD_CONFIG_NONE),
                    m_frameStructure(LTE_FRAME_UNDEFINED), 
                    m_subcarrierSpacing(LTE_SUBCARRIER_SPACING_15kHz) {}


                InfoType GetType() const override { return InfoType::LTE; };
                void Load(const std::string &waveId, const WaveformFormatReader &waveAccess) override;

                FloatS GetRefSampleRate() const { return m_refSampleRate; }
                FloatM1D GetRefArray() const { return m_refArray; }
                UnsignedM GetRefArrayHash() const { return m_refArrayHash; }
                LteBandwidth GetChannelBandwidth() const { return m_channelBandwidth; }
                LteCpType GetCpType() const { return m_cyclicPrefixType; }
                LteLinkDirection GetLinkDirection() const { return m_linkDirection; }
                LteUdConfig GetUdConfig() const { return m_udConfig; }
                LteFrameStructure GetFrameStructure() const { return m_frameStructure; }
                LteSubcarrierSpacing GetSubcarrierSpacing() const { return m_subcarrierSpacing; }

            private:
                FloatM1D m_refArray;
                UnsignedM m_refArrayHash; 
                FloatS m_refSampleRate;
                LteBandwidth m_channelBandwidth;
                LteCpType m_cyclicPrefixType;
                LteLinkDirection m_linkDirection;
                LteUdConfig m_udConfig;
                LteFrameStructure m_frameStructure;
                LteSubcarrierSpacing m_subcarrierSpacing;
            };

            class BluetoothInfo : public WaveInfo
            {
            public:
                InfoType GetType() const override { return InfoType::BLUETOOTH; }
                void Load(const std::string &waveId, const WaveformFormatReader &waveAccess) override{};
            };

            class CdmaInfo : public WaveInfo
            {
            public:
                InfoType GetType() const override { return InfoType::CDMA; };
                void Load(const std::string &waveId, const WaveformFormatReader &waveAccess) override;

                FloatM1D GetRefSpectrum() const { return m_refSpectrum; }
                FloatS GetReferenceSampleRate() const { return m_refSampleRate; }
                FloatM1D GetFilter() const { return m_filter; }
                FloatM1D GetIdealI() const { return m_iIdeal; }
                FloatM1D GetIdealQ() const { return m_qIdeal; }
                FloatS GetChipRate() const { return m_chipRate; }
                IntS GetOversamplingRatio() const { return m_oversamplingRatio; }
                UnsignedS GetNumSlots() const { return m_numSlots; }

            private:
                FloatM1D m_refSpectrum;
                FloatM1D m_filter;
                FloatM1D m_iIdeal;
                FloatM1D m_qIdeal;
                FloatS m_chipRate;
                FloatS m_refSampleRate;
                IntS m_oversamplingRatio;
                UnsignedS m_numSlots;
            };

            class EdgeInfo : public WaveInfo
            {
            public:
                InfoType GetType() const override { return InfoType::EDGE; };
                void Load(const std::string &waveId, const WaveformFormatReader &waveAccess) override;

                FloatM1D GetRefSpectrum() const { return m_refSpectrum; }
                FloatS GetReferenceSampleRate() const { return m_refSampleRate; }
                FloatM1D GetFilter() const { return m_filter; }
                FloatM1D GetIdealI() const { return m_iIdeal; }
                FloatM1D GetIdealQ() const { return m_qIdeal; }
                FloatS GetChipRate() const { return m_chipRate; }
                IntS GetOversamplingRatio() const { return m_oversamplingRatio; }
                UnsignedS GetSliceSize() const { return m_sliceSize; }

            private:
                FloatM1D m_refSpectrum;
                FloatM1D m_filter;
                FloatM1D m_iIdeal;
                FloatM1D m_qIdeal;
                FloatS m_chipRate;
                FloatS m_refSampleRate;
                IntS m_oversamplingRatio;
                UnsignedS m_sliceSize;
            };

            // this is an empty info class that can be loaded into a config
            // to handle unsupported plugins and maintain carrier indexing
            // ex [ wlan, unknown, lte] rather than [ wlan, lte]
            //    [  0  ,   1   ,  2 ]              [  0  ,  2 ]
            class UnknownInfo : public WaveInfo
            {
            public:
                InfoType GetType() const override { return InfoType::UNKNOWN; }
                void Load(const std::string &waveId, const WaveformFormatReader &waveAccess) override{};
            };

            enum class searchType
            {
                first_available,
                exact_row
            };

            class WaveConfig
            {
            public:
                WaveInfo *GetInfo(const InfoType &type, unsigned settingsRow, searchType search);
                WaveInfo *GetBasicInfo() { return m_basicWaveInfo.get(); }
                unsigned GetNumCarriers() const { return m_attributes.size(); }
                InfoType GetType(unsigned rowNum);

                // ownership is transfered to WaveConfig
                void SetInfo(WaveInfoPtr &input, unsigned settingsRow);
                void SetBasicInfo(WaveInfoPtr &input);
                std::vector<std::pair<unsigned, WaveInfoPtr>> m_attributes;
                WaveInfoPtr m_basicWaveInfo;
            };

            using waveLocation = WaveConfig *;

            class WaveLibrary
            {
            public:
                WaveLibrary();
                WaveConfig* GetConfig(const std::string &name);
                WaveConfig* LoadConfig(const std::string &name, const std::string &filePath);

                // creates an empty config so user can create a waveform from program
                // rather than load from a urf file
                WaveConfig* CreateConfig(const std::string &name);

                std::unordered_map<std::string, WaveConfig> m_waves;

            private:
                RfPluginConfig m_waveformsData;
                void LoadFromFile(const std::string &name, const std::string &filePath);
                std::unique_ptr<WaveformFormatReader> GetPluginReader(const std::string &idName);
            };

            WaveInfoPtr WaveInfoFactory(const InfoType &type);

            WaveLibrary &GetDefaultWaveLibrary();

        } // namespace RfModulation
    }     // namespace APPS
} // namespace UTL
