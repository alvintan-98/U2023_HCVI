#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "dpin96_digital.h"

namespace {
    const unsigned int DPIN96_REG_SEND_MAX_WORD_SIZE(128);
    const unsigned int DPIN96_REG_SEND_MIN_WORD_SIZE(1);

    const unsigned int DPIN96_DSP_SEND_MAX_WORD_SIZE(128);
    const unsigned int DPIN96_DSP_SEND_MIN_WORD_SIZE(1);

    const unsigned int DPIN96_CAPTURE_MAX_WORD_SIZE(32);
    const unsigned int DPIN96_CAPTURE_MIN_WORD_SIZE(8);
}

class DPIN96_RS_WORD_SIZE : public  UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    DPIN96_RS_WORD_SIZE (int maxChannels)
	: UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_RS_WORD_SIZE, 
				     UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
				     maxChannels,
				     DPIN96_REG_SEND_MIN_WORD_SIZE
				     ) {}

    void GetConstraints (unsigned int& min_word_size, unsigned int& max_word_size) const
    {
	min_word_size = DPIN96_REG_SEND_MIN_WORD_SIZE;
	max_word_size = DPIN96_REG_SEND_MAX_WORD_SIZE;                                                                             
    };
};

class DPIN96_DS_WORD_SIZE : public  UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    DPIN96_DS_WORD_SIZE (int maxChannels)
	: UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_DS_WORD_SIZE, 
				     UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
				     maxChannels,
				     DPIN96_DSP_SEND_MIN_WORD_SIZE
				     ) {}

    void GetConstraints (unsigned int& min_word_size, unsigned int& max_word_size) const
    {
	min_word_size = DPIN96_DSP_SEND_MIN_WORD_SIZE;
	max_word_size = DPIN96_DSP_SEND_MAX_WORD_SIZE;                                                                             
    };
};

class DPIN96_DC_WORD_SIZE : public  UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    DPIN96_DC_WORD_SIZE (int maxChannels)
	: UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_DC_WORD_SIZE, 
				     UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
				     maxChannels,
				     DPIN96_CAPTURE_MIN_WORD_SIZE
				     ) {}

    void GetConstraints (unsigned int& min_word_size, unsigned int& max_word_size) const
    {
	min_word_size = DPIN96_CAPTURE_MIN_WORD_SIZE;
	max_word_size = DPIN96_CAPTURE_MAX_WORD_SIZE;                                                                             
    };
};

void DPIN96_DRIVER::InitializeDSP()
{
    RegisterProperty (new DPIN96_RS_WORD_SIZE(maxChannels));
    RegisterProperty (new DPIN96_DS_WORD_SIZE(maxChannels));
    RegisterProperty (new DPIN96_DC_WORD_SIZE(maxChannels));
}
