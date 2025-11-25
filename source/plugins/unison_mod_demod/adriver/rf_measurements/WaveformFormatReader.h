// Copyright Cohu 2023
#pragma once

#include <utility>
#include <vector>
#include <string>

#include "RfConfiguration.h"
#include "UTL_ModDemodRfWaveformInfo.h"

namespace UTL
{
    namespace APPS
    {
        namespace RfModulation
        {

            class WaveformFormatReader
            {
            public:
                explicit WaveformFormatReader(RfPluginConfig &config) : m_config(config), m_pluginNum(0) {}
                RfPluginConfig &m_config;
                unsigned m_pluginNum;
                virtual std::vector<std::pair<unsigned, InfoType>> GetPluginTypes(const std::string &id) const = 0;
                virtual void SetPluginNum(const unsigned pluginNum) { m_pluginNum = pluginNum; }
                virtual ConfigProperties GetPluginConfig(const std::string &id) const = 0;
                virtual ConfigProperties GetGenericConfig(const std::string &id) const = 0;
                virtual ~WaveformFormatReader() = default;
            };

            FloatS GetBasebandPeakToAverage(const StringS &waveIdString, const WaveformFormatReader &reader);

            FloatS GetBasebandSampleRate(const StringS &waveIdString, const WaveformFormatReader &reader);

            void GetBasebandBandwidth(const StringS &waveIdString, const WaveformFormatReader &reader, FloatS &occupiedBandwidth, FloatS &centroid);

            UnsignedS GetBasebandSamples(const StringS &waveIdString, const WaveformFormatReader &reader);

            FloatS GetBasebandFourierFreq(const StringS &waveIdString, const WaveformFormatReader &reader);

            FloatS GetBasebandPeriod(const StringS &waveIdString, const WaveformFormatReader &reader);

            IntS GetBasebandArrays(const StringS &waveIdString, FloatS1D &iArray, FloatS1D &qArray, const WaveformFormatReader &reader);

            IntS GetCplxReferenceArray(const StringS &waveIdString, FloatS1D &refArray, const WaveformFormatReader &reader);
            
            FloatS GetReferenceSampleRate(const StringS &waveIdString, const WaveformFormatReader &reader);

            IntS GetReferenceArray(const StringS &waveIdString, FloatS1D &refArray, const WaveformFormatReader &reader);

            IntS GetFilterFreqResponse(const StringS &waveIdString, FloatS1D &filterArray, const WaveformFormatReader &reader);

            IntS GetIdealQChips(const StringS &waveIdString, FloatS1D &qChips, const WaveformFormatReader &reader);

            IntS GetIdealIChips(const StringS &waveIdString, FloatS1D &iChips, const WaveformFormatReader &reader);

            class WsReader : public WaveformFormatReader
            {
            public:
                explicit WsReader(RfPluginConfig &config) : WaveformFormatReader(config) {}
                std::vector<std::pair<unsigned, InfoType>> GetPluginTypes(const std::string &id) const override;
                ConfigProperties GetPluginConfig(const std::string &id) const override;
                ConfigProperties GetGenericConfig(const std::string &id) const override;
            };

            class LegacyReader  : public WaveformFormatReader {
                public:
                explicit LegacyReader(RfPluginConfig &config) : WaveformFormatReader(config) {}
                std::vector<std::pair<unsigned, InfoType>> GetPluginTypes(const std::string &id) const override;
                ConfigProperties GetPluginConfig(const std::string &id) const override;
                ConfigProperties GetGenericConfig(const std::string &id) const override;
            };
        }; // namespace RfModulation
    }; // namespace APPS
}; // namespace UTL 
