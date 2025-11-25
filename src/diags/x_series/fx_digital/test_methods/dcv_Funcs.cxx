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
// Module:  dcv_Funcs.cxx
//
// Purpose: Source file for global checker functions.
//
// History:
//          070225 -mpb-  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#include <dcv_Funcs.hxx>
#include <VX6/diagFindFile.hxx>  //For diagEngr
#include "msd/etic/EVm_Context.hxx"
#include "Source/IDrivers/IDrivers.h"
#include "Source/IDrivers/InitTester.h"
#include "Source/IDrivers/FX1/Fx.h"
#include <FX1_reg_diagnostic.h>  //for DiagInfoSize
#include "dev/PinGroupFilter.h"
#include "xs/XS_Utilities.h"  // For XS_VerifyPinGroup

using namespace LTXC;
using namespace DCVAPI;

//NOTE: This function is defined in the dcv_VX6RegisterTest class
const char *GetnameFromRegname(reg_names reg)
{
  int iii;
  for (iii = 0; iii < DiagInfoSize; iii++)
    if (reg == (reg_names)DiagInfo[iii].index)
      return DiagInfo[iii].symbol;
  return("UNKNOWN");
}

int GetTmbdFxSlot(int32 boardnum)
{
   switch(boardnum)
   {
      case 0: return(17);
      case 1: return(49);
      case 2: return(81);
      case 3: return(113);
   }

   return(17);
}

int32 GetSlotNum(int32 boardnum)
{
   EV_Pgid temp_pin = TCH(boardnum * 16);  //Get PGID for tester channel
   LtxFx *fx1 = (LtxFx *)GetIDriverPointer(TH_SLOT_LTXFX);
   return(fx1->GetSlotForPin(temp_pin, 1));
}

int32 readID_Reg(int32 boardnum, int32 idreg)
{
   unsigned short *reg_ptr, reg_val;
   int offset = 0;
   int g_slot = -1;
//   int32 idnum = -1;
   StiPecfx *pecfx;
   StiTmbdfx *tmbdfx;

   reg_ptr = &reg_val;
   switch(idreg)
   {
      case PEC_FX_BOARD_ID:
      if (!EVt_CONNECTED_TO_TESTER)
         return(PEC_FX_BOARD_ID);
      g_slot = GetSlotNum(boardnum);  //Get_PecFx_Slot(boardnum);
      pecfx = (StiPecfx *)GetIDriverPointer(TH_SLOT_PECFX);
      pecfx->ReadRegister(g_slot, offset, reg_ptr, true);
      break;
      case TMBD_FX_BOARD_ID:
      if (!EVt_CONNECTED_TO_TESTER)
         return(TMBD_FX_BOARD_ID);
      g_slot = GetTmbdFxSlot(boardnum);
      tmbdfx = (StiTmbdfx *)GetIDriverPointer(TH_SLOT_TMBDFX);
      tmbdfx->ReadRegister(g_slot, offset, reg_ptr, true);
      break;
   }
   return(reg_val);
}


boolean readEEPROM(int32 boardnum, int32 idreg,
                   char *serial_number,
                   char *part_number,
                   char *version_number,
                   char *board_revision)
{
   boolean rdstat = TRUE;  //Assume OK
   int g_slot = -1;
   //int32 simSN, simPN;
//   int32 firstPin = boardnum * 16;
//   int32 lastPin = firstPin + 15;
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
      g_slot = GetSlotNum(boardnum);  //Get_PecFx_Slot(boardnum);
      pecfx = (StiPecfx *)GetIDriverPointer(TH_SLOT_PECFX);
      if (pecfx->ReadEEPromHeader(g_slot, eeprom, 0x001) == STISTATUS_ERROR)
         rdstat = FALSE;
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
      g_slot = GetTmbdFxSlot(boardnum);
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
      g_slot = GetTmbdFxSlot(boardnum);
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


double getTemperature(int32 boardnum, FX1_TemperatureType ttype)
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
      g_slot = GetTmbdFxSlot(boardnum);
      tmbdfx = (StiTmbdfx *)GetIDriverPointer(TH_SLOT_TMBDFX);
      temperature = tmbdfx->ReadTemperature(g_slot,1);
      break;

      case PEC_FX_BOARD_TEMP:
      g_slot = GetSlotNum(boardnum);  //Get_PecFx_Slot(boardnum);
      pecfx = (StiPecfx *)GetIDriverPointer(TH_SLOT_PECFX);
      temperature = pecfx->ReadTemperature(g_slot);
      break;
   }

   return (temperature);
}


boolean boardPresent(int idreg)
{
   boolean isthere = FALSE;

   StiTmbdfx *tmbdfx;

   switch(idreg)
   {
      case REFCLK_FX_BOARD_ID:
      tmbdfx = (StiTmbdfx *)GetIDriverPointer(TH_SLOT_TMBDFX);
      if (tmbdfx->IsRefClkPresent(GetTmbdFxSlot(0)))
         isthere = TRUE;
      break;
   }

   return(isthere);
}

void unMaskPins(EV_Pgid pinsUT)
{
//    LtxFx *fx1; // = (LtxFx *)GetIDriverPointer(TH_SLOT_LTXFX);

//    fx1->UnMaskPins(pinsUT);
   write_int(FAPFM, pinsUT, 0xAAAAAAAA);
}


void msdStoredState(boolean status)
{
   EVm_Context* msdContext = evm_GetContext();
   if(msdContext)
      msdContext -> SetEnable(status);
}

void dclPpmuLevelInit(EV_Pgid pinsUT)
{
   LtxFx *fx1 = (LtxFx *)GetIDriverPointer(TH_SLOT_LTXFX);

//   boolean CLOSE = TRUE;
   boolean OPEN  = FALSE;
      // Initialize all channels DCL Levels to ZERO first
//    fx1->SetLevels (pinsUT, MSD_VOH, (float)0.00);	
//    fx1->SetLevels (pinsUT, MSD_VOL, (float)0.00);
//    fx1->SetLevels (pinsUT, MSD_VIH, (float)0.00);	 
//    fx1->SetLevels (pinsUT, MSD_VIL, (float)0.00);	 
//    fx1->SetLevels (pinsUT, MSD_VREF,(float)0.00);	
//    fx1->SetLevels (pinsUT, MSD_IOH, (float)0.00);	
//    fx1->SetLevels (pinsUT, MSD_IOL, (float)0.00);	 
//    fx1->SetLevels (pinsUT, MSD_VT,  (float)0.00);	 
//    fx1->SetLevels (pinsUT, MSD_TCH, (float)0.00);
//    fx1->SetLevels (pinsUT, MSD_TCL, (float)0.00);
   
   // Open all relays
//    fx1->SetPinRelay (pinsUT, FX1_CALBUSHI, OPEN, -1); 
//    fx1->SetPinRelay (pinsUT, FX1_CALBUSLO, OPEN, -1); 
//    fx1->SetPinRelay (pinsUT, FX1_PE, OPEN, -1);	
//    fx1->SetPinRelay (pinsUT, FX1_MEAS, OPEN, -1);
//    fx1->SetPinRelay (pinsUT, FX1_BUS, OPEN, -1);
   
   // Initialize all channels DCL Levels
//    fx1->SetLevels (pinsUT, MSD_VOH, (float)1.6);	
//    fx1->SetLevels (pinsUT, MSD_VOL, (float)1.6);
//    fx1->SetLevels (pinsUT, MSD_VIH, (float)3.0);	 
//    fx1->SetLevels (pinsUT, MSD_VIL, (float)0.0);	 
//    fx1->SetLevels (pinsUT, MSD_VREF,(float)1.6);	
//    fx1->SetLevels (pinsUT, MSD_IOH, (float)0.010);	
//    fx1->SetLevels (pinsUT, MSD_IOL, (float)0.010);	 
//    fx1->SetLevels (pinsUT, MSD_VT,  (float)3.00);	 
//    fx1->SetLevels (pinsUT, MSD_TCH, (float)5.0);
//    fx1->SetLevels (pinsUT, MSD_TCL, (float)-2.00);
   
   // Open PE relay to DUT
//    fx1->SetPinRelay(pinsUT, FX1_PE, OPEN, -1);
   // Open PE relay to DUT
   fx1->SetPinRelay(pinsUT, FX1_PE, OPEN, -1);
} // dclPpmuLevelInit

void dclLevelInit(EV_Pgid pinsUT)
{
   LtxFx *fx1 = (LtxFx *)GetIDriverPointer(TH_SLOT_LTXFX);
   boolean CLOSE = TRUE, OPEN  = FALSE;
      // Initialize all channels DCL Levels to ZERO first
   fx1->SetLevels (pinsUT, MSD_VOH, (float)0.00);
   fx1->SetLevels (pinsUT, MSD_VOL, (float)0.00);
   fx1->SetLevels (pinsUT, MSD_VIH, (float)0.00);
   fx1->SetLevels (pinsUT, MSD_VIL, (float)0.00);
   fx1->SetLevels (pinsUT, MSD_VREF,(float)0.00);
   fx1->SetLevels (pinsUT, MSD_IOH, (float)0.00);
   fx1->SetLevels (pinsUT, MSD_IOL, (float)0.00);
   fx1->SetLevels (pinsUT, MSD_VT,  (float)0.00);
   fx1->SetLevels (pinsUT, MSD_TCH, (float)0.00);
   fx1->SetLevels (pinsUT, MSD_TCL, (float)0.00);

   // Open all relays
   fx1->SetPinRelay (pinsUT, FX1_CALBUSHI, OPEN, -1);
   fx1->SetPinRelay (pinsUT, FX1_CALBUSLO, OPEN, -1);
   fx1->SetPinRelay (pinsUT, FX1_PE, OPEN, -1);
   fx1->SetPinRelay (pinsUT, FX1_MEAS, OPEN, -1);
   fx1->SetPinRelay (pinsUT, FX1_BUS, OPEN, -1);

   // Initialize all channels DCL Levels
   fx1->SetLevels (pinsUT, MSD_VIH, (float)4.0);
   fx1->SetLevels (pinsUT, MSD_VIL, (float)-1.0);
   fx1->SetLevels (pinsUT, MSD_VOH, (float)3.0);
   fx1->SetLevels (pinsUT, MSD_VOL, (float)1.0);
   fx1->SetLevels (pinsUT, MSD_VREF,(float)2.0);
   fx1->SetLevels (pinsUT, MSD_IOH, (float)0.010);
   fx1->SetLevels (pinsUT, MSD_IOL, (float)0.010);
   fx1->SetLevels (pinsUT, MSD_VT,  (float)2.00);
   fx1->SetLevels (pinsUT, MSD_TCH, (float)4.5);
   fx1->SetLevels (pinsUT, MSD_TCL, (float)-1.50);

   // Close PE relay to DUT
   fx1->SetPinRelay(pinsUT, FX1_PE, CLOSE, -1);
} // dclLevelInit

//MSD pattern related fuctions
//__FX1__
#if !defined(NewString_hxx)
#endif

static NewString patternDir;

void forceIdle()
{
   LtxFx *fx1 = (LtxFx *)GetIDriverPointer(TH_SLOT_LTXFX);

   fx1->ForceIdle();
}

void firstFail(const MSD_FIRST_FAIL_MODE failMode)
{
   LtxFx *fx1 = (LtxFx *)GetIDriverPointer(TH_SLOT_LTXFX);

   fx1->FirstFail(failMode);
}

void setPinRelay(const EV_Pgid pgid, FX1_RELAY ctype, boolean close, int index )
{
   LtxFx *fx1 = (LtxFx *)GetIDriverPointer(TH_SLOT_LTXFX);

   fx1->SetPinRelay(pgid, ctype, close, index);
}


void setPinState(const EV_Pgid pgid, MSD_PIN_STATE state, boolean static_mode)
{
   LtxFx *fx1 = (LtxFx *)GetIDriverPointer(TH_SLOT_LTXFX);

   fx1->SetPinState(pgid, state, static_mode);
}

void disconnectRelays()
{
   LtxFx *fx1 = (LtxFx *)GetIDriverPointer(TH_SLOT_LTXFX);

   fx1->DisconnectRelays();
}

// Remove sysbus sync line control capability for test
void initSyncBusSystem()
{
   StiSba *sba;
   LtxFx *fx1 = (LtxFx *)GetIDriverPointer(TH_SLOT_LTXFX);

   if (!EVt_CONNECTED_TO_TESTER)
      return;

   sba = (StiSba *)GetIDriverPointer(TH_SLOT_SBA);

   StiIDriver::SyncBusInit(); // This statement, with no options, will revert the System SyncBus and all Backplane SyncBus
   //connections to their default state.  Upon initialization the SSBAs will be configured to
   //drive all 8 lines of a cage as Master. The master source is the System Sync Bus Lines. In
   //addition the SSBI will be configured to drive all 8 system lines as Master. The master
   //source is the system SyncBus CPU trigger register on the SSBI board.

//   sba->SyncBusInit(slot); // you need to add calls for the other Ssba slots as well

   //This keeps the main CPU system Controls from driving the bus
   sba->CPUTriggerDisableSysSyncBusLine(SYNCBUS_LINE_1);
   sba->CPUTriggerDisableSysSyncBusLine(SYNCBUS_LINE_2);
   sba->CPUTriggerDisableSysSyncBusLine(SYNCBUS_LINE_3);
   sba->CPUTriggerDisableSysSyncBusLine(SYNCBUS_LINE_4);
   sba->CPUTriggerDisableSysSyncBusLine(SYNCBUS_LINE_5);
   sba->CPUTriggerDisableSysSyncBusLine(SYNCBUS_LINE_6);
   sba->CPUTriggerDisableSysSyncBusLine(SYNCBUS_LINE_7);
   sba->CPUTriggerDisableSysSyncBusLine(SYNCBUS_LINE_8);

   //Initially tell the FAC not to aknowledge sys sync line for global flag generation
   fx1->DisablePatternGlobalFlagOnSync();
}  //initSyncBusSystem

//Close PE and Attenuator bypass relays on all HV pins
void setupHV_Pins(evc_Pgid pinsUT)
{
   DiagPinInfo testPins(0, pinsUT);
//   int32 pinNum;
//   for (pinNum = 0; pinNum < testPins.endPin(); pinNum++) 
   {
//      if (tr_sp->reset_flag != EVs_RUN_MODE) break;

//      if (testPins.isHVAvailable(pinNum))
      {
         //Close PE and Atten Bypass relays.
	  setPinRelay(testPins.GetValidPinsFXHV(), FX1_HV_PE, MSD_RELAY_CLOSE, -1);
	  setPinRelay(testPins.GetValidPinsFXHV(), FX1_ATTN_MSK, MSD_RELAY_CLOSE, -1);
      }
   }
}

void initDigitalSystem (evc_Pgid pinsUT)
{
   // Set up the levels, delays and formats
   dclPpmuLevelInit(pinsUT);     // set the drive, compare, load and PPMU levels

   //Close PE and Attenuator bypass relays on all HV pins
//    setupHV_Pins(pinsUT);

   // Enable all channel failures
   unMaskPins(pinsUT);
   firstFail(MSD_FIRST_FAIL_CONTINUE);	
   
}  //initDigitalSystem

boolean TmpSlotAvailable (int pec)
{
   int tmpSlot(0);
   int digitaltype = 974;
   
   if ((pec >=0) && (pec <= 7))
      tmpSlot = 17;
   else if ((pec >= 8) && (pec <= 15))
      tmpSlot = 17 + 32*1;
   else if ((pec >= 16) && (pec <= 23))
      tmpSlot = 17 +32*2;
   else if ((pec >= 24) && (pec <= 31))
      tmpSlot = 17 +32*3;

   for (int index = 0 ; index < MAX_BOARDS_PER_SYS; index++)
   {
      if ((ev_ts->UserConfigBds[index].status  == INSTALLED) &&
          (ev_ts->UserConfigBds[index].prefix == digitaltype) &&
          (ev_ts->UserConfigBds[index].slot == tmpSlot))
      {
         int const PartNumber(ev_ts->UserConfigBds[index].base);
         switch ( PartNumber){
            case 1108: // TMBDFX_DIR_TMP
            case 1110: // TMBDFX_DIR_TMP_REFCLK
            return TRUE;
         }
      }
   }
   return FALSE;
      
}
void TmpResettriggerandClk()
{
   int tmpSlot, pec;
   int MaxTmp = 4;
   for (tmpSlot = 0, pec = 0; (tmpSlot < MaxTmp) && (TmpSlotAvailable(pec)) ; tmpSlot++, pec = pec + 8)
   {
      StiIDriver::WriteRegister(tmpSlot*32 + 17, 0x010, 0);
      EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
      StiIDriver::WriteRegister(tmpSlot*32 + 17, 0x012, 0);
      EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
      StiIDriver::WriteRegister(tmpSlot*32 + 17, 0x013, 0);
      EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
      StiIDriver::WriteRegister(tmpSlot*32 + 17, 0x014, 0);
      EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
      StiIDriver::WriteRegister(tmpSlot*32 + 17, 0x015, 0);
      EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
      StiIDriver::WriteRegister(tmpSlot*32 + 17, 0x016, 0);
      EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
      StiIDriver::WriteRegister(tmpSlot*32 + 17, 0x017, 0);
      EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
      StiIDriver::WriteRegister(tmpSlot*32 + 17, 0x018, 0);
      EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
      StiIDriver::WriteRegister(tmpSlot*32 + 17, 0x019, 0);
      EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
   }
}

void TmpsetuptriggerandClk(int pec, boolean stop, boolean trig, int syncline, int arm, boolean clkinv, boolean triginv, int muxsel, int trigsel)
{
   int tmpSlot(0); // TMBD pin
   int virt_slot = pec;
//   int SelectPhysLocalPec = 0x200;
   int32 clockinv = clkinv ? 1 : 0; 
   int32 triggerinv = triginv ? 0x100 : 0; 
   int32 stopsel(0);
   
   if ((virt_slot >= 0) && (virt_slot <= 7)) {  // crate 0
      tmpSlot = 17; stopsel = (virt_slot << 4*(syncline%4)); 
   }
   else if ((virt_slot >= 8) && (virt_slot <= 15)) {  // crate 1
      tmpSlot = 17 + 32; stopsel = (virt_slot - 8 * 1) << 4*(syncline%4); 
   }
   else if ((virt_slot >= 16) && (virt_slot <= 23)) {  // crate 2
      tmpSlot = 17 + 32*2; stopsel = (virt_slot - 8 * 2) << 4*(syncline%4); 
   }
   else if ((virt_slot >= 24) && (virt_slot <= 31)) {  // crate 3
      tmpSlot = 17 + 32*3; stopsel = (virt_slot - 8 * 3) << 4*(syncline%4);    }

   StiIDriver::WriteRegister(tmpSlot, 0x012, 0);
   EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
   StiIDriver::WriteRegister(tmpSlot, 0x013, 0);
   EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
   StiIDriver::WriteRegister(tmpSlot, 0x014, 0);
   EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
   StiIDriver::WriteRegister(tmpSlot, 0x015, 0);
   EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
   
   if (stop)
   {
      if( syncline < 4)
      {
         StiIDriver::WriteRegister(tmpSlot, 0x012, stopsel);
         EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
      }
      else
      {
         StiIDriver::WriteRegister(tmpSlot, 0x013, stopsel);
         EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
      }
   }
   if (trig)
   {
      if( syncline < 4)
      {
         StiIDriver::WriteRegister(tmpSlot, 0x014, stopsel);
         EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
      }
      else
      {
         StiIDriver::WriteRegister(tmpSlot, 0x015, stopsel);
         EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
      }
   }
   StiIDriver::WriteRegister(tmpSlot, 0x016, ((clockinv | triggerinv) << syncline));  // invert clock only
   EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
   StiIDriver::WriteRegister(tmpSlot, 0x017, (muxsel << syncline));// clock setup
   EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
   StiIDriver::WriteRegister(tmpSlot, 0x018, (arm << syncline));// clock setup
   EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
   StiIDriver::WriteRegister(tmpSlot, 0x019, (trigsel << syncline));// clock setup
   EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
   StiIDriver::WriteRegister(tmpSlot, 0x010, 0xff00); // clear all syncbus
   EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
   StiIDriver::WriteRegister(tmpSlot, 0x010, (0x1 << syncline));
   EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
}

#define SBA_SYN_DIR    	        0x40
#define SBA_BP_SYN_CTRL 	0x41
#define SBA_SYS_SYN_DIR	        0x42
#define SBA_SYS_SYN_CTRL 	0x43
#define SBA_SYS_SYN_SEL 	0x44
#define SBA_SYS1_BP_SEL 	0x45
#define SBA_SYS2_BP_SEL 	0x46
#define SBA_SYS3_BP_SEL 	0x47
#define SBA_SYS4_BP_SEL 	0x48
#define SBA_SYS5_BP_SEL 	0x49
#define SBA_SYS6_BP_SEL 	0x4A
#define SBA_SYS7_BP_SEL 	0x4B
#define SBA_SYS8_BP_SEL 	0x4C
#define SBA_SYS_CPU_TRG 	0x4D


void SetupSynlineDriver(int pecSlot, int sync)
{
   int ssbaSlot; // SSBA slot
   int NumberOfSlotPerCage = 32;

   ssbaSlot = (pecSlot/NumberOfSlotPerCage)*NumberOfSlotPerCage +1;
   StiIDriver::WriteRegister(ssbaSlot, SBA_SYN_DIR, 0xFF - (1 << sync));
   StiIDriver::WriteRegister(ssbaSlot, SBA_BP_SYN_CTRL, (0xFF - (1 << sync)) | (1 << (sync + 8)));
   StiIDriver::WriteRegister(ssbaSlot, SBA_SYS_SYN_DIR, 1 << sync);
   StiIDriver::WriteRegister(ssbaSlot, SBA_SYS_SYN_CTRL, 1 << sync);
   StiIDriver::WriteRegister(ssbaSlot, SBA_SYS_SYN_SEL, 0);
   StiIDriver::WriteRegister(ssbaSlot, SBA_SYS1_BP_SEL, 0);
   StiIDriver::WriteRegister(ssbaSlot, SBA_SYS2_BP_SEL, 1);
   StiIDriver::WriteRegister(ssbaSlot, SBA_SYS3_BP_SEL, 2);
   StiIDriver::WriteRegister(ssbaSlot, SBA_SYS4_BP_SEL, 3);
   StiIDriver::WriteRegister(ssbaSlot, SBA_SYS5_BP_SEL, 4);
   StiIDriver::WriteRegister(ssbaSlot, SBA_SYS6_BP_SEL, 5);
   StiIDriver::WriteRegister(ssbaSlot, SBA_SYS7_BP_SEL, 6);
   StiIDriver::WriteRegister(ssbaSlot, SBA_SYS8_BP_SEL, 7);
//    StiIDriver::WriteRegister(ssbaSlot, SSBA_SYS_CPU_TRG, 0);

} 

void setupMsdMode(EV_Pgid pinsUT, boolean set)
{
    if (set)
    {
 	tr_write_int(MSFMM, pinsUT, 0x37C7F8F7, 0);
	tr_write_int(TGMODE, pinsUT, 0x18000, 0);
    }
    else
    {
	tr_write_int(MSFMM, pinsUT, 0, 0);
	tr_write_int(TGMODE, pinsUT, 0x10000, 0);
 	tr_write_int(TSSMODE, ~0, 0xA00, 0);
 	tr_write_int(PMDG, ~0, 0x5540000, 0);
    }
}

void setupLegacyScan(EV_Pgid pinsUT)
{
    const UTL::PinML tmpPinML(UTL_GetPinMLFromPgid(pinsUT));
    const utl_IPinML tmp_IPinML(UTL_GetInternalPinML(tmpPinML));

    PinGroupFilter filtGrpBy1(tmp_IPinML, FirstPins, 16);
    utl_IPinML pinGrpBy1(filtGrpBy1.PinMLGroup());

    PinGroupFilter filtGrpBy4(tmp_IPinML, FourthPins, 16);
    utl_IPinML pinGrpBy4(filtGrpBy4.PinMLGroup());

    PinGroupFilter filtGrpBy8(tmp_IPinML, EighthPins, 16);
    utl_IPinML pinGrpBy8(filtGrpBy8.PinMLGroup());

    PinGroupFilter filtGrpBy12(tmp_IPinML, TwelfthPins, 16);
    utl_IPinML pinGrpBy12(filtGrpBy12.PinMLGroup());

#ifdef DEBUG_PRINT
    for (utl_IPinMLIter pinIter (tmp_IPinML.Begin()); !pinIter.End(); pinIter++)
    {
        int slot = (*pinIter).GetBoardSlot();
	int chNum = (*pinIter).GetBoardChannel();
	printf("all pins slot %d channel %d\n", slot, chNum);
    }

    for (utl_IPinMLIter pinIter (pinGrpBy1.Begin()); !pinIter.End(); pinIter++)
    {
        int slot = (*pinIter).GetBoardSlot();
	int chNum = (*pinIter).GetBoardChannel();
	printf("pinGrpBy1 slot %d channel %d\n", slot, chNum);
    }

    evPinIterator all1Iter(all1Pins);
    all1Iter.Start();
    for ( EV_Pgid curPin = all1Iter.Next(); !all1Iter.Done() ; curPin = all1Iter.Next() )
    { printf("found pin in all1Pins\n"); }

    for (utl_IPinMLIter pinIter (pinGrpBy4.Begin()); !pinIter.End(); pinIter++)
    {
        int slot = (*pinIter).GetBoardSlot();
	int chNum = (*pinIter).GetBoardChannel();
	printf("pinGrpBy4 slot %d channel %d\n", slot, chNum);
    }

    for (utl_IPinMLIter pinIter (pinGrpBy8.Begin()); !pinIter.End(); pinIter++)
    {
        int slot = (*pinIter).GetBoardSlot();
	int chNum = (*pinIter).GetBoardChannel();
	printf("pinGrpBy8 slot %d channel %d\n", slot, chNum);
    }

    for (utl_IPinMLIter pinIter (pinGrpBy12.Begin()); !pinIter.End(); pinIter++)
    {
        int slot = (*pinIter).GetBoardSlot();
	int chNum = (*pinIter).GetBoardChannel();
	printf("pinGrpBy12 slot %d channel %d\n", slot, chNum);
    }
#endif

    EV_Pgid allPins(UTL_GetPgidFromPinML(tmpPinML));
    XS_VerifyPinGroup(allPins);
    tr_write_int(PSCAND, allPins, 0x13121110, 0);

    EV_Pgid all1Pins(pinGrpBy1.GetPgid());
    XS_VerifyPinGroup(all1Pins);
    tr_write_int(PSCAN0C, all1Pins, 0x90101910, 0);  //0xD0101910
    tr_write_int(PSCAN2C, all1Pins, 0x10141010, 0);


    EV_Pgid all4Pins(pinGrpBy4.GetPgid());  //UTL_GetPgidFromPinML());
    XS_VerifyPinGroup(all4Pins);
    tr_write_int(PSCAN0C, all4Pins, 0x90101610, 0);  //0xD0101610
    tr_write_int(PSCAN2C, all4Pins, 0x10131010, 0);

    EV_Pgid all8Pins(pinGrpBy8.GetPgid());  //UTL_GetPgidFromPinML());
    XS_VerifyPinGroup(all8Pins);
    tr_write_int(PSCAN0C, all8Pins, 0x90101310, 0);  //0xD0101310
    tr_write_int(PSCAN2C, all8Pins, 0x10131010, 0);

    EV_Pgid all12Pins(pinGrpBy12.GetPgid());  //UTL_GetPgidFromPinML());
    XS_VerifyPinGroup(all12Pins);
    tr_write_int(PSCAN0C, all12Pins, 0x90101910, 0);  //0xD0101910
    tr_write_int(PSCAN2C, all12Pins, 0x10171010, 0);

    tr_write_int(PSCAN0C, all1Pins, 0xc0000000, 0);
    tr_write_int(PSCAN0C, all4Pins, 0xc0000000, 0);
    tr_write_int(PSCAN0C, all8Pins, 0xc0000000, 0);
    tr_write_int(PSCAN0C, all12Pins, 0xc0000000, 0);
}
