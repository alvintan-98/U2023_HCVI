#include <UnisonDriver.h>
#include "fx1_digital.h"
#include "include/dev/UTLDigitalSupport.h"
#include "XS_Utilities.h"

namespace {
    // TODO: verify these limits for fx1
    const unsigned int FX1_REG_SEND_MAX_WORD_SIZE(128);
    const unsigned int FX1_REG_SEND_MIN_WORD_SIZE(1);

    const unsigned int FX1_DSP_SEND_MAX_WORD_SIZE(128);
    const unsigned int FX1_DSP_SEND_MIN_WORD_SIZE(1);

    const unsigned int FX1_CAPTURE_MAX_WORD_SIZE(128);
    const unsigned int FX1_CAPTURE_MIN_WORD_SIZE(1);
}

class FX1_RS_WORD_SIZE : public  UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    FX1_RS_WORD_SIZE ()
	: UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_RS_WORD_SIZE, 
				     UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE),
				     XS_NUM_DIGITAL_CHANNELS,
				     FX1_REG_SEND_MIN_WORD_SIZE
				     ) {}

    void GetConstraints (unsigned int& min_word_size, unsigned int& max_word_size) const
    {
	min_word_size = FX1_REG_SEND_MIN_WORD_SIZE;
	max_word_size = FX1_REG_SEND_MAX_WORD_SIZE;                                                                             
    };
};

class FX1_DS_WORD_SIZE : public  UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    FX1_DS_WORD_SIZE ()
	: UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_DS_WORD_SIZE, 
				     UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE),
				     XS_NUM_DIGITAL_CHANNELS,
				     FX1_DSP_SEND_MIN_WORD_SIZE
				     ) {}

    void GetConstraints (unsigned int& min_word_size, unsigned int& max_word_size) const
    {
	min_word_size = FX1_DSP_SEND_MIN_WORD_SIZE;
	max_word_size = FX1_DSP_SEND_MAX_WORD_SIZE;                                                                             
    };
};

class FX1_DC_WORD_SIZE : public  UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    FX1_DC_WORD_SIZE ()
	: UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_DC_WORD_SIZE, 
				     UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE),
				     XS_NUM_DIGITAL_CHANNELS,
				     FX1_CAPTURE_MIN_WORD_SIZE
				     ) {}

    void GetConstraints (unsigned int& min_word_size, unsigned int& max_word_size) const
    {
	min_word_size = FX1_CAPTURE_MIN_WORD_SIZE;
	max_word_size = FX1_CAPTURE_MAX_WORD_SIZE;                                                                             
    };
};

void FX1_DRIVER::InitializeDSP()
{
    RegisterProperty (new FX1_RS_WORD_SIZE);
    RegisterProperty (new FX1_DS_WORD_SIZE);
    RegisterProperty (new FX1_DC_WORD_SIZE);
}
