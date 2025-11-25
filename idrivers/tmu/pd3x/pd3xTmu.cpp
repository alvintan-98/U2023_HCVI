///////////////////////////////////////////////////////
//
//  TMU physical driver for PD3x(Stinger) on Diamondx
//
///////////////////////////////////////////////////////

#include "pd3xTmu.h"                                            // Class definition must be the first #include
#include "config/phx_pd3x/PD3xGlobals.h"
#include <XDB/Phoenix/derived/registers/PHX_PD3x.h>

#include "target_name.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "utl_PinML.h"
#include <algorithm>

#include "dev/UTLLevelsDriverSupport.h"
#include <dev/UTLDigitalSupport.h>
#include "support_lib/pd_digital/pd_support/PDDigitalSupport.h"  // For class PD3x_TMU_PR_STATE, PD3x_TMU_PR_CONNECT_PATH

#include <cmath>


using namespace LTXC;
using namespace Core;
using namespace UTL;
using namespace std;
using namespace LTXC::Cosmos;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1::CPIN;  // for EVMAP register
using namespace LTXC::PHX_PD3x::SEG1::PD3;   // for PD3x registers


#define INCLUDE_UNSUPPORTED_API  1

struct Events: public std::vector<std::pair<unsigned int, double> >
{
    enum
    {
        CLF = 1,
        CLR = 2,
        CHF = 4,
        CHR= 8,
    };
    void dump(uint32_t events = 0) const;
};

void setTraceDbgNum(const utl_IPinML& iPins, int dbgNum)
{
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::SegmentRsrcIter segItr(rsrc);
    if (!segItr.atEnd()) {
        reg.setResource(*segItr); 
        reg.write(LTXC::PHX_PD3x::SEG1::PD3::FPGA_DIAG, dbgNum);
    }
}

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

#define TM_TSU_MODE_REC_CHR  1 // 1: Start recording on DUT rising through VOH, DUT above VOH
#define TM_TSU_MODE_REC_CHF  2 // 2: Start recording on DUT falling through VOH, DUT below VOH
#define TM_TSU_MODE_REC_CLF  3 // 3: Start recording on DUT falling through VOL, DUT below VOL
#define TM_TSU_MODE_REC_CLR  4 // 4: Start recording on DUT rising through VOL, DUT above VOL


#define __CLASS_NAME__ className(__PRETTY_FUNCTION__).c_str()
    
#define dout if(0) cout
#define derr if(0) cout<<__FILE__ << ":" << __LINE__ <<":error: "
#define cinfo  if (0) cout<<__FILE__ << ":" << __LINE__ <<":warning: "
#define FUNCTION_NAME if (0) cout<<__FILE__ << ":" << __LINE__ <<":warning: " << __PRETTY_FUNCTION__ << endl /*QQQ*/
#define CASE_NAME(name) if (0) cout<<__FILE__ << ":" << __LINE__ <<":warning: " << __CLASS_NAME__ << ":"<< __FUNCTION__<<"   ( " <<name<<" )" << endl /*QQQ*/   

    char const DRIVER_NAME[] = "pd3x_tmu";


    //  AT1x_TMU is a plugin idriver.  It is loaded by our instrument ConfigDriver.
    //  This eliminates the "extern C get_<>_driver_instance() method.
    class Factory: public UTL_DRIVER_MANAGER::PluginFactory<PD3x_TMU_DRIVER>
    {
    public:
        Factory();
        ~Factory();
    };
    
    // PD3x is a plugin idriver. It is loaded by our instrument ConfigDriver.
    // This eliminates the "extern C get_<>_driver_instance() method.
    //    UTL_DRIVER_MANAGER::PluginFactory<PD3x_TMU_DRIVER> myFac(DRIVER_NAME);  // Our load-time instantiator.

    static UTL_DRIVER *driverInstance = NULL;
    static UTL_PROPERTY_MANAGER *propMgr = NULL;
    
    static UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    static PinML LatestRefPins;

    //  PD3x_TMU is a plug-in driver.  It is loaded by our instrument ConfigDriver.
    //  This eliminates the "extern C get_<>_driver_instance() method.
    Factory::Factory() :
        UTL_DRIVER_MANAGER::PluginFactory<PD3x_TMU_DRIVER>(DRIVER_NAME)
    {
        propMgr = getPropertyManager();
    }

    Factory::~Factory()
    {
        /* Intentionally left blank */
    }
    
    Factory myFac;  // Our load-time instantiator.  Replaces the extern C get_driver interface.


#define UTL_ERR_UNSUPPORTED_API UTL_ERR_INVALID_PARAMETER
    
    static void HandleInterval(const Events& events, uint32_t firstEventNo, uint32_t event1, uint32_t event2, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue);
    static void HandleDutyCycle(const Events& events, uint32_t firstEventNo, uint32_t event1, uint32_t event2, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue);
    static void HandleFrequency(const Events& events, uint32_t firstEventNo, uint32_t event1, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue);
    static void HandlePeriod(const Events& events, uint32_t firstEventNo, uint32_t event1, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue);
    static void HandleDelay(const Events& events, const Events& events_RefPin, uint32_t firstEventNo, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue);
    static void HandleDigitize(const Events& events, uint32_t firstEventNo, uint32_t event1, uint32_t event2, bool isRelative, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue);
    
    /******************************************************************************/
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
        if (edgeType == TMU_RISING_EDGE)  {
            if (comparator == TMU_CMP_HIGH)
                event = Events::CHR;
            else
                event = Events::CLR;
        }
        else {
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
        while (eventNo < numEvents && sampleNo < numSamples) {
            uint32_t numValidStamps = 0;
            double firstStamp = 0;
            double secondStamp = 0;
            
            while (eventNo < numEvents)  {
                if (events[eventNo].first & event1)  {
                    firstStamp = events[eventNo].second;
                    numValidStamps++;
                    
                    break;
                }
                
                eventNo++;
            }
            
            while (eventNo < numEvents) {
                if (events[eventNo].first & event2)  {
                    secondStamp = events[eventNo].second;
                    numValidStamps++;
                    
                    eventNo++;
                    
                    break;
                }
                eventNo++;
            }
                
            if (numValidStamps == 2) {
                double delta = secondStamp - firstStamp;
                
                if (sampleNo < numSamples) {
                    if (do_samples) p_results[sampleNo] = delta;
                    if (do_average) average += delta;
                    
                    sampleNo++;
                }
            }
        }
        
        uint32_t invalidSampleNo = sampleNo;
        if (do_samples)  {
            sampleNo = invalidSampleNo;
            while (sampleNo < numSamples) {
                p_results[sampleNo] = invalidValue;
                sampleNo++;
            }
        }
        
        if (do_average) {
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
        
        while (eventNo < numEvents) {
            if (events[eventNo].first & (event1 | event2))  {
                firstStamp = events[eventNo].second;
                break;
            }
            eventNo++;
        }
        
        while (eventNo < numEvents && sampleNo < numSamples) {
            
            double secondStamp = 0;
            
            while (eventNo < numEvents) {
                if (events[eventNo].first & (event1 | event2)) {
                    secondStamp = events[eventNo].second;
                    numValidStamps++;
                    eventNo++;
                    break;
                }
                eventNo++;
            }
            
            if (numValidStamps == 1) {
                numValidStamps = 0;
                
                double delta = secondStamp - firstStamp;
                
                if (isRelative) firstStamp = secondStamp;
                
                if (sampleNo < numSamples) {                                
                    if (do_samples) p_results[sampleNo] = delta;
                    if (do_average) average += delta;
                    
                    sampleNo++;
                }
            }
        }
        
        uint32_t invalidSampleNo = sampleNo;
        if (do_samples) {
            sampleNo = invalidSampleNo;
            while (sampleNo < numSamples) {
                p_results[sampleNo] = invalidValue;
                sampleNo++;
            }
        }
        
        if (do_average)  {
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
        
        while (eventNo < numEvents) {
            if (events[eventNo].first & event1)  {
                firstStamp = events[eventNo].second;
                numValidStamps++;
                eventNo++;
                break;
            }
            eventNo++;
        }
        
        while (eventNo < numEvents && sampleNo < numSamples) {
            double secondStamp = 0;
            double thirdStamp = 0;
            
            while (eventNo < numEvents) {
                if (events[eventNo].first & event2) {
                    secondStamp = events[eventNo].second;
                    numValidStamps++;
                    eventNo++;
                    break;
                }
                eventNo++;
            }
            
            while (eventNo < numEvents)  {
                if (events[eventNo].first & event1)  {
                    thirdStamp = events[eventNo].second;
                    numValidStamps++;
                    eventNo++;
                    break;
                }
                eventNo++;
            }
            
            if (numValidStamps == 3) {
                double delta1 = secondStamp - firstStamp;
                double delta2 = thirdStamp - firstStamp;
                
                firstStamp = thirdStamp;
                numValidStamps = 1;
                
                if (delta2) {
                    double dutyCycle = (delta1 / delta2)*100;
                    
                    if (sampleNo < numSamples) {
                        if (do_samples) p_results[sampleNo] = dutyCycle;
                        if (do_average) average += dutyCycle;
                        
                        sampleNo++;
                    }
                }
            }
        }
        
        uint32_t invalidSampleNo = sampleNo;
        if (do_samples)  {
            sampleNo = invalidSampleNo;
            while (sampleNo < numSamples) {
                p_results[sampleNo] = invalidValue;
                sampleNo++;
            }
        }
        
        if (do_average) {
            sampleNo = invalidSampleNo;
            if (sampleNo > 0)
                *p_avgvalue = average / sampleNo;
            else
                *p_avgvalue = invalidValue;
        }
    }
    
    static void HandleFrequency(const Events& events, uint32_t firstEventNo, uint32_t event1, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue)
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
        
        while (eventNo < numEvents) {
            if (events[eventNo].first & event1) {
                firstStamp = events[eventNo].second;
                numValidStamps++;
                eventNo++;
                break;
            }
            eventNo++;
        }
        
        while (eventNo < numEvents && sampleNo < numSamples) {
            double secondStamp = 0;
            
            while (eventNo < numEvents)  {
                if (events[eventNo].first & event1)  {
                    secondStamp = events[eventNo].second;
                    numValidStamps++;
                    eventNo++;
                    break;
                }
                eventNo++;
            }
            
            if (numValidStamps == 2)  {
                double delta = secondStamp - firstStamp;
                
                if (delta) {
                    delta = 1. / delta;
                    
                    firstStamp = secondStamp;
                    numValidStamps--;
                    
                    if (sampleNo < numSamples) {
                        if (do_samples) p_results[sampleNo] = delta;
                        if (do_average) average += delta;
                        
                        sampleNo++;
                    }
                }
            }
        }
        
        uint32_t invalidSampleNo = sampleNo;
        if (do_samples) {
            sampleNo = invalidSampleNo;
            while (sampleNo < numSamples) {
                p_results[sampleNo] = invalidValue;
                sampleNo++;
            }
        }
        
        if (do_average)  {
            sampleNo = invalidSampleNo;
            if (sampleNo > 0)
                *p_avgvalue = average / sampleNo;
            else
                *p_avgvalue = invalidValue;
        }
    }
    
    static void HandlePeriod(const Events& events, uint32_t firstEventNo, uint32_t event1, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue)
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
        
        while (eventNo < numEvents)  {
            if (events[eventNo].first & event1)  {
                firstStamp = events[eventNo].second;
                numValidStamps++;
                eventNo++;
            break;
            }
            eventNo++;
        }
        
        while (eventNo < numEvents && sampleNo < numSamples)  {
            double secondStamp = 0;
            
            while (eventNo < numEvents)  {
                if (events[eventNo].first & event1) {
                    secondStamp = events[eventNo].second;
                    numValidStamps++;
                    eventNo++;
                    break;
                }
                eventNo++;
            }
            
            if (numValidStamps == 2) {
                double delta = secondStamp - firstStamp;
                firstStamp = secondStamp;
                numValidStamps--;
                if (sampleNo < numSamples) {
                    if (do_samples) p_results[sampleNo] = delta;
                    if (do_average) average += delta;
                    
                    sampleNo++;
                }
            }
        }
        
        uint32_t invalidSampleNo = sampleNo;
        if (do_samples) {
            sampleNo = invalidSampleNo;
            while (sampleNo < numSamples) {
                p_results[sampleNo] = invalidValue;
                sampleNo++;
            }
        }
        
        if (do_average)  {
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
        
        while (eventNo < numEvents && sampleNo < numSamples) {
            double delta = events[eventNo].second - events_RefPin[eventNo].second;
            eventNo++;
            
            if (sampleNo < numSamples)  {
                if (do_samples) p_results[sampleNo] = delta;
                if (do_average) average += delta;
                
                sampleNo++;
            }
        }
        
        uint32_t invalidSampleNo = sampleNo;
        
        if (do_samples) {
            sampleNo = invalidSampleNo;
            while (sampleNo < numSamples) {
                p_results[sampleNo] = invalidValue;
                sampleNo++;
            }
        }
        
        if (do_average)  {
            sampleNo = invalidSampleNo;
            if (sampleNo > 0)
                *p_avgvalue = average / sampleNo;
            else
                *p_avgvalue = invalidValue;
        }
    }

    ////////////////////////////////////////////////////////////////////////////////
    // Retrieve dataSize timeStamps (records) of capture data beginning from TSU memory startAddr.
    // and separates event type (CHR, CHF, CLF, CLR) from timeStamp value
    // Uses DMA if useDma is true.
    //
    // In case dataSize greater than data stored in the TSU memory getTSUMemData will return
    // available data and put their count to the dataSize
    // TM_TSU_MEM
    ////////////////////////////////////////////////////////////////////////////////
    static void getTSUMemData(Register &reg, uint32_t addr, uint32_t numEvents, Events& events, double resolution)
    {
    
        static uint32_t tsuEvents[4] = { 1, 2, 4, 8 };
        uint32_t nMaxData = TM_TSU_MODE_ADR + 1;
        vector<uint32_t> buffer;

        buffer.resize(numEvents);
        events.resize(numEvents);
        
        reg.write(TM_TSU_MODE, (addr << TM_TSU_MODE_ADR_OFFSET) | TM_TSU_MODE_ADR_WE);
        
        if (numEvents > 3) {
            Cosmos::ArrayOfInt data((int*) buffer.data(), numEvents, false);
            reg.dmaRead(TM_TSU_MEM, data);
        }
        else {
            for (int i = 0; i < numEvents; i++)
                buffer[i] = reg.read(TM_TSU_MEM);
        }

    
        uint32_t i = 0;
        uint32_t n = 0 ;
        int64_t prevRawTimeStamp = 0;
        int64_t baseTimeStamp = 0;

        do  {
            uint32_t temp = buffer[i];
            int64_t rawTimeStamp = buffer[i] & TM_TSU_MEM_DAT;
            
            if (rawTimeStamp< prevRawTimeStamp)
                baseTimeStamp += TM_TSU_MEM_DAT+1;
            prevRawTimeStamp = rawTimeStamp;
            rawTimeStamp += baseTimeStamp;
            
            double timeStamp = rawTimeStamp * resolution;

            if ((temp & TM_TSU_MEM_CHF) && n < numEvents) {
                events[n].first = Events::CHF;
                events[n].second = timeStamp;
                n += 1;
            }
            
        if ((temp & TM_TSU_MEM_CLF) && n < numEvents) {
            events[n].first = Events::CLF;
            events[n].second = timeStamp;
            n += 1;
        }
        
        if ((temp & TM_TSU_MEM_CLR) && n < numEvents)  {
            events[n].first = Events::CLR;
            events[n].second = timeStamp;
            n += 1;
        }
        
        if ((temp & TM_TSU_MEM_CHR) && n < numEvents) {
            events[n].first = Events::CHR;
            events[n].second = timeStamp;
            n += 1;
        }
        i += 1;
        
        } while (n < numEvents && i < numEvents);
    }


    ////////////////////////////////////////////////////////////////////////////////
    // Setup TSU for measuring RiseTime : TM_TSU_MODE
    ////////////////////////////////////////////////////////////////////////////////

    static void setupRiseFallTimeMeasure(Register &reg, uint32_t measSamples, TMU_MEASURE_TYPE  measureType)
    {

        reg.write(TM_TSU_CSR, TM_TSU_CSR_EN_WE); // stopTSUMeasurement

        if (measSamples > PD3x_TMU_MAX_SAMPLES)  {
            stringstream detail;
            detail << "measSamples > " << PD3x_TMU_MAX_SAMPLES;
            COSMOS_THROW(Cosmos::OutOfBounds, "setupRiseFallTimeMeasure invalid parameters", detail.str());
        }
    
        uint32_t data = TM_TSU_MODE_C_WE | TM_TSU_MODE_REQS_WE | TM_TSU_MODE_REC_WE | TM_TSU_MODE_ADR_WE;
    
        // CHR, CLR, and REC fields
        if (measureType == TMU_MEASURE_RISE_TIME )  {
            data |= (1 << TM_TSU_MODE_CLR_OFFSET) | (1 << TM_TSU_MODE_CHR_OFFSET);
            data |= (TM_TSU_MODE_REC_CLR << TM_TSU_MODE_REC_OFFSET);
        }
        else  {
            data |= (1 << TM_TSU_MODE_CHF_OFFSET) | (1 << TM_TSU_MODE_CLF_OFFSET);
            data |= (TM_TSU_MODE_REC_CHF << TM_TSU_MODE_REC_OFFSET);
        }
    
        data |= (measSamples << TM_TSU_MODE_REQS_OFFSET);
        reg.write(TM_TSU_MODE, data);
    }
    

    ////////////////////////////////////////////////////////////////////////////////
    //  Setup TSU for measuring Delay : TM_TSU_MODE
    ////////////////////////////////////////////////////////////////////////////////

    static void setupDelayMeasure(Register &reg, uint32_t measSamples, TMUComparatorS cmp, TMUEdgeTypeS edge)
    {

        reg.write(TM_TSU_CSR, TM_TSU_CSR_EN_WE); // stopTSUMeasurement

        if (measSamples > PD3x_TMU_MAX_SAMPLES)   {
            stringstream detail;
            detail << "measSamples > " << PD3x_TMU_MAX_SAMPLES;
            COSMOS_THROW(Cosmos::OutOfBounds, "setupDelayMeasure invalid parameters", detail.str());
        }

        uint32_t data = TM_TSU_MODE_C_WE | TM_TSU_MODE_REQS_WE | TM_TSU_MODE_REC_WE | TM_TSU_MODE_ADR_WE;
        if (edge == TMU_RISING_EDGE)  {
            if (cmp == TMU_CMP_HIGH)  {
                data |= (1 << TM_TSU_MODE_CHR_OFFSET);
                data |= (TM_TSU_MODE_REC_CHR << TM_TSU_MODE_REC_OFFSET);
            }
            else  {
                data |= (1 << TM_TSU_MODE_CLR_OFFSET);
                data |= (TM_TSU_MODE_REC_CLR << TM_TSU_MODE_REC_OFFSET);
            }
        }
        else {
            if (cmp == TMU_CMP_HIGH)  {
                data |= (1 << TM_TSU_MODE_CHF_OFFSET);
                data |= (TM_TSU_MODE_REC_CHF << TM_TSU_MODE_REC_OFFSET);
            }
            else {
                data |= (1 << TM_TSU_MODE_CLF_OFFSET);
                data |= (TM_TSU_MODE_REC_CLF << TM_TSU_MODE_REC_OFFSET);
            }
        }

        data |= (measSamples << TM_TSU_MODE_REQS_OFFSET);
        reg.write(TM_TSU_MODE, data);
    }

    ////////////////////////////////////////////////////////////////////////////////
    // Setup TSU for measuring Period and Frequency : TM_TSU_MODE
    ////////////////////////////////////////////////////////////////////////////////
    
    void setupFreqPeriodMeasure(Register &reg, uint32_t measSamples, TMUEdgeTypeS startEdge)
    {
        FUNCTION_NAME;

        reg.write(TM_TSU_CSR, TM_TSU_CSR_EN_WE); // stopTSUMeasurement

        if (measSamples > PD3x_TMU_MAX_SAMPLES) {
            stringstream detail;
            detail << "measSamples > " << PD3x_TMU_MAX_SAMPLES;
            COSMOS_THROW(Cosmos::OutOfBounds, "setupFreqPeriodMeasure invalid parameters", detail.str());
        }
        
        uint32_t data = TM_TSU_MODE_C_WE | TM_TSU_MODE_REQS_WE | TM_TSU_MODE_REC_WE | TM_TSU_MODE_ADR_WE;
        // CHR, CHF, CLF, CLR fields
        if (startEdge == TMU_RISING_EDGE)   {
            data |= (1 << TM_TSU_MODE_CHR_OFFSET);
        }
        else  {
            data |= (1 << TM_TSU_MODE_CHF_OFFSET);
        }
        
        // REQS field
        data |= (measSamples << TM_TSU_MODE_REQS_OFFSET);
        reg.write(TM_TSU_MODE, data);
    }

    ////////////////////////////////////////////////////////////////////////////////
    // Start measurement and enable recording : TM_TSU_CSR, TG_MODE_STB
    ////////////////////////////////////////////////////////////////////////////////

    static void startTSUMeasurement(Register &reg, TMUTriggerTypeS trigType, uint32_t trigLine, bool patIsRunning)
    {

        uint32_t csrData = TM_TSU_CSR_EN_WE;
        uint32_t enField = 0; // defaults to disable, stop counter and recording
        
        switch (trigType)  {
        case TMU_TRIGGER_IMMEDIATE:
            enField = 1;
            if (patIsRunning)
                enField = 4;
            break;
            
        case TMU_TRIGGER_ON_PIN:
            enField = 4;
            break;
            
        case TMU_TRIGGER_ON_SYNCREF:
            enField = 3;
            csrData |= TM_TSU_CSR_TRG_WE | (trigLine << TM_TSU_CSR_TRG_OFFSET);
            break;
        }
        
    csrData |= (enField << TM_TSU_CSR_EN_OFFSET);

    reg.write(TM_TSU_CSR, csrData);
    }

    
    ////////////////////////////////////////////////////////////////////////////////
    // getTSUStatus  : TM_TSU_MODE
    // returns      TMU_STATUS_IDLE,        - TM_TSU_MODE.BUSY = 0          TM_TSU_MODE.MAX = 0
    //              TMU_STATUS_BUSY,        - TM_TSU_MODE.BUSY = 1          TM_TSU_MODE.MAX = 0
    //              TMU_STATUS_MEASURING,   - TM_TSU_MODE.BUSY = 0          TM_TSU_MODE.MAX = 1
    //              TMU_STATUS_OVERFLOW     - not applicable for the TSU
    ////////////////////////////////////////////////////////////////////////////////
    
    static TMU_STATUS getTSUStatus(Register &reg)
    {
        TMU_STATUS tsuStatus = TMU_STATUS_BUSY;
        uint32_t data = reg.read(TM_TSU_MODE);
        bool bBusy = (data & TM_TSU_MODE_BUSY);
        bool bMax = (data & TM_TSU_MODE_MAX);
        bool addr = (data && TM_TSU_MODE_ADR) >> TM_TSU_MODE_ADR_OFFSET;
        bool reqs = (data && TM_TSU_MODE_REQS) >> TM_TSU_MODE_REQS_OFFSET;
        bMax = addr >= reqs;
        
        if (bBusy == false)  {
            if (bMax == true)  {
                tsuStatus = TMU_STATUS_IDLE;
            }
        }

        return tsuStatus;
    }
    
    ////////////////////////////////////////////////////////////////////////////////
    // waitTSUMeasurement
    // returns      TRUE    - in case measurement processed normal
    //              FALSE   - in case timeout occurs
    ////////////////////////////////////////////////////////////////////////////////
    
    static bool waitTSUMeasurement(Register &reg, double fTimeOut)
    {
        struct timeval value;
        double savedTime = 0.0;
        double fElapsed = 0.0;
        
        TMU_STATUS tsuStatus = getTSUStatus(reg);
        
        if (tsuStatus == TMU_STATUS_BUSY) {
            if (gettimeofday(&value, NULL) == 0)  {
                savedTime = (double) value.tv_sec + ((double) value.tv_usec * 1e-6);
            }
            
            do {
                if (gettimeofday(&value, NULL) == 0) {
                    fElapsed = (double) value.tv_sec + ((double) value.tv_usec * 1e-6) - savedTime;
                }
                tsuStatus = getTSUStatus(reg);
                
            } while ((tsuStatus == TMU_STATUS_BUSY) && fElapsed <= fTimeOut);
        }

        return (fElapsed <= fTimeOut);
    }

    ////////////////////////////////////////////////////////////////////////////////
    // getFCStatus : TM_FREQ_CSR, TM_FREQ_CTR
    // returns      TMU_STATUS_IDLE,        - TM_FREQ_CSR.EN = 0
    //              TMU_STATUS_BUSY,        - TM_FREQ_CSR.BSY = 1
    //              TMU_STATUS_MEASURING,   - TM_FREQ_CSR.BSY = 0
    //              TMU_STATUS_OVERFLOW     - TM_FREQ_CTR.OVF = 0
    ////////////////////////////////////////////////////////////////////////////////

    static TMU_STATUS getFCStatus(Register &reg)
    {
        
        TMU_STATUS tmuStatus = TMU_STATUS_IDLE;
        uint32_t data = reg.read(TM_FREQ_CSR);
        uint32_t nEn = data & TM_FREQ_CSR_EN;
        uint32_t nBusy = data & TM_FREQ_CSR_BSY;
        uint32_t nOvf = reg.read(TM_FREQ_CTR) & TM_FREQ_CTR_OVF;

        if (nEn && nBusy)  {
            tmuStatus = TMU_STATUS_BUSY;
        }

        return tmuStatus;
    }

    ////////////////////////////////////////////////////////////////////////////////
    // waitFCMeasurement
    // returns      TRUE    - in case measurement processed normal
    //              FALSE   - in case timeout occurs
    ////////////////////////////////////////////////////////////////////////////////
    
    static bool waitFCMeasurement(Register &reg, double fTimeOut)
    {
        struct timeval value;
        double savedTime = 0.0;
        double fElapsed = 0.0;
        
        TMU_STATUS tmuStatus = getFCStatus(reg);
        
        if (tmuStatus != TMU_STATUS_IDLE)  {
            if (gettimeofday(&value, NULL) == 0) {
                savedTime = (double) value.tv_sec + ((double) value.tv_usec * 1e-6);
            }
            
            do  {
            if (gettimeofday(&value, NULL) == 0) {
                fElapsed = (double) value.tv_sec + ((double) value.tv_usec * 1e-6) - savedTime;
            }
            tmuStatus = getFCStatus(reg);
            } while ((tmuStatus != TMU_STATUS_IDLE) && fElapsed < fTimeOut);
        }
        return (fElapsed <= fTimeOut);
    }


    uint32_t transactionCounter;
}

////////////////////////////////////////////////////////////////////////////////
//  Unsupported
////////////////////////////////////////////////////////////////////////////////
#if INCLUDE_UNSUPPORTED_API == 1
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_RANGE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD3x_TMU_PR_RANGE_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

};

////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_RANGE_VMAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PD3x_TMU_PR_RANGE_VMAX(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }

    virtual void GetConstraints(double& mini, double& maxi) const;
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_RANGE_VMIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PD3x_TMU_PR_RANGE_VMIN(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }

    virtual void GetConstraints(double& mini, double& maxi) const;
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_RANGE_IMAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PD3x_TMU_PR_RANGE_IMAX(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }

    virtual void GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const;
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_RANGE_IMIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PD3x_TMU_PR_RANGE_IMIN(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }

    virtual void GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const;
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

//-------------------------------------------------------------------------------------------------------
// TMU.SetRange()
//-------------------------------------------------------------------------------------------------------
bool PD3x_TMU_PR_RANGE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const //
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetRange() is not supported on PD3x");
    return false;
}

void PD3x_TMU_PR_RANGE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
}

//-------------------------------------------------------------------------------------------------------
// PD3x_TMU_PR_RANGE_VMAX
//-------------------------------------------------------------------------------------------------------
void PD3x_TMU_PR_RANGE_VMAX::GetConstraints(double& mini, double& maxi) const //
{
    mini = 0;
    maxi = 0;
}

void PD3x_TMU_PR_RANGE_VMAX::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetRangeMax()() is not supported on PD3x");
}

//-------------------------------------------------------------------------------------------------------
// PD3x_TMU_PR_RANGE_VMIN
//-------------------------------------------------------------------------------------------------------
void PD3x_TMU_PR_RANGE_VMIN::GetConstraints(double& mini, double& maxi) const //
{
    mini = 0;
    maxi = 0;
}

void PD3x_TMU_PR_RANGE_VMIN::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetRangeMin() is not supported on PD3x");
}

//-------------------------------------------------------------------------------------------------------
// PD3x_TMU_PR_RANGE_IMAX
//-------------------------------------------------------------------------------------------------------
void PD3x_TMU_PR_RANGE_IMAX::GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const //
{
    mini = 0;
    maxi = 0;
}

void PD3x_TMU_PR_RANGE_IMAX::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetRangeMax() is not supported on PD3x");
}

//-------------------------------------------------------------------------------------------------------
// PD3x_TMU_PR_RANGE_IMIN
//-------------------------------------------------------------------------------------------------------
void PD3x_TMU_PR_RANGE_IMIN::GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const //
{
    mini = 0;
    maxi = 0;
}

void PD3x_TMU_PR_RANGE_IMIN::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetRangeMin() is not supported on PD3x");
}

////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_LEVEL_STATE: public UTL_PROPERTY_INT_PM1D
{
public:
    PD3x_TMU_PR_LEVEL_STATE(int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_INT_PM1D(propertyId, usageFlags, maxChannels, 0)
    {
    }
};

class PD3x_TMU_PR_VOH: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PD3x_TMU_PR_VOH(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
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
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetVoh() is not supported on PD3x");
    }

};

class PD3x_TMU_PR_VOH_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PD3x_TMU_PR_VOH_HYST(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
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
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetVohHysteresis() is not supported on PD3x");
    }
};

class PD3x_TMU_PR_VOL: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PD3x_TMU_PR_VOL(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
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
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetVol() is not supported on PD3x");
    }
};

class PD3x_TMU_PR_VOL_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PD3x_TMU_PR_VOL_HYST(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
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
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetVolHysteresis() is not supported on PD3x");
    }
};

class PD3x_TMU_PR_IOH: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PD3x_TMU_PR_IOH(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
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
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetIoh() is not supported on PD3x");
    }
};

class PD3x_TMU_PR_IOH_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PD3x_TMU_PR_IOH_HYST(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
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
    }
};

class PD3x_TMU_PR_IOL: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PD3x_TMU_PR_IOL(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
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
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetIol() is not supported on PD3x");
    }
};

class PD3x_TMU_PR_IOL_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PD3x_TMU_PR_IOL_HYST(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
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
    }
};

class PD3x_TMU_PR_VTRIG: public UTL_PROPERTY_FLOAT_PM1D
{

public:

    PD3x_TMU_PR_VTRIG(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :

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
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetVtrig() is not supported on PD3x");
    }

};

class PD3x_TMU_PR_VTRIG_HYST: public UTL_PROPERTY_FLOAT_PM1D
{

public:

    PD3x_TMU_PR_VTRIG_HYST(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :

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
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetVtrigHysteresis() is not supported on PD3x");
    }

};

class PD3x_TMU_PR_VLEVELS_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD3x_TMU_PR_VLEVELS_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

private:

};

class PD3x_TMU_PR_ILEVELS_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD3x_TMU_PR_ILEVELS_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

private:
};
//-----------------------------------------------------------------------------------------
// PD3x_TMU_PR_VLEVELS_SETUP
//-----------------------------------------------------------------------------------------
PD3x_TMU_PR_VLEVELS_SETUP::PD3x_TMU_PR_VLEVELS_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
}

bool PD3x_TMU_PR_VLEVELS_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const //
{
    const UTL_TMU_VLEVELS_STRUCT& st = static_cast<const UTL_TMU_VLEVELS_STRUCT&>(value);

    // Call the validate methods of the atomic properties.
    // Note that this should be done through the Property Manager so that it can save the values
    // into the property cache in the event of data entry when the Write method will not be called.

    bool success = false;

    switch (st.Task)
    {
        case UTL_TMU_VOH_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetVoh() is not supported on PD3x");
        break;
        case UTL_TMU_VOH_HYST_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetVoh() is not supported on PD3x");
        break;

        case UTL_TMU_VOL_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetVol() is not supported on PD3x");
        break;

        case UTL_TMU_VOL_HYST_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetVol() is not supported on PD3x");
        break;

        case UTL_TMU_VOHVOL_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetVohVol() is not supported on PD3x");
        break;

        case UTL_TMU_VOHVOL_HYST_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetVohVol() is not supported on PD3x");
        break;

        case UTL_TMU_VTRIG_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetVtrig() is not supported on PD3x");
        break;
        case UTL_TMU_VTRIG_HYST_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetVtrig() is not supported on PD3x");
        break;

        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (TMU VLEVELS SETUP Validate)", NO_SITES, IntS(st.Task), __FILE__, __LINE__);
        break;
    }

    return success;
}

void PD3x_TMU_PR_VLEVELS_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
}

class PD3x_TMU_PR_TEST_STATE: public UTL_PROPERTY_ENUM_PM1D<TM_RESULT>
{
public:
    PD3x_TMU_PR_TEST_STATE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    :
            UTL_PROPERTY_ENUM_PM1D<TM_RESULT>(propertyId, usageFlags, maxChannels, TM_PASS)
    {
        AddConstraint(TM_PASS);
        AddConstraint(TM_FAIL);
    }
};

class PD3x_TMU_PR_MUX_MODE: public UTL_PROPERTY_ENUM_PM1D<TMU_MUX_MODE>
{
public:
    PD3x_TMU_PR_MUX_MODE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    :
            UTL_PROPERTY_ENUM_PM1D<TMU_MUX_MODE>(propertyId, usageFlags, maxChannels, TMU_NON_MUXED)
    {
        AddConstraint(TMU_NON_MUXED);
        AddConstraint(TMU_DUAL_MUXED);
    }

    virtual void Read(const utl_IPinML& pins, TMUMuxModeM1D& value)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetMuxMode() is not supported on PD3x");
    }
};

//-----------------------------------------------------------------------------------------
// PD3x_TMU_PR_ILEVELS_SETUP
//-----------------------------------------------------------------------------------------
PD3x_TMU_PR_ILEVELS_SETUP::PD3x_TMU_PR_ILEVELS_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
}

bool PD3x_TMU_PR_ILEVELS_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const //
{
    const UTL_TMU_ILEVELS_STRUCT& st = static_cast<const UTL_TMU_ILEVELS_STRUCT&>(value);

    bool success = false;

    switch (st.Task)
    {
        case UTL_TMU_IOH_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetIoh() is not supported on PD3x");
        break;
        case UTL_TMU_IOL_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetIol() is not supported on PD3x");
        break;
        case UTL_TMU_IOHIOL_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetIohIol() is not supported on PD3x");
        break;

        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (ILEVELS SETUP Validate)", NO_SITES, IntS(st.Task), __FILE__, __LINE__);
        break;

    }
    return success;
}

void PD3x_TMU_PR_ILEVELS_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
}

class PD3x_TMU_PR_CMP_VSTATE: public UTL_PROPERTY_ENUM_PM1D<TMU_CMP_STATE>
{
public:
    PD3x_TMU_PR_CMP_VSTATE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_ENUM_PM1D<TMU_CMP_STATE>(propertyId, usageFlags, maxChannels, TMU_CMP_STATE_LOW)
    {
    }

    virtual void Read(const utl_IPinML& pins, TMUCMPStateM1D& invalue);

private:
};

//---------------------------------------------------------------------------------------------
// PD3x_TMU_PR_CMP_VSTATE
//---------------------------------------------------------------------------------------------
void PD3x_TMU_PR_CMP_VSTATE::Read(const utl_IPinML& pins, TMUCMPStateM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.ReadCompareState() is not supported on PD3x");
}

class PD3x_TMU_PR_CMP_ISTATE: public UTL_PROPERTY_ENUM_PM1D<TMU_CMP_STATE>
{
public:
    PD3x_TMU_PR_CMP_ISTATE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_ENUM_PM1D<TMU_CMP_STATE>(propertyId, usageFlags, maxChannels, TMU_CMP_STATE_LOW)
    {
    }

    virtual void Read(const utl_IPinML& pins, TMUCMPStateM1D& invalue);

private:

};

//---------------------------------------------------------------------------------------------
// PD3x_TMU_PR_CMP_ISTATE
//---------------------------------------------------------------------------------------------
void PD3x_TMU_PR_CMP_ISTATE::Read(const utl_IPinML& pins, TMUCMPStateM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.ReadCompareState() is not supported on PD3x");
}

//---------------------------------------------------------------------------------------------
// PD3x_TMU_PR_TEST_CMP_SETUP
//---------------------------------------------------------------------------------------------

class PD3x_TMU_PR_TEST_CMP_SETUP: public UTL_PROPERTY_STRUCT_PINML
{

public:
    PD3x_TMU_PR_TEST_CMP_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    :
            UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {
    }

    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

void PD3x_TMU_PR_TEST_CMP_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_TEST_CMP_STRUCT& st = static_cast<const UTL_TMU_TEST_CMP_STRUCT&>(value);

    switch (st.Type)
    {
        case TMU_CMP_VOLTAGE:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.TestCompareState() is not supported on PD3x");
        break;

        case TMU_CMP_CURRENT:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.TestCompareState() is not supported on PD3x");
        break;

        default:
            break;
    }
}

class PD3x_TMU_PR_FILTER_SETUP: public UTL_PROPERTY_STRUCT_PINML
{

public:

    PD3x_TMU_PR_FILTER_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const //
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetFilter() is not supported on PD3x");
        return false;
    }

    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
    {
    }

};

class PD3x_TMU_PR_FILTER_TYPE: public UTL_PROPERTY_ENUM_PM1D<TMU_FILTER_TYPE>
{
public:

    PD3x_TMU_PR_FILTER_TYPE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_ENUM_PM1D<TMU_FILTER_TYPE>(propertyId, usageFlags, maxChannels, TMU_FILTER_BYPASS)
    {
        AddConstraint(TMU_FILTER_BYPASS);
        AddConstraint(TMU_FILTER_LOW_PASS);
    }

    virtual void Read(const utl_IPinML& pins, TMUFilterTypeM1D& value)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetFilterType() is not supported on PD3x");
    }
};

class PD3x_TMU_PR_FILTER_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:

    PD3x_TMU_PR_FILTER_FREQUENCY(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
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
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetFilterFrequency() is not supported on PD3x");
    }
};

class PD3x_TMU_PR_MEASURE_MODE: public UTL_PROPERTY_ENUM_PM1D<TMU_MEASURE_MODE>
{
public:
    PD3x_TMU_PR_MEASURE_MODE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void Write(const utl_IPinML& pins, const EnumM1D<TMU_MEASURE_MODE>& value);
    virtual void Read(const utl_IPinML& pins, EnumM1D<TMU_MEASURE_MODE>& value)
    {
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.GetMeasureMode() is not supported on PD3x");
    }
private:

};

// TODO: set default to -1 for now since the VI driver sets it by default to now connected
PD3x_TMU_PR_MEASURE_MODE::PD3x_TMU_PR_MEASURE_MODE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
:
        UTL_PROPERTY_ENUM_PM1D<TMU_MEASURE_MODE>(propertyId, usageFlags, maxChannels, TMU_MEASURE_VOLTAGE)
{
    AddConstraint(TMU_MEASURE_VOLTAGE);
    AddConstraint(TMU_MEASURE_CURRENT);
}

void PD3x_TMU_PR_MEASURE_MODE::Write(const utl_IPinML& pins, const EnumM1D<TMU_MEASURE_MODE>& value)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, "TMU.SetMeasureMode() is not supported on PD3x");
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
class PD3x_TMU_PR_MEASUREDELAY_REF_PGID: public UTL_PROPERTY_INT_PM1D
{
public:
    PD3x_TMU_PR_MEASUREDELAY_REF_PGID(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_INT_PM1D((int) propertyId, usageFlags, maxChannels, -2)
    {
    }
};

//------------------------------------------------------------------------------
static PD3x_TMU_PR_MEASUREDELAY_REF_PGID* PD3xTmuPRMeasureDelayRefPgid;

//------------------------------------------------------------------------------
static PD::PD3x_TMU_PR_STATE *PD3xTmuPRState; // Moved to /vobs/idrivers/support_lib/pd/PDDigitalSupport.h

////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
static PD::PD3x_TMU_PR_CONNECT_PATH *PD3xTmuPRConnectPath;  // Moved to /vobs/idrivers/support_lib/pd/PDDigitalSupport.h
static PD::PD3x_TMU_PR_CONNECT_PATH *PD3xTmuPRSavedConnectPath;  // Cache used by SureTest support

////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD3x_TMU_PR_CONNECT_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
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

static PD3x_TMU_PR_CONNECT_SETUP* PD3xTmuPrConnectSetup;

////////////////////////////////////////////////////////////////////////////////
bool PD3x_TMU_PR_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const //
{
    return ValidateImpl(value);
}


////////////////////////////////////////////////////////////////////////////////
bool PD3x_TMU_PR_CONNECT_SETUP::ValidateImpl(const UTL_GENERIC_STRUCT& value) const    //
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
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "On PD3x instruments TMU.Disconnect() must be called when pattern is not running");
                return false;
            }

            result = true;
        break;

        case UTL_TMU_CONNECT_TASK:  //

            if (patternStatus.AnyEqual(DIGITAL_PATTERN_RUNNING))
            {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "On PD3x instruments TMU.Connect() must be called when pattern is not running");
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
void PD3x_TMU_PR_CONNECT_SETUP::Connect(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;

    const UTL_TMU_CONNECT_STRUCT& st = static_cast<const UTL_TMU_CONNECT_STRUCT&>(value);

    for (utl_IPinMLIter it = pins.Begin(); !it.End(); ++it)
    {
        int instance = it->GetInstance();
        uint32_t tmuState = PD3xTmuPRState->GetCache(instance);

        if (!(tmuState & TMU_CONNECTED))
        {
            PD3xTmuPRState->SetCache(instance, TMU_CONNECTED);
            PD3xTmuPRConnectPath->SetCache(instance, st.Path);
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
void PD3x_TMU_PR_CONNECT_SETUP::Disconnect(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{

    FUNCTION_NAME;

    const UTL_TMU_CONNECT_STRUCT& st = static_cast<const UTL_TMU_CONNECT_STRUCT&>(value);

    for (utl_IPinMLIter it = pins.Begin(); !it.End(); ++it)
    {
        int instance = it->GetInstance();

        uint32_t tmuState = PD3xTmuPRState->GetCache(instance);

        if (tmuState & TMU_CONNECTED)
        {
            PD3xTmuPRState->SetCache(instance, 0);
            PD3xTmuPRConnectPath->SetCache(instance, TMU_DISCONNECTED);
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
void PD3x_TMU_PR_CONNECT_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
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
class PD3x_TMU_PR_TRIGGER_TYPE: public UTL_PROPERTY_ENUM_PM1D<TMU_TRIGGER_TYPE>
{
public:
    PD3x_TMU_PR_TRIGGER_TYPE(int maxResourcesPerBucket) :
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
static PD3x_TMU_PR_TRIGGER_TYPE *PD3xTmuPRTriggerType;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_TRIGGER_EDGE: public UTL_PROPERTY_ENUM_PM1D<TMU_EDGE_TYPE>
{
public:
    PD3x_TMU_PR_TRIGGER_EDGE(int maxResourcesPerBucket) :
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
static PD3x_TMU_PR_TRIGGER_EDGE *PD3xTmuPRTriggerEdge;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
static UTL_PROPERTY_STRING_PM1D *PD3xTmuPRTriggerSync;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_TRIGGER_SYNC_LINE: public UTL_PROPERTY_INT_PM1D
{
public:
    PD3x_TMU_PR_TRIGGER_SYNC_LINE(int maxResourcesPerBucket) :
            UTL_PROPERTY_INT_PM1D(TMU_PR_TRIGGER_SYNC_LINE, UTL_PROPERTY_CACHE_ONLY,
                                  maxResourcesPerBucket,
                                  PD3x_SYNCBUS_LINE_MIN)
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void GetConstraints(int& min, int& max) const //
    {
        min = PD3x_SYNCBUS_LINE_MIN;
        max = PD3x_SYNCBUS_LINE_MAX;
    }
};

//------------------------------------------------------------------------------
static PD3x_TMU_PR_TRIGGER_SYNC_LINE *PD3xTmuPRTriggerSyncLine;

////////////////////////////////////////////////////////////////////////////////
// TRIGGER TIME DELAY
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_TRIGGER_TIME_DELAY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PD3x_TMU_PR_TRIGGER_TIME_DELAY(int maxResourcesPerBucket) :
            UTL_PROPERTY_FLOAT_PM1D(
                                    TMU_PR_TRIGGER_TIME_DELAY,
                                    UTL_PROPERTY_CACHE_ONLY,
                                    maxResourcesPerBucket,
                                    PD3x_MIN_TRIGGER_TIME_DELAY)
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void GetConstraints(double& min, double& max) const //
    {
        min = PD3x_MIN_TRIGGER_TIME_DELAY;
        max = PD3x_MAX_TRIGGER_TIME_DELAY;
    }
};

//------------------------------------------------------------------------------
static PD3x_TMU_PR_TRIGGER_TIME_DELAY *PD3xTmuPRTriggerTimeDelay;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_TRIGGER_EVENT_DELAY: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    PD3x_TMU_PR_TRIGGER_EVENT_DELAY(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxChannels, PD3x_TMU_TRIGGER_EVENT_DELAY_MIN)
    {
    }

    virtual void GetConstraints(unsigned int & min, unsigned int & max) const //
    {
        min = PD3x_TMU_TRIGGER_EVENT_DELAY_MIN;
        max = PD3x_TMU_TRIGGER_EVENT_DELAY_MAX;
    }
};

//------------------------------------------------------------------------------
static PD3x_TMU_PR_TRIGGER_EVENT_DELAY* PD3xTmuPRTriggerEventDelay;

////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_TRIGGER_DELAY_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD3x_TMU_PR_TRIGGER_DELAY_SETUP() :
            UTL_PROPERTY_STRUCT_PINML(TMU_PR_TRIGGER_DELAY_SETUP, UTL_PROPERTY_WRITE_ONLY)
    {
    }
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

////////////////////////////////////////////////////////////////////////////////
bool PD3x_TMU_PR_TRIGGER_DELAY_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const //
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
void PD3x_TMU_PR_TRIGGER_DELAY_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;
    const UTL_TMU_TRIGGER_DELAY_STRUCT& st = (const UTL_TMU_TRIGGER_DELAY_STRUCT&) value;
    utl_IPinMLIter pinItr;
    switch (st.Task)
    {
        case UTL_TMU_TIME_DELAY_TASK:
            {
                utl_IRFloatM1DIter time_iter (st.TimeDelay, pinItr);
                for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
                {
                    int instance = (*pinItr).GetInstance();
                    PD3xTmuPRTriggerTimeDelay->SetCache(instance, *time_iter); // MAKE_PD_TMU need info HZ from Cpin Trig implementation
                }
            }
            break;

        case UTL_TMU_EVENT_DELAY_TASK:
            {
                utl_IRUnsignedM1DIter event_iter (st.EventDelay, pinItr);
                for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
                {
                    int instance = (*pinItr).GetInstance();
                    PD3xTmuPRTriggerEventDelay->SetCache(instance, *event_iter);
                }
            }
            break;

        default:
            break;
    }
}

////////////////////////////////////////////////////////////////////////////////
//  TRIGGER SETUP
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_TRIGGER_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD3x_TMU_PR_TRIGGER_SETUP() :
            UTL_PROPERTY_STRUCT_PINML(
                                      TMU_PR_TRIGGER_SETUP,
                                      UTL_PROPERTY_WRITE_ONLY)
    {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

////////////////////////////////////////////////////////////////////////////////
bool PD3x_TMU_PR_TRIGGER_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const //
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
void PD3x_TMU_PR_TRIGGER_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;
    const UTL_TMU_TRIGGER_STRUCT& st = (const UTL_TMU_TRIGGER_STRUCT&) value;
    utl_IPinMLIter piter;
    utl_IPinML triggerPins;

    triggerPins = UTL_GetInternalPinML(st.TriggerPins);
    triggerPins.SetFilter(PD3x_TMU_DRIVER::GetPD3xHWAttrFilter());

    if (st.Task == UTL_TMU_TRIGGER_TASK)
    {

        for (piter = pins.Begin(); !piter.End(); ++piter)
        {
            int instance = (*piter).GetInstance();
            PD3xTmuPRTriggerType->SetCache(instance, st.Type);
            PD3xTmuPRTriggerEdge->SetCache(instance, st.Edge);
        }

        if (triggerPins.Valid()) 
        {
            for (piter = triggerPins.Begin(); !piter.End(); ++piter)
            {
                int instance = (*piter).GetInstance();
                PD3xTmuPRTriggerType->SetCache(instance, st.Type);
                PD3xTmuPRTriggerEdge->SetCache(instance, st.Edge);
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
            PD3xTmuPRTriggerType->SetCache(instance, st.Type);
            PD3xTmuPRTriggerSync->SetCache(instance, st.SyncRef);
            PD3xTmuPRTriggerSyncLine->SetCache(instance, *syncLineItr);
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
class PD3x_TMU_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PD3x_TMU_PR_INVALID_MEASURE_VALUE(int maxResourcesPerBucket) :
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
static PD3x_TMU_PR_INVALID_MEASURE_VALUE *PD3xTmuPRInvalidMeasureValue;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_MEASURE_TYPE: public UTL_PROPERTY_ENUM_PM1D<TMU_MEASURE_TYPE>
{
public:
    PD3x_TMU_PR_MEASURE_TYPE(int maxResourcesPerBucket) :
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
static PD3x_TMU_PR_MEASURE_TYPE *PD3xTmuPRMeasureType;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_READ_STATUS: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_STATUS>
{
public:
    PD3x_TMU_PR_READ_STATUS(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TMU_STATUS>(TMU_PR_READ_STATUS, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, TMU_STATUS_IDLE)
    {
        AddConstraint(UTL::TMU_STATUS_BUSY);
        AddConstraint(UTL::TMU_STATUS_MEASURING);
        AddConstraint(UTL::TMU_STATUS_OVERFLOW);
        AddConstraint(UTL::TMU_STATUS_IDLE);
    }

    virtual void Read(const utl_IPinML& pins, TMUStatusM1D& invalue);
};

void PD3x_TMU_PR_READ_STATUS::Read(const utl_IPinML& pins, TMUStatusM1D& value)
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
        if (TMU_MEASURE_FREQUENCY_COUNTER == PD3xTmuPRMeasureType->GetCache(instance))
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
class PD3x_TMU_PR_COMPARATOR: public UTL_PROPERTY_ENUM_PM1D<TMU_COMPARATOR>
{
public:
    PD3x_TMU_PR_COMPARATOR(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
            UTL_PROPERTY_ENUM_PM1D<TMU_COMPARATOR>(propertyId, usageFlags, maxResourcesPerBucket, TMU_CMP_HIGH)
    {
        AddConstraint(TMU_CMP_HIGH);
        AddConstraint(TMU_CMP_LOW);
    }
};

//------------------------------------------------------------------------------
static PD3x_TMU_PR_COMPARATOR *PD3xTmuPRStartCmp;
static PD3x_TMU_PR_COMPARATOR *PD3xTmuPRStopCmp;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_EDGE: public UTL_PROPERTY_ENUM_PM1D<TMU_EDGE_TYPE>
{
public:
    PD3x_TMU_PR_EDGE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
            UTL_PROPERTY_ENUM_PM1D<TMU_EDGE_TYPE>(propertyId, usageFlags, maxResourcesPerBucket, TMU_RISING_EDGE)
    {
        AddConstraint(TMU_RISING_EDGE);
        AddConstraint(TMU_FALLING_EDGE);
    }
};

//------------------------------------------------------------------------------
static PD3x_TMU_PR_EDGE *PD3xTmuPRStartEdge;
static PD3x_TMU_PR_EDGE *PD3xTmuPRStopEdge;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    PD3x_TMU_PR_SAMPLES(int maxResourcesPerBucket) :
            UTL_PROPERTY_UNSIGNED_PM1D(
                                       TMU_PR_SAMPLES,
                                       UTL_PROPERTY_CACHE_ONLY,
                                       maxResourcesPerBucket,
                                       PD3x_TMU_SAMPLES_MIN)
    {
    }
    void GetConstraints(unsigned int & min, unsigned int& max) const //
    {
        min = PD3x_TMU_SAMPLES_MIN;
        max = PD3x_TMU_SAMPLES_MAX;
    }
};

//------------------------------------------------------------------------------
static PD3x_TMU_PR_SAMPLES *PD3xTmuPRSamples;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_DIGITIZE_MODE: public UTL_PROPERTY_ENUM_PM1D<TMU_DIGITIZE_MODE>
{
public:
    PD3x_TMU_PR_DIGITIZE_MODE(int maxResourcesPerBucket) :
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
static PD3x_TMU_PR_DIGITIZE_MODE *PD3xTmuPRDigitizeMode;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD3x_TMU_PR_MEASURE_SETUP() :
            UTL_PROPERTY_STRUCT_PINML(TMU_PR_MEASURE_SETUP, UTL_PROPERTY_WRITE_ONLY)
    {
    }
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

////////////////////////////////////////////////////////////////////////////////
#if 1
bool PD3x_TMU_PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const //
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

            if (pins.GetAllTypes().GetNumHWTypes() != pins.GetHWTypes().GetNumHWTypes())
            { 
                std::ostringstream errmsg("");
                errmsg << "Unable to execute TMU.SetDelayMeasure API on the PD3x instrument. This API does not support a pin list that composed of multiple instrument types. The \"Pins\" argument contains the following pins that are not PD3x pins: ";
                utl_IPinML allPins = UTL_GetInternalPinML(*propMgr->GetCurrentPins());
                for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
                {
                    utl_IPinMLIter piter = allPins.Begin(*siter);
                    for (; !piter.End(); ++piter)
                    {       
                        if ((*piter).GetHardwareType() != PD3x_TMU_DRIVER::GetHWTypePD3x()){ 
                            errmsg << piter->GetPinName() << " "; 
                        }
                    }
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errmsg.str().c_str() , *propMgr->GetCurrentPins(), NO_SITES, st.RefPins, __FILE__, __LINE__);
                }
            }

            PinML refPinsPinML = st.RefPins;
            utl_IPinML refpins = UTL_GetInternalPinML(refPinsPinML);
            uint32_t numRefPins = refpins.GetNumPins();
            refpins.SetFilter(PD3x_TMU_DRIVER::GetPD3xHWAttrFilter());

            if (refpins.GetAllTypes() != pins.GetHWTypes())
            {
                std::ostringstream errmsg("");
                errmsg << "Unable to execute TMU.SetDelayMeasure API on the PD3x instrument. This API does not support a pin list that composed of multiple instrument types. The \"RefPins\" argument contains the following pins that are not PD3x pins: ";
                utl_IPinML allRefPins = UTL_GetInternalPinML(refPinsPinML);

                for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
                {
                    for (utl_IPinMLIter piter = allRefPins.Begin(*siter); !piter.End(); ++piter)
                    {
                        if ((*piter).GetHardwareType() != PD3x_TMU_DRIVER::GetHWTypePD3x()){ 
                            errmsg << piter->GetPinName() << " "; 
                        }
                    }
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errmsg.str().c_str() , *propMgr->GetCurrentPins(), NO_SITES, st.RefPins, __FILE__, __LINE__);
                }
            } 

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
void PD3x_TMU_PR_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;
    const UTL_TMU_MEASURE_STRUCT& st = (const UTL_TMU_MEASURE_STRUCT&) value;
    int numPins = pins.GetNumPins();

    utl_IPinMLIter piter;

    if (st.Samples.Valid())
        PD3xTmuPRSamples->SetCache(pins, st.Samples);
    else
        PD3xTmuPRSamples->SetCache(pins, UnsignedM1D(numPins, 1));

    switch (st.Task)
    {
        ////////////////////////////////////////////////////////////////////////
        case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK: //
        case UTL_TMU_MEASURE_RISETIME_TASK: //
        {
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();
                PD3xTmuPRMeasureType->SetCache(instance, st.Type);

                PD3xTmuPRStartCmp->SetCache(instance, TMU_CMP_LOW);
                PD3xTmuPRStartEdge->SetCache(instance, TMU_RISING_EDGE);

                PD3xTmuPRStopCmp->SetCache(instance, TMU_CMP_HIGH);
                PD3xTmuPRStopEdge->SetCache(instance, TMU_RISING_EDGE);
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
                PD3xTmuPRMeasureType->SetCache(instance, st.Type);

                PD3xTmuPRStartCmp->SetCache(instance, TMU_CMP_HIGH);
                PD3xTmuPRStartEdge->SetCache(instance, TMU_FALLING_EDGE);

                PD3xTmuPRStopCmp->SetCache(instance, TMU_CMP_LOW);
                PD3xTmuPRStopEdge->SetCache(instance, TMU_FALLING_EDGE);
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

                PD3xTmuPRMeasureType->SetCache(instance, st.Type);

                PD3xTmuPRStartCmp->SetCache(instance, st.StartComparator);
                PD3xTmuPRStartEdge->SetCache(instance, st.StartEdge);

                PD3xTmuPRStopCmp->SetCache(instance, st.StopComparator);
                if (st.StartEdge == TMU_RISING_EDGE)
                    PD3xTmuPRStopEdge->SetCache(instance, TMU_FALLING_EDGE);
                else
                    PD3xTmuPRStopEdge->SetCache(instance, TMU_RISING_EDGE);
            }
        }
        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_MEASURE_DELAY_TASK: //
        case UTL_TMU_ATOMIC_MEASURE_DELAY_TASK:  //
        {
            utl_IPinML refPins;
            refPins = UTL_GetInternalPinML(st.RefPins);
            refPins.SetFilter(PD3x_TMU_DRIVER::GetPD3xHWAttrFilter()); 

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

                    PD3xTmuPRMeasureType->SetCache(pinInstance, st.Type);
                    PD3xTmuPRMeasureType->SetCache(refInstance, st.Type);

                    PD3xTmuPRStopEdge->SetCache(pinInstance, st.StopEdge);
                    PD3xTmuPRStopCmp->SetCache(pinInstance, st.StopComparator);
                    PD3xTmuPRStartEdge->SetCache(refInstance, st.StartEdge);
                    PD3xTmuPRStartCmp->SetCache(refInstance, st.StartComparator);
                    PD3xTmuPRMeasureDelayRefPgid->SetCache(pinInstance, refPgId);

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

            for (piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();
                PD3xTmuPRMeasureType->SetCache(instance, st.Type);
                PD3xTmuPRStartEdge->SetCache(instance, st.StartEdge);
                PD3xTmuPRStartCmp->SetCache(instance, TMU_CMP_HIGH);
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

                PD3xTmuPRMeasureType->SetCache(instance, st.Type);

                PD3xTmuPRStartEdge->SetCache(instance, st.StartEdge);
                PD3xTmuPRStartCmp->SetCache(instance, TMU_CMP_HIGH);
                PD3xTmuPRStopEdge->SetCache(instance, st.StartEdge);
                PD3xTmuPRStopCmp->SetCache(instance, TMU_CMP_HIGH);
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

                PD3xTmuPRMeasureType->SetCache(instance, st.Type);

                PD3xTmuPRDigitizeMode->SetCache(instance, st.Mode);
                PD3xTmuPRStartEdge->SetCache(instance, st.StartEdge);
                PD3xTmuPRStartCmp->SetCache(instance, TMU_CMP_HIGH);

                if (st.StartEdge == TMU_RISING_EDGE)
                    PD3xTmuPRStopEdge->SetCache(instance, TMU_FALLING_EDGE);
                else
                    PD3xTmuPRStopEdge->SetCache(instance, TMU_RISING_EDGE);

                PD3xTmuPRStopCmp->SetCache(instance, TMU_CMP_HIGH);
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
class PD3x_TMU_PR_START: public UTL_PROPERTY_INT_PINML
{
public:

    PD3x_TMU_PR_START() :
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
uint32_t PD3x_TMU_PR_START::numSamplesMin(TMU_MEASURE_TYPE mtype)
{
    return PD3x_TMU_SAMPLES_MIN;
}

////////////////////////////////////////////////////////////////////////////////
uint32_t PD3x_TMU_PR_START::numSamplesMax(TMU_MEASURE_TYPE mtype)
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

bool PD3x_TMU_PR_START::validate(const utl_IPinML& pins)
{
    FUNCTION_NAME;

    TMUMeasureTypeM1D measTypeM1D;
    TMUTriggerTypeM1D trigTypeM1D;

    if (!PD3xTmuPRMeasureType->GetScalar(pins, measTypeM1D))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Different measure types set for measure pins", NO_SITES, *propMgr->GetCurrentPins(), __FILE__, __LINE__);
        return false;
    }

    if (!PD3xTmuPRTriggerType->GetScalar(pins, trigTypeM1D))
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

            uint32_t tmuState = PD3xTmuPRState->GetCache(instance);


            if ((tmuState & TMU_CONNECTED) == 0)
            {
                std::ostringstream errmsg("");
                errmsg << "Failed to perform TMU measurement for pin " << piter->GetPinName() << ". For PD3x TMU the pins must be connected prior to the measurement. Use TMU.Connect(..., TMU_DIGITAL_TO_DUT) API to make the connection.";
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errmsg.str().c_str());
                return false;
            }


            {

                TMU_MEASURE_TYPE measType = (TMU_MEASURE_TYPE) PD3xTmuPRMeasureType->GetCache(instance);
                uint32_t numSamples = PD3xTmuPRSamples->GetCache(instance);
                uint32_t eventDelay = PD3xTmuPRTriggerEventDelay->GetCache(instance);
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
                        int pgid = PD3xTmuPRMeasureDelayRefPgid->GetCache(instance);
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
            PD3xTmuPRState->SetCache(instance, tmuState | TMU_STARTED);
        }
    }
    return true;
}

void PD3x_TMU_PR_START::setup(const utl_IPinML& pins)
{
    FUNCTION_NAME;

    TMUMeasureTypeM1D measTypeM1D;
    TMUTriggerTypeM1D trigTypeM1D;

    PD3xTmuPRMeasureType->GetScalar(pins, measTypeM1D);
    PD3xTmuPRTriggerType->GetScalar(pins, trigTypeM1D);

    TMU_MEASURE_TYPE measType = measTypeM1D.GetScalarValue();

    utl_IPinMLIter piter;
    Register& reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        for (piter = pins.Begin(*siter); !piter.End(); piter++)
        {
            reg.setResource(piter->GetTesterBusResourceItem());

            int instance = piter->GetInstance();

            uint32_t numSamples = PD3xTmuPRSamples->GetCache(instance);
            uint32_t eventDelay = PD3xTmuPRTriggerEventDelay->GetCache(instance);
            uint32_t numEvents = calculateNumEvents(measType, numSamples, eventDelay);

            switch (measType)
            {
                case TMU_MEASURE_FREQUENCY: //
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) PD3xTmuPRStartEdge->GetCache(instance);
                    setupFreqPeriodMeasure(reg, numEvents, startEdge);
                }
                break;

                case TMU_MEASURE_DUTY_CYCLE:
                    {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) PD3xTmuPRStartEdge->GetCache(instance);

                    reg.write(TM_TSU_CSR, TM_TSU_CSR_EN_WE); // stopTSUMeasurement
                    
                    if (numEvents > PD3x_TMU_MAX_SAMPLES) {
                        stringstream detail;
                        detail << "measSamples > " << PD3x_TMU_MAX_SAMPLES;
                        COSMOS_THROW(Cosmos::OutOfBounds, "SetupDutyCycleTimeMeasure invalid parameters", detail.str());
                    }

                    uint32_t data = TM_TSU_MODE_C_WE | TM_TSU_MODE_REQS_WE | TM_TSU_MODE_REC_WE | TM_TSU_MODE_ADR_WE;
                    if (startEdge == TMU_RISING_EDGE)  {
                        data |= (1 << TM_TSU_MODE_CHR_OFFSET) | (1 << TM_TSU_MODE_CHF_OFFSET);
                        data |= (TM_TSU_MODE_REC_CHR << TM_TSU_MODE_REC_OFFSET);
                    }
                    else  {
                        data |= (1 << TM_TSU_MODE_CLF_OFFSET) | (1 << TM_TSU_MODE_CLR_OFFSET);
                        data |= (TM_TSU_MODE_REC_CLF << TM_TSU_MODE_REC_OFFSET);
                    }
                    data |= (numEvents << TM_TSU_MODE_REQS_OFFSET);
                    reg.write(TM_TSU_MODE, data);
                }
                break;

                case TMU_MEASURE_PERIOD: //
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) PD3xTmuPRStartEdge->GetCache(instance);
                    setupFreqPeriodMeasure(reg, numEvents, startEdge);
                }

                break;

                case TMU_MEASURE_DELAY: //
                {
                    int pinInstance = instance;
                    TMU_EDGE_TYPE stopEdge = (TMU_EDGE_TYPE) PD3xTmuPRStopEdge->GetCache(pinInstance);
                    TMU_COMPARATOR stopCmp = (TMU_COMPARATOR) PD3xTmuPRStopCmp->GetCache(pinInstance);
                    setupDelayMeasure(reg, numEvents, stopCmp, stopEdge);

                    int pgid = PD3xTmuPRMeasureDelayRefPgid->GetCache(instance);
                    utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, piter->GetSite());
                    int refInstance = srec.GetInstance();

                    reg.setResource(srec.GetTesterBusResourceItem());

                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) PD3xTmuPRStartEdge->GetCache(refInstance);
                    TMU_COMPARATOR startCmp = (TMU_COMPARATOR) PD3xTmuPRStartCmp->GetCache(refInstance);

                    setupDelayMeasure(reg, numEvents, startCmp, startEdge);
                }
                break;

                case TMU_MEASURE_RISE_TIME: //
                {
                    setupRiseFallTimeMeasure(reg, numEvents, TMU_MEASURE_RISE_TIME);
                }
                break;

                case TMU_MEASURE_FALL_TIME: //
                {
                    setupRiseFallTimeMeasure(reg, numEvents, TMU_MEASURE_FALL_TIME);
                }

                break;

                case TMU_MEASURE_DIGITIZED: //
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) PD3xTmuPRStartEdge->GetCache(instance);

                    reg.write(TM_TSU_CSR, TM_TSU_CSR_EN_WE); // stopTSUMeasurement

                    if (numEvents > PD3x_TMU_MAX_SAMPLES) {
                        stringstream detail;
                        detail << "measSamples > " << PD3x_TMU_MAX_SAMPLES;
                        COSMOS_THROW(Cosmos::OutOfBounds, "SetupDigitizeMeasure invalid parameters", detail.str());
                    }

                    uint32_t data = TM_TSU_MODE_C_WE | TM_TSU_MODE_REQS_WE | TM_TSU_MODE_REC_WE | TM_TSU_MODE_ADR_WE;
                    // CHR, CLF fields
                    data |= (1 << TM_TSU_MODE_CHR_OFFSET) | (1 << TM_TSU_MODE_CHF_OFFSET);

                    // REC field
                    if (startEdge == TMU_RISING_EDGE)
                        data |= (TM_TSU_MODE_REC_CHR << TM_TSU_MODE_REC_OFFSET);
                    else
                        data |= (TM_TSU_MODE_REC_CHF << TM_TSU_MODE_REC_OFFSET);

                    data |= (numEvents << TM_TSU_MODE_REQS_OFFSET);
                    reg.write(TM_TSU_MODE, data);
                }

                break;

                case TMU_MEASURE_PULSE_WIDTH: //
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) PD3xTmuPRStartEdge->GetCache(instance);
                    TMU_COMPARATOR startCmp = (TMU_COMPARATOR) PD3xTmuPRStartCmp->GetCache(instance);
                    TMU_EDGE_TYPE stopEdge = (TMU_EDGE_TYPE) PD3xTmuPRStopEdge->GetCache(instance);
                    TMU_COMPARATOR stopCmp = (TMU_COMPARATOR) PD3xTmuPRStopCmp->GetCache(instance);

                    reg.write(TM_TSU_CSR, TM_TSU_CSR_EN_WE); // stopTSUMeasurement

                    if (numEvents > PD3x_TMU_MAX_SAMPLES)  {
                        stringstream detail;
                        detail << "measSamples > " << PD3x_TMU_MAX_SAMPLES;
                        COSMOS_THROW(Cosmos::OutOfBounds, "SetupPulseWidthMeasure invalid parameters", detail.str());
                    }

                    uint32_t data = TM_TSU_MODE_C_WE | TM_TSU_MODE_REQS_WE | TM_TSU_MODE_REC_WE | TM_TSU_MODE_ADR_WE;
                    
                    // CHR, CHF, CLF, CLR, and REC fields
                    if (startEdge == TMU_RISING_EDGE)  {
                        if (startCmp == TMU_CMP_HIGH)  {
                            data |= (1 << TM_TSU_MODE_CHR_OFFSET);
                            data |= (TM_TSU_MODE_REC_CHR << TM_TSU_MODE_REC_OFFSET);      // QQQ
                        }
                        else  {
                            data |= (1 << TM_TSU_MODE_CLR_OFFSET);
                            data |= (TM_TSU_MODE_REC_CLR << TM_TSU_MODE_REC_OFFSET);      // QQQ
                        }
                        
                        if (stopCmp == TMU_CMP_HIGH) {
                            data |= (1 << TM_TSU_MODE_CHF_OFFSET);
                        }
                        else  {
                            data |= (1 << TM_TSU_MODE_CLF_OFFSET);
                        }
                    }
                    else  {
                        if (startCmp == TMU_CMP_HIGH)  {
                            data |= (1 << TM_TSU_MODE_CHF_OFFSET);
                            data |= (TM_TSU_MODE_REC_CHF << TM_TSU_MODE_REC_OFFSET);      // QQQ
                        }
                        else  {
                            data |= (1 << TM_TSU_MODE_CLF_OFFSET);
                            data |= (TM_TSU_MODE_REC_CLF << TM_TSU_MODE_REC_OFFSET);      // QQQ
                        }
                        
                        if (stopCmp == TMU_CMP_HIGH) {
                            data |= (1 << TM_TSU_MODE_CHR_OFFSET);
                        }
                        else  {
                            data |= (1 << TM_TSU_MODE_CLR_OFFSET);
                        }
                    }
                    
                    // REQS field
                    data |= (numEvents << TM_TSU_MODE_REQS_OFFSET);
                    reg.write(TM_TSU_MODE, data);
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

void PD3x_TMU_PR_START::start(const utl_IPinML& pins)
{
    FUNCTION_NAME;

    TMUMeasureTypeM1D measTypeM1D;

    if (!PD3xTmuPRMeasureType->GetScalar(pins, measTypeM1D))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Different measure types set for measure pins", NO_SITES, *propMgr->GetCurrentPins(), __FILE__, __LINE__);
        return;
    }

    TMU_MEASURE_TYPE measType = measTypeM1D.GetScalarValue();

    TMUTriggerTypeM1D trigTypeM1D;

    if (!PD3xTmuPRTriggerType->GetScalar(pins, trigTypeM1D))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Different trigger types set for measure pins", NO_SITES, *propMgr->GetCurrentPins(), __FILE__, __LINE__);
        return;
    } 

    TMU_TRIGGER_TYPE trigType = trigTypeM1D.GetScalarValue();

    IntM1D syncLineM1D;

    if (!PD3xTmuPRTriggerSyncLine->GetScalar(pins, syncLineM1D))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Different sync lines set for measure pins", NO_SITES, *propMgr->GetCurrentPins(), __FILE__, __LINE__);
        return;
    }

    int syncLine = syncLineM1D.GetScalarValue();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    bool  patIsRunning = true;

    {
        reg.setResource(*Core::SegmentRsrcIter(rsrc));
        int tCnt = (reg.read(PAT_START_CSR) & PAT_START_CSR_PSCTR) >> PAT_START_CSR_PSCTR_OFFSET;
        int rCnt = (reg.read(RESUME_CSR) & RESUME_CSR_RESCTR) >> RESUME_CSR_RESCTR_OFFSET;
        patIsRunning = reg.getStatusItem("PAT_BUSY")->isSet();
        transactionCounter = tCnt + rCnt;
    }

    if (measType == TMU_MEASURE_DELAY)
    {
        std::map<Core::Resource, bool> segmentsItered;

        for (Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter)
        {
            segmentsItered[*segIter] = true;
            reg.setResource(*segIter);
            startTSUMeasurement(reg, trigType, syncLine, patIsRunning);
        }

        utl_IPinML refPins = UTL_GetInternalPinML(LatestRefPins);
        refPins.SetFilter(PD3x_TMU_DRIVER::GetPD3xHWAttrFilter());

        TMUTriggerTypeM1D refTrigTypeM1D;

        if (!PD3xTmuPRTriggerType->GetScalar(refPins, refTrigTypeM1D))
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
            if (segmentsItered.find(*segIter) == segmentsItered.end())
                {
                    reg.setResource(*segIter);
                    startTSUMeasurement(reg, refTrigType, 0, patIsRunning);
                }
        }
    }
    else
    {
        for (Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter)
        {
            reg.setResource(*segIter);
            startTSUMeasurement(reg, trigType, syncLine, patIsRunning);
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
void PD3x_TMU_PR_START::Write(const utl_IPinML& pins, const int& value)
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

class PD3x_TMU_PR_TIMEOUT: public UTL_PROPERTY_FLOAT_S
{
public:
    PD3x_TMU_PR_TIMEOUT()
    :
            UTL_PROPERTY_FLOAT_S(TMU_PR_TIMEOUT,
                                 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                                 1.0)
    {
    }
    void GetConstraints(double& min, double& max) const //
    {
        min = PD3x_TMU_TIMEOUT_MIN;
        max = PD3x_TMU_TIMEOUT_MAX;
    }
};

//------------------------------------------------------------------------------
PD3x_TMU_PR_TIMEOUT *PD3xTmuPRTimeout;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_TIMEOUT_BOOL: public UTL_PROPERTY_BOOL_PM1D
{
public:
    PD3x_TMU_PR_TIMEOUT_BOOL(int maxResourcesPerBucket) :
            UTL_PROPERTY_BOOL_PM1D(
                                   TMU_PR_TIMEOUT_BOOL,
                                   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE),
                                   maxResourcesPerBucket,
                                   FALSE)
    {
    }

    void Read(const utl_IPinML& pins, BoolM1D& value);
}*PD3xTmuPRTimeoutBool;

////////////////////////////////////////////////////////////////////////////////
// TMU.Wait
void PD3x_TMU_PR_TIMEOUT_BOOL::Read(const utl_IPinML& pins, BoolM1D& value)
{
    FUNCTION_NAME;

    Resource resourcesTMU;
    utl_IPinMLIter piter;
    utl_IRWBoolM1DIter viter(value, piter);

    Register& reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    double timeOutValue = PD3xTmuPRTimeout->GetCache();

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        for (piter = pins.Begin(*siter); !piter.End(); ++piter)
        {
            int instance = (*piter).GetInstance();
            TMU_MEASURE_TYPE measureType = (TMU_MEASURE_TYPE) PD3xTmuPRMeasureType->GetCache(instance);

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
                    *viter = !waitTSUMeasurement(reg, timeOutValue);
                break;

                case UTL::TMU_MEASURE_DELAY: //
                {
                    reg.setResource(piter->GetTesterBusResourceItem());
                    uint32_t timeout1 = !waitTSUMeasurement(reg, timeOutValue);

                    int pgid = PD3xTmuPRMeasureDelayRefPgid->GetCache(instance);
                    utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, piter->GetSite());

                    instance = srec.GetInstance();
                    reg.setResource(srec.GetTesterBusResourceItem());

                    uint32_t timeout2 = !waitTSUMeasurement(reg, timeOutValue);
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
            timeout[segItr->getRegisterBus().getUid()] = !waitFCMeasurement(reg, timeOutValue);
        }

        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {

            for (piter = pins.Begin(*siter); !piter.End(); ++piter)
            {
                const int instance = (*piter).GetInstance();
                TMU_MEASURE_TYPE measureType = (TMU_MEASURE_TYPE) PD3xTmuPRMeasureType->GetCache(instance);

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
    if (value.AnyEqual(true) && !UTL_PROPERTY_MANAGER::GetSimulation())
    {
        reg.setResource(*Core::SegmentRsrcIter(pins.GetFilteredTesterBusResource()));
        int tCnt = (reg.read(PAT_START_CSR) & PAT_START_CSR_PSCTR) >> PAT_START_CSR_PSCTR_OFFSET;
        int rCnt = (reg.read(RESUME_CSR) & RESUME_CSR_RESCTR) >> RESUME_CSR_RESCTR_OFFSET;
        if (transactionCounter == tCnt + rCnt)
        {
            if (!(reg.getStatusItem("KEEP_ALIVE")->isSet() | reg.getStatusItem("PAT_BUSY")->isSet() | reg.getStatusItem("PAT_RUN_EN")->isSet()))
            {
                stringstream s;
                TMUMeasureTypeM1D measureType;
                PD3xTmuPRMeasureType->GetScalar(pins,measureType);

                s << "On PD3x instrument pattern execution is required for performing any TMU measurements. Timeout detected for TMU measurement "
                  <<  measureType
                  << "  on pins "
                  << *propMgr->GetCurrentPins()
                  << ". No pattern execution detected during the TMU measurement.";

                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, s.str().c_str());
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// Measure Frequency By Count
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_MEASURE_TRIGGER_MODE: public UTL_PROPERTY_ENUM_PM1D<TMU_TRIGGER_MODE>
{
public:
    PD3x_TMU_PR_MEASURE_TRIGGER_MODE(int maxResourcesPerBucket) :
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

PD3x_TMU_PR_MEASURE_TRIGGER_MODE *PD3xTmuPRMeasureTriggerMode;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_DIGITAL_FREQ_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    PD3x_TMU_PR_DIGITAL_FREQ_COUNT(int maxResourcesPerBucket) :
            UTL_PROPERTY_UNSIGNED_PM1D(
                                       TMU_PR_DIGITAL_FREQ_COUNT,
                                       UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE),
                                       maxResourcesPerBucket,
                                       PD3x_TMU_PULSE_COUNT_MIN)
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void GetConstraints(unsigned int & min, unsigned int & max) const //
    {
        min = PD3x_TMU_PULSE_COUNT_MIN;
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

            reg.setResource(piter->GetTesterBusResourceItem());
            uint32_t regVal = reg.read(TM_FREQ_CTR);
            uint32_t pulseCount = (regVal & TM_FREQ_CTR_OVF) ? 0xFFFFFFFF : ((regVal & TM_FREQ_CTR_CTR) >> TM_FREQ_CTR_CTR_OFFSET);
            (*viter) = pulseCount;
        }

        if (UTL_PROPERTY_MANAGER::GetSimulation())
        {
            for (piter = pins.Begin(); !piter.End(); piter++)
                *viter = 0;
        }

    }

};

PD3x_TMU_PR_DIGITAL_FREQ_COUNT *PD3xTmuPRPulseCount;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_READ_GATE_TIME: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PD3x_TMU_READ_GATE_TIME(int maxResourcesPerBucket) :
            UTL_PROPERTY_FLOAT_PM1D(TMU_READ_GATE_TIME, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket, PD3x_TMU_GATE_TIME_MIN)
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
            (*viter) = (reg.read(TM_FREQ_GATE) * resolution);  // getGateTime
        }
    }
}*PD3xTmuPRGateTime;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_READ_RESOLUTION: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PD3x_TMU_PR_READ_RESOLUTION(int maxResourcesPerBucket) :
            UTL_PROPERTY_FLOAT_PM1D(TMU_PR_READ_RESOLUTION, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket, PD3x_TMU_READ_RESOLUTION_MIN)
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
            double gateTime = (reg.read(TM_FREQ_GATE) * resolution); // getGateTime
            if (gateTime > 0)
                *viter = (1. / gateTime);
            else
                *viter = NAN;
        }
    }
}*PD3xTmuPRResolution;

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_MEASURE_COUNT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD3x_TMU_PR_MEASURE_COUNT_SETUP() :
            UTL_PROPERTY_STRUCT_PINML(TMU_PR_MEASURE_COUNT_SETUP, UTL_PROPERTY_WRITE_ONLY)
    {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void Setup(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};


////////////////////////////////////////////////////////////////////////////////
bool PD3x_TMU_PR_MEASURE_COUNT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const //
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
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "TMU_TRIGGER_START requires Trigger location PD3x TMU.MeasureFrequencyByCount()");
                return false;
            }
            else
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Synchronous measurements are not supported for PD3x TMU.MeasureFrequencyByCount()", NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
            }

        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported version of API TMU.MeasureFrequencyByCount()", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
    }

    return true;
}

void PD3x_TMU_PR_MEASURE_COUNT_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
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
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "TMU_TRIGGER_START requires Trigger location PD3x TMU.MeasureFrequencyByCount()");
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
void PD3x_TMU_PR_MEASURE_COUNT_SETUP::Setup(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;
    const UTL_TMU_MEASURE_COUNT_STRUCT& st = (const UTL_TMU_MEASURE_COUNT_STRUCT&) value;
    TMUTriggerTypeM1D trigTypeM1D;

    if (!PD3xTmuPRTriggerType->GetScalar(pins, trigTypeM1D))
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
        uint32_t tmuState = PD3xTmuPRState->GetCache(nInstance);
        if ((tmuState & TMU_CONNECTED) == 0)
        {
            std::ostringstream errmsg("");
            errmsg << "Failed to perform TMU measurement for pin " << piter->GetPinName() << ". For PD3x TMU the pins must be connected prior to the measurement. Use TMU.Connect(..., TMU_DIGITAL_TO_DUT) API to make the connection.";
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errmsg.str().c_str());
            return;
        }

        ////////////////////////////////////////////////////////////////////////
        // Gate Time Calculations: maxFrequency and maximum value of desired gateTime.
        double frequency = *expIter;
        unsigned int pulseCount = *pulseIter;

        if (pulseCount == 0 || frequency == 0)
        {
            pulseCount = PD3x_DFLT_PULSE_COUNT;
            frequency = PD3x_DFLT_FREQUENCY;
        }

        gateTime = max(pulseCount / frequency, gateTime);

        maxFrequency = max(maxFrequency, frequency);
 
        ////////////////////////////////////////////////////////////////////////
        // Update caches
        PD3xTmuPRMeasureType->SetCache(nInstance, TMU_MEASURE_FREQUENCY_COUNTER);

        ////////////////////////////////////////////////////////////////////////
        // Per pin setup
        TMUEdgeTypeS triggerEdge = PD3xTmuPRTriggerEdge->GetCache(nInstance);
        reg.setResource((*piter).GetTesterBusResourceItem());

        uint32_t data = TM_FREQ_CTR_EN_WE | (1 << TM_FREQ_CTR_EN_OFFSET);
        data |= TM_FREQ_CTR_CMP_WE | ((triggerEdge == TMU_RISING_EDGE ? 1 : 0) << TM_FREQ_CTR_CMP_OFFSET);
        reg.write(TM_FREQ_CTR, data);

        double fDelay(0.0);
        data = (uint32_t) (fDelay / TM_GATE_DLY_DLY_LSB);
        reg.write(TM_GATE_DLY, data);
    }

    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    ////////////////////////////////////////////////////////////////////////////
    //
    hwc.usDelay().clear();  // Clear any remnants delay.
    for (Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter)
    {
        reg.setResource(segIter.getFirstResourceItem());
        Core::HwStatus::TagPtr tag(reg.getTag(0));
        tag->append(Core::HwStatus::Event(reg.getStatusItem("PE_BUSY"), Core::HwStatus::IsClear), 1000);  // 1ms timeout
        hwc.usDelay() |= tag.get();
    }
    hwc.usDelay().wait();  // wait for prime done for all segments

    ////////////////////////////////////////////////////////////////////////////
    // clipping gate time
    gateTime = min(gateTime, min(PD3x_TMU_GATE_TIME_MAX, PD3x_TMU_PULSE_COUNT_MAX / maxFrequency));

    ////////////////////////////////////////////////////////////////////////////
    // Per segment setup

    long double periodRatio = UTLTestProgSupport::GetActivePeriodRatio();
    long double resolution = TM_FREQ_GATE_GATE_LSB * periodRatio;

    for (Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter)
    {
        reg.setResource(*segIter);

        uint32_t gate = (uint32_t) trunc(gateTime / resolution);
        reg.write(TM_FREQ_GATE, gate);

        uint32_t data = TM_FREQ_CSR_EN_WE | (2 << TM_FREQ_CSR_EN_OFFSET);
        reg.write(TM_FREQ_CSR, data);
    }
}

////////////////////////////////////////////////////////////////////////////////
//  Measure Read
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
{
private:
    Events events;
    Events refEvents;

public:
    ////////////////////////////////////////////////////////////////////////////
    PD3x_TMU_PR_READ_MEASURE_AVERAGE(int maxResourcesPerBucket) :
            UTL_PROPERTY_FLOAT_PM1D(TMU_PR_READ_AVERAGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE/* + UTL_PROPERTY_THREAD_SAFE*/), maxResourcesPerBucket, 0) //unable to be thread safe due to register writes and TMU_PR_TIMEOUT_BOOL
    {
    }

////////////////////////////////////////////////////////////////////////////
    void ReadFrequencyByCount(const utl_IPinML& pins, FloatM1D& retValue)
    {
        long double periodRatio = UTLTestProgSupport::GetActivePeriodRatio();
        long double resolution = TM_FREQ_GATE_GATE_LSB * periodRatio;
        TMUTriggerTypeM1D trigTypeM1D;
        PD3xTmuPRTriggerType->GetScalar(pins, trigTypeM1D);
        TMU_TRIGGER_TYPE trigType = trigTypeM1D.GetScalarValue();

        Core::Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
        const Resource rsrc(pins.GetFilteredTesterBusResource());
        bool timeout = false;
        double timeOutValue = PD3xTmuPRTimeout->GetCache();
        for (LTXC::Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
        {
            HWContext& hwc = TesterBusIf().getThreadInfo().getHWContext();
            HWContext::ResourcePusher pushit(hwc, *segItr);
            Register& reg = hwc.getRegister();
            reg.setResource(segItr->getFirstResourceItem());
            timeout |= !waitFCMeasurement(reg, timeOutValue);
            if (trigType != TMU_TRIGGER_IMMEDIATE)
                break;
        }      
        double gateTime = (reg.read(TM_FREQ_GATE) * resolution); // getGateTime

        // User resets test program from the OpTool
        if (!UTL_DRIVER_MANAGER::NotInReset()) return;

        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter(retValue, piter);

        for (piter = pins.Begin(); !piter.End(); ++piter) 
        {
            Core::Resource const pinRsrc((*piter).GetTesterBusResourceItem());
            const int instance = (*piter).GetInstance();
            double invalidValue = PD3xTmuPRInvalidMeasureValue->GetCache(instance);

            reg.setResource(pinRsrc);
            uint32_t regVal = reg.read(TM_FREQ_CTR);
            uint32_t pulseCount = (regVal & TM_FREQ_CTR_OVF) ? 0xFFFFFFFF : ((regVal & TM_FREQ_CTR_CTR) >> TM_FREQ_CTR_CTR_OFFSET);
            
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

    void Read(const utl_IPinML& pins, FloatM1D& retValue)
    {
#if 1
        if (TMU_MEASURE_FREQUENCY_COUNTER == (TMU_MEASURE_TYPE) PD3xTmuPRMeasureType->GetCache(pins.Begin()->GetInstance()))
        {
            ReadFrequencyByCount(pins, retValue);
            return;
        }
#endif
        long double periodRatio = UTLTestProgSupport::GetActivePeriodRatio();
        //long double resolution = TM_FREQ_GATE_GATE_LSB * periodRatio;
        long double resolution = TM_TSU_STMP_DAT_LSB * periodRatio;

        BoolM1D timeout(pins.GetNumPins());
        propMgr->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, timeout);

        Core::Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());

        ////////////////////////////////////////////////////////////////////////////
        const Resource rsrc(pins.GetFilteredTesterBusResource());

        for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
        {
            reg.setResource(*segiter);
            reg.write(TM_TSU_MODE, TM_TSU_MODE_C_WE);
        }

        TMUMeasureTypeM1D measTypeM1D;
        Core::Resource refRsrc;
        TMU_MEASURE_TYPE measType = (TMU_MEASURE_TYPE) -1;

        if (PD3xTmuPRMeasureType->GetScalar(pins, measTypeM1D))
        {
            measType = measTypeM1D.GetScalarValue();

            if (measType == TMU_MEASURE_DELAY)
            {
                utl_IPinML refPins = UTL_GetInternalPinML(LatestRefPins);
                refPins.SetFilter(PD3x_TMU_DRIVER::GetPD3xHWAttrFilter());

                Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
                Core::Register &reg(hwc.getRegister());
                refRsrc = refPins.GetFilteredTesterBusResource();

                for (Core::SegmentRsrcIter segIter(refRsrc); !segIter.atEnd(); ++segIter)
                {
                    reg.setResource(*segIter);
                    reg.write(TM_TSU_MODE, TM_TSU_MODE_C_WE);
                }
            } 
        } 

        for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
        {
            reg.setResource(*segiter);
            reg.write(TM_TSU_CSR, TM_TSU_CSR_EN_WE); // stopTSUMeasurement
        }

        if (measType == TMU_MEASURE_DELAY)
        {
            for (Core::SegmentRsrcIter segIter(refRsrc); !segIter.atEnd(); ++segIter)
            {
                reg.setResource(*segIter);
                reg.write(TM_TSU_CSR, TM_TSU_CSR_EN_WE); // stopTSUMeasurement
            }
        } 
        ////////////////////////////////////////////////////////////////////////////

        // User resets test program from the OpTool
        if (!UTL_DRIVER_MANAGER::NotInReset()) return;

        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter(retValue, piter);
        utl_IRWBoolM1DIter titer(timeout, piter);

        for (piter = pins.Begin(); !piter.End(); ++piter)
        {
            Core::Resource const pinRsrc((*piter).GetTesterBusResourceItem());
            const int instance = (*piter).GetInstance();

            TMU_MEASURE_TYPE measureType = (TMU_MEASURE_TYPE) PD3xTmuPRMeasureType->GetCache(instance);

            uint32_t numSamples = (uint32_t) PD3xTmuPRSamples->GetCache(instance);
            double invalidValue = PD3xTmuPRInvalidMeasureValue->GetCache(instance);

            uint32_t numEvents = calculateNumEvents(measureType, numSamples, PD3xTmuPRTriggerEventDelay->GetCache(instance));
            uint32_t firstEventNo = calculateNumEvents(measureType, 0, PD3xTmuPRTriggerEventDelay->GetCache(instance));

            reg.setResource(pinRsrc);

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

                    getTSUMemData(reg, 0, numEvents, events, resolution);
                    HandleInterval(events, firstEventNo, event1, event2, NULL, viter, numSamples, invalidValue);
                }
                break;

                case UTL::TMU_MEASURE_FALL_TIME: //
                {

                    event1 = Events::CHF;
                    event2 = Events::CLF;

                    getTSUMemData(reg, 0, numEvents, events, resolution);
                    HandleInterval(events, firstEventNo, event1, event2, NULL, viter, numSamples, invalidValue);
                }
                break;

                case UTL::TMU_MEASURE_DELAY: //
                {
                    getTSUMemData(reg, 0, numEvents, events, resolution);

                    int pgid = PD3xTmuPRMeasureDelayRefPgid->GetCache(instance);
                    utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, piter->GetSite());
                    int refInstance = srec.GetInstance();
                    reg.setResource(srec.GetTesterBusResourceItem());

                    getTSUMemData(reg, 0, numEvents, refEvents, resolution);
                    HandleDelay(events, refEvents, firstEventNo, NULL, viter, numSamples, invalidValue);
                    //  events.dump();
                    //  refEvents.dump();
                }
                break;

                case UTL::TMU_MEASURE_PULSE_WIDTH: //
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) PD3xTmuPRStartEdge->GetCache(instance);
                    TMU_COMPARATOR startComparator = (TMU_COMPARATOR) PD3xTmuPRStartCmp->GetCache(instance);
                    TMU_EDGE_TYPE stopEdge = (TMU_EDGE_TYPE) PD3xTmuPRStopEdge->GetCache(instance);
                    TMU_COMPARATOR stopComparator = (TMU_COMPARATOR) PD3xTmuPRStopCmp->GetCache(instance);

                    event1 = convertToTsuEvent(startEdge, startComparator);
                    event2 = convertToTsuEvent(stopEdge, stopComparator);

                    getTSUMemData(reg, 0, numEvents, events, resolution);
                    HandleInterval(events, firstEventNo, event1, event2, NULL, viter, numSamples, invalidValue);
                }
                break;

                case UTL::TMU_MEASURE_DUTY_CYCLE: //
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) PD3xTmuPRStartEdge->GetCache(instance);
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

                    getTSUMemData(reg, 0, numEvents, events, resolution);
                    HandleDutyCycle(events, 0, event1, event2, NULL, viter, numSamples, invalidValue);
                }
                break;

                case UTL::TMU_MEASURE_DIGITIZED:  
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) PD3xTmuPRStartEdge->GetCache(instance);
                    TMU_DIGITIZE_MODE digMode = (TMU_DIGITIZE_MODE) PD3xTmuPRDigitizeMode->GetCache(instance);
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

                    getTSUMemData(reg, 0, numEvents, events, resolution);
                    HandleDigitize(events, 0, event1, event2, digMode != TMU_DIGITIZE_ABSOLUTE, NULL, viter, numSamples, invalidValue);
                }
                break;

                case UTL::TMU_MEASURE_FREQUENCY: //
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) PD3xTmuPRStartEdge->GetCache(instance);
                    if (startEdge == TMU_RISING_EDGE)
                    {
                        event1 = Events::CHR;
                    }
                    else
                    {
                        event1 = Events::CHF;
                    }

                    getTSUMemData(reg, 0, numEvents, events, resolution);
                    HandleFrequency(events, 0, event1, NULL, viter, numSamples, invalidValue);
                }
                break;

                case UTL::TMU_MEASURE_PERIOD: 
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) PD3xTmuPRStartEdge->GetCache(instance);
                    if (startEdge == TMU_RISING_EDGE)
                    {
                        event1 = Events::CHR;
                    }
                    else
                    {
                        event1 = Events::CHF;
                    }

                    getTSUMemData(reg, 0, numEvents, events, resolution);
                    HandlePeriod(events, 0, event1, NULL, viter, numSamples, invalidValue);
                }
                break;

                case UTL::TMU_MEASURE_FREQUENCY_COUNTER: // Handled above
                default:
                    //UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unknown measure type", *ThePropertyManager->GetCurrentPins(), NO_SITES, UTL::EnumS<UTL::TMU_MEASURE_TYPE> measureType, __FILE__, __LINE__);
                break;
            }
        }
    }

};
////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_READ_MEASURE_SAMPLES: public UTL_PROPERTY_FLOAT_PM2D
{
private:
    Events events;
    Events refEvents;

public:

    ////////////////////////////////////////////////////////////////////////////
    PD3x_TMU_PR_READ_MEASURE_SAMPLES() :
            UTL_PROPERTY_FLOAT_PM2D(TMU_PR_READ_SAMPLES, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE/* + UTL_PROPERTY_THREAD_SAFE*/)) //unable to be thread safe due to register writes and TMU_PR_TIMEOUT_BOOL
    {
    }

    ////////////////////////////////////////////////////////////////////////////

    void Read(const utl_IPinML& pins, FloatM2D& retValue)
    {

        long double periodRatio = UTLTestProgSupport::GetActivePeriodRatio();
        //long double resolution = TM_FREQ_GATE_GATE_LSB * periodRatio;
        long double resolution = TM_TSU_STMP_DAT_LSB * periodRatio;


        int results_dim = retValue.GetSize(1);

        BoolM1D timeout(pins.GetNumPins());

        DelayManager->WaitForSystem();

        propMgr->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, timeout);

        Core::Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());

        ////////////////////////////////////////////////////////////////////////////
        const Resource rsrc(pins.GetFilteredTesterBusResource());

        for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
        {
            reg.setResource(*segiter);
            reg.write(TM_TSU_MODE, TM_TSU_MODE_C_WE);
        }

        TMUMeasureTypeM1D measTypeM1D;
        Core::Resource refRsrc;
        TMU_MEASURE_TYPE measType = (TMU_MEASURE_TYPE) -1;

        if (PD3xTmuPRMeasureType->GetScalar(pins, measTypeM1D))
        {
            measType = measTypeM1D.GetScalarValue();

            if (measType == TMU_MEASURE_DELAY)
            {
                utl_IPinML refPins = UTL_GetInternalPinML(LatestRefPins);
                refPins.SetFilter(PD3x_TMU_DRIVER::GetPD3xHWAttrFilter());

                Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
                Core::Register &reg(hwc.getRegister());
                refRsrc = refPins.GetFilteredTesterBusResource();

                for (Core::SegmentRsrcIter segIter(refRsrc); !segIter.atEnd(); ++segIter)
                {
                    reg.setResource(*segIter);
                    reg.write(TM_TSU_MODE, TM_TSU_MODE_C_WE);
                }
            } 
        } 

        for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
        {
            reg.setResource(*segiter);
            reg.write(TM_TSU_CSR, TM_TSU_CSR_EN_WE); // stopTSUMeasurement
        }

        if (measType == TMU_MEASURE_DELAY)
        {
            for (Core::SegmentRsrcIter segIter(refRsrc); !segIter.atEnd(); ++segIter)
            {
                reg.setResource(*segIter);
                reg.write(TM_TSU_CSR, TM_TSU_CSR_EN_WE); // stopTSUMeasurement
            }
        } 
        ////////////////////////////////////////////////////////////////////////////

        // User resets test program from the OpTool
        if (!UTL_DRIVER_MANAGER::NotInReset()) return;

        utl_IPinMLIter piter;
        utl_IRWBoolM1DIter titer(timeout, piter);

        SITE prevSite(MAX_SUPPORTED_SITES);
        double *start, *stop;

        for (piter = pins.Begin(); !piter.End(); ++piter) 
        {
            Core::Resource pinRsrc((*piter).GetTesterBusResourceItem()); 
            SITE site(piter->GetSite());
            if (site != prevSite) {
                FloatS2DRef tmpRef(retValue[site]);
                tmpRef.GetPointers(start, stop);
                prevSite = site;
            }
            const int instance = (*piter).GetInstance();

            TMU_MEASURE_TYPE measureType = (TMU_MEASURE_TYPE) PD3xTmuPRMeasureType->GetCache(instance);

            uint32_t numSamples = (uint32_t) PD3xTmuPRSamples->GetCache(instance);
            double invalidValue = PD3xTmuPRInvalidMeasureValue->GetCache(instance);

            uint32_t numEvents = calculateNumEvents(measureType, numSamples, PD3xTmuPRTriggerEventDelay->GetCache(instance));
            uint32_t firstEventNo = calculateNumEvents(measureType, 0, PD3xTmuPRTriggerEventDelay->GetCache(instance));

            reg.setResource(pinRsrc);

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

                    getTSUMemData(reg, 0, numEvents, events, resolution);
                    HandleInterval(events, firstEventNo, event1, event2, p_res, NULL, numSamples, invalidValue);
                }
                break;

                case UTL::TMU_MEASURE_FALL_TIME: //
                {

                    event1 = Events::CHF;
                    event2 = Events::CLF;

                    getTSUMemData(reg, 0, numEvents, events, resolution);
                    HandleInterval(events, firstEventNo, event1, event2, p_res, NULL, numSamples, invalidValue);
                }
                break;

                case UTL::TMU_MEASURE_DELAY: //
                {
                    getTSUMemData(reg, 0, numEvents, events, resolution);

                    int pgid = PD3xTmuPRMeasureDelayRefPgid->GetCache(instance);
                    utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, piter->GetSite());
                    int refInstance = srec.GetInstance();

                    reg.setResource(srec.GetTesterBusResourceItem());

                    getTSUMemData(reg, 0, numEvents, refEvents, resolution);
                    HandleDelay(events, refEvents, firstEventNo, p_res, NULL, numSamples, invalidValue);
                }
                break;

                case UTL::TMU_MEASURE_PULSE_WIDTH: //
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) PD3xTmuPRStartEdge->GetCache(instance);
                    TMU_COMPARATOR startComparator = (TMU_COMPARATOR) PD3xTmuPRStartCmp->GetCache(instance);
                    TMU_EDGE_TYPE stopEdge = (TMU_EDGE_TYPE) PD3xTmuPRStopEdge->GetCache(instance);
                    TMU_COMPARATOR stopComparator = (TMU_COMPARATOR) PD3xTmuPRStopCmp->GetCache(instance);

                    event1 = convertToTsuEvent(startEdge, startComparator);
                    event2 = convertToTsuEvent(stopEdge, stopComparator);

                    getTSUMemData(reg, 0, numEvents, events, resolution);
                    HandleInterval(events, firstEventNo, event1, event2, p_res, NULL, numSamples, invalidValue);
                }
                break;

                case UTL::TMU_MEASURE_DUTY_CYCLE: //
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) PD3xTmuPRStartEdge->GetCache(instance);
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

                    getTSUMemData(reg, 0, numEvents, events, resolution);
                    HandleDutyCycle(events, 0, event1, event2, p_res, NULL, numSamples, invalidValue);
                }
                break;

                case UTL::TMU_MEASURE_DIGITIZED: //
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) PD3xTmuPRStartEdge->GetCache(instance);
                    TMU_DIGITIZE_MODE digMode = (TMU_DIGITIZE_MODE) PD3xTmuPRDigitizeMode->GetCache(instance);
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

                    getTSUMemData(reg, 0, numEvents, events, resolution);
                    HandleDigitize(events, 0, event1, event2, digMode != TMU_DIGITIZE_ABSOLUTE, p_res, NULL, numSamples, invalidValue);
                }
                break;

                case UTL::TMU_MEASURE_FREQUENCY: //
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) PD3xTmuPRStartEdge->GetCache(instance);
                    if (startEdge == TMU_RISING_EDGE)
                    {
                        event1 = Events::CHR;
                    }
                    else
                    {
                        event1 = Events::CHF;
                    }

                    getTSUMemData(reg, 0, numEvents, events, resolution);
                    HandleFrequency(events, 0, event1, p_res, NULL, numSamples, invalidValue);
                }
                break;

                case UTL::TMU_MEASURE_PERIOD:  
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) PD3xTmuPRStartEdge->GetCache(instance);
                    if (startEdge == TMU_RISING_EDGE)
                    {
                        event1 = Events::CHR;
                    }
                    else
                    {
                        event1 = Events::CHF;
                    }

                    getTSUMemData(reg, 0, numEvents, events, resolution);
                    HandlePeriod(events, 0, event1, p_res, NULL, numSamples, invalidValue);
                }
                break;

                case UTL::TMU_MEASURE_FREQUENCY_COUNTER: // MeasureFrequencyByCount does not use measure samples
                default:
                    //UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unknown measure type", *ThePropertyManager->GetCurrentPins(), NO_SITES, UTL::EnumS<UTL::TMU_MEASURE_TYPE> measureType, __FILE__, __LINE__);
                break;
            }
        }
    }
};

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_SURETEST_SUPPORT : public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD3x_TMU_PR_SURETEST_SUPPORT(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool PD3x_TMU_PR_SURETEST_SUPPORT::Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const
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
            s << "PD3x" << ": Property '" << this->GetName() << "', Task '" << IntS(st.Task) << "' is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        }
        return false;
    }
    return true;
}

void PD3x_TMU_PR_SURETEST_SUPPORT::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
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
                if (PD3xTmuPRConnectPath->GetCache(instance) == TMU_DISCONNECTED)
                {
                    PD3xTmuPRSavedConnectPath->SetCache(instance, TMU_DISCONNECTED);
                    disconnectedRsrcs += pinIter->GetTesterBusResourceItem();
                }
                else
                    PD3xTmuPRSavedConnectPath->SetCache(instance, TMU_DIGITAL_TO_DUT);
            }
            if (disconnectedRsrcs.any())
            {
                utl_IPinML disconnectedPins = pins;
                disconnectedPins.FilterToTesterBusRsrc(disconnectedRsrcs);
                int numPins = disconnectedPins.GetNumPins();
                if (!PD3xTmuPrConnectSetup->Validate(pins, UTL_TMU_CONNECT_STRUCT (UTL_TMU_CONNECT_TASK, TMU_DIGITAL_TO_DUT))) 
                    return;
                PD3xTmuPrConnectSetup->Write(pins, UTL_TMU_CONNECT_STRUCT (UTL_TMU_CONNECT_TASK, TMU_DIGITAL_TO_DUT));
            }
        }
        break;
        
        case UTL_TMU_SURETEST_RESTORE_DISCONNECTED_STATE_TASK:
        {
            Core::Resource disconnectedRsrcs;
            for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
            {
                if (PD3xTmuPRSavedConnectPath->GetCache(pinIter->GetInstance()) == TMU_DISCONNECTED)
                    disconnectedRsrcs += pinIter->GetTesterBusResourceItem();
            }
            if (disconnectedRsrcs.any())
            {
                utl_IPinML disconnectedPins = pins;
                disconnectedPins.FilterToTesterBusRsrc(disconnectedRsrcs);
                int numPins = disconnectedPins.GetNumPins();
                TMUConnectPathS path(TMU_DISCONNECTED);
                if (!PD3xTmuPrConnectSetup->Validate(pins, UTL_TMU_CONNECT_STRUCT (UTL_TMU_DISCONNECT_TASK, path, false))) 
                    return;
                PD3xTmuPrConnectSetup->Write(pins, UTL_TMU_CONNECT_STRUCT (UTL_TMU_DISCONNECT_TASK, path, false));
            }
        }
        break;
        default: break;    
    }
}

////////////////////////////////////////////////////////////////////////////////
// PD3x_TMU Init
////////////////////////////////////////////////////////////////////////////////
class PD3x_TMU_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
    PD3x_TMU_PR_INITIALIZE() :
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

        data = PHX_PD3x::SEG1::PD3::TM_TSU_MODE_C_WE |
               PHX_PD3x::SEG1::PD3::TM_TSU_MODE_REQS_WE;
        data |= PHX_PD3x::SEG1::PD3::TM_TSU_MODE_CHR;
        data |= PHX_PD3x::SEG1::PD3::TM_TSU_MODE_REC_WE;    // the field REC = 0 - all enabled events are recorded after the counter is started
        data |= (1 << PHX_PD3x::SEG1::PD3::TM_TSU_MODE_REQS_OFFSET);    // required sample

        for (Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter)
        {
            reg.setResource(*segIter);
            reg.write(PHX_PD3x::SEG1::PD3::TM_FREQ_CSR, 0x0);
            reg.write(PHX_PD3x::SEG1::PD3::TM_TSU_CSR, 0x0);
            reg.write(PHX_PD3x::SEG1::PD3::TM_FREQ_GATE, 0x0);

            reg.write(PHX_PD3x::SEG1::PD3::TM_TSU_MODE, data);
            reg.write(PHX_PD3x::SEG1::PD3::TM_FREQ_CTR, 0x0);
            reg.write(PHX_PD3x::SEG1::PD3::TM_GATE_DLY, 0x0);
        }

        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            int instance = (*piter).GetInstance();
            PD3xTmuPRTriggerType->SetCache(instance, TMU_TRIGGER_IMMEDIATE);
            PD3xTmuPRTriggerEdge->SetCache(instance, TMU_RISING_EDGE);
            PD3xTmuPRTriggerTimeDelay->SetCache(instance, PD3x_MIN_TRIGGER_TIME_DELAY);
            PD3xTmuPRTriggerEventDelay->SetCache(instance, PD3x_TMU_TRIGGER_EVENT_DELAY_MIN);
            PD3xTmuPRInvalidMeasureValue->SetCache(instance, UTL_FAIL_VALUE);
            PD3xTmuPRMeasureType->SetCache(instance, TMU_MEASURE_FREQUENCY);
            PD3xTmuPRStartCmp->SetCache(instance, TMU_CMP_HIGH);
            PD3xTmuPRStopCmp->SetCache(instance, TMU_CMP_HIGH);
            PD3xTmuPRStartEdge->SetCache(instance, TMU_RISING_EDGE);
            PD3xTmuPRStopEdge->SetCache(instance, TMU_RISING_EDGE);
            PD3xTmuPRSamples->SetCache(instance, PD3x_TMU_SAMPLES_MIN);
            PD3xTmuPRDigitizeMode->SetCache(instance, TMU_DIGITIZE_ABSOLUTE);

            PD3xTmuPRMeasureTriggerMode->SetCache(instance, TMU_TRIGGER_NOW);
            PD3xTmuPRPulseCount->SetCache(instance, PD3x_TMU_PULSE_COUNT_MIN);
            PD3xTmuPRGateTime->SetCache(instance, PD3x_TMU_GATE_TIME_MIN);
            PD3xTmuPRResolution->SetCache(instance, PD3x_TMU_READ_RESOLUTION_MIN);
        }

        PD3xTmuPRTimeout->SetCache(1.0);
    }
};

////////////////////////////////////////////////////////////////////////////////
//int PD3x_TMU_DRIVER::hwTypePD3x = 0;
int PD3x_TMU_DRIVER::hwTypePD3x = UTL_INVALID_HARDWARE_TYPE;

////////////////////////////////////////////////////////////////////////////////
// PD3x_DRIVER class
////////////////////////////////////////////////////////////////////////////////

utl_HWAttr PD3x_TMU_DRIVER::mHwAttr;

PD3x_TMU_DRIVER::PD3x_TMU_DRIVER() :
        UTL_DRIVER(DRIVER_NAME, "tmu", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // Register all supported hardware types:
    Core::Resource pd3xRsrc(UTL_PHX_HWTYPE_PD3x); // PD3x
    if (pd3xRsrc.any())
        hwTypePD3x = RegisterHardwareType(UTL_PHX_HWTYPE_PD3x);
}

////////////////////////////////////////////////////////////////////////////////
utl_HWAttr& PD3x_TMU_DRIVER::GetPD3xHWAttrFilter()
{
    static utl_HWAttr hwAttrFilter;

    if (hwAttrFilter.GetNumHWTypes() == 0) {
        if (hwTypePD3x != UTL_INVALID_HARDWARE_TYPE) 
            hwAttrFilter.Add(hwTypePD3x);
        hwAttrFilter.DisableInvalidPins(); // Filter out NULL PinType
    }

    return hwAttrFilter;
}

////////////////////////////////////////////////////////////////////////////////
void PD3x_TMU_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    // resources already registered in idrivers/digital/global_phx_digital

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage() * MAX_CHANNELS_PER_BOARD);

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Connect

    PD3xTmuPRState = new PD::PD3x_TMU_PR_STATE(maxResourcesPerBucket);

    RegisterProperty(PD3xTmuPRConnectPath = new PD::PD3x_TMU_PR_CONNECT_PATH(TMU_PR_CONNECT_PATH, maxResourcesPerBucket));
    PD3xTmuPRSavedConnectPath = new PD::PD3x_TMU_PR_CONNECT_PATH((TMU_PR) 0, maxResourcesPerBucket);
    RegisterProperty(PD3xTmuPrConnectSetup = new PD3x_TMU_PR_CONNECT_SETUP(TMU_PR_CONNECT_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty(new PD3x_TMU_PR_SURETEST_SUPPORT(TMU_PR_SURETEST_SUPPORT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));

#if INCLUDE_UNSUPPORTED_API == 1
    ////////////////////////////////////////////////////////////////////////////
    RegisterProperty(new PD3x_TMU_PR_VOH(TMU_PR_VOH, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new PD3x_TMU_PR_VOL(TMU_PR_VOL, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));

    ////////////////////////////////////////////////////////////////////////////
    RegisterProperty(new PD3x_TMU_PR_RANGE_SETUP(TMU_PR_RANGE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ)));
    RegisterProperty(new PD3x_TMU_PR_RANGE_VMAX(TMU_PR_RANGE_VMAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new PD3x_TMU_PR_RANGE_VMIN(TMU_PR_RANGE_VMIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new PD3x_TMU_PR_RANGE_IMAX(TMU_PR_RANGE_IMAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
    RegisterProperty(new PD3x_TMU_PR_RANGE_IMIN(TMU_PR_RANGE_IMIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));

    RegisterProperty(new PD3x_TMU_PR_VTRIG(TMU_PR_VTRIG, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new PD3x_TMU_PR_VTRIG_HYST(TMU_PR_VTRIG_HYST, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));

    ////////////////////////////////////////////////////////////////////////////
    //PD3xTmuPRLevelState = new PD3x_TMU_PR_LEVEL_STATE((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket);

    RegisterProperty(new PD3x_TMU_PR_MEASURE_MODE(TMU_PR_MEASURE_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new PD3x_TMU_PR_IOH(TMU_PR_IOH, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new PD3x_TMU_PR_IOL(TMU_PR_IOL, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new PD3x_TMU_PR_VOH_HYST(TMU_PR_VOH_HYST, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new PD3x_TMU_PR_VOL_HYST(TMU_PR_VOL_HYST, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));

    RegisterProperty(new PD3x_TMU_PR_IOH_HYST(TMU_PR_IOH_HYST, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new PD3x_TMU_PR_IOL_HYST(TMU_PR_IOL_HYST, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new PD3x_TMU_PR_TEST_STATE(TMU_PR_TEST_STATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty(new PD3x_TMU_PR_CMP_VSTATE(TMU_PR_CMP_VSTATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new PD3x_TMU_PR_CMP_ISTATE(TMU_PR_CMP_ISTATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));

    RegisterProperty(new PD3x_TMU_PR_VLEVELS_SETUP(TMU_PR_VLEVELS_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty(new PD3x_TMU_PR_ILEVELS_SETUP(TMU_PR_ILEVELS_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty(new PD3x_TMU_PR_TEST_CMP_SETUP(TMU_PR_TEST_CMP_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE)));

    ////////////////////////////////////////////////////////////////////////////
    // Filter
    RegisterProperty(new PD3x_TMU_PR_FILTER_SETUP(TMU_PR_FILTER_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new PD3x_TMU_PR_FILTER_TYPE(TMU_PR_FILTER_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
    RegisterProperty(new PD3x_TMU_PR_FILTER_FREQUENCY(TMU_PR_FILTER_FREQUENCY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));

    ////////////////////////////////////////////////////////////////////////////
    RegisterProperty(new PD3x_TMU_PR_MUX_MODE(TMU_PR_MUX_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));

#endif

//  RegisterProperty ( new PD3x_TMU_PR_MEASURE_SETUP ( TMU_PR_MEASURE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));

    RegisterProperty(new PD3x_TMU_PR_READ_STATUS(TMU_PR_READ_STATUS, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));
    //------------Triggers
    RegisterProperty(PD3xTmuPRTriggerType = new PD3x_TMU_PR_TRIGGER_TYPE(maxResourcesPerBucket));
    RegisterProperty(PD3xTmuPRTriggerEdge = new PD3x_TMU_PR_TRIGGER_EDGE(maxResourcesPerBucket));
    RegisterProperty(PD3xTmuPRTriggerSync = new UTL_PROPERTY_STRING_PM1D(TMU_PR_TRIGGER_SYNC, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, ""));
    RegisterProperty(PD3xTmuPRTriggerSyncLine = new PD3x_TMU_PR_TRIGGER_SYNC_LINE(maxResourcesPerBucket));
    RegisterProperty(PD3xTmuPRTriggerTimeDelay = new PD3x_TMU_PR_TRIGGER_TIME_DELAY(maxResourcesPerBucket)); 
    RegisterProperty(PD3xTmuPRTriggerEventDelay = new PD3x_TMU_PR_TRIGGER_EVENT_DELAY(TMU_PR_TRIGGER_EVENT_DELAY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
    RegisterProperty(new PD3x_TMU_PR_TRIGGER_DELAY_SETUP());

    //------------Measure
    RegisterProperty(PD3xTmuPRInvalidMeasureValue = new PD3x_TMU_PR_INVALID_MEASURE_VALUE(maxResourcesPerBucket));
    RegisterProperty(PD3xTmuPRMeasureType = new PD3x_TMU_PR_MEASURE_TYPE(maxResourcesPerBucket));
    RegisterProperty(PD3xTmuPRStartCmp = new PD3x_TMU_PR_COMPARATOR(TMU_PR_START_COMPARATOR, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
    RegisterProperty(PD3xTmuPRStopCmp = new PD3x_TMU_PR_COMPARATOR(TMU_PR_STOP_COMPARATOR, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
    RegisterProperty(PD3xTmuPRStartEdge = new PD3x_TMU_PR_EDGE(TMU_PR_START_EDGE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
    RegisterProperty(PD3xTmuPRStopEdge = new PD3x_TMU_PR_EDGE(TMU_PR_STOP_EDGE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
    RegisterProperty(PD3xTmuPRSamples = new PD3x_TMU_PR_SAMPLES(maxResourcesPerBucket));
    RegisterProperty(PD3xTmuPRDigitizeMode = new PD3x_TMU_PR_DIGITIZE_MODE(maxResourcesPerBucket));

    PD3xTmuPRMeasureDelayRefPgid = new PD3x_TMU_PR_MEASUREDELAY_REF_PGID((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket);

    RegisterProperty(PD3xTmuPRMeasureTriggerMode = new PD3x_TMU_PR_MEASURE_TRIGGER_MODE(maxResourcesPerBucket));
    RegisterProperty(PD3xTmuPRPulseCount = new PD3x_TMU_PR_DIGITAL_FREQ_COUNT(maxResourcesPerBucket));
    RegisterProperty(PD3xTmuPRGateTime = new PD3x_TMU_READ_GATE_TIME(maxResourcesPerBucket));
    RegisterProperty(PD3xTmuPRResolution = new PD3x_TMU_PR_READ_RESOLUTION(maxResourcesPerBucket));
//  PD3xTmuPRMeasureByCount = new PD3x_TMU_PR_MEASURE_BY_COUNT ();

    RegisterProperty(new PD3x_TMU_PR_TIMEOUT_BOOL(maxResourcesPerBucket));
//  RegisterProperty(new PD3x_TMU_PR_READ_STATUS(TMU_PR_READ_STATUS, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));

    //------------Misc

    RegisterProperty(PD3xTmuPRTimeout = new PD3x_TMU_PR_TIMEOUT());
    RegisterProperty(new PD3x_TMU_PR_INITIALIZE());

    RegisterProperty(new PD3x_TMU_PR_TRIGGER_SETUP());
    RegisterProperty(new PD3x_TMU_PR_MEASURE_COUNT_SETUP());
    RegisterProperty(new PD3x_TMU_PR_MEASURE_SETUP());

    RegisterProperty(new PD3x_TMU_PR_START());
    RegisterProperty(new PD3x_TMU_PR_READ_MEASURE_AVERAGE(maxResourcesPerBucket));
    RegisterProperty(new PD3x_TMU_PR_READ_MEASURE_SAMPLES());

    //RegisterGDTInstrument(new PD3x_TMU_GDT_Instrument(hwTypePD3x));
    // The property manager does not officially support two instances of the same property.
    static PD3x_TMU_GDT_Instrument *gdt1=0;
    if (hwTypePD3x != UTL_INVALID_HARDWARE_TYPE) 
        RegisterGDTInstrument(gdt1 = new PD3x_TMU_GDT_Instrument(hwTypePD3x));
}

////////////////////////////////////////////////////////////////////////////////
void PD3x_TMU_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    if (hwTypePD3x != UTL_INVALID_HARDWARE_TYPE)
        UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_PD3x);
}

////////////////////////////////////////////////////////////////////////////////

void PD3x_TMU_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    // All process events are handled in the PD3x VI driver since PD3x is the VI instrument. The VI driver
    // is the primary driver to handle the process events to avoid duplicated code and test time overhead.
    // See file: /vobs/idrivers/vi/pd3x/pd3xDriver.cpp
}


////////////////////////////////////////////////////////////////////////////////


enum PD3x_TMU_GDT_PR
{
    PD3X_TMU_GDT_PR_SPECIFIC = TMU_GDT_PR_NUMBER,
    TMU_GDT_PR_DUT_PIN_RELAY,
    TMU_GDT_PR_DUT_REFPIN_RELAY
};

void PD3x_TMU_GDT_Instrument::InitializeSpecific()
{
    char const xmlFile[] = "PD3x_TMU.xml";

    int hwType = GetHardwareType();

    //UTL_GDT_PROPERTY( const char *name, GDT_PROPERTY_TYPE typ, const char *unitsString, int editable, const char *toolTip = NULL, int checkProperty = 0 );
    RegisterProperty (TMU_GDT_PR_RESULTS,           new UTL_GDT_PROPERTY ("Results",                    GDT_PROPERTY_TYPE_FLOAT,    "",    false,   "Results from last measurement" ));
    RegisterProperty (TMU_GDT_PR_MEASURE_TYPE,      new UTL_GDT_PROPERTY ("Measurement Type",           GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Measurement Type"    ));
    RegisterProperty (TMU_GDT_PR_SAMPLES,           new UTL_GDT_PROPERTY ("Samples in Measurement",     GDT_PROPERTY_TYPE_UINT,     NULL,  true,    "Total Number of samples in a Measurement" ));
    RegisterProperty (TMU_GDT_PR_DIGITIZE_MODE,     new UTL_GDT_PROPERTY ("Digitize Mode",              GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Absolute or Relative" ));  
    RegisterProperty (TMU_GDT_PR_SYNC_REF,          new UTL_GDT_PROPERTY ("Sync Name",                   GDT_PROPERTY_TYPE_STRING,   NULL,  true,    "SyncRef for Measure Trigger " ));

    RegisterProperty (TMU_GDT_PR_START_EDGE,                new UTL_GDT_PROPERTY ("Start Edge",                 GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Start Edge" ));
    RegisterProperty (TMU_GDT_PR_START_DIGITAL_COMPARATOR,  new UTL_GDT_PROPERTY ("Start Digital Comparator",   GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Start Comparator"));
    RegisterProperty (TMU_GDT_PR_STOP_EDGE,                 new UTL_GDT_PROPERTY ("Stop Edge",                  GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Stop Edge"));
    RegisterProperty (TMU_GDT_PR_STOP_DIGITAL_COMPARATOR,   new UTL_GDT_PROPERTY ("Stop Digital Comparator",    GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Stop Comparator"));
    RegisterProperty (TMU_GDT_PR_START_DIGITAL_PIN,         new UTL_GDT_PROPERTY ("Start Digital Pin",          GDT_PROPERTY_TYPE_STRING,   NULL,  false,    "Digital Pin"));

    RegisterProperty (TMU_GDT_PR_START_COMPARATOR_THRESHOLD,           new UTL_GDT_PROPERTY ("Start Comparator Threshold",          GDT_PROPERTY_TYPE_DOUBLE,   "V",  true,    "Comparator Threshold  "));
    RegisterProperty (TMU_GDT_PR_STOP_COMPARATOR_THRESHOLD,           new UTL_GDT_PROPERTY ("Stop Comparator Threshold",          GDT_PROPERTY_TYPE_DOUBLE,   "V",  true,    "Comparator Threshold  "));
   
    RegisterProperty (TMU_GDT_PR_DUT_PIN_RELAY,             new UTL_GDT_PROPERTY ("DUT Pin Relay",          GDT_PROPERTY_TYPE_BOOLEAN,   NULL,  false,    "DUT Pin Relay  "));
    RegisterProperty (TMU_GDT_PR_DUT_REFPIN_RELAY,          new UTL_GDT_PROPERTY ("DUT RefPin Relay",          GDT_PROPERTY_TYPE_BOOLEAN,   NULL,  false,    "DUT RefPin Relay  "));

    RegisterOperation (TMU_GDT_OP_INITIALIZE,    new UTL_GDT_OPERATION ( "Initialize" ));
    RegisterOperation (TMU_GDT_OP_MEASURE_START, new UTL_GDT_OPERATION ( "Start"      ));
    RegisterOperation (TMU_GDT_OP_MEASURE_READ,  new UTL_GDT_OPERATION ( "Read"       ));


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

    // register the GDT panels for the hardware types
    if( hwType == PD3x_TMU_DRIVER::GetHWTypePD3x() )
        RegisterPanel( DRIVER_NAME, TMU_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_PD3x_TMU_Link", xmlFile, UTL_PHX_HWTYPE_PD3x, hwType ) );
}



void PD3x_TMU_GDT_Instrument::GetProperties(PinML const &pins)
{
    int nPins = pins.GetNumPins();

    FloatM1D startCompThresh(nPins);
    FloatM1D stopCompThresh(nPins);
    TMUEdgeTypeM1D stopEdge(nPins);
    TMUComparatorM1D stopComp(nPins);  

    if (PropertyExists(TMU_GDT_PR_MEASURE_TYPE))
    {
        TMUMeasureTypeM1D MeasType (nPins);    
        propMgr->GetProperty(TMU_PR_MEASURE_TYPE,  pins,  MeasType);
        SetPropertyValueIntM1D (TMU_GDT_PR_MEASURE_TYPE, pins, MeasType);
    } 
    if (PropertyExists(TMU_GDT_PR_DIGITIZE_MODE))
    {
        TMUDigitizeModeM1D Mode (nPins);    
        propMgr->GetProperty(TMU_PR_DIGITIZE_MODE,  pins,  Mode);
        SetPropertyValueIntM1D (TMU_GDT_PR_DIGITIZE_MODE, pins, Mode);
    }
    if (PropertyExists(TMU_GDT_PR_SAMPLES))
    {
        UnsignedM1D Samples (nPins);    
        propMgr->GetProperty(TMU_PR_SAMPLES,  pins,  Samples);
        SetPropertyValueUnsignedM1D (TMU_GDT_PR_SAMPLES, pins, Samples);
    }
    if (PropertyExists(TMU_GDT_PR_TRIGGER_TYPE))
    {
        TMUTriggerTypeM1D triggerTypeM1D  (nPins);    
        propMgr->GetProperty(TMU_PR_TRIGGER_TYPE,  pins,  triggerTypeM1D);
        SetPropertyValueIntM1D (TMU_GDT_PR_TRIGGER_TYPE, pins, triggerTypeM1D);
    } 
    if (PropertyExists (TMU_GDT_PR_SYNC_REF))
    {  
        StringM1D syncRefM1D (nPins, "");
        propMgr->GetProperty(TMU_PR_TRIGGER_SYNC, pins, syncRefM1D);
        SetPropertyValueStringM1D (TMU_GDT_PR_SYNC_REF, pins, syncRefM1D);
    }
    if (PropertyExists(TMU_GDT_PR_START_EDGE))
    { 
        TMUEdgeTypeM1D Edge (nPins);    
        propMgr->GetProperty(TMU_PR_START_EDGE,  pins,  Edge);
        SetPropertyValueIntM1D (TMU_GDT_PR_START_EDGE, pins, Edge);
    } 
    if (PropertyExists(TMU_GDT_PR_START_DIGITAL_COMPARATOR))
    {  
        TMUComparatorM1D Comparator (nPins);    
        propMgr->GetProperty(TMU_PR_START_COMPARATOR,  pins,  Comparator);
        SetPropertyValueIntM1D (TMU_GDT_PR_START_DIGITAL_COMPARATOR, pins, Comparator);
    } 
    
    FloatM1D highComp =  UTL::DIGITAL.GetVoh(pins);
    FloatM1D lowComp = UTL::DIGITAL.GetVol(pins);
    TMUConnectPathM1D relayState = TMU.GetConnectPath(pins);
    BoolM1D relayStateBool(nPins, false);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        for (int pIdx = 0; pIdx < nPins; pIdx++)
        {
            TMUMeasureTypeS measurementType = (UTL::TMU_MEASURE_TYPE)GetPropertyValueIntS (TMU_GDT_PR_MEASURE_TYPE, pins[pIdx] );
            if (measurementType == TMU_MEASURE_DELAY)
            {
                SetPropertyValueBoolM (TMU_GDT_PR_DUT_REFPIN_RELAY, pins[pIdx], true);
                SetPropertyValueBoolM (TMU_GDT_PR_DUT_PIN_RELAY, pins[pIdx], false);

                PinM refPin = UTL::TMU.GetMeasureRefPin( pins[pIdx] );
                if(refPin != UTL_VOID)
                {
                    stopEdge[*siter][pIdx] = (TMU.GetStopEdge(refPin) == TMU_RISING_EDGE) ? TMU_RISING_EDGE : TMU_FALLING_EDGE;
                    stopComp[*siter][pIdx] = (TMU.GetStopComparator(refPin) == TMU_CMP_HIGH) ? TMU_CMP_HIGH : TMU_CMP_LOW;
                    SetPropertyValueStringS (TMU_GDT_PR_START_DIGITAL_PIN, pIdx, *siter, refPin.GetName() );
                } 
            }
            else
            {
                SetPropertyValueBoolM (TMU_GDT_PR_DUT_REFPIN_RELAY, pins[pIdx], false); 
                SetPropertyValueBoolM (TMU_GDT_PR_DUT_PIN_RELAY, pins[pIdx], true);
                stopEdge[*siter][pIdx] = (TMU.GetStopEdge(pins[pIdx]) == TMU_RISING_EDGE) ? TMU_RISING_EDGE : TMU_FALLING_EDGE;
                stopComp[*siter][pIdx] = (TMU.GetStopComparator(pins[pIdx]) == TMU_CMP_HIGH) ? TMU_CMP_HIGH : TMU_CMP_LOW;
                SetPropertyValueStringS (TMU_GDT_PR_START_DIGITAL_PIN, pIdx, *siter,  "");
            }

            startCompThresh[*siter][pIdx] = ((UTL::TMU_COMPARATOR)GetPropertyValueIntS (TMU_GDT_PR_START_DIGITAL_COMPARATOR, pins[pIdx] ) == TMU_CMP_HIGH) ? highComp[*siter][pIdx] : lowComp[*siter][pIdx];
            stopCompThresh[*siter][pIdx]  = ((UTL::TMU_COMPARATOR)GetPropertyValueIntS (TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, pins[pIdx] )  == TMU_CMP_HIGH) ? highComp[*siter][pIdx] : lowComp[*siter][pIdx];
        }
    }

    SetPropertyValueFloatM1D (TMU_GDT_PR_START_COMPARATOR_THRESHOLD, pins, startCompThresh);
    SetPropertyValueFloatM1D (TMU_GDT_PR_STOP_COMPARATOR_THRESHOLD, pins, stopCompThresh);

    SetPropertyValueIntM1D (TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, pins, stopComp);
    SetPropertyValueIntM1D (TMU_GDT_PR_STOP_EDGE, pins, stopEdge);
}

void  PD3x_TMU_GDT_Instrument::DoOperation (const PinML& pins, int operation)
{
    int npins = pins.GetNumPins();

    IntM1D measType( npins, 0 );
    SiteIter siter = ActiveSites.Begin();
    measType = GetPropertyValueIntS (TMU_GDT_PR_MEASURE_TYPE, pins[ 0 ] );
    
    switch (operation)
    {
        case TMU_GDT_OP_INITIALIZE:
            UTL::TMU.Initialize (pins);
            break;
            
        case TMU_GDT_OP_MEASURE_START:
            UTL::TMU.Start (pins);
            break;

        case TMU_GDT_OP_MEASURE_READ:
            FloatM1D simValue( npins, 0.0 );
            
            if( measType == TMU_MEASURE_FREQUENCY_COUNTER )
            {
                UnsignedM1D resultsPulse;
                FloatM1D    resultsGate, resultsRes, results;
                UnsignedM1D simValuePulse( npins, 0  );
                FloatM1D    simValueGate( npins, 0.0 );
                FloatM1D    simValueRes( npins,  0.0 );
                FloatM1D    simValue( npins, 0.0 );

                UTL::TMU.MeasureFrequencyByCount(pins, GetPropertyValueUnsignedM1D (TMU_GDT_PR_MEASURING_PULSE_COUNT, pins), GetPropertyValueFloatM1D (TMU_GDT_PR_EXPECTED_FREQ, pins), results, simValue);                                       
                UTL::TMU.ReadPulseCount (pins, resultsPulse, simValuePulse);
                UTL::TMU.ReadGateTime   (pins, resultsGate,  simValueGate);
                UTL::TMU.ReadResolution (pins, resultsRes,   simValueRes); 

                SetPropertyValueFloatM1D( TMU_GDT_PR_RESULTS,     pins, results);
                SetPropertyValueUnsignedM1D( TMU_GDT_PR_PULSE_COUNT, pins, resultsPulse);
                SetPropertyValueFloatM1D( TMU_GDT_PR_GATE_TIME,   pins, resultsGate);
                SetPropertyValueFloatM1D( TMU_GDT_PR_RESOLUTION,  pins, resultsRes);
            } 
            else if (measType == TMU_MEASURE_DIGITIZED)
            {
                FloatM2D results2D;
                UTL::TMU.ReadMeasureSamples(pins, results2D, simValue);
                SetPropertyValueFloatM1D ( TMU_GDT_PR_RESULTS, pins, results2D[0] );
            }
            else 
            {
                FloatM1D results;
                UTL::TMU.ReadMeasureAverage(pins, results, simValue);
                SetPropertyValueFloatM1D ( TMU_GDT_PR_RESULTS, pins, results );
            }            
            break;
            
    }//switch stmt on operation
    
} // DoOperation




