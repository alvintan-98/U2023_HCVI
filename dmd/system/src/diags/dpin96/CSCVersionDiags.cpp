#include "CSCVersionDiags.h"
#include <iostream>
using namespace std;

#define COMPONENT "libDiags"

VersionDiags::VersionDiags() {
    SetCompName(COMPONENT);
    SetBaseline(BASELINE);
}
