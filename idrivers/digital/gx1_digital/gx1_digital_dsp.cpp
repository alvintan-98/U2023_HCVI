#include <UnisonDriver.h>
#include "gx1_digital.h"

namespace
{
    const unsigned int GX1_REG_SEND_MAX_WORD_SIZE(128);
    const unsigned int GX1_REG_SEND_MIN_WORD_SIZE(1);

    const unsigned int GX1_DSP_SEND_MAX_WORD_SIZE(128);
    const unsigned int GX1_DSP_SEND_MIN_WORD_SIZE(1);

    const unsigned int GX1_DSP_CAPTURE_MAX_WORD_SIZE(128);
    const unsigned int GX1_DSP_CAPTURE_MIN_WORD_SIZE(4);
}

///////////////////////////////////////////////////////////////////////////////
class GX1_RS_WORD_SIZE: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    GX1_RS_WORD_SIZE(int maxChannels) :

            UTL_PROPERTY_UNSIGNED_PM1D(
                    DIGITAL_PR_RS_WORD_SIZE,

                    UTL_PROPERTY_DESCRIPTION(
                            UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),

                    maxChannels,
                    GX1_REG_SEND_MIN_WORD_SIZE
                    )
    {
    }

    void GetConstraints(unsigned int& min_word_size, unsigned int& max_word_size) const
    {
        min_word_size = GX1_REG_SEND_MIN_WORD_SIZE;
        max_word_size = GX1_REG_SEND_MAX_WORD_SIZE;
    }

};

///////////////////////////////////////////////////////////////////////////////
class GX1_DS_WORD_SIZE: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    GX1_DS_WORD_SIZE(int maxChannels) :
            UTL_PROPERTY_UNSIGNED_PM1D(
                    DIGITAL_PR_DS_WORD_SIZE,

                    UTL_PROPERTY_DESCRIPTION(
                            UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),

                    maxChannels,
                    GX1_DSP_SEND_MIN_WORD_SIZE)
    {
    }

    void GetConstraints(unsigned int& min_word_size, unsigned int& max_word_size) const
    {
        min_word_size = GX1_DSP_SEND_MIN_WORD_SIZE;
        max_word_size = GX1_DSP_SEND_MAX_WORD_SIZE;
    }

};

///////////////////////////////////////////////////////////////////////////////
class GX1_DC_WORD_SIZE: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    GX1_DC_WORD_SIZE(int maxChannels) :

            UTL_PROPERTY_UNSIGNED_PM1D(
                    DIGITAL_PR_DC_WORD_SIZE,

                    UTL_PROPERTY_DESCRIPTION(
                            UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),

                    maxChannels,
                    GX1_DSP_CAPTURE_MIN_WORD_SIZE)
    {
    }

    void GetConstraints(unsigned int& min_word_size, unsigned int& max_word_size) const
    {
        min_word_size = GX1_DSP_CAPTURE_MIN_WORD_SIZE;
        max_word_size = GX1_DSP_CAPTURE_MAX_WORD_SIZE;
    }
};

///////////////////////////////////////////////////////////////////////////////
void GX1_DRIVER::InitializeDSP()
{
    RegisterProperty(new GX1_RS_WORD_SIZE(maxChannels));
    RegisterProperty(new GX1_DS_WORD_SIZE(maxChannels));
    RegisterProperty(new GX1_DC_WORD_SIZE(maxChannels));
}
