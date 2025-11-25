#include <dev/UTLDigitalSupport.h>
#include "UnisonDriver.h"
#include "mp1_digital.h"

using namespace UTL;

namespace {
    // verify these limits for mp1
    const unsigned int MP1_CAPTURE_MAX_WORD_SIZE(128);
    const unsigned int MP1_CAPTURE_MIN_WORD_SIZE(1);
    const unsigned int MP1_SEND_MAX_WORD_SIZE(128);
    const unsigned int MP1_SEND_MIN_WORD_SIZE(1);
}

class MP1_DC_WORD_SIZE : public  UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    MP1_DC_WORD_SIZE (int maxChannels)
	: UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_DC_WORD_SIZE, 
				     UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
				     maxChannels,
				     MP1_CAPTURE_MIN_WORD_SIZE
				     ) {}

    void GetConstraints (unsigned int& min_word_size, unsigned int& max_word_size) const
    {
	min_word_size = MP1_CAPTURE_MIN_WORD_SIZE;
	max_word_size = MP1_CAPTURE_MAX_WORD_SIZE;                                                                             
    };
};

class MP1_DS_WORD_SIZE : public  UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    MP1_DS_WORD_SIZE (int maxChannels)
	: UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_DS_WORD_SIZE, 
				     UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
				     maxChannels,
				     MP1_CAPTURE_MIN_WORD_SIZE
				     ) {}

    void GetConstraints (unsigned int& min_word_size, unsigned int& max_word_size) const
    {
	min_word_size = MP1_SEND_MIN_WORD_SIZE;
	max_word_size = MP1_SEND_MAX_WORD_SIZE;                                                                             
    };
};

class MP1_RS_WORD_SIZE : public  UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    MP1_RS_WORD_SIZE (int maxChannels)
	: UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_RS_WORD_SIZE, 
				     UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
				     maxChannels,
				     MP1_SEND_MIN_WORD_SIZE
				     ) {}

    void GetConstraints (unsigned int& min_word_size, unsigned int& max_word_size) const
    {
	min_word_size = MP1_SEND_MIN_WORD_SIZE;
	max_word_size = MP1_SEND_MAX_WORD_SIZE;                                                                             
    };
};

void MP1_DRIVER::InitializeDSP()
{
    RegisterProperty (new MP1_DC_WORD_SIZE(maxChannels));
    RegisterProperty (new MP1_DS_WORD_SIZE(maxChannels));
    RegisterProperty (new MP1_RS_WORD_SIZE(maxChannels));
}
