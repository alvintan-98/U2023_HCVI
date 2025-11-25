///////////////////////////////////////////////////////////////////
// Name:          RfConfiguration.h
// Purpose:       RF Configuration File Property Manager
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Dec 6, 2011   Created
///////////////////////////////////////////////////////////////////

#include "RfConfiguration.h"
#include "UTL_ModDemodMath.h"
#include <algorithm>
#include <iostream>
#include <sstream>
#include <stdio.h>


namespace UTL {
    namespace APPS {

// RfConfig RF_CONFIG;

// map<string, vector<RfProperty> > RfConfig::propCacheMap();
// std::map<std::string, std::map<string, RfProperty> >
// RfConfig::propCacheMap();
// std::map<std::string, RfDataType> RfConfig::propTagMap();

//bool RfConfig::DefaultPropTagsLoaded = false;

RfConfig RF_CONFIG;



// RfConfig RfConfig::instance = RfConfig();

RfProperty::RfProperty()
{

    type = RF_NO_TYPE;
    s_data.clear();
    f_data_array.clear();
    //  v_data_ptr = NULL;
    deferredLoad = false;
}
RfProperty::~RfProperty()
{
    s_data.clear();
    f_data_array.clear();
}

void PropertyTagMap::AddPropertyTag(string tag, RfDataType type)
{
    propTagMap()[tag] = type;
}

bool PropertyTagMap::ExistsPropertyTag(string tag)
{
    if (propTagMap().count(tag))
    {
        return (true);
    }

    return (false);
}

RfDataType PropertyTagMap::GetPropertyTagType(string tag)
{
    if (ExistsPropertyTag(tag))
    {
        return (propTagMap()[tag]);
    }
    return (RF_NO_TYPE); // If not found, return no type
}

void PropertyTagMap::RemovePropertyTag(string tag)
{
    if (propTagMap().count(tag))
    {
        propTagMap().erase(tag);
    }
    else
        printf("    Prop tag not found!\n");
}


bool ConfigProperties::DoesTagExist(const string &tag) const
{

    if (m_settingsMap.find(tag) == m_settingsMap.end())
    {
        return false;
    }

    return true;
}

void ConfigProperties::AddProperty(const string &tag, const RfProperty &prop)
{
    m_settingsMap[tag] = prop;
}

template <>
int ConfigProperties::GetScalarPropertyValue(const string &tag_name, std::string &value) const
{
    int retval = PROP_READ_ERROR;
    if (m_settingsMap.count(tag_name))
    {
        retval = 0;
        RfProperty const *temp_prop = &m_settingsMap.at(tag_name);
        RfDataType type = temp_prop->type;
        switch (type)
        {

        case RF_STRING:
            value = static_cast<std::string>(temp_prop->s_data.c_str());
            break;
        default:
            break;
        }
    }

    return (retval);
};

int ConfigProperties::GetVectorPropertyValue(const string &tag_name, std::vector<double> &value) const
{

    if (m_settingsMap.count(tag_name))
    {
        RfProperty const *temp_prop = &m_settingsMap.at(tag_name);
        RfDataType type = temp_prop->type;
        if (type == RF_FLOAT_ARRAY)
        {
            if (temp_prop->f_data_array.size() > 0)
            {

                value = temp_prop->f_data_array;
            }
            else
            {
                // printf("ELSE!\n");
            }
            return (0);
        }
        else
        {
            fprintf(stderr, "RfConfig::WrongTpe\n");
            return (PROP_READ_ERROR);
        }
    }
    fprintf(stderr, "RfConfig::ERROR:: Tag not found %s\n", tag_name.c_str());
    // data = NULL;
    // nelm = 0;
    return (PROP_READ_ERROR);
}

IntS RfPluginConfig::Load(StringS idstring, StringS filepathname)
{
    m_tagMap.LoadDefaultPropTags();

    SetupFile rf_file;
    int status = STS_OK;
    int ConfigFileIndex = -1;

    // Open the RF Setup/Waveform File
    status = rf_file.OpenFile((string)filepathname);
    if (status != STS_OK)
    {
        string temp = (string)filepathname;
        fprintf(stderr, "RfConfig::Load Error loading File: %s\n", temp.c_str());
        rf_file.CloseFile();
        return IntS(status);
    }

    ConfigFileIndex = rf_file.GetEntryIndex(CONFIG_FILE_NAME);
    if (ConfigFileIndex < 0)
    {
        fprintf(stderr, "RfConfig::Load Error. Config Entry Not Found. File is not "
                        "a Rf Config File\n");
        rf_file.CloseFile();
        return (INVALID_FILE);
    }
    int64_t cfg_size_bytes = rf_file.GetEntrySizeBytes(CONFIG_FILE_NAME);
    if (cfg_size_bytes < 0)
    {
        fprintf(stderr, "RfConfig::Load Error. Config Entry Has Unknown Size. File "
                        "is not a Rf Config File\n");
        rf_file.CloseFile();
        return (INVALID_FILE);
    }

    // Now uncompress the config entry to a buffer
    char *cfg_buffer = NULL;
    int64_t cfg_size = cfg_size_bytes / sizeof(char);
    cfg_buffer = new char[cfg_size + 1];

    int unc_status = rf_file.UnCompressToBuff(CONFIG_FILE_NAME, cfg_buffer, cfg_size_bytes);
    if (unc_status != 0)
    {
        fprintf(stderr, "RfConfig::Load Error. Config Entry Decompression error\n");
        rf_file.CloseFile();
        delete[] cfg_buffer;
        return (INVALID_FILE);
    }
    cfg_buffer[cfg_size] = '\0';

    // Now we have a char array which contains the entire file
    // Parse the file

    stringstream cfg_stream(stringstream::out | stringstream::in);
    cfg_stream << cfg_buffer;
    string linestring;
    int64_t line_count = 0;
    std::vector<std::pair<string, string>> tagNames;

    // go through the file and
    while (getline(cfg_stream,
                   linestring)) // Parse each line, register each property in the cache
    {
        line_count++;
        vector<string> tokenz;

        if (!cfg_stream.good())
            break;

        tokenz = split_string(linestring);

        if (tokenz.size() > 1)
        {

            tokenz[0].erase(std::remove(tokenz[0].begin(), tokenz[0].end(), ' '), tokenz[0].end());
            RemoveSpecialChars(tokenz[1]);
            tokenz[1].erase(std::remove(tokenz[1].begin(), tokenz[1].end(), ' '), tokenz[1].end());
            tagNames.push_back(std::make_pair(tokenz[0], tokenz[1]));
        }
        linestring = "";
    }
    delete[] cfg_buffer;

    string pluginRowTag("PluginRow");
    auto numRows = std::count_if(tagNames.begin(), tagNames.end(), [&pluginRowTag](std::pair<string, string> in)
                                 { return in.first == pluginRowTag; });

    JAMES_DEBUG std::cout << "Loading General Properties" << std::endl;
    ConfigProperties genProperties;
    auto num_props = unsigned(0);

    for (auto &tagPair : tagNames)
    {
        if (tagPair.first == pluginRowTag)
        {
            break;
        }
        JAMES_DEBUG std::cout << "--> " << tagPair.first << std::endl;

        if (m_tagMap.propTagMap().count(tagPair.first))
        {

            JAMES_DEBUG std::cout << "    Tag Found! --> " << tagPair.first << " : Value is " << tagPair.second << std::endl;
            RfDataType data_type = m_tagMap.propTagMap()[tagPair.first];

            RfProperty prop = ConvStringToProperty(data_type, (string)idstring, tagPair.first,
                                                   tagPair.second); // Take the string and convert it to some real data
            genProperties.AddProperty(tagPair.first, prop);
        }
    }
    num_props += genProperties.size();
    m_generalProperties[static_cast<std::string>(idstring)] = std::move(genProperties);

    auto rowTags = CreateHierarchy(tagNames, pluginRowTag);
    if (rowTags.size() < numRows)
    {
        std::cout << "Error in Row Processing. Number of Rows found using " << pluginRowTag << " does not equal total rows." << std::endl;
        return (INVALID_FILE);
    }

    std::vector<ConfigProperties> rowInfo;

    for (int row = 0; row < numRows; ++row)
    {

        ConfigProperties rowPropMap;
        for (auto &tagPair : rowTags[row])
        {

            if (m_tagMap.propTagMap().count(tagPair.first))
            {

                JAMES_DEBUG std::cout << "Row: " << row << "    Tag Found! --> " << tagPair.first << " : Value is " << tagPair.second << std::endl;
                // JAMES_DEBUG printf("            Num tokens %u\n", m_tagMap.propTagMap().size());
                RfDataType data_type = m_tagMap.propTagMap()[tagPair.first];

                RfProperty prop = ConvStringToProperty(data_type, (string)idstring, tagPair.first,
                                                       tagPair.second); // Take the string and convert it to some real data
                rowPropMap.AddProperty(tagPair.first, prop);
            }
        }
        num_props += rowPropMap.size();
        rowInfo.push_back(std::move(rowPropMap));
    }
    m_rowProperties[static_cast<string>(idstring)] = (std::move(rowInfo));

    // The RfConfig file has been read in. Now go through all the properties
    // And find ones with the deferred load flag set and load this data from
    // binary file
    JAMES_DEBUG std::cout << "Number of Properties = " << num_props << std::endl;
    if (num_props == 0)
    {

        fprintf(stderr, "RfConfig::Load Error. ZERO entries found in file\n");
        rf_file.CloseFile();
        return (INVALID_FILE);
    }

    LoadDeferredData(m_generalProperties[static_cast<string>(idstring)], rf_file);

    for (auto &row : m_rowProperties[static_cast<string>(idstring)])
    {
        LoadDeferredData(row, rf_file);
    }
    JAMES_DEBUG std::cout << "File Data Loaded " << std::endl;
    rf_file.CloseFile();

    JAMES_DEBUG std::cout << "Plugin config waveforms = " << m_rowProperties.size() << std::endl;
    JAMES_DEBUG std::cout << "General config waveforms = " << m_generalProperties.size() << std::endl;
    
    JAMES_DEBUG std::cout << "Tag Map size = " << m_tagMap.propTagMap().size() << std::endl;
    return IntS(0);
}

int RfPluginConfig::LoadDeferredData(ConfigProperties &properties, SetupFile &rf_file)
{

    ConfigProperties::iterator prop_iterator;
    RfProperty *temp_prop;
    JAMES_DEBUG std::cout << "Loading deferred data. " << properties.size() << " config entries." << std::endl;
    for (prop_iterator = properties.begin(); prop_iterator != properties.end(); ++prop_iterator)
    {
        temp_prop = &((*prop_iterator).second);
        JAMES_DEBUG std::cout << "checking " << (*prop_iterator).first << std::endl;
        if (temp_prop->deferredLoad)
        {
            JAMES_DEBUG printf("GOING TO LOAD FROM FILE!\n");
            string binformattag = (*prop_iterator).first + "Format";
            JAMES_DEBUG printf("    Binformattag = %s\n", binformattag.c_str());
            // See if we have a prop tag which indicates the binary format of the file
            // If we dont find one I am assuming big_endian_single...rule #2
            unsigned char format_exists = properties.DoesTagExist(binformattag);
            int unc_status(0);
            JAMES_DEBUG printf("    Format exists? %u\n", format_exists);

            int DataFileIndex = -1;
            string datafilestring = temp_prop->s_data;
            // remove the quotes at the endpoints of the string
            if (datafilestring[0] == '"')
                datafilestring.erase(0, 1);
            if (datafilestring[datafilestring.size() - 1] == '"')
                datafilestring.erase(datafilestring.size() - 1, 1);

            DataFileIndex = rf_file.GetEntryIndex(datafilestring);
            if (DataFileIndex < 0)
            {
                fprintf(stderr, "RfConfig::Load Error. Data Entry Not Found: %s\n", datafilestring.c_str());
                continue;
            }
            int64_t data_size_bytes = rf_file.GetEntrySizeBytes(datafilestring);
            if (data_size_bytes < 0)
            {
                fprintf(stderr, "RfConfig::Load Error. Data Entry Has Unknown Size: %s\n", datafilestring.c_str());
                continue;
            }
            JAMES_DEBUG printf("    File size in bytes is: %ld\n", data_size_bytes);
            // Now uncompress the data entry to a buffer
            /////////////////////////////////////
            ////////////////////////////////////
            ////////////////////////////////////
            char bigEndian = is_bigendian(); // is the system big or little endian??
            if (format_exists)               // There is a format specified in the file
            {
                unsigned type = 0;
                properties.GetScalarPropertyValue(binformattag, type);

                // 0 = big endian single (Cadence default - SUN CPU)
                // 1 = little endian single
                // 2 = big endian double
                // 3 = little endian double (Unison/Linux default)
                // 4 = ascii

                if ((type < 2)) // single precision
                {
                    float *data = NULL;
                    int64_t dat_sz = 0;

                    dat_sz = data_size_bytes / sizeof(float);
                    data = new float[dat_sz];
                    unc_status = rf_file.UnCompressToBuff(datafilestring, data, data_size_bytes);
                    if (unc_status != 0)
                    {
                        fprintf(stderr, "RfConfig::Load Error. Data Entry Decompression error\n");
                        rf_file.CloseFile();
                        delete[] data;
                        return (INVALID_FILE);
                    }
                    temp_prop->f_data_array.clear();
                    int64_t idx;
                    if ((!bigEndian) != type)
                    {
                        JAMES_DEBUG printf("swappig bytes\n");
                        for (idx = 0; idx < dat_sz; idx++)
                        {
                            temp_prop->f_data_array.push_back(static_cast<double>(MD_MATH.byteswapper_float(data[idx])));
                        }
                    }
                    else
                    {
                        JAMES_DEBUG printf("not swapping bytes\n");
                        for (idx = 0; idx < dat_sz; idx++)
                        {
                            temp_prop->f_data_array.push_back(static_cast<double>(data[idx]));
                        }
                    }

                    delete[] data;
                }
                else
                {
                    if (type < 4) // Double precision
                    {
                        double *data = NULL;
                        int64_t dat_sz = 0;

                        dat_sz = data_size_bytes / sizeof(double);
                        data = new double[dat_sz];
                        unc_status = rf_file.UnCompressToBuff(datafilestring, data, data_size_bytes);
                        if (unc_status != 0)
                        {
                            fprintf(stderr, "RfConfig::Load Error. Data Entry Decompression error\n");
                            rf_file.CloseFile();
                            delete[] data;
                            return (INVALID_FILE);
                        }
                        temp_prop->f_data_array.clear();
                        int64_t idx;
                        if ((!bigEndian) != (type - 2))
                        {
                            JAMES_DEBUG printf("swappig bytes\n");
                            for (idx = 0; idx < dat_sz; idx++)
                            {
                                temp_prop->f_data_array.push_back(static_cast<double>(MD_MATH.byteswapper_float(data[idx])));
                            }
                        }
                        else
                        {
                            JAMES_DEBUG printf("not swapping bytes\n");
                            for (idx = 0; idx < dat_sz; idx++)
                            {
                                temp_prop->f_data_array.push_back(static_cast<double>(data[idx]));
                            }
                        }

                        delete[] data;
                    }
                    else // unsupported type
                    {
                        fprintf(stderr, "RfConfig::ERROR::Ascii Data not supported\n");
                    }
                }
            }
            else // assume big_endian_single, which is the old cadence format
            {
                float *data_buffer = NULL;
                int64_t data_size = data_size_bytes / sizeof(float);
                data_buffer = new float[data_size];

                unc_status = rf_file.UnCompressToBuff(datafilestring, data_buffer, data_size_bytes);
                if (unc_status != 0)
                {
                    fprintf(stderr, "RfConfig::Load Error. Data Entry Decompression error\n");
                    rf_file.CloseFile();
                    delete[] data_buffer;
                    return (INVALID_FILE);
                }
                temp_prop->f_data_array.clear();
                int64_t idx;
                if (!bigEndian)
                {
                    JAMES_DEBUG printf("workstation is not big endian, swappig bytes\n");
                    for (idx = 0; idx < data_size; idx++)
                    {
                        temp_prop->f_data_array.push_back(static_cast<double>(MD_MATH.byteswapper_float(data_buffer[idx])));

                        //    printf("Data = %f\n", temp_prop->f_data_array[idx]);
                    }
                }
                else
                {
                    // printf("workstation is big endian\n");
                    for (idx = 0; idx < data_size; idx++)
                    {
                        temp_prop->f_data_array.push_back(static_cast<double>(data_buffer[idx]));
                    }
                }

                delete[] data_buffer;
            }
        }
    }

    return 0;
}

ConfigProperties RfPluginConfig::GetGenericConfig(const string &idstring)
{
    if (m_generalProperties.find(idstring) == m_generalProperties.end())
    {
        return ConfigProperties{};
    }

    return m_generalProperties.at(idstring);
}

ConfigProperties RfPluginConfig::GetPluginConfig(const string &idstring, const unsigned pluginRow)
{
    if (m_rowProperties.find(idstring) == m_rowProperties.end())
    {
        return ConfigProperties{};
    }

    if ((m_rowProperties[idstring].size() > pluginRow) == false)
    {
        return ConfigProperties{};
    }

    return m_rowProperties.at(idstring)[pluginRow];
}

RfConfig::RfConfig()
{

    // printf("RfConfig()\n");
    JAMES_DEBUG std::cout << "Constructing Rf Config" << std::endl;
    // ClearPropertyTags();
}
RfConfig::~RfConfig()
{
    // printf("DDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDdd\n");
    //  ClearPropertyTags();
    //  printf("~RfConfig()\n");
}

void PropertyTagMap::LoadDefaultPropTags()
{

    if (!DefaultPropTagsLoaded)
    {
        JAMES_DEBUG std::cout << "->>>>>>>>>>>>>>>>>>> Loading Property Tags" << std::endl;
        //        AddPropertyTag("RfMeasureCarrierFreq"  ,  RF_FLOAT
        //        );
        //        AddPropertyTag("RfMeasureLoFreq"  ,  RF_FLOAT
        //        );
        //        AddPropertyTag("RfMeasureIfFilter"  ,  RF_FLOAT
        //        );
        //        AddPropertyTag("RfMeasureDiplexFilter"  ,  RF_FLOAT
        //        );
        //        AddPropertyTag("RfMeasureHarmonicFilter"  ,  RF_FLOAT
        //        );
        //        AddPropertyTag("RfMeasureQuietMode"  ,  RF_BOOL );
        //        AddPropertyTag("RfMeasureRange"  ,  RF_FLOAT );
        //        AddPropertyTag("RfMeasurePath"  ,  RF_UNSIGNED		  );
        //
        //        AddPropertyTag("RfSourceCarrierFreq"  ,  RF_FLOAT );
        //        AddPropertyTag("RfSourceCarrierFreq2"  ,  RF_FLOAT
        //        );
        //        AddPropertyTag("RfSourceLevel"  ,  RF_FLOAT );
        //        AddPropertyTag("RfSourceModulationMode"  ,  RF_UNSIGNED
        //        );
        //
        //        AddPropertyTag("DigitizerClockFreq"  ,  RF_FLOAT );
        //        AddPropertyTag("DigitizerDecimationRatio"  ,  RF_UNSIGNED	 );
        //        AddPropertyTag("DigitizerPtclkDivide"  ,  RF_UNSIGNED
        //        );
        //        AddPropertyTag("DigitizerNumSamples"  ,  RF_UNSIGNED );
        //        AddPropertyTag("DigitizerDDSFreq"  ,  RF_FLOAT  );
        //        AddPropertyTag("DigitizerFilter"  ,  RF_FLOAT );
        //        AddPropertyTag("DigitizerTrigger"  ,  RF_STRING	 );
        //
        //        AddPropertyTag("AwgClockFreq"  ,  RF_FLOAT );
        //        AddPropertyTag("AwgInterpolationRatio"  ,  RF_UNSIGNED );
        //        AddPropertyTag("AwgInterpolationMode"  ,  RF_UNSIGNED );
        //        AddPropertyTag("AwgNumSamples"  ,  RF_UNSIGNED );
        //        AddPropertyTag("AwgFilter"  ,  RF_FLOAT );
        //        AddPropertyTag("AwgDDSFreq"  ,  RF_FLOAT );
        //        AddPropertyTag("AwgMarkerEnable"  ,  RF_BOOL );
        //        AddPropertyTag("AwgMarkerLine"  ,  RF_STRING );

        // Default Properties for baseband source waveforms
        AddPropertyTag("BBSourceWaveInPhase", RF_FLOAT_ARRAY);
        AddPropertyTag("BBSourceWaveInPhaseFormat", RF_UNSIGNED);
        AddPropertyTag("BBSourceWaveQuadrature", RF_FLOAT_ARRAY);
        AddPropertyTag("BBSourceWaveQuadratureFormat", RF_UNSIGNED);
        AddPropertyTag("BBSourceWaveComplex", RF_FLOAT_ARRAY);
        AddPropertyTag("BBSourceWaveComplexFormat", RF_UNSIGNED);

        AddPropertyTag("BBSourceNumSamples", RF_UNSIGNED);
        AddPropertyTag("BBSourceSampleRate", RF_FLOAT);
        AddPropertyTag("BBSourcePeakToAverage", RF_FLOAT);
        AddPropertyTag("BBSourceDutyCycle", RF_FLOAT);
        AddPropertyTag("BBSourceMarkerSample", RF_UNSIGNED);

        // AddPropertyTag("BBSourceIFOffsetFreq"  ,  RF_FLOAT );
        // AddPropertyTag("BBSourceNormalization"  ,  RF_UNSIGNED );
        // AddPropertyTag("BBSourceActiveDataSamples"  ,  RF_UNSIGNED );
        // AddPropertyTag("BBSourceActiveDataStart"  ,  RF_UNSIGNED );

        // AddPropertyTag("BBSourceOccupiedBw"  ,  RF_FLOAT );

        AddPropertyTag("RefWaveReal", RF_FLOAT_ARRAY);
        AddPropertyTag("RefWaveComplex", RF_FLOAT_ARRAY);
        AddPropertyTag("RefWaveInPhase", RF_FLOAT_ARRAY);
        AddPropertyTag("RefWaveQuadrature", RF_FLOAT_ARRAY);

        AddPropertyTag("RefWaveComplexFormat", RF_UNSIGNED);
        AddPropertyTag("RefWaveInPhaseFormat", RF_UNSIGNED);
        AddPropertyTag("RefWaveQuadratureFormat", RF_UNSIGNED);
        AddPropertyTag("RefWaveRealFormat", RF_UNSIGNED);
        AddPropertyTag("RefWaveNumSamples", RF_UNSIGNED);
        AddPropertyTag("RefWaveSampleRate", RF_FLOAT);
        AddPropertyTag("RefWaveIFOffsetFreq", RF_FLOAT);
        //        AddPropertyTag("RefWaveActiveDataSamples"  ,  RF_UNSIGNED );
        //        AddPropertyTag("RefWaveActiveDataStart"  ,  RF_UNSIGNED );

        //        AddPropertyTag("FilterWaveImpulseResponseReal"  ,  RF_FLOAT_ARRAY
        //        );
        //        AddPropertyTag("FilterWaveImpulseResponseCplx"  ,  RF_FLOAT_ARRAY
        //        );
        AddPropertyTag("FilterWaveFreqResponseReal", RF_FLOAT_ARRAY);
        //        AddPropertyTag("FilterWaveFreqReponseCplx"  ,  RF_FLOAT_ARRAY );
        AddPropertyTag("FilterWaveFreqResponseRealFormat", RF_UNSIGNED);
        AddPropertyTag("FilterWaveNumSamples", RF_UNSIGNED);
        AddPropertyTag("FilterWaveSampleRate", RF_FLOAT);
        //
        //        AddPropertyTag("ConjSpectrumReal"  ,  RF_FLOAT_ARRAY );
        //        AddPropertyTag("ConjSpectrumCplx"  ,  RF_FLOAT_ARRAY );
        //        AddPropertyTag("ConjSpectrumBinaryFormat"  ,  RF_UNSIGNED );
        //        AddPropertyTag("ConjSpectrumNumSamples"  ,  RF_UNSIGNED );
        //        AddPropertyTag("ConjSpectrumSampleRate"  ,  RF_FLOAT );
        //
        AddPropertyTag("RawChipInPhase", RF_FLOAT_ARRAY);
        AddPropertyTag("RawChipQuadrature", RF_FLOAT_ARRAY);
        //        AddPropertyTag("RawChipCplx"  ,  RF_FLOAT_ARRAY );
        AddPropertyTag("RawChipInPhaseFormat", RF_UNSIGNED);
        AddPropertyTag("RawChipQuadratureFormat", RF_UNSIGNED);
        AddPropertyTag("RawChipNumSamples", RF_UNSIGNED);
        AddPropertyTag("RawChipSampleRate", RF_FLOAT);
        //
        //        AddPropertyTag("SavedWaveCplx"  ,  RF_FLOAT_ARRAY );
        //        AddPropertyTag("SavedWaveReal"  ,  RF_FLOAT_ARRAY );
        //        AddPropertyTag("SavedWaveBinaryFormat"  ,  RF_UNSIGNED );
        //        AddPropertyTag("SavedWaveNumSamples"  ,  RF_UNSIGNED );
        //        AddPropertyTag("SavedWaveSampleRate"  ,  RF_FLOAT );
        //
        //        AddPropertyTag("LteEvmModType"  ,  RF_UNSIGNED );
        //        AddPropertyTag("LteEvmCpType"  ,  RF_UNSIGNED );
        //        AddPropertyTag("LteEvmBandwidth"  ,  RF_UNSIGNED );
        //        AddPropertyTag("LteEvmTrigger"  ,  RF_BOOL );
        //        AddPropertyTag("LteEvmSampleRate"  ,  RF_FLOAT );
        //
        //        AddPropertyTag("Dot11SampleRate"  ,  RF_FLOAT );
        //        AddPropertyTag("Dot11Bandwidth"  ,  RF_FLOAT );
        //        AddPropertyTag("Dot11Trigger"  ,  RF_BOOL	 );
        //        AddPropertyTag("Dot11McsIndex"  ,  RF_UNSIGNED );
        //        AddPropertyTag("Dot11EqualizerTraining"  ,  RF_UNSIGNED );
        //        AddPropertyTag("Dot11PilotTracking"  ,  RF_UNSIGNED );
    }

    DefaultPropTagsLoaded = true;
}
void RfConfig::AddPropertyTag(string tag, RfDataType type)
{

    //  printf("Adding Prop Tag: %3.36s   of type  %i\n", tag.c_str(), (int)type);

    getTagMap().AddPropertyTag(tag, type);
    // printf("    Prop map size = %u\n", propTagMap().size());
}
void RfConfig::RemovePropertyTag(string tag)
{
    // printf("Removing Prop Tag: %s\n", tag.c_str());
    getTagMap().RemovePropertyTag(tag);
}
bool RfConfig::ExistsPropertyTag(string tag)
{
   return getTagMap().ExistsPropertyTag(tag);
}
RfDataType RfConfig::GetPropertyTagType(string tag)
{
    return getTagMap().GetPropertyTagType(tag);
}

void RfConfig::ClearPropertyTags() 
{
    getTagMap().ClearPropertyTags();
}

void RfConfig::DeleteConfig(StringS idstring)
{
    string theid = (string)idstring;

    if (propCacheMap().count(theid))
    {
        propCacheMap()[theid].clear();
        propCacheMap().erase(theid);
    }
}
void RfConfig::Create(const string &idstring) // Create and initialize an RF config entry
{
    // if it doesnt exists, add it and clear it. Otherwise just clear it, we will
    // start from scratch
    propCacheMap()[idstring].clear();
}

// Read the urf file. First we parse the "RfConfiguration" file
// This is a text file which contains all the information (Properties) about
// other binary files, rf setup, digitizer setup, and whatever
// else you can think of.
//
// Each line of the RfConfiguration file can only include 2 tokens.
// Tokens beyond 2 will be ignored. EDIT: This is no longer true for the case of
// csv arrays
//
// After parsing the RfConfiguration file we then go back and
// read in all of the available data files(binary, ascii, etc)
//
// We will Ignore the "RfEqn" file, which is used by the gui tool
// For saving equations.
IntS RfConfig::Load(StringS idstring, StringS filepathname)
{
    getTagMap().LoadDefaultPropTags();

    SetupFile rf_file;
    int       status          = STS_OK;
    int       ConfigFileIndex = -1;

    // Open the RF Setup/Waveform File
    status = rf_file.OpenFile((string)filepathname);
    if (status != STS_OK)
    {
        string temp = (string)filepathname;
        fprintf(stderr, "RfConfig::Load Error loading File: %s\n", temp.c_str());
        rf_file.CloseFile();
        return IntS(status);
    }

    ConfigFileIndex = rf_file.GetEntryIndex(CONFIG_FILE_NAME);
    if (ConfigFileIndex < 0)
    {
        fprintf(stderr, "RfConfig::Load Error. Config Entry Not Found. File is not "
                        "a Rf Config File\n");
        rf_file.CloseFile();
        return (INVALID_FILE);
    }
    long cfg_size_bytes = rf_file.GetEntrySizeBytes(CONFIG_FILE_NAME);
    if (cfg_size_bytes < 0)
    {
        fprintf(stderr, "RfConfig::Load Error. Config Entry Has Unknown Size. File "
                        "is not a Rf Config File\n");
        rf_file.CloseFile();
        return (INVALID_FILE);
    }

    // Now uncompress the config entry to a buffer
    char *        cfg_buffer = NULL;
    unsigned long cfg_size   = cfg_size_bytes / sizeof(char);
    cfg_buffer               = new char[cfg_size + 1];

    int unc_status = rf_file.UnCompressToBuff(CONFIG_FILE_NAME, cfg_buffer, cfg_size_bytes);
    if (unc_status != 0)
    {
        fprintf(stderr, "RfConfig::Load Error. Config Entry Decompression error\n");
        rf_file.CloseFile();
        delete[] cfg_buffer;
        return (INVALID_FILE);
    }
    cfg_buffer[cfg_size] = '\0';

    // printf("Config file size = %lu\n", cfg_size);
    // printf("Config File = %s\n", cfg_buffer);

    // printf("END END\n");

    propCacheMap()[(string)idstring].clear();

    // Now we have a char array which contains the entire file
    // Parse the file

    stringstream cfg_stream(stringstream::out | stringstream::in);
    cfg_stream << cfg_buffer;
    string        linestring;
    unsigned long line_count = 0;

    while (getline(cfg_stream,
                   linestring)) // Parse each line, register each property in the cache
    {
        line_count++;
        vector<string> tokenz;

        if (!cfg_stream.good())
            break;

        //  printf("%s \n", linestring.c_str());
        tokenz = split_string(linestring);

        unsigned num_tokens = tokenz.size();

        if (num_tokens > 1)
        {
            // First token Should have the Property tag, second token has the data
            // Note, the first token may have extra whitespace, so strip it out
            std::remove(tokenz[0].begin(), tokenz[0].end(), ' ');
            JAMES_DEBUG printf(" Num Tokens  %u    Token[0] = %s\n", num_tokens, tokenz[0].c_str());

            // printf("prop tag size %i\n", propTagMap().size());
            if (getTagMap().propTagMap().count(tokenz[0])) // We have found a known property
            {
                JAMES_DEBUG printf("    Tag Found!\n");
                JAMES_DEBUG printf("            Num tokens %u\n", num_tokens);
                RfDataType  data_type = getTagMap().propTagMap()[tokenz[0]];

                if (num_tokens > 2) // Rule #1: Can only have 2 tokens per line
                {
                    fprintf(stderr,
                            "RfConfiguration File::WARNING::Invalid number of "
                            "tokens on line %lu , data may be lost.\n",
                            line_count);
                }
                // Second token is the data string
                RemoveSpecialChars(tokenz[1]); // Remove all whitespace from the
                                               // datastring and other special
                                               // characters
                std::remove(tokenz[1].begin(), tokenz[1].end(),
                            ' '); // Remove whitespace
                RfProperty prop = ConvStringToProperty(data_type, (string)idstring, tokenz[0],
                                     tokenz[1]); // Take the string and convert it to some real data
                propCacheMap()[static_cast<string>(idstring)].insert(pair<string, RfProperty>(tokenz[0], prop));
            }
            else
            { // If its unknown, skipit. However, it may be a good idea to spit
              // out a warning somewhere
                JAMES_DEBUG fprintf(stderr,
                                    "RfConfiguration File::WARNING::Unknown "
                                    "Property Tag Found In File: %s  at line "
                                    "%lu\n",
                                    tokenz[0].c_str(), line_count);
            }
        }
        linestring = "";
    }
    delete[] cfg_buffer;

    // The RfConfig file has been read in. Now go through all the properties
    // And find ones with the deferred load flag set and load this data from
    // binary file
    unsigned long num_props = propCacheMap()[(string)idstring].size();
    JAMES_DEBUG   printf(" *NUM PROPS = %lu\n", num_props);
    if (num_props == 0)
    {

        fprintf(stderr, "RfConfig::Load Error. ZERO entries found in file\n");
        rf_file.CloseFile();
        return (INVALID_FILE);
    }

    map<string, RfProperty>::iterator prop_iterator;
    RfProperty *                      temp_prop;
    for (prop_iterator = propCacheMap()[(string)idstring].begin();
         prop_iterator != propCacheMap()[(string)idstring].end(); prop_iterator++)
    {
        temp_prop = &((*prop_iterator).second);
        if (temp_prop->deferredLoad)
        {
            JAMES_DEBUG printf("GOING TO LOAD FROM FILE!\n");
            string      binformattag = (*prop_iterator).first + "Format";
            JAMES_DEBUG printf("    Binformattag = %s\n", binformattag.c_str());
            // See if we have a prop tag which indicates the binary format of the file
            // If we dont find one I am assuming big_endian_single...rule #2
            unsigned char format_exists = propCacheMap()[(string)idstring].count(binformattag);
            JAMES_DEBUG   printf("    Format exists? %u\n", format_exists);

            int    DataFileIndex  = -1;
            string datafilestring = temp_prop->s_data;
            // remove the quotes at the endpoints of the string
            if (datafilestring[0] == '"')
                datafilestring.erase(0, 1);
            if (datafilestring[datafilestring.size() - 1] == '"')
                datafilestring.erase(datafilestring.size() - 1, 1);

            DataFileIndex = rf_file.GetEntryIndex(datafilestring);
            if (DataFileIndex < 0)
            {
                fprintf(stderr, "RfConfig::Load Error. Data Entry Not Found: %s\n", datafilestring.c_str());
                continue;
            }
            long data_size_bytes = rf_file.GetEntrySizeBytes(datafilestring);
            if (data_size_bytes < 0)
            {
                fprintf(stderr, "RfConfig::Load Error. Data Entry Has Unknown Size: %s\n", datafilestring.c_str());
                continue;
            }
            JAMES_DEBUG printf("    File size in bytes is: %ld\n", data_size_bytes);
            // Now uncompress the data entry to a buffer
            /////////////////////////////////////
            ////////////////////////////////////
            ////////////////////////////////////
            // TODO::CLean this up below
            char bigEndian = is_bigendian(); // is the system big or little endian??
            if (format_exists)               // There is a format specified in the file
            {
                unsigned type = 0;
                GetScalarPropertyValue((string)idstring, binformattag, type);

                // 0 = big endian single (Cadence default - SUN CPU)
                // 1 = little endian single
                // 2 = big endian double
                // 3 = little endian double (Unison/Linux default)
                // 4 = ascii

                if ((type < 2)) // single precision
                {
                    float *       data   = NULL;
                    unsigned long dat_sz = 0;

                    dat_sz     = data_size_bytes / sizeof(float);
                    data       = new float[dat_sz];
                    unc_status = rf_file.UnCompressToBuff(datafilestring, data, data_size_bytes);
                    if (unc_status != 0)
                    {
                        fprintf(stderr, "RfConfig::Load Error. Data Entry Decompression error\n");
                        rf_file.CloseFile();
                        delete[] data;
                        return (INVALID_FILE);
                    }
                    temp_prop->f_data_array.clear();
                    unsigned long idx;
                    if ((!bigEndian) != type)
                    {
                        JAMES_DEBUG printf("swappig bytes\n");
                        for (idx = 0; idx < dat_sz; idx++)
                        {
                            temp_prop->f_data_array.push_back((double)MD_MATH.byteswapper_float(data[idx]));
                        }
                    }
                    else
                    {
                        JAMES_DEBUG printf("not swapping bytes\n");
                        for (idx = 0; idx < dat_sz; idx++)
                        {
                            temp_prop->f_data_array.push_back((double)data[idx]);
                        }
                    }

                    delete[] data;
                }
                else
                {
                    if (type < 4) // Double precision
                    {
                        double *      data   = NULL;
                        unsigned long dat_sz = 0;

                        dat_sz     = data_size_bytes / sizeof(double);
                        data       = new double[dat_sz];
                        unc_status = rf_file.UnCompressToBuff(datafilestring, data, data_size_bytes);
                        if (unc_status != 0)
                        {
                            fprintf(stderr, "RfConfig::Load Error. Data Entry Decompression error\n");
                            rf_file.CloseFile();
                            delete[] data;
                            return (INVALID_FILE);
                        }
                        temp_prop->f_data_array.clear();
                        unsigned long idx;
                        if ((!bigEndian) != (type - 2))
                        {
                            JAMES_DEBUG printf("swappig bytes\n");
                            for (idx = 0; idx < dat_sz; idx++)
                            {
                                temp_prop->f_data_array.push_back((double)MD_MATH.byteswapper_float(data[idx]));
                            }
                        }
                        else
                        {
                            JAMES_DEBUG printf("not swapping bytes\n");
                            for (idx = 0; idx < dat_sz; idx++)
                            {
                                temp_prop->f_data_array.push_back((double)data[idx]);
                            }
                        }

                        delete[] data;
                    }
                    else // unsupported type
                    {
                        fprintf(stderr, "RfConfig::ERROR::Ascii Data not supported\n");
                    }
                }
            }
            else // assume big_endian_single, which is the old cadence format
            {
                float *       data_buffer = NULL;
                unsigned long data_size   = data_size_bytes / sizeof(float);
                data_buffer               = new float[data_size];

                unc_status = rf_file.UnCompressToBuff(datafilestring, data_buffer, data_size_bytes);
                if (unc_status != 0)
                {
                    fprintf(stderr, "RfConfig::Load Error. Data Entry Decompression error\n");
                    rf_file.CloseFile();
                    delete[] data_buffer;
                    return (INVALID_FILE);
                }
                temp_prop->f_data_array.clear();
                unsigned long idx;
                if (!bigEndian)
                {
                    JAMES_DEBUG printf("workstation is not big endian, swappig bytes\n");
                    for (idx = 0; idx < data_size; idx++)
                    {
                        temp_prop->f_data_array.push_back((double)MD_MATH.byteswapper_float(data_buffer[idx]));

                        //    printf("Data = %f\n", temp_prop->f_data_array[idx]);
                    }
                }
                else
                {
                    // printf("workstation is big endian\n");
                    for (idx = 0; idx < data_size; idx++)
                    {
                        temp_prop->f_data_array.push_back((double)data_buffer[idx]);
                    }
                }

                delete[] data_buffer;
            }
        }
    }

    rf_file.CloseFile();
    return IntS(0);
}
vector<string> split_string(const std::string &st)
{
    vector<string> tokens;
    size_t         comment_found   = 0;
    size_t         delimiter_found = 0;
    unsigned long  string_stop     = st.size() - 1; // This marks the last element of the string that we can use
    unsigned long  string_start    = 0;

    comment_found = st.find("//");     // Find a comment on the line
    if (comment_found == string::npos) // We didnt find a comment
    {
        // printf("            No Comment on line\n");
        string_stop = st.size();
    }
    else
    {

        string_stop = comment_found;
        //  printf("        Comment found at: %u\n", string_stop);
    }

    if (string_start == string_stop) // All comment line, just return nothing
    {
        // printf("        All Comment, returning\n");
        return (tokens);
    }
    const char *delims            = " \t\n";
    string      no_comment_string = st.substr(string_start, string_stop - string_start);
    no_comment_string += "\n";
    // printf("%s\n", no_comment_string.c_str());
    delimiter_found = no_comment_string.find_first_of(delims);
    while (delimiter_found != string::npos)
    {
        // printf("        start %i   stop %i   delim loc %i\n", string_start,
        // string_stop, delimiter_found);
        tokens.push_back(no_comment_string.substr(string_start, delimiter_found - string_start));

        // printf("            token = %s\n", tokens[tokens.size()-1].c_str());

        string_start    = delimiter_found + 1;
        delimiter_found = no_comment_string.find_first_of(delims, string_start); // string_stop-string_start+1);
    }

    // Remove whitespace from the tokens vector
    // Any token that is entirely whitespace gets removed
    // Whitespace from individual tokens remain.
    unsigned num_tokens = tokens.size();
    for (int i = 0; i < num_tokens; i++)
    {
        delimiter_found = tokens[i].find_first_not_of("\t\n\v\f\r ");
        if (delimiter_found == string::npos)
        {
            tokens.erase(tokens.begin() + i);
            i--;
            num_tokens = tokens.size();
        }
    }

    if (0)
    {
        // Debug print this stuff off
        num_tokens = tokens.size();
        for (int i = 0; i < num_tokens; i++)
        {

            printf("           new token = %s\n", tokens[i].c_str());
        }
    }
    return (tokens);
}
vector<string> split_csv_string(const std::string &st)
{
    vector<string> tokens;
    size_t         comment_found   = 0;
    size_t         delimiter_found = 0;
    unsigned long  string_stop     = st.size() - 1; // This marks the last element of the string that we can use
    unsigned long  string_start    = 0;

    string_stop                   = st.size();
    const char *delims            = ",\n";
    string      no_comment_string = st.substr(string_start, string_stop - string_start);
    no_comment_string += "\n";
    // printf("%s\n", no_comment_string.c_str());
    delimiter_found = no_comment_string.find_first_of(delims);
    while (delimiter_found != string::npos)
    {
        // printf("        start %i   stop %i   delim loc %i\n", string_start,
        // string_stop, delimiter_found);
        tokens.push_back(no_comment_string.substr(string_start, delimiter_found - string_start));

        // printf("            token = %s\n", tokens[tokens.size()-1].c_str());

        string_start    = delimiter_found + 1;
        delimiter_found = no_comment_string.find_first_of(delims, string_start); // string_stop-string_start+1);
    }

    // Remove whitespace from the tokens vector
    // Any token that is entirely whitespace gets removed
    // Whitespace from individual tokens remain.
    unsigned num_tokens = tokens.size();
    for (int i = 0; i < num_tokens; i++)
    {
        delimiter_found = tokens[i].find_first_not_of("\t\n\v\f\r ");
        if (delimiter_found == string::npos)
        {
            tokens.erase(tokens.begin() + i);
            i--;
            num_tokens = tokens.size();
        }
    }

    return (tokens);
}
void RemoveSpecialChars(string &datastring)
{
    size_t special_found = datastring.find_first_of("\t\n\v\f\r");
    while (special_found != string::npos)
    {
        datastring.erase(special_found, 1);
        special_found = datastring.find_first_of("\t\n\v\f\r");
    }
}

std::vector<std::vector<std::pair<string, string>>> CreateHierarchy(const std::vector<std::pair<string, string>> &flatData, const string &categoryMarker)
{
    std::vector<std::vector<std::pair<string, string>>> unflattenedData;
    for (std::vector<std::pair<string, string>>::const_iterator row = flatData.begin(); row != flatData.end(); ++row)
    {
        if ((*row).first == categoryMarker)
        {
            JAMES_DEBUG std::cout << "-----> " << categoryMarker << std::endl;
            std::vector<std::pair<string, string>> subTags;
            for (std::vector<std::pair<string, string>>::const_iterator rowTag = std::next(row, 1);
                 (/*((*rowTag).first != categoryMarker) &&*/ (rowTag != flatData.end())); ++rowTag)
            {
                if ((*rowTag).first == categoryMarker)
                    break;
                JAMES_DEBUG std::cout << "-------------> " << (*rowTag).first << std::endl;
                subTags.push_back(*rowTag);
            }
            unflattenedData.push_back(subTags);
        }
    }
    return unflattenedData;
}
// in calling this function all whitespace and special characters should be
// removed first
RfProperty ConvStringToProperty(const RfDataType &data_type, const string &config_id_string,
                                    const string &tagstring, const string &datastring)
{
    vector<string> csv_datastring;
    RfProperty     prop;
    bool           readBinary = false;
    prop.deferredLoad         = false;
    // printf("Strin val  %s\n", datastring.c_str());
    // First check to see if the stringval is representing a filename
    // or if its just a string representation of some data.
    // If its a filename, we will read binary data out of the specified data file.
    // A filename is surrounded by quotes, so if we have a " as the first and last
    // characters in the string, then we have a file
    if (datastring.length())
    {
        if ((datastring[0] == '"') && (datastring[datastring.length() - 1] == '"'))
        { // printf("READ BINARY!\n");
            readBinary = true;
        }
    }
    // NOTE: Do I put a global binaryDataFormat tag that needs to be at the top?
    // This tag will probably be different from the savedDataBinaryFormat tag
    // Dont really like this...maybe read the entire file and then go back and
    // read the binary
    // data so that we can retrieve the binary format tags????
    // EDIT: Yes, this is what I did
    // WHEN we insert data here we use map.insert so that for duplicate entries,
    // only the first one will be used
    switch (data_type)
    {
    case (RF_FLOAT):

        prop.d_data = MD_MATH.string_to_double(datastring.c_str());
        // printf( "Float Value = %f\n", prop.d_data);
        prop.type = data_type;
        return prop;

        break;
    case (RF_UNSIGNED):
        prop.u_data = MD_MATH.string_to_unsigned(datastring.c_str());
        // printf( "Unsigned Value = %u\n", prop.u_data);
        prop.type = data_type;
        return prop;
        break;
    case (RF_BOOL):
        prop.b_data = (bool)MD_MATH.string_to_int(datastring.c_str());
        // printf( "Bool Value = %i\n", prop.b_data);
        prop.type = data_type;
        return prop;
        break;
    case (RF_STRING):
        prop.s_data = datastring;
        // printf( "String Value = %s\n", prop.s_data.c_str());
        prop.type = data_type;
        return prop;
        break;
    case (RF_INT):
        prop.i_data = MD_MATH.string_to_int(datastring.c_str());
        // printf( "Int Value = %i\n", prop.u_data);
        prop.type = data_type;
        return prop;
        break;
    // Float array can be stored in one of two formats.
    // The first format is a binary file. In this case the filename will be
    // indicated in the RfConfiguration file and surrounded by " ".
    //
    // The second format is a comma separated array in the RfConfiguration File
    // This comman seaparated array must not contain space or tab delimiters,
    // sorry.
    //
    // If binary file, the data will be loaded after the RfConfiguration file has
    // been parsed completely, so that we can look for the binary formatting tag.
    case (RF_FLOAT_ARRAY):
        if (readBinary) // for the binary we just store the filename in the string
                        // field.
        {
            // printf("RF_FLOAT_ARRAY READ BINARY!\n");
            prop.s_data       = datastring;
            prop.deferredLoad = true;
            prop.type         = data_type;
            return prop;
        }
        else // CSV array formatting
        {
            // printf("RF_FLOAT_ARRAY READ CSV\n");
            csv_datastring         = split_csv_string(datastring);
            unsigned long csv_size = csv_datastring.size();
            unsigned long cnt;
            prop.deferredLoad = false;
            // printf("CSV size = %lu\n", csv_size);
            double dataval;
            for (cnt = 0; cnt < csv_size; cnt++)
            {
                dataval = MD_MATH.string_to_double(csv_datastring[cnt].c_str());
                // printf("            dataval = %.15f\n", dataval);
                prop.f_data_array.push_back(dataval);
            }
            prop.type = data_type;
            return prop;
        }
        break;
    default:

        break;
    }
    return prop;
}



// does a tag exists in a particular idcache
bool RfConfig::DoesTagExist(const string &idstring, const string &tag_name)
{
    if (propCacheMap().count(idstring) == 0) // cache doesnt exist, so no...tag certainly doesnt exist
        return (false);

    if (propCacheMap()[idstring].count(tag_name))
        return (true);

    return (false);
}
bool RfConfig::DoesEntryExist(const string &idstring)
{
    if (propCacheMap().count(idstring) == 0) // cache doesnt exist, so no...tag certainly doesnt exist
        return (false);

    return (true);
}

// Dump the property tags for a particular cache
void RfConfig::DumpTags(const string &idstring)
{
    printf("\n\n--------------------------------------------\n");
    printf("Property Tag Dump For Cache ID: %s\n", idstring.c_str());
    printf("--------------------------------------------\n");

    if (propCacheMap().count(idstring) == 0) // cache doesnt exist, not much to do in here
    {
        printf("   ID -> %s  <- Doesn't Exist\n", idstring.c_str());
        printf("--------------------------------------------\n\n");
        return;
    }

    map<string, RfProperty>::iterator tagit;
    RfProperty                        tempProp;
    string                            stringRepresentation;
    for (tagit = propCacheMap()[idstring].begin(); tagit != propCacheMap()[idstring].end(); tagit++)
    {
        string tagstring     = (*tagit).first;
        tempProp             = (*tagit).second;
        stringRepresentation = ConvPropertyToString(tempProp);

        printf("    %i  %s = %s\n", (int)tempProp.type, tagstring.c_str(), stringRepresentation.c_str());
    }

    printf("--------------------------------------------\n\n");
}
// Get a list of property tags for a given idstring cache
vector<string> RfConfig::GetTags(const string &idstring)
{
    vector<string> alltags;

    if (propCacheMap().count(idstring) == 0) // cache doesnt exist, not much to do in here
    {
        alltags.clear();
        return (alltags);
    }

    map<string, RfProperty>::iterator tagit;
    RfProperty                        tempProp;
    string                            stringRepresentation;
    for (tagit = propCacheMap()[idstring].begin(); tagit != propCacheMap()[idstring].end(); tagit++)
    {
        string tagstring = (*tagit).first;
        // tempProp = (*tagit).second;
        // stringRepresentation= ConvPropertyToString(tempProp);
        alltags.push_back(tagstring);
    }
    return (alltags);
}

// Add values to the Cache
// If the tag doesnt exist this will add it to the proptagmap
// and set the type based on the value passed in (unsigned, int, bool, doble,
// etc)
// If the cache doesnt exist with the name "idstring" a new one will be created
// A wrapper on top of this may want to use a basicvar input to keep this easy
// on the user
int RfConfig::SetScalarPropertyValue(const string &idstring, const string &tag_name, const unsigned &value)
{
    if (propCacheMap().count(idstring) == 0) // New entry
        Create(idstring);

    // See if the tag exists in the tag cache
    if (!ExistsPropertyTag(tag_name)) // If not, add it and give it a type based
                                      // on the value passed in, in this case
                                      // unsigned becomes RF_UNSIGNED
        AddPropertyTag(tag_name, RF_UNSIGNED);

    // Tye tag type might not match the value type, so we need to typecast. Find
    // the type
    RfDataType tagtype = GetPropertyTagType(tag_name);
    RfProperty prop;

    prop.type  = tagtype;
    bool addit = false;
    switch (tagtype)
    {
    case RF_NO_TYPE:
        // DO NOTHING
        fprintf(stderr, "RfConfiguration::Warning. Attempting to add value to tag "
                        "with no type. Not inserting value.\n");
        addit = false;
        break;
    case RF_FLOAT:
        printf("Property is float!\n");
        prop.d_data = (double)value;
        addit       = true;
        break;
    case RF_UNSIGNED:
        prop.u_data = (unsigned)value;
        addit       = true;
        break;
    case RF_BOOL:
        prop.b_data = (bool)value;
        addit       = true;
        break;
    case RF_STRING:
        prop.s_data = MD_MATH.unsigned_to_string(value);
        addit       = true;
        break;
    case RF_INT:
        prop.i_data = (int)value;
        addit       = true;
        break;
    case RF_FLOAT_ARRAY:
        // Dont do this
        fprintf(stderr, "RfConfig::Warning: Attempt to write array with a scalar value\n");
        addit = false;
        break;
    default:
        fprintf(stderr, "RfConfig:Error: Unknown data type\n");
        addit = false;
        break;
    }

    if (addit)
    {
        // printf("Adding it:   %u\n", prop.u_data);
        if (DoesTagExist(idstring, tag_name))
            propCacheMap()[idstring][tag_name] = prop;
        else
            propCacheMap()[idstring].insert(pair<string, RfProperty>(tag_name, prop));
        return (0);
    }
    else
        return (PROP_WRITE_ERROR);
}
int RfConfig::SetScalarPropertyValue(const string &idstring, const string &tag_name, const int &value)
{
    if (propCacheMap().count(idstring) == 0) // New entry
        Create(idstring);

    // See if the tag exists in the tag cache
    if (!ExistsPropertyTag(tag_name)) // If not, add it and give it a type based
                                      // on the value passed in, in this case
                                      // unsigned becomes RF_UNSIGNED
        AddPropertyTag(tag_name, RF_INT);

    // Tye tag type might not match the value type, so we need to typecast. Find
    // the type
    RfDataType tagtype = GetPropertyTagType(tag_name);
    RfProperty prop;

    prop.type  = tagtype;
    bool addit = false;
    switch (tagtype)
    {
    case RF_NO_TYPE:
        // DO NOTHING
        fprintf(stderr, "RfConfiguration::Warning. Attempting to add value to tag "
                        "with no type. Not inserting value.\n");
        addit = false;
        break;
    case RF_FLOAT:
        printf("Property is float!\n");
        prop.d_data = (double)value;
        addit       = true;
        break;
    case RF_UNSIGNED:
        prop.u_data = (unsigned)value;
        addit       = true;
        break;
    case RF_BOOL:
        prop.b_data = (bool)value;
        addit       = true;
        break;
    case RF_STRING:
        prop.s_data = MD_MATH.int_to_string(value);
        addit       = true;
        break;
    case RF_INT:
        prop.i_data = (int)value;
        addit       = true;
        break;
    case RF_FLOAT_ARRAY:
        // Dont do this
        fprintf(stderr, "RfConfig::Warning: Attempt to write array with a scalar value\n");
        addit = false;
        break;
    default:
        fprintf(stderr, "RfConfig:Error: Unknown data type\n");
        addit = false;
        break;
    }

    if (addit)
    {
        // printf("Adding it:   %f\n", prop.d_data);
        if (DoesTagExist(idstring, tag_name))
            propCacheMap()[idstring][tag_name] = prop;
        else
            propCacheMap()[idstring].insert(pair<string, RfProperty>(tag_name, prop));
        return (0);
    }
    else
        return (PROP_WRITE_ERROR);
}
int RfConfig::SetScalarPropertyValue(const string &idstring, const string &tag_name, const bool &value)
{
    if (propCacheMap().count(idstring) == 0) // New entry
        Create(idstring);

    // See if the tag exists in the tag cache
    if (!ExistsPropertyTag(tag_name)) // If not, add it and give it a type based
                                      // on the value passed in, in this case
                                      // unsigned becomes RF_UNSIGNED
        AddPropertyTag(tag_name, RF_BOOL);

    // Tye tag type might not match the value type, so we need to typecast. Find
    // the type
    RfDataType tagtype = GetPropertyTagType(tag_name);
    RfProperty prop;

    prop.type  = tagtype;
    bool addit = false;
    switch (tagtype)
    {
    case RF_NO_TYPE:
        // DO NOTHING
        fprintf(stderr, "RfConfiguration::Warning. Attempting to add value to tag "
                        "with no type. Not inserting value.\n");
        addit = false;
        break;
    case RF_FLOAT:
        //  printf("Property is float!\n");
        prop.d_data = (double)value;
        addit       = true;
        break;
    case RF_UNSIGNED:
        prop.u_data = (unsigned)value;
        addit       = true;
        break;
    case RF_BOOL:
        prop.b_data = (bool)value;
        addit       = true;
        break;
    case RF_STRING:

        if (value)
            prop.s_data = "TRUE";
        else
            prop.s_data = "FALSE";
        addit = true;
        break;
    case RF_INT:
        prop.i_data = (int)value;
        addit       = true;
        break;
    case RF_FLOAT_ARRAY:
        // Dont do this
        fprintf(stderr, "RfConfig::Warning: Attempt to write array with a scalar value\n");
        addit = false;
        break;
    default:
        fprintf(stderr, "RfConfig:Error: Unknown data type\n");
        addit = false;
        break;
    }

    if (addit)
    {
        // printf("Adding it:   %f\n", prop.d_data);
        if (DoesTagExist(idstring, tag_name))
            propCacheMap()[idstring][tag_name] = prop;
        else
            propCacheMap()[idstring].insert(pair<string, RfProperty>(tag_name, prop));
        return (0);
    }
    else
        return (PROP_WRITE_ERROR);
}
int RfConfig::SetScalarPropertyValue(const string &idstring, const string &tag_name, const double &value)
{
    if (propCacheMap().count(idstring) == 0) // New entry
        Create(idstring);

    // See if the tag exists in the tag cache
    if (!ExistsPropertyTag(tag_name)) // If not, add it and give it a type based
                                      // on the value passed in, in this case
                                      // unsigned becomes RF_UNSIGNED
        AddPropertyTag(tag_name, RF_FLOAT);

    // Tye tag type might not match the value type, so we need to typecast. Find
    // the type
    RfDataType tagtype = GetPropertyTagType(tag_name);
    RfProperty prop;

    prop.type  = tagtype;
    bool addit = false;
    switch (tagtype)
    {
    case RF_NO_TYPE:
        // DO NOTHING
        fprintf(stderr, "RfConfiguration::Warning. Attempting to add value to tag "
                        "with no type. Not inserting value.\n");
        addit = false;
        break;
    case RF_FLOAT:
        // printf("Property is float!\n");
        prop.d_data = (double)value;
        addit       = true;
        break;
    case RF_UNSIGNED:
        prop.u_data = (unsigned)value;
        addit       = true;
        break;
    case RF_BOOL:
        prop.b_data = (bool)value;
        addit       = true;
        break;
    case RF_STRING:
        prop.s_data = MD_MATH.double_to_string(value);
        addit       = true;
        break;
    case RF_INT:
        prop.i_data = (int)value;
        addit       = true;
        break;
    case RF_FLOAT_ARRAY:
        // Dont do this
        fprintf(stderr, "RfConfig::Warning: Attempt to write array with a scalar value\n");
        addit = false;
        break;
    default:
        fprintf(stderr, "RfConfig:Error: Unknown data type\n");
        addit = false;
        break;
    }

    if (addit)
    {
        //  printf("Adding it:   %f\n", prop.d_data);
        if (DoesTagExist(idstring, tag_name))
            propCacheMap()[idstring][tag_name] = prop;
        else
            propCacheMap()[idstring].insert(pair<string, RfProperty>(tag_name, prop));
        return (0);
    }
    else
        return (PROP_WRITE_ERROR);
}

int RfConfig::SetDblPtrPropertyValue(const string &idstring, const string &tag_name, const double *data,
                                     unsigned long nelm)
{
    if (propCacheMap().count(idstring) == 0) // New entry
        Create(idstring);

    // See if the tag exists in the tag cache
    if (!ExistsPropertyTag(tag_name)) // If not, add it and give it a type based
                                      // on the value passed in, in this case
                                      // unsigned becomes RF_UNSIGNED
        AddPropertyTag(tag_name, RF_FLOAT_ARRAY);

    // Tye tag type might not match the value type, so we need to typecast. Find
    // the type
    RfDataType tagtype = GetPropertyTagType(tag_name);

    if (tagtype != RF_FLOAT_ARRAY)
    {
        fprintf(stderr, "RfConfig::ERROR::Attempt to write float array to "
                        "non-floatarray type\n");
        return (PROP_WRITE_ERROR);
    }
    RfProperty prop;
    prop.type = tagtype;
    prop.f_data_array.clear();
    unsigned long i;
    for (i = 0; i < nelm; i++) // going to copy all of the data into the cache
    {
        prop.f_data_array.push_back(data[i]);
    }

    // Propose using the tag name as the file name....
    prop.s_data       = tag_name + ".bin";
    prop.deferredLoad = true; // In this case, this means write it to a separate binary file

    if (DoesTagExist(idstring, tag_name))
        propCacheMap()[idstring][tag_name] = prop;
    else
        propCacheMap()[idstring].insert(pair<string, RfProperty>(tag_name, prop));

    return (0);
}

int RfConfig::GetScalarPropertyValue(const string &idstring, const string &tag_name, unsigned &value)
{
    if (propCacheMap().count(idstring))
    {
        //  printf("ide exists\n");
        int retval = PROP_READ_ERROR;
        if (propCacheMap()[idstring].count(tag_name))
        {
            //  printf("tag exigts %s\n", tag_name.c_str());
            retval                = 0;
            RfProperty *temp_prop = &propCacheMap()[idstring][tag_name];
            RfDataType  type      = temp_prop->type;
            switch (type)
            {
            case RF_NO_TYPE:
                value = 0;
                break;
            case RF_FLOAT:
                value = (unsigned)temp_prop->d_data;
                break;
            case RF_UNSIGNED:
                value = (unsigned)temp_prop->u_data;
                break;
            case RF_BOOL:
                value = (unsigned)temp_prop->b_data;
                break;
            case RF_STRING:
                value = (unsigned)MD_MATH.string_to_unsigned(temp_prop->s_data.c_str());
                break;
            case RF_INT:
                value = (unsigned)temp_prop->i_data;
                break;
            case RF_FLOAT_ARRAY:
                value = 0;
                fprintf(stderr, "RfConfig::Error:: Attempt to read array with "
                                "GetScalarPropertyValue()\n");
                retval = PROP_READ_ERROR;
                break;
            default:
                value = 0;
                break;
            }
        }

        return (retval);
    }
    else
    {
        value = 0;
        return (PROP_READ_ERROR);
    }
}
int RfConfig::GetScalarPropertyValue(const string &idstring, const string &tag_name, int &value)
{

    if (propCacheMap().count(idstring))
    {
        int retval = PROP_READ_ERROR;
        if (propCacheMap()[idstring].count(tag_name))
        {
            retval                = 0;
            RfProperty *temp_prop = &propCacheMap()[idstring][tag_name];
            RfDataType  type      = temp_prop->type;
            switch (type)
            {
            case RF_NO_TYPE:
                value = 0;
                break;
            case RF_FLOAT:
                value = (int)temp_prop->d_data;
                break;
            case RF_UNSIGNED:
                value = (int)temp_prop->u_data;
                break;
            case RF_BOOL:
                value = (int)temp_prop->b_data;
                break;
            case RF_STRING:
                value = (int)MD_MATH.string_to_int(temp_prop->s_data.c_str());
                break;
            case RF_INT:
                value = (int)temp_prop->i_data;
                break;
            case RF_FLOAT_ARRAY:
                value = 0;
                fprintf(stderr, "RfConfig::Error:: Attempt to read array with "
                                "GetScalarPropertyValue()\n");
                retval = PROP_READ_ERROR;
                break;
            default:
                value = 0;
                break;
            }
        }
        return (retval);
    }
    else
    {
        value = 0;
        return (PROP_READ_ERROR);
    }
}
int RfConfig::GetScalarPropertyValue(const string &idstring, const string &tag_name, bool &value)
{

    if (propCacheMap().count(idstring))
    {
        int retval = PROP_READ_ERROR;
        if (propCacheMap()[idstring].count(tag_name))
        {
            retval                = 0;
            RfProperty *temp_prop = &propCacheMap()[idstring][tag_name];
            RfDataType  type      = temp_prop->type;
            switch (type)
            {
            case RF_NO_TYPE:
                value = 0;
                break;
            case RF_FLOAT:
                value = (bool)temp_prop->d_data;
                break;
            case RF_UNSIGNED:
                value = (bool)temp_prop->u_data;
                break;
            case RF_BOOL:
                value = (bool)temp_prop->b_data;
                break;
            case RF_STRING:
                value = (bool)MD_MATH.string_to_unsigned(temp_prop->s_data.c_str());
                break;
            case RF_INT:
                value = (bool)temp_prop->i_data;
                break;
            case RF_FLOAT_ARRAY:
                value = 0;
                fprintf(stderr, "RfConfig::Error:: Attempt to read array with "
                                "GetScalarPropertyValue()\n");
                retval = PROP_READ_ERROR;
                break;
            default:
                value = 0;
                break;
            }
        }
        return (retval);
    }
    else
    {
        value = 0;
        return (PROP_READ_ERROR);
    }
}
int RfConfig::GetScalarPropertyValue(const string &idstring, const string &tag_name, double &value)
{

    if (propCacheMap().count(idstring))
    {
        int retval = PROP_READ_ERROR;
        if (propCacheMap()[idstring].count(tag_name))
        {
            retval                = 0;
            RfProperty *temp_prop = &propCacheMap()[idstring][tag_name];
            RfDataType  type      = temp_prop->type;
            switch (type)
            {
            case RF_NO_TYPE:
                value = 0;
                break;
            case RF_FLOAT:
                value = (double)temp_prop->d_data;
                break;
            case RF_UNSIGNED:
                value = (double)temp_prop->u_data;
                break;
            case RF_BOOL:
                value = (double)temp_prop->b_data;
                break;
            case RF_STRING:
                value = (double)MD_MATH.string_to_double(temp_prop->s_data.c_str());
                break;
            case RF_INT:
                value = (double)temp_prop->i_data;
                break;
            case RF_FLOAT_ARRAY:
                value = 0;
                fprintf(stderr, "RfConfig::Error:: Attempt to read array with "
                                "GetScalarPropertyValue()\n");
                retval = PROP_READ_ERROR;
                break;
            default:
                value = 0;
                break;
            }
        }
        return (retval);
    }
    else
    {
        value = 0;
        return (PROP_READ_ERROR);
    }
}
int RfConfig::GetScalarPropertyValue(const string &idstring, const string &tag_name, string &value)
{

    if (propCacheMap().count(idstring))
    {
        int retval = 0;
        if (propCacheMap()[idstring].count(tag_name))
        {
            value = ConvPropertyToString(propCacheMap()[idstring][tag_name]);
        }
        return (retval);
    }
    else
    {
        value = "";
        return (PROP_READ_ERROR);
    }
}
int RfConfig::GetStringPropertyValue(const string &idstring, const string &tag_name, string &value)
{

    if (propCacheMap().count(idstring))
    {
        int retval = 0;
        if (propCacheMap()[idstring].count(tag_name))
        {
            RfProperty *temp_prop = &propCacheMap()[idstring][tag_name];
            RfDataType  type      = temp_prop->type;
            if (type == RF_STRING)
            {
                value = temp_prop->s_data.c_str();
                return (retval);
            }
            else
            {

                fprintf(stderr, "RfConfig::ERROR:: Attempt to read string from "
                                "non-string property\n");
                value = "";
                return (PROP_READ_ERROR);
            }
        }
        fprintf(stderr, "RfConfig::ERROR:: Tag not found\n");
        return (PROP_READ_ERROR);
    }
    else
    {
        value = "";
        return (PROP_READ_ERROR);
    }
}
int RfConfig::GetPropertyType(const string &idstring, const string &tag_name, RfDataType &type)
{

    if (propCacheMap().count(idstring))
    {
        int retval = 0;
        if (propCacheMap()[idstring].count(tag_name))
        {
            RfProperty *temp_prop = &propCacheMap()[idstring][tag_name];
            type                  = temp_prop->type;
            return (0);
        }
        fprintf(stderr, "RfConfig::ERROR:: Tag not found %s\n", tag_name.c_str());
        return (PROP_READ_ERROR);
    }
    else
    {
        fprintf(stderr, "RfConfig::ERROR:: IDstring not found %s\n", idstring.c_str());
        return (PROP_READ_ERROR);
    }
}
int RfConfig::GetDblVectorPropertyValue(const string &idstring, const string &tag_name, std::vector<double> &data)
{
    if (propCacheMap().count(idstring))
    {
        int retval = 0;
        if (propCacheMap()[idstring].count(tag_name))
        {
            RfProperty *temp_prop = &propCacheMap()[idstring][tag_name];
            RfDataType  type      = temp_prop->type;
            if (type == RF_FLOAT_ARRAY)
            {
                if (temp_prop->f_data_array.size() > 0)
                {

                    data = temp_prop->f_data_array;
                }
                else
                {
                    // printf("ELSE!\n");
                }
                return (0);
            }
            else
            {
                fprintf(stderr, "RfConfig::WrongTpe\n");
                return (PROP_READ_ERROR);
            }
        }
        fprintf(stderr, "RfConfig::ERROR:: Tag not found %s\n", tag_name.c_str());
        // data = NULL;
        // nelm = 0;
        return (PROP_READ_ERROR);
    }
    else
    {
        fprintf(stderr, "RfConfig::ERROR:: IDstring not found %s\n", idstring.c_str());
        //  data = NULL;
        // nelm = 0;
        return (PROP_READ_ERROR);
    }
}

string ConvPropertyToString(const RfProperty &prop)
{
    string returnstring;

    RfDataType type = prop.type;
    switch (type)
    {
    case RF_NO_TYPE:

        break;
    case RF_FLOAT:
        returnstring = MD_MATH.double_to_string(prop.d_data);
        break;
    case RF_UNSIGNED:
        returnstring = MD_MATH.unsigned_to_string(prop.u_data);
        break;
    case RF_BOOL:
        if (prop.b_data)
            returnstring = "TRUE";
        else
            returnstring = "FALSE";
        break;
    case RF_STRING:
        returnstring = prop.s_data;
        break;
    case RF_INT:
        returnstring = MD_MATH.int_to_string(prop.i_data);
        break;
    case RF_FLOAT_ARRAY:
        if (prop.f_data_array.size() > 0)
        {
            returnstring = "[0]->";
            returnstring += MD_MATH.double_to_string(prop.f_data_array[0]);
            returnstring += " ... [" + MD_MATH.unsigned_to_string(prop.f_data_array.size() - 1) + "]->";
            returnstring += MD_MATH.double_to_string(prop.f_data_array[prop.f_data_array.size() - 1]);
            if (prop.deferredLoad)
                returnstring += "   /  " + prop.s_data;
        }
        else
            returnstring = "array empty";
        break;
    default:

        break;
    }
    return (returnstring);
}

    }; // namespace APPS
};     // namespace UTL         
