#include <UnisonDriver.h>
#include "fxhv_digital.h"
#include "include/dev/UTLDigitalSupport.h"
#include "XS_Utilities.h"

namespace {
    // verify these limits for fxhv
    const unsigned int FXHV_REG_SEND_MAX_WORD_SIZE(128);
    const unsigned int FXHV_REG_SEND_MIN_WORD_SIZE(1);

    const unsigned int FXHV_DSP_SEND_MAX_WORD_SIZE(128);
    const unsigned int FXHV_DSP_SEND_MIN_WORD_SIZE(1);

    const unsigned int FXHV_CAPTURE_MAX_WORD_SIZE(128);
    const unsigned int FXHV_CAPTURE_MIN_WORD_SIZE(1);
}

class FXHV_RS_WORD_SIZE : public  UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    FXHV_RS_WORD_SIZE ()
	: UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_RS_WORD_SIZE, 
				     UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE),
				     XS_NUM_DIGITAL_CHANNELS,
				     FXHV_REG_SEND_MIN_WORD_SIZE
				     ) {}

    void GetConstraints (unsigned int& min_word_size, unsigned int& max_word_size) const
    {
	min_word_size = FXHV_REG_SEND_MIN_WORD_SIZE;
	max_word_size = FXHV_REG_SEND_MAX_WORD_SIZE;                                                                             
    };
};

class FXHV_DS_WORD_SIZE : public  UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    FXHV_DS_WORD_SIZE ()
	: UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_DS_WORD_SIZE, 
				     UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE),
				     XS_NUM_DIGITAL_CHANNELS,
				     FXHV_DSP_SEND_MIN_WORD_SIZE
				     ) {}

    void GetConstraints (unsigned int& min_word_size, unsigned int& max_word_size) const
    {
	min_word_size = FXHV_DSP_SEND_MIN_WORD_SIZE;
	max_word_size = FXHV_DSP_SEND_MAX_WORD_SIZE;                                                                             
    };
};

class FXHV_DC_WORD_SIZE : public  UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    FXHV_DC_WORD_SIZE ()
	: UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_DC_WORD_SIZE, 
				     UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE),
				     XS_NUM_DIGITAL_CHANNELS,
				     FXHV_CAPTURE_MIN_WORD_SIZE
				     ) {}

    void GetConstraints (unsigned int& min_word_size, unsigned int& max_word_size) const
    {
	min_word_size = FXHV_CAPTURE_MIN_WORD_SIZE;
	max_word_size = FXHV_CAPTURE_MAX_WORD_SIZE;                                                                             
    };
};

void FXHV_DRIVER::InitializeDSP()
{
    RegisterProperty (new FXHV_RS_WORD_SIZE);
    RegisterProperty (new FXHV_DS_WORD_SIZE);
    RegisterProperty (new FXHV_DC_WORD_SIZE);
}
