#include "ServerSettings.h"
#include "ini.h"
#include "cosmlib/file/FileUtil.h" // in cosmlib
#include <dirent.h>
#include <iostream>
#include <sstream>
#include <fstream>

using namespace LTXC;
using namespace std;


ServerSettings::ServerSettings()
{
    string exepath = Cosmos::FileUtil::getAbsoluteExePath(); // path to utllauncher: unison_tools/arch/bin/utllauncher
    exepath = exepath.substr(0, exepath.rfind("/"));         // now it's unison_tools/arch/bin/
    string internalServerConfigPath = exepath + "/../../common/pe_server/"; // unison_tools/common/pe_server/
    string userServerConfigPath = "/opt/ltx/site/pe_server_config.ini";

    // read the internal config files
    DIR *dp = opendir(internalServerConfigPath.c_str());
    if (dp)
    {    
        dirent *entry;
        while ((entry = readdir(dp)) != 0)
        {
            string filename = entry->d_name ? entry->d_name : "";
            if (filename.size() > 4 && filename.substr(filename.size()-4) == ".ini")
                *this += ServerSettings(internalServerConfigPath + filename);
        }
        closedir(dp);

        // Now read the user settings, which can override the defaults
        *this += ServerSettings(userServerConfigPath);
    }
    // allow override files for internal testing
    const char* additionalConfigFiles = getenv ("PE_SERVER_CONFIG");
    if (additionalConfigFiles)
    {
        string fileString = additionalConfigFiles;
        while (!fileString.empty())
        {
            size_t pos = fileString.find_first_of(":");
            *this += ServerSettings(fileString.substr(0, pos));
            if (pos != string::npos)
                fileString = fileString.substr(pos+1);
            else
                fileString.clear();
        }
    }
}


ServerSettings::ServerSettings(const string& filePath) 
{
    parse(filePath);
}


ServerSettings::~ServerSettings()
{
}


//-----------------------------------------------------------------------------
//
// Gets value of a setting named by key.
// Returns an empty string if the entry does not exist.
//
//-----------------------------------------------------------------------------

string ServerSettings::get(const std::string &key) const
{
    // Lookup in the settings map

    auto iter = keyToValueMap.find(key);
    if (iter != keyToValueMap.end())
        return iter->second;

    // Oh dear

    return "";
}

// Add a value to the settings. Overrides the existing value if it was
// already present.
void ServerSettings::set(const string &key, const std::string &value) 
{
    keyToValueMap[key] = value;
}


void ServerSettings::parse(const string& filePath) 
{
    INI_RET error = INI_RET_OK;
    try
    {
        INI_FILE configIni(filePath.c_str(), INI_READ_ONLY);
        if (configIni.Error() == INI_RET_OK) 
        {
            configIni.Delimiters("=,");

            do
            {
                if (error == INI_RET_NOVARIABLE)
                    configIni.Seek(NULL, NULL, INI_NEXT);
                else
                    configIni.Seek(NULL, NULL); //	next entry

                error = configIni.Error();
                char *section = configIni.ReadSection();
                char *variable = configIni.ReadVariable();
                if (error == INI_RET_OK)
                {
                    if (variable && *variable != '\0')
                    {
                        ostringstream key;
                        if (section && *section != '\0')
                            key << section << ".";
                        key << variable;

                        if (keyToValueMap.find(key.str()) != keyToValueMap.end())
                            keyToValueMap[key.str()] += ";";

                        while (1)
                        {
                            char *instrStr = configIni.ReadString();
                            if (instrStr && *instrStr!= '\0' && configIni.Error() == INI_RET_OK)
                            {
                                keyToValueMap[key.str()] += instrStr;
                                instrStr = configIni.ReadString();                            
                            }
                            else
                                break;
                        }
                    }
                }
            }
            while (error != INI_RET_NOSECTION);

            configIni.Close();
        }
    }
    catch (runtime_error& e)
    {
        cerr << "Error " << e.what() << " reading server config file: " << filePath << endl;
    }
}

// Merge another settings object into this one. Duplicate settings
// found in the other object with ovveride settings in this object.
ServerSettings &ServerSettings::operator+=(const ServerSettings &rhs) 
{
    for (auto rhsSetting: rhs.keyToValueMap)
    {
        // search for this setting in the existing settings list
        auto insertLocation = keyToValueMap.lower_bound(rhsSetting.first);

        if (insertLocation != keyToValueMap.end() && rhsSetting.first == insertLocation->first)
            insertLocation->second = rhsSetting.second; // we already have this one, overwrite
        else
            keyToValueMap.insert (insertLocation, rhsSetting); // we don't have this one, insert
    }
    return (*this);
}


const ServerSettings &ServerSettings::instance()
{
    static ServerSettings *serverSettings = new ServerSettings;

    return *serverSettings;
}

