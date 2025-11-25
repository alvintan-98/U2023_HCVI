#pragma once

///////////////////////////////////////////////////////
//
//  TMU physical driver for GX1(Stinger) on Diamondx.
//
///////////////////////////////////////////////////////

#include "UnisonDriver.h"                                       // for UTL_DRIVER
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"

#define GX1_GATE_RESOLUTION	 5e-9
#define GX1_MIN_GATE_TIME	 0.0
#define GX1_DFLT_PULSE_COUNT 0xFFFF00
#define GX1_MAX_PULSE_COUNT  0xFFFF00
#define GX1_DFLT_FREQUENCY   66.6e6

#define GX1_TMU_MAX_SAMPLES            128

#define GX1_SYNCBUS_LINE_MIN                  0
#define GX1_SYNCBUS_LINE_MAX                  7

#define GX1_MIN_TRIGGER_TIME_DELAY		0.0
const double GX1_MAX_TRIGGER_TIME_DELAY = 255 * LTXC::PHX_GX1::SEG1::STG::TM_GATE_DLY_DLY_LSB; // 2^8-1 = 0xFF
const double GX1_MAX_GATE_TIME = (double)(unsigned int)LTXC::PHX_GX1::SEG1::STG::TM_FREQ_GATE_GATE   
        * LTXC::PHX_GX1::SEG1::STG::TM_FREQ_GATE_GATE_LSB; // 2^32 - 1 = 0xFFFFFFFF        

#define GX1_FREQ_GATE_CLOSE                   0
#define GX1_FREQ_GATE_OPEN_ON_PATTERN_TRIG    1
#define GX1_FREQ_GATE_OPEN_ON_EVENTBUS_TRIG   2
#define GX1_FREQ_GATE_OPEN_IMMEDIATE          3
#define GX1_FREQ_GATE_OPEN_MANUALLY           4

#define GX1_TSU_COUNTER_DISABLE               0
#define GX1_TSU_COUNTER_EN_ON_PATTERN_START   1
#define GX1_TSU_COUNTER_EN_ON_PATTERN_TRIGGER 2
#define GX1_TSU_COUNTER_EN_ON_EVENTBUS_TRIG   3
#define GX1_TSU_COUNTER_EN_MANUALLY           4

class GX1_TMU_DRIVER: public UTL_DRIVER
{
    friend class GX1_TMU_GDT_Instrument;

    UTL_RESOURCE_DESCRIPTOR *GX1TMUResDes;

public:
    GX1_TMU_DRIVER();

    void SetBoardIDs(std::vector<UTL_BOARD_ENTRY>& crate_board_info, bool &OkayToUnload);
    void Initialize(UTL_DRIVER_MODE driver_mode);
    void ProcessEvent(UTL_DRIVER_EVENT driver_event);


    static utl_HWAttr mHwAttr;

    static int GetHWTypeGX1()       { return hwTypeGX1; }
    static int GetHWTypeGX1_256()   { return hwTypeGX1_256; }

    static utl_HWAttr& GetGXHWAttrFilter();

private:
    void InitializeEntirePropertyCache(void);
    static int hwTypeGX1;
    static int hwTypeGX1_256;

};

////////////////////////////////////////////////////////////////////////////////
// GDT class:
class GX1_TMU_GDT_Instrument: public UTL_TMU_GDT_Instrument
{
public:

    GX1_TMU_GDT_Instrument(int hw_type) :
            UTL_TMU_GDT_Instrument(hw_type)
    {
    }

    void InitializeSpecific(void);
};
