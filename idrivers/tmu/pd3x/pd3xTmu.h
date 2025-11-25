#pragma once

///////////////////////////////////////////////////////
//
//  TMU physical driver for PD3x(Stinger) on Diamondx.
//
///////////////////////////////////////////////////////

#include "UnisonDriver.h"                                       // for UTL_DRIVER
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"

#define PD3x_GATE_RESOLUTION	 5e-9
#define PD3x_MIN_GATE_TIME	 0.0
#define PD3x_DFLT_PULSE_COUNT 0xFFFF00
#define PD3x_MAX_PULSE_COUNT  0xFFFF00
#define PD3x_DFLT_FREQUENCY   66.6e6

#define PD3x_TMU_MAX_SAMPLES            128

#define PD3x_TMU_PRESCALER_MIN          1
#define PD3x_TMU_PRESCALER_MAX          8

#define PD3x_TMU_SAMPLES_MIN            1
#define PD3x_TMU_SAMPLES_MAX          128

#define PD3x_SYNCBUS_LINE_MIN                  0
#define PD3x_SYNCBUS_LINE_MAX                  7

#define PD3x_TMU_TIMEOUT_MIN          0.0
#define PD3x_TMU_TIMEOUT_MAX        120.0

#define PD3x_TMU_PULSE_COUNT_MIN       0x0
#define PD3x_TMU_PULSE_COUNT_MAX       0xFFFF00
#define PD3x_TMU_PULSE_COUNT_DFLT      PD3x_TMU_PULSE_COUNT_MAX

#define PD3x_MIN_TRIGGER_TIME_DELAY		0.0
const double PD3x_MAX_TRIGGER_TIME_DELAY = 255 * LTXC::PHX_PD3x::SEG1::PD3::TM_GATE_DLY_DLY_LSB; // 2^8-1 = 0xFF

#define PD3x_TMU_GATE_TIME_MIN              0.0
const double PD3x_TMU_GATE_TIME_MAX = (double)(unsigned int)LTXC::PHX_PD3x::SEG1::PD3::TM_FREQ_GATE_GATE   
        * LTXC::PHX_PD3x::SEG1::PD3::TM_FREQ_GATE_GATE_LSB; // 2^32 - 1 = 0xFFFFFFFF   


#define PD3x_TMU_TRIGGER_EVENT_DELAY_MIN    0
#define PD3x_TMU_TRIGGER_EVENT_DELAY_MAX  127

#define PD3x_TMU_READ_RESOLUTION_MIN        0.0

#define PD3x_FREQ_GATE_CLOSE                   0
#define PD3x_FREQ_GATE_OPEN_ON_PATTERN_TRIG    1
#define PD3x_FREQ_GATE_OPEN_ON_EVENTBUS_TRIG   2
#define PD3x_FREQ_GATE_OPEN_IMMEDIATE          3
#define PD3x_FREQ_GATE_OPEN_MANUALLY           4

#define PD3x_TSU_COUNTER_DISABLE               0
#define PD3x_TSU_COUNTER_EN_ON_PATTERN_START   1
#define PD3x_TSU_COUNTER_EN_ON_PATTERN_TRIGGER 2
#define PD3x_TSU_COUNTER_EN_ON_EVENTBUS_TRIG   3
#define PD3x_TSU_COUNTER_EN_MANUALLY           4

class PD3x_TMU_DRIVER: public UTL_DRIVER
{
    friend class PD3x_TMU_GDT_Instrument;

    UTL_RESOURCE_DESCRIPTOR *PD3xTMUResDes;

public:
    PD3x_TMU_DRIVER();

    void SetBoardIDs(std::vector<UTL_BOARD_ENTRY>& crate_board_info, bool &OkayToUnload);
    void Initialize(UTL_DRIVER_MODE driver_mode);
    void ProcessEvent(UTL_DRIVER_EVENT driver_event);


    static utl_HWAttr mHwAttr;

    static int GetHWTypePD3x()       { return hwTypePD3x; }

    static utl_HWAttr& GetPD3xHWAttrFilter();

private:
    void InitializeEntirePropertyCache(void);
    static int hwTypePD3x;

};

////////////////////////////////////////////////////////////////////////////////
// GDT class:
class PD3x_TMU_GDT_Instrument: public UTL_TMU_GDT_Instrument
{
public:

    PD3x_TMU_GDT_Instrument(int hw_type) :
            UTL_TMU_GDT_Instrument(hw_type)
    {
    }

    void InitializeSpecific(void);

protected:

    void GetProperties(PinML const &pins); 
    void DoOperation (const PinML& pins, int operation);
};
