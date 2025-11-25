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
// Module:  testScape_obj.cxx
//
// Purpose: Source file that has Testscape objects use in checkers.
//
// History:
//          060201 -mpb- Rev. 1.0  Created
//          060613 -mpb- Rev. 1.1  SPR 108619 - Move FX1 specific functions into
//                                 Tester specific file.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TESTSCAPE_OBJ_HXX)
#include <testScape_obj.hxx>
#endif

#include <FX1_reg_diagnostic.h>  //For DiagInfoSize

#include "Source/IDrivers/IDrivers.h"
#include "Source/IDrivers/InitTester.h"

#if !defined(EVM_INCLUDE_H)
#endif

//__HACK__  This is to get around a compile error when I include Hcovi.h
#define EXCLUDE_DATACORE 1

#if !defined(Ovi_H)
#endif

//Cannot use this - needs more includes to work!
//#if !defined(TesterApi_H)
//#include </vobs/testscape/Source/IDrivers/TesterApi.h>
//#endif

//NOTE: This function is defined in the dcv_VX6RegisterTest class
const char *EVc_getname_from_regname(reg_names reg)
{
  int iii;
  for (iii = 0; iii < DiagInfoSize; iii++)
    if (reg == (reg_names)DiagInfo[iii].index)
      return DiagInfo[iii].symbol;
  return("UNKNOWN");
}

int Get_TmbdFx_Slot(int32 boardnum)
{
   if ((boardnum >= 0) && (boardnum <= 3))
      return(17 + 32 * boardnum);
   printf("Parameter error in Get_TmbdFx_Slot(boardnum=%d);"
      " valid boards are 0..3\n", boardnum);
   return(0);
} // end Get_TmbdFx_Slot()



TestscapeObjs::TestscapeObjs()
{
//   tmbdfx = (StiTmbdfx *)GetIDriverPointer(TH_SLOT_TMBDFX);
//   pecfx = (StiPecfx *)GetIDriverPointer(TH_SLOT_PECFX);
}

TestscapeObjs::~TestscapeObjs()
{
}

void TestscapeObjs::
writeRegister(int32 slot, int32 offset, int32 data)
{
   StiIDriver::WriteRegister(slot, offset, data);
}

int32 TestscapeObjs::
readID_Reg(int32 boardnum, int32 idreg)
{
   unsigned short *reg_ptr, reg_val;
   int offset = 0;
   int g_slot = -1;
   int32 idnum = -1;
   StiPecfx *pecfx;
   StiTmbdfx *tmbdfx;

   reg_ptr = &reg_val;
   switch(idreg)
   {
      case PEC_FX_BOARD_ID:
      {
         if (!EVt_CONNECTED_TO_TESTER)
            return(PEC_FX_BOARD_ID);
         EV_Pgid temp_pin = TCH(boardnum * 16);  //Get PGID for tester channel
         g_slot = getSlotForPin (temp_pin, 0);
         pecfx = (StiPecfx *)GetIDriverPointer(TH_SLOT_PECFX);
         pecfx->ReadRegister(g_slot, offset, reg_ptr, true);
      }
      break;
      case TMBD_FX_BOARD_ID:
      if (!EVt_CONNECTED_TO_TESTER)
         return(TMBD_FX_BOARD_ID);
      g_slot = Get_TmbdFx_Slot(boardnum);
      tmbdfx = (StiTmbdfx *)GetIDriverPointer(TH_SLOT_TMBDFX);
      tmbdfx->ReadRegister(g_slot, offset, reg_ptr, true);
      break;
   }
   return(reg_val);
}

boolean TestscapeObjs::
readEEPROM(int32 boardnum, int32 idreg,
           char *serial_number,
           char *part_number,
           char *version_number,
           char *board_revision)
{
   boolean rdstat = TRUE;  //Assume OK
   int g_slot = -1;
   //int32 simSN, simPN;
   int32 firstPin = boardnum * 16;
   int32 lastPin = firstPin + 15;
   char sim_sn[64];
   char sim_pn[64];
   char sim_vn[16] = "01";
   char sim_br[16] = "01";

   StiPecfx *pecfx;
   StiTmbdfx *tmbdfx;
   StiFlashHeader eeprom;

   switch(idreg)
   {
      case PEC_FX_BOARD_ID:
      {
         if (!EVt_CONNECTED_TO_TESTER)
         {
            //simSN = 1000 + boardnum;
            //simPN = 0x1234;
            sprintf(sim_sn, "%d", 1000 + boardnum);
            strcpy(serial_number, sim_sn);
            sprintf(sim_pn, "%d", 1234);
            strcpy(part_number, sim_pn);
            strcpy(version_number, sim_vn);
            strcpy(board_revision, sim_br);
            return(TRUE);
         }
         EV_Pgid temp_pin = TCH(boardnum * 16);  //Get PGID for tester channel
         g_slot = getSlotForPin (temp_pin, 0);
         pecfx = (StiPecfx *)GetIDriverPointer(TH_SLOT_PECFX);
         if (pecfx->ReadEEPromHeader(g_slot, eeprom, 0x001) == STISTATUS_ERROR)
            rdstat = FALSE;
      }
      break;
      case TMBD_FX_BOARD_ID:
      if (!EVt_CONNECTED_TO_TESTER)
      {
         //simSN = 2000 + boardnum;
         //simPN = 0x2345;
         sprintf(sim_sn, "%d", 2000 + boardnum);
         strcpy(serial_number, sim_sn);
         sprintf(sim_pn, "%d", 2345);
         strcpy(part_number, sim_pn);
         strcpy(version_number, sim_vn);
         strcpy(board_revision, sim_br);
         return(TRUE);
      }
      g_slot = Get_TmbdFx_Slot(boardnum);
      tmbdfx = (StiTmbdfx *)GetIDriverPointer(TH_SLOT_TMBDFX);
      if (tmbdfx ->ReadEEPromHeader(g_slot, eeprom, 0x001) == STISTATUS_ERROR)
         rdstat = FALSE;
      break;
      case FAC_FX_BOARD_ID:
      if (!EVt_CONNECTED_TO_TESTER)
      {
         //simSN = 3000 + boardnum;
         //simPN = 0x3456;
         sprintf(sim_sn, "%d", 3000 + boardnum);
         strcpy(serial_number, sim_sn);
         sprintf(sim_pn, "%d", 3456);
         strcpy(part_number, sim_pn);
         strcpy(version_number, sim_vn);
         strcpy(board_revision, sim_br);
         return(TRUE);
      }
      g_slot = Get_TmbdFx_Slot(boardnum);
      tmbdfx = (StiTmbdfx *)GetIDriverPointer(TH_SLOT_TMBDFX);
      if (tmbdfx ->ReadRiderEEPromHeader(g_slot, eeprom, TMBD_RIDER_FAC) == STISTATUS_ERROR)
         rdstat = FALSE;
      break;
      default: return(FALSE);
   }

   if (rdstat)
   {
      strcpy(serial_number, eeprom.GetSerialNumber());
      strcpy(part_number, eeprom.GetPartNumber());
      strcpy(version_number, eeprom.GetBoardVersion());
      strcpy(board_revision, eeprom.GetBoardRevision());
   }
   else
   {
      strcpy(serial_number, "xxxxxxxx");
      strcpy(part_number, "xxx-xxxx");
      strcpy(version_number, "xx");
      strcpy(board_revision, "xx");
   }

   return(rdstat);
}

double TestscapeObjs::
getTemperature(int32 boardnum, FX1_TemperatureType ttype)
{
   int g_slot = -1;
   double temperature = 0.0;

   StiPecfx *pecfx;
   StiTmbdfx *tmbdfx;

   if (!EVt_CONNECTED_TO_TESTER)
      return 30.0 + (boardnum * 0.1);

   switch(ttype)
   {
      case TMBD_FX_TEMP:
      g_slot = Get_TmbdFx_Slot(boardnum);
      tmbdfx = (StiTmbdfx *)GetIDriverPointer(TH_SLOT_TMBDFX);
      temperature = tmbdfx->ReadTemperature(g_slot,1);
      break;

      case PEC_FX_BOARD_TEMP:
      EV_Pgid temp_pin = TCH(boardnum * 16);  //Get PGID for tester channel
      g_slot = getSlotForPin (temp_pin, 0);
      pecfx = (StiPecfx *)GetIDriverPointer(TH_SLOT_PECFX);
      temperature = pecfx->ReadTemperature(g_slot);
      break;
   }

   return (temperature);
}

boolean TestscapeObjs::
boardPresent(int idreg)
{
   boolean isthere = FALSE;

   StiTmbdfx *tmbdfx;

   switch(idreg)
   {
      case REFCLK_FX_BOARD_ID:
      tmbdfx = (StiTmbdfx *)GetIDriverPointer(TH_SLOT_TMBDFX);
      if (tmbdfx->IsRefClkPresent(Get_TmbdFx_Slot(0)))
         isthere = TRUE;
      break;
   }

   return(isthere);
}

void TestscapeObjs::
oviConnectAnalog(int slot, int pin,
                 int mode,  //VI_CONNECTION_MODE
                 int gate)  //VI_SWITCH_MODE = VI_GATE_SWITCH
{
   StiVi *ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);

   VI_SWITCH_MODE GateVal = (gate == -1) ? VI_GATE_SWITCH : (VI_SWITCH_MODE)gate;

   ovi->ConnectAnalog(slot, pin, (VI_CONNECTION_MODE)mode, GateVal);
}

void TestscapeObjs::
oviSetVoltage(int slot, int pin,
              double forceVoltage, double iClampHi, double iClampLo,
              int clampRange, //VI_RANGES = VI_RANGE_AUTO
              int vRange,     //VI_RANGES = VI_RANGE_AUTO
              int control)    //VI_CONTROL_MODE mode = VI_BAND_DEFAULT
{
   StiVi *ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);

   VI_RANGES Clamp_Range = (clampRange == -1) ? VI_RANGE_AUTO : (VI_RANGES)clampRange;
   VI_RANGES V_Range = (vRange == -1) ? VI_RANGE_AUTO : (VI_RANGES)vRange;
   VI_CONTROL_MODE Control = (control == -1) ? VI_BAND_DEFAULT : (VI_CONTROL_MODE)control;

   ovi->SetVoltage(slot, pin, forceVoltage, iClampHi, iClampLo, Clamp_Range, V_Range, Control);
}

void TestscapeObjs::
oviMeasureVoltage(int slot, int pin, double* results,
                  int samples, double period)  // = SAMPLE_PERIOD_MINIMUM);
{
   StiVi *ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);

   double PerVal = (period == -1) ? SAMPLE_PERIOD_MINIMUM : period;

   ovi->MeasureVoltage(slot, pin, results, samples, period);
}


void TestscapeObjs::
oviSetCurrent(int slot, int pin,
              double forceCurrent, double iClampHi, double iClampLo,
//                         OVI_RANGES iRange = OVI_RANGE_AUTO);
              int iRange)  // = OVI_RANGE_AUTO);
{
   StiVi *ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);

   VI_RANGES I_Range = (iRange == -1) ? VI_RANGE_AUTO : (VI_RANGES)iRange;

   ovi->SetCurrent(slot, pin, forceCurrent, iClampHi, iClampLo, I_Range);
}

void TestscapeObjs::
oviMeasureCurrent(int slot, int pin, double* results,
                  int samples, double period)  // = SAMPLE_PERIOD_MINIMUM);
{
   StiVi *ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);

   double PerVal = (period == -1) ? SAMPLE_PERIOD_MINIMUM : period;

   ovi->MeasureCurrent(slot, pin, results, samples, period);
}

void TestscapeObjs::
oviGateOn(int slot, int pin)
{
   StiVi *ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);

   ovi->GateOn(slot, pin);
}

void TestscapeObjs::
oviGateOff(int slot, int pin)  //, int mode)  // = OVI_GATEOFF_DEFAULT);
{
   StiVi *ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);

   ovi->GateOff(slot, pin);  //, (VI_GATEOFF_MODE) mode);
}

void TestscapeObjs::
oviDisconnect(int slot, int pin)
{
   StiVi *ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);

   ovi->Disconnect(slot, pin);
}

void TestscapeObjs::
oviSetRelays(int slot, int pin,
             int command,  //OVI_RELAY_COMMAND
             int set)      //OVI_RELAY_SET
{
   StiVi *ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);

   ovi->SetRelays(slot, pin, (VI_RELAY_COMMAND) command, (VI_RELAY_SET)set);
}

TestscapeObjs TS_Objs;  //Instatiate global object

