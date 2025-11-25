/*
* Copyright (c) 2002 StepTech Inc.
* All Rights Reserved
*/


#include "../IDriversRes.h"
#include "AwgHsbIDriver.h"
#include <stdarg.h>
#include <sys/timeb.h>
#include <math.h>
#include <unistd.h>
#include "IDrivers.h"          // For Sti Instrument pointers

//to use fft
#define USE_NS
#undef   FFTW_NS

#include "include/rfftw.h"

#undef NS
#if defined( FFTW_NS )
#define NS FFTW_NS
#endif

#if !defined(WIN32)
  using namespace dpFFTW;
#endif

#include "mtplib/mtp_endian.hxx"
#include <byteswap.h>
#include "../Sba/SbaIDriver.h"
#include "PhxXAdapterUtils.h"
#include "cosmlib/autolog/AutoLog.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/thread_support/Mutex.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/time/TimeLogger.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"

// --------------------------------------------------
// AwgHsb constant data types, look up tables
// --------------------------------------------------
typedef enum
{
    STR_IDX_PIN,
    STR_IDX_FREQ,
    STR_IDX_TIMEOUT,
    STR_IDX_CLKSEL,
    STR_IDX_RANGE,
    STR_IDX_FILTER,
    STR_IDX_OFF_REF,
    STR_IDX_PT_CT,
    STR_IDX_GAIN,
    STR_IDX_OFFSET,
    STR_IDX_TRIG_SRC,
    STR_IDX_TRIG_FUNC,
    STR_IDX_DC_VOLT,
    STR_IDX_SBUS_LINE,
    STR_IDX_SBUS_MSTR,
    STR_IDX_NAME,
    STR_IDX_LIST_RPLY,
    STR_IDX_CONN,
    STR_IDX_SBUS_CON,
    STR_IDX_LAST_ENUM
} STR_IDX;

typedef enum
{
    SYNC_USER_NONE = 0,
    SYNC_USER_CLK,
    SYNC_USER_TRIGGER,
    SYNC_USER_MASTER
} SYNC_USER;

static const char *ERROR_STR[STR_IDX_LAST_ENUM] =
{
    "Channel %d Not in Range {%d..%d}",
    "Frequency %.1lf Not in Range {%.1lf..%1.lf}",
    "Timeout %.3lf Not in Range {%.3lf..%.3lf}",
    "Clock Select %d Not in Range {%d..%d}",
    "Range Select %f Not in Range {%f..%f}",
    "Filter Select %d Not in Range {%d..%d}",
    "Offset Reference %d Not in Range {%d..%d}",
    "Waveform Point Count %d Not in Range {%d..%d}",
    "Gain Factor %.3f Not in Range {%.3f..%.3f}",
    "Offset Voltage %.3f Not in Range {%.3f..%.3f}",
    "Trigger Source %d Not in Range {%d..%d}",
    "Trigger Function %d Not in Range {%d..%d}",
    "DC Voltage %.3f Not in Range {%.3f..%.3f}",
    "SyncBus Line %d Not in Range {%d..%d}",
    "SyncBus Master Mode %d Not in Range {%d..%d}",
    "Waveform Name Length %d Not in Range {%d..%d}",
    "Waveform List Loop Count %d Not in Range {%d..%d}",
    "Connection Type %d Not in Range {%d..%d}",
    "SyncBus Connection Type %d Not in Range {%d..%d}"
};

const USHORT            BIT_0       =  0x0;
const USHORT            BIT_1       =  0x1;

const USHORT            BUSY_0      =  0;
const USHORT            BUSY_1      =  1;

const USHORT            DSP_MEM     =  1 ;
const USHORT            BIF_MEM     =  0 ;

const float             DAC_LSB     = 5.0/32768;

const UINT              NAMELEN_MIN = 1;
const UINT              NAMELEN_MAX = 63;

#define DSP_ADR_OFFSET(pin)     AWGHSB_DSP_ADR_OFFSET     * (pin -1)
#define MEM_ADR_OFFSET(pin)     AWGHSB_MEM_ADR_OFFSET     * (pin -1)
#define CPLD_ADR_OFFSET(pin)    AWGHSB_CPLD_ADR_OFFSET    * (pin -1)
#define SEQDMA_ADR_OFFSET(pin)  AWGHSB_SEQDMA_ADR_OFFSET  * (pin -1)
#define MEMPRT_ADR_OFFSET(pin)  AWGHSB_MEMPRT_ADR_OFFSET  * (pin -1)
#define MEMDMA_ADR_OFFSET(pin)  AWGHSB_MEMDMA_ADR_OFFSET  * (pin -1)
#define DSPDAT_ADR_OFFSET(pin)  AWGHSB_DSPDAT_ADR_OFFSET  * (pin -1)


#define STATUS_OK(status)   if(status != STISTATUS_OK) return status


STEPREG AWGHSB_ATTEN_BITS[AWGHSB_ATTEN_SYS+1][AWGHSB_ATTEN_9DB+1]= {0x000,0x0924,0x91B,0x6e4,0x6DB,0x000,0xC30,0x3F0,0xC0F,0x3CF,0x000,0x24,0x1C,0x23,0x1B,0x000,0x24,0x1C,0x23,0x1B};  // cjb 3/12/06
STEPREG AWGHSB_ATTEN_ADDR[AWGHSB_ATTEN_SYS+1] = {AWGHSB_ATTEN_1_RLY,AWGHSB_ATTEN_2_RLY,AWGHSB_ATTEN_3_RLY,AWGHSB_ATTEN_4_RLY};

//-----------------------------------------------------------------------------
// TesterBus register object to support optimized access without all the TestScape nesting overhead.
//  Also support emulated dmaWrite for the Awg memory programming.  
//  This helps with throughput and also make SIM_TRACE_FILE viable for the AwgHsb.
//-----------------------------------------------------------------------------
using namespace LTXC;
namespace {
    bool checkForWDSP() { // If WDSP we are on some type of RedDragon system.
        Core::Resource rsrc("WDSP");
        return rsrc.any();
    }
    bool isRedDragonSystem() {
        static bool isRd(checkForWDSP()); // Only check once.
        return isRd;
    }

    ////////////////////////////////////////////////////////////////////////////////////////
    //  AWGHSB Register Switch Map -> Maps a AWGHSB CPLD Register Adress to a vector of SwitchInfo(tuple), each SwitchInfo 
    //  representing a relay switch. Follows same order as CPLD document.
    //
    //  SwitchInfo Tuple: <bit controlling the switch, index of switch in EEProm switch count array, description of Switch>
    // 
    //
    //       Key = Register Address
    //       Value = Vector of SwitchInfo, one SwitchInfo for each switch controlled by that register
    //
    ////////////////////////////////////////////////////////////////////////////////////////
    using SwitchInfo = std::tuple<unsigned, unsigned, std::string>;
    using RegisterSwitchMap = std::map<unsigned int, std::vector<SwitchInfo>>;
    USHORT ch2Offset = CPLD_ADR_OFFSET(2);

    RegisterSwitchMap AWGHSBRegisterSwitchMap
    {
    // CPLD 1 Registers

        // CH1 DUT/IO Connect Relay
        {
            AWGHSB_DUT_RLY,

            std::vector<SwitchInfo> 
            {
            //                            Bit                   EEPROM Index              Description
                std::make_tuple( AWGHSB_DUT_RLY_A_POS     /*0x1*/,    0,    "CH1 DUT/IO:B0: Connect CH1+ to DUT_IO_CH1_A+ signal."),
                std::make_tuple( AWGHSB_DUT_RLY_A_NEG     /*0x2*/,    1,    "CH1 DUT/IO:B1: Connect CH1- to DUT_IO_CH1_A- signal"),
                std::make_tuple( AWGHSB_DUT_RLY_REF_A     /*0x4*/,    2,    "CH1 DUT/IO:B2: Connect CH1 DUT Offset Reference to DUT_IO_REF1_A+ signal."),
                std::make_tuple( AWGHSB_DUT_RLY_B_POS     /*0x8*/,    3,    "CH1 DUT/IO:B3: Connect CH1+ to DUT_IO_CH1_B+ signal." ),
                std::make_tuple( AWGHSB_DUT_RLY_B_NEG     /*0x10*/,   4,    "CH1 DUT/IO:B4: Connect CH1- to DUT_IO_CH1_B- signal."),
                std::make_tuple( AWGHSB_DUT_RLY_REF_B     /*0x20*/,   5,    "CH1 DUT/IO:B5: Connect CH1 DUT Offset Reference to DUT_IO_REF1_B signal."),
                std::make_tuple( AWGHSB_DUT_RLY_ACBUS_POS /*0x40*/,   6,    "CH1 DUT/IO:B6: Connect CH1+ to output of Analog Bus line 1/2 or Calibration Bus Force/ Sense High Relay matrix."),
                std::make_tuple( AWGHSB_DUT_RLY_ACBUS_NEG /*0x80*/,   7,    "CH1 DUT/IO:B7: Connect CH1- to output of Analog Bus line 3/4 or Calibration Bus Force/ Sense Low Relay matrix"),
            }
        },

        // CH1 Analog/Calibration Bus Relay (CH1_ABUSCAL)
        {
            AWGHSB_ABUS_CAL_RLY,

            std::vector<SwitchInfo> 
            {
            //                            Bit                        EEPROM Index                   Description
                std::make_tuple( AWGHSB_ABUS_CAL_RLY_ABUS1_POS /*0x1*/,    8,    "CH1 ABUSCAL:B0: Connect internal CH1+ to Analog Bus line 1."),
                std::make_tuple( AWGHSB_ABUS_CAL_RLY_ABUS3_NEG /*0x2*/,    9,    "CH1 ABUSCAL:B1: Connect internal CH1- to Analog Bus line 3."),
                std::make_tuple( AWGHSB_ABUS_CAL_RLY_FH_POS    /*0x4*/,   10,    "CH1 ABUSCAL:B2: Connect internal CH1+ to Calibration Bus CAL_FORCE_HI."),
                std::make_tuple( AWGHSB_ABUS_CAL_RLY_FH_NEG    /*0x8*/,   11,    "CH1 ABUSCAL:B3: Connect internal CH1- to Calibration Bus CAL_FORCE_HI" ),
                std::make_tuple( AWGHSB_ABUS_CAL_RLY_FL_NEG    /*0x10*/,  12,    "CH1 ABUSCAL:B4: Connect internal CH1+ to Calibration Bus CAL_FORCE_LO."),
            }
        },

        // CH1 Cal/Analog Bus Sense Relay (CH1_ABUSSENS)
        {
            AWGHSB_AC_SENSE_RLY,

            std::vector<SwitchInfo> 
            {
            //                            Bit                         EEPROM Index                   Description
                std::make_tuple( AWGHSB_AC_SENSE_RLY_ABUS2_ABUS1 /*0x1*/,  13,    "CH1_ABUSSENS:B0: Connect Analog Bus line 2 to Analog Bus line 1 on the board."),
                std::make_tuple( AWGHSB_AC_SENSE_RLY_ABUS4_ABUS3 /*0x2*/,  14,    "CH1_ABUSSENS:B1: Connect Analog Bus line 4 to Analog Bus line 3 on the board."),
                std::make_tuple( AWGHSB_AC_SENSE_RLY_CAL_SH_FH   /*0x4*/,  15,    "CH1_ABUSSENS:B2: Connect Calibration Bus CAL_SENSE_HI to cal_force_hi on board"),
                std::make_tuple( AWGHSB_AC_SENSE_RLY_CAL_SL_FL   /*0x8*/,  16,    "CH1_ABUSSENS:B3: Connect Calibration Bus CAL_SENSE_LO to cal_force_lo on board." ),
                std::make_tuple( AWGHSB_AC_SENSE_RLY_CAL_FL_GND  /*0x10*/, 17,    "CH1_ABUSSENS:B4: Connect Calibration Bus CAL_SENSE_LO to Local Ground on board."),
            }
        },

        // CH1 Source Offset Select Relay (CH1_SRCSEL)
        {
            AWGHSB_SRC_OFFSET_RLY,

            std::vector<SwitchInfo> 
            {
            //                            Bit                         EEPROM Index                   Description
                std::make_tuple( AWGHSB_SRC_OFFSET_RLY_INT_REF /*0x1*/,   18,    "CH1 SRCSEL:B0: Connect internal offset reference to attenuator circuit reference."),
                std::make_tuple( AWGHSB_SRC_OFFSET_RLY_DUT_REF /*0x2*/,   19,    "CH1 SRCSEL:B1: Connect external (DUT) offset reference to attenuator circuit reference."),
                std::make_tuple( AWGHSB_SRC_OFFSET_RLY_ABUS    /*0x4*/,   20,    "CH1 SRCSEL:B2: Connect Analog Bus line 1 reference to attenuator circuit reference."),
                std::make_tuple( AWGHSB_SRC_OFFSET_RLY_GND     /*0x8*/,   21,    "CH1 SRCSEL:B3: Connect attenuator circuit reference to local ground." ),
            }
        },

        // CH1 ATTEN 2 (AWGHSB_ATTEN_2_RLY)
        {
            AWGHSB_ATTEN_2_RLY,

            std::vector<SwitchInfo> 
            {
            //                                 Bit                        EEPROM Index              Description
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_6DB_POS_IN     /*0x1*/,    22,     "CH1 Atten2:K34: 6dB pad 2 +input relay" ),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_6DB_POS_OUT    /*0x2*/,    23,     "CH1 Atten2:K1:  6dB pad 2 +output relay"),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_6DB_NEG_IN     /*0x4*/,    24,     "CH1 Atten2:K16: 6dB pad 2 -input relay"),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_6DB_NEG_OUT    /*0x8*/,    25,     "CH1 Atten2:K19: 6dB pad 2 -output relay" ),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_6DB_POS_BYPASS /*0x10*/,   26,     "CH1 Atten2:K7:  6dB pad 2 +bypass relay"),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_6DB_NEG_BYPASS /*0x20*/,   27,     "CH1 Atten2:K30: 6dB pad 2 -bypass relay"),

                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_3DB_POS_IN     /*0x40*/,   28,     "CH1 Atten2:K29: 3dB pad 2 +input relay" ),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_3DB_POS_OUT    /*0x80*/,   29,     "CH1 Atten2:K20: 3dB pad 2 +output relay"),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_3DB_NEG_IN     /*0x100*/,  30,     "CH1 Atten2:K12: 3dB pad 2 -input relay"),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_3DB_NEG_OUT    /*0x200*/,  31,     "CH1 Atten2:K10: 3dB pad 2 -output relay" ),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_3DB_POS_BYPASS /*0x400*/,  32,     "CH1 Atten2:K33: 3dB pad 2 +bypass relay"),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_3DB_NEG_BYPASS /*0x800*/,  33,     "CH1 Atten2:K11: 3dB pad 2 -bypass relay"),
            }
        },

        // CH2 DUT/IO Connect Relay
        {
            AWGHSB_DUT_RLY + ch2Offset,

            std::vector<SwitchInfo> 
            {
            //                            Bit                   EEPROM Index              Description
                std::make_tuple( AWGHSB_DUT_RLY_A_POS     /*0x1*/,   34,    "CH2 DUT/IO:B0: Connect CH2+ to DUT_IO_CH1_A+ signal."),
                std::make_tuple( AWGHSB_DUT_RLY_A_NEG     /*0x2*/,   35,    "CH2 DUT/IO:B1: Connect CH2- to DUT_IO_CH1_A- signal"),
                std::make_tuple( AWGHSB_DUT_RLY_REF_A     /*0x4*/,   36,    "CH2 DUT/IO:B2: Connect CH2 DUT Offset Reference to DUT_IO_REF1_A+ signal."),
                std::make_tuple( AWGHSB_DUT_RLY_B_POS     /*0x8*/,   37,    "CH2 DUT/IO:B3: Connect CH2+ to DUT_IO_CH1_B+ signal." ),
                std::make_tuple( AWGHSB_DUT_RLY_B_NEG     /*0x10*/,  38,    "CH2 DUT/IO:B4: Connect CH2- to DUT_IO_CH1_B- signal."),
                std::make_tuple( AWGHSB_DUT_RLY_REF_B     /*0x20*/,  39,    "CH2 DUT/IO:B5: Connect CH2 DUT Offset Reference to DUT_IO_REF1_B signal."),
                std::make_tuple( AWGHSB_DUT_RLY_ACBUS_POS /*0x40*/,  40,    "CH2 DUT/IO:B6: Connect CH2+ to output of Analog Bus line 1/2 or Calibration Bus Force/ Sense High Relay matrix."),
                std::make_tuple( AWGHSB_DUT_RLY_ACBUS_NEG /*0x80*/,  41,    "CH2 DUT/IO:B7: Connect CH2- to output of Analog Bus line 3/4 or Calibration Bus Force/ Sense Low Relay matrix"),
            }
        },

        // CH2 Analog/Calibration Bus Relay (CH2_ABUSCAL)
        {
            AWGHSB_ABUS_CAL_RLY + ch2Offset,

            std::vector<SwitchInfo> 
            {
            //                            Bit                         EEPROM Index                   Description
                std::make_tuple( AWGHSB_ABUS_CAL_RLY_ABUS1_POS /*0x1*/,   42,    "CH2 ABUSCAL:B0: Connect internal CH2+ to Analog Bus line 1."),
                std::make_tuple( AWGHSB_ABUS_CAL_RLY_ABUS3_NEG /*0x2*/,   43,    "CH2 ABUSCAL:B1: Connect internal CH2- to Analog Bus line 3."),
                std::make_tuple( AWGHSB_ABUS_CAL_RLY_FH_POS    /*0x4*/,   44,    "CH2 ABUSCAL:B2: Connect internal CH2+ to Calibration Bus CAL_FORCE_HI."),
                std::make_tuple( AWGHSB_ABUS_CAL_RLY_FH_NEG    /*0x8*/,   45,    "CH2 ABUSCAL:B3: Connect internal CH2- to Calibration Bus CAL_FORCE_HI" ),
                std::make_tuple( AWGHSB_ABUS_CAL_RLY_FL_NEG    /*0x10*/,  46,    "CH2 ABUSCAL:B4: Connect internal CH2+ to Calibration Bus CAL_FORCE_LO."),
            }
        },

        // CH2 Source Offset Select Relay (CH2_SRCSEL)
        {
            AWGHSB_SRC_OFFSET_RLY + ch2Offset,

            std::vector<SwitchInfo> 
            {
            //                            Bit                         EEPROM Index                   Description
                std::make_tuple( AWGHSB_SRC_OFFSET_RLY_INT_REF /*0x1*/,   47,    "CH2 SRCSEL:B0: Connect internal offset reference to attenuator circuit reference."),
                std::make_tuple( AWGHSB_SRC_OFFSET_RLY_DUT_REF /*0x2*/,   48,    "CH2 SRCSEL:B1: Connect external (DUT) offset reference to attenuator circuit reference."),
                std::make_tuple( AWGHSB_SRC_OFFSET_RLY_ABUS    /*0x4*/,   49,    "CH2 SRCSEL:B2: Connect Analog Bus line 1 reference to attenuator circuit reference."),
                std::make_tuple( AWGHSB_SRC_OFFSET_RLY_GND     /*0x8*/,   50,    "CH2 SRCSEL:B3: Connect attenuator circuit reference to local ground." ),
            }
        },

        // CH2 ATTEN 2 (AWGHSB_ATTEN_2_RLY)
        {
            AWGHSB_ATTEN_2_RLY + ch2Offset,

            std::vector<SwitchInfo> 
            {
            //                                 Bit                        EEPROM Index              Description
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_6DB_POS_IN     /*0x1*/,   51,     "CH2 Atten2:K96B: 6dB pad 2 +input relay" ),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_6DB_POS_OUT    /*0x2*/,   52,     "CH2 Atten2:K121: 6dB pad 2 +output relay"),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_6DB_NEG_IN     /*0x4*/,   53,     "CH2 Atten2:K90:  6dB pad 2 -input relay"),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_6DB_NEG_OUT    /*0x8*/,   54,     "CH2 Atten2:K98:  6dB pad 2 -output relay" ),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_6DB_POS_BYPASS /*0x10*/,  55,     "CH2 Atten2:K96A: 6dB pad 2 +bypass relay"),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_6DB_NEG_BYPASS /*0x20*/,  56,     "CH2 Atten2:K93:  6dB pad 2 -bypass relay"),

                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_3DB_POS_IN     /*0x40*/,  57,     "CH2 Atten2:K88:  3dB pad 2 +input relay" ),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_3DB_POS_OUT    /*0x80*/,  58,     "CH2 Atten2:K118: 3dB pad 2 +output relay"),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_3DB_NEG_IN     /*0x100*/, 59,     "CH2 Atten2:K67:  3dB pad 2 -input relay"),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_3DB_NEG_OUT    /*0x200*/, 60,     "CH2 Atten2:K110: 3dB pad 2 -output relay" ),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_3DB_POS_BYPASS /*0x400*/, 61,     "CH2 Atten2:K87:  3dB pad 2 +bypass relay"),
                std::make_tuple( AWGHSB_ATTEN_OUT_RLY_3DB_NEG_BYPASS /*0x800*/, 62,     "CH2 Atten2:K116: 3dB pad 2 -bypass relay"),
            }
        },

        // CPLD 2 Registers
        // CH1 ATTEN 1 (AWGHSB_ATTEN_IN)
        {
            AWGHSB_ATTEN_1_RLY,

            std::vector<SwitchInfo> 
            {
            //                                 Bit                       EEPROM Index              Description
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_6DB_POS_IN    /*0x1*/,   63,     "CH1 Atten1:K50: 6dB pad 1 +input relay" ),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_6DB_POS_OUT   /*0x2*/,   64,     "CH1 Atten1:K58: 6dB pad 1 +output relay"),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_6DB_POS_BYPASS/*0x4*/,   65,     "CH1 Atten1:K54: 6dB pad 1 +bypass relay"),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_6DB_NEG_IN    /*0x8*/,   66,     "CH1 Atten1:K47: 6dB pad 1 -input relay" ),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_6DB_NEG_OUT   /*0x10*/,  67,     "CH1 Atten1:K62: 6dB pad 1 -output relay"),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_6DB_NEG_BYPASS/*0x20*/,  68,     "CH1 Atten1:K65: 6dB pad 1 -bypass relay"),

                std::make_tuple( AWGHSB_ATTEN_IN_RLY_3DB_POS_IN    /*0x40*/,  69,     "CH1 Atten1:K51: 3dB pad 1 +input relay" ),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_3DB_POS_OUT   /*0x80*/,  70,     "CH1 Atten1:K60: 3dB pad 1 +output relay"),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_3DB_POS_BYPASS/*0x100*/, 71,     "CH1 Atten1:K53: 3dB pad 1 +bypass relay"),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_3DB_NEG_IN    /*0x200*/, 72,     "CH1 Atten1:K61: 3dB pad 1 -input relay" ),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_3DB_NEG_OUT   /*0x400*/, 73,     "CH1 Atten1:K49: 3dB pad 1 -output relay"),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_3DB_NEG_BYPASS/*0x800*/, 74,     "CH1 Atten1:K57: 3dB pad 1 -bypass relay"),
            }
        },

        // CH1 ATTEN 3 (AWGHSB_ATTEN_USER)
        {
            AWGHSB_ATTEN_3_RLY,

            std::vector<SwitchInfo> 
            {
            //                                 Bit                        EEPROM Index              Description
                std::make_tuple( AWGHSB_ATTEN_USER_OUT_RLY_6DB_IN    /*0x1*/,   75,     "CH1 Atten3:K27: 6dB pad 3 +input relay" ),
                std::make_tuple( AWGHSB_ATTEN_USER_OUT_RLY_6DB_OUT   /*0x2*/,   76,     "CH1 Atten3:K41: 6dB pad 3 +output relay"),
                std::make_tuple( AWGHSB_ATTEN_USER_OUT_RLY_6DB_BYPASS/*0x4*/,   77,     "CH1 Atten3:K14: 6dB pad 3 +bypass relay"),

                std::make_tuple( AWGHSB_ATTEN_USER_OUT_RLY_3DB_IN    /*0x8*/,   78,     "CH1 Atten3:K44: 3dB pad 3 +input relay" ),
                std::make_tuple( AWGHSB_ATTEN_USER_OUT_RLY_3DB_OUT   /*0x10*/,  79,     "CH1 Atten3:K4:  3dB pad 3 +output relay"),
                std::make_tuple( AWGHSB_ATTEN_USER_OUT_RLY_3DB_BYPASS/*0x20*/,  80,     "CH1 Atten3:K37: 3dB pad 3 +bypass relay"),
            }
        },

        // CH1 ATTEN 4 (AWGHSB_ATTEN_SYS)
        {
            AWGHSB_ATTEN_4_RLY,

            std::vector<SwitchInfo> 
            {
            //                                 Bit                        EEPROM Index              Description
                std::make_tuple( AWGHSB_ATTEN_USER_OUT_RLY_6DB_IN    /*0x1*/,   81,     "CH1 Atten4:K2:  6dB pad 3 +input relay" ),
                std::make_tuple( AWGHSB_ATTEN_USER_OUT_RLY_6DB_OUT   /*0x2*/,   82,     "CH1 Atten4:K38: 6dB pad 3 +output relay"),
                std::make_tuple( AWGHSB_ATTEN_USER_OUT_RLY_6DB_BYPASS/*0x4*/,   83,     "CH1 Atten4:K5:  6dB pad 3 +bypass relay"),

                std::make_tuple( AWGHSB_ATTEN_USER_OUT_RLY_3DB_IN    /*0x8*/,   84,     "CH1 Atten4:K46: 3dB pad 3 +input relay" ),
                std::make_tuple( AWGHSB_ATTEN_USER_OUT_RLY_3DB_OUT   /*0x10*/,  85,     "CH1 Atten4:K31: 3dB pad 3 +output relay"),
                std::make_tuple( AWGHSB_ATTEN_USER_OUT_RLY_3DB_BYPASS/*0x20*/,  86,     "CH1 Atten4:K39: 3dB pad 3 +bypass relay"),
            }
        },

        // CH1 FILTER RELAYS
        {
            AWGHSB_FILTER_RLY,

            std::vector<SwitchInfo> 
            {
            //                                 Bit                        EEPROM Index                 Description
                std::make_tuple( AWGHSB_FILTER_RLY_50MHZ_IN_POS   /*0x1*/,     87,     "CH1 Filter Relay:K70: 50MHz Filter  +input relay" ),
                std::make_tuple( AWGHSB_FILTER_RLY_50MHZ_OUT_POS  /*0x2*/,     88,     "CH1 Filter Relay:K71: 50MHz Filter  +output relay"),
                std::make_tuple( AWGHSB_FILTER_RLY_50MHZ_IN_NEG   /*0x4*/,     89,     "CH1 Filter Relay:K68: 50MHz Filter  -input relay" ),
                std::make_tuple( AWGHSB_FILTER_RLY_50MHZ_OUT_NEG  /*0x8*/,     90,     "CH1 Filter Relay:K69: 50MHz Filter  -output relay"),

                std::make_tuple( AWGHSB_FILTER_RLY_70MHZ_IN_POS   /*0x10*/,    91,     "CH1 Filter Relay:K72: 70MHz Filter  +input relay"),
                std::make_tuple( AWGHSB_FILTER_RLY_70MHZ_OUT_POS  /*0x20*/,    92,     "CH1 Filter Relay:K73: 70MHz Filter  +output relay"),
                std::make_tuple( AWGHSB_FILTER_RLY_70MHZ_IN_NEG   /*0x40*/,    93,     "CH1 Filter Relay:K74: 70MHz Filter  -input relay" ),
                std::make_tuple( AWGHSB_FILTER_RLY_70MHZ_OUT_NEG  /*0x80*/,    94,     "CH1 Filter Relay:K75: 70MHz Filter  -output relay"),

                std::make_tuple( AWGHSB_FILTER_RLY_100MHZ_IN_POS  /*0x100*/,   95,     "CH1 Filter Relay:K78: 100MHz Filter +input relay" ),
                std::make_tuple( AWGHSB_FILTER_RLY_100MHZ_OUT_POS /*0x200*/,   96,     "CH1 Filter Relay:K79: 100MHz Filter +output relay" ),
                std::make_tuple( AWGHSB_FILTER_RLY_100MHZ_IN_NEG  /*0x400*/,   97,     "CH1 Filter Relay:K76: 100MHz Filter -input relay" ),
                std::make_tuple( AWGHSB_FILTER_RLY_100MHZ_OUT_NEG /*0x800*/,   98,     "CH1 Filter Relay:K77: 100MHz Filter -output relay"),

                std::make_tuple( AWGHSB_FILTER_RLY_BYPASS_IN_POS  /*0x1000*/,  99,     "CH1 Filter Relay:K80: Bypass Filter +input relay" ),
                std::make_tuple( AWGHSB_FILTER_RLY_BYPASS_OUT_POS /*0x2000*/, 100,     "CH1 Filter Relay:K81: Bypass Filter +output relay"),
                std::make_tuple( AWGHSB_FILTER_RLY_BYPASS_IN_NEG  /*0x4000*/, 101,     "CH1 Filter Relay:K82: Bypass Filter -input relay"),
                std::make_tuple( AWGHSB_FILTER_RLY_BYPASS_OUT_NEG /*0x8000*/, 102,     "CH1 Filter Relay:K83: Bypass Filter -output relay"),
            }
        },

        // CH1 Compensation Select Relay (CH1_COMSELREL)
        {
            AWGHSB_COMP_SEL_RLY,

            std::vector<SwitchInfo> 
            {
            //                                 Bit                EEPROM Index              Description
                std::make_tuple( AWGHSB_COMP_RLY_DAC_POS    /*0x1*/,   103,    "CH1 COMP SEL:K56: positive compensation DAC relay" ),
                std::make_tuple( AWGHSB_COMP_RLY_GND_POS    /*0x2*/,   104,    "CH1 COMP SEL:K63: positive compensation ground relay"),
                std::make_tuple( AWGHSB_COMP_RLY_DAC_NEG    /*0x4*/,   105,    "CH1 COMP SEL:K64: negative compensation DAC relay"),
                std::make_tuple( AWGHSB_COMP_RLY_GND_NEG    /*0x8*/,   106,    "CH1 COMP SEL:K55: negative compensation ground relay" ),
                std::make_tuple( AWGHSB_COMP_RLY_50_OHM_POS /*0x10*/,  107,    "CH1 COMP SEL:K40: positive compensation 50ohm termination relay"),
                std::make_tuple( AWGHSB_COMP_RLY_50_OHM_NEG /*0x20*/,  108,    "CH1 COMP SEL:K28: negative compensation 50ohm termination relay"),
            }
        },

        // CH2 ATTEN 1 (AWGHSB_ATTEN_IN)
        {
            AWGHSB_ATTEN_1_RLY + ch2Offset,

            std::vector<SwitchInfo> 
            {
            //                                 Bit                        EEPROM Index              Description
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_6DB_POS_IN    /*0x1*/,   109,     "CH2 Atten1:K131: 6dB pad 1 +input relay" ),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_6DB_POS_OUT   /*0x2*/,   110,     "CH2 Atten1:K146: 6dB pad 1 +output relay"),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_6DB_POS_BYPASS/*0x4*/,   111,     "CH2 Atten1:K147: 6dB pad 1 +bypass relay"),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_6DB_NEG_IN    /*0x8*/,   112,     "CH2 Atten1:K134: 6dB pad 1 -input relay" ),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_6DB_NEG_OUT   /*0x10*/,  113,     "CH2 Atten1:K144: 6dB pad 1 -output relay"),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_6DB_NEG_BYPASS/*0x20*/,  114,     "CH2 Atten1:K128: 6dB pad 1 -bypass relay"),

                std::make_tuple( AWGHSB_ATTEN_IN_RLY_3DB_POS_IN    /*0x40*/,  115,     "CH2 Atten1:K140: 3dB pad 1 +input relay" ),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_3DB_POS_OUT   /*0x80*/,  116,     "CH2 Atten1:K133: 3dB pad 1 +output relay"),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_3DB_POS_BYPASS/*0x100*/, 117,     "CH2 Atten1:K132: 3dB pad 1 +bypass relay"),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_3DB_NEG_IN    /*0x200*/, 118,     "CH2 Atten1:K139: 3dB pad 1 -input relay" ),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_3DB_NEG_OUT   /*0x400*/, 119,     "CH2 Atten1:K137: 3dB pad 1 -output relay"),
                std::make_tuple( AWGHSB_ATTEN_IN_RLY_3DB_NEG_BYPASS/*0x800*/, 120,     "CH2 Atten1:K141: 3dB pad 1 -bypass relay"),
            }
        },

        // CH2 ATTEN 3 (AWGHSB_ATTEN_USER)
        {
            AWGHSB_ATTEN_3_RLY+ch2Offset,
        
            std::vector<SwitchInfo> 
            {
            //                                 Bit                        EEPROM Index              Description
                std::make_tuple( AWGHSB_ATTEN_USER_OUT_RLY_6DB_IN    /*0x1*/,  121,     "CH2 Atten3:K103: 6dB pad 3 +input relay" ),
                std::make_tuple( AWGHSB_ATTEN_USER_OUT_RLY_6DB_OUT   /*0x2*/,  122,     "CH2 Atten3:K115: 6dB pad 3 +output relay"),
                std::make_tuple( AWGHSB_ATTEN_USER_OUT_RLY_6DB_BYPASS/*0x4*/,  123,     "CH2 Atten3:K113: 6dB pad 3 +bypass relay"),

                std::make_tuple( AWGHSB_ATTEN_USER_OUT_RLY_3DB_IN    /*0x8*/,  124,     "CH2 Atten3:K112: 3dB pad 3 +input relay" ),
                std::make_tuple( AWGHSB_ATTEN_USER_OUT_RLY_3DB_OUT   /*0x10*/, 125,     "CH2 Atten3:K89:  3dB pad 3 +output relay"),
                std::make_tuple( AWGHSB_ATTEN_USER_OUT_RLY_3DB_BYPASS/*0x20*/, 126,     "CH2 Atten3:K123: 3dB pad 3 +bypass relay"),
            }
        },

        // CH2 ATTEN 4 (AWGHSB_ATTEN_SYS)
        {
            AWGHSB_ATTEN_4_RLY + ch2Offset,

            std::vector<SwitchInfo> 
            {
            //                                 Bit                        EEPROM Index              Description
                std::make_tuple( AWGHSB_ATTEN_SYS_OUT_RLY_6DB_IN    /*0x1*/,  130,     "CH2 Atten4:K127: 6dB pad 3 +input relay" ),
                std::make_tuple( AWGHSB_ATTEN_SYS_OUT_RLY_6DB_OUT   /*0x2*/,  131,     "CH2 Atten4:K84:  6dB pad 3 +output relay"),
                std::make_tuple( AWGHSB_ATTEN_SYS_OUT_RLY_6DB_BYPASS/*0x4*/,  132,     "CH2 Atten4:K111: 6dB pad 3 +bypass relay"),

                std::make_tuple( AWGHSB_ATTEN_SYS_OUT_RLY_3DB_IN    /*0x8*/,  133,     "CH2 Atten4:K122: 3dB pad 3 +input relay" ),
                std::make_tuple( AWGHSB_ATTEN_SYS_OUT_RLY_3DB_OUT   /*0x10*/, 134,     "CH2 Atten4:K99:  3dB pad 3 +output relay"),
                std::make_tuple( AWGHSB_ATTEN_SYS_OUT_RLY_3DB_BYPASS/*0x20*/, 135,     "CH2 Atten4:K194: 3dB pad 3 +bypass relay"),
            }
        },

        // CH2 FILTER RELAYS
        {
            AWGHSB_FILTER_RLY + ch2Offset,

            std::vector<SwitchInfo> 
            {
            //                                 Bit                        EEPROM Index                 Description
                std::make_tuple( AWGHSB_FILTER_RLY_50MHZ_IN_POS   /*0x1*/,    136,     "CH2 Filter Relay:K153: 50MHz Filter  +input relay" ),
                std::make_tuple( AWGHSB_FILTER_RLY_50MHZ_OUT_POS  /*0x2*/,    137,     "CH2 Filter Relay:K152: 50MHz Filter  +output relay"),
                std::make_tuple( AWGHSB_FILTER_RLY_50MHZ_IN_NEG   /*0x4*/,    138,     "CH2 Filter Relay:K155: 50MHz Filter  -input relay" ),
                std::make_tuple( AWGHSB_FILTER_RLY_50MHZ_OUT_NEG  /*0x8*/,    139,     "CH2 Filter Relay:K154: 50MHz Filter  -output relay"),

                std::make_tuple( AWGHSB_FILTER_RLY_70MHZ_IN_POS   /*0x10*/,   140,     "CH2 Filter Relay:K161: 70MHz Filter  +input relay"),
                std::make_tuple( AWGHSB_FILTER_RLY_70MHZ_OUT_POS  /*0x20*/,   141,     "CH2 Filter Relay:K160: 70MHz Filter  +output relay"),
                std::make_tuple( AWGHSB_FILTER_RLY_70MHZ_IN_NEG   /*0x40*/,   142,     "CH2 Filter Relay:K163: 70MHz Filter  -input relay" ),
                std::make_tuple( AWGHSB_FILTER_RLY_70MHZ_OUT_NEG  /*0x80*/,   143,     "CH2 Filter Relay:K162: 70MHz Filter  -output relay"),

                std::make_tuple( AWGHSB_FILTER_RLY_100MHZ_IN_POS  /*0x100*/,  144,     "CH2 Filter Relay:K159: 100MHz Filter +input relay" ),
                std::make_tuple( AWGHSB_FILTER_RLY_100MHZ_OUT_POS /*0x200*/,  145,     "CH2 Filter Relay:K158: 100MHz Filter +output relay" ),
                std::make_tuple( AWGHSB_FILTER_RLY_100MHZ_IN_NEG  /*0x400*/,  146,     "CH2 Filter Relay:K157: 100MHz Filter -input relay" ),
                std::make_tuple( AWGHSB_FILTER_RLY_100MHZ_OUT_NEG /*0x800*/,  147,     "CH2 Filter Relay:K156: 100MHz Filter -output relay"),

                std::make_tuple( AWGHSB_FILTER_RLY_BYPASS_IN_POS  /*0x1000*/, 148,     "CH2 Filter Relay:K167: Bypass Filter +input relay" ),
                std::make_tuple( AWGHSB_FILTER_RLY_BYPASS_OUT_POS /*0x2000*/, 149,     "CH2 Filter Relay:K166: Bypass Filter +output relay"),
                std::make_tuple( AWGHSB_FILTER_RLY_BYPASS_IN_NEG  /*0x4000*/, 150,     "CH2 Filter Relay:K165: Bypass Filter -input relay"),
                std::make_tuple( AWGHSB_FILTER_RLY_BYPASS_OUT_NEG /*0x8000*/, 151,     "CH2 Filter Relay:K164: Bypass Filter -output relay"),
            }
        },

        // CH2 Compensation Select Relay (CH2_COMSELREL)
        {
            AWGHSB_COMP_SEL_RLY + ch2Offset,

            std::vector<SwitchInfo> 
            {
            //                                 Bit                EEPROM Index              Description
                std::make_tuple( AWGHSB_COMP_RLY_DAC_POS    /*0x1*/,  152,    "CH2 COMP SEL:K136: positive compensation DAC relay" ),
                std::make_tuple( AWGHSB_COMP_RLY_GND_POS    /*0x2*/,  153,    "CH2 COMP SEL:K130: positive compensation ground relay"),
                std::make_tuple( AWGHSB_COMP_RLY_DAC_NEG    /*0x4*/,  154,    "CH2 COMP SEL:K142: negative compensation DAC relay"),
                std::make_tuple( AWGHSB_COMP_RLY_GND_NEG    /*0x8*/,  155,    "CH2 COMP SEL:K145: negative compensation ground relay" ),
                std::make_tuple( AWGHSB_COMP_RLY_50_OHM_POS /*0x10*/, 156,    "CH2 COMP SEL:K104: positive compensation 50ohm termination relay"),
                std::make_tuple( AWGHSB_COMP_RLY_50_OHM_NEG /*0x20*/, 157,    "CH2 COMP SEL:K117: negative compensation 50ohm termination relay"),
            }
        },
     };
    const int SWGHSB_NUM_RELAYS = 158;
    // map that keeps switch counts, loaded from EEPROM [key: slot, value: vector of SWGHSB_NUM_RELAYS size with current count for each switch, indexed with EEPROM Index shown above]
    static std::map<unsigned, vector<unsigned>> awgHsbSwitchCountMap = {};
    
    // shadow register map, key= pair[Slot, Reg Address], value= Current Register Value
    static std::map<std::pair<UINT,USHORT>, USHORT> awgHsbRelayShadowRegister = {};
    
    bool switchCountDebugEnabled = getenv("SWGHSB_DEBUG_SWITCH_COUNT");

    /**
    * @brief Computes the offset based on the slot version and Firmware version
    *
    * @param slot The slot number.
    * @param oldFW_offset The offset for old firmware.
    * @param newFW_offset The offset for new firmware.
    * @return The appropriate offset based on the slot version and type.
    */
    inline UINT calculateFwOffset(UINT slot,UINT oldFW_offset,UINT newFW_offset)    {return ((AwgHsbGetVerNum(slot) <= 2) && !AwgHsbIsSwgHsb(slot)) ? oldFW_offset : newFW_offset;}
    
    // switch count functions //////////
    void updateSwitchCount (UINT slot, USHORT reg, USHORT valueToWrite)
    {
        USHORT curRegisterVal = 0;
        std::pair<UINT, USHORT> slotAndReg = std::make_pair(slot, reg + calculateFwOffset(slot,0,AWGHSB_CPLD_NEW_FW_OFFSET));
        auto regInfo = awgHsbRelayShadowRegister.find(slotAndReg);
        if (regInfo != awgHsbRelayShadowRegister.end())
            curRegisterVal = regInfo->second;

        USHORT bitsThatChanged = curRegisterVal ^ valueToWrite;
        
        if (awgHsbSwitchCountMap.find(slot) == awgHsbSwitchCountMap.end()) 
        {
            // should never get here, as awgHsbSwitchCountMap is initialized during driver load for each slot
            awgHsbSwitchCountMap[slot] = std::vector<unsigned>(SWGHSB_NUM_RELAYS, 0);
        }
        
        if (bitsThatChanged != 0)
        {
            if (AWGHSBRegisterSwitchMap.find(reg) == AWGHSBRegisterSwitchMap.end())
                return;
        
            std::vector<std::tuple<unsigned, unsigned, std::string>> & switchesInRegister = AWGHSBRegisterSwitchMap[reg];

            for (const auto& sw : switchesInRegister)
            {
                // if register bit for this switch changed, count it
                if (get<0>(sw) & bitsThatChanged)
                {
                    // only count in one direction, when switch closing (from 0 to 1)
                    if (get<0>(sw) & valueToWrite)
                        awgHsbSwitchCountMap[slot][get<1>(sw)]++;
                    
                    if (switchCountDebugEnabled)
                    {
                        std::cout << std::endl << "[SwgHsb:Slot" << slot << ": Switch Moved! register=0x" << std::hex <<  reg 
                            << ", bit=0x" << get<0>(sw) << std::dec << ",eepromIdx=" << get<1>(sw) << "]" << std::endl;
                        std::cout << "[Value Before=0x" << std::hex << (curRegisterVal & get<0>(sw)) << ", After=0x" 
                            << (valueToWrite & get<0>(sw)) << "]" << std::endl;
                        std::cout << "[Switch: " << get<2>(sw) << "]" << std::endl;

                        if (get<0>(sw) & valueToWrite)
                            std::cout << "[New Count = " << std::dec << awgHsbSwitchCountMap[slot][get<1>(sw)] 
                                << "]" <<  std::endl;
                        else
                            std::cout << "[Count = " << std::dec << awgHsbSwitchCountMap[slot][get<1>(sw)] 
                                << "] (1 to 0 move, not counted)" <<  std::endl;
                    }
                }
            }
            // update relay count shadow register
            awgHsbRelayShadowRegister[slotAndReg] = valueToWrite;
        }

    }
    //get single count for one switch
    // unsigned getSwitchCount(UINT slot, USHORT reg, USHORT switchBit)
    // {
    //     auto it = AWGHSBRegisterSwitchMap.find(reg);
    //     if (it == AWGHSBRegisterSwitchMap.end())
    //             return 0;
                
    //     std::vector<std::tuple<unsigned, unsigned, std::string>> & switchesInRegister = it->second;

    //     if (awgHsbSwitchCountMap.find(slot) == awgHsbSwitchCountMap.end()) 
    //     {
    //         // should never get here, as awgHsbSwitchCountMap is initialized during driver load for each slot
    //         awgHsbSwitchCountMap[slot] = std::vector<unsigned>(SWGHSB_NUM_RELAYS, 0);
    //     }

    //     for (const auto& sw : switchesInRegister)
    //     {
    //         //if switch found, return its count
    //         if (get<0>(sw) == switchBit) 
    //             return awgHsbSwitchCountMap[slot][get<1>(sw)];
    //     }

    //     std::cout << "Error: Switch not found (register = " << reg << ", switchBit=" << switchBit << "). Returned 0." << std::endl;
    //     return 0;
    // }
    
    // get a vector of pairs <Switch Name/Description , current switch count> of all the switches
    // std::vector<std::pair<std::string, unsigned>> getAllSwitchCount(UINT slot)
    // {
    //     std::vector<std::pair<std::string, unsigned>> resultVector (SWGHSB_NUM_RELAYS);  
    
    //     std::map<unsigned int,  std::vector<std::tuple<unsigned, unsigned, std::string>>>::iterator switchMapIt;
        
    //     if (awgHsbSwitchCountMap.find(slot) == awgHsbSwitchCountMap.end()) 
    //     {
    //         // should never get here, as awgHsbSwitchCountMap is initialized during driver load for each slot
    //         awgHsbSwitchCountMap[slot] = std::vector<unsigned>(SWGHSB_NUM_RELAYS, 0);
    //     }
        
    //     // iterate entire map of switches
    //     for (switchMapIt = AWGHSBRegisterSwitchMap.begin() ; switchMapIt != AWGHSBRegisterSwitchMap.end(); switchMapIt++)
    //     {
    //         std::vector<std::tuple<unsigned, unsigned, std::string>> & switchesInRegister = switchMapIt->second;
            
    //         for (const auto& sw : switchesInRegister)
    //         {
    //             resultVector[get<1>(sw)] = std::make_pair(get<2>(sw), awgHsbSwitchCountMap[slot][get<1>(sw)]);
    //         }
    //     }

    //     return resultVector;
    // }
    
    // helper functions to EEPROM access
    Core::Instrument* getInstrumentObj(unsigned slot)
    {
        return Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    }
    
    void logInstrumentNotFound(unsigned slot)
    {
        std::stringstream detail;
        detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
        COSMOS_THROW(LTXC::Cosmos::RuntimeError, "Core::Instrument object not found", detail.str());
    }
    
    void writeSwitchCountToEeprom(unsigned slot, Core::Instrument* myInstr, std::vector<unsigned>& valuesToWrite)
    {
         Core::HWContext hwc;
         Cosmos::ArrayOfOctet buf(reinterpret_cast<unsigned char*>(valuesToWrite.data()), valuesToWrite.size() * sizeof(unsigned), false);
         Core::Eeprom& switchCountEep = myInstr->getEeprom("relayCount");
    
         try 
         {
             switchCountEep.writeArr(hwc, 0, buf);
         }
         catch (Cosmos::BaseException& err)
         {
             hwc.getCOut()
                 << "IdEeprom write error: " << err.getErrorData().getDetail()
                 << ", " << myInstr->getEeprom("relayCount") << std::endl;
         }
         Cosmos::BaseException::clearException();
    }
    
    bool readSwitchCountFromEeprom(Core::Instrument *myInstr, Cosmos::ArrayOfOctet &buf)
    {
        Core::HWContext hwc;
        bool badAccess = false;
        try 
        {
            Core::Eeprom &switchCountEep(myInstr->getEeprom("relayCount"));
            switchCountEep.readArr(hwc, 0, buf);
        }
        catch (Cosmos::BaseException &err) 
        {
            hwc.getCOut()
                << "**IdEeprom read error: " << err.getErrorData().getDetail()
                << ", " << myInstr->getEeprom("relayCount") << std::endl;
            badAccess = true;
        }
        return !badAccess;
    }

    ////////////////////////////////////////////////////////////////////////////////////////

    class AwgClockState {
        bool _dirty;
        AWGHSB_CLKSEL _clkSel;
        double _freq;
    public:
        AwgClockState(): _dirty(true), _clkSel(AWGHSB_CLKSEL_DDS), _freq(0) { 
        }
        AwgClockState(AWGHSB_CLKSEL csel, double frq):
            _dirty(true), _clkSel(csel), _freq(frq) { 
        }
        ~AwgClockState() {
        }

        bool needsUpdate(const AwgClockState &rhs) const {
            return _dirty || (_clkSel != rhs._clkSel) || (_freq != rhs._freq);
        }
        bool isDirty() const { return _dirty; }
        AWGHSB_CLKSEL clockSelect() const { return _clkSel; }
        double          frequency() const { return _freq; }

        void setDirty() { _dirty = true; }
        void set(const AwgClockState &rhs) {
            if (&rhs != this) {
                _clkSel = rhs._clkSel;
                _freq   = rhs._freq;
                if (isRedDragonSystem()) // Only optimize clock setup on RedDragon systems == upgrade $s.
                    _dirty  = false; 
            }
        }

        AwgClockState(const AwgClockState&) = delete;
        AwgClockState &operator=(const AwgClockState&) = delete;
    };

    class AwgLoState {
        bool _dirty;
        int  _pin; // If pin changes, then data needs re-written
        unsigned64 _tuneWord;
    public:
        AwgLoState(): _dirty(true), _pin(0), _tuneWord(0) { 
        }
        AwgLoState(int pin, unsigned64 tune):
            _dirty(true), _pin(pin), _tuneWord(tune) { 
        }
        ~AwgLoState() {
        }

        bool needsUpdate(const AwgLoState &rhs) const {
            return _dirty || (_pin != rhs._pin) || (_tuneWord != rhs._tuneWord);
        }
        bool isDirty() const { return _dirty; }
        void setDirty() { _dirty = true; }
        void set(const AwgLoState &rhs) {
            if (&rhs != this) {
                _pin      = rhs._pin;
                _tuneWord = rhs._tuneWord;
                if (isRedDragonSystem()) // Only optimize clock setup on RedDragon systems == upgrade $s.
                    _dirty  = false; 
            }
        }

        AwgLoState(const AwgLoState&) = delete;
        AwgLoState &operator=(const AwgLoState&) = delete;
    };

    enum DataMode { Raw16, IQ16, Raw32, IQ32 };
    class AwgRegBus : public Core::RegisterBus {
        AwgClockState _clkState;
        AwgLoState    _loState;
        Core::RegisterBus &getBaseWrap() const { return _baseBus.wrappedBus(); }
    public:
        static AwgRegBus &get(int slot); // Manager for AwgWriter.

        class DmaContext {
            AwgRegBus &_parent;
            DataMode _dataMode;
            unsigned _numPoints;
            bool     _incAddr; // If false, data 0 is copied to all locations.
        public:
            DmaContext(AwgRegBus &p, DataMode dm=Raw16, unsigned np=0, bool inc=true):
                _parent(p), _dataMode(dm), _numPoints(np), _incAddr(inc) {
                _parent._currWrDma = this;
            }
            ~DmaContext() { // Transaction done, restore to default mode.
                _parent._currWrDma = 0;
            }
            DataMode  dataMode() const { return _dataMode; }
            unsigned numPoints() const { return _numPoints; }
            bool       incAddr() const { return _incAddr; }

            DmaContext           (const DmaContext&) = delete; // No copies
            DmaContext &operator=(const DmaContext&) = delete; // No assignment
        };

        Core::RegisterBus  &getRawBus()  const { return _rawBus; }
        Core::RegisterBus &getBaseBus()  const { return _baseBus; } // This has simTrace support
        AwgClockState &clockState() { return _clkState; }
        AwgLoState    &loState()    { return _loState; }

        // go to baseWrapBus for all info related support.  We are a traced registerBus already. Do not double trace.
        virtual const Core::ResourceId  &getRsrcId() const { return getBaseWrap().getRsrcId(); }
        virtual const Cosmos::BitMask &getBaseMask() const { return getBaseWrap().getBaseMask(); }
        virtual int                    getBaseRsrc() const  { return getBaseWrap().getBaseRsrc(); }
        virtual bool statusItemExists(const std::string &name)  const { return getBaseWrap().statusItemExists(name); }
        virtual Core::HwStatus::ItemPtr getStatusItem(const std::string &name) { return getBaseWrap().getStatusItem(name); }
        virtual void getStatusItems(Cosmos::ArrayOfString &arr) const { getBaseWrap().getStatusItems(arr); }
        virtual const XDB::RegisterTable &getRegisterTable() { return getBaseWrap().getRegisterTable(); }
        virtual void setResource(const Core::Resource &rsrc, Core::Register &reg) { getBaseWrap().setResource(rsrc, reg); }

        // Basic read/write/tag/dmaRead go to baseBus.
        virtual void write(unsigned int hwaddr, unsigned int data) { getBaseWrap().write(hwaddr, data); }
        virtual unsigned int read(unsigned int hwaddr)    { return getBaseWrap().read(hwaddr); }
        virtual Core::HwStatus::TagPtr getTag(unsigned int usDly)  { return getBaseWrap().getTag(usDly); }
        virtual void dmaRead (unsigned int hwaddr, Cosmos::ArrayOfInt &arr) { getBaseWrap().dmaRead(hwaddr, arr); }

        virtual std::string getName(bool fullPath = true) const;
        // For name, embelish if we are in a DmaWrite context with data type.
        virtual std::string determineRegisterName(unsigned int hwaddr);
        virtual void dmaWrite  (unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);

        AwgRegBus(const AwgRegBus&) = delete; // No copies
        AwgRegBus &operator=(const AwgRegBus&) = delete; // No assignment.

    private:
        Core::RegisterBus &_baseBus;
        Core::RegisterBus &_rawBus;
        const unsigned     _addOffs;
        const int          _shift;
        const int          _slot;
        DmaContext        *_currWrDma;

        AwgRegBus(Core::RegisterBus &bbus, Core::RegisterBus &rbus, unsigned offs, unsigned sft, int slt): 
            _baseBus(bbus), _rawBus(rbus), _addOffs(offs), _shift(sft), _slot(slt), _currWrDma(0) {
        }
        ~AwgRegBus() {
        }

        unsigned mapToRawAddr(unsigned regAddr) {
            regAddr += _addOffs;
            return regAddr << _shift; // Shift into position
        }

        //---------------------------------------------------------------
        //---------------------------------------------------------------
        class Manager {
            Cosmos::Mutex _mu;
            std::map <int, AwgRegBus*> _busTbl;
            bool _isDmdx;
        public:
            Manager(): _isDmdx(Core::TesterBusIf().getSystemConfiguratorName() == "PHX") {}
            ~Manager() {}

            AwgRegBus &getWriter(int slot) {
                Cosmos::Mutex::Lock lock(_mu);
                auto itr(_busTbl.find(slot));
                if (itr != _busTbl.end()) 
                    return *itr->second;

                AwgRegBus *writer(0);
                Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
                Core::Instrument *inst(iTbl.getInstrument(slot));
                Core::RegisterBus *bigBus(!inst?0:inst->getBus().findRegisterBus("BigBus"));
                if (bigBus) {
                    Core::RegisterBus *rawBus(bigBus); // Default to instr BigBus for looping write command.
                    int offs(0), shft(0);
                    if (!_isDmdx) { // PAX, slot0 provides rawBus access.
                        Core::Instrument *inst0(iTbl.getInstrument(0));
                        Core::RegisterBus *sysBus(!inst0?0:inst0->getBus().findRegisterBus("RawBig"));
                        if (sysBus) {
                            rawBus = sysBus;   // Use rawBus so we only convert address once.
                            offs = 512 * slot; // Each Xseries instr has 512 registers.
                            shft = 1;          // Xseries registers are 16bits.
                        }
                    }
                    else { // DMDx AwgHsb is supported with CPIx
                        Core::RegisterBus *seg1(inst->getBus().findRegisterBus("Seg1"));
                        if (seg1) {
                            rawBus = seg1;  // Use segBus so we only convert address once.
                            offs   = 0x400; // BigBus mapping starts 0x1000 = 0x400<<2.
                            shft   = 2;     // Registers converted to 32bit boundary.
                        }
                    }
                    writer = new AwgRegBus(*bigBus, *rawBus, offs, shft, slot);
                    writer->registerToBusManager(); // Setup for possible tracing.
                }
                else {
                    std::cout<<"***Error No AwgHsb found on slot "<<slot<<std::endl;
                    writer = new AwgRegBus(Core::RegisterBus::getNullBus(), Core::RegisterBus::getNullBus(), 0,0, slot);
                }
                _busTbl[slot] = writer;
                return *writer;
            }
        };
        //---------------------------------------------------------------
    };
}

AwgRegBus &AwgRegBus::get(int slot) 
{
    static Manager *mgr(new Manager); // Compiler assures one time thread safe instanitiation.
    return mgr->getWriter(slot);
}

std::string AwgRegBus::getName(bool fullPath) const
{
    return getBaseWrap().getName(fullPath) + ":DmaWr";
}

std::string AwgRegBus::determineRegisterName(unsigned int hwaddr)
{
    std::string name(getBaseWrap().determineRegisterName(hwaddr)); 
    if (_currWrDma) {
        int dpts(1);
        switch (_currWrDma->dataMode()) {
        case IQ32:  name += ":IQ32"; dpts=2; break;
        case Raw32: name += ":Raw32"; break;
        case IQ16:  name += ":IQ16"; dpts=2; break;
        default:    name += ":Raw16"; break;
        }
        if (!_currWrDma->incAddr()) name += "-Fill";
        name += ":"+std::to_string(_currWrDma->numPoints()/dpts);
    }
    return name;
}

void AwgRegBus::dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
    if (!_currWrDma) {
        getBaseWrap().dmaWrite(hwaddr, arr); // No DmaContext, go to baseBus impl.
        return;
    }
    Core::RegisterBus &rawBus(getRawBus().wrappedBus());
    if (!_currWrDma->incAddr()) { // RepeatData.
        int repData = arr[0];
        switch (_currWrDma->dataMode()) {
        case IQ32: {
            unsigned qlAddr = mapToRawAddr(hwaddr + (AWGHSB_MEM_DATA_QL - AWGHSB_MEM_DATA_IH));
            unsigned qhAddr = mapToRawAddr(hwaddr + (AWGHSB_MEM_DATA_QH - AWGHSB_MEM_DATA_IH));
            unsigned ilAddr = mapToRawAddr(hwaddr + (AWGHSB_MEM_DATA_IL - AWGHSB_MEM_DATA_IH));
            unsigned ihAddr = mapToRawAddr(hwaddr);
            unsigned lData = ((repData << 14) & 0xffff);
            unsigned hData = ((repData >> 16) & 0xffff);
            for(int x(_currWrDma->numPoints()/2); --x >= 0; ) {
                rawBus.write(qlAddr, lData);
                rawBus.write(qhAddr, hData);
                rawBus.write(ilAddr, lData);
                rawBus.write(ihAddr, hData); // must be last, Hydrant incs on ihAddress write.
            }
            break;
        }
        case Raw32: {
            unsigned ilAddr = mapToRawAddr(hwaddr + (AWGHSB_MEM_DATA_IL - AWGHSB_MEM_DATA_IH));
            unsigned ihAddr = mapToRawAddr(hwaddr);
            unsigned lData = ((repData << 14) & 0xffff);
            unsigned hData = ((repData >> 16) & 0xffff);
            for(int x(_currWrDma->numPoints()); --x >= 0; ) {
                rawBus.write(ilAddr, lData);
                rawBus.write(ihAddr, hData); // must be last, Hydrant incs on ihAddress write.
            }
            break;
        }
        case IQ16: {
            unsigned qhAddr = mapToRawAddr(hwaddr + (AWGHSB_MEM_DATA_QH - AWGHSB_MEM_DATA_IH));
            unsigned ihAddr = mapToRawAddr(hwaddr);
            for(int x(_currWrDma->numPoints()/2); --x >= 0; ) {
                rawBus.write(qhAddr, repData);
                rawBus.write(ihAddr, repData); // must be last, Hydrant incs on ihAddress write.
            }
            break;
        }
        case Raw16: 
        default: {
            unsigned rawAddr = mapToRawAddr(hwaddr);
            for(int x(_currWrDma->numPoints()); --x >= 0; ) 
                rawBus.write(rawAddr, repData);
            break;
        }
        }// End of switch for repeatData.
        return;
    }
        
    switch (_currWrDma->dataMode()) {
    case IQ32: {
        unsigned qlAddr = mapToRawAddr(hwaddr + (AWGHSB_MEM_DATA_QL - AWGHSB_MEM_DATA_IH));
        unsigned qhAddr = mapToRawAddr(hwaddr + (AWGHSB_MEM_DATA_QH - AWGHSB_MEM_DATA_IH));
        unsigned ilAddr = mapToRawAddr(hwaddr + (AWGHSB_MEM_DATA_IL - AWGHSB_MEM_DATA_IH));
        unsigned ihAddr = mapToRawAddr(hwaddr);
        const int *dptr(arr.getBuffer());
        for(int x(_currWrDma->numPoints()/2); --x >= 0; dptr+=2) {
            unsigned rData = dptr[1];
            rawBus.write(qlAddr, (rData << 14) & 0xffff);
            rawBus.write(qhAddr, (rData >> 16) & 0xffff);
            rData = dptr[0];
            rawBus.write(ilAddr, (rData << 14) & 0xffff);
            rawBus.write(ihAddr, (rData >> 16) & 0xffff); // IH must be last. this auto-inc's FPGA memory pointer.
        }
        break;
    }
    case Raw32: {
        unsigned ilAddr = mapToRawAddr(hwaddr + (AWGHSB_MEM_DATA_IL - AWGHSB_MEM_DATA_IH));
        unsigned ihAddr = mapToRawAddr(hwaddr);
        const int *dptr(arr.getBuffer());
        for(int x(_currWrDma->numPoints()); --x >= 0; dptr++) {
            unsigned rData = *dptr;
            rawBus.write(ilAddr, (rData << 14) & 0xffff);
            rawBus.write(ihAddr, (rData >> 16) & 0xffff); // IH must be last. this auto-inc's FPGA memory pointer.
        }
        break;
    }
    case IQ16: {
        unsigned qhAddr = mapToRawAddr(hwaddr + (AWGHSB_MEM_DATA_QH - AWGHSB_MEM_DATA_IH));
        unsigned ihAddr = mapToRawAddr(hwaddr);
        const unsigned short *dptr((const unsigned short*)arr.getBuffer());
        for(int x(_currWrDma->numPoints()/2); --x >= 0; dptr+=2) {
            rawBus.write(qhAddr, dptr[1]);
            rawBus.write(ihAddr, dptr[0]); // IH must be last. this auto-inc's FPGA memory pointer.
        }
        break;
    }
    case Raw16: 
    default: {
        const unsigned short *dptr((const unsigned short*)arr.getBuffer());
        unsigned rawAddr = mapToRawAddr(hwaddr);
        for(int x(_currWrDma->numPoints()); --x >= 0; dptr++) {
            rawBus.write(rawAddr, *dptr);
        }
        break;
    }
    }// End of switch
}

//-----------------------------------------------------------------------------
// ERROR HANDLING CALLS
//-----------------------------------------------------------------------------

static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_AWGHSB);
#else
    StiTraceForEnvision ( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
#endif
}

//-----------------------------------------------------------------------------
// AwgHsbDriverError
//-----------------------------------------------------------------------------

STISTATUS AwgHsbDriverError (const char *function_name, const char *format, ...)
{
    // local variables
    va_list args;
    char    str[256];
    char    msg[512];

    // prepare string
    va_start(args, format);
    vsprintf(str, format, args);
    va_end(args);
    sprintf(msg, "%s [ %s() ]", str, function_name);

    // show message
#ifdef WIN32
    TraceIDriver(msg, TH_SLOT_AWGHSB);
#else
    StiTraceForEnvision (msg, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR);
#endif

    return STISTATUS_ERROR;
}

namespace{
void FuncErrorMessage (const char *funcName)
{
    char message[512];
    sprintf ( message, LoadIDriverString (IDS_DSPDRIVER_TRACE6), funcName);
    TraceDriver (message);
}

//The Idea here is to close all the Abus and Cbus relays on the X_adapter board
// when the system is PHX. Only open the relays on BoardInit which is called at
// initialization time and at powerdown(and at unload)
void OpenAllPhxAdaptorRly (UINT slot)
{
 // Open all Cal bus / analog bus relays
  PhxXAdapterUtils::controlXAdapterCalRelays( slot, false);
  PhxXAdapterUtils::controlXAdapterAbusRelays( slot,
                                               false,
                                               false,
                                               false,
                                               false);
}

void CloseALLPhxAdaptorRly (UINT slot)
{
 // Close all Abus and Calbus relays
  PhxXAdapterUtils::controlXAdapterCalRelays( slot, true);
  PhxXAdapterUtils::controlXAdapterAbusRelays( slot,
                                               true,
                                               true,
                                               true,
                                               true);
}

///////////////////////////////////////
// local functions
///////////////////////////////////////

// timeOut and waitInterval is in microseconds.  
// Use this function if timeOut is as least 25uS
BOOL AwgHsbWaitUntilTimeOut(UINT slot, ULONG regAdr, unsigned short bit, unsigned short busy,  
                                   float timeOut = 0.0, float waitInterval = 0.0)
{
    double   startTime;
    double   endTime;
    double   timeLapsed;
    STEPREG  regVal;
    int      done;

    startTime  = GetSystemTimeInSeconds();
    timeLapsed = 0;
    done       = 0;
    while(!done && (timeLapsed < timeOut))
    {
        ReadRegister(slot, regAdr, &regVal );
        if((regVal & (1 << bit)) == (busy << bit)) 
        {
            WaitWithSlotWrite((UINT)(waitInterval * 1.0e6), slot);
            endTime    = GetSystemTimeInSeconds();
            timeLapsed = endTime - startTime;
        }
        else
            done = 1;
    }
    if(!done)
        return TRUE;
    return FALSE;

}
}
StiAwgHsbBoard* AwgHsbGetTestHeadBoard (UINT slot)
{
    return (StiAwgHsbBoard*) GetTestHeadBoard (slot, TH_SLOT_AWGHSB);
}

StiAwgHsbShadow* AwgHsbGetShadow(UINT slot)
{
    StiAwgHsbBoard      *testHeadBoard = NULL;
    StiAwgHsbShadow     *shadow = NULL;

    testHeadBoard = AwgHsbGetTestHeadBoard ( slot );
    if (testHeadBoard != NULL)
        shadow = testHeadBoard->GetShadowPtr();

    return shadow;
}

// Template (Generic) function to test value in requested range for any type
template <class T>
BOOL AwgHsbValueInRange(T value, T min, T max, const char *funcName, STR_IDX index)
{
    if (value >= min && value <= max)
        return TRUE;
    else
    {
        AwgHsbDriverError(funcName,ERROR_STR[index],value,min,max);
        return FALSE;
    }
}
namespace{
BOOL ValidAwgHsbSlot (UINT slot)
{
    char *message;
    if (AwgHsbGetTestHeadBoard(slot))
    {
        return true;
    }
    else
    {
        message = new char[128];
        sprintf (message, LoadIDriverString (IDS_DRIVER_TRACE21), slot, "AWGHSB");
        TraceDriver (message);
        delete [] message;
        return false;
    }
}

// Function to return board pointer with confirmed presence indication	
BOOL ValidSlot(UINT slot, const char *funcName, StiAwgHsbBoard **board)
{
    *board = AwgHsbGetTestHeadBoard (slot);
    if (*board)
        return TRUE;
    else
    {
        AwgHsbDriverError(funcName,LoadIDriverString(IDS_DRIVER_TRACE21),slot,"AwgHsb");
        return FALSE;
    }

}

BOOL ValidSlot (UINT slot, const char *funcName)
{
    if (AwgHsbGetTestHeadBoard (slot))
        return TRUE;
    else
    {
        AwgHsbDriverError(funcName,LoadIDriverString(IDS_DRIVER_TRACE21),slot,"AwgHsb");
        return FALSE;
    }
}

BOOL ValidSourceArrays(void *src1, void *src2, const char *funcName)
{
    // if either source is valid return true
    if (src1 != NULL || src2 != NULL)
    {
        return TRUE;
    }
    else
    {	
        AwgHsbDriverError(funcName,"Source Arrays Use Invalid Addresses");
        return FALSE;
    }
}

BOOL ValidAddressParameters (ULONG address, ULONG size, const char *funcName)
{

    if ((address+size) <= AWGHSB_MEM_SIZE)
        return TRUE;
    else
    {	
        AwgHsbDriverError(funcName,"Invalid Start Address, Length Combination %u, %u",address, size);
        return FALSE;
    }
}

const char* GetPartNum (UINT slot)
{
    const char *partNum  = NULL;
    StiTestHeadBoard* testHeadBoard = GetTestHeadBoard(slot);
    if (testHeadBoard)
       partNum = testHeadBoard->GetEEProm().GetPartNumber();
    return partNum;
}
}
int AwgHsbGetVerNum (UINT slot)
{
    int verNum  = 0;
    StiTestHeadBoard* testHeadBoard = GetTestHeadBoard(slot);
    if (testHeadBoard)
       verNum = atoi(testHeadBoard->GetEEProm().GetBoardVersion());

    if(!OemTesterPresent ())
    {
        // defaults to latest firmware
        verNum = 3;
    }

    return verNum;
}

BOOL AwgHsbIsSwgHsb(UINT slot)
{
    const char *partNum = GetPartNum(slot);
    return strcmp(partNum,"974-1157") == 0;
}
BOOL AwgHsbUseOldDacCodes(UINT slot)
{
	if ( AwgHsbIsSwgHsb( slot ) )
	{
        // SPR 177130: Current implementation of SWGHSB does not populate the testHeadBoard or eeprom structures correctly.
        // Driver is set to using the new version 2 algorithm for SWG Cal.
        // The env variable allows runnning the old cal version if needed
        bool forceOldSWGCal = getenv("SWGHSB_FORCE_VER1_DAC_CODES");
        if(forceOldSWGCal)
        {
            return TRUE;
        } else {        
            return FALSE;
        }
        //		if ( AwgHsbGetVerNum( slot ) < 2 )		//	SwgHSB board < -02
//			return TRUE;
	}
	else if ( AwgHsbGetVerNum( slot ) < 6 )		//	AwgHSB board < -06
			return TRUE;

	return FALSE;
}
AwgHsbHardwareStatus* AwgHsbGetHs (UINT slot)
{
    AwgHsbHardwareStatus		*hs = NULL;
    StiAwgHsbBoard			*board = NULL;

    if (ValidSlot (slot, "AwgHsbGetHs", &board))
        hs = board->GetHs();

    return hs;
}
namespace{

inline UINT GETREG(UINT slot,UINT reg1,UINT reg2)                    {return ((AwgHsbGetVerNum(slot) <= 2) && !AwgHsbIsSwgHsb(slot)) ? reg1  : reg2;}
void ClearAndSetBits(UINT slot, UINT reg, UINT clearBits, UINT setBits)
{
    USHORT regVal = GetShadowedRegister(slot,reg);
    regVal &= ~clearBits;
	regVal |= setBits;
    WriteRegister(slot, reg, regVal);
}
BOOL AwgHsbWriteCpldRegister(UINT slot, UINT offset, STEPREG data)
{
    updateSwitchCount (slot, offset, data);
    
    return WriteRegister(slot,offset + calculateFwOffset(slot,0,AWGHSB_CPLD_NEW_FW_OFFSET), data);

}
BOOL AwgHsbReadCpldRegister(UINT slot, UINT offset, STEPREG *data)
{
    return ReadRegister(slot,offset + calculateFwOffset(slot,0,AWGHSB_CPLD_NEW_FW_OFFSET), data);

}
}
//-----------------------------------------------------------------------------
// AwgHsb primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

typedef struct 
{
    STEPREG addr;
    STEPREG regWord[5];
} AWGHSB_DDS_CTL_WORDS;

const double    DDS_STEP = 65536.0 * 16; // 2^20 


#define DDS_REG1_INIT_WORD1 0x4010
#define DDS_REG1_INIT_WORD2 0x0000
#define DDS_REG1_INIT_WORD3 0x0000
#define DDS_REG1_INIT_WORD4 0x0000

#define	DDS_REG2_INIT_WORD1 0xFF07
#define DDS_REG2_INIT_WORD2 0x0079
#define DDS_REG2_INIT_WORD3 0x0000
#define DDS_REG2_INIT_WORD4 0x0000

#define DDS_DIV_TUNE_WORD1  0x0000
#define DDS_DIV_TUNE_WORD2  0x6800
#define DDS_DIV_TUNE_WORD3  0x0989
#define DDS_DIV_TUNE_WORD4  0x0000
#define DDS_CTRL_DATA  0x08   // DDS Gate + PS reg0

AWGHSB_DDS_CTL_WORDS DDS_CMDS[3]; 


static STISTATUS AwgHsbDdsConfig(UINT slot)
{
    UINT            index;
    DDS_CMDS[0].addr = 0x0;
    DDS_CMDS[0].regWord[0] = DDS_REG1_INIT_WORD1;
    DDS_CMDS[0].regWord[1] = DDS_REG1_INIT_WORD2;
    DDS_CMDS[0].regWord[2] = DDS_REG1_INIT_WORD3;
    DDS_CMDS[0].regWord[3] = DDS_REG1_INIT_WORD4;
    DDS_CMDS[1].addr = 0x1;
    DDS_CMDS[1].regWord[0] = DDS_REG2_INIT_WORD1;
    DDS_CMDS[1].regWord[1] = DDS_REG2_INIT_WORD2;
    DDS_CMDS[1].regWord[2] = DDS_REG2_INIT_WORD3;
    DDS_CMDS[1].regWord[3] = DDS_REG2_INIT_WORD4;
    DDS_CMDS[2].addr = 0x6;
    DDS_CMDS[2].regWord[0] = DDS_DIV_TUNE_WORD1;
    DDS_CMDS[2].regWord[1] = DDS_DIV_TUNE_WORD2;
    DDS_CMDS[2].regWord[2] = DDS_DIV_TUNE_WORD3;
    DDS_CMDS[2].regWord[3] = DDS_DIV_TUNE_WORD4;

    WriteRegister(slot,AWGHSB_DIV_DDS_IORST+ calculateFwOffset(slot,0,AWGHSB_DIV_DDS_NEW_FW_OFFSET),0x0); //Reset
    WriteRegister(slot,AWGHSB_DIV_DDS_CTRL+ calculateFwOffset(slot,0,AWGHSB_DIV_DDS_NEW_FW_OFFSET),DDS_CTRL_DATA); 
    // write out all 2 configuration commands & tuning word for DIV_DDS

    for (index=0;index<3;index++)
    {
        WriteRegister(slot,AWGHSB_DIV_DDS_DATA1+ calculateFwOffset(slot,0,AWGHSB_DIV_DDS_NEW_FW_OFFSET),DDS_CMDS[index].regWord[0]);
        WriteRegister(slot,AWGHSB_DIV_DDS_DATA2+ calculateFwOffset(slot,0,AWGHSB_DIV_DDS_NEW_FW_OFFSET),DDS_CMDS[index].regWord[1]);
        WriteRegister(slot,AWGHSB_DIV_DDS_DATA3+ calculateFwOffset(slot,0,AWGHSB_DIV_DDS_NEW_FW_OFFSET),DDS_CMDS[index].regWord[2]);
        WriteRegister(slot,AWGHSB_DIV_DDS_DATA4+ calculateFwOffset(slot,0,AWGHSB_DIV_DDS_NEW_FW_OFFSET),DDS_CMDS[index].regWord[3]);
        WriteRegister(slot,AWGHSB_DIV_DDS_INST + calculateFwOffset(slot,0,AWGHSB_DIV_DDS_NEW_FW_OFFSET) ,DDS_CMDS[index].addr);
        if(AwgHsbWaitUntilTimeOut(slot,AWGHSB_DIV_DDS_STS, BIT_0, 
                                  BUSY_1, 10.0e-3f, 25.0e-6f))
            return STISTATUS_ERROR;
        WriteRegister(slot,AWGHSB_DIV_DDS_IOUPD + calculateFwOffset(slot,0,AWGHSB_DIV_DDS_NEW_FW_OFFSET) ,0x0);
    } 

    WriteRegister(slot,AWGHSB_FR_DDS_IORST+ calculateFwOffset(slot,0,AWGHSB_FR_DDS_NEW_FW_OFFSET),0x0); //Reset
    WriteRegister(slot,AWGHSB_FR_DDS_CTRL+ calculateFwOffset(slot,0,AWGHSB_FR_DDS_NEW_FW_OFFSET),DDS_CTRL_DATA); 
    // write out all 2 configuration commands for FR_DDS
    for (index=0;index<2;index++)
    {
        WriteRegister(slot,AWGHSB_FR_DDS_DATA1+ calculateFwOffset(slot,0,AWGHSB_FR_DDS_NEW_FW_OFFSET),DDS_CMDS[index].regWord[0]);
        WriteRegister(slot,AWGHSB_FR_DDS_DATA2+ calculateFwOffset(slot,0,AWGHSB_FR_DDS_NEW_FW_OFFSET),DDS_CMDS[index].regWord[1]);
        WriteRegister(slot,AWGHSB_FR_DDS_DATA3+ calculateFwOffset(slot,0,AWGHSB_FR_DDS_NEW_FW_OFFSET),DDS_CMDS[index].regWord[2]);
        WriteRegister(slot,AWGHSB_FR_DDS_DATA4+ calculateFwOffset(slot,0,AWGHSB_FR_DDS_NEW_FW_OFFSET),DDS_CMDS[index].regWord[3]);
        WriteRegister(slot,AWGHSB_FR_DDS_INST + calculateFwOffset(slot,0,AWGHSB_FR_DDS_NEW_FW_OFFSET) ,DDS_CMDS[index].addr);
        if(AwgHsbWaitUntilTimeOut(slot,AWGHSB_FR_DDS_STS, BIT_0, 
                                  BUSY_1, 10.0e-3f, 25.0e-6f))
            return STISTATUS_ERROR;
        WriteRegister(slot,AWGHSB_FR_DDS_IOUPD + calculateFwOffset(slot,0,AWGHSB_FR_DDS_NEW_FW_OFFSET) ,0x0);  

    }
    AwgRegBus::get(slot).clockState().setDirty(); // Assure DDS is refreshed.
    AwgRegBus::get(slot).loState().setDirty();
   return STISTATUS_OK;
}

static STISTATUS AwgHsbQkCalOldFw(UINT slot, UINT pin)
{
    const UINT   MIN_DELAY_TAPS  =  16;
    const UINT   MAX_DELAY_TAPS  =  64;

    int          prevStartingTap = -1;
    USHORT       prevTapsLen     =  0;
    int          curStartingTap  = -1;
    USHORT       curTapsLen      =  0;
        
    STEPREG      readDataMem;
    STEPREG      delay;
    STISTATUS    status = STISTATUS_ERROR;

    if(pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbQkCalOldFw(slot, AWGHSB_CHAN_1);
        if(status == STISTATUS_OK)
            status = AwgHsbQkCalOldFw(slot, AWGHSB_CHAN_2);
        return status;
    }

    if (ValidAwgHsbSlot(slot))
    {
    
        STEPREG i;
        STEPREG echoClock[MAX_DELAY_TAPS];
    
        for (i = 0; i < MAX_DELAY_TAPS ; i++)
        {
            WriteRegister(slot, (AWGHSB_MEM_DELAY + MEM_ADR_OFFSET(pin)), i);

            if(AwgHsbWaitUntilTimeOut(slot,AWGHSB_MEM_STATUS + MEM_ADR_OFFSET(pin), BIT_1, 
                                      BUSY_0, 10.0e-3f, 25.0e-6f))
            {
                char message[512];
                sprintf ( message,"Memory QK Cal failed");
                TraceDriver (message);
                return STISTATUS_ERROR;
            }
            
            ReadRegister(slot, (AWGHSB_MEM_ECHO + MEM_ADR_OFFSET(pin)), &readDataMem);
            echoClock[i] = readDataMem & 0x3; // 2bits
        }

        for(i = 0; i < MAX_DELAY_TAPS; i++)
        {
            if(echoClock[i] == 0x3)
            {
                curTapsLen++;
                if(curStartingTap == -1)
                    curStartingTap = i;
                if(((i == MAX_DELAY_TAPS - 1) && (echoClock[i] == 3)) ||
                   ((i+1  < MAX_DELAY_TAPS) && (echoClock[i + 1] != 3)))
                {
                    if(curTapsLen >  prevTapsLen)
                    {
                        prevStartingTap = curStartingTap;
                        prevTapsLen = curTapsLen;
                    }
                    curStartingTap = -1;
                    curTapsLen     = 0;
                }                
            }
        }

       delay = prevStartingTap + prevTapsLen/2;

       if(prevTapsLen < MIN_DELAY_TAPS)
        {
            char message[512];
            sprintf ( message,"Memory Clock Timing Error - AwgHsb Driver Slot %d Chan %d (delay %d)", slot, pin, delay);
            TraceDriver (message);
            return STISTATUS_ERROR;
        }

        WriteRegister(slot,AWGHSB_MEM_DELAY + MEM_ADR_OFFSET(pin), delay);

        if(AwgHsbWaitUntilTimeOut(slot,AWGHSB_MEM_STATUS + MEM_ADR_OFFSET(pin), BIT_1, 
                                      BUSY_0, 10.0e-3f, 25.0e-6f))
        {
            char message[512];
            sprintf ( message,"Memory QK Cal failed");
            TraceDriver (message);
            return STISTATUS_ERROR;
        }
    }
    return STISTATUS_OK;  
}
static STISTATUS AwgHsbQkCalNewFw(UINT slot, UINT pin)
{

    const UINT   MIN_DELAY_TAPS     =  16;
    const UINT   MAX_DELAY_TAPS     =  64;

    int          prevStartingTap    = -1;
    USHORT       prevTapsLen        =  0;
    int          curStartingTap     = -1;
    USHORT       curTapsLen         =  0;

    STEPREG      regVal;
    //STEPREG      clkVal;
    STEPREG      delay;
    BOOL         wrapAround = FALSE;
    STISTATUS    status;

    if(pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbQkCalNewFw(slot, AWGHSB_CHAN_1);
        if(status == STISTATUS_OK)
            status = AwgHsbQkCalNewFw(slot, AWGHSB_CHAN_2);
        return status;
    }

    if (ValidAwgHsbSlot(slot))
    {

        USHORT qk[MAX_DELAY_TAPS];
        memset(qk, 0, sizeof(qk));
        //Set up to read QK values
        //ReadRegister(slot, AWGHSB_DCM_CLKENA, &clkVal);
        //clkVal &= ~AWGHSB_DSP_CLK_ENA; //Disable DSP clock
        //WriteRegister(slot, AWGHSB_DCM_CLKENA, clkVal);
        regVal = (pin == AWGHSB_CHAN_1) ? 1 : 4;
        WriteRegister(slot, AWGHSB_DCM_QK_CAL, regVal); //reset qk cal
        USHORT i = 0;
        do
        {
            ReadRegister(slot, AWGHSB_MEMDMA_DELAY + MEMDMA_ADR_OFFSET(pin), &qk[i]); //per channel read
            qk[i] &= 0x3; //2bits
            regVal = (pin ==  AWGHSB_CHAN_1) ? 2 : 8;
            WriteRegister(slot, AWGHSB_DCM_QK_CAL, 0xA); //increment both channels

        }while(i++ < (MAX_DELAY_TAPS - 1));

        for(i = 0; i < MAX_DELAY_TAPS; i++)
        {
            if(qk[i] == 3 || wrapAround)
            {
                if(qk[i] == 3)
                {
                    curTapsLen++;
                    if(curStartingTap == -1)
                        curStartingTap = i;
                }
                if(((i+1  < MAX_DELAY_TAPS) && (qk[i + 1] != 3))
                   || ((i == MAX_DELAY_TAPS - 1) && qk[0] != 3))
                {
                    if(curTapsLen >  prevTapsLen)
                    {
                        prevStartingTap = curStartingTap;
                        prevTapsLen     = curTapsLen;
                    }
                    curStartingTap = -1;
                    curTapsLen     = 0;
                    if(wrapAround)
                        break;
                }
                else if(i == MAX_DELAY_TAPS - 1)
                {
                    if(wrapAround == TRUE)
                    {
                        AwgHsbDriverError("AwgHsbQkCalNewFw","Failed QK Cal - Cannot Find Transition");
                        return STISTATUS_ERROR; 
                    }
                    i = 0; //wrap around
                    wrapAround = TRUE;
                }
            }
            
        }

        if(prevTapsLen < MIN_DELAY_TAPS)
        {
           AwgHsbDriverError("AwgHsbQkCalNewFw","Failed QK Cal - Cannot Find a Minimum Delay Taps Requirement: %d",prevTapsLen);
           return STISTATUS_ERROR;      
        }

        delay = prevStartingTap + prevTapsLen/2;
        if(delay > MAX_DELAY_TAPS)
            delay -=  MAX_DELAY_TAPS;

        for(i = 0; i < delay; i++)
        {
            regVal = (pin == AWGHSB_CHAN_1) ? 2 : 8;
            WriteRegister(slot, AWGHSB_DCM_QK_CAL, regVal);
        }
        
        //clkVal |= AWGHSB_DSP_CLK_ENA;
        //WriteRegister(slot, AWGHSB_DCM_CLKENA, clkVal);
    }
    return STISTATUS_OK;
}

static STISTATUS AwgHsbQkCal(UINT slot, UINT pin)
{
    if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
        return AwgHsbQkCalNewFw(slot, pin);      
    else
        return AwgHsbQkCalOldFw(slot, pin);
}
// ---------------------------------------------------
// API Functions, exported
// ---------------------------------------------------

/**
  * @brief Loads the switch count from the instrument's EEPROM for a given slot
  *
  * This function reads the switch count data from the EEPROM of the specified AWGHSB instrument
  * and updates the internal switch count map with the retrieved values.
  *
  * @param slot The slot number for which the switch count is to be loaded.
*/
void AwgHsbLoadSwitchCount(UINT slot)
{
        Core::Instrument *myInstr = getInstrumentObj(slot);
        if (!myInstr) 
        {
            logInstrumentNotFound(slot);    
            return;
        }

        Cosmos::ArrayOfOctet buf(SWGHSB_NUM_RELAYS* sizeof(unsigned));
        
        if (!readSwitchCountFromEeprom(myInstr, buf))
        {
            std::cout << "Bad Access = true" << std::endl;
            Cosmos::BaseException::clearException();
        }
        unsigned* resultBuffer = reinterpret_cast<unsigned*>(buf.getBuffer());

        if (resultBuffer != nullptr)
            awgHsbSwitchCountMap[slot] = std::vector<unsigned> (resultBuffer, resultBuffer + SWGHSB_NUM_RELAYS);
        else
            std::cerr << "Error: resultBuffer is nullptr after reading EEPROM for slot " << slot << "." << std::endl;
}

/**
  * @brief Reloads the switch count values from EEPROM and updates the internal driver map with these values
  * 
  *  Loads the EEPROM data of all AWGHSB instruments (slots) detected on driver load. This function is used to 
  *  refresh the driver switch count after the user clears switch counts in the relay count checker.
*/
void AwgHsbReloadSwitchCount()
{
        for (auto slotItr = awgHsbSwitchCountMap.begin() ; slotItr != awgHsbSwitchCountMap.end(); slotItr++)
        {
            unsigned slot = slotItr->first;
            AwgHsbLoadSwitchCount(slot);
        }
}

/**
  * @brief Writes the current switch count values from the driver cache to the EEPROM 
  * 
  *  Writes to the EEPROM of all AWGHSB instruments (slots) detected on driver load. This function is 
  *  called in the unload driver event of the Unison AWGHSB driver to save the new switch counts to EEPROM
*/
void AwgHsbWriteSwitchCount ()
{
        for (auto slotItr = awgHsbSwitchCountMap.begin() ; slotItr != awgHsbSwitchCountMap.end(); slotItr++)
        {
            unsigned slot = slotItr->first;
            Core::Instrument *myInstr = getInstrumentObj(slot);
            if (!myInstr) 
            {
                logInstrumentNotFound(slot);  
                continue;
            }
            
            writeSwitchCountToEeprom(slot, myInstr, slotItr->second);
        }
}

/**
  * @brief Gets a copy of the current switch count of the driver map
  * 
*/
std::vector<unsigned> AwgHsbGetSwitchCount (UINT slot)
{
    if (awgHsbSwitchCountMap.find(slot) != awgHsbSwitchCountMap.end())
        return awgHsbSwitchCountMap[slot];
    else
    {
        std::cerr << "Error: Switch Count data for slot << " << slot << " not found" << std::endl; 
        return std::vector<unsigned>(SWGHSB_NUM_RELAYS, 0);
    }
}

STISTATUS AwgHsbBoardInit (UINT slot, BOOL initFirmware, BOOL initMemory)
{
    STISTATUS         status = STISTATUS_OK;
    StiAwgHsbBoard   *board = NULL;
    StiAwgHsbShadow  *shadow;
    UINT	      bdRev = 0;
    //USHORT	      initVal=0;
    UINT              pin;
    STEPREG	      regVal;
    ULONG             chanInc;

    if (ValidSlot(slot,"AwgHsbBoardInit",&board))
    {
        board = AwgHsbGetTestHeadBoard(slot);
        shadow = board->GetShadowPtr();
        sscanf(board->GetEEProm().GetBoardRevision(),"%02u",&bdRev);
        shadow->SetBoardRev(bdRev); 

        BOOL newFW = AwgHsbGetVerNum(slot) > 2;
        if(initFirmware)
        {
            if(newFW || AwgHsbIsSwgHsb(slot))
            {
                for(pin = AWGHSB_CHAN_1; pin <= AWGHSB_CHAN_2; pin++)
                {
                    AwgHsbReadCpldRegister(slot,AWGHSB_CPLD_STAT + CPLD_ADR_OFFSET(pin), &regVal);
                    if(regVal == 1)
                    {
                        AwgHsbDriverError("AwgHsbBoardInit", "CPLD is Still Busy After Powerup");
                        return status;
                    }
                    WriteRegister (slot, AWGHSB_SYN_INT_RCV + calculateFwOffset(slot,0,AWGHSB_SYN_NEW_FW_OFFSET), 0x0);
                    WriteRegister (slot, AWGHSB_SYN_INT_DRV + calculateFwOffset(slot,0,AWGHSB_SYN_NEW_FW_OFFSET), 0x0);
                    // SPR 142993 - Also clear the EXT_RCV and EXT_DRV
                    WriteRegister (slot, AWGHSB_SYN_EXT_RCV + calculateFwOffset(slot,0,AWGHSB_SYN_NEW_FW_OFFSET), 0x0);
                    WriteRegister (slot, AWGHSB_SYN_EXT_DRV + calculateFwOffset(slot,0,AWGHSB_SYN_NEW_FW_OFFSET), 0x0);

                    AwgHsbWriteCpldRegister(slot,AWGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin), 0x0); 
                    AwgHsbWriteCpldRegister(slot,AWGHSB_ABUS_CAL_RLY + CPLD_ADR_OFFSET(pin), 0x0);
                    AwgHsbWriteCpldRegister(slot,AWGHSB_AC_SENSE_RLY , 0x0); 
                 }
            }
            else
            {
                //Local Reset 
                WriteRegister(slot,AWGHSB_LCL_RST, 0x0); 
                WaitWithSlotWrite(500000, slot); //wait 0.5s, firmware problem???
                AwgHsbSetOffsetReference(slot,AWGHSB_CHAN_DUAL,AWGHSB_OFFSET_NONE,0.0); //Keep shadow in sync with the local reset
            }
            //Set 10MHz clock
            AwgHsbSet10MHzClock(slot,AWGHSB_INT_10MHZ);
            //Config DDS
            AwgHsbDdsConfig(slot);
        }

        //Set DDS clock rate
        shadow->SetExtendedModeFlag(FALSE);
        shadow->SetSampleRateModeFlag(FALSE);
        AwgHsbSetSampleRate(slot, AWGHSB_CLKSEL_DDS, AWGHSB_DEFAULT_CLOCK_FREQ, FALSE);
        WaitWithSlotWrite(20000, slot);//wait 20ms

        if(initFirmware)
        {
            if(!IsHWEmulating())
            {
                if(newFW || AwgHsbIsSwgHsb(slot))
                {
                    WriteRegister(slot, AWGHSB_DCM_CLKENA, AWGHSB_LCB_CLK_ENA);
                    WaitWithSlotWrite(800, slot);
                    WriteRegister(slot, AWGHSB_DCM_CLKENA, AWGHSB_LCB_CLK_ENA|AWGHSB_MEM_CLK_ENA|AWGHSB_DSP_CLK_ENA);
                    WaitWithSlotWrite(800, slot);//400uS is the minimum delay to get the memory read
                    ReadRegister(slot,AWGHSB_DCM_STAT,&regVal);
                    if((regVal &0x00DF) != 0x00DF)
                    {
                        WriteRegister(slot, AWGHSB_DCM_CLKENA, AWGHSB_LCB_CLK_ENA);
                        WaitWithSlotWrite(800, slot);
                        WriteRegister(slot, AWGHSB_DCM_CLKENA, AWGHSB_LCB_CLK_ENA|AWGHSB_MEM_CLK_ENA|AWGHSB_DSP_CLK_ENA);
                        WaitWithSlotWrite(800, slot);//400uS is the minimum delay to get the memory read
                        ReadRegister(slot,AWGHSB_DCM_STAT,&regVal);
                        if((regVal & 0x00DF) != 0x00DF)
                        {
                            AwgHsbDriverError("AwgHsbBoardInit", "Failed to Initialize Memory - Slot: %d, Status: %x",slot, regVal);
                            return status;
                        }
                    }
                }
                else
                {
                    //Reset the rest of clock domains
                    WriteRegister(slot,AWGHSB_DSP_RST, 0x0);
                    WriteRegister(slot,AWGHSB_DCM_RST, 0x0);
                    WriteRegister(slot,AWGHSB_MEM_RST, 0x0);
                
                    //make sure the mem init done before proceeding
                    for(pin = AWGHSB_CHAN_1; pin <= AWGHSB_CHAN_2; pin++)
                    {
                        chanInc = AWGHSB_MEM_ADR_OFFSET * (pin - 1);
                        if(AwgHsbWaitUntilTimeOut(slot,AWGHSB_MEM_STATUS + chanInc, BIT_0, 
                                                  BUSY_0, 1.0f, 1.0e-3f)) //wait max 1s, interval wait 1ms
                        {
                            AwgHsbDriverError("AwgHsbBoardInit","Memory init failed");
                            return STISTATUS_ERROR;
                        }
                    }
                
                }
                AwgHsbQkCal(slot, AWGHSB_CHAN_DUAL);
            }
        }
        //Disconnect sync trigger if connected
        AwgHsbDisconnectSyncTrigger(slot, AWGHSB_CHAN_DUAL,AWGHSB_SYNC_TRIGGER);
        if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
        {
            for(pin = AWGHSB_CHAN_1; pin <= AWGHSB_CHAN_2; pin++)
            {
                WriteRegister(slot, AWGHSB_DSPDAT_REGTST + DSPDAT_ADR_OFFSET(pin), 0x0);
                WriteRegister(slot, AWGHSB_SEQDMA_RST + SEQDMA_ADR_OFFSET(pin), 0x0);
                WriteRegister(slot, AWGHSB_MEMDMA_RST + MEMDMA_ADR_OFFSET(pin), 0x0);
            }
            AwgHsbSetUpconverterQ(slot, AWGHSB_CHAN_DUAL, FALSE);
            AwgHsbSetSequencerFlags(slot, AWGHSB_CHAN_DUAL, 0x0);
        }
        AwgHsbStop(slot,AWGHSB_CHAN_DUAL,FALSE, FALSE);
        shadow->SetSeqStartModeFlag(AWGHSB_CHAN_1, FALSE);
        shadow->SetSeqStartModeFlag(AWGHSB_CHAN_2, FALSE);
        // set range and filter to default of NONE
        AwgHsbSetFilter(slot,AWGHSB_CHAN_DUAL,AWGHSB_FILTER_NONE,TRUE);
        AwgHsbSetRange(slot,AWGHSB_CHAN_DUAL,AWGHSB_RANGE_NONE,TRUE);
        AwgHsbSetAttenuation(slot, AWGHSB_CHAN_DUAL, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_OPEN);
        AwgHsbSetAttenuation(slot, AWGHSB_CHAN_DUAL, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_OPEN);
        AwgHsbSetAttenuation(slot, AWGHSB_CHAN_DUAL, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_OPEN);
        AwgHsbSetAttenuation(slot, AWGHSB_CHAN_DUAL, AWGHSB_ATTEN_OUT, AWGHSB_ATTEN_OPEN);
        // Connect Comp DACs to Diff Amps - Should always stay connected
        regVal = AWGHSB_COMP_RLY_DAC_NEG | AWGHSB_COMP_RLY_DAC_POS;
        AwgHsbWriteCpldRegister(slot, AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(AWGHSB_CHAN_1), regVal);
        AwgHsbWriteCpldRegister(slot, AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(AWGHSB_CHAN_2), regVal);

        AwgHsbSetOffsetReference(slot,AWGHSB_CHAN_DUAL,AWGHSB_OFFSET_GND,0.0);  //Default offset to ground
        //program the force DAC
        AwgHsbSetPatternGain(slot, AWGHSB_CHAN_DUAL, 1.0);
        AwgHsbSetGain(slot, AWGHSB_CHAN_DUAL, 0x0); //Set Dac gain to the lowest - 8.66mA
        //AwgHsbSetForceDacBits(slot, AWGHSB_CHAN_DUAL, 0x0000);//zero current output
        AwgHsbDisconnectMarker(slot,AWGHSB_CHAN_DUAL);
        AwgHsbDisconnect(slot,AWGHSB_CHAN_DUAL); //Disconnect everything
        AwgHsbDisableDUC(slot,AWGHSB_CHAN_DUAL);
        AwgHsbDisablePointClockDivider(slot, AWGHSB_CHAN_DUAL);
        shadow->SetGdtRelay(AWGHSB_CHAN_1, AWGHSB_OUTPUT_RELAY, AWGHSB_RELAY_OPEN);
        shadow->SetGdtRelay(AWGHSB_CHAN_2, AWGHSB_OUTPUT_RELAY, AWGHSB_RELAY_OPEN);
        OpenAllPhxAdaptorRly (slot);//Open Abus and Cbus relays on the X_Adaptor(for PHX system)
    }
    else
    {
        FuncErrorMessage ("AwgHsbBoardInit");
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS AwgHsbDacRegWrite(UINT slot,UINT pin, USHORT data, AWGHSB_DAC_REG reg)
{
    USHORT offset = 0x4 * (pin - 1);

    if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
    {
        offset = MEM_ADR_OFFSET(pin);
        WriteRegister (slot, AWGHSB_DAC_REG_DATA + offset, data); 
        WriteRegister (slot, AWGHSB_DAC_REG_INST + offset, reg); 
    }
    else
    {
        WriteRegister (slot, AWGHSB_DAC_REG_INST + offset, reg); 
        WriteRegister (slot, AWGHSB_DAC_REG_DATA + offset, data); 
    }
    WaitWithSlotWrite(20, slot);
    return STISTATUS_OK;

}
template <class T>
STISTATUS LoadWaveform (UINT slot, UINT pin, ULONG address, ULONG numPoints, BOOL complex, T *waveChan1, T *waveChan2, BOOL argsChecked)
{
    STISTATUS		status = STISTATUS_ERROR;
    USHORT		*binaryDataArray;
    ULONG		i;
    StiAwgHsbBoard	*board;
    StiAwgHsbShadow	*shadow;
    T   		*pWaveData;
    float                I,Q;
    float                sign;
    BOOL		 clipped;
    UINT                 chan;

    if (!argsChecked &&
        (!ValidSlot(slot,"LoadWaveform") ||
         !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"LoadWaveform",STR_IDX_PIN) ||
         !ValidAddressParameters(address,numPoints,"LoadWaveform") ||
         !ValidSourceArrays(waveChan1,waveChan2,"LoadWaveform")))
    {
        FuncErrorMessage ("LoadWaveform");
        return status;
    }
    board = AwgHsbGetTestHeadBoard(slot);
    shadow = board->GetShadowPtr();

    if(shadow->GetSeqStartModeFlag(AWGHSB_CHAN_2)) //sequencer only, awg mode, this flag shouldn't be set
        //stop channel 2, in dual mode chan1 is slaved to chan2
        WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(AWGHSB_CHAN_2), 0x0008);
    if(pin == AWGHSB_CHAN_DUAL)
        chan = AWGHSB_CHAN_1;
    else
        chan = pin;

    for( ; chan <= pin && chan <= AWGHSB_CHAN_2; chan++)
    {
		if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
        {
            AWGHSB_TRIGGER trigger = shadow->GetTrigger(chan, AWGHSB_STOP_MUX);
            AwgHsbStop(slot,chan,FALSE,FALSE);//stop immediately
            if(trigger == AWGHSB_TRIGGER_SYNC)
                AwgHsbStop(slot,chan,TRUE,FALSE);

        }
        else
		{
			if(!shadow->GetSeqStartModeFlag(chan))
				WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(chan), 0x0008); //stop the instrument 
		}

        if (chan==AWGHSB_CHAN_1 && waveChan1!=NULL)
            pWaveData = waveChan1;
        else if (chan==AWGHSB_CHAN_2 && waveChan2!=NULL)
            pWaveData = waveChan2;
        else
            pWaveData = waveChan1;
    
        binaryDataArray = new USHORT[numPoints];
        if (binaryDataArray != NULL)
        {
            clipped = FALSE;
            if(complex)
            {
                float max = 0.0;
                float mag = 0.0;
                for(i=0;i<numPoints-1;i+=2)
                {
                    I = (float)pWaveData[i];
                    Q = (float)pWaveData[i + 1];
                    mag = sqrt(I*I + Q*Q);
                    if(mag > max)
                        max = mag;
                }
#if 0
    			if(max > 1.0)
                    AwgHsbDriverError("LoadWaveform","Max is greater than 1.0: %f",max);
#endif
    
                for(i=0;i<numPoints-1;i+=2)
                {
                    I = (float)pWaveData[i];
                    Q = (float)pWaveData[i + 1];
                    if(max > 1.0)
                    {
                        I /= max;
                        Q /= max;
                    }
                        
                    binaryDataArray[i]   = (USHORT)(I * 0x7FFF);
                    binaryDataArray[i+1] = (USHORT)(Q * 0x7FFF);
                }
            }
            else
            {
                for(i=0;i<numPoints;i++)
                {
                    I = (float)pWaveData[i];
                    sign = I < 0.0f ? -1.0f : 1.0f;
                        
                    if (I < -1.0f || I > +1.0f)
                    {
                        I = 1.0f * sign;
                        clipped = TRUE;
                    }
                    binaryDataArray[i] = (USHORT)(I * 0x7FFF);
                }
            }
            status = AwgHsbLoad16BitData (slot,chan,address,numPoints,complex,binaryDataArray,TRUE, FALSE);
                
            delete[] binaryDataArray;
            if (clipped==TRUE)
                AwgHsbDriverError("LoadWaveform","Waveform Data Truncated, Slot %d, Ch %d",slot, chan);
    
 //           shadow->SetAddress(chan,address);
 //           shadow->SetNumPoints(chan,numPoints);
        }
        else
            status = AwgHsbDriverError("LoadWaveform","Memory Allocation Error Slot %d, Ch %d",slot,chan);
    }
    return status;
}
STISTATUS AwgHsbLoadWaveformFloat (UINT slot, UINT pin, ULONG address, ULONG numPoints, BOOL complex, float *waveChan1, float *waveChan2, BOOL argsChecked)
{
    return LoadWaveform (slot, pin, address, numPoints, complex, waveChan1, waveChan2, argsChecked);
       
}
STISTATUS AwgHsbLoadWaveformDouble (UINT slot, UINT pin, ULONG address, ULONG numPoints, BOOL complex, double *waveChan1, double *waveChan2, BOOL argsChecked)
{
    return LoadWaveform (slot, pin, address, numPoints, complex, waveChan1, waveChan2, argsChecked);    
}

AwgHsbArray::AwgHsbArray()
{
    size = 0;
    memBlocks = 0;
}

int AwgHsbArray::MemAlloc(ULONG allocSize)
{
    memBlocks = (ULONG)ceil((double)allocSize/(double)BLOCK_SIZE);
    if(memBlocks > MAX_BLOCKS)
        return -1;  
    
    ULONG sizeLeft = allocSize;
    ULONG allocBlock;
    int i=0;
    while(sizeLeft)
    {
        allocBlock = min (sizeLeft, BLOCK_SIZE);
        blockPtr[i] = new double[allocBlock];
        if(blockPtr[i]==NULL)
        {
            for(int j=0; j<i; j++)
                delete[] blockPtr[j];
            return -1;
        }
        memset(blockPtr[i],0,sizeof(double)*allocBlock);
        sizeLeft -= allocBlock;
        i++;
    }
  return 0;
}
AwgHsbArray::~AwgHsbArray()
{
    for(UINT i=0; i<memBlocks; i++)
        delete[] blockPtr[i];   
}

static const int FILTER_NUM = 87;
static const double filters[FILTER_NUM] = { -7.1525574e-007,  0.0000000e+000,  3.2186508e-006,  0.0000000e+000, -1.0371208e-005,  0.0000000e+000, 
                                             2.7418137e-005,  0.0000000e+000, -6.3419342e-005,  0.0000000e+000,  1.3279915e-004,  0.0000000e+000,
                                            -2.5689602e-004,  0.0000000e+000,  4.6646595e-004,  0.0000000e+000, -8.0299377e-004,  0.0000000e+000, 
                                             1.3213158e-003,  0.0000000e+000, -2.0908117e-003,  0.0000000e+000,  3.1988621e-003,  0.0000000e+000, 
                                            -4.7549009e-003,  0.0000000e+000,  6.8984032e-003,  0.0000000e+000, -9.8162889e-003,  0.0000000e+000,  
                                             1.3778925e-002,  0.0000000e+000, -1.9219875e-002,  0.0000000e+000,  2.6929617e-002,  0.0000000e+000, 
                                            -3.8584948e-002,  0.0000000e+000,  5.8558464e-002,  0.0000000e+000, -1.0296488e-001,  0.0000000e+000, 
                                             3.1725073e-001,  4.9999994e-001,  3.1725073e-001,  0.0000000e+000, -1.0296488e-001,  0.0000000e+000,
                                             5.8558464e-002,  0.0000000e+000, -3.8584948e-002,  0.0000000e+000,  2.6929617e-002,  0.0000000e+000, 
                                            -1.9219875e-002,  0.0000000e+000,  1.3778925e-002,  0.0000000e+000, -9.8162889e-003,  0.0000000e+000, 
                                             6.8984032e-003,  0.0000000e+000, -4.7549009e-003,  0.0000000e+000,  3.1988621e-003,  0.0000000e+000, 
                                            -2.0908117e-003,  0.0000000e+000,  1.3213158e-003,  0.0000000e+000, -8.0299377e-004,  0.0000000e+000,  
                                             4.6646595e-004,  0.0000000e+000, -2.5689602e-004,  0.0000000e+000,  1.3279915e-004,  0.0000000e+000, 
                                            -6.3419342e-005,  0.0000000e+000,  2.7418137e-005,  0.0000000e+000, -1.0371208e-005,  0.0000000e+000, 
                                             3.2186508e-006,  0.0000000e+000, -7.1525574e-007
                                         };
void UpSampleAndFir(double *inArr, AwgHsbArray &inArr1, ULONG inLen, USHORT inc1, USHORT inc2, AwgHsbArray &outArr, ULONG outLen, USHORT outputSpacing)
{
    double shiftArr[FILTER_NUM];
    ULONG i=0,j=0/*,k=0*/;
    double sum = 0.0;
    
    //zero pad output array
    if(outputSpacing == 1)
    {
    	if(inArr != NULL)
		{
	    	for(i = inc1,j = 1; j < outLen; i+=inc2,j+=2)
                outArr[j] = inArr[i];
		}
		else
		{
	    	for(i = inc1,j = 1; j < outLen; i+=inc2,j+=2)
                outArr[j] = inArr1[i];
    	}
    }

    // fill shift array with 86 elements from the zero stuffed array, starting filling 
    // the shift array from the other end
    if(outLen >= FILTER_NUM)
        i = outLen - (FILTER_NUM - 1);
    else
        i = outLen - (FILTER_NUM%outLen - 1);
    for(j=FILTER_NUM-1; j>0 ;i++,j--)
    {
        if(i == outLen)//this is the case of the input array has shorter len than the filters
            i = 0;  //keep filling the shiftArr until it's full
        shiftArr[j] = outArr[i];
    }
    // do the FIR
    for(i=0; i<outLen ; i++)
    {
        shiftArr[0] = outArr[i];
        sum = 0.0;
        for(j=0; j<FILTER_NUM; j++)
            sum += shiftArr[j]*filters[j];
        outArr[outputSpacing*i] = 2.0 * sum;
        memmove(&shiftArr[1],shiftArr, (FILTER_NUM-1)*sizeof(double));
    }
}
template <class T>
STISTATUS LoadWaveName(UINT slot, UINT pin, const char *waveName, ULONG numPoints, BOOL bcomplex, T *waveData1, T *waveData2, double sampleRate, BOOL scaling, int extended, int hold)
{
    StiAwgHsbBoard          *board = NULL;
    STISTATUS	             status = STISTATUS_ERROR;
    UINT	             address;
    void    	            *pWave;
    double                   val;
    UINT 	             intpExp;
    UINT                     swIntpRatio=0;
    USHORT                   hwIntpRatio=0;
    double                  *newWaveArr = NULL;
    double                  *dData = NULL;
    double                   dacRate = 0;
    double                   scaleVal = 1.0;
    ULONG                    newSize = numPoints;
    //ULONG                    error = 0;
    ULONG                    i;
    double                   minFreq = AWGHSB_MIN_CLOCK_FREQUENCY;
    StiAwgHsbShadow	    *shadow;
    double                   max = 0.0;

    if (!ValidSlot(slot,"AwgHsbLoadWaveName",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbLoadWaveName",STR_IDX_PIN) ||
        !AwgHsbValueInRange((UINT)strlen(waveName),NAMELEN_MIN,NAMELEN_MAX,"AwgHsbLoadWaveName",STR_IDX_NAME) ||
        !AwgHsbValueInRange(numPoints,(ULONG)1,(ULONG)AWGHSB_MEM_SIZE,"AwgHsbLoadWaveName",STR_IDX_PT_CT))
    {
        FuncErrorMessage ("AwgHsbLoadWaveName");
        return status;
    }

    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = LoadWaveName(slot,AWGHSB_CHAN_1,waveName,numPoints, bcomplex, waveData1,waveData1, sampleRate, scaling, extended, hold);
        if (status == STISTATUS_OK)
            status = LoadWaveName(slot,AWGHSB_CHAN_2,waveName,numPoints,bcomplex, waveData2,waveData2,sampleRate, scaling, extended, hold);
        
        return status;
    }
    if (pin==AWGHSB_CHAN_1)
    {
        if (waveData1==NULL)
            return AwgHsbDriverError("LoadWaveName","Waveform Source Address Invalid");    
        pWave = (T*)waveData1;
    }

    if (pin==AWGHSB_CHAN_2)
    {
        if (waveData1!=NULL)
            pWave = (T*)waveData1;
        else if (waveData2!=NULL)
            pWave = (T*)waveData2;
        else
            return status = AwgHsbDriverError("LoadWaveName","Waveform Source Address Invalid");
    }
    if(bcomplex && !AwgHsbIsSwgHsb(slot))
    {
        AwgHsbDriverError("LoadWaveName", "AwgHsb does not Support Complex Waveform");
        return STISTATUS_ERROR;
    }
    if(bcomplex && sampleRate > 125.0e6)
    {
        AwgHsbDriverError("LoadWaveName", "Sample Rate Exceeds 125MHz for Complex Waveform");
        return STISTATUS_ERROR;
    }
    shadow = AwgHsbGetShadow(slot);
    if((extended == -1 && shadow->GetExtendedModeFlag()) || extended == 1)
    {
        if(!AwgHsbIsSwgHsb(slot))
        {
            AwgHsbDriverError("LoadWaveName", "AwgHsb does not Support Extended Mode");
            return STISTATUS_ERROR;
        }
        if(sampleRate >= 62.5e6 && sampleRate < 125.0e6)
            swIntpRatio = 2;
        else if(sampleRate >= 5.0e6 && sampleRate < 62.5e6)
            swIntpRatio = 4;
        else if(sampleRate < 5.0e6)
        {
            val = 20.0e6/sampleRate;
            intpExp      = (USHORT)ceil((log10(val))/(log10(2.0)));
            swIntpRatio  = (USHORT)pow(2.0,(double)intpExp);
        }
        if(swIntpRatio > 4)
        {
            hwIntpRatio = 4;
            swIntpRatio /= 4;
        }
        else
        {
            hwIntpRatio = swIntpRatio;
            swIntpRatio = 0;
        }
    }
		else if (hold == 1)
		{
			hwIntpRatio = (ULONG)pow(2.0,(double)((ULONG)ceil(log10((bcomplex ? 125e6 : minFreq)/sampleRate)/log10(2.0))));
			dacRate = hwIntpRatio * sampleRate;
		}
		else
    {
        if(bcomplex)
            minFreq = 125.0e6;

        if(sampleRate > 0 && sampleRate < minFreq)
        {
            val = minFreq/sampleRate;
            intpExp = (ULONG)ceil((log10(val))/(log10(2.0)));
            swIntpRatio = (ULONG)pow(2.0,(double)intpExp);
            dacRate = swIntpRatio * sampleRate;
            if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
            {
                if(swIntpRatio > 4)
                {
                    hwIntpRatio = 4;
                    swIntpRatio /= 4;
                }
                else
                {
                    hwIntpRatio = swIntpRatio;
                    swIntpRatio = 0;
                }
            }
        }
        else if(bcomplex && sampleRate > 0 && sampleRate == 125.0e6)
        {
            hwIntpRatio = 2;
            swIntpRatio = 0;
            dacRate = 250.e6;
        }
    }

#if 0
    printf("\t\t LoadWaveName %-20s : [%02d:%02d] hwIntpRatio: %d  swIntpRatio: %d  scaling: %s  dacRate: %.4f MHz\n", 
			waveName, slot, pin, hwIntpRatio, swIntpRatio, (scaling)?"true":"false", dacRate / 1.0e6 );
#endif

    if(swIntpRatio > 0)
    {
        //do interpolation in double
        newSize = numPoints * swIntpRatio;
        if( !( newWaveArr = new double[newSize]))
        {
            AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
            return status;
        }

        memset(newWaveArr, 0, sizeof(double) * newSize);
            
        if(bcomplex)
        {
            fftw_complex *tmp1;
            fftw_complex *tmp2 = (fftw_complex *)newWaveArr;
            if( !( tmp1 = new fftw_complex [numPoints/2] ) )
            {
	    	delete [] newWaveArr;
                AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
                return status;
            }
            fftw_plan plan = fftw_create_plan( numPoints/2, FFTW_FORWARD, FFTW_ESTIMATE );
            if(sizeof(T) == sizeof(float))
            {
                dData = new double[numPoints];
                for (i = 0; i < numPoints; i++)
                {
                    dData[i] = (double)((float*)pWave)[i];
                }
                pWave = dData;

            }
            fftw_one( plan, (fftw_complex *)pWave, tmp1);
            fftw_destroy_plan(plan);
            for(i=0; i < numPoints/4; i++)
            {
                tmp2[i].re           = tmp1[i].re/((double)numPoints/2.0);
                tmp2[i].im           = tmp1[i].im/((double)numPoints/2.0);
                tmp2[newSize/2-1-i].re = tmp1[numPoints/2-1-i].re/((double)numPoints/2.0);
                tmp2[newSize/2-1-i].im = tmp1[numPoints/2-1-i].im/((double)numPoints/2.0);
            }
            plan = fftw_create_plan( newSize/2, FFTW_BACKWARD, FFTW_ESTIMATE|FFTW_IN_PLACE );
            fftw_one( plan, tmp2,NULL);
            fftw_destroy_plan(plan);
            delete [] tmp1;
        }
        else
        {
            fftw_real  *tmp1,*tmp2;
            if( !( tmp1 = new fftw_real [numPoints] ) )
            {
	    	delete [] newWaveArr;
                AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
                return status;
            }  
            rfftw_plan  plan = rfftw_create_plan( numPoints, FFTW_FORWARD, FFTW_ESTIMATE );
            if(sizeof(T) == sizeof(float))
            {
                dData = new double[numPoints];
                for (i = 0; i < numPoints; i++)
                {
                    dData[i] = (double)((float*)pWave)[i];
                }
                pWave = dData;

            }
            rfftw_one( plan, (fftw_real*)pWave, tmp1);
            rfftw_destroy_plan(plan);
            if( !( tmp2 = new fftw_real [newSize]) )
            {
	    	delete [] newWaveArr;
                delete [] tmp1;
                AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
                return status;
            }
            memset(tmp2, 0, sizeof(double) * newSize);
            for(i=0; i < numPoints/2; i++)
            {
                tmp2[i] = (double)tmp1[i]/(double)numPoints;
                tmp2[newSize-1-i] = (double)tmp1[numPoints-1-i]/(double)numPoints;
            }
            plan = rfftw_create_plan( newSize, FFTW_BACKWARD, FFTW_ESTIMATE );
            rfftw_one( plan, tmp2, (fftw_real*)newWaveArr );
            rfftw_destroy_plan(plan);
            delete [] tmp1;
            delete [] tmp2;
        }
        pWave = newWaveArr; 
        if(dData)
        {
            delete[] dData;
            dData = NULL;
        }
    }
    if(scaling)
    {
        if(hwIntpRatio)
        {
            if(!swIntpRatio)
            {
                //no software interpolation
                //if input array is float, convert to double and do the scaling
                if(sizeof(T) == sizeof(float))
                {
                    dData = new double[newSize];
                    for (i = 0; i < newSize; i++)
                    {
                        dData[i] = (double)((float*)pWave)[i];
                    }
                    pWave = dData;
                }
            }

            AwgHsbArray dummy;
            USHORT outputSpacing = 1;
            if(bcomplex)
            {
                //double *tmpPwave = (double *)pWave;
                ULONG newLen = newSize * hwIntpRatio; 

                //this newLen is the len of both real and im
                //we want to do real and im separately
                newLen /= 2;

                AwgHsbArray stage1WaveReal;      
                AwgHsbArray stage1WaveIm;
				AwgHsbArray stage2WaveReal;
				AwgHsbArray stage2WaveIm;
                
                ULONG tmpLen = newLen;
				if (hwIntpRatio == 4)
                {
                    tmpLen /= 2;
					if(stage1WaveReal.MemAlloc(tmpLen) == -1)
					{
						delete [] dData;
						status = AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
						return status; 
					}
					if(stage1WaveIm.MemAlloc(tmpLen) == -1)
					{
						delete [] dData;
						status = AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
						return status; 
					}
                    if(stage2WaveReal.MemAlloc(newLen) == -1)
                    {
		    	delete [] dData;
                        status = AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
                        return status; 
                    }
                    if(stage2WaveIm.MemAlloc(newLen) == -1)
                    {
		    	delete [] dData;
                        status = AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
                        return status; 
                    }
                }
				else
				{
					if(stage1WaveReal.MemAlloc(newLen) == -1)
					{
						delete [] dData;
						status = AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
						return status; 
					}
					if(stage1WaveIm.MemAlloc(newLen) == -1)
					{
						delete [] dData;
						status = AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
						return status; 
					}
				}

                AwgHsbArray *stage1OutPtr = &stage1WaveReal;
                AwgHsbArray *stage2OutPtr = &stage2WaveReal;
                USHORT inc1=0, inc2=2;                    // real component of array; start at 0  and every other location
               
                //loop 2 times, one for real and the other is for im
                for(int ii = 0; ii < 2; ii++)
                {
                    UpSampleAndFir((double*)pWave, dummy, newSize/2, inc1, inc2, *stage1OutPtr, tmpLen, outputSpacing);
                    if(hwIntpRatio == 4)
                        UpSampleAndFir(NULL, *stage1OutPtr, tmpLen, 0, 1, *stage2OutPtr, newLen, 1);
                    stage1OutPtr = &stage1WaveIm;
                    stage2OutPtr = &stage2WaveIm;

                    inc1 = 1;  inc2 = 2;    // imaginary component; start at 1 and every other location
                }
    
                //scaling if neccessary
				if (hwIntpRatio == 4)
				{
					for (i = 0; i < newLen; i++)
					{
						double I = stage2WaveReal[i];
						double Q = stage2WaveIm[i];
						val = sqrt(I*I + Q*Q);
						if(val > max)
						  max = val;
					}
				}
				else
				{
					for (i = 0; i < newLen/2; i++)
					{
						double I = stage1WaveReal[i];
						double Q = stage1WaveIm[i];
						val = sqrt(I*I + Q*Q);
						if(val > max)
						  max = val;
					}
				}

                if(max > 1.0)
                {
                    max /= 0.997;
                    for (i = 0; i < newSize; i++)
                        ((double*)pWave)[i] /= max;
                    scaleVal = max;
                }

            }
            else
            {
                //find the max val of the interpolated waveform or the original waveform if only hw interpolation 
                for (i = 0; i < newSize; i++ )
                {
                    if((val = fabs(((double*)pWave)[i])) > max)
                       max = val;
                }
                if(max > 1.0)
                    for (i = 0; i < newSize; i++)
                        ((double*)pWave)[i] /= max;
    
                //scaling the waveform based on the hw interpolation
                //up sample the original (only for hw interpolation) waveform or the sw interpolated waveform
                
                ULONG newLen = newSize * hwIntpRatio;
                AwgHsbArray outWave;
                AwgHsbArray outWave2;

                //zero pad and FIR
                ULONG tmpLen = newLen;
                if(hwIntpRatio == 4)
                {
                    tmpLen /= 2;
					if(outWave.MemAlloc(tmpLen) == -1)
					{
						delete [] dData;
						status = AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
						return status; 
					}
					if(outWave2.MemAlloc(newLen) == -1)
					{
						delete [] dData;
						status = AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
						return status; 
					}
                }
				else
				{
					if(outWave.MemAlloc(newLen) == -1)
					{
						delete [] dData;
						status = AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
						return status; 
					}
				}

				UpSampleAndFir((double*)pWave, dummy, newSize, 0, 1, outWave, tmpLen, 1);
                if(hwIntpRatio == 4)
				{
					UpSampleAndFir(NULL, outWave, tmpLen, 0, 1, outWave2, newLen, 1);

					//scaling if neccessary
					for (i = 0; i < newLen; i++ )
					{
					  if((val = fabs(outWave2[i])) > max)
						max = val;
					}
				}
				else
				{
					for (i = 0; i < tmpLen; i++ )
					{
						if((val = fabs(outWave[i])) > max)
						   max = val;
					}
				}

                if(max > 1.0)
                {
                    for (i = 0; i < newSize; i++)
                        ((double*)pWave)[i] /= max;
                    scaleVal = max;
                }
            }
        }
        else
            scaling = FALSE;
    }

#if 0
	printf( "\t\t LoadWaveName  %-20s : slot %2d pin %d :: size %4d swRatio %d hwRatio %d dacRate %.4f MHz :: scaleVal %.8f  max %.8f\n", 
			waveName, slot, pin, newSize, swIntpRatio, hwIntpRatio, dacRate / 1.0e6, scaleVal, max );
#endif

    try
    {
        address=board->AddWaveform(pin, waveName, newSize, swIntpRatio, hwIntpRatio, dacRate, bcomplex, scaleVal);
    }
    catch (char *str)
    {
        address = AWGHSB_MEM_SIZE;
        status = AwgHsbDriverError("LoadWaveName","Exception Thrown from %s",str);
    }
    if (address < AWGHSB_MEM_SIZE)
    {
        if(scaling || swIntpRatio > 0)
            status = LoadWaveform(slot,pin,address,newSize,bcomplex,(double*)pWave,(double*)pWave,TRUE);
        else
            status = LoadWaveform(slot,pin,address,newSize,bcomplex,(T*)pWave,(T*)pWave,TRUE);
    }
    else
        status = AwgHsbDriverError("LoadWaveName","Cannot load waveform %s for %d points, Allocation Error",waveName, newSize);

    if(newWaveArr)
        delete[] newWaveArr;
    if(dData)
        delete[] dData;
    return status;
}

STISTATUS AwgHsbLoadWaveNameFloat(UINT slot, UINT pin, const char *waveName, ULONG numPoints, BOOL bcomplex, float *waveData1, float *waveData2, double sampleRate, BOOL scaling, int extended, int hold)
{
    return LoadWaveName(slot, pin, waveName, numPoints, bcomplex, waveData1, waveData2, sampleRate, scaling, extended, hold);
}
STISTATUS AwgHsbLoadWaveNameDouble(UINT slot, UINT pin, const char *waveName, ULONG numPoints, BOOL bcomplex, double *waveData1,  double*waveData2, double sampleRate, BOOL scaling, int extended, int hold)
{
    return LoadWaveName(slot, pin, waveName, numPoints, bcomplex, waveData1, waveData2, sampleRate, scaling, extended, hold);
}
STISTATUS AwgHsbLoadWaveNameBinary (UINT slot, UINT pin, const char *waveName, ULONG numPoints, BOOL bcomplex, USHORT *binaryData)
{
    StiAwgHsbBoard      *board = NULL;
    STISTATUS		 status = STISTATUS_ERROR;
    UINT		 address;


    if (!ValidSlot(slot,"AwgHsbLoadWaveNameBinary",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbLoadWaveNameBinary",STR_IDX_PIN) ||
        !AwgHsbValueInRange((UINT)strlen(waveName),NAMELEN_MIN,NAMELEN_MAX,"AwgHsbLoadWaveNameBinary",STR_IDX_NAME) ||
        !AwgHsbValueInRange(numPoints,(ULONG)1,(ULONG)AWGHSB_MEM_SIZE,"AwgHsbLoadWaveNameBinary",STR_IDX_PT_CT))
    {
        FuncErrorMessage ("AwgHsbLoadWaveNameBinary");
        return status;
    }
    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbLoadWaveNameBinary(slot,AWGHSB_CHAN_1,waveName,numPoints,bcomplex,binaryData);
        if (status == STISTATUS_OK)
            status = AwgHsbLoadWaveNameBinary(slot,AWGHSB_CHAN_2,waveName,numPoints,bcomplex,binaryData);
        
        return status;
    }

    try
    {
        address=board->AddWaveform(pin, waveName, numPoints);
    }
    catch (char *str)
    {
        address = AWGHSB_MEM_SIZE;
        status = AwgHsbDriverError("AwgHsbLoadWaveNameBinary","Exception Thrown from %s",str);
    }

    if (address < AWGHSB_MEM_SIZE)
        status = AwgHsbLoadWaveformBinary(slot,pin,address,numPoints,bcomplex,binaryData,NULL,TRUE);
    else
        status = AwgHsbDriverError("AwgHsbLoadWaveName","Cannot load waveform %s for %d points, Allocation Error",waveName, numPoints);

    return status;	
}

//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//
//	work to break down steps for use with Unison
//	need to scale waveforms such that they use the same scale factor
//
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//
STISTATUS AwgHsbGetWaveformScaled( UINT slot, UINT pin, const char *waveName, ULONG numPoints, BOOL bcomplex, double *waveData, double sampleRate, 
													void **ptrWave, ULONG &dataSize, UINT &IntpRatioSW, UINT &IntpRatioHW, double &dacClkRate, double &scaleFactor, bool scale, int extended, int hold )
{
    StiAwgHsbBoard		*board = NULL;
    STISTATUS	        status = STISTATUS_ERROR;
    double    	        *pWave = NULL;
    double              val;
    UINT 	            intpExp;
    UINT                swIntpRatio=0;
    USHORT              hwIntpRatio=0;
    double              *newWaveArr = NULL;
    double              dacRate = 0;
    double              scaleVal = 1.0;
    ULONG               newSize = numPoints;
    //ULONG               error = 0;
    ULONG               i;
    double              minFreq = AWGHSB_MIN_CLOCK_FREQUENCY;
    StiAwgHsbShadow	    *shadow;
    double              maxVal = 0.0;

    if (!ValidSlot(slot,"AwgHsbScaleWaveName",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbGetWaveformScalar",STR_IDX_PIN) ||
        !AwgHsbValueInRange((UINT)strlen(waveName),NAMELEN_MIN,NAMELEN_MAX,"AwgHsbGetWaveformScalar",STR_IDX_NAME) ||
        !AwgHsbValueInRange(numPoints,(ULONG)1,(ULONG)AWGHSB_MEM_SIZE,"AwgHsbGetWaveformScalar",STR_IDX_PT_CT))
    {
        FuncErrorMessage ("AwgHsbScaleWaveName");
        return status;
    }

    if (pin==AWGHSB_CHAN_1)
    {
        if (waveData==NULL)
            return AwgHsbDriverError("LoadWaveName","Waveform Source Address Invalid");    
        pWave = waveData;
    }

    if (pin==AWGHSB_CHAN_2)
    {
        if (waveData!=NULL)
            pWave = waveData;
        else
            return status = AwgHsbDriverError("LoadWaveName","Waveform Source Address Invalid");
    }
    if(bcomplex && !AwgHsbIsSwgHsb(slot))
    {
        AwgHsbDriverError("LoadWaveName", "AwgHsb does not Support Complex Waveform");
        return STISTATUS_ERROR;
    }
    if(bcomplex && sampleRate > 125.0e6)
    {
        AwgHsbDriverError("LoadWaveName", "Sample Rate Exceeds 125MHz for Complex Waveform");
        return STISTATUS_ERROR;
    }
    shadow = AwgHsbGetShadow(slot);
		if((extended == -1 && shadow->GetExtendedModeFlag()) || extended == 1)
    {
        if(!AwgHsbIsSwgHsb(slot))
        {
            AwgHsbDriverError("LoadWaveName", "AwgHsb does not Support Extended Mode");
            return STISTATUS_ERROR;
        }
        if(sampleRate >= 62.5e6 && sampleRate < 125.0e6)
		{
            swIntpRatio = 2;
		}
        else if(sampleRate >= 5.0e6 && sampleRate < 62.5e6)
		{
            swIntpRatio = 4;
		}
        else if(sampleRate < 5.0e6)
        {
            val = 20.0e6/sampleRate;
            intpExp      = (USHORT)ceil((log10(val))/(log10(2.0)));
            swIntpRatio  = (USHORT)pow(2.0,(double)intpExp);
        }
        if(swIntpRatio > 4)
        {
            hwIntpRatio = 4;
            swIntpRatio /= 4;
        }
        else
        {
            hwIntpRatio = swIntpRatio;
            swIntpRatio = 0;
        }
    }
		else if (hold == 1)
		{
			hwIntpRatio = (ULONG)pow(2.0,(double)((ULONG)ceil(log10((bcomplex ? 125e6 : minFreq)/sampleRate)/log10(2.0))));
			dacRate = hwIntpRatio * sampleRate;
		}
    else
    {
        if(bcomplex)
		{
            minFreq = 125.0e6;
		}

        if(sampleRate > 0 && sampleRate < minFreq)
        {
            val = minFreq/sampleRate;
            intpExp = (ULONG)ceil((log10(val))/(log10(2.0)));
            swIntpRatio = (ULONG)pow(2.0,(double)intpExp);
            dacRate = swIntpRatio * sampleRate;
            if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
            {
                if(swIntpRatio > 4)
                {
                    hwIntpRatio = 4;
                    swIntpRatio /= 4;
                }
                else
                {
                    hwIntpRatio = swIntpRatio;
                    swIntpRatio = 0;
                }
            }
        }
        else if(bcomplex && sampleRate > 0 && sampleRate == 125.0e6)
        {
            hwIntpRatio = 2;
            swIntpRatio = 0;
            dacRate = 250.e6;
        }
    }

#if 0
    printf("\t #### AwgHsbGetWaveformScalar %-20s : [%02d:%02d] hwIntpRatio: %d  swIntpRatio: %d  scaling: %s  dacRate: %.4f MHz\n", 
			waveName, slot, pin, hwIntpRatio, swIntpRatio, "true", dacRate / 1.0e6);
#endif

    if(swIntpRatio > 0)
    {
        //do interpolation in double
        newSize = numPoints * swIntpRatio;
        if( !( newWaveArr = new double[newSize]))
        {
            AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
            return status;
        }

        memset(newWaveArr, 0, sizeof(double) * newSize);
            
        if(bcomplex)
        {
            fftw_complex *tmp1;
            fftw_complex *tmp2 = (fftw_complex *)newWaveArr;
            if( !( tmp1 = new fftw_complex [numPoints/2] ) )
            {
                AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
                return status;
            }
            fftw_plan plan = fftw_create_plan( numPoints/2, FFTW_FORWARD, FFTW_ESTIMATE );
            fftw_one( plan, (fftw_complex *)pWave, tmp1);
            fftw_destroy_plan(plan);
            for(i=0; i < numPoints/4; i++)
            {
                tmp2[i].re           = tmp1[i].re/((double)numPoints/2.0);
                tmp2[i].im           = tmp1[i].im/((double)numPoints/2.0);
                tmp2[newSize/2-1-i].re = tmp1[numPoints/2-1-i].re/((double)numPoints/2.0);
                tmp2[newSize/2-1-i].im = tmp1[numPoints/2-1-i].im/((double)numPoints/2.0);
            }
            plan = fftw_create_plan( newSize/2, FFTW_BACKWARD, FFTW_ESTIMATE|FFTW_IN_PLACE );
            fftw_one( plan, tmp2,NULL);
            fftw_destroy_plan(plan);
			if ( tmp1 != NULL )
			{
				delete [] tmp1;
				tmp1 = NULL;
			}
        }
        else
        {
            fftw_real  *tmp1,*tmp2;
            if( !( tmp1 = new fftw_real [numPoints] ) )
            {
                AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
                return status;
            }  
            rfftw_plan  plan = rfftw_create_plan( numPoints, FFTW_FORWARD, FFTW_ESTIMATE );
            rfftw_one( plan, (fftw_real*)pWave, tmp1);
            rfftw_destroy_plan(plan);
            if( !( tmp2 = new fftw_real [newSize]) )
            {
				if ( tmp1 != NULL )
				{
					delete [] tmp1;
					tmp1 = NULL;
				}
                AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
                return status;
            }
            memset(tmp2, 0, sizeof(double) * newSize);
            for(i=0; i < numPoints/2; i++)
            {
                tmp2[i] = (double)tmp1[i]/(double)numPoints;
                tmp2[newSize-1-i] = (double)tmp1[numPoints-1-i]/(double)numPoints;
            }
            plan = rfftw_create_plan( newSize, FFTW_BACKWARD, FFTW_ESTIMATE );
            rfftw_one( plan, tmp2, (fftw_real*)newWaveArr );
            rfftw_destroy_plan(plan);
			if ( tmp1 != NULL )
			{
				delete [] tmp1;
				tmp1 = NULL;
			}
			if ( tmp2 != NULL )
			{
				delete [] tmp2;
				tmp2 = NULL;
			}
        }
        pWave = newWaveArr; 
    }

	if(scale && hwIntpRatio)
	{
		AwgHsbArray dummy;
		USHORT outputSpacing = 1;
		if(bcomplex)
		{
			//double *tmpPwave = (double *)pWave;
			ULONG newLen = newSize * hwIntpRatio; 
			//this newLen is the len of both real and im
			//we want to do real and im separately
			newLen /= 2;
			//double *inWave           = new double[newSize/2];
			//double *zeroStuffedWave  = new double[newLen];

			AwgHsbArray stage1WaveReal;      
			AwgHsbArray stage1WaveIm;
			AwgHsbArray stage2WaveReal;
			AwgHsbArray stage2WaveIm;
                
			ULONG tmpLen = newLen;
			if (hwIntpRatio == 4)
			{
				tmpLen /= 2;
				if(stage1WaveReal.MemAlloc(tmpLen) == -1)
				{
					status = AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
					return status; 
				}
				if(stage1WaveIm.MemAlloc(tmpLen) == -1)
				{
					status = AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
					return status; 
				}
				if(stage2WaveReal.MemAlloc(newLen) == -1)
				{
					status = AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
					return status; 
				}
				if(stage2WaveIm.MemAlloc(newLen) == -1)
				{
					status = AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
					return status; 
				}
			}
			else
			{
				if(stage1WaveReal.MemAlloc(newLen) == -1)
				{
					status = AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
					return status; 
				}
				if(stage1WaveIm.MemAlloc(newLen) == -1)
				{
					status = AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
					return status; 
				}
			}

			AwgHsbArray *stage1OutPtr = &stage1WaveReal;
			AwgHsbArray *stage2OutPtr = &stage2WaveReal;
			USHORT inc1=0, inc2=2;                    // real component of array; start at 0  and every other location
               
			//loop 2 times, one for real and the other is for im
			for(int ii = 0; ii < 2; ii++)
			{
				UpSampleAndFir((double*)pWave, dummy, newSize/2, inc1, inc2, *stage1OutPtr, tmpLen, outputSpacing);
				if(hwIntpRatio == 4)
					UpSampleAndFir(NULL, *stage1OutPtr, tmpLen, 0, 1, *stage2OutPtr, newLen, 1);
				stage1OutPtr = &stage1WaveIm;
				stage2OutPtr = &stage2WaveIm;

				inc1 = 1;  inc2 = 2;    // imaginary component; start at 1 and every other location
			}
    
			//scaling if neccessary
			if (hwIntpRatio == 4)
			{
				for (i = 0; i < newLen; i++)
				{
					double I = stage2WaveReal[i];
					double Q = stage2WaveIm[i];
					val = sqrt(I*I + Q*Q);
					if(val > maxVal)
					  maxVal = val;
				}
			}
			else
			{
				for (i = 0; i < newLen/2; i++)
				{
					double I = stage1WaveReal[i];
					double Q = stage1WaveIm[i];
					val = sqrt(I*I + Q*Q);
					if(val > maxVal)
					  maxVal = val;
				}
			}

			if(maxVal > 1.0)
			{
				maxVal /= 0.997;
				for (i = 0; i < newSize; i++)
					((double*)pWave)[i] /= maxVal;
				scaleVal = maxVal;
			}
		}
		else
		{
			//find the max val of the interpolated waveform or the original waveform if only hw interpolation 
			for (i = 0; i < newSize; i++ )
			{
				if((val = fabs(((double*)pWave)[i])) > maxVal)
				{
				   maxVal = val;
				}
			}
			if(maxVal > 1.0)
			{
				for (i = 0; i < newSize; i++)
				{
					((double*)pWave)[i] /= maxVal;
				}
			}

			//scaling the waveform based on the hw interpolation
			//up sample the original (only for hw interpolation) waveform or the sw interpolated waveform
			
			ULONG newLen = newSize * hwIntpRatio;
			AwgHsbArray outWave;
			AwgHsbArray outWave2;

			//zero pad and FIR
			ULONG tmpLen = newLen;
			if(hwIntpRatio == 4)
			{
				tmpLen /= 2;
				outputSpacing = 2;

				if(outWave.MemAlloc(newLen) == -1)
				{
					status = AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
					return status; 
				}

				if(outWave2.MemAlloc(newLen) == -1)
				{
					status = AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
					return status; 
				}
			}
			else
			{
				if(outWave.MemAlloc(newLen) == -1)
				{
					status = AwgHsbDriverError("LoadWaveName","Error Allocating Memory");    
					return status; 
				}
			}
			UpSampleAndFir((double *)pWave, dummy, newSize, 0, 1, outWave, tmpLen, 1);
			if(hwIntpRatio == 4)
			{
				UpSampleAndFir(NULL, outWave, tmpLen, 0, 1, outWave2, newLen, 1);

				//scaling if neccessary
				for (i = 0; i < newLen; i++ )
				{
					if((val = fabs(outWave2[ i ])) > maxVal)
					{
					   maxVal = val;
					}
				}
			}
			else
			{
				//scaling if neccessary
				for (i = 0; i < tmpLen; i++ )
				{
					if((val = fabs(outWave[ i ])) > maxVal)
					{
					   maxVal = val;
					}
				}
			}

			if(maxVal > 1.0)
			{
				for (i = 0; i < newSize; i++)
				{
					((double*)pWave)[i] /= maxVal;
				}
				scaleVal = maxVal;
			}
		}
	}
	dataSize	= newSize;
	IntpRatioSW = swIntpRatio;
	IntpRatioHW = hwIntpRatio;
	dacClkRate	= dacRate;
	scaleFactor = scaleVal;
	*ptrWave	= pWave;

#if 0
	printf( "\t #### AwgHsbGetWaveformScalar : GetScalar Wave  %-20s : slot %2d pin %d :: size %4d swRatio %d hwRatio %d dacRate %.4f MHz :: scaleVal %.8f  max %.8f\n", 
			waveName, slot, pin, dataSize, IntpRatioSW, IntpRatioHW, dacClkRate / 1.0e6, scaleFactor, maxVal );
#endif

    return	status;
}


IDRIVERS_API STISTATUS AwgHsbLoadScaledWaveform(UINT slot, UINT pin, const char *waveName, BOOL bcomplex, double *waveData,
																		ULONG dataSize, UINT IntpRatioSW, UINT IntpRatioHW, double dacClkRate, double scaleFactor )
{
    UINT			address;
    STISTATUS	    status = STISTATUS_ERROR;
    StiAwgHsbBoard	*board = NULL;
    if ( ! ValidSlot( slot,"AwgHsbLoadScaledWaveform", &board ) )
    {
        FuncErrorMessage ("AwgHsbLoadScaledWaveform");
        return status;
    }

#if 0
	printf( "\t ####  AwgHsbLoadScaledWaveform : LoadScalar Wave %-20s : slot %2d pin %d :: size %4d swRatio %d hwRatio %d dacRate %.4f MHz :: scaleVal %.8f\n", 
			waveName, slot, pin, dataSize, IntpRatioSW, IntpRatioHW, dacClkRate / 1.0e6, scaleFactor );
#endif

    try
    {
        address = board->AddWaveform( pin, waveName, dataSize, IntpRatioSW, IntpRatioHW, dacClkRate, bcomplex, scaleFactor );
    }
    catch (char *str)
    {
        address = AWGHSB_MEM_SIZE;
        status = AwgHsbDriverError("AwgHsbLoadScaledWaveform","Exception Thrown from %s",str);
    }
    if (address < AWGHSB_MEM_SIZE)
    {
		status = LoadWaveform( slot, pin, address, dataSize, bcomplex, waveData, waveData, TRUE );
    }
    else
        status = AwgHsbDriverError("AwgHsbLoadScaledWaveform","Cannot load waveform %s for %d points, Allocation Error",waveName, dataSize);

    return status;
}
//
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////

STISTATUS AwgHsbUnloadWaveName(UINT slot, UINT pin, const char *waveName)
{
    StiAwgHsbBoard  *board = NULL;

    if (!ValidSlot(slot,"AwgHsbUnloadWaveName",&board) ||
        !AwgHsbValueInRange((UINT)strlen(waveName),NAMELEN_MIN,NAMELEN_MAX,"AwgHsbUnloadWaveName",STR_IDX_NAME) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_2,"AwgHsbUnloadWaveName",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbUnloadWaveName");   
        return STISTATUS_ERROR;
    }

    if (board->DeleteWaveform(pin,waveName))
        return STISTATUS_OK;
    else
        return AwgHsbDriverError("AwgHsbUnloadWaveName","Wave Name \"%s\" Not In List, Slot %d, Ch %d",waveName,slot,pin);

}


STISTATUS AwgHsbUnloadSequence(UINT slot, UINT pin, const char *sequenceName)
{
    StiAwgHsbBoard  *board = NULL;

    if (!ValidSlot(slot,"AwgHsbUnloadSequence",&board) ||
        !AwgHsbValueInRange((UINT)strlen(sequenceName),NAMELEN_MIN,NAMELEN_MAX,"AwgHsbUnloadSequence",STR_IDX_NAME) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_2,"AwgHsbUnloadSequence",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbUnloadSequence");   
        return STISTATUS_ERROR;
    }

    if (board->DeleteSequence(pin,sequenceName))
        return STISTATUS_OK;
    else
        return AwgHsbDriverError("AwgHsbUnloadSequence","Sequence \"%s\" Not In List, Slot %d, Ch %d",sequenceName,slot,pin);

}




void AwgHsbSyncBusDirectionControl (UINT slot, SYNCBUS_LINE line, UINT direction)
{
    STEPREG     regRcv;
    STEPREG     regDrv;
    STEPREG     mask;

    regRcv = GetShadowedRegister (slot, AWGHSB_SYN_INT_RCV + calculateFwOffset(slot,0,AWGHSB_SYN_NEW_FW_OFFSET));
    regDrv = GetShadowedRegister (slot, AWGHSB_SYN_INT_DRV + calculateFwOffset(slot,0,AWGHSB_SYN_NEW_FW_OFFSET));
    // First program the backplane transceiver direction control register
    // read the current state of the syncbus xcvr direction 
    mask = (1<<line);
    if (direction == AWGHSB_SYNC_RECEIVE)
    {
        regRcv |=  mask;	 //  set to receive
        regDrv &= ~mask;
    }
    else if(direction == AWGHSB_SYNC_DRIVE)
    {
        regRcv &=  ~mask;        //  clear to drive    
        regDrv |= mask;
        	 
    }
    else
    {
        regDrv &= ~mask;//disable
        regRcv &= ~mask; //disable
    }
    //program the receive side
    WriteRegister (slot, AWGHSB_SYN_INT_RCV + calculateFwOffset(slot,0,AWGHSB_SYN_NEW_FW_OFFSET), regRcv);
    WriteRegister (slot, AWGHSB_SYN_EXT_RCV + calculateFwOffset(slot,0,AWGHSB_SYN_NEW_FW_OFFSET), regRcv);
    //program the drive side
    WriteRegister (slot, AWGHSB_SYN_INT_DRV + calculateFwOffset(slot,0,AWGHSB_SYN_NEW_FW_OFFSET), regDrv);
    WriteRegister (slot, AWGHSB_SYN_EXT_DRV + calculateFwOffset(slot,0,AWGHSB_SYN_NEW_FW_OFFSET), regDrv);	

    PhxXAdapterUtils::controlSync(slot, line, direction==AWGHSB_SYNC_RECEIVE, direction!=AWGHSB_SYNC_DISABLE);
}

static int GetPinNumber (UINT slot, UINT pin)
{
    StiAwgHsbBoard* testHeadBoard = AwgHsbGetTestHeadBoard (slot);
    if (testHeadBoard)
        return testHeadBoard->GetShadowPtr()->GetPinNumber(pin);
    return 0;
}

static const char* syncSlaveMode[5] = 
{
    "Start",
    "Stop",
    "Single Step",
    "Trigger",
    "Disc"
};

static void SyncBusConnection (UINT slot, UINT pin, int mode, SYNCBUS_LINE line)
{
    char text[64];
    int pinNumber = GetPinNumber (slot, pin);
    SyncBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_AWGHSB;
    sprintf (text, "AWGHSB%d, %s", pinNumber, syncSlaveMode[mode]);
    connection.master = FALSE;
    connection.slave  = TRUE;
    connection.usageMode = mode;
    connection.pinName[0] = '\0';
    if (pinNumber > 0)
        strncpy (connection.pinName, text, PIN_NAME_LENGTH);
    if (mode == 4)
    {   // API does not tell you which one.
        SbaRemoveSyncBusConnection (slot, SYNCBUS_LINE_1, connection);
        SbaRemoveSyncBusConnection (slot, SYNCBUS_LINE_2, connection);
        SbaRemoveSyncBusConnection (slot, SYNCBUS_LINE_3, connection);
        SbaRemoveSyncBusConnection (slot, SYNCBUS_LINE_4, connection);
        SbaRemoveSyncBusConnection (slot, SYNCBUS_LINE_5, connection);
        SbaRemoveSyncBusConnection (slot, SYNCBUS_LINE_6, connection);
        SbaRemoveSyncBusConnection (slot, SYNCBUS_LINE_7, connection);
        SbaRemoveSyncBusConnection (slot, SYNCBUS_LINE_8, connection);
    }
    else
        SbaAddSyncBusConnection    (slot, line, connection);
}

STISTATUS AwgHsbConnectSyncTrigger (UINT slot, UINT pin, AWGHSB_SYNC_CONNECT syncCon, SYNCBUS_LINE syncLine)
{
    STISTATUS            status = STISTATUS_ERROR;
    StiAwgHsbShadow     *shadow;
    USHORT               regVal = 0;
    StiAwgHsbBoard      *board;

    if (!ValidSlot(slot,"AwgHsbConnectSyncTrigger",&board)||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbConnectSyncTrigger",STR_IDX_PIN)||
        !AwgHsbValueInRange(syncLine,SYNCBUS_LINE_1,SYNCBUS_LINE_8,"AwgHsbConnectSyncTrigger",STR_IDX_SBUS_LINE)||
        !AwgHsbValueInRange(syncCon,AWGHSB_SYNC_START,AWGHSB_SYNC_TRIGGER,"AwgHsbConnectSyncTrigger",STR_IDX_SBUS_CON))

    {
        FuncErrorMessage ("AwgHsbConnectSyncTrigger");
        return status;
    }

    if (pin == AWGHSB_CHAN_DUAL) 
    {
        status =  AwgHsbConnectSyncTrigger(slot, AWGHSB_CHAN_1, syncCon, syncLine);
        if(status == STISTATUS_OK)
            status = AwgHsbConnectSyncTrigger(slot, AWGHSB_CHAN_2, syncCon, syncLine);
        return status;
    }
    UINT ver = AwgHsbGetVerNum(slot);
    shadow = AwgHsbGetShadow(slot);
    AwgHsbSyncBusDirectionControl (slot, syncLine, AWGHSB_SYNC_RECEIVE);
    SyncBusConnection (slot, pin, syncCon, syncLine);
    if(ver <= 2 && !AwgHsbIsSwgHsb(slot))
    {
        if(syncCon == AWGHSB_SYNC_TRIGGER)
        {
            WriteRegister(slot, AWGHSB_DSP_START_SYNL + MEM_ADR_OFFSET(pin), syncLine);
            WriteRegister(slot, AWGHSB_DSP_STOP_SYNL  + MEM_ADR_OFFSET(pin), syncLine);
            WriteRegister(slot, AWGHSB_DSP_TRIG_SYNL  + MEM_ADR_OFFSET(pin), syncLine);

        }
        else if(syncCon == AWGHSB_SYNC_START)
            WriteRegister(slot, AWGHSB_DSP_START_SYNL + MEM_ADR_OFFSET(pin), syncLine);
        else if(syncCon == AWGHSB_SYNC_STOP)
            WriteRegister(slot, AWGHSB_DSP_STOP_SYNL + MEM_ADR_OFFSET(pin), syncLine);
        else if(syncCon == AWGHSB_SYNC_NEXT && AwgHsbIsSwgHsb(slot))
        {
            AwgHsbDriverError("AwgHsbConnectSyncTrigger", "This Instrument Does Not Support This Option");
            return STISTATUS_ERROR;
        }
        else //syncCon == AWGHSB_SYNC_SINGLESTEP
            WriteRegister(slot, AWGHSB_DSP_TRIG_SYNL + MEM_ADR_OFFSET(pin), syncLine);
    }
    else
    {
        if(syncCon == AWGHSB_SYNC_TRIGGER)
        {
            WriteRegister(slot, AWGHSB_SEQDMA_SYN_SEL_ARM + SEQDMA_ADR_OFFSET(pin), syncLine);
            regVal = syncLine;
            if(AwgHsbIsSwgHsb(slot))
                regVal |= syncLine << 4;
            WriteRegister(slot, AWGHSB_SEQDMA_SYN_SEL_STOP + SEQDMA_ADR_OFFSET(pin), regVal);
            if(shadow->GetTrigger(pin, AWGHSB_STOP_MUX) == AWGHSB_TRIGGER_SYNC)
                SetBits(slot, AWGHSB_SEQDMA_SYN_ARM_STOP_ENA + SEQDMA_ADR_OFFSET(pin), 0x4);
            ClearAndSetBits(slot, AWGHSB_DSPDAT_SYN_TRIG_ENA + DSPDAT_ADR_OFFSET(pin), 0x7, syncLine);
        }
        else if(syncCon == AWGHSB_SYNC_START)
            WriteRegister(slot, AWGHSB_SEQDMA_SYN_SEL_ARM + SEQDMA_ADR_OFFSET(pin), syncLine);
        else if(syncCon == AWGHSB_SYNC_STOP)
        {
            ClearAndSetBits(slot, AWGHSB_SEQDMA_SYN_SEL_STOP + SEQDMA_ADR_OFFSET(pin),0x7,syncLine );
            if(shadow->GetTrigger(pin, AWGHSB_STOP_MUX) == AWGHSB_TRIGGER_SYNC)
                SetBits(slot, AWGHSB_SEQDMA_SYN_ARM_STOP_ENA + SEQDMA_ADR_OFFSET(pin), 0x4);
        }
        else if(syncCon == AWGHSB_SYNC_NEXT)
        {
            if(!AwgHsbIsSwgHsb(slot))
            {
                AwgHsbDriverError("AwgHsbConnectSyncTrigger", "This Instrument Does Not Support This Option");
                return STISTATUS_ERROR;
            }
            ClearAndSetBits(slot, AWGHSB_SEQDMA_SYN_SEL_STOP + SEQDMA_ADR_OFFSET(pin),0x70,  syncLine << 4);
        }
        else //syncCon == AWGHSB_SYNC_SINGLESTEP
            ClearAndSetBits(slot, AWGHSB_DSPDAT_SYN_TRIG_ENA + DSPDAT_ADR_OFFSET(pin), 0x7, syncLine);
    }

    
    shadow->SetSyncCon(pin,syncCon, syncLine);    
    status = STISTATUS_OK;
    return status;
}

static BOOL IsOkToDisable(UINT slot, UINT pin, AWGHSB_SYNC_CONNECT syncCon)
{
    StiAwgHsbShadow  *shadow = AwgHsbGetShadow(slot);
    BOOL okToDisable = TRUE;
    SYNCBUS_LINE line = shadow->GetSyncCon(pin, syncCon); 
    //UINT otherChan = (pin%AWGHSB_CHAN_2) * 2;
    UINT otherChan = (pin == AWGHSB_CHAN_1) ? AWGHSB_CHAN_2: AWGHSB_CHAN_1;

    for(int k = 0; k < AWGHSB_SYNC_TRIGGER; k++)
    {
        SYNCBUS_LINE otherLine = shadow->GetSyncCon(otherChan,(AWGHSB_SYNC_CONNECT)k); 
        //if both channels on the same board are connected to the same line, then don't 
        //disconnect the transceiver
        if(line == otherLine)
        {
            okToDisable = FALSE;
            break;
        }
    }

    return okToDisable;
}
// Connect input to channel, set range, filter
STISTATUS AwgHsbDisconnectSyncTrigger (UINT slot, UINT pin, AWGHSB_SYNC_CONNECT syncCon)
{
    STISTATUS            status = STISTATUS_ERROR;
    StiAwgHsbShadow     *shadow;
    //USHORT               regVal = 0;
    StiAwgHsbBoard      *board;

    if (!ValidSlot(slot,"AwgHsbDisconnectSyncTrigger",&board)||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbDisconnectSyncTrigger",STR_IDX_PIN))

    {
        FuncErrorMessage ("AwgHsbDisconnectSyncTrigger");
        return status;
    }

    if (pin == AWGHSB_CHAN_DUAL) 
    {
        status =  AwgHsbDisconnectSyncTrigger(slot, AWGHSB_CHAN_1, syncCon);
        if(status == STISTATUS_OK)
            status = AwgHsbDisconnectSyncTrigger(slot, AWGHSB_CHAN_2, syncCon);
        return status;
    }

    UINT ver     = AwgHsbGetVerNum(slot);
    //Take this out because this will disable both channels
    //AwgHsbSyncBusDirectionControl (slot, (SYNCBUS_LINE) 0, AWGHSB_SYNC_DISABLE); //Disable does not care syncline argument
    shadow = AwgHsbGetShadow(slot);
    if(syncCon == AWGHSB_SYNC_TRIGGER)
    {
        
        for(int j = 0; j < AWGHSB_SYNC_TRIGGER; j++)
        {
            SYNCBUS_LINE line = shadow->GetSyncCon(pin, (AWGHSB_SYNC_CONNECT)j);
            if(line != SYNCBUS_LINE_DISABLED && IsOkToDisable(slot, pin, (AWGHSB_SYNC_CONNECT)j))
            {
                AwgHsbSyncBusDirectionControl (slot, line, AWGHSB_SYNC_DISABLE); 
                SyncBusConnection (slot, pin, 4, line);
            }
        }
    }
    else if(syncCon == AWGHSB_SYNC_START)
    {
        
        SYNCBUS_LINE line = shadow->GetSyncCon(pin, syncCon); 
        if (line != shadow->GetSyncCon(pin, AWGHSB_SYNC_STOP) && line != shadow->GetSyncCon(pin, AWGHSB_SYNC_SINGLESTEP))
            if(line != SYNCBUS_LINE_DISABLED && IsOkToDisable(slot, pin, syncCon))
            {
                AwgHsbSyncBusDirectionControl (slot, line, AWGHSB_SYNC_DISABLE); 
                SyncBusConnection (slot, pin, 4, line);
            }
    }
    else if(syncCon == AWGHSB_SYNC_STOP)
    {
        
        SYNCBUS_LINE line = shadow->GetSyncCon(pin, syncCon); 
        if (line != shadow->GetSyncCon(pin, AWGHSB_SYNC_START) && line != shadow->GetSyncCon(pin, AWGHSB_SYNC_SINGLESTEP))
            if(line != SYNCBUS_LINE_DISABLED && IsOkToDisable(slot, pin, syncCon))
            {
                AwgHsbSyncBusDirectionControl (slot, line, AWGHSB_SYNC_DISABLE); 
                SyncBusConnection (slot, pin, 4, line);
            }
    }
    else if(syncCon == AWGHSB_SYNC_SINGLESTEP)
    {
        
        SYNCBUS_LINE line = shadow->GetSyncCon(pin, syncCon); 
        if (line != shadow->GetSyncCon(pin, AWGHSB_SYNC_START) && line != shadow->GetSyncCon(pin, AWGHSB_SYNC_STOP))
            if(line != SYNCBUS_LINE_DISABLED && IsOkToDisable(slot, pin, syncCon))
            {
                AwgHsbSyncBusDirectionControl (slot, line, AWGHSB_SYNC_DISABLE); 
                SyncBusConnection (slot, pin, 4, line);
            }
    }
    if(ver <= 2 && !AwgHsbIsSwgHsb(slot))
    {
        if(syncCon == AWGHSB_SYNC_TRIGGER)
        {
            
            WriteRegister(slot, AWGHSB_DSP_START_SYNL + MEM_ADR_OFFSET(pin), 0);
            WriteRegister(slot, AWGHSB_DSP_STOP_SYNL + MEM_ADR_OFFSET(pin), 0);
            WriteRegister(slot, AWGHSB_DSP_TRIG_SYNL + MEM_ADR_OFFSET(pin), 0);
        }
        else if(syncCon == AWGHSB_SYNC_START)
            WriteRegister(slot, AWGHSB_DSP_START_SYNL + MEM_ADR_OFFSET(pin), 0x0000);
        else if(syncCon == AWGHSB_SYNC_NEXT)
        {
                AwgHsbDriverError("AwgHsbConnectSyncTrigger", "This Instrument Does Not Support This Option");
                return STISTATUS_ERROR;
        }
        else if(syncCon == AWGHSB_SYNC_STOP)
            WriteRegister(slot, AWGHSB_DSP_STOP_SYNL + MEM_ADR_OFFSET(pin),  0x0000);
        else //syncCon == AWGHSB_SYNC_SINGLESTEP
            WriteRegister(slot, AWGHSB_DSP_TRIG_SYNL + MEM_ADR_OFFSET(pin), 0);
    }
    else
    {
        if(syncCon == AWGHSB_SYNC_TRIGGER)
        {
            //disconnect sync line
            WriteRegister(slot, AWGHSB_SEQDMA_SYN_SEL_ARM + SEQDMA_ADR_OFFSET(pin), 0);
            WriteRegister(slot, AWGHSB_SEQDMA_SYN_SEL_STOP + SEQDMA_ADR_OFFSET(pin), 0);
            //disable sync mode
            WriteRegister(slot, AWGHSB_SEQDMA_SYN_ARM_STOP_ENA + SEQDMA_ADR_OFFSET(pin), 0);    
            //disconnect line and disable trig
            WriteRegister(slot, AWGHSB_DSPDAT_SYN_TRIG_ENA + DSPDAT_ADR_OFFSET(pin), 0);
        }
        else if(syncCon == AWGHSB_SYNC_START)
        {
            //disconnect line
            WriteRegister(slot, AWGHSB_SEQDMA_SYN_SEL_ARM + SEQDMA_ADR_OFFSET(pin) , 0x0000);
            //disable sync mode
            ClearBits(slot,AWGHSB_SEQDMA_SYN_ARM_STOP_ENA + SEQDMA_ADR_OFFSET(pin), 0x8); 
        }
        else if(syncCon == AWGHSB_SYNC_NEXT)
        {
            if(AwgHsbIsSwgHsb(slot))
            {
                //disconnect line
                ClearBits(slot, AWGHSB_SEQDMA_SYN_SEL_STOP + SEQDMA_ADR_OFFSET(pin), 0x70);
                //disable sync mode
                ClearBits(slot, AWGHSB_SEQDMA_SYN_ARM_STOP_ENA + SEQDMA_ADR_OFFSET(pin), 0x8);
            }
            else
            {
                AwgHsbDriverError("AwgHsbDisconnectSyncTrigger", "This Instrument Does Not Support This Option");
                return STISTATUS_ERROR;
            }
        }
        else if(syncCon == AWGHSB_SYNC_STOP)
        {
            //disconnect lines
            ClearBits(slot, AWGHSB_SEQDMA_SYN_SEL_STOP + SEQDMA_ADR_OFFSET(pin), 0x7);
            //disable mode
            ClearBits(slot, AWGHSB_SEQDMA_SYN_ARM_STOP_ENA + SEQDMA_ADR_OFFSET(pin), 0x4);
        }
        else //syncCon == AWGHSB_SYNC_SINGLESTEP
            WriteRegister(slot, AWGHSB_DSPDAT_SYN_TRIG_ENA + DSPDAT_ADR_OFFSET(pin), 0);

    }
    
    shadow->SetSyncCon(pin,syncCon, SYNCBUS_LINE_DISABLED);
    status = STISTATUS_OK;
    return status;
}

struct abusConnectInfo
{
    UINT mask;
    const char* description;
};

static abusConnectInfo connectMode[AWGHSB_CONN_MAX + 1] = 
{
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0001, "Single Pos",
    0x0004, "Single Neg",
    0x0005, "Differential",
    0x0003, "Single Pos Kelvin",
    0x000C, "Single Neg Kelvin",
    0x000F, "Differential Kelvin",
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0001, "Single Pos A DUT",
    0x0004, "Single Neg A DUT",
    0x0005, "Differential A DUT",
    0x0001, "Single Pos B DUT",
    0x0004, "Single Neg B DUT",
    0x0005, "Differential B DUT",
    0x0003, "Single Pos A DUT Kelvin",
    0x000C, "Single Neg A DUT Kelvin",
    0x000F, "Differential A DUT Kelvin",
    0x0003, "Single Pos B DUT Kelvin",
    0x000C, "Single Neg B DUT Kelvin",
    0x000F, "Differential B DUT Kelvin",
    0x0000, ""
};

static void AnalogBusConnection (UINT slot, UINT pin, AWGHSB_CONN_TYPE mode)
{
    char text[64];
    int pinNumber = GetPinNumber (slot, pin);
    AnalogBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_AWGHSB;
    sprintf (text, "AWGHSB%d, %s", pinNumber, connectMode[mode].description);
    connection.pinName[0] = '\0';
    if (pinNumber > 0)
        strncpy (connection.pinName, text, PIN_NAME_LENGTH);
    SbaRemoveAnalogBusConnection (slot, ABUS_LINE_1, connection);
    SbaRemoveAnalogBusConnection (slot, ABUS_LINE_2, connection);
    SbaRemoveAnalogBusConnection (slot, ABUS_LINE_3, connection);
    SbaRemoveAnalogBusConnection (slot, ABUS_LINE_4, connection);
    if (connectMode[mode].mask & 0x0001)
        SbaAddAnalogBusConnection (slot, ABUS_LINE_1, connection);
    if (connectMode[mode].mask & 0x0002)
        SbaAddAnalogBusConnection (slot, ABUS_LINE_2, connection);
    if (connectMode[mode].mask & 0x0004)
        SbaAddAnalogBusConnection (slot, ABUS_LINE_3, connection);
    if (connectMode[mode].mask & 0x0008)
        SbaAddAnalogBusConnection (slot, ABUS_LINE_4, connection);
}

STISTATUS AwgHsbConnect (UINT slot, UINT pin,AWGHSB_CONN_TYPE connection,double range,AWGHSB_FILTER filter, BOOL external_offset, BOOL user_coax, BOOL sys_coax, BOOL cal_coax)
{

    STISTATUS	          status = STISTATUS_ERROR;
    StiAwgHsbBoard       *board;
    StiAwgHsbShadow      *shadow;
    float                 shadowedOffset;
    AWGHSB_OFFSET_TYPE    reference;

    if (!ValidSlot(slot,"AwgHsbConnect",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbConnect",STR_IDX_PIN) ||
        !AwgHsbValueInRange(filter,AWGHSB_FILTER_100MHZ,AWGHSB_FILTER_NO_CHANGE,"AwgHsbConnect",STR_IDX_FILTER))

    {
        FuncErrorMessage ("AwgHsbConnect");
        return status;
    }

    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbConnect(slot,AWGHSB_CHAN_1,connection, range, filter,external_offset,user_coax,sys_coax,cal_coax);
        if (status == STISTATUS_OK)
            status = AwgHsbConnect(slot,AWGHSB_CHAN_2,connection, range, filter,external_offset,user_coax,sys_coax,cal_coax);
        return status;
    }
    shadow = board->GetShadowPtr();
    shadow->SetConnection(pin,connection);
    AnalogBusConnection (slot, pin, connection);
        
    //parametric connect, no connection to DAC
    if (connection >= AWGHSB_CONN_DUT_SE_P_A_ABUS_1 && 
        connection <= AWGHSB_CONN_DUT_DIFF_B_ABUS_1_3_KELVIN)
        range = AWGHSB_RANGE_NONE;
    
    // all functions accept dual channel argument
    status = AwgHsbSetFilter(slot,pin,filter,TRUE);
    if(status == STISTATUS_OK)
    {
        status = AwgHsbSetOutputConnect(slot,pin,connection, external_offset, user_coax, sys_coax, cal_coax);
        if(status == STISTATUS_OK)
        {
            status =AwgHsbSetRange(slot,pin,range,FALSE);
            reference = shadow->GetReference(pin);
            if (reference == AWGHSB_OFFSET_DAC)
            {
                shadowedOffset = shadow->GetOffsetDac(pin);
                status = AwgHsbSetOffsetReference(slot,pin,AWGHSB_OFFSET_DAC, shadowedOffset); 
            }
        }
    }

    return status;
}

STISTATUS AwgHsbSetOutputConnect (UINT slot, UINT pin, AWGHSB_CONN_TYPE connect, BOOL external_offset, BOOL user_coax, BOOL sys_coax, BOOL cal_coax)
{
static const STEPREG  AWGHSB_CONNECT_BITS[AWGHSB_CONN_MAX] = { 0x00, 0x01, 0x02, 0x03, 0x08, 0x10, 0x18, 
                                                               0x40, 0x80, 0xC0, 0x40, 0x80, 0xC0, 0x40, 
                                                               0x80, 0xC0, 0x00, 0x00, 0x00, 0x41, 0x82, 
                                                               0xC3, 0x48, 0x90, 0xD8, 0x41, 0x82, 0xC3,
                                                               0x48, 0x90, 0xD8};

static const STEPREG  AWGHSB_ABUS_CONNECT_BITS[AWGHSB_CONN_MAX] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
                                                                    0x1, 0x2, 0x3, 0x1, 0x2, 0x3, 0x0, 
                                                                    0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x2, 
                                                                    0x3, 0x1, 0x2, 0x3, 0x1, 0x2, 0x3,
                                                                    0x1, 0x2, 0x3 };

static const STEPREG  AWGHSB_ABUS_SENSE_BITS[AWGHSB_CONN_MAX] =   { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
                                                                    0x0, 0x1, 0x2, 0x3, 0x0, 0x0, 0x0, 0x0, 0x0, 
                                                                    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x2, 
                                                                    0x3,0x1, 0x2, 0x3 };

    STEPREG          regVal;
    STISTATUS        status = STISTATUS_ERROR;
    StiAwgHsbShadow *shadow;

    if (AwgHsbGetTestHeadBoard(slot)->IsRFGenIQLimit1V())
    {
        // Open SYS COAX output relay before making any connections - 171051 
        if (pin == AWGHSB_CHAN_DUAL)
        {
            status = AwgHsbOpenRelay(slot, AWGHSB_CHAN_1, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
            if (status == STISTATUS_OK)
                status = AwgHsbOpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
        }
        else
        {
            status = AwgHsbOpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
        }
    }

    if (!ValidAwgHsbSlot(slot) || 
        !AwgHsbValueInRange((AWGHSB_CONN_TYPE)connect, AWGHSB_CONN_NONE, AWGHSB_CONN_MAX,"AwgHsbSetOutputConnect",STR_IDX_CONN)|| 
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbSetOutputConnect",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbSetOutputConnect");
        return STISTATUS_ERROR;
    }
    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbSetOutputConnect(slot,AWGHSB_CHAN_1,connect,external_offset,user_coax,sys_coax,cal_coax);
        if (status == STISTATUS_OK)
            status = AwgHsbSetOutputConnect(slot,AWGHSB_CHAN_2,connect,external_offset,user_coax,sys_coax,cal_coax);
        return status;
    }

    shadow = AwgHsbGetShadow(slot);
    if((connect < AWGHSB_CONN_CAL_SE_P) || (connect > AWGHSB_CONN_CAL_DIFF))
    {
        if(external_offset || connect == AWGHSB_CONN_NONE)
            regVal = AWGHSB_CONNECT_BITS[connect];
        else
        {
            regVal = GetShadowedRegister(slot,AWGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin) + calculateFwOffset(slot,0,AWGHSB_CPLD_NEW_FW_OFFSET));
            regVal &= (AWGHSB_DUT_RLY_REF_A | AWGHSB_DUT_RLY_REF_A); //leave the offset ref untouched
            regVal |= AWGHSB_CONNECT_BITS[connect];
        }
        AwgHsbWriteCpldRegister(slot,AWGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin), regVal);

        shadow->SetUserCoax(pin, FALSE);
        shadow->SetSystemCoax(pin, FALSE);
        shadow->SetCalCoax(pin, FALSE);
	
        if(connect == AWGHSB_CONN_NONE)
        {
            AwgHsbWriteCpldRegister(slot, AWGHSB_COAX_SEL_RLY + CPLD_ADR_OFFSET(pin), 0);
        }
        else
        {   
            regVal = 0;
            if(connect == AWGHSB_CONN_COAX_CAL || cal_coax)
            {
                if(pin == AWGHSB_CHAN_1)
                {
                    //disconnect channel 2
                    regVal = GetShadowedRegister(slot,AWGHSB_COAX_SEL_RLY + CPLD_ADR_OFFSET(AWGHSB_CHAN_2) + calculateFwOffset(slot,0,AWGHSB_CPLD_NEW_FW_OFFSET));
                    regVal &= ~AWGHSB_COAX_SEL_RLY_SYS_CAL;
                    AwgHsbWriteCpldRegister(slot, AWGHSB_COAX_SEL_RLY + CPLD_ADR_OFFSET(AWGHSB_CHAN_2), regVal);
                    shadow->SetCalCoax(AWGHSB_CHAN_2, FALSE);
                }
                else
                {
                    //disconnect channel 1
                    regVal = GetShadowedRegister(slot,AWGHSB_COAX_SEL_RLY + CPLD_ADR_OFFSET(AWGHSB_CHAN_1) + calculateFwOffset(slot,0,AWGHSB_CPLD_NEW_FW_OFFSET));
                    regVal &= ~AWGHSB_COAX_SEL_RLY_SYS_CAL;
                    AwgHsbWriteCpldRegister(slot, AWGHSB_COAX_SEL_RLY + CPLD_ADR_OFFSET(AWGHSB_CHAN_1), regVal);
                    shadow->SetCalCoax(AWGHSB_CHAN_1, FALSE);
                }
                regVal = AWGHSB_COAX_SEL_RLY_SYS_CAL;
                shadow->SetCalCoax(pin, TRUE);
            }
            if(connect == AWGHSB_CONN_COAX_SYS || sys_coax)
            {
                regVal |= AWGHSB_COAX_SEL_RLY_SYS_OUT;
                shadow->SetSystemCoax(pin, TRUE);
            }
            AwgHsbWriteCpldRegister(slot, AWGHSB_COAX_SEL_RLY + CPLD_ADR_OFFSET(pin), regVal);
            if(connect == AWGHSB_CONN_COAX_USER || user_coax)
                shadow->SetUserCoax(pin, TRUE); //no user output relay, shadow the connection
                                                //The SetRange will use this info to connect range for user coax path
	}

	AwgHsbWriteCpldRegister (slot, AWGHSB_ABUS_CAL_RLY + CPLD_ADR_OFFSET(pin), AWGHSB_ABUS_CONNECT_BITS[connect]);
	AwgHsbWriteCpldRegister (slot, AWGHSB_AC_SENSE_RLY + CPLD_ADR_OFFSET(pin), AWGHSB_ABUS_SENSE_BITS[connect]);

     }
    else if(connect == AWGHSB_CONN_CAL_SE_P)
    {
        AwgHsbWriteCpldRegister(slot,AWGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin), AWGHSB_DUT_RLY_ACBUS_POS);//K8, K92
        //K18, K101 - connect CalFH+
        AwgHsbWriteCpldRegister(slot,AWGHSB_ABUS_CAL_RLY + CPLD_ADR_OFFSET(pin), AWGHSB_ABUS_CAL_RLY_FH_POS);
        //K138 - connect CalFL to GND
        AwgHsbWriteCpldRegister(slot,AWGHSB_AC_SENSE_RLY + CPLD_ADR_OFFSET(pin), AWGHSB_AC_SENSE_RLY_CAL_FL_GND);
        // Connect the comp DACs and connect the 50 Ohm load to the negative output. Disconnect the 50 Ohm load from the positive output.
        AwgHsbWriteCpldRegister(slot, AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin), (AWGHSB_COMP_RLY_DAC_POS | AWGHSB_COMP_RLY_DAC_NEG | AWGHSB_COMP_RLY_50_OHM_NEG));
    }
    else if(connect == AWGHSB_CONN_CAL_SE_N)
    {
        AwgHsbWriteCpldRegister(slot,AWGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin), AWGHSB_DUT_RLY_ACBUS_NEG);//K35, K120
        //K26, K108 - connect CalFH-
        AwgHsbWriteCpldRegister(slot,AWGHSB_ABUS_CAL_RLY + CPLD_ADR_OFFSET(pin), AWGHSB_ABUS_CAL_RLY_FH_NEG);
        //K138 - connect CalFL to GND
        AwgHsbWriteCpldRegister(slot,AWGHSB_AC_SENSE_RLY + CPLD_ADR_OFFSET(pin), AWGHSB_AC_SENSE_RLY_CAL_FL_GND);
        // Connect the comp DACs and connect the 50 Ohm load to the positive output. Disconnect the 50 Ohm load from the positive output.
        AwgHsbWriteCpldRegister(slot, AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin), (AWGHSB_COMP_RLY_DAC_POS | AWGHSB_COMP_RLY_DAC_NEG | AWGHSB_COMP_RLY_50_OHM_POS));
    }
    else if(connect == AWGHSB_CONN_CAL_DIFF)
    {
        regVal = AWGHSB_DUT_RLY_ACBUS_POS | AWGHSB_DUT_RLY_ACBUS_NEG; //K8, K92, K35, K120
        AwgHsbWriteCpldRegister(slot,AWGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin), regVal);
        regVal = AWGHSB_ABUS_CAL_RLY_FH_POS | AWGHSB_ABUS_CAL_RLY_FL_NEG;  // K18, K101, K24, K119
        AwgHsbWriteCpldRegister(slot,AWGHSB_ABUS_CAL_RLY + CPLD_ADR_OFFSET(pin), regVal);
        AwgHsbWriteCpldRegister(slot,AWGHSB_AC_SENSE_RLY + CPLD_ADR_OFFSET(pin), 0x0);  //Open K138 - disconnect CalFL from GND
        // Connect the comp DACs and disconnect the 50 Ohm loads from the positive and negative outputs.
        AwgHsbWriteCpldRegister(slot, AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin), (AWGHSB_COMP_RLY_DAC_POS | AWGHSB_COMP_RLY_DAC_NEG));
    }
    if((connect >= AWGHSB_CONN_COAX_SYS) && (connect <= AWGHSB_CONN_COAX_CAL) && sys_coax)
        connect = AWGHSB_CONN_COAX_SYS; //System coax will take dominance in term of cal factors

    shadow->SetConnection(pin,connect);
    shadow->SetAllGdtOutputRelays(pin, AWGHSB_RELAY_OPEN);
    switch(connect)
    {
    case AWGHSB_CONN_DUT_SE_P_A:
        shadow->SetGdtRelay(pin, AWGHSB_DUT_P_A_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_POS_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_NEG_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_DUT_SE_N_A:
        shadow->SetGdtRelay(pin, AWGHSB_DUT_N_A_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_POS_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_NEG_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_DUT_DIFF_A:
        shadow->SetGdtRelay(pin, AWGHSB_DUT_P_A_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_N_A_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_POS_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_NEG_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_DUT_SE_P_B:
        shadow->SetGdtRelay(pin, AWGHSB_DUT_P_B_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_POS_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_NEG_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_DUT_SE_N_B:
        shadow->SetGdtRelay(pin, AWGHSB_DUT_N_B_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_POS_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_NEG_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_DUT_DIFF_B:
        shadow->SetGdtRelay(pin, AWGHSB_DUT_P_B_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_N_B_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_POS_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_NEG_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_ABUS_SE_P:
        shadow->SetGdtRelay(pin, AWGHSB_ABUS1_P_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_POS_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_NEG_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_ABUS_SE_N:
        shadow->SetGdtRelay(pin, AWGHSB_ABUS3_N_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_POS_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_NEG_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_ABUS_DIFF:
        shadow->SetGdtRelay(pin, AWGHSB_ABUS1_P_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS3_N_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_POS_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_NEG_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_ABUS_SE_P_KELVIN:
        shadow->SetGdtRelay(pin, AWGHSB_ABUS1_P_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS2_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_POS_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_NEG_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_ABUS_SE_N_KELVIN:
        shadow->SetGdtRelay(pin, AWGHSB_ABUS3_N_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS4_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_POS_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_NEG_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_ABUS_DIFF_KELVIN:
        shadow->SetGdtRelay(pin, AWGHSB_ABUS1_P_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS2_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS3_N_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS4_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_POS_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_NEG_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_DUT_SE_P_A_ABUS_1:
        shadow->SetGdtRelay(pin, AWGHSB_DUT_P_A_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS1_P_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_DUT_SE_N_A_ABUS_3:
        shadow->SetGdtRelay(pin, AWGHSB_DUT_N_A_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS3_N_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_DUT_DIFF_A_ABUS_1_3:
        shadow->SetGdtRelay(pin, AWGHSB_DUT_P_A_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS1_P_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_N_A_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS3_N_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_DUT_SE_P_B_ABUS_1:
        shadow->SetGdtRelay(pin, AWGHSB_DUT_P_B_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS1_P_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_DUT_SE_N_B_ABUS_3:
        shadow->SetGdtRelay(pin, AWGHSB_DUT_N_B_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS3_N_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_DUT_DIFF_B_ABUS_1_3:
        shadow->SetGdtRelay(pin, AWGHSB_DUT_P_B_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS1_P_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_N_B_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS3_N_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_DUT_SE_P_A_ABUS_1_KELVIN:
        shadow->SetGdtRelay(pin, AWGHSB_DUT_P_A_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS1_P_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS2_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_DUT_SE_N_A_ABUS_3_KELVIN:
        shadow->SetGdtRelay(pin, AWGHSB_DUT_N_A_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS3_N_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS4_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_DUT_DIFF_A_ABUS_1_3_KELVIN:
        shadow->SetGdtRelay(pin, AWGHSB_DUT_P_A_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS1_P_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS2_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_N_A_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS3_N_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS4_RELAY,AWGHSB_RELAY_CLOSE);
        break;  
    case AWGHSB_CONN_DUT_SE_P_B_ABUS_1_KELVIN:
        shadow->SetGdtRelay(pin, AWGHSB_DUT_P_B_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS1_P_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS2_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_DUT_SE_N_B_ABUS_3_KELVIN:
        shadow->SetGdtRelay(pin, AWGHSB_DUT_N_B_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS3_N_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS4_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    case AWGHSB_CONN_DUT_DIFF_B_ABUS_1_3_KELVIN:
        shadow->SetGdtRelay(pin, AWGHSB_DUT_P_B_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS1_P_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS2_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_N_B_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS3_N_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_ABUS4_RELAY,AWGHSB_RELAY_CLOSE);
        break;
    default:
        break;
    }

    if(connect == AWGHSB_CONN_COAX_USER || user_coax)
        shadow->SetGdtRelay(pin, AWGHSB_USER_COAX_RELAY,AWGHSB_RELAY_CLOSE);
    if(connect == AWGHSB_CONN_COAX_SYS || sys_coax)
        shadow->SetGdtRelay(pin, AWGHSB_SYS_COAX_RELAY,AWGHSB_RELAY_CLOSE);
    if(connect == AWGHSB_CONN_COAX_CAL || cal_coax)
        shadow->SetGdtRelay(pin, AWGHSB_CAL_COAX_RELAY,AWGHSB_RELAY_CLOSE);

    if(user_coax || sys_coax || cal_coax || connect == AWGHSB_CONN_COAX_USER ||
       connect == AWGHSB_CONN_COAX_SYS || connect == AWGHSB_CONN_COAX_CAL)
    {
        shadow->SetGdtRelay(pin, AWGHSB_DUT_POS_RELAY,AWGHSB_RELAY_CLOSE);
        shadow->SetGdtRelay(pin, AWGHSB_DUT_NEG_RELAY,AWGHSB_RELAY_CLOSE);
    }
    status = STISTATUS_OK;

    if(external_offset)
    {
	AWGHSB_OFFSET_TYPE offset;
        if (connect <= AWGHSB_CONN_DUT_DIFF_A)
            offset = AWGHSB_OFFSET_DUT_A;
        else if (connect <= AWGHSB_CONN_DUT_DIFF_B)
            offset = AWGHSB_OFFSET_DUT_B;
        else 
        {
            AwgHsbDriverError("AwgHsbSetOffsetReference()","AWGHSB Slot %d, Pin %d Invalid Offset Request, Default to GND.",slot,pin);
            offset = AWGHSB_OFFSET_GND;
        }
        status = AwgHsbSetOffsetReference(slot, pin, offset,0.0);
    }
    CloseALLPhxAdaptorRly (slot);//Close Abus and Cbus relays on the X_Adaptor(for PHX system)

    return status;
}

STISTATUS AwgHsbConnectCoaxToCalBus(UINT slot, UINT pin,  AWGHSB_CONN_TYPE connect)
{
    STISTATUS    status = STISTATUS_ERROR;
    STEPREG      regVal;

    if (!ValidAwgHsbSlot(slot) || !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbConnect",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbConnectCoaxToCalBus"); 
        return status;
    }

    if(!(connect == AWGHSB_CONN_COAX_SYS || connect == AWGHSB_CONN_COAX_USER || connect == AWGHSB_CONN_NONE))
    {
        AwgHsbDriverError("AwgHsbConnectCoaxToCalBus()","AWGHSB Slot %d, Pin %d Invalid Connect Request.",slot,pin);
        return status;
    }

    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbConnectCoaxToCalBus(slot,AWGHSB_CHAN_1,connect);
        if (status == STISTATUS_OK)
            status = AwgHsbConnectCoaxToCalBus(slot,AWGHSB_CHAN_2,connect);
        return status;
    }    
    
    //AwgHsbDisconnect(slot, pin);

    if(connect == AWGHSB_CONN_COAX_USER || connect == AWGHSB_CONN_COAX_SYS)
    {
        if(connect == AWGHSB_CONN_COAX_USER)
            regVal = AWGHSB_COAX_SEL_RLY_USER_ABUS; //K3 or K85
        else 
            regVal = AWGHSB_COAX_SEL_RLY_SYS_ABUS | AWGHSB_COAX_SEL_RLY_SYS_OUT; //K15, K124, K22, K97

                                         // regadr 0x0E5 or F5
        AwgHsbWriteCpldRegister(slot, AWGHSB_COAX_SEL_RLY + CPLD_ADR_OFFSET(pin), regVal);

        if(pin == AWGHSB_CHAN_1)
                                                          // 0x0004  CH1+ to Cal FH
            regVal = AWGHSB_ABUS_CAL_RLY_ABUS1_POS | AWGHSB_ABUS_CAL_RLY_FH_POS; //K9, K18
        else   // _CHAN_2 or _DUAL                                                          // 0x0008  CH2- to Cal FH
            regVal = AWGHSB_ABUS_CAL_RLY_ABUS3_NEG | AWGHSB_ABUS_CAL_RLY_FH_NEG; //K106, 108

                                      // 0x0C2 or D2
        AwgHsbWriteCpldRegister(slot, AWGHSB_ABUS_CAL_RLY + CPLD_ADR_OFFSET(pin), regVal);
		//K138 - connect CalFL to GND
         AwgHsbWriteCpldRegister(slot, AWGHSB_AC_SENSE_RLY + CPLD_ADR_OFFSET(pin), AWGHSB_AC_SENSE_RLY_CAL_FL_GND);

        CloseALLPhxAdaptorRly (slot);//Close Abus and Cbus relays on the X_Adaptor(for PHX system)
    }
    else
    {
                                         // regadr 0x0A5   K59A (ch1)  K143A (ch2)
        AwgHsbWriteCpldRegister(slot, AWGHSB_COAX_SEL_RLY + CPLD_ADR_OFFSET(pin), 0x0);
                                         // 0x082
        AwgHsbWriteCpldRegister(slot, AWGHSB_ABUS_CAL_RLY + CPLD_ADR_OFFSET(pin), 0x0);
                                         // 0x083
        AwgHsbWriteCpldRegister(slot, AWGHSB_AC_SENSE_RLY + CPLD_ADR_OFFSET(pin), 0x0);
    }
	StiAwgHsbShadow *shadow = AwgHsbGetShadow(slot);
	shadow->SetConnection(pin,connect);

    status = STISTATUS_OK;

    return status;

}

STISTATUS AwgHsbSetClock (UINT slot, AWGHSB_CLKSEL clockSelect, double frequency)
{
    STISTATUS        retVal = STISTATUS_ERROR;
    StiAwgHsbBoard  *board;
    StiAwgHsbShadow *shadow;
    USHORT           clkDivider;

    if (ValidSlot(slot ,"AwgHsbSetClock",&board)&&
        AwgHsbValueInRange(frequency,12.5e6,400e6,"AwgHsbSetClock",STR_IDX_FREQ))
    {
        AwgRegBus &awgMgr(AwgRegBus::get(slot));
        AwgClockState newClkState(clockSelect, frequency);
        if (!awgMgr.clockState().needsUpdate(newClkState))
            return STISTATUS_OK; // Only reprogram when needed.  DdsSetFrequency causes a 110us SWG Databus freeze.

        shadow = board->GetShadowPtr();
        shadow->SetClockFreq (frequency);
        AwgHsbSelectClock ( slot, clockSelect );

        if (clockSelect == AWGHSB_CLKSEL_DDS)
        {
            // set dds clock frequency here!
            int div = (int)(400e6 / frequency);
            if ( div < 2)
                clkDivider = 1;
            else if ( div < 4)
                clkDivider = 2;
            else if ( div < 8)
                clkDivider = 4;
            else if ( div < 16)
                clkDivider = 8;
            else 
                clkDivider = 16;

            // Frequency Plan
            //  Divider   VCO Freq     Div Out Freq
            //     4    1600   - 1450     400   - 362.5
            //     5    1812.5 - 1500     362.5 - 300
            //     6    1800   - 1500     300   - 250
            //     7    1750   - 1575     250   - 225
            //     8    1800   - 1600     225   - 200

            double divOutFreq = frequency * clkDivider;
            int vcoDivider = 8;
            if ( divOutFreq > 362.5e6)
                vcoDivider = 4;
            else if ( divOutFreq > 300e6)
                vcoDivider = 5;
            else if ( divOutFreq > 250e6)
                vcoDivider = 6;
            else if ( divOutFreq > 225e6)
                vcoDivider = 7;
            else 
                vcoDivider = 8;

            UINT shadowedVcoDivider = shadow->GetVcoDivider();
            if(shadowedVcoDivider != vcoDivider)
                AwgHsbSetClkDividers(slot, 6, clkDivider); //SPR - 110357
            AwgHsbSetClkDividers(slot, vcoDivider, clkDivider); 
            double ddsFreq = divOutFreq/16;
            
            UINT ver = AwgHsbGetVerNum(slot);
            if(ver == 0 && !AwgHsbIsSwgHsb(slot))
            {
                AwgHsbDdsSetFrequency(slot,AWGHSB_FREQ_DDS,ddsFreq);
                //Set the clock phase flip points:
                STEPREG regVal = 0;
                if (frequency > 160e6 && frequency <= 210e6) 
                    regVal = 1;

                WriteRegister(slot,AWGHSB_CLK_MUX_SEL, regVal);
            }
            else
            {
                if(ver <= 2 && !AwgHsbIsSwgHsb(slot))
                    //Park clock mux on ground input
                    WriteRegister(slot,AWGHSB_CLK_MUX_SEL, 1);
                //Set the frequency
                AwgHsbDdsSetFrequency(slot,AWGHSB_FREQ_DDS,ddsFreq);
                if(ver <=2 && !AwgHsbIsSwgHsb(slot))
                    //Switch clock mux to live input
                    WriteRegister(slot,AWGHSB_CLK_MUX_SEL, 0);
            }
        } 
        awgMgr.loState().setDirty();
        awgMgr.clockState().set(newClkState);
        retVal = STISTATUS_OK;
    }
    return retVal;
}
STISTATUS AwgHsbSetUpconverterQ(UINT slot, UINT pin, BOOL invert)
{

    STISTATUS        status = STISTATUS_ERROR;  
    StiAwgHsbShadow *shadow;
    StiAwgHsbBoard  *board;
    STEPREG          regVal;

    if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
        return STISTATUS_OK;

    if (!ValidSlot(slot,"AwgHsbSetUpconverterQ",&board))
        return status;
    
    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbSetUpconverterQ(slot,AWGHSB_CHAN_1,invert);
        if (status == STISTATUS_OK)
            status = AwgHsbSetUpconverterQ(slot,AWGHSB_CHAN_2,invert);
        return status;
    }    

    shadow = AwgHsbGetShadow(slot);
    regVal = 0; //normal Q
    if(invert)
        regVal = 0x1;//invert Q

    WriteRegister(slot, AWGHSB_DSPDAT_INVERT_Q + DSPDAT_ADR_OFFSET(pin), regVal);
    shadow->SetInvertQ(pin, invert);
    status = STISTATUS_OK;  

    return status;
}

STISTATUS AwgHsbSetLoFrequency (UINT slot, UINT pin, double lo_freq, double dac_rate)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiAwgHsbShadow *shadow;
    unsigned64       tuningWord;

    if (ValidAwgHsbSlot(slot))
    {
        tuningWord = (unsigned64)((lo_freq/dac_rate) * pow(2.0,48.0));

        AwgRegBus &awgMgr(AwgRegBus::get(slot));
        AwgLoState newLoState(pin, tuningWord);
        if (!awgMgr.loState().needsUpdate(newLoState))
            return STISTATUS_OK; // Only reprogram when needed

        status = AwgHsbSetLoTuningWord(slot, pin, tuningWord);
        shadow = AwgHsbGetShadow(slot);
		if(pin == AWGHSB_CHAN_DUAL)
		{
            shadow->SetLoFrequency(AWGHSB_CHAN_1,lo_freq);
            shadow->SetLoFrequency(AWGHSB_CHAN_2,lo_freq);
		}
		else
            shadow->SetLoFrequency(pin,lo_freq);

        awgMgr.loState().set(newLoState);
        status = STISTATUS_OK;
    }
    return status;
}

STISTATUS AwgHsbGenerateSineWave (UINT slot, UINT pin, double freq, double phase)
{
    const int        N = 8;
    StiAwgHsbBoard  *board;
    STISTATUS        status = STISTATUS_ERROR;
    float            waveform1[N], *wfPtr1 = NULL;
    float            waveform2[N], *wfPtr2 = NULL;
    
    if (ValidSlot(slot ,"AwgHsbGenerateSineWave",&board) &&
        AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbGenerateSineWave",STR_IDX_PIN))
    {
        
        if(freq > 125.0e6)
            return AwgHsbDriverError("AwgHsbGenerateSineWave","Frequency %f Geater than 125MHz", freq);
        AwgHsbSetUpconverterQ(slot, pin, FALSE);
        double sampleRate = 134217728/2;
        if(freq > 50.0e6)
            sampleRate = freq;
        status = AwgHsbSetSampleRate(slot, AWGHSB_CLKSEL_DDS, sampleRate, TRUE);
        STATUS_OK(status);
        WaitWithSlotWrite(20000, slot);//wait 20ms
        if(pin == AWGHSB_CHAN_1)
        {
            for(int i = 0; i < N; i+=2)
            {
                waveform1[i]   = static_cast<float>(cos(phase));
                waveform1[i+1] = static_cast<float>(sin(phase));
            }
            wfPtr1 = waveform1;
        }
        else if(pin == AWGHSB_CHAN_2)
        {
            for(int i = 0; i < N; i+=2)
            {
                waveform2[i]   = static_cast<float>(cos(phase));
                waveform2[i+1] = static_cast<float>(sin(phase));
            }
            wfPtr2 = waveform2;
        }
        else
        {
            for(int i = 0; i < N; i+=2)
            {
                waveform1[i]   = static_cast<float>(cos(0.0));
                waveform1[i+1] = static_cast<float>(sin(0.0));
                waveform2[i]   = static_cast<float>(cos(phase));
                waveform2[i+1] = static_cast<float>(sin(phase));
            }
            wfPtr1 = waveform1;
            wfPtr2 = waveform2;
        }
        //pick a name to load, if it already exists, overwrite it
        status = AwgHsbLoadWaveNameFloat(slot, pin, "LTX_SineWave", N, true, wfPtr1, wfPtr2, sampleRate,FALSE);
        STATUS_OK(status);
        StiAwgHsbShadow *shadow = AwgHsbGetShadow(slot);
        double clockRate        = shadow->GetClockFreq ();
        status = AwgHsbSetLoFrequency(slot, pin, freq, clockRate);
        STATUS_OK(status);
        status = AwgHsbEnableDUC(slot, pin);
        STATUS_OK(status);
        status = AwgHsbStartByName(slot, pin, "LTX_SineWave", N, 0, 0, FALSE, FALSE);
        shadow->SetSineFreq(pin, freq);
        shadow->SetSinePhase(pin, phase);

    }
    return status;

}


//
STISTATUS AwgHsbPrepareSineWaveform (UINT slot, UINT pin, const char* sinewaveName, double amplitude, double freq, double phase, bool triggered, bool singlestep)
{
    const int        N = 8;
    StiAwgHsbBoard  *board;
    STISTATUS        status = STISTATUS_ERROR;
    float            waveform1[N], *wfPtr1 = NULL;
    
    if (ValidSlot(slot ,"AwgHsbGenerateSineWave",&board) &&
        AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbGenerateSineWave",STR_IDX_PIN))
    {
        
        if(freq > 125.0e6)
            return AwgHsbDriverError("AwgHsbGenerateSineWave","Frequency %f Geater than 125MHz", freq);
        AwgHsbSetUpconverterQ(slot, pin, FALSE);
        double sampleRate = 134217728/2;
        if(freq > 50.0e6)
            sampleRate = freq;
        status = AwgHsbSetSampleRate(slot, AWGHSB_CLKSEL_DDS, sampleRate, TRUE);
        STATUS_OK(status);
        WaitWithSlotWrite(20000, slot);//wait 20ms

	for(int i = 0; i < N; i+=2)
	{
	    waveform1[i]   = amplitude*static_cast<float>(cos(phase));
	    waveform1[i+1] = amplitude*static_cast<float>(sin(phase));
	}
	wfPtr1 = waveform1;

        status = AwgHsbLoadWaveNameFloat(slot, pin, sinewaveName, N, true, wfPtr1, NULL, sampleRate,FALSE);
        STATUS_OK(status);
        StiAwgHsbShadow *shadow = AwgHsbGetShadow(slot);
        double clockRate        = shadow->GetClockFreq ();
        status = AwgHsbSetLoFrequency(slot, pin, freq, clockRate);
        STATUS_OK(status);
        status = AwgHsbEnableDUC(slot, pin);
        STATUS_OK(status);
	status = AwgHsbPrepareWaveform(slot, pin, sinewaveName, N, 0, 0, triggered, singlestep);
        shadow->SetSineFreq(pin, freq);
        shadow->SetSinePhase(pin, phase);

    }
    return status;

}


STISTATUS AwgHsbPrepareSineWaveform2 (UINT slot, UINT pin, 
				      const char* sinewaveName1, double amplitude1, double freq1, double phase1, 
				      const char* sinewaveName2, double amplitude2, double freq2, double phase2, bool triggered, bool singlestep)
{
    const int        N = 8;
    StiAwgHsbBoard  *board;
    STISTATUS        status = STISTATUS_ERROR;
    float            waveform[N], *wfPtr = NULL;
    StiAwgHsbShadow *shadow = AwgHsbGetShadow(slot);
    
    if (ValidSlot(slot ,"AwgHsbGenerateSineWave",&board) &&
        AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbGenerateSineWave",STR_IDX_PIN))
    {
        
        if ( (freq1 > 125.0e6) || (freq2 > 125.0e6) )
            return AwgHsbDriverError("AwgHsbGenerateSineWave","Frequency %f:%f Geater than 125MHz", freq1, freq2);

        UINT chan = (pin == AWGHSB_CHAN_DUAL) ? AWGHSB_CHAN_1 : pin;
        for (; chan <= AWGHSB_CHAN_2; chan++) {
            AwgHsbSetUpconverterQ(slot, chan, FALSE);

            if (chan == AWGHSB_CHAN_1) {
                double sampleRate = 134217728/2;
                if(freq1 > 50.0e6)
                    sampleRate = freq1;
                status = AwgHsbSetSampleRate(slot, AWGHSB_CLKSEL_DDS, sampleRate, TRUE);
                STATUS_OK(status);
		
                for(int i = 0; i < N; i+=2) {
                    waveform[i]   = amplitude1*static_cast<float>(cos(phase1));
                    waveform[i+1] = amplitude1*static_cast<float>(sin(phase1));
                }
                wfPtr = waveform;
                status = AwgHsbLoadWaveNameFloat(slot, chan, sinewaveName1, N, true, wfPtr, NULL, sampleRate,FALSE);
                STATUS_OK(status);
		
                double clockRate = shadow->GetClockFreq ();
                status = AwgHsbSetLoFrequency(slot, chan, freq1, clockRate);
                STATUS_OK(status);
                status = AwgHsbEnableDUC(slot, chan);
                STATUS_OK(status);
		
                shadow->SetSineFreq(chan, freq1);
                shadow->SetSinePhase(chan, phase1);
            }
            else if (chan == AWGHSB_CHAN_2) {
                double sampleRate = 134217728/2;
                if(freq2 > 50.0e6)
                    sampleRate = freq2;
                status = AwgHsbSetSampleRate(slot, AWGHSB_CLKSEL_DDS, sampleRate, TRUE);
                STATUS_OK(status);
		
                for(int i = 0; i < N; i+=2) {
                    waveform[i]   = amplitude2*static_cast<float>(cos(phase2));
                    waveform[i+1] = amplitude2*static_cast<float>(sin(phase2));
                }
                wfPtr = waveform;
                status = AwgHsbLoadWaveNameFloat(slot, chan, sinewaveName2, N, true, wfPtr, NULL, sampleRate,FALSE);
                STATUS_OK(status);
		
                double clockRate = shadow->GetClockFreq ();
                status = AwgHsbSetLoFrequency(slot, chan, freq2, clockRate);
                STATUS_OK(status);
                status = AwgHsbEnableDUC(slot, chan);
                STATUS_OK(status);
		
                shadow->SetSineFreq(chan, freq2);
                shadow->SetSinePhase(chan, phase2);
            }
        }

        status = AwgHsbPrepareWaveform2(slot, pin, sinewaveName1, sinewaveName2, N, 0, 0, triggered, singlestep);
    }
    return status;
}

STISTATUS AwgHsbSetLoTuningWord (UINT slot, UINT pin, unsigned64 tuningWord)
{

    STISTATUS        status = STISTATUS_ERROR;
    STEPREG          regVal;
    UINT             chan;

    if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
        return STISTATUS_OK;

    if (ValidAwgHsbSlot(slot))
    {
        AwgRegBus::get(slot).loState().setDirty();
        if(pin == AWGHSB_CHAN_DUAL)
            chan = AWGHSB_CHAN_1;
        else
            chan = pin;

        for( ; chan <= pin && chan <= AWGHSB_CHAN_2; chan++)
        {
            //Write the first 16bit tuning word
            regVal = (STEPREG)(tuningWord & 0xffff);
            WriteRegister(slot,AWGHSB_DSPDAT_TUNE_W0 + DSPDAT_ADR_OFFSET(chan), regVal);
            //Write the 2nd 16bit tuning word
            regVal = (STEPREG)((tuningWord >> 16) & 0xffff);
            WriteRegister(slot,AWGHSB_DSPDAT_TUNE_W1 + DSPDAT_ADR_OFFSET(chan), regVal);
            //Write the 3rd 16bit tuning word
            regVal= (STEPREG)((tuningWord >> 32) & 0xffff);
            WriteRegister(slot,AWGHSB_DSPDAT_TUNE_W2 + DSPDAT_ADR_OFFSET(chan), regVal);
        }
        WaitWithSlotWrite(10, slot);
        if (pin == AWGHSB_CHAN_DUAL && tuningWord != 0)
        {
            WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST, 0x300);
            WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST, 0x200);
        } 
        else
        {
            regVal = 0;
            if(tuningWord == 0)
                regVal = 1;
            if(pin == AWGHSB_CHAN_DUAL)
            {
                WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST + DSPDAT_ADR_OFFSET(AWGHSB_CHAN_1), regVal);
                WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST + DSPDAT_ADR_OFFSET(AWGHSB_CHAN_2), regVal);
            }
            else
                WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST + DSPDAT_ADR_OFFSET(pin), regVal);
        }
        status = STISTATUS_OK;
    }
    return status;
}

STISTATUS AwgHsbConnectMarker (UINT slot, UINT pin, SYNCBUS_LINE line)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiAwgHsbShadow *shadow;
    USHORT           regVal;

    if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
        return STISTATUS_OK;

    if (!ValidAwgHsbSlot(slot)||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbConnectMarker",STR_IDX_PIN)||
        !AwgHsbValueInRange(line,SYNCBUS_LINE_1,SYNCBUS_LINE_8,"AwgHsbConnectMarker",STR_IDX_SBUS_LINE))
    { 
        FuncErrorMessage ("AwgHsbConnectMarker");
        return status;
    }
    
    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbConnectMarker(slot,AWGHSB_CHAN_1, line);
        if (status == STISTATUS_OK)
            status = AwgHsbConnectMarker(slot,AWGHSB_CHAN_2, line);
        return status;
    } 
   
    StiIDriver::SyncBusDisconnectAllDrivers(slot, line);
    AwgHsbSyncBusDirectionControl (slot, line, AWGHSB_SYNC_DRIVE);
    SyncBusConnection (slot, pin, 0, line);
    regVal = GetShadowedRegister(slot, AWGHSB_SEQDMA_MODE + SEQDMA_ADR_OFFSET(pin));
    regVal |= 1 << ((int)line);
    WriteRegister(slot, AWGHSB_SEQDMA_MODE + SEQDMA_ADR_OFFSET(pin), regVal);
    shadow = AwgHsbGetShadow(slot);
    shadow->SetMarkerLine(pin,line);
    shadow->SetMarkerState(pin,true);
  
    status = STISTATUS_OK;
    return status;
}

STISTATUS AwgHsbDisconnectMarker (UINT slot, UINT pin)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiAwgHsbShadow *shadow;
    USHORT           regVal;
    SYNCBUS_LINE     line;

    if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
        return STISTATUS_OK;

    if (ValidAwgHsbSlot(slot))
    {
        if (pin == AWGHSB_CHAN_DUAL)
        {
            status = AwgHsbDisconnectMarker(slot,AWGHSB_CHAN_1);
            if (status == STISTATUS_OK)
                status = AwgHsbDisconnectMarker(slot,AWGHSB_CHAN_2);
            return status;
        } 
        shadow = AwgHsbGetShadow(slot);
        line = shadow->GetMarkerLine(pin);
        if(line >= SYNCBUS_LINE_1 && line < SYNCBUS_LINE_DISABLED)
        {
            regVal = GetShadowedRegister(slot, AWGHSB_SEQDMA_MODE + SEQDMA_ADR_OFFSET(pin));
            regVal &= 0xFF00;
            WriteRegister(slot, AWGHSB_SEQDMA_MODE + SEQDMA_ADR_OFFSET(pin), regVal);
            SbaSyncBusMasterEnable(SbaSlotForCageSlot(slot), line, SBA_SS_CPU);
            AwgHsbSyncBusDirectionControl (slot, line, AWGHSB_SYNC_RECEIVE);
            SyncBusConnection (slot, pin, 4, (SYNCBUS_LINE) 0);
            shadow = AwgHsbGetShadow(slot);
            shadow->SetMarkerLine(pin,SYNCBUS_LINE_DISABLED);
            shadow->SetMarkerState(pin,false);
        }
        status = STISTATUS_OK;
    }
    return status;
}

STISTATUS AwgHsbClearAllMarkers (UINT slot, UINT pin)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiAwgHsbBoard  *board;

    if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
        return STISTATUS_OK;
    
    if (ValidSlot(slot ,"AwgHsbClearAllMarkers",&board))
    {
        if (pin == AWGHSB_CHAN_DUAL)
        {
            status = AwgHsbClearAllMarkers(slot,AWGHSB_CHAN_1);
            if (status == STISTATUS_OK)
                status = AwgHsbClearAllMarkers(slot,AWGHSB_CHAN_2);
            return status;
        } 
        board->ClearAllMarkers(pin);
        status = STISTATUS_OK;
    }
    return status;
}

STISTATUS AwgHsbClearMarker (UINT slot, UINT pin, const char *waveName)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiAwgHsbBoard  *board;

    if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
        return STISTATUS_OK;
    
    if (ValidSlot(slot ,"AwgHsbClearAllMarkers",&board))
    {
        if (pin == AWGHSB_CHAN_DUAL)
        {
            status = AwgHsbClearMarker(slot,AWGHSB_CHAN_1, waveName);
            if (status == STISTATUS_OK)
                status = AwgHsbClearMarker(slot,AWGHSB_CHAN_2, waveName);
            return status;
        } 

#if 0
    printf("\t\t AwgHsbClearMarker %-20s : [%02d:%02d]\n", waveName, slot, pin );
#endif

        if(board->ClearMarker(pin,waveName) == FALSE)
            status = AwgHsbDriverError("AwgHsbClearMarker","Wavename \"%s\" Not in list; Slot %d, Ch %d",waveName,slot,pin);
        status = STISTATUS_OK;
    }
    return status;
}


STISTATUS AwgHsbLoadMarker (UINT slot, UINT pin, const char *waveName, ULONG markerOffset, BOOL singleShot)
{

    STISTATUS              status = STISTATUS_ERROR;
    StiAwgHsbBoard        *board;
    AWGHSB_WAVEFORM_TYPE   *thisWaveform;

    if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
        return STISTATUS_OK;
    
    if (ValidSlot(slot ,"AwgHsbLoadMarkers",&board))
    {
        if (pin == AWGHSB_CHAN_DUAL)
        {
            status = AwgHsbLoadMarker(slot,AWGHSB_CHAN_1,waveName,markerOffset,singleShot);
            if (status == STISTATUS_OK)
                status = AwgHsbLoadMarker(slot,AWGHSB_CHAN_2,waveName,markerOffset,singleShot);
            return status;
        } 

#if 0
    printf("\t\t AwgHsbLoadMarker %-20s : [%02d:%02d] markerOffset: %d  singleShot\n", waveName, slot, pin, markerOffset, singleShot );
#endif

        thisWaveform = board->GetWaveform(pin,waveName);
        if (thisWaveform)
        {
	    //thisWaveform->markerAddress = thisWaveform->exAddress + markerOffset;
	    thisWaveform->markerAddress = markerOffset;    // relative value from the start of the address
            thisWaveform->markerSingleShot = singleShot;
            thisWaveform->markerEnabled = true;
            status = STISTATUS_OK;
        }
        else
            status = AwgHsbDriverError("AwgHsbLoadMarkers","Wavename \"%s\" Not in list; Slot %d, Ch %d",waveName,slot,pin);
    }
    return status;
}

STISTATUS AwgHsbEnableDUC (UINT slot, UINT pin)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiAwgHsbShadow *shadow;

    if (ValidAwgHsbSlot(slot))
    {
        if (pin == AWGHSB_CHAN_DUAL)
        {
            status = AwgHsbEnableDUC(slot,AWGHSB_CHAN_1);
            if (status == STISTATUS_OK)
                status = AwgHsbEnableDUC(slot,AWGHSB_CHAN_2);
            return status;
        }  
        status = STISTATUS_OK;
        shadow = AwgHsbGetShadow(slot);
        shadow->SetDUCFlag(pin,TRUE);
    }
    return status;
}

STISTATUS AwgHsbDisableDUC (UINT slot, UINT pin)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiAwgHsbShadow *shadow;

    if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
        return STISTATUS_OK;

    if (ValidAwgHsbSlot(slot))
    {
        if (pin == AWGHSB_CHAN_DUAL)
        {
            status = AwgHsbDisableDUC(slot,AWGHSB_CHAN_1);
            if (status == STISTATUS_OK)
                status = AwgHsbDisableDUC(slot,AWGHSB_CHAN_2);
            return status;
        }  
        status = STISTATUS_OK;
        shadow = AwgHsbGetShadow(slot);
        shadow->SetDUCFlag(pin,FALSE);
    }
    return status;
}

STISTATUS AwgHsbSetInterpolationRatio (UINT slot, UINT pin, UINT ratio)
{
    StiAwgHsbShadow       *shadow;
    StiAwgHsbBoard	  *board;
    STISTATUS              status = STISTATUS_ERROR;
    
    if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
        return STISTATUS_OK;
    if((ratio > 1) && ((ratio-1) &  ratio)) //test if interpolation ratio is power of 2
    {
        AwgHsbDriverError("AwgHsbSetInterpolatonRatio", "Invalid interpolation ratio - %d", ratio);
        return status;
    }
    if (ValidSlot(slot,"AwgHsbSetInterpolationRatio",&board))
    {
        if (pin == AWGHSB_CHAN_DUAL)
        {
            status = AwgHsbSetInterpolationRatio(slot,AWGHSB_CHAN_1,ratio);
            if (status == STISTATUS_OK)
                status = AwgHsbSetInterpolationRatio(slot,AWGHSB_CHAN_2,ratio);
            return status;
        }  
        shadow = AwgHsbGetShadow(slot);
        if(ratio > 4)
        {  
            if(shadow->GetClockMode(pin) == TRUE && shadow->GetSampleRateModeFlag())
                AwgHsbSetDividerVal(slot, pin, ratio/4);
            ratio = 4;
        }
        WriteRegister(slot, AWGHSB_DSPDAT_INT_SEL+ DSPDAT_ADR_OFFSET(pin), ratio >> 1);
        shadow->SetInterpolationRatio(pin,ratio);
        
        status = STISTATUS_OK;
    }
    return status;
}

void AwgHsbSetGainParallel(RangeInfoPtrList &rangeInfos)
{
    // caller checks for ValidSlot
    // Warning: does not support pin AWGHSB_CHAN_DUAL

    bool isLast(false);
    for (int idx(0); !isLast && idx < RangeInfo::GAIN_CODE_LEN; ++idx) {
        isLast = true;
//std::cout<<"wr idac ["<<idx<<"]";
        for (RangeInfo *rangeInfo : rangeInfos) {
            UINT slot(rangeInfo->slot);
            UINT pin(rangeInfo->pin);
            UINT gainCode(rangeInfo->gainDacCodes[idx]);

            isLast &= (idx >= rangeInfo->gainDacCodeIdx);
            if (idx == rangeInfo->gainDacCodeIdx) { // update cache on last gain code
                rangeInfo->shadow->SetGain(pin, gainCode);
//std::cout<<" cached";
            }

            if (idx <= rangeInfo->gainDacCodeIdx) { // setup gain register for main dac
                AwgHsbDacRegWrite(slot, pin,  gainCode       & 0xFF, AWGHSB_DAC_IDAC1);
                AwgHsbDacRegWrite(slot, pin, (gainCode >> 8) & 0x03, AWGHSB_DAC_IDAC2);
//std::cout<<"  S"<<slot<<".C"<<pin<<" gainCode=0x"<<std::hex<<gainCode<<std::dec;
            }
        }
//std::cout<<std::endl;
    }
}

STISTATUS AwgHsbSetPatternGain (UINT slot, UINT pin, float gain)
{
    StiAwgHsbShadow *shadow;
    STISTATUS        status = STISTATUS_ERROR;
    STEPREG          regVal;

    if(!AwgHsbValueInRange((double)gain,-1.0,1.0,"AwgHsbSetPatternGain",STR_IDX_GAIN))
    {
        FuncErrorMessage("AwgHsbSetPatternGain");
        return status;
    }
    if (ValidAwgHsbSlot(slot))
    {
        if (pin == AWGHSB_CHAN_DUAL)
        {
            status = AwgHsbSetPatternGain(slot,AWGHSB_CHAN_1,gain);
            if (status == STISTATUS_OK)
                status = AwgHsbSetPatternGain(slot,AWGHSB_CHAN_2,gain);
            return status;
        }  

        if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
        {
            regVal = (STEPREG)((float)0x8000 * gain);
            WriteRegister(slot,AWGHSB_DSP_GAIN_ADJ + DSP_ADR_OFFSET(pin), regVal);
        }
        else
        {
            regVal = (STEPREG)((float)0x7FFF * gain);
            WriteRegister(slot,AWGHSB_DSPDAT_GAIN_ADJ + DSPDAT_ADR_OFFSET(pin), regVal);
        }
        shadow = AwgHsbGetShadow(slot);
        shadow->SetPatternGain(pin,gain);
        status = STISTATUS_OK;
    }
    return status;
}

void AwgHsbSetPatternGainParallel(RangeInfoPtrList &rangeInfos)
{
    static float const AWGHSB_DSPDAT_GAIN_ADJ_RATIO(0x7FFF);
    // caller checks for ValidSlot and AwgHsbValueInRange
    // Warning: does not support pin AWGHSB_CHAN_DUAL
    for (int idx(0); idx < RangeInfo::PATTERN_GAIN_LEN; ++idx) {
        UINT slot;
        bool isWait(false);
        for (RangeInfo *rangeInfo : rangeInfos) {
            if (rangeInfo->isWritePatternGain) {
                slot = rangeInfo->slot;
                isWait = true;
                UINT const pin(rangeInfo->pin);
                float const gain(rangeInfo->patternGains[idx]);
                STEPREG const regVal(static_cast<STEPREG>(AWGHSB_DSPDAT_GAIN_ADJ_RATIO * gain));
                WriteRegister(slot, AWGHSB_DSPDAT_GAIN_ADJ + DSPDAT_ADR_OFFSET(pin), regVal);
                if (idx == RangeInfo::PATTERN_GAIN_LEN-1) // update cache on last gain loop
                    rangeInfo->shadow->SetPatternGain(pin, gain);
            }
        }
        if (isWait)
            WaitWithSlotWrite(1, slot); //debug AwgHsbSetPatternGainParallel
    }
}

STISTATUS AwgHsbSetPatternGainBinary (UINT slot, UINT pin, USHORT gain)
{
    STISTATUS        status = STISTATUS_ERROR;
    STEPREG          regVal;

    if (ValidAwgHsbSlot(slot))
    {
        if (pin == AWGHSB_CHAN_DUAL)
        {
            status = AwgHsbSetPatternGainBinary(slot,AWGHSB_CHAN_1,gain);
            if (status == STISTATUS_OK)
                status = AwgHsbSetPatternGainBinary(slot,AWGHSB_CHAN_2,gain);
            return status;
        }  
        if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
            WriteRegister(slot,AWGHSB_DSP_GAIN_ADJ + DSP_ADR_OFFSET(pin), regVal);
        else
            WriteRegister(slot,AWGHSB_DSPDAT_GAIN_ADJ + DSPDAT_ADR_OFFSET(pin), regVal);
        
        status = STISTATUS_OK;
    }
    return status;
}  


STISTATUS AwgHsbSetSampleRate (UINT slot, AWGHSB_CLKSEL clockSelect, double sampleRate, BOOL complex)
{
    STISTATUS      retVal = STISTATUS_ERROR;
    StiAwgHsbBoard *board;

    if (ValidSlot(slot ,"AwgHsbSetSampleRate",&board))
    {
        if(complex && sampleRate > 125.0e6)
        {
            AwgHsbDriverError("AwgHsbSetSampleRate", "Sample Rate Exceeds 125MHz for Complex Sample Rate");
            return STISTATUS_ERROR;
        }
        if(complex && !AwgHsbIsSwgHsb(slot))
        {
            AwgHsbDriverError("AwgHsbSetSampleRate", "AwgHsb does not Support Complex Sample Rate");
            return STISTATUS_ERROR;
        }

        board = AwgHsbGetTestHeadBoard(slot);
        StiAwgHsbShadow *shadow = board->GetShadowPtr();
        if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
        {
            shadow->SetSampleRate(AWGHSB_CHAN_1, sampleRate);
            shadow->SetSampleRate(AWGHSB_CHAN_2, sampleRate);

            double clockFreq = sampleRate;
            UINT divider = 1;
            if(sampleRate < AWGHSB_MIN_CLOCK_FREQUENCY) // ac out of spec mode 
            {
                double val = (AWGHSB_MAX_CLOCK_FREQUENCY/sampleRate);
                divider = (UINT)val;
                clockFreq = sampleRate * divider;
            }
            AwgHsbSetDividerVal(slot, AWGHSB_CHAN_DUAL,divider);    
            retVal = AwgHsbSetClock(slot, clockSelect, clockFreq);
        }
        else
        {
            double clockFreq = sampleRate;
            UINT divider = 1;
            UINT interpolationRatio = 0;
            if(shadow->GetExtendedModeFlag())
            {
                if(shadow->GetClockMode(AWGHSB_CHAN_1) == TRUE || 
                   shadow->GetClockMode(AWGHSB_CHAN_2) == TRUE)
                {
                    AwgHsbDriverError("AwgHsbSetSampleRate", "Point Clock Divide is not Supported in Extended Mode");
                    return STISTATUS_ERROR;
                }
                if(sampleRate >= 62.5e6 && sampleRate < 125.0e6)
                    interpolationRatio = 2;
                else if(sampleRate >= 5.0e6 && sampleRate < 62.5e6)
                    interpolationRatio = 4;
                else if(sampleRate < 5.0e6)
                {
                    double val = 20.0e6/sampleRate;
                    UINT interpolationRatioExp = (UINT)ceil((log10(val))/(log10(2.0)));
                    interpolationRatio   = (UINT)pow(2.0,(double)interpolationRatioExp);
                }
                if(interpolationRatio != 0)
                {
                    divider = (UINT)interpolationRatio;
                    clockFreq = sampleRate * interpolationRatio;
                }
            }
            else
            {
                double minFreq = AWGHSB_MIN_CLOCK_FREQUENCY;
                if(complex)
                    minFreq = 125.0e6;
                if(sampleRate < minFreq)
                {
                    double val = minFreq/sampleRate;
                    UINT interpolationRatioExp = (UINT)ceil((log10(val))/(log10(2.0)));
                    interpolationRatio = (UINT)pow(2.0,(double)interpolationRatioExp);
                    divider = (UINT)interpolationRatio;
                    clockFreq = sampleRate * interpolationRatio;
                }
                else if(complex && sampleRate == 125.0e6)
                {
                    divider = interpolationRatio = 2;
                    clockFreq = 250.0e6;
                }
            }

            retVal = AwgHsbSetClock(slot, clockSelect, clockFreq);
            if(complex) 
                AwgHsbEnableDUC(slot, AWGHSB_CHAN_DUAL);
            else
            {
                AwgHsbDisableDUC(slot, AWGHSB_CHAN_DUAL);
                AwgHsbSetLoFrequency(slot, AWGHSB_CHAN_DUAL,0.0,AWGHSB_DEFAULT_CLOCK_FREQ);
            }
            if(shadow->GetExtendedModeFlag())
                AwgHsbSetInterpolationRatio(slot,AWGHSB_CHAN_DUAL, interpolationRatio);

            if(!complex && (shadow->GetClockMode(AWGHSB_CHAN_1) == TRUE || 
                            shadow->GetClockMode(AWGHSB_CHAN_2) == TRUE))
            {
                if(sampleRate < AWGHSB_MIN_CLOCK_FREQ_W_PCD)
                {
                    AwgHsbDriverError("AwgHsbSetSampleRate", "Frequency %f Not in Range {%f..%f}", sampleRate, AWGHSB_MIN_CLOCK_FREQ_W_PCD, AWGHSB_MAX_CLOCK_FREQUENCY);
                    return STISTATUS_ERROR;
                }
                AwgHsbSetDividerVal(slot, AWGHSB_CHAN_DUAL,divider);
                AwgHsbSetInterpolationRatio(slot,AWGHSB_CHAN_DUAL, 0);
            }
            else
            {
                AwgHsbSetDividerVal(slot, AWGHSB_CHAN_DUAL, 1);
                AwgHsbSetInterpolationRatio(slot,AWGHSB_CHAN_DUAL, interpolationRatio);                
            }
            shadow->SetSampleRateModeFlag(complex);
            shadow->SetSampleRate(AWGHSB_CHAN_1, sampleRate);
            shadow->SetSampleRate(AWGHSB_CHAN_2, sampleRate);
        }

    }
    else
    {
        FuncErrorMessage ("AwgHsbSetSampleRate");
    }

        return retVal;
}

STISTATUS AwgHsbSetDividerVal(UINT slot, UINT pin, UINT k)
{

    STISTATUS   status = STISTATUS_ERROR;  
    StiAwgHsbShadow *shadow;
    StiAwgHsbBoard  *board;

    if (!ValidSlot(slot,"AwgHsbSetDividerVal",&board))
        return status;
    
    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbSetDividerVal(slot,AWGHSB_CHAN_1,k);
        if (status == STISTATUS_OK)
            status = AwgHsbSetDividerVal(slot,AWGHSB_CHAN_2,k);
        return status;
    }    

    if(k > 0)
    {
        shadow = board->GetShadowPtr();
        shadow->SetDivVal(pin,k);
        if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
        {
            WriteRegister(slot, AWGHSB_DSPDAT_PCD_VAL + DSPDAT_ADR_OFFSET(pin), k-1); 
        }
        else
        {
            if(k != 2)
                WriteRegister(slot, AWGHSB_DSP_DIV_VAL + DSP_ADR_OFFSET(pin), k-1); 
        }
    }

    status = STISTATUS_OK;  

    return status;
}
STISTATUS AwgHsbDisablePointClockDivider(UINT slot, UINT pin)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiAwgHsbBoard  *board;

    if (ValidAwgHsbSlot(slot) && AwgHsbValueInRange((AWGHSB_CHAN) pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbDisablePointClockDivider",STR_IDX_PIN))
    {
        board = AwgHsbGetTestHeadBoard(slot);
        StiAwgHsbShadow *shadow = board->GetShadowPtr(); 
        //regardless of which channel it is, enable the mode for the whole board: SPR: 119739
        for(pin = AWGHSB_CHAN_1; pin < AWGHSB_CHAN_DUAL; pin++)
        {
            if(shadow->GetClockMode(pin) == FALSE)
                continue;
            if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
            {
                UINT interpolationRatio = shadow->GetDivVal(pin);
                AwgHsbSetDividerVal(slot, pin, 1);
                AwgHsbSetInterpolationRatio(slot, pin,interpolationRatio);
            }
            shadow->SetClockMode(pin,FALSE);
        }
        status = STISTATUS_OK;
    }
    else
    {
        FuncErrorMessage ("AwgHsbDisablePointClockDivider");
    }
    return status;
}
STISTATUS AwgHsbEnablePointClockDivider(UINT slot, UINT pin)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiAwgHsbBoard  *board;

    if (ValidAwgHsbSlot(slot) && AwgHsbValueInRange((AWGHSB_CHAN) pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbEnablePointClockDivider",STR_IDX_PIN))
    {
        board = AwgHsbGetTestHeadBoard(slot);
        StiAwgHsbShadow *shadow = board->GetShadowPtr(); 
        //if(shadow->GetExtendedModeFlag())
        //{
        //    AwgHsbDriverError("AwgHsbEnablePointClockDivider", "Point Clock Divide is not Supported in Extended Mode");
        //    return STISTATUS_ERROR;
        //}
        AwgHsbDisableExtendedMode(slot,pin);
        for(pin = AWGHSB_CHAN_1; pin < AWGHSB_CHAN_DUAL; pin++)
        {
            if(shadow->GetClockMode(pin) == TRUE)
                continue;
            double sampleRate = shadow->GetSampleRate(pin);

            if(sampleRate < AWGHSB_MIN_CLOCK_FREQ_W_PCD)
            {
                AwgHsbDriverError("AwgHsbEnablePointClockDivider", "Frequency %f Not in Range {%f..%f}", sampleRate, AWGHSB_MIN_CLOCK_FREQ_W_PCD, AWGHSB_MAX_CLOCK_FREQUENCY);
                return STISTATUS_ERROR;
            }

            if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
            {
                UINT dec = shadow->GetInterpolationRatio(pin);
                UINT   k = shadow->GetDivVal(pin);
                k *= dec;
                AwgHsbSetDividerVal(slot, pin, k);
                AwgHsbSetInterpolationRatio(slot, pin,0);
                AwgHsbDisableDUC(slot,pin);
            }
            shadow->SetClockMode(pin,TRUE);
        }
        status = STISTATUS_OK;
    }
    else
    {
        FuncErrorMessage ("AwgHsbEnablePointClockDivider");
    }
    return status;
}

STISTATUS AwgHsbDisableExtendedMode(UINT slot, UINT pin)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiAwgHsbBoard  *board;

    if (ValidAwgHsbSlot(slot) && AwgHsbValueInRange((AWGHSB_CHAN) pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbDisableExtendedModer",STR_IDX_PIN))
    {

        if (pin == AWGHSB_CHAN_DUAL)
        {
            status = AwgHsbDisableExtendedMode(slot,AWGHSB_CHAN_1);
            if (status == STISTATUS_OK)
                status = AwgHsbDisableExtendedMode(slot,AWGHSB_CHAN_2);
            return status;
        }
        board = AwgHsbGetTestHeadBoard(slot);
        StiAwgHsbShadow *shadow = board->GetShadowPtr(); 
        shadow->SetExtendedModeFlag(FALSE);
        double sampleRate = shadow->GetSampleRate(pin);
        BOOL complex = shadow->GetSampleRateModeFlag();
        status = AwgHsbSetSampleRate(slot, AWGHSB_CLKSEL_DDS, sampleRate, complex);
    }
    else
    {
        FuncErrorMessage ("AwgHsbDisableExtendedMode");
    }
    return status;
}
STISTATUS AwgHsbEnableExtendedMode(UINT slot, UINT pin)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiAwgHsbBoard  *board;

    if (ValidAwgHsbSlot(slot) && AwgHsbValueInRange((AWGHSB_CHAN) pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbEnableExtendedMode",STR_IDX_PIN))
    {

        if (pin == AWGHSB_CHAN_DUAL)
        {
            status = AwgHsbEnableExtendedMode(slot,AWGHSB_CHAN_1);
            if (status == STISTATUS_OK)
                status = AwgHsbEnableExtendedMode(slot,AWGHSB_CHAN_2);
            return status;
        }
        AwgHsbDisablePointClockDivider(slot,pin);
        board = AwgHsbGetTestHeadBoard(slot);
        StiAwgHsbShadow *shadow = board->GetShadowPtr(); 
        shadow->SetExtendedModeFlag(TRUE);
        double sampleRate = shadow->GetSampleRate(pin);
        BOOL complex = shadow->GetSampleRateModeFlag();
        status = AwgHsbSetSampleRate(slot, AWGHSB_CLKSEL_DDS, sampleRate, complex);
        
    }
    else
    {
        FuncErrorMessage ("AwgHsbEnableExtendedMode");
    }
    return status;
}
void AwgHsbDdsSetFrequency(UINT slot, AWGHSB_DDS dds, double frequency)
{
    AwgRegBus::get(slot).clockState().setDirty(); // Assure DDS is refreshed.

    double      ddsN;
    unsigned64  ddsNI; 

    // set the DDS frequency 
    ddsN = frequency * DDS_STEP;
    ddsNI = (unsigned64) (ddsN+0.5);

    AwgHsbSetDDS(slot, dds, ddsNI);
}

STISTATUS AwgHsbSetDDS(UINT slot,AWGHSB_DDS dds,unsigned64 tuningWord)
{
    // MRL to do!
    STISTATUS  status = STISTATUS_OK;
    STEPREG    ddsReg1,ddsReg2,ddsReg3,ddsReg4;

    ddsReg1 = (STEPREG)(tuningWord & 0xffff);
    ddsReg2 = (STEPREG)((tuningWord >> 16 & 0xffff));
    ddsReg3 = (STEPREG)((tuningWord >> 32 & 0xffff));
    ddsReg4 = (STEPREG)((tuningWord >> 48 & 0xffff));
    if (dds == AWGHSB_FREQ_DDS)
    {
        WriteRegister(slot,AWGHSB_FR_DDS_DATA1+ calculateFwOffset(slot,0,AWGHSB_FR_DDS_NEW_FW_OFFSET), ddsReg1);
        WriteRegister(slot,AWGHSB_FR_DDS_DATA2+ calculateFwOffset(slot,0,AWGHSB_FR_DDS_NEW_FW_OFFSET), ddsReg2);
        WriteRegister(slot,AWGHSB_FR_DDS_DATA3+ calculateFwOffset(slot,0,AWGHSB_FR_DDS_NEW_FW_OFFSET), ddsReg3);
        WriteRegister(slot,AWGHSB_FR_DDS_DATA4+ calculateFwOffset(slot,0,AWGHSB_FR_DDS_NEW_FW_OFFSET), ddsReg4);        
        WriteRegister(slot,AWGHSB_FR_DDS_INST + calculateFwOffset(slot,0,AWGHSB_FR_DDS_NEW_FW_OFFSET),0x6);
        WaitWithSlotWrite(100, slot);
        WriteRegister(slot,AWGHSB_FR_DDS_IOUPD+ calculateFwOffset(slot,0,AWGHSB_FR_DDS_NEW_FW_OFFSET),0x0);
    }
    else if (dds == AWGHSB_DIV_DDS)
    {
        WriteRegister(slot,AWGHSB_DIV_DDS_DATA1+ calculateFwOffset(slot,0,AWGHSB_DIV_DDS_NEW_FW_OFFSET), ddsReg1);
        WriteRegister(slot,AWGHSB_DIV_DDS_DATA2+ calculateFwOffset(slot,0,AWGHSB_DIV_DDS_NEW_FW_OFFSET), ddsReg2);
        WriteRegister(slot,AWGHSB_DIV_DDS_DATA3+ calculateFwOffset(slot,0,AWGHSB_DIV_DDS_NEW_FW_OFFSET), ddsReg3);
        WriteRegister(slot,AWGHSB_DIV_DDS_DATA4+ calculateFwOffset(slot,0,AWGHSB_DIV_DDS_NEW_FW_OFFSET), ddsReg4);        
        WriteRegister(slot,AWGHSB_DIV_DDS_INST + calculateFwOffset(slot,0,AWGHSB_DIV_DDS_NEW_FW_OFFSET),0x6);
        WaitWithSlotWrite(100, slot);
        WriteRegister(slot,AWGHSB_DIV_DDS_IOUPD+ calculateFwOffset(slot,0,AWGHSB_DIV_DDS_NEW_FW_OFFSET),0x0);
    }
    return status;
}

STISTATUS AwgHsbSetClkDividers(UINT slot,UINT vcoDivider,UINT clkDivider)
{
    STISTATUS            status = STISTATUS_ERROR;
    StiAwgHsbBoard	*board;
    StiAwgHsbShadow     *shadow;

    if (ValidSlot(slot ,"AwgHsbSetClock",&board))
    {
        AwgRegBus::get(slot).clockState().setDirty(); // Mark SetClock as possibly dirty.
        
        UINT clkBits = 0x0;
        if (clkDivider == 1)
            clkBits = 0x0;
        else if (clkDivider == 2)
            clkBits = 0x4;
        else if (clkDivider == 4)
            clkBits = 0x5;
        else if (clkDivider == 8)
            clkBits = 0x6;
        else if (clkDivider == 16)
            clkBits = 0x7;
        else
        {
            AwgHsbDriverError("AwgHsbSetClkDividers","Illegal Clock Divider");
            return STISTATUS_ERROR;
        }

        UINT vcoBits = 0x0;
        if (vcoDivider == 4)
            vcoBits = 0x5;
        else if (vcoDivider == 5)
            vcoBits = 0x7;
        else if (vcoDivider == 6)
            vcoBits = 0x4;
        else if (vcoDivider == 7)
            vcoBits = 0x6;
        else if (vcoDivider == 8)
            vcoBits = 0x0;
        else if (vcoDivider == 9)
            vcoBits = 0x2;
        else
        {
            AwgHsbDriverError("AwgHsbSetClkDividers","Illegal VCO Divider");
            return STISTATUS_ERROR;
        }
        UINT bits = clkBits | (vcoBits << 3 );
        AwgHsbWriteCpldRegister(slot, AWGHSB_CLK_DIV, bits); 
        shadow = board->GetShadowPtr();
        shadow->SetVcoDivider(vcoDivider);
        shadow->SetClkDivider(clkDivider);
        status = STISTATUS_OK;
    }

    return status;

} 

const STEPREG  AWGHSB_CLOCK_BITS[AWGHSB_CLKSEL_NONE+1] = { 0xA, 0xE, 0x9, 0xB,
                                                            0xB, 0xB, 0xB,
                                                            0xB, 0xB, 0xB,
                                                                 0xB, 0x2};

STISTATUS AwgHsbSelectClock (UINT slot, AWGHSB_CLKSEL clockSelect)
{
    STISTATUS         status = STISTATUS_OK;
    //STEPREG           regValue;
    StiAwgHsbBoard   *board;
    StiAwgHsbShadow  *shadow;

    if (ValidSlot(slot ,"AwgHsbSelectClock",&board))
    {
        AwgClockState &clkState(AwgRegBus::get(slot).clockState());
        if (clkState.clockSelect() != clockSelect) clkState.setDirty(); // Mark save state dirty.

        shadow = board->GetShadowPtr();
        shadow->SetSelectedClock (clockSelect);

        if ( clockSelect >= AWGHSB_CLKSEL_SYNC_1 && clockSelect <= AWGHSB_CLKSEL_SYNC_8)
        {            
            //regValue = ((clockSelect - AWGHSB_CLKSEL_SYNC_1) << 1 ) + 0x1;
            //WriteRegister(slot,AWGHSB_SYN_CLK_MUX, regValue);                     
        }
        else
        {
            //WriteRegister(slot,AWGHSB_SYN_CLK_MUX, 0x0);    
        }
        AwgHsbWriteCpldRegister(slot, AWGHSB_CLK_SELECT, AWGHSB_CLOCK_BITS[clockSelect]);

    }
    else
        status = STISTATUS_ERROR;

    return status;
}


STISTATUS AwgHsbLoadWaveformBinary(UINT slot, UINT pin, ULONG address, ULONG numPoints, BOOL complex, USHORT *wave1, USHORT *wave2, BOOL argsChecked)
{
    STISTATUS		status = STISTATUS_ERROR;
    USHORT		*binaryDataArray;
    StiAwgHsbBoard	*board;
    StiAwgHsbShadow	*shadow;
    UINT                 chan;

    if(!argsChecked &&
       (!ValidSlot(slot,"AwgHsbLoadWaveformBinary") ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbLoadWaveformBinary",STR_IDX_PIN) ||
        !ValidAddressParameters(address,numPoints,"AwgHsbLoadWaveformBinary") ||
        !ValidSourceArrays(wave1,wave2,"AwgHsbLoadWaveformBinary")))
    {
        FuncErrorMessage ("AwgHsbLoadWaveformBinary");
        return status;
    }

	board = AwgHsbGetTestHeadBoard(slot);
    shadow = board->GetShadowPtr();
    if(shadow->GetSeqStartModeFlag(AWGHSB_CHAN_2)) //sequencer only, awg mode, this flag shouldn't be set
        //stop channel 2, in dual mode chan1 is slaved to chan2
        WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(AWGHSB_CHAN_2), 0x0008);

    if(pin == AWGHSB_CHAN_DUAL)
        chan = AWGHSB_CHAN_1;
    else
        chan = pin;

    for( ; chan <= pin && chan <= AWGHSB_CHAN_2; chan++)
    {  
		if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
        {
            AWGHSB_TRIGGER trigger = shadow->GetTrigger(chan, AWGHSB_STOP_MUX);
            AwgHsbStop(slot,chan,FALSE,FALSE);//stop immediately
            if(trigger == AWGHSB_TRIGGER_SYNC)
                AwgHsbStop(slot,chan,TRUE,FALSE);
        }
        else
		{
			if(!shadow->GetSeqStartModeFlag(chan))//sequencer only, awg mode, this flag shouldn't be set
				WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(chan), 0x0008); //stop the instrument 
		}
        board = AwgHsbGetTestHeadBoard(slot);
        if (chan==AWGHSB_CHAN_1 && wave1!=NULL)
            binaryDataArray = wave1;
        else if (chan==AWGHSB_CHAN_2 && wave2!=NULL)
            binaryDataArray = wave2;
        else
            binaryDataArray = wave1;

        status = AwgHsbLoad16BitData (slot,chan,address,numPoints,complex,binaryDataArray,TRUE, TRUE);
//        shadow->SetAddress(chan,address);
//        shadow->SetNumPoints(chan,numPoints);
    }
    return status;	
}


STISTATUS AwgHsbUnloadAllWaveNames (UINT slot, UINT pin)
{
    STISTATUS		status = STISTATUS_OK;
    StiAwgHsbBoard	*board;

    if (!ValidSlot(slot,"AwgHsbUnloadAllWaveNames",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbUnloadAllWaveNames",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbUnloadAllWaveNames");
        return status;
    }

    if (pin==AWGHSB_CHAN_DUAL)
    {
        board->DeleteAllWaveforms(AWGHSB_CHAN_1);
        board->DelAllDmasFromTable(AWGHSB_CHAN_1);
        board->DeleteAllWaveforms(AWGHSB_CHAN_2);
        board->DelAllDmasFromTable(AWGHSB_CHAN_2);
    }
    else
    {
        board->DeleteAllWaveforms(pin);
        board->DelAllDmasFromTable(pin);
    }
    return status;
}


STISTATUS AwgHsbUnloadAllSequences (UINT slot, UINT pin)
{
    STISTATUS		status = STISTATUS_OK;
    StiAwgHsbBoard	*board;

    if (!ValidSlot(slot,"AwgHsbUnloadAllSequences",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbUnloadAllSequences",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbUnloadAllSequences");
        return status;
    }

    if (pin==AWGHSB_CHAN_DUAL)
    {
        board->DeleteAllSequences(AWGHSB_CHAN_1);
        board->DelAllDmasFromTable(AWGHSB_CHAN_1);
        board->DeleteAllSequences(AWGHSB_CHAN_2);
        board->DelAllDmasFromTable(AWGHSB_CHAN_2);
    }
    else
    {
        board->DeleteAllSequences(pin);
        board->DelAllDmasFromTable(pin);
    }
    return status;
}


STISTATUS AwgGetCompDacCalFactors (UINT slot, UINT pin, double range, float &compDacValueP, float &compDacValueN)
{

    STISTATUS		    status = STISTATUS_OK;
    StiAwgHsbBoard	    *board;
    StiAwgHsbShadow	    *shadow;
    StiAwgHsbCalibration   *cal;
    AWGHSB_CONN_TYPE        curConnect;
    AWGHSB_ATTENUATION_TYPE attenIn;
    AWGHSB_ATTENUATION_TYPE attenOut;
    AWGHSB_FILTER           filter;
    double                  atten;
    STEPREG                 gainDacCode;
    STEPREG                 compDacCodeP;
    STEPREG                 compDacCodeN;
    double                  progRange;

   board = AwgHsbGetTestHeadBoard(slot);
   bool isRFGenIQLimit1V = board->IsRFGenIQLimit1V();
   bool isRFGenIQOutputAtten = board->IsRFGenIQOutputAtten();
   shadow = board->GetShadowPtr();


//printf("GetCompDac   Is IQ Limit 1V = %i     Is IQ Output Atten = %i\n", isRFGenIQLimit1V, isRFGenIQOutputAtten);  //JPK


   curConnect = shadow->GetConnection(pin); 

   curConnect = (AWGHSB_CONN_TYPE)(6);


   if(curConnect == AWGHSB_CONN_NONE)
   {

       AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_OPEN);
       if(range != AWGHSB_RANGE_NO_CHANGE)
           // shadow range for later connection statement(s)
           shadow->SetRange(pin,range);
   }
   else
   {
       if(range == AWGHSB_RANGE_NO_CHANGE)
           range = shadow->GetRange(pin);

       if(range == AWGHSB_RANGE_NONE)
       {
           attenIn  = AWGHSB_ATTEN_OPEN;
           attenOut = AWGHSB_ATTEN_OPEN;
       }
       else
       {
           progRange = range;
           if(curConnect == AWGHSB_CONN_DUT_DIFF_A || curConnect == AWGHSB_CONN_DUT_DIFF_B ||
              curConnect == AWGHSB_CONN_ABUS_DIFF || curConnect == AWGHSB_CONN_CAL_DIFF)
           {
               if(!AwgHsbValueInRange(progRange,2*AWGHSB_RANGE_MIN,2*AWGHSB_RANGE_MAX,"AwgHsbSetRange",STR_IDX_RANGE))
               {
                   AwgHsbDriverError("AwgHsbSetRange", "Invalid Range Request for Balanced Mode");
                   return STISTATUS_ERROR;
               }
               progRange = progRange/2.0;
           }
           else //single ended connections
           {
               if (isRFGenIQLimit1V && curConnect == AWGHSB_CONN_COAX_SYS && progRange > 0.884)
               {
                   progRange = 0.884;    
               }
               if(!AwgHsbValueInRange(progRange,AWGHSB_RANGE_MIN,AWGHSB_RANGE_MAX,"AwgHsbSetRange",STR_IDX_RANGE))
                   return STISTATUS_ERROR;
           }

           atten = 20.0 * log10(progRange/AWGHSB_RANGE_MAX);
//printf("***** AwgGetCompDacCalFactors A=%7.3f R=%8.6f\n", atten, progRange);
           if (isRFGenIQOutputAtten) // use new range table to reduce transients and improve SNR -- SPR 171051
           {
               if(atten <= -18)
               {
                   attenOut  = AWGHSB_ATTEN_9DB;
                   attenIn = AWGHSB_ATTEN_9DB;
               }
               else if(atten <= -15)
               {
                   attenOut  = AWGHSB_ATTEN_9DB;
                   attenIn = AWGHSB_ATTEN_6DB;
               }
               else if(atten <= -12)
               {
                   attenOut  = AWGHSB_ATTEN_9DB;
                   attenIn = AWGHSB_ATTEN_3DB;
               }
               else if(atten <= -9)
               {
                   attenOut  = AWGHSB_ATTEN_9DB;
                   attenIn = AWGHSB_ATTEN_0DB;
               }
               else if(atten <= -6)
               {
                   attenOut  = AWGHSB_ATTEN_6DB;
                   attenIn = AWGHSB_ATTEN_0DB;
               }
               else if(atten <= -3)
               {
                   attenOut  = AWGHSB_ATTEN_3DB;
                   attenIn = AWGHSB_ATTEN_0DB;
               }
               else
               {
                   attenOut  = AWGHSB_ATTEN_0DB;
                   attenIn = AWGHSB_ATTEN_0DB;
               }
           } 
           else // use old range table
           {
               if(atten <= -18)
               {
                   attenIn  = AWGHSB_ATTEN_9DB;
                   attenOut = AWGHSB_ATTEN_9DB;
               }
               else if(atten <= -15)
               {
                   attenIn  = AWGHSB_ATTEN_9DB;
                   attenOut = AWGHSB_ATTEN_6DB;
               }
               else if(atten <= -12)
               {
                   attenIn  = AWGHSB_ATTEN_9DB;
                   attenOut = AWGHSB_ATTEN_3DB;
               }
               else if(atten <= -9)
               {
                   attenIn  = AWGHSB_ATTEN_9DB;
                   attenOut = AWGHSB_ATTEN_0DB;
               }
               else if(atten <= -6)
               {
                   attenIn  = AWGHSB_ATTEN_6DB;
                   attenOut = AWGHSB_ATTEN_0DB;
               }
               else if(atten <= -3)
               {
                   attenIn  = AWGHSB_ATTEN_3DB;
                   attenOut = AWGHSB_ATTEN_0DB;
               }
               else
               {
                   attenIn  = AWGHSB_ATTEN_0DB;
                   attenOut = AWGHSB_ATTEN_0DB;
               }
           }
       }

      // use calibration if it exists
      if ((CCV_PASSED == board->GetCalibrated()) && (curConnect > AWGHSB_CONN_NONE))
      {

              cal = board->GetCalibration();
              filter = shadow->GetFilter(pin);
              cal->GetGainAndCompDacCodes(pin, filter, attenIn, attenOut, curConnect, &gainDacCode, &compDacCodeP, &compDacCodeN, static_cast<float>(progRange), slot);

              compDacValueP = (((double)compDacCodeP/(double)32768) - 1) * 5;
              compDacValueN = (((double)compDacCodeN/(double)32768) - 1) * 5;


//printf("----- AwgGetCompDacCalFactors G=%04X CP=%04X CN=%04X\n", gainDacCode, compDacCodeP, compDacCodeN);
      }//if CCV_PASSED
      else
      {
         compDacValueP = 1.5;
         compDacValueN = -1.5;

      }

   }//Else Connection != NONE

   
return status;
}//AwgGetCompDacCalFactors








STISTATUS AwgHsbSetRange (UINT slot, UINT pin, double range, BOOL argsChecked)
{
    STISTATUS		    status = STISTATUS_OK;
    StiAwgHsbBoard	    *board;
    StiAwgHsbShadow	    *shadow;
    StiAwgHsbCalibration   *cal;
    double                  atten;
    double                  compVal;       
    AWGHSB_CONN_TYPE        curConnect;
    AWGHSB_FILTER           filter;
    STEPREG                 gainDacCode;
    STEPREG                 compDacCodeP;
    STEPREG                 compDacCodeN;
    double                  progRange;
    //StiAwgHsb               *awghsb;

    double pattGainSave; // Used for James algorithm to prevent SWG overshoot 

    if (!argsChecked && (!ValidSlot(slot,"AwgHsbSetRange") ||
         !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbSetRange",STR_IDX_PIN)))
    {

        FuncErrorMessage ("AwgHsbSetRange");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbSetRange (slot,AWGHSB_CHAN_1,range,TRUE);
        if (status == STISTATUS_OK)
            status = AwgHsbSetRange(slot,AWGHSB_CHAN_2,range,TRUE);
        return status;
    }

    board = AwgHsbGetTestHeadBoard(slot);
    bool isRFGenIQLimit1V = board->IsRFGenIQLimit1V();
    bool isRFGenIQOutputAtten = board->IsRFGenIQOutputAtten();
    shadow = board->GetShadowPtr();

 
//printf("SetRange   Is IQ Limit 1V = %i     Is IQ Output Atten = %i\n", isRFGenIQLimit1V, isRFGenIQOutputAtten);  //JPK
 

    curConnect = shadow->GetConnection(pin); 

    if(curConnect == AWGHSB_CONN_NONE)
    {
        AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_OPEN);
        if(range != AWGHSB_RANGE_NO_CHANGE)
            // shadow range for later connection statement(s)
            shadow->SetRange(pin,range);
    }
    else
    {
        if(range == AWGHSB_RANGE_NO_CHANGE)
            range = shadow->GetRange(pin);
        
        AWGHSB_ATTENUATION_TYPE attenIn;
        AWGHSB_ATTENUATION_TYPE attenOut;

        if(range == AWGHSB_RANGE_NONE)
        {
            attenIn  = AWGHSB_ATTEN_OPEN;
            attenOut = AWGHSB_ATTEN_OPEN;

            //Set input atttenuator
            AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, attenIn);

            //Set output atttenuator
            AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_OUT, attenOut);
            // 4/1/06 Chuck Brooks User Coax attenuator is always open for baseline 1 *****************
            UINT ver = AwgHsbGetVerNum(slot);
            if(ver == 0 && !AwgHsbIsSwgHsb(slot))
            {
                AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_OPEN);
                AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_OPEN); 
            }
            else
            {
                AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_SYS, attenOut);
                if(curConnect == AWGHSB_CONN_COAX_USER || shadow->GetUserCoax(pin))
                    AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, attenOut);
            }
        }
        else
        {
            AWGHSB_ATTENUATION_TYPE const prevAttenIn(shadow->GetAttenuation(pin, AWGHSB_ATTEN_IN));
            progRange = range;
            if(curConnect == AWGHSB_CONN_DUT_DIFF_A || curConnect == AWGHSB_CONN_DUT_DIFF_B ||
               curConnect == AWGHSB_CONN_ABUS_DIFF || curConnect == AWGHSB_CONN_CAL_DIFF)
            {
                if(!AwgHsbValueInRange(progRange,2*AWGHSB_RANGE_MIN,2*AWGHSB_RANGE_MAX,"AwgHsbSetRange",STR_IDX_RANGE))
                {
                    AwgHsbDriverError("AwgHsbSetRange", "Invalid Range Request for Balanced Mode");
                    return STISTATUS_ERROR;
                }
                progRange = progRange/2.0;
            }
            else //single ended connections
            {
                if (isRFGenIQLimit1V && curConnect == AWGHSB_CONN_COAX_SYS && progRange > 0.884)
                {
                    progRange = 0.884;    
                }
                if(!AwgHsbValueInRange(progRange,AWGHSB_RANGE_MIN,AWGHSB_RANGE_MAX,"AwgHsbSetRange",STR_IDX_RANGE))
                    return STISTATUS_ERROR;
            }
            atten = 20.0 * log10(progRange/AWGHSB_RANGE_MAX);

//if (isRFGenIQLimit1V && curConnect == AWGHSB_CONN_COAX_SYS) printf("***** AwgHsbSetRange A=%7.3f R=%8.6f\n", atten, progRange);
            if (isRFGenIQOutputAtten) // use new range table to reduce transients and improve SNR -- SPR 171051
            {
                if(atten <= -18)
                {
                    attenOut  = AWGHSB_ATTEN_9DB;
                    attenIn = AWGHSB_ATTEN_9DB;
                }
                else if(atten <= -15)
                {
                    attenOut  = AWGHSB_ATTEN_9DB;
                    attenIn = AWGHSB_ATTEN_6DB;
                }
                else if(atten <= -12)
                {
                    attenOut  = AWGHSB_ATTEN_9DB;
                    attenIn = AWGHSB_ATTEN_3DB;
                }
                else if(atten <= -9)
                {
                    attenOut  = AWGHSB_ATTEN_9DB;
                    attenIn = AWGHSB_ATTEN_0DB;
                }
                else if(atten <= -6)
                {
                    attenOut  = AWGHSB_ATTEN_6DB;
                    attenIn = AWGHSB_ATTEN_0DB;
                }
                else if(atten <= -3)
                {
                    attenOut  = AWGHSB_ATTEN_3DB;
                    attenIn = AWGHSB_ATTEN_0DB;
                }
                else
                {
                    attenOut  = AWGHSB_ATTEN_0DB;
                    attenIn = AWGHSB_ATTEN_0DB;
                }
            } 
            else // use old range table
            {
                if(atten <= -18)
                {
                    attenIn  = AWGHSB_ATTEN_9DB;
                    attenOut = AWGHSB_ATTEN_9DB;
                }
                else if(atten <= -15)
                {
                    attenIn  = AWGHSB_ATTEN_9DB;
                    attenOut = AWGHSB_ATTEN_6DB;
                }
                else if(atten <= -12)
                {
                    attenIn  = AWGHSB_ATTEN_9DB;
                    attenOut = AWGHSB_ATTEN_3DB;
                }
                else if(atten <= -9)
                {
                    attenIn  = AWGHSB_ATTEN_9DB;
                    attenOut = AWGHSB_ATTEN_0DB;
                }
                else if(atten <= -6)
                {
                    attenIn  = AWGHSB_ATTEN_6DB;
                    attenOut = AWGHSB_ATTEN_0DB;
                }
                else if(atten <= -3)
                {
                    attenIn  = AWGHSB_ATTEN_3DB;
                    attenOut = AWGHSB_ATTEN_0DB;
                }
                else
                {
                    attenIn  = AWGHSB_ATTEN_0DB;
                    attenOut = AWGHSB_ATTEN_0DB;
                }
            }

            STEPREG regVal;
            regVal = GetShadowedRegister(slot,AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin)+ calculateFwOffset(slot,0,AWGHSB_CPLD_NEW_FW_OFFSET));
            regVal &= ~(AWGHSB_COMP_RLY_GND_NEG | AWGHSB_COMP_RLY_GND_POS); //leave everything except ground

            if(curConnect == AWGHSB_CONN_COAX_SYS ||curConnect == AWGHSB_CONN_COAX_USER || curConnect == AWGHSB_CONN_COAX_CAL)
            {
                regVal = GetShadowedRegister(slot,AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin) + calculateFwOffset(slot,0,AWGHSB_CPLD_NEW_FW_OFFSET));
                regVal |= (AWGHSB_COMP_RLY_50_OHM_POS | AWGHSB_COMP_RLY_50_OHM_NEG); //connect the 50ohm on both sides
                AwgHsbWriteCpldRegister(slot, AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin), regVal); 
            }
            else if(curConnect == AWGHSB_CONN_DUT_SE_P_A || curConnect == AWGHSB_CONN_DUT_SE_P_B ||
                    curConnect == AWGHSB_CONN_ABUS_SE_P || curConnect == AWGHSB_CONN_DUT_SE_P_A_ABUS_1 || 
                    curConnect == AWGHSB_CONN_DUT_SE_P_B_ABUS_1 ||curConnect == AWGHSB_CONN_CAL_SE_P)
            {
                regVal &= ~AWGHSB_COMP_RLY_50_OHM_POS; //Disconnect the 50ohm relay on the pos side
                regVal |= AWGHSB_COMP_RLY_50_OHM_NEG;  //Connect the 50ohm relay on the negative side
            }
            else if(curConnect == AWGHSB_CONN_DUT_SE_N_A || curConnect == AWGHSB_CONN_DUT_SE_N_B ||
                    curConnect == AWGHSB_CONN_ABUS_SE_N || curConnect == AWGHSB_CONN_DUT_SE_N_A_ABUS_3 || 
                    curConnect == AWGHSB_CONN_DUT_SE_N_B_ABUS_3 || curConnect == AWGHSB_CONN_CAL_SE_N)
            {
                regVal &= ~AWGHSB_COMP_RLY_50_OHM_NEG; //Disconnect the 50ohm relay on the neg side
                regVal |= AWGHSB_COMP_RLY_50_OHM_POS;  //Connect the 50ohm relay on the pos side
            }
            else if(curConnect == AWGHSB_CONN_DUT_DIFF_A || curConnect == AWGHSB_CONN_DUT_DIFF_B ||
                    curConnect == AWGHSB_CONN_ABUS_DIFF || curConnect == AWGHSB_CONN_DUT_DIFF_A_ABUS_1_3 ||
                    curConnect == AWGHSB_CONN_DUT_DIFF_B_ABUS_1_3 || curConnect == AWGHSB_CONN_CAL_DIFF)
            {
                regVal &= ~(AWGHSB_COMP_RLY_50_OHM_POS | AWGHSB_COMP_RLY_50_OHM_NEG); //Disconnect the 50ohm on both sides
            }

            AwgHsbWriteCpldRegister(slot, AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin), regVal); 

            // SPR 171051 - SYS coax relay opened, pattern gain set to 0 before setting gain and DAC code then SYS coax relay closed and pattern gain restored to remove spike at SGU input
            if(curConnect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) 
            {
                // Steps used for James algorithm to prevent SWG overshoot causing R&S generator to trip
                // Retrieve current pattern gain
                pattGainSave = shadow->GetPatternGain(pin);
                // Set pattern gain to 0
                AwgHsbSetPatternGain(slot, pin, 0.0);
                AwgHsbOpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
                //Set output atttenuator
                AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_OUT, attenOut);
                //Set input atttenuator
                AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, attenIn);

                // use calibration if it exists
                if ((CCV_PASSED == board->GetCalibrated()) && (curConnect > AWGHSB_CONN_NONE))
                {
                    cal = board->GetCalibration();
                    filter = shadow->GetFilter(pin);
                    cal->GetGainAndCompDacCodes(pin, filter, attenIn, attenOut, curConnect, &gainDacCode, &compDacCodeP, &compDacCodeN, static_cast<float>(progRange), slot);
                    //program the comp DACs
                    AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, compDacCodeP);
                    compVal = (((double)compDacCodeP/(double)32768) - 1) * 5;
                    shadow->SetCompDac(pin, AWGHSB_COMPDAC_P, static_cast<float>(compVal));
                    AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_N, compDacCodeN);
                    compVal = (((double)compDacCodeN/(double)32768) - 1) * 5;
                    shadow->SetCompDac(pin, AWGHSB_COMPDAC_N, static_cast<float>(compVal));
                    // Program the gain DAC

//printf("----- AwgHsbSetRange G=%04X CP=%04X CN=%04X\n", gainDacCode, compDacCodeP, compDacCodeN);
                }
                else
                {				//program the comp DAC
                    AwgHsbSetCompensationDac(slot, pin, AWGHSB_COMPDAC_P, static_cast<float>(2 * progRange));
                    AwgHsbSetCompensationDac(slot, pin, AWGHSB_COMPDAC_N, static_cast<float>(2 * progRange));
                } // if ((CCV_PASSED ...else

                UINT uSecToWait = (prevAttenIn == attenIn) ? 400 : 3100;

                // 4/1/06 Chuck Brooks User Coax attenuator is always open for baseline 1 *****************
                UINT ver = AwgHsbGetVerNum(slot);
                if(ver == 0 && !AwgHsbIsSwgHsb(slot))
                {
                    AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_OPEN);
                    AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_OPEN); 
                }
                else
                {    
                    AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_SYS, attenOut);
                    if(curConnect == AWGHSB_CONN_COAX_USER || shadow->GetUserCoax(pin))
                        AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, attenOut);
                }
                if ((CCV_PASSED == board->GetCalibrated()) && (curConnect > AWGHSB_CONN_NONE))
                {
                    AwgHsbSetGain(slot,pin,gainDacCode);
                }
                else
                {
                    //calculate code for DacGain 
                    int  aIn  = shadow->GetAttenuationVal(pin, AWGHSB_ATTEN_IN);
                    int  aOut = shadow->GetAttenuationVal(pin, AWGHSB_ATTEN_OUT);
                    unsigned short dacCode = 0;
                    if(aIn != -1 && aOut != -1) 
                        dacCode = (unsigned short)((((((2.0 * progRange) + (2 * progRange))/((40.0/3.0) * pow(10.0, (double)(aIn+aOut)/20.0) * 25 * (1.2/10.0e3) * 32)) - (27.0/12.0)) * (1024.0/6.0)) + 0.5);
                    AwgHsbSetGain(slot,pin,dacCode);
//printf("----- AwgHsbSetRange uncalibrated dacCode=%04X\n", dacCode);
                }
                WaitWithSlotWrite(uSecToWait, slot);

                AwgHsbCloseRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);

                // Reset pattern gain in 64 steps
                double steps = 64;
                double delta = pattGainSave/steps;
                double gainv = 0.0;
                for(int i = 0;i<steps;i++)
                {
                    gainv += delta;
                    AwgHsbSetPatternGain(slot, pin, gainv);
                    WaitWithSlotWrite(1, slot); //debug AwgHsbSetPatternGain
                }
                AwgHsbSetPatternGain(slot, pin, pattGainSave);
                WaitWithSlotWrite(1, slot); //debug AwgHsbSetPatternGain
            }
            else
            {
                //Set output atttenuator
                AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_OUT, attenOut);
                //Set input atttenuator
                AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, attenIn);
                // 4/1/06 Chuck Brooks User Coax attenuator is always open for baseline 1 *****************
                UINT ver = AwgHsbGetVerNum(slot);
                if(ver == 0 && !AwgHsbIsSwgHsb(slot))
                {
                    AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_OPEN);
                    AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_OPEN); 
                }
                else
                {    
                    AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_SYS, attenOut);
                    if(curConnect == AWGHSB_CONN_COAX_USER || shadow->GetUserCoax(pin))
                        AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, attenOut);
                }

                // use calibration if it exists
                if ((CCV_PASSED == board->GetCalibrated()) && (curConnect > AWGHSB_CONN_NONE))
                {
                    cal = board->GetCalibration();
                    filter = shadow->GetFilter(pin);
                    cal->GetGainAndCompDacCodes(pin, filter, attenIn, attenOut, curConnect, &gainDacCode, &compDacCodeP, &compDacCodeN, static_cast<float>(progRange), slot);
                    //program the comp DACs
                    AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, compDacCodeP);
                    compVal = (((double)compDacCodeP/(double)32768) - 1) * 5;
                    shadow->SetCompDac(pin, AWGHSB_COMPDAC_P, static_cast<float>(compVal));
                    AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_N, compDacCodeN);
                    compVal = (((double)compDacCodeN/(double)32768) - 1) * 5;
                    shadow->SetCompDac(pin, AWGHSB_COMPDAC_N, static_cast<float>(compVal));
                    // Program the gain DAC

//printf("----- AwgHsbSetRange G=%04X CP=%04X CN=%04X\n", gainDacCode, compDacCodeP, compDacCodeN);
                    AwgHsbSetGain(slot,pin,gainDacCode);
                }
                else
                {				//program the comp DAC
                    AwgHsbSetCompensationDac(slot, pin, AWGHSB_COMPDAC_P, static_cast<float>(2 * progRange));
                    AwgHsbSetCompensationDac(slot, pin, AWGHSB_COMPDAC_N, static_cast<float>(2 * progRange));

                    //calculate code for DacGain 
                    int  aIn  = shadow->GetAttenuationVal(pin, AWGHSB_ATTEN_IN);
                    int  aOut = shadow->GetAttenuationVal(pin, AWGHSB_ATTEN_OUT);
                    unsigned short dacCode = 0;
                    if(aIn != -1 && aOut != -1) 
                        dacCode = (unsigned short)((((((2.0 * progRange) + (2 * progRange))/((40.0/3.0) * pow(10.0, (double)(aIn+aOut)/20.0) * 25 * (1.2/10.0e3) * 32)) - (27.0/12.0)) * (1024.0/6.0)) + 0.5);
                    AwgHsbSetGain(slot,pin,dacCode);
                } // if ((CCV_PASSED ...else
            } // if(curConnect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) ... else

        } // if(range != AWGHSB_RANGE_NONE)

        //shadow range
        shadow->SetRange(pin,range);
    }
    
    return status;
}

STISTATUS AwgHsbSetRangeParallel(RangeInfoPtrList &rangeInfos, BOOL argsChecked)
{
    UINT slot;
    UINT uSecToWait(400);
    for (RangeInfo *rangeInfo : rangeInfos) {
        slot = rangeInfo->slot;
        UINT pin(rangeInfo->pin); // from pinSRec thus never AWGHSB_CHAN_DUAL
        double range(rangeInfo->range);

        if (!argsChecked &&
            (!ValidSlot(slot,"AwgHsbSetRangeParallel") || !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbSetRangeParallel",STR_IDX_PIN))) {
            FuncErrorMessage("AwgHsbSetRangeParallel");
            return STISTATUS_ERROR;
        }

        StiAwgHsbBoard *board = AwgHsbGetTestHeadBoard(slot);
        rangeInfo->isRFGenIQLimit1V = board->IsRFGenIQLimit1V();
        StiAwgHsbShadow *shadow = board->GetShadowPtr();
        rangeInfo->shadow = shadow;
//printf("AwgHsbSetRangeParallel   Is IQ Limit 1V = %i     Is IQ Output Atten = %i\n", rangeInfo->isRFGenIQLimit1V, board->IsRFGenIQOutputAtten());  //JPK

        AWGHSB_CONN_TYPE curConnect = shadow->GetConnection(pin); 
        AWGHSB_ATTENUATION_TYPE prevAttenIn = shadow->GetAttenuation(pin, AWGHSB_ATTEN_IN);
        if (curConnect == AWGHSB_CONN_NONE) {
            AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_OPEN);
            if (range != AWGHSB_RANGE_NO_CHANGE)
                shadow->SetRange(pin, range); // shadow range for later connection statement(s)
        }
        else {
            if (range == AWGHSB_RANGE_NO_CHANGE)
                range = shadow->GetRange(pin);

            double progRange;
            AWGHSB_ATTENUATION_TYPE attenIn;
            AWGHSB_ATTENUATION_TYPE attenOut;
            if (range == AWGHSB_RANGE_NONE) {
                attenIn  = AWGHSB_ATTEN_OPEN;
                attenOut = AWGHSB_ATTEN_OPEN;
            }
            else {
                progRange = range; // TODO progRange set here but used outside else, thus potential UMR
                if (curConnect == AWGHSB_CONN_DUT_DIFF_A || curConnect == AWGHSB_CONN_DUT_DIFF_B ||
                    curConnect == AWGHSB_CONN_ABUS_DIFF  || curConnect == AWGHSB_CONN_CAL_DIFF) {
                    if (!AwgHsbValueInRange(progRange,2*AWGHSB_RANGE_MIN,2*AWGHSB_RANGE_MAX,"AwgHsbSetRangeParallel",STR_IDX_RANGE)) {
                        AwgHsbDriverError("AwgHsbSetRangeParallel", "Invalid Range Request for Balanced Mode");
                        return STISTATUS_ERROR;
                    }
                    progRange /= 2.0;
                }
                else { //single ended connections
                    if (rangeInfo->isRFGenIQLimit1V && curConnect == AWGHSB_CONN_COAX_SYS && progRange > 0.884)
                        progRange = 0.884;    
                    if (!AwgHsbValueInRange(progRange,AWGHSB_RANGE_MIN,AWGHSB_RANGE_MAX,"AwgHsbSetRangeParallel",STR_IDX_RANGE))
                        return STISTATUS_ERROR;
                }
                double atten = 20.0 * log10(progRange / AWGHSB_RANGE_MAX);
//if (rangeInfo->isRFGenIQLimit1V && curConnect == AWGHSB_CONN_COAX_SYS) printf("***** AwgHsbSetRangeParallel A=%7.3f R=%8.6f\n", atten, progRange);

                if (board->IsRFGenIQOutputAtten()) { // use new range table to reduce transients and improve SNR -- SPR 171051
                    if      (atten <= -18) { attenOut = AWGHSB_ATTEN_9DB; attenIn = AWGHSB_ATTEN_9DB; }
                    else if (atten <= -15) { attenOut = AWGHSB_ATTEN_9DB; attenIn = AWGHSB_ATTEN_6DB; }
                    else if (atten <= -12) { attenOut = AWGHSB_ATTEN_9DB; attenIn = AWGHSB_ATTEN_3DB; }
                    else if (atten <=  -9) { attenOut = AWGHSB_ATTEN_9DB; attenIn = AWGHSB_ATTEN_0DB; }
                    else if (atten <=  -6) { attenOut = AWGHSB_ATTEN_6DB; attenIn = AWGHSB_ATTEN_0DB; }
                    else if (atten <=  -3) { attenOut = AWGHSB_ATTEN_3DB; attenIn = AWGHSB_ATTEN_0DB; }
                    else                   { attenOut = AWGHSB_ATTEN_0DB; attenIn = AWGHSB_ATTEN_0DB; }
                } 
                else { // use old range table
                    if      (atten <= -18) { attenIn = AWGHSB_ATTEN_9DB; attenOut = AWGHSB_ATTEN_9DB; }
                    else if (atten <= -15) { attenIn = AWGHSB_ATTEN_9DB; attenOut = AWGHSB_ATTEN_6DB; }
                    else if (atten <= -12) { attenIn = AWGHSB_ATTEN_9DB; attenOut = AWGHSB_ATTEN_3DB; }
                    else if (atten <=  -9) { attenIn = AWGHSB_ATTEN_9DB; attenOut = AWGHSB_ATTEN_0DB; }
                    else if (atten <=  -6) { attenIn = AWGHSB_ATTEN_6DB; attenOut = AWGHSB_ATTEN_0DB; }
                    else if (atten <=  -3) { attenIn = AWGHSB_ATTEN_3DB; attenOut = AWGHSB_ATTEN_0DB; }
                    else                   { attenIn = AWGHSB_ATTEN_0DB; attenOut = AWGHSB_ATTEN_0DB; }
                }
            }
            shadow->SetRange(pin, range); //shadow range

            if (range != AWGHSB_RANGE_NONE) {
                STEPREG regVal = GetShadowedRegister(slot,AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin)+ calculateFwOffset(slot,0,AWGHSB_CPLD_NEW_FW_OFFSET));
                regVal &= ~(AWGHSB_COMP_RLY_GND_NEG | AWGHSB_COMP_RLY_GND_POS); // leave everything except ground

                if (curConnect == AWGHSB_CONN_COAX_SYS ||curConnect == AWGHSB_CONN_COAX_USER || curConnect == AWGHSB_CONN_COAX_CAL) {
                    regVal = GetShadowedRegister(slot,AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin) + calculateFwOffset(slot,0,AWGHSB_CPLD_NEW_FW_OFFSET));
                    regVal |= (AWGHSB_COMP_RLY_50_OHM_POS | AWGHSB_COMP_RLY_50_OHM_NEG); // connect the 50ohm on both sides
                    AwgHsbWriteCpldRegister(slot, AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin), regVal); 
                }
                else if (curConnect == AWGHSB_CONN_DUT_SE_P_A || curConnect == AWGHSB_CONN_DUT_SE_P_B ||
                         curConnect == AWGHSB_CONN_ABUS_SE_P || curConnect == AWGHSB_CONN_DUT_SE_P_A_ABUS_1 || 
                         curConnect == AWGHSB_CONN_DUT_SE_P_B_ABUS_1 ||curConnect == AWGHSB_CONN_CAL_SE_P) {
                    regVal &= ~AWGHSB_COMP_RLY_50_OHM_POS; // Disconnect the 50ohm relay on the pos side
                    regVal |= AWGHSB_COMP_RLY_50_OHM_NEG;  // Connect the 50ohm relay on the negative side
                }
                else if (curConnect == AWGHSB_CONN_DUT_SE_N_A || curConnect == AWGHSB_CONN_DUT_SE_N_B ||
                         curConnect == AWGHSB_CONN_ABUS_SE_N || curConnect == AWGHSB_CONN_DUT_SE_N_A_ABUS_3 || 
                         curConnect == AWGHSB_CONN_DUT_SE_N_B_ABUS_3 || curConnect == AWGHSB_CONN_CAL_SE_N) {
                    regVal &= ~AWGHSB_COMP_RLY_50_OHM_NEG; // Disconnect the 50ohm relay on the neg side
                    regVal |= AWGHSB_COMP_RLY_50_OHM_POS;  // Connect the 50ohm relay on the pos side
                }
                else if (curConnect == AWGHSB_CONN_DUT_DIFF_A || curConnect == AWGHSB_CONN_DUT_DIFF_B ||
                         curConnect == AWGHSB_CONN_ABUS_DIFF || curConnect == AWGHSB_CONN_DUT_DIFF_A_ABUS_1_3 ||
                         curConnect == AWGHSB_CONN_DUT_DIFF_B_ABUS_1_3 || curConnect == AWGHSB_CONN_CAL_DIFF) {
                    regVal &= ~(AWGHSB_COMP_RLY_50_OHM_POS | AWGHSB_COMP_RLY_50_OHM_NEG); // Disconnect the 50ohm on both sides
                }

                AwgHsbWriteCpldRegister(slot, AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin), regVal); 

                // SPR 171051 - SYS coax relay opened, pattern gain set to 0 before setting gain and DAC code then SYS coax relay closed and pattern gain restored to remove spike at SGU input
                if (curConnect == AWGHSB_CONN_COAX_SYS && rangeInfo->isRFGenIQLimit1V) {
                    // Steps used for James algorithm to prevent SWG overshoot causing R&S generator to trip
                    double pattGainSave = shadow->GetPatternGain(pin); // Retrieve current pattern gain
                    AwgHsbSetPatternGain(slot, pin, 0.0); // Set pattern gain to 0
                    AwgHsbOpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
                    AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_OUT, attenOut); // Set output atttenuator
                    AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, attenIn); // Set input atttenuator

                    // use calibration if it exists
                    if ((CCV_PASSED == board->GetCalibrated()) && (curConnect > AWGHSB_CONN_NONE)) {
                        StiAwgHsbCalibration *cal = board->GetCalibration();
                        STEPREG gainDacCode, compDacCodeP, compDacCodeN;
                        cal->GetGainAndCompDacCodes(pin, shadow->GetFilter(pin), attenIn, attenOut, curConnect, &gainDacCode, &compDacCodeP, &compDacCodeN, static_cast<float>(progRange), slot);
                        // program the comp DACs
                        AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, compDacCodeP);
                        double compVal((((double)compDacCodeP / 32768.0) - 1.0) * 5.0);
                        shadow->SetCompDac(pin, AWGHSB_COMPDAC_P, static_cast<float>(compVal));
                        AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_N, compDacCodeN);
                        compVal = (((double)compDacCodeN / 32768.0) - 1.0) * 5.0;
                        shadow->SetCompDac(pin, AWGHSB_COMPDAC_N, static_cast<float>(compVal));
                        // Program the gain DAC
                        rangeInfo->fillGainCodes(gainDacCode);
//printf("----- AwgHsbSetRangeParallel G=%04X CP=%04X CN=%04X\n", gainDacCode, compDacCodeP, compDacCodeN);
                    }
                    else {
                        // program the comp DAC
                        AwgHsbSetCompensationDac(slot, pin, AWGHSB_COMPDAC_P, static_cast<float>(2.0 * progRange));
                        AwgHsbSetCompensationDac(slot, pin, AWGHSB_COMPDAC_N, static_cast<float>(2.0 * progRange));
                        // calculate code for DacGain 
                        int aIn  = shadow->GetAttenuationVal(pin, AWGHSB_ATTEN_IN);
                        int aOut = shadow->GetAttenuationVal(pin, AWGHSB_ATTEN_OUT);
                        unsigned short dacCode = 0;
                        if (aIn != -1 && aOut != -1) 
                            dacCode = (unsigned short)(((((4.0 * progRange)/((40.0/3.0) * pow(10.0, (double)(aIn+aOut)/20.0) * 25.0 * (1.2/10.0e3) * 32.0)) - (27.0/12.0)) * (1024.0/6.0)) + 0.5);
                        rangeInfo->fillGainCodes(dacCode);
//printf("----- AwgHsbSetRangeParallel uncalibrated dacCode=%04X\n", dacCode);
                    } // if ((CCV_PASSED ...else

                    if (prevAttenIn != attenIn)
                        uSecToWait = 3100;

                    AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_SYS, attenOut);
                    if (curConnect == AWGHSB_CONN_COAX_USER || shadow->GetUserCoax(pin))
                        AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, attenOut);

                    // no need to call AwgHsbValueInRange on cached pattGainSave (priorly validated)
                    // Reset pattern gain in 64 steps
                    double delta = pattGainSave / +RangeInfo::PATTERN_GAIN_LEN;
                    double gainv = 0.0;
                    for (int idx(0); idx < RangeInfo::PATTERN_GAIN_LEN-1; ++idx) {
                        gainv += delta;
                        rangeInfo->patternGains[idx] = gainv;
                    }
                    rangeInfo->patternGains[RangeInfo::PATTERN_GAIN_LEN-1] = pattGainSave;
                    rangeInfo->isWritePatternGain = true;
                }
                else {
                    AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_OUT, attenOut); // Set output atttenuator
                    AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, attenIn); // Set input atttenuator
                    AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_SYS, attenOut);
                    if (curConnect == AWGHSB_CONN_COAX_USER || shadow->GetUserCoax(pin))
                        AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, attenOut);

                    // use calibration if it exists
                    if ((CCV_PASSED == board->GetCalibrated()) && (curConnect > AWGHSB_CONN_NONE)) {
                        StiAwgHsbCalibration *cal = board->GetCalibration();
                        STEPREG gainDacCode, compDacCodeP, compDacCodeN;
                        cal->GetGainAndCompDacCodes(pin, shadow->GetFilter(pin), attenIn, attenOut, curConnect, &gainDacCode, &compDacCodeP, &compDacCodeN, static_cast<float>(progRange), slot);
                        // program the comp DACs
                        AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, compDacCodeP);
                        double compVal = (((double)compDacCodeP/32768.0) - 1.0) * 5.0;
                        shadow->SetCompDac(pin, AWGHSB_COMPDAC_P, static_cast<float>(compVal));
                        AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_N, compDacCodeN);
                        compVal = (((double)compDacCodeN/32768.0) - 1.0) * 5.0;
                        shadow->SetCompDac(pin, AWGHSB_COMPDAC_N, static_cast<float>(compVal));
                        // Program the gain DAC
                        rangeInfo->fillGainCodes(gainDacCode);
//printf("----- AwgHsbSetRangeParallel G=%04X CP=%04X CN=%04X\n", gainDacCode, compDacCodeP, compDacCodeN);
                    }
                    else {
                        // program the comp DAC
                        AwgHsbSetCompensationDac(slot, pin, AWGHSB_COMPDAC_P, static_cast<float>(2.0 * progRange));
                        AwgHsbSetCompensationDac(slot, pin, AWGHSB_COMPDAC_N, static_cast<float>(2.0 * progRange));
                        // calculate code for DacGain 
                        int  aIn  = shadow->GetAttenuationVal(pin, AWGHSB_ATTEN_IN);
                        int  aOut = shadow->GetAttenuationVal(pin, AWGHSB_ATTEN_OUT);
                        unsigned short dacCode = 0;
                        if(aIn != -1 && aOut != -1)
                            dacCode = (unsigned short)(((((4.0 * progRange)/((40.0/3.0) * pow(10.0, (double)(aIn+aOut)/20.0) * 25.0 * (1.2/10.0e3) * 32.0)) - (27.0/12.0)) * (1024.0/6.0)) + 0.5);
                        rangeInfo->fillGainCodes(dacCode);
                    } // if ((CCV_PASSED ...else
                } // if(curConnect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) ... else
            } // if(range != AWGHSB_RANGE_NONE)
        }
    }

    if (!rangeInfos.empty()) {
        AwgHsbSetGainParallel(rangeInfos);
        WaitWithSlotWrite(uSecToWait, slot);
    }

    for (RangeInfo *rangeInfo : rangeInfos) {
        UINT pin(rangeInfo->pin);
        if (rangeInfo->range != AWGHSB_RANGE_NONE && rangeInfo->shadow->GetConnection(pin) == AWGHSB_CONN_COAX_SYS && rangeInfo->isRFGenIQLimit1V)
            AwgHsbCloseRelay(rangeInfo->slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
    }

    AwgHsbSetPatternGainParallel(rangeInfos);
    return STISTATUS_OK;
}

const STEPREG   AWGHSB_FILTER_BITS[AWGHSB_FILTER_NO_CHANGE] = {0x0000,0x0F00, 0x00F0, 0x000F, 0x00F0, 0xF000};

STISTATUS AwgHsbSetFilter (UINT slot, UINT pin, AWGHSB_FILTER filter, BOOL argsChecked)
{
    STISTATUS		  status = STISTATUS_OK;
    StiAwgHsbBoard	 *board;
    StiAwgHsbShadow	 *shadow;
    AWGHSB_OFFSET_TYPE    reference;
    UINT		  shadowedGain;
    float                 shadowedOffset;

    if (!argsChecked &&
        (!ValidSlot(slot,"AwgHsbSetFilter") ||
         !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbSetFilter",STR_IDX_PIN) ||
         !AwgHsbValueInRange(filter,AWGHSB_FILTER_100MHZ,AWGHSB_FILTER_NO_CHANGE,"AwgHsbSetFilter",STR_IDX_FILTER)))
    {
        FuncErrorMessage ("AwgHsbSetFilter");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbSetFilter (slot,AWGHSB_CHAN_1,filter,TRUE);
        if (status == STISTATUS_OK)
            status = AwgHsbSetFilter(slot,AWGHSB_CHAN_2,filter,TRUE);
        return status;
    }

    if (filter < AWGHSB_FILTER_NO_CHANGE)
    {
        if((filter == AWGHSB_FILTER_10MHZ && !AwgHsbIsSwgHsb(slot)) ||
           (filter == AWGHSB_FILTER_70MHZ && AwgHsbIsSwgHsb(slot)))
        {
            AwgHsbDriverError("AwgHsbSetFilter", "Invalid Filter Setting");
            return STISTATUS_ERROR;
        }
        board = AwgHsbGetTestHeadBoard(slot);
        shadow = board->GetShadowPtr();
        shadow->SetFilter(pin,filter);
        shadowedGain = shadow->GetGain(pin);
        status = AwgHsbSetGain(slot,pin,shadowedGain);  // For re-calibration
        if(status == STISTATUS_OK)
        {
            reference = shadow->GetReference(pin);
            if (reference == AWGHSB_OFFSET_DAC)
            {
                shadowedOffset = shadow->GetOffsetDac(pin);
                status = AwgHsbSetOffsetReference(slot,pin, AWGHSB_OFFSET_DAC, shadowedOffset); // For re-cal
                if(status != STISTATUS_OK)
                    return status;
            }
        
            UINT regVal = AWGHSB_FILTER_BITS[filter];
            AwgHsbWriteCpldRegister(slot,AWGHSB_FILTER_RLY + CPLD_ADR_OFFSET(pin), regVal);    
        }
    }
    
    return status;
}


STISTATUS AwgHsbSetGain (UINT slot, UINT pin, UINT gainCode)
{
    STISTATUS			status = STISTATUS_OK;
    StiAwgHsbBoard		*board;
    StiAwgHsbShadow		*shadow;

    if (!ValidSlot(slot,"AwgHsbSetGain",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbSetGain",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbSetGain");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbSetGain(slot,AWGHSB_CHAN_1,gainCode);
        if (status == STISTATUS_OK)
            status = AwgHsbSetGain(slot,AWGHSB_CHAN_2,gainCode);
        return status;
    }

    shadow = board->GetShadowPtr();
    AWGHSB_CONN_TYPE  curConnect = shadow->GetConnection(pin);

    if (curConnect == AWGHSB_CONN_COAX_SYS && board->IsRFGenIQLimit1V())
    {
        UINT curCode = shadow->GetGain(pin);

        UINT stepCode = ((curCode < gainCode) ? (gainCode - curCode) : (curCode - gainCode)) / 16;

        if (curCode < gainCode)
        {
            for (UINT progCode = curCode + stepCode; progCode < (gainCode - stepCode) && stepCode > 1; progCode = progCode + stepCode)
            {
                //AD9779
                AwgHsbDacRegWrite( slot, pin, progCode & 0xFF,        AWGHSB_DAC_IDAC1);  //setup gain register for main dac
                AwgHsbDacRegWrite( slot, pin, (progCode >> 8 ) & 0x3, AWGHSB_DAC_IDAC2 ); //setup gain register for main dac 
                WaitWithSlotWrite(1, slot);
            }
        }
        else
        {
            for (UINT progCode = curCode; progCode > (gainCode + stepCode) && stepCode > 1; progCode = progCode - stepCode)
            {
                //AD9779
                AwgHsbDacRegWrite( slot, pin, progCode & 0xFF,        AWGHSB_DAC_IDAC1);  //setup gain register for main dac
                AwgHsbDacRegWrite( slot, pin, (progCode >> 8 ) & 0x3, AWGHSB_DAC_IDAC2 ); //setup gain register for main dac 
                WaitWithSlotWrite(1, slot);
            }
        }
    }
    shadow->SetGain(pin,gainCode);
        
    //AD9779
    AwgHsbDacRegWrite( slot, pin, gainCode & 0xFF,        AWGHSB_DAC_IDAC1);  //setup gain register for main dac
    AwgHsbDacRegWrite( slot, pin, (gainCode >> 8 ) & 0x3, AWGHSB_DAC_IDAC2 ); //setup gain register for main dac 
    
    return status;
}

void RangeInfo::fillGainCodes(UINT gainCode)
{
// std::cout<<"RangeInfo::fillGainCodes from curCode=0x"<<std::hex<<shadow->GetGain(pin)<<" to gainCode=0x"<<gainCode<<" Enter";
    gainDacCodeIdx = -1;
    if (shadow->GetConnection(pin) == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) {
        UINT const curCode(shadow->GetGain(pin));
        // use floating point to avoid cummulative rounding errors
        float const delta((static_cast<float>(gainCode) - curCode) / +RangeInfo::GAIN_CODE_LEN);
        if (delta < -1.0 || delta > 1.0) {
            for (float gain(curCode + delta); gainDacCodeIdx < RangeInfo::GAIN_CODE_LEN - 2; gain += delta) {
                gainDacCodes[++gainDacCodeIdx] = gain; // implicit float->uint conversion (round down)
            }
        }
    }
    gainDacCodes[++gainDacCodeIdx] = gainCode;
// std::cout<<"\n  gainDacCodeIdx="<<gainDacCodeIdx;
// if (gainDacCodeIdx >= RangeInfo::GAIN_CODE_LEN) std::cout<<"*F*";
// std::cout<<" gainDacCodes {";
// for (UINT gainDacCode : gainDacCodes) std::cout<<" 0x"<<gainDacCode;
// std::cout<<std::dec<<" }\nRangeInfo::fillGainCodes Exit"<<std::endl;
}

STISTATUS AwgHsbSetOffsetReference(UINT slot, UINT pin, AWGHSB_OFFSET_TYPE offset, float dacValue)
{

static const STEPREG AWGHSB_OFFSET_REF_BITS[AWGHSB_OFFSET_GND+1] = {0x0,AWGHSB_SRC_OFFSET_RLY_DUT_REF,
                                                                        AWGHSB_SRC_OFFSET_RLY_DUT_REF,
                                                                        AWGHSB_SRC_OFFSET_RLY_INT_REF,
                                                                        AWGHSB_SRC_OFFSET_RLY_ABUS,
                                                                        AWGHSB_SRC_OFFSET_RLY_GND};

    STISTATUS           status = STISTATUS_ERROR;
    StiAwgHsbShadow    *shadow;
    //AWGHSB_OFFSET_REF   reference = AWGHSB_OFFSET_REF_NONE;
    STEPREG             refOffsetMask = 0x24; //Don't change offset ref relays
    STEPREG             offsetBits = 0x0; 
    UINT                regVal; 

    if (!ValidSlot(slot,"AwgHsbSetOffsetReference") ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbSetOffsetReference()",STR_IDX_PIN) ||
        !AwgHsbValueInRange(offset,AWGHSB_OFFSET_NONE,AWGHSB_OFFSET_GND,"AwgHsbSetOffsetReference()",STR_IDX_OFF_REF))
    {
        FuncErrorMessage ("AwgHsbSetOffsetReference");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbSetOffsetReference(slot,AWGHSB_CHAN_1,offset,dacValue);
        if (status == STISTATUS_OK)
            status = AwgHsbSetOffsetReference(slot,AWGHSB_CHAN_2,offset,dacValue);
        return status;
    }

    shadow = AwgHsbGetShadow(slot);
    //AWGHSB_CONN_TYPE currentConnection = shadow->GetConnection(pin);
    AWGHSB_OFFSET_TYPE currentOffsetRef = shadow->GetReference(pin);
    
    //shadow offset relays for GDT
    shadow->SetGdtRelay(pin, AWGHSB_REF_A_RELAY, AWGHSB_RELAY_OPEN);
    shadow->SetGdtRelay(pin, AWGHSB_REF_B_RELAY, AWGHSB_RELAY_OPEN); 
    shadow->SetGdtRelay(pin, AWGHSB_OFFSET_GROUND_RELAY, AWGHSB_RELAY_OPEN);
    shadow->SetGdtRelay(pin, AWGHSB_OFFSET_DAC_RELAY, AWGHSB_RELAY_OPEN);
    if(currentOffsetRef != offset)
    {
        if(currentOffsetRef == AWGHSB_OFFSET_DUT_A || currentOffsetRef == AWGHSB_OFFSET_DUT_B || offset == AWGHSB_OFFSET_NONE)
        {
            regVal = GetShadowedRegister(slot,AWGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin) + calculateFwOffset(slot,0,AWGHSB_CPLD_NEW_FW_OFFSET));
            regVal &= ~refOffsetMask;  // keep everything but ref relays
        }
            
        if(currentOffsetRef != AWGHSB_OFFSET_GND)
        {
            if(currentOffsetRef != AWGHSB_OFFSET_DAC)
            {
                AwgHsbWriteCpldRegister(slot,AWGHSB_SRC_OFFSET_RLY + CPLD_ADR_OFFSET(pin),AWGHSB_OFFSET_REF_BITS[AWGHSB_OFFSET_DAC]);//discharge the capacitors
                WaitWithSlotWrite(400, slot);
            }
            status = AwgHsbSetOffsetDac(slot,pin,0.0); //program offset DAC to zero to discharge the capacitors
            if(status != STISTATUS_OK)
                return status;
            WaitWithSlotWrite(1000, slot);     
        }
        
        //make new connection
        AwgHsbWriteCpldRegister(slot,AWGHSB_SRC_OFFSET_RLY + CPLD_ADR_OFFSET(pin),AWGHSB_OFFSET_REF_BITS[offset]);
        if(offset == AWGHSB_OFFSET_DUT_A || offset == AWGHSB_OFFSET_DUT_B)
        {
	    offsetBits = 0x4;
	    if(offset == AWGHSB_OFFSET_DUT_B)
		offsetBits = 0x20;
            // close Dut ref relays
            regVal = GetShadowedRegister(slot,AWGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin) + calculateFwOffset(slot,0,AWGHSB_CPLD_NEW_FW_OFFSET));
            regVal &= ~refOffsetMask;  // keep everything but ref relays
            regVal |= offsetBits;
            AwgHsbWriteCpldRegister(slot,AWGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin), regVal);
        }

        WaitWithSlotWrite(400, slot);
    }

    if(offset == AWGHSB_OFFSET_DUT_A)
        shadow->SetGdtRelay(pin, AWGHSB_REF_A_RELAY, AWGHSB_RELAY_CLOSE);
    else if(offset == AWGHSB_OFFSET_DUT_B)
        shadow->SetGdtRelay(pin, AWGHSB_REF_B_RELAY, AWGHSB_RELAY_CLOSE);
    else if(offset == AWGHSB_OFFSET_DAC)
        shadow->SetGdtRelay(pin, AWGHSB_OFFSET_DAC_RELAY, AWGHSB_RELAY_CLOSE);
    else if(offset == AWGHSB_OFFSET_GND)
        shadow->SetGdtRelay(pin, AWGHSB_OFFSET_GROUND_RELAY, AWGHSB_RELAY_CLOSE);

    status = STISTATUS_OK;
    if ( offset == AWGHSB_OFFSET_DAC)
        status =  AwgHsbSetOffsetDac(slot,pin,dacValue);
    if(status == STISTATUS_OK)
        // shadow the new offset reference connection
        shadow->SetReference(pin,offset);

    return status;
}

//This api use the comp DAC to output the DC
STISTATUS AwgHsbSetDcOutput (UINT slot, UINT pin, float forceVolt)
{
    STISTATUS               status = STISTATUS_OK;
    StiAwgHsbBoard         *board;
    StiAwgHsbShadow        *shadow;
    StiAwgHsbCalibration   *cal;
    STEPREG                 regVal;
    STEPREG                 pCompDacCode;
    STEPREG                 nCompDacCode;
    double                  atten;
    AWGHSB_ATTENUATION_TYPE attenOut;

    if ((ValidSlot(slot,"AwgHsbSetDcOutput") &&
        AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbSetDcOutput",STR_IDX_PIN)))
    {
        if (pin == AWGHSB_CHAN_DUAL)
        {
            status = AwgHsbSetDcOutput(slot,AWGHSB_CHAN_1,forceVolt);
            if (status == STISTATUS_OK)
                status = AwgHsbSetDcOutput(slot,AWGHSB_CHAN_2,forceVolt);
            return status;
        }
        
        
        AwgHsbSetGain(slot, pin, 0x0); //Set Dac gain to the lowest - 8.66mA
        //program the force DAC
        AwgHsbSetForceDacBits(slot, pin, 0x0000);//zero current output
        //Disconnect input stage
        AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_OPEN);
        AwgHsbSetFilter(slot,pin,AWGHSB_FILTER_NONE,TRUE);
        //Connect the comp DAC to the input of the op-Amp
        AwgHsbReadCpldRegister ( slot, AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin), &regVal);
        regVal &= ~(AWGHSB_COMP_RLY_GND_NEG | AWGHSB_COMP_RLY_GND_NEG); //leave everything except ground
        AwgHsbWriteCpldRegister(slot, AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin), regVal); 

        board = AwgHsbGetTestHeadBoard(slot);
        shadow = board->GetShadowPtr();
        AWGHSB_CONN_TYPE connection = shadow->GetConnection(pin);

        if(connection == AWGHSB_CONN_DUT_DIFF_A || connection == AWGHSB_CONN_DUT_DIFF_B ||
           connection == AWGHSB_CONN_ABUS_DIFF || connection == AWGHSB_CONN_CAL_DIFF)
        {
            if(!AwgHsbValueInRange(forceVolt,-(float)(2*AWGHSB_RANGE_MAX),(float)(2*AWGHSB_RANGE_MAX),"AwgHsbSetCompDcOutput", STR_IDX_DC_VOLT))
            {
                AwgHsbDriverError("AwgHsbSetCompDcOutput", "Invalid Static DC Request for Balanced Mode");
                return STISTATUS_ERROR;
            }
        }
        else //single ended connections
        {
            if(!AwgHsbValueInRange(forceVolt,-(float)AWGHSB_RANGE_MAX,(float)AWGHSB_RANGE_MAX,"AwgHsbSetCompDcOutput",STR_IDX_DC_VOLT))
                return STISTATUS_ERROR;
        }
        //Calculate the compensation voltage
        atten = 20.0 * log10(fabs(forceVolt)/AWGHSB_RANGE_MAX);

        if(atten <= -9)
        {      
            attenOut  = AWGHSB_ATTEN_9DB;
            atten = -9;
        }
        else if(atten <= -6)
        {
            attenOut  = AWGHSB_ATTEN_6DB;
            atten = -6;
        }
        else if(atten <= -3)
        {
            attenOut  = AWGHSB_ATTEN_3DB;
            atten = -3;
        }
        else
        {
            attenOut = AWGHSB_ATTEN_0DB;
            atten = 0;
        }
        AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_OUT, attenOut);
        if(connection == AWGHSB_CONN_DUT_SE_P_A || connection == AWGHSB_CONN_DUT_SE_P_B
           || connection == AWGHSB_CONN_ABUS_SE_P ||connection == AWGHSB_CONN_CAL_SE_P)
        {
            /*
            //connect the 50 Ohm relay on the negative side
            ReadRegister ( slot, AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin), &regVal);
            regVal = (regVal&(~AWGHSB_COMP_RLY_50_OHM_POS)) | AWGHSB_COMP_RLY_50_OHM_NEG;
            WriteRegister(slot, AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin), regVal); 
            */
            // use calibration if it exists
            if (CCV_PASSED == board->GetCalibrated())
            {
                cal = board->GetCalibration();
                cal->GetCompDacCodesForDc(pin, attenOut, connection, &pCompDacCode, &nCompDacCode, static_cast<float>(2.0 * forceVolt));
                AwgHsbSetCompensationDacBits (slot, pin, AWGHSB_COMPDAC_P, pCompDacCode);
                AwgHsbSetCompensationDacBits (slot, pin, AWGHSB_COMPDAC_N, nCompDacCode);
            }
            else
            {
                float compVolt = static_cast<float>(-2.0 * (forceVolt/pow(10.0,atten/20.0)));
                //program the DAC
                AwgHsbSetCompensationDac(slot, pin, AWGHSB_COMPDAC_P, compVolt);
                AwgHsbSetCompensationDac(slot, pin, AWGHSB_COMPDAC_N, -compVolt);
            }
        }
        else if(connection == AWGHSB_CONN_DUT_SE_N_A || connection == AWGHSB_CONN_DUT_SE_N_B
                || connection ==  AWGHSB_CONN_ABUS_SE_N ||connection ==  AWGHSB_CONN_CAL_SE_N)
        {
            /*
            //connect the 50 Ohm relay on the positive side
            ReadRegister ( slot, AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin), &regVal);
            regVal = (regVal&(~AWGHSB_COMP_RLY_50_OHM_NEG)) | AWGHSB_COMP_RLY_50_OHM_POS;
            WriteRegister(slot, AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin), regVal); 
            */
            if (CCV_PASSED == board->GetCalibrated())
            {
                cal = board->GetCalibration();
                cal->GetCompDacCodesForDc(pin, attenOut, connection, &pCompDacCode, &nCompDacCode, static_cast<float>(2.0 * forceVolt));
                AwgHsbSetCompensationDacBits (slot, pin, AWGHSB_COMPDAC_P, pCompDacCode);
                AwgHsbSetCompensationDacBits (slot, pin, AWGHSB_COMPDAC_N, nCompDacCode);
            }
            else
            {
                float compVolt = static_cast<float>(-2.0 * (forceVolt/pow(10.0,atten/20.0)));
                //program the DAC
                AwgHsbSetCompensationDac(slot, pin, AWGHSB_COMPDAC_P, -compVolt);
                AwgHsbSetCompensationDac(slot, pin, AWGHSB_COMPDAC_N, compVolt);
            }
        }
        else if(connection ==  AWGHSB_CONN_DUT_DIFF_A ||connection ==  AWGHSB_CONN_DUT_DIFF_B
                || connection == AWGHSB_CONN_ABUS_DIFF || connection == AWGHSB_CONN_CAL_DIFF)
        {
            
            AwgHsbReadCpldRegister ( slot, AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin), &regVal);
            regVal &= ~(AWGHSB_COMP_RLY_50_OHM_POS | AWGHSB_COMP_RLY_50_OHM_NEG); //Disconnect the 50ohm on both sides
            AwgHsbWriteCpldRegister(slot, AWGHSB_COMP_SEL_RLY + CPLD_ADR_OFFSET(pin), regVal); 
            if (CCV_PASSED == board->GetCalibrated())
            {
                cal = board->GetCalibration();
                cal->GetCompDacCodesForDc(pin, attenOut, connection, &pCompDacCode, &nCompDacCode, static_cast<float>(2.0 * forceVolt));
                AwgHsbSetCompensationDacBits (slot, pin, AWGHSB_COMPDAC_P, pCompDacCode);
                AwgHsbSetCompensationDacBits (slot, pin, AWGHSB_COMPDAC_N, nCompDacCode);
            }
            else
            {
                float compVolt = static_cast<float>(-forceVolt/pow(10.0,atten/20.0));
                //program the DAC
                AwgHsbSetCompensationDac(slot, pin, AWGHSB_COMPDAC_P, compVolt);
                AwgHsbSetCompensationDac(slot, pin, AWGHSB_COMPDAC_N, -compVolt);
            }
        }
        else 
        {
            AwgHsbDriverError("AwgHsbSetCompDcOutput","Invalid Connection for Sourcing DC!!!");
            return STISTATUS_ERROR;
        }                     
        shadow->SetGdtRelay(pin, AWGHSB_OUTPUT_RELAY, AWGHSB_RELAY_CLOSE);
    }
    else
        status = STISTATUS_ERROR;

    shadow->SetStaticDc(pin, forceVolt);
    return status;

}

STISTATUS AwgHsbDisconnect (UINT slot, UINT pin)
{
    STISTATUS	status = STISTATUS_OK;
   	status = AwgHsbConnect(slot,pin,AWGHSB_CONN_NONE,AWGHSB_RANGE_NO_CHANGE,AWGHSB_FILTER_NO_CHANGE, FALSE,FALSE,FALSE,FALSE);
    return status;
}

// pin = dual indicates the dual start
static STISTATUS AwgHsbSetTriggerOldFw (UINT slot, UINT pin, BOOL triggered, BOOL singlestep)
{
    STISTATUS           status = STISTATUS_ERROR;
    STEPREG             regValue;
    UINT                chan;
    StiAwgHsbShadow     *shadow;
    //StiAwgHsbBoard      *board;

    if (!ValidAwgHsbSlot (slot) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbSetTriggerOldFw",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbSetTriggerOldFw");
        return status;

    }

    //board = AwgHsbGetTestHeadBoard(slot);
    shadow = AwgHsbGetShadow(slot);
    if(pin == AWGHSB_CHAN_DUAL)
        chan = AWGHSB_CHAN_1;
    else
        chan = pin;
 
    for( ; chan <= pin && chan <= AWGHSB_CHAN_2; chan++)
    {
        if(singlestep)
        {
            WriteRegister(slot, AWGHSB_DSP_TRIG_MUX + DSP_ADR_OFFSET(chan), 0x0002);
            shadow->SetTrigger(chan, AWGHSB_TRIG_MUX, AWGHSB_TRIGGER_SYNC);
        }
        else if((shadow->GetClockMode(chan) == TRUE) && (shadow->GetSampleRate(chan) < AWGHSB_MIN_CLOCK_FREQUENCY) && (shadow->GetDivVal(chan) > 2))
        {
            WriteRegister(slot, AWGHSB_DSP_TRIG_MUX + DSP_ADR_OFFSET(chan), 0x0001);
            shadow->SetTrigger(chan, AWGHSB_TRIG_MUX, AWGHSB_TRIGGER_DIV);
        }
        else
        {
            WriteRegister(slot,AWGHSB_DSP_TRIG_MUX + DSP_ADR_OFFSET(chan), 0x0);
            shadow->SetTrigger(chan, AWGHSB_TRIG_MUX, AWGHSB_TRIGGER_CPU);
        }

       if(triggered)
        {
            WriteRegister(slot, AWGHSB_DSP_START_MUX + DSP_ADR_OFFSET(chan), 0x0002);
            shadow->SetTrigger(chan, AWGHSB_START_MUX, AWGHSB_TRIGGER_SYNC);
        }
        else
        {
            regValue = 0x0000;
            if (pin == AWGHSB_CHAN_DUAL && chan == AWGHSB_CHAN_2)
                regValue = 0x0001;
            WriteRegister(slot, AWGHSB_DSP_START_MUX + DSP_ADR_OFFSET(chan), regValue);
            shadow->SetTrigger(chan, AWGHSB_START_MUX, AWGHSB_TRIGGER_CPU);
        }
        WriteRegister(slot, AWGHSB_MEM_ARM + MEM_ADR_OFFSET(chan), 0); //Write any data to this register to arm
        WaitWithSlotWrite(10, slot);
    }

    return STISTATUS_OK;    
}

// pin = dual indicates the dual start
static STISTATUS AwgHsbSetTriggerNewFw (UINT slot, UINT pin, BOOL triggered, BOOL singlestep, BOOL syncArmed)
{
    STISTATUS           status = STISTATUS_ERROR;
    //StiAwgHsbBoard     *board;
    StiAwgHsbShadow    *shadow;
    UINT                chan;
    USHORT              armStopVal = 0;
    
    if (!ValidAwgHsbSlot (slot) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbSetTriggerNewFw",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbSetTriggerNewFw");
        return status;
    }
    if(pin == AWGHSB_CHAN_DUAL)
        chan = AWGHSB_CHAN_1;
    else
        chan = pin;

    shadow = AwgHsbGetShadow(slot);
    //board = AwgHsbGetTestHeadBoard(slot);
    for( ; chan <= pin && chan <= AWGHSB_CHAN_2; chan++)
    {
        USHORT regVal = 0;
        if(singlestep)
        {
            SetBits(slot, AWGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(chan), 0x80); //single step mode
            regVal = 0x200; //enable sync trig
            SYNCBUS_LINE syncLine = shadow->GetSyncCon(chan,AWGHSB_SYNC_SINGLESTEP);
            regVal |= syncLine;
            shadow->SetTrigger(chan, AWGHSB_TRIG_MUX, AWGHSB_TRIGGER_SYNC);
        }
        else
        {
            ClearBits(slot, AWGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(chan), 0x80);//normal mode
            if((shadow->GetClockMode(chan) == TRUE) && (shadow->GetSampleRate(chan) < AWGHSB_MIN_CLOCK_FREQUENCY)) //divider mode
                shadow->SetTrigger(chan, AWGHSB_TRIG_MUX, AWGHSB_TRIGGER_DIV);
            else //normal mode
                shadow->SetTrigger(chan, AWGHSB_TRIG_MUX, AWGHSB_TRIGGER_CPU);
        }
        if(triggered)
        {
            if (pin == AWGHSB_CHAN_DUAL && chan == AWGHSB_CHAN_1)
                regVal |= 0x100;
            else
                regVal |= 0x200; //enable sync trig
            shadow->SetTrigger(chan, AWGHSB_START_MUX, AWGHSB_TRIGGER_SYNC);
            if(singlestep)
                armStopVal = 0x8;
            else
            {
                SYNCBUS_LINE syncLine = shadow->GetSyncCon(chan,AWGHSB_SYNC_START);
                regVal |= syncLine;
            }
        }
        else
        {
            if (pin == AWGHSB_CHAN_DUAL && chan == AWGHSB_CHAN_1)
                regVal |= 0x100;
            shadow->SetTrigger(chan, AWGHSB_START_MUX, AWGHSB_TRIGGER_CPU);
        }
        if(syncArmed)
            armStopVal = 0x8; //enable sync arm
        AWGHSB_TRIGGER trigger = shadow->GetTrigger(chan, AWGHSB_STOP_MUX);
        if(trigger == AWGHSB_TRIGGER_SYNC)
            armStopVal |= 0x4;
        SetBits(slot, AWGHSB_SEQDMA_SYN_ARM_STOP_ENA + SEQDMA_ADR_OFFSET(chan), armStopVal);
        WriteRegister(slot, AWGHSB_DSPDAT_SYN_TRIG_ENA + DSPDAT_ADR_OFFSET(chan), regVal);
        
        if(!syncArmed)
            WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(chan), 0x2);

    }

    return STISTATUS_OK;
}

STISTATUS AwgHsbSetTrigger(UINT slot, UINT pin, BOOL triggered, BOOL singlestep, BOOL syncArmed)
{
    STISTATUS status = STISTATUS_ERROR;
    if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
        status = AwgHsbSetTriggerNewFw (slot, pin, triggered, singlestep, syncArmed);
    else
        status = AwgHsbSetTriggerOldFw (slot, pin, triggered, singlestep);

    return status;
}

STISTATUS AwgHsbSetupSource (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT loopCount, UINT markerAddress, BOOL singleShot,BOOL markerEnabled)
{
    if (!ValidSlot(slot,"AwgHsbSetupSource") ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbSetupSource",STR_IDX_PIN) ||
        !ValidAddressParameters(startAddress,numPoints,"AwgHsbSetupSource"))
    {
        FuncErrorMessage ("AwgHsbSetupSource");
        return STISTATUS_ERROR;
    }

    STISTATUS status = STISTATUS_OK;
    if (pin == AWGHSB_CHAN_DUAL) {
        status = AwgHsbSetupSource (slot, AWGHSB_CHAN_1, startAddress, numPoints, loopCount, markerAddress, singleShot,markerEnabled);

        if (status == STISTATUS_OK)
            status = AwgHsbSetupSource (slot,AWGHSB_CHAN_2 , startAddress, numPoints, loopCount, markerAddress, singleShot,markerEnabled);
        return status;
    }

    StiAwgHsbBoard	*board  = AwgHsbGetTestHeadBoard(slot);
    StiAwgHsbShadow	*shadow = board->GetShadowPtr();
    double curSampleFreq = shadow->GetSampleRate(pin);
    UINT          divVal = shadow->GetDivVal(pin);

    if(shadow->GetClockMode(pin) == FALSE) {
        if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot)) {
            double effectiveSampleFreq = (divVal) ? (curSampleFreq * divVal) : curSampleFreq;
	  
            if(!(effectiveSampleFreq >= AWGHSB_MIN_CLOCK_FREQUENCY && effectiveSampleFreq <= AWGHSB_MAX_CLOCK_FREQUENCY)) {
                AwgHsbDriverError("AwgHsbSetupSource", "Frequency %f Not in Range {%f..%f}", curSampleFreq, AWGHSB_MIN_CLOCK_FREQUENCY, AWGHSB_MAX_CLOCK_FREQUENCY);
                return STISTATUS_ERROR;
            }
        }
    }
    else if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot)) {
        if(divVal == 2) {
            //Divider value (k) can't be equal to 2, we use clock divider instead 
            AwgHsbSetDividerVal(slot, AWGHSB_CHAN_DUAL, 1); //default back to 1
            UINT clkDivider = shadow->GetClkDivider();
            UINT vcoDivider = shadow->GetVcoDivider();
            AwgHsbSetClkDividers(slot, vcoDivider, clkDivider * 2);
            //since clock divider is doubled, clock freq is reduced half
            shadow->SetClockFreq (shadow->GetClockFreq()/2);
        }
    }

    AWGHSB_CONN_TYPE curConnect = shadow->GetConnection(pin);
    if((+curConnect != AWGHSB_CONN_NONE) || (+curConnect != AWGHSB_RANGE_NO_CHANGE)) {
        float dacOffsetVal = shadow->GetOffsetDac(pin);
        double range       = shadow->GetRange(pin);
        if(curConnect == AWGHSB_CONN_DUT_DIFF_A || curConnect == AWGHSB_CONN_DUT_DIFF_B ||
           curConnect == AWGHSB_CONN_ABUS_DIFF || curConnect == AWGHSB_CONN_CAL_DIFF) {
            if ((fabs(dacOffsetVal) + range) > (2 * AWGHSB_RANGE_MAX)) {
                AwgHsbDriverError("AwgHsbSetupSource","Sum of offset and range in balanced mode CANNOT be greater than %f", 2 * AWGHSB_RANGE_MAX);
                return STISTATUS_ERROR;
            }
        }
        else {
            if((fabs(dacOffsetVal) + range) >  AWGHSB_RANGE_MAX) {
                AwgHsbDriverError("AwgHsbSetupSource","Sum of offset and range CANNOT be greater than %f", AWGHSB_RANGE_MAX);
                return STISTATUS_ERROR;
            }
        }
    }

    STEPREG regVal;
    if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot)) {
        // set-up data address
        // writing the first 16 bits
        regVal = (STEPREG)(startAddress & 0xffff); 
        WriteRegister (slot, AWGHSB_MEM_ADDR_L + MEM_ADR_OFFSET(pin), regVal);
        
        // writing the next 16 bits
        regVal = (STEPREG)(startAddress >> 16) & 0xffff;
        WriteRegister (slot, AWGHSB_MEM_ADDR_H + MEM_ADR_OFFSET(pin), regVal);
        
        // writing the loop construct
        WriteRegister (slot, AWGHSB_MEM_LOOP + MEM_ADR_OFFSET(pin), loopCount);
        shadow->SetLoopCount(pin,loopCount);
        
        // writing length
        regVal = (STEPREG)(numPoints & 0xffff); 
        WriteRegister (slot, AWGHSB_MEM_LEN_L + MEM_ADR_OFFSET(pin), regVal);
        regVal = (STEPREG)((numPoints >> 16) & 0xffff); 
        WriteRegister (slot, AWGHSB_MEM_LEN_H + MEM_ADR_OFFSET(pin), regVal);
        
        // writing data flow direction
        WriteRegister(slot, AWGHSB_MEM_FLOW + MEM_ADR_OFFSET(pin), DSP_MEM);
    }
    else {
        //reset SEQDMA and MEMDMA
        WriteRegister(slot, AWGHSB_MEMDMA_RST + MEMDMA_ADR_OFFSET(pin), 0x0);
        WriteRegister(slot, AWGHSB_SEQDMA_RST + SEQDMA_ADR_OFFSET(pin), 0x0);
        if(shadow->GetDUCFlag(pin))
            SetBits(slot, AWGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(pin), 0x2);
        else
            ClearBits(slot, AWGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(pin), 0x2);

        //program the lowest 2 bits of address
        regVal = (USHORT)(startAddress & 0x3);
        WriteRegister(slot, AWGHSB_AWGDMA_ADDR_L + SEQDMA_ADR_OFFSET(pin), regVal);
        //program the next 4 bits of address
        regVal = (USHORT)((startAddress << 10) & 0xF000);
        WriteRegister(slot, AWGHSB_SEQDMA_LOOP_CNT + SEQDMA_ADR_OFFSET(pin), regVal);
        //program the next 16bits of address
        regVal = (USHORT)((startAddress >> 6) & 0xFFFF);
        WriteRegister(slot, AWGHSB_SEQDMA_ADDR_L + SEQDMA_ADR_OFFSET(pin), regVal);
        //program upper 2 bit of wave address, bits 19-20 of len  and loopcount
        regVal  = (USHORT)((startAddress >> 8) & 0xC000);
        regVal |= (USHORT)(((numPoints-1) >> 6) & 0x3000);
        regVal |= loopCount & 0x3FF;
        WriteRegister(slot, AWGHSB_SEQDMA_ADDR_LEN_STOP_H_RPT  + SEQDMA_ADR_OFFSET(pin), regVal);
        shadow->SetLoopCount(pin,loopCount);
        //program lowest 2bits and highest 4bits of len; lowest 2bits and highest 4 bits of marker address
        regVal = (USHORT)(((numPoints-1) & 0x3) << 8); 
        regVal |= (USHORT)(((numPoints-1) >> 8) & 0xF000);
        regVal |= (USHORT)(markerAddress & 0x3);
        regVal |= (USHORT)((markerAddress >> 16) & 0xF0);
        WriteRegister(slot, AWGHSB_AWGDMA_LEN_H  + SEQDMA_ADR_OFFSET(pin), regVal);
        //program the midle 16 bits of len
        regVal = (USHORT)(((numPoints-1) >> 2) & 0xFFFF);
        WriteRegister(slot, AWGHSB_SEQDMA_LEN_L + SEQDMA_ADR_OFFSET(pin), regVal);
        //program bit 2-17 of marker address
        regVal = (USHORT)((markerAddress >> 2) & 0xFFFF);
        WriteRegister(slot, AWGHSB_SEQDMA_MKR_L + SEQDMA_ADR_OFFSET(pin), regVal);
        //program bit 18-19 of marker address
        regVal = (USHORT)((markerAddress >> 4) & 0xC000);
        if(markerEnabled) {
            regVal |= (1 << 13);
            if(singleShot)
                regVal |= (1 << 12);
        }
        WriteRegister(slot, AWGHSB_SEQDMA_MKR_H_SYNC_MKR_FLAGS + SEQDMA_ADR_OFFSET(pin), regVal);
        //put awghsb in awg mode
        ClearBits(slot, AWGHSB_SEQDMA_MODE + SEQDMA_ADR_OFFSET(pin), 0x8000);
    }
    return status;
}

STISTATUS AwgSetLoopCount(UINT slot, UINT pin, UINT loopCount)
{
    StiAwgHsbBoard       *board;
    board = AwgHsbGetTestHeadBoard(slot);
    AWGHSB_WAVEFORM_TYPE  thisWaveform;
    auto shadow = AwgHsbGetShadow(slot);

    UINT                  chan;
    if(pin == AWGHSB_CHAN_DUAL)
        chan = AWGHSB_CHAN_1;
    else
        chan = pin;

    for( ; chan <= pin && chan <= AWGHSB_CHAN_2; chan++) {
        shadow->SetSeqStartModeFlag(chan,FALSE);

        if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot)) {
            AWGHSB_TRIGGER trigger = shadow->GetTrigger(chan, AWGHSB_STOP_MUX);
            AwgHsbStop(slot,chan,FALSE,FALSE);//stop immediately
            if(trigger == AWGHSB_TRIGGER_SYNC)
                AwgHsbStop(slot,chan,TRUE,FALSE);
        }
        else {
            if(!shadow->GetSeqStartModeFlag(chan))
                WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(chan), 0x0008); //stop the instrument 
            else
                shadow->SetSeqStartModeFlag(chan,FALSE);
        }
    

   
        auto idx = shadow->GetSelectedWaveform(chan);
        board->GetWaveform(pin, idx, thisWaveform);

        const auto numPoints = shadow->GetSelectedNumPoints(chan);
        const auto startAddress  = thisWaveform.exAddress;

        STEPREG regVal;
        WriteRegister(slot, AWGHSB_MEMDMA_RST + MEMDMA_ADR_OFFSET(pin), 0x0);
        WriteRegister(slot, AWGHSB_SEQDMA_RST + SEQDMA_ADR_OFFSET(pin), 0x0);

        //program upper 2 bit of wave address, bits 19-20 of len  and loopcount
        regVal  = (USHORT)((startAddress >> 8) & 0xC000);
        regVal |= (USHORT)(((numPoints-1) >> 6) & 0x3000);
        regVal |= loopCount & 0x3FF;

        WriteRegister(slot, AWGHSB_SEQDMA_ADDR_LEN_STOP_H_RPT  + SEQDMA_ADR_OFFSET(pin), regVal);
        shadow->SetLoopCount(pin,loopCount);

        //put awghsb in awg mode
        ClearBits(slot, AWGHSB_SEQDMA_MODE + SEQDMA_ADR_OFFSET(pin), 0x8000);
    }

    return STISTATUS_OK;
}

STISTATUS AwgHsbSetStartOffset(UINT slot, UINT pin, UINT offset)
{
    USHORT     regVal;
    STISTATUS  status = STISTATUS_OK;

    if (ValidAwgHsbSlot(slot))
    {
        if (pin == AWGHSB_CHAN_DUAL)
        {
            status = AwgHsbSetStartOffset(slot,AWGHSB_CHAN_1,offset);
            if (status == STISTATUS_OK)
                status = AwgHsbSetStartOffset(slot,AWGHSB_CHAN_2,offset);
            return status;
        } 
        //program the lower 16 bits of offset
        regVal = offset & 0xFFFF;
        WriteRegister(slot, AWGHSB_SEQDMA_INIT_ADDR_L + SEQDMA_ADR_OFFSET(pin), regVal);
        //program the upper 2 bits of offset
        regVal = (offset >> 16) & 0x3;
        ClearAndSetBits(slot, AWGHSB_SEQDMA_INIT_ADDR_H_JUMP_DMA + SEQDMA_ADR_OFFSET(pin), 0x3000, regVal);
    }
    else
    {
        FuncErrorMessage ("AwgHsbSetStartOffset");
        status = STISTATUS_ERROR;
    }

    return status;
}


STISTATUS AwgHsbPrepareSequence (UINT slot, UINT pin, const char *sequence, ULONG offset, BOOL triggered, BOOL dual)
{
    STISTATUS  	           status = STISTATUS_OK;
    AWGHSB_SEQUENCE_TYPE   thisSequence;
    StiAwgHsbBoard	  *board;
    StiAwgHsbShadow       *shadow;
    UINT                   chan;
    //double                 curSampleFreq;
    STEPREG                regVal;
    AWGHSB_CONN_TYPE       curConnect;
    float                  dacOffsetVal;
    double                 range;
    //USHORT                 divVal = 1;

    if (!ValidSlot(slot,"AwgHsbPrepareSequence",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbPrepareSequence",STR_IDX_PIN)||
        !AwgHsbValueInRange((UINT)strlen(sequence),NAMELEN_MIN,NAMELEN_MAX,"AwgHsbPrepareSequence",STR_IDX_NAME))
    {
        FuncErrorMessage ("AwgHsbPrepareSequence");
        return STISTATUS_ERROR;
    }

    if(dual && pin != AWGHSB_CHAN_DUAL)
    {
       status = AwgHsbDriverError("AwgHsbPrepareSequence","Invalid Channels Used for \"dual\" Option");
       return status; 
    }
    shadow = board->GetShadowPtr();
    if(shadow->GetSeqStartModeFlag(AWGHSB_CHAN_2))
        //stop channel 2, in dual mode chan1 is slaved to chan2
        WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(AWGHSB_CHAN_2), 0x0008);
        
    if(pin == AWGHSB_CHAN_DUAL)
        chan = AWGHSB_CHAN_1;
    else
        chan = pin;

    for( ; chan <= pin && chan <= AWGHSB_CHAN_2; chan++)
    {  
        if(triggered)
        {
            AWGHSB_TRIGGER trigger = shadow->GetTrigger(chan, AWGHSB_STOP_MUX);
            if(trigger == AWGHSB_TRIGGER_SYNC)
            {
                if(shadow->GetSyncCon(chan, AWGHSB_SYNC_START) == shadow->GetSyncCon(chan, AWGHSB_SYNC_STOP))
                {
                    status = AwgHsbDriverError("AwgHsbPrepareSequence","Start and Stop Cannot Use the Same Syncline: %d",shadow->GetSyncCon(chan, AWGHSB_SYNC_START) + 1);
                    return status;
                }
            }
        }
        if(offset%4)
        {
            AwgHsbDriverError("AwgHsbPrepareSequence","Start Offset %d is not Modulo 4", offset);
            return STISTATUS_ERROR;
        }
        if(board->GetSequence(chan, sequence, thisSequence) == FALSE)
        {
            AwgHsbDriverError("AwgHsbPrepareSequence","Sequence \"%s\" not in List; Slot %d, Ch %d",sequence,slot,chan);
            return STISTATUS_ERROR;
        }
        if(thisSequence.isOpen)
        {
            AwgHsbDriverError("AwgHsbPrepareSequence","Sequence \"%s\" : Missing \"end\" Sequence Syntax",sequence);
            return STISTATUS_ERROR;
        }
        if(thisSequence.waveletList.size() == 0)
        {
            AwgHsbDriverError("AwgHsbPrepareSequence","Sequence \"%s\" : Empty",sequence);
            return STISTATUS_ERROR;
        }
        WriteRegister(slot, AWGHSB_SEQDMA_FLAGS + SEQDMA_ADR_OFFSET(chan), 0x200); //clear lockstep mode
        if(!shadow->GetSeqStartModeFlag(chan))
            WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(chan), 0x0008); //stop the instrument
        //curSampleFreq = shadow->GetSampleRate(chan);
        curConnect = shadow->GetConnection(chan);
        if((+curConnect != AWGHSB_CONN_NONE) || (+curConnect != AWGHSB_RANGE_NO_CHANGE))
        {
            dacOffsetVal = shadow->GetOffsetDac(chan);
            range = shadow->GetRange(chan);

            if(curConnect == AWGHSB_CONN_DUT_DIFF_A || curConnect == AWGHSB_CONN_DUT_DIFF_B ||
               curConnect == AWGHSB_CONN_ABUS_DIFF || curConnect == AWGHSB_CONN_CAL_DIFF)
            {
                if((dacOffsetVal + range) > (2 * AWGHSB_RANGE_MAX))
                {
                    AwgHsbDriverError("AwgHsbPrepareSequence","Sum of offset and range in balanced mode CANNOT be greater than %f", 2 * AWGHSB_RANGE_MAX);
                    return STISTATUS_ERROR;
                }
            }
            else
            {
                if((dacOffsetVal + range) >  AWGHSB_RANGE_MAX)
                {
                    AwgHsbDriverError("AwgHsbPrepareSequence","Sum of offset and range CANNOT be greater than %f", AWGHSB_RANGE_MAX);
                    return STISTATUS_ERROR;
                }
            }
            //reset SEQDMA and MEMDMA
            WriteRegister(slot, AWGHSB_MEMDMA_RST + MEMDMA_ADR_OFFSET(chan), 0x0);
            WriteRegister(slot, AWGHSB_SEQDMA_RST + SEQDMA_ADR_OFFSET(chan), 0x0);
            //program the lower 16 bits of offset
            regVal = static_cast<USHORT>((offset/4) & 0xFFFF);
            WriteRegister(slot, AWGHSB_SEQDMA_INIT_ADDR_L + SEQDMA_ADR_OFFSET(chan), regVal);
            //program the upper 2 bits of offset
            regVal = static_cast<USHORT>(((offset/4) >> 16) & 0x3);
            ClearAndSetBits(slot, AWGHSB_SEQDMA_INIT_ADDR_H_JUMP_DMA + SEQDMA_ADR_OFFSET(chan), 0x3000, regVal);

            if(shadow->GetDUCFlag(chan))
            {
                SetBits(slot, AWGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(chan), 0x2);
                if(!dual)
                    WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST + DSPDAT_ADR_OFFSET(chan), 0x0);
            }
            else
                ClearBits(slot, AWGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(chan), 0x2);	
            //put awghsb in swg mode
            regVal = GetShadowedRegister(slot, AWGHSB_SEQDMA_MODE + SEQDMA_ADR_OFFSET(chan));
            regVal |= 0x8000;
            WriteRegister(slot, AWGHSB_SEQDMA_MODE + SEQDMA_ADR_OFFSET(chan), regVal);
            if(board->GetSequence(chan, sequence, thisSequence) == FALSE)
            {
                status = AwgHsbDriverError("AwgHsbPrepareSequence","Sequence \"%s\" not in list; Slot %d, Ch %d",sequence,slot,chan);
                return status;
            }
            AwgHsbWaveformList::iterator i;
            i = thisSequence.waveletList.begin();
            if(offset > (*i).numPoints)
            {
                status = AwgHsbDriverError("AwgHsbPrepareSequence","Offset %d is Greater than the Number of Points of the First Wavelet",offset);
                return status;
            }
            //Clear the sequence jump override flag
            ClearBits(slot, AWGHSB_SEQDMA_OVERRIDE_JUMP + SEQDMA_ADR_OFFSET(chan), 0x1000);
            for( ; i != thisSequence.waveletList.end(); i++)
                AwgHsbSetupDmaOperation(slot, chan, *i);
            
            WriteRegister(slot, AWGHSB_SEQDMA_INIT_ADDR_H_JUMP_DMA + SEQDMA_ADR_OFFSET(chan), thisSequence.address);
            WriteRegister(slot, AWGHSB_MEMDMA_SRC + MEMDMA_ADR_OFFSET(chan), DSP_MEM);
        }
        if(dual)
            WriteRegister(slot, AWGHSB_SEQDMA_FLAGS + SEQDMA_ADR_OFFSET(chan), 0x300);
        else
        {
            if ( STISTATUS_ERROR == AwgHsbSetTrigger(slot, chan, triggered, FALSE, FALSE) ) {
                return status;
            }
            WaitWithSlotWrite(10, slot);
        }
        shadow->SetSeqStartModeFlag(chan,dual);
        shadow->SetGdtRelay(chan, AWGHSB_OUTPUT_RELAY, AWGHSB_RELAY_OPEN);

    }

    return STISTATUS_OK;
}


STISTATUS AwgHsbPrepareWaveform (UINT slot, UINT pin, const char *waveName, ULONG numPoints, ULONG offset, USHORT loopCount, BOOL triggered, BOOL singleStep)
{
    StiAwgHsbBoard       *board;
    StiAwgHsbShadow      *shadow;
    UINT                  chan;
    AWGHSB_WAVEFORM_TYPE  thisWaveform;
    ULONG                 availablePoints;
    ULONG                 pointCount;
    STISTATUS             status = STISTATUS_OK;

    if (!ValidSlot(slot,"AwgHsbPrepareWaveform",&board) ||
	!AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbPrepareWaveform",STR_IDX_PIN) ||
	!AwgHsbValueInRange((UINT)strlen(waveName),NAMELEN_MIN,NAMELEN_MAX,"AwgHsbPrepareWaveform",STR_IDX_NAME) ||
	!AwgHsbValueInRange(numPoints,(ULONG)0,(ULONG)AWGHSB_MEM_SIZE,"AwgHsbPrepareWaveform",STR_IDX_PT_CT))
    {
        FuncErrorMessage ("AwgHsbPrepareWaveform");
	return STISTATUS_ERROR;
    }

    shadow = AwgHsbGetShadow(slot);

    //sequencer only, awg mode, this flag shouldn't be set
    if(shadow->GetSeqStartModeFlag(AWGHSB_CHAN_2)) 
    {
        //stop channel 2, in dual mode chan1 is slaved to chan2
        WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(AWGHSB_CHAN_2), 0x0008);
    }

    board = AwgHsbGetTestHeadBoard(slot);
    
    if(pin == AWGHSB_CHAN_DUAL)
    {
        chan = AWGHSB_CHAN_1;
    }
    else
    {
        chan = pin;
    }
    
    for( ; chan <= pin && chan <= AWGHSB_CHAN_2; chan++)
    {
        shadow->SetSeqStartModeFlag(chan,FALSE);
	if(triggered)
	{
	    AWGHSB_TRIGGER trigger = shadow->GetTrigger(chan, AWGHSB_STOP_MUX);
	    if(trigger == AWGHSB_TRIGGER_SYNC)
	    {
	        if(shadow->GetSyncCon(chan, AWGHSB_SYNC_START) == shadow->GetSyncCon(chan, AWGHSB_SYNC_STOP))
		{
		    status = AwgHsbDriverError("AwgHsbPrepareWaveform",
					       "Start and Stop Cannot Use the Same Syncline: %d",
					       shadow->GetSyncCon(chan, AWGHSB_SYNC_START) + 1);
		    return status;
		}
	    }
	}

	if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
	{
	    AWGHSB_TRIGGER trigger = shadow->GetTrigger(chan, AWGHSB_STOP_MUX);
	    AwgHsbStop(slot,chan,FALSE,FALSE);//stop immediately
	    if(trigger == AWGHSB_TRIGGER_SYNC)
	    {
	        AwgHsbStop(slot,chan,TRUE,FALSE);
	    }
	}
	else
	{
	    if(!shadow->GetSeqStartModeFlag(chan))
	      WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(chan), 0x0008); //stop the instrument 
	    else
	      shadow->SetSeqStartModeFlag(chan,FALSE);
	}
      
	int idx = -1;
	if (board->GetWaveform(chan,waveName,thisWaveform, &idx) == FALSE)
	{
	    status = AwgHsbDriverError("AwgHsbPrepareWaveform",
				       "Waveform \"%s\" not in list; Slot %d, Ch %d",
				       waveName,slot,chan);
	    return status;
	}

	shadow->SetSelectedWaveform(chan, idx);
	if (offset >= thisWaveform.numPoints)
	{
	    AwgHsbDriverError("AwgHsbPrepareWaveform",
			      "Offset %d > waveform size %d, Slot %d Ch %d",
			      offset,thisWaveform.numPoints,slot,chan);
	    offset = 0;
	}

	if (thisWaveform.complex)
	{
	    if(shadow->GetSampleRateModeFlag()!= TRUE)
	    {
	        status = AwgHsbDriverError("AwgHsbPrepareWaveform",
					   "Complex Sample Rate is Required for This Waveform");
		return status;
	    }
	}

	thisWaveform.exAddress += offset;

	availablePoints = thisWaveform.numPoints - offset; 
	pointCount = (numPoints == 0) ? availablePoints : numPoints;
    
	if (pointCount > availablePoints)
	{
	    pointCount = availablePoints;
	    AwgHsbDriverError("AwgHsbPrepareWaveform",
			      "Requested Point Count %d > Points available %d, Slot %d Ch %d",
			      numPoints,availablePoints,slot,chan);
	}
         
	status = AwgHsbSetupSource (slot, 
				    chan, 
				    thisWaveform.exAddress, 
				    pointCount, 
				    loopCount, 
				    thisWaveform.markerAddress * (thisWaveform.swIntpRatio ? thisWaveform.swIntpRatio : 1), 
				    thisWaveform.markerSingleShot, 
                    thisWaveform.markerEnabled);

	if(status == STISTATUS_ERROR)
	{
	    return status;  
	}
       
	//reset DDS
	if(shadow->GetDUCFlag(chan) && pin != AWGHSB_CHAN_DUAL)
	{
	    WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST + DSPDAT_ADR_OFFSET(chan), 0x0);
	}
	shadow->SetGdtRelay(chan, AWGHSB_OUTPUT_RELAY, AWGHSB_RELAY_OPEN);
    }
   
    //reset DDS
    if(pin == AWGHSB_CHAN_DUAL)
    {
        if(shadow->GetDUCFlag(AWGHSB_CHAN_1))
	{
	  WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST, 0x300);
	  WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST, 0x200);
	}
    }
    status = AwgHsbSetTrigger(slot, pin, triggered, singleStep, FALSE);

    if(status == STISTATUS_OK)
    {
        WaitWithSlotWrite(10, slot);
    }

    return status;
}


STISTATUS AwgHsbPrepareWaveform2 (UINT slot, UINT pin, const char *waveName, const char* waveName2, ULONG numPoints, ULONG offset, USHORT loopCount, BOOL triggered, BOOL singleStep)
{
    StiAwgHsbBoard       *board;
    StiAwgHsbShadow      *shadow;
    UINT                  chan;
    AWGHSB_WAVEFORM_TYPE  thisWaveform;
    ULONG                 availablePoints;
    ULONG                 pointCount;
    STISTATUS             status = STISTATUS_OK;

    if (!ValidSlot(slot,"AwgHsbPrepareWaveform",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbPrepareWaveform",STR_IDX_PIN) ||
        !AwgHsbValueInRange((UINT)strlen(waveName),NAMELEN_MIN,NAMELEN_MAX,"AwgHsbPrepareWaveform",STR_IDX_NAME) ||
        !AwgHsbValueInRange(numPoints,(ULONG)0,(ULONG)AWGHSB_MEM_SIZE,"AwgHsbPrepareWaveform",STR_IDX_PT_CT))
    {
        FuncErrorMessage ("AwgHsbPrepareWaveform");
        return STISTATUS_ERROR;
    }

    shadow = AwgHsbGetShadow(slot);

    //sequencer only, awg mode, this flag shouldn't be set
    if(shadow->GetSeqStartModeFlag(AWGHSB_CHAN_2)) 
    {
        //stop channel 2, in dual mode chan1 is slaved to chan2
        WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(AWGHSB_CHAN_2), 0x0008);
    }

    board = AwgHsbGetTestHeadBoard(slot);
    if(pin == AWGHSB_CHAN_DUAL)
        chan = AWGHSB_CHAN_1;
    else
        chan = pin;
    
    for( ; chan <= pin && chan <= AWGHSB_CHAN_2; chan++) {
        shadow->SetSeqStartModeFlag(chan,FALSE);
        if(triggered) {
            AWGHSB_TRIGGER trigger = shadow->GetTrigger(chan, AWGHSB_STOP_MUX);
            if(trigger == AWGHSB_TRIGGER_SYNC) {
                if(shadow->GetSyncCon(chan, AWGHSB_SYNC_START) == shadow->GetSyncCon(chan, AWGHSB_SYNC_STOP)) {
                    status = AwgHsbDriverError("AwgHsbPrepareWaveform",
                                               "Start and Stop Cannot Use the Same Syncline: %d",
                                               shadow->GetSyncCon(chan, AWGHSB_SYNC_START) + 1);
                    return status;
                }
            }
        }

        if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot)) {
            AWGHSB_TRIGGER trigger = shadow->GetTrigger(chan, AWGHSB_STOP_MUX);
            AwgHsbStop(slot,chan,FALSE,FALSE);//stop immediately
            if(trigger == AWGHSB_TRIGGER_SYNC)
                AwgHsbStop(slot,chan,TRUE,FALSE);
        }
        else {
            if(!shadow->GetSeqStartModeFlag(chan))
                WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(chan), 0x0008); //stop the instrument 
            else
                shadow->SetSeqStartModeFlag(chan,FALSE);
        }
      
        int idx = -1;
        if ( AWGHSB_CHAN_1 == chan ) {
            if (board->GetWaveform(chan,waveName,thisWaveform, &idx) == FALSE) {
                status = AwgHsbDriverError("AwgHsbPrepareWaveform",
                                           "Waveform \"%s\" not in list; Slot %d, Ch %d",
                                           waveName,slot,chan);
                return status;
            }
        }
        else if ( AWGHSB_CHAN_2 == chan ) {
            if (board->GetWaveform(chan,waveName2,thisWaveform, &idx) == FALSE) {
                status = AwgHsbDriverError("AwgHsbPrepareWaveform",
                                           "Waveform2 \"%s\" not in list; Slot %d, Ch %d",
                                           waveName,slot,chan);
                return status;
            }
        }

        shadow->SetSelectedWaveform(chan, idx);
        
        if (offset >= thisWaveform.numPoints) {
            AwgHsbDriverError("AwgHsbPrepareWaveform",
                              "Offset %d > waveform size %d, Slot %d Ch %d",
                              offset,thisWaveform.numPoints,slot,chan);
            offset = 0;
        }

        if (thisWaveform.complex) {
            if(shadow->GetSampleRateModeFlag()!= TRUE) {
                status = AwgHsbDriverError("AwgHsbPrepareWaveform",
                                           "Complex Sample Rate is Required for This Waveform");
                return status;
            }
        }

        thisWaveform.exAddress += offset;
        availablePoints = thisWaveform.numPoints - offset; 
        pointCount = (numPoints == 0) ? availablePoints : numPoints;
        shadow->SetSelectedNumPoints(chan, pointCount);
    
        if (pointCount > availablePoints) {
            pointCount = availablePoints;
            AwgHsbDriverError("AwgHsbPrepareWaveform",
                              "Requested Point Count %d > Points available %d, Slot %d Ch %d",
                              numPoints,availablePoints,slot,chan);
        }
         
        status = AwgHsbSetupSource (slot, 
                                    chan, 
                                    thisWaveform.exAddress, 
                                    pointCount, 
                                    loopCount, 
                                    thisWaveform.markerAddress * (thisWaveform.swIntpRatio ? thisWaveform.swIntpRatio : 1), 
                                    thisWaveform.markerSingleShot, 
                                    thisWaveform.markerEnabled);

        if(status == STISTATUS_ERROR) 
            return status;  

        //reset DDS
        if(shadow->GetDUCFlag(chan) && pin != AWGHSB_CHAN_DUAL)
            WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST + DSPDAT_ADR_OFFSET(chan), 0x0);

        shadow->SetGdtRelay(chan, AWGHSB_OUTPUT_RELAY, AWGHSB_RELAY_OPEN);
    }
   
    //reset DDS
    if(pin == AWGHSB_CHAN_DUAL) {
        if(shadow->GetDUCFlag(AWGHSB_CHAN_1)) {
            WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST, 0x300);
            WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST, 0x200);
        }
    }
    status = AwgHsbSetTrigger(slot, pin, triggered, singleStep, FALSE);

    if(status == STISTATUS_OK)
        WaitWithSlotWrite(10, slot);

    return status;
}

STISTATUS AwgHsbStartByName (UINT slot, UINT pin, const char *waveName, ULONG numPoints, ULONG offset, USHORT loopCount, BOOL triggered, BOOL singleStep)
{
    STISTATUS		  status = STISTATUS_OK;
    //    StiAwgHsbBoard	 *board;
    //    AWGHSB_WAVEFORM_TYPE  thisWaveform;
    //    ULONG                 pointCount;
    //ULONG                 availablePoints;
    //    StiAwgHsbShadow      *shadow;
    //    UINT                  chan;


    status = AwgHsbPrepareWaveform(slot, pin, waveName, numPoints, offset, loopCount, triggered, singleStep);

#if 0
    if (!ValidSlot(slot,"AwgHsbStartByName",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbStartByName",STR_IDX_PIN) ||
        !AwgHsbValueInRange(strlen(waveName),NAMELEN_MIN,NAMELEN_MAX,"AwgHsbStartByName",STR_IDX_NAME) ||
        !AwgHsbValueInRange(numPoints,(ULONG)0,(ULONG)AWGHSB_MEM_SIZE,"AwgHsbStartByName",STR_IDX_PT_CT))
    {
        FuncErrorMessage ("AwgHsbStartByName");
        return STISTATUS_ERROR;
    }

    shadow = AwgHsbGetShadow(slot);
    if(shadow->GetSeqStartModeFlag(AWGHSB_CHAN_2)) //sequencer only, awg mode, this flag shouldn't be set
        //stop channel 2, in dual mode chan1 is slaved to chan2
        WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(AWGHSB_CHAN_2), 0x0008);
    board = AwgHsbGetTestHeadBoard(slot);
    
    if(pin == AWGHSB_CHAN_DUAL)
        chan = AWGHSB_CHAN_1;
    else
        chan = pin;

    for(chan; chan <= pin && chan <= AWGHSB_CHAN_2; chan++)
    {
        shadow->SetSeqStartModeFlag(chan,FALSE);
        if(triggered)
        {
            AWGHSB_TRIGGER trigger = shadow->GetTrigger(chan, AWGHSB_STOP_MUX);
            if(trigger == AWGHSB_TRIGGER_SYNC)
            {
                if(shadow->GetSyncCon(chan, AWGHSB_SYNC_START) == shadow->GetSyncCon(chan, AWGHSB_SYNC_STOP))
                {
                    status = AwgHsbDriverError("AwgHsbStartByName","Start and Stop Cannot Use the Same Syncline: %d",shadow->GetSyncCon(chan, AWGHSB_SYNC_START) + 1);
                    return status;
                }
            }
        }
		if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
        {
            AWGHSB_TRIGGER trigger = shadow->GetTrigger(chan, AWGHSB_STOP_MUX);
            AwgHsbStop(slot,chan,FALSE,FALSE);//stop immediately
            if(trigger == AWGHSB_TRIGGER_SYNC)
                AwgHsbStop(slot,chan,TRUE,FALSE);
        }
        else
        {
			if(!shadow->GetSeqStartModeFlag(chan))
				WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(chan), 0x0008); //stop the instrument 
			else
				shadow->SetSeqStartModeFlag(chan,FALSE);
		}

        int idx = -1;
        if (board->GetWaveform(chan,waveName,thisWaveform, &idx) == FALSE)
        {
            status = AwgHsbDriverError("AwgHsbStartByName","Waveform \"%s\" not in list; Slot %d, Ch %d",waveName,slot,chan);
            return status;
        }
        shadow->SetSelectedWaveform(chan, idx);
        if (offset >= thisWaveform.numPoints)
        {
            AwgHsbDriverError("AwgHsbStartByName","Offset %d > waveform size %d, Slot %d Ch %d",offset,thisWaveform.numPoints,slot,chan);
            offset = 0;
        }
        if (thisWaveform.complex)
        {
            if(shadow->GetSampleRateModeFlag()!= TRUE)
            {
                status = AwgHsbDriverError("AwgHsbStartByName","Complex Sample Rate is Required for This Waveform");
                return status;
            }
        }
        thisWaveform.exAddress += offset;
        availablePoints = thisWaveform.numPoints - offset; 
        if (numPoints == 0)
            pointCount = availablePoints;
        else
            pointCount = numPoints;

        if (pointCount > availablePoints)
        {
            pointCount = availablePoints;
            AwgHsbDriverError("AwgHsbStartByName","Requested Point Count %d > Points available %d, Slot %d Ch %d",numPoints,availablePoints,slot,chan);
        }
         
        status = AwgHsbSetupSource (slot, chan, thisWaveform.exAddress, pointCount, loopCount, thisWaveform.markerAddress, thisWaveform.markerSingleShot, thisWaveform.markerEnabled);
        
        if(status ==STISTATUS_ERROR)
            return status;  
        //reset DDS
        if(shadow->GetDUCFlag(chan) && pin != AWGHSB_CHAN_DUAL)
            WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST + DSPDAT_ADR_OFFSET(chan), 0x0);
        shadow->SetGdtRelay(chan, AWGHSB_OUTPUT_RELAY, AWGHSB_RELAY_OPEN);
    }
    //reset DDS
    if(pin == AWGHSB_CHAN_DUAL)
    {
        if(shadow->GetDUCFlag(AWGHSB_CHAN_1))
        {
            WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST, 0x300);
            WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST, 0x200);
        }
    }
    status = AwgHsbSetTrigger(slot, pin, triggered, singlestep, FALSE);

#endif 

    if(status == STISTATUS_OK)
    {
      AwgHsbStartWaveform(slot, pin, triggered, singleStep);
    }
    
    return status;
}

STISTATUS AwgHsbStartWaveform (UINT slot, UINT pin, BOOL triggered, BOOL singleStep)
{
    if ( !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbPrepareWaveform",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbStartWaveform");
        return STISTATUS_ERROR;
    }

    WaitWithSlotWrite(10, slot);

    if(!triggered)
    {
        if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
        {
            if (pin == AWGHSB_CHAN_DUAL) pin = AWGHSB_CHAN_1;
            WriteRegister(slot,AWGHSB_DSP_START + DSP_ADR_OFFSET(pin), 0);
        }
        else if(!singleStep)
	{
	    if (pin == AWGHSB_CHAN_DUAL) pin = AWGHSB_CHAN_2;
            WriteRegister(slot,AWGHSB_DSPDAT_CPU_TRIG + DSPDAT_ADR_OFFSET(pin), 0);
        }
    }
    else
        AwgHsbSetTrigger(slot, pin, triggered, singleStep, FALSE);

    return STISTATUS_OK;
}


STISTATUS AwgHsbStartSequence(UINT slot, UINT pin, BOOL dual, BOOL triggered)
{
    STISTATUS		 status = STISTATUS_OK;
    StiAwgHsbShadow      *shadow;
    shadow = AwgHsbGetShadow(slot);

    if (!shadow) 
    {
        return STISTATUS_ERROR;
    }

		// handles dual channel (but not in sync)
		if (pin == AWGHSB_CHAN_DUAL)
			if ((status = AwgHsbStartSequence(slot, AWGHSB_CHAN_1, false, triggered)) == STISTATUS_OK)
				return AwgHsbStartSequence(slot, AWGHSB_CHAN_2, false, triggered);

    if(dual)
    {
        if(shadow->GetDUCFlag(AWGHSB_CHAN_1))
        {
            WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST, 0x300);
            WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST, 0x200);
        }
        //if dual, slave stop chan1 to chan2
        SetBits(slot, AWGHSB_SEQDMA_SYN_ARM_STOP_ENA + SEQDMA_ADR_OFFSET(AWGHSB_CHAN_1), 0x1);
        status = AwgHsbSetTrigger(slot, AWGHSB_CHAN_DUAL, triggered, FALSE, FALSE);
        if(status == STISTATUS_OK)
        {
            WaitWithSlotWrite(10, slot);
            if(!triggered)
                WriteRegister(slot,AWGHSB_DSPDAT_CPU_TRIG + DSPDAT_ADR_OFFSET(AWGHSB_CHAN_2), 0);
        }
    }
    else
		{
				// this is already done in prepare
        //unslave stop event of channel1 from channel2
				//ClearBits(slot, AWGHSB_SEQDMA_SYN_ARM_STOP_ENA + SEQDMA_ADR_OFFSET(AWGHSB_CHAN_1), 0x1);
				if(!triggered)
				    WriteRegister(slot,AWGHSB_DSPDAT_CPU_TRIG + DSPDAT_ADR_OFFSET(pin), 0);
		}
    
    return status;
}


STISTATUS AwgHsbStartByAddress (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT loopCount, BOOL triggered, BOOL singlestep, UINT markerAddress,BOOL singleShot,BOOL markerEnabled)
{
    STISTATUS		 status = STISTATUS_OK;
    //StiAwgHsbBoard      *board;
    UINT                 chan;
    StiAwgHsbShadow	*shadow;

    if (!ValidSlot(slot,"AwgHsbStartByAddress") ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbStartByAddress",STR_IDX_PIN) ||
        !ValidAddressParameters(startAddress,numPoints,"AwgHsbStartByAddress"))
    {
        FuncErrorMessage ("AwgHsbStartByAddress");
        return STISTATUS_ERROR;
    }
    shadow = AwgHsbGetShadow(slot);
    if(shadow->GetSeqStartModeFlag(AWGHSB_CHAN_2)) //sequencer only, awg mode, this flag shouldn't be set
        //stop channel 2, in dual mode chan1 is slaved to chan2
        WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(AWGHSB_CHAN_2), 0x0008);

    if(pin == AWGHSB_CHAN_DUAL)
        chan = AWGHSB_CHAN_1;
    else
        chan = pin;

    //board = AwgHsbGetTestHeadBoard(slot);   
    for( ; chan <= pin && chan <= AWGHSB_CHAN_2; chan++)
    {
        if(triggered)
        {
            AWGHSB_TRIGGER trigger = shadow->GetTrigger(chan, AWGHSB_STOP_MUX);
            if(trigger == AWGHSB_TRIGGER_SYNC)
            {
                if(shadow->GetSyncCon(chan, AWGHSB_SYNC_START) == shadow->GetSyncCon(chan, AWGHSB_SYNC_STOP))
                {
                    status = AwgHsbDriverError("AwgHsbStartByAddress","Start and Stop Cannot Use the Same Syncline: %d",shadow->GetSyncCon(chan, AWGHSB_SYNC_START) + 1);
                    return status;
                }
            }
        }
		if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
        {
            AWGHSB_TRIGGER trigger = shadow->GetTrigger(chan, AWGHSB_STOP_MUX);
            AwgHsbStop(slot,chan,FALSE,FALSE);//stop immediately
            if(trigger == AWGHSB_TRIGGER_SYNC)
                AwgHsbStop(slot,chan,TRUE,FALSE);
        }
        else
        {
			if(!shadow->GetSeqStartModeFlag(chan))
				WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(chan), 0x0008); //stop the instrument 
			else
				shadow->SetSeqStartModeFlag(chan,FALSE);
		}
        status = AwgHsbSetupSource (slot, chan, startAddress, numPoints, loopCount,markerAddress,singleShot,markerEnabled);

        if(status ==STISTATUS_ERROR)
            return status;  
        //reset DDS
        if(shadow->GetDUCFlag(chan) && pin != AWGHSB_CHAN_DUAL)
            WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST + DSPDAT_ADR_OFFSET(chan), 0x0);

    }
    //reset DDS
    if(pin == AWGHSB_CHAN_DUAL)
    {
        if(shadow->GetDUCFlag(AWGHSB_CHAN_1))
        {
            WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST, 0x300);
            WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST, 0x200);
        }
    }
    status = AwgHsbSetTrigger(slot, pin, triggered, singlestep, FALSE);
        
    if(status == STISTATUS_OK)
    {
        WaitWithSlotWrite(10, slot);
        if(!triggered)
        {
            if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
            {
                if (pin == AWGHSB_CHAN_DUAL)
                    pin = AWGHSB_CHAN_1;
                WriteRegister(slot,AWGHSB_DSP_START + DSP_ADR_OFFSET(pin), 0);
            }
            else if(!singlestep)
            {
                if (pin == AWGHSB_CHAN_DUAL)
                    pin = AWGHSB_CHAN_2;
                WriteRegister(slot,AWGHSB_DSPDAT_CPU_TRIG + DSPDAT_ADR_OFFSET(pin), 0);
            }
        }
    }

    return status;
}

STISTATUS AwgHsbSetupDmaOperation(UINT slot, UINT pin, AWGHSB_WAVEFORM_TYPE wave)
{
    STISTATUS		  status = STISTATUS_OK;
    StiAwgHsbBoard	 *board; 
    USHORT                regVal;

    if (!ValidSlot(slot,"AwgHsbSetupDmaOperation",&board) ||
         !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbSetupDmaOperation",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbSetupDmaOperation");
        return STISTATUS_ERROR;
    }   

    //writing DMA address
    // program the lower 4 bits of address
    regVal = (USHORT)(((wave.exAddress/4) & 0xF) << 12);
    regVal |= (wave.loopCount & 0x3FF); //loop count of 10bits
    WriteRegister(slot, AWGHSB_SEQDMA_LOOP_CNT  + SEQDMA_ADR_OFFSET(pin), regVal);
    //program the bits 4-19 of address
    regVal = (USHORT)(((wave.exAddress/4) >> 4) & 0xFFFF);
    WriteRegister(slot, AWGHSB_SEQDMA_ADDR_L  + SEQDMA_ADR_OFFSET(pin), regVal);
    //program the lower 16 bits of len
    regVal = (USHORT)(((wave.numPoints/4) - 1)& 0xFFFF);
    WriteRegister(slot, AWGHSB_SEQDMA_LEN_L  + SEQDMA_ADR_OFFSET(pin), regVal);
    //program the lower 16 bits of stop address
    regVal = (USHORT)(((wave.stopOffset/4) -1) & 0xFFFF);
    WriteRegister(slot, AWGHSB_SEQDMA_STOP_ADDR_L  + SEQDMA_ADR_OFFSET(pin), regVal);
    //program upper 2 bit of wave address, len and stop address and wave repeat
    regVal  = static_cast<USHORT>((( wave.exAddress/4)      >> 6) & 0xC000);
    regVal |= static_cast<USHORT>((((wave.numPoints/4) - 1) >> 4) & 0x3000);
    regVal |= static_cast<USHORT>((((wave.stopOffset/4) -1) >> 6) & 0x0C00);
    regVal |= static_cast<USHORT>(   wave.repeat                  & 0x03FF);
    WriteRegister(slot, AWGHSB_SEQDMA_ADDR_LEN_STOP_H_RPT  + SEQDMA_ADR_OFFSET(pin), regVal);
    //programm set and reset flags
    regVal = static_cast<USHORT>((wave.resetFlags & 0xFF) | ((wave.setFlags << 8) & 0xFF00));
    WriteRegister(slot, AWGHSB_SEQDMA_PATTERN_FLAGS  + SEQDMA_ADR_OFFSET(pin), regVal);
    regVal = 0;
    if(wave.markerEnabled)
    {
        //programm lower 16bits of marker address
        regVal = (USHORT)(((wave.markerAddress-wave.exAddress)/4) & 0xFFFF);
        WriteRegister(slot, AWGHSB_SEQDMA_MKR_L + SEQDMA_ADR_OFFSET(pin), regVal);
        regVal = (USHORT)((((wave.markerAddress-wave.exAddress)/4) >> 2) & 0xC000);
        regVal |= 0x2000; //marker enabled flag
        if(wave.markerSingleShot)
            regVal |= 0x1000;
    }

    if(wave.frameFlag)
        regVal |= 0x800;
    if(wave.stopFlag)
        regVal |= 0x400;
    if(wave.addressReset)
        regVal |= 0x200;
    if(wave.stopImmediate)
        regVal |= 0x100;
    if(wave.endTriggered)
    {
        regVal |= 1;
        SetBits(slot,  AWGHSB_SEQDMA_SYN_ARM_STOP_ENA+ SEQDMA_ADR_OFFSET(pin), 0x20); //enable sync next, put it in connect sync????
    }
    if(!wave.seqJump)
        regVal |= 0x2;
    WriteRegister(slot, AWGHSB_SEQDMA_MKR_H_SYNC_MKR_FLAGS + SEQDMA_ADR_OFFSET(pin), regVal);
    WriteRegister(slot, AWGHSB_SEQDMA_JUMP_DMA + SEQDMA_ADR_OFFSET(pin), wave.loopBackDma);
    if(wave.seqJump)
        SetBits(slot, AWGHSB_SEQDMA_OVERRIDE_JUMP + SEQDMA_ADR_OFFSET(pin), 0x1000);

    //pick a location in the sequencer internal memeory to write the data
    regVal = static_cast<USHORT>(wave.inAddress & 0x07FF);
    WriteRegister(slot, AWGHSB_SEQDMA_CUR_FRAME_DMA + SEQDMA_ADR_OFFSET(pin), regVal);
    //Write to the sequencer internal memory
    WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(pin), 0x1);
    WaitWithSlotWrite(10, slot);

    return status;
}

STISTATUS AwgHsbDefineSequence(UINT slot, UINT pin, const char* name)
{
    STISTATUS  	         status = STISTATUS_OK;
    StiAwgHsbBoard      *board;

    if (!ValidSlot(slot,"AwgHsbDefineSequence") ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbDefineSequence",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbDefineSequence");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL) 
    {
        status = AwgHsbDefineSequence (slot, AWGHSB_CHAN_1, name);
        if (status == STISTATUS_OK)
            status = AwgHsbDefineSequence (slot, AWGHSB_CHAN_2, name);
        
        return status;
    }

    board = AwgHsbGetTestHeadBoard(slot);
    board->DefineSequence(pin, name);
    
    /* removed SPR 141422 if the sequence is already defined we overwrite it.
    if(board->DefineSequence(pin, name) == FALSE)
    {
        status = AwgHsbDriverError("AwgHsbDefineSequence","Sequence \"%s\" Already Defined; Slot %d, Ch %d",name,slot,pin);
        return status;
    }
    */
    return status;
}



STISTATUS AwgHsbCreateSequenceWaveName(UINT slot, UINT pin, const char* name, BOOL addressReset,
                                       USHORT repeat, ULONG stopOffset, BOOL markerEnabled,BOOL singleShot,
                                       USHORT loopCount, const char* loopBackWavelet,
                                       BOOL endTriggered, BOOL immediate, BOOL seqJump, USHORT setFlags,
                                       USHORT rstFlags, const char *asPattern)
{

    STISTATUS  	          status = STISTATUS_OK;
    StiAwgHsbBoard       *board;
    AWGHSB_WAVEFORM_TYPE  wavelet;
    int                   val;

    if (!ValidSlot(slot,"AwgHsbCreateSequenceWaveName",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbCreateSequenceWaveName",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbCreateSequenceWaveName");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL) 
    {
        status = AwgHsbCreateSequenceWaveName (slot,AWGHSB_CHAN_1,name,addressReset,repeat,stopOffset,
                                               markerEnabled,singleShot,loopCount,loopBackWavelet,endTriggered,
                                               immediate,seqJump,setFlags,rstFlags,asPattern);
        if (status == STISTATUS_OK)
            status = AwgHsbCreateSequenceWaveName (slot, AWGHSB_CHAN_2,name,addressReset,repeat,stopOffset,
                                                   markerEnabled,singleShot,loopCount,loopBackWavelet,endTriggered,
                                                   immediate,seqJump,setFlags,rstFlags,asPattern);
        
        return status;
    }
    
    if (board->GetWaveform(pin,name,wavelet) == FALSE)
    {
        status = AwgHsbDriverError("AwgHsbCreateSequenceWaveName","Waveform \"%s\" not in list; Slot %d, Ch %d",name,slot,pin);
        return status;
    }

    if (wavelet.numPoints > AWGHSB_WAVE_DMA_LEN)
    {
        status = AwgHsbDriverError("AwgHsbCreateSequenceWaveName","Len: %d > Max Len Allowed %d, Slot %d Ch %d",wavelet.numPoints,AWGHSB_WAVE_DMA_LEN,slot,pin);
        return status;
    }
    strcpy(wavelet.name, name);
    wavelet.addressReset = addressReset;
    wavelet.repeat = repeat;
    wavelet.stopOffset = stopOffset;
    if(stopOffset == 0)
        wavelet.stopOffset = wavelet.numPoints;
    else
    {
        if(wavelet.swIntpRatio != 0)
            wavelet.stopOffset *= wavelet.swIntpRatio;
    }
    if (wavelet.stopOffset > wavelet.numPoints || wavelet.stopOffset < 4)
    {
        status = AwgHsbDriverError("AwgHsbCreateSequenceWaveName","Invalid Stop Offset: %d. Valid Stop Offset is in Range [4..%d].",wavelet.stopOffset, wavelet.numPoints-1);
        return status;
    }
    wavelet.markerEnabled = markerEnabled;
    wavelet.markerSingleShot = singleShot;
    wavelet.loopCount = loopCount;
    if(loopBackWavelet != NULL)
    {
        val = board->GetDmaFromTable(pin,loopBackWavelet);
        if(val == -1)
        {
            AwgHsbDriverError("AwgHsbCreateSequenceWaveName","string \"%s\" not in list; Slot %d, Ch %d",loopBackWavelet,slot,pin);
            return STISTATUS_ERROR;
        }
        wavelet.loopBackDma = val;
    }
    wavelet.endTriggered = endTriggered;
    wavelet.stopImmediate = immediate;
    if(loopCount > 1 || seqJump) // according to the document, frame flag does not have to be set
        wavelet.frameFlag = TRUE;// when looping(loopCount > 1) a group of DMAs. However, Adam Pelz(firmware guy) 
                                 // has never tested this without setting frameFlag to TRUE.  
                                 // So we just did what he's tested.
    wavelet.seqJump = seqJump;
    wavelet.setFlags = setFlags;
    wavelet.resetFlags = rstFlags;
    if(asPattern != NULL)
        strcpy(wavelet.asPattern, asPattern);

    if(board->AddWaveletToSequence(pin, wavelet) == FALSE)
    {
        if(wavelet.inAddress > AWGHSB_MAX_DMA)
        {
            AwgHsbDriverError("AwgHsbCreateSequenceWaveName","Exceed Max Allowable Number of DMAs: %d",wavelet.inAddress);
            return STISTATUS_ERROR;
        }
    }
    if(asPattern != NULL)
    {
#if 0
        val = board->GetDmaFromTable(pin,asPattern); 
	printf("label %s %d\n", asPattern, val);
        if(val != -1)
        {
            AwgHsbDriverError("AwgHsbCreateSequenceWaveName","string \"%s\" already exists; Slot %d, Ch %d",asPattern,slot,pin);
            return STISTATUS_ERROR;
        }
#endif
        board->AddDmaToTable(pin, asPattern, wavelet.inAddress);
    }
    return status;
}

STISTATUS AwgHsbCreateSequenceWavelet(UINT slot, UINT pin, AWGHSB_WAVEFORM_TYPE wavelet)
{
    STISTATUS  	          status = STISTATUS_OK;
    StiAwgHsbBoard       *board;
    ULONG                 pointsLeft;
    ULONG                 blockSize;
    ULONG                 waveLen;
    //ULONG                 waveAddress;
    ULONG                 firstDma = 0;
    BOOL                  isFirstDma = TRUE;

    if (!ValidSlot(slot,"AwgHsbCreateSequenceWavelet") ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbCreateSequenceWavelet",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbCreateSequenceWavelet");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL) 
    {
        status = AwgHsbCreateSequenceWavelet (slot, AWGHSB_CHAN_1, wavelet);
        if (status == STISTATUS_OK)
            status = AwgHsbCreateSequenceWavelet (slot, AWGHSB_CHAN_2, wavelet);
        
        return status;
    }

    board = AwgHsbGetTestHeadBoard(slot);
    /* greater than 1M waveform */
    pointsLeft = waveLen = wavelet.numPoints;
    //waveAddress = wavelet.exAddress;

    while (pointsLeft)
    {
        
        blockSize = min (pointsLeft, (ULONG)AWGHSB_WAVE_DMA_LEN);
        pointsLeft -= blockSize;
        if(waveLen > AWGHSB_WAVE_DMA_LEN)
        {
            wavelet.repeat = 1;
            wavelet.frameFlag = 0;
            if(pointsLeft == 0)
            {
                wavelet.frameFlag = 1;
                wavelet.loopBackDma = static_cast<USHORT>(firstDma);
            }
        }
        wavelet.stopOffset = wavelet.numPoints = blockSize;
        board->AddWaveletToSequence(pin, wavelet);
        if(wavelet.inAddress > AWGHSB_SEQ_MEM_SIZE)
        {
            AwgHsbDriverError("AwgHsbCreateSequenceWavelet","Sequencer Memory is Full");
            return STISTATUS_ERROR;
        }
        wavelet.exAddress += blockSize; 
        if(isFirstDma)
        {
            firstDma = wavelet.inAddress;
            isFirstDma = FALSE;
        }
    }

    return status;
}

STISTATUS AwgHsbEndDefineSequence(UINT slot, UINT pin)
{
    STISTATUS  	         status = STISTATUS_OK;
    StiAwgHsbBoard      *board;

    if (!ValidSlot(slot,"AwgHsbEndDefineSequence") ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbEndDefineSequence",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbEndDefineSequence");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL) 
    {
        status = AwgHsbEndDefineSequence (slot, AWGHSB_CHAN_1);
        if (status == STISTATUS_OK)
            status = AwgHsbEndDefineSequence (slot, AWGHSB_CHAN_2);
        
        return status;
    }

    board = AwgHsbGetTestHeadBoard(slot);

    /*AWGHSB_SEQUENCE_TYPE &sequence =*/ board->EndDefineSequence(pin); 
   
    return status;
}

STISTATUS AwgHsbStartSequencer(UINT slot, UINT pin, const char* sequence, ULONG offset, BOOL triggered, BOOL dual)
{
    STISTATUS  	           status = STISTATUS_OK;
    AWGHSB_SEQUENCE_TYPE   thisSequence;
    StiAwgHsbBoard	  *board;
    StiAwgHsbShadow       *shadow;
    UINT                   chan;
    //double                 curSampleFreq;
    STEPREG                regVal;
    AWGHSB_CONN_TYPE       curConnect;
    float                  dacOffsetVal;
    double                 range;
    //USHORT                 divVal = 1;

    if (!ValidSlot(slot,"AwgHsbStartSequencer",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbStartSequencer",STR_IDX_PIN)||
        !AwgHsbValueInRange((UINT)strlen(sequence),NAMELEN_MIN,NAMELEN_MAX,"AwgHsbStartSequencer",STR_IDX_NAME))
    {
        FuncErrorMessage ("AwgHsbStartSequencer");
        return STISTATUS_ERROR;
    }

    if(dual && pin != AWGHSB_CHAN_DUAL)
    {
       status = AwgHsbDriverError("AwgHsbStartSequencer","Invalid Channels Used for \"dual\" Option");
       return status; 
    }
    shadow = board->GetShadowPtr();
    if(shadow->GetSeqStartModeFlag(AWGHSB_CHAN_2))
        //stop channel 2, in dual mode chan1 is slaved to chan2
        WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(AWGHSB_CHAN_2), 0x0008);
        
    if(pin == AWGHSB_CHAN_DUAL)
        chan = AWGHSB_CHAN_1;
    else
        chan = pin;

    for( ; chan <= pin && chan <= AWGHSB_CHAN_2; chan++)
    {  
        if(triggered)
        {
            AWGHSB_TRIGGER trigger = shadow->GetTrigger(chan, AWGHSB_STOP_MUX);
            if(trigger == AWGHSB_TRIGGER_SYNC)
            {
                if(shadow->GetSyncCon(chan, AWGHSB_SYNC_START) == shadow->GetSyncCon(chan, AWGHSB_SYNC_STOP))
                {
                    status = AwgHsbDriverError("AwgHsbStartSequencer","Start and Stop Cannot Use the Same Syncline: %d",shadow->GetSyncCon(chan, AWGHSB_SYNC_START) + 1);
                    return status;
                }
            }
        }
        if(offset%4)
        {
            AwgHsbDriverError("AwgHsbStartSequence","Start Offset %d is not Modulo 4", offset);
            return STISTATUS_ERROR;
        }
        if(board->GetSequence(chan, sequence, thisSequence) == FALSE)
        {
            AwgHsbDriverError("AwgHsbStartSequence","Sequence \"%s\" not in List; Slot %d, Ch %d",sequence,slot,chan);
            return STISTATUS_ERROR;
        }
        if(thisSequence.isOpen)
        {
            AwgHsbDriverError("AwgHsbStartSequence","Sequence \"%s\" : Missing \"end\" Sequence Syntax",sequence);
            return STISTATUS_ERROR;
        }
        if(thisSequence.waveletList.size() == 0)
        {
            AwgHsbDriverError("AwgHsbStartSequence","Sequence \"%s\" : Empty",sequence);
            return STISTATUS_ERROR;
        }
        WriteRegister(slot, AWGHSB_SEQDMA_FLAGS + SEQDMA_ADR_OFFSET(chan), 0x200); //clear lockstep mode
        if(!shadow->GetSeqStartModeFlag(chan))
            WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(chan), 0x0008); //stop the instrument
        //curSampleFreq = shadow->GetSampleRate(chan);
        curConnect = shadow->GetConnection(chan);
        if((+curConnect != AWGHSB_CONN_NONE) || (+curConnect != AWGHSB_RANGE_NO_CHANGE))
        {
	    dacOffsetVal = shadow->GetOffsetDac(chan);
            range        = shadow->GetRange(chan);

            if(curConnect == AWGHSB_CONN_DUT_DIFF_A || curConnect == AWGHSB_CONN_DUT_DIFF_B ||
               curConnect == AWGHSB_CONN_ABUS_DIFF || curConnect == AWGHSB_CONN_CAL_DIFF)
            {
	        if((fabs(dacOffsetVal) + range) > (2 * AWGHSB_RANGE_MAX))
                {
                    AwgHsbDriverError("AwgHsbStartSequence","Sum of offset and range in balanced mode CANNOT be greater than %f", 2 * AWGHSB_RANGE_MAX);
                    return STISTATUS_ERROR;
                }
            }
            else
            {
	        if((fabs(dacOffsetVal) + range) >  AWGHSB_RANGE_MAX)
                {
                    AwgHsbDriverError("AwgHsbStartSequence","Sum of offset and range CANNOT be greater than %f", AWGHSB_RANGE_MAX);
                    return STISTATUS_ERROR;
                }
            }
            //reset SEQDMA and MEMDMA
            WriteRegister(slot, AWGHSB_MEMDMA_RST + MEMDMA_ADR_OFFSET(chan), 0x0);
            WriteRegister(slot, AWGHSB_SEQDMA_RST + SEQDMA_ADR_OFFSET(chan), 0x0);
            //program the lower 16 bits of offset
            regVal = static_cast<USHORT>((offset/4) & 0xFFFF);
            WriteRegister(slot, AWGHSB_SEQDMA_INIT_ADDR_L + SEQDMA_ADR_OFFSET(chan), regVal);
            //program the upper 2 bits of offset
            regVal = static_cast<USHORT>(((offset/4) >> 16) & 0x3);
            ClearAndSetBits(slot, AWGHSB_SEQDMA_INIT_ADDR_H_JUMP_DMA + SEQDMA_ADR_OFFSET(chan), 0x3000, regVal);

            if(shadow->GetDUCFlag(chan))
            {
                SetBits(slot, AWGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(chan), 0x2);
                if(!dual)
                    WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST + DSPDAT_ADR_OFFSET(chan), 0x0);
            }
            else
                ClearBits(slot, AWGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(chan), 0x2);	
            //put awghsb in swg mode
            regVal = GetShadowedRegister(slot, AWGHSB_SEQDMA_MODE + SEQDMA_ADR_OFFSET(chan));
            regVal |= 0x8000;
            WriteRegister(slot, AWGHSB_SEQDMA_MODE + SEQDMA_ADR_OFFSET(chan), regVal);
            if(board->GetSequence(chan, sequence, thisSequence) == FALSE)
            {
                status = AwgHsbDriverError("AwgHsbStartSequence","Sequence \"%s\" not in list; Slot %d, Ch %d",sequence,slot,chan);
                return status;
            }
            AwgHsbWaveformList::iterator i;
            i = thisSequence.waveletList.begin();
            if(offset > (*i).numPoints)
            {
                status = AwgHsbDriverError("AwgHsbStartSequence","Offset %d is Greater than the Number of Points of the First Wavelet",offset);
                return status;
            }
            //Clear the sequence jump override flag
            ClearBits(slot, AWGHSB_SEQDMA_OVERRIDE_JUMP + SEQDMA_ADR_OFFSET(chan), 0x1000);
            for( ; i != thisSequence.waveletList.end(); i++)
                AwgHsbSetupDmaOperation(slot, chan, *i);
            
            WriteRegister(slot, AWGHSB_SEQDMA_INIT_ADDR_H_JUMP_DMA + SEQDMA_ADR_OFFSET(chan), thisSequence.address);
            WriteRegister(slot, AWGHSB_MEMDMA_SRC + MEMDMA_ADR_OFFSET(chan), DSP_MEM);
        }
        if(dual)
            WriteRegister(slot, AWGHSB_SEQDMA_FLAGS + SEQDMA_ADR_OFFSET(chan), 0x300);
        else
        {
           status = AwgHsbSetTrigger(slot, chan, triggered, FALSE, FALSE); 
           WaitWithSlotWrite(10, slot);
           if(!triggered)
               WriteRegister(slot,AWGHSB_DSPDAT_CPU_TRIG + DSPDAT_ADR_OFFSET(chan), 0);
        }
        shadow->SetSeqStartModeFlag(chan,dual);
        shadow->SetGdtRelay(chan, AWGHSB_OUTPUT_RELAY, AWGHSB_RELAY_OPEN);
    }
    
    if(dual)
    {
        if(shadow->GetDUCFlag(AWGHSB_CHAN_1))
        {
            WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST, 0x300);
            WriteRegister(slot, AWGHSB_DSPDAT_DDS_RST, 0x200);
        }
        //if dual, slave stop chan1 to chan2
        SetBits(slot, AWGHSB_SEQDMA_SYN_ARM_STOP_ENA + SEQDMA_ADR_OFFSET(AWGHSB_CHAN_1), 0x1);
        status = AwgHsbSetTrigger(slot, AWGHSB_CHAN_DUAL, triggered, FALSE, FALSE);
        if(status == STISTATUS_OK)
        {
            WaitWithSlotWrite(10, slot);
            if(!triggered)
                WriteRegister(slot,AWGHSB_DSPDAT_CPU_TRIG + DSPDAT_ADR_OFFSET(AWGHSB_CHAN_2), 0);
        }
    }
    else
        //unslave stop event of channel1 from channel2
        ClearBits(slot, AWGHSB_SEQDMA_SYN_ARM_STOP_ENA + SEQDMA_ADR_OFFSET(AWGHSB_CHAN_1), 0x1);
    
    return status;

}


STISTATUS AwgHsbDumpAllSequences(UINT slot, UINT pin)
{

    StiAwgHsbBoard      *board;
    STISTATUS  	         status = STISTATUS_OK;

    if (!ValidSlot(slot,"AwgHsbDumpAllSequences",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbDumpAllSequences",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbDumpAllSequences");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL) 
    {
        status =  AwgHsbDumpAllSequences(slot, AWGHSB_CHAN_1);
        if (status == STISTATUS_OK)
            status = AwgHsbDumpAllSequences(slot, AWGHSB_CHAN_2);
    }

    board->DumpAllSequences(pin);
    return status;
}
STISTATUS AwgHsbInitSequencer(UINT slot, UINT pin)
{
    STISTATUS  	         status = STISTATUS_OK;
    StiAwgHsbBoard      *board;

    if (!ValidSlot(slot,"AwgHsbInitSequencer",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbInitSequencer",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbInitSequencer");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL) 
    {
        status =  AwgHsbInitSequencer(slot, AWGHSB_CHAN_1);
        if (status == STISTATUS_OK)
            status = AwgHsbInitSequencer(slot, AWGHSB_CHAN_2);
        
        return status;
    }

    board->DelAllDmasFromTable(pin);
    board->DeleteAllSequences(pin);
    return status;
}
STISTATUS AwgHsbSetSequencerJumpAddress(UINT slot, UINT pin, const char *wavelet)
{
    STISTATUS  	         status = STISTATUS_OK;
    StiAwgHsbBoard      *board;
    int                  dma;
    UINT                 chan;
    USHORT               regVal = 0;
    StiAwgHsbShadow     *shadow;
    
    if (!ValidSlot(slot,"AwgHsbSetSequencerJumpAddress",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbSetSequencerJumpAddress",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbSetSequencerJumpAddress");
        return STISTATUS_ERROR;
    }
    shadow = AwgHsbGetShadow(slot);
    if(shadow->GetSeqStartModeFlag(AWGHSB_CHAN_2) && pin != AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbDriverError("SwgStop","Dual Start Requires Dual Jump.  Another Channel of Slot %d Must be Specified", slot);
        return status;
    }    

    if(pin == AWGHSB_CHAN_DUAL)
        chan = AWGHSB_CHAN_1;
    else
        chan = pin;

    for( ; chan <= pin && chan <= AWGHSB_CHAN_2; chan++)
    {
        dma = board->GetDmaFromTable(chan, wavelet);
        if(dma == -1)
        {
            status = AwgHsbDriverError("AwgHsbSetSequencerJumpAddress","Wavelet \"%s\" not in List; Slot %d, Ch %d",wavelet,slot,chan);
            return status;
        }
        if(shadow->GetSeqStartModeFlag(AWGHSB_CHAN_2))
        {
            regVal = GetShadowedRegister(slot,AWGHSB_SEQDMA_OVERRIDE_JUMP + SEQDMA_ADR_OFFSET(chan));
            regVal &= 0x1000; //take out the DMA bits
            if(chan == AWGHSB_CHAN_1)
            {
                regVal |= 0x8000;
                regVal |= dma;
                WriteRegister(slot, AWGHSB_SEQDMA_OVERRIDE_JUMP + SEQDMA_ADR_OFFSET(chan), regVal);
            }
            else
            {
                regVal |= 0xC000;
                regVal |= dma;
                WriteRegister(slot, AWGHSB_SEQDMA_OVERRIDE_JUMP + SEQDMA_ADR_OFFSET(chan), regVal);
            }
        }
        else
           ClearAndSetBits(slot, AWGHSB_SEQDMA_OVERRIDE_JUMP + SEQDMA_ADR_OFFSET(chan), 0x3FF, dma);
    }
    return status;
}
STISTATUS AwgHsbSetSequencerFlags(UINT slot, UINT pin, USHORT flags)
{
    STISTATUS  	 status = STISTATUS_OK;

    if (!ValidSlot(slot,"AwgHsbSetSequencerFlags") ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbSetSequencerFlags",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbSetSequencerFlags");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL) 
    {
        status =  AwgHsbSetSequencerFlags(slot, AWGHSB_CHAN_1, flags);
        if (status == STISTATUS_OK)
            status = AwgHsbSetSequencerFlags(slot, AWGHSB_CHAN_2, flags);
        
        return status;
    }
    flags &= 0xFF;
    flags &= ~0x200; //clear bit9 to enable write to bit 0-7 
    WriteRegister(slot, AWGHSB_SEQDMA_FLAGS + SEQDMA_ADR_OFFSET(pin), flags);
    StiAwgHsbShadow  *shadow = AwgHsbGetShadow(slot);
    shadow->SetSeqFlag(pin, flags);
    return status;
}
STISTATUS AwgHsbSetSequencerFlag(UINT slot, UINT pin, USHORT flag, BOOL val)
{
    STISTATUS  	 status = STISTATUS_OK;
    USHORT       regVal;

    if (!ValidSlot(slot,"AwgHsbSetSequencerFlag") ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbSetSequencerFlag",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbSetSequencerFlag");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL) 
    {
        status =  AwgHsbSetSequencerFlag(slot, AWGHSB_CHAN_1, flag, val);
        if (status == STISTATUS_OK)
            status = AwgHsbSetSequencerFlag(slot, AWGHSB_CHAN_2, flag, val);
        
        return status;
    }
    if(flag < 1 || flag > 8) //test if interpolation ratio is power of 2
    {
        status = AwgHsbDriverError("AwgHsbSetSequencerFlag", "Invalid Flag %d! Valid Flag Must be in Range [1..8]",flag);
        return status;
    }
    flag = 1 << (flag -1);
    regVal = GetShadowedRegister(slot, AWGHSB_SEQDMA_FLAGS + SEQDMA_ADR_OFFSET(pin));

    if(val)
        regVal |= flag;
    else
        regVal &= ~flag;
    regVal &= ~0x200; //clear bit9 to enable write to bit 0-7
    WriteRegister(slot, AWGHSB_SEQDMA_FLAGS + SEQDMA_ADR_OFFSET(pin), regVal);
    return status;
}
STISTATUS AwgHsbReadSequencerFlag(UINT slot, UINT pin, USHORT *val)
{

    STISTATUS  	 status = STISTATUS_OK;

    if (!ValidSlot(slot,"AwgHsbReadSequencerFlag") || val == NULL ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_2,"AwgHsbReadSequencerFlag",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbReadSequencerFlag");
        return STISTATUS_ERROR;
    }
    
    ReadRegister(slot, AWGHSB_SEQDMA_FLAGS + SEQDMA_ADR_OFFSET(pin), val);
    *val &= 0xFF;
    return status;
}

STISTATUS AwgHsbWait (UINT slot, UINT pin, float timeOut)
{

    STISTATUS  	         status = STISTATUS_OK;
    STEPREG              regVal = 0;
    BOOL                 done = FALSE;
    UINT                 cnt = 0;
    double               timeLapsed = 0.0;
    StiAwgHsbBoard      *board;

    if (!ValidSlot(slot,"AwgHsbWait") ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbWait",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbWait");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL) 
    {
        status = AwgHsbWait (slot, AWGHSB_CHAN_1, timeOut);
        if (status == STISTATUS_OK)
            status = AwgHsbWait (slot, AWGHSB_CHAN_2, timeOut);
        
        return status;
    }

    if(!IsHWEmulating())
    {
        while(!done && (timeLapsed < timeOut)) 
        {
            ReadRegister (slot, GETREG(slot,AWGHSB_MEM_STATUS,AWGHSB_MEMDMA_STAT) + calculateFwOffset(slot,MEM_ADR_OFFSET(pin),MEMDMA_ADR_OFFSET(pin)), &regVal);
            if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
            {
                regVal &= 0xFFDF;
                if(regVal == 0x8000)
                    done = TRUE;
            }
            else
            {
                if(!(regVal & 0x0070)) /*WF_STATUS_RUNNING*/
                    done = TRUE;
            }

            if(!done)
            {
                cnt++;
                timeLapsed = cnt * 100e-6;
                WaitWithSlotWrite(100, slot);
            }
               
        }
    }
    else
        done = TRUE;

    board = AwgHsbGetTestHeadBoard (slot); 
    if(!done) // awg timed out
    {
        status = STISTATUS_WARNING;
        board->SetTimeOutFlag(pin,TRUE);
    }
    else
    {
        status = STISTATUS_OK;
        board->SetTimeOutFlag(pin,FALSE);
    }
    return status;
}
STISTATUS AwgHsbWaitForFlag(UINT slot, UINT pin, USHORT flag, BOOL val, double timeOut, BOOL *res)
{
    STISTATUS  	         status = STISTATUS_OK;
    BOOL                 done = FALSE;
    UINT                 cnt = 0;
    double               timeLapsed = 0.0;
    USHORT               regVal;

    if (!ValidSlot(slot,"AwgHsbWaitForFlag") || res == NULL ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbWaitForFlag",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbWaitForFlag");
        return STISTATUS_ERROR;
    }

    if(!AwgHsbIsSwgHsb(slot))
    {
        AwgHsbDriverError("AwgHsbWaitForFlag", "This Instrument Does Not Support This Option");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL) 
    {
        status =  AwgHsbWaitForFlag(slot, AWGHSB_CHAN_1, flag, val, timeOut, res);
        if (status == STISTATUS_OK)
            status =  AwgHsbWaitForFlag(slot, AWGHSB_CHAN_2, flag, val, timeOut, res);
        
        return status;
    }

    if(!IsHWEmulating())
    {
        while(!done && (timeLapsed < timeOut)) 
        {
            ReadRegister(slot, AWGHSB_SEQDMA_FLAGS + SEQDMA_ADR_OFFSET(pin), &regVal);
            if(((flag & regVal) && val) || (!(flag & regVal) && !val))
                done = TRUE;
            
            if(!done)
            {
                cnt++;
                timeLapsed = cnt * 100e-6;
                WaitWithSlotWrite(100, slot);
            }
               
        }
    }
    else
        done = TRUE;

    *res = FALSE;
    if(!done)
        *res = TRUE;
    return status;
}
static STISTATUS AwgHsbStopNewFw (UINT slot, UINT pin, BOOL triggered, BOOL holdLastVal)
{
    STISTATUS	     status = STISTATUS_OK;
    StiAwgHsbShadow *shadow;
    UINT             chan;

    shadow = AwgHsbGetShadow(slot);
    if(shadow->GetSeqStartModeFlag(AWGHSB_CHAN_2) && pin != AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbDriverError("SwgStop","Dual Start Requires Dual Stop.  Another Channel of Slot %d Must be Specified", slot);
        return status;
    }    

    if(pin == AWGHSB_CHAN_DUAL)
        chan = AWGHSB_CHAN_1;
    else
        chan = pin;

    for( ; chan <= pin && chan <= AWGHSB_CHAN_2; chan++)
    {
        if(holdLastVal)
            ClearBits(slot, AWGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(chan), 0x20);   
        else
            SetBits(slot, AWGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(chan), 0x20);
       
        if(triggered)
        {
            if(shadow->GetTrigger(chan, AWGHSB_START_MUX) == AWGHSB_TRIGGER_SYNC)
            {
                if(shadow->GetSyncCon(chan, AWGHSB_SYNC_START) == shadow->GetSyncCon(chan, AWGHSB_SYNC_STOP))
                {
                    status = AwgHsbDriverError("AwgHsbStop","Start and Stop Cannot Use the Same Syncline: %d",shadow->GetSyncCon(chan, AWGHSB_SYNC_START) + 1);
                    return status;
                }
            }
        }
            
        if(pin == AWGHSB_CHAN_DUAL && chan == AWGHSB_CHAN_1 && shadow->GetSeqStartModeFlag(AWGHSB_CHAN_2))  //slave stop event to channel 2
            SetBits(slot, AWGHSB_SEQDMA_SYN_ARM_STOP_ENA + SEQDMA_ADR_OFFSET(chan), 0x1);
        else
        {
            if(triggered)
            {
                SetBits(slot, AWGHSB_SEQDMA_SYN_ARM_STOP_ENA + SEQDMA_ADR_OFFSET(chan), 0x4);
                shadow->SetTrigger(chan, AWGHSB_STOP_MUX, AWGHSB_TRIGGER_SYNC);
            }
            else
            {
                WriteRegister(slot, AWGHSB_SEQDMA_CPU_CTRL + SEQDMA_ADR_OFFSET(chan), 0x0008);
                shadow->SetTrigger(chan, AWGHSB_STOP_MUX, AWGHSB_TRIGGER_CPU);
            }
        }
    }
    ClearBits(slot, AWGHSB_SEQDMA_SYN_ARM_STOP_ENA + SEQDMA_ADR_OFFSET(AWGHSB_CHAN_1), 0x1);
    ClearBits(slot, AWGHSB_SEQDMA_SYN_ARM_STOP_ENA + SEQDMA_ADR_OFFSET(AWGHSB_CHAN_2), 0x1);
    shadow->SetSeqStartModeFlag(AWGHSB_CHAN_1, FALSE);
    shadow->SetSeqStartModeFlag(AWGHSB_CHAN_2, FALSE);
    return status;
}

static STISTATUS AwgHsbStopOldFw (UINT slot, UINT pin, BOOL triggered)
{
    STISTATUS	     status = STISTATUS_OK;
    StiAwgHsbShadow *shadow;

    if (!ValidSlot(slot,"AwgHsbStopOldFw") ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbStopOldFw",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbStopOldFw");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbStopOldFw(slot,AWGHSB_CHAN_1,triggered);
        if (status == STISTATUS_OK)
            status = AwgHsbStopOldFw(slot,AWGHSB_CHAN_2,triggered);
        return status;
    }

    shadow = AwgHsbGetShadow(slot);

    if(triggered)
    {
        if(shadow->GetTrigger(pin, AWGHSB_START_MUX) == AWGHSB_TRIGGER_SYNC)
        {
            if(shadow->GetSyncCon(pin, AWGHSB_SYNC_START) == shadow->GetSyncCon(pin, AWGHSB_SYNC_STOP))
            {
                status = AwgHsbDriverError("AwgHsbStop","Start and Stop Cannot Use the Same Syncline: %d",shadow->GetSyncCon(pin, AWGHSB_SYNC_START) + 1);
                return status;
            }
        }
        WriteRegister(slot, AWGHSB_DSP_STOP_MUX + DSP_ADR_OFFSET(pin), 0x0002);
	shadow->SetTrigger(pin, AWGHSB_STOP_MUX, AWGHSB_TRIGGER_SYNC);
    }
    else
    {
        WriteRegister(slot, AWGHSB_DSP_STOP_MUX + DSP_ADR_OFFSET(pin), 0x0000);
        WriteRegister(slot, AWGHSB_DSP_STOP + DSP_ADR_OFFSET(pin), 0);
        WriteRegister(slot, AWGHSB_DSP_FIFO_RST + DSP_ADR_OFFSET(pin), 0x0000);    // Memory to DSP fifo.
        WriteRegister(slot, AWGHSB_MEM_FIFO_RST + DSP_ADR_OFFSET(pin), 0x0000);    // Memory to Memory interface fifos.
        shadow->SetTrigger(pin, AWGHSB_STOP_MUX, AWGHSB_TRIGGER_CPU);
    }    
    return status;
}

STISTATUS AwgHsbStop (UINT slot, UINT pin, BOOL triggered, BOOL holdLastVal)
{
    if (!ValidSlot(slot,"AwgHsbStop") ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbStop",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbStop");
        return STISTATUS_ERROR;
    }    
    if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
        return AwgHsbStopNewFw (slot, pin, triggered, holdLastVal);
    else
        return AwgHsbStopOldFw (slot, pin, triggered);
}

STISTATUS AwgHsbSyncBusMasterEnable (UINT slot,UINT pin, SYNCBUS_LINE line, AWGHSB_SBUS_MSTR mode)
{
    STISTATUS		status = STISTATUS_OK;
    StiAwgHsbBoard	*board;
    StiAwgHsbShadow	*shadow;

    if (!ValidSlot(slot,"AwgHsbSyncBusMasterEnable",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbSyncBusMasterEnable",STR_IDX_PIN) ||
        !AwgHsbValueInRange(line,SYNCBUS_LINE_1,SYNCBUS_LINE_8,"AwgHsbSyncBusMasterEnable",STR_IDX_SBUS_LINE) ||
        !AwgHsbValueInRange(mode,AWGHSB_SBUS_MSTR_WF_CMPLT,AWGHSB_SBUS_MSTR_MRKR_BIT,"AwgHsbSyncBusMasterEnable",STR_IDX_SBUS_MSTR))
    {
        FuncErrorMessage ("AwgHsbSyncBusMasterEnable");
        return STISTATUS_ERROR;
    }

    shadow = board->GetShadowPtr();
    // don't let user attempt two uses for a given syncbus line
    if (shadow->IsSyncBusLineInUse(line))
        status = AwgHsbDriverError("AwgHsbSyncBusMasterEnable","SyncBus Line %d is already in use",(UINT)line + 1);
    else
    {
        shadow->SetSyncLineInUse(line,SYNC_USER_MASTER);//TRUE);
        shadow->SetSyncbusMasterState(pin,TRUE);
    }

    return status;
}

STISTATUS AwgHsbSyncBusMasterDisable (UINT slot,UINT pin, SYNCBUS_LINE line)
{
    STISTATUS		status = STISTATUS_OK;
    StiAwgHsbBoard	*board;
    StiAwgHsbShadow	*shadow;


    if (!ValidSlot(slot,"AwgHsbSyncBusMasterDisable",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbSyncBusMasterDisable",STR_IDX_PIN) ||
        !AwgHsbValueInRange(line,SYNCBUS_LINE_1,SYNCBUS_LINE_8,"AwgHsbSyncBusMasterDisable",STR_IDX_SBUS_LINE))
    {
        FuncErrorMessage ("AwgHsbSyncBusMasterDisable");
        return STISTATUS_ERROR;
    }

    shadow = board->GetShadowPtr();
    // disable syncbus drive bit and set line in use FALSE
    // AhsSyncBusDirectionControl(slot,line,DRIVE,DISABLE);
    shadow->SetSyncLineInUse(line,SYNC_USER_NONE);//FALSE);
    shadow->SetSyncbusMasterState(pin,FALSE);
    

    return status;
}

STISTATUS AwgHsbEnableMarker (UINT slot, UINT pin, BOOL argsChecked)
{
    STISTATUS		status = STISTATUS_OK;
    StiAwgHsbBoard	*board;
    StiAwgHsbShadow	*shadow;

    if (!ValidSlot(slot,"AwgHsbEnableMarker",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbEnableMarker",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbSyncBusMasterDisable");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbEnableMarker (slot, AWGHSB_CHAN_1, TRUE);
        if (status == STISTATUS_OK)
            status = AwgHsbEnableMarker (slot, AWGHSB_CHAN_2, TRUE);
        
        return status;
    }
    shadow = board->GetShadowPtr();
    shadow->SetMarkerState(pin,TRUE);
        
    return status;
}

STISTATUS AwgHsbDisableMarker (UINT slot, UINT pin, BOOL argsChecked)
{
    STISTATUS		status = STISTATUS_OK;
    StiAwgHsbBoard	*board;
    StiAwgHsbShadow	*shadow;

    if (!ValidSlot(slot,"AwgHsbEnableMarker",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbEnableMarker",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbDisableMarker");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbDisableMarker (slot, AWGHSB_CHAN_1, TRUE);
        if (status == STISTATUS_OK)
            status = AwgHsbDisableMarker (slot, AWGHSB_CHAN_2, TRUE);
        
        return status;
    }
    shadow = board->GetShadowPtr();
    shadow->SetMarkerState(pin,FALSE);

    return status;
}

STISTATUS AwgHsbSetStaticDcOnStop (UINT slot, UINT pin, float val)
{
    STISTATUS		 status = STISTATUS_OK;
    USHORT               regVal;

    if (!ValidSlot(slot,"AwgHsbSetStaticDcOnStop") ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbSetDcStaicOnStop",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbSetDcStaicOnStop");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL)
    {
        status =  AwgHsbSetStaticDcOnStop(slot, AWGHSB_CHAN_1, TRUE);
        if (status == STISTATUS_OK)
            status =  AwgHsbSetStaticDcOnStop(slot, AWGHSB_CHAN_2, TRUE);
        
        return status;
    }
    regVal = (USHORT)(0x7FFF * val);
    if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
        WriteRegister (slot, AWGHSB_DSPDAT_REGTST + SEQDMA_ADR_OFFSET(pin), regVal);
    else
        WriteRegister(slot, AWGHSB_DSP_DAC + MEM_ADR_OFFSET(pin), regVal);

    return status;
}

STISTATUS AwgHsbSetForceDacBits (UINT slot, UINT pin,  USHORT dacWord)
{
   STISTATUS   status = STISTATUS_OK;

   if (pin > AWGHSB_CHAN_2)
   {
       AwgHsbSetForceDacBits (slot, AWGHSB_CHAN_1, dacWord);
       AwgHsbSetForceDacBits (slot, AWGHSB_CHAN_2, dacWord);
       return status;
   }

   if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
   {
       WriteRegister(slot, AWGHSB_DSPDAT_REGTST + DSPDAT_ADR_OFFSET(pin), dacWord);
       WriteRegister(slot, AWGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(pin), 0x20);//Use Test register on DAC idle state
   }
   else
       WriteRegister(slot, AWGHSB_DSP_DAC + MEM_ADR_OFFSET(pin), dacWord);
    
   return status;
}

STISTATUS AwgHsbSetOffsetDac(UINT slot, UINT pin, float volt)
{
    STISTATUS             status = STISTATUS_ERROR;
    StiAwgHsbShadow      *shadow;
    StiAwgHsbBoard       *board;
    AWGHSB_CONN_TYPE      connection;
    int	                  attenOut;
    STEPREG               offsetCode;
    StiAwgHsbCalibration *cal;
    double                progVal;

    if (!ValidSlot(slot,"AwgHsbSetOffsetDac",&board) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbSetOffsetDac",STR_IDX_PIN) ||
        !AwgHsbValueInRange(volt,-2.5f,+2.5f,"AwgHsbSetOffsetDac",STR_IDX_OFFSET))
    {
        FuncErrorMessage ("AwgHsbSetOffsetDac");
        return STISTATUS_ERROR;
    }

    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbSetOffsetDac(slot,AWGHSB_CHAN_1,volt);
        if (status == STISTATUS_OK)
            status = AwgHsbSetOffsetDac(slot,AWGHSB_CHAN_2,volt);
        return status;
    }
    
    shadow = AwgHsbGetShadow(slot);
    connection = shadow->GetConnection(pin);
    // use calibration if it exists
    if ((CCV_PASSED == board->GetCalibrated()) && (connection > AWGHSB_CONN_NONE))
    {
        cal = board->GetCalibration();
        // Need to limit attenuation variable to 9dB for AWGHSB_ATTEN_OPEN as it is used to get offset dac calfactor.
        // The offset dac cal factor for AWGHSB_ATTEN_OPEN is 0x0000 which is negative full scale voltage.
        attenOut = shadow->GetAttenuation(pin, AWGHSB_ATTEN_OUT); 
		offsetCode = cal->GetOffsetDacCode(pin, attenOut == AWGHSB_ATTEN_OPEN ? AWGHSB_ATTEN_9DB : attenOut, connection, volt) ;
        status = AwgHsbSetOffsetDacBits(slot, pin, offsetCode);
        if(status != STISTATUS_OK)
            return status;
    }
    else
    {
        progVal = volt * 2;
        if (progVal > 5.0 - DAC_LSB ) 
            progVal = 5.0 - DAC_LSB;
        else if (progVal < -5.0 )             
            progVal = -5.0;
        
        STEPREG bits = static_cast<USHORT>((1 + progVal/5.0) * 32768);  
        status = AwgHsbSetOffsetDacBits ( slot, pin, bits);
        if(status != STISTATUS_OK)
            return status;
    }

    shadow->SetOffsetDac(pin,volt); 
    status = STISTATUS_OK;
        
    return status;
}

STISTATUS AwgHsbSetOffsetDacBits (UINT slot, UINT pin, STEPREG bits)
{ 
    STISTATUS         status = STISTATUS_ERROR;
    StiAwgHsbShadow  *shadow;

    if (!ValidSlot(slot,"AwgHsbSetOffsetDacBits"))
    {
        FuncErrorMessage ("AwgHsbSetOffsetDacBits");
        return status;
    }

    if (pin == AWGHSB_CHAN_DUAL)
    {   
        status = AwgHsbSetOffsetDacBits(slot,AWGHSB_CHAN_1,bits);
        if (status == STISTATUS_OK)
            status = AwgHsbSetOffsetDacBits(slot,AWGHSB_CHAN_2,bits);
        return status;
    }

    AwgHsbWriteCpldRegister(slot,AWGHSB_OFFSET_DAC_REG + CPLD_ADR_OFFSET(pin), bits);
    
    shadow = AwgHsbGetShadow(slot);
    shadow->SetOffsetDacBits(pin,bits);
    
    status = STISTATUS_OK;
    return status;
}


STISTATUS AwgHsbSetAttenuation (UINT slot, UINT pin, AWGHSB_ATTENUATOR_TYPE attenuator, AWGHSB_ATTENUATION_TYPE attenuation)
{      
    STISTATUS         status = STISTATUS_ERROR;
    StiAwgHsbShadow  *shadow;

    if (!ValidSlot(slot,"AwgHsbSetAttenuation"))
    { 
        FuncErrorMessage ("AwgHsbSetAttenuation");
        return status;
    }

    // Open SYS COAX output relay before making any connections - 171051
    if (AwgHsbGetTestHeadBoard(slot)->IsRFGenIQLimit1V())
    { 
        if (pin == AWGHSB_CHAN_DUAL)
        {
            status = AwgHsbOpenRelay(slot, AWGHSB_CHAN_1, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
            if (status == STISTATUS_OK)
                status = AwgHsbOpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
        }
        else
        {
            status = AwgHsbOpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
        }
    }

    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbSetAttenuation(slot,AWGHSB_CHAN_1,attenuator, attenuation);
        if (status == STISTATUS_OK)
            status = AwgHsbSetAttenuation(slot,AWGHSB_CHAN_2,attenuator, attenuation);
        return status;
    }

    STEPREG bits = AWGHSB_ATTEN_BITS[attenuator][attenuation];
    STEPREG addr = AWGHSB_ATTEN_ADDR[attenuator];

    AwgHsbWriteCpldRegister(slot,addr + CPLD_ADR_OFFSET(pin), bits);
    
    shadow = AwgHsbGetShadow(slot);
    shadow->SetAttenuation(pin,attenuator,attenuation);
    
    status = STISTATUS_OK;  
    return status;
}

STISTATUS AwgHsbSet10MHzClock(UINT slot,AWGHSB_10MHZ_CLK clk)
{
    STISTATUS   status = STISTATUS_OK;
    AwgHsbWriteCpldRegister(slot, AWGHSB_10MHZ_SEL, clk);  
    return status;
}

STISTATUS AwgHsbSetCompensationDac (UINT slot, UINT pin, AWGHSB_COMPDAC_TYPE dac, float value)
{ 
    STISTATUS           status = STISTATUS_ERROR;
    StiAwgHsbShadow    *shadow;
  
    

    if (!ValidSlot(slot,"AwgHsbSetCompensationDac"))
    {
        FuncErrorMessage ("AwgHsbSetCompensationDac");
        return status; 
    }

    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbSetCompensationDac(slot,AWGHSB_CHAN_1,dac,value);
        if (status == STISTATUS_OK)
            status = AwgHsbSetCompensationDac(slot,AWGHSB_CHAN_2,dac,value);
        return status;
    }

    if (value > 5.0 - DAC_LSB ) 
        value = static_cast<float>(5.0 - DAC_LSB);
    else if (value < -5.0 )             
        value = -5.0f;

    STEPREG bits = (STEPREG)((1 + value/5.0) * 32768);  
      
    AwgHsbSetCompensationDacBits ( slot, pin, dac, bits);

    shadow = AwgHsbGetShadow(slot);
    shadow->SetCompDac(pin, dac, value);
    
    status = STISTATUS_OK;
    return status;
}

STISTATUS AwgHsbGetCompensationDac (UINT slot, UINT pin, AWGHSB_COMPDAC_TYPE dac, float &value)
{ 
    STISTATUS           status = STISTATUS_ERROR;
    StiAwgHsbShadow    *shadow;

    if (!ValidSlot(slot,"AwgHsbSetCompensationDac"))
    {
        FuncErrorMessage ("AwgHsbSetCompensationDac");
        return status; 
    }

    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbGetCompensationDac(slot,AWGHSB_CHAN_1,dac,value);
        if (status == STISTATUS_OK)
            status = AwgHsbGetCompensationDac(slot,AWGHSB_CHAN_2,dac,value);
        return status;
    }
    shadow = AwgHsbGetShadow(slot);
	STEPREG	dacBits = shadow->GetCompDacBits(pin, dac );		//	use the value in the shadow	- bits from the lowest level 
    
	value = ((dacBits / 32768.0) - 1) * 5.0;

#if 0
	printf( "\t  #####  slot %d pin %d  dacBits %d   dacValue %8.5f\n", slot, pin, dacBits, value );
#endif

    status = STISTATUS_OK;
    return status;
}

STISTATUS AwgHsbSetCompensationDacBits (UINT slot, UINT pin, AWGHSB_COMPDAC_TYPE dac, STEPREG bits)
{ 

    STISTATUS          status = STISTATUS_ERROR;
    StiAwgHsbShadow   *shadow;
    UINT               dacAdr;
 
    if (!ValidSlot(slot, "AwgHsbSetCompensationDacBits"))
    {
        FuncErrorMessage ("AwgHsbSetCompensationDacBits");
        return status; 
    }

    if (pin == AWGHSB_CHAN_DUAL)
    {
        status = AwgHsbSetCompensationDacBits(slot,AWGHSB_CHAN_1,dac, bits);
        if (status == STISTATUS_OK)
            status = AwgHsbSetCompensationDacBits(slot,AWGHSB_CHAN_2,dac, bits);
        return status;
    }

    if (dac == AWGHSB_COMPDAC_P)
        dacAdr =   AWGHSB_COMP_DAC_P_REG;
    else
        dacAdr =   AWGHSB_COMP_DAC_M_REG;

    AwgHsbWriteCpldRegister(slot,dacAdr + CPLD_ADR_OFFSET(pin), bits);

    shadow = AwgHsbGetShadow(slot);
    shadow->SetCompDacBits(pin,dac,bits);

    status = STISTATUS_OK;
    
    return status;
}
/*
static STISTATUS AwgHsbRestoreDspRegValues(UINT slot)
{
    STISTATUS        status = STISTATUS_ERROR;
    StiAwgHsbBoard  *board  = AwgHsbGetTestHeadBoard(slot);

    if (ValidAwgHsbSlot(slot))
    {
        for(UINT pin = AWGHSB_CHAN_1; pin <= AWGHSB_CHAN_2; pin++)
        {
            
           // USHORT dspdmaMode = board->GetShadowedRegister(AWGHSB_DSPDMA_MODE + DSPDMA_ADR_OFFSET(pin));
           // WriteRegister(slot, AWGHSB_DSPDMA_MODE + DSPDMA_ADR_OFFSET(pin), dspdmaMode);
            
        }
    }
    else
    {
        FuncErrorMessage ("AwgHsbRestoreDspRegValues");
    }

    return status;
}
*/

STISTATUS AwgHsbLoad16BitData(UINT slot,UINT pin, ULONG startAddress,ULONG numPoints,BOOL complex, USHORT *waveArray, UINT inc, BOOL isDiagnostic)
{
    //slot and pin should have already been checked by the calling routine
    STEPREG    regValue;

    Core::HWContext hwc; // Use a local HWContext to minimize restores needed, Loading is not possible in DataSequencer or DMAScatter operation.
    Core::Register &reg(hwc.getRegister());
    AwgRegBus &awgWriter(AwgRegBus::get(slot));
    reg.setRegisterBus(awgWriter.getBaseBus()); // For setup use the baseBus.

    if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
    {
        Cosmos::CpuTickTime stag;
        if((startAddress + numPoints) > AWGHSB_MEM_SIZE)
        {
            AwgHsbDriverError("AwgHsbLoad16BitData","Invalid Start Address, Length Combination 0x%x, %u",startAddress, numPoints);
            return STISTATUS_ERROR;
        }
        if(startAddress%4)
        {
            AwgHsbDriverError("AwgHsbLoad16BitData", "Invalid Loading Address: 0x%x - Valid Address Must be Modulo of 4", startAddress);
            return STISTATUS_ERROR;
        }
        if((numPoints % 4) != 0)
        {
            AwgHsbDriverError ("AwgHsbLoad16BitData", "Number of Samples Must be Multiple of 8 for Real Pattern and 4 for Complex Pattern");
            return STISTATUS_ERROR; 
        }
        STISTATUS sts = AwgHsbWait(slot, pin, 0.0005f); //time out after 500uS
        if(sts == STISTATUS_WARNING)
        {
            regValue = reg.read(AWGHSB_MEMDMA_STAT + MEMDMA_ADR_OFFSET(pin));
            AwgHsbDriverError("AwgHsbLoad16BitData", "AWGHSB Slot %d, Pin %d, 0x%x - The AwgHsb is Not Idle Before Loading Data", slot, pin, regValue);
            return sts;
        } 

        regValue = (STEPREG)((startAddress/4) & 0xffff);
        reg.write(AWGHSB_MEMDMA_ADDR_L + MEMDMA_ADR_OFFSET(pin), regValue );
        regValue = (STEPREG)((startAddress/4) >> 16) & 0xffff;
        reg.write(AWGHSB_MEMDMA_ADDR_H + MEMDMA_ADR_OFFSET(pin), regValue );

        regValue = (STEPREG)((numPoints/4 - 1) & 0xffff);
        reg.write(AWGHSB_MEMDMA_LEN_L + MEMDMA_ADR_OFFSET(pin), regValue);
        regValue = (STEPREG)(((numPoints/4 -1) >> 16) & 0xffff);
        reg.write(AWGHSB_MEMDMA_LEN_H + MEMDMA_ADR_OFFSET(pin), regValue);
        // Addr/len set, start the load process.
        reg.write(AWGHSB_MEMDMA_WR + MEMDMA_ADR_OFFSET(pin), 0x0000);

        AwgRegBus::DmaContext doIt(awgWriter, Raw16, numPoints, inc);
        reg.setRegisterBus(awgWriter.tracedSelf()); // Doing the DmaWrite, use writerBus.
        if (inc && (numPoints > 1)) {
            Cosmos::ConstArrayOfInt iarr((int*)waveArray, (numPoints+1)/2, false);
            reg.dmaWrite(AWGHSB_MEMPRT_DATA + MEMPRT_ADR_OFFSET(pin), iarr);
        }
        else {
            int idata = waveArray[0];
            Cosmos::ConstArrayOfInt iarr(&idata, 1, false);
            reg.dmaWrite(AWGHSB_MEMPRT_DATA + MEMPRT_ADR_OFFSET(pin), iarr);
        }
    }
    else
    {
        if(!isDiagnostic && ((numPoints % 8) != 0))
        {
            AwgHsbDriverError ("AwgHsbLoad16BitData", "Number of Samples Must be Multiple of 8 for Real Pattern and 4 for Complex Pattern");
            return STISTATUS_ERROR; 
        }
    
        reg.write(AWGHSB_MEM_FLOW + MEM_ADR_OFFSET(pin), BIF_MEM);
        // set-up data address
        regValue = (STEPREG)(startAddress & 0xffff); 
        reg.write(AWGHSB_MEM_ADDR_L + MEM_ADR_OFFSET(pin), regValue);
        regValue = (STEPREG)(startAddress >> 16) & 0xffff;
        reg.write(AWGHSB_MEM_ADDR_H + MEM_ADR_OFFSET(pin), regValue);
    
        AwgRegBus::DmaContext doIt(awgWriter, complex?IQ16:Raw16, numPoints, inc);
        reg.setRegisterBus(awgWriter.tracedSelf()); // Doing the DmaWrite, use writerBus.
        if (inc && (numPoints > 1)) {
            Cosmos::ConstArrayOfInt iarr((int*)waveArray, (numPoints+1)/2, false);
            reg.dmaWrite(AWGHSB_MEM_DATA_IH + MEMPRT_ADR_OFFSET(pin), iarr);
        }
        else {
            int idata = waveArray[0];
            Cosmos::ConstArrayOfInt iarr(&idata, 1, false);
            reg.dmaWrite(AWGHSB_MEM_DATA_IH + MEMPRT_ADR_OFFSET(pin), iarr);
        }
    }
    return STISTATUS_OK;
}

STISTATUS AwgHsbLoad32BitData(UINT slot,UINT pin, ULONG startAddress,ULONG numPoints,BOOL complex, ULONG *waveArray, UINT inc)
{

    if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
    {
        AwgHsbDriverError("AwgHsbLoad32BitData", "This API Doesnot Support Baseline Greater than 2 or SwgHsb");
        return STISTATUS_ERROR;
    }
    //slot and pin should have already been checked by the calling routine

    if((numPoints % 8) != 0)
    {
        AwgHsbDriverError ("AwgHsbLoad32BitData", "Number of Samples Must be Multiple of 8 for Real Pattern and 4 for Complex Pattern");
        return STISTATUS_ERROR; 
    }

    STEPREG  regValue;
    Core::HWContext hwc; // Use a local HWContext to minimize restores needed, Loading is not possible in DataSequencer or DMAScatter operation.
    Core::Register &reg(hwc.getRegister());
    AwgRegBus &awgWriter(AwgRegBus::get(slot));
    reg.setRegisterBus(awgWriter.getBaseBus()); // For setup use the baseBus.

    reg.write(AWGHSB_MEM_FLOW + MEM_ADR_OFFSET(pin), BIF_MEM);
    // set-up data address
    regValue = (STEPREG)(startAddress & 0xffff); 
    reg.write(AWGHSB_MEM_ADDR_L + MEM_ADR_OFFSET(pin), regValue);
    regValue = (STEPREG)(startAddress >> 16) & 0xffff;
    reg.write(AWGHSB_MEM_ADDR_H + MEM_ADR_OFFSET(pin), regValue);

    {
        AwgRegBus::DmaContext doIt(awgWriter, complex?IQ32:Raw32, numPoints, inc);
        reg.setRegisterBus(awgWriter.tracedSelf()); // Doing the DmaWrite, use writerBus.
        Cosmos::ConstArrayOfInt iarr((int*)waveArray, (inc?numPoints:1), false);
        reg.dmaWrite(AWGHSB_MEM_DATA_IH + MEMPRT_ADR_OFFSET(pin), iarr);
    }

    return STISTATUS_OK;
}

static BOOL AwgHsbGoodForBurst (UINT slot)
{
    BOOL burst = FALSE;
    if (GetBusType() == STEPBUS_2)
        burst = TRUE;
    return burst;
}

static void AwgHsbReadBurst (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray, BOOL complex, BOOL sixteenBits)
{   
    // Uses SB2 burst transfer
    STEPREG     regValue;

    if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
    {
        WriteRegister(slot, AWGHSB_MEM_FLOW + MEM_ADR_OFFSET(pin), BIF_MEM);
        regValue = 0; //complex32
        if(complex && sixteenBits)
            regValue = 1;//complex16
        else if(!complex && !sixteenBits)
            regValue = 2; //Real32
        else if(!complex && sixteenBits)
            regValue = 3; //Real16
        WriteRegister(slot, AWGHSB_BURST_TYPE, regValue); //per slot
      
        // set-up data address
        regValue = (STEPREG)(startAddress & 0xffff);
        WriteRegister (slot, MEM_ADR_OFFSET(pin) + AWGHSB_MEM_ADDR_L, regValue);
        regValue = (STEPREG)(startAddress >> 16) & 0xffff;
        WriteRegister (slot, MEM_ADR_OFFSET(pin) + AWGHSB_MEM_ADDR_H, regValue);
        
        // prepare to read only the low word
        regValue = pin - 1;
        WriteRegister (slot, AWGHSB_CTRL, regValue);
        // Burst length
        regValue = (STEPREG) (numPoints >> 16);
        WriteRegister(slot, AWGHSB_BD_BCNT_H, regValue);
        regValue = (STEPREG) (numPoints & 0xffff);
        WriteRegister(slot, AWGHSB_BD_BCNT_L, regValue);
    
        ReadBurst (slot, (MEM_ADR_OFFSET(pin) + AWGHSB_MEM_DATA_H), numPoints, waveArray);
    }
    else
    {
        if(startAddress%4)
         {
             AwgHsbDriverError("AwgHsbReadBurst", "Invalid Start Address: 0x%x - Valid Address Must be Modulo of 4",startAddress);
             return;
         }
         if(numPoints%4)
         {
             AwgHsbDriverError("AwgHsbReadBurst", "Invalid Number of Points: %d - Valid Number of Points Must be Modulo of 4",numPoints);
             return;
         }
         //ReadRegister (slot, AWGHSB_MEMDMA_STAT + MEMDMA_ADR_OFFSET(pin), &regValue);
         //if(regValue != 0x8000)
         //{
         //    AwgHsbDriverError("AwgHsbReadBurst", "DIGHSB Slot %d, Pin %d - Attemp to Read While the AwgHsb is not Idle 0x%x", slot, pin, regValue);
         //    return;
         //}
         regValue = (STEPREG)((numPoints/4 - 1) & 0xffff);
         WriteRegister (slot,AWGHSB_MEMDMA_LEN_L + MEMDMA_ADR_OFFSET(pin), regValue);
         regValue = (STEPREG)(((numPoints/4 -1) >> 16) & 0xffff);
         WriteRegister ( slot, AWGHSB_MEMDMA_LEN_H + MEMDMA_ADR_OFFSET(pin), regValue);
         // set-up data address
         regValue = (STEPREG)(startAddress/4 & 0xffff);
         WriteRegister (slot,AWGHSB_MEMDMA_ADDR_L + MEMDMA_ADR_OFFSET(pin), regValue );

         regValue = (STEPREG)(startAddress/4 >> 16) & 0xffff;
         WriteRegister ( slot,AWGHSB_MEMDMA_ADDR_H + MEMDMA_ADR_OFFSET(pin), regValue );
         WriteRegister(slot, AWGHSB_MEMDMA_RD + MEMDMA_ADR_OFFSET(pin), 0x0000);
         // Burst length
         regValue = (STEPREG) ((numPoints-1) >> 16);
         WriteRegister(slot, AWGHSB_BD_BCNT_H, regValue);
         regValue = (STEPREG) ((numPoints-1) & 0xffff);
         WriteRegister(slot, AWGHSB_BD_BCNT_L, regValue);
         ReadBurst (slot, AWGHSB_MEMPRT_DATA + MEMPRT_ADR_OFFSET(pin),numPoints, waveArray);

    }
}

static void AwgHsbReadBurstLoop16Bits (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray, BOOL complex)
{
    int blockSize;
    int pointsLeft = numPoints;
    USHORT* block = waveArray;
    while (pointsLeft)
    {
        blockSize = min (pointsLeft, (int)MAX_BURST_SAMPLES);
        pointsLeft -= blockSize;
        AwgHsbReadBurst (slot, pin,startAddress , blockSize, block, complex, TRUE);
        if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
            startAddress += blockSize;
        else
            startAddress += complex ? blockSize/2 : blockSize;
        block += blockSize;
    }
}

static void AwgHsbReadBurstLoop32Bits (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, ULONG *waveArray, BOOL complex)
{
    if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
    {
        AwgHsbDriverError("AwgHsbReadBurstLoop32Bits", "This API Doesnot Support Baseline Greater than 2 or SwgHsb");
        return;
    }   
    int blockSize;
    int pointsLeft = numPoints * 2;
    USHORT* block = (USHORT *)waveArray;
    while (pointsLeft)
    {
        blockSize = min (pointsLeft, (int)MAX_BURST_SAMPLES);
        pointsLeft -= blockSize;
        AwgHsbReadBurst (slot, pin, startAddress, blockSize, block, complex, FALSE);
        startAddress += complex ? blockSize/4 : blockSize/2;
        block += blockSize;
    }
}

void AwgHsbRead16BitBlock (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray, BOOL complex)
{  

    STEPREG regValue;
    STEPREG *waveArrayPtr = waveArray;

    if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
    {
        if(startAddress%4)
        {
            AwgHsbDriverError("AwgHsbRead16BitBlock", "Invalid Start Address: 0x%x - Valid Address Must be Modulo of 4",startAddress);
            return;
        }
        if(numPoints%4)
        {
            AwgHsbDriverError("AwgHsbRead16BitBlock", "Invalid Number of Points: %d - Valid Number of Points Must be Modulo of 4",numPoints);
            return ;
        }   
        WriteRegister(slot, AWGHSB_MEMDMA_SRC + MEMDMA_ADR_OFFSET(pin), BIF_MEM);

        // set-up data address
        regValue = (STEPREG)((startAddress/4) & 0xffff);
        WriteRegister (slot, AWGHSB_MEMDMA_ADDR_L + MEMDMA_ADR_OFFSET(pin), regValue );

        regValue = (STEPREG)(((startAddress/4) >> 16) & 0xffff);
        WriteRegister ( slot, AWGHSB_MEMDMA_ADDR_H + MEMDMA_ADR_OFFSET(pin), regValue );

        WriteRegister(slot, AWGHSB_MEMDMA_RD + MEMDMA_ADR_OFFSET(pin), 0x0000);
        for ( ULONG pnts = 0; pnts < numPoints; pnts++)
            ReadRegister(slot, AWGHSB_MEMPRT_DATA + MEMPRT_ADR_OFFSET(pin),waveArrayPtr++);
    }

    else
    {
        WriteRegister(slot, AWGHSB_MEM_FLOW + MEM_ADR_OFFSET(pin), BIF_MEM);

        // set-up data address
        regValue = (STEPREG)(startAddress & 0xffff);
        WriteRegister (slot, (MEM_ADR_OFFSET(pin) + AWGHSB_MEM_ADDR_L), regValue);

        regValue = (STEPREG)((startAddress >> 16) & 0xffff);
        WriteRegister (slot, (MEM_ADR_OFFSET(pin) + AWGHSB_MEM_ADDR_H), regValue);

        if(complex)
            numPoints /= 2; //half the number of iterations but for each of the iteration
                            //read 2 times - one for real and one for imaginary
        for ( ULONG pnts = 0; pnts < numPoints; pnts++)
        {
            ReadRegister(slot, AWGHSB_MEM_DATA_IH + MEM_ADR_OFFSET(pin),waveArrayPtr++);
            if(complex)
                ReadRegister(slot, AWGHSB_MEM_DATA_QH + MEM_ADR_OFFSET(pin),waveArrayPtr++); 
        }
    }
}

static void AwgHsbRead32BitBlock (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, ULONG *waveArray, BOOL complex)
{  

    if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
    {
        AwgHsbDriverError("AwgHsbRead32BitData", "This API Doesnot Support Baseline Greater than 2 or SwgHsb");
        return;
    }
    STEPREG regValue;
    USHORT  *dataPtr;

    dataPtr = (USHORT*)waveArray;
 
    WriteRegister(slot, AWGHSB_MEM_FLOW + MEM_ADR_OFFSET(pin), BIF_MEM);
    // set-up data address
    regValue = (STEPREG)(startAddress & 0xffff);
    WriteRegister (slot, (MEM_ADR_OFFSET(pin) + AWGHSB_MEM_ADDR_L), regValue);
    regValue = (STEPREG)((startAddress >> 16) & 0xffff);
    WriteRegister (slot, (MEM_ADR_OFFSET(pin) + AWGHSB_MEM_ADDR_H), regValue);
    if(complex)
        numPoints /= 2; //half the number of iterations but for each of the iteration
                        //read 2 times - one for real and one for imaginary
    for ( ULONG pnts = 0; pnts < numPoints; pnts++)
    {
        ReadRegister(slot, AWGHSB_MEM_DATA_IH + MEM_ADR_OFFSET(pin),dataPtr++);
        ReadRegister(slot, AWGHSB_MEM_DATA_IL + MEM_ADR_OFFSET(pin),dataPtr++);
        if(complex)
        {
            ReadRegister(slot, AWGHSB_MEM_DATA_QH + MEM_ADR_OFFSET(pin),dataPtr++); 
            ReadRegister(slot, AWGHSB_MEM_DATA_QL + MEM_ADR_OFFSET(pin),dataPtr++);
        }
    }

}

STISTATUS  AwgHsbRead16BitData(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray, BOOL complex)
{
    STISTATUS  status = STISTATUS_ERROR; 
    if (!ValidAwgHsbSlot(slot) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_2,"AwgHsbRead16BitData",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbRead16BitData");
        return status;
    }
    if (AwgHsbGoodForBurst(slot))
        AwgHsbReadBurstLoop16Bits (slot, pin, startAddress, numPoints, waveArray, complex);
    else
        AwgHsbRead16BitBlock (slot, pin, startAddress, numPoints, waveArray, complex);

    return STISTATUS_OK;
}

STISTATUS  AwgHsbRead32BitData(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, ULONG *waveArray, BOOL complex)
{

    if(AwgHsbGetVerNum(slot) > 2 || AwgHsbIsSwgHsb(slot))
    {
        AwgHsbDriverError("AwgHsbRead32BitData", "This API Doesnot Support Baseline Greater than 2 or SwgHsb");
        return STISTATUS_ERROR;
    }
    STISTATUS  status = STISTATUS_ERROR; 
    
    if (!ValidAwgHsbSlot(slot) ||
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_2,"AwgHsbRead32BitData",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbRead32BitData");
        return status;
    }
    if (AwgHsbGoodForBurst(slot))
        AwgHsbReadBurstLoop32Bits (slot, pin, startAddress, numPoints, waveArray, complex);
    else
        AwgHsbRead32BitBlock (slot, pin, startAddress, numPoints, waveArray, complex);
    SWAP_2_SHORTS_ARRAY(waveArray,numPoints);
    for(ULONG i = 0; i < numPoints; i++)
    	waveArray[i] = (waveArray[i] >> 14) & 0x3FFFF;
    return STISTATUS_OK; 
}

BOOL AwgHsbSyncShadow(UINT slot)
{

    USHORT	       memSts,seqSts,dspSts;
    StiAwgHsbShadow   *shadow;
    USHORT             state;
    UINT               pin;


    shadow = AwgHsbGetShadow(slot);

    for(pin = AWGHSB_CHAN_1; pin < AWGHSB_CHAN_DUAL; pin++)
    {
        if(AwgHsbGetVerNum(slot) <= 2 && !AwgHsbIsSwgHsb(slot))
        {
            ReadRegister (slot, AWGHSB_MEM_STATUS + MEM_ADR_OFFSET(pin), &memSts);
    
            state = (memSts & AWGHSB_STATE_MASK) >> 4;
            if(state == AWGHSB_STATE_ERROR)
            {
                AwgHsbDriverError("AwgHsbSyncShadow", "Invalid state!!!");
                return FALSE;
            }
        }
        else
        {
            
            ReadRegister (slot, AWGHSB_MEMDMA_STAT + MEMDMA_ADR_OFFSET(pin), &memSts);
            memSts &= 0xFFDF;
            ReadRegister (slot, AWGHSB_SEQDMA_STAT + SEQDMA_ADR_OFFSET(pin), &seqSts);
            ReadRegister (slot, AWGHSB_DSPDAT_STAT + DSPDAT_ADR_OFFSET(pin), &dspSts);
            state = AWGHSB_STATE_ERROR;
            if(memSts & 0x1078)
                state = AWGHSB_STATE_ERROR;
            else if(memSts == 0x8000 && seqSts == 0x6000 && (dspSts == 0x0000 || dspSts == 0x0004))
                state = AWGHSB_IDLE;
            else if(memSts != 0x8000 && ((seqSts & 0xF) != 0) && (dspSts & 0x3) == 0)
                state = AWGHSB_ARM;
            else if(dspSts & 0x3)
                state = AWGHSB_RUN;
        }
	shadow->SetState(pin, (AWGHSB_STATE)state);
        //update the numpoints for GDT
        StiAwgHsbBoard  *board =  AwgHsbGetTestHeadBoard(slot);
        AWGHSB_WAVEFORM_TYPE waveform;
        UINT idx = shadow->GetSelectedWaveform(pin);
        if(board->GetWaveform(pin, idx, waveform))
            shadow->SetSelectedNumPoints(pin, waveform.numPoints);
        //update sequencer flag for GDT
        USHORT val;
        AwgHsbReadSequencerFlag(slot, pin, &val);
        shadow->SetSeqFlag(pin, val);
    }
    return TRUE;
}

STISTATUS AwgHsbCloseRelay(UINT slot, UINT pin, STEPREG rlyControlReg, STEPREG relayBits)
{
    STISTATUS   status = STISTATUS_ERROR; 
    STEPREG     regVal;

     if (ValidAwgHsbSlot(slot) && 
         AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_2,"AwgHsbCloseRelay",STR_IDX_PIN))
    { 
        if(rlyControlReg < 512)
        {
            regVal = GetShadowedRegister(slot, rlyControlReg + CPLD_ADR_OFFSET(pin) + calculateFwOffset(slot,0,AWGHSB_CPLD_NEW_FW_OFFSET)); 
            regVal |= relayBits;
            AwgHsbWriteCpldRegister(slot, rlyControlReg + CPLD_ADR_OFFSET(pin), regVal);     
            status = STISTATUS_OK;
        }
        CloseALLPhxAdaptorRly (slot);//Close Abus and Cbus relays on the X_Adaptor(for PHX system)
    }
    return status;
}

STISTATUS AwgHsbOpenRelay(UINT slot, UINT pin, STEPREG rlyControlReg, STEPREG relayBits)
{
    STISTATUS   status = STISTATUS_ERROR; 
    STEPREG     regVal;

     if (ValidAwgHsbSlot(slot) && 
         AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_2,"AwgHsbOpenRelay",STR_IDX_PIN))
    { 
        if(rlyControlReg < 512)
        {
            regVal = GetShadowedRegister(slot, rlyControlReg + CPLD_ADR_OFFSET(pin) + calculateFwOffset(slot,0,AWGHSB_CPLD_NEW_FW_OFFSET)); 
            regVal &= ~relayBits;
            AwgHsbWriteCpldRegister(slot, rlyControlReg + CPLD_ADR_OFFSET(pin), regVal);     
            status = STISTATUS_OK;
        }
    }
    return status;
}

STISTATUS AwgHsbDumpAllRelaysInfo(UINT slot, UINT pin)
{
    STEPREG regVal;
    char    buff[2048];
    BOOL    rlyClosed = FALSE;

    if (!ValidSlot(slot, "AwgHsbDumpAllRelaysInfo") || 
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_DUAL,"AwgHsbEnableMarker",STR_IDX_PIN))
        return STISTATUS_ERROR;
       
#define RELAY(rly1,rly2)    pin == AWGHSB_CHAN_1 ? rly1 : rly2

    sprintf(buff,"Relay(s) Closed - slot %d chan %d\n", slot, pin);
    AwgHsbReadCpldRegister(slot, AWGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & AWGHSB_DUT_RLY_ALL)
    {
        strcat(buff,"AWGHSB_DUT_RLY            : ");
        if(regVal & AWGHSB_DUT_RLY_A_POS)
            strcat(buff, RELAY("K21 ","K105 "));
        if(regVal & AWGHSB_DUT_RLY_A_NEG)
            strcat(buff, RELAY("K23 ","K107 "));
        if(regVal & AWGHSB_DUT_RLY_REF_A)
            strcat(buff, RELAY("K45 ","K125 "));
        if(regVal & AWGHSB_DUT_RLY_B_POS)
            strcat(buff, RELAY("K17 ","K102 "));
        if(regVal & AWGHSB_DUT_RLY_B_NEG)
            strcat(buff, RELAY("K25 ","K109 "));
        if(regVal & AWGHSB_DUT_RLY_REF_B)
            strcat(buff, RELAY("K48 ","K126 "));
        if(regVal & AWGHSB_DUT_RLY_ACBUS_POS)
            strcat(buff, RELAY("K8 ","K92 "));
        if(regVal & AWGHSB_DUT_RLY_ACBUS_NEG)
            strcat(buff, RELAY("K35 ","K120 "));
        strcat(buff, "\n"); 
        rlyClosed = TRUE;
    }
    AwgHsbReadCpldRegister(slot, AWGHSB_AC_SENSE_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & AWGHSB_AC_SENSE_RLY_ALL)
    {
        strcat(buff,"AWGHSB_AC_SENSE_RLY       : ");
        if(regVal & AWGHSB_AC_SENSE_RLY_ABUS2_ABUS1)
            strcat(buff, "K135 ");
        if(regVal & AWGHSB_AC_SENSE_RLY_ABUS4_ABUS3)
            strcat(buff, "K43 ");
        if(regVal & AWGHSB_AC_SENSE_RLY_CAL_SH_FH)
            strcat(buff, "K129 ");
        if(regVal & AWGHSB_AC_SENSE_RLY_CAL_SL_FL)
            strcat(buff, "K52 ");
        if(regVal & AWGHSB_AC_SENSE_RLY_CAL_FL_GND)
            strcat(buff,"K138 ");
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    AwgHsbReadCpldRegister(slot, AWGHSB_ABUS_CAL_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & AWGHSB_ABUS_CAL_RLY_ALL)
    {
        strcat(buff,"AWGHSB_ABUS_CAL_RLY       : ");
        if(regVal & AWGHSB_ABUS_CAL_RLY_ABUS1_POS)
            strcat(buff, RELAY("K9 ","K91 "));
        if(regVal & AWGHSB_ABUS_CAL_RLY_ABUS3_NEG)
            strcat(buff, RELAY("K36 ","K106 "));
        if(regVal & AWGHSB_ABUS_CAL_RLY_FH_POS)
            strcat(buff, RELAY("K18 ","K101 "));
        if(regVal & AWGHSB_ABUS_CAL_RLY_FH_NEG)
            strcat(buff, RELAY("K26 ","K108 "));
        if(regVal & AWGHSB_ABUS_CAL_RLY_FL_NEG)
            strcat(buff, RELAY("K24 ","K119 "));
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    AwgHsbReadCpldRegister(slot,  AWGHSB_SRC_OFFSET_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & AWGHSB_SRC_OFFSET_RLY_ALL)
    {
        strcat(buff,"AWGHSB_SRC_OFFSET_RLY     : ");
        if(regVal & AWGHSB_SRC_OFFSET_RLY_INT_REF)
            strcat(buff, RELAY("K32 ","K114 "));
        if(regVal & AWGHSB_SRC_OFFSET_RLY_DUT_REF)
            strcat(buff, RELAY("K42 ","K66 "));
        if(regVal & AWGHSB_SRC_OFFSET_RLY_ABUS)
            strcat(buff, RELAY("K13 ","K100 "));
        if(regVal & AWGHSB_SRC_OFFSET_RLY_GND)
            strcat(buff, RELAY("K6 ","K86 "));
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    
    AwgHsbReadCpldRegister(slot, AWGHSB_ATTEN_1_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & AWGHSB_ATTEN_IN_RLY_ALL)
    {
        strcat(buff,"AWGHSB_ATTEN_IN_RLY       : ");
        if(regVal & AWGHSB_ATTEN_IN_RLY_6DB_POS_IN)
            strcat(buff, RELAY("K50 ","K131 "));
        if(regVal & AWGHSB_ATTEN_IN_RLY_6DB_POS_OUT)
            strcat(buff, RELAY("K58 ","K146 "));
        if(regVal & AWGHSB_ATTEN_IN_RLY_6DB_POS_BYPASS)
            strcat(buff, RELAY("K54 ","K147 "));
        if(regVal & AWGHSB_ATTEN_IN_RLY_6DB_NEG_IN)
            strcat(buff, RELAY("K47 ","K134 "));
        if(regVal & AWGHSB_ATTEN_IN_RLY_6DB_NEG_OUT)
            strcat(buff, RELAY("K62 ","K144 "));
        if(regVal & AWGHSB_ATTEN_IN_RLY_6DB_NEG_BYPASS)
            strcat(buff, RELAY("K65 ","K128 "));
        if(regVal & AWGHSB_ATTEN_IN_RLY_3DB_POS_IN)
            strcat(buff, RELAY("K51 ","K140 "));
        if(regVal & AWGHSB_ATTEN_IN_RLY_3DB_POS_OUT)
            strcat(buff, RELAY("K60 ","K133 "));
        if(regVal & AWGHSB_ATTEN_IN_RLY_3DB_POS_BYPASS)
            strcat(buff, RELAY("K53 ","K132 "));
        if(regVal & AWGHSB_ATTEN_IN_RLY_3DB_NEG_IN)
            strcat(buff, RELAY("K61 ","K139 "));
        if(regVal & AWGHSB_ATTEN_IN_RLY_3DB_NEG_OUT)
            strcat(buff, RELAY("K49 ","K137 "));
        if(regVal & AWGHSB_ATTEN_IN_RLY_3DB_NEG_BYPASS)
            strcat(buff, RELAY("K57 ","K141 "));
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    AwgHsbReadCpldRegister(slot, AWGHSB_ATTEN_2_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & AWGHSB_ATTEN_OUT_RLY_ALL)
    {
        strcat(buff,"AWGHSB_ATTEN_OUT_RLY      : ");
        if(regVal & AWGHSB_ATTEN_OUT_RLY_6DB_POS_IN)
            strcat(buff, RELAY("K34 ","K95 "));
        if(regVal & AWGHSB_ATTEN_OUT_RLY_6DB_POS_OUT)
            strcat(buff, RELAY("K1 ","K121 "));
        if(regVal & AWGHSB_ATTEN_OUT_RLY_6DB_NEG_IN)
            strcat(buff, RELAY("K16 ","K90 "));
        if(regVal & AWGHSB_ATTEN_OUT_RLY_6DB_NEG_OUT)
            strcat(buff, RELAY("K19 ","K98 "));
        if(regVal & AWGHSB_ATTEN_OUT_RLY_6DB_POS_BYPASS)
            strcat(buff, RELAY("K7 ","K96 "));
        if(regVal & AWGHSB_ATTEN_OUT_RLY_6DB_NEG_BYPASS)
            strcat(buff, RELAY("K30 ","K93 "));
        if(regVal & AWGHSB_ATTEN_OUT_RLY_3DB_POS_IN)
            strcat(buff, RELAY("K29 ","K88 "));
        if(regVal & AWGHSB_ATTEN_OUT_RLY_3DB_POS_OUT)
            strcat(buff, RELAY("K20 ","K118 "));
        if(regVal & AWGHSB_ATTEN_OUT_RLY_3DB_NEG_IN)
            strcat(buff, RELAY("K12 ","K67 "));
        if(regVal & AWGHSB_ATTEN_OUT_RLY_3DB_NEG_OUT)
            strcat(buff, RELAY("K10 ","K110 "));
        if(regVal & AWGHSB_ATTEN_OUT_RLY_3DB_POS_BYPASS)
            strcat(buff, RELAY("K33 ","K87 "));
        if(regVal & AWGHSB_ATTEN_OUT_RLY_3DB_NEG_BYPASS)
            strcat(buff, RELAY("K11 ","K116 "));
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    AwgHsbReadCpldRegister(slot, AWGHSB_ATTEN_3_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & AWGHSB_ATTEN_USER_OUT_RLY_ALL)
    {
        strcat(buff,"AWGHSB_ATTEN_USER_OUT_RLY : ");
        if(regVal & AWGHSB_ATTEN_USER_OUT_RLY_6DB_IN)
            strcat(buff, RELAY("K27 ","K103 "));
        if(regVal & AWGHSB_ATTEN_USER_OUT_RLY_6DB_OUT)
            strcat(buff, RELAY("K41 ","K115 "));
        if(regVal & AWGHSB_ATTEN_USER_OUT_RLY_6DB_BYPASS)
            strcat(buff, RELAY("K14 ","K113 "));
        if(regVal & AWGHSB_ATTEN_USER_OUT_RLY_3DB_IN)
            strcat(buff, RELAY("K44 ","K112 "));
        if(regVal & AWGHSB_ATTEN_USER_OUT_RLY_3DB_OUT)
            strcat(buff, RELAY("K4 ","K89 "));
        if(regVal & AWGHSB_ATTEN_USER_OUT_RLY_3DB_BYPASS)
            strcat(buff, RELAY("K37 ","K123 "));
        
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    AwgHsbReadCpldRegister(slot, AWGHSB_ATTEN_4_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & AWGHSB_ATTEN_SYS_OUT_RLY_ALL)
    {
        strcat(buff,"AWGHSB_ATTEN_SYS_OUT_RLY  : ");
        if(regVal & AWGHSB_ATTEN_SYS_OUT_RLY_6DB_IN)
            strcat(buff, RELAY("K2 ","K127 "));
        if(regVal & AWGHSB_ATTEN_SYS_OUT_RLY_6DB_OUT)
            strcat(buff, RELAY("K38 ","K84 "));
        if(regVal & AWGHSB_ATTEN_SYS_OUT_RLY_6DB_BYPASS)
            strcat(buff, RELAY("K5 ","K111 "));
        if(regVal & AWGHSB_ATTEN_SYS_OUT_RLY_3DB_IN)
            strcat(buff, RELAY("K46 ","K122 "));
        if(regVal & AWGHSB_ATTEN_SYS_OUT_RLY_3DB_OUT)
            strcat(buff, RELAY("K31 ","K99 "));
        if(regVal & AWGHSB_ATTEN_SYS_OUT_RLY_3DB_BYPASS)
            strcat(buff, RELAY("K39 ","K194 "));
        
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    AwgHsbReadCpldRegister(slot, AWGHSB_COAX_SEL_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & AWGHSB_COAX_SEL_RLY_ALL)
    {
        strcat(buff,"AWGHSB_COAX_SEL_RLY       : ");
        if(regVal & AWGHSB_COAX_SEL_RLY_USER_ABUS)
            strcat(buff, RELAY("K3 ","K85 "));
        if(regVal & AWGHSB_COAX_SEL_RLY_SYS_ABUS)
            strcat(buff, RELAY("K15 ","K124 "));
        if(regVal & AWGHSB_COAX_SEL_RLY_SYS_OUT)
            strcat(buff, RELAY("K22 ","K97 "));
        if(regVal & AWGHSB_COAX_SEL_RLY_SYS_CAL)
            strcat(buff, RELAY("K59 ","K143 "));
        
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    AwgHsbReadCpldRegister(slot,AWGHSB_COMP_SEL_RLY  + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & AWGHSB_COMP_RLY_ALL)
    {
        strcat(buff,"AWGHSB_COMP_RLY           : ");
        if(regVal & AWGHSB_COMP_RLY_DAC_POS)
            strcat(buff, RELAY("K56 ","K136 "));
        if(regVal & AWGHSB_COMP_RLY_GND_POS)
            strcat(buff, RELAY("K63 ","K130 "));
        if(regVal & AWGHSB_COMP_RLY_DAC_NEG)
            strcat(buff, RELAY("K64 ","K142 "));
        if(regVal & AWGHSB_COMP_RLY_GND_NEG)
            strcat(buff, RELAY("K55 ","K145 "));
        if(regVal & AWGHSB_COMP_RLY_50_OHM_POS)
            strcat(buff, RELAY("K40 ","K104 "));
        if(regVal & AWGHSB_COMP_RLY_50_OHM_NEG)
            strcat(buff, RELAY("K28 ","K117 "));
        
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    AwgHsbReadCpldRegister(slot, AWGHSB_FILTER_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & AWGHSB_FILTER_RLY_ALL)
    {
        strcat(buff,"AWGHSB_FILTER_RLY         : ");
        if(regVal & AWGHSB_FILTER_RLY_50MHZ_IN_POS)
            strcat(buff, RELAY("K70 ","K153 "));
        if(regVal & AWGHSB_FILTER_RLY_50MHZ_OUT_POS)
            strcat(buff, RELAY("K71 ","K152 "));
        if(regVal & AWGHSB_FILTER_RLY_50MHZ_IN_NEG)
            strcat(buff, RELAY("K68 ","K155 "));
        if(regVal & AWGHSB_FILTER_RLY_50MHZ_OUT_NEG)
            strcat(buff, RELAY("K69 ","K154 "));
        if(regVal & AWGHSB_FILTER_RLY_70MHZ_IN_POS)
            strcat(buff, RELAY("K72 ","K161 "));
        if(regVal & AWGHSB_FILTER_RLY_70MHZ_OUT_POS)
            strcat(buff, RELAY("K73 ","K160 "));
        if(regVal & AWGHSB_FILTER_RLY_70MHZ_IN_NEG)
            strcat(buff, RELAY("K74 ","K163 "));
        if(regVal & AWGHSB_FILTER_RLY_70MHZ_OUT_NEG)
            strcat(buff, RELAY("K75 ","K162 "));
        if(regVal & AWGHSB_FILTER_RLY_100MHZ_IN_POS)
            strcat(buff, RELAY("K78 ","K159 "));
        if(regVal & AWGHSB_FILTER_RLY_100MHZ_OUT_POS)
            strcat(buff, RELAY("K79 ","K158 "));
        if(regVal & AWGHSB_FILTER_RLY_100MHZ_IN_NEG)
            strcat(buff, RELAY("K76 ","K157 "));
        if(regVal & AWGHSB_FILTER_RLY_100MHZ_OUT_NEG)
            strcat(buff, RELAY("K77 ","K156 "));
        if(regVal & AWGHSB_FILTER_RLY_BYPASS_IN_POS)
            strcat(buff, RELAY("K80 ","K167 "));
        if(regVal & AWGHSB_FILTER_RLY_BYPASS_OUT_POS)
            strcat(buff, RELAY("K81 ","K166 "));
        if(regVal & AWGHSB_FILTER_RLY_BYPASS_IN_NEG)
            strcat(buff, RELAY("K82 ","K165 "));
        if(regVal & AWGHSB_FILTER_RLY_BYPASS_OUT_NEG)
            strcat(buff, RELAY("K83 ","K164 "));
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    
    strcat(buff,"\0"); 
    if(!rlyClosed)
        sprintf(buff,"slot %d chan %d: All relays are open\n", slot,pin);
    TraceDriver(buff);
    return STISTATUS_OK;
}

static const AwgHsbChannelState& GetChannelHsState (UINT slot, UINT channel)
{
    StiAwgHsbBoard* board = AwgHsbGetTestHeadBoard(slot);
    return board->GetShadow().GetChannel(channel);
}
/*
static void GoToCoaxRelays (UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    StiAwgHsbShadow  *shadow = AwgHsbGetShadow(slot);
    shadow->SetGdtRelay(pin,AWGHSB_USER_COAX_RELAY,storedState.gdtRelays[AWGHSB_USER_COAX_RELAY]);
    shadow->SetGdtRelay(pin,AWGHSB_SYS_COAX_RELAY,storedState.gdtRelays[AWGHSB_SYS_COAX_RELAY]);
    shadow->SetGdtRelay(pin,AWGHSB_CAL_COAX_RELAY,storedState.gdtRelays[AWGHSB_CAL_COAX_RELAY]);
}
*/
static void GoToConnect (UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    //StiAwgHsbShadow  *shadow = AwgHsbGetShadow(slot);
    //shadow->SetGdtRelay(pin, AWGHSB_DUT_COAX_RELAY,storedState.gdtRelays[AWGHSB_DUT_COAX_RELAY]);
    if (storedState.connection  != hardwareState.connection ||
        storedState.range       != hardwareState.range      ||
        storedState.filter      != hardwareState.filter     ||
        storedState.reference   != hardwareState.reference  ||
        storedState.gdtRelays[AWGHSB_USER_COAX_RELAY]   != hardwareState.gdtRelays[AWGHSB_USER_COAX_RELAY] ||
        storedState.gdtRelays[AWGHSB_SYS_COAX_RELAY]    != hardwareState.gdtRelays[AWGHSB_SYS_COAX_RELAY]  ||
        storedState.gdtRelays[AWGHSB_CAL_COAX_RELAY]    !=hardwareState.gdtRelays[AWGHSB_CAL_COAX_RELAY])
    {
        BOOL externalOffset,sysCoax,usrCoax,calCoax;
        externalOffset=sysCoax=usrCoax=calCoax=FALSE;
        if(storedState.reference == AWGHSB_OFFSET_DUT_A || storedState.reference == AWGHSB_OFFSET_DUT_B)
            externalOffset = TRUE;
        if(storedState.gdtRelays[AWGHSB_USER_COAX_RELAY] == AWGHSB_RELAY_CLOSE)
            usrCoax = TRUE;
        if(storedState.gdtRelays[AWGHSB_SYS_COAX_RELAY] == AWGHSB_RELAY_CLOSE)
            sysCoax = TRUE;
        if(storedState.gdtRelays[AWGHSB_CAL_COAX_RELAY] == AWGHSB_RELAY_CLOSE)
            calCoax = TRUE;

        AWGHSB_FILTER filter = AWGHSB_FILTER_NO_CHANGE;
        if(storedState.filter != AWGHSB_FILTER_NONE)
            filter = storedState.filter;

        AWGHSB_CONN_TYPE conn = storedState.connection;
        if(conn >= AWGHSB_CONN_COAX_SYS && conn <= AWGHSB_CONN_COAX_CAL)
           conn =  AWGHSB_CONN_NONE;
        if(conn == AWGHSB_CONN_NONE)
        {
            if(sysCoax)
                conn = AWGHSB_CONN_COAX_SYS;
            else if(usrCoax)
                conn = AWGHSB_CONN_COAX_USER;
            else if(calCoax)
                conn = AWGHSB_CONN_COAX_CAL;
        }
        AwgHsbConnect(slot, pin, conn, storedState.range, filter, externalOffset,usrCoax,sysCoax, calCoax);
    }
}
static void GoToPatternGain  (UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.patternGain != hardwareState.patternGain)
        AwgHsbSetPatternGain(slot, pin, storedState.patternGain);  
}
static void GoToInvertQ  (UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.invertQ != hardwareState.invertQ)
        AwgHsbSetUpconverterQ(slot, pin, storedState.invertQ);  
}

static void GoToOffsetReference (UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);

    if (storedState.reference  != hardwareState.reference ||
        storedState.offsetDac  != hardwareState.offsetDac)
        AwgHsbSetOffsetReference(slot, pin, storedState.reference, storedState.offsetDac);
}
static void GoToLoFrequency(UINT slot,UINT pin, const AwgHsbChannelState& storedState)
{
    const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    if(storedState.loFrequency > 0.0)
    {
        AwgHsbEnableDUC(slot, pin);
        if(storedState.loFrequency != hardwareState.loFrequency)
        {
            StiAwgHsbShadow  *shadow = AwgHsbGetShadow(slot);
            double adcRate = shadow->GetClockFreq();
            AwgHsbSetLoFrequency(slot, pin, storedState.loFrequency, adcRate);
        }
    }
    else
        AwgHsbDisableDUC(slot,pin);
}
static void GoToSampleRateMode (UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    //const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    StiAwgHsbShadow  *shadow = AwgHsbGetShadow(slot);
    shadow->SetSampleRateModeFlag(storedState.sampleRateModeFlag);
}
static void GoToWaveformOffset(UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    //const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    StiAwgHsbShadow  *shadow = AwgHsbGetShadow(slot);
    shadow->SetWaveformOffset(pin, storedState.waveformOffset);
}
static void GoToSelectedWaveform(UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    //const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    StiAwgHsbShadow  *shadow = AwgHsbGetShadow(slot);
    shadow->SetSelectedWaveform(pin, storedState.selectedWaveform);
    StiAwgHsbBoard  *board =  AwgHsbGetTestHeadBoard(slot);
    AWGHSB_WAVEFORM_TYPE waveform;
    if(board->GetWaveform(pin, storedState.selectedWaveform, waveform))
        shadow->SetSelectedNumPoints(pin, waveform.numPoints);
}
static void GoToSelectedClearMarker(UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    //const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    StiAwgHsbShadow  *shadow = AwgHsbGetShadow(slot);
    shadow->SetSelectedClearMarker(pin, storedState.selectedClearMarker); 
    shadow->SetClearMarkerName(pin, storedState.clearMarkerName);
}
static void GoToHoldLastValue(UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    //const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    StiAwgHsbShadow  *shadow = AwgHsbGetShadow(slot);
    shadow->SetHoldLastValFlag(pin, storedState.holdLastValFlag);
}

static void GoToSampleRate (UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    
    const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.sampleRate != hardwareState.sampleRate)
        AwgHsbSetSampleRate(slot, AWGHSB_CLKSEL_DDS, storedState.sampleRate,storedState.sampleRateModeFlag);
    else
    {
        if(storedState.clockFreq != hardwareState.clockFreq || storedState.interpolationRatio != hardwareState.interpolationRatio)
        {
            if(storedState.clockFreq != hardwareState.clockFreq)
                AwgHsbSetClock(slot, AWGHSB_CLKSEL_DDS, storedState.clockFreq);
            if(storedState.interpolationRatio != hardwareState.interpolationRatio)
                AwgHsbSetInterpolationRatio(slot, pin, storedState.interpolationRatio);
            if(storedState.interpolationRatio != 0)
            {
                StiAwgHsbShadow  *shadow = AwgHsbGetShadow(slot);
                shadow->SetSampleRate(pin,storedState.clockFreq/storedState.interpolationRatio);
            }
        }
    }
}
static void GoToSelectClock    (UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.sampleClock != hardwareState.sampleClock)
        AwgHsbSelectClock(slot, storedState.sampleClock);  
}

static void GoToClockMode    (UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    //const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    if(storedState.clockMode == TRUE)
        AwgHsbEnablePointClockDivider(slot, pin);
    else
        AwgHsbDisablePointClockDivider(slot, pin);
}
static void GoToExtendedMode    (UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    //const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    if(storedState.extendedModeFlag == TRUE)
        AwgHsbEnableExtendedMode(slot, pin);
    else
        AwgHsbDisableExtendedMode(slot, pin);
}
static void GoToMarkerCon (UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    //StiAwgHsbShadow  *shadow = AwgHsbGetShadow(slot);
    if (storedState.markerLine != hardwareState.markerLine)
    {
        if(storedState.markerLine == SYNCBUS_LINE_DISABLED)
            AwgHsbDisconnectMarker(slot, pin);
        else
            AwgHsbConnectMarker(slot, pin, storedState.markerLine);
    }
}
static void GoToSyncCon (UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    StiAwgHsbShadow  *shadow = AwgHsbGetShadow(slot);
    if (storedState.syncCon[AWGHSB_SYNC_START] != hardwareState.syncCon[AWGHSB_SYNC_START])
    {
        if(storedState.syncCon[AWGHSB_SYNC_START] == SYNCBUS_LINE_DISABLED)
        {
            AwgHsbDisconnectSyncTrigger(slot, pin, AWGHSB_SYNC_START);
            shadow->SetTrigger(pin, AWGHSB_START_MUX, AWGHSB_TRIGGER_CPU);
        }
        else
        {
            AwgHsbConnectSyncTrigger(slot, pin, AWGHSB_SYNC_START, storedState.syncCon[AWGHSB_SYNC_START]);
            shadow->SetTrigger(pin, AWGHSB_START_MUX, AWGHSB_TRIGGER_SYNC);
        }
    }
    if (storedState.syncCon[AWGHSB_SYNC_STOP] != hardwareState.syncCon[AWGHSB_SYNC_STOP])
    {
        if(storedState.syncCon[AWGHSB_SYNC_STOP] == SYNCBUS_LINE_DISABLED)
        {
            AwgHsbDisconnectSyncTrigger(slot, pin, AWGHSB_SYNC_STOP);
            shadow->SetTrigger(pin, AWGHSB_STOP_MUX, AWGHSB_TRIGGER_CPU);
        }
        else
        {
            AwgHsbConnectSyncTrigger(slot, pin, AWGHSB_SYNC_STOP, storedState.syncCon[AWGHSB_SYNC_STOP]);
            shadow->SetTrigger(pin, AWGHSB_STOP_MUX, AWGHSB_TRIGGER_SYNC);
        }
    }
    if (storedState.syncCon[AWGHSB_SYNC_SINGLESTEP] != hardwareState.syncCon[AWGHSB_SYNC_SINGLESTEP])
    {
        if(storedState.syncCon[AWGHSB_SYNC_SINGLESTEP] == SYNCBUS_LINE_DISABLED)
        {
            AwgHsbDisconnectSyncTrigger(slot, pin, AWGHSB_SYNC_SINGLESTEP);
            shadow->SetTrigger(pin, AWGHSB_TRIG_MUX, AWGHSB_TRIGGER_CPU);
        }
        else
        {
            AwgHsbConnectSyncTrigger(slot, pin, AWGHSB_SYNC_SINGLESTEP, storedState.syncCon[AWGHSB_SYNC_SINGLESTEP]);
            shadow->SetTrigger(pin, AWGHSB_TRIG_MUX, AWGHSB_TRIGGER_SYNC);
        }
    }
    if (storedState.syncCon[AWGHSB_SYNC_NEXT] != hardwareState.syncCon[AWGHSB_SYNC_NEXT])
    {
        if(storedState.syncCon[AWGHSB_SYNC_NEXT] == SYNCBUS_LINE_DISABLED)
            AwgHsbDisconnectSyncTrigger(slot, pin, AWGHSB_SYNC_NEXT);
        else
            AwgHsbConnectSyncTrigger(slot, pin, AWGHSB_SYNC_NEXT, storedState.syncCon[AWGHSB_SYNC_NEXT]);
    }

}
static void GoToTrigger(UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    StiAwgHsbShadow  *shadow = AwgHsbGetShadow(slot);
    shadow->SetTrigger(pin, AWGHSB_START_MUX, storedState.trigger[AWGHSB_START_MUX]);
    shadow->SetTrigger(pin, AWGHSB_TRIG_MUX, storedState.trigger[AWGHSB_TRIG_MUX]);
}
static void GoToGenerateSinewave(UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    StiAwgHsbShadow  *shadow = AwgHsbGetShadow(slot);
    shadow->SetSineFreq(pin,storedState.sineFreq);
    shadow->SetSinePhase(pin,storedState.sinePhase);
}
static void GoToDcOnStop(UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.dcOnStopVal != hardwareState.dcOnStopVal)
        AwgHsbSetStaticDcOnStop(slot, pin, static_cast<float>(storedState.dcOnStopVal));
}
static void GoToStaticDc(UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    StiAwgHsbShadow  *shadow = AwgHsbGetShadow(slot);
    shadow->SetStaticDc(pin,storedState.staticDc); 
}
static void GoToSeqFlag(UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.seqFlag != hardwareState.seqFlag)
        AwgHsbSetSequencerFlags(slot, pin, storedState.seqFlag);
    else
    {
        USHORT flag;
        AwgHsbReadSequencerFlag(slot, pin, &flag);
        StiAwgHsbShadow  *shadow = AwgHsbGetShadow(slot);
        shadow->SetSeqFlag(pin, flag);
    }
}
void AwgHsbGdtStart (UINT slot, UINT pin, const AwgHsbChannelState& editState)
{
    const AwgHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    BOOL triggered = FALSE;
    BOOL singlestep = FALSE;

    if (editState.trigger[AWGHSB_START_MUX] == AWGHSB_TRIGGER_SYNC)
        triggered = TRUE;
    if (editState.trigger[AWGHSB_TRIG_MUX] == AWGHSB_TRIGGER_SYNC)
        singlestep = TRUE;

    if (editState.syncCon[AWGHSB_SYNC_STOP] != hardwareState.syncCon[AWGHSB_SYNC_STOP])
        AwgHsbConnectSyncTrigger(slot, pin, AWGHSB_SYNC_STOP, editState.syncCon[AWGHSB_SYNC_STOP]);
    if (editState.syncCon[AWGHSB_SYNC_SINGLESTEP] != hardwareState.syncCon[AWGHSB_SYNC_SINGLESTEP])
        AwgHsbConnectSyncTrigger(slot, pin, AWGHSB_SYNC_SINGLESTEP, editState.syncCon[AWGHSB_SYNC_SINGLESTEP]);
    
    StiAwgHsbBoard  *board =  AwgHsbGetTestHeadBoard(slot);
    int wfCount = board->GetWaveformCount(pin);
    if(editState.selectedWaveform < wfCount)
    {
        AWGHSB_WAVEFORM_TYPE waveform;
        board->GetWaveform(pin, editState.selectedWaveform, waveform);
        AwgHsbStartByName(slot, pin, waveform.name,0,editState.waveformOffset,editState.loopCount, triggered, singlestep);
    }
    else
    {
        AWGHSB_SEQUENCE_TYPE sequence;
        UINT item = editState.selectedWaveform - wfCount;
        board->GetSequence(pin, item, sequence);
        AwgHsbStartSequencer(slot, pin, sequence.name,editState.waveformOffset,triggered, FALSE);
    }
}
STISTATUS AwgHsbGotoStoredState (UINT slot, UINT pin, const AwgHsbChannelState& storedState)
{
    STISTATUS   status = STISTATUS_OK;
    if (!ValidAwgHsbSlot(slot) || 
        !AwgHsbValueInRange((AWGHSB_CHAN)pin,AWGHSB_CHAN_1,AWGHSB_CHAN_2,"AwgHsbGotoStoredState",STR_IDX_PIN))
    {
        FuncErrorMessage ("AwgHsbGotoStoredState");
        return STISTATUS_ERROR;
    }
   // GoToCoaxRelays(slot, pin, storedState);
    GoToConnect   (slot, pin, storedState);
    GoToOffsetReference (slot, pin, storedState);
    if(storedState.sampleClock == AWGHSB_CLKSEL_DDS)
    {
        GoToSelectClock(slot, pin, storedState);
        GoToSampleRateMode(slot,pin,storedState);
        GoToExtendedMode(slot, pin, storedState);
        GoToSampleRate(slot, pin, storedState);
        GoToClockMode(slot, pin, storedState);
        GoToLoFrequency(slot,pin, storedState);   
    }
    GoToSyncCon(slot, pin, storedState);
    GoToMarkerCon(slot, pin, storedState);
    GoToTrigger(slot, pin, storedState);
    GoToPatternGain(slot, pin, storedState);
    GoToInvertQ(slot, pin, storedState);
    GoToSelectedWaveform(slot,pin,storedState);
    GoToSelectedClearMarker(slot,pin,storedState);
    GoToWaveformOffset(slot,pin,storedState);
    GoToGenerateSinewave(slot,pin,storedState);
    GoToHoldLastValue(slot,pin,storedState);
    GoToDcOnStop(slot,pin,storedState);
    GoToStaticDc(slot,pin,storedState);
    GoToSeqFlag(slot, pin,storedState);
    return status;
}

static void SetTestState (UINT slot, UINT pin, AwgHsbChannelState* testState)
{
    StiAwgHsbBoard* board = AwgHsbGetTestHeadBoard(slot);
    if (board)
        board->GetShadowPtr()->SetTestState (pin, testState);
}

STISTATUS AwgHsbTestAndUpdateState (UINT slot, UINT pin, AwgHsbChannelState& testState)
{
    STISTATUS status = STISTATUS_OK;
//    pin  = ValidDigHsbPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        SuppressRegisterIO (TRUE);
        SetTestState (slot, pin, &testState);
        BOOL external_offset = FALSE;
        if(testState.reference == AWGHSB_OFFSET_DUT_A || testState.reference == AWGHSB_OFFSET_DUT_B)
            external_offset = TRUE;
        AwgHsbConnect(slot, pin, testState.connection, testState.range, testState.filter,external_offset,testState.usrCoaxConnected,testState.sysCoaxConnected,testState.calCoaxConnected);
        AwgHsbSetOffsetReference(slot, pin, testState.reference, testState.offsetDac);
        AwgHsbSetSampleRate (slot, AWGHSB_CLKSEL_DDS, testState.sampleRate,testState.sampleRateModeFlag);

        SetTestState (slot, pin, NULL);
        SuppressRegisterIO (FALSE);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE19));
        status = STISTATUS_ERROR;
    }
    return status;
}


        
