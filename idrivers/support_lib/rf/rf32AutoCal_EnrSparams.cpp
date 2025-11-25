//-----------------------------------------------------------------------------------
// derived from rf_lb_enr_sparams.cpp  2018-05-03 jfulco
//-----------------------------------------------------------------------------------
#include "rf32AutoCal_EnrSparams.h" // First include to assure can compile standalone.

using RFS::RF32AutoCal_EnrSparams;

namespace { // Local private namespace.
    struct ZDATA {
        double frequency;
        CComplex sparam[4];
    };
}

//------------------------------------------------------------------------------
// RF32AutoCal_EnrSparams methods:
//------------------------------------------------------------------------------
RF32AutoCal_EnrSparams::RF32AutoCal_EnrSparams()
{
}

RF32AutoCal_EnrSparams::~RF32AutoCal_EnrSparams()
{
}

bool RF32AutoCal_EnrSparams::Init(const std::string &path)
{
    //TODO cleanup couts
    // define file name prefix
    std::string paths;
    paths = path + std::string("NoiseS11.txt");   
           
    //std::cout<<"Reading Autocal File: " << paths <<std::endl;
    // read data from text file into vector
    std::vector<ZDATA> data;
    FILE* handle = fopen(paths.c_str(), "rt");
    if (handle) {
        char line[1024] = {""};
        while (line[0] != 'F') {
            fgets(line, 1024, handle);
            //std::cout<<"Getting Line: " << line   << std::endl;
        }
        while (fgets(line, 1024, handle)) {
            ZDATA zdata;
            double v[8];
            sscanf(line, "%lf %lf %lf %lf %lf %lf %lf %lf %lf", &zdata.frequency, 
                   &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6], &v[7]);

            //std::cout<<"Getting Line. Frequency: " << &zdata.frequency   << "\tGamma Off R: "   << &v[0]  << "\tGamma Off I: " << &v[1]    <<  "\tGamma On R: "   << &v[2]  << "\tGamma On I: " << &v[3]      << std::endl;
            for (int s = 0 ; s < 4 ; s++)
                zdata.sparam[s] = CComplex(v[s*2], v[s*2+1]);
            data.push_back(zdata);
        }
        fclose(handle);
    }
    else {
        std::cout << "LB: Unable to open " << paths << "." << std::endl;
    }
        
    // if valid data
    if (data.size()) {
        // for each port (1 or 4)
        std::vector<int> param = {11,21,12,22};
        // for each frequency
        SPFrequencies frequencies;
        for (int i_frequency = 0 ; i_frequency < data.size() ; ++i_frequency) {

            // build sparam object and add to list
            SPValue sparam;
            for (int i_sparam = 0 ; i_sparam < param.size() ; ++i_sparam) {
                sparam.Set(param[i_sparam], data[i_frequency].sparam[i_sparam]);
                //std::cout <<"rf_enr_sparams.cpp. setting sparam " <<  param[i_sparam]    << "\t" << data[i_frequency].sparam[i_sparam]   << std::endl;
            }
            frequencies.push_back(SPFrequency(data[i_frequency].frequency, sparam));
        }
        _enrsparams.Add(SPPorts({1}),frequencies);
    }//if data
    else {
        std::cout << "RF Calibration Fixture: ERROR: No data available." <<  std::endl;
        return false;
    }
    
    //std::cout << "RF Calibration Fixture: Calibration factors uploaded." << std::endl;
    return true;
}

RFS::SPFrequencies RF32AutoCal_EnrSparams::GetCharacterization(double freq)
{
    //std::cout<<"Getting LB_ENRSPARAMETERS Calfactors " <<std::endl;
    return _enrsparams.Get(1, freq);
}

