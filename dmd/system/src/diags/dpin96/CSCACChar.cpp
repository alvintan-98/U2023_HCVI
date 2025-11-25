/**********************************************************************
 * Module:  ACChar.cpp
 *
 * Author:  Ben White
 *          Copyright 2004, Credence Systems Corporation
 *
 * Purpose: DPIN96 AC (runtime) Diagnostics
 *
 * Notes:
 * 8/23/05:  At the time I ported this diag into the rev 2 SPE controller,
 *           it was running, but not passing.  I think It needs some updates
 *           to make it work with the latest DPIN96 hardware / firmware.  BJW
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

#include "CSCACChar.h"

#include "PhxUtils.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>


#define max(a,b)  (((a) > (b)) ? (a) : (b))
#define min(a,b)  (((a) < (b)) ? (a) : (b))

using namespace std;
using LTXC::Cosmos::MicroSecDelay;

// offical xtor for SPE controller
CSCACChar::CSCACChar(unsigned int slot, CTaskBase *DCInterface)
{
   m_slot   = slot;
   m_DCInterface = DCInterface;

   setSlot(slot);
}



// Parse / interpret environment variables pertaining to MC diags.
//##ModelId=41FA8A260012
void CSCACChar::UpdateCharParams()
{

	const char *chTemp = 0;
	if(!DiagSupportLib::GetCharParameter("NUM_VECTORS",  chTemp )){
		chTemp = "";
	}

	m_s_num_vectors = chTemp;
   if ((m_s_num_vectors.c_str() == 0) || (m_s_num_vectors == ""))  {
      m_num_vectors = 8192;
   }
   else  {
      // convert num vectors string to integer, and assume the value is
      // decimal.
      m_num_vectors = strtol(m_s_num_vectors.c_str(), 0, 10) + 2;
   }

   if(!DiagSupportLib::GetCharParameter("START_ADDR",  chTemp )){
	chTemp = "";
   }

   m_s_start_addr = chTemp;
   if ((m_s_start_addr.c_str() == 0) || (m_s_start_addr == ""))  {
      m_start_address = 0;
   }
   else  {
      // convert address string to integer, and assume the value is hex.
      m_start_address = strtol(m_s_start_addr.c_str(), 0, 16);
   }

   if(!DiagSupportLib::GetCharParameter("ADDR_INC",  chTemp )){
	chTemp = "";
   }

   m_s_addr_inc = chTemp;
   if ((m_s_addr_inc.c_str() == 0) || (m_s_addr_inc == ""))  {
      m_address_increment = 0;
   }
   else  {
      m_address_increment = strtol(m_s_addr_inc.c_str(), 0, 16);
   }

   if(!DiagSupportLib::GetCharParameter("MAX_FAIL",  chTemp )){
	chTemp = "";
   }

   m_s_max_fail = chTemp;
   if ((m_s_max_fail.c_str() == 0) || (m_s_max_fail == ""))  {
      m_max_fail = 16;
   }
   else  {
      // convert maxfail string to integer, and assume the value is decimal.
      m_max_fail = strtol(m_s_max_fail.c_str(), 0, 10);
   }

   if(!DiagSupportLib::GetCharParameter("INIT",  chTemp )){
	   chTemp = "";
   }
   m_s_mc_init = chTemp;
   if ((m_s_mc_init.c_str() == 0) || (m_s_mc_init == ""))  {
      m_enable_init = true;
   }
   else  {
      if (strcmp(m_s_mc_init.c_str(), "0") == 0)  {
         m_enable_init = false;
      }
      else  {
         m_enable_init = true;
      }
   }

   const unsigned int default_period = 0x8000;  // 0x8000 = ~~ 640 nsec
   if(!DiagSupportLib::GetCharParameter("PERIOD",  chTemp )){
	   chTemp = "";
   }

   m_s_period = chTemp;
   if ((m_s_period.c_str() == 0) || (m_s_period == ""))  {
      m_period = default_period;
   }
   else  {
      // convert period string to integer, and assume the value is hex.
      m_period = strtol(m_s_period.c_str(), 0, 16);
   }

   if(!DiagSupportLib::GetCharParameter("PERIOD_DECR",  chTemp )){
	   chTemp = "";
   }

   m_s_period_decr = chTemp;
   if ((m_s_period_decr.c_str() == 0) || (m_s_period_decr == ""))  {
      // default is not to do any auto-decrement.
      m_period_decr = 0;
   }
   else  {
      // convert auto-decr string to integer, and assume the value is hex.
      m_period_decr = strtol(m_s_period_decr.c_str(), 0, 16);
   }

   if(!DiagSupportLib::GetCharParameter("RELOAD_COUNT",  chTemp )){
	   chTemp = "";
   }

   m_s_reload_count = chTemp;
   if ((m_s_reload_count.c_str() == 0) || (m_s_reload_count == ""))  {
      // 0 means reload does not stop.
      m_reload_count = 0;
   }
   else  {
      // convert reload count string to integer, and assume the value is
      // decimal.
      m_reload_count = strtol(m_s_reload_count.c_str(), 0, 10) ;
   }

   // Calculate default sleep interval for use in simulation runs.
   // It depends on the number of channels being simulated.
   m_sleep_interval = ((n_board_chnl / 8) + 1) * 2;


   // Edge time T2
   if(!DiagSupportLib::GetCharParameter("T2",  chTemp )){
	   chTemp = "";
   }

   m_s_t2 = chTemp;
   if ((m_s_t2.c_str() == 0) || (m_s_t2 == ""))  {
      m_t2 = 0;
   }
   else  {
      // convert string to integer, and assume the value is decimal.
      m_t2 = strtol(m_s_t2.c_str(), 0, 10) ;
   }

   // Edge time T3
   if(!DiagSupportLib::GetCharParameter("T3",  chTemp )){
	   chTemp = "";
   }

   m_s_t3 = chTemp;
   if ((m_s_t3.c_str() == 0) || (m_s_t3 == ""))  {
      m_t3 = 60000;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_t3 = strtol(m_s_t3.c_str(), 0, 10) ;
   }

   // Edge time T4
   if(!DiagSupportLib::GetCharParameter("T4",  chTemp )){
	   chTemp = "";
   }

   m_s_t4 = chTemp;
   if ((m_s_t4.c_str() == 0) || (m_s_t4 == ""))  {
      m_t4 = 60000;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_t4 = strtol(m_s_t4.c_str(), 0, 10) ;
   }

   // Strobe increment (for looping/sweeping)
   if(!DiagSupportLib::GetCharParameter("STROBE_INCR",  chTemp )){
	   chTemp = "";
   }

   m_s_incr = chTemp;
   if ((m_s_incr.c_str() == 0) || (m_s_incr == ""))  {
      m_increment = 10;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_increment = strtol(m_s_incr.c_str(), 0, 10) ;
   }

   // Number of PG bursts to run during characterization.
   if(!DiagSupportLib::GetCharParameter("NUM_BURSTS",  chTemp )){
	   chTemp = "";
   }

   m_s_loop = chTemp;
   if ((m_s_loop.c_str() == 0) || (m_s_loop == ""))  {
      m_numBursts = 1;
   }
   else  {
      // convert string to integer, and assume the value is
      // decimal.
      m_numBursts = strtol(m_s_loop.c_str(), 0, 10) ;
   }

}


//##ModelId=41FA8A260149
void CSCACChar::setBoardOffset(unsigned int offset)
{
   m_boardOffset = offset;
}

//##ModelId=41FA8A260152
unsigned int CSCACChar::getBoardOffset(void)
{
   return(m_boardOffset);
}

int CSCACChar::ACChar_init(unsigned int slot, unsigned int slice)
{
   csc::UINT32  mcRev;

   ///<SPR_128061> Is "UpdateCharParams" call necessary?
   // getEnvir();
   UpdateCharParams();
   ///</SPR_128061>

   // if (chk_pg_file_open() == ERROR)  {
   //   return 1;
   // }


   // Which instrument (device) to test?  Loop through all boards
   // in the testhead, and test those which are Dpin96 type.
   CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
   CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
   for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
      if (itr->second.get_m_instrumentType() == csc::keInstrumentType_DPin96) {
        if (slot == itr->second.get_m_slot()) {
           pDPIN96 = new CSCDPIN96CardImp(itr->second.get_m_instInfoPtr(), slot, "");
           pDPIN96->disableMultiSite();   // 2005-12-08  BJW
           pRT = pDPIN96->getKalosRT();
           setSlot(slot);
           setSlice(slice);
           setBoardOffset(itr->second.get_m_sequence());

           /*sout << "Running MCFPGA diags for DPIN96 (slot) (" << slot << ")" << endl;
           m_DCInterface->LogMessage(1,sout);*/

           pRT->w_rt_init_vars();
           /*sout << "n_board_chnl=" << n_board_chnl << " n_omni=" << n_omni << endl;
           m_DCInterface->LogMessage(1,sout);*/

           chk_pg_1brd_offset_cd_vplist_init(getBoardOffset());

           pDPIN96->readPageDPIN96Reg(dpin96::Page_MemCtrl_0, A_MC_REV, mcRev);
   			/*sprintf(m_speBuf, "--     Firmware Rev 0x%08x", mcRev);
			m_DCInterface->m_dlog->DLogSubtitle( m_speBuf );*/

           break;
        }
      }
   }

   return 0;
}

void CSCACChar::ACChar_cleanup()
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
//##ModelId=41FA8A2503B6
void CSCACChar::mc_init(csc::UINT32 pageData)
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
      //m_DCInterface->LogMessage(1,sout);
   }

   if (m_enable_init == false)  {
      return;
   }

   // convert the MC pageData (a 5-bit field) into a
   // 1-bit number used to index the "first_time" array.
   int pageDataModulo2 = pageData - dpin96::Page_MemCtrl_0;

   // if (dm_init_first_time[pageDataModulo2] == true)
   if (true == true)  {
      //sout << "Now doing MC_RST and MC_DM_INIT" << endl;
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_RST, 1);
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_INIT, 1);
      //dm_init_first_time[pageDataModulo2] = false;

      // poll MC_DM_STAT
      wait_for_dram_busy(pageData, 10);
      check_dram_busy(pageData, 10);
   }
}

// This function will wait until MC_DM_STAT (the Dram
// busy flag) goes low, or until the specified number
// of loop iterations has timed out.  This routine
// assumes that MC_DM_STAT is already high (1) upon
// entry.  If you don't want to blindly assume that,
// then call wait_for_dram_busy().
//##ModelId=41FA8A2503BE
int CSCACChar::check_dram_busy(unsigned int pageData, unsigned int timeout)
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
      if (tmode->getTesterMode() == csc::keSimulation)  {
         sleep(m_sleep_interval);
      }
      else  {

         PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1000);
      }
      timeout--;
   }

   if (timeout == 0)  {
      cerr << "Warning:  timeout occurred in check_dram_busy()!" << endl;
      return (-1);
   }

   return(0);
}


// Wait for the DM_STAT bit to go high (to 1).
// This is especially important in simulation, where the Diamond
// tester CPU is much faster than the simulation.  We must make
// sure the busy condition has started, before waiting for busy
// to go low again.
//##ModelId=41FA8A2503C8
int CSCACChar::wait_for_dram_busy(unsigned int pageData, unsigned int timeout)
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

   dramStatus = !DRAM_BUSY;
   while ((dramStatus != DRAM_BUSY) && (timeout > 0))  {
      pDPIN96->readPageDPIN96Reg(pageData, A_MC_DM_STAT, dramStatus);
      PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1);
      timeout--;
   }

   if (timeout == 0)  {
      cerr << "Warning:  timeout occurred in wait_for_dram_busy()!" << endl;
      return (-1);
   }

   return(0);
}


// Check to see if a pattern is running in Omni.
// This checks a single omni only!
//##ModelId=41FA8A2503D3
int CSCACChar::check_pg_busy(unsigned int pageData, unsigned int timeout)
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
      if (tmode->getTesterMode() == csc::keSimulation)  {
         // This is a work-around for a timing problem in simulation:
         // the reset/init firmware logic takes too long to complete.
         // In hardware, it's faster than the CPU, but in simulation,
         // it's much slower.
         sleep(m_sleep_interval);
      }
      else {
         PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1000);
      }
      timeout--;
   }

   if (timeout == 0)  {
      m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, "", "Warning:  timeout occurred in check_PG_busy()!");
      //cerr << "Warning:  timeout occurred in check_PG_busy()!" << endl;
      return (1);
   }

   return(0);
}


// Check the status of the main DPIN96 instruction FIFO.
// It is 512 words (instructions) deep, but here we will
// pause if the (current) depth exceeds 8 words.
//##ModelId=41FA8A2503DD
int CSCACChar::check_bi_fifo_busy(unsigned int timeout)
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
      PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1000);
      timeout--;
   }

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

//##ModelId=41FA8A26004D
void CSCACChar::setup_history_ram(csc::UINT32 pageData, int brdOffset)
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

   /*sout << " setup_history_ram " << endl;
   m_DCInterface->LogMessage(1,sout);*/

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
//##ModelId=41FA8A260058
void CSCACChar::setup_tset(csc::UINT32 pageData, csc_rt::UINT *vplist)
{
//
   const int numChannels = vplist[0];
   csc_rt::UINT  *t1 = new csc_rt::UINT[numChannels];
   csc_rt::UINT  *t2 = new csc_rt::UINT[numChannels];
   csc_rt::UINT  *t3 = new csc_rt::UINT[numChannels];
   csc_rt::UINT  *t4 = new csc_rt::UINT[numChannels];
   int  i;


   /*sout << " setup_tset_rt " << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Initialize the Cal RAM to all the same value (20 nsec).
   // For Omni loopback mode, this works okay.  For open loop
   // (signal path to DUT), the system default cal vals work better.
   {
      pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
      //for (int i=0; i<512; i++)  {
      //}
      pRT->w_rt_vp_set_vp(RT_VP_NULL);
   }

   // We want the same timing on all channels.
   // Timing is expressed in Kalos units of 1 picosec.
   // Tip from Emil:  Until we have working AC cal,
   // use edge times that are multiples of 2.5 nsec.
   for (i=0; i<numChannels; i++)  {
      t1[i] = 0;
      t2[i] = m_t2;     // DH/DL at 0 nsec
      t3[i] = m_t3;     // DL at xxx nsec
      t4[i] = m_t4;     // strobe at yyy nsec
   }
   m_strobe = m_t4;    // store the initial strobe time.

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


// Increment the strobe edge on each channel (E4) by a specified amount.
// This is used to sweep the strobe with multiple PG bursts.
//##ModelId=41FA8A260062
void CSCACChar::increment_strobe(csc::UINT32 pageData, csc_rt::UINT *vplist,
      csc::UINT32 increment)
{
   const int numChannels = vplist[0];
   csc_rt::UINT  *t4 = new csc_rt::UINT[numChannels];
   int  i;

   /*sout << " Incrementing strobe by " << increment
        << " picoseconds." << endl;
   m_DCInterface->LogMessage(1,sout);*/

   m_strobe += increment;
   // We want the same timing on all channels.
   // Timing is expressed in Kalos units of 1 picosec.
   for (i=0; i<numChannels; i++)  {
      t4[i] = m_strobe;     // strobe at yyy nsec
   }

   /*sout << " T4 edge time = approx " << (((double) m_strobe) / 1000.0)
        << " nanoseconds." << endl;
   m_DCInterface->LogMessage(1,sout);*/

   for (i=0; i<NUM_EDGE_SET; i++)  {
      pRT->w_rt_tg_set_t4(vplist, i, t4);  // compare edge
   }

   delete [] t4;
}


// Program PATE V100 pin electronics
//##ModelId=41FA8A260075
void CSCACChar::setup_pe(csc::UINT32 pageData, csc::UINT32 channels)
{
   const double  range = 8.0;
   const double   vih = 5.0;
   const double   vil = 0.0;
   const double   voh = 3.5;
   const double   vol = 1.5;
   int nullPins = dpin96::IC_VPM_SYS_NULL;

   unsigned int section = pDPIN96->convertPageToSection(pageData);

   /*sout << " setup_pe " << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Set channel reg to point to all channels entry of VPM.
   //pDPIN96->writePageDPIN96Reg(pageData, A_IC_CH_REG, channels);
   check_bi_fifo_busy(10);
   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   pRT->w_K2write(section, R_IC_CH_REG, channels);

   pDPIN96->setVIH( channels, range, vih );
   pDPIN96->setVIL( channels, range, vil );
   pDPIN96->setVOH( channels, range, voh );
   pDPIN96->setVOL( channels, range, vol );
   pDPIN96->disableVClamp( channels );
   for(int ch=0; ch<n_board_chnl; ch++){
      pDPIN96->loadPateDataByPin( ch, A_PE_DRV_CNTL, 0xF );
   }

   pDPIN96->driverEnable(channels);

   pRT->w_rt_vp_set_vp(RT_VP_NULL);
   pRT->w_K2write(section, R_IC_CH_REG, nullPins);

}


// Program Omni format ram (TG_FS_RAM) -- this version uses RTlib functions
//##ModelId=41FA8A26007F
void CSCACChar::setup_fset(csc::UINT32 pageData, csc_rt::UINT *vplist)
{

   int i;

   const int numChannels = vplist[0];
   RtTgFmt  *f1 = new RtTgFmt[numChannels];
   RtTgFmt  *f2 = new RtTgFmt[numChannels];
   RtTgFmt  *f3 = new RtTgFmt[numChannels];
   RtTgFmt  *f4 = new RtTgFmt[numChannels];

   /*sout << " setup_fset_rt " << endl;
   m_DCInterface->LogMessage(1,sout);*/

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


//##ModelId=41FA8A260089
void CSCACChar::setup_period_ram(csc::UINT32 pageData)
{
   const unsigned int  MIN_PERIOD = 0x0A00;
   unsigned int section = pDPIN96->convertPageToSection(pageData);

   /*sout << " setup_period_ram " << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // First clear all period RAM data.
   for (int i=0; i<5; i++) {
      pRT->w_K2writeOffset(section, R_TG_PER_RAM, i, 0);
      check_bi_fifo_busy(10);
   }

   // 50 nsec is the fastest period this diag can work with.
   if (m_period < MIN_PERIOD)  {
      m_period = MIN_PERIOD;
   }
   // Make sure the TLSB is always set, to ensure all vernier
   // taps get tested.
   // The astute reader will note that this effectively makes
   // the minimum period == 50.020 nsec.
   m_period = m_period | 0x0001;

   cd_period = m_period * RtActivePeriod::Instance()->getActivePeriodLSB();
   // Now set periods 0 and 1 to the user-specified value (or the default,
   // if not specified).
   /*sout << " period value = " << cd_period * 1.0E+09 << " nanoseconds." << endl;
   m_DCInterface->LogMessage(1,sout);*/
   pRT->w_K2writeOffset(section, R_TG_PER_RAM, 0, m_period);
   pRT->w_K2writeOffset(section, R_TG_PER_RAM, 1, m_period);

   // Auto-decrement for the next run (i.e. for next pattern burst).
   // We decrement (rather than increment), so our diagnostics can
   // start with the easier (slower) periods first, and then gradually
   // run faster.
   m_period -= m_period_decr;

}


// Set up the minimum necessities in URAM for purposes
// of running the MC to OMNI transfer test:
//     - DRAM or SRAM start address
//     - LVM Cycle Count


// Load the URAM program for diags -- using RT lib functions.
//##ModelId=41FA8A26008B
void CSCACChar::setup_uram(csc::UINT32 pageData, int startAddr,
      csc::UINT32 cycCount, csc::UINT32 stopAddr )
{
   char buf[1024];
   const int loadAddr = 0;               // URAM data load address

   /*sout << " setup_uram_rt " << endl;
   m_DCInterface->LogMessage(1,sout);*/

   pRT->w_rt_asm_init(TRUE);

   sprintf(buf, "0:   lrp=1 ld@boc rpt no_cyc fca_rst fcb_rst");
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, "1:   next if [lv]  lvmstart=%d lvmcount=%u ", startAddr, cycCount);//32_to_64_porting
   //sprintf(buf, "1:   next if [lv]  lvmstart=%d lvmcount=%d ", startAddr, cycCount-496);
   //strcat(buf,  "eset=0  stv lcnt lvm fca_en fcb_en  memsel=0 ");
   strcat(buf,  "eset=0  stv lcnt lvm fca_en fcb_en  ");
   pRT->w_rt_asm_uram(buf);

#if 0
   sprintf(buf, "2:   lvmstart=%d lvmcount=%d ", stopAddr, 1);
   //sprintf(buf, "2:   lvmstart=%d lvmcount=%d ", stopAddr, 497);
   //strcat(buf,  "eset=0  next  stv lcnt lvm fca_en fcb_en  memsel=0 ");
   strcat(buf,  "eset=0  stv lcnt lvm fca_en fcb_en stop ");
   pRT->w_rt_asm_uram(buf);
#else
   sprintf(buf, "2:   lrp=1 rpt no_cyc stop " );
   pRT->w_rt_asm_uram(buf);
#endif

   unsigned int section = pDPIN96->convertPageToSection(pageData);
   int status = pRT->w_rt_asm_load(section, loadAddr);
   if (status == ERROR)  {
      sout << endl << "Error:  URAM assemble/load error," << __FILE__ << ", "
      << __LINE__ << endl << endl;
      m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
   }

   // Set pattern starting location
   pRT->w_K2write(section, R_PG_URAM_ADD, loadAddr);

}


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
//
// This vector pattern uses WFC=S on even numbered vectors, WFC=T
// on odd-numbered vectors.  This is a drive low / compare high and
// drive high / compare low arrangement, designed to force a failure.
// Again, see the Timing SRS for more explanation.
static csc::UINT32 test_pattern1[] = {
   // STV=1 on all vectors
   // Unique STIL tag on each vector
   0x10000000, 0x00000002, 0x00000000, 0xFFFFFFFF, 0x0000FFFF, 0x00000000, // 0
   0x10000000, 0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 1
   // // Drive HI on this vector only (using data-independent format)
   0x10000001, 0x00000006, 0x00000000, 0xFFFFFFFF, 0x0000FFFF, 0x00000000, // 2
   0x10000000, 0x00000008, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 3
   // Repeat == 3 on this vector only
   0x10030000, 0x0000000A, 0x00000000, 0xFFFFFFFF, 0x0000FFFF, 0x00000000, // 4
   0x10000000, 0x0000000C, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 5
   0x10000000, 0x0000000E, 0x00000000, 0xFFFFFFFF, 0x0000FFFF, 0x00000000, // 6
   0x10000000, 0x00000012, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 7
   0x10000000, 0x00000014, 0x00000000, 0xFFFFFFFF, 0x0000FFFF, 0x00000000, // 8

   };
const int NUM_VECTORS_PATTERN1 =
   (sizeof(test_pattern1)/(sizeof(csc::UINT32)*6));


// Pattern2 is a "do nothing" or background pattern that can be
// loaded repeatedly.
static const csc::UINT32 test_pattern2[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Lo, Compare Lo, no repeats.
   0x10000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
const int NUM_VECTORS_PATTERN2 =
   (sizeof(test_pattern2)/(sizeof(csc::UINT32)*6));


// Pattern3 is a vector containing a force fail condition that can be
// loaded at selected locations in DRAM.
static const csc::UINT32 test_pattern3[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   0x10000001, 0x000000FE, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
const int NUM_VECTORS_PATTERN3 =
   (sizeof(test_pattern3)/(sizeof(csc::UINT32)*6));


//##ModelId=41FA8A2600A9
void CSCACChar::load_test_pattern2(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 *pattern, csc::UINT32 count, unsigned int& expectFailCount,
      csc::UINT32& expectLFSR )
{
   unsigned int i;
   // bitStream is used to calculate the LFSR expect value.
   csc_rt::RT_BIT *bitStream = new csc_rt::RT_BIT[count];
   int failCycle = 0;
   const csc::UINT32 block_addr = (start_addr >> 11) & 0xFFF;

   /*sout << " Loading " << dec << count << " vectors to DRAM at addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   mc_init(pageData);

   // The following steps come from the MC FPGA overview slides.

   // Set up vector width
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_VEC_WDTH, MC_VEC_WIDTH_3BIT);
   // Specify DRAM macro
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_MCRO, MC_DRAM_MACRO_SABC);
   // Specify data compression mode
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_VEC_XOR_MOD, MC_VEC_XOR_OFF);
   // Set DRAM start address
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_MIN, start_addr);
   // flush address to DRAM
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_MIN_LD, 1);

   // Load 1 extra vector at the end, to hopefully fix an
   // "X" data problem observed in the DSIM signal scan.
   const int extra=1;

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by count)
   // to the zero (background) pattern.
   for (i=0; i<(count+extra)*6; i++)  {
      if ((i%6)<5)  {
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_WR_DAT, test_pattern2[ i%6 ]);
      }
      else  {
         // Tag each vector with a unique number (its address).
         // This does unforunately mask some channel fails for
         // each vector, but hopefully, this is just temporary.
         //    BJW, 2004-SEP-01.
         pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_WR_DAT,
            (i | (block_addr<<16)) );
      }

   }
   /*sout << "Loading " << dec << extra
        << " extra vector(s) at end of pattern." << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Tag all vectors as pass initially.
   for (i=0; i<count; i++)  {
      bitStream[i] = 0;
   }

   // Set DRAM start address & flush to DRAM
   int firstFailAddr = 1;
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_MIN, firstFailAddr);
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_MIN_LD, 1);
   expectFailCount = count+extra-2;
   /*sout << dec ;
   sout << "Loading " << expectFailCount << " fail vectors starting at address "
        << firstFailAddr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Now, store the "failing" vector at selected locations,
   // namely, at every vector except the first and last.
   //sout << showbase << hex ;
   for (i=firstFailAddr; i<(count+extra-1)*6; i++)  {
      unsigned int foffset = i;    // offset of fail vector from pat start
      if (foffset > count)  {
         break;
      }
      bitStream[foffset] = 1;
      if (failCycle < 64)  {
         m_histCycCnt[failCycle] = foffset;
         failCycle++;
      }

      // Too slow -- BJW, 2005-JAN-17
      // check_dram_busy(pageData, 10);

      for (int j=0; j<6; j++)  {
         pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_WR_DAT, test_pattern3[j]);
      }
   }
   /*sout << "Finished loading fail vectors." << endl;
   m_DCInterface->LogMessage(1,sout);*/


   expectLFSR = pRT->w_rt_LFSR_calc((csc_rt::UINT) count, bitStream);

   /*sout << "Expect LFSR value =  " << hex << expectLFSR << dec << endl;
   m_DCInterface->LogMessage(1,sout);*/

   delete [] bitStream;
}

// Repeat test pattern













// This function is used to manually prime the SRAM.
// This is necessary to make sure vector data is present in SRAM 0
// when a pattern burst starts.
//##ModelId=41FA8A2600C6
void CSCACChar::transfer_dram_to_sram(csc::UINT32 pageData,
      csc::UINT32 addr, csc::UINT32 count )
{
   const int MC_DMA_DRAM_TO_SRAM   = 0x0;
   // For 3-bit vector width mode, repeat count must be a multiple
   // of 6.  For 4-bit mode, it must be a multiple of 8.


   assert(pDPIN96 != 0);

   // 5/25/04:  must wait for 'not busy' status before starting DMA transfer.
   check_dram_busy(pageData, 10);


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
}

//##ModelId=41FA8A2600DA
int CSCACChar::dumpHistoryRAM(csc::UINT32 omniPage, int brdOffset, int startTestID)
{
   csc::UINT32  channelIndex;
   //csc::UINT32  lastChannel;
   bool         pass;
   string       pf_string;
   int testID = startTestID;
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

   //sout << showbase << dec;

   /*sout << setw(4) << " " << setw(14) << " HST_DAT4";
   sout << setw(14) <<  " HST_CYC_CNTR" << setw(14) << " Expect";
   sout << setw(14) << " HST_LVM_ADD" << setw(14) << " HST_LVM_CYC" << endl;
   m_DCInterface->LogMessage(1,sout);*/
   unsigned int end_addr = pRT->w_K2read(section, R_PG_HST_ADD);
   for (unsigned int i=0; i<end_addr; i++)  {
      int dat4   = pRT->w_K2readOffset(section, R_PG_HST_DAT4, i);
      int cycCnt = pRT->w_K2readOffset(section, R_PG_HST_CYC_CNTR, i);
      int lvmaddr   = pRT->w_K2readOffset(section, R_PG_HST_LVM_ADD, i);
      int lvmcyc    = pRT->w_K2readOffset(section, R_PG_HST_LVM_CYC, i);

	  char buff[255] = "";
	  sprintf(buff," DAT4 : %x, LVM_ADD : %x,LVM_CYC : %x", dat4, lvmaddr, lvmcyc);

	  bool pass = m_DCInterface->m_dlog->DLog(testID,
											  so.str().c_str(),
                                              cycCnt,
											  m_histCycCnt[i],
											  m_histCycCnt[i],
											  U_INT,
                                              buff,
											  DiagSupportLib::GetSlotNumber(),
											  TR_NO_INT);
	  testID += 10;

      if (!pass){numFail++;}

   }
   int overflow    = pRT->w_K2read(section, R_PG_HST_OVER);
   if (overflow != 0)  {
      sout << "PG_HST_OVER indicates history RAM overflow occurred." << endl;
      m_DCInterface->LogMessage(1,sout);
   }

#if 0 & defined(DEBUG)
   sout << "History RAM channel data" << endl;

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
      m_DCInterface->LogMessage(1,sout);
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
      }
      sout << endl;
      m_DCInterface->LogMessage(1,sout);
   }
#endif // (DEBUG)

   return(numFail);
}


// Display the fail signature from LFSR.
// Display for just a few channels, not all 48, for now.
// Return value is the sum of fail counts for all channels,
// except that fail count really = (expectFailCount - hardwareFailCount)
// for purposes of this calculation.  For example, if the expected
// fail count is 1000, and the failCountB register returns 1000,
// then this function will return zero, because the pattern ran
// exactly as expected.
//##ModelId=41FA8A2600E5
int CSCACChar::displayFailSignature(csc::UINT32 page, int brdOffset,
      int expectCycCount, int expectFailCount, unsigned int expectLFSR, int startTestID)
{
   csc::UINT32  sig;
   csc::UINT32  *failCountA, *failCountB;
   csc::UINT32  channelIndex;
   csc::UINT32  lastChannel(0);
   csc::UINT32  numFail = 0;
   int testID = startTestID;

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
   //m_DCInterface->LogMessage(1,sout);

   unsigned int section = pDPIN96->convertPageToSection(page);

   csc_rt::UINT numChannels = cd_vplist.get()[0];
   failCountA = new csc_rt::UINT[numChannels];
   failCountB = new csc_rt::UINT[numChannels];

   //sout << showbase << dec;
   int cycCnt = pRT->w_K2read(section, R_PG_CYC_CNTR);

   bool pass ;

   pass = m_DCInterface->m_dlog->DLog(testID,
									  so.str().c_str(),
									  cycCnt,
									  expectCycCount,
									  expectCycCount,
									  U_INT,
									  " PG_CYC_CNTR",
									  DiagSupportLib::GetSlotNumber(),
									  TR_NO_INT);
   testID += 10;
   if(!pass){numFail++;}

   int sof = pRT->w_K2read(section, R_PG_HST_MOD_SOF);

   pass = m_DCInterface->m_dlog->DLog(testID,
									  so.str().c_str(),
									  sof,
									  1,
									  1,
									  U_INT,
									  " PG_HST_MOD_SOF",
									  DiagSupportLib::GetSlotNumber(),
									  TR_NO_INT);
   testID += 10;
   if(!pass){numFail++;}

   int stv = pRT->w_K2read(section, R_PG_HST_MOD_STV);
   pass = m_DCInterface->m_dlog->DLog(testID,
									  so.str().c_str(),
									  stv,
									  1,
									  1,
									  U_INT,
									  " PG_HST_MOD_STV",
									  DiagSupportLib::GetSlotNumber(),
									  TR_NO_INT);
   testID += 10;
   if(!pass){numFail++;}

   pRT->w_rt_tg_get_fcnt(RT_TG_CNT_B, cd_vplist.get(), failCountA, failCountB);


   //int previous_sig = -1;
   char  buff[256];
   for (unsigned int chan=channelIndex; chan<lastChannel ; chan++)  {
      pRT->w_rt_vp_set_vp(chan);
      // sout << getSlotSlice() << " Ch " << setw(2) << chan << "  " ;
      sig       = pRT->w_K2read(section, R_TG_FP_LF_SHFT);
      int rawfailCount = pRT->w_K2read(section, R_TG_FP_FC_B);
      // Omni fail counters are effectively only 16 bits wide.
      // The 17th bit is an overflow flag??
      rawfailCount = rawfailCount & 0xFFFF;
      unsigned int antiFailCount = max((expectFailCount - rawfailCount), 0) ;

      int hstMod = pRT->w_K2read(section, R_TG_D_HST_MOD );
      if (hstMod != 1) {
         //sout << "TG_D_HST_MOD exp 1, = " << hstMod << endl;;
         //m_DCInterface->LogMessage(1,sout);
      }
      pRT->w_rt_vp_set_vp(RT_VP_NULL);

	  pass = m_DCInterface->m_dlog->DLog(testID + 10,
										 so.str().c_str(),
										 rawfailCount,
										 expectFailCount,
										 expectFailCount,
										 U_INT,
										 " Fail Count",
										 DiagSupportLib::GetSlotNumber(),
										 chan);

	  pass &= m_DCInterface->m_dlog->DLog(testID + 15,
										  so.str().c_str(),
										  sig,
										  expectLFSR,
										  expectLFSR,
										  U_HEX32,
										  " LFSR",
										  DiagSupportLib::GetSlotNumber(),
										  chan);
	  if(!pass){numFail += antiFailCount;}

	  bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
	  if (reset_pushed)
	  {
		  string str ( DiagSupportLib::GetExternalName() );   // base class member func
		  str += " Interrupted by User\n";
		  m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
		  ///<SPR_128061> In the original source (see above) "throw" statement is used
		  return keTR_ABORTED;
		  ///</SPR_128061>
	  }

      //previous_sig = sig;
   }

   delete [] failCountA;
   delete [] failCountB;

   return(numFail);
}


//##ModelId=41FA8A26012A
void CSCACChar::initDpin96Board(int brdOffset)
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
      m_DCInterface->LogMessage(1,sout);*/
      pDPIN96->init(brdOffset);
      pRT->w_rt_vp_init(brdOffset);
      pDPIN96->enableComparator(dpin96::SIG_SysAll);
      // The next line is not needed when Omni internal loopback is used.
      //pDPIN96->driverEnable(dpin96::SIG_SysAll);


      board_initialized[brdOffset] = true;
      /*sout << " end DPIN96 init " << endl;
      m_DCInterface->LogMessage(1,sout);*/
   };

}

// Run a pattern burst of at least 8K vectors, to test out
// background reload of SRAM, as well as DRAM refresh.
// load_dram argument indicates whether to load the pattern data into DRAM,
// or simply run the pattern burst repeatedly, allowing us to check the
// data retention capability of DRAM.
//##ModelId=41FA8A26013E
CSC::Diag::teDiagResult
CSCACChar::ac_pattern_burst_basic(csc::UINT32 section, int brdOffset, bool load_dram)
{
   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   csc::UINT32 ICsection;
   //csc::UINT32 mcPage;
   csc::UINT32 ICpage;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;
   const int mcAllPage      = dpin96::Page_MemCtrl_All;
   // num_cycles should be the sum of the # of vectors, plus the sum total of
   // all repeat counts in the pattern.
   int allPins = pDPIN96->getVPM()->getBoardAll();
   static unsigned int expectFailCount;
   static csc::UINT32 expectLFSR;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;

	/*sprintf(m_speBuf, "MCFPGA '8K' pattern burst test, Asic %d", section);
	m_DCInterface->m_dlog->DLogSubtitle( m_speBuf );*/

   int num_cycles_to_run = m_num_vectors - 1;

   static int pattern_start_address = m_start_address;

   if (m_address_increment != 0)  {
      // If we are changing the start address, then we must
      // load DRAM on every loop iteration (pattern burst).
      load_dram = true;
   }

   switch (section)  {
   case MCFPGA0:
   case OMNI0:
      //omniPage = dpin96::Page_Omni_0;
      //omniSection = OMNI0;
      //mcPage   = dpin96::Page_MemCtrl_0;
      ICpage   = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage   = dpin96::Page_MemCtrl_1;
      ICpage   = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in ac_pattern_burst_basic." << endl;
      break;
   }

   initDpin96Board(brdOffset);

   // setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
   // Set SF fail loopback from IC to Omni.
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   // Then do my setups, although some of these may be redundant.
   setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run+1,
      pattern_start_address+(m_num_vectors - 1) );
   setup_history_ram(omniAllPage, brdOffset);
   // Log fails only.
   pRT->w_K2write(omniAllSection, R_PG_HST_MOD_SOF, 1);
   // Log only when URAM says to log.
   pRT->w_K2write(omniAllSection, R_PG_HST_MOD_STV, 1);

   setup_period_ram(omniAllPage);

   setup_tset(omniAllPage, cd_vplist.get());
   setup_fset(omniAllPage, cd_vplist.get());


   // TO DO:
   // Set pin electronics (PATE) driver & comparator levels.
   setup_pe(ICpage, 0);
   setup_pe(ICpage, allPins);

      // Seed the Linear Feedback Shift Reg (LFSR).
      // It contains the post-run fail signature.
      // Be sure to set the VP list first.
      // Init the LFSR _before loading the pattern!  BJW, 2005-03-28
      pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
      pRT->w_rt_LFSR_init(0);
      pRT->w_rt_vp_set_vp(RT_VP_NULL);

   // load vector memory -- 8K+1 vectors, with occasional fails planted.
   if (load_dram == true)  {
      load_test_pattern2(mcAllPage, pattern_start_address,
         test_pattern1, m_num_vectors, expectFailCount, expectLFSR );
   }

   for (unsigned int i=0; i<m_numBursts; i++) {
      int loopFailCount = 0;

      /*sout << "Begin PG loop number " << i << endl;
      m_DCInterface->LogMessage(1,sout);*/
      increment_strobe(omniAllPage, cd_vplist.get(), m_increment);
      // Seed the Linear Feedback Shift Reg (LFSR).  Needed each
      // time through the PG loop, I think.
      // It contains the post-run fail signature.
      // Be sure to set the VP list first.
      pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
      pRT->w_rt_LFSR_init(0);
      pRT->w_rt_vp_set_vp(RT_VP_NULL);


      // transfer dram to sram (prime)
      transfer_dram_to_sram(dpin96::Page_MemCtrl_0, pattern_start_address, min(m_num_vectors, 2048));
      transfer_dram_to_sram(dpin96::Page_MemCtrl_1, pattern_start_address, min(m_num_vectors, 2048));

      // Display Omni configuration immediately prior to pattern start.
      // dumpOmniConfig(omniPage, brdOffset);

      // PG reset -- write to 1, then write back to zero.
      pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
      PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1);
      pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

      // trigger pattern burst
      pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);

      // Wait for pattern run to finish before exiting the
      // program:  this is important if you want to capture
      // a complete signal scan in DSIM.
      check_pg_busy(dpin96::Page_Omni_0, num_cycles_to_run);
      if (n_board_chnl > 48)  {
         check_pg_busy(dpin96::Page_Omni_1, 10);
      }
      pRT->w_K2write(omniAllSection, R_OM_PG_STOP, 0x1);

	  int testID = 0;

      // read history ram and compare important fields vs. expect data.
      dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
      if (n_board_chnl > 48)  {
		  testID = m_DCInterface->m_dlog->getTestID() + 10;
         dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
      }
	  testID = (m_DCInterface->m_dlog->getTestID() / 10000 + 1) * 10000;
      loopFailCount += displayFailSignature(dpin96::Page_Omni_0, brdOffset,
            num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
      if (n_board_chnl > 48)  {
         loopFailCount += displayFailSignature(dpin96::Page_Omni_1, brdOffset,
               num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
      }

      /*sout << "Fail count for this loop = " << loopFailCount << endl;
      m_DCInterface->LogMessage(1,sout);*/
      numFail += loopFailCount;

/*      int ret = m_DCInterface->ReportMsrmntResult((loopFailCount == 0) ? keTR_PASSED : keTR_FAILED);
      if (ret == keCMD_REPEAT_MEASUREMENT) {
          // A meaningful 'repeat' feature would require running the
          // PG burst again, which is rather complicated.
          m_DCInterface->m_dlog->DLogTestMessage(1, "Repeating the PG burst.\n");
          i--;
          continue;
      }
      else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
          string str = m_DCInterface->GetName();
          str += " Interrupted by User\n";
          m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());

          // Put the tester in a safe state and...
          if (numFail > 0)  {
             return(CSC::Diag::keCalDiagFail);
          }
      }
*/
		bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );   // base class member func
			str += " Interrupted by User\n";
			m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
			return(CSC::Diag::keCalDiagFail);
		}

   }  // end PG burst loop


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
   CSC::Diag::CSC::Diag::teDiagResult  result1, result2;

   // Get the 0 based slot numbers
   slot = 0;

   try  {
      //
      // Create diag class instance here.
      //
      CSCACChar *myDiag = new CSCACChar(config, slot);

      /*sout << "Calling ACChar_init for slot (" << slot << ")" << endl;
      m_DCInterface->LogMessage(1,sout);*/
      myDiag->ACChar_init(slot, 0);    // 0 = slice



      //
      // Run the test (task) here.
      //
      int brdOffset = myDiag->getBoardOffset();
      //result1 = myDiag->ac_pattern_burst_basic(MCFPGA0, brdOffset, true);
      //result1 = myDiag->mc_repeat_test(MCFPGA0, brdOffset, true);
      //result1 = myDiag->mc_mult_repeat_test(MCFPGA0, brdOffset, true);
      //result1 = myDiag->mc_progressive_repeat(MCFPGA0, brdOffset, true);
      //result1 = myDiag->mc_progressive2(MCFPGA0, brdOffset, true);
      result1 = myDiag->mc_branch_test(MCFPGA0, brdOffset, true);

      //
      // Delete the diag class instance here.
      //
      myDiag->ACChar_cleanup();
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
   m_DCInterface->LogMessage(1,sout);



   config.clear();


}
#endif

