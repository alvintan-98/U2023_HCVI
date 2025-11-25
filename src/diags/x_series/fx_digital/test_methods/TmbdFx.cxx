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
// Module:  TmbdFx.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//          051213 -mpb- Rev. 1.0  Created 
//          060131 -mpb- Rev. 1.1  Changed datalogger to global object.
//          070226 -mpb- Rev. 2.0  SPR 111920 - Remove useage of TS_Obj.
//
////////////////////////////////////////////////////////////////////////////////////

#include "TmbdFx.hxx"
#include "TmbdFx.mid"
#include <FX1_reg_diagnostic.h>  //For DiagInfoSize
#include <checker_dlog.hxx>
#include <dcv_Funcs.hxx>

//------------------------------------------------------------------------------
inline int32 pinNoToChan (int32 pin) { return (pin<512 ? pin % 16 : pin %16 + 16); };
static reg_names loop1_reg = PEDVL;
static int32 loop_pin = 0;

using namespace DCV;

static const char *BP1 = {
" At breakpoint for test number 1. This test is used to test the board ID\n\
  on the TMBDFX. "
};

static boolean Loop1(int phase)
{
    static int xcount = 0;

    xcount++;
    if (phase == 1) {
	fprintf(stdout, "Start Loop1\n");
	fprintf(stdout, "Writting register %s for pin %d\n", GetnameFromRegname(loop1_reg), loop_pin);
	xcount = 1;
    }
    else if (phase == 0)
	fprintf(stdout, "End   Loop1\n");
    else {
	tr_write_int(loop1_reg, ~loop_pin, 0, 0);
	tr_write_int(loop1_reg, ~loop_pin, 0xFF, 0);
	if ((xcount & 0xFF) == 0) {
	    if ((xcount & 0x3F00) == 0x3F00)
	    	fprintf(stdout, ".\n");
	    else
	    	fprintf(stdout, ".");
	}
    }
    return TRUE;
}

static evR_DiagLoopDef LoopDefs1[] = {
    { "Loop1",	Loop1 }
};

//------------------------------------------------------------------------------
static int tmbdfxVirtualPecMap[8] = { 3,4,2,5,1,6,0,7 };


static boolean TmbdFx_IdTest(int32 boardnum)
{
   boolean testStatus = TRUE;

   unsigned short /* *reg_ptr,*/ reg_val, read_id;
//   int offset = 0;
   int g_slot = GetTmbdFxSlot(boardnum);
   int32 firstPin = boardnum * 128;
   DiagCriteriaInt log;

   //reg_ptr = &reg_val;
//   tmbdfx->ReadRegister(g_slot, offset, reg_ptr, true);
   reg_val = readID_Reg(boardnum, TMBD_FX_BOARD_ID);
   read_id = (reg_val & 0x03FFF);  //compare board ID

   loop_pin = firstPin + 64;
   loop1_reg = FAPFM;
   log.setTarget(TMBD_FX_BOARD_ID);
   if (!log.equal(DCV::SlotChannel{g_slot, pinNoToChan(firstPin)}, read_id, "TmbdFx ID Readback"))
   {
      testStatus = FALSE;
      log.fail (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
      DLog.HaltOnError(BP1, LoopDefs1, sizeof(LoopDefs1) / sizeof(LoopDefs1[0]));
   }
   else
   {
       log.pass (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
      DLog.HaltOnTest(BP1, LoopDefs1, sizeof(LoopDefs1) / sizeof(LoopDefs1[0]));
   }

   return(testStatus);
} // Board_id_test


static boolean TmbdFx_EepromTest(int32 boardnum) 
{
   boolean testStatus = TRUE;
   int g_slot = GetTmbdFxSlot(boardnum);
   int32 firstPin = boardnum * 128;

   char serial_number[64];
   char part_number[64];
   char version_number[64];
   char board_revision[64];
   DiagCriteriaInt log;
   char t_char_buf[256];
   if (!readEEPROM(boardnum, TMBD_FX_BOARD_ID, &serial_number[0], &part_number[0], &version_number[0], &board_revision[0]))
   {
      testStatus = FALSE;
      log.fail (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
      printf("*** TmbdFx ID EEprom S/N = %s Part # = %s-%s Rev. # = %s\n", serial_number, part_number, version_number, board_revision);
      DLog.HaltOnError("TmbdFx EEPROM Readback - Halt On Error!");
   }
   else
   {
       log.pass (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
       snprintf(t_char_buf, sizeof(t_char_buf), "    TmbdFx ID EEprom S/N = %s Part # = %s-%s Rev. # = %s\n", serial_number, part_number, version_number, board_revision);
       log.dlog_printf(t_char_buf);
       DLog.HaltOnTest("TmbdFx EEPROM Readback - Halt On Test!");
   }

   if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

   if (boardnum == 0)
   {
//      int32 slotnum = GetTmbdFxSlot(boardnum);
      if (!readEEPROM(boardnum, FAC_FX_BOARD_ID, &serial_number[0], &part_number[0], &version_number[0], &board_revision[0]))
      {
	 log.fail (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
         printf("*** FacFx ID EEprom S/N = %s Part # = %s-%s Rev. # = %s\n",serial_number, part_number, version_number, board_revision);
         DLog.HaltOnError("FacFx EEPROM Readback - Halt On Error!");
      }
      else
      {
	  log.pass (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
	  snprintf(t_char_buf, sizeof(t_char_buf),"    FacFx ID EEprom S/N = %s Part # = %s-%s Rev. # = %s\n",serial_number, part_number, version_number, board_revision);
	  log.dlog_printf(t_char_buf);
	  DLog.HaltOnTest("FacFx EEPROM Readback - Halt On Test!");
      }
   }
   return(testStatus);
} // TmbdFx_EepromTest


static boolean TmbdFx_TempTest(int32 boardnum) 
{
   boolean testStatus = TRUE;  //Assume PASS
   int slotnum = GetTmbdFxSlot(boardnum);
   int32 firstPin = boardnum * 128;
   double min_temp_value = 5.0;
   double max_temp_value = 50.0;
   double temperature;
   DiagCriteriaFlt log;
//   char dlogStr[128];
   log.setTarget(30.0);
   log.setBounds(min_temp_value, max_temp_value);
//   temperature = tmbdfx->ReadTemperature(g_slot, 1);
   temperature = getTemperature(boardnum, TMBD_FX_TEMP);
   if (!log.between(DCV::SlotChannel{slotnum, pinNoToChan(firstPin)}, temperature, "TmbdFx Board Temp Test"))
   {
      testStatus = FALSE;
	   log.fail (DCV::SlotChannel{slotnum, pinNoToChan(firstPin)});
      DLog.HaltOnError("TmbdFx Board Temp Test - Halt On Error!");
   }
   else
       {
	   log.pass (DCV::SlotChannel{slotnum, pinNoToChan(firstPin)});
      DLog.HaltOnTest("TmbdFx Board Temp Test - Halt On Test!");
       }
#if 0
   //As of 2006/01/24 these functions are not included in the original digital_ck  -mpb-
   tr_write_int(TMBUSENB, ~firstPin, 0x2, 0);
   if (boardnum == 0)
   {
      if (tmbdfx->IsFacPresent(slotnum))
      {
//         temperature = tmbdfx->ReadRiderTemperature(g_slot, TMBD_RIDER_FAC);  
         temperature = getTemperature(slotnum, FAC_FX_TEMP);
	 if (!log.between(slotnum, pinNoToChan(firstPin), temperature, "Fac Board Temp Test"))
         {
            testStatus = FALSE;
		 log.fail (DCV::SlotChannel{slotnum, pinNoToChan(firstPin)});
            DLog.HaltOnError("Fac Board Temp Test - Halt On Error!");
         }
         else
	     {
		 log.pass (DCV::SlotChannel{slotnum, pinNoToChan(firstPin)});
            DLog.HaltOnTest("Fac Board Temp Test - Halt On Test!");
      }
      }

      tr_write_int(TMBUSENB, ~firstPin, 0x3, 0);
      if (tmbdfx->IsRefClkPresent(slotnum))
      {
         tmbdfx->DetectRefClk(slotnum);
         //fx1->WriteInt32Register(TMBUSENB,firstPin,0x3);
         EVt_delay(10e-3, "", __FILE__, __LINE__);

//        temperature = tmbdfx->ReadRiderTemperature(g_slot, TMBD_RIDER_REFCLK);  
         temperature = getTemperature(g_slot, REFCLK_FX_TEMP);
	 if (!log.between(slotnum, pinNoToChan(firstPin), temperature, "RefClkFx Board Temp Test"))
        {
           testStatus = FALSE;
		log.fail (DCV::SlotChannel{slotnum, pinNoToChan(firstPin)});
           DLog.HaltOnError("RefClkFx Board Temp Test - Halt On Error!");
        }
        else
	    {
		log.pass (DCV::SlotChannel{slotnum, pinNoToChan(firstPin)});
           DLog.HaltOnTest("RefClkFx Board Temp Test - Halt On Test!");
	    }
      }  //if REFCLKFX

      tr_write_int(TMBUSENB, ~firstPin, 0x2, 0);
   }  //If first TMBDFX
#endif

   return(testStatus);
}


//static boolean SlidingBitTestHugeReg (reg_names regName, const EV_Pgid& pin, int32 mask32) 
boolean EVc_SlidingBitTestHugeReg (reg_names regName, int32 pin, int32 mask32, int g_slot, DiagCriteriaInt log) 
{
   boolean testStatus = TRUE;
   char dlogStr[128];
   int32 regWrite32;  //, regRead32;
   int32 regWriteMask32;  //, regReadMask32;
   int32 rdval;
   int32 errval, *errptr = &errval;
   int j;

   // WALKING ONES
   regWrite32 = 0x00000000;
   sprintf(dlogStr, "%s Walking 1 Test", GetnameFromRegname(regName));
   for (j = 0; j < 32; j++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      regWrite32 = 1 << j;
      regWriteMask32 = regWrite32; //(regWrite32 & mask32);
      tr_write_int(regName, ~pin, regWriteMask32, 0);
      rdval = tr_read_int(TPA_0, regName, ~pin, errptr) & mask32;
      log.setTarget(regWriteMask32);
      if (!log.equal(DCV::SlotChannel{g_slot, pinNoToChan(pin)}, rdval, dlogStr))
      {
         testStatus = FALSE;
//         DLog.HaltOnError("TmbdFx SlidingBitTest Walking 1s - Halt On Error!");
//         printf ("        %s Reg Expected = 0x%.8X Reg Read = 0x%.8X\n", getname_from_regname(regName), regWriteMask32, rdval);
      }
//      else
//         DLog.HaltOnTest("TmbdFx SlidingBitTest Walking 1s - Halt On Test!");
   }

   // WALKING ZEROS
   regWrite32 = 0xFFFFFFFF;
   sprintf(dlogStr, "%s Walking 0 Test", GetnameFromRegname(regName));
   for (j = 0; j < 32; j++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      regWrite32 = 0xFFFFFFFF - (0x80000000 >> j);
//      regWriteMask32 = (regWrite32 & mask32);
      regWriteMask32 = regWrite32; //(regWrite32 & mask32);
      tr_write_int(regName, ~pin, regWriteMask32, 0);
      rdval = tr_read_int(TPA_0, regName, ~pin, errptr) & mask32;
      
      log.setTarget(regWriteMask32);
      if (!log.equal(DCV::SlotChannel{g_slot, pinNoToChan(pin)}, rdval, dlogStr))
      {
         testStatus = FALSE;
//         DLog.HaltOnError("TmbdFx SlidingBitTest Walking 0s - Halt On Error!");
//         printf ("      %s Reg Expected = 0x%.8X Reg Read = 0x%.8X\n", getname_from_regname(regName), regWriteMask32, rdval);
      }
//      else
//         DLog.HaltOnTest("TmbdFx SlidingBitTest Walking 0s - Halt On Test!");
   }

   tr_write_int(regName, ~pin, 0x00000000, 0); //reset register to all zeros
   return(testStatus);
}  //SlidingBitTestHugeReg


static boolean EVc_SlidingBitTestHugeRegFmt0 (reg_names regName, int32 mask32, int g_slot, DiagCriteriaInt log) 
{
   boolean testStatus = TRUE;
   char dlogStr[128];
   int32 regWrite32; //, regRead32;
   int32 regWriteMask32;  //, regReadMask32;
   int32 rdval;
   int32 errval, *errptr = &errval;
   int j;

   //WALKING ONES
   sprintf(dlogStr, "%s FMT000 Walking 1 Test", GetnameFromRegname(regName));
   regWrite32 = 0x00000000;
   for (j = 0; j < 32; j++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      regWrite32 = 1 << j;
      regWriteMask32 = (regWrite32 & mask32);
      tr_write_int(regName, ~0, regWriteMask32, 0);
      rdval = tr_read_int(TPA_0, regName, ~0, errptr) & mask32;
      log.setTarget(regWriteMask32);
      if (!log.equal(DCV::SlotChannel{g_slot, pinNoToChan(0)}, rdval, dlogStr))
      {
         testStatus = FALSE;
//         DLog.HaltOnError("TmbdFx FMT000 SlidingBitTest Walking 1s - Halt On Error!");
//         printf("        %s Reg Expected = 0x%.8X Reg Read = 0x%.8X\n", getname_from_regname(regName), regWriteMask32, rdval);
      }
//      else
//         DLog.HaltOnTest("TmbdFx FMT0000 SlidingBitTest Walking 1s - Halt On Test!");
   }

   //WALKING ZEROS
   regWrite32 = 0xFFFFFFFF;
   sprintf(dlogStr, "%s FMT000 Walking 0 Test", GetnameFromRegname(regName));
   for (j = 0; j < 32; j++)
   {	
      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      regWrite32 = 0xFFFFFFFF - (0x80000000 >> j);
      regWriteMask32 = (regWrite32 & mask32);
      tr_write_int(regName, ~0, regWriteMask32, 0);
      rdval = tr_read_int(TPA_0, regName, ~0, errptr) & mask32;
      log.setTarget(regWriteMask32);
      if (!log.equal(DCV::SlotChannel{g_slot, pinNoToChan(0)}, rdval, dlogStr))
      {
         testStatus = FALSE;
//         DLog.HaltOnError("TmbdFx FMT000 SlidingBitTest Walking 0s - Halt On Error!");
//         printf("        %s Reg Expected = 0x%.8X Reg Read = 0x%.8X\n", getname_from_regname(regName), regWriteMask32, rdval);
      }
//      else
//         DLog.HaltOnTest("TmbdFx FMT0000 SlidingBitTest Walking 0s - Halt On Test!");
   }

   tr_write_int(regName, ~0, 0x00000000, 0); //reset register to all zeros
   return(testStatus);
}  //SlidingBitTestHugeRegFmt0


static boolean TmbdFx_RegisterTest(int32 boardnum) 
{
   boolean  testStatus = TRUE; 
//   char dlogStr[128];

   int32 firstPin = boardnum * 128;
//   int32 noMask32 = 0xFFFFFFFF;
   int32 reg_value       = 0x0;
   int32 reg_write       = 0x0;
   int32 reg_expected    = 0x0;
   int32 reg_return_mod	 = 0x0;
   int32 reg_return      = 0x0;
   int32 errval, *errptr = &errval;
   int AddShift = 15;
   int AddMask	= 0x000001ff;
   int j, index;
   DiagCriteriaInt log;
   int g_slot = GetTmbdFxSlot(boardnum);
   char t_char_buf[256];
    
   // Array of TmbdFx Format128 registers to test
   reg_names TmbdFormat128RegArray[] = 
   {
      _TMTEST1,   // FMT128-104   	RW E0340200 TMBD TEST REGISTER
      //  _TMRESET,   // FMT128-101   	RW E0328200 TMBD RESET REGISTER
      //  _TMSEGEN,   // FMT128-103   	RW E0338200 PEC SEGMENT ENABLE REGISTER
      TMBUSENB,   // FMT128-022   	RW E00B0200 TMBD BUS ENABLE REGISTER
      TMINSTRIG1, // FMT128-106   	RW E0350200 TMU TRIGGER SELECT REGISTER
      TMSTART,    // FMT128-108   	RW E0360200 TMU START SELECT REGISTER
      TMSTOP,     // FMT128-109   	RW E0368200 TMU STOP SELECT REGISTER
      //  _TMCLKSEL,  // FMT128-102   	RW E0330200 TMBD CLOCK SELECT REGISTER
      //TMMUXSEL,   // FMT128-011   	RW E0058200 TMBD MUX SELECT REGISTER
      LAST_REG    
   };

#if 0
   // Array of Format000 registers to test

   reg_names TmbdFormat000RegArray[] = 
   {
      //RESET,       // FMT000-230       RW E0734000 RESET REGISTER
      //SEGEN,       // FMT000-086       RW E02B4000 SEGMENT ENABLE REGISTER
      //CLKSEL,      // FMT000-089       RW E02CC000 CLOCK SELECT REGISTER
      LAST_REG  
   };

   // Array of TmbdFx Local Instance of Format000 registers to read  
   // Needs to maintain the same order as TmbdFormat000RegArray[] with local instance
   reg_names TmbdFormat000ReadRegArray[] =
   {
      //  _TMRESET,   // FMT128-101   	RW E0328200 TMBD RESET REGISTER
      //    _TMSEGEN,   // FMT128-103   	RW E0338200 TMBD SEGMENT ENABLE REGISTER
      //    _TMCLKSEL,  // FMT128-102   	RW E0330200 TMBD CLOCK SELECT REGISTER
      LAST_REG  
   };
#endif

   // Array of FacFx Format000 registers to test

   reg_names FacFormat000RegArray[] = 
   {
      _FCTEST1,   // FMT000-396   	RW E0C64000 FAC TEST REGISTER
//Removed these until we have a good way to init the lookup table -mpb- 2006/03/02
//      FCLTADDR,   // FMT000-463   	RW E0E7C000 FAC VIRTUAL PEC SLOT LUT ADR REGISTER
//      FCLTDATA,   // FMT000-464   	RW E0E84000 FAC VIRTUAL PEC SLOT LUT ADR REGISTER
      FCJTAG,     // FMT000-466   	RW E0E84000 FAC JTAG PROM REGISTER  
      LAST_REG
   };

   // Array of RefClkFx Format000 registers to test

   reg_names RefClkFormat000RegArray[] = 
   {
      RCJTAG,      // FMT000-014       RW E0074000 REFCLK JTAG PROM REGISTER
      RCTEST,      // FMT000-015       RW E007C000 REFCLK TEST REGISTER
      LAST_REG  
   };

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// TmbdFormat128RegArray REGISTER TEST - Address/Data integrity test (writes address=data into select registers)
////////////////////////////////////////////////////////////////////////////////////////////////////////////////

   snprintf(t_char_buf, sizeof(t_char_buf),"TmbdFx Pin %3d RegisterTest\n", firstPin);
   log.dlog_printf(t_char_buf);
   for (j = 0; TmbdFormat128RegArray[j] != LAST_REG; j++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      //Index into DiagInfo and find register that matches the
      //one pointed to by <ArrayName>[j]
      for (index = 0; index < DiagInfoSize; index++)
         if (DiagInfo[index].index == TmbdFormat128RegArray[j])
            break;
      //At this point the var 'index' causes the DiagInfo array
      //to point the the register we want and 'index' is static
      //for the rest of the loop.

      // Check for valid register name
      if (index >= DiagInfoSize)
      {
         printf("*** TmbdFx Format128 Register Test found incorrect register index of %d\n", index);
// __DLOG_HERE__
         testStatus = FALSE;
         continue;               
      }

      // Get the register address, appropriate channel number, and write data = address
      reg_names reg_name = (reg_names)(DiagInfo[index].index);

      // Get base address and shift to LSB's
      reg_value = (DiagInfo[index].base >> AddShift) & AddMask; 
      reg_write = (reg_value & DiagInfo[index].write_mask) | DiagInfo[index].wr_protect_bits; 

       snprintf(t_char_buf, sizeof(t_char_buf),"TmbdFx for channel %d", firstPin);
      log.dlog_printf(t_char_buf);
      snprintf(t_char_buf, sizeof(t_char_buf),"        Writing %s to a value of 0x%.8X\n", DiagInfo[index].symbol, reg_write);
      log.dlog_printf(t_char_buf);
//      LtxFx fx1;
//      fx1.WriteInt32Register(reg_name,firstPin,reg_write); 	   
      tr_write_int(reg_name, ~firstPin, reg_write, 0);
   }  //TmbdFormat128RegArray write loop

   //Read data = address from all Format128registers of TMBD-FX
   for (j = 0; TmbdFormat128RegArray[j] != LAST_REG; j++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      for (index=0; index < DiagInfoSize;index++)
         if (DiagInfo[index].index == TmbdFormat128RegArray[j])
            break;

      // Check for valid register name  
      if (index >= DiagInfoSize)
      {
// __DLOG_HERE__
         printf("*** TmbdFx Format128 Register Test found incorrect register index of %d\n", index);
         testStatus = FALSE;
         continue;                
      }

      // Get the register address, appropriate channel and read the register
      reg_names reg_name = (reg_names)(DiagInfo[index].index);

      reg_value = (DiagInfo[index].base >> AddShift) & AddMask;	
      reg_expected = reg_value & DiagInfo[index].read_mask & (DiagInfo[index].write_mask);		 

//      reg_return = fx1->ReadInt32Register(reg_name,firstPin);      
      reg_return = tr_read_int(TPA_0, reg_name, ~firstPin, errptr);
      reg_return_mod = reg_return & (DiagInfo[index].write_mask) & (DiagInfo[index].read_mask);

      //reg_return = fx1->ReadInt32Register(reg_name,i.Pin());		//boudreau

      // Register data = register address?
      log.setTarget(reg_expected);
      if (!log.equal(DCV::SlotChannel{g_slot, pinNoToChan(firstPin)}, reg_return_mod, "TmbdFx FMT128"))
      {
         testStatus = FALSE;
	 log.fail (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
         DLog.HaltOnError("Halt On Error!");
//         BreakOnFail::create()->now("Halt On Error!");
//         printf("TmbdFx for channel %d", firstPin); 
//         printf("        Read error from %s Read= 0x%.8X, Expected= 0x%.8X\n",DiagInfo[index].symbol, reg_return[1], reg_expected);
      }
      else
	  {
	      log.pass (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
	      DLog.HaltOnTest("Halt On Test!");
	  }

//         BreakInTest::create()->now("Halt On Test!");
//      else if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//      {
//         DLog->printf("TmbdFx for channel %d", firstPin); 
//         DLog->printf("        Read from %s Read= 0x%.8X, Expected= 0x%.8X\n", DiagInfo[index].symbol, reg_return[1], reg_expected);
//      }
   }


////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// FacFormat000RegArray REGISTER TEST - Address/Data integrity test (writes address=data into select registers)
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		
//__FIX_ME__  Assume FAC is present for now
//   if (tmbdfx->IsFacPresent(g_slot))
//StiTmbdfx tmbdfx;
//   if (tmbdfx.IsFacPresent(19))
   if (firstPin == 0)  //if first TMBD
   {
#if 0
      if ((boolean)(ev_ts->GetBdStatus(EVb_FACFX, ~0, 0) == INSTALLED))
#endif
      {
// __DLOG_HERE__

         snprintf(t_char_buf, sizeof(t_char_buf),"    FacFx Format000 Register Test ...\n");
         log.dlog_printf(t_char_buf);
      // Insert FAC Format000 Test Here:
         for (j = 0; FacFormat000RegArray[j] != LAST_REG; j++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

            for (index=0; index < DiagInfoSize; index++)
               if (DiagInfo[index].index == FacFormat000RegArray[j])
                  break;

            // Check for valid register name
            if (index >= DiagInfoSize)
            {
// __DLOG_HERE__
               printf("*** FacFx Format000 Register Test found incorrect register index of %d\n", index);
               testStatus = FALSE;
               continue;                
            }

            // Get the register address, appropriate channel number, and write data = address
            reg_names reg_name = (reg_names)(DiagInfo[index].index);
    			
            // Get base address and shift to LSB's
            reg_value = (DiagInfo[index].base >> AddShift) & AddMask; //boudreau
            reg_write = (reg_value & DiagInfo[index].write_mask) | DiagInfo[index].wr_protect_bits; //boudreau
				
            snprintf(t_char_buf, sizeof(t_char_buf),"FAC_Fx for channel %d", firstPin);
            log.dlog_printf(t_char_buf);
            snprintf(t_char_buf, sizeof(t_char_buf),"        Writing %s to a value of 0x%.8X\n", DiagInfo[index].symbol, reg_write);
            log.dlog_printf(t_char_buf);
//         fx1->WriteInt32Register(reg_name,reg_write); 	 
            tr_write_int(reg_name, ~0, reg_write, 0);
         }
         // Read data = address from all registers of Fac-FX

         for (j = 0; FacFormat000RegArray[j] != LAST_REG; j++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

            for (index = 0; index < DiagInfoSize; index++)
               if (DiagInfo[index].index == FacFormat000RegArray[j])
                  break;
            // Check for valid register name  
            if (index >= DiagInfoSize)
            {
               printf("*** FacFx Format000 Register Test found incorrect register index of %d\n", index);
// __DLOG_HERE?__
               testStatus = FALSE;
               continue;                
            }

            // Get the register address, appropriate channel and read the register
            reg_names reg_name = (reg_names)(DiagInfo[index].index);

            reg_value = (DiagInfo[index].base >> AddShift) & AddMask;	
            reg_expected = reg_value & DiagInfo[index].read_mask & (DiagInfo[index].write_mask);		
				
//         reg_return=fx1->ReadInt32Register(reg_name);         
            reg_return = tr_read_int(TPA_0, reg_name, ~0, errptr);
            reg_return_mod = reg_return & (DiagInfo[index].write_mask) & (DiagInfo[index].read_mask);
            // Register data = register address?
	    log.setTarget(reg_expected);
	    if (!log.equal(DCV::SlotChannel{g_slot, pinNoToChan(firstPin)}, reg_return_mod, "FacFx FMT128"))
		{
		    log.fail (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
		    testStatus = FALSE;
		    DLog.HaltOnError("Halt On Error!");
		    //               printf("FAC_Fx for channel %d", firstPin); 
		    //               printf("        Read error from %s Read= 0x%.8X, Expected= 0x%.8X\n",DiagInfo[index].symbol, reg_return[1], reg_expected);
		}
            else
		{
		    log.pass (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
		    DLog.HaltOnTest("Halt On Test!");
		}
//         else if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//         {
//            printf("FAC_Fx for channel %d", firstPin); 
//            printf("        Read from %s Read= 0x%.8X, Expected= 0x%.8X\n", DiagInfo[index].symbol, reg_return[1], reg_expected);
//         }
         }
      }  //if FAC installed


////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// RefClkFormat000RegArray REGISTER TEST - Address/Data integrity test (writes address=data into select registers)
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Disable REFCLK bus in TMBDs other than the one being tested.

      //Assuming 0 means disabled in control register. Please verify!!!
      tr_write_int(TMBUSENB, ~firstPin, 0x2, 0);
      tr_write_int(TMBUSENB, ~firstPin, 0x3, 0);

//      if (tmbdfx->IsRefClkPresent(GetTmbdFxSlot(boardnum)))
      if (boardPresent(REFCLK_FX_BOARD_ID))
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

         snprintf(t_char_buf, sizeof(t_char_buf),"    RefClkFx Format000 Register Test ...\n");
          log.dlog_printf(t_char_buf);
         //Check register list
         for (j = 0; RefClkFormat000RegArray[j] != LAST_REG; j++)
         {
            for (index=0; index < DiagInfoSize; index++)
               if (DiagInfo[index].index == RefClkFormat000RegArray[j])
                  break;

            // Check for valid register name
            if (index >= DiagInfoSize)
            {
// __DLOG_HERE__
               printf("*** RefClk Format000 Register Test found incorrect register index of %d\n", index);
               testStatus = FALSE;
	       log.fail (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
               continue;                
            }

            // Get the register address, appropriate channel number, and write data = address
            reg_names reg_name = (reg_names)(DiagInfo[index].index);

            // Get base address and shift to LSB's
            reg_value = (DiagInfo[index].base >> AddShift) & AddMask; //boudreau
            reg_write = (reg_value & DiagInfo[index].write_mask) | DiagInfo[index].wr_protect_bits; //boudreau

            snprintf(t_char_buf, sizeof(t_char_buf),"RefClk_Fx for channel %d", firstPin);
            log.dlog_printf(t_char_buf);
            snprintf(t_char_buf, sizeof(t_char_buf),"        Writing %s to a value of 0x%.8X\n", DiagInfo[index].symbol, reg_write);
             log.dlog_printf(t_char_buf);
            tr_write_int(reg_name, ~0, reg_write, 0);
         }

         // Read data = address from all registers of RefClk-FX
         for (j = 0; RefClkFormat000RegArray[j] != LAST_REG; j++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

            for (index=0; index < DiagInfoSize;index++)
               if (DiagInfo[index].index == RefClkFormat000RegArray[j])
                  break;
            // Check for valid register name  
            if (index >= DiagInfoSize)
            {
// __DLOG_HERE__
               printf("*** RefClk Format000 Register Test found incorrect register index of %d\n", index);
               testStatus = FALSE;
	       log.fail (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
               continue;                
            }
				
            // Get the register address, appropriate channel and read the register
            reg_names reg_name = (reg_names)(DiagInfo[index].index);

            reg_value = (DiagInfo[index].base >> AddShift) & AddMask;	
            reg_expected = reg_value & DiagInfo[index].read_mask  & (DiagInfo[index].write_mask);		

            reg_return = tr_read_int(TPA_0, reg_name, ~0, errptr);
            reg_return_mod = reg_return & (DiagInfo[index].write_mask) & (DiagInfo[index].read_mask);

            // Register data = register address?
//            DLog->setTarget(reg_expected);
//            if (!DLog->equal(firstPin, reg_return_mod, "RefClkFx FMT000"))
	    log.setTarget(reg_expected);
	    if (!log.equal(DCV::SlotChannel{g_slot, pinNoToChan(firstPin)}, reg_return_mod, "RefClkFx FMT000"))
            {
               testStatus = FALSE;
	       log.fail (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
               DLog.HaltOnError("Halt On Error!");
//               BreakOnFail::create()->now("Halt On Error!");
//               printf("RefClk_Fx for channel %d", firstPin); 
//               printf("        Read error from %s Read= 0x%.8X, Expected= 0x%.8X\n",DiagInfo[index].symbol, reg_return[1], reg_expected);
            }
            else
		{
		    log.pass (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
		    DLog.HaltOnTest("Halt On Test!");
		}
//               BreakInTest::create()->now("Halt On Test!");
//            else if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//            {
//               printf("RefClk_Fx for channel %d", firstPin); 
//               printf("        Read from %s Read= 0x%.8X, Expected= 0x%.8X\n", DiagInfo[index].symbol, reg_return[1], reg_expected);
//            }
         }

         //__FIX_ME__ Is this needed?
         //Software Reset on all registers
         //tmbdfx->WriteRegister(g_slot, 0x00B, 0x0010);
      }  //if (tmbdfx->IsRefClkPresent(g_slot))
   }  //if first TMBD

//__FIX_ME__ Is this needed?
//   for (int slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
//   {
//      if (tmbdfx->IsThis(slot))
//         tmbdfx->BoardInit(slot);
//   }
//   tmbdfx->BoardInit(GetTmbdFxSlot(boardnum));
   tr_write_int(TMBUSENB, ~firstPin, 0x2, 0);

   return(testStatus);
}  //TmbdFx_RegisterTest


//static boolean TmbdFx_DataBusTest(DiagCritiera *DLog, int32 boardnum) 
static boolean TmbdFx_DataBusTest(int32 boardnum) 
{ 
//   int channel    = 0;
   boolean testStatus = TRUE;
   int32 noMask32 = 0xFFFFFFFF;
//   int32 reg_value    = 0x0;
//   int32 reg_write    = 0x0;
//   int32 reg_expected = 0x0;
   int32 firstPin = boardnum * 128;
//   unsigned short  tmbdTestReg = 0x00A;
//   unsigned short  noMask16 = 0xFFFF;
   DiagCriteriaInt log;
   char t_char_buf[256];
   int g_slot = GetTmbdFxSlot(boardnum);

   snprintf(t_char_buf, sizeof(t_char_buf),"TmbdFx Pin %3d DataBusTest\n", firstPin);
   log.dlog_printf(t_char_buf);
   ////////////////////////////////////////////////////////////////////////////////
   ////////////////////////////////////////////////////////////////////////////////
   // TMBD Backplane Huge Address Bus Interface Test // WALKING Ones, WALKING Zeroes - tests for data bus integrity, writes to TESTREG on BI FPGA
    snprintf(t_char_buf, sizeof(t_char_buf),"    TmbdFx Backplane DataBusTest\n");
    log.dlog_printf(t_char_buf);
   if (!EVc_SlidingBitTestHugeReg(_TMTEST1, firstPin, noMask32, g_slot, log))
   {
       log.fail (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
       DLog.HaltOnError("Halt On Error!");
       testStatus = FALSE;
   }
   else{
       log.pass (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
       DLog.HaltOnTest("Halt On Test!");
   }
   if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

   ////////////////////////////////////////////////////////////////////////////////
   // FAC Huge Address Bus Interface Test // WALKING Ones, WALKING Zeroes - tests for data bus integrity, writes to TESTREG on BI FPGA
//   if (tmbdfx->IsFacPresent(g_slot))
   if (firstPin == 0)
   {
#if 0
      if ((boolean)(ev_ts->GetBdStatus(EVb_FACFX, ~0, boardnum) == INSTALLED))
#endif
      {

         snprintf(t_char_buf, sizeof(t_char_buf),"    TmbdFx FacFx DataBusTest ...\n");
         log.dlog_printf(t_char_buf);
         if (!EVc_SlidingBitTestHugeRegFmt0 (_FCTEST1, noMask32, g_slot, log))
         {
	     log.fail (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
	     testStatus = FALSE;
	     DLog.HaltOnError("Halt On Error!");
         }
         else{
	     log.pass (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
	     DLog.HaltOnTest("Halt On Test!");
	 }
      }

      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

   ////////////////////////////////////////////////////////////////////////////////
   // REFCLK Huge Address Bus Interface Test // WALKING Ones, WALKING Zeroes - tests for data bus integrity, writes to TESTREG on BI FPGA

//      tr_write_int(TMBUSENB, ~firstPin, 0x3, 0);
//      test = tmbdfx->IsRefClkPresent(g_slot);
//      if (tmbdfx->IsRefClkPresent(GetTmbdFxSlot(boardnum)))
      if (boardPresent(REFCLK_FX_BOARD_ID))
      {

         snprintf(t_char_buf, sizeof(t_char_buf),"    TmbdFx RefClkFx DataBusTest ...\n");
         log.dlog_printf(t_char_buf);
         tr_write_int(TMBUSENB, ~firstPin, 0x3, 0);

         if (!EVc_SlidingBitTestHugeRegFmt0 (RCTEST, noMask32, g_slot, log))
         {
            testStatus = FALSE;
	    log.fail (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
            DLog.HaltOnError("Halt On Error!");
         }
         else
	     {
		 log.pass (DCV::SlotChannel{g_slot, pinNoToChan(firstPin)});
		 DLog.HaltOnTest("Halt On Test!");
	     }

         tr_write_int(TMBUSENB, ~firstPin, 0x2, 0);
      }
   }

//   tmbdfx->BoardInit(GetTmbdFxSlot(boardnum));

   return(testStatus);
}  // TmbdFx_DataBusTest


void TmbdFx::setupTask(evc_Pgid testPins, int testSel, boolean debugEnable)
{
    Test_pins = testPins;
    Enable_debug = debugEnable;
    TmbdFx_Id_Test = TmbdFx_EEPROM_Test = TmbdFx_Temp_Test = TmbdFx_DataBus_Test = TmbdFx_Register_Test = false;

    switch(testSel)
    {
    case 0:
	TmbdFx_Id_Test = true;
	break;
    case 1:
	 TmbdFx_EEPROM_Test = true;
	break;
    case 2:
	 TmbdFx_Temp_Test = true;
	break;
    case 3:
	 TmbdFx_DataBus_Test = true;
	break;
    case 4:
	 TmbdFx_Register_Test = true;
	break;
    }
}

//------------------------------------------------------------------------------
tm_rslt TmbdFx::Execute( void )
{
   boolean checkerStatus = TRUE;  //Assume PASS
   int32 tmbdnum = 0;
   DiagCriteriaInt log;
   char t_char_buf[256];
   //////////////////////////////////////////////////////////////////////////////////////////////
   // Check for test enable 
   /////////////////////////////////////////////////////////////////////////////////////////////


   DLog.SetFormat(HexFormat);
   DLog.SetFormat(FloatFormat);

   if (TmbdFx_Id_Test)
   {
      DLog.SetTestTitle("digital_ck:TmbdFx IdTest");
      DLog.setTestIDIncrement(0);
      for (tmbdnum = 0; tmbdnum < 4; tmbdnum++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         if ((boolean)(ev_ts->GetUserBdStatus(TMBBID, ~0, tmbdnum) == INSTALLED))
             
         {
//            if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//               printf("Testing TmbdFx for channels %d -> %d\n", tmbdnum * 128, (tmbdnum * 128) + 127);
//            else
//              printf(".");
            snprintf(t_char_buf, sizeof(t_char_buf),"Testing TmbdFx for channels %d -> %d\n", tmbdnum * 128, (tmbdnum * 128) + 127);
             log.dlog_printf(t_char_buf);

            if (!TmbdFx_IdTest(tmbdnum))
               checkerStatus = FALSE;
         }
      }
      DLog.setTestIDIncrement(1);
//      DLog.DisplayFailPins();
//      DLog.DisplayTestSummary();
      printf("\n");
   }

   if (TmbdFx_EEPROM_Test)
   {
      DLog.SetTestTitle("digital_ck:TmbdFx EEPROM Test");
      DLog.setTestIDIncrement(0);
      for (tmbdnum = 0; tmbdnum < 4; tmbdnum++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         if ((boolean)(ev_ts->GetUserBdStatus(TMBBID, ~0, tmbdnum) == INSTALLED))
         {
//            if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//               printf("Testing TmbdFx for channels %d -> %d\n", tmbdnum * 128, (tmbdnum * 128) + 127);
//            else
//               printf(".");
            snprintf(t_char_buf, sizeof(t_char_buf),"Testing TmbdFx for channels %d -> %d\n", tmbdnum * 128, (tmbdnum * 128) + 127);
             log.dlog_printf(t_char_buf);
            if (!TmbdFx_EepromTest(tmbdnum))
               checkerStatus = FALSE;
         }
      }
      DLog.setTestIDIncrement(1);
//      DLog.DisplayFailPins();
//      DLog.DisplayTestSummary();
      printf("\n");
   }

   if (TmbdFx_Temp_Test)
   {
      DLog.SetTestTitle("digital_ck:TmbdFx Temperature Test", CheckerDLog::dlogFltType);
      DLog.setTestIDIncrement(0);
      for (tmbdnum = 0; tmbdnum < 4; tmbdnum++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         if ((boolean)(ev_ts->GetUserBdStatus(TMBBID, ~0, tmbdnum) == INSTALLED))
         {
//            if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//               printf("Testing TmbdFx for channels %d -> %d\n", tmbdnum * 128, (tmbdnum * 128) + 127);
//            else
//               printf(".");
            snprintf(t_char_buf, sizeof(t_char_buf),"Testing TmbdFx for channels %d -> %d\n", tmbdnum * 128, (tmbdnum * 128) + 127);
             log.dlog_printf(t_char_buf);
            if (!TmbdFx_TempTest(tmbdnum))
               checkerStatus = FALSE;
         }
      }
      DLog.setTestIDIncrement(1);
//      DLog.DisplayFailPins();
//      DLog.DisplayTestSummary();
      printf("\n");
   }

   if (TmbdFx_DataBus_Test)
   {
      DLog.SetTestTitle("digital_ck:TmbdFx DataBus Test");
      DLog.setTestIDIncrement(0);
      for (tmbdnum = 0; tmbdnum < 4; tmbdnum++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         if ((boolean)(ev_ts->GetUserBdStatus(TMBBID, ~0, tmbdnum) == INSTALLED))
         {
//            if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//               printf("Testing TmbdFx for channels %d -> %d\n", tmbdnum * 128, (tmbdnum * 128) + 127);
//            else
//               printf(".");
            snprintf(t_char_buf, sizeof(t_char_buf),"Testing TmbdFx for channels %d -> %d\n", tmbdnum * 128, (tmbdnum * 128) + 127);
             log.dlog_printf(t_char_buf);
            if (!TmbdFx_DataBusTest(tmbdnum))
               checkerStatus = FALSE;
         }
      }
      DLog.setTestIDIncrement(1);
//      DLog.DisplayFailPins();
//      DLog.DisplayTestSummary();
      printf("\n");
   }

   if (TmbdFx_Register_Test)
   {
      DLog.SetTestTitle("digital_ck:TmbdFx Register Test");
      DLog.setTestIDIncrement(0);
      for (tmbdnum = 0; tmbdnum < 4; tmbdnum++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         if ((boolean)(ev_ts->GetUserBdStatus(TMBBID, ~0, tmbdnum) == INSTALLED))
         {

            snprintf(t_char_buf, sizeof(t_char_buf),"Testing TmbdFx for channels %d -> %d\n", tmbdnum * 128, (tmbdnum * 128) + 127);
             log.dlog_printf(t_char_buf);
//            TmbdFx_RegisterTest(&Dlog, tmbdnum);
            if (!TmbdFx_RegisterTest(tmbdnum))
               checkerStatus = FALSE;
         }
      }
      DLog.setTestIDIncrement(1);
//      DLog.DisplayFailPins();
//      DLog.DisplayTestSummary();
      printf("\n");
   }

   return((tm_rslt)checkerStatus);
} // TmbdFx::Execute */

//------------------------------------------------------------------------------
void TmbdFx::MakeReady( EVt_MethodStages  )
{
} // TmbdFx::MakeReady */

//------------------------------------------------------------------------------
void TmbdFx::StartUp( void )
{
} // TmbdFx::StartUp */

//------------------------------------------------------------------------------
boolean TmbdFx::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmbdFx::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmbdFx::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmbdFx::RTParamCheck */

//------------------------------------------------------------------------------
void TmbdFx::Reset( void )
{
   //Make sure correct bus in enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmbdFx::Reset */

//------------------------------------------------------------------------------
void TmbdFx::Release( void )
{
} // TmbdFx::Release */

//------------------------------------------------------------------------------
void TmbdFx::Help( void )
{
} // TmbdFx::Help */

//------------------------------------------------------------------------------
void TmbdFx::ProgramLoad( void )
{
} // TmbdFx::ProgramLoad */

//------------------------------------------------------------------------------
void TmbdFx::ProgramUnLoad( void )
{
} // TmbdFx::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmbdFx::ProcessStart( void )
{
} // TmbdFx::ProcessStart */

//------------------------------------------------------------------------------
void TmbdFx::ProcessEnd( void )
{
} // TmbdFx::ProcessEnd */

//------------------------------------------------------------------------------
void TmbdFx::ResetRecover( void )
{
} // TmbdFx::ResetRecover */

//------------------------------------------------------------------------------
const char* TmbdFx::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmbdFx::CompileDate */

