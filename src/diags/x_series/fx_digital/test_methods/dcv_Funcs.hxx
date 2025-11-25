////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2007 by LTX,                 //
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
// Module:  dcv_Funcs.hxx
//
// Purpose: Header file for global checker functions.
//
// History:
//          070225 -mpb-  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(DCV_FUNCS_HXX)
#define DCV_FUNCS_HXX

#if !defined(TR_TYPEDEFS)
#endif

#if !defined(__REGISTER_NAMES_H__)
#endif

#if !defined(SHMEM_STRUCT_H)
#endif

#if !defined(PIN_GROUP_ID_HXX)
#endif

#if !defined(MULTI_FLOAT_HXX)
#endif

#if !defined(EVM_INCLUDE_H)
#include "msd/etic/EVm_Include.h"  //for MSD enums
#endif

#if !defined(diagPinInfo_hxx)
#include <diagPinInfo.hxx>
#endif

#define EVt_CONNECTED_TO_TESTER tr_sp->hwp_to_hw
#define PEC_FX_BOARD_ID     0x03F0
#define PEC_HV_BOARD_ID     0x0426
#define PEC_HS_BOARD_ID     0x0424
#define PEC_HD_BOARD_ID     0x0425
#define FAC_FX_BOARD_ID     0X03F1
#define TMBD_FX_BOARD_ID    0x03F2
#define REFCLK_FX_BOARD_ID  0X03F4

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

enum FX1_MSD_RelayState
{
   MSD_RELAY_OPEN   = 0,
   MSD_RELAY_CLOSE  = 1
};

const char *GetnameFromRegname(reg_names reg);

extern int GetTmbdFxSlot(int32 boardnum);
extern int32 GetSlotNum(int32 boardnum);
extern int32 GetSlotNum(EV_Pgid pgid, int site = 1);

extern int32 readID_Reg(int32 boardnum, int32 idreg);

extern boolean readEEPROM(int32 boardnum, int32 idreg,
                          char *serial_number,
                          char *part_number,
                          char *version_number,
                          char *board_revision);

extern double getTemperature(int32 boardnum, FX1_TemperatureType ttype);

extern boolean boardPresent(int idreg);


extern void msdStoredState(boolean status);

extern void unMaskPins(EV_Pgid pinsUT);

extern void dclPpmuLevelInit(EV_Pgid pinsUT);

//FX1

extern void forceIdle();
extern void firstFail(const MSD_FIRST_FAIL_MODE failMode);

extern void setPinRelay(const EV_Pgid pgid, FX1_RELAY ctype, boolean close, int index);
extern void setPinState(const EV_Pgid pgid, MSD_PIN_STATE state, boolean static_mode = FALSE);
extern void disconnectRelays();

extern int32 readMSD_Reg(int32 slot, int32 offset, boolean doPreRead);
extern void  writeMSD_Reg(int32 slot, int32 offset, int32 data);

extern void initSyncBusSystem();
extern void setupHV_Pins(evc_Pgid pinsUT);

extern void initDigitalSystem (evc_Pgid pinsUT);

extern boolean TmpSlotAvailable (int pec);

extern void TmpResettriggerandClk();

extern void TmpsetuptriggerandClk(int pec, boolean stop, boolean trig, int syncline, int arm, boolean clkinv, boolean triginv, int muxsel, int trigsel);

extern void SetupSynlineDriver(int pecSlot, int sync);

extern void dclLevelInit(EV_Pgid pinsUT);

extern void setupMsdMode(EV_Pgid pinsUT, boolean set);

extern void setupLegacyScan(EV_Pgid pinsUT);

#if 0
class TestscapeObjs
{
   private:
//      StiTmbdfx *tmbdfx;
//      StiPecfx *pecfx;
   public:
      int32 readID_Reg(int32 boardnum, int idreg);
      int32 readEEPROM(int32 boardnum, int idreg,
                       char *serial_number,
                       char *part_number,
                       char *version_number,
                       char *board_revision);
      double getTemperature(int32 boardnum, FX1_TemperatureType ttype);
      void burstRead(FX1_BoardType brdtype, int slotnum, int32 offset, int32 burst_nr_words, unsigned short* burst_data);
      boolean boardPresent(int idreg);
      int getSlotForPin(EV_Pgid pgid, int site = 1);

      //==================================================================
      //Functions used for PECFX testing
      //==================================================================
//      void msd_PatternClear();
//      void msd_PatternLoad(char *patname);
//      void msd_PatternCurrent(char *patname);
      void unMaskPins(EV_Pgid pinsUT);
      void forceIdle();
      void initClocks();
      void dclPpmuLevelInit(EV_Pgid pinsUT);
      void firstFail(const MSD_FIRST_FAIL_MODE failMode);
      void setPinRelay(const EV_Pgid pgid, FX1_RELAY ctype, boolean close, int index);
      void setPinState(const EV_Pgid pgid, MSD_PIN_STATE state, boolean static_mode = FALSE);

      void safeBurst(double maxtime);
      void safeBurst(char *label, double maxtime);
      void burstAt(char *label);
      void loadSinglePattern(const char* pattern, char* patternPath);
      void PatternUnload(const char* pattern, char* patternPath);

      void setupSynLineDrivers(int masterPecSlot, int syncLineIndex);
      void initSyncBusSystem();

      void selectPinClock(const EV_Pgid pins,
                          const MSD_TSET_CLK clock,
                          const MSD_SYNC_CLK_MODE sync_mode = MSD_SYNC_SLAVE);

      void setClock(const char *tsetName,
                    const double t0_period,
                    const double c0_period);

      void setA0Clock(const EV_Pgid pins,
                      const double period);

      void disconnectA0Clock(const EV_Pgid pins,
                             const unsigned short sync_line);

      void connectA0Clock(const EV_Pgid pins,
                          const unsigned short sync_line);

      void setDrive(const char* tsetName, const EV_Pgid pins, 
	                     const MSD_DRVFMT format, 
	                     const float on, 
			     const float start = TR_NO_FLOAT, 
			     const float stop = TR_NO_FLOAT, 
			     const float off = TR_NO_FLOAT);

      void setCompareStrobe(const char* tsetName,
                           const EV_Pgid pins, 
                           const MSD_CMPFMT format, 
                           const float strobe);

      void setCompareWindow(const char* tsetName,
                            const EV_Pgid pins, 
                            const MSD_CMPFMT format, 
                            const float open, 
                            const float close = TR_NO_FLOAT);

      int32  readRegister(int32 slot, int32 offset, boolean doPreRead);

      void writeRegister(int32 slot, int32 offset, int32 data);
      
      //==================================================================
      //Functions for PECFX analog testing
      //==================================================================
      void dvmMeasureVoltageDC(EV_Pgid pin, double* v_meas, float range,
                               float integration_time);
      void ppmuSet_I_Measure_V(EV_Pgid pinsUT, int irange,
                               double progIval, double vmin, double vmax);
      void ppmuSet_V_Measure_I(EV_Pgid pinsUT, int irange, double progVval);
      void ppmuSet_V_Measure_V(EV_Pgid pinsUT, double progVval);
      void ppmuSet_I_Measure_I(EV_Pgid pinsUT, int irange,
                               double progIval, double vmin, double vmax);
      void ppmuMeasure(EV_Pgid pinsUT, ev_multi_float results);
      void ppmuSet_Go_NoGo_Th(EV_Pgid pinsUT, float thmin, float thmax);
      void ppmuGet_Guard_State(EV_Pgid pinsUT, ev_multi_int32* results);      
      void ppmuSet_V_Clamps(EV_Pgid pinsUT, float clampLow, float clampHigh);
      
      void disconnectRelays();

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
      void MsdStoredState(boolean status = FALSE);

      TestscapeObjs();
      ~TestscapeObjs();
};
#endif

#endif
