////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  testScape_obj.hxx
//
// Purpose: Include file that defined an object that has Testscape objects
//          for use in checkers.
//
// History:
//          060201 -mpb- Rev. 1.0  Created
//          060623 -mpb- Rev. 1.1  Add functions for RegCap burst mode test.
//          060804 -mpb- Rev. 1.2  SPR 107986 - Add new burst function that doesn't
//                                 force idle.
//          070208 -mpb- Rev. 1.3  SPR 111698 - Add board IDs for HV, HS and HD PECs.
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef TESTSCAPE_OBJ_HXX
#define TESTSCAPE_OBJ_HXX

#if !defined(TR_TYPEDEFS)
#endif

#if !defined(__REGISTER_NAMES_H__)
#endif

#if !defined(SHMEM_STRUCT_H)
#endif

#if !defined(TESTER_STRUCT_H)
#endif

#if !defined(TM_GLOBALS_H)
#include <tm_globals.h>  //for EVt
#endif

#if !defined(PIN_GROUP_ID_HXX)
#endif

#if !defined(MULTI_FLOAT_HXX)
#endif

#if !defined(EVM_INCLUDE_H)
#include "msd/etic/EVm_Include.h"  //for MSD enums
#endif

#if !defined(EVM_INCLUDE_H)
#endif

#define EVt_CONNECTED_TO_TESTER tr_sp->hwp_to_hw
#define PEC_FX_BOARD_ID     0x03F0
#define PEC_HV_BOARD_ID     0x0426
#define PEC_HS_BOARD_ID     0x0424
#define PEC_HD_BOARD_ID     0x0425
#define FAC_FX_BOARD_ID     0X03F1
#define TMBD_FX_BOARD_ID    0x03F2
#define REFCLK_FX_BOARD_ID  0X03F4
const char *EVc_getname_from_regname(reg_names reg);
int Get_PecFx_Slot(int32 boardnum);
int Get_TmbdFx_Slot(int32 boardnum);

enum FX1_TemperatureType
{
   TMBD_FX_TEMP,
   FAC_FX_TEMP,
   REFCLK_FX_TEMP,
   PEC_FX_BOARD_TEMP,
   PEC_FX_PEIC_TEMP,
   PEC_FX_CT_PATGEN_TEMP,
   PEC_FX_CHAN_PATGEN_TEMP
};

enum FX1_BoardType
{
   TMBD_FX_BD,
   FAC_FX_BD,
   REFCLK_FX_BD,
   PEC_FX_BD
};

class TestscapeObjs
{
   private:
//      StiTmbdfx *tmbdfx;
//      StiPecfx *pecfx;
   public:
      int32 readID_Reg(int32 boardnum, int idreg);
      boolean readEEPROM(int32 boardnum, int idreg,
                       char *serial_number,
                       char *part_number,
                       char *version_number,
                       char *board_revision);
      double getTemperature(int32 boardnum, FX1_TemperatureType ttype);
      boolean boardPresent(int idreg);
      int getSlotForPin(EV_Pgid pgid, int site = 1);

      //==================================================================
      //Functions used for PECFX testing
      //==================================================================
//      void msd_PatternClear();
//      void msd_PatternLoad(char *patname);
//      void msd_PatternCurrent(char *patname);

      void writeRegister(int32 slot, int32 offset, int32 data);
      //==================================================================
      //Functions for PECFX analog testing
      //==================================================================

      void disconnectRelays();
      void ppmuSet_V_Measure_I(EV_Pgid pinsUT, int irange, double progVval);
      void setPinRelay(const EV_Pgid pgid, FX1_RELAY ctype, boolean close, int index);

//      void oviConnectAnalog(int slot, int pin, VI_CONNECTION_MODE mode, VI_SWITCH_MODE gate = VI_GATE_SWITCH);
      void oviConnectAnalog(int slot, int pin, int mode, int gate = -1);  // = VI_GATE_SWITCH);

      void oviSetVoltage(int slot, int pin,
                         double forceVoltage, double iClampHi, double iClampLo,
//                         VI_RANGES clampRange = VI_RANGE_AUTO,
//                         VI_RANGES range = VI_RANGE_AUTO,
//                         VI_CONTROL_MODE mode = VI_BAND_DEFAULT);
                         int clampRange = -1, // = VI_RANGE_NO_CHANGE,
                         int vrange = -1,     // = VI_RANGE_AUTO,
                         int vcontrol = -1);  // = VI_BAND_DEFAULT);

      void oviMeasureVoltage(int slot, int pin, double* results,
                             int samples = 1, double period = -1);  // = SAMPLE_PERIOD_MINIMUM);

      void oviSetCurrent(int slot, int pin,
                         double forceCurrent, double iClampHi, double iClampLo,
//                         HCOVI_RANGES iRange = VI_RANGE_AUTO);
                         int iRange = -1);  // = VI_RANGE_AUTO);

      void oviMeasureCurrent(int slot, int pin, double* results,
                             int samples = 1, double period = -1);  // = SAMPLE_PERIOD_MINIMUM);

      void oviGateOn(int slot, int pin);
//      void oviGateOff(int slot, int pin, VI_GATEOFF_MODE mode = VI_GATEOFF_DEFAULT);
      void oviGateOff(int slot, int pin);  //, int mode = -1);  // = VI_GATEOFF_DEFAULT);
      void oviDisconnect(int slot, int pin);
//      void oviSetRelays(int slot, int pin, VI_RELAY_COMMAND command, VI_RELAY_SET set);
      void oviSetRelays(int slot, int pin, int command, int set);
      TestscapeObjs();
      ~TestscapeObjs();
};

extern TestscapeObjs TS_Objs;
#endif

