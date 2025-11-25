 #include "waveformTracker.h"
 
namespace UTL {
    namespace APPS {
        std::map<StringS, waveformInfo> Tracker::waveformTracker;
        RfBasebandSourceS Tracker::basebandSource;
        
        void TruncateForLegacyDriver(StringS &waveName)
        {
            StringS oldName = waveName;
            if (waveName.Length() > 63){
                waveName = oldName.Substring(waveName.Length() - 63, 63);
            }
        }
    };
    
};