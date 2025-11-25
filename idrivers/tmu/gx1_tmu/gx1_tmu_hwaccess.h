#pragma once
/*************************************************************************\
* (c) Copyright 2014 Ltx-Credence Inc, unpublished work.
 *   This computer program includes Confidential, Proprietary Information
 *   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
 *   reproduction is prohibited unless authorized in writing by an officer
 *   of Ltx-Credence.  All Rights Reserved.
 \*************************************************************************/

#include <vector>
#include <utility>
#include "UTLDriverSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"

#define		TSU_MAX_SAMPLES		128

enum GX1_TSU_MODE
{
    TM_CHR = (LTXC::PHX_GX1::SEG1::STG::TM_TSU_MEM_CHR >> LTXC::PHX_GX1::SEG1::STG::TM_TSU_MEM_CLF_OFFSET),		// 8
    TM_CHF = (LTXC::PHX_GX1::SEG1::STG::TM_TSU_MEM_CHF >> LTXC::PHX_GX1::SEG1::STG::TM_TSU_MEM_CLF_OFFSET),		// 4
    TM_CLR = (LTXC::PHX_GX1::SEG1::STG::TM_TSU_MEM_CLR >> LTXC::PHX_GX1::SEG1::STG::TM_TSU_MEM_CLF_OFFSET),		// 2
    TM_CLF = (LTXC::PHX_GX1::SEG1::STG::TM_TSU_MEM_CLF >> LTXC::PHX_GX1::SEG1::STG::TM_TSU_MEM_CLF_OFFSET),		// 1
    TM_HIGH_MASK = TM_CHR | TM_CHF,					// 1100
    TM_LOW_MASK = TM_CLR | TM_CLF,					// 0011
    TM_RISE_MASK = TM_CHR | TM_CLR,					// 1001
    TM_FALL_MASK = TM_CHF | TM_CLF,					// 0110
    TM_FULL_MASK = TM_CHR | TM_CHF | TM_CLR | TM_CLF // 1111
};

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

// ---------------------------------------------------------------------------------------------
//                                Stinger (GX) TMU Access Functions
// ---------------------------------------------------------------------------------------------
class GX_TmuHwAccess
{
public:
    // Retrieve dataSize timeStamps (records) of capture data beginning from TSU memory startAddr.
    // and separates event type (CHR, CHF, CLF, CLR) from timeStamp value
    // Uses DMA if useDma is true.
    //
    // The caller is responsible for not requesting data beyond the valid captured data.
    // Returns data in a user-supplied buffer which must be properly sized to hold all
    // the returned data. In dataSize will be written value of actually read timeStamps count
    // TM_TSU_MEM
    //static void getTSUMemData(Register &reg, uint32_t startAddr, uint32_t &dataSize, vector<pair<unsigned int, double> > &buffer, bool useDma, uint32_t prescaler = 1);
    static void getTSUMemData(LTXC::Core::Register &reg, uint32_t startAddr, uint32_t dataSize, Events &buffer, uint32_t prescaler, double resolution);

    // Set TSU memory pointer: valid addr = 0..127
    // TM_TSU_MODE
    static void setTSUMemDataPtr(LTXC::Core::Register &reg, uint32_t addr);
    // Get the TSU memory pointer. This will tell how many timeStamps are
    // currently captured in TSU memory
    // TM_TSU_MODE
    static uint32_t getTSUMemDataPtr(LTXC::Core::Register &reg);
    // Stop current measurement and disable recording

    // TG_MODE_STB
    static void setPrescaler(LTXC::Core::Register &reg, uint32_t prescaler = 1);

    // TG_MODE_STB
    static uint32_t getPrescaler(LTXC::Core::Register &reg);

    // TM_TSU_CSR
    static void stopTSUMeasurement(LTXC::Core::Register &reg);

    // Setup TSU for measuring RiseTime
    // TM_TSU_MODE
    static void setupRiseFallTimeMeasure(LTXC::Core::Register &reg, uint32_t measSamples, UTL::TMU_MEASURE_TYPE  measureType, uint32_t prescaler = 1);

    // Setup TSU for measuring DutyCycle
    // TM_TSU_MODE
    static void setupDutyCycleTimeMeasure(LTXC::Core::Register &reg, uint32_t measSamples, UTL::TMUEdgeTypeS trigEdge, uint32_t prescaler = 1);

    // Setup TSU for measuring PulseWidth
    // TM_TSU_MODE
    static void setupPulseWidthMeasure(LTXC::Core::Register &reg, uint32_t measSamples, UTL::TMUComparatorS startCmp, UTL::TMUComparatorS stopCmp, UTL::TMUEdgeTypeS startEdge, UTL::TMUEdgeTypeS stopEdge, UTL::TMUEdgeTypeS trigEdge, uint32_t prescaler = 1);

    // Setup TSU for measuring Delay
    // TM_TSU_MODE
    static void setupDelayMeasure(LTXC::Core::Register &reg, uint32_t measSamples, UTL::TMUComparatorS cmp, UTL::TMUEdgeTypeS edge, UTL::TMUEdgeTypeS trigEdge, uint32_t prescaler = 1);

    // Setup TSU for measuring Period and Frequency
    // TM_TSU_MODE
    static void setupFreqPeriodMeasure(LTXC::Core::Register &reg, uint32_t measSamples, UTL::TMUEdgeTypeS startEdge, UTL::TMUEdgeTypeS trigEdge, uint32_t prescaler = 1);

    // Setup TSU for measuring Digitize measure
    // TM_TSU_MODE
    static void setupDigitizeMeasure(LTXC::Core::Register &reg, uint32_t measSamples, UTL::TMUEdgeTypeS startEdge, uint32_t prescaler = 1);

    // Start measurement and enable recording
    // TM_TSU_CSR, TG_MODE_STB
    static void startTSUMeasurement(LTXC::Core::Register &reg, UTL::TMUTriggerTypeS trigType, uint32_t trigLine, bool patIsRunning);

    // getTSUStatus
    // returns	TMU_STATUS_IDLE,        - TM_TSU_MODE.BUSY = 0 		TM_TSU_MODE.MAX = 0
    //			TMU_STATUS_BUSY,        - TM_TSU_MODE.BUSY = 1 		TM_TSU_MODE.MAX = 0
    //    		TMU_STATUS_MEASURING,   - TM_TSU_MODE.BUSY = 0 		TM_TSU_MODE.MAX = 1
    //    		TMU_STATUS_OVERFLOW     - not applicable for the TSU
    // TM_TSU_MODE
    static UTL::TMU_STATUS getTSUStatus(LTXC::Core::Register &reg);

    // waitTSUMeasurement
    // returns 	TRUE 	- in case measurement processed normal
    // 			FALSE	- in case timeout occurs
    static bool waitTSUMeasurement(LTXC::Core::Register &reg, double fTimeOut);

    // Frequency Counter per pin setup
    // TM_GATE_DLY, TM_FREQ_CTR, TG_MODE_STB
    static void FCPerPinSetup(LTXC::Core::Register &reg, double fDelay, UTL::TMUEdgeTypeS triggerEdge, uint32_t prescaler = 1);

    // Frequency Counter per segment setup
    // TM_FREQ_CSR, TM_FREQ_GATE
    static void FCPerSegmentSetup(LTXC::Core::Register &reg, double fGateTime, UTL::TMUTriggerTypeS triggerType, double resulution);

    // waitFCMeasurement
    // returns 	TRUE 	- in case measurement processed normal
    // 			FALSE	- in case timeout occurs
    static bool waitFCMeasurement(LTXC::Core::Register &reg, double fTimeOut);

    // getFrequencyByCount
    // returns 	frequency value calculated as CTR/TM_FREQ_GATE/TM_FREQ_GATE_GATE_LSB
    // TM_FREQ_CTR
    static double getFrequencyByCount(LTXC::Core::Register &reg, uint32_t prescaler, double resolution, double inValidValue);

    // getGateTime
    // returns the actual gate time from the last measurement
    // TM_FREQ_GATE
    static double getGateTime(LTXC::Core::Register &reg,  double resolution);

    // getPulseCount
    // returns the number of pulses counted during the last measurement
    // TM_FREQ_CTR
    static uint32_t getPulseCount(LTXC::Core::Register &reg,  uint32_t prescaler);

    // getFCStatus
    // returns	TMU_STATUS_IDLE,        - TM_FREQ_CSR.EN = 0
    //			TMU_STATUS_BUSY,        - TM_FREQ_CSR.BSY = 1
    //    		TMU_STATUS_MEASURING,   - TM_FREQ_CSR.BSY = 0
    //    		TMU_STATUS_OVERFLOW     - TM_FREQ_CTR.OVF = 0
    // TM_FREQ_CSR, TM_FREQ_CTR
    static UTL::TMU_STATUS getFCStatus(LTXC::Core::Register &reg);

};

// ---------------------------------------------------------------------------
