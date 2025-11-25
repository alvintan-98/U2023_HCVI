// Copyright Cohu 2023

#include <vector>
#include <utility>
#include <string>
#include <algorithm>

#include <Unison.h>
#include "WaveformFormatReader.h"
#include "UTL_ModDemodMath.h"

namespace UTL
{
    namespace APPS
    {
        namespace RfModulation
        {

            FloatS GetBasebandPeakToAverage(const StringS &waveIdString, const WaveformFormatReader &reader)
            {
                std::string id = static_cast<std::string>(waveIdString);
                auto config = reader.GetGenericConfig(id);
                bool partag = config.DoesTagExist("BBSourcePeakToAverage");

                // If the waveform has a par specified in it, use it
                if (partag)
                {
                    double par;
                    int status = config.GetScalarPropertyValue("BBSourcePeakToAverage", par);
                    if (status == 0)
                        return (par);
                    // otherwise, something went wrong with getting th par, keep on going and
                    // try to get it from the waveform
                }

                FloatS1D iArray;
                FloatS1D qArray;

                IntS sts = GetBasebandArrays(waveIdString, iArray, qArray, reader);
                if (sts != 0)
                {
                    fprintf(stderr, "RfWaveform ERROR:: Unable to calculate peak to average for ID %s\n", id.c_str());
                    fprintf(stderr, "                    baseband waveforms are missing!!!\n");
                    return (0.0);
                }

                FloatS par;
                MD_MATH.PeakToAverage(iArray, qArray, par);
                return (par);
            }
            FloatS GetBasebandSampleRate(const StringS &waveIdString, const WaveformFormatReader &reader)
            {
                std::string id = static_cast<std::string>(waveIdString);
                auto config = reader.GetGenericConfig(id);
                double sampleRate;
                int sts = config.GetScalarPropertyValue("BBSourceSampleRate", sampleRate);
                if (sts != 0)
                {
                    fprintf(stderr, "RfWaveform ERROR:: Unable to retrieve sample rate for ID %s\n", id.c_str());
                    return (0.0);
                }
                return (sampleRate);
            }

            void GetBasebandBandwidth(const StringS &waveIdString, const WaveformFormatReader &reader, FloatS &occupiedBandwidth, FloatS &centroid)
            {
                FloatS1D iArray, qArray, cplx;
                GetBasebandArrays(waveIdString, iArray, qArray, reader);
                MD_MATH.InterleaveComplex(iArray, qArray, cplx);
                FloatS sampleRate = GetBasebandSampleRate(waveIdString, reader);
                FloatS1D bwresults;
                MD_MATH.OccupiedBandwidthComplex(cplx, sampleRate, sampleRate, 99.0, bwresults);

                occupiedBandwidth = bwresults[0];
                centroid = bwresults[1];
                
            }

            UnsignedS GetBasebandSamples(const StringS &waveIdString, const WaveformFormatReader &reader)
            {
                // First see if the NumSamplesTag exists
                std::string id = static_cast<std::string>(waveIdString);
                auto config = reader.GetGenericConfig(id);
                unsigned numSamples = 0;
                int sts = config.GetScalarPropertyValue("BBSourceNumSamples", numSamples);

                if (sts != 0)
                {
                    // Ok, NumSamples tag doesnt exist. Lets get it from the waveform itself
                    int64_t nelm = 0;
                    bool itag = config.DoesTagExist("BBSourceWaveInPhase");
                    bool qtag = config.DoesTagExist("BBSourceWaveQuadrature");
                    bool cplxtag = config.DoesTagExist("BBSourceWaveComplex");
                    std::vector<double> data;
                    if (cplxtag) // cplx data has priority
                    {
                        config.GetVectorPropertyValue("BBSourceWaveComplex", data);
                        nelm = data.size();
                    }
                    else
                    {
                        if (itag && qtag)
                        {
                            config.GetVectorPropertyValue("BBSourceWaveInPhase", data);
                            nelm = data.size();
                        }
                        else
                        {
                            fprintf(stderr, "RfWaveform ERROR:: Unable to Get Num samples for wave ID %s\n", id.c_str());
                        }
                    }

                    numSamples = nelm;
                    // if (config.DoesEntryExist(id))
                    //     sts = .SetScalarPropertyValue(id, "BBSourceNumSamples",
                    //                                            (unsigned)nelm); // Then add it now that we know what it is
                }

                return (numSamples);
            }

            FloatS GetBasebandFourierFreq(const StringS &waveIdString, const WaveformFormatReader &reader)
            {
                FloatS sampleRate = GetBasebandSampleRate(waveIdString, reader);
                UnsignedS numSamples = GetBasebandSamples(waveIdString, reader);

                if (numSamples != 0)
                {
                    return (sampleRate / static_cast<double>(numSamples));
                }
                std::string id = static_cast<std::string>(waveIdString);
                fprintf(stderr,
                        "RfWaveform ERROR:: Unable to calculate Fourier Freq for "
                        "wave ID %s. Num samples is zero.\n",
                        id.c_str());
                return (0.0);
            }

            FloatS GetBasebandPeriod(const StringS &waveIdString, const WaveformFormatReader &reader)
            {
                return (1.0 / GetBasebandFourierFreq(waveIdString, reader));
            }

            IntS GetBasebandArrays(const StringS &waveIdString, FloatS1D &iArray, FloatS1D &qArray, const WaveformFormatReader &reader)
            {
                std::string id = static_cast<std::string>(waveIdString);
                auto config = reader.GetGenericConfig(id);
                std::vector<double> data;
                int64_t sizez;

                bool itag = config.DoesTagExist("BBSourceWaveInPhase");
                bool qtag = config.DoesTagExist("BBSourceWaveQuadrature");
                bool cplxtag = config.DoesTagExist("BBSourceWaveComplex");

                JAMES_DEBUG printf("Wave ID = %s    %i   %i    %i\n", id.c_str(), itag, qtag, cplxtag);

                if (cplxtag) // cplx data has priority
                {

                    // Do I/Q
                    int sts = config.GetVectorPropertyValue("BBSourceWaveComplex", data);
                    if (sts != 0)
                    {
                        fprintf(stderr, "RfWaveform ERROR:: Unable to Get baseband complex array\n");
                        return (sts);
                    }
                    sizez = data.size();

                    iArray.Resize(static_cast<int>(sizez) / 2, SV_CONTENT_LOSE);
                    qArray.Resize(static_cast<int>(sizez) / 2, SV_CONTENT_LOSE);
                    double *ibegin, *end;
                    double *qbegin;
                    iArray.GetPointers(ibegin, end);
                    qArray.GetPointers(qbegin, end);
                    for (unsigned i = 0, j = 0; j < sizez / 2; i += 2, j++)
                    {
                        ibegin[j] = data.at(i);
                        qbegin[j] = data.at(i + 1);
                    }
                }
                else
                {
                    if (itag && qtag)
                    {

                        // Do I
                        int sts = config.GetVectorPropertyValue("BBSourceWaveInPhase", data);
                        if (sts != 0)
                        {
                            fprintf(stderr, "RfWaveform ERROR:: Unable to Get baseband I array\n");
                            return (sts);
                        }
                        sizez = data.size();

                        iArray.Resize(static_cast<int>(sizez), SV_CONTENT_LOSE);
                        for (unsigned i = 0; i < sizez; i++)
                        {
                            iArray[i] = data.at(i);
                        }

                        // Do Q
                        sts = config.GetVectorPropertyValue( "BBSourceWaveQuadrature", data);
                        if (sts != 0)
                        {
                            fprintf(stderr, "RfWaveform ERROR:: Unable to Get baseband Q array\n");
                            return (sts);
                        }
                        sizez = data.size();
                        qArray.Resize(static_cast<int>(sizez), SV_CONTENT_LOSE);
                        for (unsigned i = 0; i < sizez; i++)
                        {
                            qArray[i] = data.at(i);
                        }
                    }
                    else
                    {
                        fprintf(stderr, "RfWaveform ERROR:: Unable to Get baseband arrays for wave ID %s\n", id.c_str());
                        return (-1);
                    }
                }

                // Normalize I and Q
                MD_MATH.NormalizeToRss(iArray, qArray);

                return (0);
            }

            IntS GetCplxReferenceArray(const StringS &waveIdString, FloatS1D &refArray, const WaveformFormatReader &reader)
            {
                std::string id = static_cast<std::string>(waveIdString);
                auto config = reader.GetPluginConfig(id);
                std::vector<double> data;
                int64_t sizez;

                bool cplxtag = config.DoesTagExist("RefWaveComplex");

                JAMES_DEBUG printf("Wave ID = %s      %i\n", id.c_str(), cplxtag);

                if (cplxtag)
                {

                    int sts = config.GetVectorPropertyValue("RefWaveComplex", data);
                    if (sts != 0)
                    {
                        fprintf(stderr, "RfWaveform ERROR:: Unable to Get reference complex array\n");
                        return (sts);
                    }
                    sizez = data.size();

                    refArray.Resize(static_cast<int>(sizez), SV_CONTENT_LOSE);

                    double *begin, *end;
                    refArray.GetPointers(begin, end);

                    for (unsigned i = 0; i < sizez; i++)
                    {
                        begin[i] = data.at(i);
                    }
                }
                else // Check for separate I/Q files
                {

                    if (config.DoesTagExist("RefWaveInPhase") && config.DoesTagExist("RefWaveQuadrature"))
                    {
                        int sts = config.GetVectorPropertyValue("RefWaveInPhase", data);
                        if (sts != 0)
                        {
                            fprintf(stderr, "RfWaveform ERROR:: Unable to Get reference complex array\n");
                            return (sts);
                        }
                        sizez = data.size();

                        refArray.Resize(static_cast<int>(sizez) * 2, SV_CONTENT_LOSE);
                        double *begin, *end;
                        refArray.GetPointers(begin, end);
                        unsigned j = 0;
                        for (unsigned i = 0; i < sizez; i++, j += 2)
                        {
                            begin[j] = data.at(i);
                        }
                        data.clear();
                        sts = config.GetVectorPropertyValue("RefWaveQuadrature", data);
                        if (sts != 0)
                        {
                            fprintf(stderr, "RfWaveform ERROR:: Unable to Get reference complex array\n");
                            return (sts);
                        }
                        sizez = data.size();

                        if (sizez != data.size())
                        {
                            fprintf(stderr, "RfWaveform ERROR:: I and Q reference arrays are of "
                                            "different dimensions!\n");
                            return (-1);
                        }

                        refArray.GetPointers(begin, end);
                        j = 1;
                        for (unsigned i = 0; i < sizez; i++, j += 2)
                        {
                            begin[j] = data.at(i);
                        }
                    }
                    else
                    {

                        fprintf(stderr, "RfWaveform ERROR:: Unable to Get reference array for wave ID %s\n", id.c_str());
                        return (-1);
                    }
                }

                return (0);
            }

            FloatS GetReferenceSampleRate(const StringS &waveIdString, const WaveformFormatReader &reader)
            {

                std::string id = static_cast<std::string>(waveIdString);
                auto config = reader.GetPluginConfig(id);
                double sampleRate;
                int sts = config.GetScalarPropertyValue("RefWaveSampleRate", sampleRate);
                JAMES_DEBUG printf("Status = %i\n", sts);
                if (sts != 0)
                {
                    fprintf(stderr, "RfWaveform ERROR:: Unable to retrieve sample rate for ID %s\n", id.c_str());
                    return (0.0);
                }
                return (sampleRate);
            }

            IntS GetReferenceArray(const StringS &waveIdString, FloatS1D &refArray, const WaveformFormatReader &reader)
            {
                std::string         id = static_cast<std::string>(waveIdString);
                auto config = reader.GetPluginConfig(id);
                std::vector<double> data;
                

                bool tag = config.DoesTagExist( "RefWaveReal");

                JAMES_DEBUG printf("Wave ID = %s      %i\n", id.c_str(), tag);

                if (tag)
                {
                    int64_t       sizez;
                    int sts = config.GetVectorPropertyValue( "RefWaveReal", data);
                    if (sts != 0)
                    {
                        fprintf(stderr, "RfWaveform ERROR:: Unable to Get reference complex array\n");
                        return (sts);
                    }
                    sizez = data.size();

                    refArray.Resize(static_cast<int>(sizez), SV_CONTENT_LOSE);

                    double *begin, *end;
                    refArray.GetPointers(begin, end);

                    for (unsigned i = 0; i < sizez; i++)
                    {
                        begin[i] = data.at(i);
                    }
                }
                else
                {
                    fprintf(stderr, "RfWaveform ERROR:: Unable to Get reference array for wave ID %s\n", id.c_str());
                    return (-1);
                }

                return (0);
            }

            IntS GetFilterFreqResponse(const StringS &waveIdString, FloatS1D &filterArray, const WaveformFormatReader &reader)
            {

                std::string         id = static_cast<std::string>(waveIdString);
                auto config = reader.GetPluginConfig(id);
                std::vector<double> data;
                

                bool tag = config.DoesTagExist( "FilterWaveFreqResponseReal");

                JAMES_DEBUG printf("Wave ID = %s      %i\n", id.c_str(), tag);

                if (tag)
                {
                    int64_t       sizez;
                    int sts = config.GetVectorPropertyValue( "FilterWaveFreqResponseReal", data);
                    if (sts != 0)
                    {
                        fprintf(stderr, "RfWaveform ERROR:: Unable to Get reference complex array\n");
                        return (sts);
                    }
                    sizez = data.size();

                    filterArray.Resize(static_cast<int>(sizez), SV_CONTENT_LOSE);

                    double *begin, *end;
                    filterArray.GetPointers(begin, end);

                    for (unsigned i = 0; i < sizez; i++)
                    {
                        begin[i] = data.at(i);
                    }
                }
                else
                {
                    fprintf(stderr,
                            "RfWaveform ERROR:: Unable to Get "
                            "FilterWaveFreqResponseReal for wave ID %s\n",
                            id.c_str());
                    return (-1);
                }

                return (0);
            }

            IntS GetIdealQChips(const StringS &waveIdString, FloatS1D &qChips, const WaveformFormatReader &reader)
            {
                std::string         id = static_cast<std::string>(waveIdString);
                auto config = reader.GetPluginConfig(id);
                std::vector<double> data;
                

                bool tag = config.DoesTagExist( "RawChipQuadrature");

                JAMES_DEBUG printf("Wave ID = %s      %i\n", id.c_str(), tag);

                if (tag)
                {
                    int64_t       sizez;
                    int sts = config.GetVectorPropertyValue( "RawChipQuadrature", data);
                    if (sts != 0)
                    {
                        fprintf(stderr, "RfWaveform ERROR:: Unable to Get RawChipQuadrature array\n");
                        return (sts);
                    }
                    sizez = data.size();

                    qChips.Resize(static_cast<int>(sizez), SV_CONTENT_LOSE);

                    double *begin, *end;
                    qChips.GetPointers(begin, end);

                    for (unsigned i = 0; i < sizez; i++)
                    {
                        begin[i] = data.at(i);
                    }
                }
                else
                {
                    fprintf(stderr, "RfWaveform ERROR:: Unable to Get RawChipQuadrature for wave ID %s\n", id.c_str());
                    return (-1);
                }

                return (0);
            }

            IntS GetIdealIChips(const StringS &waveIdString, FloatS1D &iChips, const WaveformFormatReader &reader)
            {
                std::string         id = static_cast<std::string>(waveIdString);
                auto config = reader.GetPluginConfig(id);
                std::vector<double> data;
                

                bool tag = config.DoesTagExist( "RawChipInPhase");

                JAMES_DEBUG printf("Wave ID = %s      %i\n", id.c_str(), tag);

                if (tag)
                {
                    int64_t       sizez;
                    int sts = config.GetVectorPropertyValue( "RawChipInPhase", data);
                    if (sts != 0)
                    {
                        fprintf(stderr, "RfWaveform ERROR:: Unable to Get RawChipInPhase array\n");
                        return (sts);
                    }
                    sizez = data.size();

                    iChips.Resize(static_cast<int>(sizez), SV_CONTENT_LOSE);

                    double *begin, *end;
                    iChips.GetPointers(begin, end);

                    for (unsigned i = 0; i < sizez; i++)
                    {
                        begin[i] = data.at(i);
                    }
                }
                else
                {
                    fprintf(stderr, "RfWaveform ERROR:: Unable to Get RawChipInPhase for wave ID %s\n", id.c_str());
                    return (-1);
                }

                return (0);
            }

            InfoType FindRowType(const ConfigProperties &settings, std::vector<std::pair<InfoType, std::vector<std::string>>> typeTags)
            {
                auto pluginNameTag = std::string("PluginName");
                if (settings.DoesTagExist(pluginNameTag) == false)
                {
                    std::cout << "Error::" << pluginNameTag << " Does not exist " << std::endl;
                    return InfoType::UNKNOWN;
                }
                auto pluginName = std::string();
                settings.GetScalarPropertyValue(pluginNameTag, pluginName);
                for (auto &type : typeTags)
                {
                    // some types have multiple strings that can ID them
                    // example WLAN
                    vector<string>::iterator start = (type.second).begin();
                    vector<string>::iterator stop = (type.second).end();

                    auto isSame = [&pluginName](const std::string &in) { return in == pluginName; };
                    
                    if( std::any_of(start, stop, isSame) ){
                        return type.first;
                    }
                }
                return InfoType::UNKNOWN;
            }

            std::vector<std::pair<unsigned, InfoType>> WsReader::GetPluginTypes(const std::string &id) const
            {
                std::vector<std::pair<unsigned, InfoType>> typesFound;

                std::vector<std::pair<InfoType, std::vector<std::string>>> typeTags{{InfoType::WLAN, {"WLAN-BE", "WLAN-AX", "WLAN-AC", "WLAN-Regenerate"}},
                                                                                    {InfoType::LTE, {"LTE-UL", "NBIOT"}},
                                                                                    {InfoType::NR5G, {"NR5G"}},
                                                                                    {InfoType::BLUETOOTH, {"Bluetooth", "BluetoothLE"}}};

                auto numRows = m_config.GetNumPluginRows(id);
                typesFound.resize(numRows);

                for (unsigned row = 0; row < numRows; ++row)
                {
                    ConfigProperties rowProperties = m_config.GetPluginConfig(id, row);
                    InfoType rowType = FindRowType(rowProperties, typeTags);
                    typesFound[row] = std::make_pair(row, rowType);
                }

                return typesFound;
            }

            ConfigProperties WsReader::GetPluginConfig(const std::string &id) const
            {
                return m_config.GetPluginConfig(id, m_pluginNum);
            }

            ConfigProperties WsReader::GetGenericConfig(const std::string &id) const
            {
                return m_config.GetGenericConfig(id);
            }


            std::vector<std::pair<unsigned, InfoType>> LegacyReader::GetPluginTypes(const std::string &id) const 
            {
                std::vector<std::pair<InfoType, std::string>> typeTags{{InfoType::WLAN, "Dot11ChannelType"},
                                                                        {InfoType::WLAN, "Dot11AxPpduFormat"},
                                                                        {InfoType::LTE, "LteBandwidth"}};
                
                auto allProperties = m_config.GetGenericConfig(id);
                for(auto &typePair : typeTags)
                {
                    if( allProperties.DoesTagExist(typePair.second) )
                    {
                        // only one type possible in legacy waveforms
                        // can return immediately, index it in row 0
                        // row shouldn't matter since it is handled internally by the
                        // legacy reader anyway
                        return  { { 0, typePair.first } };
                    }
                }

                // is either edge or cdma {InfoType::type
                if(allProperties.DoesTagExist("RawChipSampleRate"))
                {
                    FloatS obw, unusedCentroid;
                    GetBasebandBandwidth(id.c_str(), *this, obw, unusedCentroid);

                    if(obw > 1e6)
                    {
                        return { {0, InfoType::CDMA } };
                    }
                    else
                    {
                        return { { 0, InfoType::EDGE } };
                    }
                }

                return {{}};
            }

            ConfigProperties LegacyReader::GetPluginConfig(const std::string &id) const 
            {
                // no plugin rows in legacy waveforms, everything is bundled in generic params
                // so just return the generic as a "plugin row"
                return m_config.GetGenericConfig(id);
            }

            ConfigProperties LegacyReader::GetGenericConfig(const std::string &id) const 
            {
                return m_config.GetGenericConfig(id);
            }
        }; // namespace RfModulation
    }; // namespace APPS
}; // namespace UTL