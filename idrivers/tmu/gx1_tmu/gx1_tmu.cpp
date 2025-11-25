///////////////////////////////////////////////////////
//
//  TMU physical driver for GX1(Stinger) on Diamondx
//
///////////////////////////////////////////////////////

#include "gx1_tmu.h"                                            // Class definition must be the first #include
#include "config/phx_gx1/GX1Globals.h"
#include "target_name.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "utl_PinML.h"
#include "gx1_tmu_hwaccess.h"
#include <algorithm>

#include "dev/UTLLevelsDriverSupport.h"
#include <dev/UTLDigitalSupport.h>

#include <cmath>

using namespace LTXC;
using namespace LTXC::Core;
using namespace UTL;
using namespace std;
using namespace PHX_GX1;
using namespace PHX_GX1::SEG1::STG;


#define INCLUDE_UNSUPPORTED_API  1

#define DTRACE if (1) cout<< __FILE__<<":"<<__LINE__<<": "<<"info: "<<__FUNCTION__<<endl;
////////////////////////////////////////////////////////////////////////////////
// DEBUG
////////////////////////////////////////////////////////////////////////////////

void Events::dump(uint32_t filter) const        //
{
    uint32_t numEvents = size();
    printf("%12s%12s%12s%12s%12s%12s\n", "N", "CHR", "CHF", "CLR", "CLF", "Time");
    printf("%12s", "-");
    if (filter & Events::CHR)
        printf("%12s", "===");
    else
        printf("%12s", "---");
    if (filter & Events::CHF)
        printf("%12s", "===");
    else
        printf("%12s", "---");
    if (filter & Events::CLR)
        printf("%12s", "===");
    else
        printf("%12s", "---");
    if (filter & Events::CLF)
        printf("%12s", "===");
    else
        printf("%12s", "---");
    printf("%12s\n", "----");

    //printf("%12s%12s%12s%12s%12s%12s\n", "-", "---", "---", "---", "---", "----");

    for (uint32_t eventNo = 0; eventNo < numEvents; eventNo++)
    {
        printf("%12d", eventNo);
        int events = at(eventNo).first;
        double time = at(eventNo).second;

        if (events & Events::CHR)
            printf("%12.6f", time);
        else
            printf("%12s", "-");

        if (events & Events::CHF)
            printf("%12.6f", time);
        else
            printf("%12s", "-");

        if (events & Events::CLR)
            printf("%12.6f", time);
        else
            printf("%12s", "-");

        if (events & Events::CLF)
            printf("%12.6f", time);
        else
            printf("%12s", "-");

        printf("%12.6f\n", time);
    }
    printf("\n");
}

namespace
{


#define __CLASS_NAME__ className(__PRETTY_FUNCTION__).c_str()

#define dout if(0) cout
#define derr if(0) cout<<__FILE__ << ":" << __LINE__ <<":error: "
#define cinfo  if (0) cout<<__FILE__ << ":" << __LINE__ <<":warning: "
#define FUNCTION_NAME if (0) cout<<__FILE__ << ":" << __LINE__ <<":warning: " << __PRETTY_FUNCTION__ << endl /*QQQ*/
#define CASE_NAME(name) if (0) cout<<__FILE__ << ":" << __LINE__ <<":warning: " << __CLASS_NAME__ << ":"<< __FUNCTION__<<"   ( " <<name<<" )" << endl /*QQQ*/

static UTL_PROPERTY_MANAGER *propMgr = NULL;

static char const DRIVER_NAME[] = "gx1_tmu";
static UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
static PinML LatestRefPins;
#define UTL_ERR_UNSUPPORTED_API UTL_ERR_INVALID_PARAMETER

static void HandleInterval(const Events& events, uint32_t firstEventNo, uint32_t event1, uint32_t event2, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue);
static void HandleDutyCycle(const Events& events, uint32_t firstEventNo, uint32_t event1, uint32_t event2, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue);
static void HandleFrequency(const Events& events, uint32_t firstEventNo, uint32_t event1, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue, double prescaler);
static void HandlePeriod(const Events& events, uint32_t firstEventNo, uint32_t event1, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue, double prescaler);
static void HandleDelay(const Events& events, const Events& events_RefPin, uint32_t firstEventNo, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue);
static void HandleDigitize(const Events& events, uint32_t firstEventNo, uint32_t event1, uint32_t event2, bool isRelative, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue);

/******************************************************************************/
static uint32_t calculatePrescaler(double frequency)
{
    if (frequency <= 66.7e6)
        return 1;
    else if (frequency < 166e6)
        return 2;
    else if (frequency < 332e6)
        return 4;
    else
        return 8;
}

static uint32_t calculateNumEvents(TMU_MEASURE_TYPE mtype, uint32_t samples, uint32_t delay)
{
    switch (mtype)
    {
        case TMU_MEASURE_FREQUENCY: //
        case TMU_MEASURE_PERIOD: //
            samples = samples + 1;
        break;

        case TMU_MEASURE_RISE_TIME: //
        case TMU_MEASURE_FALL_TIME: //
        case TMU_MEASURE_PULSE_WIDTH: //
            samples = samples * 2;
            delay = delay * 2;
        break;

        case TMU_MEASURE_DUTY_CYCLE: //
            samples = samples * 2 + 1;
            delay = delay * 2;
        break;

        case TMU_MEASURE_DELAY: //
        case TMU_MEASURE_DIGITIZED: //
        default: //
        break;
    }

    return samples + delay;
}

static uint32_t convertToTsuEvent(TMU_EDGE_TYPE edgeType, TMU_COMPARATOR comparator)
{
    uint32_t event = 0;
    if (edgeType == TMU_RISING_EDGE)
    {
        if (comparator == TMU_CMP_HIGH)
            event = Events::CHR;
        else
            event = Events::CLR;
    }
    else
    {
        if (comparator == TMU_CMP_HIGH)
            event = Events::CHF;
        else
            event = Events::CLF;
    }
    return event;
}


static void HandleInterval(const Events& events, uint32_t firstEventNo, uint32_t event1, uint32_t event2, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue)
{
    FUNCTION_NAME;

    const bool do_samples = (NULL != p_results);
    const bool do_average = (NULL != p_avgvalue);

    ////////////////////////////////////////////////////////////////////////////
    const unsigned int numEvents = events.size();
    unsigned int eventNo = firstEventNo;
    unsigned int sampleNo = 0;
    double average = 0;

    ////////////////////////////////////////////////////////////////////////////
    while (eventNo < numEvents && sampleNo < numSamples)
    {
        uint32_t numValidStamps = 0;
        double firstStamp = 0;
        double secondStamp = 0;

        while (eventNo < numEvents)
        {
            if (events[eventNo].first & event1)
            {
                firstStamp = events[eventNo].second;
                numValidStamps++;

                break;
            }

            eventNo++;
        }

        while (eventNo < numEvents)
        {
            if (events[eventNo].first & event2)
            {
                secondStamp = events[eventNo].second;
                numValidStamps++;

                eventNo++;

                break;
            }
            eventNo++;
        }

        if (numValidStamps == 2)
        {
            double delta = secondStamp - firstStamp;

            if (sampleNo < numSamples)
            {
                if (do_samples) p_results[sampleNo] = delta;
                if (do_average) average += delta;

                sampleNo++;
            }
        }
    }

    uint32_t invalidSampleNo = sampleNo;
    if (do_samples)
    {
        sampleNo = invalidSampleNo;
        while (sampleNo < numSamples)
        {
            p_results[sampleNo] = invalidValue;
            sampleNo++;
        }
    }

    if (do_average)
    {
        sampleNo = invalidSampleNo;
        if (sampleNo > 0)
            *p_avgvalue = average / sampleNo;
        else
            *p_avgvalue = invalidValue;
    }
}

static void HandleDigitize(const Events& events, uint32_t firstEventNo, uint32_t event1, uint32_t event2, bool isRelative, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue)
{
    FUNCTION_NAME;
    FUNCTION_NAME;

    const bool do_samples = (NULL != p_results);
    const bool do_average = (NULL != p_avgvalue);

    ////////////////////////////////////////////////////////////////////////////
    const unsigned int numEvents = events.size();
    unsigned int eventNo = firstEventNo;
    unsigned int sampleNo = 0;
    double average = 0;

    ////////////////////////////////////////////////////////////////////////////

    double firstStamp = 0;
    uint32_t numValidStamps = 0;

    while (eventNo < numEvents)
    {
        if (events[eventNo].first & (event1 | event2))
        {
            firstStamp = events[eventNo].second;
            break;
        }
        eventNo++;
    }

    while (eventNo < numEvents && sampleNo < numSamples)
    {

        double secondStamp = 0;

        while (eventNo < numEvents)
        {
            if (events[eventNo].first & (event1 | event2))
            {
                secondStamp = events[eventNo].second;
                numValidStamps++;

                eventNo++;

                break;
            }
            eventNo++;
        }

        if (numValidStamps == 1)
        {
            numValidStamps = 0;

            double delta = secondStamp - firstStamp;

            if (isRelative) firstStamp = secondStamp;

            if (sampleNo < numSamples)
            {

                if (do_samples) p_results[sampleNo] = delta;
                if (do_average) average += delta;

                sampleNo++;
            }
        }
    }

    uint32_t invalidSampleNo = sampleNo;
    if (do_samples)
    {
        sampleNo = invalidSampleNo;
        while (sampleNo < numSamples)
        {
            p_results[sampleNo] = invalidValue;
            sampleNo++;
        }
    }

    if (do_average)
    {
        sampleNo = invalidSampleNo;
        if (sampleNo > 0)
            *p_avgvalue = average / sampleNo;
        else
            *p_avgvalue = invalidValue;
    }

}

static void HandleDutyCycle(const Events& events, uint32_t firstEventNo, uint32_t event1, uint32_t event2, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue)
{
    FUNCTION_NAME;

    const bool do_samples = (NULL != p_results);
    const bool do_average = (NULL != p_avgvalue);

    ////////////////////////////////////////////////////////////////////////////
    const unsigned int numEvents = events.size();
    unsigned int eventNo = firstEventNo;
    unsigned int sampleNo = 0;
    double average = 0;

    ////////////////////////////////////////////////////////////////////////////

    double firstStamp = 0;
    uint32_t numValidStamps = 0;

    while (eventNo < numEvents)
    {
        if (events[eventNo].first & event1)
        {
            firstStamp = events[eventNo].second;
            numValidStamps++;

            eventNo++;

            break;
        }
        eventNo++;
    }

    while (eventNo < numEvents && sampleNo < numSamples)
    {
        double secondStamp = 0;
        double thirdStamp = 0;

        while (eventNo < numEvents)
        {
            if (events[eventNo].first & event2)
            {
                secondStamp = events[eventNo].second;
                numValidStamps++;

                eventNo++;

                break;
            }
            eventNo++;
        }

        while (eventNo < numEvents)
        {
            if (events[eventNo].first & event1)
            {
                thirdStamp = events[eventNo].second;
                numValidStamps++;

                eventNo++;

                break;
            }
            eventNo++;
        }

        if (numValidStamps == 3)
        {
            double delta1 = secondStamp - firstStamp;
            double delta2 = thirdStamp - firstStamp;

            firstStamp = thirdStamp;
            numValidStamps = 1;

            if (delta2)
            {
                double dutyCycle = (delta1 / delta2)*100;

                if (sampleNo < numSamples)
                {
                    if (do_samples) p_results[sampleNo] = dutyCycle;
                    if (do_average) average += dutyCycle;

                    sampleNo++;
                }
            }
        }
    }

    uint32_t invalidSampleNo = sampleNo;
    if (do_samples)
    {
        sampleNo = invalidSampleNo;
        while (sampleNo < numSamples)
        {
            p_results[sampleNo] = invalidValue;
            sampleNo++;
        }
    }

    if (do_average)
    {

        sampleNo = invalidSampleNo;
        if (sampleNo > 0)
            *p_avgvalue = average / sampleNo;
        else
            *p_avgvalue = invalidValue;
    }
}

static void HandleFrequency(const Events& events, uint32_t firstEventNo, uint32_t event1, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue, double prescaler)
{
    FUNCTION_NAME;

    const bool do_samples = (NULL != p_results);
    const bool do_average = (NULL != p_avgvalue);

    ////////////////////////////////////////////////////////////////////////////
    const unsigned int numEvents = events.size();
    unsigned int eventNo = firstEventNo;
    unsigned int sampleNo = 0;
    double average = 0;

    ////////////////////////////////////////////////////////////////////////////

    double firstStamp = 0;
    uint32_t numValidStamps = 0;

    while (eventNo < numEvents)
    {
        if (events[eventNo].first & event1)
        {
            firstStamp = events[eventNo].second;
            numValidStamps++;

            eventNo++;

            break;
        }
        eventNo++;
    }

    while (eventNo < numEvents && sampleNo < numSamples)
    {
        double secondStamp = 0;

        while (eventNo < numEvents)
        {
            if (events[eventNo].first & event1)
            {
                secondStamp = events[eventNo].second;
                numValidStamps++;

                eventNo++;

                break;
            }
            eventNo++;
        }

        if (numValidStamps == 2)
        {
            double delta = secondStamp - firstStamp;

            if (delta)
            {
                delta = 1. / delta;

                firstStamp = secondStamp;
                numValidStamps--;

                if (sampleNo < numSamples)
                {
                    if (do_samples) p_results[sampleNo] = delta * prescaler;
                    if (do_average) average += delta * prescaler;

                    sampleNo++;
                }
            }
        }
    }

    uint32_t invalidSampleNo = sampleNo;
    if (do_samples)
    {
        sampleNo = invalidSampleNo;
        while (sampleNo < numSamples)
        {
            p_results[sampleNo] = invalidValue;
            sampleNo++;
        }
    }

    if (do_average)
    {
        sampleNo = invalidSampleNo;
        if (sampleNo > 0)
            *p_avgvalue = average / sampleNo;
        else
            *p_avgvalue = invalidValue;
    }
}

static void HandlePeriod(const Events& events, uint32_t firstEventNo, uint32_t event1, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue, double prescaler)
{
    FUNCTION_NAME;

    const bool do_samples = (NULL != p_results);
    const bool do_average = (NULL != p_avgvalue);

    ////////////////////////////////////////////////////////////////////////////
    const unsigned int numEvents = events.size();
    unsigned int eventNo = firstEventNo;
    unsigned int sampleNo = 0;
    double average = 0;

    ////////////////////////////////////////////////////////////////////////////

    double firstStamp = 0;
    uint32_t numValidStamps = 0;

    while (eventNo < numEvents)
    {
        if (events[eventNo].first & event1)
        {
            firstStamp = events[eventNo].second;
            numValidStamps++;

            eventNo++;

            break;
        }
        eventNo++;
    }

    while (eventNo < numEvents && sampleNo < numSamples)
    {
        double secondStamp = 0;

        while (eventNo < numEvents)
        {
            if (events[eventNo].first & event1)
            {
                secondStamp = events[eventNo].second;
                numValidStamps++;

                eventNo++;

                break;
            }
            eventNo++;
        }

        if (numValidStamps == 2)
        {
            double delta = secondStamp - firstStamp;

            firstStamp = secondStamp;
            numValidStamps--;

            if (sampleNo < numSamples)
            {
                if (do_samples) p_results[sampleNo] = delta / prescaler;
                if (do_average) average += delta / prescaler;

                sampleNo++;
            }
        }
    }

    uint32_t invalidSampleNo = sampleNo;
    if (do_samples)
    {
        sampleNo = invalidSampleNo;
        while (sampleNo < numSamples)
        {
            p_results[sampleNo] = invalidValue;
            sampleNo++;
        }
    }

    if (do_average)
    {
        sampleNo = invalidSampleNo;
        if (sampleNo > 0)
            *p_avgvalue = average / sampleNo;
        else
            *p_avgvalue = invalidValue;
    }
}

static void HandleDelay(const Events& events, const Events& events_RefPin, uint32_t firstEventNo, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue)
{
    FUNCTION_NAME;

    const bool do_samples = (NULL != p_results);
    const bool do_average = (NULL != p_avgvalue);

    ////////////////////////////////////////////////////////////////////////////
    const unsigned int numEvents = events.size();
    unsigned int eventNo = firstEventNo;
    unsigned int sampleNo = 0;
    double average = 0;

    while (eventNo < numEvents && sampleNo < numSamples)
    {
        double delta = events[eventNo].second - events_RefPin[eventNo].second;
        eventNo++;

        if (sampleNo < numSamples)
        {
            if (do_samples) p_results[sampleNo] = delta;
            if (do_average) average += delta;

            sampleNo++;
        }
    }

    uint32_t invalidSampleNo = sampleNo;

    if (do_samples)
    {
        sampleNo = invalidSampleNo;
        while (sampleNo < numSamples)
        {
            p_results[sampleNo] = invalidValue;
            sampleNo++;
        }
    }

    if (do_average)
    {
        sampleNo = invalidSampleNo;
        if (sampleNo > 0)
            *p_avgvalue = average / sampleNo;
        else
            *p_avgvalue = invalidValue;
    }
}
uint32_t transactionCounter;
}

////////////////////////////////////////////////////////////////////////////////
//  Unsupported
////////////////////////////////////////////////////////////////////////////////
#if INCLUDE_UNSUPPORTED_API == 1
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_RANGE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX1_TMU_PR_RANGE_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

};

////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_RANGE_VMAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    GX1_TMU_PR_RANGE_VMAX(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }

    virtual void GetConstraints(double& mini, double& maxi) const;
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_RANGE_VMIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    GX1_TMU_PR_RANGE_VMIN(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }

    virtual void GetConstraints(double& mini, double& maxi) const;
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_RANGE_IMAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    GX1_TMU_PR_RANGE_IMAX(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }

    virtual void GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const;
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_RANGE_IMIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    GX1_TMU_PR_RANGE_IMIN(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }

    virtual void GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const;
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

//-------------------------------------------------------------------------------------------------------
// TMU.SetRange()
//-------------------------------------------------------------------------------------------------------
bool GX1_TMU_PR_RANGE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const //
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetRange() is not supported on GX1");
    return false;
}

void GX1_TMU_PR_RANGE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetRange() is not supported on GX1");

}

//-------------------------------------------------------------------------------------------------------
// GX1_TMU_PR_RANGE_VMAX
//-------------------------------------------------------------------------------------------------------
void GX1_TMU_PR_RANGE_VMAX::GetConstraints(double& mini, double& maxi) const //
{
    mini = 0;
    maxi = 0;
}

void GX1_TMU_PR_RANGE_VMAX::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetRangeMax()() is not supported on GX1");
}

//-------------------------------------------------------------------------------------------------------
// GX1_TMU_PR_RANGE_VMIN
//-------------------------------------------------------------------------------------------------------
void GX1_TMU_PR_RANGE_VMIN::GetConstraints(double& mini, double& maxi) const //
{
    mini = 0;
    maxi = 0;
}

void GX1_TMU_PR_RANGE_VMIN::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetRangeMin() is not supported on GX1");
}

//-------------------------------------------------------------------------------------------------------
// GX1_TMU_PR_RANGE_IMAX
//-------------------------------------------------------------------------------------------------------
void GX1_TMU_PR_RANGE_IMAX::GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const //
{
    mini = 0;
    maxi = 0;
}

void GX1_TMU_PR_RANGE_IMAX::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetRangeMax() is not supported on GX1");
}

//-------------------------------------------------------------------------------------------------------
// GX1_TMU_PR_RANGE_IMIN
//-------------------------------------------------------------------------------------------------------
void GX1_TMU_PR_RANGE_IMIN::GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const //
{
    mini = 0;
    maxi = 0;
}

void GX1_TMU_PR_RANGE_IMIN::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetRangeMin() is not supported on GX1");
}

////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_LEVEL_STATE: public UTL_PROPERTY_INT_PM1D
{
public:
    GX1_TMU_PR_LEVEL_STATE(int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_INT_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }
};

class GX1_TMU_PR_VOH: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    GX1_TMU_PR_VOH(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }

    virtual void GetConstraints(double& min, double& max) const //
    {
        min = 0;
        max = 0;
    }

    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetVoh() is not supported on GX1");
    }

};

class GX1_TMU_PR_VOH_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    GX1_TMU_PR_VOH_HYST(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }

    virtual void GetConstraints(double& min, double& max) const //
    {
        min = 0;
        max = 0;
    }
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetVohHysteresis() is not supported on GX1");
    }
};

class GX1_TMU_PR_VOL: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    GX1_TMU_PR_VOL(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }

    virtual void GetConstraints(double& min, double& max) const //
    {
        min = 0;
        max = 0;
    }

    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetVol() is not supported on GX1");
    }
};

class GX1_TMU_PR_VOL_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    GX1_TMU_PR_VOL_HYST(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }

    virtual void GetConstraints(double& min, double& max) const //
    {
        min = 0;
        max = 0;
    }
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetVolHysteresis() is not supported on GX1");
    }
};

class GX1_TMU_PR_IOH: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    GX1_TMU_PR_IOH(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }

    virtual void GetConstraints(double& min, double& max) const //
    {
        min = 0;
        max = 0;
    }
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetIoh() is not supported on GX1");
    }
};

class GX1_TMU_PR_IOH_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    GX1_TMU_PR_IOH_HYST(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }

    virtual void GetConstraints(double& min, double& max) const //
    {
        min = 0;
        max = 0;
    }
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetIohHysteresis() is not supported on GX1");
    }
};

class GX1_TMU_PR_IOL: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    GX1_TMU_PR_IOL(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }

    virtual void GetConstraints(double& min, double& max) const //
    {
        min = 0;
        max = 0;
    }
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetIol() is not supported on GX1");
    }
};

class GX1_TMU_PR_IOL_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    GX1_TMU_PR_IOL_HYST(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }

    virtual void GetConstraints(double& min, double& max) const //
    {
        min = 0;
        max = 0;
    }
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetIolHysteresis() is not supported on GX1");
    }
};

class GX1_TMU_PR_VTRIG: public UTL_PROPERTY_FLOAT_PM1D
{

public:

    GX1_TMU_PR_VTRIG(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :

            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0.0)
    {
    }

    void GetConstraints(double& min, double& max) const //
    {
        min = 0;
        max = 0;
    }

    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetVtrig() is not supported on GX1");
    }

};

class GX1_TMU_PR_VTRIG_HYST: public UTL_PROPERTY_FLOAT_PM1D
{

public:

    GX1_TMU_PR_VTRIG_HYST(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :

            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0.0)
    {
    }

    void GetConstraints(double& min, double& max) const //
    {
        min = 0;
        max = 0;
    }

    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetVtrigHysteresis() is not supported on GX1");
    }

};

class GX1_TMU_PR_VLEVELS_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX1_TMU_PR_VLEVELS_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

private:

};

class GX1_TMU_PR_ILEVELS_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX1_TMU_PR_ILEVELS_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

private:
};
//-----------------------------------------------------------------------------------------
// GX1_TMU_PR_VLEVELS_SETUP
//-----------------------------------------------------------------------------------------
GX1_TMU_PR_VLEVELS_SETUP::GX1_TMU_PR_VLEVELS_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
}

bool GX1_TMU_PR_VLEVELS_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const //
{
    const UTL_TMU_VLEVELS_STRUCT& st = static_cast<const UTL_TMU_VLEVELS_STRUCT&>(value);

    // Call the validate methods of the atomic properties.
    // Note that this should be done through the Property Manager so that it can save the values
    // into the property cache in the event of data entry when the Write method will not be called.

    bool success = false;

    switch (st.Task)
    {
        case UTL_TMU_VOH_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetVoh() is not supported on GX1");
        break;
        case UTL_TMU_VOH_HYST_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetVoh() is not supported on GX1");
        break;

        case UTL_TMU_VOL_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetVol() is not supported on GX1");
        break;

        case UTL_TMU_VOL_HYST_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetVol() is not supported on GX1");
        break;

        case UTL_TMU_VOHVOL_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetVohVol() is not supported on GX1");
        break;

        case UTL_TMU_VOHVOL_HYST_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetVohVol() is not supported on GX1");
        break;

        case UTL_TMU_VTRIG_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetVtrig() is not supported on GX1");
        break;
        case UTL_TMU_VTRIG_HYST_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetVtrig() is not supported on GX1");
        break;

        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (TMU VLEVELS SETUP Validate)", NO_SITES, IntS(st.Task), __FILE__, __LINE__);
        break;
    }

    return success;
}

void GX1_TMU_PR_VLEVELS_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_VLEVELS_STRUCT& st = static_cast<const UTL_TMU_VLEVELS_STRUCT&>(value);

    switch (st.Task)
    {
        case UTL_TMU_VOH_TASK:
            break;
        case UTL_TMU_VOL_TASK:
            break;
        case UTL_TMU_VOHVOL_TASK:
            break;
        default:
            break;
    }
}

class GX1_TMU_PR_TEST_STATE: public UTL_PROPERTY_ENUM_PM1D<TM_RESULT>
{
public:
    GX1_TMU_PR_TEST_STATE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    :
            UTL_PROPERTY_ENUM_PM1D<TM_RESULT>(propertyId, usageFlags, maxChannels, TM_PASS)
    {
        AddConstraint(TM_PASS);
        AddConstraint(TM_FAIL);
    }
};

class GX1_TMU_PR_MUX_MODE: public UTL_PROPERTY_ENUM_PM1D<TMU_MUX_MODE>
{
public:
    GX1_TMU_PR_MUX_MODE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    :
            UTL_PROPERTY_ENUM_PM1D<TMU_MUX_MODE>(propertyId, usageFlags, maxChannels, TMU_NON_MUXED)
    {
        AddConstraint(TMU_NON_MUXED);
        AddConstraint(TMU_DUAL_MUXED);
    }

    virtual void Read(const utl_IPinML& pins, TMUMuxModeM1D& value)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetMuxMode() is not supported on GX1");
    }
};

//-----------------------------------------------------------------------------------------
// GX1_TMU_PR_ILEVELS_SETUP
//-----------------------------------------------------------------------------------------
GX1_TMU_PR_ILEVELS_SETUP::GX1_TMU_PR_ILEVELS_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
}

bool GX1_TMU_PR_ILEVELS_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const //
{
    const UTL_TMU_ILEVELS_STRUCT& st = static_cast<const UTL_TMU_ILEVELS_STRUCT&>(value);

    bool success = false;

    switch (st.Task)
    {
        case UTL_TMU_IOH_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetIoh() is not supported on GX1");
        break;
        case UTL_TMU_IOL_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetIol() is not supported on GX1");
        break;
        case UTL_TMU_IOHIOL_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetIohIol() is not supported on GX1");
        break;

        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (ILEVELS SETUP Validate)", NO_SITES, IntS(st.Task), __FILE__, __LINE__);
        break;

    }
    return success;
}

void GX1_TMU_PR_ILEVELS_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_ILEVELS_STRUCT& st = static_cast<const UTL_TMU_ILEVELS_STRUCT&>(value);

    switch (st.Task)
    {
        case UTL_TMU_IOH_TASK:
            break;
        case UTL_TMU_IOL_TASK:
            break;
        case UTL_TMU_IOHIOL_TASK:
            break;
        default:
            break;
    }
}

class GX1_TMU_PR_CMP_VSTATE: public UTL_PROPERTY_ENUM_PM1D<TMU_CMP_STATE>
{
public:
    GX1_TMU_PR_CMP_VSTATE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_ENUM_PM1D<TMU_CMP_STATE>(propertyId, usageFlags, maxChannels, TMU_CMP_STATE_LOW)
    {
    }

    virtual void Read(const utl_IPinML& pins, TMUCMPStateM1D& invalue);

private:
};

//---------------------------------------------------------------------------------------------
// GX1_TMU_PR_CMP_VSTATE
//---------------------------------------------------------------------------------------------
void GX1_TMU_PR_CMP_VSTATE::Read(const utl_IPinML& pins, TMUCMPStateM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.ReadCompareState() is not supported on GX1");
}

class GX1_TMU_PR_CMP_ISTATE: public UTL_PROPERTY_ENUM_PM1D<TMU_CMP_STATE>
{
public:
    GX1_TMU_PR_CMP_ISTATE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_ENUM_PM1D<TMU_CMP_STATE>(propertyId, usageFlags, maxChannels, TMU_CMP_STATE_LOW)
    {
    }

    virtual void Read(const utl_IPinML& pins, TMUCMPStateM1D& invalue);

private:

};

//---------------------------------------------------------------------------------------------
// GX1_TMU_PR_CMP_ISTATE
//---------------------------------------------------------------------------------------------
void GX1_TMU_PR_CMP_ISTATE::Read(const utl_IPinML& pins, TMUCMPStateM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.ReadCompareState() is not supported on GX1");
}

//---------------------------------------------------------------------------------------------
// GX1_TMU_PR_TEST_CMP_SETUP
//---------------------------------------------------------------------------------------------

class GX1_TMU_PR_TEST_CMP_SETUP: public UTL_PROPERTY_STRUCT_PINML
{

public:
    GX1_TMU_PR_TEST_CMP_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    :
            UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {
    }

    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

void GX1_TMU_PR_TEST_CMP_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_TEST_CMP_STRUCT& st = static_cast<const UTL_TMU_TEST_CMP_STRUCT&>(value);

    switch (st.Type)
    {
        case TMU_CMP_VOLTAGE:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.TestCompareState() is not supported on GX1");
        break;

        case TMU_CMP_CURRENT:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.TestCompareState() is not supported on GX1");
        break;

        default:
            break;
    }
}

class GX1_TMU_PR_FILTER_SETUP: public UTL_PROPERTY_STRUCT_PINML
{

public:

    GX1_TMU_PR_FILTER_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const //
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetFilter() is not supported on GX1");
        return false;
    }

    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetFilter() is not supported on GX1");
    }

};

class GX1_TMU_PR_FILTER_TYPE: public UTL_PROPERTY_ENUM_PM1D<TMU_FILTER_TYPE>
{
public:

    GX1_TMU_PR_FILTER_TYPE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_ENUM_PM1D<TMU_FILTER_TYPE>(propertyId, usageFlags, maxChannels, TMU_FILTER_BYPASS)
    {
        AddConstraint(TMU_FILTER_BYPASS);
        AddConstraint(TMU_FILTER_LOW_PASS);
    }

    virtual void Read(const utl_IPinML& pins, TMUFilterTypeM1D& value)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetFilterType() is not supported on GX1");
    }
};

class GX1_TMU_PR_FILTER_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:

    GX1_TMU_PR_FILTER_FREQUENCY(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0.0)
    {
    }

    void GetConstraints(double& min, double& max) const //
    {
        min = 0;
        max = 0;
    }

    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetFilterFrequency() is not supported on GX1");
    }
};

class GX1_TMU_PR_MEASURE_MODE: public UTL_PROPERTY_ENUM_PM1D<TMU_MEASURE_MODE>
{
public:
    GX1_TMU_PR_MEASURE_MODE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void Write(const utl_IPinML& pins, const EnumM1D<TMU_MEASURE_MODE>& value);
    virtual void Read(const utl_IPinML& pins, EnumM1D<TMU_MEASURE_MODE>& value)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetMeasureMode() is not supported on GX1");
    }
private:

};

// TODO: set default to -1 for now since the VI driver sets it by default to now connected
GX1_TMU_PR_MEASURE_MODE::GX1_TMU_PR_MEASURE_MODE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
:
        UTL_PROPERTY_ENUM_PM1D<TMU_MEASURE_MODE>(propertyId, usageFlags, maxChannels, TMU_MEASURE_VOLTAGE)
{
    AddConstraint(TMU_MEASURE_VOLTAGE);
    AddConstraint(TMU_MEASURE_CURRENT);
}

void GX1_TMU_PR_MEASURE_MODE::Write(const utl_IPinML& pins, const EnumM1D<TMU_MEASURE_MODE>& value)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetMeasureMode() is not supported on GX1");
}

#endif
////////////////////////////////////////////////////////////////////////////////
//   Supported
////////////////////////////////////////////////////////////////////////////////
enum
{
    TMU_CONNECTED = 1,
    TMU_STARTED = 2,
};

////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_MEASUREDELAY_REF_PGID: public UTL_PROPERTY_INT_PM1D
{
public:
    GX1_TMU_PR_MEASUREDELAY_REF_PGID(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_INT_PM1D((int) propertyId, usageFlags, maxChannels, -2)
    {
    }
};

//------------------------------------------------------------------------------
static GX1_TMU_PR_MEASUREDELAY_REF_PGID* Gx1TmuPRMeasureDelayRefPgid;

////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_STATE: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    GX1_TMU_PR_STATE(int maxChannels) :
            UTL_PROPERTY_UNSIGNED_PM1D(0, UTL_PROPERTY_CACHE_ONLY, maxChannels, 0)
    {
    }
};

//------------------------------------------------------------------------------
static GX1_TMU_PR_STATE *Gx1TmuPRState;

////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CONNECT_PATH>
{
public:
    GX1_TMU_PR_CONNECT_PATH(TMU_PR propertyId, int maxChannels) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CONNECT_PATH>(propertyId, (UTL_PROPERTY_DESCRIPTION) UTL_PROPERTY_CACHE_ONLY, maxChannels, UTL::TMU_DISCONNECTED)
    {
        AddConstraint(TMU_DIGITAL_TO_DUT);
        AddConstraint(TMU_DISCONNECTED);
    }
    virtual void Read(const utl_IPinML& pins, TMUConnectPathM1D& value)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetConnectPath() is not supported on GX1");
    }
};

//------------------------------------------------------------------------------
static GX1_TMU_PR_CONNECT_PATH *Gx1TmuPRConnectPath;
static GX1_TMU_PR_CONNECT_PATH *Gx1TmuPRSavedConnectPath;

////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX1_TMU_PR_CONNECT_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {
    }

    ////////////////////////////////////////////////////////////////////////////////
    bool ValidateImpl(const UTL_GENERIC_STRUCT& value) const;
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const; //
 
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void Connect(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void Disconnect(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

private:
};

static GX1_TMU_PR_CONNECT_SETUP* Gx1TmuPrConnectSetup;

////////////////////////////////////////////////////////////////////////////////
bool GX1_TMU_PR_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const //
{
    return ValidateImpl(value);
}


////////////////////////////////////////////////////////////////////////////////
bool GX1_TMU_PR_CONNECT_SETUP::ValidateImpl(const UTL_GENERIC_STRUCT& value) const    //
{
    bool result = false;
    const UTL_TMU_CONNECT_STRUCT& st = static_cast<const UTL_TMU_CONNECT_STRUCT&>(value);

    DigitalPatternStatusM patternStatus(DIGITAL_PATTERN_IDLE);
    UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetPropertyManager()->ReadProperty(DIGITAL_PR_PB_PAT_STAT, patternStatus, (DigitalPatternStatusM) UTL_VOID);


    switch (st.Task)
    {
        case UTL_TMU_DISCONNECT_TASK:  //

            if (patternStatus.AnyEqual(DIGITAL_PATTERN_RUNNING))
            {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "On GX instruments TMU.Disconnect() must be called when pattern is not running");
                return false;
            }

            result = true;
        break;

        case UTL_TMU_CONNECT_TASK:  //

            if (patternStatus.AnyEqual(DIGITAL_PATTERN_RUNNING))
            {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "On GX instruments TMU.Connect() must be called when pattern is not running");
                return false;
            }

            result = true;
        break;

        case UTL_TMU_CONNECT_NUM:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "Unsupported TMU CONNECT_SETUP");
        break;

        default:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "Unsupported TMU CONNECT_SETUP");
        break;
    }

    return result;
}

////////////////////////////////////////////////////////////////////////////////
void GX1_TMU_PR_CONNECT_SETUP::Connect(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;

    const UTL_TMU_CONNECT_STRUCT& st = static_cast<const UTL_TMU_CONNECT_STRUCT&>(value);

    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    for (utl_IPinMLIter it = pins.Begin(); !it.End(); ++it)
    {
        int instance = it->GetInstance();
        uint32_t tmuState = Gx1TmuPRState->GetCache(instance);

        if (!(tmuState & TMU_CONNECTED))
        {
            Gx1TmuPRState->SetCache(instance, TMU_CONNECTED);
            Gx1TmuPRConnectPath->SetCache(instance, st.Path);
        }
    }

    for (SegmentRsrcIter it(pins.GetFilteredTesterBusResource()); !it.atEnd(); ++it)
    {
        reg.setResource(*it);
        reg.write(PSR_MODE_STB, PSR_MODE_STB_TSU_WE | PSR_MODE_STB_TSU);
    }
}

////////////////////////////////////////////////////////////////////////////////
void GX1_TMU_PR_CONNECT_SETUP::Disconnect(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{

    FUNCTION_NAME;

    const UTL_TMU_CONNECT_STRUCT& st = static_cast<const UTL_TMU_CONNECT_STRUCT&>(value);

    Register& reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    for (utl_IPinMLIter it = pins.Begin(); !it.End(); ++it)
    {
        int instance = it->GetInstance();

        uint32_t tmuState = Gx1TmuPRState->GetCache(instance);

        if (tmuState & TMU_CONNECTED)
        {
            Gx1TmuPRState->SetCache(instance, 0);
            Gx1TmuPRConnectPath->SetCache(instance, TMU_DISCONNECTED);
        }
    }

    for (SegmentRsrcIter it(pins.GetFilteredTesterBusResource()); !it.atEnd(); ++it)
    {
        reg.setResource(*it);
        reg.write(PSR_MODE_STB, PSR_MODE_STB_TSU_WE);
        GX_TmuHwAccess::setPrescaler(reg, 1);    // restore prescaler, set in TG_MODE_STB register, to its default value.
    }
}

////////////////////////////////////////////////////////////////////////////////
void GX1_TMU_PR_CONNECT_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_CONNECT_STRUCT& st = static_cast<const UTL_TMU_CONNECT_STRUCT&>(value);

    switch (st.Task)
    {
        case UTL_TMU_CONNECT_TASK:
            Connect(pins, value);
        break;

        case UTL_TMU_DISCONNECT_TASK:
            Disconnect(pins, value);
        break;
    };
}

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_TRIGGER_TYPE: public UTL_PROPERTY_ENUM_PM1D<TMU_TRIGGER_TYPE>
{
public:
    GX1_TMU_PR_TRIGGER_TYPE(int maxResourcesPerBucket) :
            UTL_PROPERTY_ENUM_PM1D<TMU_TRIGGER_TYPE>(
                                                     TMU_PR_TRIGGER_TYPE,
                                                     UTL_PROPERTY_CACHE_ONLY,
                                                     maxResourcesPerBucket,
                                                     TMU_TRIGGER_IMMEDIATE)
    {
        AddConstraint(TMU_TRIGGER_IMMEDIATE);
        AddConstraint(TMU_TRIGGER_ON_PIN);
        AddConstraint(TMU_TRIGGER_ON_SYNCREF);
    }
};

//------------------------------------------------------------------------------
static GX1_TMU_PR_TRIGGER_TYPE *Gx1TmuPRTriggerType;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_TRIGGER_EDGE: public UTL_PROPERTY_ENUM_PM1D<TMU_EDGE_TYPE>
{
public:
    GX1_TMU_PR_TRIGGER_EDGE(int maxResourcesPerBucket) :
            UTL_PROPERTY_ENUM_PM1D<TMU_EDGE_TYPE>(
                                                  TMU_PR_TRIGGER_EDGE,
                                                  UTL_PROPERTY_CACHE_ONLY,
                                                  maxResourcesPerBucket,
                                                  TMU_RISING_EDGE)
    {
        AddConstraint(TMU_RISING_EDGE);
        AddConstraint(TMU_FALLING_EDGE);
    }
};

//------------------------------------------------------------------------------
static GX1_TMU_PR_TRIGGER_EDGE *Gx1TmuPRTriggerEdge;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
static UTL_PROPERTY_STRING_PM1D *Gx1TmuPRTriggerSync;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_TRIGGER_SYNC_LINE: public UTL_PROPERTY_INT_PM1D
{
public:
    GX1_TMU_PR_TRIGGER_SYNC_LINE(int maxResourcesPerBucket) :
            UTL_PROPERTY_INT_PM1D(TMU_PR_TRIGGER_SYNC_LINE, UTL_PROPERTY_CACHE_ONLY,
                                  maxResourcesPerBucket,
                                  0)
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void GetConstraints(int& min, int& max) const //
    {
        min = GX1_SYNCBUS_LINE_MIN;
        max = GX1_SYNCBUS_LINE_MAX;
    }
};

//------------------------------------------------------------------------------
static GX1_TMU_PR_TRIGGER_SYNC_LINE *Gx1TmuPRTriggerSyncLine;

////////////////////////////////////////////////////////////////////////////////
// TRIGGER TIME DELAY
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_TRIGGER_TIME_DELAY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    GX1_TMU_PR_TRIGGER_TIME_DELAY(int maxResourcesPerBucket) :
            UTL_PROPERTY_FLOAT_PM1D(
                                    TMU_PR_TRIGGER_TIME_DELAY,
                                    UTL_PROPERTY_CACHE_ONLY,
                                    maxResourcesPerBucket,
                                    GX1_MIN_TRIGGER_TIME_DELAY)
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void GetConstraints(double& min, double& max) const //
    {
        min = GX1_MIN_TRIGGER_TIME_DELAY;
        max = GX1_MAX_TRIGGER_TIME_DELAY;
    }
};

//------------------------------------------------------------------------------
static GX1_TMU_PR_TRIGGER_TIME_DELAY *Gx1TmuPRTriggerTimeDelay;

////////////////////////////////////////////////////////////////////////////////
// Prescaler value derived from expected frequency - for internal usage  by Measure Period or Frequency.
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PRESCALER:
        public UTL_PROPERTY_INT_PM1D
{
public:
    GX1_TMU_PRESCALER(int maxResourcesPerBucket) :
            UTL_PROPERTY_INT_PM1D(
                                  0,
                                  UTL_PROPERTY_CACHE_ONLY,
                                  maxResourcesPerBucket,
                                  1)
    {
    }
};

//------------------------------------------------------------------------------
static GX1_TMU_PRESCALER *Gx1TmuPrescaler;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_TRIGGER_EVENT_DELAY: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    GX1_TMU_PR_TRIGGER_EVENT_DELAY(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }

    virtual void GetConstraints(unsigned int & min, unsigned int & max) const //
    {
        min = 0;
        max = 127;
    }
};

//------------------------------------------------------------------------------
static GX1_TMU_PR_TRIGGER_EVENT_DELAY* Gx1TmuPRTriggerEventDelay;

////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_TRIGGER_DELAY_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX1_TMU_PR_TRIGGER_DELAY_SETUP() :
            UTL_PROPERTY_STRUCT_PINML(TMU_PR_TRIGGER_DELAY_SETUP, UTL_PROPERTY_WRITE_ONLY)
    {
    }
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

////////////////////////////////////////////////////////////////////////////////
bool GX1_TMU_PR_TRIGGER_DELAY_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const //
{
    FUNCTION_NAME;
    const UTL_TMU_TRIGGER_DELAY_STRUCT& st = (const UTL_TMU_TRIGGER_DELAY_STRUCT&) value;
    utl_IPinMLIter piter;

    switch (st.Task)
    {
        case UTL_TMU_TIME_DELAY_TASK:
            return (propMgr->ValidateProperty(TMU_PR_TRIGGER_TIME_DELAY, pins, st.TimeDelay));
        break;

        case UTL_TMU_EVENT_DELAY_TASK:
            return propMgr->ValidateProperty(TMU_PR_TRIGGER_EVENT_DELAY, pins, st.EventDelay);
        break;

        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (TMU.SetTriggerEventDelay)", NO_SITES, UTL_VOID, __FILE__, __LINE__);
        break;
    }
    return false;
}



////////////////////////////////////////////////////////////////////////////////
void GX1_TMU_PR_TRIGGER_DELAY_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;
    const UTL_TMU_TRIGGER_DELAY_STRUCT& st = (const UTL_TMU_TRIGGER_DELAY_STRUCT&) value;
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter time_iter(st.TimeDelay, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance = (*piter).GetInstance();
        Gx1TmuPRTriggerTimeDelay->SetCache(instance, *time_iter);
        Gx1TmuPRTriggerTimeDelay->SetCache(instance, *time_iter);
    }
}

////////////////////////////////////////////////////////////////////////////////
// PRESCALER PROPERTY
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_PRESCALER: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

    GX1_TMU_PR_PRESCALER(int maxResourcesPerBucket) :
            UTL_PROPERTY_UNSIGNED_PM1D(
                                       TMU_PR_PRESCALER,
                                       UTL_PROPERTY_CACHE_ONLY,
                                       maxResourcesPerBucket,
                                       1)
    {
    }
    ////////////////////////////////////////////////////////////////////////////
    void GetConstraints(unsigned int& min, unsigned int& max) const //
    {
        min = 1;
        max = 8;
    }
};

//------------------------------------------------------------------------------
static GX1_TMU_PR_PRESCALER *Gx1TmuUserPrescaler;

////////////////////////////////////////////////////////////////////////////////
//  TRIGGER SETUP
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_TRIGGER_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX1_TMU_PR_TRIGGER_SETUP() :
            UTL_PROPERTY_STRUCT_PINML(
                                      TMU_PR_TRIGGER_SETUP,
                                      UTL_PROPERTY_WRITE_ONLY)
    {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

////////////////////////////////////////////////////////////////////////////////
bool GX1_TMU_PR_TRIGGER_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const //
{
    FUNCTION_NAME;
    const UTL_TMU_TRIGGER_STRUCT& st = (const UTL_TMU_TRIGGER_STRUCT&) value;

    if (st.Task == UTL_TMU_TRIGGER_TASK)
    {
        if (!propMgr->ValidateProperty(TMU_PR_TRIGGER_TYPE, pins, TMUTriggerTypeM1D(pins.GetNumPins(), TMUTriggerTypeM(st.Type))) ||
                !propMgr->ValidateProperty(TMU_PR_TRIGGER_EDGE, pins, TMUEdgeTypeM1D(pins.GetNumPins(), TMUEdgeTypeM(st.Edge))))
            return false;
    }
    else
    {
        // UTL_TMU_TRIGGER_ON_SYNC_TASK
        if ((st.Type != TMU_TRIGGER_ON_SYNCREF) || !propMgr->ValidateProperty(TMU_PR_TRIGGER_SYNC_LINE, pins, st.SyncRefLine)) return false;
    }
    return true;
}


////////////////////////////////////////////////////////////////////////////////
void GX1_TMU_PR_TRIGGER_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;
    const UTL_TMU_TRIGGER_STRUCT& st = (const UTL_TMU_TRIGGER_STRUCT&) value;
    utl_IPinMLIter piter;
    utl_IPinML triggerPins;

    triggerPins = UTL_GetInternalPinML(st.TriggerPins);
    triggerPins.SetFilter(GX1_TMU_DRIVER::GetGXHWAttrFilter());

    if (st.Task == UTL_TMU_TRIGGER_TASK)
    {

        for (piter = pins.Begin(); !piter.End(); ++piter)
        {
            int instance = (*piter).GetInstance();
            Gx1TmuPRTriggerType->SetCache(instance, st.Type);
            Gx1TmuPRTriggerEdge->SetCache(instance, st.Edge);
        }

        if (triggerPins.Valid()) 
        {
            for (piter = triggerPins.Begin(); !piter.End(); ++piter)
            {
                int instance = (*piter).GetInstance();
                Gx1TmuPRTriggerType->SetCache(instance, st.Type);
                Gx1TmuPRTriggerEdge->SetCache(instance, st.Edge);
            }
        }
    }
    else
    {
        // UTL_TMU_TRIGGER_ON_SYNC_TASK:
        utl_IRIntM1DIter syncLineItr(st.SyncRefLine, piter);
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            int instance = (*piter).GetInstance();
            Gx1TmuPRTriggerType->SetCache(instance, st.Type);
            Gx1TmuPRTriggerSync->SetCache(instance, st.SyncRef);
            Gx1TmuPRTriggerSyncLine->SetCache(instance, *syncLineItr);
        }
    }
}

/******************************************************************************\
| Measure Section                                                              |
 |                                                                              |
 \******************************************************************************/

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    GX1_TMU_PR_INVALID_MEASURE_VALUE(int maxResourcesPerBucket) :
            UTL_PROPERTY_FLOAT_PM1D(
                                    TMU_PR_INVALID_MEASURE_VALUE,
                                    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE),
                                    maxResourcesPerBucket,
                                    UTL_FAIL_VALUE)
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void GetConstraints(double& min, double& max) const //
    {
        min = -DBL_MAX;
        max = DBL_MAX;
    }
};

//------------------------------------------------------------------------------
static GX1_TMU_PR_INVALID_MEASURE_VALUE *Gx1TmuPRInvalidMeasureValue;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_MEASURE_TYPE: public UTL_PROPERTY_ENUM_PM1D<TMU_MEASURE_TYPE>
{
public:
    GX1_TMU_PR_MEASURE_TYPE(int maxResourcesPerBucket) :
            UTL_PROPERTY_ENUM_PM1D<TMU_MEASURE_TYPE>(
                                                     TMU_PR_MEASURE_TYPE,
                                                     UTL_PROPERTY_CACHE_ONLY,
                                                     maxResourcesPerBucket,
                                                     TMU_MEASURE_FREQUENCY)
    {
        AddConstraint(TMU_MEASURE_FREQUENCY);
        AddConstraint(TMU_MEASURE_DUTY_CYCLE);
        AddConstraint(TMU_MEASURE_PERIOD);
        AddConstraint(TMU_MEASURE_DELAY);
        AddConstraint(TMU_MEASURE_RISE_TIME);
        AddConstraint(TMU_MEASURE_FALL_TIME);
        AddConstraint(TMU_MEASURE_DIGITIZED);
        AddConstraint(TMU_MEASURE_PULSE_WIDTH);
        AddConstraint(TMU_MEASURE_FREQUENCY_COUNTER);
    }
};

//------------------------------------------------------------------------------
static GX1_TMU_PR_MEASURE_TYPE *Gx1TmuPRMeasureType;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_READ_STATUS: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_STATUS>
{
public:
    GX1_TMU_PR_READ_STATUS(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TMU_STATUS>(TMU_PR_READ_STATUS, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, TMU_STATUS_IDLE)
    {
        AddConstraint(UTL::TMU_STATUS_BUSY);
        AddConstraint(UTL::TMU_STATUS_MEASURING);
        AddConstraint(UTL::TMU_STATUS_OVERFLOW);
        AddConstraint(UTL::TMU_STATUS_IDLE);
    }

    virtual void Read(const utl_IPinML& pins, TMUStatusM1D& invalue);
};

void GX1_TMU_PR_READ_STATUS::Read(const utl_IPinML& pins, TMUStatusM1D& value)
{
    if (pins.GetNumPins() > value.GetSize(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Results array is not large enough to hold all the results from the pin selection.", *propMgr->GetCurrentPins(), NO_SITES, IntS(value.GetSize(0)), __FILE__, __LINE__);
        return;
    }

    utl_IPinMLIter piter;
    utl_IRWEnumM1DIter viter(value, piter);

    Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());

    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        reg.setResource((*piter).GetTesterBusResourceItem());

        TMU_STATUS tmuStatus = TMU_STATUS_IDLE;

#if 1
        if (TMU_MEASURE_FREQUENCY_COUNTER == Gx1TmuPRMeasureType->GetCache(instance))
        {

            uint32_t tmuFreqCsr = reg.read(TM_FREQ_CSR);
            uint32_t tmuFreqCtr = reg.read(TM_FREQ_CTR);

            if (tmuFreqCtr & TM_FREQ_CTR_OVF)
            {
                if (tmuFreqCsr & TM_FREQ_CSR_BSY)
                    tmuStatus = TMU_STATUS_OVERFLOW;
            }
            else if (tmuFreqCsr & TM_FREQ_CSR_ARMD)
            {
                if (tmuFreqCsr & TM_FREQ_CSR_BSY)
                    tmuStatus = TMU_STATUS_MEASURING;
                else
                    tmuStatus = TMU_STATUS_BUSY;
            }
            else if (tmuFreqCsr & TM_FREQ_CSR_BSY)
            {
                tmuStatus = TMU_STATUS_MEASURING;
            }
        }
        else
        {

            uint32_t tsuMode = reg.read(TM_TSU_MODE);
            uint32_t tsuCsr = reg.read(TM_TSU_CSR);

            uint32_t numSamples = (tsuMode && TM_TSU_MODE_ADR) >> TM_TSU_MODE_ADR_OFFSET;
            uint32_t maxSamlpes = (tsuMode && TM_TSU_MODE_REQS) >> TM_TSU_MODE_REQS_OFFSET;

            if (numSamples < maxSamlpes)
            {
                if (tsuCsr & TM_TSU_CSR_BSY)
                    tmuStatus = TMU_STATUS_MEASURING;
            }
        }
#endif
        (*viter) = tmuStatus;
    }
}

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_COMPARATOR: public UTL_PROPERTY_ENUM_PM1D<TMU_COMPARATOR>
{
public:
    GX1_TMU_PR_COMPARATOR(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
            UTL_PROPERTY_ENUM_PM1D<TMU_COMPARATOR>(propertyId, usageFlags, maxResourcesPerBucket, TMU_CMP_HIGH)
    {
        AddConstraint(TMU_CMP_HIGH);
        AddConstraint(TMU_CMP_LOW);
    }
};

//------------------------------------------------------------------------------
static GX1_TMU_PR_COMPARATOR *Gx1TmuPRStartCmp;
static GX1_TMU_PR_COMPARATOR *Gx1TmuPRStopCmp;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_EDGE: public UTL_PROPERTY_ENUM_PM1D<TMU_EDGE_TYPE>
{
public:
    GX1_TMU_PR_EDGE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
            UTL_PROPERTY_ENUM_PM1D<TMU_EDGE_TYPE>(propertyId, usageFlags, maxResourcesPerBucket, TMU_RISING_EDGE)
    {
        AddConstraint(TMU_RISING_EDGE);
        AddConstraint(TMU_FALLING_EDGE);
    }
};

//------------------------------------------------------------------------------
static GX1_TMU_PR_EDGE *Gx1TmuPRStartEdge;
static GX1_TMU_PR_EDGE *Gx1TmuPRStopEdge;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    GX1_TMU_PR_SAMPLES(int maxResourcesPerBucket) :
            UTL_PROPERTY_UNSIGNED_PM1D(
                                       TMU_PR_SAMPLES,
                                       UTL_PROPERTY_CACHE_ONLY,
                                       maxResourcesPerBucket,
                                       1)
    {
    }
    void GetConstraints(unsigned int & min, unsigned int& max) const //
    {
        min = 1;
        max = GX1_TMU_MAX_SAMPLES;
    }
};

//------------------------------------------------------------------------------
static GX1_TMU_PR_SAMPLES *Gx1TmuPRSamples;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_DIGITIZE_MODE: public UTL_PROPERTY_ENUM_PM1D<TMU_DIGITIZE_MODE>
{
public:
    GX1_TMU_PR_DIGITIZE_MODE(int maxResourcesPerBucket) :
            UTL_PROPERTY_ENUM_PM1D<TMU_DIGITIZE_MODE>(
                                                      TMU_PR_DIGITIZE_MODE,
                                                      UTL_PROPERTY_CACHE_ONLY,
                                                      maxResourcesPerBucket,
                                                      TMU_DIGITIZE_ABSOLUTE)
    {
        AddConstraint(TMU_DIGITIZE_ABSOLUTE);
        AddConstraint(TMU_DIGITIZE_RELATIVE);
    }
};

//------------------------------------------------------------------------------
static GX1_TMU_PR_DIGITIZE_MODE *Gx1TmuPRDigitizeMode;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX1_TMU_PR_MEASURE_SETUP() :
            UTL_PROPERTY_STRUCT_PINML(TMU_PR_MEASURE_SETUP, UTL_PROPERTY_WRITE_ONLY)
    {
    }
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

////////////////////////////////////////////////////////////////////////////////
#if 1
bool GX1_TMU_PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const //
{
    FUNCTION_NAME;
    bool result = true;

    const UTL_TMU_MEASURE_STRUCT& st = (const UTL_TMU_MEASURE_STRUCT&) value;
    utl_IPinMLIter piter;
    int numpins = pins.GetNumPins();

    switch (st.Task)
    {
        ////////////////////////////////////////////////////////////////////////
        case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK: //
        case UTL_TMU_MEASURE_RISETIME_TASK: //
        case UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK: //
        case UTL_TMU_MEASURE_FALLTIME_TASK: //
            if (st.Samples.Valid()) result &= propMgr->ValidateProperty(TMU_PR_SAMPLES, pins, st.Samples);
        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_MEASURE_PERIOD_TASK: //
        case UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK: //
        case UTL_TMU_MEASURE_FREQUENCY_TASK: //
        case UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK: //

            if (st.Samples.Valid()) result &= propMgr->ValidateProperty(TMU_PR_SAMPLES, pins, st.Samples);
            if (st.StartEdge.Valid()) result &= propMgr->ValidateProperty(TMU_PR_START_EDGE, pins, TMUEdgeTypeM1D(numpins, (TMU_EDGE_TYPE) st.StartEdge));

        break;
            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK: //
        case UTL_TMU_MEASURE_PULSEWIDTH_TASK: //

            if (st.Samples.Valid()) result &= propMgr->ValidateProperty(TMU_PR_SAMPLES, pins, st.Samples);
            if (st.StartEdge.Valid()) result &= propMgr->ValidateProperty(TMU_PR_START_EDGE, pins, TMUEdgeTypeM1D(numpins, TMUEdgeTypeM(st.StartEdge)));
            if (st.StartComparator.Valid()) result &= propMgr->ValidateProperty(TMU_PR_START_COMPARATOR, pins, TMUComparatorM1D(numpins, TMUComparatorM(st.StartComparator)));
            if (st.StopComparator.Valid()) result &= propMgr->ValidateProperty(TMU_PR_STOP_COMPARATOR, pins, TMUComparatorM1D(numpins, TMUComparatorM(st.StopComparator)));

        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_ATOMIC_MEASURE_DELAY_TASK: //
        case UTL_TMU_MEASURE_DELAY_TASK: //
        {
            PinML refPinsPinML = st.RefPins;
            utl_IPinML refpins = UTL_GetInternalPinML(refPinsPinML);
            uint32_t numRefPins = refpins.GetNumPins();
            refpins.SetFilter(GX1_TMU_DRIVER::GetGXHWAttrFilter());

            if (st.Samples.Valid()) result &= propMgr->ValidateProperty(TMU_PR_SAMPLES, pins, st.Samples);
            if (st.StopEdge.Valid()) result &= propMgr->ValidateProperty(TMU_PR_STOP_EDGE, pins, TMUEdgeTypeM1D(numpins, TMUEdgeTypeM(st.StopEdge)));
            if (st.StopComparator.Valid()) result &= propMgr->ValidateProperty(TMU_PR_STOP_COMPARATOR, pins, TMUComparatorM1D(numpins, TMUComparatorM(st.StopComparator)));

            if (!st.RefPins.Valid())
            {
                UTL_ReportError(UTL_ERR_INVALID_PIN, "Unknown or invalid reference pin. ", *propMgr->GetCurrentPins(), NO_SITES, st.RefPins, __FILE__, __LINE__);
                result = false;
            }

            if (st.StartEdge.Valid()) result &= propMgr->ValidateProperty(TMU_PR_START_EDGE, refpins, TMUEdgeTypeM1D(numRefPins, TMUEdgeTypeM(st.StartEdge)));
            if (st.StartComparator.Valid()) result &= propMgr->ValidateProperty(TMU_PR_START_COMPARATOR, refpins, TMUComparatorM1D(numRefPins, TMUComparatorM(st.StartComparator)));

            if (pins.GetNumPins() != st.RefPins.GetNumPins())
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Number of pins in the pin selection does not match the number of refPins provided", *propMgr->GetCurrentPins(), NO_SITES, st.RefPins, __FILE__, __LINE__);
                result = false;
            }
        }
        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_MEASURE_DUTYCYCLE_TASK: //
        case UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK: //

            if (st.Samples.Valid()) result &= propMgr->ValidateProperty(TMU_PR_SAMPLES, pins, st.Samples);
            if (st.StartEdge.Valid()) result &= propMgr->ValidateProperty(TMU_PR_START_EDGE, pins, TMUEdgeTypeM1D(numpins, (TMU_EDGE_TYPE) st.StartEdge));

        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK:  //
        case UTL_TMU_MEASURE_DIGITIZE_TASK:  //
            if (st.Samples.Valid()) result &= propMgr->ValidateProperty(TMU_PR_SAMPLES, pins, st.Samples);
            if (st.Mode.Valid()) result &= propMgr->ValidateProperty(TMU_PR_DIGITIZE_MODE, pins, TMUDigitizeModeM1D(numpins, TMU_DIGITIZE_MODE(st.Mode)));
        break;

            ////////////////////////////////////////////////////////////////////
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported TMU.SetMeasure", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            result = false;
        break;
    }
    return result;
}

#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
void GX1_TMU_PR_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;
    const UTL_TMU_MEASURE_STRUCT& st = (const UTL_TMU_MEASURE_STRUCT&) value;

    int numPins = pins.GetNumPins();

    utl_IPinMLIter piter;

    if (st.Samples.Valid())
        Gx1TmuPRSamples->SetCache(pins, st.Samples);
    else
        Gx1TmuPRSamples->SetCache(pins, UnsignedM1D(numPins, 1));

    switch (st.Task)
    {
        ////////////////////////////////////////////////////////////////////////
        case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK: //
        case UTL_TMU_MEASURE_RISETIME_TASK: //
        {
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();
                Gx1TmuPRMeasureType->SetCache(instance, st.Type);

                Gx1TmuPRStartCmp->SetCache(instance, TMU_CMP_LOW);
                Gx1TmuPRStartEdge->SetCache(instance, TMU_RISING_EDGE);

                Gx1TmuPRStopCmp->SetCache(instance, TMU_CMP_HIGH);
                Gx1TmuPRStopEdge->SetCache(instance, TMU_RISING_EDGE);
            }
        }

        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK: //
        case UTL_TMU_MEASURE_FALLTIME_TASK: //
        {
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();
                Gx1TmuPRMeasureType->SetCache(instance, st.Type);

                Gx1TmuPRStartCmp->SetCache(instance, TMU_CMP_HIGH);
                Gx1TmuPRStartEdge->SetCache(instance, TMU_FALLING_EDGE);

                Gx1TmuPRStopCmp->SetCache(instance, TMU_CMP_LOW);
                Gx1TmuPRStopEdge->SetCache(instance, TMU_FALLING_EDGE);
            }
        }

        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK: //
        case UTL_TMU_MEASURE_PULSEWIDTH_TASK:  //
        {
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();

                Gx1TmuPRMeasureType->SetCache(instance, st.Type);

                Gx1TmuPRStartCmp->SetCache(instance, st.StartComparator);
                Gx1TmuPRStartEdge->SetCache(instance, st.StartEdge);

                Gx1TmuPRStopCmp->SetCache(instance, st.StopComparator);
                if (st.StartEdge == TMU_RISING_EDGE)
                    Gx1TmuPRStopEdge->SetCache(instance, TMU_FALLING_EDGE);
                else
                    Gx1TmuPRStopEdge->SetCache(instance, TMU_RISING_EDGE);
            }
        }
        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_MEASURE_DELAY_TASK: //
        case UTL_TMU_ATOMIC_MEASURE_DELAY_TASK:  //
        {
            utl_IPinML refPins;
            refPins = UTL_GetInternalPinML(st.RefPins);
            refPins.SetFilter(GX1_TMU_DRIVER::GetGXHWAttrFilter());

            LatestRefPins = st.RefPins;

            for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
            {

                utl_IPinMLIter pinIter = pins.Begin(*siter);
                utl_IPinMLIter refIter = refPins.Begin(*siter);

                for (; !pinIter.End() && !refIter.End(); ++pinIter, ++refIter)
                {
                    int pinInstance = pinIter->GetInstance();
                    int refInstance = refIter->GetInstance();
                    const int refPgId = refIter->GetPgid();

                    Gx1TmuPRMeasureType->SetCache(pinInstance, st.Type);
                    Gx1TmuPRMeasureType->SetCache(refInstance, st.Type);

                    Gx1TmuPRStopEdge->SetCache(pinInstance, st.StopEdge);
                    Gx1TmuPRStopCmp->SetCache(pinInstance, st.StopComparator);
                    Gx1TmuPRStartEdge->SetCache(refInstance, st.StartEdge);
                    Gx1TmuPRStartCmp->SetCache(refInstance, st.StartComparator);
                    Gx1TmuPRMeasureDelayRefPgid->SetCache(pinInstance, refPgId);

                }
            }
        }
        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_MEASURE_FREQUENCY_TASK:  //
        case UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK: //
        case UTL_TMU_MEASURE_PERIOD_TASK: //
        case UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK: //
        {
            utl_IPinMLIter piter;
            utl_IRFloatM1DIter expIter(st.ExpectedFreq, piter);

            for (piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();
                Gx1TmuPRMeasureType->SetCache(instance, st.Type);
                Gx1TmuPRStartEdge->SetCache(instance, st.StartEdge);
                Gx1TmuPRStartCmp->SetCache(instance, TMU_CMP_HIGH);
                Gx1TmuPrescaler->SetCache(instance, calculatePrescaler(*expIter));
            }
        }
        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_MEASURE_DUTYCYCLE_TASK: //
        case UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK: //
        {
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();

                Gx1TmuPRMeasureType->SetCache(instance, st.Type);

                Gx1TmuPRStartEdge->SetCache(instance, st.StartEdge);
                Gx1TmuPRStartCmp->SetCache(instance, TMU_CMP_HIGH);
                Gx1TmuPRStopEdge->SetCache(instance, st.StartEdge);
                Gx1TmuPRStopCmp->SetCache(instance, TMU_CMP_HIGH);
            }
        }
        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_MEASURE_DIGITIZE_TASK: //
        case UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK: //
        {
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();

                Gx1TmuPRMeasureType->SetCache(instance, st.Type);

                Gx1TmuPRDigitizeMode->SetCache(instance, st.Mode);
                Gx1TmuPRStartEdge->SetCache(instance, st.StartEdge);
                Gx1TmuPRStartCmp->SetCache(instance, TMU_CMP_HIGH);

                if (st.StartEdge == TMU_RISING_EDGE)
                    Gx1TmuPRStopEdge->SetCache(instance, TMU_FALLING_EDGE);
                else
                    Gx1TmuPRStopEdge->SetCache(instance, TMU_RISING_EDGE);

                Gx1TmuPRStopCmp->SetCache(instance, TMU_CMP_HIGH);
            }
        }
        break;

            ////////////////////////////////////////////////////////////////////
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported TMU Measure Type (TMU.Set Measure)", NO_SITES, st.Type, __FILE__, __LINE__);
        break;
    }
}
#endif
////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_START: public UTL_PROPERTY_INT_PINML
{
public:

    GX1_TMU_PR_START() :
            UTL_PROPERTY_INT_PINML(TMU_PR_START, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE))
    {
    }

    uint32_t numSamplesMin(TMU_MEASURE_TYPE mtype);
    uint32_t numSamplesMax(TMU_MEASURE_TYPE mtype);

    bool validate(const utl_IPinML& pins);
    void setup(const utl_IPinML& pins);
    void start(const utl_IPinML& pins);

    void Write(const utl_IPinML& pins, const int& value);
    bool Validate(const utl_IPinML& pins, const int& value)
    {
        return true;
    }
};

////////////////////////////////////////////////////////////////////////////////
uint32_t GX1_TMU_PR_START::numSamplesMin(TMU_MEASURE_TYPE mtype)
{
    return 1;
}

////////////////////////////////////////////////////////////////////////////////
uint32_t GX1_TMU_PR_START::numSamplesMax(TMU_MEASURE_TYPE mtype)
{
    switch (mtype)
    {
        case TMU_MEASURE_FREQUENCY: //
        case TMU_MEASURE_PERIOD: //
            return 127;

        case TMU_MEASURE_DIGITIZED: //
        case TMU_MEASURE_DELAY: //

            return 128;

        case TMU_MEASURE_DUTY_CYCLE:
            return 63;

        case TMU_MEASURE_PULSE_WIDTH: //
        case TMU_MEASURE_RISE_TIME: //
        case TMU_MEASURE_FALL_TIME: //
            return 64;

        default:
            break;
    }
    return 128;
}

bool GX1_TMU_PR_START::validate(const utl_IPinML& pins)
{
    FUNCTION_NAME;

    TMUMeasureTypeM1D measTypeM1D;
    TMUTriggerTypeM1D trigTypeM1D;

    if (!Gx1TmuPRMeasureType->GetScalar(pins, measTypeM1D))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Different measure types set for measure pins", NO_SITES, *propMgr->GetCurrentPins(), __FILE__, __LINE__);
        return false;
    }

    if (!Gx1TmuPRTriggerType->GetScalar(pins, trigTypeM1D))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Different trigger types set for measure pins", NO_SITES, *propMgr->GetCurrentPins(), __FILE__, __LINE__);
        return false;
    }

    TMU_MEASURE_TYPE measType = measTypeM1D.GetScalarValue();

    utl_IPinMLIter piter;

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        for (piter = pins.Begin(*siter); !piter.End(); piter++)
        {
            int instance = piter->GetInstance();

            uint32_t tmuState = Gx1TmuPRState->GetCache(instance);


            if ((tmuState & TMU_CONNECTED) == 0)
            {
                std::ostringstream errmsg("");
                errmsg << "Failed to perform TMU measurement for pin " << piter->GetPinName() << ". For GX1 TMU the pins must be connected prior to the measurement. Use TMU.Connect(..., TMU_DIGITAL_TO_DUT) API to make the connection.";
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errmsg.str().c_str());
                return false;
            }


            {

                TMU_MEASURE_TYPE measType = (TMU_MEASURE_TYPE) Gx1TmuPRMeasureType->GetCache(instance);
                uint32_t numSamples = Gx1TmuPRSamples->GetCache(instance);
                uint32_t eventDelay = Gx1TmuPRTriggerEventDelay->GetCache(instance);
                uint32_t numEvents = calculateNumEvents(measType, numSamples, eventDelay);

                if (!(1 <= numEvents && numEvents <= 128))
                {
                    std::ostringstream errmsg("");
                    errmsg << "Sum of Sample count and TriggerEventDelay outside allowed range.";
                    //errmsg << "  Pin = " << piter->GetPinName();
                    errmsg << " Measure = " << TMUMeasureTypeS(measType);
                    errmsg << ", Samples = " << numSamples;
                    errmsg << ", Delay   = " << eventDelay;
                    errmsg << ", Minimum = " << numSamplesMin(measType);
                    errmsg << ", Maximum = " << numSamplesMax(measType);

                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, errmsg.str().c_str(), piter->GetPinName(), *siter, UnsignedS(eventDelay + numSamples), __FILE__, __LINE__);

                    return false;
                }

                switch (measType)
                {

                    case TMU_MEASURE_FREQUENCY:

                    break;

                    case TMU_MEASURE_DUTY_CYCLE:

                    break;

                    case TMU_MEASURE_PERIOD:

                    break;

                    case TMU_MEASURE_DELAY: //
                    {
                        int pgid = Gx1TmuPRMeasureDelayRefPgid->GetCache(instance);
                        utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, piter->GetSite());

                        if (!srec.Valid())
                        {
                            UTL_ReportError(UTL_ERR_INVALID_PIN, "Unknown or invalid reference pin, ", piter->GetPinName(), piter->GetSite(), UTL_VOID, __FILE__, __LINE__);
                            // return false;
                        }
                    }
                    break;

                    case TMU_MEASURE_RISE_TIME:

                    break;

                    case TMU_MEASURE_FALL_TIME:

                    break;

                    case TMU_MEASURE_DIGITIZED:

                    break;

                    case TMU_MEASURE_PULSE_WIDTH:

                    break;

                    case TMU_MEASURE_FREQUENCY_COUNTER:
                        break;

                    default:
                        break;
                }
            }
            Gx1TmuPRState->SetCache(instance, tmuState | TMU_STARTED);
        }
    }
    return true;
}

void GX1_TMU_PR_START::setup(const utl_IPinML& pins)
{
    FUNCTION_NAME;

    TMUMeasureTypeM1D measTypeM1D;
    TMUTriggerTypeM1D trigTypeM1D;

    Gx1TmuPRMeasureType->GetScalar(pins, measTypeM1D);
    Gx1TmuPRTriggerType->GetScalar(pins, trigTypeM1D);

    TMU_MEASURE_TYPE measType = measTypeM1D.GetScalarValue();

    utl_IPinMLIter piter;
    Register& reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        for (piter = pins.Begin(*siter); !piter.End(); piter++)
        {
            reg.setResource(piter->GetTesterBusResourceItem());

            int instance = piter->GetInstance();

            uint32_t numSamples = Gx1TmuPRSamples->GetCache(instance);
            uint32_t eventDelay = Gx1TmuPRTriggerEventDelay->GetCache(instance);
            uint32_t numEvents = calculateNumEvents(measType, numSamples, eventDelay);

            switch (measType)
            {
                case TMU_MEASURE_FREQUENCY: //
                {
                    TMU_EDGE_TYPE trigEdge = (TMU_EDGE_TYPE) Gx1TmuPRTriggerEdge->GetCache(instance);
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) Gx1TmuPRStartEdge->GetCache(instance);
                    GX_TmuHwAccess::setupFreqPeriodMeasure(reg, numEvents, startEdge, trigEdge, Gx1TmuPrescaler->GetCache(instance));
                }
                break;

                case TMU_MEASURE_DUTY_CYCLE:
                    {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) Gx1TmuPRStartEdge->GetCache(instance);

                    GX_TmuHwAccess::setupDutyCycleTimeMeasure(reg, numEvents, startEdge, 1);
                }
                break;

                case TMU_MEASURE_PERIOD: //
                {
                    TMU_EDGE_TYPE trigEdge = (TMU_EDGE_TYPE) Gx1TmuPRTriggerEdge->GetCache(instance);
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) Gx1TmuPRStartEdge->GetCache(instance);

                    GX_TmuHwAccess::setupFreqPeriodMeasure(reg, numEvents, startEdge, trigEdge, Gx1TmuPrescaler->GetCache(instance));
                }

                break;

                case TMU_MEASURE_DELAY: //
                {
#if 1
                    int pinInstance = instance;
                    int prescaler = Gx1TmuUserPrescaler->GetCache(instance);

                    TMU_EDGE_TYPE trigEdge = (TMU_EDGE_TYPE) Gx1TmuPRTriggerEdge->GetCache(pinInstance);
                    TMU_EDGE_TYPE stopEdge = (TMU_EDGE_TYPE) Gx1TmuPRStopEdge->GetCache(pinInstance);
                    TMU_COMPARATOR stopCmp = (TMU_COMPARATOR) Gx1TmuPRStopCmp->GetCache(pinInstance);

                    GX_TmuHwAccess::setupDelayMeasure(reg, numEvents, stopCmp, stopEdge, trigEdge, prescaler);

                    int pgid = Gx1TmuPRMeasureDelayRefPgid->GetCache(instance);
                    utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, piter->GetSite());
                    int refInstance = srec.GetInstance();

                    reg.setResource(srec.GetTesterBusResourceItem());

                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) Gx1TmuPRStartEdge->GetCache(refInstance);
                    TMU_COMPARATOR startCmp = (TMU_COMPARATOR) Gx1TmuPRStartCmp->GetCache(refInstance);

                    GX_TmuHwAccess::setupDelayMeasure(reg, numEvents, startCmp, startEdge, trigEdge, prescaler);
#endif
                }
                break;

                case TMU_MEASURE_RISE_TIME: //
                {

                    GX_TmuHwAccess::setupRiseFallTimeMeasure(reg, numEvents, TMU_MEASURE_RISE_TIME, 1);

                }
                break;

                case TMU_MEASURE_FALL_TIME: //
                {
                    GX_TmuHwAccess::setupRiseFallTimeMeasure(reg, numEvents, TMU_MEASURE_FALL_TIME, 1);
                }

                break;

                case TMU_MEASURE_DIGITIZED: //
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) Gx1TmuPRStartEdge->GetCache(instance);
                    GX_TmuHwAccess::setupDigitizeMeasure(reg, numEvents, startEdge, 1);
                }

                break;

                case TMU_MEASURE_PULSE_WIDTH: //
                {
                    TMU_EDGE_TYPE trigEdge = (TMU_EDGE_TYPE) Gx1TmuPRTriggerEdge->GetCache(instance);
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) Gx1TmuPRStartEdge->GetCache(instance);
                    TMU_COMPARATOR startCmp = (TMU_COMPARATOR) Gx1TmuPRStartCmp->GetCache(instance);
                    TMU_EDGE_TYPE stopEdge = (TMU_EDGE_TYPE) Gx1TmuPRStopEdge->GetCache(instance);
                    TMU_COMPARATOR stopCmp = (TMU_COMPARATOR) Gx1TmuPRStopCmp->GetCache(instance);
                    GX_TmuHwAccess::setupPulseWidthMeasure(reg, numEvents, startCmp, stopCmp, startEdge, stopEdge, trigEdge, 1);
                }
                break;

                case TMU_MEASURE_FREQUENCY_COUNTER:
                    break;

                default:
                    break;
            };
        }
    }
}

void GX1_TMU_PR_START::start(const utl_IPinML& pins)
{
    FUNCTION_NAME;

    TMUMeasureTypeM1D measTypeM1D;

    if (!Gx1TmuPRMeasureType->GetScalar(pins, measTypeM1D))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Different measure types set for measure pins", NO_SITES, *propMgr->GetCurrentPins(), __FILE__, __LINE__);
        return;
    }

    TMU_MEASURE_TYPE measType = measTypeM1D.GetScalarValue();

    TMUTriggerTypeM1D trigTypeM1D;

    if (!Gx1TmuPRTriggerType->GetScalar(pins, trigTypeM1D))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Different trigger types set for measure pins", NO_SITES, *propMgr->GetCurrentPins(), __FILE__, __LINE__);
        return;
    }

    TMU_TRIGGER_TYPE trigType = trigTypeM1D.GetScalarValue();

    IntM1D syncLineM1D;

    if (!Gx1TmuPRTriggerSyncLine->GetScalar(pins, syncLineM1D))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Different sync lines set for measure pins", NO_SITES, *propMgr->GetCurrentPins(), __FILE__, __LINE__);
        return;
    }

    int syncLine = syncLineM1D.GetScalarValue();

    uint32_t prescaler = 1;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    bool  patIsRunning = true;

    {
        reg.setResource(*Core::SegmentRsrcIter(rsrc));
        int tCnt = (reg.read(PAT_START_CSR) & PAT_START_CSR_PSCTR) >> PAT_START_CSR_PSCTR_OFFSET;
        int rCnt = (reg.read(RESUME_CSR) & RESUME_CSR_RESCTR) >> RESUME_CSR_RESCTR_OFFSET;
        patIsRunning = (reg.read(STATUS) & STATUS_BUSY) >> STATUS_BUSY_OFFSET;
        transactionCounter = tCnt + rCnt;
    }

    for (Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter)
    {
        reg.setResource(*segIter);
        GX_TmuHwAccess::stopTSUMeasurement(reg);
        GX_TmuHwAccess::startTSUMeasurement(reg, trigType, syncLine, patIsRunning);
    }

    if (measType == TMU_MEASURE_DELAY)
    {
        utl_IPinML refPins = UTL_GetInternalPinML(LatestRefPins);
        refPins.SetFilter(GX1_TMU_DRIVER::GetGXHWAttrFilter());

        TMUTriggerTypeM1D refTrigTypeM1D;

        if (!Gx1TmuPRTriggerType->GetScalar(refPins, refTrigTypeM1D))
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Different trigger types set for measure pins", NO_SITES, LatestRefPins, __FILE__, __LINE__);
            return;
        }

        TMU_TRIGGER_TYPE refTrigType = refTrigTypeM1D.GetScalarValue();
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        const Core::Resource refRsrc(refPins.GetFilteredTesterBusResource());

        for (Core::SegmentRsrcIter segIter(refRsrc); !segIter.atEnd(); ++segIter)
        {
            reg.setResource(*segIter);
            GX_TmuHwAccess::startTSUMeasurement(reg, refTrigType, 0, prescaler);
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
void GX1_TMU_PR_START::Write(const utl_IPinML& pins, const int& value)
{
    if (validate(pins))
    {
        setup(pins);
        start(pins);
    }
}

////////////////////////////////////////////////////////////////////////////////
//  Timeout
////////////////////////////////////////////////////////////////////////////////

class GX1_TMU_PR_TIMEOUT: public UTL_PROPERTY_FLOAT_S
{
public:
    GX1_TMU_PR_TIMEOUT()
    :
            UTL_PROPERTY_FLOAT_S(TMU_PR_TIMEOUT,
                                 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                                 1.0)
    {
    }
    void GetConstraints(double& min, double& max) const //
    {
        min = 0.0;
        max = 120.0;
    }
};

//------------------------------------------------------------------------------
GX1_TMU_PR_TIMEOUT *Gx1TmuPRTimeout;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_TIMEOUT_BOOL: public UTL_PROPERTY_BOOL_PM1D
{
public:
    GX1_TMU_PR_TIMEOUT_BOOL(int maxResourcesPerBucket) :
            UTL_PROPERTY_BOOL_PM1D(
                                   TMU_PR_TIMEOUT_BOOL,
                                   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE),
                                   maxResourcesPerBucket,
                                   FALSE)
    {
    }

    void Read(const utl_IPinML& pins, BoolM1D& value);
}*Gx1TmuPRTimeoutBool;

////////////////////////////////////////////////////////////////////////////////
// TMU.Wait
#if 1
void GX1_TMU_PR_TIMEOUT_BOOL::Read(const utl_IPinML& pins, BoolM1D& value)
{
    FUNCTION_NAME;

    Resource resourcesTMU;
    utl_IPinMLIter piter;
    utl_IRWBoolM1DIter viter(value, piter);

    Register& reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    double timeOutValue = Gx1TmuPRTimeout->GetCache();

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        for (piter = pins.Begin(*siter); !piter.End(); ++piter)
        {
            int instance = (*piter).GetInstance();
            TMU_MEASURE_TYPE measureType = (TMU_MEASURE_TYPE) Gx1TmuPRMeasureType->GetCache(instance);

            switch (measureType)
            {
                case UTL::TMU_MEASURE_PULSE_WIDTH: //
                case UTL::TMU_MEASURE_DUTY_CYCLE: //
                case UTL::TMU_MEASURE_DIGITIZED: //

                case UTL::TMU_MEASURE_FREQUENCY: //
                case UTL::TMU_MEASURE_PERIOD: //

                case UTL::TMU_MEASURE_RISE_TIME: //
                case UTL::TMU_MEASURE_FALL_TIME: //

                    reg.setResource(piter->GetTesterBusResourceItem());
                    *viter = !GX_TmuHwAccess::waitTSUMeasurement(reg, timeOutValue);
                break;

                case UTL::TMU_MEASURE_DELAY: //
                {
                    reg.setResource(piter->GetTesterBusResourceItem());
                    uint32_t timeout1 = !GX_TmuHwAccess::waitTSUMeasurement(reg, timeOutValue);

                    int pgid = Gx1TmuPRMeasureDelayRefPgid->GetCache(instance);
                    utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, piter->GetSite());

                    instance = srec.GetInstance();
                    reg.setResource(srec.GetTesterBusResourceItem());

                    uint32_t timeout2 = !GX_TmuHwAccess::waitTSUMeasurement(reg, timeOutValue);
                    *viter = timeout1 | timeout2;
                }
                break;

                case UTL::TMU_MEASURE_FREQUENCY_COUNTER: //
                    resourcesTMU |= piter->GetTesterBusResourceItem();
                break;

                default:
                    break;

            }
        }
    }

    if (resourcesTMU.getNumResourceItems())
    {
        map<int, bool> timeout;

        for (LTXC::Core::SegmentRsrcIter segItr(resourcesTMU); !segItr.atEnd(); ++segItr)
        {
            HWContext& hwc = TesterBusIf().getThreadInfo().getHWContext();
            HWContext::ResourcePusher pushit(hwc, *segItr);
            Register& reg = hwc.getRegister();
            reg.setResource(segItr->getFirstResourceItem());
            //  printf("segItr->getRegisterBus().getUid() %d\n", segItr->getRegisterBus().getUid());
            timeout[segItr->getRegisterBus().getUid()] = !GX_TmuHwAccess::waitFCMeasurement(reg, timeOutValue);
        }

        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {

            for (piter = pins.Begin(*siter); !piter.End(); ++piter)
            {
                const int instance = (*piter).GetInstance();
                TMU_MEASURE_TYPE measureType = (TMU_MEASURE_TYPE) Gx1TmuPRMeasureType->GetCache(instance);

                switch (measureType)
                {
                    case UTL::TMU_MEASURE_FREQUENCY_COUNTER: //
                        //         printf("piter->GetTesterBusResourceItem().getRegisterBus().getUid() %d\n", piter->GetTesterBusResourceItem().getRegisterBus().getUid());
                        *viter = timeout[piter->GetTesterBusResourceItem().getRegisterBus().getUid()];
                    break;

                    default:
                        break;

                }
            }
        }
    }
#if 1
    if (value.AnyEqual(true) && !UTL_PROPERTY_MANAGER::GetSimulation())
    {
        reg.setResource(*Core::SegmentRsrcIter(pins.GetFilteredTesterBusResource()));
        int tCnt = (reg.read(PAT_START_CSR) & PAT_START_CSR_PSCTR) >> PAT_START_CSR_PSCTR_OFFSET;
        int rCnt = (reg.read(RESUME_CSR) & RESUME_CSR_RESCTR) >> RESUME_CSR_RESCTR_OFFSET;
        if (transactionCounter == tCnt + rCnt)
        {
            if (!(reg.read(STATUS) & (STATUS_KAP | STATUS_BUSY | STATUS_RUN_EN)))
            {
                stringstream s;
                TMUMeasureTypeM1D measureType;
                Gx1TmuPRMeasureType->GetScalar(pins,measureType);

                s << "On GX instrument pattern execution is required for performing any TMU measurements. Timeout detected for TMU measurement "
                  <<  measureType
                  << "  on pins "
                  << *propMgr->GetCurrentPins()
                  << ". No pattern execution detected during the TMU measurement.";

                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, s.str().c_str());
            }
        }
    }
#endif
}
#endif

////////////////////////////////////////////////////////////////////////////////
// Measure Frequency By Count
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_MEASURE_TRIGGER_MODE: public UTL_PROPERTY_ENUM_PM1D<TMU_TRIGGER_MODE>
{
public:
    GX1_TMU_PR_MEASURE_TRIGGER_MODE(int maxResourcesPerBucket) :
            UTL_PROPERTY_ENUM_PM1D<TMU_TRIGGER_MODE>(
                                                     TMU_PR_MEASURE_TRIGGER_MODE,
                                                     UTL_PROPERTY_CACHE_ONLY,
                                                     maxResourcesPerBucket,
                                                     TMU_TRIGGER_NOW)
    {
        AddConstraint(TMU_TRIGGER_NOW);
//      AddConstraint(TMU_TRIGGER_START);
    }
};

GX1_TMU_PR_MEASURE_TRIGGER_MODE *Gx1TmuPRMeasureTriggerMode;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_DIGITAL_FREQ_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    GX1_TMU_PR_DIGITAL_FREQ_COUNT(int maxResourcesPerBucket) :
            UTL_PROPERTY_UNSIGNED_PM1D(
                                       TMU_PR_DIGITAL_FREQ_COUNT,
                                       UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE),
                                       maxResourcesPerBucket,
                                       1000)
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void GetConstraints(unsigned int & min, unsigned int & max) const //
    {
        min = 0;
        max = UINT_MAX;
    }

    ////////////////////////////////////////////////////////////////////////////
    void Read(const utl_IPinML& pins, UnsignedM1D& invalue)
    {
        FUNCTION_NAME;
        utl_IPinMLIter piter;
        utl_IRWUnsignedM1DIter viter(invalue, piter);

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());

        for (piter = pins.Begin(); !piter.End(); piter++)
        {

            int nInstance = piter->GetInstance();
            uint32_t prescaler = Gx1TmuPrescaler->GetCache(nInstance);

            reg.setResource(piter->GetTesterBusResourceItem());
            (*viter) = GX_TmuHwAccess::getPulseCount(reg, prescaler);
        }

        if (UTL_PROPERTY_MANAGER::GetSimulation())
        {
            for (piter = pins.Begin(); !piter.End(); piter++)
                *viter = 0;
        }

    }

};

GX1_TMU_PR_DIGITAL_FREQ_COUNT *Gx1TmuPRPulseCount;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_READ_GATE_TIME: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    GX1_TMU_READ_GATE_TIME(int maxResourcesPerBucket) :
            UTL_PROPERTY_FLOAT_PM1D(TMU_READ_GATE_TIME, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket, 0)
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void Read(const utl_IPinML& pins, FloatM1D& invalue)
    {
        FUNCTION_NAME;
        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter(invalue, piter);

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());

        long double periodRatio = UTLTestProgSupport::GetActivePeriodRatio();
        long double resolution = TM_FREQ_GATE_GATE_LSB * periodRatio;

        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            reg.setResource((*piter).GetTesterBusResourceItem());
            (*viter) = GX_TmuHwAccess::getGateTime(reg, resolution);
        }
    }
}*Gx1TmuPRGateTime;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_READ_RESOLUTION: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    GX1_TMU_PR_READ_RESOLUTION(int maxResourcesPerBucket) :
            UTL_PROPERTY_FLOAT_PM1D(TMU_PR_READ_RESOLUTION, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket, 0)
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void Read(const utl_IPinML& pins, FloatM1D& invalue)
    {
        FUNCTION_NAME;
        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter(invalue, piter);

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());

        long double periodRatio = UTLTestProgSupport::GetActivePeriodRatio();
        long double resolution = TM_FREQ_GATE_GATE_LSB * periodRatio;

        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            reg.setResource((*piter).GetTesterBusResourceItem());
            double gateTime = GX_TmuHwAccess::getGateTime(reg, resolution);
            if (gateTime > 0)
                *viter = (1. / gateTime) * Gx1TmuPrescaler->GetCache(piter->GetInstance());
            else
                *viter = NAN;
        }
    }
}*Gx1TmuPRResolution;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_MEASURE_COUNT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX1_TMU_PR_MEASURE_COUNT_SETUP() :
            UTL_PROPERTY_STRUCT_PINML(TMU_PR_MEASURE_COUNT_SETUP, UTL_PROPERTY_WRITE_ONLY)
    {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void Setup(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};


////////////////////////////////////////////////////////////////////////////////
bool GX1_TMU_PR_MEASURE_COUNT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const //
{
    FUNCTION_NAME;
    const UTL_TMU_MEASURE_COUNT_STRUCT& st = (const UTL_TMU_MEASURE_COUNT_STRUCT&) value;

    switch (st.Task)
    {
        case UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK:
            if (!propMgr->ValidateProperty(TMU_PR_DIGITAL_FREQ_COUNT, pins, st.PulseCount) || st.Expected <= 0)
                return false;
        break;

        case UTL_TMU_SYNC_MEASURE_FREQUENCY_BY_COUNT_TASK:
            if (st.TriggerMode == UTL::TMU_TRIGGER_NOW)
            {
                return true;
            }
            else if (((st.TriggerPatternId == -1) || (st.TriggerLabelId == -1)))
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "TMU_TRIGGER_START requires Trigger location GX1 TMU.MeasureFrequencyByCount()");
                return false;
            }
            else
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Synchronous measurements are not supported for GX1 TMU.MeasureFrequencyByCount()", NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
            }

        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported version of API TMU.MeasureFrequencyByCount()", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
    }

    return true;
}

void GX1_TMU_PR_MEASURE_COUNT_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{

    FUNCTION_NAME;
    const UTL_TMU_MEASURE_COUNT_STRUCT& st = (const UTL_TMU_MEASURE_COUNT_STRUCT&) value;

    switch (st.Task)
    {
        case UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK:
            Setup(pins, value);
        break;

        case UTL_TMU_SYNC_MEASURE_FREQUENCY_BY_COUNT_TASK: //
        {

            const TMUTriggerModeS& TriggerMode = st.TriggerMode;
            const int TriggerPatternId = st.TriggerPatternId;
            const int TriggerLabelId = st.TriggerLabelId;

//            cout << " TriggerMode = " << TriggerMode << endl;
//            cout << " TriggerPatternId = " << TriggerPatternId << endl;
//            cout << " TriggerLabelId = " << TriggerLabelId << endl;

            if (st.TriggerMode == UTL::TMU_TRIGGER_NOW)
            {
                BoolM1D timeout(pins.GetNumPins());
                UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetPropertyManager()->WriteProperty(DIGITAL_PR_PB_PAT_START, IntS(st.BurstId));
                Setup(pins, value);
                DelayManager->WaitForSystem();
                propMgr->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, timeout);
                UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetPropertyManager()->WriteProperty(DIGITAL_PR_PB_PAT_TASK, IntS(TASK_PAT_ABORT));
            }
            else if (((st.TriggerPatternId == -1) || (st.TriggerLabelId == -1)))
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "TMU_TRIGGER_START requires Trigger location GX1 TMU.MeasureFrequencyByCount()");
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
void GX1_TMU_PR_MEASURE_COUNT_SETUP::Setup(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;
    const UTL_TMU_MEASURE_COUNT_STRUCT& st = (const UTL_TMU_MEASURE_COUNT_STRUCT&) value;
    TMUTriggerTypeM1D trigTypeM1D;

    if (!Gx1TmuPRTriggerType->GetScalar(pins, trigTypeM1D))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "TMU.MeasureFrequencyByCount() : Different trigger types set for measure pins", NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }

    TMU_TRIGGER_TYPE trigType = trigTypeM1D.GetScalarValue();

    // prepare data (gateTime) for writing to Time Measurement Frequency counter gate time register TM_FREQ_CTR
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter expIter(st.Expected, piter);
    utl_IRUnsignedM1DIter pulseIter(st.PulseCount, piter);

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());



    double maxFrequency = 0;
    double gateTime    = 0;

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int nInstance = (*piter).GetInstance();

        ////////////////////////////////////////////////////////////////////////
        // Check if TMU is connected. Abort operation otherwise
        uint32_t tmuState = Gx1TmuPRState->GetCache(nInstance);
        if ((tmuState & TMU_CONNECTED) == 0)
        {
            std::ostringstream errmsg("");
            errmsg << "Failed to perform TMU measurement for pin " << piter->GetPinName() << ". For GX1 TMU the pins must be connected prior to the measurement. Use TMU.Connect(..., TMU_DIGITAL_TO_DUT) API to make the connection.";
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errmsg.str().c_str());
            return;
        }

        ////////////////////////////////////////////////////////////////////////
        // Gate Time Calculations: maxFrequency and maximum value of desired gateTime.
        double frequency = *expIter;
        unsigned int pulseCount = *pulseIter;

        if (pulseCount == 0 || frequency == 0)
        {
            pulseCount = GX1_DFLT_PULSE_COUNT;
            frequency = GX1_DFLT_FREQUENCY;
        }

        gateTime = max(pulseCount / frequency, gateTime);

        uint32_t prescaler = calculatePrescaler(frequency);
        maxFrequency = max(maxFrequency, frequency / prescaler);
 
        ////////////////////////////////////////////////////////////////////////
        // Update caches
        Gx1TmuPrescaler->SetCache(nInstance, prescaler);
        Gx1TmuPRMeasureType->SetCache(nInstance, TMU_MEASURE_FREQUENCY_COUNTER);

        ////////////////////////////////////////////////////////////////////////
        // Per pin setup
        TMUEdgeTypeS triggerEdge = Gx1TmuPRTriggerEdge->GetCache(nInstance);
        reg.setResource((*piter).GetTesterBusResourceItem());
        GX_TmuHwAccess::FCPerPinSetup(reg, 0, triggerEdge, prescaler);
    }

    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    ////////////////////////////////////////////////////////////////////////////
    //
    hwc.usDelay().clear();  // Clear any remnants delay.
    for (Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter)
    {
        reg.setResource(segIter.getFirstResourceItem());
        Core::HwStatus::TagPtr tag(reg.getTag(0));
        tag->append(Core::HwStatus::Event(reg.getStatusItem("LEVEL_BUSY"), Core::HwStatus::IsClear), 1000);  // 1ms timeout
        hwc.usDelay() |= tag.get();
    }
    hwc.usDelay().wait();  // wait for prime done for all segments

    ////////////////////////////////////////////////////////////////////////////
    // clipping gate time
    gateTime = min(gateTime, min(GX1_MAX_GATE_TIME, GX1_MAX_PULSE_COUNT / maxFrequency));

    ////////////////////////////////////////////////////////////////////////////
    // Per segment setup

    long double periodRatio = UTLTestProgSupport::GetActivePeriodRatio();
    long double resolution = TM_FREQ_GATE_GATE_LSB * periodRatio;

    for (Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter)
    {
        reg.setResource(*segIter);
        GX_TmuHwAccess::FCPerSegmentSetup(reg, gateTime, trigType, resolution);
    }
}

////////////////////////////////////////////////////////////////////////////////
//  Measure Read
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
{
private:
    Events events;
    Events refEvents;

public:
    ////////////////////////////////////////////////////////////////////////////
    GX1_TMU_PR_READ_MEASURE_AVERAGE(int maxResourcesPerBucket) :
            UTL_PROPERTY_FLOAT_PM1D(TMU_PR_READ_AVERAGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, 0)
    {
    }

////////////////////////////////////////////////////////////////////////////
    void ReadFrequencyByCount(const utl_IPinML& pins, FloatM1D& retValue)
    {
        long double periodRatio = UTLTestProgSupport::GetActivePeriodRatio();
        long double resolution = TM_FREQ_GATE_GATE_LSB * periodRatio;
        TMUTriggerTypeM1D trigTypeM1D;
        Gx1TmuPRTriggerType->GetScalar(pins, trigTypeM1D);
        TMU_TRIGGER_TYPE trigType = trigTypeM1D.GetScalarValue();

        Core::Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
        const Resource rsrc(pins.GetFilteredTesterBusResource());
        bool timeout = false;
        double timeOutValue = Gx1TmuPRTimeout->GetCache();
        for (LTXC::Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
        {
            HWContext& hwc = TesterBusIf().getThreadInfo().getHWContext();
            HWContext::ResourcePusher pushit(hwc, *segItr);
            Register& reg = hwc.getRegister();
            reg.setResource(segItr->getFirstResourceItem());
            timeout |= !GX_TmuHwAccess::waitFCMeasurement(reg, timeOutValue);
            if (trigType != TMU_TRIGGER_IMMEDIATE)
                break;
        }      
        double gateTime = GX_TmuHwAccess::getGateTime(reg, resolution);

        // User resets test program from the OpTool
        if (!UTL_DRIVER_MANAGER::NotInReset()) return;

        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter(retValue, piter);

        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (piter = pins.Begin(*siter); !piter.End(); ++piter)
            {
                const int instance = (*piter).GetInstance();
                double invalidValue = Gx1TmuPRInvalidMeasureValue->GetCache(instance);
                uint32_t prescaler = (uint32_t) Gx1TmuPrescaler->GetCache(instance);

                reg.setResource(Core::Resource((*piter).GetResourceName()));

                uint32_t pulseCount = GX_TmuHwAccess::getPulseCount(reg, prescaler);
                
                if (timeout)
                {
                    *viter = invalidValue;
                    continue;
                }
                else if (pulseCount == 0xFFFFFFFF)
                {
                    *viter = invalidValue;
                }
                else
                {
                    (*viter) = pulseCount / gateTime;
                }
            }
        }
    }

    void Read(const utl_IPinML& pins, FloatM1D& retValue)
    {
#if 1
        if (TMU_MEASURE_FREQUENCY_COUNTER == (TMU_MEASURE_TYPE) Gx1TmuPRMeasureType->GetCache(pins.Begin()->GetInstance()))
        {
            ReadFrequencyByCount(pins, retValue);
            return;
        }
#endif
        long double periodRatio = UTLTestProgSupport::GetActivePeriodRatio();
        long double resolution = TM_FREQ_GATE_GATE_LSB * periodRatio;

        BoolM1D timeout(pins.GetNumPins());
        propMgr->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, timeout);

        Core::Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());

        ////////////////////////////////////////////////////////////////////////////
        const Resource rsrc(pins.GetFilteredTesterBusResource());

        Core::SegmentRsrcIter segiter(rsrc);

        for (; !segiter.atEnd(); ++segiter)
        {
            reg.setResource(*segiter);
            GX_TmuHwAccess::stopTSUMeasurement(reg);
        }

        ////////////////////////////////////////////////////////////////////////////

        // User resets test program from the OpTool
        if (!UTL_DRIVER_MANAGER::NotInReset()) return;

        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter(retValue, piter);
        utl_IRWBoolM1DIter titer(timeout, piter);

        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (piter = pins.Begin(*siter); !piter.End(); ++piter)
            {
                const int instance = (*piter).GetInstance();

                TMU_MEASURE_TYPE measureType = (TMU_MEASURE_TYPE) Gx1TmuPRMeasureType->GetCache(instance);

                uint32_t numSamples = (uint32_t) Gx1TmuPRSamples->GetCache(instance);
                double invalidValue = Gx1TmuPRInvalidMeasureValue->GetCache(instance);

                uint32_t numEvents = calculateNumEvents(measureType, numSamples, Gx1TmuPRTriggerEventDelay->GetCache(instance));
                uint32_t firstEventNo = calculateNumEvents(measureType, 0, Gx1TmuPRTriggerEventDelay->GetCache(instance));

                reg.setResource(Core::Resource((*piter).GetResourceName()));

                uint32_t event1;
                uint32_t event2;

                if (*titer)
                {
                    *viter = invalidValue;
                    continue;
                }

                switch (measureType)
                {
                    case UTL::TMU_MEASURE_RISE_TIME: //
                    {

                        event1 = Events::CLR;
                        event2 = Events::CHR;

                        GX_TmuHwAccess::getTSUMemData(reg, 0, numEvents, events, 1, resolution);
                        HandleInterval(events, firstEventNo, event1, event2, NULL, viter, numSamples, invalidValue);
                    }
                    break;

                    case UTL::TMU_MEASURE_FALL_TIME: //
                    {

                        event1 = Events::CHF;
                        event2 = Events::CLF;

                        GX_TmuHwAccess::getTSUMemData(reg, 0, numEvents, events, 1, resolution);
                        HandleInterval(events, firstEventNo, event1, event2, NULL, viter, numSamples, invalidValue);
                    }
                    break;

                    case UTL::TMU_MEASURE_DELAY: //
                    {
                        GX_TmuHwAccess::getTSUMemData(reg, 0, numEvents, events, 1, resolution);

                        int pgid = Gx1TmuPRMeasureDelayRefPgid->GetCache(instance);
                        utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, piter->GetSite());
                        int refInstance = srec.GetInstance();

                        reg.setResource(srec.GetTesterBusResourceItem());

                        GX_TmuHwAccess::getTSUMemData(reg, 0, numEvents, refEvents, 1, resolution);
                        HandleDelay(events, refEvents, firstEventNo, NULL, viter, numSamples, invalidValue);
                        //  events.dump();
                        //  refEvents.dump();
                    }
                    break;

                    case UTL::TMU_MEASURE_PULSE_WIDTH: //
                    {
                        TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) Gx1TmuPRStartEdge->GetCache(instance);
                        TMU_COMPARATOR startComparator = (TMU_COMPARATOR) Gx1TmuPRStartCmp->GetCache(instance);
                        TMU_EDGE_TYPE stopEdge = (TMU_EDGE_TYPE) Gx1TmuPRStopEdge->GetCache(instance);
                        TMU_COMPARATOR stopComparator = (TMU_COMPARATOR) Gx1TmuPRStopCmp->GetCache(instance);

                        event1 = convertToTsuEvent(startEdge, startComparator);
                        event2 = convertToTsuEvent(stopEdge, stopComparator);

                        GX_TmuHwAccess::getTSUMemData(reg, 0, numEvents, events, 1, resolution);
                        HandleInterval(events, firstEventNo, event1, event2, NULL, viter, numSamples, invalidValue);
                    }
                    break;

                    case UTL::TMU_MEASURE_DUTY_CYCLE: //
                    {
                        TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) Gx1TmuPRStartEdge->GetCache(instance);
                        if (startEdge == TMU_RISING_EDGE)
                        {
                            event1 = Events::CHR;
                            event2 = Events::CHF;
                        }
                        else
                        {
                            event1 = Events::CLF;
                            event2 = Events::CLR;
                        }

                        GX_TmuHwAccess::getTSUMemData(reg, 0, numEvents, events, 1, resolution);
                        HandleDutyCycle(events, 0, event1, event2, NULL, viter, numSamples, invalidValue);
                    }
                    break;

                    case UTL::TMU_MEASURE_DIGITIZED: //
                    {
                        TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) Gx1TmuPRStartEdge->GetCache(instance);
                        TMU_DIGITIZE_MODE digMode = (TMU_DIGITIZE_MODE) Gx1TmuPRDigitizeMode->GetCache(instance);
                        if (startEdge == TMU_RISING_EDGE)
                        {
                            event1 = Events::CHR;
                            event2 = Events::CHF;
                        }
                        else
                        {
                            event1 = Events::CHF;
                            event2 = Events::CHR;
                        }

                        GX_TmuHwAccess::getTSUMemData(reg, 0, numEvents, events, 1, resolution);
                        HandleDigitize(events, 0, event1, event2, digMode != TMU_DIGITIZE_ABSOLUTE, NULL, viter, numSamples, invalidValue);
                    }
                    break;

                    case UTL::TMU_MEASURE_FREQUENCY: //
                    {
                        TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) Gx1TmuPRStartEdge->GetCache(instance);
                        if (startEdge == TMU_RISING_EDGE)
                        {
                            event1 = Events::CHR;
                        }
                        else
                        {
                            event1 = Events::CHF;
                        }

                        GX_TmuHwAccess::getTSUMemData(reg, 0, numEvents, events, 1, resolution);
                        HandleFrequency(events, 0, event1, NULL, viter, numSamples, invalidValue, Gx1TmuPrescaler->GetCache(instance));
                    }
                    break;

                    case UTL::TMU_MEASURE_PERIOD: //
                    {
                        TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) Gx1TmuPRStartEdge->GetCache(instance);
                        if (startEdge == TMU_RISING_EDGE)
                        {
                            event1 = Events::CHR;
                        }
                        else
                        {
                            event1 = Events::CHF;
                        }

                        GX_TmuHwAccess::getTSUMemData(reg, 0, numEvents, events, 1, resolution);
                        HandlePeriod(events, 0, event1, NULL, viter, numSamples, invalidValue, Gx1TmuPrescaler->GetCache(instance));
                    }
                    break;

                    case UTL::TMU_MEASURE_FREQUENCY_COUNTER: //
                    {
                        uint32_t prescaler = (uint32_t) Gx1TmuPrescaler->GetCache(instance);
                        (*viter) = GX_TmuHwAccess::getFrequencyByCount(reg, invalidValue, resolution, prescaler);
                    }
                    break;

                    default:
                        //UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unknown measure type", *ThePropertyManager->GetCurrentPins(), NO_SITES, UTL::EnumS<UTL::TMU_MEASURE_TYPE> measureType, __FILE__, __LINE__);
                    break;
                }
            }
        }
    }

};
////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_READ_MEASURE_SAMPLES: public UTL_PROPERTY_FLOAT_PM2D
{
private:
    Events events;
    Events refEvents;

public:

    ////////////////////////////////////////////////////////////////////////////
    GX1_TMU_PR_READ_MEASURE_SAMPLES() :
            UTL_PROPERTY_FLOAT_PM2D(TMU_PR_READ_SAMPLES, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE))
    {
    }

    ////////////////////////////////////////////////////////////////////////////

    void Read(const utl_IPinML& pins, FloatM2D& retValue)
    {

        long double periodRatio = UTLTestProgSupport::GetActivePeriodRatio();
        long double resolution = TM_FREQ_GATE_GATE_LSB * periodRatio;

        int results_dim = retValue.GetSize(1);

        BoolM1D timeout(pins.GetNumPins());

        DelayManager->WaitForSystem();

        propMgr->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, timeout);

        Core::Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());

        ////////////////////////////////////////////////////////////////////////////
        const Resource rsrc(pins.GetFilteredTesterBusResource());

        for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
        {
            reg.setResource(segiter->getFirstResourceItem());
            GX_TmuHwAccess::stopTSUMeasurement(reg);
        }
        ////////////////////////////////////////////////////////////////////////////

        // User resets test program from the OpTool
        if (!UTL_DRIVER_MANAGER::NotInReset()) return;

        utl_IPinMLIter piter;

        utl_IRWBoolM1DIter titer(timeout, piter);

        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            FloatS2DRef res_persite = retValue[*siter];
            double *start, *stop;
            res_persite.GetPointers(start, stop);

            for (piter = pins.Begin(*siter); !piter.End(); ++piter)
            {
                const int instance = (*piter).GetInstance();

                TMU_MEASURE_TYPE measureType = (TMU_MEASURE_TYPE) Gx1TmuPRMeasureType->GetCache(instance);

                uint32_t numSamples = (uint32_t) Gx1TmuPRSamples->GetCache(instance);
                double invalidValue = Gx1TmuPRInvalidMeasureValue->GetCache(instance);

                uint32_t numEvents = calculateNumEvents(measureType, numSamples, Gx1TmuPRTriggerEventDelay->GetCache(instance));
                uint32_t firstEventNo = calculateNumEvents(measureType, 0, Gx1TmuPRTriggerEventDelay->GetCache(instance));

                reg.setResource(Core::Resource((*piter).GetResourceName()));

                double* p_res;
                p_res = start + (results_dim * (*piter).GetPinIndex());

                uint32_t event1;
                uint32_t event2;

                if (*titer)
                {
                    for (uint32_t resultNo = 0; resultNo < results_dim; resultNo++)
                    {
                        p_res[resultNo] = invalidValue;
                    }
                    continue;
                }

                switch (measureType)
                {
                    case UTL::TMU_MEASURE_RISE_TIME: //
                    {

                        event1 = Events::CLR;
                        event2 = Events::CHR;

                        GX_TmuHwAccess::getTSUMemData(reg, 0, numEvents, events, 1, resolution);
                        HandleInterval(events, firstEventNo, event1, event2, p_res, NULL, numSamples, invalidValue);
                    }
                    break;

                    case UTL::TMU_MEASURE_FALL_TIME: //
                    {

                        event1 = Events::CHF;
                        event2 = Events::CLF;

                        GX_TmuHwAccess::getTSUMemData(reg, 0, numEvents, events, 1, resolution);
                        HandleInterval(events, firstEventNo, event1, event2, p_res, NULL, numSamples, invalidValue);
                    }
                    break;

                    case UTL::TMU_MEASURE_DELAY: //
                    {
                        GX_TmuHwAccess::getTSUMemData(reg, 0, numEvents, events, 1, resolution);

                        int pgid = Gx1TmuPRMeasureDelayRefPgid->GetCache(instance);
                        utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, piter->GetSite());
                        int refInstance = srec.GetInstance();

                        reg.setResource(srec.GetTesterBusResourceItem());

                        GX_TmuHwAccess::getTSUMemData(reg, 0, numEvents, refEvents, 1, resolution);
                        HandleDelay(events, refEvents, firstEventNo, p_res, NULL, numSamples, invalidValue);
                    }
                    break;

                    case UTL::TMU_MEASURE_PULSE_WIDTH: //
                    {
                        TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) Gx1TmuPRStartEdge->GetCache(instance);
                        TMU_COMPARATOR startComparator = (TMU_COMPARATOR) Gx1TmuPRStartCmp->GetCache(instance);
                        TMU_EDGE_TYPE stopEdge = (TMU_EDGE_TYPE) Gx1TmuPRStopEdge->GetCache(instance);
                        TMU_COMPARATOR stopComparator = (TMU_COMPARATOR) Gx1TmuPRStopCmp->GetCache(instance);

                        event1 = convertToTsuEvent(startEdge, startComparator);
                        event2 = convertToTsuEvent(stopEdge, stopComparator);

                        GX_TmuHwAccess::getTSUMemData(reg, 0, numEvents, events, 1, resolution);
                        HandleInterval(events, firstEventNo, event1, event2, p_res, NULL, numSamples, invalidValue);
                    }
                    break;

                    case UTL::TMU_MEASURE_DUTY_CYCLE: //
                    {
                        TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) Gx1TmuPRStartEdge->GetCache(instance);
                        if (startEdge == TMU_RISING_EDGE)
                        {
                            event1 = Events::CHR;
                            event2 = Events::CHF;
                        }
                        else
                        {
                            event1 = Events::CLF;
                            event2 = Events::CLR;
                        }

                        GX_TmuHwAccess::getTSUMemData(reg, 0, numEvents, events, 1, resolution);
                        HandleDutyCycle(events, 0, event1, event2, p_res, NULL, numSamples, invalidValue);
                    }
                    break;

                    case UTL::TMU_MEASURE_DIGITIZED: //
                    {
                        TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) Gx1TmuPRStartEdge->GetCache(instance);
                        TMU_DIGITIZE_MODE digMode = (TMU_DIGITIZE_MODE) Gx1TmuPRDigitizeMode->GetCache(instance);
                        if (startEdge == TMU_RISING_EDGE)
                        {
                            event1 = Events::CHR;
                            event2 = Events::CHF;
                        }
                        else
                        {
                            event1 = Events::CHF;
                            event2 = Events::CHR;
                        }

                        GX_TmuHwAccess::getTSUMemData(reg, 0, numEvents, events, 1, resolution);
                        HandleDigitize(events, 0, event1, event2, digMode != TMU_DIGITIZE_ABSOLUTE, p_res, NULL, numSamples, invalidValue);
                    }
                    break;

                    case UTL::TMU_MEASURE_FREQUENCY: //
                    {
                        TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) Gx1TmuPRStartEdge->GetCache(instance);
                        if (startEdge == TMU_RISING_EDGE)
                        {
                            event1 = Events::CHR;
                        }
                        else
                        {
                            event1 = Events::CHF;
                        }

                        GX_TmuHwAccess::getTSUMemData(reg, 0, numEvents, events, 1, resolution);
                        HandleFrequency(events, 0, event1, p_res, NULL, numSamples, invalidValue, Gx1TmuPrescaler->GetCache(instance));
                    }
                    break;

                    case UTL::TMU_MEASURE_PERIOD: //
                    {
                        TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) Gx1TmuPRStartEdge->GetCache(instance);
                        if (startEdge == TMU_RISING_EDGE)
                        {
                            event1 = Events::CHR;
                        }
                        else
                        {
                            event1 = Events::CHF;
                        }

                        GX_TmuHwAccess::getTSUMemData(reg, 0, numEvents, events, 1, resolution);
                        HandlePeriod(events, 0, event1, p_res, NULL, numSamples, invalidValue, Gx1TmuPrescaler->GetCache(instance));
                    }
                    break;

                    case UTL::TMU_MEASURE_FREQUENCY_COUNTER: //
                    {
                        uint32_t prescaler = (uint32_t) Gx1TmuPrescaler->GetCache(instance);
                        bool overFlow = false;

                        if (overFlow)
                        {
                            (*p_res) = invalidValue;
                        }
                        else
                        {
                            (*p_res) = GX_TmuHwAccess::getFrequencyByCount(reg, prescaler, resolution, invalidValue);
                        }
                    }
                    break;

                    default:
                        //UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unknown measure type", *ThePropertyManager->GetCurrentPins(), NO_SITES, UTL::EnumS<UTL::TMU_MEASURE_TYPE> measureType, __FILE__, __LINE__);
                    break;
                }
            }
        }
    }
};

class GX1_TMU_PR_SURETEST_SUPPORT : public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX1_TMU_PR_SURETEST_SUPPORT(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};


bool GX1_TMU_PR_SURETEST_SUPPORT::Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const
{
    const UTL_TMU_SURETEST_SUPPORT_TASK_ONLY_STRUCT &st((const UTL_TMU_SURETEST_SUPPORT_TASK_ONLY_STRUCT&) value);
    switch (st.Task)
    {
        case UTL_TMU_SURETEST_CONNECT_DISCONNECTD_PINS_TASK:
        break;
        case UTL_TMU_SURETEST_RESTORE_DISCONNECTED_STATE_TASK:
        break;
        default:
        {
            std::ostringstream s;
            s << "GX1x" << ": Property '" << this->GetName() << "', Task '" << IntS(st.Task) << "' is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        }
        return false;
    }
    return true;
}

void GX1_TMU_PR_SURETEST_SUPPORT::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    const UTL_TMU_SURETEST_SUPPORT_TASK_ONLY_STRUCT &st((const UTL_TMU_SURETEST_SUPPORT_TASK_ONLY_STRUCT&) value);
    switch (st.Task)
    {
        case UTL_TMU_SURETEST_CONNECT_DISCONNECTD_PINS_TASK:
        {
            Core::Resource disconnectedRsrcs;
            for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
            {
                int instance = pinIter->GetInstance();
                if (Gx1TmuPRConnectPath->GetCache(instance) == TMU_DISCONNECTED)
                {
                    Gx1TmuPRSavedConnectPath->SetCache(instance, TMU_DISCONNECTED);
                    disconnectedRsrcs += pinIter->GetTesterBusResourceItem();
                }
                else
                    Gx1TmuPRSavedConnectPath->SetCache(instance, TMU_DIGITAL_TO_DUT);
            }
            if (disconnectedRsrcs.any())
            {
                utl_IPinML disconnectedPins = pins;
                disconnectedPins.FilterToTesterBusRsrc(disconnectedRsrcs);
                int numPins = disconnectedPins.GetNumPins();
                if (!Gx1TmuPrConnectSetup->Validate(pins, UTL_TMU_CONNECT_STRUCT (UTL_TMU_CONNECT_TASK, TMU_DIGITAL_TO_DUT))) 
                    return;
                Gx1TmuPrConnectSetup->Write(pins, UTL_TMU_CONNECT_STRUCT (UTL_TMU_CONNECT_TASK, TMU_DIGITAL_TO_DUT));
            }
        }
        break;
        
        case UTL_TMU_SURETEST_RESTORE_DISCONNECTED_STATE_TASK:
        {
            Core::Resource disconnectedRsrcs;
            for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
            {
                if (Gx1TmuPRSavedConnectPath->GetCache(pinIter->GetInstance()) == TMU_DISCONNECTED)
                    disconnectedRsrcs += pinIter->GetTesterBusResourceItem();
            }
            if (disconnectedRsrcs.any())
            {
                utl_IPinML disconnectedPins = pins;
                disconnectedPins.FilterToTesterBusRsrc(disconnectedRsrcs);
                int numPins = disconnectedPins.GetNumPins();
                TMUConnectPathS path(TMU_DISCONNECTED);
                if (!Gx1TmuPrConnectSetup->Validate(pins, UTL_TMU_CONNECT_STRUCT (UTL_TMU_DISCONNECT_TASK, path, false))) 
                    return;
                Gx1TmuPrConnectSetup->Write(pins, UTL_TMU_CONNECT_STRUCT (UTL_TMU_DISCONNECT_TASK, path, false));
            }
        }
        break;
        default: break;    
    }
}
////////////////////////////////////////////////////////////////////////////////
// GX1_TMU Init
////////////////////////////////////////////////////////////////////////////////
class GX1_TMU_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
    GX1_TMU_PR_INITIALIZE() :
            UTL_PROPERTY_INT_PINML(TMU_PR_INITIALIZE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE))
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void Write(const utl_IPinML& pins, const int& value)
    {
        FUNCTION_NAME;

        utl_IPinMLIter piter;
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        unsigned int data;
        const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

        data = PHX_GX1::SEG1::STG::TM_TSU_MODE_C_WE |
               PHX_GX1::SEG1::STG::TM_TSU_MODE_REQS_WE;
        data |= PHX_GX1::SEG1::STG::TM_TSU_MODE_CHR;
        data |= PHX_GX1::SEG1::STG::TM_TSU_MODE_REC_WE;    // the field REC = 0 - all enabled events are recorded after the counter is started
        data |= (1 << PHX_GX1::SEG1::STG::TM_TSU_MODE_REQS_OFFSET);    // required sample

        for (Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter)
        {
            reg.setResource(*segIter);
            reg.write(PHX_GX1::SEG1::STG::TM_FREQ_CSR, 0x0);
            reg.write(PHX_GX1::SEG1::STG::TM_TSU_CSR, 0x0);
            reg.write(PHX_GX1::SEG1::STG::TM_FREQ_GATE, 0x0);

            reg.write(PHX_GX1::SEG1::STG::TM_TSU_MODE, data);
            reg.write(PHX_GX1::SEG1::STG::TM_FREQ_CTR, 0x0);
            reg.write(PHX_GX1::SEG1::STG::TM_GATE_DLY, 0x0);
        }

        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            int instance = (*piter).GetInstance();
            Gx1TmuPRTriggerType->SetCache(instance, TMU_TRIGGER_IMMEDIATE);
            Gx1TmuPRTriggerEdge->SetCache(instance, TMU_RISING_EDGE);
            Gx1TmuPRTriggerTimeDelay->SetCache(instance, GX1_MIN_TRIGGER_TIME_DELAY);
            Gx1TmuPRInvalidMeasureValue->SetCache(instance, UTL_FAIL_VALUE);
            Gx1TmuPRMeasureType->SetCache(instance, TMU_MEASURE_FREQUENCY);
            Gx1TmuPRStartCmp->SetCache(instance, TMU_CMP_HIGH);
            Gx1TmuPRStopCmp->SetCache(instance, TMU_CMP_HIGH);
            Gx1TmuPRStartEdge->SetCache(instance, TMU_RISING_EDGE);
            Gx1TmuPRStopEdge->SetCache(instance, TMU_RISING_EDGE);
            Gx1TmuPRSamples->SetCache(instance, 1);
            Gx1TmuPRDigitizeMode->SetCache(instance, TMU_DIGITIZE_ABSOLUTE);

            Gx1TmuPRMeasureTriggerMode->SetCache(instance, TMU_TRIGGER_NOW);
            Gx1TmuPRPulseCount->SetCache(instance, 1);
            Gx1TmuPRGateTime->SetCache(instance, 0);
            Gx1TmuPRResolution->SetCache(instance, 0);
            Gx1TmuUserPrescaler->SetCache(instance, 1);

        }

        Gx1TmuPRTimeout->SetCache(1.0);
    }
};

////////////////////////////////////////////////////////////////////////////////
int GX1_TMU_DRIVER::hwTypeGX1 = 0;
int GX1_TMU_DRIVER::hwTypeGX1_256 = 0;

////////////////////////////////////////////////////////////////////////////////
// GX1_DRIVER class
////////////////////////////////////////////////////////////////////////////////

utl_HWAttr GX1_TMU_DRIVER::mHwAttr;

GX1_TMU_DRIVER::GX1_TMU_DRIVER() :
        UTL_DRIVER(DRIVER_NAME, "tmu", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // Register all supported hardware types:
    hwTypeGX1 = RegisterHardwareType(LTXC::UTL_PHX_HWTYPE_GX1);
    hwTypeGX1_256 = RegisterHardwareType(LTXC::UTL_PHX_HWTYPE_GX1_256);

    mHwAttr.Add(hwTypeGX1);
    mHwAttr.Add(hwTypeGX1_256);
    mHwAttr.DisableInvalidPins();
}

////////////////////////////////////////////////////////////////////////////////
utl_HWAttr& GX1_TMU_DRIVER::GetGXHWAttrFilter()
{
    return mHwAttr;
}

////////////////////////////////////////////////////////////////////////////////
void GX1_TMU_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    // resources already registered in idrivers/digital/global_phx_digital

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage() * MAX_CHANNELS_PER_BOARD);

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Connect

    Gx1TmuPRState = new GX1_TMU_PR_STATE(maxResourcesPerBucket);

    RegisterProperty(Gx1TmuPRConnectPath = new GX1_TMU_PR_CONNECT_PATH(TMU_PR_CONNECT_PATH, maxResourcesPerBucket));
    Gx1TmuPRSavedConnectPath = new GX1_TMU_PR_CONNECT_PATH((TMU_PR) 0, maxResourcesPerBucket);
    RegisterProperty(Gx1TmuPrConnectSetup = new GX1_TMU_PR_CONNECT_SETUP(TMU_PR_CONNECT_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty(new GX1_TMU_PR_SURETEST_SUPPORT(TMU_PR_SURETEST_SUPPORT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));

#if INCLUDE_UNSUPPORTED_API == 1
    ////////////////////////////////////////////////////////////////////////////
    RegisterProperty(new GX1_TMU_PR_VOH(TMU_PR_VOH, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new GX1_TMU_PR_VOL(TMU_PR_VOL, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));

    ////////////////////////////////////////////////////////////////////////////
    RegisterProperty(new GX1_TMU_PR_RANGE_SETUP(TMU_PR_RANGE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ)));
    RegisterProperty(new GX1_TMU_PR_RANGE_VMAX(TMU_PR_RANGE_VMAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new GX1_TMU_PR_RANGE_VMIN(TMU_PR_RANGE_VMIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new GX1_TMU_PR_RANGE_IMAX(TMU_PR_RANGE_IMAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
    RegisterProperty(new GX1_TMU_PR_RANGE_IMIN(TMU_PR_RANGE_IMIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));

    RegisterProperty(new GX1_TMU_PR_VTRIG(TMU_PR_VTRIG, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new GX1_TMU_PR_VTRIG_HYST(TMU_PR_VTRIG_HYST, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));

    ////////////////////////////////////////////////////////////////////////////
    //Gx1TmuPRLevelState = new GX1_TMU_PR_LEVEL_STATE((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket);

    RegisterProperty(new GX1_TMU_PR_MEASURE_MODE(TMU_PR_MEASURE_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new GX1_TMU_PR_IOH(TMU_PR_IOH, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new GX1_TMU_PR_IOL(TMU_PR_IOL, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new GX1_TMU_PR_VOH_HYST(TMU_PR_VOH_HYST, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new GX1_TMU_PR_VOL_HYST(TMU_PR_VOL_HYST, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));

    RegisterProperty(new GX1_TMU_PR_IOH_HYST(TMU_PR_IOH_HYST, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new GX1_TMU_PR_IOL_HYST(TMU_PR_IOL_HYST, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new GX1_TMU_PR_TEST_STATE(TMU_PR_TEST_STATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty(new GX1_TMU_PR_CMP_VSTATE(TMU_PR_CMP_VSTATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new GX1_TMU_PR_CMP_ISTATE(TMU_PR_CMP_ISTATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));

    RegisterProperty(new GX1_TMU_PR_VLEVELS_SETUP(TMU_PR_VLEVELS_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty(new GX1_TMU_PR_ILEVELS_SETUP(TMU_PR_ILEVELS_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty(new GX1_TMU_PR_TEST_CMP_SETUP(TMU_PR_TEST_CMP_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE)));

    ////////////////////////////////////////////////////////////////////////////
    // Filter
    RegisterProperty(new GX1_TMU_PR_FILTER_SETUP(TMU_PR_FILTER_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new GX1_TMU_PR_FILTER_TYPE(TMU_PR_FILTER_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new GX1_TMU_PR_FILTER_FREQUENCY(TMU_PR_FILTER_FREQUENCY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));

    ////////////////////////////////////////////////////////////////////////////
    RegisterProperty(new GX1_TMU_PR_MUX_MODE(TMU_PR_MUX_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));

#endif

//  RegisterProperty ( new GX1_TMU_PR_MEASURE_SETUP ( TMU_PR_MEASURE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));

    RegisterProperty(new GX1_TMU_PR_READ_STATUS(TMU_PR_READ_STATUS, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));
    //------------Triggers
    RegisterProperty(Gx1TmuPRTriggerType = new GX1_TMU_PR_TRIGGER_TYPE(maxResourcesPerBucket));
    RegisterProperty(Gx1TmuPRTriggerEdge = new GX1_TMU_PR_TRIGGER_EDGE(maxResourcesPerBucket));
    RegisterProperty(Gx1TmuPRTriggerSync = new UTL_PROPERTY_STRING_PM1D(TMU_PR_TRIGGER_SYNC, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, ""));
    RegisterProperty(Gx1TmuPRTriggerSyncLine = new GX1_TMU_PR_TRIGGER_SYNC_LINE(maxResourcesPerBucket));
    RegisterProperty(Gx1TmuPRTriggerTimeDelay = new GX1_TMU_PR_TRIGGER_TIME_DELAY(maxResourcesPerBucket));
    RegisterProperty(Gx1TmuUserPrescaler = new GX1_TMU_PR_PRESCALER(maxResourcesPerBucket));
    RegisterProperty(Gx1TmuPRTriggerEventDelay = new GX1_TMU_PR_TRIGGER_EVENT_DELAY(TMU_PR_TRIGGER_EVENT_DELAY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty(new GX1_TMU_PR_TRIGGER_DELAY_SETUP());

    //------------Measure
    RegisterProperty(Gx1TmuPRInvalidMeasureValue = new GX1_TMU_PR_INVALID_MEASURE_VALUE(maxResourcesPerBucket));
    RegisterProperty(Gx1TmuPRMeasureType = new GX1_TMU_PR_MEASURE_TYPE(maxResourcesPerBucket));
    RegisterProperty(Gx1TmuPRStartCmp = new GX1_TMU_PR_COMPARATOR(TMU_PR_START_COMPARATOR, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
    RegisterProperty(Gx1TmuPRStopCmp = new GX1_TMU_PR_COMPARATOR(TMU_PR_STOP_COMPARATOR, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
    RegisterProperty(Gx1TmuPRStartEdge = new GX1_TMU_PR_EDGE(TMU_PR_START_EDGE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
    RegisterProperty(Gx1TmuPRStopEdge = new GX1_TMU_PR_EDGE(TMU_PR_STOP_EDGE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
    RegisterProperty(Gx1TmuPRSamples = new GX1_TMU_PR_SAMPLES(maxResourcesPerBucket));
    RegisterProperty(Gx1TmuPRDigitizeMode = new GX1_TMU_PR_DIGITIZE_MODE(maxResourcesPerBucket));

    Gx1TmuPRMeasureDelayRefPgid = new GX1_TMU_PR_MEASUREDELAY_REF_PGID((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket);

    RegisterProperty(Gx1TmuPRMeasureTriggerMode = new GX1_TMU_PR_MEASURE_TRIGGER_MODE(maxResourcesPerBucket));
    RegisterProperty(Gx1TmuPRPulseCount = new GX1_TMU_PR_DIGITAL_FREQ_COUNT(maxResourcesPerBucket));
    RegisterProperty(Gx1TmuPRGateTime = new GX1_TMU_READ_GATE_TIME(maxResourcesPerBucket));
    RegisterProperty(Gx1TmuPRResolution = new GX1_TMU_PR_READ_RESOLUTION(maxResourcesPerBucket));
//  Gx1TmuPRMeasureByCount = new GX1_TMU_PR_MEASURE_BY_COUNT ();

    RegisterProperty(new GX1_TMU_PR_TIMEOUT_BOOL(maxResourcesPerBucket));
//  RegisterProperty(new GX1_TMU_PR_READ_STATUS(TMU_PR_READ_STATUS, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));

    //------------Misc
    Gx1TmuPrescaler = new GX1_TMU_PRESCALER(maxResourcesPerBucket);

    RegisterProperty(Gx1TmuPRTimeout = new GX1_TMU_PR_TIMEOUT());
    RegisterProperty(new GX1_TMU_PR_INITIALIZE());

    RegisterProperty(new GX1_TMU_PR_TRIGGER_SETUP());
    RegisterProperty(new GX1_TMU_PR_MEASURE_COUNT_SETUP());
    RegisterProperty(new GX1_TMU_PR_MEASURE_SETUP());

    RegisterProperty(new GX1_TMU_PR_START());
    RegisterProperty(new GX1_TMU_PR_READ_MEASURE_AVERAGE(maxResourcesPerBucket));
    RegisterProperty(new GX1_TMU_PR_READ_MEASURE_SAMPLES());

    RegisterGDTInstrument(new GX1_TMU_GDT_Instrument(hwTypeGX1));
    RegisterGDTInstrument(new GX1_TMU_GDT_Instrument(hwTypeGX1_256));
}

////////////////////////////////////////////////////////////////////////////////
void GX1_TMU_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, LTXC::UTL_PHX_BOARD_NAME_GX1);
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, LTXC::UTL_PHX_BOARD_NAME_GX1_256);
}

////////////////////////////////////////////////////////////////////////////////
void GX1_TMU_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    switch (event)
    {
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
            break;

        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
            break;

        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            break;

        case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
        break;

        case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
            /* */// initialize property cache to match the hardware
        break;

        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: // handled by phx_system
        break;

        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD: // N/A
        break;

        case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
        break;
        default:
            break;
    }
}

namespace{
    //  gx1_tmu is a plugin idriver.  It is loaded by our instrument ConfigDriver.
    //  This eliminates the "extern C get_<>_driver_instance() method.
    class Factory: public UTL_DRIVER_MANAGER::PluginFactory<GX1_TMU_DRIVER>
    {
    public:
        Factory():
            UTL_DRIVER_MANAGER::PluginFactory<GX1_TMU_DRIVER>(DRIVER_NAME) {
            propMgr = getPropertyManager();
        }
        ~Factory() {
        }
    };
    Factory myFac;  // Our load-time instantiator.  Replaces the extern C get_driver interface.
}

////////////////////////////////////////////////////////////////////////////////
void GX1_TMU_GDT_Instrument::InitializeSpecific()
{
    char const xmlFile[] = "GX1_TMU.xml";

    // Register the GDT panel for the GX1 TMU
    RegisterPanel(DRIVER_NAME, TMU_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_GX1_TMU_Link", xmlFile, UTL_PHX_HWTYPE_GX1, GetHardwareType()));

    //  register the all possible enum values for this physical GDT instrument

    //  Measure type enums
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 0, "TMU_MEASURE_FREQUENCY", TMU_MEASURE_FREQUENCY);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 1, "TMU_MEASURE_DUTY_CYCLE", TMU_MEASURE_DUTY_CYCLE);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 2, "TMU_MEASURE_PERIOD", TMU_MEASURE_PERIOD);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 3, "TMU_MEASURE_DELAY", TMU_MEASURE_DELAY);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 4, "TMU_MEASURE_RISE_TIME", TMU_MEASURE_RISE_TIME);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 5, "TMU_MEASURE_FALL_TIME", TMU_MEASURE_FALL_TIME);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 6, "TMU_MEASURE_DIGITIZED", TMU_MEASURE_DIGITIZED);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 7, "TMU_MEASURE_PULSE_WIDTH", TMU_MEASURE_PULSE_WIDTH);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 8, "TMU_MEASURE_FREQUENCY_COUNTER", TMU_MEASURE_FREQUENCY_COUNTER);

    //  digitize mode enums
    LoadEnum(TMU_GDT_PR_DIGITIZE_MODE, 0, "TMU_DIGITIZE_ABSOLUTE", TMU_DIGITIZE_ABSOLUTE);
    LoadEnum(TMU_GDT_PR_DIGITIZE_MODE, 1, "TMU_DIGITIZE_RELATIVE", TMU_DIGITIZE_RELATIVE);

    //  trigger type enums
    LoadEnum(TMU_GDT_PR_TRIGGER_TYPE, 0, "TMU_TRIGGER_IMMEDIATE", TMU_TRIGGER_IMMEDIATE);
    LoadEnum(TMU_GDT_PR_TRIGGER_TYPE, 1, "TMU_TRIGGER_ON_PIN", TMU_TRIGGER_ON_PIN);
    LoadEnum(TMU_GDT_PR_TRIGGER_TYPE, 2, "TMU_TRIGGER_ON_SYNCREF", TMU_TRIGGER_ON_SYNCREF);

    //  trigger mode enums
    LoadEnum(TMU_GDT_PR_TRIGGER_MODE, 0, "TMU_TRIGGER_NOW", TMU_TRIGGER_NOW);
    LoadEnum(TMU_GDT_PR_TRIGGER_MODE, 1, "TMU_TRIGGER_START", TMU_TRIGGER_START);

    //start edge enums
    LoadEnum(TMU_GDT_PR_START_EDGE, 0, "TMU_RISING_EDGE", TMU_RISING_EDGE);
    LoadEnum(TMU_GDT_PR_START_EDGE, 1, "TMU_FALLING_EDGE", TMU_FALLING_EDGE);

    //start digital comparator enums
    LoadEnum(TMU_GDT_PR_START_DIGITAL_COMPARATOR, 0, "TMU_CMP_HIGH", TMU_CMP_HIGH);
    LoadEnum(TMU_GDT_PR_START_DIGITAL_COMPARATOR, 1, "TMU_CMP_LOW", TMU_CMP_LOW);

    //stop edge enums
    LoadEnum(TMU_GDT_PR_STOP_EDGE, 0, "TMU_RISING_EDGE", TMU_RISING_EDGE);
    LoadEnum(TMU_GDT_PR_STOP_EDGE, 1, "TMU_FALLING_EDGE", TMU_FALLING_EDGE);

    //stop digital comparator enums
    LoadEnum(TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, 0, "TMU_CMP_HIGH", TMU_CMP_HIGH);
    LoadEnum(TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, 1, "TMU_CMP_LOW", TMU_CMP_LOW);
}
