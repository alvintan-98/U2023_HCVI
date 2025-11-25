// ***************************************************************************** 
// XS_WFCompiler.cpp

#include "XS_WFCompiler.h"
#include "UTLDigitalSupport.h"
#include <stdexcept>

using namespace std;
using namespace XS;
using namespace UTL;
using namespace LTXC;

// ***************************************************************************** 
// Support data

static MSDValidAlias MSDAliasLU[] = {
// Data Dir                                       Source                                     Event                     EventName               Input   Output  Bidir   KA      0or1    Data    PSelect
// ---- ------------------------------------      --------------------------------------     ---------------------     --------------          ------  ------  ------  ------  -----   ------  ------- 
{ -1,   UTLAliasMapSupport::UTL_AM_DIR_UNDEFINED, UTLAliasMapSupport::UTL_AM_SRC_UNDEFINED,  MSD_InvalidEvent,        "InvalidEvent",         false,  false,  false,  false,  0,      0,      0x00 }, // must be first
{ 0,    UTLAliasMapSupport::UTL_AM_DIR_INPUT,     UTLAliasMapSupport::UTL_AM_SRC_PATTERN,    MSD_DriveDataLow,        "DriveDataLow",         true,   false,  true,   true,   0,      2,      0x00 },
{ 1,    UTLAliasMapSupport::UTL_AM_DIR_INPUT,     UTLAliasMapSupport::UTL_AM_SRC_PATTERN,    MSD_DriveDataHigh,       "DriveDataHigh",        true,   false,  true,   true,   1,      3,      0x00 },
{ 0,    UTLAliasMapSupport::UTL_AM_DIR_OUTPUT,    UTLAliasMapSupport::UTL_AM_SRC_PATTERN,    MSD_CompareDataLow,      "CompareDataLow",       false,  true,   true,   false,  0,      4,      0x00 },
{ 1,    UTLAliasMapSupport::UTL_AM_DIR_OUTPUT,    UTLAliasMapSupport::UTL_AM_SRC_PATTERN,    MSD_CompareDataHigh,     "CompareDataHigh",      false,  true,   true,   false,  1,      5,      0x00 },
{ 256,  UTLAliasMapSupport::UTL_AM_DIR_OUTPUT,    UTLAliasMapSupport::UTL_AM_SRC_PATTERN,    MSD_CompareDataMidBand,  "CompareDataMidBand",   false,  true,   true,   false,  0,      6,      0x00 },
{ 257,  UTLAliasMapSupport::UTL_AM_DIR_OUTPUT,    UTLAliasMapSupport::UTL_AM_SRC_PATTERN,    MSD_CompareDataValid,    "CompareDataValid",     false,  true,   true,   false,  1,      7,      0x00 },
{ -1,   UTLAliasMapSupport::UTL_AM_DIR_MASK,      UTLAliasMapSupport::UTL_AM_SRC_PATTERN,    MSD_CompareMask,         "CompareDataMask",      false,  true,   true,   true,   0,      0,      0x00 },
{ -1,   UTLAliasMapSupport::UTL_AM_DIR_MASK,      UTLAliasMapSupport::UTL_AM_SRC_PREVIOUS,   MSD_RepeatLastDataState, "RepeatLastDataState",  true,   true,   true,   true,   1,      1,      0x00 },
{ -1,   UTLAliasMapSupport::UTL_AM_DIR_INPUT,     UTLAliasMapSupport::UTL_AM_SRC_DSPSEND,    MSD_DSPSend,             "DSPSend",              true,   false,  true,   false,  0,      2,      0x40 },
{ -1,   UTLAliasMapSupport::UTL_AM_DIR_OUTPUT,    UTLAliasMapSupport::UTL_AM_SRC_DSPSEND,    MSD_DSPCompare,          "DSPCompere",           false,  true,   true,   false,  0,      4,      0x40 },
{ -1,   UTLAliasMapSupport::UTL_AM_DIR_INPUT,     UTLAliasMapSupport::UTL_AM_SRC_REGSEND,    MSD_RegSend,             "REGSend",              true,   false,  true,   false,  0,      2,      0x80 },
{ -1,   UTLAliasMapSupport::UTL_AM_DIR_INPUT,     UTLAliasMapSupport::UTL_AM_SRC_REGSEND_I,  MSD_RegSendInvert,       "REGSendInvert",        true,   false,  true,   false,  1,      3,      0x80 },
{ -1,   UTLAliasMapSupport::UTL_AM_DIR_OUTPUT,    UTLAliasMapSupport::UTL_AM_SRC_REGSEND,    MSD_RegCompare,          "REGCompare",           false,  true,   true,   false,  0,      4,      0x80 },
{ -1,   UTLAliasMapSupport::UTL_AM_DIR_OUTPUT,    UTLAliasMapSupport::UTL_AM_SRC_REGSEND_I,  MSD_RegCompareInvert,    "REGCompareInvert",     false,  true,   true,   false,  1,      5,      0x80 }
};

static int MSD_DriveEventToMarkers[4][13] = {
    /* NoAction     Low          High         Off          On           */
    /* OnLow        OnHigh       Data         OnData       OnDataNot    */
    /* DataNot      HighIfOne    LowIfZero                              */

    {  FATG1_DNOA,  FATG1_L,     FATG1_H,     FATG1_OFF,   FATG1_ON,
       FATG1_ON_L,  FATG1_ON_H,  FATG1_DNOA,  FATG1_DNOA,  FATG1_DNOA,
       FATG1_DNOA,  FATG1_DNOA,  FATG1_DNOA                              },
    {  FATG2_DNOA,  FATG2_L,     FATG2_H,     FATG2_OFF,   FATG2_ON,
       FATG2_ON_L,  FATG2_ON_H,  FATG2_DNOA,  FATG2_DNOA,  FATG2_DNOA,
       FATG2_DNOA,  FATG2_DNOA,  FATG2_DNOA                              },
    {  FATG3_DNOA,  FATG3_L,     FATG3_H,     FATG3_OFF,   FATG3_ON,
       FATG3_ON_L,  FATG3_ON_H,  FATG3_DNOA,  FATG3_DNOA,  FATG3_DNOA,
       FATG3_DNOA,  FATG3_DNOA,  FATG3_DNOA                              },
    {  FATG4_DNOA,  FATG4_L,     FATG4_H,     FATG4_OFF,   FATG4_ON,
       FATG4_ON_L,  FATG4_ON_H,  FATG4_DNOA,  FATG4_DNOA,  FATG4_DNOA,
       FATG4_DNOA,  FATG4_DNOA,  FATG4_DNOA                              }
};

static int MSD_CompareEventToMarkers[4][26] = {

    /* CmpNoAction  Win          CwValid      CwFloat      CwLow       */
    /* CwHigh       CeFloat      CeLow        CeHigh       CeValid     */
    /* CwData       CeData       CeDataNot    CeHighIf1    CeLowIf0    */
    /* CeDataHold   CeLowHold    CeHighHold   De           Dw          */
    /* DeNot        DwNot        WinValid     WinFloat     WinLow      */
    /* WinHigh */

    {  FATG1_RNOA,  FATG1_RNOA,  FATG1_OW_V,  FATG1_OW_F,  FATG1_OW_L,
       FATG1_OW_H,  FATG1_ES1F,  FATG1_ES1L,  FATG1_ES1H,  FATG1_ES1V,
       FATG1_RNOA,  FATG1_RNOA,  FATG1_RNOA,  FATG1_RNOA,  FATG1_RNOA,
       FATG1_RNOA,  FATG1_IES1L, FATG1_IES1H, FATG1_ES1L,  FATG1_OW_L,
       FATG1_ES1H,  FATG1_OW_H,  FATG1_RNOA,  FATG1_RNOA,  FATG1_RNOA,
       FATG1_RNOA                                                      },
    {  FATG2_RNOA,  FATG2_CW,    FATG2_RNOA,  FATG2_RNOA,  FATG2_RNOA,
       FATG2_RNOA,  FATG2_ES2F,  FATG2_ES2L,  FATG2_ES2H,  FATG2_ES2V,
       FATG2_RNOA,  FATG2_RNOA,  FATG2_RNOA,  FATG2_RNOA,  FATG2_RNOA,
       FATG2_RNOA,  FATG2_IES2L, FATG2_IES2H, FATG2_ES2L,  FATG2_RNOA,
       FATG2_ES2H,  FATG2_RNOA,  FATG2_CW_V,  FATG2_CW_F,  FATG2_CW_L,
       FATG2_CW_H                                                      },
    {  FATG3_RNOA,  FATG3_RNOA,  FATG3_OW_V,  FATG3_OW_F,  FATG3_OW_L,
       FATG3_OW_H,  FATG3_ES1F,  FATG3_ES1L,  FATG3_ES1H,  FATG3_ES1V,
       FATG3_RNOA,  FATG3_RNOA,  FATG3_RNOA,  FATG3_RNOA,  FATG3_RNOA,
       FATG3_RNOA,  FATG3_IES1L, FATG3_IES1H, FATG3_ES1L,  FATG3_OW_L,
       FATG3_ES1H,  FATG3_OW_H,  FATG3_RNOA,  FATG3_RNOA,  FATG3_RNOA,
       FATG3_RNOA                                                      },
    {  FATG4_RNOA,  FATG4_CW,    FATG4_RNOA,  FATG4_RNOA,  FATG4_RNOA,
       FATG4_RNOA,  FATG4_ES2F,  FATG4_ES2L,  FATG4_ES2H,  FATG4_ES2V,
       FATG4_RNOA,  FATG4_RNOA,  FATG4_RNOA,  FATG4_RNOA,  FATG4_RNOA,
       FATG4_RNOA,  FATG4_IES2L, FATG4_IES2H, FATG4_ES2L,  FATG4_RNOA,
       FATG4_ES2H,  FATG4_RNOA,  FATG4_CW_V,  FATG4_CW_F,  FATG4_CW_L,
       FATG4_CW_H                                                      }
};

#define FCE Vx6_Attr::FirstCompareEvent
static unsigned32 MSD_StateTypesToTGEvents [][XS::LastDriverState] = {

    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /*  0 UTL_FIRST_STATE */
    {Vx6_Attr::OnHigh,                 Vx6_Attr::High},                     /*  1 UTL_DR_H */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /*  2 UTL_DR_H_IF1 */
    {Vx6_Attr::High,                   Vx6_Attr::High},                     /*  3 UTL_DR_H_IFON */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /*  4 UTL_DR_H_IFON_IF1 */
    {Vx6_Attr::OnLow,                  Vx6_Attr::Low},                      /*  5 UTL_DR_L */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /*  6 UTL_DR_L_IF0 */
    {Vx6_Attr::Low,                    Vx6_Attr::Low},                      /*  7 UTL_DR_L_IFON */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /*  8 UTL_DR_L_IFON_IF0 */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /*  9 UTL_DR_D */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 10 UTL_DR_D_IFON */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 11 UTL_DR_DNOT */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 12 UTL_DR_DNOT_IFON */
    {Vx6_Attr::Off,                    Vx6_Attr::Off},                      /* 13 UTL_DR_OFF */
    {Vx6_Attr::On,                     Vx6_Attr::On},                       /* 14 UTL_DR_P */
    {Vx6_Attr::High,                   Vx6_Attr::High},                     /* 15 UTL_DR_SET_H */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 16 UTL_DR_SET_H_IF1 */
    {Vx6_Attr::Low,                    Vx6_Attr::Low},                      /* 17 UTL_DR_SET_L */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 18 UTL_DR_SET_L_IF0 */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 19 UTL_DR_SET_D */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 20 UTL_DR_SET_DNOT */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 21 UTL_CP_D */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 22 UTL_CP_H_IF1 */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 23 UTL_CP_L_IF0 */
    {(int)Vx6_Attr::CeFloat - FCE,     (int)Vx6_Attr::CeFloat - FCE},       /* 24 UTL_CP_F */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 25 UTL_CP_OPEN_D */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 26 UTL_CP_CLOSE_D */
    {(int)Vx6_Attr::CwFloat - FCE,     (int)Vx6_Attr::CwFloat - FCE},       /* 27 UTL_CP_OPEN_F */
    {(int)Vx6_Attr::WinFloat- FCE,     (int)Vx6_Attr::WinFloat - FCE},      /* 28 UTL_CP_CLOSE_F */
    {(int)Vx6_Attr::CwValid - FCE,     (int)Vx6_Attr::CwValid - FCE},       /* 29 UTL_CP_OPEN_FNOT */
    {(int)Vx6_Attr::WinValid - FCE,    (int)Vx6_Attr::WinValid - FCE},      /* 30 UTL_CP_CLOSE_FNOT */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 31 UTL_XCARE */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 32 UTL_NO_STATE */
    {(int)Vx6_Attr::CeHigh - FCE,      (int)Vx6_Attr::CeHigh - FCE},        /* 33 UTL_CP_H */
    {(int)Vx6_Attr::CeLow - FCE,       (int)Vx6_Attr::CeLow - FCE},         /* 34 UTL_CP_L */
    {(int)Vx6_Attr::CwHigh - FCE,      (int)Vx6_Attr::CwHigh - FCE},        /* 35 UTL_CP_OPEN_H */
    {(int)Vx6_Attr::WinHigh - FCE,     (int)Vx6_Attr::WinHigh - FCE},       /* 36 UTL_CP_CLOSE_H */
    {(int)Vx6_Attr::CwLow - FCE,       (int)Vx6_Attr::CwLow - FCE},         /* 37 UTL_CP_OPEN_L */
    {(int)Vx6_Attr::WinLow - FCE,      (int)Vx6_Attr::WinLow - FCE},        /* 38 UTL_CP_CLOSE_L */
    {(int)Vx6_Attr::CwLow - FCE,       (int)Vx6_Attr::CwLow - FCE},         /* 39 UTL_ECP_OPEN_L */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 40 UTL_ECP_OPEN_D */
    {(int)Vx6_Attr::CwHigh - FCE,      (int)Vx6_Attr::CwHigh - FCE},        /* 41 UTL_ECP_OPEN_H */
    {(int)Vx6_Attr::Win - FCE,         (int)Vx6_Attr::Win - FCE},           /* 42 UTL_ECP_CLOSE */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 43 UTL_CP_CONT_H */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 44 UTL_CP_CONT_L */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 45 UTL_CP_CONT_F */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 46 UTL_CP_CONT_FNOT */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 47 UTL_CP_D2 */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 48 UTL_CP_D3 */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 49 UTL_CP_OPEN_D2 */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 50 UTL_CP_D_HOLD */
    {(int)Vx6_Attr::CeLowHold - FCE,   (int)Vx6_Attr::CeLowHold - FCE},     /* 51 UTL_CP_L_HOLD */
    {(int)Vx6_Attr::CeHighHold - FCE,  (int)Vx6_Attr::CeHighHold - FCE},    /* 52 UTL_CP_H_HOLD */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 53 UTL_DR_V */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 54 UTL_CP_DNOT */
    {(int)Vx6_Attr::CeValid - FCE,     (int)Vx6_Attr::CeValid - FCE},       /* 55 UTL_CP_FNOT */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 56 UTL_DR_D3_NOT */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 57 UTL_CP_D2_NOT */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 58 UTL_CP_D3_NOT */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 59 UTL_SPARE_STATE_59 */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 60 UTL_RESP_XCARE */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 61 UTL_DR_D2 */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 62 UTL_DR_D2_NOT */
    {Vx6_Attr::NoAction,               Vx6_Attr::NoAction},                 /* 63 UTL_DR_D3 */
};

static const char *xs_GetStateName(UTL_StateType event)
{
    switch(event) {
        case UTL_DR_H:          return "DriveOnHi";
        case UTL_DR_L:          return "DriveOnLo";
        case UTL_DR_SET_H:      return "DriveHigh";
        case UTL_DR_SET_L:      return "DriveLow";
        default:
            break;
    }
    return UTL_StateName(event);
}

static UTL_StateType xs_GetRealEvent(UTL_StateType event, DriverState dr_state)
{
    if (dr_state == DriverOn) {
       if (event == UTL_DR_H)
           return UTL_DR_SET_H;
       if (event == UTL_DR_L)
           return UTL_DR_SET_L;
    }
    return event;
}

// ***************************************************************************** 
// Support functions

// This routine will pick a ValidAlias structure matching the specified alias_id from the pattern system.
const MSDValidAlias &MSDAliasGroup::GetValidAlias(unsigned int alias_map_id, int alias_id)
{
    const UTLAliasMapSupport::UTLAliasInfo &ainfo = AliasGroup::GetAliasInfo(alias_map_id, alias_id);
    if (ainfo.Alias > 0) {
        for (int ii = 1; ii < (sizeof(MSDAliasLU)/sizeof(MSDAliasLU[0])); ii++) {
            if ((MSDAliasLU[ii].AliasMapData >= 0) && (MSDAliasLU[ii].AliasMapData == ainfo.AliasData) && (MSDAliasLU[ii].AliasMapDir == ainfo.AliasDirection) && (MSDAliasLU[ii].AliasMapSource == ainfo.AliasSource))
                return MSDAliasLU[ii];
            else if ((MSDAliasLU[ii].AliasMapData < 0) && (MSDAliasLU[ii].AliasMapDir == ainfo.AliasDirection) && (MSDAliasLU[ii].AliasMapSource == ainfo.AliasSource))
                return MSDAliasLU[ii];
        }
    }
    return MSDAliasLU[0];               // points to the InvalidEvent record
}

const MSDValidAlias &MSDAliasGroup::GetValidAliasByAlias(unsigned int alias_map_id, char alias)
{
    const std::map<char, int> &alias_to_id = AliasGroup::GetAliasCharToId(alias_map_id);
    std::map<char, int>::const_iterator it2 = alias_to_id.find(alias);
    if (it2 != alias_to_id.end())
        return GetValidAlias(alias_map_id, it2 -> second);
    return MSDAliasLU[0];
}




static const char *GetIndent(int indent)
{
    static std::string IBuff;
    static int last_term = -1;
    if (IBuff.empty())
        IBuff.resize(1024, ' ');
    if (last_term >= 0)
        IBuff[last_term] = ' ';
    last_term = indent * 4;
    IBuff[last_term] = '\0';
    return IBuff.c_str();
}

// Function used to identify whether the supplied register is used for TGR34 Window operation or not.
#if 0
static bool HasTG34WindowOperation(int reg)
{
    bool has_window = false;
    switch (reg) {
        case FATG3_OW_V:
        case FATG3_OW_F:
        case FATG3_OW_L:
        case FATG3_OW_H:
        case FATG4_CW:
        case FATG4_CW_V:
        case FATG4_CW_F:
        case FATG4_CW_L:
        case FATG4_CW_H:
            has_window = true;
            break;
        default:
            break;
    }
    return has_window;
}
#endif

#if 0
static void ConvertTG34WindowToEdge (int reg, int &tgr3_reg_name, int &tgr4_reg_name)
{
    switch (reg) {
        case FATG3_OW_V: tgr3_reg_name = FATG3_ES1V; tgr4_reg_name = FATG4_ES2V; break;
        case FATG3_OW_F: tgr3_reg_name = FATG3_ES1F; tgr4_reg_name = FATG4_ES2F; break;
        case FATG3_OW_L: tgr3_reg_name = FATG3_ES1L; tgr4_reg_name = FATG4_ES2L; break;
        case FATG3_OW_H: tgr3_reg_name = FATG3_ES1H; tgr4_reg_name = FATG4_ES2H; break;
        case FATG4_CW: break; // Do not change them. The OpenWindow would have set it correct when TGR3 was processed.
        case FATG4_CW_V: tgr3_reg_name = FATG3_ES1V; tgr4_reg_name = FATG4_ES2V; break;
        case FATG4_CW_F: tgr3_reg_name = FATG3_ES1F; tgr4_reg_name = FATG4_ES2F; break;
        case FATG4_CW_L: tgr3_reg_name = FATG3_ES1L; tgr4_reg_name = FATG4_ES2L; break;
        case FATG4_CW_H: tgr3_reg_name = FATG3_ES1H; tgr4_reg_name = FATG4_ES2H; break;
        default:
            tgr3_reg_name = FIRST_REG;
            tgr4_reg_name = FIRST_REG;
            break;
    }
}
#endif

static DriverState GetDriverState(UTL_StateType state) 
{
    switch(state) {
        case UTL_XCARE:           return ImpliedDriverOn;
        case UTL_DR_P:            return DriverOn;
        case UTL_DR_L:            return DriverOn;
        case UTL_DR_H:            return DriverOn;
        case UTL_DR_OFF:          return ImpliedDriverOn;
        default:                  return LastDriverState;
    }
}

static const char *xs_GetLSBitName(int ls_bit, bool is_hd = false)
{
    switch(ls_bit) {
        case (1 << LS_Off):	return "Off";
        case (1 << LS_Low):	return "Low";
        case (1 << LS_High):	return "High";
        case (1 << LS_Pat4):	return is_hd ? "D4R0" : "Pat";
        case (1 << LS_Pat3):	return "D3R1";
        case (1 << LS_Pat2):	return "D2R2";
        default:		return "????";
    }
}


// Due to compression, each group needs to understand about the others that are assigned to the same LTSs
extern const char *ev_reg_name_to_name (reg_names reg);

// ***************************************************************************** 
// MSDAliasGroup 
// The MSDAliasGroup class provides the MSD handling for the 16 pin config.

MSDAliasGroup::
MSDAliasGroup(PinConfig config, int alias_group_id, int pin, WFCompilerSlice &parent) : AliasGroup(config, alias_group_id, pin, parent), HWInfo(*this), HDInfo(*this)
{
}

MSDAliasGroup::
~MSDAliasGroup()
{
}

void MSDAliasGroup::
VCopy(const AliasGroup &other)
{
    const MSDAliasGroup &ot = static_cast<const MSDAliasGroup &>(other);		// PinConfig is checked in AliasGroup class before this call
    HWInfo = ot.HWInfo;
    HDInfo = ot.HDInfo;
}

bool MSDAliasGroup::
VCompare(const AliasGroup &other) const
{
    const MSDAliasGroup &ot = static_cast<const MSDAliasGroup &>(other);		// PinConfig is checked in AliasGroup class before this call
    bool status = true;
    if ((Conf & MSDHW) && (HWInfo != ot.HWInfo))
        status = false;
    if ((Conf & MSDHD) && (HDInfo != ot.HDInfo))
        status = false;
    return status;
}

// Resolve waveform usage and find LS choices. All AliasGroups for this pin will
// report their LS choices and the WFCompilerSlice will make an LS choice which will
// be passed back into the Build() method below to finish the resolve
bool MSDAliasGroup::
Resolve()
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    UTLAliasMapSupport amap;
    if  (wfcomp.Valid())
        amap = wfcomp.GetPinAliasMap(Pin);
    if (wfcomp.Valid() && amap.Valid()) {
        bool status = true;
        if ((Status & AliasGroupResolved) == 0) {
            ResetStatusBit(AliasGroupBuilt);
            AliasUsage = 0;
            for (std::set<unsigned int>::iterator it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
		// Build up the AliasUsage and submit to Resource Allocator
                UTLCCellSupport ccell(*it1);
                if (ccell.Valid()) {			// This should always be valid or the object structure is broken
                    char alias = ccell.GetAlias();
                    int alias_index = amap.GetAliasIndexInGroup(alias);
                    if (alias_index >= 0) 		// This should always be positive or the object structure is broken
                        AliasUsage |= ((int64_t)1 << alias_index);
                }
            }
        }
        if ((Conf & MSDHW) && (HWInfo.Resolve(wfcomp, amap) == false))
            status = false;
        if ((Conf & MSDHD) && (HDInfo.Resolve(wfcomp, amap) == false))
            status = false;
        if (status)
            SetStatusBit(AliasGroupResolved);
        return status;
    }
    return false;
}

void MSDAliasGroup::
GetLSBits(std::vector<int> &bits) const
{
    if (Conf & MSDHD) {
        if (bits.size() <= WFCT_MSDHD)
            bits.resize(WFCT_MSDHD + 1, -1);
        bits[WFCT_MSDHD] = HDInfo.GetLSBits();
    }
    if (Conf & MSDHW) {
        if (bits.size() <= WFCT_MSDHW)
            bits.resize(WFCT_MSDHW + 1, -1);
        bits[WFCT_MSDHW] = HWInfo.GetLSBits();
    }
}

// Finish the resolve using per pin LSBit choice
bool MSDAliasGroup::
Build(const std::vector<int> &lsbit)
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    if (wfcomp.Valid()) {
        bool status = true;
        if ((Status & AliasGroupBuilt) == 0) {
            if (Conf & MSDHW) {
               if (lsbit.size() > WFCT_MSDHW) {
                   if (HWInfo.Build(lsbit[WFCT_MSDHW], Pin) == false)
                       status = false;
               }
               else { throw std::runtime_error("Internal issue 1 in XS::MSDAliasGroup::Resolve"); }
            }
            if (Conf & MSDHD) {
               if (lsbit.size() > WFCT_MSDHD) {
                   if (HDInfo.Build(lsbit[WFCT_MSDHD], Pin) == false)
                       status = false;
               }
               else { throw std::runtime_error("Internal issue 2 in XS::MSDAliasGroup::Resolve"); }
            }
            if (status) {
		// Submit the data to the ResourceAllocator
                ResAllocatorSlice *RA = Parent.GetResourceAllocator();
                if ((CCells.size() > 0) && (RA != NULL)) {
                    std::set<unsigned int> gcells;
                    int waveform_id = -1;
                    std::set<unsigned int>::iterator it1;
                    for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
                        UTLCCellSupport ccell(*it1);
                        if (ccell.Valid()) {
                            if (waveform_id < 0)
                                waveform_id = ccell.GetWFRowId();
                            gcells.insert(ccell.GetGCell().GetID());
                        }
                    }
        	    int wfcompid = Parent.GetWFCompilerId();
                    RA -> Unsubmit(wfcompid, Pin, WFTAliasGroup);

                    XSCellRecord crec;
                    crec.WFTAliasGroup = WFTAliasGroup;
                    crec.AliasUsage = AliasUsage;
                    crec.WFRowId = waveform_id;
                    crec.LSBits = Parent.GetParent().GetPinModeSignature(Pin);
                    if (RA -> Submit(wfcompid, Pin, crec, gcells) != WFTAliasGroup)
                        status = false;				// HELP? What does this mean?
                }
                else { throw std::runtime_error("Internal issue 3 in XS::MSDAliasGroup::Build"); }
                SetStatusBit(AliasGroupBuilt);
            }
        }
        return status;
    }
    return false;
}

void MSDAliasGroup::
ProcessPinMCL(int handle, int hwtype, intptr_t &driver_id, const UTL::Expression &pin_ee, int &flags, unsigned int segment_id, std::vector<std::vector<std::vector<bool> > > &done)
{
    if (Conf & MSDHW)
        HWInfo.ProcessPinMCL(handle, hwtype, driver_id, pin_ee, flags, segment_id, done);
    if (Conf & MSDHD)
        HDInfo.ProcessPinMCL(handle, hwtype, driver_id, pin_ee, flags, segment_id, done);
}

void MSDAliasGroup::
PrintPinInfo(PinConfig conf, int lts, int indent, int &flags) const
{
    if (conf & MSDHW)
        HWInfo.PrintPinInfo(lts, indent, flags);
    if (conf & MSDHD)
        HDInfo.PrintPinInfo(lts, indent, flags);
}

int MSDAliasGroup::
GetLTSA(PinConfig conf, unsigned int cellid, int &marker_mask) const
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    if (wfcomp.Valid()) {
        if (conf & MSDHW)
            return HWInfo.GetLTSA(wfcomp.GetPinAliasMap(Pin).GetID(), cellid, marker_mask);
        if (conf & MSDHD)
            return HDInfo.GetLTSA(wfcomp.GetPinAliasMap(Pin).GetID(), cellid, marker_mask);
    }
    return -1;
}

void MSDAliasGroup::
FinishResolve()
{
    if (Conf & MSDHW)
        HWInfo.FinishResolve();
    if (Conf & MSDHD)
        HDInfo.FinishResolve();
}

bool MSDAliasGroup::
GetTiming(PinConfig conf, std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > &timing) const
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    if (wfcomp.Valid()) {
        if (conf & MSDHW)
            return HWInfo.GetTiming(timing);
        if (conf & MSDHD)
            return HDInfo.GetTiming(timing);
    }
    return false;
}

int MSDAliasGroup::
GetLocalExprId(WFCTypes conf, int lts, int mk) const
{
    if (conf == WFCT_MSDHW)
        return HWInfo.GetLocalExprId(lts, mk);
    if (conf == WFCT_MSDHD)
        return HDInfo.GetLocalExprId(lts, mk);
    return -1;
}

std::string MSDAliasGroup::
FormatCompressVarianceError(WFCTypes conf, int lts, int mk, double val) const
{
    if (conf == WFCT_MSDHW)
        return HWInfo.FormatCompressVarianceError(lts, mk, val);
    if (conf == WFCT_MSDHD)
        return HDInfo.FormatCompressVarianceError(lts, mk, val);
    return std::string();
}

// Reset the class to initial state for incremental update 
void MSDAliasGroup::
Zap()
{
    HWInfo.Zap();
    HDInfo.Zap();
}

void MSDAliasGroup::
DebugDump(FILE *file, int indent) const
{
    AliasGroup::DebugDump(file, indent);
    HWInfo.DebugDump(file, indent + 1);
    HDInfo.DebugDump(file, indent + 1);
}

// ***************************************************************************** 
// The MSDHWAGInfo class contains the High Waveform (HW) AliasGroup functionality
// for running in MSD hardware mode. This is separate from the AliasGroup to be
// able to use it on both the MSDHW (homogeneous MSD HW) and MSDWD (mixed MSD HW
// and HD) classes.

MSDHWAGInfo::
MSDHWAGInfo(AliasGroup &parent) : Parent(parent), LSBits(0), LSBitUsed(0), BaseLTSA(-1), WaveformLU(-1, 1), MergedExprs(), LocalExprIds(), Regs(), Events(), EdgeTypes()
{
}

MSDHWAGInfo::
MSDHWAGInfo(AliasGroup &parent, const MSDHWAGInfo &ot) : Parent(parent),
     LSBits(ot.LSBits), LSBitUsed(ot.LSBitUsed), BaseLTSA(ot.BaseLTSA), WaveformLU(ot.WaveformLU),
     MergedExprs(ot.MergedExprs), LocalExprIds(), Regs(ot.Regs), Events(ot.Events), EdgeTypes(ot.EdgeTypes)
{
    DeepCopyLocalExprs(ot.LocalExprIds);
}

MSDHWAGInfo::
~MSDHWAGInfo()
{
    Zap();
}

MSDHWAGInfo &MSDHWAGInfo::
operator = (const MSDHWAGInfo &ot)
{
    Zap();
    LSBits = ot.LSBits;
    LSBitUsed = ot.LSBitUsed;
    BaseLTSA = ot.BaseLTSA;
    WaveformLU = ot.WaveformLU;
    MergedExprs = ot.MergedExprs;
    DeepCopyLocalExprs(ot.LocalExprIds);
    Regs = ot.Regs;
    Events = ot.Events;
    EdgeTypes = ot.EdgeTypes;
    return *this;
}

bool MSDHWAGInfo::
operator == (const MSDHWAGInfo &ot) const
{
    if ((LSBits != ot.LSBits) || (LSBitUsed != ot.LSBitUsed) || (WaveformLU != ot.WaveformLU) || (MergedExprs.size() != ot.MergedExprs.size()))
        return false;
    int ii;
    for (ii = 0; ii < MergedExprs.size(); ii++)
        if (MergedExprs[ii].Valid() != ot.MergedExprs[ii].Valid())
            return false;
    for (ii = 0; ii < MergedExprs.size(); ii++)
        if (MergedExprs[ii].Valid() && (MergedExprs[ii].SameComposition(ot.MergedExprs[ii]) == false))
            return false;
    return true;
}

bool MSDHWAGInfo::
operator != (const MSDHWAGInfo &ot) const
{
    return (*this) != ot;
}

// Resolve waveform usage and find choices
bool MSDHWAGInfo::
Resolve(UTLWFCompilerSupport &wfcomp, UTLAliasMapSupport &amap)
{
    if (wfcomp.Valid() && amap.Valid()) {
        bool status = true;
        const UTL_WaveformLib &dr_table = WFCompilerManager::instance() -> GetTranslationTable(WFCompilerManager::HW_Drive);
        const UTL_WaveformLib &cp_table = WFCompilerManager::instance() -> GetTranslationTable(WFCompilerManager::HW_Compare);
         const char *user_name = WFCompilerManager::instance() ->  GetTranslationTableName(WFCompilerManager::HW_Drive);	// Drive and Compare have same name
        int hwtype = WFCompilerManager::GetHardwareType();
        const std::set<unsigned int> &CCells = Parent.GetCompositeCells();
        std::set<unsigned int>::iterator it1;
        if ((WaveformLU.first >= 0) || (WaveformLU.second >= 0)) {
        					// Check to see if the Waveform choices have changed and if so, cause update LSBits
            for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
                UTLCCellSupport ccell(*it1);
                if (ccell.Valid()) {			// This should always be valid or the object structure is broken
                    int dr_index = ccell.GetTranslationTableId(UTL_DriveWFType, hwtype, user_name);
                    if (dr_index != WaveformLU.first)
                        Parent.ResetStatusBit(AliasGroupBuilt);
                    int cp_index = ccell.GetTranslationTableId(UTL_CompareWFType, hwtype, user_name);
                    if (cp_index != WaveformLU.second)
                        Parent.ResetStatusBit(AliasGroupBuilt);
                }
                else { throw std::runtime_error("Internal issue 1 in XS::MSDHWAGInfo::Resolve"); }
            }
        }
        if ((Parent.GetStatus() & AliasGroupBuilt) == 0) {
            LSBits = LSWFAll;
            it1 = CCells.begin();
            UTLCCellSupport ccell(*it1);
            if (ccell.Valid()) {		// This should always be valid or the object structure is broken
		// Find the Waveform LSBit choices, waveforms should have already been validated
                WaveformLU.first = ccell.GetTranslationTableId(UTL_DriveWFType, hwtype, user_name);
                WaveformLU.second = ccell.GetTranslationTableId(UTL_CompareWFType, hwtype, user_name);
                if (WaveformLU.first >= 0) {	// Validate figured out what is expected, this tells us the answer        
                    const UTL_UniqueWaveform &dr_unique = dr_table[WaveformLU.first];
                    int num_unique = dr_unique.GetNumWaveforms();
                    for (int wfn = 0; wfn < num_unique; wfn++) {
                        const WaveformData &wf = static_cast<const XS::WaveformData &>(dr_unique[wfn]);
                        LSBits &= wf.GetLSModes();
                    }
                }
                if (WaveformLU.second >= 0) {	// Validate figured out what is expected, this tells us the answer        
                    const UTL_UniqueWaveform &cp_unique = cp_table[WaveformLU.second];
                    int num_unique = cp_unique.GetNumWaveforms();
                    for (int wfn = 0; wfn < num_unique; wfn++) {
                        const WaveformData &wf = static_cast<const XS::WaveformData &>(cp_unique[wfn]);
                        LSBits &= wf.GetLSModes();
                    }
                }
            }
            else { throw std::runtime_error("Internal issue 2 in XS::MSDHWAGInfo::Resolve"); }
        }
        return status;
    }
    return false;
}

// Return the LSBits available
int MSDHWAGInfo::
GetLSBits() const
{
    return LSBits;
}

static const int HWNumMarkers = 8;		// tgD1, tgD2, tgD3, tgD4, tgR1, tgR2, tgR3, tgR4
static const int HWNumRegs = HWNumMarkers * 2;	// 2 wavesets
static const int HWNumWavesets = 128;

// Finish the resolve using per pin LSBit choice
bool MSDHWAGInfo::
Build(int lsbit, int pin)
{
    WFCompilerSlice &wfcompslice = Parent.GetParent();
    WFCompiler &wfcompiler = wfcompslice.GetParent();
    UTLWFCompilerSupport wfcomp = wfcompiler.GetGenericCompiler();
    if (wfcomp.Valid()) {
        bool status = true;
        int ii = 0;
        LSBitUsed = lsbit;
        bool is_dash = Parent.IsPeriodDash();
		// Process AliasMap information
        UTLAliasMapSupport amap = wfcomp.GetPinAliasMap(pin);
        unsigned int alias_map_id = amap.GetID();
        if (amap.Valid() == false) { throw std::runtime_error("Internal issue 1 in XS::MSDHWAGInfo::Build"); return false; }	// internal error - should not happen
	const std::map<int, UTLAliasMapSupport::UTLAliasInfo> &amap_info = AliasGroup::GetAliasMapInfo(amap.GetID());	// cache of all the AliasMap information
		// Clear out previous build data
        MergedExprs.clear();
        Regs.clear();
        Events.clear();
        EdgeTypes.clear();
        for (ii = 0; ii < LocalExprIds.size(); ii++)
            if (LocalExprIds[ii] >= 0)
                wfcomp.DeleteLocalExpression(LocalExprIds[ii]);
        LocalExprIds.clear();
		// Initialize group data
        MergedExprs.resize(HWNumMarkers,  UTL_VOID);
        LocalExprIds.resize(HWNumMarkers, -1);
        Regs.resize(HWNumRegs, 0);
        Events.resize(HWNumRegs, UTL_FIRST_STATE);
        EdgeTypes.resize(HWNumRegs, MSD_ET_Unknown);

        Vx6_Attr &LSAttr = wfcompiler.GetLSAttr(pin);
        bool need_io = (LSAttr.VDrvEnable() == FALSE) ? true : false;
        const UTL_WaveformLib &dr_table = WFCompilerManager::instance() -> GetTranslationTable(WFCompilerManager::HW_Drive);
        const UTL_WaveformLib &cp_table = WFCompilerManager::instance() -> GetTranslationTable(WFCompilerManager::HW_Compare);
        const std::set<unsigned int> &CCells = Parent.GetCompositeCells();
        std::set<unsigned int>::iterator it1;
		// sort the CCells into three buckets, drive, compare, and alternative source (DSP, REG, Capture)
        std::set<unsigned int> dr_cells;
        std::set<unsigned int> cp_cells;
        std::set<unsigned int> as_cells;
        for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
            UTLCCellSupport ccell(*it1);
            std::map<int, UTLAliasMapSupport::UTLAliasInfo>::const_iterator it2 = amap_info.find(ccell.GetAliasId());
            if ((ccell.Valid() == false) || (it2 == amap_info.end())) { throw std::runtime_error("Internal issue 2 in XS::MSDHWAGInfo::Build"); return false; }	// internal error - should not happen
            if (it2 -> second.RefAlias == 0) {
                switch(it2 -> second.AliasDirection) {
                    case UTLAliasMapSupport::UTL_AM_DIR_INPUT:
                        dr_cells.insert(*it1);
                        break;
                    case UTLAliasMapSupport::UTL_AM_DIR_OUTPUT:
                    case UTLAliasMapSupport::UTL_AM_DIR_MASK:
                        cp_cells.insert(*it1);
                        break;
                    case UTLAliasMapSupport::UTL_AM_DIR_BOTH: 
                        // Should never get this due to the WFCompiler mode selection. User can't get in here but the unit test can.
			status = false;
			break;
                    default: 
                        break;
                }
            }
            else
                as_cells.insert(*it1);
        }
        if (status == false)
            return status;			// Don't proceed if we already have errors
		// Transfer the expressions to the marker locations as per TranslationTable
        bool check_fx2_hw = wfcompiler.HasFX2HWIssue(pin) ? false /* HELP, need evX2 flag */ : false;
        int dr_pick = -1, cp_pick = -1;

	// Drive waveform resolve
        if ((WaveformLU.first >= 0) && (dr_cells.size() > 0)) {
			// Find first waveform with LS choice and the least number of edges (minimizes retrigger issues)
            const UTL_UniqueWaveform &dr_unique = dr_table[WaveformLU.first];
            int num_unique = dr_unique.GetNumWaveforms();
            int pick = -1, nedges = 1000;
            for (int wfn = 0; wfn < num_unique; wfn++) {
                const WaveformData &wf = static_cast<const XS::WaveformData &>(dr_unique[wfn]);
                if (wf.GetLSModes() & LSBitUsed) {
                    if (dr_pick < 0) {
                        dr_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                    else if (wf.NumEvents() < nedges) {
                        dr_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                }
            }
            if (dr_pick < 0) { throw std::runtime_error("Internal issue 3 in XS::MSDHWAGInfo::Build"); return false; }	// internal error - should not happen
            const WaveformData &wf = static_cast<const XS::WaveformData &>(dr_unique[dr_pick]);
            std::vector<std::pair<UTL_StateType, UTL::Expression> > events;
            it1 = dr_cells.begin();
            UTLCCellSupport ccell(*it1);
            ccell.GetWaveformInfo(UTL_DriveWFType, events);
		// At present, there is a 1 to 1 relationship between the TranslationTable and user waveform due
 		// to the minimum number of edge rule above. This can change in the future to which this algorithm
		// will have to made much more intelligent.

            for (it1 = dr_cells.begin(); it1 != dr_cells.end(); ++it1) {
                UTLCCellSupport ccell(*it1);
                int alias_id = ccell.GetAliasId();
                int group_id = ccell.GetWFCGroupIndex();
                const MSDValidAlias &msd_alias = MSDAliasGroup::GetValidAlias(alias_map_id, alias_id);
                if ((group_id < 0) || (alias_id < 0) || (msd_alias.Event == MSD_InvalidEvent))
                    continue;
                MSD_EventTypes event_type = msd_alias.Event;
                UTL_StateType entry_state = events[0].first;
                DriverState dr_state = GetDriverState(entry_state);
			// Get the pattern data to be loaded for the given aliasid
                int alias_pat_data = msd_alias.PatData;
                int offs = msd_alias.Data0or1 ? HWNumMarkers : 0;	// two banks of 8, one per each waveset separated by data 0or1
                switch (LSAttr.WaveformDirection()) {
                    case Vx6_Attr::In:  dr_state = DriverOn;        break; // For pure Input  pins, driver is On
                    case Vx6_Attr::Out: dr_state = ImpliedDriverOn; break; // For pure Output pins, driver is Off
                    case Vx6_Attr::InOut: // For Bidirect pins, Use the entry state to decides the driver state
                    default: 
                        if (dr_state == LastDriverState)
                            dr_state = ImpliedDriverOn; // If unknown entry state, infer it as ImpliedDriverOn.
                        break;
                 }
			// process the waveform
		 for (ii = 1; ii < events.size(); ii++) {
                     UTL_StateType wff_event = UTL_DMSDDataState(events[ii].first, alias_pat_data & 0x3);
                     if ((need_io == false) && (UTL_HasIO(wff_event) == true)) {	// might have to filter out I/O edge
                         if (UTL_IsDriverON(wff_event) && (dr_state != DriverOn))
                             dr_state = DriverOn;
                         else if (UTL_IsDriverOFF(wff_event) && (dr_state != ImpliedDriverOn))
                              dr_state = ImpliedDriverOn;
                         continue; 	// with next event, ignoring the IO event
                     }
                     XS_Marker marker = GetMarkerForEvent(wf.GetEdgeType(ii), event_type, check_fx2_hw);
                     if ((marker <= tgD4) && (Regs[marker + offs] <= 0)) {
                         MergedExprs[marker] = events[ii].second;                    
                         Regs[marker + offs] = MSD_DriveEventToMarkers[marker][MSD_StateTypesToTGEvents[wff_event][dr_state]];
                         Events[marker + offs] = xs_GetRealEvent(wff_event, dr_state);
                         EdgeTypes[marker + offs] = wf.GetEdgeType(ii);
                     }
			// Update the driver state
                    if (UTL_IsDriverON(wff_event) && (dr_state != DriverOn))
                        dr_state = DriverOn;
                    else if (UTL_IsDriverOFF(wff_event) && (dr_state != ImpliedDriverOn))
                        dr_state = ImpliedDriverOn;
                }
            }
        }
        else if (dr_cells.size() > 0) {
		// Is this caught earlier? Need to figure that out and if not, generate a user error
        }

	// Compare waveform resolve
        if ((WaveformLU.second >= 0) && (cp_cells.size() > 0)) {

			// Find first waveform with LS choice and the least number of edges (minimizes retrigger issues)
            const UTL_UniqueWaveform &cp_unique = cp_table[WaveformLU.second];
            int num_unique = cp_unique.GetNumWaveforms();
            int pick = -1, nedges = 1000;
            for (int wfn = 0; wfn < num_unique; wfn++) {
                const WaveformData &wf = static_cast<const XS::WaveformData &>(cp_unique[wfn]);
                if (wf.GetLSModes() & LSBitUsed) {
                    if (cp_pick < 0) {
                        cp_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                    else if (wf.NumEvents() < nedges) {
                        cp_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                }
            }
            if (cp_pick < 0) { throw std::runtime_error("Internal issue 4 in XS::MSDHWAGInfo::Build"); return false; }	// internal error - should not happen
            const WaveformData &wf = static_cast<const XS::WaveformData &>(cp_unique[cp_pick]);
            std::vector<std::pair<UTL_StateType, UTL::Expression> > events;
            it1 = cp_cells.begin();
            UTLCCellSupport ccell(*it1);
            ccell.GetWaveformInfo(UTL_CompareWFType, events);
		// At present, there is a 1 to 1 relationship between the TranslationTable and user waveform due
 		// to the minimum number of edge rule above. This can change in the future to which this algorithm
		// will have to made much more intelligent.

            for (it1 = cp_cells.begin(); it1 != cp_cells.end(); ++it1) {
                UTLCCellSupport ccell(*it1);
                int alias_id = ccell.GetAliasId();
                int group_id = ccell.GetWFCGroupIndex();
                const MSDValidAlias &msd_alias = MSDAliasGroup::GetValidAlias(alias_map_id, alias_id);
                if ((group_id < 0) || (alias_id < 0) || (msd_alias.Event == MSD_InvalidEvent))
                    continue;
                MSD_EventTypes event_type = msd_alias.Event;
                                // Exception for handling 'X' alias for pure input and pure output pins
                if ((event_type == MSD_CompareMask) && ((LSAttr.WaveformDirection () == Vx6_Attr::In) || (LSAttr.WaveformDirection () == Vx6_Attr::Out))) 
                    continue;
                UTL_StateType entry_state = events[0].first;
                DriverState dr_state = GetDriverState(entry_state);
			// Get the pattern data to be loaded for the given aliasid
                int alias_pat_data = msd_alias.PatData;
                int offs = msd_alias.Data0or1 ? HWNumMarkers : 0;	// two banks of 8, one per each waveset separated by data 0or1
                switch (LSAttr.WaveformDirection()) {
                    case Vx6_Attr::In:  dr_state = DriverOn;        break; // For pure Input  pins, driver is On
                    case Vx6_Attr::Out: dr_state = ImpliedDriverOn; break; // For pure Output pins, driver is Off
                    case Vx6_Attr::InOut: // For Bidirect pins, Use the entry state to decides the driver state
                    default: 
                        if (dr_state == LastDriverState)
                            dr_state = ImpliedDriverOn; // If unknown entry state, infer it as ImpliedDriverOn.
                        break;
                 }
			// process the waveform
		 for (ii = 1; ii < events.size(); ii++) {
                     UTL_StateType wff_event = UTL_DMSDDataState(events[ii].first, alias_pat_data & 0x3);
                     if (check_fx2_hw && (UTL_IsWindowEvent(wff_event) == true)) {
                         char buff[4096];
                         PinM PMPin = UTL_GetPinMFromPgid(pin);
                         sprintf(buff, "PatternSetup %s, Pin %s: Window strobes are not supported on FX2 digital utilizing evX2 PatternMode. Window strobe detected in Waveform row %s.",
                             (const char *)wfcomp.GetParentName (), (const char *)PMPin.GetName(), (const char *)ccell.GetWFCellName ());
                         wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                         status = false;
                     }
                     if ((need_io == false) && (UTL_HasIO(wff_event) == true)) {	// might have to filter out I/O edge
                         if (UTL_IsDriverON(wff_event) && (dr_state != DriverOn))
                             dr_state = DriverOn;
                         else if (UTL_IsDriverOFF(wff_event) && (dr_state != ImpliedDriverOn))
                              dr_state = ImpliedDriverOn;
                         continue; 	// with next event, ignoring the IO event
                     }
                     if ((event_type == MSD_CompareMask) && (UTL_HasIO(wff_event) == false))
                         continue;			// filter out mask edge
                     XS_Marker marker = GetMarkerForEvent(wf.GetEdgeType(ii), event_type, check_fx2_hw);
                     if ((marker < HWNumMarkers) && (Regs[marker + offs] <= 0)) {
                         int event_reg = FIRST_REG;
                         if (marker <= tgD4)
                             event_reg = MSD_DriveEventToMarkers[marker][MSD_StateTypesToTGEvents[wff_event][dr_state]];
                         else if (marker <= tgR4) 
                             event_reg = MSD_CompareEventToMarkers[marker - tgR1][MSD_StateTypesToTGEvents[wff_event][dr_state]];
                         if (event_reg > 0) {
                             MergedExprs[marker] = events[ii].second;                    
                             Regs[marker + offs] = event_reg;
                             Events[marker + offs] = wff_event;
                             EdgeTypes[marker + offs] = wf.GetEdgeType(ii);
                         }
                    }
			// Update the driver state
                    if (UTL_IsDriverON(wff_event) && (dr_state != DriverOn))
                        dr_state = DriverOn;
                    else if (UTL_IsDriverOFF(wff_event) && (dr_state != ImpliedDriverOn))
                        dr_state = ImpliedDriverOn;
                }
            }
        }
        else if (cp_cells.size() > 0) {
		// Is this caught earlier? Need to figure that out and if not, generate a user error
        }
        if (status) {
            for (ii = 0; ii < MergedExprs.size(); ii++)
                if (MergedExprs[ii].Valid())
                    LocalExprIds[ii] = wfcomp.AllocateLocalExpression(MergedExprs[ii]);
        }
        return status;
    }
    return false;
}

// Process the PinMCL information
void MSDHWAGInfo::
ProcessPinMCL(int handle, int hwtype, intptr_t &driver_id, const UTL::Expression &pin_ee, int &flags, unsigned int segment_id, std::vector<std::vector<std::vector<bool> > > &done)
{
    if (Parent.IsPeriodDash())
        return;			// Don't load any timing for a DASH WFTRef
    UTLWFCompilerSupport wfcomp = Parent.GetGenericCompiler();
    int ii;
    if (wfcomp.Valid() && (BaseLTSA >= 0)) {
        Expression t0_expr = Parent.GetParent().GetParent().GetT0Expr();
        if ((flags & MSDHW) == 0) {			// this is needed once per every pin group per PinConfig
            wfcomp.AddMarkerHardwareCell(handle, hwtype, DIGITAL_PR_MCL_TIMING, driver_id, TGMODE, pin_ee, t0_expr, EVr_TGMODE_MSD_MODE | TSF_PatGen1_2_4CM, segment_id);
            flags |= MSDHW;
        }
        if (done[WFCT_MSDHW][BaseLTSA][NMarkers] == false) {
            int ts_with_range = (BaseLTSA & EVr_TIMESET_RANGE_START_MASK) | (((BaseLTSA + 1) << EVr_TIMESET_RANGE_STOP_SHIFT) & EVr_TIMESET_RANGE_STOP_MASK) | EVr_TIMESET_RANGE_NON_EMR_BIT;
            wfcomp.AddMarkerHardwareCell(handle, hwtype, DIGITAL_PR_MCL_TIMING, driver_id, FATGEV_NOA, pin_ee, t0_expr, ts_with_range | TSF_PatGen1_2_4CM, segment_id);
            done[WFCT_MSDHW][BaseLTSA][NMarkers] = true;
            done[WFCT_MSDHW][BaseLTSA + 1][NMarkers] = true;
        }
        int num = Events.size();
        for (ii = 0; ii < num; ii++) {
            int waveset = ii / HWNumMarkers;
            int lts = BaseLTSA + waveset;
            int marker = ii & (HWNumMarkers - 1);
            if ((Events[ii] > UTL_FIRST_STATE) && (done[WFCT_MSDHW][lts][marker] == false) && MergedExprs[ii & (HWNumMarkers - 1)].Valid()) {
                int expr_id = Parent.GetParent().GetCompressedTiming(Parent.GetPin(), WFCT_MSDHW, marker, lts);
                if (expr_id < 0)
                    expr_id = LocalExprIds[marker];
                if (expr_id >= 0) {
                    Expression ee = wfcomp.GetLocalExpression(expr_id);
                    wfcomp.AddMarkerHardwareCell(handle, hwtype, DIGITAL_PR_MCL_TIMING, driver_id, Regs[ii], pin_ee, ee, (BaseLTSA + waveset) | EVr_TIMESET_RANGE_NON_EMR_BIT | TSF_PatGen1_2_4CM, segment_id);
                    done[WFCT_MSDHW][lts][marker] = true;
                }
            }
        }
    }
}

bool MSDHWAGInfo::
GetCompressedGroups(std::vector<const MSDHWAGInfo *> &groups, int lts) const
{
    groups.clear();
    int rlts = (lts < 0) ? BaseLTSA : lts; 
    std::set<int> ags = Parent.GetParent().GetCompressAliasGroups(Parent.GetPin(), WFCT_MSDHW, rlts);
    if (ags.empty() && (lts < 0))
        ags = Parent.GetParent().GetCompressAliasGroups(Parent.GetPin(), WFCT_MSDHW, BaseLTSA + 1);
    if (ags.empty()) {		// indicates that there is no compression
        groups.push_back(this);
        return true;
    }
    const AliasGroup *first_group = Parent.GetParent().GetGroup(Parent.GetPin(), *(ags.begin()));
    if ((first_group == NULL) || (first_group != &Parent))
        return false;			// only the first group in the set prints the info
    WFCompilerSlice &wfcompslice = Parent.GetParent();
    int pin = Parent.GetPin();
    for (std::set<int>::iterator it1 = ags.begin(); it1 != ags.end(); ++it1) {
        const MSDAliasGroup *AG = static_cast<const MSDAliasGroup *>(wfcompslice.GetGroup(pin, *it1));
        if (AG != NULL)
            groups.push_back(&(AG -> HWInfo));
    }
    return (groups.size() > 0) ? true : false;
}

void MSDHWAGInfo::
PrintPinInfo(int lts, int indent, int &flags) const
{
    if (Parent.IsPeriodDash())
        return;			// Don't load any timing for a DASH WFTRef
    UTLWFCompilerSupport wfcomp = Parent.GetGenericCompiler();
    if (wfcomp.Valid() && (BaseLTSA >= 0)) {
        std::vector<const MSDHWAGInfo *> groups;
        if (GetCompressedGroups(groups, lts) == false)
            return;
        if ((flags & MSDHW) == 0) {			// show the header for HW
            fprintf(stdout, "\n%sMSD 16 (MSD hardware mode, 16 pin configuration)\n", GetIndent(indent));
            fprintf(stdout, "%sLTS D1 Event   D1 Value   D2 Event   D2 Value   D3 Event   D3 Value   D4 Event   D4 Value   R1 Event         R1 Value   R2 Event         R2 Value   R3 Event         R3 Value   R4 Event         R4 Value\n", GetIndent(indent));  
            fprintf(stdout, "%s---|---------------------|---------------------|---------------------|---------------------|---------------------------|---------------------------|---------------------------|---------------------------\n", GetIndent(indent)); 
            flags |= MSDHW;
        }
        int offs = (lts & 1) * HWNumMarkers, ii, gr;
        int num = 0;
        for (gr = 0; gr < groups.size(); gr++)
            if (groups[gr] -> Events.size() > num)
                num = groups[gr] -> Events.size();
        num = (num < (offs + HWNumMarkers)) ? num - offs : HWNumMarkers;
        fprintf(stdout, "%s%-3d", GetIndent(indent), lts);
        for (ii = 0; ii < num; ii++) {
            bool found = false;
            for (gr = 0; gr < groups.size(); gr++) {
                if (groups[gr] -> Events[ii + offs] > 0) {
                    if (ii < tgR1)
                        fprintf(stdout, " %-10s %-10s", xs_GetStateName(groups[gr] -> Events[ii + offs]), (const char *)groups[gr] -> MergedExprs[ii].GetDisplayString());
                    else
                        fprintf(stdout, " %-16s %-10s", xs_GetStateName(groups[gr] -> Events[ii + offs]), (const char *)groups[gr] -> MergedExprs[ii].GetDisplayString());
                    found = true;
                    break;
                }
            }
            if (found == false) {
                if (ii < tgR1)
                    fprintf(stdout, " %10s %10s", "  ", "  ");
                else
                    fprintf(stdout, " %16s %10s", "  ", "  ");
            }
        }
        fprintf(stdout, "\n");
    }
}

const int HWDrMarkers = (1 << tgD1) | (1 << tgD2) | (1 << tgD3);
const int HWCpDMarkers = (1 << tgD4) | (1 << tgR1) | (1 << tgR2);
const int HWCpFMarkers = (1 << tgD4) | (1 << tgR3) | (1 << tgR4);
const int HWXMarkers = (1 << tgD4);

// Resource Allocator has done its job, tell all the alias groups to update accordingly.
void MSDHWAGInfo::
FinishResolve()
{
    if (Parent.IsPeriodDash())
       return;
    WFTAliasGroupId wagid(Parent.GetWFTAliasGroupId());
    UTLWFTNameSupport wftname(wagid.GetWFTNameId());
    BaseLTSA = -1;
    ResAllocatorSlice *RAS = Parent.GetParent().GetResourceAllocator();
    if (wftname.Valid() && (RAS != NULL)) {
        int pltsa = RAS -> GetPeriodLTSA(wftname);
        if (pltsa >= 0)
            BaseLTSA = pltsa * 2;
    }
}

// Get the LTS Address for specified CCell
int MSDHWAGInfo::
GetLTSA(unsigned int alias_map_id, unsigned int cellid, int &marker_mask) const
{
    if (Parent.IsPeriodDash())
       return -1;
    UTLAliasMapSupport amap(alias_map_id);
    UTLCCellSupport ccell(cellid);
    marker_mask = 0;
    if (ccell.Valid() && amap.Valid()) {
	const std::map<int, UTLAliasMapSupport::UTLAliasInfo> &amap_info = AliasGroup::GetAliasMapInfo(amap.GetID());	// cache of all the AliasMap information
        std::map<int, UTLAliasMapSupport::UTLAliasInfo>::const_iterator it2 = amap_info.find(ccell.GetAliasId());   
        if (it2 != amap_info.end()) {
            if (BaseLTSA >= 0) {
                if (it2 -> second.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_PREVIOUS)
                    return -1;
                switch(it2 -> second.AliasDirection) {
                    case UTLAliasMapSupport::UTL_AM_DIR_INPUT:
                        marker_mask = HWDrMarkers;
                        return BaseLTSA + (it2 -> second.AliasData & 1);
                    case UTLAliasMapSupport::UTL_AM_DIR_OUTPUT:
                        if (it2 -> second.AliasData >= 256)
                            marker_mask = HWCpFMarkers;
                        else
                            marker_mask = HWCpDMarkers;
                        return BaseLTSA + (it2 -> second.AliasData & 1);
                    case UTLAliasMapSupport::UTL_AM_DIR_MASK:
                        marker_mask = HWXMarkers;
                        return BaseLTSA;
                }
            }
        }
    }
    return -1;
}

// Get timing values: indexed by lts, then marker with period value at NoMarker position
bool MSDHWAGInfo::
GetTiming(std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > &timing) const
{
    if (Parent.IsPeriodDash())
        return false;
    WFTAliasGroupId wagid(Parent.GetWFTAliasGroupId());
    UTLWFTNameSupport wftname(wagid.GetWFTNameId());
    if ((BaseLTSA >= 0) && wftname.Valid()) {
        std::vector<const MSDHWAGInfo *> groups;
        if (GetCompressedGroups(groups) == false)
            return false;
        if (BaseLTSA >= timing.size())
            timing.resize(BaseLTSA + 2);
        std::pair<UTL_StateType, UTL::FloatM> init(UTL_FIRST_STATE, UTL_VOID);
        timing[BaseLTSA].resize(NMarkers + 1, init);
        timing[BaseLTSA + 1].resize(NMarkers + 1, init);
        double per = Parent.GetParent().GetPeriod(wftname.GetID(), 0);
        init.second = per;
        timing[BaseLTSA][NMarkers] = init;
        timing[BaseLTSA + 1][NMarkers] = init;
        int num = 0, gr;
        for (gr = 0; gr < groups.size(); gr++)
            if (groups[gr] -> Events.size() > num)
                num = groups[gr] -> Events.size();
        for (int ii = 0; ii < num; ii++) {
            for (gr = 0; gr < groups.size(); gr++) {
                if (groups[gr] -> Events[ii] > 0) {
                    int index = ii % HWNumMarkers;
                    if (groups[gr] -> MergedExprs[index].Valid()) {
                        init.first = groups[gr] -> Events[ii];
                        init.second = groups[gr] -> MergedExprs[index].GetFloatValue();
                        timing[BaseLTSA + (ii / HWNumMarkers)][index] = init;
                        break;
                    }
                }
            }
        }
        return true;
    }
    return false;
}

int MSDHWAGInfo::
GetLocalExprId(int lts, int mk) const
{
    if ((lts >= BaseLTSA) && (lts <= (BaseLTSA + 1)) && (mk >= 0) && (mk < LocalExprIds.size()) && (LocalExprIds[mk] >= 0)) {
        int offs = (lts - BaseLTSA) * HWNumMarkers;
        int slot = offs + mk;
        if ((slot < Events.size()) && (Events[slot] > UTL_FIRST_STATE))
            return LocalExprIds[mk];
    }
    return -1;
}

std::string MSDHWAGInfo::
FormatCompressVarianceError(int lts, int mk, double val) const
{
    std::string ret;
    if ((lts >= BaseLTSA) && (lts <= (BaseLTSA + 1)) && (mk >= 0) && (mk < LocalExprIds.size()) && (LocalExprIds[mk] >= 0)) {
        const std::set<unsigned int> &CCells = Parent.GetCompositeCells();
        int offs = (lts - BaseLTSA) * HWNumMarkers;
        if ((CCells.size() > 0) && ((offs + mk) < EdgeTypes.size())) {
            UTLCCellSupport ccell(*(CCells.begin()));
            if (ccell.Valid()) {
                char buff[4096];
                sprintf(buff, "\n    WFCell %s %s value %f%s", (const char *)ccell.GetWFCellName(), GetUserEdgeName(EdgeTypes[offs + mk]), (val > 1e-6) ? val * 1e6 : val * 1e9, (val >= 1e-6) ? "us" : "ns");
                ret = buff;
            }
        }
    }
    return ret;
}

// Reset the class to initial state for incremental update 
void MSDHWAGInfo::
Zap()
{
    UTLWFCompilerSupport wfcomp = Parent.GetGenericCompiler();
    LSBits = 0;
    LSBitUsed = 0;
    WaveformLU.first = -1;
    WaveformLU.second = -1;
    if (wfcomp.Valid()) {
        for (int ii = 0; ii < LocalExprIds.size(); ii++)
            if (LocalExprIds[ii] >= 0)
                wfcomp.DeleteLocalExpression(LocalExprIds[ii]);
    }
    LocalExprIds.clear();
    MergedExprs.clear();
    Regs.clear();
    BaseLTSA = -1;
}

XS_Marker MSDHWAGInfo::
GetMarkerForEvent(MSD_EdgeType edge_type, MSD_EventTypes event_type, bool fx2_dvm)
{
    XS_Marker event_marker = NMarkers;
    switch (edge_type) {
        case MSD_ET_DriveData:       event_marker = tgD2; break;
        case MSD_ET_DriveReturn:     event_marker = tgD3; break;
        case MSD_ET_DrivePrecede:    event_marker = tgD1; break;
        case MSD_ET_DriveData2:      event_marker = tgD3; break;
        case MSD_ET_DriveIOStart:    event_marker = tgD1; break;
        case MSD_ET_DriveIOReturn:   event_marker = tgD3; break;
        case MSD_ET_CompareIOStart:  event_marker = tgD4; break;
        case MSD_ET_CompareIOReturn: event_marker = tgD4; break;
        case MSD_ET_CompareData:     event_marker = ((event_type == MSD_CompareDataMidBand) || (event_type == MSD_CompareDataValid)) ? (fx2_dvm == true ? tgR2 : tgR3) : tgR1; break;
        case MSD_ET_CompareClose:    event_marker = ((event_type == MSD_CompareDataMidBand) || (event_type == MSD_CompareDataValid)) ? tgR4 : tgR2; break;
    }
    return event_marker;
}

void MSDHWAGInfo::
DeepCopyLocalExprs(const std::vector<int> &ot)
{
    UTLWFCompilerSupport wfcomp = Parent.GetGenericCompiler();
    if (wfcomp.Valid() && (ot.size() > 0)) {
        LocalExprIds.resize(ot.size(), -1);
        for (int ii = 0; ii < ot.size(); ii++) {
            if (ot[ii] >= 0) {
                UTL::Expression ee = wfcomp.GetLocalExpression(ot[ii]);
                if (ee.Valid()) {
                    UTL::StringS str = ee.GetInputString();
                    if (str.Length() > 0) {
                        LocalExprIds[ii] = wfcomp.AllocateLocalExpression();
                        wfcomp.ChangeLocalExpression(LocalExprIds[ii], (const char *)str);
                    }
                }
            }
        }
    }
}

void MSDHWAGInfo::
DebugDump(FILE *file, int indent) const
{
    if (LSBitUsed > 0) {
        fprintf(file, "%sLSUsed %s, MSD HW content:\n", GetIndent(indent), xs_GetLSBitName(LSBitUsed));
        for (int ii = 0; ii < Regs.size(); ii++)
            if (Regs[ii] > 0)
                fprintf(file, "%s%4s Waveset %d: Event %15s, Reg = %15s, User Expr = %s, \n", GetIndent(indent+1), 
                    GetMarkerName(ii % HWNumMarkers), (ii < HWNumMarkers) ? 0 : 1, xs_GetStateName(Events[ii]), ev_reg_name_to_name(reg_names(Regs[ii])), (const char *)MergedExprs[ii % HWNumMarkers].GetDisplayString());
    }
}

// ***************************************************************************** 
// The MSDHDAGInfo class contains the High Density (HD) AliasGroup functionality
// for running in MSD hardware mode. This is separate from the AliasGroup to be
// able to use it on both the MSDHD (homogeneous MSD HD) and MSDWD (mixed MSD HW
// and HD) classes.

static LSModes xs_GetLSMode(int bits)
{
    if (bits & (1 << LS_Pat2))
        return LS_Pat2;
    if (bits & (1 << LS_Pat3))
        return LS_Pat3;
    if (bits & (1 << LS_Pat4))
        return LS_Pat4;
    if (bits & (1 << LS_High))
        return LS_High;
    if (bits & (1 << LS_Low))
        return LS_Low;
    if (bits & (1 << LS_Off))
        return LS_Off;
    return NumLSModes;
}

MSDHDAGInfo::
MSDHDAGInfo(AliasGroup &parent) : Parent(parent), LSBits(0), LSBitUsed(0), WaveformLU(-1, 1), MergedExprs(), LocalExprIds(), Regs(), Events(), BaseLTSA(-1), EdgeTypes()
{
}

MSDHDAGInfo::
MSDHDAGInfo(AliasGroup &parent, const MSDHDAGInfo &ot) : Parent(parent),
     LSBits(ot.LSBits), LSBitUsed(ot.LSBitUsed), WaveformLU(ot.WaveformLU), BaseLTSA(ot.BaseLTSA),
     MergedExprs(ot.MergedExprs), LocalExprIds(), Regs(ot.Regs), Events(ot.Events), EdgeTypes(ot.EdgeTypes)
{
    DeepCopyLocalExprs(ot.LocalExprIds);
}

MSDHDAGInfo::
~MSDHDAGInfo()
{
    Zap();
}

MSDHDAGInfo &MSDHDAGInfo::
operator = (const MSDHDAGInfo &ot)
{
    Zap();
    LSBits = ot.LSBits;
    LSBitUsed = ot.LSBitUsed;
    WaveformLU = ot.WaveformLU;
    BaseLTSA = ot.BaseLTSA;
    MergedExprs = ot.MergedExprs;
    DeepCopyLocalExprs(ot.LocalExprIds);
    Regs = ot.Regs;
    Events = ot.Events;
    EdgeTypes = ot.EdgeTypes;
    return *this;
}

bool MSDHDAGInfo::
operator == (const MSDHDAGInfo &ot) const
{
    if ((LSBits != ot.LSBits) || (LSBitUsed != ot.LSBitUsed) || (WaveformLU != ot.WaveformLU) || (MergedExprs.size() != ot.MergedExprs.size()))
        return false;
    int ii;
    for (ii = 0; ii < MergedExprs.size(); ii++)
        if (MergedExprs[ii].Valid() != ot.MergedExprs[ii].Valid())
            return false;
    for (ii = 0; ii < MergedExprs.size(); ii++)
        if (MergedExprs[ii].Valid() && (MergedExprs[ii].SameComposition(ot.MergedExprs[ii]) == false))
            return false;
    return true;
}

bool MSDHDAGInfo::
operator != (const MSDHDAGInfo &ot) const
{
    return (*this) != ot;
}

static int xs_num_real_drive_events(const std::vector<std::pair<UTL_StateType, UTL::Expression> > &events)
{
    int ret = 0;
    int io_edge = -1, dt_edge = -1, ndrive = 0;
    for (int ii = 1; ii < events.size(); ii++) {
        if (UTL_HasIO(events[ii].first) && UTL_IsDriverON(events[ii].first)) {	// stand alone driver on
            if (io_edge < 0)
                io_edge = ii;
            ndrive++;
        }
        else if (UTL_HasDrive(events[ii].first)) {
            if ((io_edge >= 0) && (dt_edge < 0))
                dt_edge = ii;
            ndrive++;
        }
    }
    if ((io_edge >= 0) && (dt_edge >= 0) && events[io_edge].second.SameComposition(events[dt_edge].second))
        return ndrive - 1;
    return ndrive;
}

// Resolve waveform usage and find choices
bool MSDHDAGInfo::
Resolve(UTLWFCompilerSupport &wfcomp, UTLAliasMapSupport &amap)
{
    if (wfcomp.Valid() && amap.Valid()) {
        bool status = true;
        const UTL_WaveformLib &dr_table = WFCompilerManager::instance() -> GetTranslationTable(WFCompilerManager::HD_Drive);
        const UTL_WaveformLib &cp_table = WFCompilerManager::instance() -> GetTranslationTable(WFCompilerManager::HD_Compare);
        const char *user_name = WFCompilerManager::instance() -> GetTranslationTableName(WFCompilerManager::HD_Drive);
        int hwtype = WFCompilerManager::GetHardwareType();
        const std::set<unsigned int> &CCells = Parent.GetCompositeCells();
        std::set<unsigned int>::iterator it1;
        if ((WaveformLU.first >= 0) || (WaveformLU.second >= 0)) {
        					// Check to see if the Waveform choices have changed and if so, cause update LSBits
            for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
                UTLCCellSupport ccell(*it1);
                if (ccell.Valid()) {			// This should always be valid or the object structure is broken
                    int dr_index = ccell.GetTranslationTableId(UTL_DriveWFType, hwtype, user_name);
                    if (dr_index != WaveformLU.first)
                        Parent.ResetStatusBit(AliasGroupBuilt);
                    int cp_index = ccell.GetTranslationTableId(UTL_CompareWFType, hwtype, user_name);
                    if (cp_index != WaveformLU.second)
                        Parent.ResetStatusBit(AliasGroupBuilt);
                }
                else { throw std::runtime_error("Internal issue 1 in XS::MSDHDAGInfo::Resolve"); }
            }
        }
        if ((Parent.GetStatus() & AliasGroupBuilt) == 0) {
            LSBits = LSWFAll;
            it1 = CCells.begin();
            UTLCCellSupport ccell(*it1);
            if (ccell.Valid()) {		// This should always be valid or the object structure is broken
		// Find the Waveform LSBit choices, waveforms should have already been validated
                WaveformLU.first = ccell.GetTranslationTableId(UTL_DriveWFType, hwtype, user_name);
                WaveformLU.second = ccell.GetTranslationTableId(UTL_CompareWFType, hwtype, user_name);
                if (WaveformLU.first >= 0) {	// Validate figured out what is expected, this tells us the answer        
                    std::vector<std::pair<UTL_StateType, UTL::Expression> > events;
                    ccell.GetWaveformInfo(UTL_DriveWFType, events);
                    int ndrive = xs_num_real_drive_events(events);
                    if (ndrive > 2)
                        LSBits &= ~LS_Pat2;
                    if (ndrive > 3)
                        LSBits &= ~LS_Pat3;
                    const UTL_UniqueWaveform &dr_unique = dr_table[WaveformLU.first];
                    int num_unique = dr_unique.GetNumWaveforms();
                    for (int wfn = 0; wfn < num_unique; wfn++) {
                        const WaveformData &wf = static_cast<const XS::WaveformData &>(dr_unique[wfn]);
                        LSBits &= wf.GetLSModes();
                    }
                }
                if (WaveformLU.second >= 0) {	// Validate figured out what is expected, this tells us the answer        
                    const UTL_UniqueWaveform &cp_unique = cp_table[WaveformLU.second];
                    int num_unique = cp_unique.GetNumWaveforms();
                    for (int wfn = 0; wfn < num_unique; wfn++) {
                        const WaveformData &wf = static_cast<const XS::WaveformData &>(cp_unique[wfn]);
                        LSBits &= wf.GetLSModes();
                    }
                }
            }
            else { throw std::runtime_error("Internal issue 2 in XS::MSDHDAGInfo::Resolve"); }
        }
        return status;
    }
    return false;
}

// Return the LSBits available
int MSDHDAGInfo::
GetLSBits() const
{
    return LSBits;
}

const int HDNumMarkers = 6;		// tgD1, tgD2, tgD3, tgD4, tgR1, tgR2
const int HDNumRegs = HDNumMarkers * 4;	// 4 wavesets

static bool FilterIO(int num_events, std::vector<std::pair<UTL_StateType, UTL::Expression> > &events)
{
    int orig_num = events.size() - 1;		// take off entry state
    if (orig_num > num_events) {
        for (int ii = 1; ii < events.size() - 1; ii++) {
            if (UTL_HasIO(events[ii].first) && UTL_IsDriverON(events[ii].first)) {	// stand alone driver on
                if (UTL_HasDrive(events[ii + 1].first) && events[ii].second.SameComposition(events[ii + 1].second)) {
                    events[ii].first = UTL_FIRST_STATE;
                    orig_num--;
                    if (orig_num == num_events)
                        return true;
                }
            }
        }
        return (orig_num <= num_events) ? true : false;
    }
    return true;
}

// Finish the resolve using per pin LSBit choice
bool MSDHDAGInfo::
Build(int lsbit, int pin)
{
    WFCompilerSlice &wfcompslice = Parent.GetParent();
    WFCompiler &wfcompiler = wfcompslice.GetParent();
    UTLWFCompilerSupport wfcomp = wfcompiler.GetGenericCompiler();
    if (wfcomp.Valid()) {
        bool status = true;
        int ii = 0;
        LSBitUsed = lsbit;
        bool is_dash = Parent.IsPeriodDash();
		// Process AliasMap information
        UTLAliasMapSupport amap = wfcomp.GetPinAliasMap(pin);
        unsigned int alias_map_id = amap.GetID();
        if (amap.Valid() == false) { throw std::runtime_error("Internal issue 1 in XS::MSDHDAGInfo::Build"); return false; }	// internal error - should not happen
	const std::map<int, UTLAliasMapSupport::UTLAliasInfo> &amap_info = AliasGroup::GetAliasMapInfo(amap.GetID());	// cache of all the AliasMap information
		// Clear out previous build data
        MergedExprs.clear();
        Regs.clear();
        Events.clear();
        EdgeTypes.clear();
        for (ii = 0; ii < LocalExprIds.size(); ii++)
            if (LocalExprIds[ii] >= 0)
                wfcomp.DeleteLocalExpression(LocalExprIds[ii]);
        LocalExprIds.clear();
		// Initialize group data
        MergedExprs.resize(HDNumMarkers,  UTL_VOID);
        LocalExprIds.resize(HDNumMarkers, -1);
        Regs.resize(HDNumRegs, 0);
        Events.resize(HDNumRegs, UTL_FIRST_STATE);
        EdgeTypes.resize(HDNumRegs, MSD_ET_Unknown);

        int num_dr_edges = 0/*, num_cp_edges = 0*/;
        Vx6_Attr &LSAttr = wfcompiler.GetLSAttr(pin);
        if (LSBitUsed == (1 << LS_Pat4)) {
            LSAttr.VDnRnMode(true);
            LSAttr.DnRnMode(Vx6_Attr::D4R0);
            num_dr_edges = 4;
            //num_cp_edges = 0;
        }
        else if (LSBitUsed == (1 << LS_Pat3)) {
            LSAttr.VDnRnMode(true);
            LSAttr.DnRnMode(Vx6_Attr::D3R1);
            num_dr_edges = 3;
            //num_cp_edges = 1;
        }
        else if (LSBitUsed == (1 << LS_Pat2)) {
            LSAttr.VDnRnMode(true);
            LSAttr.DnRnMode(Vx6_Attr::D2R2);
            num_dr_edges = 2;
            //num_cp_edges = 2;
        }
        bool need_io = (LSAttr.VDrvEnable() == FALSE) ? true : false;
        const UTL_WaveformLib &dr_table = WFCompilerManager::instance() -> GetTranslationTable(WFCompilerManager::HD_Drive);
        const UTL_WaveformLib &cp_table = WFCompilerManager::instance() -> GetTranslationTable(WFCompilerManager::HD_Compare);
        const std::set<unsigned int> &CCells = Parent.GetCompositeCells();
        std::set<unsigned int>::iterator it1;
		// sort the CCells into three buckets, drive, compare, and alternative source (DSP, REG, Capture)
        std::set<unsigned int> dr_cells;
        std::set<unsigned int> cp_cells;
        std::set<unsigned int> as_cells;
        for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
            UTLCCellSupport ccell(*it1);
            std::map<int, UTLAliasMapSupport::UTLAliasInfo>::const_iterator it2 = amap_info.find(ccell.GetAliasId());
            if ((ccell.Valid() == false) || (it2 == amap_info.end())) { throw std::runtime_error("Internal issue 2 in XS::MSDHDAGInfo::Build"); return false; }	// internal error - should not happen
            if (it2 -> second.RefAlias == 0) {
                switch(it2 -> second.AliasDirection) {
                    case UTLAliasMapSupport::UTL_AM_DIR_INPUT:
                        dr_cells.insert(*it1);
                        break;
                    case UTLAliasMapSupport::UTL_AM_DIR_OUTPUT:
                    case UTLAliasMapSupport::UTL_AM_DIR_MASK:
                        cp_cells.insert(*it1);
                        break;
                    case UTLAliasMapSupport::UTL_AM_DIR_BOTH: 
                        // Should never get this due to the WFCompiler mode selection. User can't get in here but the unit test can.
			status = false;
			break;
                    default: 
                        break;
                }
            }
            else
                as_cells.insert(*it1);
        }
        if (status == false)
            return status;			// Don't proceed if we already have errors
		// Transfer the expressions to the marker locations as per TranslationTable
        bool check_fx2_hw = wfcompiler.HasFX2HWIssue(pin) ? false /* HELP, need evX2 flag */ : false;
        int dr_pick = -1, cp_pick = -1;

	// Drive waveform resolve
        if ((WaveformLU.first >= 0) && (dr_cells.size() > 0)) {
			// Find first waveform with LS choice and the least number of edges (minimizes retrigger issues)
            const UTL_UniqueWaveform &dr_unique = dr_table[WaveformLU.first];
            int num_unique = dr_unique.GetNumWaveforms();
            int pick = -1, nedges = 1000;
            for (int wfn = 0; wfn < num_unique; wfn++) {
                const WaveformData &wf = static_cast<const XS::WaveformData &>(dr_unique[wfn]);
                if (wf.GetLSModes() & LSBitUsed) {
                    if (dr_pick < 0) {
                        dr_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                    else if (wf.NumEvents() < nedges) {
                        dr_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                }
            }
            if (dr_pick < 0) { throw std::runtime_error("Internal issue 3 in XS::MSDHDAGInfo::Build"); return false; }	// internal error - should not happen
            const WaveformData &wf = static_cast<const XS::WaveformData &>(dr_unique[dr_pick]);
            std::vector<std::pair<UTL_StateType, UTL::Expression> > events;
            it1 = dr_cells.begin();
            UTLCCellSupport ccell(*it1);
            ccell.GetWaveformInfo(UTL_DriveWFType, events);
		// At present, there is a 1 to 1 relationship between the TranslationTable and user waveform due
 		// to the minimum number of edge rule above. This can change in the future to which this algorithm
		// will have to made much more intelligent.

            if ((nedges > num_dr_edges) && (FilterIO(num_dr_edges, events) == false)) {
                char buff[1024];
                PinM PMPin = UTL_GetPinMFromPgid(pin);
                sprintf(buff, "PatternSetup %s, Pin %s, WaveformTable Row %s: Unable to compress drive edges down to %d edges.", 
                        (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)ccell.GetWFCellName(), num_dr_edges);
                wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                status = false;
            }
            for (it1 = dr_cells.begin(); it1 != dr_cells.end(); ++it1) {
                UTLCCellSupport ccell(*it1);
                int alias_id = ccell.GetAliasId();
                int group_id = ccell.GetWFCGroupIndex();
                const MSDValidAlias &msd_alias = MSDAliasGroup::GetValidAlias(alias_map_id, alias_id);
                if ((group_id < 0) || (alias_id < 0) || (msd_alias.Event == MSD_InvalidEvent))
                    continue;
                MSD_EventTypes event_type = msd_alias.Event;
                UTL_StateType entry_state = events[0].first;
                DriverState dr_state = GetDriverState(entry_state);
			// Get the pattern data to be loaded for the given aliasid
                int alias_pat_data = msd_alias.PatData;
                int offs = (alias_pat_data & 3) * HDNumMarkers;	// four banks of X/L, -/H, 0/M, 1/V
                switch (LSAttr.WaveformDirection()) {
                    case Vx6_Attr::In:  dr_state = DriverOn;        break; // For pure Input  pins, driver is On
                    case Vx6_Attr::Out: dr_state = ImpliedDriverOn; break; // For pure Output pins, driver is Off
                    case Vx6_Attr::InOut: // For Bidirect pins, Use the entry state to decides the driver state
                    default: 
                        if (dr_state == LastDriverState)
                            dr_state = ImpliedDriverOn; // If unknown entry state, infer it as ImpliedDriverOn.
                        break;
                 }
			// process the waveform
		 for (ii = 1; ii < events.size(); ii++) {
                     if (events[ii].first == UTL_FIRST_STATE)
                         continue;
                     UTL_StateType wff_event = UTL_DMSDDataState(events[ii].first, alias_pat_data & 0x3);
                     if ((need_io == false) && (UTL_HasIO(wff_event) == true)) {	// might have to filter out I/O edge
                         if (UTL_IsDriverON(wff_event) && (dr_state != DriverOn))
                             dr_state = DriverOn;
                         else if (UTL_IsDriverOFF(wff_event) && (dr_state != ImpliedDriverOn))
                              dr_state = ImpliedDriverOn;
                         continue; 	// with next event, ignoring the IO event
                     }
                     XS_Marker marker = GetMarkerForEvent(wf.GetEdgeType(ii), event_type, LSBitUsed, need_io ? UTL_IsDriverON(wff_event) && (dr_state == ImpliedDriverOn) : true);
                     if ((marker <= tgD4) && (Regs[marker + offs] <= 0)) {
                        MergedExprs[marker] = events[ii].second;                    
                        Regs[marker + offs] = MSD_DriveEventToMarkers[marker][MSD_StateTypesToTGEvents[wff_event][dr_state]];
                        Events[marker + offs] = xs_GetRealEvent(wff_event, dr_state);
                        EdgeTypes[marker + offs] = wf.GetEdgeType(ii);
                    }
			// Update the driver state
                    if (UTL_IsDriverON(wff_event) && (dr_state != DriverOn))
                        dr_state = DriverOn;
                    else if (UTL_IsDriverOFF(wff_event) && (dr_state != ImpliedDriverOn))
                        dr_state = ImpliedDriverOn;
                }
            }
        }
        else if (dr_cells.size() > 0) {
		// Is this caught earlier? Need to figure that out and if not, generate a user error
        }

	// Compare waveform resolve
        if ((WaveformLU.second >= 0) && (cp_cells.size() > 0)) {

			// Find first waveform with LS choice and the least number of edges (minimizes retrigger issues)
            const UTL_UniqueWaveform &cp_unique = cp_table[WaveformLU.second];
            int num_unique = cp_unique.GetNumWaveforms();
            int pick = -1, nedges = 1000;
            for (int wfn = 0; wfn < num_unique; wfn++) {
                const WaveformData &wf = static_cast<const XS::WaveformData &>(cp_unique[wfn]);
                if (wf.GetLSModes() & LSBitUsed) {
                    if (cp_pick < 0) {
                        cp_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                    else if (wf.NumEvents() < nedges) {
                        cp_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                }
            }
            if (cp_pick < 0) { throw std::runtime_error("Internal issue 4 in XS::MSDHDAGInfo::Build"); return false; }	// internal error - should not happen
            const WaveformData &wf = static_cast<const XS::WaveformData &>(cp_unique[cp_pick]);
            std::vector<std::pair<UTL_StateType, UTL::Expression> > events;
            it1 = cp_cells.begin();
            UTLCCellSupport ccell(*it1);
            ccell.GetWaveformInfo(UTL_CompareWFType, events);
		// At present, there is a 1 to 1 relationship between the TranslationTable and user waveform due
 		// to the minimum number of edge rule above. This can change in the future to which this algorithm
		// will have to made much more intelligent.

            bool off_time_relocated = false;
            for (it1 = cp_cells.begin(); it1 != cp_cells.end(); ++it1) {
                UTLCCellSupport ccell(*it1);
                int alias_id = ccell.GetAliasId();
                int group_id = ccell.GetWFCGroupIndex();
                const MSDValidAlias &msd_alias = MSDAliasGroup::GetValidAlias(alias_map_id, alias_id);
                if ((group_id < 0) || (alias_id < 0) || (msd_alias.Event == MSD_InvalidEvent))
                    continue;
                MSD_EventTypes event_type = msd_alias.Event;
                                // Exception for handling 'X' alias for pure input and pure output pins
                if ((event_type == MSD_CompareMask) && ((LSAttr.WaveformDirection () == Vx6_Attr::In) || (LSAttr.WaveformDirection () == Vx6_Attr::Out))) 
                    continue;
                UTL_StateType entry_state = events[0].first;
                DriverState dr_state = GetDriverState(entry_state);
			// Get the pattern data to be loaded for the given aliasid
                int alias_pat_data = msd_alias.PatData;
                int offs = (alias_pat_data & 3) * HDNumMarkers;	// four banks of X/L, -/H, 0/M, 1/V
                switch (LSAttr.WaveformDirection()) {
                    case Vx6_Attr::In:  dr_state = DriverOn;        break; // For pure Input  pins, driver is On
                    case Vx6_Attr::Out: dr_state = ImpliedDriverOn; break; // For pure Output pins, driver is Off
                    case Vx6_Attr::InOut: // For Bidirect pins, Use the entry state to decides the driver state
                    default: 
                        if (dr_state == LastDriverState)
                            dr_state = ImpliedDriverOn; // If unknown entry state, infer it as ImpliedDriverOn.
                        break;
                 }
			// process the waveform
		 for (ii = 1; ii < events.size(); ii++) {
                     UTL_StateType wff_event = UTL_DMSDDataState(events[ii].first, alias_pat_data & 0x3);
                     if (check_fx2_hw && (UTL_IsWindowEvent(wff_event) == true)) {
                         char buff[4096];
                         PinM PMPin = UTL_GetPinMFromPgid(pin);
                         sprintf(buff, "PatternSetup %s, Pin %s: Window strobes are not supported on FX2 digital utilizing evX2 PatternMode. Window strobe detected in Waveform row %s.",
                             (const char *)wfcomp.GetParentName (), (const char *)PMPin.GetName(), (const char *)ccell.GetWFCellName ());
                         wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                         status = false;
                     }
                     if ((need_io == false) && (UTL_HasIO(wff_event) == true)) {	// might have to filter out I/O edge
                         if (UTL_IsDriverON(wff_event) && (dr_state != DriverOn))
                             dr_state = DriverOn;
                         else if (UTL_IsDriverOFF(wff_event) && (dr_state != ImpliedDriverOn))
                              dr_state = ImpliedDriverOn;
                         continue; 	// with next event, ignoring the IO event
                     }
                     if ((event_type == MSD_CompareMask) && (UTL_HasIO(wff_event) == false))
                         continue;		// filter out mask edge
                     XS_Marker marker = GetMarkerForEvent(wf.GetEdgeType(ii), event_type, LSBitUsed, need_io ? UTL_HasIO(wff_event) : false);
                     int r_offs = UTL_IsDriverOFF(wff_event) ? 0 : offs;
                     if ((marker < HDNumMarkers) && (Regs[marker + r_offs] <= 0)) {
                         int event_reg = FIRST_REG;
                         if (marker <= tgD4) {
				// There is an exception where we can let T3 do the drive off if it is different than the drive on timing
                             if ((LSBitUsed == (1 << LS_Pat3)) && MergedExprs[marker].Valid() && UTL_IsDriverOFF(wff_event) && 
                                 (marker == tgD1) && ((MergedExprs[tgD3].Valid() == false) || off_time_relocated) && (MergedExprs[marker].SameComposition(events[ii].second) == false)) {
                                     marker = tgD3;
                                     off_time_relocated = true;
                             }
                             event_reg = MSD_DriveEventToMarkers[marker][MSD_StateTypesToTGEvents[wff_event][dr_state]];
                         }
                         else if (marker <= tgR4) 
                             event_reg = MSD_CompareEventToMarkers[marker - tgR1][MSD_StateTypesToTGEvents[wff_event][dr_state]];
                         if (event_reg > 0) {
                             if (MergedExprs[marker].Valid() && UTL_IsDriverOFF(wff_event)) {
                                 if (MergedExprs[marker].SameComposition(events[ii].second) == false) {
                                     char buff[1024];
                                     PinM PMPin = UTL_GetPinMFromPgid(pin);
                                     sprintf(buff, "PatternSetup %s, Pin %s, WaveformTable Row %s, Compare edge %d: DriveOff timing Expression must be composed the same as DriveOn timing for this waveform.", 
                                         (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)ccell.GetWFCellName(), ii);
                                     wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                                     status = false;
                                 }
                                 else if (MergedExprs[marker].Valid() == false)			// Driver off goes int waveset 0 only
                                     MergedExprs[marker] = events[ii].second;
                                 Regs[marker] = event_reg;
                                 Events[marker] = wff_event;
                                 EdgeTypes[marker + r_offs] = wf.GetEdgeType(ii);
                             }
                             else {
                                 MergedExprs[marker] = events[ii].second;                    
                                 Regs[marker + r_offs] = event_reg;
                                 Events[marker + r_offs] = wff_event;
                                 EdgeTypes[marker + r_offs] = wf.GetEdgeType(ii);
                             }
                         }
                    }
			// Update the driver state
                    if (UTL_IsDriverON(wff_event) && (dr_state != DriverOn))
                        dr_state = DriverOn;
                    else if (UTL_IsDriverOFF(wff_event) && (dr_state != ImpliedDriverOn))
                        dr_state = ImpliedDriverOn;
                }
            }
        }
        else if (cp_cells.size() > 0) {
		// Is this caught earlier? Need to figure that out and if not, generate a user error
        }
        if (status) {
            for (ii = 0; ii < MergedExprs.size(); ii++)
                if (MergedExprs[ii].Valid())
                    LocalExprIds[ii] = wfcomp.AllocateLocalExpression(MergedExprs[ii]);
        }
        return status;
    }
    return false;
}

bool MSDHDAGInfo::
GetCompressedGroups(std::vector<const MSDHDAGInfo *> &groups, int lts) const
{
    groups.clear();
    int rlts = (lts < 0) ? BaseLTSA : lts; 
    std::set<int> ags = Parent.GetParent().GetCompressAliasGroups(Parent.GetPin(), WFCT_MSDHD, rlts);
    if (ags.empty() && (lts < 0))
        ags = Parent.GetParent().GetCompressAliasGroups(Parent.GetPin(), WFCT_MSDHD, BaseLTSA + 1);
    if (ags.empty() && (lts < 0))
        ags = Parent.GetParent().GetCompressAliasGroups(Parent.GetPin(), WFCT_MSDHD, BaseLTSA + 2);
    if (ags.empty() && (lts < 0))
        ags = Parent.GetParent().GetCompressAliasGroups(Parent.GetPin(), WFCT_MSDHD, BaseLTSA + 3);
    if (ags.empty()) {
        groups.push_back(this);
        return true;
    }
    const AliasGroup *first_group = Parent.GetParent().GetGroup(Parent.GetPin(), *(ags.begin()));
    if ((first_group == NULL) || (first_group != &Parent))
        return false;			// only the first group in the set prints the info
    WFCompilerSlice &wfcompslice = Parent.GetParent();
    int pin = Parent.GetPin();
    for (std::set<int>::iterator it1 = ags.begin(); it1 != ags.end(); ++it1) {
        const MSDAliasGroup *AG = static_cast<const MSDAliasGroup *>(wfcompslice.GetGroup(pin, *it1));
        if (AG != NULL)
            groups.push_back(&(AG -> HDInfo));
    }
    return (groups.size() > 0) ? true : false;
}

// Process the PinMCL information
void MSDHDAGInfo::
ProcessPinMCL(int handle, int hwtype, intptr_t &driver_id, const UTL::Expression &pin_ee, int &flags, unsigned int segment_id, std::vector<std::vector<std::vector<bool> > > &done)
{
    if (Parent.IsPeriodDash())
        return;			// Don't load any timing for a DASH WFTRef
    UTLWFCompilerSupport wfcomp = Parent.GetGenericCompiler();
    int ii;
    if (wfcomp.Valid() && (BaseLTSA >= 0)) {
        Expression t0_expr = Parent.GetParent().GetParent().GetT0Expr();
        if ((flags & MSDHD) == 0) {			// this is needed once per every pin group per PinConfig
            wfcomp.AddMarkerHardwareCell(handle, hwtype, DIGITAL_PR_MCL_TIMING, driver_id, TGMODE, pin_ee, t0_expr, EVr_TGMODE_MSD_MODE | TSF_PatGen2_8CM, segment_id);
            Vx6_Attr &LSAttr = Parent.GetParent().GetParent().GetLSAttr(Parent.GetPin());
            wfcomp.AddMarkerHardwareCell(handle, hwtype, DIGITAL_PR_MCL_TIMING, driver_id, SETUP, pin_ee, t0_expr, LSAttr.GetSetupAttr() | TSF_PatGen2_8CM, segment_id);
            flags |= MSDHD;
        }
        if (done[WFCT_MSDHD][BaseLTSA][NMarkers] == false) {
            int ts_with_range = (BaseLTSA & EVr_TIMESET_RANGE_START_MASK) | (((BaseLTSA + 3) << EVr_TIMESET_RANGE_STOP_SHIFT) & EVr_TIMESET_RANGE_STOP_MASK) | EVr_TIMESET_RANGE_NON_EMR_BIT;
            wfcomp.AddMarkerHardwareCell(handle, hwtype, DIGITAL_PR_MCL_TIMING, driver_id, FATGEV_NOA, pin_ee, t0_expr, ts_with_range | TSF_PatGen2_8CM, segment_id);
            for (ii = 0; ii < 4; ii++)
                done[WFCT_MSDHD][BaseLTSA + ii][NMarkers] = true;
        }
        int num = Events.size();
        for (ii = 0; ii < num; ii++) {
            int waveset = ii / HDNumMarkers;
            int lts = BaseLTSA + waveset;
            int marker = ii % HDNumMarkers;
            if ((Events[ii] > UTL_FIRST_STATE) && (done[WFCT_MSDHD][lts][marker] == false) && MergedExprs[ii % HDNumMarkers].Valid()) {
                int expr_id = Parent.GetParent().GetCompressedTiming(Parent.GetPin(), WFCT_MSDHD, marker, lts);
                if (expr_id < 0)
                    expr_id = LocalExprIds[marker];
                if (expr_id >= 0) {
                    Expression ee = wfcomp.GetLocalExpression(expr_id);
                    wfcomp.AddMarkerHardwareCell(handle, hwtype, DIGITAL_PR_MCL_TIMING, driver_id, Regs[ii], pin_ee, ee, (BaseLTSA + waveset) | EVr_TIMESET_RANGE_NON_EMR_BIT | TSF_PatGen2_8CM, segment_id);
                    done[WFCT_MSDHD][lts][marker] = true;
                }
            }
        }
    }
}

static bool ValidMarker(LSModes mode, int marker)
{
    switch(mode) {
        case LS_Pat2: 	return ((marker == tgD1) || (marker == tgD2) || (marker == tgR1) || (marker == tgR2)) ? true : false;
        case LS_Pat3: 	return ((marker == tgD1) || (marker == tgD2) || (marker == tgD3) || (marker == tgR2)) ? true : false;
        case LS_Pat4: 	return ((marker == tgD1) || (marker == tgD2) || (marker == tgD3) || (marker == tgD4)) ? true : false;
        default:	return false;
    }
}

void MSDHDAGInfo::
PrintPinInfo(int lts, int indent, int &flags) const
{
    if (Parent.IsPeriodDash())
        return;			// Don't load any timing for a DASH WFTRef
    UTLWFCompilerSupport wfcomp = Parent.GetGenericCompiler();
    if (wfcomp.Valid() && (BaseLTSA >= 0)) {
        std::vector<const MSDHDAGInfo *> groups;
        if (GetCompressedGroups(groups, lts) == false)
            return;
        LSModes lsmode = xs_GetLSMode(LSBitUsed);
        int ii, gr;
        if ((flags & MSDHD) == 0) {			// show the header for HD
            fprintf(stdout, "\n%sMSD 32 (MSD hardware mode, 32 pin configuration): %s\n", GetIndent(indent), (lsmode == LS_Pat2) ? "D2R2 (2 drive markers, 2 response markers)" : 
                (lsmode == LS_Pat3) ? "D3R1 (3 drive markers, 1 response marker)" : "D4R0 (4 drive markers, 0 response markers)");
            fprintf(stdout, "%sLTS ", GetIndent(indent));
            for (ii = 0; ii < HDNumMarkers; ii++) {
                if (ValidMarker(lsmode, ii)) {
                    if (ii < tgR1)
                        fprintf(stdout, "%s Event   %s Value   ", GetMarkerUserName(ii), GetMarkerUserName(ii));
                    else
                        fprintf(stdout, "%s Event         %s Value   ", GetMarkerUserName(ii), GetMarkerUserName(ii));
                }
            }
            fprintf(stdout, "\n");
            fprintf(stdout, "%s---", GetIndent(indent));
            for (ii = 0; ii < HDNumMarkers; ii++) {
                if (ValidMarker(lsmode, ii)) {
                    if (ii < tgR1)
                        fprintf(stdout, "|---------------------");
                    else
                        fprintf(stdout, "|---------------------------");
                }
            }
            fprintf(stdout, "\n");
            flags |= MSDHD;
        }
        int offs = (lts & 3) * HDNumMarkers;
        int num = 0;
        for (gr = 0; gr < groups.size(); gr++)
            if (groups[gr] -> Events.size() > num)
                num = groups[gr] -> Events.size();
        num = (num < (offs + HDNumMarkers)) ? num - offs: HDNumMarkers;
        fprintf(stdout, "%s%-3d", GetIndent(indent), lts);
        for (ii = 0; ii < num; ii++) {
            if (ValidMarker(lsmode, ii)) {
                bool found = false;
                for (gr = 0; gr < groups.size(); gr++) {
                    if (groups[gr] -> Events[ii + offs] > 0) {
                        if (ii < tgR1)
                            fprintf(stdout, " %-10s %-10s", xs_GetStateName(groups[gr] -> Events[ii + offs]), (const char *)groups[gr] -> MergedExprs[ii].GetDisplayString());
                        else
                            fprintf(stdout, " %-16s %-10s", xs_GetStateName(groups[gr] -> Events[ii + offs]), (const char *)groups[gr] -> MergedExprs[ii].GetDisplayString());
                        found = true;
                        break;
                    }
                    else if ((ii == 0) && (groups[gr] -> Events[0] > 0)) {		// Pick up the driver off event if its available
                        fprintf(stdout, " %-10s %-10s", xs_GetStateName(groups[gr] -> Events[0]), (const char *)groups[gr] -> MergedExprs[0].GetDisplayString());
                        found = true;
                        break;
                    }
                }
                if (found == false) {
                    if (ii < tgR1)
                        fprintf(stdout, " %10s %10s", "  ", "  ");
                    else
                        fprintf(stdout, " %16s %10s", "  ", "  ");
                }
            }
        }
        fprintf(stdout, "\n");
    }
}

const int HDD2R2Markers = (1 << tgD1) | (1 << tgD2);
const int HDD3R1Markers = (1 << tgD1) | (1 << tgD2) | (1 << tgD3);
const int HDD4R0Markers = (1 << tgD1) | (1 << tgD2) | (1 << tgD3) | (1 << tgD4);
const int HDCpMarkers   = (1 << tgD1) | (1 << tgR1) | (1 << tgR2);
const int HDXMarkers    = (1 << tgD1);

// Resource Allocator has done its job, tell all the alias groups to update accordingly.
void MSDHDAGInfo::
FinishResolve()
{
    if (Parent.IsPeriodDash())
       return;
    WFTAliasGroupId wagid(Parent.GetWFTAliasGroupId());
    UTLWFTNameSupport wftname(wagid.GetWFTNameId());
    BaseLTSA = -1;
    ResAllocatorSlice *RAS = Parent.GetParent().GetResourceAllocator();
    if (wftname.Valid() && (RAS != NULL)) {
        int pltsa = RAS -> GetPeriodLTSA(wftname);
        if (pltsa >= 0)
            BaseLTSA = (pltsa & 0xFFFFFE) * 2;
    }
}

// Get the LTS Address for specified CCell
int MSDHDAGInfo::
GetLTSA(unsigned int alias_map_id, unsigned int cellid, int &marker_mask) const
{
    if (Parent.IsPeriodDash())
       return -1;
    UTLAliasMapSupport amap(alias_map_id);
    UTLCCellSupport ccell(cellid);
    if (ccell.Valid() && amap.Valid()) {
	const std::map<int, UTLAliasMapSupport::UTLAliasInfo> &amap_info = AliasGroup::GetAliasMapInfo(amap.GetID());	// cache of all the AliasMap information
        std::map<int, UTLAliasMapSupport::UTLAliasInfo>::const_iterator it2 = amap_info.find(ccell.GetAliasId());   
        if (it2 != amap_info.end()) {
            marker_mask = 0;
            if (it2 -> second.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_PREVIOUS)
                return -1;
            LSModes lsmode = xs_GetLSMode(LSBitUsed);
            switch(it2 -> second.AliasDirection) {
                case UTLAliasMapSupport::UTL_AM_DIR_INPUT: 	
                    switch(lsmode) {
                        case LS_Pat2:
                            marker_mask = HDD2R2Markers;
                            break;
                        case LS_Pat3:
                            marker_mask = HDD3R1Markers;
                            break;
                        case LS_Pat4:
                            marker_mask = HDD4R0Markers;
                            break;
                    }
                    return BaseLTSA + 2 + (it2 -> second.AliasData & 1);
                case UTLAliasMapSupport::UTL_AM_DIR_OUTPUT:
                    marker_mask = HDCpMarkers;
                    return BaseLTSA + ((it2 -> second.AliasData & 0x100) ? 2 : 0) + (it2 -> second.AliasData & 1);
                case UTLAliasMapSupport::UTL_AM_DIR_MASK:
                    marker_mask = HDXMarkers;
                    return BaseLTSA;
                default:
                    break;
            }
        }
    }
    marker_mask = 0;
    return -1;
}

// Get timing values: indexed by lts, then marker with period value at NoMarker position
bool MSDHDAGInfo::
GetTiming(std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > &timing) const
{
    if (Parent.IsPeriodDash())
       return false;
    WFTAliasGroupId wagid(Parent.GetWFTAliasGroupId());
    UTLWFTNameSupport wftname(wagid.GetWFTNameId());
    ResAllocatorSlice *RAS = Parent.GetParent().GetResourceAllocator();
    if (wftname.Valid() && (BaseLTSA >= 0)) {
        std::vector<const MSDHDAGInfo *> groups;
        if (GetCompressedGroups(groups) == false)
            return false;
        if (BaseLTSA >= timing.size())
            timing.resize(BaseLTSA + 4);
        std::pair<UTL_StateType, UTL::FloatM> init(UTL_FIRST_STATE, UTL_VOID);
        int ii, gr;
        for (ii = 0; ii < 4; ii++)
            timing[BaseLTSA + ii].resize(NMarkers + 1, init);
        double per = Parent.GetParent().GetPeriod(wftname.GetID(), 0);
        init.second = per;
        for (ii = 0; ii < 4; ii++)
            timing[BaseLTSA + ii][NMarkers] = init;
        int num = 0;
        for (gr = 0; gr < groups.size(); gr++)
            if (groups[gr] -> Events.size() > num)
                num = groups[gr] -> Events.size();
        for (ii = 0; ii < num; ii++) {
            int index = ii % HDNumMarkers;
            for (gr = 0; gr < groups.size(); gr++) {
                if ((ii < groups[gr] -> Events.size()) && ((groups[gr] -> Events[ii] > 0) || ((index == 0) && (groups[gr] -> Events[0] > 0)))) {
                    if (groups[gr] -> MergedExprs[index].Valid()) {
                        int this_lts = BaseLTSA + (ii / HDNumMarkers);
                        init.first = (groups[gr] -> Events[ii] > 0) ? groups[gr] -> Events[ii] : groups[gr] -> Events[0];	// will be Events[0] only on tgD1, this captures the DriveOff event for compare
                        init.second = groups[gr] -> MergedExprs[index].GetFloatValue();
                        timing[this_lts][index] = init;
                        break;
                    }
                }
            }
        }
        return true;
    }
    return false;
}

int MSDHDAGInfo::
GetLocalExprId(int lts, int mk) const
{
    if ((lts >= BaseLTSA) && (lts <= (BaseLTSA + 3)) && (mk >= 0) && (mk < LocalExprIds.size()) && (LocalExprIds[mk] >= 0)) {
        int offs = (lts - BaseLTSA) * HDNumMarkers;
        int slot = offs + mk;
        if ((slot < Events.size()) && (Events[slot] > UTL_FIRST_STATE))
            return LocalExprIds[mk];
    }
    return -1;
}

std::string MSDHDAGInfo::
FormatCompressVarianceError(int lts, int mk, double val) const
{
    std::string ret;
    if ((lts >= BaseLTSA) && (lts <= (BaseLTSA + 3)) && (mk >= 0) && (mk < LocalExprIds.size()) && (LocalExprIds[mk] >= 0)) {
        const std::set<unsigned int> &CCells = Parent.GetCompositeCells();
        int offs = (lts - BaseLTSA) * HDNumMarkers;
        if ((CCells.size() > 0) && ((offs + mk) < EdgeTypes.size())) {
            UTLCCellSupport ccell(*(CCells.begin()));
            if (ccell.Valid()) {
                char buff[4096];
                sprintf(buff, "\n    WFCell %s %s value %f%s", (const char *)ccell.GetWFCellName(), GetUserEdgeName(EdgeTypes[offs + mk]), (val > 1e-6) ? val * 1e6 : val * 1e9, (val >= 1e-6) ? "us" : "ns");
                ret = buff;
            }
        }
    }
    return ret;
}

// Reset the class to initial state for incremental update 
void MSDHDAGInfo::
Zap()
{
    UTLWFCompilerSupport wfcomp = Parent.GetGenericCompiler();
    LSBits = 0;
    LSBitUsed = 0;
    BaseLTSA = -1;
    WaveformLU.first = -1;
    WaveformLU.second = -1;
    if (wfcomp.Valid()) {
        for (int ii = 0; ii < LocalExprIds.size(); ii++)
            if (LocalExprIds[ii] >= 0)
                wfcomp.DeleteLocalExpression(LocalExprIds[ii]);
    }
    LocalExprIds.clear();
    MergedExprs.clear();
    Regs.clear();
}

XS_Marker MSDHDAGInfo::
GetMarkerForEvent(MSD_EdgeType edge_type, MSD_EventTypes event_type, int lsbit, bool has_io)
{
    if (lsbit == (1 << LS_Pat4)) {		// D4R0
        switch(edge_type) {
            case MSD_ET_DriveData:       return tgD2;
            case MSD_ET_DriveReturn:     return tgD3;
            case MSD_ET_DrivePrecede:    return tgD1;
            case MSD_ET_DriveData2:      return tgD3;
            case MSD_ET_DriveIOStart:    return tgD1;
            case MSD_ET_DriveIOReturn:   return tgD4;
            default:
                break;
        }
    }
    else if (lsbit == (1 << LS_Pat3)) {		// D3R1
        switch(edge_type) {
            case MSD_ET_DriveData:       return tgD2;
            case MSD_ET_DriveReturn:     return tgD3;
            case MSD_ET_DrivePrecede:    return tgD1;
            case MSD_ET_DriveData2:      return tgD3;
            case MSD_ET_DriveIOStart:    return tgD1;
            case MSD_ET_DriveIOReturn:   return tgD3;
            case MSD_ET_CompareIOStart:  return tgD1;
            case MSD_ET_CompareIOReturn: return tgD3;
            case MSD_ET_CompareData:     return tgR2;
            default:
                break;
        }
    }
    else if (lsbit == (1 << LS_Pat2)) {		// D2R2
        switch(edge_type) {
            case MSD_ET_DriveData:       return has_io ? tgD1 : tgD2;
            case MSD_ET_DriveReturn:     return tgD2;
            case MSD_ET_DrivePrecede:    return tgD1;
            case MSD_ET_DriveData2:      return tgD2;
            case MSD_ET_DriveIOStart:    return tgD1;
            case MSD_ET_DriveIOReturn:   return tgD2;
            case MSD_ET_CompareIOStart:  return tgD1;
            case MSD_ET_CompareIOReturn: return tgD2;
            case MSD_ET_CompareData:     return tgR1;
            case MSD_ET_CompareClose:    return tgR2;
            default:
                break;
        }
    }
    return NMarkers;				// must be Off, Low, or High
}

void MSDHDAGInfo::
DeepCopyLocalExprs(const std::vector<int> &ot)
{
    UTLWFCompilerSupport wfcomp = Parent.GetGenericCompiler();
    if (wfcomp.Valid() && (ot.size() > 0)) {
        LocalExprIds.resize(ot.size(), -1);
        for (int ii = 0; ii < ot.size(); ii++) {
            if (ot[ii] >= 0) {
                UTL::Expression ee = wfcomp.GetLocalExpression(ot[ii]);
                if (ee.Valid()) {
                    UTL::StringS str = ee.GetInputString();
                    if (str.Length() > 0) {
                        LocalExprIds[ii] = wfcomp.AllocateLocalExpression();
                        wfcomp.ChangeLocalExpression(LocalExprIds[ii], (const char *)str);
                    }
                }
            }
        }
    }
}

void MSDHDAGInfo::
DebugDump(FILE *file, int indent) const
{
    if (LSBitUsed > 0) {
        fprintf(file, "%sLSUsed %s, MSD HD content:\n", GetIndent(indent), xs_GetLSBitName(LSBitUsed, true));
        for (int ii = 0; ii < Regs.size(); ii++)
            if (Regs[ii] > 0)
                fprintf(file, "%s%4s Waveset %d: Event %15s, Reg = %15s, User Expr = %s\n", GetIndent(indent+1), 
                    GetMarkerName(ii % HDNumMarkers), ii / HDNumMarkers, xs_GetStateName(Events[ii]), ev_reg_name_to_name(reg_names(Regs[ii])), (const char *)MergedExprs[ii % HDNumMarkers].GetDisplayString());
    }
}

// ***************************************************************************** 

MSDHWPMInfo::
MSDHWPMInfo(PinModeRow &parent) : Parent(parent)
{
}

MSDHWPMInfo::
~MSDHWPMInfo()
{
}


// Resolve the register settings
bool MSDHWPMInfo::
Resolve()
{
    bool status = true;
    WFCompiler &wfcompiler = Parent.GetWFCompiler();
    utl_IPinML ipins = UTL_GetInternalPinML(Parent.Pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    int num_pgids = wfcompiler.GetNumPgids();
    for (utl_IPinMLIter pIter = ipins.Begin(NO_SITES); !pIter.End (); ++pIter) {
        int pin = (*pIter).GetPgid();
        if ((pin >= 0) && (pin < num_pgids)) {
            Vx6_Attr &LSAttr = wfcompiler.GetLSAttr(pin);
            Parent.ResolveBaselineLS(MSDHW, LSAttr);	// Initialize common section, may be initialized by peers
        }
    }
    return status;
}

// Return a XS specific signature of the PinMode usage
int MSDHWPMInfo::
GetPinModeSignature() const
{
	// No local data to worry about
    return 0;
}


void MSDHWPMInfo::
DebugDump(FILE *file, int indent) const
{
	// No local data to worry about
}

// ***************************************************************************** 

MSDHDPMInfo::
MSDHDPMInfo(PinModeRow &parent) : Parent(parent)
{
}

MSDHDPMInfo::
~MSDHDPMInfo()
{
}


// Resolve the register settings
bool MSDHDPMInfo::
Resolve()
{
    bool status = true;
    WFCompiler &wfcompiler = Parent.GetWFCompiler();
    utl_IPinML ipins = UTL_GetInternalPinML(Parent.Pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    int num_pgids = wfcompiler.GetNumPgids();
    for (utl_IPinMLIter pIter = ipins.Begin(NO_SITES); !pIter.End (); ++pIter) {
        int pin = (*pIter).GetPgid();
        if ((pin >= 0) && (pin < num_pgids)) {
            Vx6_Attr &LSAttr = wfcompiler.GetLSAttr(pin);
            Parent.ResolveBaselineLS(MSDHD, LSAttr);	// Initialize common section, may be initialized by peers
        }
    }
    return status;
}

// Return a XS specific signature of the PinMode usage
int MSDHDPMInfo::
GetPinModeSignature() const
{
	// No local data to worry about
    return 0;
}


void MSDHDPMInfo::
DebugDump(FILE *file, int indent) const
{
	// No local data to worry about
}

