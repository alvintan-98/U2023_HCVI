//-------------------------------------------------------------------------------------------------
// rf32AutoCalFactors.cpp
//-------------------------------------------------------------------------------------------------
// 2018-05-03 jfulco
//-------------------------------------------------------------------------------------------------
#include "rfAutoCal_Factors.h" // First include to assure can compile standalone.

using RFS::AutoCal_Factors;

//-------------------------------------------------------------------------------------------------
namespace  // local private NAMESPACE
{
    struct ZDATA
    {
        double frequency;
        CComplex sparam[4];
    };

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // CONSTANTS
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // mode based                                              OPEN        SHORT       50OHM       75OHM       THRU      THRU 10DB METER     NOISE     SOURCE
    const int PORTS_PER_FILE[]                 = { 1,          4,          4,          4,          4,          1,        1,        1,        1,        1,       1         };
    const int FACTORS_PER_MODE[]               = { 4,          1,          1,          1,          1,          4,        4,        4,        4,        4,       4         };
    const std::vector<std::string> FILE_PREFIX = { "NoiseS11", "RFSTD_A_", "RFSTD_B_", "RFSTD_C_", "RFSTD_D_", "RFMSP_", "RFMSA_", "RFSRC_", "RFNS_", "RFSYN_", "RFSYN_A" };
    //const bool TWO_PORT[]                      = { false,      false,      false,      false,      false,      true,     true,     true,     true,     true,    true      };
    
    const int sizeof_PORTS_PER_FILE   = sizeof(PORTS_PER_FILE) / sizeof(PORTS_PER_FILE[0]);
    const int sizeof_FACTORS_PER_MODE = sizeof(FACTORS_PER_MODE) / sizeof(FACTORS_PER_MODE[0]);
    const int sizeof_FILE_PREFIX      = FILE_PREFIX.size();
    //const int sizeof_TWO_PORT         = sizeof(TWO_PORT) / sizeof(TWO_PORT[0]);

    // port number(0 based)        0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31
    const int METER_PER_PORT[] = { 1, 1, 2, 2, 1, 1, 2, 2, 1, 1, 2, 2, 1, 1, 2, 2, 1, 1, 2, 2, 1, 1, 2, 2, 1, 1, 2, 2, 1, 1, 2, 2 };
};

//-------------------------------------------------------------------------------------------------
AutoCal_Factors::AutoCal_Factors()
{
}

AutoCal_Factors::~AutoCal_Factors()
{
}
      
//-------------------------------------------------------------------------------------------------
bool AutoCal_Factors::Init(const std::string &path, const std::vector<UTL::RF_AUTOCAL_CONNECT_MODE>& modes, 
                           const std::vector< std::pair<int,int> >& pairs, int firstPort, int ports)
{
    // for every mode in the vector 'modes' (RF_AUTOCAL_CONNECT_MODE)
    for (int i_mode = 0 ; i_mode < modes.size() ; ++i_mode) {
        // grab mode
        UTL::RF_AUTOCAL_CONNECT_MODE mode = modes[i_mode];

        if ((mode < 0) || (mode >= sizeof_FILE_PREFIX)) {
            std::cout << "LB: Invalid mode " << mode << " for FILE_PREFIX detected." << std::endl;
            continue;
        }
        // define file name prefix
        std::string dir = path + FILE_PREFIX[mode];

        // build list of # of files to read
        int num_pairs = pairs.size();
        int ports_to_read[] = { 1, ports, ports, ports, ports, num_pairs, num_pairs, ports, ports, ports, 2 };
        int ports_to_read_size = sizeof(ports_to_read) / sizeof(ports_to_read[0]);
        if ((mode < 0) || (mode >= ports_to_read_size)) {
            std::cout << "LB: Invalid mode " << mode << " for PORTS_TO_READ detected." << std::endl;
            continue;
        }
        if ((mode < 0) || (mode >= sizeof_PORTS_PER_FILE)) {
            std::cout << "LB: Invalid mode " << mode << " for PORTS_PER_FILE detected." << std::endl;
            continue;
        }

        // for each file
        for (int i_file = 0 ; i_file < ports_to_read[mode] ; i_file += PORTS_PER_FILE[mode]) {
            // define complete file name (based on mode, port number and number of ports per file)
            std::string path(dir);
            if (mode == UTL::RF_AUTOCAL_THRU || mode == UTL::RF_AUTOCAL_THRU_10DB)
                path += std::to_string((long long)(pairs[i_file].first)) + std::to_string((long long)(pairs[i_file].second));
            else if (mode == UTL::RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR) //RFSYN_A1 and _A2
                path += std::to_string((long long)(i_file + 1));
            else if (mode != UTL::RF_AUTOCAL_DISCONNECTED) {
                path += std::to_string((long long)(i_file + firstPort));
                if (mode == UTL::RF_AUTOCAL_OPEN || mode == UTL::RF_AUTOCAL_SHORT || mode == UTL::RF_AUTOCAL_50OHM || mode == UTL::RF_AUTOCAL_75OHM)
                    path += std::to_string((long long)(i_file + firstPort - 1 + PORTS_PER_FILE[mode]));
            }

            path += std::string(".txt");
            // read data from text file into vector
            std::vector<ZDATA> data;
            FILE* handle = fopen(path.c_str(), "rt");
            if (handle) {
                char line[1024] = {""};
                while (line[0] != '#')
                    fgets(line, 1024, handle);
                while (fgets(line, 1024, handle)) {
                    ZDATA zdata;
                    double v[8];
                    sscanf(line, "%lf %lf %lf %lf %lf %lf %lf %lf %lf", &zdata.frequency, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6], &v[7]);
                    for (int s = 0 ; s < 4 ; s++)
                        zdata.sparam[s] = CComplex(v[s*2], v[s*2+1]);
                    data.push_back(zdata);
                }
                fclose(handle);
            }
            else {
                std::cout << "LB: Unable to open " << path << "." << std::endl;
                continue;
            }

            // if valid data
            if (data.size()) {
                // for each port (1 or 4)
                std::vector<int> param4 = {11,21,12,22};
                std::vector<int> param1 = {1};
                if ((mode < 0) || (mode >= sizeof_PORTS_PER_FILE)) {
                    std::cout << "LB: Invalid mode " << mode << " for FACTORS_PER_MODE detected." << std::endl;
                    continue;
                }
                std::vector<int> param = (FACTORS_PER_MODE[mode] == 4 ? param4 : param1);
                for (int i_port = 0 ; i_port < PORTS_PER_FILE[mode] ; ++i_port) {
                    // for each frequency
                    SPFrequencies frequencies;
                    for (int i_frequency = 0 ; i_frequency < data.size() ; ++i_frequency) {
                        // build sparam object and add to list
                        SPValue sparam;
                        for (int i_sparam = 0 ; i_sparam < param.size() ; ++i_sparam)
                            sparam.Set(param[i_sparam], data[i_frequency].sparam[i_port+i_sparam]);
                        frequencies.push_back(SPFrequency(data[i_frequency].frequency, sparam));
                    }

                    // add sparam to main list
                    if (mode == UTL::RF_AUTOCAL_THRU || mode == UTL::RF_AUTOCAL_THRU_10DB)
                        _factors[mode].Add(SPPorts({pairs[i_file].first-1, pairs[i_file].second-1}), frequencies);
                    else
                        _factors[mode].Add(SPPorts({i_file + firstPort - 1 + i_port}), frequencies);
                }
            }
            else {
                std::cout << "RF Calibration Fixture: ERROR: No data available." << std::endl;
                return false;
            }
        }
    }
    std::cout << "RF Calibration Fixture: Calibration factors uploaded." << std::endl;
    return true;
}

RFS::SPFrequencies AutoCal_Factors::GetCharacterization(UTL::RF_AUTOCAL_CONNECT_MODE mode, int* numCharFactors, int port1, int port2, double f1, double f2) 
{
    // std::cout<<"Getting Calfactors. mode: " << (RF_AUTOCAL_CONNECT_MODE) mode  <<std::endl;
    if ((mode < 0) || (mode >= sizeof_FACTORS_PER_MODE)) {
        std::cout << "AutoCalLB:Factors::GetCharacterization: Invalid mode " << mode << " detected." << std::endl;
        if (numCharFactors) *numCharFactors = 0;
        return RFS::SPFrequencies::nullList();
    }

    if (numCharFactors)
        *numCharFactors = FACTORS_PER_MODE[mode];

    if (mode == UTL::RF_AUTOCAL_THRU || mode == UTL::RF_AUTOCAL_THRU_10DB)
        return _factors[mode].Get(port1-1, port2-1, f1, f2);

    else if (mode == UTL::RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR)
        return _factors[mode].Get(METER_PER_PORT[port1 % 32 - 1]-1, -1, f1, f2);

    return _factors[mode].Get(port1-1, -1, f1, f2);
}

int AutoCal_Factors::GetCharacterizationNumPoints(UTL::RF_AUTOCAL_CONNECT_MODE mode, int* numCharFactors, int port1, int port2, double f1, double f2)
{
    if ((mode < 0) || (mode >= sizeof_FACTORS_PER_MODE)) {
        std::cout << "AutoCalLB:Factors::GetCharacterizationNumPoints: Invalid mode " << mode << " detected." << std::endl;
        if (numCharFactors) *numCharFactors = 0;
        return 0;
    }

    if (numCharFactors)
        *numCharFactors = FACTORS_PER_MODE[mode];

    if (mode == UTL::RF_AUTOCAL_THRU || mode == UTL::RF_AUTOCAL_THRU_10DB)
        return _factors[mode].GetNumPoints(port1-1, port2-1, f1, f2);

    else if (mode == UTL::RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR)
        return _factors[mode].GetNumPoints(METER_PER_PORT[port1 % 32 - 1]-1, -1, f1, f2);

    return _factors[mode].GetNumPoints(port1-1, -1, f1, f2);
}

int AutoCal_Factors::factorsPerMode(UTL::RF_AUTOCAL_CONNECT_MODE mode)
{
    return ((mode < 0) || (mode >= sizeof_FACTORS_PER_MODE)) ? 0 
        : FACTORS_PER_MODE[mode];
}

//Check if the EDVT pairs data is present
bool AutoCal_Factors::isEdvt(const std::string &path, UTL::RF_AUTOCAL_CONNECT_MODE mode, const std::vector< std::pair<int,int> >& pairs, int firstPort, int ports)
{
    // build list of # of files to read
    int num_pairs = pairs.size();
    int ports_to_read[] = { 1, ports, ports, ports, ports, num_pairs, num_pairs, ports, ports, ports, 2 };
    int ports_to_read_size = sizeof(ports_to_read) / sizeof(ports_to_read[0]);
    if ((mode < 0) || (mode >= ports_to_read_size)) {
        std::cout << "LB: Invalid mode " << mode << " for PORTS_TO_READ detected." << std::endl;
        return false;
    }
    if ((mode < 0) || (mode >= sizeof_PORTS_PER_FILE)) {
        std::cout << "LB: Invalid mode " << mode << " for PORTS_PER_FILE detected." << std::endl;
        return false;
    }

    std::string dir = path + FILE_PREFIX[mode];  
    // for each file
    for (int i_file = 0 ; i_file < ports_to_read[mode] ; i_file += PORTS_PER_FILE[mode]) {
        // define complete file name (based on mode, port number and number of ports per file)
        std::string path(dir);
        if (mode == UTL::RF_AUTOCAL_THRU || mode == UTL::RF_AUTOCAL_THRU_10DB)
            path += std::to_string((long long)(pairs[i_file].first)) + std::to_string((long long)(pairs[i_file].second));
        else if (mode == UTL::RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR) //RFSYN_A1 and _A2
                path += std::to_string((long long)(i_file + 1));
        else if (mode != UTL::RF_AUTOCAL_DISCONNECTED) {
            path += std::to_string((long long)(i_file + firstPort));
            if (mode == UTL::RF_AUTOCAL_OPEN || mode == UTL::RF_AUTOCAL_SHORT || mode == UTL::RF_AUTOCAL_50OHM || mode == UTL::RF_AUTOCAL_75OHM)
                path += std::to_string((long long)(i_file + firstPort - 1 + PORTS_PER_FILE[mode]));
        }

        path += std::string(".txt");
        // read data from text file into vector
        FILE* handle = fopen(path.c_str(), "rt");
        if (!handle)
            return false; // No file, cannot be edvt mode.

        fclose(handle);
    }// for allfiles */
    return true; // Getting here, we are edvt mode.
}
