#include <UnisonDriver.h>
#include "fx2_digital.h"
#include "include/dev/UTLDigitalSupport.h"
#include "XS_Utilities.h"

namespace {
    // TODO: verify these limits for fx2
    const unsigned int FX2_REG_SEND_MAX_WORD_SIZE(128);
    const unsigned int FX2_REG_SEND_MIN_WORD_SIZE(1);

    const unsigned int FX2_DSP_SEND_MAX_WORD_SIZE(128);
    const unsigned int FX2_DSP_SEND_MIN_WORD_SIZE(1);

    const unsigned int FX2_CAPTURE_MAX_WORD_SIZE(128);
    const unsigned int FX2_CAPTURE_MIN_WORD_SIZE(1);
}

class FX2_RS_WORD_SIZE : public  UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    FX2_RS_WORD_SIZE ()
	: UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_RS_WORD_SIZE, 
				     UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE),
				     XS_NUM_DIGITAL_CHANNELS,
				     FX2_REG_SEND_MIN_WORD_SIZE
				     ) {}

    void GetConstraints (unsigned int& min_word_size, unsigned int& max_word_size) const
    {
	min_word_size = FX2_REG_SEND_MIN_WORD_SIZE;
	max_word_size = FX2_REG_SEND_MAX_WORD_SIZE;                                                                             
    };
};

class FX2_DS_WORD_SIZE : public  UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    FX2_DS_WORD_SIZE ()
	: UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_DS_WORD_SIZE, 
				     UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE),
				     XS_NUM_DIGITAL_CHANNELS,
				     FX2_DSP_SEND_MIN_WORD_SIZE
				     ) {}

    void GetConstraints (unsigned int& min_word_size, unsigned int& max_word_size) const
    {
	min_word_size = FX2_DSP_SEND_MIN_WORD_SIZE;
	max_word_size = FX2_DSP_SEND_MAX_WORD_SIZE;                                                                             
    };
};

class FX2_DC_WORD_SIZE : public  UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    FX2_DC_WORD_SIZE ()
	: UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_DC_WORD_SIZE, 
				     UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE),
				     XS_NUM_DIGITAL_CHANNELS,
				     FX2_CAPTURE_MIN_WORD_SIZE
				     ) {}

    void GetConstraints (unsigned int& min_word_size, unsigned int& max_word_size) const
    {
	min_word_size = FX2_CAPTURE_MIN_WORD_SIZE;
	max_word_size = FX2_CAPTURE_MAX_WORD_SIZE;                                                                             
    };
};

void FX2_DRIVER::InitializeDSP()
{
    RegisterProperty (new FX2_RS_WORD_SIZE);
    RegisterProperty (new FX2_DS_WORD_SIZE);
    RegisterProperty (new FX2_DC_WORD_SIZE);
}
