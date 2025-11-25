#include "CSCVersionCommon.h"
#include <iostream>
using namespace std;

#define COMPONENT "libCommon"
// TO BE UPDATE BY BASELINE CLEARCASE TRIGGER
#define BASELINE "DMD_Eureka_2.1.0_BLD5_2009-04-27_04-28-00"


VersionCommon::VersionCommon() {
    SetCompName(COMPONENT);
    SetBaseline(BASELINE);
}
