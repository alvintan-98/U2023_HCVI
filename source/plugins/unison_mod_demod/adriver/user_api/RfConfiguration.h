///////////////////////////////////////////////////////////////////
// Name:          RfConfiguration.h
// Purpose:       RF Configuration Property Manager
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Dec 6, 2011   Created
///////////////////////////////////////////////////////////////////
#pragma once

#include "SetupFile.h"
#include "Unison.h"
#include <map>
#include <string>
#include <vector>
#include <utility>

namespace UTL {
    namespace APPS {

        #define STS_OK 0
        #define INVALID_FILE -1
        #define CONFIG_FILE_NAME "RfConfiguration"
        #define PROP_READ_ERROR -2
        #define PROP_WRITE_ERROR -3
        
        static const int endianchecker = 1;
        #define is_bigendian() ((*(char *)&endianchecker) == 0)
        
        using namespace std;
        
        enum RF_DATA_TYPE
        {
            RF_NO_TYPE = 0,
            RF_FLOAT,
            RF_UNSIGNED,
            RF_BOOL,
            RF_STRING,
            RF_INT,
            RF_FLOAT_ARRAY
        };
        typedef RF_DATA_TYPE RfDataType;
        
        class RfProperty
        {
          public:
            RfProperty();
            ~RfProperty();
        
            RfDataType  type;
            double      d_data;
            bool        b_data;
            unsigned    u_data;
            int         i_data;
            std::string s_data;
        
            bool deferredLoad; // If the data is in a binary file, read it later
            // void *v_data_ptr; //What was I planning to do with this???
            vector<double> f_data_array; // Store all float arrays as a double
        };

        class PropertyTagMap
        {
          public:
            map<string, RfDataType> &propTagMap() { return m_tags; }
            // There is a list of "valid" tags that the parser looks for
            // If there is a custom tag you need to add, or if you want to
            // discard the existing tags and create your own..use these two functions
            // Note that if you ClearPropertyTags you basically break the entire engine for anyone
            // else that wants to use it. Maybe I should restrict this...
            void AddPropertyTag(string tag, RfDataType type);
            bool ExistsPropertyTag(string tag); // If the tag exists, returns tru, false otherwise
            RfDataType GetPropertyTagType(string tag);
            void RemovePropertyTag(string tag); // Remove a specific tag from the map
            void ClearPropertyTags() { propTagMap().clear(); }

            void LoadDefaultPropTags();

          private:
            map<string, RfDataType> m_tags;
            bool DefaultPropTagsLoaded = false;
        };

        class ConfigProperties
        {
          public:
            using iterator = std::map<string, RfProperty>::iterator;
            using const_iterator = std::map<string, RfProperty>::const_iterator;

            iterator begin() { return m_settingsMap.begin(); }
            iterator end() { return m_settingsMap.end(); }

            const_iterator begin() const { return m_settingsMap.begin(); }
            const_iterator end() const { return m_settingsMap.end(); }

            std::size_t size() const { return m_settingsMap.size(); }

            void Print() const { std::cout << "config Size = " << m_settingsMap.size() << std::endl;}

            bool DoesTagExist(const string &tag) const;

            void AddProperty(const string &tag, const RfProperty &prop);

            template <typename Value>
            int GetScalarPropertyValue(const string &tag_name, Value &value) const;

            int GetVectorPropertyValue(const string &tag_name, std::vector<double> &value) const;

          private:
            std::map<string, RfProperty> m_settingsMap;
        };

        // Split up a line based on tab/space delimiting
        // Also remove comments. Comments are "//". Returns a vector of string
        // tokens.
        vector<string> split_string(const std::string &st);
        // Split up a csv string. Must not have any whitespace.
        vector<string> split_csv_string(const std::string &st);

        RfProperty ConvStringToProperty(const RfDataType &data_type, const string &config_id_string,
                                        const string &tagstring, const string &datastring);
        string ConvPropertyToString(const RfProperty &prop);

        void RemoveSpecialChars(string &datastring);

        // takes a flat data structure and returns a 2 level hierarchy
        // separated by the categoryMarker
        // data coming before the first category marker is ignored
        std::vector<std::vector<std::pair<string, string>>> CreateHierarchy(const std::vector<std::pair<string, string>> &flatData, const string &categoryMarker);


        template <>
        int ConfigProperties::GetScalarPropertyValue(const string &tag_name, std::string &value) const;

        template <typename Value>
        int ConfigProperties::GetScalarPropertyValue(const string &tag_name, Value &value) const
        {
            int retval = PROP_READ_ERROR;
            if (m_settingsMap.count(tag_name))
            {
              retval = 0;
              RfProperty const *temp_prop = &m_settingsMap.at(tag_name);
              RfDataType type = temp_prop->type;
              switch (type)
              {
              case RF_NO_TYPE:
                value = 0;
                break;
              case RF_FLOAT:
                value = static_cast<Value>(temp_prop->d_data);
                break;
              case RF_UNSIGNED:
                value = static_cast<Value>(temp_prop->u_data);
                break;
              case RF_BOOL:
                value = static_cast<Value>(temp_prop->b_data);
                break;
              case RF_INT:
                value = static_cast<Value>(temp_prop->i_data);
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
        };

        class RfPluginConfig
        {
          public:
            PropertyTagMap m_tagMap;
            std::map<string, std::vector<ConfigProperties>> m_rowProperties;
            std::map<string, ConfigProperties> m_generalProperties;

            void AddPropertyTag(string tag, RfDataType type) { m_tagMap.AddPropertyTag(tag, type); }

            IntS Load(StringS idstring, StringS filepathname);

            int GetNumPluginRows(const string &idstring)
            {
              if (m_rowProperties.count(idstring))
              {
                return m_rowProperties[idstring].size();
              }
              return 0;
            };

            ConfigProperties GetGenericConfig(const string &idstring);

            ConfigProperties GetPluginConfig(const string &idstring, const unsigned pluginRow);

          private:
            int LoadDeferredData(ConfigProperties &properties, SetupFile &rf_file);

        };


        class RfConfig
        {
          public:
            RfConfig();
        
            ~RfConfig();
        
            // static RfConfig &GetInstance();
        
            // static map<string, RfDataType> &propTagMap()
            // {
            //     static map<string, RfDataType> ptm;
            //     return (ptm);
            // };
            static map<string, map<string, RfProperty>> &propCacheMap()
            {
                static map<string, map<string, RfProperty>> pcm;
                return (pcm);
            };

            static PropertyTagMap &getTagMap() {
              static PropertyTagMap tags;
              return tags;
            }
        
            // These Members deal with creating a RfConfig From code
            static void Create(const string &idstring); // Create and initialize an RF config entry. if the entry already
                                                        // exists, delete it first
            static IntS Load(StringS idstring, StringS filepathname); // Load up an rf config from a file
            static void DeleteConfig(StringS idstring);               // delete the entire rf config entry
            static bool DoesEntryExist(const string &idstring);
            static bool DoesTagExist(const string &idstring, const string &tag_name);
            static void DumpTags(const string &idstring);
            static vector<string> GetTags(const string &idstring);
        
            // Add values to the Cache
            // If the tag doesnt exist this will add it to the proptagmap
            // and set the type based on the value passed in (unsigned, int, bool, doble, etc)
            // If the cache doesnt exist with the name "idstring" a new one will be created
            static int SetScalarPropertyValue(const string &idstring, const string &tag_name, const unsigned &value);
            static int SetScalarPropertyValue(const string &idstring, const string &tag_name, const int &value);
            static int SetScalarPropertyValue(const string &idstring, const string &tag_name, const bool &value);
            static int SetScalarPropertyValue(const string &idstring, const string &tag_name, const double &value);
        
            static int SetDblPtrPropertyValue(const string &idstring, const string &tag_name, const double *data,
                                              unsigned long nelm);
            // TODO: ADD SetDoubleArrayPropertyValue!!!!!!!!!!!!!!!!!!! and the string version
            // TODO: Save to Zip
        
            // Given an id string and property tag string, scalar value is returned unsigned
            static int GetScalarPropertyValue(const string &idstring, const string &tag_name, unsigned &value);
            static int GetScalarPropertyValue(const string &idstring, const string &tag_name, int &value);
            static int GetScalarPropertyValue(const string &idstring, const string &tag_name, bool &value);
            static int GetScalarPropertyValue(const string &idstring, const string &tag_name, double &value);
            static int GetScalarPropertyValue(const string &idstring, const string &tag_name,
                                              string &value); // Get back a string representation of the value
        
            static int GetStringPropertyValue(const string &idstring, const string &tag_name, string &value);
            static int GetDblPtrPropertyValue(const string &idstring, const string &tag_name, double *data, unsigned long nelm);
            static int GetDblVectorPropertyValue(const string &idstring, const string &tag_name, std::vector<double> &data);
        
            // Get the data type for a given id string and property tag. Is this really Needed??
            static int GetPropertyType(const string &idstring, const string &tag_name, RfDataType &type);
        
            // There is a list of "valid" tags that the parser looks for
            // If there is a custom tag you need to add, or if you want to
            // discard the existing tags and create your own..use these two functions
            // Note that if you ClearPropertyTags you basically break the entire engine for anyone
            // else that wants to use it. Maybe I should restrict this...
            static void       AddPropertyTag(string tag, RfDataType type);
            static bool       ExistsPropertyTag(string tag); // If the tag exists, returns tru, false otherwise
            static RfDataType GetPropertyTagType(string tag);
            static void RemovePropertyTag(string tag); // Remove a specific tag from the map
            static void ClearPropertyTags();
        
          private:
            RfConfig(RfConfig const &cop);
            RfConfig &operator=(RfConfig const &cop);
        
            // static RfConfig instance;
        
            // Stores all of the properties
            // static map<string, vector<RfProperty> > PropertyCache;
            // static map<string, map<string, RfProperty> > PropertyCache;
        
            
        
            // static void LoadDefaultPropTags();
            // static bool DefaultPropTagsLoaded;
        


            
        
            // This stores all the possible tags and their types
            // static map <string, RfDataType> PropTagToTypeMap;
        };
        extern RfConfig RF_CONFIG;

    }; // namespace APPS
};     // namespace UTL
