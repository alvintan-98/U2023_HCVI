//--------------------------------------------------------------------------------------
#include "rfAutoCal_Info.h" // First include to assure can compile standalone
#include <stdio.h>
#include <sys/stat.h>

using RFS::AutoCal_Info;

//----------------------------------------------------------------------------------------
// LB_Info methods
//----------------------------------------------------------------------------------------
AutoCal_Info::AutoCal_Info():
    _updated(false)
{ 
}

AutoCal_Info::~AutoCal_Info()
{ 
}

bool AutoCal_Info::Open(const std::string& path) 
{ 
    _path = path; 
    _updated = false;
    return Read();
}

bool AutoCal_Info::Close() 
{
    if (_updated && Write()) {
        _updated = false;
        return true;
    }
    return false;
}

bool AutoCal_Info::Backup()
{
    std::string backup = _path + "LB_INFO_BAK.txt";
    std::string temp = _path + "LB_INFO_TEMP.txt";
    std::string info = _path + "LB_INFO.txt";
    rename(backup.c_str(), temp.c_str());
    if (!rename(info.c_str(), backup.c_str())) {
        remove(temp.c_str());
        std::cout << "RF Calibration Fixture: LB_INFO.txt file succesfully backed up." << std::endl;
        return true;
    }
    std::cout << "RF Calibration Fixture: ERROR: Unable to backup LB_INFO.txt file." << std::endl;
    return false;
}

const std::string& AutoCal_Info::Get(const std::string& key)
{
    auto i(_keys.find(key));
    if (i == _keys.end()) { 
        std::cout << "RF Calibration Fixture: No key " << std::string(key) << " found." << std::endl;
        static std::string null_str("");
        return null_str;
    }
    return _lines.at(i->second).second;
}

bool AutoCal_Info::Set(const std::string& key, const std::string& value)
{
    auto i(_keys.find(key));
    if (i == _keys.end()) { 
        std::cout << "RF Calibration Fixture: No key " << std::string(key) << " found." << std::endl;
        return false;
    }
    _lines.at(i->second).second = std::string(value);
    _updated = true;
    return true;
}

bool AutoCal_Info::Read()
{
    std::string lb_info = _path + std::string("LB_INFO.txt");
    FILE* fs = fopen(lb_info.c_str(), "r");
    if (fs) {
        bool expecting_data = false;
        char key[100] = {""};
        char data[100] = {""};
        while (!feof(fs)) {
            char line[1000];
            if (fgets(line,999, fs)) {
                // remove line feed at end of line
                int len = strlen(line);
                if (len && line[len-1] == '\n')
                    line[len-1] = 0;
                // expecting a key
                char* p_data = NULL;
                if (!expecting_data) {
                    // looking for data
                    p_data = strchr(line,':');
                    if (p_data) {
                        // copy key
                        *p_data = 0;
                        strcpy(key, line);
                        p_data++;
                        // remove spaces from beginning
                        while (p_data && (*p_data == ' ' || *p_data == '\t' || *p_data == '\r'))
                            p_data++;
                        // if key only
                        if (strlen(p_data) == 0) {
                            // There is no data without a key for the key below
                            if (strcmp(key, "Switch actuation Count"))
                                expecting_data = true;
                            *data = 0;
                        }  
                        else
                            strcpy(data, p_data);

                        // For lines where the data follows on the next line, we will add an
                        // item to _lines only with the key. Then when the next line comes, we
                        // will add an item only with the data.
                        _lines.push_back(std::make_pair(std::string(key),std::string(data)));
                    }
                    else {
                        std::cout << "LB Fixture: Invalid data format in " << lb_info.c_str() << "." << strlen(data);
                        continue;
                    }  
                }
                else { // expecting just data
                    strcpy(data, line);
                    // This is just a data line - the key was captured in the previous line.
                    _lines.push_back(std::make_pair(std::string(""),std::string(data)));
                    expecting_data = false;
                }
                // For lines where the data follows on the line after the key, we override 
                // the map to point to that line with the value.
                _keys[std::string(key)] = _lines.size()-1;
            }
        }
        fclose(fs);
    }
    else {
        std::cout << "RF Calibration Fixture: ERROR: Unable to open file " << lb_info.c_str() << "." << std::endl;
        return false;
    }
    std::cout << "RF Calibration Fixture: LB_INFO.txt file succesfully processed." << std::endl;

    // Update the insertion timestamp and count
    // Use the sensor dev creation time to detect insertion. Note that on DMDx
    // this would mean power up, but since the autocal stays powered once 
    // powered, this should be accurate enough.
    // If the sensor is not detected (e.g. some cardinal loadboards), do not update this. 
    struct stat stat_buf;
    if (stat("/dev/nrpz0", &stat_buf) == 0) {
        // A power sensor was detected; get the device creation time.
        char char_buff[32];
        if (ctime_r(&(stat_buf.st_ctime), char_buff)) {
            // Clear the new line character
            char_buff[strlen(char_buff)-1] = 0;
            
            // Get the time from the info file and compare both.
            const char* insertion_time_key = "Last Insertion Timestamp";
            std::string time_in_file(Get(insertion_time_key));
            if (strncmp(time_in_file.c_str(), char_buff, strlen(char_buff))) {
                // Update the insertion time
                Set(insertion_time_key, char_buff);
                
                // Update the insertion count
                const char* insertion_count_key = "Insertion Count";
                std::string count_str = Get(insertion_count_key);
                sprintf(char_buff, "%ld", atol(count_str.c_str()) + 1);
                Set(insertion_count_key, char_buff);
            }
        }  
    }
    return true;
}

bool AutoCal_Info::Write()
{
    if (Backup()) {
        std::string lb_info = _path + std::string("LB_INFO.txt");
        FILE* fs = fopen(lb_info.c_str(), "a+");
        if (fs) {
            for (int i = 0 ; i < _lines.size() ; i++) {
                if (_lines[i].first.size())
                    fprintf(fs, "%s: %s\n", _lines[i].first.c_str(), _lines[i].second.c_str());
                else
                    fprintf(fs, "%s\n", _lines[i].second.c_str());
            }
            fclose(fs);
            // Using sync instead of fsync so that we can sync up also the backup file update.
            system("sync");
            std::cout << "RF Calibration Fixture: LB_INFO.txt file succesfully updated." << std::endl;
        }
        else {
            std::cout << "RF Calibration Fixture: Unable to open file " << lb_info.c_str() << "." << std::endl;
            return false;
        }
    }
    return true;
}

void AutoCal_Info::Dump()
{
    for (int i = 0 ; i < _lines.size() ; i++) {
        if (_lines[i].first.size())
            printf("%s: %s\n", _lines[i].first.c_str(), _lines[i].second.c_str());
        else
            printf("%s\n", _lines[i].second.c_str());
    }
}

