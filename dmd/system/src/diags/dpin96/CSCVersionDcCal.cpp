#include "CSCVersionDcCal.h"
#include <iostream>
using namespace std;

#define COMPONENT "libDcCal"
// TO BE UPDATE BY BASELINE CLEARCASE TRIGGER
//##ModelId=4092CE52030C
#define BASELINE "DMD_Eureka_2.1.0_BLD5_2009-04-27_04-28-00"


VersionDcCal::VersionDcCal() {
    SetCompName(COMPONENT);
    SetBaseline(BASELINE);
}
