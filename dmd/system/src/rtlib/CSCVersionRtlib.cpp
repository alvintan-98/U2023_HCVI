#include "CSCVersionRtlib.h"
#include <iostream>
using namespace std;

#define COMPONENT "libRT"
// TO BE UPDATE BY BASELINE CLEARCASE TRIGGER
#define BASELINE "DMD_v1b_demo2_2004-8-31_23-58-0"


VersionRtlib::VersionRtlib() {
    compName = COMPONENT;
    baseline = BASELINE;
}

