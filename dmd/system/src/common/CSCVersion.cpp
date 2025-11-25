#include "CSCVersion.h"
#include <string>

using namespace std;

// TO BE UPDATED MANUALLY AT RELEASE
#define MARKETING_VERSION "v2.1.0_BLD5"
// TO BE UPDATE BY BASELINE CLEARCASE TRIGGER
#define BASELINE "DMD_Eureka_2.1.0_BLD5_2009-04-27_04-28-00"

const char* HEADER_PRODUCT = "DIAMOND PRODUCT INFORMATION: ";
const char* HEADER_MARKETVERSION = "Product Version: ";
const char* HEADER_PRODUCT_BASELINE = "Product Baseline: ";
const char* COMMON_HEADER_COMPONENT = "Component: ";
const char* COMMON_HEADER_COMPONENT_BASELINE = "Baseline : ";

Version::Version() {
    m_strMarketingVersion = MARKETING_VERSION;
    m_strBaseline = BASELINE;
}

Version::~Version() {
}

/*
void Version::ShowMarketingVersion ()
{
    cout << HEADER_MARKETVERSION << m_strMarketingVersion << endl;
}
*/

void Version::SetBaseline (string bl) {
    m_strBaseline = bl;
}

void Version::SetCompName (string cn) {
    m_strCompName = cn;
}

/////////////////////////////////////////////////////////////////

