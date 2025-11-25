#pragma once

#include "Unison.h"

/// A name space to differentiate between vendors
namespace DeveloperXyz {
    /// TExample driver API set
    class TExample
    {
    public:
        /** @addtogroup TExampleSoftware
            @{ 

            The TExample is controlled using APIs.

            To use these APIs in an ApplicationLibrary, 
            -# The ApplicationLibrary object needs to set the include path to include the directory containing the header file: <br>
            /opt/unison_addons/tailorExample/<OS name, e.g. U5.1.0>/<revision, e.g. "Rev1" or "latest">/$ARCH_NAME/plugin/include
            -# The ApplicationLibrary source code needs to have "#include <TExample.h>"
    
            To stay locked to a specific version of the plugin as newer versions get installed, the 
            TestTool > Services > Set Qualified OS menu can be used to select the current OS as the one to 
            be used when loading the program from the Launcher.
        */     
        /** @par Synopsis
    
            - TEXAMPLE.ProgramDacValue(userPins, dacValue);
    
            @par Description
        
            This is utilized to program the userPins DAC to the requested dacValue. */
        static void ProgramDacValue(const PinML &userPins, const FloatM1D &dacValue);

        /** @par Synopsis
    
            - TEXAMPLE.ReadDacValue(userPins, readValue);
    
            @par Description
        
            This is utilized to read the DAC value on the requested pins. */
        static void ReadDacValue(const PinML &userPins, FloatM1D &dacReadValue);

        /** @par Synopsis
    
            - TEXAMPLE.DoAdcMeas(userPins, adcMeasValue);
    
            @par Description
        
            This is utilized to perform an ADC measurement and return the value on the requested pins. */

        static void DoAdcMeas(const PinML &userPins, FloatM1D &adcMeasuredValue);
        /** @} */
    };
    extern TExample TEXAMPLE; ///< Global DeveloperXyz::TExample instance
}
