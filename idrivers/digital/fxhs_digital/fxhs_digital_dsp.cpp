#include <UnisonDriver.h>
#include "fxhs_digital.h"
#include "include/dev/UTLDigitalSupport.h"
#include "XS_Utilities.h"

namespace {
    // verify these limits for fxhs
    const unsigned int FXHS_REG_SEND_MAX_WORD_SIZE(128);
    const unsigned int FXHS_REG_SEND_MIN_WORD_SIZE(1);

    const unsigned int FXHS_DSP_SEND_MAX_WORD_SIZE(128);
    const unsigned int FXHS_DSP_SEND_MIN_WORD_SIZE(1);

    const unsigned int FXHS_CAPTURE_MAX_WORD_SIZE(128);
    const unsigned int FXHS_CAPTURE_MIN_WORD_SIZE(1);
}

class FXHS_RS_WORD_SIZE : public  UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    FXHS_RS_WORD_SIZE ()
	: UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_RS_WORD_SIZE, 
				     UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE),
				     XS_NUM_DIGITAL_CHANNELS,
				     FXHS_REG_SEND_MIN_WORD_SIZE
				     ) {}

    void GetConstraints (unsigned int& min_word_size, unsigned int& max_word_size) const
    {
	min_word_size = FXHS_REG_SEND_MIN_WORD_SIZE;
	max_word_size = FXHS_REG_SEND_MAX_WORD_SIZE;                                                                             
    };
};

class FXHS_DS_WORD_SIZE : public  UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    FXHS_DS_WORD_SIZE ()
	: UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_DS_WORD_SIZE, 
				     UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE),
				     XS_NUM_DIGITAL_CHANNELS,
				     FXHS_DSP_SEND_MIN_WORD_SIZE
				     ) {}

    void GetConstraints (unsigned int& min_word_size, unsigned int& max_word_size) const
    {
	min_word_size = FXHS_DSP_SEND_MIN_WORD_SIZE;
	max_word_size = FXHS_DSP_SEND_MAX_WORD_SIZE;                                                                             
    };
};

class FXHS_DC_WORD_SIZE : public  UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    FXHS_DC_WORD_SIZE ()
	: UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_DC_WORD_SIZE, 
				     UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE),
				     XS_NUM_DIGITAL_CHANNELS,
				     FXHS_CAPTURE_MIN_WORD_SIZE
				     ) {}

    void GetConstraints (unsigned int& min_word_size, unsigned int& max_word_size) const
    {
	min_word_size = FXHS_CAPTURE_MIN_WORD_SIZE;
	max_word_size = FXHS_CAPTURE_MAX_WORD_SIZE;                                                                             
    };
};

void FXHS_DRIVER::InitializeDSP()
{
    RegisterProperty (new FXHS_RS_WORD_SIZE);
    RegisterProperty (new FXHS_DS_WORD_SIZE);
    RegisterProperty (new FXHS_DC_WORD_SIZE);
}
