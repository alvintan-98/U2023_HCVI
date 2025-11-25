#pragma once
/////////////////////////////////////////////////////////////////////////////
//
// Module: DcvSaveAwav.cpp
//
// Purpose: To creates a generic diag utility for generating AWAV files.
//
// History: 
//     --Created on 20210118
//   
//
//////////////////////////////////////////////////////////////////////////////

#include "FloatVars.h"

#include <string>

namespace DCV
{
    // Save digitizer capture data to a .awav file
    // Formerly known as saveAsAwav
    // ARGS:
    //    data
    //       Digitizer capture data
    //    filename
    //       Name of output file to be saved
    //    name
    //       Name to be displayed within the file
    //    sampleRate
    //       Sampling rate of Adc
    bool saveToAwav(UTL::FloatS1D data, const std::string& filename,
                const std::string& name, double sampleRate);                 
                  
    
}
