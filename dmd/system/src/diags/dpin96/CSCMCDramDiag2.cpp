/**********************************************************************
 * Module:  MCDramDiag2.cpp
 *
 * Author:  Ben White
 *          Copyright 2004, Credence Systems Corporation
 *
 * Purpose: MCFPGA diagnostics for SPE controller rev 2.
 *
 * Notes:
 *
 **********************************************************************/

#include <iostream>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "cd_pg.h"
#include "system/include/diags/dpin96/temp_datalog.h"

#include "climits"
#include <vector>
#include <string>
//#include "speLogMessage.h"
#include "UtilImpl.h"

#include "CSCMCDramDiag2.h"



// 2004-JUN-22:  burst write works on hardware and in DSIM (with extra waits).
//               burst read has failures in hardware, and causes DSIM to hang.
#define BURST_WRITE  (1)
#define BURST_READ   (1)
#undef  BURST_WRITE
#undef  BURST_READ


using namespace std;
using LTXC::Cosmos::MicroSecDelay;

#if defined(DPIN96_REV_B)
   const int NUM_WORDS_PER_VECT    = 6;
#endif
#if defined(DPIN96_REV_C)
   const int NUM_WORDS_PER_VECT    = 7;
#endif

#include "TestIDRegistry_chk.h"

// This is the rev B pattern definition.
// Pattern is shown here 6 words per line for readability.
// Lower 48 bits are vector control data; uper 144 bits are
// per-channel vector data.
//
// Specific control bit definitions are:
//   D00-07:  fset
//   D08-15:  tset
//   D16-27:  repeat
//   D28-28:  STV (store vector in hist ram)
//   D29-29:  Scope Sync
//   D30-30:  Ignore Fail
//   D31-31:  FC_end    (fail capture end)
//   D32-32:  FC_start  (fail capture start)
//   D33-47:  STIL tag
//
// Per-channel vector data definitions are (from the DPIN96 Timing SRS):
//   D48-95:    M port data  (INH)
//   D96-143:   N port data  (data)
//   D144-192:  O port data  (mask)


// And here is the rev C pattern definition.
// Pattern is shown here 7 words per line for readability.
// Lower 76 bits are vector control data; uper 144 bits are
// per-channel vector data.
//
// Specific control bit definitions are:
//   D00-07:  fset
//   D08-15:  tset
//   D16-31:  STIL tag
//   D32-63:  repeat, loop count, jump label
//   D64-64:  STV (store vector in hist ram)
//   D65-65:  Scope Sync
//   D66-66:  Ignore Fail
//   D67-67:  Cycle Type Error
//   D68-68:  Cycle Type Data
//   D69-69:  FC_end    (fail capture end)
//   D70-70:  FC_start  (fail capture start)
//   D71-71:  Assert Scan Data
//   D72-75:  Op code (see definitions in Sierra)
//
// Per-channel vector data definitions are (from the DPIN96 Timing SRS):
//   D80-127:   M/A port data  (INH)
//   D128-175:  N/B port data  (data)
//   D176-223:  O/C port data  (mask)


// Pattern2 is a "do nothing" or background pattern that can be
// loaded repeatedly.  It uses a drive low (fset = 1) and compare
// low (channel data = x00 binary) pattern, which should always pass.
// Again, see the Timing SRS for more explanation.
#if defined(DPIN96_REV_B)
static csc::UINT32 test_pattern2[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Lo, Compare Lo, no repeats.
   0x10000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
const int NUM_VECTORS_PATTERN2 =
   (sizeof(test_pattern2)/(sizeof(csc::UINT32)*6));
#endif

#if defined(DPIN96_REV_C)
static csc::UINT32 test_pattern2[] = {
   // STV=1 on all vectors
   // Same STIL tag on each vector
   // Drive Lo, Compare Lo, no repeats.
   // D68 (Cycle Type Data) = 1 on all vectors (enable DUT data capture)
   //   w0          w1         w2          w3          w4          w5          w6
   0x00020000, 0x00000000, 0x00000011, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
const int NUM_VECTORS_PATTERN2 =
   (sizeof(test_pattern2)/(sizeof(csc::UINT32)*7));
#endif

static csc::UINT32 test_pattern_loopStart[] = {
   // STV=1 on all vectors
   // Same STIL tag = 3 (loop start)
   // Drive Hi (data-independent), Compare Lo, opcode = loop start (0x8).
   // Loop count = 0, this will be inserted dynamically.
   //   w0          w1         w2          w3          w4          w5          w6
   0x00030001, 0x00000000, 0x00000801, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
const int NUM_VECTORS_PATTERN_LOOPSTART =
   (sizeof(test_pattern_loopStart)/(sizeof(csc::UINT32)*7));

static csc::UINT32 test_pattern_loopEnd[] = {
   // STV=1 on all vectors
   // Same STIL tag = 4 (loop 1 end)
   // Drive Hi (data-independent), Compare Lo, opcode = loop 1 end (0xF).
   // Loop count = X (don't care).
   //   w0          w1         w2          w3          w4          w5          w6
   0x00040001, 0x00000000, 0x00000F01, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
const int NUM_VECTORS_PATTERN_LOOPEND =
   (sizeof(test_pattern_loopEnd)/(sizeof(csc::UINT32)*7));



// default xtor for SPE controller
CSCMCDramDiag2::CSCMCDramDiag2(void)
{
   m_slot   = 0;
   setSlot(m_slot);
   sout.clear();

   m_capMemSTILtag = new int[MAX_CAPTURE_MEMORY_DEPTH];
}


// offical xtor for SPE controller
CSCMCDramDiag2::CSCMCDramDiag2(string config, int slot)
{
   m_slot   = slot;
   setSlot(slot);
   sout.clear();

   m_capMemSTILtag = new int[MAX_CAPTURE_MEMORY_DEPTH];
}

// Dtor
CSCMCDramDiag2::~CSCMCDramDiag2()
{
   if (m_capMemSTILtag != 0)  {
      delete [] m_capMemSTILtag;
      m_capMemSTILtag = 0;
   }
}



void CSCMCDramDiag2::registerTask()
{
    /*Register("MC Deep Capture Tagged Test",        // task name
          keTSKTYPE_DIAGNOSTICS,    // task type
          "SN11111",                // task serial #
          "REV012",                 // task revision #
          // description:
          "Loads user-specified # of vectors into DRAM, and inserts a short loop at the beginning and end of the pattern.  Fails are planted on the loop start end loop end vectors.  After the pattern burst, the diag verifies history RAM and LFSR.  No Pin Electronics involved, no external capture RAM.");
    DeclareTargetType(csc::keInstrumentType_DPin96);*/
}


int CSCMCDramDiag2::runTask()
{
   int result = keTR_PASSED;
int resultPass = 0;
   int resultFail = 0;

   // Get Slot of the board being tested
   int iSlot;
   std::vector<int> vSlot;
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "MC Deep Capture Tagged Test";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots.
   for (int i = 0; i < vSlot.size(); ++ i) {
	   iSlot = vSlot[i];
	   DiagSupportLib::SetSlotNumber(iSlot);
	   try  {
		   CSC::Diag::teDiagResult  r1;

		   //CSCMCDramDiag2 *myDiag = new CSCMCDramDiag2("DUMMY", iSlot);
		   CSCMCDramDiag2 *myDiag = this;

		   myDiag->MCDramDiag_init(iSlot, 0);    // 0 = slice

		   // Run the test (task) here.
		   int brdOffset = myDiag->getBoardOffset();
		   r1 = myDiag->mc_deep_capture_tagged_test(MCFPGA0, brdOffset, true);

		   // Clean up the diag class instance here, but not delete it.
		   // The SMC will crash, if the instance is deleted. CR 100461
		   myDiag->MCDramDiag_cleanup();
		   // delete myDiag;
		   if (r1 == CSC::Diag::keCalDiagPass)
			   ++resultPass;
		   else
			   ++resultFail;
	   }  // try
	   catch (CSCErrorException  &e)  {
		   cerr << e.getMessage().c_str();
		   cerr << e.getInternalMessage().c_str();
	   }
	   catch (exception  &e)  {
		   cerr << e.what() << endl;
	   }
   }

   if ((resultFail + resultPass) != vSlot.size())
	   return keTR_ABORTED;
   if (resultFail)
	   return keTR_FAILED;
   else
	   return keTR_PASSED;
}

// Parse / interpret environment variables pertaining to MC diags.
//##ModelId=4194F3F80398
void CSCMCDramDiag2::getEnvir()
{
   char  datalog_level[255];

   string s_datalog_level;
   // Get{String,Int,Float}Parameter returns false if parameter
   // was not found.
   if (GetStringParameter("DATALOG_LEVEL", s_datalog_level) == false)  {
      m_datalog_level = CSC::Diag::keDatalogAll;
   }
   else  {
      strcpy(datalog_level , s_datalog_level.c_str());
      for (unsigned int i=0; i<strlen(datalog_level); i++)  {
         // convert to upper-case.
         datalog_level[i] = toupper(datalog_level[i]);
      }
      if (strcmp(datalog_level, "NONE") == 0)  {
         m_datalog_level = CSC::Diag::keDatalogNone;
      }
      else if (strcmp(datalog_level, "ALL") == 0)  {
         m_datalog_level = CSC::Diag::keDatalogAll;
      }
      else if (strcmp(datalog_level, "FAIL") == 0)  {
            m_datalog_level = CSC::Diag::keDatalogFail;
         }
         else if (strcmp(datalog_level, "PASS") == 0)  {
            m_datalog_level = CSC::Diag::keDatalogPass; }
   }

   string s_num_vectors;
   if (GetStringParameter("NUM_VECTORS_STATIC", s_num_vectors) == false)  {
      m_num_vectors_static = 8192;
   }
   else  {
      // convert num vectors string to integer, and assume the value is
      // decimal.
      m_num_vectors_static = strtol(s_num_vectors.c_str(), 0, 10) + 2;
   }

   if (GetStringParameter("NUM_VECTORS_FUNCTIONAL", s_num_vectors) == false)  {
      m_num_vectors_functional = 8192;
   }
   else  {
      // convert num vectors string to integer, and assume the value is
      // decimal.
      m_num_vectors_functional = strtol(s_num_vectors.c_str(), 0, 10) + 2;
   }

   string s_start_addr;
   if (GetStringParameter("START_ADDR", s_start_addr) == false)  {
      m_start_address = 0;
   }
   else  {
      // convert address string to integer, and assume the value is hex.
      m_start_address = strtol(s_start_addr.c_str(), 0, 16);
   }

   string s_addr_inc;
   if (GetStringParameter("ADDR_INC", s_addr_inc) == false)  {
      m_address_increment = 0;
   }
   else  {
      m_address_increment = strtol(s_addr_inc.c_str(), 0, 16);
   }

   string s_max_fail;
   if (GetStringParameter("MAX_FAIL", s_max_fail) == false)  {
      m_max_fail = 16;
   }
   else  {
      // convert maxfail string to integer, and assume the value is decimal.
      m_max_fail = strtol(s_max_fail.c_str(), 0, 10);
   }

   string s_mc_init;
   if (GetStringParameter("INIT", s_mc_init) == false)  {
      m_enable_init = true;
   }
   else  {
      if (strcmp(s_mc_init.c_str(), "0") == 0)  {
         m_enable_init = false;
      }
      else  {
         m_enable_init = true;
      }
   }

   const unsigned int default_period = 0x8000;  // 0x8000 = ~~ 640 nsec
   string s_period;
   if (GetStringParameter("PERIOD", s_period) == false)  {
      setPeriod((unsigned int) default_period);
   }
   else  {
      // convert period string to integer, and assume the value is hex.
      setPeriod((unsigned int) strtol(s_period.c_str(), 0, 16));
   }

   string s_period_decr;
   if (GetStringParameter("PERIOD_DECR", s_period_decr) == false)  {
      // default is not to do any auto-decrement.
      m_period_decr = ((unsigned int) 0);
   }
   else  {
      // convert auto-decr string to integer, and assume the value is hex.
      m_period_decr = ((unsigned int) strtol(s_period_decr.c_str(), 0, 16));
   }

   string s_reload_count;
   if (GetStringParameter("RELOAD_COUNT", s_reload_count) == false)  {
      // 0 means reload does not stop.
      m_reload_count = 0;
   }
   else  {
      // convert reload count string to integer, and assume the value is
      // decimal.
      m_reload_count = strtol(s_reload_count.c_str(), 0, 10) ;
   }

   // Calculate default sleep interval for use in simulation runs.
   // It depends on the number of channels being simulated.
   m_sleep_interval = ((n_board_chnl / 8) + 1) * 2;

   // Replace the default vector pattern with the user-specified
   // patterns, if any.
   for (int i=0; i < NUM_WORDS_PER_VECT; i++)  {
      stringstream propertyName;
      propertyName << "MC_BASIC_PATTERN" << i;
      string s_pattern ;
      if (GetStringParameter(propertyName.str().c_str(), s_pattern) == false) {
         // test_pattern2[i] = default value;
      }
      else  {
         // convert pattern string to unsigned int.  Assume the value is hex.
         test_pattern2[i] =  strtoul(s_pattern.c_str(), 0, 16);
      }
   }

}


//##ModelId=4194F3F902F0
void CSCMCDramDiag2::setBoardOffset(unsigned int offset)
{
   m_boardOffset = offset;
}

//##ModelId=4194F3F902F9
unsigned int CSCMCDramDiag2::getBoardOffset(void)
{
   return(m_boardOffset);
}


int CSCMCDramDiag2::MCDramDiag_init(unsigned int slot, unsigned int slice)
{
   csc::UINT32  mcRev;

   getEnvir();


   // if (chk_pg_file_open() == ERROR)  {
   //   return 1;
   // }


   // Which instrument (device) to test?  Loop through all boards
   // in the testhead, and test those which are Dpin96 type.
   CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
   CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
   for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
      if (itr->second.get_m_instrumentType() == csc::keInstrumentType_DPin96)  {
        if (slot == itr->second.get_m_slot()) {
           pDPIN96 = new CSCDPIN96CardImp(itr->second.get_m_instInfoPtr(), slot, "");
           pDPIN96->disableMultiSite();
           pRT = pDPIN96->getKalosRT();
           setSlot(slot);
           setSlice(slice);
           setBoardOffset(itr->second.get_m_sequence());

           /*sout << "Running MCFPGA diags for DPIN96 (slot) (" << slot << ")" << endl;
           //LogMessage(sout.str().c_str(), keDCLOG_ALL);
           LogMessage(sout, keDCLOG_ALL);*/

           pRT->w_rt_init_vars();
           /*sout << "n_board_chnl=" << n_board_chnl << " n_omni=" << n_omni << endl;
           LogMessage(sout, keDCLOG_ALL);*/

           chk_pg_cd_vplist_init();

           pDPIN96->readPageDPIN96Reg(dpin96::Page_MemCtrl_0, A_MC_REV, mcRev);
           //spe_dlg_hdr(HDR1, "--     Firmware Rev 0x%08x", mcRev);

           break;
        }
      }
   }

   return 0;
}

void CSCMCDramDiag2::MCDramDiag_cleanup()
{
   chk_pg_cd_vplist_free();

   delete pDPIN96;
   pDPIN96 = 0;
   pRT = 0;


   // chk_pg_file_close();
}


// Reset the memory controller, and init DRAM.
// Gerald says we need to do this once per process,
// or perhaps once per power-up.
//##ModelId=4194F3F8033F
void CSCMCDramDiag2::mc_init(csc::UINT32 pageData)
{
   static bool first_time  = true;

   // There are two "first-time" flags:  one for MCFPGA0,
   // and other for MCFPGA1.
   /*static bool dm_init_first_time[MAX_BOARDS*2] = {
      true, true, true, true, true, true, true, true,
      true, true, true, true, true, true, true, true,
      true, true, true, true, true, true, true, true,
      true, true, true, true, true, true, true, true,
      true, true, true, true, true, true, true, true
      };*/

   if (first_time == true)  {
      first_time = false;
      switch (m_enable_init)  {
      case true:
         //sout << "MC_INIT is enabled." << endl;
         break;
      case false:
         //sout << "MC_INIT is disabled." << endl;
         break;
      }
      LogMessage(sout, keDCLOG_ALL);
   }

   if (m_enable_init == false)  {
      return;
   }

   // convert the MC pageData (a 5-bit field) into a
   // 1-bit number used to index the "first_time" array.
   int pageDataModulo2 = pageData - dpin96::Page_MemCtrl_0;

   // if (dm_init_first_time[pageDataModulo2] == true)
   if (true == true)  {
      /*sout << "Now doing MC_RST and MC_DM_INIT" << endl;
      LogMessage(sout, keDCLOG_ALL);*/
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_RST, 1);
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_INIT, 1);
      //dm_init_first_time[pageDataModulo2] = false;

      // do not poll MC_DM_STAT, just wait 10 usec, per Dennis Meyer, 2005-04-27
      CSCUtilImpl::DMD_wait(10.0E-06);
   }
}

// This function will wait until MC_DM_STAT (the Dram
// busy flag) goes low, or until the specified number
// of loop iterations has timed out.  This routine
// assumes that MC_DM_STAT is already high (1) upon
// entry.  If you don't want to blindly assume that,
// then call wait_for_dram_busy().
//##ModelId=4194F3F80348
int CSCMCDramDiag2::check_dram_busy(unsigned int pageData, unsigned int timeout)
{
   csc::UINT32  dramStatus;
   const unsigned int    DRAM_BUSY = 1;
   CSCTesterMode  *tmode = CSCTesterMode::getInstance();

   if (tmode->getTesterMode() == csc::keSimulation)  {
      // This is a work-around for a timing problem in simulation:
      // the reset/init firmware logic takes too long to complete.
      // In hardware, it's faster than the CPU, but in simulation,
      // it's much slower.
      sleep(10);
   }

   dramStatus = DRAM_BUSY;
   while ((dramStatus == DRAM_BUSY) && (timeout > 0))  {
      pDPIN96->readPageDPIN96Reg(pageData, A_MC_DM_STAT, dramStatus);
      // sout << "." ;
      if (tmode->getTesterMode() == csc::keSimulation)  {
         sleep(m_sleep_interval);
      }
      else  {
         MicroSecDelay::wait(1000);
      }
      timeout--;
   }
   // sout << endl;

   if (timeout == 0)  {
      cerr << "Warning:  timeout occurred in check_dram_busy()!" << endl;
      return (-1);
   }

   return(0);
}


// Check to see if a pattern is running in Omni.
// This checks a single omni only!
//##ModelId=4194F3F8035D
int CSCMCDramDiag2::check_pg_busy(unsigned int pageData, unsigned int timeout)
{
   csc::UINT32  pgStatus;
   const unsigned int    PG_BUSY = 1;

   if ((n_board_chnl <= 48)  && (pageData == dpin96::Page_Omni_1))  {
      return(0);
   }

   CSCTesterMode  *tmode = CSCTesterMode::getInstance();

   pgStatus = PG_BUSY;
   while ((pgStatus == PG_BUSY) && (timeout > 0))  {
      pDPIN96->readPageDPIN96Reg(pageData, A_PG_STAT, pgStatus);
      // sout << "." ;
      if (tmode->getTesterMode() == csc::keSimulation)  {
         // This is a work-around for a timing problem in simulation:
         // the reset/init firmware logic takes too long to complete.
         // In hardware, it's faster than the CPU, but in simulation,
         // it's much slower.
         sleep(m_sleep_interval);
      }
      else {
         MicroSecDelay::wait(1000);
      }
      timeout--;
   }
   // sout << endl;

   if (timeout == 0)  {
      m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, "MC Deep Capture Tagged Test","Warning:  timeout occurred in check_PG_busy()!");
      //cerr << "Warning:  timeout occurred in check_PG_busy()!" << endl;
      return (1);
   }

   return(0);
}


// Check the status of the main DPIN96 instruction FIFO.
// It is 512 words (instructions) deep, but here we will
// pause if the (current) depth exceeds 8 words.
//##ModelId=4194F3F8037B
int CSCMCDramDiag2::check_bi_fifo_busy(unsigned int timeout)
{
   csc::UINT32  fifoDepth;
   const unsigned int    MAX_DEPTH = 8;

   CSCMessageDriverInterface *p_msgDvr = CSCMessageDriverInterface::getInstance();
   CSCTesterMode  *tmode = CSCTesterMode::getInstance();

   if (tmode->getTesterMode() == csc::keSimulation)  {
      // BI registers not available in simulation --
      // I guess we'll just assume that the FIFO is not full.
      return(0);
   }

   fifoDepth = 9999;
   while ((fifoDepth > MAX_DEPTH) && (timeout > 0))  {
      //pDPIN96->readPageDPIN96Reg(pageData, A_BI_FF_DPTH, fifoDepth);
      int slot = pDPIN96->getSlot();
      fifoDepth = p_msgDvr->readData(slot, A_BI_FF_DPTH);
      // sout << "." ;
      MicroSecDelay::wait(1000);
      timeout--;
   }
   // sout << endl;

   if (timeout == 0)  {
      cerr << "Warning:  timeout occurred in check_bi_fifo_busy()!" << endl;
      return (-1);
   }

   return(0);
}

// Set up the minimum necessities in history RAM for purposes
// of running the MC to OMNI transfer test:
//     - Clear history RAM
//     - Log all vectors / cycles

//##ModelId=4194F3F900CA
void CSCMCDramDiag2::setup_history_ram(csc::UINT32 pageData, int brdOffset)
{
   const int  HISTORY_RAM_DEPTH = S_PG_HST_RAM_ALL;
   unsigned int section = pDPIN96->convertPageToSection(pageData);
   UINT64 arm_val[1] = {0xFFFFFFFF};

   // clear history RAM data.  The PG_HST_RAM_ALL register will write
   // to the full width of history RAM at a given address.
   for (int i=0; i<HISTORY_RAM_DEPTH; i++) {
      m_histCycCnt[i] = 0;
   }
   pRT->w_rt_hist_clear(section);

#if 0 & defined(DEBUG_MODE)
   sout << " setup_history_ram " << endl;
   LogMessage(sout, keDCLOG_ALL);
#endif

   // Disable all triggers, and arm on refresh counter (the least
   // likely to occur).
   pRT->w_rt_hist_set_arm_en( section, RT_HIST_ARM_REF, RT_HIST_ARM_REF);
   pRT->w_rt_hist_set_arm_val(section, RT_HIST_ARM_REF, arm_val);
   pRT->w_rt_hist_set_trig_en(section, RT_HIST_TRIG_ALL, 0);

   // Capture first 64 (actually, 63) cycles.
   pRT->w_K2write(section, R_PG_ARM_MOD,  1);
   pRT->w_K2write(section, R_PG_TRIG_MOD, 1);

   // Disable static stop on fail
   pRT->w_rt_pg_set_stop_on_fail(section, FALSE);

   // Log fails only.
   pRT->w_K2write(section, R_PG_HST_MOD_SOF, 1);

   // Log according to ignore URAM STV bit.
   pRT->w_K2write(section, R_PG_HST_MOD_STV, 1);

   // Store up to 63 records in history RAM (the max?).
   pRT->w_rt_hist_set_cyc_ctr(OMNI, 63);

   // set starting location for capture.
   pRT->w_K2write(section, R_PG_HST_ADD, 0);

   // Use glitch registers to store expect data, for all 4 edges.
   for (int i=0+(brdOffset*96); i<(n_board_chnl+(brdOffset*96)); i++)  {
      // The given section (omni) only contains 48 registers, but
      // if VP RAM is initialized properly, the other 48 iterations
      // of this loop will be ignored (i.e. write to NULL channels).
      pRT->w_rt_vp_set_vp(i);
      pRT->w_K2write(section, R_TG_HST_MOD, 0xF);
      pRT->w_rt_vp_set_vp(RT_VP_NULL);
   }
}



// Program Omni timeset ram (TG_TS_RAM) -- this version uses RTlib functions
//##ModelId=4194F3F900D5
void CSCMCDramDiag2::setup_tset(csc::UINT32 pageData, csc_rt::UINT *vplist)
{
//
   const int numChannels = vplist[0];
   csc_rt::UINT  *t1 = new csc_rt::UINT[numChannels];
   csc_rt::UINT  *t2 = new csc_rt::UINT[numChannels];
   csc_rt::UINT  *t3 = new csc_rt::UINT[numChannels];
   csc_rt::UINT  *t4 = new csc_rt::UINT[numChannels];
   int  i;
   unsigned int section = pDPIN96->convertPageToSection(pageData);


#if 0 & defined(DEBUG_MODE)
   sout << " setup_tset_rt " << endl;
   LogMessage(sout, keDCLOG_ALL);
#endif

   // Initialize the Cal RAM to all the same value (20 nsec).
   // This may screw things up when we actually start using
   // calibrated values.
   {
      pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
      for (int i=0; i<512; i++)  {
         pRT->w_K2writeOffset(section, R_TG_CAL_RAM, i, 0x400);
      }
      pRT->w_rt_vp_set_vp(RT_VP_NULL);
   }

   // We want the same timing on all channels.
   // Timing is expressed in Kalos units of 1 picosec.

   // Tip from Emil:  Until we have working AC cal,
   // use edge times that are multiples of 2.5 nsec.

   // Tip from Ted:  do not place two edges at the same time,
   // even if one of them is disabled.  Also, don't place
   // edges at 0.0 (BOC), for reasons too complicated to
   // explain here.
   for (i=0; i<numChannels; i++)  {
      t1[i] = 0;

      t2[i] =     0;    // DH/DL at 0 nsec
      t3[i] =  7500;    // DL at 7.5nsec
      t4[i] =  5000;    // strobe at 5.0 nsec
   }

   for (i=0; i<NUM_EDGE_SET; i++)  {
      pRT->w_rt_tg_set_t1(vplist, i, t1);
      pRT->w_rt_tg_set_t2(vplist, i, t2);  // Drive hi/lo edge
      pRT->w_rt_tg_set_t3(vplist, i, t3);
      pRT->w_rt_tg_set_t4(vplist, i, t4);  // compare edge
   }

   delete [] t1;
   delete [] t2;
   delete [] t3;
   delete [] t4;
}


// Program Omni format ram (TG_FS_RAM) -- this version uses RTlib functions
//##ModelId=4194F3F900F1
void CSCMCDramDiag2::setup_fset(csc::UINT32 pageData, csc_rt::UINT *vplist)
{
   int i;

   const int numChannels = vplist[0];
   RtTgFmt  *f1 = new RtTgFmt[numChannels];
   RtTgFmt  *f2 = new RtTgFmt[numChannels];
   RtTgFmt  *f3 = new RtTgFmt[numChannels];
   RtTgFmt  *f4 = new RtTgFmt[numChannels];

#if 0 & defined(DEBUG_MODE)
   sout << " setup_fset_rt " << endl;
   LogMessage(sout, keDCLOG_ALL);
#endif

   // Using examples from Table 2 of the DPIN96 timing SRS, program
   // edges 1 to DIS_EDGE.
   // Program edge 2 and 3 to G2L  (drv low unconditional, in RZ format)
   // Program edge 4 to ELVN_MLVO  (expect data = dataport N, mask bit =
   //     dataport O)

   for (i=0; i<numChannels; i++)  {
      f1[i] = (RtTgFmt) RT_FMT_DIS_EDGE;
      f2[i] = RT_FMT_DL;
      f3[i] = RT_FMT_DL;
      f4[i] = RT_FMT_ELVN_MLO;

#if 0
     // BJW, 2004-08-24:  disable IGNF in format logic RAM for the ELVN_MLO
     // format.  Change TG_FMT_IGNF (bits 16-20) from 1 to 0 (hi to low).
      pRT->w_rt_vp_set_vp(i);
     pRT->w_K2writeOffset(pageData, R_TG_FMT_LOG_RAM1,
        (csc_rt::UINT) (RT_FMT_ELVN_MLO & 0x3F), 0x01200040);
        // (csc_rt::UINT) RT_FMT_ELVN_MLO, 0x01210040);  // original value
      pRT->w_rt_vp_set_vp(RT_VP_NULL);
#endif
   }

   // FSET 0
   for (int i=0; i<1; i++)  {
      pRT->w_rt_tg_set_f1(vplist, i, f1);
      pRT->w_rt_tg_set_f2(vplist, i, f2);
      pRT->w_rt_tg_set_f3(vplist, i, f3);
      pRT->w_rt_tg_set_f4(vplist, i, f4);
   }

   // FSET 1
   for (i=0; i<numChannels; i++)  {
      // For this format set, change edge 2 to DH.  In effect,
      // it's drive high unconditional, in RZ format.
      f2[i] = RT_FMT_DH;
      f3[i] = RT_FMT_DL;
   }
   for (int i=1; i<NUM_EDGE_SET; i++)  {
      pRT->w_rt_tg_set_f1(vplist, i, f1);
      pRT->w_rt_tg_set_f2(vplist, i, f2);
      pRT->w_rt_tg_set_f3(vplist, i, f3);
      pRT->w_rt_tg_set_f4(vplist, i, f4);
   }

   //pDPIN96->enableComparator(channels);

   delete [] f1;
   delete [] f2;
   delete [] f3;
   delete [] f4;
}


// Two flavors of period accessors:  one for raw integer bit
// values, and another for user-friendly floating point
// In order to overload getPeriod, I had to make the function
// arguments unique; hence the return value that is returned
// as a reference (double& per).
void CSCMCDramDiag2::setPeriod(unsigned int p)
{
   m_period = p;
}


unsigned int CSCMCDramDiag2::getPeriod(unsigned int& per)
{
   per = m_period;
   return per;
}

double CSCMCDramDiag2::getPeriod(double& per)
{
   per = (double) (m_period * (double) RtActivePeriod::Instance()->getActivePeriodLSB());
   return( per );
}

//##ModelId=4194F3F900FB
void CSCMCDramDiag2::setup_period_ram(csc::UINT32 pageData)
{
   unsigned int section = pDPIN96->convertPageToSection(pageData);
   unsigned int nPeriod;
   unsigned int nPeriodVerify;

#if 0 & defined(DEBUG_MODE)
   sout << " setup_period_ram " << endl;
   LogMessage(sout, keDCLOG_ALL);
#endif

   // First clear all period RAM data.
   //for (int i=0; i<PERIOD_RAM_DEPTH; i++)
   for (int i=0; i<5; i++) {
      pRT->w_K2writeOffset(section, R_TG_PER_RAM, i, 0);
      check_bi_fifo_busy(10);
   }

   // Now set periods 0 and 1 to the specified value.
   // Present fail (PF) capture mode requires a period > 380 nsec for one
   // omni, or 680 nsec for two omni operation.
   getPeriod(cd_period);  // floating point period value
   getPeriod(nPeriod);   // same period value, but integer hardware format
   /*sout << " period value = " << cd_period << " seconds, or "
        << (cd_period / 1.0E-09) << " nsec." << endl;
   LogMessage(sout, keDCLOG_ALL);*/
   pRT->w_K2writeOffset(section, R_TG_PER_RAM, 0, nPeriod);
   pRT->w_K2writeOffset(section, R_TG_PER_RAM, 1, nPeriod);
   nPeriodVerify = pRT->w_K2readOffset(section, R_TG_PER_RAM, 0);
   if (nPeriodVerify != nPeriod)  {
      sout << "Period readback != programmed value!!!  "
           << (nPeriodVerify * RtActivePeriod::Instance()->getActivePeriodLSB()) << endl;
      LogMessage(sout, keDCLOG_FAIL);
   }

   // Auto-decrement for the next run (i.e. for next pattern burst).
   // We decrement (rather than increment), so our diagnostics can
   // start with the easier (slower) periods first, and then gradually
   // run faster.
   nPeriod -= m_period_decr;
   setPeriod(nPeriod);

}


// Set up the minimum necessities in URAM for purposes
// of running the MC to OMNI transfer test:
//     - DRAM or SRAM start address
//     - LVM Cycle Count


// Load the URAM program for diags -- using RT lib functions.
//##ModelId=4194F3F900FD
void CSCMCDramDiag2::setup_uram(csc::UINT32 pageData, int startAddr,
      csc::UINT32 cycCount, csc::UINT32 stopAddr )
{
   char buf[1024];
   const int loadAddr = 0;               // URAM data load address

#if 0 & defined(DEBUG_MODE)
   sout << " setup_uram_rt " << endl;
   LogMessage(sout, keDCLOG_ALL);
#endif

   pRT->w_rt_asm_init(TRUE);

   sprintf(buf, "0:   lrp=1 ld@boc rpt no_cyc fca_rst fcb_rst");
   pRT->w_rt_asm_uram(buf);

#if defined(DPIN96_REV_C)
   // Starting with MCFPGA rev "C" firmware, bit D31 of PG_URAM9 tells
   // the MCFPGA to jump to the specified vec mem address.
   // D31 == 0 means continue (increment)
   // D31 == 1 means branch to the address specified in D0:23.
   startAddr |= 0x80000000;
#endif

   sprintf(buf, "1:   next if [lv]  lvmstart=%u lvmcount=%u ", (unsigned int) startAddr, cycCount);  // 32_to_64_porting 
   strcat(buf,  "eset=0  stv lcnt lvm fca_en fcb_en  ");
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, "2:   lrp=1 rpt no_cyc stop " );
   pRT->w_rt_asm_uram(buf);

   unsigned int section = pDPIN96->convertPageToSection(pageData);
   int status = pRT->w_rt_asm_load(section, loadAddr);
   if (status == ERROR)  {
      sout << endl << "Error:  URAM assemble/load error," << __FILE__ << ", "
      << __LINE__ << endl << endl;
      LogMessage(sout, keDCLOG_ALL);
   }

   // Set pattern starting location
   pRT->w_K2write(section, R_PG_URAM_ADD, loadAddr);

}

void CSCMCDramDiag2::setup_capture_ram(unsigned int mcSection)
{
   // 1 == capture all in Deep Capture Dram.
   // 2 == capture tagged vectors only (FC_start, FC_end).
   pRT->w_K2write(mcSection, R_MC_FC_MOD, 2);

   // Set Capture RAM start addr.  Start capture at zero, even
   // if vector memory has non-zero start addr.
   pRT->w_K2write(mcSection, R_MC_DM_ADD_START_FC , 0);

   // flush address to DRAM
   // Not necessary, according to bit charts, and Dennis Meyer, 2005-07-25.
   //pRT->w_K2write(mcSection, R_MC_DM_ADD_START_LD , 1);

#if 0 & defined(DEBUG_MODE)
   unsigned int FCaddr = pRT->w_K2read(mcSection, R_MC_DM_ADDR_FC);
   sout << "Pre-run R_MC_DM_ADDR_FC value = " << hex << FCaddr << endl;
   FCaddr = pRT->w_K2read(mcSection, R_MC_FC_CYC);
   sout << "Pre-run R_MC_FC_CYC value = " << hex << FCaddr << endl;
#endif

}






// Pattern3 is a vector containing a force fail condition that can be
// loaded at selected locations in DRAM.
#if defined(DPIN96_REV_B)
static const csc::UINT32 test_pattern3[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   0x10000001, 0x000000FE, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
const int NUM_VECTORS_PATTERN3 =
   (sizeof(test_pattern3)/(sizeof(csc::UINT32)*6));
#endif
#if defined(DPIN96_REV_C)
static const csc::UINT32 test_pattern3[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   // D68 (Cycle Type Data) = 1 on all vectors (enable DUT data capture)
   0xDEAD0001, 0x00000000, 0x00000011, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
const int NUM_VECTORS_PATTERN3 =
   (sizeof(test_pattern3)/(sizeof(csc::UINT32)*7));
#endif


// Pattern4 is a vector containing a 'repeat 3'  that can be
// loaded at selected locations in DRAM.
#if defined(DPIN96_REV_B)
static const csc::UINT32 repeat3[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo.
   0x10030001, 0x000000FC, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
const int NUM_VECTORS_REPEAT3 =
   (sizeof(repeat3)/(sizeof(csc::UINT32)*6));
#endif
#if defined(DPIN96_REV_C)
static const csc::UINT32 repeat3[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo.
   0x007F0001, 0x00000003, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
const int NUM_VECTORS_REPEAT3 =
   (sizeof(repeat3)/(sizeof(csc::UINT32)*6));
#endif


// Pattern4 is a vector containing a 'repeat 3'  that can be
// loaded at selected locations in DRAM.
#if defined(DPIN96_REV_B)
static const csc::UINT32 repeatVector[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo.
   0x10030001, 0x000000FC, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
const int NUM_VECTORS_REPEAT_VECTOR =
   (sizeof(repeatVector)/(sizeof(csc::UINT32)*6));
#endif
#if defined(DPIN96_REV_C)
static const csc::UINT32 repeatVector[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo.
   0x007F0001, 0x00000003, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
const int NUM_VECTORS_REPEAT_VECTOR =
   (sizeof(repeatVector)/(sizeof(csc::UINT32)*6));
#endif



void CSCMCDramDiag2::load_test_pattern_fail_cap_mem(csc::UINT32 pageData,
      csc::UINT32 start_addr,
      csc::UINT32 vecDepth, csc::UINT32& expectFailCount,
      csc::UINT32& expectLFSR, csc::UINT32& cycleCount, bool load_dram )
{
   unsigned int  pattern ;
   unsigned int i;
   const unsigned int wordsPerVector = NUM_WORDS_PER_VECT;
   int failCycle = 0;

   // bitStream is used to calculate the LFSR expect value.
   int numCycles = vecDepth;

   // Allocate the bit stream for calculating LFSR signature,
   // and tag all vectors as pass initially.
   const unsigned int bitStreamSize = numCycles + 1;
   csc_rt::RT_BIT *bitStream = new csc_rt::RT_BIT[bitStreamSize];
   // memset operates on bytes, so multiply by sizeof RT_BIT.
   memset(bitStream, 0, bitStreamSize * sizeof(csc_rt::RT_BIT));


#if 0 & defined(DEBUG_MODE)
   sout << " Loading " << dec << vecDepth << " vectors to DRAM at addr "
        << hex << start_addr << endl;
   LogMessage(sout, keDCLOG_ALL);
#endif

   mc_init(pageData);

// Try this:
// void CSCDPIN96VecBlkTrnsp_RevC::loadVector_3Bit(UINT32 startAddr, char *& arrVecData, UINT32 uiWidth,

   pDPIN96->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x4);
   CSCUtilImpl::DMD_wait(1.0e-06);
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_MCRO, MC_DRAM_MACRO_SOURCE_DATA);
   // Set DRAM start address
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_MAIN, start_addr);
   // flush address to DRAM
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_LD, 1);

   // Load 1 extra vector at the end, to hopefully fix an
   // "X" data problem observed in the DSIM signal scan.
   const int extra=1;

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by vecDepth)
   // to the zero (background) pattern.
   // Skip the actual loading of DRAM (which can be slow) if the
   // caller did not request it.
   if (load_dram == true)  {
      for (i=0; i<(vecDepth+extra)*wordsPerVector; i++)  {
         if ((i%7) == 0)  {
            // Do bitwise OR of the STIL data in to each vector at D16-D31.
            // In this diag, STIL data = the vector address, modulo 65536.
            pattern = (test_pattern2[ 0 ] & 0x0000FFFF) |
                  (((i/7) & 0xFFFF) << 16);
         }
         else  {
            pattern = test_pattern2[ i%(wordsPerVector) ];
         }
         pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_WR_DAT, pattern);
      }
   }
#if 0 & defined(DEBUG_MODE)
   sout << "Loading " << dec << extra
        << " extra vector(s) at end of pattern." << endl;
   LogMessage(sout, keDCLOG_ALL);
#endif

   expectFailCount = 0;
   cycleCount = vecDepth+extra;

   int count = vecDepth;
   // Now, force a fail at selected locations, namely,
   // at every (2**n) + 1 vector.
   sout << showbase << hex ;
   for (i=1; i<24; i++)  {
      int foffset = ((1<<i) + 1);    // offset of fail vector from pat start
      int faddr   = foffset + start_addr;   // absolute addr of fail vector
      if (foffset > count)  {
         break;
      }
      bitStream[foffset] = 1;
      m_histCycCnt[failCycle] = foffset;
      m_capMemSTILtag[failCycle] = foffset;
      failCycle++;
      expectFailCount++;

      check_dram_busy(pageData, 10);

#if 0 & defined(DEBUG_MODE)
      sout << "Loading fail vector at address " << faddr << endl;
      LogMessage(sout, keDCLOG_ALL);
#endif

      // Set DRAM start address & flush to DRAM
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x4);
      CSCUtilImpl::DMD_wait(1.0e-06);
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_MAIN, faddr);
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_LD, 1);

      for (unsigned int j=0; j<(wordsPerVector); j++)  {
         if ((j%7) == 0)  {
            // Do bitwise OR of the STIL data in to each vector at D16-D31.
            pattern = (test_pattern3[ 0 ] & 0x0000FFFF) |
                  (((j/7) & 0xFFFF) << 16);
         }
         else  {
            pattern = test_pattern3[j];
         }
         pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_WR_DAT, pattern);
      }
   }
   // And, another fail at 'num_vectors - 3' (at Gerald's request).
   // But, only do this if there are > 20 vectors.
   if (count > 20)  {
      check_dram_busy(pageData, 10);
      unsigned int faddr = (start_addr + count) - 3;
      /*sout << "Loading fail vector at address " << faddr << endl;
      LogMessage(sout, keDCLOG_ALL);*/
      bitStream[faddr - start_addr] = 1;
      m_histCycCnt[failCycle] = faddr - start_addr;
      m_capMemSTILtag[failCycle] = faddr - start_addr;
      failCycle++;
      expectFailCount++;
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x4);
      CSCUtilImpl::DMD_wait(1.0e-06);
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_MAIN, faddr);
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_LD, 1);
      for (unsigned int j=0; j<(wordsPerVector); j++)  {
         if ((j%7) == 0)  {
            // future:  insert the STIL tag.
            pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_WR_DAT, test_pattern3[j]);
         }
         else  {
            pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_WR_DAT, test_pattern3[j]);
         }
      }
      i++;
   }

   // Swap the last two cycle count expect data, since the fails were
   // planted "out of order."
   if (m_histCycCnt[failCycle-2] > m_histCycCnt[failCycle-1])  {
      int temp1 = m_histCycCnt[failCycle-1];
      m_histCycCnt[failCycle-1] = m_histCycCnt[failCycle-2];
      m_histCycCnt[failCycle-2] = temp1;
   }
   if (m_capMemSTILtag[failCycle-2] > m_capMemSTILtag[failCycle-1])  {
      int temp1 = m_capMemSTILtag[failCycle-1];
      m_capMemSTILtag[failCycle-1] = m_capMemSTILtag[failCycle-2];
      m_capMemSTILtag[failCycle-2] = temp1;
   }

   // Tag the first vector as "Fail Capture Start," and the last
   // vector as "Fail Capture End".
   // Set DRAM start address & flush to DRAM
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x4);
   CSCUtilImpl::DMD_wait(1.0e-06);

   if (load_dram == true)  {
      unsigned int addr = start_addr;
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_MAIN, addr);
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_LD, 1);
      for (i=0; i<wordsPerVector; i++) {
         if ((i%7) == 2)  {
            // FC start=D69, FC end=D70.
            const unsigned int FC_start = 0x0020;
            pattern = (test_pattern2[ 2 ] & 0xFFFFFFDF) | FC_start;
         }
         else  {
            pattern = test_pattern2[ i%(wordsPerVector) ];
         }
         pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_WR_DAT, pattern);
      }

      addr = vecDepth;
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_MAIN, addr);
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_LD, 1);
      for (i=0; i<wordsPerVector; i++) {
         if ((i%7) == 2)  {
            // FC start=D69, FC end=D70.
            const unsigned int FC_end = 0x0040;
            pattern = (test_pattern2[ 2 ] & 0xFFFFFFBF) | FC_end;
         }
         else  {
            pattern = test_pattern2[ i%(wordsPerVector) ];
         }
         pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_WR_DAT, pattern);
      }
   }


   expectLFSR = pRT->w_rt_LFSR_calc((csc_rt::UINT) cycleCount, bitStream);

#if 0
   sout << "BitStream contents = " << endl;
   for (i=0; i<cycleCount; i++)  {
      sout << i << "   " << (char) (bitStream[i] + 0x30) << endl;
   }
   LogMessage(sout, keDCLOG_ALL);
#endif

   /*sout << dec ;
   sout << "Planted " <<  expectFailCount << " failing vectors.";
   sout << endl;
   sout << "Expect LFSR value =  " << hex << expectLFSR << dec << endl;
   LogMessage(sout, keDCLOG_ALL);*/

   delete [] bitStream;
}



// This function is used to manually prime the SRAM.
// This is necessary to make sure vector data is present in SRAM 0
// when a pattern burst starts.
//##ModelId=4194F3F9023C
void CSCMCDramDiag2::transfer_dram_to_sram(csc::UINT32 pageData,
      csc::UINT32 addr, csc::UINT32 count )
{
#if defined(DPIN96_REV_B)
   const int MC_DMA_DRAM_TO_SRAM   = 0x0;
   // For 3-bit vector width mode, repeat count must be a multiple
   // of 6.  For 4-bit mode, it must be a multiple of 8.


   // 5/25/04:  must wait for 'not busy' status before starting DMA transfer.
   check_dram_busy(pageData, 10);

   /*sout << "Programming register " << hex << A_MC_RELOAD_COUNT << dec <<
           " to " << m_reload_count << endl;
   LogMessage(sout, keDCLOG_ALL);*/
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_RELOAD_COUNT, m_reload_count);
   csc::UINT32 checkData;
   pDPIN96->readPageDPIN96Reg(pageData, A_MC_RELOAD_COUNT, checkData);
   if (checkData != m_reload_count)  {
      sout << "Reload Count readback failed:  " << checkData << endl;
      LogMessage(sout, keDCLOG_ALL);
   }


   // Set DRAM start address
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_MIN, addr);
   // flush address to DRAM
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_MIN_LD, 1);
   // Specify DMA length (size) -- number of vectors, not # words
   // pDPIN96->writePageDPIN96Reg(pageData, A_MC_DMA_LNTH, max(count, 128));
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DMA_LNTH, 2048);
   // Specify DMA direction  (dram to sram)
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DMA_DIR, MC_DMA_DRAM_TO_SRAM);
   // start
   int block_addr = (addr >> 11) & 0xFFF;
   /*sout << "Priming from block addr " << hex << block_addr << dec << endl;
   LogMessage(sout, keDCLOG_ALL);*/
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_PRIM_SM, block_addr);

   // check status again
   wait_for_dram_busy(pageData, 100);
   check_dram_busy(pageData, 10);

   // Priming is always done on 2K block addr boundaries.
   // In case the pattern start addr in DRAM is not on a 2K block
   // boundary, we'll set the SRAM starting address to the appropriate
   // offset from the start of block -- the lower 11 bits of addr.
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_SM_ADD_MIN, addr & 0x7FF);
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_SM_ADD_MIN_LD, 1);
#endif
#if defined(DPIN96_REV_C)

   // 5/25/04:  must wait for 'not busy' status before starting DMA transfer.
   check_dram_busy(pageData, 10);

   pDPIN96->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x4);
   CSCUtilImpl::DMD_wait(1.0e-06);
   // Set DRAM start address
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_MAIN, addr);
   // flush address to DRAM
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_LD, 1);
   // start
   /*sout << "Priming from dram addr " << hex << addr << dec << endl;
   LogMessage(sout, keDCLOG_ALL);*/
   // Write bit D0 to prime the cache / start the pipe.
   // But first, make sure the pipe has been shut down (bit D2).
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x4);
   CSCUtilImpl::DMD_wait(1.0e-06);
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x1);
   CSCUtilImpl::DMD_wait(4.0e-06);

   // check status again
   //wait_for_dram_busy(pageData, 100);
   check_dram_busy(pageData, 10);
#endif
}

//##ModelId=4194F3F90247
int CSCMCDramDiag2::dumpHistoryRAM(csc::UINT32 omniPage, int brdOffset)
{
    unsigned int testID = 0;
    return dumpHistoryRAM(omniPage, brdOffset, testID);
}
int CSCMCDramDiag2::dumpHistoryRAM(csc::UINT32 omniPage, int brdOffset, unsigned int &testID)
{
   csc::UINT32  channelIndex;
   //csc::UINT32  lastChannel;
   bool         pass;
   bool         datalog;
   string       pf_string;
#if defined(DEBUG)
   CSCTesterMode  *tmode = CSCTesterMode::getInstance();
#endif
   csc::UINT32  numFail = 0;

   if ((n_board_chnl <= 48)  && (omniPage == dpin96::Page_Omni_1))  {
      return(0);
   }

   channelIndex = brdOffset * 96;
   switch (omniPage)  {
   case dpin96::Page_Omni_0:
      channelIndex += 0;
      /*if (n_board_chnl < 48)  {
         // special case needed for DSIM
         lastChannel = channelIndex + n_board_chnl;
      }
      else  {
         lastChannel = channelIndex + 48;
      }*/
      break;
   case dpin96::Page_Omni_1:
      channelIndex += 48;
      /*if (n_board_chnl < 96)  {
         // special case needed for DSIM
         lastChannel = channelIndex + n_board_chnl;
      }
      else  {
         lastChannel = channelIndex + 48;
      }*/
      break;
   default:
      cerr << "Unknown omni/page selected in dumpHistoryRAM." << endl;
      break;
   }

   stringstream so;
   so << "History RAM central data - Omni " << omniPage << " ";

   unsigned int section = pDPIN96->convertPageToSection(omniPage);

   /*sout << showbase << dec;

   sout << setw(4) << " " << setw(14) << " HST_DAT4";
   sout << setw(14) <<  " HST_CYC_CNTR" << setw(14) << " Expect";
   sout << setw(14) << " HST_LVM_ADD" << setw(14) << " HST_LVM_CYC" << endl;
   LogMessage(sout, keDCLOG_ALL);*/
   unsigned int end_addr = pRT->w_K2read(section, R_PG_HST_ADD);
   for (unsigned int i=0; i<end_addr; i++)  {
      int dat4   = pRT->w_K2readOffset(section, R_PG_HST_DAT4, i);
      int cycCnt = pRT->w_K2readOffset(section, R_PG_HST_CYC_CNTR, i);
      int lvmaddr   = pRT->w_K2readOffset(section, R_PG_HST_LVM_ADD, i);
      int lvmcyc    = pRT->w_K2readOffset(section, R_PG_HST_LVM_CYC, i);
      char buff[256] = "";
      sprintf(buff," DAT4: 0x%x LVM_ADD: 0x%x, LVM_CYC: 0x%x", dat4, lvmaddr, lvmcyc);

	  bool pass = m_dlog->DLog(
		  testID,
		  so.str().c_str(),
		  cycCnt,
		  m_histCycCnt[i],
		  m_histCycCnt[i],
		  U_HEX32,
		  buff,
		  DiagSupportLib::GetSlotNumber(),
		  TR_NO_INT);

      if(!pass){
          numFail++;
      }

	  testID += 10;

      /*if (m_histCycCnt[i] == cycCnt)  {
         pass = true;
         pf_string = " PASS ";
      }
      else {
         pass = false;
         pf_string = "*FAIL*";
         numFail++;
      }

      datalog = false;
      switch (m_datalog_level) {
      case CSC::Diag::keDatalogAll:
         datalog = true;
         break;
      case CSC::Diag::keDatalogPass:
         if (pass == true)  {
            datalog = true;
         }
         break;
      case CSC::Diag::keDatalogFail:
         if (pass == false)  {
            datalog = true;
         }
         break;
      case CSC::Diag::keDatalogNone:
         break;
      }

      sout << dec << setw(4) << i << hex ;
      sout << setw(14) << dat4 ;
      sout << setw(14) << cycCnt ;
      sout << setw(14) << m_histCycCnt[i] ;
      sout << setw(14) << lvmaddr ;
      sout << setw(14) << lvmcyc  ;
      sout << setw(8)  << pf_string;
      sout << endl;
      LogMessage(sout, (pass==true ? keDCLOG_PASS : keDCLOG_FAIL));*/

   }
   int overflow    = pRT->w_K2read(section, R_PG_HST_OVER);
   if (overflow != 0)  {
      sout << "PG_HST_OVER indicates history RAM overflow occurred." << endl;
      LogMessage(sout, keDCLOG_ALL);
   }

#if 0 & defined(DEBUG)
   sout << "History RAM channel data" << endl;
   LogMessage(sout, keDCLOG_ALL);

   sout << endl;
   for (int i=0; i<end_addr; i++)  {
      sout << "HRAM[" << dec << setw(2) << i << "]  " ;
      for (int ch=channelIndex; (ch<lastChannel) ; ch++)  {
         pRT->w_rt_vp_set_vp(ch);
         unsigned int hst_ram = pRT->w_K2readOffset(section, R_TG_HST_RAM, i);
         pRT->w_rt_vp_set_vp(RT_VP_NULL);
         sout << hex << setw(10) << hst_ram;
         if ((((ch+1)%6) == 0))  {
            sout << endl ;
            sout << "HRAM[" << dec << setw(2) << i << "]  " ;
         }
      }
      LogMessage(sout, keDCLOG_ALL);
      // Utility Channels

      if (tmode->getTesterMode() != csc::keSimulation)  {
         int utilChan = pDPIN96->getVPM()->getBoardUtil();
         for (int ch=utilChan; (ch<utilChan+2) ; ch++)  {
            pRT->w_rt_vp_set_vp(ch);
            unsigned int hst_ram = pRT->w_K2readOffset(section, R_TG_HST_RAM, i);
            pRT->w_rt_vp_set_vp(RT_VP_NULL);
            sout << hex << setw(10) << hst_ram;
            if ((((ch+1)%6) == 0))  {
               sout << endl ;
               sout << "HRAM[" << dec << setw(2) << i << "]  " ;
            }
         }
         LogMessage(sout, keDCLOG_ALL);
      }
      sout << endl;
      LogMessage(sout, keDCLOG_ALL);
   }
#endif // (DEBUG)

   return(numFail);
}


int CSCMCDramDiag2::displayFailSignature(csc::UINT32 page, int brdOffset,
      int expectCycCount, unsigned int expectFailCount, unsigned int expectLFSR, unsigned int &testID)
{
   csc::UINT32  sig;
   csc::UINT32  *failCountA, *failCountB;
   csc::UINT32  channelIndex;
   csc::UINT32  lastChannel(0);
   csc::UINT32  numFail = 0;

   if ((n_board_chnl <= 48)  && (page == dpin96::Page_Omni_1))  {
      return(0);
   }

   channelIndex = brdOffset * 96;
   switch (page)  {
   case dpin96::Page_Omni_0:
      channelIndex += 0;
      if (n_board_chnl < 48)  {
         // special case needed for DSIM
         lastChannel = channelIndex + n_board_chnl;
      }
      else  {
         lastChannel = channelIndex + 48;
      }
      break;
   case dpin96::Page_Omni_1:
      channelIndex += 48;
      if (n_board_chnl < 96)  {
         // special case needed for DSIM
         lastChannel = channelIndex + n_board_chnl;
      }
      else  {
         lastChannel = channelIndex + 48;
      }
      break;
   default:
      cerr << "Unknown omni/page selected in displayFailSignature." << endl;
      break;
   }

   stringstream so;
   so << "Fail Signature & post-run data - Omni " << page << " ";
   LogMessage(sout, keDCLOG_ALL);

   unsigned int section = pDPIN96->convertPageToSection(page);

   csc_rt::UINT numChannels = cd_vplist.get()[0];
   failCountA = new csc_rt::UINT[numChannels];
   failCountB = new csc_rt::UINT[numChannels];

   sout << showbase << dec;
   int cycCnt = pRT->w_K2read(section, R_PG_CYC_CNTR);
   bool pass = true;
   pass = m_dlog->DLog(
	   testID,
	   so.str().c_str(),
	   cycCnt,
	   expectCycCount,
	   expectCycCount,
	   U_INT,
	   " PG_CYC_CNTR",
	   DiagSupportLib::GetSlotNumber(),
	   TR_NO_INT);

   if (!pass){
       numFail++;
   }
   testID += 10;

   int sof = pRT->w_K2read(section, R_PG_HST_MOD_SOF);
   pass = m_dlog->DLog(
	   testID,
	   so.str().c_str(),
	   sof,
	   1,
	   1,
	   U_INT,
	   " PG_HST_MOD_SOF",
	   DiagSupportLib::GetSlotNumber(),
	   TR_NO_INT);

   if (!pass){
       numFail++;
   }
   testID += 10;

   int stv = pRT->w_K2read(section, R_PG_HST_MOD_STV);
   pass = m_dlog->DLog(
	   testID,
	   so.str().c_str(),
	   stv,
	   1,
	   1,
	   U_INT,
	   " PG_HST_MOD_STV",
	   DiagSupportLib::GetSlotNumber(),
	   TR_NO_INT);

   if (!pass){
       numFail++;
   }
   testID += 10;

#if defined(DPIN96_REV_C)
   int bufstat = pRT->w_K2read(section, R_MC_DM_BUF_STAT_VEC);
   bufstat &= 0x03;

   pass = m_dlog->DLog(
	   testID,
	   so.str().c_str(),
	   bufstat,
	   0,
	   0,
	   U_INT,
	   " R_MC_DM_BUF_STAT_VEC",
	   DiagSupportLib::GetSlotNumber(),
	   TR_NO_INT);

   if (!pass){
       numFail++;
   }
   testID += 10;
#endif

#if defined(MC_SCAN_FEATURE)
   bufstat = pRT->w_K2read(section, R_MC_DM_BUF_STAT_VEC_SUB);
   bufstat &= 0x03;
   pass = m_dlog->DLog(
	   testID,
	   so.str().c_str(),
	   bufstat,
	   0,
	   0,
	   U_INT,
	   " R_MC_DM_BUF_STAT_VEC_SUB",
	   DiagSupportLib::GetSlotNumber(),
	   TR_NO_INT);

   if (!pass){
       numFail++;
   }
   testID += 10;

   bufstat = pRT->w_K2read(section, R_MC_DM_BUF_STAT_SCAN);
   bufstat &= 0x03;

   pass = m_dlog->DLog(
	   testID,
	   so.str().c_str(),
	   bufstat,
	   0,
	   0,
	   U_INT,
	   " R_MC_DM_BUF_STAT_SCAN",
	   DiagSupportLib::GetSlotNumber(),
	   TR_NO_INT);

   if (!pass){
       numFail++;
   }
   testID += 10;

#endif

   pRT->w_rt_tg_get_fcnt(RT_TG_CNT_B, cd_vplist.get(), failCountA, failCountB);

   //int previous_sig = -1;
   //char  buff[256];
   for (unsigned int chan=channelIndex; chan<lastChannel ; chan++)  {
      pRT->w_rt_vp_set_vp(chan);
      // sout << getSlotSlice() << " Ch " << setw(2) << chan << "  " ;
      sig       = pRT->w_K2read(section, R_TG_FP_LF_SHFT);
      unsigned int rawfailCount = pRT->w_K2read(section, R_TG_FP_FC_B);
      // Omni fail counters are effectively only 16 bits wide.
      // The 17th bit is an overflow flag??
      rawfailCount = rawfailCount & 0xFFFF;
      // sout << "  Fcnt B: " << setw(3) << rawfailCount ;
      // sout << "  LFSR " << hex << showbase << sig << dec << "  ";
      //sprintf(buff, "%s Ch %2d   Fcnt B: %3d  LFSR 0x%04lx",
         //getSlotSlice(), chan,  rawfailCount, sig);

#if 0
      {stringstream so;
          int hstMod = pRT->w_K2read(section, R_TG_D_HST_MOD );
          so << "TG_D_HST_MOD exp 1, = " << hstMod << endl;
          if (hstMod != 1) {
             LogMessage(so, keDCLOG_FAIL);
          }
          else {
             LogMessage(so, keDCLOG_PASS);
          }
      }
#endif
      pRT->w_rt_vp_set_vp(RT_VP_NULL);

      pass = m_dlog->DLog(
		  testID,
		  so.str().c_str(),
		  rawfailCount,
		  expectFailCount,
		  expectFailCount,
		  U_INT,
		  " Fail Count",
		  DiagSupportLib::GetSlotNumber(),
		  chan);

	  pass &= m_dlog->DLog(
		  testID + 5,
		  so.str().c_str(),
		  sig,
		  expectLFSR,
		  expectLFSR,
		  U_HEX32,
		  " LFSR",
		  DiagSupportLib::GetSlotNumber(),
		  chan);

	  if(!pass){
		  numFail++;
	  }

	  testID += 10;

      //sout << endl;


      //previous_sig = sig;
   }

   delete [] failCountA;
   delete [] failCountB;

   return(numFail);
}


csc::UINT32
CSCMCDramDiag2::dumpFailCaptureMem(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 numRecords, unsigned int &testID)
{
   csc::UINT32  readData0, readData1, readData2;
   csc::UINT32  numFail = 0;
   char         buf[256];
   const int    dram_macro = MC_DRAM_MACRO_CAPTURE_DATA;
   teDcLogLevel pf = keDCLOG_PASS;
   string       pf_string;
   unsigned int STILtag, expectSTILtag;
   //unsigned int typePassFail;
   //unsigned int typeDUTdata ;
   unsigned int cycleCount, expectCycleCount;

   // Print Column Headings
   /*sprintf(buf, "%s    %10s  %10s  %10s %10s %10s  %s\n",
      "MMSSss", "   Address", "  Act STIL", "  Exp STIL",
      "Act CycCnt", "Exp CycCnt", "Result" );
   LogMessage(buf, pf, 0);*/

   // Specify DRAM macro
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_MCRO, dram_macro);
   // Specify data compression mode
   // Set DRAM start address
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x4);
   CSCUtilImpl::DMD_wait(1.0e-06);
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_MAIN, addr);
   // flush address to DRAM
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_LD, 1);

   // Read data from DRAM.
   for (unsigned int i=0; i <= numRecords; i++)  {
      // # of words read must be an integer multiple of 3 (rev C).
      pDPIN96->readPageDPIN96Reg(pageData, A_MC_DM_RD_DAT, readData0);
      pDPIN96->readPageDPIN96Reg(pageData, A_MC_DM_RD_DAT, readData1);
      pDPIN96->readPageDPIN96Reg(pageData, A_MC_DM_RD_DAT, readData2);
      // Per-Channel data is in D00-D47
      STILtag      = (readData1 & 0xFFFF0000) >> 16;  // D48-D63
      //typePassFail = (readData2 & 0x00000001) >> 0;   // D64
      //typeDUTdata  = (readData2 & 0x00000002) >> 1;   // D65
      cycleCount   = (readData2 & 0x3FFFFFFC) >> 2;   // D66-D93

      if (i == numRecords)  {
         // After the last expected capture record, make sure the next record
         // is all zero.  In other words, make sure extra data were NOT
         // captured.
         expectCycleCount = 0;
         expectSTILtag    = 0;
      }
      else  {
         expectCycleCount = m_histCycCnt[i];
         expectSTILtag    = m_capMemSTILtag[i];
      }

      // Use the expect data for history ram cyc cnt.  It should be
      // the same as Fail capture memory.
      bool pass = false;
      char buff[50] = "";
      sprintf(buff,"Address - 0x%x ", addr+i);  // 32_to_64_porting 


      pass = m_dlog->DLog(
		  testID,
		  buff,
		  cycleCount,
		  expectCycleCount,
		  expectCycleCount,
		  U_HEX32,
		  " CycCnt",
		  DiagSupportLib::GetSlotNumber(),
		  TR_NO_INT);

	  pass &= m_dlog->DLog(
		  testID + 5,
		  buff,
		  STILtag,
		  expectSTILtag,
		  expectSTILtag,
		  U_HEX32,
		  " STIL",
		  DiagSupportLib::GetSlotNumber(),
		  TR_NO_INT);

      if(!pass){
		  numFail++;
	  }

	  testID += 10;

      /*if ((expectCycleCount == cycleCount) &&
          (expectSTILtag    == STILtag))  {
         pf = keDCLOG_PASS;
         pf_string = " PASS ";
      }
      else {
         pf = keDCLOG_FAIL;
         pf_string = "*FAIL*";
         numFail++;
      }

      sprintf(buf, "%s :  0x%08lx  0x%08x  0x%08x 0x%08x 0x%08x  %s\n",
         getSlotSlice(), addr+i, STILtag, m_capMemSTILtag[i],
         cycleCount, m_histCycCnt[i], pf_string.c_str() );
      LogMessage(buf, pf, 0);*/

      if (numFail > m_max_fail)  {
         break;
      }

   }

   return(numFail);
}


//##ModelId=4194F3F9028B
void CSCMCDramDiag2::initDpin96Board(int brdOffset)
{
   // init the channel map (VPM)
   // Arg '0' indicates this is the first DPIN96 board in the testhead.
   // '1' would indicate the 2nd board, etc.
   // Initialize each board just once, not once per omni.

   static bool board_initialized[MAX_BOARDS] = {
      false, false, false, false, false, false, false, false,
      false, false, false, false, false, false, false, false,
      false, false, false, false, false, false, false, false,
      false, false, false, false, false, false, false, false,
      false, false, false, false, false, false, false, false
      };

   if (board_initialized[brdOffset] == false)  {
      /*sout << " begin DPIN96 init " << endl;
      sout << " init this brd as board offset " << brdOffset << endl;
      LogMessage(sout, keDCLOG_ALL);*/
      pDPIN96->init(brdOffset);
      pRT->w_rt_vp_init(brdOffset);
      pDPIN96->enableComparator(dpin96::SIG_SysAll);
      // The next line is not needed when Omni internal loopback is used.
      //pDPIN96->driverEnable(dpin96::SIG_SysAll);

      CSCTesterMode  *tmode = CSCTesterMode::getInstance();

      if (tmode->getTesterMode() == csc::keSimulation)  {
         // supplemental_init(dpin96::Page_Omni_0, brdOffset);
      }

      board_initialized[brdOffset] = true;
      /*sout << " end DPIN96 init " << endl;
      LogMessage(sout, keDCLOG_ALL);*/
   };

}

//##ModelId=4194F3F9028D
void CSCMCDramDiag2::setOmniLoopback(RtTgErrLoop mode)
{
   // Set loopback mode.
   const int numChannels = cd_vplist.get()[0];
   RtTgErrLoop  *mask = new RtTgErrLoop[numChannels];

   for (int i=0; i<numChannels; i++)  {
      mask[i] = (RtTgErrLoop) mode;
   }

   // Open the Omni internal loopback, allow data to/from the PE.
   //RtTgErrLoop mask = (RtTgErrLoop) RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI;
   // csc_rt::UINT my_vplist[2] = {1, RT_VP_SYS_CH};
   // pRT->w_rt_set_err_loop(my_vplist, &mask);
   CSCTesterMode  *tmode = CSCTesterMode::getInstance();

   //used to avoid RT ERRORS in simulation mode
   if (tmode->getTesterMode() != csc::keSimulation && tmode->getTesterMode() != csc::keOffline)  {
       pRT->w_rt_set_err_loop(cd_vplist.get(), mask);
   }

   delete [] mask;
}

// Test the functionality of fail capture DRAM.  Run a pattern
// with fails occuring at known locations, and compare fail capture
// memory for the correct data.
CSC::Diag::teDiagResult
CSCMCDramDiag2::mc_deep_capture_tagged_test(csc::UINT32 section, int brdOffset, bool load_dram)
{
   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   csc::UINT32 ICsection;
   //csc::UINT32 mcPage;
   csc::UINT32 mcSection(0);
   //csc::UINT32 ICpage;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;
   const int mcAllPage      = dpin96::Page_MemCtrl_All;
   csc::UINT32 expectFailCount;
   csc::UINT32 expectLFSR;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;

   //spe_dlg_hdr(HDR2, "MCFPGA Deep Capture Tagged Vectors test, Asic %d", section);

   static int pattern_start_address = m_start_address;
   csc::UINT32  num_vectors = m_num_vectors_functional;
   csc::UINT32  num_cycles_to_run = num_vectors - 1;

   if (m_address_increment != 0)  {
      // If we are changing the start address, then we must
      // load DRAM on every loop iteration (pattern burst).
      load_dram = true;
   }

   setSlice(section - MCFPGA0);
   switch (section)  {
   case MCFPGA0:
   case OMNI0:
      //omniPage    = dpin96::Page_Omni_0;
      //omniSection = OMNI0;
      //mcPage      = dpin96::Page_MemCtrl_0;
      mcSection   = section;
      //ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      mcSection   = section;
      //ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in mc_deep_capture_tagged_test." << endl;
      break;
   }

   initDpin96Board(brdOffset);

   // Do not include Pin Electronics in the signal loop.
   setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
   // Set SF fail loopback from IC to Omni.
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   // Then do my setups, although some of these may be redundant.
   setup_history_ram(omniAllPage, brdOffset);
   // Log fails only.
   pRT->w_K2write(section, R_PG_HST_MOD_SOF, 1);

   setup_period_ram(omniAllPage);

   setup_tset(omniAllPage, cd_vplist.get());
   setup_fset(omniAllPage, cd_vplist.get());



   // Seed the Linear Feedback Shift Reg (LFSR).
   // It contains the post-run fail signature.
   // Be sure to set the VP list first.
   // Init the LFSR _before loading the pattern!  BJW, 2005-03-28
   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   pRT->w_rt_LFSR_init(0);
   pRT->w_rt_vp_set_vp(RT_VP_NULL);

   // load vector memory, with occasional fails planted.
   load_test_pattern_fail_cap_mem(mcAllPage, pattern_start_address,
      num_vectors, expectFailCount, expectLFSR,
      num_cycles_to_run, load_dram );
   setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run,
      pattern_start_address+(num_vectors - 1) );

   // transfer dram to sram (prime)
   transfer_dram_to_sram(dpin96::Page_MemCtrl_0, pattern_start_address, std::min(num_vectors, (csc::UINT32)2048));
   transfer_dram_to_sram(dpin96::Page_MemCtrl_1, pattern_start_address, std::min(num_vectors, (csc::UINT32)2048));

   // PG reset -- write to 1, then write back to zero.
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   MicroSecDelay::wait(1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

   // Set up both MC's, even if testing only one.
   setup_capture_ram(MCFPGA0);
   setup_capture_ram(MCFPGA1);

   // trigger pattern burst
   pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);

   // Wait for pattern run to finish before exiting the
   // program:  this is important if you want to capture
   // a complete signal scan in DSIM.
   numFail += check_pg_busy(dpin96::Page_Omni_0, num_cycles_to_run);
   if (n_board_chnl > 48)  {
      numFail += check_pg_busy(dpin96::Page_Omni_1, 10);
   }
   // Stop the omni pattern burst, and shut down the pipe to cache
   // on MCFPGA.
   pRT->w_K2write(omniAllSection, R_OM_PG_STOP, 0x1);
   pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
   CSCUtilImpl::DMD_wait(1.0e-06);

#if 0 & defined(DEBUG_MODE)
   unsigned int FCaddr = pRT->w_K2read(mcSection, R_MC_DM_ADDR_FC);
   sout << "Post-run R_MC_DM_ADDR_FC value = " << hex << FCaddr << endl;
   FCaddr = pRT->w_K2read(mcSection, R_MC_FC_CYC);
   sout << "Post-run R_MC_FC_CYC value = " << hex << FCaddr << endl;
#endif

   // read history ram and compare important fields vs. expect data.

   unsigned int testID = 1;
   numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
   if (n_board_chnl > 48)  {
       numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
   }

   numFail += displayFailSignature(dpin96::Page_Omni_0, brdOffset,
         num_cycles_to_run, expectFailCount, expectLFSR, testID);
   if (n_board_chnl > 48)  {
      numFail += displayFailSignature(dpin96::Page_Omni_1, brdOffset,
            num_cycles_to_run, expectFailCount, expectLFSR, testID);
   }

   numFail += dumpFailCaptureMem(dpin96::Page_MemCtrl_0,  0,  // Cap mem start addr
         num_cycles_to_run, testID);
   if (n_board_chnl > 48)  {
      numFail += dumpFailCaptureMem(dpin96::Page_MemCtrl_1, 0,
         num_cycles_to_run, testID);
   }

   unsigned int data = pRT->w_K2read(mcSection, R_MC_FC_MOD);
   if (data != 2)  {
      LogMessage("MC_FC_MOD != 2 after PG burst", keDCLOG_FAIL);
   }

   pattern_start_address += m_address_increment;

   if (numFail > 0)  {
      result = CSC::Diag::keCalDiagFail;
   }

   return(result);
}



#define MINI_SPE 1
#undef MINI_SPE

#if defined(MINI_SPE)
main()
{

   string config = "DUMMY" ;
   int slot;
   CSC::Diag::teDiagResult  result1, result2;

   stringstream sout;

   // Get the 0 based slot numbers
   slot = 0;

   try  {
      //
      // Create diag class instance here.
      //
      CSCMCDramDiag2 *myDiag = new CSCMCDramDiag2(config, slot);

      sout << "Calling MCDramDiag_init for slot  (" << slot << ")" << endl;
      LogMessage(sout, keDCLOG_ALL);
      myDiag->MCDramDiag_init(slot, 0);    // 0 = slice

      //
      // Run the test (task) here.
      //
      int brdOffset = myDiag->getBoardOffset();
      //result1 = myDiag->mc_pattern_burst_8K(MCFPGA0, brdOffset, true);
      //result1 = myDiag->mc_repeat_test(MCFPGA0, brdOffset, true);
      //result1 = myDiag->mc_mult_repeat_test(MCFPGA0, brdOffset, true);
      //result1 = myDiag->mc_progressive_repeat(MCFPGA0, brdOffset, true);
      //result1 = myDiag->mc_progressive2(MCFPGA0, brdOffset, true);
      result1 = myDiag->mc_branch_test(MCFPGA0, brdOffset, true);

      //
      // Delete the diag class instance here.
      //
      myDiag->MCDramDiag_cleanup();
      delete myDiag;

   }  // try
   catch (CSCErrorException  &e)  {
     cerr << e.getMessage().c_str();
     cerr << e.getInternalMessage().c_str();
   }
   catch (exception  &e)  {
     cerr << e.what() << endl;
   }


   if (result1 == CSC::Diag::keCalDiagFail)  {
      sout << endl << " *FAIL* " << endl;
   }
   else  {
      sout << endl << "  PASS  " << endl;
   }
   LogMessage(sout, keDCLOG_ALL);


   config.clear();


}
#endif


