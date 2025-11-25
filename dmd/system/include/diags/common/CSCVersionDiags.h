#include "CSCVersion.h"
#include <string>


// TO BE UPDATE BY BASELINE CLEARCASE TRIGGER
#if !defined(BASELINE)
#define BASELINE "DMD_Eureka_2.1.0_BLD5_2009-04-27_04-28-00"
#endif


//##ModelId=4092CE50033B
class VersionDiags : public Version {
public:
   //##ModelId=4092CE520316
    VersionDiags();
   //##ModelId=4092CE520317
    ~VersionDiags() {
    }
};

//##ModelId=4161BA560340
class VersionDiagsExe : public Version {
public:
   //##ModelId=4161BA5A00B1
    VersionDiagsExe();
   //##ModelId=4161BA5A00B2
    ~VersionDiagsExe() {
    }
};
