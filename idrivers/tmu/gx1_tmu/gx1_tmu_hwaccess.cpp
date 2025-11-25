/*************************************************************************\
* (c) Copyright 2014, LTX-Credence Corporation                            *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
 *   writing by LTX-Credence, you have no license to use or exploit this   *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of LTX-Credence.           *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

#include <sstream>

#include "gx1_tmu_hwaccess.h"
#include <math.h>

//#define DEBUG_DUMP  //QQQ

using namespace UTL;
using namespace LTXC;
using namespace LTXC::Core;
using namespace std;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace Cosmos;


////////////////////////////////////////////////////////////////////////////////
// DEBUG
////////////////////////////////////////////////////////////////////////////////
namespace
{

static std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos) return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}

#define __CLASS_NAME__ className(__PRETTY_FUNCTION__).c_str()

#define dout if(0) cout
#define derr if(1) cout<<__FILE__ << ":" << __LINE__ <<":error: "
#define cinfo  if (0) cout<<__FILE__ << ":" << __FUNCTION__<<  ":" << __LINE__ <<":info: "
#define FUNCTION_NAME if (0) cout<<__FILE__ << ":" << __FUNCTION__<<":"<<__LINE__ <<":info: " << __CLASS_NAME__ << "::"<< __FUNCTION__<< endl /*QQQ*/
#define CASE_NAME(name) if (0) cout<<__FILE__ << ":" << __LINE__ <<":warning: " << __CLASS_NAME__ << "::"<< __FUNCTION__<<"   ( " <<name<<" )" << endl /*QQQ*/

////////////////////////////////////////////////////////////////////////////////

#define UNUSED 0

#define TM_TSU_MODE_REC_CHR  1 // 1: Start recording on DUT rising through VOH, DUT above VOH
#define TM_TSU_MODE_REC_CHF  2 // 2: Start recording on DUT falling through VOH, DUT below VOH
#define TM_TSU_MODE_REC_CLF  3 // 3: Start recording on DUT falling through VOL, DUT below VOL
#define TM_TSU_MODE_REC_CLR  4 // 4: Start recording on DUT rising through VOL, DUT above VOL
#define ALL_EDGES   ((1 << TM_TSU_MODE_CHR_OFFSET)|(1 << TM_TSU_MODE_CHF_OFFSET) |(1 << TM_TSU_MODE_CLR_OFFSET) |(1 << TM_TSU_MODE_CLF_OFFSET))


//                                        0, 1, 2, 3, 4, 5, 6, 7, 8, 9,10,11,12,13 14,15,16 }
static uint32_t prescalerToRegValue[] = { 0, 0, 1, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4 };

}
/******************************************************************************/
//  Stinger (GX) TMU Access Functions
//
//
/******************************************************************************/

////////////////////////////////////////////////////////////////////////////////
// Retrieve dataSize timeStamps (records) of capture data beginning from TSU memory startAddr.
// and separates event type (CHR, CHF, CLF, CLR) from timeStamp value
// Uses DMA if useDma is true.
//
// In case dataSize greater than data stored in the TSU memory getTSUMemData will return
// available data and put their count to the dataSize
// TM_TSU_MEM

void GX_TmuHwAccess::getTSUMemData(Register &reg, uint32_t addr, uint32_t numEvents, Events& events,  uint32_t prescaler, double resolution)
{
    FUNCTION_NAME;

    static uint32_t tsuEvents[4] = { 1, 2, 4, 8 };

    uint32_t nMaxData = TM_TSU_MODE_ADR + 1;

    vector<uint32_t> buffer;

    buffer.resize(numEvents);
    events.resize(numEvents);

    setTSUMemDataPtr(reg, addr);

    if (numEvents > 3)
    {
        Cosmos::ArrayOfInt data((int*) buffer.data(), numEvents, false);
        reg.dmaRead(TM_TSU_MEM, data);
    }
    else
    {
        for (int i = 0; i < numEvents; i++)
            buffer[i] = reg.read(TM_TSU_MEM);
    }

    uint32_t i = 0;
    uint32_t n = 0 ;

    int64_t prevRawTimeStamp = 0;
    int64_t baseTimeStamp = 0;

    do
    {
        uint32_t temp = buffer[i];

        int64_t rawTimeStamp = buffer[i] & TM_TSU_MEM_DAT;

        if (rawTimeStamp< prevRawTimeStamp)
            baseTimeStamp += TM_TSU_MEM_DAT+1;
        prevRawTimeStamp = rawTimeStamp;
        rawTimeStamp += baseTimeStamp;

        double timeStamp = rawTimeStamp * resolution / (1 << prescalerToRegValue[prescaler]);

        if ((temp & TM_TSU_MEM_CHF) && n < numEvents)
        {
            events[n].first = Events::CHF;
            events[n].second = timeStamp;
            n += 1;
        }

        if ((temp & TM_TSU_MEM_CLF) && n < numEvents)
        {
            events[n].first = Events::CLF;
            events[n].second = timeStamp;
            n += 1;
        }

        if ((temp & TM_TSU_MEM_CLR) && n < numEvents)
        {
            events[n].first = Events::CLR;
            events[n].second = timeStamp;
            n += 1;
        }

        if ((temp & TM_TSU_MEM_CHR) && n < numEvents)
        {
            events[n].first = Events::CHR;
            events[n].second = timeStamp;
            n += 1;
        }
        i += 1;

    } while (n < numEvents && i < numEvents);
}

////////////////////////////////////////////////////////////////////////////////
// Set TSU memory pointer : TM_TSU_MODE_ADR
void GX_TmuHwAccess::setTSUMemDataPtr(Core::Register &reg, uint32_t addr)
{
    reg.write(TM_TSU_MODE, (addr << TM_TSU_MODE_ADR_OFFSET) | TM_TSU_MODE_ADR_WE);
}

////////////////////////////////////////////////////////////////////////////////
//
void GX_TmuHwAccess::setPrescaler(Register &reg, uint32_t prescaler)
{
    reg.write(TG_MODE_STB, (prescalerToRegValue[prescaler] << TG_MODE_STB_PRE_OFFSET) | TG_MODE_STB_PRE_WE);
}

uint32_t GX_TmuHwAccess::getPrescaler(Register &reg)
{
    return 1 << ((reg.read(TG_MODE_STB) & TG_MODE_STB_PRE) >> TG_MODE_STB_PRE_OFFSET);
}

////////////////////////////////////////////////////////////////////////////////
// Stop current measurement and disable recording : TM_TSU_CSR

void GX_TmuHwAccess::stopTSUMeasurement(Register &reg)
{
    reg.write(TM_TSU_CSR, TM_TSU_CSR_EN_WE);
//    setPrescaler(reg, 1);
}

////////////////////////////////////////////////////////////////////////////////
// Setup TSU for measuring RiseTime : TM_TSU_MODE

void GX_TmuHwAccess::setupRiseFallTimeMeasure(Register &reg, uint32_t measSamples, TMU_MEASURE_TYPE  measureType, uint32_t prescaler)
{
    FUNCTION_NAME;

    stopTSUMeasurement(reg);
    setPrescaler(reg, prescaler);

    if (measSamples > TSU_MAX_SAMPLES)
    {
        stringstream detail;
        detail << "measSamples > " << TSU_MAX_SAMPLES;
        COSMOS_THROW(Cosmos::OutOfBounds, "GX_TmuHwAccess::setupRiseFallTimeMeasure() invalid parameters", detail.str());
    }

    uint32_t data = TM_TSU_MODE_C_WE | TM_TSU_MODE_REQS_WE | TM_TSU_MODE_REC_WE | TM_TSU_MODE_ADR_WE;

    // CHR, CLR, and REC fields
    if (measureType == TMU_MEASURE_RISE_TIME )
    {
        data |= (1 << TM_TSU_MODE_CLR_OFFSET) | (1 << TM_TSU_MODE_CHR_OFFSET);
        data |= (TM_TSU_MODE_REC_CLR << TM_TSU_MODE_REC_OFFSET);
    }
    else
    {
        data |= (1 << TM_TSU_MODE_CHF_OFFSET) | (1 << TM_TSU_MODE_CLF_OFFSET);
        data |= (TM_TSU_MODE_REC_CHF << TM_TSU_MODE_REC_OFFSET);
    }

    data |= (measSamples << TM_TSU_MODE_REQS_OFFSET);

    reg.write(TM_TSU_MODE, data);
}

////////////////////////////////////////////////////////////////////////////////
// Setup TSU for measuring DutyCycle : TM_TSU_MODE

void GX_TmuHwAccess::setupDutyCycleTimeMeasure(Register &reg, uint32_t measSamples, TMUEdgeTypeS trigEdge, uint32_t prescaler)
{
    FUNCTION_NAME;

    stopTSUMeasurement(reg);
    setPrescaler(reg, prescaler);

    if (measSamples > TSU_MAX_SAMPLES)
    {
        stringstream detail;
        detail << "measSamples > " << TSU_MAX_SAMPLES;
        COSMOS_THROW(Cosmos::OutOfBounds, "GX_TmuHwAccess::setupDutyCycleTimeMeasure() invalid parameters", detail.str());
    }

    uint32_t data = TM_TSU_MODE_C_WE | TM_TSU_MODE_REQS_WE | TM_TSU_MODE_REC_WE | TM_TSU_MODE_ADR_WE;

    if (trigEdge == TMU_RISING_EDGE)
    {
        data |= (1 << TM_TSU_MODE_CHR_OFFSET) | (1 << TM_TSU_MODE_CHF_OFFSET);
        data |= (TM_TSU_MODE_REC_CHR << TM_TSU_MODE_REC_OFFSET);
    }
    else
    {
        data |= (1 << TM_TSU_MODE_CLF_OFFSET) | (1 << TM_TSU_MODE_CLR_OFFSET);
        data |= (TM_TSU_MODE_REC_CLF << TM_TSU_MODE_REC_OFFSET);
    }

    data |= (measSamples << TM_TSU_MODE_REQS_OFFSET);

    reg.write(TM_TSU_MODE, data);

}

////////////////////////////////////////////////////////////////////////////////
// Setup TSU for measuring PulseWidth : TM_TSU_MODE

void GX_TmuHwAccess::setupPulseWidthMeasure(Register &reg, uint32_t measSamples, TMUComparatorS startCmp, TMUComparatorS stopCmp, TMUEdgeTypeS startEdge, TMUEdgeTypeS stopEdge, TMUEdgeTypeS trigEdge, uint32_t prescaler)
{
    FUNCTION_NAME;

    stopTSUMeasurement(reg);
    setPrescaler(reg, prescaler);

    if (measSamples > TSU_MAX_SAMPLES)
    {
        stringstream detail;
        detail << "measSamples > " << TSU_MAX_SAMPLES;
        COSMOS_THROW(Cosmos::OutOfBounds, "GX_TmuHwAccess::setupPulseWidthMeasure() invalid parameters", detail.str());
    }

    uint32_t data = TM_TSU_MODE_C_WE | TM_TSU_MODE_REQS_WE | TM_TSU_MODE_REC_WE | TM_TSU_MODE_ADR_WE;

    // CHR, CHF, CLF, CLR, and REC fields
    if (startEdge == TMU_RISING_EDGE)
    {
        if (startCmp == TMU_CMP_HIGH)
        {
            data |= (1 << TM_TSU_MODE_CHR_OFFSET);
            data |= (TM_TSU_MODE_REC_CHR << TM_TSU_MODE_REC_OFFSET);      // QQQ
        }
        else
        {
            data |= (1 << TM_TSU_MODE_CLR_OFFSET);
            data |= (TM_TSU_MODE_REC_CLR << TM_TSU_MODE_REC_OFFSET);      // QQQ
        }

        if (stopCmp == TMU_CMP_HIGH)
        {
            data |= (1 << TM_TSU_MODE_CHF_OFFSET);
        }
        else
        {
            data |= (1 << TM_TSU_MODE_CLF_OFFSET);
        }
    }
    else
    {
        if (startCmp == TMU_CMP_HIGH)
        {
            data |= (1 << TM_TSU_MODE_CHF_OFFSET);
            data |= (TM_TSU_MODE_REC_CHF << TM_TSU_MODE_REC_OFFSET);      // QQQ
        }
        else
        {
            data |= (1 << TM_TSU_MODE_CLF_OFFSET);
            data |= (TM_TSU_MODE_REC_CLF << TM_TSU_MODE_REC_OFFSET);      // QQQ
        }

        if (stopCmp == TMU_CMP_HIGH)
        {
            data |= (1 << TM_TSU_MODE_CHR_OFFSET);
        }
        else
        {
            data |= (1 << TM_TSU_MODE_CLR_OFFSET);
        }
    }

    // REQS field
    data |= (measSamples << TM_TSU_MODE_REQS_OFFSET);


    reg.write(TM_TSU_MODE, data);

}

////////////////////////////////////////////////////////////////////////////////
//  Setup TSU for measuring Delay : TM_TSU_MODE

void GX_TmuHwAccess::setupDelayMeasure(Register &reg, uint32_t measSamples, TMUComparatorS cmp, TMUEdgeTypeS edge, TMUEdgeTypeS trigEdge, uint32_t prescaler)
{
    FUNCTION_NAME;

     stopTSUMeasurement(reg); //QQQ
     setPrescaler(reg, prescaler);

    if (measSamples > TSU_MAX_SAMPLES)
    {
        stringstream detail;
        detail << "measSamples > " << TSU_MAX_SAMPLES;
        COSMOS_THROW(Cosmos::OutOfBounds, "GX_TmuHwAccess::setupDelayMeasure() invalid parameters", detail.str());
    }

    uint32_t data = TM_TSU_MODE_C_WE | TM_TSU_MODE_REQS_WE | TM_TSU_MODE_REC_WE | TM_TSU_MODE_ADR_WE;

    // data |= ALL_EDGES; //QQQ
    // CHR, CHF, CLF, CLR fields
    if (edge == TMU_RISING_EDGE)
    {
        if (cmp == TMU_CMP_HIGH)
        {
            data |= (1 << TM_TSU_MODE_CHR_OFFSET);
            data |= (TM_TSU_MODE_REC_CHR << TM_TSU_MODE_REC_OFFSET);
        }
        else
        {
            data |= (1 << TM_TSU_MODE_CLR_OFFSET);
            data |= (TM_TSU_MODE_REC_CLR << TM_TSU_MODE_REC_OFFSET);
        }
    }
    else
    {
        if (cmp == TMU_CMP_HIGH)
        {
            data |= (1 << TM_TSU_MODE_CHF_OFFSET);
            data |= (TM_TSU_MODE_REC_CHF << TM_TSU_MODE_REC_OFFSET);
        }
        else
        {
            data |= (1 << TM_TSU_MODE_CLF_OFFSET);
            data |= (TM_TSU_MODE_REC_CLF << TM_TSU_MODE_REC_OFFSET);
        }
    }

    data |= (measSamples << TM_TSU_MODE_REQS_OFFSET);

    reg.write(TM_TSU_MODE, data);

}

////////////////////////////////////////////////////////////////////////////////
// Setup TSU for measuring Period and Frequency : TM_TSU_MODE

void GX_TmuHwAccess::setupFreqPeriodMeasure(Register &reg, uint32_t measSamples, TMUEdgeTypeS startEdge, TMUEdgeTypeS trigEdge, uint32_t prescaler)
{
    FUNCTION_NAME;

    stopTSUMeasurement(reg);
    setPrescaler(reg, prescaler);

    if (measSamples > TSU_MAX_SAMPLES)
    {
        stringstream detail;
        detail << "measSamples > " << TSU_MAX_SAMPLES;
        COSMOS_THROW(Cosmos::OutOfBounds, "GX_TmuHwAccess::setupFreqPeriodMeasure() invalid parameters", detail.str());
    }

    uint32_t data = TM_TSU_MODE_C_WE | TM_TSU_MODE_REQS_WE | TM_TSU_MODE_REC_WE | TM_TSU_MODE_ADR_WE;
    // CHR, CHF, CLF, CLR fields
    if (startEdge == TMU_RISING_EDGE)
    {
        data |= (1 << TM_TSU_MODE_CHR_OFFSET);
    }
    else
    {
        data |= (1 << TM_TSU_MODE_CHF_OFFSET);
    }

    // REQS field
    data |= (measSamples << TM_TSU_MODE_REQS_OFFSET);


    reg.write(TM_TSU_MODE, data);
}

////////////////////////////////////////////////////////////////////////////////
// Setup TSU for measuring Digitize measure : TM_TSU_MODE

void GX_TmuHwAccess::setupDigitizeMeasure(Register &reg, uint32_t measSamples, TMUEdgeTypeS startEdge, uint32_t prescaler)
{
    FUNCTION_NAME;

    stopTSUMeasurement(reg);
    setPrescaler(reg, prescaler);

    if (measSamples > TSU_MAX_SAMPLES)
    {
        stringstream detail;
        detail << "measSamples > " << TSU_MAX_SAMPLES;
        COSMOS_THROW(Cosmos::OutOfBounds, "GX_TmuHwAccess::setupDigitizeMeasure() invalid parameters", detail.str());
    }

    uint32_t data = TM_TSU_MODE_C_WE | TM_TSU_MODE_REQS_WE | TM_TSU_MODE_REC_WE | TM_TSU_MODE_ADR_WE;
    // CHR, CLF fields
    data |= (1 << TM_TSU_MODE_CHR_OFFSET) | (1 << TM_TSU_MODE_CHF_OFFSET);

    // REC field
    if (startEdge == TMU_RISING_EDGE)
        data |= (TM_TSU_MODE_REC_CHR << TM_TSU_MODE_REC_OFFSET);
    else
        data |= (TM_TSU_MODE_REC_CHF << TM_TSU_MODE_REC_OFFSET);

    data |= (measSamples << TM_TSU_MODE_REQS_OFFSET);

    reg.write(TM_TSU_MODE, data);

}

////////////////////////////////////////////////////////////////////////////////
// Start measurement and enable recording : TM_TSU_CSR, TG_MODE_STB

void GX_TmuHwAccess::startTSUMeasurement(Register &reg, TMUTriggerTypeS trigType, uint32_t trigLine, bool patIsRunning)
{
    FUNCTION_NAME;

    uint32_t csrData = TM_TSU_CSR_EN_WE | TM_TSU_CSR_IN_MUX_WE;
    uint32_t enField = 0; // defaults to disable, stop counter and recording

    switch (trigType)
    {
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

TMU_STATUS GX_TmuHwAccess::getTSUStatus(Register &reg)
{
    TMU_STATUS tsuStatus = TMU_STATUS_BUSY;
    uint32_t data = reg.read(TM_TSU_MODE);
    bool bBusy = (data & TM_TSU_MODE_BUSY);
    bool bMax = (data & TM_TSU_MODE_MAX);
    bool addr = (data && TM_TSU_MODE_ADR) >> TM_TSU_MODE_ADR_OFFSET;
    bool reqs = (data && TM_TSU_MODE_REQS) >> TM_TSU_MODE_REQS_OFFSET;
    bMax = addr >= reqs;

    if (bBusy == true)
    {
        //printf("data 0x%08x\n",data);
    }
    else
    {
        if (bMax == true)
        {
            tsuStatus = TMU_STATUS_IDLE;
            //  printf("%d  : bBusy = %d,  bMax = %d\n", tsuStatus, bBusy, bMax);
        }
    }

    return tsuStatus;
}

////////////////////////////////////////////////////////////////////////////////
// waitTSUMeasurement
// returns      TRUE    - in case measurement processed normal
//              FALSE   - in case timeout occurs

bool GX_TmuHwAccess::waitTSUMeasurement(Register &reg, double fTimeOut)
{
    struct timeval value;
    double savedTime = 0.0;
    double fElapsed = 0.0;

    TMU_STATUS tsuStatus = getTSUStatus(reg);

    if (tsuStatus == TMU_STATUS_BUSY)
    {

        if (gettimeofday(&value, NULL) == 0)
        {
            savedTime = (double) value.tv_sec + ((double) value.tv_usec * 1e-6);
        }

        do
        {
            if (gettimeofday(&value, NULL) == 0)
            {
                fElapsed = (double) value.tv_sec + ((double) value.tv_usec * 1e-6) - savedTime;
            }
            tsuStatus = getTSUStatus(reg);

        } while ((tsuStatus == TMU_STATUS_BUSY) && fElapsed <= fTimeOut);
    }

    return (fElapsed <= fTimeOut);
}

////////////////////////////////////////////////////////////////////////////////
// Frequency Counter per pin setup :TM_GATE_DLY, TM_FREQ_CTR, TG_MODE_STB

void GX_TmuHwAccess::FCPerPinSetup(Register &reg, double fDelay, TMUEdgeTypeS triggerEdge, uint32_t prescaler)
{
    FUNCTION_NAME;

    setPrescaler(reg, prescaler);

    uint32_t data = TM_FREQ_CTR_EN_WE | (1 << TM_FREQ_CTR_EN_OFFSET);
    data |= TM_FREQ_CTR_CMP_WE | ((triggerEdge == TMU_RISING_EDGE ? 1 : 0) << TM_FREQ_CTR_CMP_OFFSET);
    reg.write(TM_FREQ_CTR, data);

    data = (uint32_t) (fDelay / TM_GATE_DLY_DLY_LSB);
    reg.write(TM_GATE_DLY, data);
}

////////////////////////////////////////////////////////////////////////////////
// Frequency Counter per segment setup : TM_FREQ_CSR, TM_FREQ_GATE

void GX_TmuHwAccess::FCPerSegmentSetup(Register &reg, double fGateTime, TMUTriggerTypeS triggerType, double resolution)
{
    uint32_t gate = (uint32_t) trunc(fGateTime / resolution);
    reg.write(TM_FREQ_GATE, gate);

    uint32_t data = TM_FREQ_CSR_EN_WE | (2 << TM_FREQ_CSR_EN_OFFSET);
    reg.write(TM_FREQ_CSR, data);
}

////////////////////////////////////////////////////////////////////////////////
// waitFCMeasurement
// returns      TRUE    - in case measurement processed normal
//              FALSE   - in case timeout occurs

bool GX_TmuHwAccess::waitFCMeasurement(Register &reg, double fTimeOut)
{
    struct timeval value;
    double savedTime = 0.0;
    double fElapsed = 0.0;

    TMU_STATUS tmuStatus = getFCStatus(reg);

    if (tmuStatus != TMU_STATUS_IDLE)
    {
        if (gettimeofday(&value, NULL) == 0)
        {
            savedTime = (double) value.tv_sec + ((double) value.tv_usec * 1e-6);
        }

        do
        {
            if (gettimeofday(&value, NULL) == 0)
            {
                fElapsed = (double) value.tv_sec + ((double) value.tv_usec * 1e-6) - savedTime;
            }
            tmuStatus = getFCStatus(reg);
        } while ((tmuStatus != TMU_STATUS_IDLE) && fElapsed < fTimeOut);
    }
    return (fElapsed <= fTimeOut);
}

////////////////////////////////////////////////////////////////////////////////
// getFrequencyByCount : TM_FREQ_CTR
// returns      frequency value calculated as CTR/TM_FREQ_GATE/TM_FREQ_GATE_GATE_LSB

double GX_TmuHwAccess::getFrequencyByCount(Register &reg, uint32_t prescaler, double resolution, double inValidValue)
{
    uint32_t pulseCount = getPulseCount(reg, prescaler);
    if (pulseCount == 0xFFFFFFFF)  //overflow
        return  inValidValue;
    return pulseCount / getGateTime(reg, resolution);
}

////////////////////////////////////////////////////////////////////////////////
// getGateTime : TM_FREQ_GATE
// returns the actual gate time from the last measurement

double GX_TmuHwAccess::getGateTime(Register &reg, double resolution)
{
    return (reg.read(TM_FREQ_GATE) * resolution);
}

////////////////////////////////////////////////////////////////////////////////
// getPulseCount : TM_FREQ_CTR
// returns the number of pulses counted during the last measurement

uint32_t GX_TmuHwAccess::getPulseCount(Register &reg,  uint32_t prescaler)
{
    FUNCTION_NAME;
    uint32_t regVal = reg.read(TM_FREQ_CTR);
    if (regVal & TM_FREQ_CTR_OVF)
        return  0xFFFFFFFF;  //overflow
    return ((regVal & TM_FREQ_CTR_CTR) >> TM_FREQ_CTR_CTR_OFFSET) * (1 << prescalerToRegValue[prescaler]);
}

////////////////////////////////////////////////////////////////////////////////
// getFCStatus : TM_FREQ_CSR, TM_FREQ_CTR
// returns      TMU_STATUS_IDLE,        - TM_FREQ_CSR.EN = 0
//              TMU_STATUS_BUSY,        - TM_FREQ_CSR.BSY = 1
//              TMU_STATUS_MEASURING,   - TM_FREQ_CSR.BSY = 0
//              TMU_STATUS_OVERFLOW     - TM_FREQ_CTR.OVF = 0
TMU_STATUS GX_TmuHwAccess::getFCStatus(Register &reg)
{

    TMU_STATUS tmuStatus = TMU_STATUS_IDLE;
    uint32_t data = reg.read(TM_FREQ_CSR);
    uint32_t nEn = data & TM_FREQ_CSR_EN;
    uint32_t nBusy = data & TM_FREQ_CSR_BSY;
    uint32_t nOvf = reg.read(TM_FREQ_CTR) & TM_FREQ_CTR_OVF;


    if (nEn && nBusy)
    {
        tmuStatus = TMU_STATUS_BUSY;
    }

    return tmuStatus;
}
