#include "CSCVersionHpmeter.h"
#include <iostream>
using namespace std;

#define COMPONENT "libHpmeter"
// TO BE UPDATE BY BASELINE CLEARCASE TRIGGER
//##ModelId=4092CE520320
#define BASELINE "DMD_Eureka_2.1.0_BLD5_2009-04-27_04-28-00"


VersionHpmeter::VersionHpmeter() {
    SetCompName(COMPONENT);
    SetBaseline(BASELINE);
}
