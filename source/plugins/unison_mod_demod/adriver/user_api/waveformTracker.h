#pragma once
#include "Unison.h"
#include "UTL_ModDemodHardware.h"
#include <map>


namespace UTL {
    namespace APPS {
    
    struct waveformInfo { 
        FloatM par;
        RfBasebandSourceS bbSource;
        FloatM calResError;
    };
            
    
    class Tracker
    {
        public:
        static std::map<StringS, waveformInfo> waveformTracker;
        static RfBasebandSourceS basebandSource;
    };
    
    //if the name is greater than 63 characters we need to take only 63
    //to satisfy legacy swg drier restriction
    void TruncateForLegacyDriver(StringS &waveName);

    };
};