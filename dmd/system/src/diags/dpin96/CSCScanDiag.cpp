/**********************************************************************
 * Module:  CSCScanDiag.cpp
 *
 * Author:  Cheng-Wei Lee
 *          Copyright 2006, Credence Systems Corporation
 *
 * Purpose: DPIN96 Scan Feature Diagnostics
 *
 * Notes:
 *
 **********************************************************************/

#include <iostream>
#include <math.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include "cd_pg.h"
#include "system/include/diags/dpin96/temp_datalog.h"

#include "climits"
#include <vector>
#include <string>
#include "UtilImpl.h"

#include "CSCScanDiag.h"
#include "CDPin96BoardDiag.h"         // DP96_MAX_PINS

#include "PhxUtils.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

#define max(a,b)  (((a) > (b)) ? (a) : (b))
#define min(a,b)  (((a) < (b)) ? (a) : (b))


#define SCAN_STREAM_LOAD_FAULTS         60
#define DEBUG_CASE_ENABLE               0
#define ENABLE_BASIC_FAULT_INJECT       1
#define ENABLE_STRESS_FAULT_INJECT      1

using namespace std;
using LTXC::Cosmos::MicroSecDelay;

const unsigned int MAX_SCAN_BUS_WIDTH            = MAX_BUS_WIDTH_PER_SIDE;
const unsigned int NUM_WORDS_PER_VECT            = 7;
const unsigned int NUM_WORDS_PER_CAPTURE         = 3;

const unsigned int NUM_SCAN_ERROR_INJECT         = S_PG_HST_RAM_ALL - 1;

const unsigned int STRESS_SCAN_CYCLE_COUNT       = 1; // run (n + 2) cycles
const unsigned int STRESS_PARA_CYCLE_COUNT       = 1;

//****************************************************************************
//* TODO:  Add these to dmd_addr.h
//*  The "alt" address is used to work-around a bug in the BI firmware.
//****************************************************************************
#define A_VMC_VLC_DIRECT_ACCESS_ALT  A_VMC_VLC_DIRECT_ACCESS_0
#define A_VMC_CLC_DIRECT_ACCESS_ALT  A_VMC_CLC_DIRECT_ACCESS_0

//****************************************************************************
//* Choose one of the above two incr values, depending on which
//* access port we are using.
//****************************************************************************
#if 1
#define VLC_CACHE_ADDR        A_VMC_VLC_DIRECT_ACCESS_ALT
#define CLC_CACHE_ADDR        A_VMC_CLC_DIRECT_ACCESS_ALT
#define VMC_CACHE_INCREMENT   (8)
#else
#define VLC_CACHE_ADDR        A_VMC_VLC_DIRECT_ACCESS
#define CLC_CACHE_ADDR        A_VMC_CLC_DIRECT_ACCESS
#define VMC_CACHE_INCREMENT   (4)
#endif

//****************************************************************************
//* Keep the variables with this file scope
//****************************************************************************
static unsigned int num_para_prescan;
static unsigned int num_para_postscan;

//****************************************************************************
//* Rev VMC:
//*   D71-71:  spare
//*   D72-76:  Op code
//*   D76-79:  spare
//*   Opcodes:  0=increment, 1=repeat, 2=scan incr, 3=scan rpt, 4=loop1 head,
//*   5=loop2 head, 8=jump, 0xc=LoopTo1, 0xd=LoopTo2, 0x10=CLoad
//*
//* Pattern2 is a "do nothing" or background pattern that can be
//* loaded repeatedly.  It uses a drive low (fset = 1) and compare
//* low (channel data = x00 binary) pattern, which should always pass.
//* Again, see the Timing SRS for more explanation.
//****************************************************************************
static csc::UINT32 test_pattern2_vmc[] = {
 //***************************************************************************
 //* STV=1 on all vectors
 //* Same STIL tag on each vector
 //* Drive Lo, Compare Lo, no repeats.
 //***************************************************************************
 //   w0        w1          w2         w3         w4        w5         w6
 0x00020000,0x00000000,0x00000001,0x00000000,0x00000000,0x00000000,0x00000000,
 //         0xFFFFFFFF              D32-63 = operand (rpt count)
 //                    0x00000001   D64-64 = STV
 //                    0x00001F00   D72-76 = opcode
};

//****************************************************************************
//* offical xtor for SPE controller rev 2
//****************************************************************************
CSCScanDiag::CSCScanDiag(int slot, CTaskBase *DCInterface)
 : m_firmwareLevel (keDpin96_unknown)
{
   m_slot         = slot;
   m_DCInterface  = DCInterface;

   setSlot(slot);
   sout.clear();
   m_capMemSTILtag = new int[MAX_CAPTURE_MEMORY_DEPTH];

} // end CSCScanDiag::CSCScanDiag


//****************************************************************************
//* Dtor
//****************************************************************************
CSCScanDiag::~CSCScanDiag()
{

   if (m_capMemSTILtag != 0)  {
       delete [] m_capMemSTILtag;
       m_capMemSTILtag = 0;
   }

} // end CSCScanDiag::~CSCScanDiag


//****************************************************************************
//* Parse / interpret environment variables pertaining to MC diags.
//****************************************************************************
void
CSCScanDiag::UpdateCharParams()
{

   unsigned int n;
   char         datalog_level[255];
   char         temp[80];

   const char *chTemp = 0;
   if(!DiagSupportLib::GetCharParameter("DATALOG_LEVEL", chTemp )){
	  chTemp = "";
   }
   m_s_datalog_level = chTemp;
   if ((m_s_datalog_level.c_str() == 0) || (m_s_datalog_level == ""))  {
      m_datalog_level = keDatalogAll;
   }
   else  {
      strcpy(datalog_level , m_s_datalog_level.c_str());
      for (unsigned int i=0; i<strlen(datalog_level); i++)  {
         // convert to upper-case.
         datalog_level[i] = toupper(datalog_level[i]);
      }
      if (strcmp(datalog_level, "NONE") == 0)  {
         m_datalog_level = keDatalogNone;
      }
      else if (strcmp(datalog_level, "ALL") == 0)  {
         m_datalog_level = keDatalogAll;
      }
      else if (strcmp(datalog_level, "FAIL") == 0)  {
            m_datalog_level = keDatalogFail;
      }
      else if (strcmp(datalog_level, "PASS") == 0)  {
            m_datalog_level = keDatalogPass;
      }
   }

   if(!DiagSupportLib::GetCharParameter ("STRESS_TEST_WEIGHT", chTemp )){
	  chTemp = "";
   }
   m_s_stress_test_weight = chTemp;
   if ((m_s_stress_test_weight.c_str() == 0) || (m_s_stress_test_weight == ""))  {
       //m_scan_bus_width = 2;//Looks like it's misprint!!!
	   m_stress_test_weight = 2;
   }
   else  {
       m_stress_test_weight = strtol(m_s_stress_test_weight.c_str(), 0, 10);
       if (m_stress_test_weight == 0) m_stress_test_weight = 1;
   }
   m_stress_total_cycles =
                   num_para_prescan + num_para_postscan +
                   NUM_SCAN_ERROR_INJECT * m_stress_test_weight *
                   (STRESS_SCAN_CYCLE_COUNT + 2 + STRESS_PARA_CYCLE_COUNT);

   if(!DiagSupportLib::GetCharParameter ("NUM_PARA_PRESCAN", chTemp )){
	  chTemp = "";
   }
   m_s_para_prescan = chTemp;
   if ((m_s_para_prescan.c_str() == 0) || (m_s_para_prescan == ""))  {
       num_para_prescan = 20;
   }
   else  {
       num_para_prescan = strtol(m_s_para_prescan.c_str(), 0, 10);
   }

   if(!DiagSupportLib::GetCharParameter ("NUM_PARA_POSTSCAN", chTemp )){
	  chTemp = "";
   }
   m_s_para_postscan = chTemp;
   if ((m_s_para_postscan.c_str() == 0) || (m_s_para_postscan == ""))  {
       num_para_postscan = 10;
   }
   else  {
       num_para_postscan = strtol(m_s_para_postscan.c_str(), 0, 10);
   }

   if(!DiagSupportLib::GetCharParameter ("BUS_WIDTH", chTemp )){
	  chTemp = "";
   }
   m_s_scan_bus_width = chTemp;
#  if (SUPPORT_32_SCAN_CHAIN)
   if ((m_s_scan_bus_width.c_str() == 0) || (m_s_scan_bus_width == ""))  {
       //********************************************************************
       //* default is set to max value.
       //********************************************************************
       m_scan_bus_width = MAX_SCAN_BUS_WIDTH;
   }
   else  {
       m_scan_bus_width = strtol(m_s_scan_bus_width.c_str(), 0, 10);
       if (m_scan_bus_width > MAX_SCAN_BUS_WIDTH) {
           m_scan_bus_width = MAX_SCAN_BUS_WIDTH;
       }
   }
#  else // SUPPORT_32_SCAN_CHAIN
   if ((m_s_scan_bus_width == 0) || (m_s_scan_bus_width == ""))  {
       //********************************************************************
       //* default is set to max value.
       //********************************************************************
       m_scan_bus_width = 8;
   }
   else  {
       m_scan_bus_width = strtol(m_s_scan_bus_width, 0, 10);
       if (m_scan_bus_width > 8) {
           m_scan_bus_width = 8;
       }
   }
#  endif  // SUPPORT_32_SCAN_CHAIN

   for (n = 0; n < MAX_SCAN_BUS_WIDTH; n++) {
        sprintf(temp, "SCAN_CHAN_%d", n);
        if(!DiagSupportLib::GetCharParameter(temp, chTemp )){
		   chTemp = "";
		}
        m_s_scan_chan_map = chTemp;
        if ((m_s_scan_chan_map.c_str() == 0) || (m_s_scan_chan_map == ""))  {
            m_scan_bus_chan_map[n] = 999;
        }
        else  {
            m_scan_bus_chan_map[n] = strtol(m_s_scan_chan_map.c_str(), 0, 10);
        }
   }

   if(!DiagSupportLib::GetCharParameter ("NUM_VECTORS_FUNCTIONAL", chTemp )){
	  chTemp = "";
   }
   m_s_num_vectors = chTemp;
   if ((m_s_num_vectors.c_str() == 0) || (m_s_num_vectors == ""))  {
       m_num_vectors_functional = 8192;
   }
   else  {
       //********************************************************************
       //* convert num vectors string to integer, and assume the value is
       //* decimal.
       //********************************************************************
       m_num_vectors_functional = strtol(m_s_num_vectors.c_str(), 0, 16);
   }

   if(!DiagSupportLib::GetCharParameter ("START_ADDR", chTemp )){
	  chTemp = "";
   }
   m_s_start_addr = chTemp;
   if ((m_s_start_addr.c_str() == 0) || (m_s_start_addr == ""))  {
       m_start_address = 0;
   }
   else  {
       //********************************************************************
       //* convert address string to integer, and assume the value is hex.
       //********************************************************************
       m_start_address = strtol(m_s_start_addr.c_str(), 0, 16);
   }

#  if (SUPPORT_32_SCAN_CHAIN)
   if(!DiagSupportLib::GetCharParameter ("SCAN_OFFSET", chTemp )){
	  chTemp = "";
   }
   m_s_scan_offset = chTemp;
   if ((m_s_scan_offset.c_str() == 0) || (m_s_scan_offset == ""))  {
       m_offset_scan_addr = 0;
   }
   else  {
       //********************************************************************
       //* convert start offset to integer, and assume the value is hex.
       //********************************************************************
       m_offset_scan_addr = strtol(m_s_scan_offset.c_str(), 0, 16);
       if (m_offset_scan_addr > 71) {
           m_offset_scan_addr = 71;
       }
   }
#  endif  // SUPPORT_32_SCAN_CHAIN

   if(!DiagSupportLib::GetCharParameter ("ADDR_INC", chTemp )){
	  chTemp = "";
   }
   m_s_addr_inc = chTemp;
   if ((m_s_addr_inc.c_str() == 0) || (m_s_addr_inc == ""))  {
       m_address_increment = 0;
   }
   else  {
       m_address_increment = strtol(m_s_addr_inc.c_str(), 0, 16);
   }

   if(!DiagSupportLib::GetCharParameter ("INIT", chTemp )){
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
   if(!DiagSupportLib::GetCharParameter("PERIOD", chTemp )){
	  chTemp = "";
   }
   m_s_period = chTemp;
   if ((m_s_period.c_str() == 0) || (m_s_period == ""))  {
       setPeriod((unsigned int) default_period);
   }
   else  {
       //********************************************************************
       //* convert period string to integer, and assume the value is hex.
       //********************************************************************
       setPeriod((unsigned int) strtol(m_s_period.c_str(), 0, 16));
   }

   if(!DiagSupportLib::GetCharParameter ( "PERIOD_DECR", chTemp )){
	  chTemp = "";
   }
   m_s_period_decr = chTemp;
   if ((m_s_period_decr.c_str() == 0) || (m_s_period_decr == ""))  {
       //********************************************************************
       //* default is not to do any auto-decrement.
       //********************************************************************
       m_period_decr = ((unsigned int) 0);
   }
   else  {
       //********************************************************************
       //* convert auto-decr string to integer, and assume the value is hex.
       //********************************************************************
       m_period_decr = ((unsigned int) strtol(m_s_period_decr.c_str(), 0, 16));
   }

   //***********************************************************************
   //* Calculate default sleep interval for use in simulation runs.
   //* It depends on the number of channels being simulated.
   //***********************************************************************
   m_sleep_interval = ((n_board_chnl / 8) + 1) * 2;

} // end CSCScanDiag::UpdateCharParams


//****************************************************************************
//*
//****************************************************************************
void
CSCScanDiag::setBoardOffset(unsigned int offset)
{

   m_boardOffset = offset;

} // end CSCScanDiag::setBoardOffset

//****************************************************************************
//*
//****************************************************************************
unsigned int
CSCScanDiag::getBoardOffset(void)
{

   return(m_boardOffset);

} // end CSCScanDiag::getBoardOffset

//****************************************************************************
//*
//****************************************************************************
int
CSCScanDiag::ScanDiag_init(
 unsigned int   slot,
 unsigned int   slice
)
{

   csc::UINT32  mcRev;

   ///<SPR_128061> Is "UpdateCharParams" call necessary?
   // getEnvir();
   UpdateCharParams();
   ///</SPR_128061>

   //*************************************************************************
   //* Which instrument (device) to test?  Loop through all boards
   //* in the testhead, and test those which are Dpin96 type.
   //*************************************************************************

   CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
   CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
   for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
	if (itr->second.get_m_instrumentType() == csc::keInstrumentType_DPin96)  {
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
               /*sout << "n_board_chnl=" << n_board_chnl << " n_omni="
                                                        << n_omni << endl;
               m_DCInterface->LogMessage(1,sout);*/

               chk_pg_1brd_offset_cd_vplist_init(getBoardOffset());

               pDPIN96->readPageDPIN96Reg(dpin96::Page_MemCtrl_0, A_MC_REV, mcRev);
				/*sprintf(m_speBuf, "--     Firmware Rev 0x%08x", mcRev);
				m_DCInterface->m_dlog->DLogSubtitle( m_speBuf );*/

               //checkFirmware();

               break;
           }
       }
   }

#  if (SUPPORT_32_SCAN_CHAIN)
   findMaxBusWidth();
   if (m_scan_bus_width > m_max_bus_width) {
       m_scan_bus_width = m_max_bus_width;
   }
#  endif

   return 0;

} // end CSCScanDiag::ScanDiag_init

//****************************************************************************
//*
//****************************************************************************
void
CSCScanDiag::ScanDiag_cleanup()
{
   // copied from PateDiag.h
   const csc::UINT32  PATE_DR_MODE_0_1                    = 0xC0;
   const csc::UINT32  PATE_SEL_RT_EN_1_CPU_MODE           = 0x8;
   const csc::UINT32  PATE_CPU_EN_0_ENABLE                = 0xC;
   const csc::UINT32  PATE_FAST_HIZ_EN_1                  = 0xC0;

   chk_pg_cd_vplist_free();

   // Enable Venus driver outputs, and drive 0.0V via VTT.  We need to leave
   // the drivers in this state when diags & cal exit, to help protect against
   // ESD.
   {
      // 1.  Set Driver mode to 1 (3-level driver with no HiZ).
      pDPIN96->loadPateDataByBrdAll( A_PE_DRV_CNTL, PATE_DR_MODE_0_1);
      // 2.  Select CPU control of driver enable / disable.
      pDPIN96->loadPateDataByBrdAll( A_PE_DRV_CNTL, PATE_SEL_RT_EN_1_CPU_MODE);
      // 3.  Set CPU control value to "enable".
      pDPIN96->loadPateDataByBrdAll( A_PE_CPU_FORCE, PATE_CPU_EN_0_ENABLE);
      // 0x2000 = 0V on the VR1 range.  -1.0 <= V <= +8.0
      pDPIN96->loadPateDataByBrdAll( A_PE_LVL_VTT, 0x2000);
      // 4.  Enable fast HiZ mode.
      pDPIN96->loadPateDataByBrdAll( A_PE_DRV_CFG, PATE_FAST_HIZ_EN_1);
   }


   delete pDPIN96;
   pDPIN96 = 0;
   pRT     = 0;
} // end CSCScanDiag::ScanDiag_cleanup


//****************************************************************************
//* Reset the memory controller, and init DRAM.
//* Gerald says we need to do this once per process,
//* or perhaps once per power-up.
//****************************************************************************
void
CSCScanDiag::scan_init(csc::UINT32 pageData)
{

   static bool    first_time  = true;

   //*************************************************************************
   // There are two "first-time" flags:  one for MCFPGA0,
   // and other for MCFPGA1.
   //*************************************************************************
   /*static bool    dm_init_first_time[MAX_BOARDS * 2] = {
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

   //*************************************************************************
   //* convert the MC pageData (a 5-bit field) into a
   //* 1-bit number used to index the "first_time" array.
   //*************************************************************************
   int pageDataModulo2 = pageData - dpin96::Page_MemCtrl_0;

   //*************************************************************************
   //* if (dm_init_first_time[pageDataModulo2] == true)
   //*************************************************************************
   /*sout << "Now doing MC init for VMC " << endl;
   m_DCInterface->LogMessage(1,sout);*/

   //*************************************************************************
   //* Andy says that VMC_RST is currently a no-op.  2006-FEB-03.
   //*************************************************************************
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_RST, 1);
   //dm_init_first_time[pageDataModulo2] = false;

   //*************************************************************************
   //* do not poll MC_DM_STAT, just wait 10 usec, per Dennis Meyer, 2005-04-27
   //*************************************************************************
   CSCUtilImpl::DMD_wait(10.0E-06);

} // end CSCScanDiag::scan_init

//**************************************************************************
//* Check to see if a pattern is running in Omni.
//* This checks a single omni only!
//**************************************************************************
int
CSCScanDiag::check_pg_busy(unsigned int pageData, unsigned int timeout)
{

   csc::UINT32            pgStatus;
   const unsigned int     PG_BUSY         = 1;

   if ((n_board_chnl <= 48)  && (pageData == dpin96::Page_Omni_1))  {
       return(0);
   }

   CSCTesterMode *        tmode           = CSCTesterMode::getInstance();

   pgStatus = PG_BUSY;
   while ((pgStatus == PG_BUSY) && (timeout > 0))  {
       pDPIN96->readPageDPIN96Reg(pageData, A_PG_STAT, pgStatus);
       // sout << "." ;
       if (tmode->getTesterMode() == csc::keSimulation)  {
           //****************************************************************
           //* This is a work-around for a timing problem in simulation:
           //* the reset/init firmware logic takes too long to complete.
           //* In hardware, it's faster than the CPU, but in simulation,
           //* it's much slower.
           //****************************************************************
           sleep(m_sleep_interval);
       }
       else {
           PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1000);
           // MicroSecDelay::wait(1000);
       }

       timeout--;
   }
   // sout << endl;

   if (timeout == 0)  {
       m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, "", "Warning:  timeout occurred in check_PG_busy()!");
       //cerr << "Warning:  timeout occurred in check_PG_busy()!" << endl;
       return (1);
   }

   return(0);

} // end CSCScanDiag::check_pg_busy


//****************************************************************************
//* Check the status of the main DPIN96 instruction FIFO.
//* It is 512 words (instructions) deep, but here we will
//* pause if the (current) depth exceeds 8 words.
//****************************************************************************
int
CSCScanDiag::check_bi_fifo_busy(unsigned int timeout)
{

   csc::UINT32                fifoDepth;
   const unsigned int         MAX_DEPTH = 1;
   CSCMessageDriverInterface *p_msgDvr;
   CSCTesterMode  *           tmode;

   p_msgDvr = CSCMessageDriverInterface::getInstance();
   tmode    = CSCTesterMode::getInstance();

   if (tmode->getTesterMode() == csc::keSimulation)  {
       //*********************************************************************
       //* BI registers not available in simulation --
       //* I guess we'll just assume that the FIFO is not full.
       //*********************************************************************
       return(0);
   }

   fifoDepth = 9999;
   while ((fifoDepth > MAX_DEPTH) && (timeout > 0))  {
       int      slot   = pDPIN96->getSlot();

       fifoDepth = p_msgDvr->readData(slot, A_BI_FF_DPTH);
       // sout << "." ;
       PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 10);
       // CSCUtilImpl::DMD_wait(10.0E-06);
       timeout--;
   }
   // sout << endl;

   if (timeout == 0)  {
       cerr << "Warning:  timeout occurred in check_bi_fifo_busy()!" << endl;
       return (-1);
   }

   return(0);

} // end CSCScanDiag::check_bi_fifo_busy


//****************************************************************************
//*
//****************************************************************************
void
CSCScanDiag::increment_VLC_addr(csc::UINT32 pageData, csc::UINT32 offset)
{

   if ((offset % NUM_WORDS_PER_VECT) == (NUM_WORDS_PER_VECT - 1))  {
       //*********************************************************************
       //* Increment the vector memory pointer.
       //*********************************************************************
       pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x400);
       //*********************************************************************
       //* CSCUtilImpl::DMD_wait(delay);
       //* check_bi_fifo_busy(timeout);
       //*********************************************************************
   }

} // end CSCScanDiag::increment_VLC_addr


//****************************************************************************
//* Return value:  true = busy or timeout occurred.
//*                false = not busy.
//****************************************************************************
bool
CSCScanDiag::check_VLD_busy(unsigned int page, unsigned int csr_timeout)
{

   csc::UINT32    csr_busy = 0xffffffff;

   if ((page & 0x3) == 0x03) {
       //*********************************************************************
       // broadcast read not allowed.
       //*********************************************************************
       page = (page & 0xC) | 0;
   }
   while (((csr_busy & 0x3000000) != 0) && (csr_timeout > 0)) {
       pDPIN96->readPageDPIN96Reg(page, A_VMC_VLC_CSR, csr_busy);
       csr_timeout--;
   }
   if (csr_timeout == 0) {
       sout << "Warning:  timeout while setting VMC_VLD_PTR!" << endl;
       m_DCInterface->LogMessage(1,sout);
       //*********************************************************************
       //* Page 0x4 = IC0
       //* Reset all functions except global -- we don't want to reset MCFPGA.
       //*********************************************************************
       return(true);
   }
   return(false);

} // end CSCScanDiag::check_VLD_busy


//*************************************************************************
//* Set up the minimum necessities in history RAM for purposes
//* of running the MC to OMNI transfer test:
//*     - Clear history RAM
//*     - Log all vectors / cycles
//*************************************************************************
void
CSCScanDiag::setup_history_ram(csc::UINT32 pageData, int brdOffset)
{

   const int      HISTORY_RAM_DEPTH = S_PG_HST_RAM_ALL;
   unsigned int   section           = pDPIN96->convertPageToSection(pageData);
   UINT64         arm_val[1]        = {0xFFFFFFFF};

   //***********************************************************************
   //* clear history RAM data.  The PG_HST_RAM_ALL register will write
   //* to the full width of history RAM at a given address.
   //***********************************************************************
   for (int i=0; i<HISTORY_RAM_DEPTH; i++) {
       m_histCycCnt[i] = 0;
   }
   pRT->w_rt_hist_clear(section);

#  if 0 & defined(DEBUG_MODE)
   sout << " setup_history_ram " << endl;
   m_DCInterface->LogMessage(1,sout);
#  endif

   //***********************************************************************
   //* Disable all triggers, and arm on refresh counter (the least
   //* likely to occur).
   //***********************************************************************
   pRT->w_rt_hist_set_arm_en( section, RT_HIST_ARM_REF,  RT_HIST_ARM_REF);
   pRT->w_rt_hist_set_arm_val(section, RT_HIST_ARM_REF,  arm_val);
   pRT->w_rt_hist_set_trig_en(section, RT_HIST_TRIG_ALL, 0);

   //***********************************************************************
   //* Capture first 64 (actually, 63) cycles.
   //***********************************************************************
   pRT->w_K2write(section, R_PG_ARM_MOD,  1);
   pRT->w_K2write(section, R_PG_TRIG_MOD, 1);

   //***********************************************************************
   //* Disable static stop on fail
   //***********************************************************************
   pRT->w_rt_pg_set_stop_on_fail(section, FALSE);

   //***********************************************************************
   //* Log fails only.
   //***********************************************************************
   pRT->w_K2write(section, R_PG_HST_MOD_SOF, 1);

   //***********************************************************************
   //* Log according to ignore URAM STV bit.
   //***********************************************************************
   pRT->w_K2write(section, R_PG_HST_MOD_STV, 1);

   //***********************************************************************
   //* Store up to 63 records in history RAM (the max?).
   //***********************************************************************
   pRT->w_rt_hist_set_cyc_ctr(OMNI, 63);

   //***********************************************************************
   //* set starting location for capture.
   //***********************************************************************
   pRT->w_K2write(section, R_PG_HST_ADD, 0);

   //***********************************************************************
   //* Use glitch registers to store expect data, for all 4 edges.
   //***********************************************************************
   for (int i=0+(brdOffset*96); i<(n_board_chnl+(brdOffset*96)); i++)  {
       //*******************************************************************
       //* The given section (omni) only contains 48 registers, but
       //* if VP RAM is initialized properly, the other 48 iterations
       //* of this loop will be ignored (i.e. write to NULL channels).
       //*******************************************************************
       pRT->w_rt_vp_set_vp(i);
       pRT->w_K2write(section, R_TG_HST_MOD, 0xF);
       pRT->w_rt_vp_set_vp(RT_VP_NULL);
   }

} // end CSCScanDiag::setup_history_ram


//**************************************************************************
//* Program Omni timeset ram (TG_TS_RAM) -- this version uses RTlib functions
//**************************************************************************
void CSCScanDiag::setup_tset(csc::UINT32 pageData, csc_rt::UINT *vplist)
{

   const int      numChannels = vplist[0];
   int            i;
   csc_rt::UINT * t1          = new csc_rt::UINT[numChannels];
   csc_rt::UINT * t2          = new csc_rt::UINT[numChannels];
   csc_rt::UINT * t3          = new csc_rt::UINT[numChannels];
   csc_rt::UINT * t4          = new csc_rt::UINT[numChannels];
   unsigned int   section     = pDPIN96->convertPageToSection(pageData);

#  if 0 & defined(DEBUG_MODE)
   sout << " setup_tset_rt " << endl;
   m_DCInterface->LogMessage(1,sout);
#  endif

   //***********************************************************************
   //* Initialize the Cal RAM to all the same value (20 nsec).
   //* This may screw things up when we actually start using
   //* calibrated values.
   //***********************************************************************
   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   for (int i=0; i<512; i++)  {
       pRT->w_K2writeOffset(section, R_TG_CAL_RAM, i, 0x400);
   }
   pRT->w_rt_vp_set_vp(RT_VP_NULL);

   //***********************************************************************
   //* We want the same timing on all channels.
   //* Timing is expressed in Kalos units of 1 picosec.
   //*
   //* Tip from Emil:  Until we have working AC cal,
   //* use edge times that are multiples of 2.5 nsec.
   //*
   //* Tip from Ted:  do not place two edges at the same time,
   //* even if one of them is disabled.  Also, don't place
   //* edges at 0.0 (BOC), for reasons too complicated to
   //* explain here.
   //***********************************************************************
   for (i=0; i<numChannels; i++)  {
       t1[i] =     0;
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

} // end void CSCScanDiag::setup_tset

//****************************************************************************
//* Program PATE V100 pin electronics
//****************************************************************************
void
CSCScanDiag::setup_pe(csc::UINT32 pageData, csc::UINT32 channels)
{

   const double   range    = 8.0;
   const double   vih      = 5.0;
   const double   vil      = 0.0;
   const double   voh      = 3.5;
   const double   vol      = 1.5;

   unsigned int   section  = pDPIN96->convertPageToSection(pageData);
   int            nullPins = dpin96::IC_VPM_SYS_NULL;

#  if 0 & defined(DEBUG_MODE)
   sout << " setup_pe " << endl;
   m_DCInterface->LogMessage(1,sout);
#  endif

   //*************************************************************************
   //* Set channel reg to point to all channels entry of VPM.
   //* pDPIN96->writePageDPIN96Reg(pageData, A_IC_CH_REG, channels);
   //*************************************************************************
   check_bi_fifo_busy(10);
   pRT->w_K2write(section, R_IC_CH_REG, channels);

   pDPIN96->setVIH( channels, range, vih );
   pDPIN96->setVIL( channels, range, vil );
   pDPIN96->setVOH( channels, range, voh );
   pDPIN96->setVOL( channels, range, vol );
   pDPIN96->disableVClamp( channels );
   for(int ch=0;ch<n_board_chnl;ch++){
       pDPIN96->loadPateDataByPin( ch, A_PE_DRV_CNTL, 0xF );
   }

   pDPIN96->driverEnable(channels);

   pRT->w_rt_vp_set_vp(RT_VP_NULL);
   pRT->w_K2write(section, R_IC_CH_REG, nullPins);

} // end CSCScanDiag::setup_pe


//****************************************************************************
//* Program Omni format ram (TG_FS_RAM) -- this version uses RTlib functions
//****************************************************************************
void
CSCScanDiag::setup_fset(csc::UINT32 pageData, csc_rt::UINT *vplist)
{

   const int numChannels = vplist[0];
   int       i;
   RtTgFmt * f1          = new RtTgFmt[numChannels];
   RtTgFmt * f2          = new RtTgFmt[numChannels];
   RtTgFmt * f3          = new RtTgFmt[numChannels];
   RtTgFmt * f4          = new RtTgFmt[numChannels];

#  if 0 & defined(DEBUG_MODE)
   sout << " setup_fset " << endl;
   m_DCInterface->LogMessage(1,sout);
#  endif

   //*************************************************************************
   //* Using examples from Table 2 of the DPIN96 timing SRS, program
   //* edges 1 to DIS_EDGE.
   //* Program edge 2 and 3 to G2L  (drv low unconditional, in RZ format)
   //* Program edge 4 to ELVN_MLVO  (expect data = dataport N, mask bit =
   //*     dataport O)
   //*************************************************************************

   for (i=0; i<numChannels; i++)  {
       f1[i] = (RtTgFmt) RT_FMT_DIS_EDGE;
       f2[i] = RT_FMT_DL;
       f3[i] = RT_FMT_DL;
       f4[i] = RT_FMT_ELVN_MLO;
   }

   //*************************************************************************
   //* FSET 0
   //*************************************************************************
   for (int i=0; i<1; i++)  {
       pRT->w_rt_tg_set_f1(vplist, i, f1);
       pRT->w_rt_tg_set_f2(vplist, i, f2);
       pRT->w_rt_tg_set_f3(vplist, i, f3);
       pRT->w_rt_tg_set_f4(vplist, i, f4);
   }

   //*************************************************************************
   //* FSET 1
   //*************************************************************************
   for (i=0; i<numChannels; i++)  {
       //*********************************************************************
       //* For this format set, change edge 2 to DH.  In effect,
       //* it's drive high unconditional, in RZ format.
       //*********************************************************************
       f2[i] = RT_FMT_DH;
       f3[i] = RT_FMT_DL;
   }
   for (int i=1; i<NUM_EDGE_SET; i++)  {
       pRT->w_rt_tg_set_f1(vplist, i, f1);
       pRT->w_rt_tg_set_f2(vplist, i, f2);
       pRT->w_rt_tg_set_f3(vplist, i, f3);
       pRT->w_rt_tg_set_f4(vplist, i, f4);
   }

   //*************************************************************************
   //* pDPIN96->enableComparator(channels);
   //*************************************************************************

   delete [] f1;
   delete [] f2;
   delete [] f3;
   delete [] f4;

} // end CSCScanDiag::setup_fset


//****************************************************************************
//* Two flavors of period accessors:  one for raw integer bit
//* values, and another for user-friendly floating point
//* In order to overload getPeriod, I had to make the function
//* arguments unique; hence the return value that is returned
//* as a reference (double& per).
//****************************************************************************
void
CSCScanDiag::setPeriod(unsigned int p)
{

   m_period = p;

} // end CSCScanDiag::setPeriod

//****************************************************************************
//*
//****************************************************************************
unsigned
int CSCScanDiag::getPeriod(unsigned int& per)
{

   per = m_period;

   return(per);

} // end CSCScanDiag::getPeriod

//****************************************************************************
//*
//****************************************************************************
double
CSCScanDiag::getPeriod(double& per)
{

   per = (double) (m_period * (double) RtActivePeriod::Instance()->getActivePeriodLSB());

   return(per);

} // end CSCScanDiag::getPeriod

//****************************************************************************
//*
//****************************************************************************
void
CSCScanDiag::setup_period_ram(csc::UINT32 pageData)
{

   unsigned int nPeriod;
   unsigned int nPeriodVerify;
   unsigned int section           = pDPIN96->convertPageToSection(pageData);

#  if 0 & defined(DEBUG_MODE)
   sout << " setup_period_ram " << endl;
   m_DCInterface->LogMessage(1,sout);
#  endif

   //*************************************************************************
   // First clear all period RAM data.
   //for (int i=0; i<PERIOD_RAM_DEPTH; i++)
   //*************************************************************************
   for (int i=0; i<5; i++) {
       pRT->w_K2writeOffset(section, R_TG_PER_RAM, i, 0);
       check_bi_fifo_busy(10);
   }

   //*************************************************************************
   //* Now set periods 0 and 1 to the specified value.
   //* Present fail (PF) capture mode requires a period > 380 nsec for one
   //* omni, or 680 nsec for two omni operation.
   //*************************************************************************
   getPeriod(cd_period);  // floating point period value
   getPeriod(nPeriod);    // same period value, but integer hardware format
   /*sout << " period value = " << cd_period << " seconds, or "
                          << (cd_period / 1.0E-09) << " nsec." << endl;
   m_DCInterface->LogMessage(1,sout);*/
   pRT->w_K2writeOffset(section, R_TG_PER_RAM, 0, nPeriod);
   pRT->w_K2writeOffset(section, R_TG_PER_RAM, 1, nPeriod);
   nPeriodVerify = pRT->w_K2readOffset(section, R_TG_PER_RAM, 0);
   if (nPeriodVerify != nPeriod)  {
       sout << "Period readback != programmed value!!!  "
                          << (nPeriodVerify * RtActivePeriod::Instance()->getActivePeriodLSB()) << endl;
       m_DCInterface->LogMessage(1,sout);
   }

   //*************************************************************************
   //* Auto-decrement for the next run (i.e. for next pattern burst).
   //* We decrement (rather than increment), so our diagnostics can
   //* start with the easier (slower) periods first, and then gradually
   //* run faster.
   //*************************************************************************
   nPeriod -= m_period_decr;
   setPeriod(nPeriod);

} // end CSCScanDiag::setup_period_ram


//*************************************************************************
//* Load the URAM program for diags -- using RT lib functions.
//*************************************************************************
void
CSCScanDiag::setup_uram(
 csc::UINT32    pageData,
 int            startAddr,
 csc::UINT32    cycCount,
 csc::UINT32    stopAddr,
 bool           ecr_en
)
{

   char           buf[1024];
   const int      loadAddr        = 0;          // URAM data load address

#  if 0 & defined(DEBUG_MODE)
   sout << " setup_uram_rt " << endl;
   m_DCInterface->LogMessage(1,sout);
#  endif

   pRT->w_rt_asm_init(TRUE);

   sprintf(buf, "0:   lrp=1 ld@boc rpt no_cyc fca_rst fcb_rst");
   pRT->w_rt_asm_uram(buf);

   //********************************************************************
   //* Starting with MCFPGA rev "C" firmware, bit D31 of PG_URAM9 tells
   //* the MCFPGA to jump to the specified vec mem address.
   //* D31 == 0 means continue (increment)
   //* D31 == 1 means branch to the address specified in D0:23.
   //********************************************************************
   startAddr |= 0x80000000;

   sprintf(buf, "1:   next if [lv]  lvmstart=%u lvmcount=%u ",
                                (unsigned int) startAddr, cycCount);
   strcat(buf,  "eset=0  stv lcnt lvm fca_en fcb_en  ");
   if (ecr_en == true)  {
       //*****************************************************************
       //* Enable external capture ram (aka deep capture memory).
       //*****************************************************************
       strcat(buf,  "ecr  ");
   }
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, "2:   lrp=1 rpt no_cyc stop " );
   if (ecr_en == true)  {
       //*****************************************************************
       //* Enable external capture ram (aka deep capture memory).
       //*****************************************************************
       strcat(buf,  "ecr  ");
   }
   pRT->w_rt_asm_uram(buf);

   unsigned int   section = pDPIN96->convertPageToSection(pageData);
   int            status  = pRT->w_rt_asm_load(section, loadAddr);

   if (status == ERROR)  {
       sout << endl << "Error:  URAM assemble/load error," << __FILE__ <<
                                ", " << __LINE__ << endl << endl;
       m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
   }

   //************************************************************************
   //* Set pattern starting location
   //************************************************************************
   pRT->w_K2write(section, R_PG_URAM_ADD, loadAddr);

} // end CSCScanDiag::setup_uram

//****************************************************************************
//*
//****************************************************************************
void
CSCScanDiag::scan_channel_data_restore(csc::UINT32    pageData,
                                       csc::UINT32    bus_width,
                                       unsigned int * expectFailCount)
{

   unsigned int           i;
   unsigned int           n;
   unsigned int           line;
   //unsigned int           loc;
   unsigned int           faddr;
   unsigned int           word_pattern;
   const unsigned int     wordsPerVector  = NUM_WORDS_PER_VECT;

   for (int i = 0; i < 48; i++) {
       expectFailCount[i] = 0;
   }

   for (i = 0; i < NUM_SCAN_ERROR_INJECT; i++)  {
       if (m_histCycCnt[i] != 0) {
           n = m_histCycCnt[i] - num_para_prescan
                                   + m_offset_scan_addr;
           m_histCycCnt[i] = 0;

           line  = n / 72;
           //loc   = n % 72;
           faddr = line * bus_width + m_start_scan_addr;
           line  = i % bus_width;

           setVectorAddress(pageData, faddr + line);

           for (unsigned int j = 0; j < (wordsPerVector); j++)  {
               word_pattern = 0;
               if (j == 0) {
                   writeDramWord(pageData, j, word_pattern | line);
               }
               else {
                   writeDramWord(pageData, j, word_pattern);
               }
           }
           flushVLCtoDram(pageData);

       }
   }

} // end CSCScanDiag::scan_channel_data_restore

//****************************************************************************
//*
//****************************************************************************
void
CSCScanDiag::scan_inject_faults_basic(
   csc::UINT32          pageData,
   csc::UINT32          count,
   csc::UINT32          bus_width,
   csc::UINT32 *        expectLFSR,
   unsigned int *       expectFailCount,
   unsigned int         gap
)
{

   unsigned int           i;
   unsigned int           j;
   unsigned int           jump;

   unsigned int           base0_offset;
#  if (SUPPORT_32_SCAN_CHAIN)
   unsigned int           baseN_offset;
#  endif
   unsigned int           failCycle      = 0;

   const unsigned int     wordsPerVector = NUM_WORDS_PER_VECT;

   //*************************************************************************
   // bitStream is used to calculate the LFSR expect value.
   //*************************************************************************
   unsigned int           numbits        = count + 100;
   //*************************************************************************
   //* The extra space declared is used to those pins without fault injection
   //*************************************************************************
   csc_rt::RT_BIT *       bitStream[MAX_SCAN_BUS_WIDTH + 1];

   for (i = 0; i < MAX_SCAN_BUS_WIDTH + 1; i++) {
       bitStream[i] = new csc_rt::RT_BIT[numbits];
       for (j = 0; j < numbits; j++)  {
           bitStream[i][j] = 0;
       }
   }

#  if (ENABLE_BASIC_FAULT_INJECT)
   base0_offset = 0;

   jump = (count-num_para_prescan-num_para_postscan) / gap;
   if (jump > 1) jump -= 1;

   for (i = 1; i <= NUM_SCAN_ERROR_INJECT; i++)  {
       unsigned int       line;
       unsigned int       loc;
       unsigned int       faddr;
       unsigned int       bit_of_line;
       unsigned int       bit_of_word;
       unsigned int       word_of_line;
       unsigned int       word_pattern;

       if (i == NUM_SCAN_ERROR_INJECT) {
          //***************************************************************
          //* This is a boundary condition checking.
          //***************************************************************
          base0_offset = count - num_para_prescan -
                                 num_para_postscan + 2;
          sout << "If the test fails on cycle "
               << base0_offset + num_para_prescan
               << ", the scan vector is over run." << endl;
       }
       else {
          base0_offset += jump;
       }

       line  = base0_offset / 72;
       loc   = base0_offset % 72;
#      if (!SUPPORT_32_SCAN_CHAIN)
       faddr = line * bus_width + m_start_scan_addr;
#      endif

       line  = (i - 1) % bus_width;

       if (i != NUM_SCAN_ERROR_INJECT) {
          expectFailCount[m_scan_bus_chan_map[line]] += 1;
          bitStream[line][base0_offset + num_para_prescan] = 1;

          if (failCycle < HISTORY_RAM_DEPTH) {
              m_histCycCnt[failCycle++] = base0_offset +
                                        num_para_prescan;
          }
       }

#      if 0 & defined(DEBUG_MODE)
       sout << "Loading fail vector at address "
            << base0_offset + num_para_prescan
            << " Pin " << m_scan_bus_chan_map[line] << endl;
       m_DCInterface->LogMessage(1,sout);
       m_DCInterface->CheckState();
#      endif

#      if (SUPPORT_32_SCAN_CHAIN)
       baseN_offset = base0_offset + m_offset_scan_addr;
       if (baseN_offset > count)  {
           break;
       }

       line  = baseN_offset / 72;
       loc   = baseN_offset % 72;
       faddr = line * bus_width + m_start_scan_addr;
       line  = (i - 1) % bus_width;
#      endif // SUPPORT_32_SCAN_CHAIN

       //********************************************************************
       //* Set DRAM start address & flush to DRAM
       //* Since we try to set drive low and compare hi, the center bit of the
       //* three bits pin data should be set, the extra 1 added in the
       //* following calculation are used to reflect that particular bit.
       //*
       //* Scan data format:
       //*
       //*  bit                                                 bit
       //*  223                                                  0
       //*   |                                                   |
       //*   V                                                   V
       //* | XXX | XXX |.....| XXX | YYYY | XXX |.....| XXX | ZZZZ |
       //*   vec   vec         vec   scan   vec         vec    Bus
       //*    71    70          36   width   35           0    ID
       //********************************************************************
       setVectorAddress(pageData, faddr + line);

       if (loc > 35) {
           bit_of_line = 3 * loc + 8 + 1;
       }
       else {
           bit_of_line = 3 * loc + 4 + 1;
       }
       word_of_line = bit_of_line / 32;
       bit_of_word  = bit_of_line % 32;

       for (unsigned int j = 0; j < (wordsPerVector); j++)  {
           word_pattern = 0;
           if (j == word_of_line) {
               word_pattern = 1 << bit_of_word;
           }
           if (j == 0) {
               writeDramWord(pageData, j, word_pattern | line);
           }
           else {
               writeDramWord(pageData, j, word_pattern);
           }
       }
       flushVLCtoDram(pageData);
   }
#  endif  // ENABLE_BASIC_FAULT_INJECT

   for (i = 0; i < MAX_SCAN_BUS_WIDTH + 1; i++) {
       //********************************************************************
       //* Seed has to be reinitialized for each calculation.
       //********************************************************************
       pRT->w_rt_LFSR_init(0);
       expectLFSR[i] = pRT->w_rt_LFSR_calc((csc_rt::UINT) count,
                                                bitStream[i]);
       delete [] bitStream[i];
   }

} // end scan_inject_faults_basic

//****************************************************************************
//* Build in error for evey other scan
//****************************************************************************
void
CSCScanDiag::scan_inject_faults_stress(
   csc::UINT32          pageData,
   csc::UINT32          bus_width,
   csc::UINT32 *        expectLFSR,
   unsigned int *       expectFailCount
)
{

   unsigned int           i;
   unsigned int           j;

   unsigned int           base0_offset;
   unsigned int           failCycle      = 0;

   //*************************************************************************
   // bitStream is used to calculate the LFSR expect value.
   //*************************************************************************
   unsigned int           numbits         = m_stress_total_cycles + 100;
   //*************************************************************************
   //* The extra space declared is used to those pins without fault injection
   //*************************************************************************
   csc_rt::RT_BIT *       bitStream[MAX_SCAN_BUS_WIDTH + 1];

   for (i = 0; i < MAX_SCAN_BUS_WIDTH + 1; i++) {
       bitStream[i] = new csc_rt::RT_BIT[numbits];
       for (j = 0; j < numbits; j++)  {
           bitStream[i][j] = 0;
       }
   }

   base0_offset = 0;

#  if (ENABLE_STRESS_FAULT_INJECT)
   //*************************************************************************
   //* Total scan cycle = STRESS_SCAN_CYCLE_COUNT * NUM_SCAN_ERROR_INJECT * 2
   //*************************************************************************
   typedef csc::UINT32 *      p_ulong;
   csc::UINT32                total;
   csc::UINT32                line;
   p_ulong *                    scan_line;

   total     = (STRESS_SCAN_CYCLE_COUNT + 2) * NUM_SCAN_ERROR_INJECT *
                                        m_stress_test_weight;
   line      = total / 72 + 1;
   line      = line * bus_width;
   scan_line = new p_ulong[line];
   for (i = 0; i < line; i++) {
      scan_line[i] = new csc::UINT32[NUM_WORDS_PER_VECT];
      for (j = 0; j < NUM_WORDS_PER_VECT; j++) {
         if (j == 0) {
             scan_line[i][j] = i % bus_width;
         }
         else {
             scan_line[i][j] = 0;
         }
      }
   }

   base0_offset = 0;
   for (i = 0; i < NUM_SCAN_ERROR_INJECT; i++)  {
       unsigned int       aline;
       unsigned int       loc;
       unsigned int       bus_idx;
       unsigned int       index;
       unsigned int       bit_of_line;
       //unsigned int       bit_of_word;
       unsigned int       word_of_line;

       bus_idx = i % bus_width;
       expectFailCount[m_scan_bus_chan_map[bus_idx]] += 1;
       index   = base0_offset +
                 STRESS_PARA_CYCLE_COUNT * m_stress_test_weight * i +
                 num_para_prescan;
       bitStream[bus_idx][index] = 1;

       if (failCycle < HISTORY_RAM_DEPTH) {
           m_histCycCnt[failCycle++] = index;
       }

#      if 0 & defined(DEBUG_MODE)
       sout << "Loading fail vector at address " << index
            << " Pin " << m_scan_bus_chan_map[bus_idx] << endl;
       m_DCInterface->LogMessage(1,sout);
       m_DCInterface->CheckState();
#      endif

       //********************************************************************
       //* Set DRAM start address & flush to DRAM
       //* Since we try to set drive low and compare hi, the center bit of the
       //* three bits pin data should be set, the extra 1 added in the
       //* following calculation are used to reflect that particular bit.
       //*
       //* Scan data format:
       //*
       //*  bit                                                 bit
       //*  223                                                  0
       //*   |                                                   |
       //*   V                                                   V
       //* | XXX | XXX |.....| XXX | YYYY | XXX |.....| XXX | ZZZZ |
       //*   vec   vec         vec   scan   vec         vec    Bus
       //*    71    70          36   width   35           0    ID
       //********************************************************************

       aline   = base0_offset / 72;
       loc     = base0_offset % 72;
       aline   = aline * bus_width + bus_idx;

       if (loc > 35) {
           bit_of_line = 3 * loc + 8 + 1;
       }
       else {
           bit_of_line = 3 * loc + 4 + 1;
       }
       word_of_line = bit_of_line / 32;
       //bit_of_word  = bit_of_line % 32;

       scan_line[aline][word_of_line] |= (1 << bit_of_line);

       base0_offset += ((STRESS_SCAN_CYCLE_COUNT + 2) * m_stress_test_weight);

       if (base0_offset > total)  {
           break;
       }
   }
   setVectorAddress(pageData, m_start_scan_addr);
   for (i = 0; i < line; i++) {
      for (j = 0; j < NUM_WORDS_PER_VECT; j++) {
          writeDramWord(pageData, j, scan_line[i][j]);
      }
      flushVLCtoDram(pageData);
   }

   for (i = 0; i < line; i++) {
      delete [] scan_line[i];
   }
   delete [] scan_line;
   scan_line = 0;

#  endif        // ENABLE_STRESS_FAULT_INJECT

   for (i = 0; i < MAX_SCAN_BUS_WIDTH + 1; i++) {
       //********************************************************************
       //* Seed has to be reinitialized for each calculation.
       //********************************************************************
       pRT->w_rt_LFSR_init(0);
       expectLFSR[i] = pRT->w_rt_LFSR_calc(
                        (csc_rt::UINT) m_stress_total_cycles, bitStream[i]);
       delete [] bitStream[i];
   }

} // end scan_inject_faults_stress

//****************************************************************************
//* This function loads a binary test pattern (i.e. vector data)
//* into DRAM in the specified DPIN96 board and memory controller.
//* It uses a very low-level approach.
//* This func always uses DRAM macro 0 (SABC) and 3-bit vector
//* width mode.
//****************************************************************************
void
CSCScanDiag::load_test_pattern_basic(
 csc::UINT32    pageData,
 csc::UINT32    start_addr,
 csc::UINT32    count,            // Number of vector to run
 csc::UINT32    bus_width,        // Number of scan chains
 unsigned int * expectFailCount,
 csc::UINT32 *  expectLFSR,
 bool           load_dram
)
{

   unsigned int           i;
   csc::UINT32            width;

   /*sout << " Loading " << dec << count << " vectors to DRAM at addr "
                                        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   scan_init(pageData);

   //*************************************************************************
   //* Write data to DRAM.
   //* First, initialize the entire DRAM area (as specified by count)
   //* to the zero (background) pattern.
   //* Skip the actual loading of DRAM (which can be slow) if the
   //* caller did not request it.
   //*************************************************************************
   if (load_dram == true)  {
       for (i = 0; i < 48; i++) {
   	   expectFailCount[i] = 0;
       }

#      if (SUPPORT_32_SCAN_CHAIN)
       mc_pattern_preparation1(pageData, start_addr,
               num_para_prescan, num_para_postscan,
               count - num_para_prescan - num_para_postscan,
               m_offset_scan_addr, bus_width);
#      else // SUPPORT_32_SCAN_CHAIN
       mc_pattern_preparation1(pageData, start_addr,
               num_para_prescan, num_para_postscan,
               count - num_para_prescan - num_para_postscan,
               bus_width);
#      endif // SUPPORT_32_SCAN_CHAIN

       mc_scan_cleanup_scan_id();

       //*********************************************************************
       //* Setup bus size of scan;
       //*********************************************************************
       switch (bus_width) {
#          if (SUPPORT_32_SCAN_CHAIN)
           case 16:  mc_scan_setup_csr(4); break;
#          endif
           case  8:  mc_scan_setup_csr(3); break;
           case  4:  mc_scan_setup_csr(2); break;
           case  2:  mc_scan_setup_csr(1); break;
           case  1:
           default: mc_scan_setup_csr(0); break;
       }

       //*********************************************************************
       //* Setup the mapping between channel ID and scan bus ID
       //*********************************************************************
       for (width = 0; width < bus_width; width++) {
           mc_scan_setup_chan_id( m_scan_bus_chan_map[width], width, 3);
       }
   }

   //*************************************************************************
   //* Now, store the "failing" vector at selected locations,
   //* namely, at every (2**n) + 1 vector.
   //*************************************************************************
   //sout << showbase << hex ;

} // end CSCScanDiag::load_test_pattern_basic



//****************************************************************************
//* This function loads a binary test pattern (i.e. vector data)
//* into DRAM in the specified DPIN96 board and memory controller.
//* It uses streaming mode to download.
//* This func always uses DRAM macro 0 (SABC) and 3-bit vector
//* width mode.
//****************************************************************************
void
CSCScanDiag::load_test_pattern_streaming(
 csc::UINT32    pageData,
 csc::UINT32    start_addr,
 csc::UINT32    count,            // Number of vector to run
 csc::UINT32    bus_width,        // Number of scan chains
 unsigned int * expectFailCount,
 csc::UINT32 *  expectLFSR,
 bool           load_dram
)
{

   unsigned int           i;
   unsigned int           j;
   csc::UINT32            width;

   unsigned int           failCycle   = 0;

   //***************************************************************
   //* If anyone who wants to change these values, you MUST also
   //* change the images of para_pat_1 and para_pat_3.
   //***************************************************************
   const csc::UINT32    pre_scan    = 3;
   const csc::UINT32    post_scan   = 3;
   const csc::UINT32    extra_space = 2;

   csc::UINT32  dummy;
   csc::UINT32 scan_start_addr;

   csc::UINT32  scan_svs_head;
   csc::UINT32  scan_svb_count;
   csc::UINT32  scan_chain_id[16] = {
        0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
        0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
        0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
        0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
        };
   csc::UINT32  scan_svb_head;
   csc::UINT32  scan_1st_chain[8] = {
        0x00000000, 0x00000004, 0x00000004, 0x00000004,
        0x00000004, 0x00000004, 0x00000004, 0x00000004,
        };
   csc::UINT32  scan_next_chain[8] = {
        0x00000001, 0x00000004, 0x00000004, 0x00000004,
        0x00000004, 0x00000004, 0x00000004, 0x00000004,
        };
   csc::UINT32  scan_last_chain[8] = {
        0x00000002, 0x00000004, 0x00000004, 0x00000004,
        0x00000004, 0x00000004, 0x00000004, 0x00000004,
        };
   csc::UINT32  scan_svb_tail = 0x0000000f;
   csc::UINT32  scan_svs_tail[2] = {
        0x0000000d, 0x00000000,
        };

   csc::UINT32 para_pat_1[] = {
        0xc5c05f14, 0x00000006,
        0x00010216, 0x00000000, 0x00020000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x0bdd0007,
        0x00010216, 0x00000000, 0x00020000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x0bdd0007,
        0x00010216, 0x00000000, 0x00020000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x0bdd0007,
                };

   csc::UINT32 para_pat_2[] = {
        0x03010216, 0x0000001c, 0x00030000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x7adb0007,
                };

   csc::UINT32 para_pat_3[] = {
        0x00010216, 0x00000000, 0x00020000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x50940007,
        0x00010216, 0x00000000, 0x00020000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x50940007,
        0x1f010216, 0x00000001, 0x00020000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0xe5d70007,
        0x00000005, 0x15ac0c5b,
                };

   /*sout << " Loading " << dec << count << " vectors to DRAM at addr "
                                        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   scan_init(pageData);

   //*************************************************************************
   //* Write data to DRAM.
   //* First, initialize the entire DRAM area (as specified by count)
   //* to the zero (background) pattern.
   //* Skip the actual loading of DRAM (which can be slow) if the
   //* caller did not request it.
   //*************************************************************************
   if (load_dram == true) {
   for (i = 0; i < 48; i++) {
        expectFailCount[i] = 0;
   }

   scan_svs_head = 0xc5c0001c | ((bus_width - 1) << 8);
   scan_svb_count = count / 72 + 1;
   for (csc::UINT32 n = 0; n < bus_width; n++) {
      scan_chain_id[n] = 0x00000008 | (n << 8);
   }
   scan_svb_head = 0x0000001e | ((bus_width - 1) << 8);

   //*************************************************************************
   // bitStream is used to calculate the LFSR expect value.
   //*************************************************************************
   unsigned int           numbits        = count + 100;
   //*************************************************************************
   //* The extra space declared is used to those pins without fault injection
   //*************************************************************************
   csc_rt::RT_BIT *       bitStream[MAX_SCAN_BUS_WIDTH + 1];

   for (i = 0; i < MAX_SCAN_BUS_WIDTH + 1; i++) {
       bitStream[i] = new csc_rt::RT_BIT[numbits];
       for (j = 0; j < numbits; j++)  {
           bitStream[i][j] = 0;
       }
   }

   for (unsigned int chan = 0; chan < 48; chan++) {
       pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0,
                                A_VMC_SIGNAL_ID + chan * 4, 0x1000 | chan);
   }
   for (unsigned int chan = 48; chan < 96; chan++) {
       pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1,
                                A_VMC_SIGNAL_ID + chan * 4, 0x1000 | chan);
   }

   //*********************************************************************
   //* Setup the mapping between channel ID and scan bus ID
   //*********************************************************************
   mc_scan_cleanup_scan_id();
   for (width = 0; width < bus_width; width++) {
        pDPIN96->writePageDPIN96Reg(pageData, A_VMC_SCAN_CFG_BUS + width * 4,
                                                        0x8000 | width);
        mc_scan_setup_chan_id( m_scan_bus_chan_map[width], width, 3);
   }

   //*********************************************************************
   //* Load parallel vectors
   //*********************************************************************
   // Reset VLD status register
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_CSR, 0x8000);
   // Set to auto fetch and flush
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x0083);
   // Start to load pattern from the vector address specified.
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, 0x010);
   // Disable CRC checking
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_CSR, 0x0083);

   for (unsigned int m = 0; m < sizeof(para_pat_1) / 4; m++) {
        pDPIN96->writePageDPIN96Reg(pageData, A_VMC_PVL_STREAM, para_pat_1[m]);
   }
   for (unsigned int m = 0; m < sizeof(para_pat_2) / 4; m++) {
       if (m == 1) {
           // Inject number of cycles of scan
           pDPIN96->writePageDPIN96Reg(pageData, A_VMC_PVL_STREAM, count - 5);
       }
       else {
           pDPIN96->writePageDPIN96Reg(pageData, A_VMC_PVL_STREAM, para_pat_2[m]);
       }
   }
   for (unsigned int m = 0; m < sizeof(para_pat_3) / 4; m++) {
       pDPIN96->writePageDPIN96Reg(pageData, A_VMC_PVL_STREAM, para_pat_3[m]);
   }

   //*********************************************************************
   //* Calculate scan vector starting loacation
   //* The parallel vectors are hard coded.
   //* 1. pre_scan parallel vectors before scan
   //* 2. Shift vector
   //* 3. post_scan parallel vectors After scan
   //* 4. Keep at least extra_space vectors between parallel vectors and scan
   //*    vectors
   //*********************************************************************
   scan_start_addr = start_addr + pre_scan + post_scan + 1 + extra_space;
   csc::UINT32 k = scan_start_addr % 16;
   scan_start_addr += (16 - k);
   m_start_scan_addr = scan_start_addr;

   //*********************************************************************
   //* Setup bus size of scan;
   //* The setting has to be set before loading
   //*********************************************************************
   switch (bus_width) {
#      if (SUPPORT_32_SCAN_CHAIN)
       case 16:  mc_scan_setup_csr(4); break;
#      endif
       case  8:  mc_scan_setup_csr(3); break;
       case  4:  mc_scan_setup_csr(2); break;
       case  2:  mc_scan_setup_csr(1); break;
       case  1:
       default: mc_scan_setup_csr(0); break;
   }

   //*********************************************************************
   //* Load scan vectors
   //*********************************************************************
   // Reset VLD status register
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_CSR, 0x8000);
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x8000);

   // Disable CRC16 & CRC32 checkings
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_CSR, 0x0083);
   // Set to auto fetch and flush
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x0083);
   // Start to load pattern from the vector address specified.
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, scan_start_addr);

   // Dummy read
   pDPIN96->readPageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VLC_CSR, dummy);
   pDPIN96->readPageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VLC_CSR, dummy);

   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_SVL_STREAM, scan_svs_head);
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_SVL_STREAM, scan_svb_count - 1);
   for (csc::UINT32 n = 0; n < bus_width; n++) {
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_SVL_STREAM, scan_chain_id[n]);
   }

#  if (SCAN_STREAM_LOAD_FAULTS)
   csc::UINT32        cycle;
   csc::UINT32        preserv = 0;
   csc::UINT32        index1  = 0;    // word offset
   csc::UINT32        index2  = 0;    // byte offset
   csc::UINT32        flag1   = 0;
   csc::UINT32        flag2   = 0;
   csc::UINT32        element = 0;    // sv number in record
   csc::UINT32        pin     = 0;    // scan chain
   csc::UINT32        inject  = 1;    // current SVB
   csc::UINT32        step    = scan_svb_count / SCAN_STREAM_LOAD_FAULTS;
   csc::UINT32        fault   = 0;    // Fault count
#  endif  // SCAN_STREAM_LOAD_FAULTS
   csc::UINT32 *      chain_data;

   for (csc::UINT32 n = 0; n < scan_svb_count; n++) {

      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_SVL_STREAM, scan_svb_head);

#     if (SCAN_STREAM_LOAD_FAULTS)
      // Extra checking is redundent, but it is convenient for debugging.
      // I can check the step value to any small numbers.
      if ((n == inject) && (fault < SCAN_STREAM_LOAD_FAULTS)) {
          flag1 = 1;
          fault++;
      }
#     endif  // SCAN_STREAM_LOAD_FAULTS

      for (csc::UINT32 chain = 0; chain < bus_width; chain++) {

          if (chain == 0) {
             chain_data = scan_1st_chain;
          }
          else if (chain == (bus_width - 1)) {
             chain_data = scan_last_chain;
          }
          else {
             chain_data = scan_next_chain;
          }

#         if (SCAN_STREAM_LOAD_FAULTS)
          if ((flag1 == 1) && (pin == chain)) {
             flag2 = 1;
             index1 = element / 9;
             index2 = element % 9;
             preserv = chain_data[index1];
             chain_data[index1] |= (0x040 << (index2 * 3));
             cycle = pre_scan + 72 * inject + element;
             bitStream[pin][cycle] = 1;
             expectFailCount[m_scan_bus_chan_map[pin]] += 1;

             if (failCycle < HISTORY_RAM_DEPTH) {
                 m_histCycCnt[failCycle] = cycle;
                 failCycle++;
             }
          }
#         endif  // SCAN_STREAM_LOAD_FAULTS

          for (csc::UINT32 m = 0; m < 8; m++) {
             pDPIN96->writePageDPIN96Reg(pageData, A_VMC_SVL_STREAM, chain_data[m]);
          }

#         if (SCAN_STREAM_LOAD_FAULTS)
          if (flag2) {
             chain_data[index1] = preserv;
             preserv            = 0;
             flag2              = 0;
          }
#         endif  // SCAN_STREAM_LOAD_FAULTS
      }  // for (csc::UINT32 chain = 0; ...

      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_SVL_STREAM, scan_svb_tail);

#     if (SCAN_STREAM_LOAD_FAULTS)
      if (flag1) {
          flag1   = 0;
          inject += step;
          pin     = (pin + 1) % bus_width;
          element = (element + 1) % 72;
      }
#     endif  // SCAN_STREAM_LOAD_FAULTS

   }  // for (csc::UINT32 n = 0; ....

   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_SVL_STREAM, scan_svs_tail[0]);
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_SVL_STREAM, scan_svs_tail[1]);

   for (i = 0; i < MAX_SCAN_BUS_WIDTH + 1; i++) {
       //********************************************************************
       //* Seed has to be reinitialized for each calculation.
       //********************************************************************
       pRT->w_rt_LFSR_init(0);
       expectLFSR[i] = pRT->w_rt_LFSR_calc((csc_rt::UINT) count, bitStream[i]);
       delete [] bitStream[i];
    }
    }

   //*************************************************************************
   //* Now, store the "failing" vector at selected locations,
   //* namely, at every (2**n) + 1 vector.
   //*************************************************************************
   //sout << showbase << hex ;

} // end CSCScanDiag::load_test_pattern_streaming

//****************************************************************************
//*
//****************************************************************************
void
CSCScanDiag::load_test_pattern_stress(
 csc::UINT32    pageData,
 csc::UINT32    start_addr,
 csc::UINT32    bus_width,        // Number of scan chains
 unsigned int * expectFailCount,
 csc::UINT32 *  expectLFSR,
 bool           load_dram
)
{

   unsigned int           i;
   csc::UINT32            width;

   /*sout << " Loading " << " vectors to DRAM at addr "
                                        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   scan_init(pageData);

   //*************************************************************************
   //* Write data to DRAM.
   //* First, initialize the entire DRAM area (as specified by count)
   //* to the zero (background) pattern.
   //* Skip the actual loading of DRAM (which can be slow) if the
   //* caller did not request it.
   //*************************************************************************
   if (load_dram == true)  {
       for (i = 0; i < 48; i++) {
   	   expectFailCount[i] = 0;
       }

       mc_pattern_preparation2(pageData, start_addr,
               num_para_prescan, num_para_postscan,
               bus_width);

       mc_scan_cleanup_scan_id();

       //*********************************************************************
       //* Setup bus size of scan;
       //*********************************************************************
       switch (bus_width) {
#          if (SUPPORT_32_SCAN_CHAIN)
           case 16:  mc_scan_setup_csr(4); break;
#          endif
           case  8:  mc_scan_setup_csr(3); break;
           case  4:  mc_scan_setup_csr(2); break;
           case  2:  mc_scan_setup_csr(1); break;
           case  1:
           default: mc_scan_setup_csr(0); break;
       }

       //*********************************************************************
       //* Setup the mapping between channel ID and scan bus ID
       //*********************************************************************
       for (width = 0; width < bus_width; width++) {
           mc_scan_setup_chan_id( m_scan_bus_chan_map[width], width, 3);
       }
   }

   //*************************************************************************
   //* Now, store the "failing" vector at selected locations,
   //* namely, at every (2**n) + 1 vector.
   //*************************************************************************
   //sout << showbase << hex ;

} // end CSCScanDiag::load_test_pattern_stress

//****************************************************************************
//* DRAM utility function to set the starting address.
//****************************************************************************
void
CSCScanDiag::setVectorAddress(unsigned int pageData, unsigned int startAddr)
{

   //*************************************************************************
   //* set auto-fetch & flush
   //*************************************************************************
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x0083);

   //*************************************************************************
   //* set vector start addr
   //*************************************************************************
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, startAddr);

   check_VLD_busy(pageData);

} // end CSCScanDiag::setVectorAddress


//****************************************************************************
//* A utility function that writes just one word (out of a 7 word vector) to
//* DRAM.  The input arg wordOffset indicates which of the 7 words is to be
//* written.
//****************************************************************************
void
CSCScanDiag::writeDramWord(
 unsigned int           pageData,
 unsigned int           wordOffset,
 unsigned int           data
)
{

   unsigned int   vlcAddr ;

   assert(wordOffset < static_cast<unsigned int>(NUM_WORDS_PER_VECT));
   vlcAddr = VLC_CACHE_ADDR +
                   (((wordOffset%NUM_WORDS_PER_VECT)) * VMC_CACHE_INCREMENT);
   pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, data);
   increment_VLC_addr(pageData, wordOffset);

} // end CSCScanDiag::writeDramWord

//****************************************************************************
//* Flush the vector load cache out to DRAM.  This is only necessary after the
//* last write in a contiguous block of vectors, but it doesn't hurt to do it
//* more frequently.
//****************************************************************************
void
CSCScanDiag::flushVLCtoDram(unsigned int pageData)
{

   //************************************************************************
   //* Flush once after last write.
   //************************************************************************
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x200);
   check_VLD_busy(pageData);

} // end CSCScanDiag::flushVLCtoDram


//****************************************************************************
//*
//****************************************************************************
void
CSCScanDiag::setup_deep_capture(
 csc::UINT32    pageData,
 csc::UINT32    addr,
 csc::UINT32    count
)
{

   //**********************************************************************
   //* CGEN reset
   //**********************************************************************
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_CSR, 0x8000);

   //**********************************************************************
   //* set mode 2:  capture all vectors between FC_start and FC_end
   //**********************************************************************
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_CSR, 0x0082);

   //**********************************************************************
   //* Set capture load ptr to 0 (start of capture ram).
   //**********************************************************************
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CSC_PTR, 0x0000);

   //**********************************************************************
   //* Tag first vector with DC_start (D67, word 2 in the cache line).
   //* DC = data capture, FC = fail capture.
   //* set auto-fetch & flush
   //**********************************************************************
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x0083);
   //**********************************************************************
   //* set vector start addr
   //**********************************************************************
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, 0);
   check_VLD_busy(pageData);

   for (unsigned int i=2; i<3; i++)  {
       unsigned int       data ;

       data = test_pattern2_vmc[(i%NUM_WORDS_PER_VECT)];
       unsigned int vlcAddr = VLC_CACHE_ADDR +
                      (((i%NUM_WORDS_PER_VECT)) * VMC_CACHE_INCREMENT);
       data = data | 0x0008;   // (D67, DC_start)
       pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, data);
   }
   //**********************************************************************
   //* Flush once after last write.  Auto-flush applies when incrementing,
   //* not when changing the VLD_PTR.
   //**********************************************************************
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x200);

   //**********************************************************************
   //* Tag last vector with DC_end (D70).
   //* set vector start addr
   //**********************************************************************
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, (addr+count));
   check_VLD_busy(pageData);

   for (unsigned int i=2; i<3; i++)  {
       unsigned int       data ;

       data = test_pattern2_vmc[(i%NUM_WORDS_PER_VECT)];
       unsigned int vlcAddr = VLC_CACHE_ADDR +
                    (((i%NUM_WORDS_PER_VECT)) * VMC_CACHE_INCREMENT);
       data = data | 0x0010;   // (D68, FC_end)
       pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, data);
   }

   //**********************************************************************
   //* Flush once after last write.
   //**********************************************************************
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x200);

} // end CSCScanDiag::setup_deep_capture

//****************************************************************************
//* This function is used to manually prime the vectors into the memory
//* controller.  This is necessary to make sure vector data is present when a
//* pattern burst starts.
//****************************************************************************
void
CSCScanDiag::prime_from_dram(
 csc::UINT32    pageData,
 csc::UINT32    addr,
 csc::UINT32    count
)
{

   assert(pDPIN96 != 0);

   //*************************************************************************
   //* set auto-fetch & flush
   //* pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x0083);
   //* set vector start addr
   //* pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, addr);
   //* check_VLD_busy(pageData);
   //*************************************************************************

   //*************************************************************************
   //* start
   //*************************************************************************
   /*sout << "Priming from dram addr " << hex << addr << dec << endl;
   m_DCInterface->LogMessage(1,sout);*/
   //*************************************************************************
   //* Disable run mode, in order to write to other VGEN ctrl bits.
   //*************************************************************************
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0080);

   //*************************************************************************
   //* Reset the VMC sequencer
   //*************************************************************************
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x8000);
   //*************************************************************************
   //* Set vector start addr pointer
   //*************************************************************************
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_PVC_RUN_PTR, addr);
   //*************************************************************************
   //* Init the VMC sequencer.  How does this differ from a reset?
   //*************************************************************************
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0400);
   PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 10);
   // CSCUtilImpl::DMD_wait(10.0E-06);
   //*************************************************************************
   //* set run mode #1 (MCFPGA compatible)
   //*************************************************************************
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0081);
   PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 10);
   // CSCUtilImpl::DMD_wait(10.0E-06);

} // end CSCScanDiag::prime_from_dram

//****************************************************************************
//*
//****************************************************************************
int
CSCScanDiag::dumpHistoryRAM(csc::UINT32 omniPage, int brdOffset, int startTestID)
{

   csc::UINT32     channelIndex;
   //csc::UINT32     lastChannel;
   bool            pass;
   bool            datalog;
   string          pf_string;
   csc::UINT32     numFail        = 0;
   int             testID         = startTestID;
#  if defined(DEBUG)
   CSCTesterMode * tmode          = CSCTesterMode::getInstance();
#  endif

   if ((n_board_chnl <= 48)  && (omniPage == dpin96::Page_Omni_1))  {
       return(0);
   }

   channelIndex = brdOffset * 96;
   switch (omniPage)  {
       case dpin96::Page_Omni_0:
           channelIndex += 0;
           //if (n_board_chnl < 48)  {
               //************************************************************
               //* special case needed for DSIM
               //************************************************************
               //lastChannel = channelIndex + n_board_chnl;
           //}
           //else  {
               //lastChannel = channelIndex + 48;
           //}
           break;
       case dpin96::Page_Omni_1:
           channelIndex += 48;
           //if (n_board_chnl < 96)  {
               //************************************************************
               //* special case needed for DSIM
               //************************************************************
               //lastChannel = channelIndex + n_board_chnl;
           //}
           //else  {
               //lastChannel = channelIndex + 48;
           //}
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
   sout << setw(14) << " HST_LVM_ADD" << setw(14) << " HST_LVM_CYC" << endl;*/
   //m_DCInterface->LogMessage(1,sout);
   unsigned int end_addr = pRT->w_K2read(section, R_PG_HST_ADD);
   for (unsigned int i=0; i<end_addr; i++)  {
       int dat4      = pRT->w_K2readOffset(section, R_PG_HST_DAT4, i);
       int cycCnt    = pRT->w_K2readOffset(section, R_PG_HST_CYC_CNTR, i);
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
           case keDatalogAll:
               datalog = true;
               break;
           case keDatalogPass:
               if (pass == true)  {
                   datalog = true;
               }
               break;
           case keDatalogFail:
               if (pass == false)  {
                   datalog = true;
               }
               break;
           case keDatalogNone:
               break;
       }

       if (!datalog) continue;
       sout << dec << setw(4) << i << hex ;
       sout << setw(14) << dat4 ;
       sout << setw(14) << cycCnt ;
       sout << setw(14) << m_histCycCnt[i] ;
       sout << setw(14) << lvmaddr ;
       sout << setw(14) << lvmcyc  ;
       sout << setw(8)  << pf_string;
       sout << endl;
       m_DCInterface->LogMessage(1,sout);*/

/*       int ret = m_DCInterface->ReportMsrmntResult((pass == true) ?
                                                keTR_PASSED : keTR_FAILED);
       if (ret == keCMD_REPEAT_MEASUREMENT) {
           / / ****************************************************************
           / / * Because of MCFPGA block read requirements, we can only
           / / * repeat measurement on a block boundary.
           / / ****************************************************************
           m_DCInterface->Trace(
                         "Repeat Measurement is not possible in this diag.\n",
                         keDCTRACE_TERSE);

           continue;
       }
       else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
           string str = m_DCInterface->GetName();
           str += " Interrupted by User\n";
           m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());

           / / ****************************************************************
           / / * Put the tester in a safe state and...
           / / ****************************************************************
           return(numFail);
       }
*/
		bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );
			str += " Interrupted by User\n";
			m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
			return(numFail);
		}
   }

   int overflow = pRT->w_K2read(section, R_PG_HST_OVER);
   if (overflow != 0)  {
       sout << "PG_HST_OVER indicates history RAM overflow occurred." << endl;
       m_DCInterface->LogMessage(1,sout);
   }

#  if 0 & defined(DEBUG)
   sout << "History RAM channel data" << endl;
   m_DCInterface->LogMessage(1,sout);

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
       m_DCInterface->LogMessage(1,sout);
       // Utility Channels

       if (tmode->getTesterMode() != csc::keSimulation)  {
           int utilChan = pDPIN96->getVPM()->getBoardUtil();
           for (int ch=utilChan; (ch<utilChan+2) ; ch++)  {
               pRT->w_rt_vp_set_vp(ch);
               unsigned int hst_ram=pRT->w_K2readOffset(section,R_TG_HST_RAM,i);
               pRT->w_rt_vp_set_vp(RT_VP_NULL);
               sout << hex << setw(10) << hst_ram;
               if ((((ch+1)%6) == 0))  {
                   sout << endl ;
                   sout << "HRAM[" << dec << setw(2) << i << "]  " ;
               }
           }
           m_DCInterface->LogMessage(1,sout);
       }
       sout << endl;
       m_DCInterface->LogMessage(1,sout);
   }
#  endif // (DEBUG)

   return(numFail);

} // end CSCScanDiag::dumpHistoryRAM


//**************************************************************************
//* Display the fail signature from LFSR.
//* Display for just a few channels, not all 48, for now.
//**************************************************************************
int
CSCScanDiag::displayFailSignature(
 csc::UINT32            page,
 int                    brdOffset,
 int                    expectCycCount,
 unsigned int *         expectFailCount,
 csc::UINT32 *          expectLFSR,
 int                    startTestID
)
{

   unsigned int   index;
   csc::UINT32    sig;
   csc::UINT32  * failCountA;
   csc::UINT32  * failCountB;
   csc::UINT32    channelIndex;
   csc::UINT32    lastChannel(0);
   csc::UINT32    numFail         = 0;
   int            testID          = startTestID;

   if ((n_board_chnl <= 48)  && (page == dpin96::Page_Omni_1))  {
       return(0);
   }

   channelIndex = brdOffset * 96;
   switch (page)  {
       case dpin96::Page_Omni_0:
           channelIndex += 0;
           if (n_board_chnl < 48)  {
               //************************************************************
               // special case needed for DSIM
               //************************************************************
               lastChannel = channelIndex + n_board_chnl;
           }
           else  {
               lastChannel = channelIndex + 48;
           }
           break;
       case dpin96::Page_Omni_1:
           channelIndex += 48;
           if (n_board_chnl < 96)  {
               //************************************************************
               // special case needed for DSIM
               //************************************************************
               lastChannel = channelIndex + n_board_chnl;
           }
           else  {
               lastChannel = channelIndex + 48;
           }
           break;
       default:
           cerr << "Unknown omni/page selected in displayFailSignature."<< endl;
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


#  if defined(MC_SCAN_FEATURE)
   bufstat = pRT->w_K2read(section, R_MC_DM_BUF_STAT_VEC_SUB);
   bufstat &= 0x03;

   pass = m_DCInterface->m_dlog->DLog(testID,
									  so.str().c_str(),
									  bufstat,
									  0,
									  0,
									  U_INT,
									  " R_MC_DM_BUF_STAT_VEC_SUB",
									  DiagSupportLib::GetSlotNumber(),
									  TR_NO_INT);
   testID += 10;
   if(!pass){numFail++;}

   bufstat = pRT->w_K2read(section, R_MC_DM_BUF_STAT_SCAN);
   bufstat &= 0x03;

   pass = m_DCInterface->m_dlog->DLog(testID,
									  so.str().c_str(),
									  bufstat,
									  0,
									  0,
									  U_INT,
									  " R_MC_DM_BUF_STAT_SCAN",
									  DiagSupportLib::GetSlotNumber(),
									  TR_NO_INT);
   testID += 10;
   if(!pass){numFail++;}

#  endif

   pRT->w_rt_tg_get_fcnt(RT_TG_CNT_B, cd_vplist.get(), failCountA, failCountB);

   //int previous_sig = -1;
   char  buff[256];
   for (unsigned int chan=channelIndex; chan<lastChannel ; chan++)  {
       unsigned int       alt_chan;

       pRT->w_rt_vp_set_vp(chan);
       // sout << getSlotSlice() << " Ch " << setw(2) << chan << "  " ;
       sig       = pRT->w_K2read(section, R_TG_FP_LF_SHFT);
       unsigned int rawfailCount = pRT->w_K2read(section, R_TG_FP_FC_B);
       // Omni fail counters are effectively only 16 bits wide.
       // The 17th bit is an overflow flag??
       rawfailCount = rawfailCount & 0xFFFF;
       // sout << "  Fcnt B: " << setw(3) << rawfailCount ;
       // sout << "  LFSR " << hex << showbase << sig << dec << "  ";
       /*sprintf(buff, "%s Ch %4d   Fcnt B: %3d  LFSR 0x%04lx",
                          getSlotSlice(), chan,  rawfailCount, sig);*/
       pRT->w_rt_vp_set_vp(RT_VP_NULL);

       alt_chan = chan % 48;

       for (index = 0; index < MAX_SCAN_BUS_WIDTH; index++) {
           if (m_scan_bus_chan_map[index] == alt_chan) break;
       }

       pass = m_DCInterface->m_dlog->DLog(testID + 10,
                                          so.str().c_str(),
                                          rawfailCount,
                                          expectFailCount[alt_chan],
                                          expectFailCount[alt_chan],
                                          U_INT,
                                          " Fail Count",
                                          DiagSupportLib::GetSlotNumber(),
                                          chan);

       pass &= m_DCInterface->m_dlog->DLog(testID + 15,
                                           so.str().c_str(),
                                           sig,
                                           expectLFSR[index],
                                           expectLFSR[index],
                                           U_HEX32,
                                           " LFSR",
                                           DiagSupportLib::GetSlotNumber(),
                                           chan);
       if(!pass){numFail++;}
       testID += 10;


/*       if ((rawfailCount == expectFailCount[alt_chan]) &&
  	   (sig == expectLFSR[index]))  {
#          if (DEBUG_CASE_ENABLE)
           printf("Pass ch=%d count=%d expect=%d sig=%lX expect=%lX\n", alt_chan,
                 rawfailCount, expectFailCount[alt_chan], sig, expectLFSR[index]);
#          endif
           strcat(buff, "  PASS  ");
           logLevel = keDCLOG_PASS;
       }
       else {
#          if (DEBUG_CASE_ENABLE)
           printf("Fail ch=%d count=%d expect=%d sig=%lX expect=%lX\n", alt_chan,
                 rawfailCount, expectFailCount[alt_chan], sig, expectLFSR[index]);
#          endif
           strcat(buff, " *FAIL* ");
           logLevel = keDCLOG_FAIL;
           numFail++;
       }
       m_DCInterface->m_dlog->DLogTestMessage(1, buff);
       //sout << endl;*/

#if 0
	   int ret = m_DCInterface->ReportMsrmntResult((logLevel == keDCLOG_PASS)?
                                                  keTR_PASSED : keTR_FAILED);
       if (ret == keCMD_REPEAT_MEASUREMENT) {
           //***************************************************************
           // Because of MCFPGA block read requirements, we can only
           // repeat measurement on a block boundary.
           //***************************************************************
           m_DCInterface->Trace(
                  "Repeat Measurement is not possible in this diag.\n",
                  keDCTRACE_TERSE);

           continue;
       }
       else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
           string str = m_DCInterface->GetName();
           str += " Interrupted by User\n";
           m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());

           //***************************************************************
           // Put the tester in a safe state and...
           //***************************************************************
           delete [] failCountA;
           delete [] failCountB;
           return(numFail);
       }
#endif
		bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );   // base class member func
			str += " Interrupted by User\n";
			m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
			delete [] failCountA;
			delete [] failCountB;
            sout.str("");
			return(numFail);
       }

       //previous_sig = sig;
   }

   delete [] failCountA;
   delete [] failCountB;

   return(numFail);

} // end CSCScanDiag::displayFailSignature

//*************************************************************************
//*
//*************************************************************************
void
CSCScanDiag::initDpin96Board(int brdOffset)
{

   //***********************************************************************
   //* init the channel map (VPM)
   //* Arg '0' indicates this is the first DPIN96 board in the testhead.
   //* '1' would indicate the 2nd board, etc.
   //* Initialize each board just once, not once per omni.
   //***********************************************************************

   /*static bool board_initialized[MAX_BOARDS] = {
        false, false, false, false, false, false, false, false,
        false, false, false, false, false, false, false, false,
        false, false, false, false, false, false, false, false,
        false, false, false, false, false, false, false, false,
        false, false, false, false, false, false, false, false
   };*/

   //***********************************************************************
   //* Need to init every time, because other diagnostics can
   //* fudge up the state of the DPIN96.
   //***********************************************************************
   /*sout << " begin DPIN96 init " << endl;
   sout << " init this brd as board offset " << brdOffset << endl;
   m_DCInterface->LogMessage(1,sout);*/
   pDPIN96->init(brdOffset);
   pRT->w_rt_vp_init(brdOffset);
   pDPIN96->enableComparator(dpin96::SIG_SysAll);

   //board_initialized[brdOffset] = true;
   /*sout << " end DPIN96 init " << endl;
   m_DCInterface->LogMessage(1,sout);*/

} // end CSCScanDiag::initDpin96Board

//*************************************************************************
//* Set loopback mode.
//*************************************************************************
void
CSCScanDiag::setOmniLoopback(RtTgErrLoop mode)
{

   CSCTesterMode  *tmode = CSCTesterMode::getInstance();
   if (tmode->getTesterMode() == csc::keSimulation || tmode->getTesterMode() == csc::keOffline)  {
      return;
   }

   const int      numChannels     = cd_vplist.get()[0];
   RtTgErrLoop *  mask            = new RtTgErrLoop[numChannels];

   for (int i=0; i<numChannels; i++)  {
      mask[i] = (RtTgErrLoop) mode;
   }

   //***********************************************************************
   //* Open the Omni internal loopback, allow data to/from the PE.
   //* RtTgErrLoop mask = (RtTgErrLoop) RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI;
   //* csc_rt::UINT my_vplist[2] = {1, RT_VP_SYS_CH};
   //* pRT->w_rt_set_err_loop(my_vplist, &mask);
   //***********************************************************************
   pRT->w_rt_set_err_loop(cd_vplist.get(), mask);

   delete [] mask;

} // end CSCScanDiag::setOmniLoopback

//****************************************************************************
//*
//****************************************************************************
void
CSCScanDiag::form_start_scan_vector(csc::UINT32 pageData, unsigned int num_cycle)
{

   //*************************************************************************
   //* SCAN scan_count
   //* STV=1 on all vectors
   //* Same STIL tag on each vector
   //* Drive Lo, Compare Lo, no repeats.
   //*    w0        w1        w2        w3        w4        w5        w6
   //* 00020000  00000000  00000301  00000000  00000000  00000000  00000000
   //*           FFFFFFFF             D32-63 = Parameter
   //*                     00000001   D64-64 = STV
   //*                     00001F00   D72-76 = opcode
   //*************************************************************************
   writeDramWord(pageData, 0, 0x00020000);
   writeDramWord(pageData, 1, num_cycle);
   writeDramWord(pageData, 2, 0x00000301);
   writeDramWord(pageData, 3, 0x00000000);
   writeDramWord(pageData, 4, 0x00000000);
   writeDramWord(pageData, 5, 0x00000000);
   writeDramWord(pageData, 6, 0x00000000);

   flushVLCtoDram(pageData);

} // end CSCScanDiag::form_start_scan_vector

//****************************************************************************
//*
//****************************************************************************
void
CSCScanDiag::mc_pattern_preparation1(
 csc::UINT32    pageData,
 csc::UINT32    start_address,
 csc::UINT32    pre_count,
 csc::UINT32    post_count,
 csc::UINT32    scan_count,
#if (SUPPORT_32_SCAN_CHAIN)
 csc::UINT32    scan_offset,
#endif
 csc::UINT32    bus_width
)
{

   unsigned int           i;
   unsigned int           m;
   const unsigned int     wordsPerVector  = NUM_WORDS_PER_VECT;
   csc::UINT32            scan_address;

   setVectorAddress(pageData, start_address);

   for (i = 0; i < pre_count * wordsPerVector; i++)  {
       m = i % wordsPerVector;
       writeDramWord(pageData, m, test_pattern2_vmc[m]);
   }
   flushVLCtoDram(pageData);

   form_start_scan_vector(pageData, scan_count);

   for (i = 0; i < post_count * wordsPerVector; i++)  {
       m = i % wordsPerVector;
       writeDramWord(pageData, m, test_pattern2_vmc[m]);
   }
   flushVLCtoDram(pageData);

   //*************************************************************************
   //* Add extra parallel vector line which will be forced to fail to verify
   //* whether vector run reaches this point.
   //*************************************************************************
#  if (DEBUG_CASE_ENABLE)
   writeDramWord(pageData, 0, 0x00020001);
   writeDramWord(pageData, 1, 0x00000000);
   writeDramWord(pageData, 2, 0x00000001);
   writeDramWord(pageData, 3, 0x00000000);
   writeDramWord(pageData, 4, 0x00000000);
   writeDramWord(pageData, 5, 0x00000000);
   writeDramWord(pageData, 6, 0x00000000);
#  endif // DEBUG_CASE_ENABLE

   flushVLCtoDram(pageData);

   scan_address = start_address + pre_count + post_count + 1;
   mc_scan_form_vectors(pageData, scan_address, bus_width,
#  if (SUPPORT_32_SCAN_CHAIN)
                        scan_count + scan_offset);
#  else
                        scan_count);
#  endif

   flushVLCtoDram(pageData);

} // end CSCScanDiag::mc_pattern_preparation1

//****************************************************************************
//*
//****************************************************************************
void
CSCScanDiag::mc_pattern_preparation2(
 csc::UINT32    pageData,
 csc::UINT32    start_address,
 csc::UINT32    pre_count,
 csc::UINT32    post_count,
 csc::UINT32    bus_width
)
{

   unsigned int           i;
   unsigned int           m;
   unsigned int           n;
   const unsigned int     wordsPerVector  = NUM_WORDS_PER_VECT;
   csc::UINT32            scan_address;

   setVectorAddress(pageData, start_address);

   //********************************************************************
   //*  +----------------------------------------+
   //*  |                                        |
   //*  |   Parallel vectors (pre_count)         |
   //*  |                                        |
   //*  +----------------------------------------+
   //*  |   Vector  to start scan                |
   //*  +----------------------------------------+
   //*  |   Regular parallel vector              |
   //*  +----------------------------------------+
   //*  |   Regular parallel vector              |
   //*  +----------------------------------------+
   //*  |   Vector  to start scan                |
   //*  +----------------------------------------+
   //*  |   Regular parallel vector              |
   //*  +----------------------------------------+
   //*  |   Regular parallel vector              |
   //*  +----------------------------------------+
   //*  |                                        |
   //*  |   ............................         |
   //*  |                                        |
   //*  +----------------------------------------+
   //*  |                                        |
   //*  |   Parallel vectors (post_count)        |
   //*  |                                        |
   //*  +----------------------------------------+
   //********************************************************************
   for (i = 0; i < pre_count * wordsPerVector; i++)  {
       m = i % wordsPerVector;
       writeDramWord(pageData, m, test_pattern2_vmc[m]);
   }
   flushVLCtoDram(pageData);

   for (n = 0; n < NUM_SCAN_ERROR_INJECT * m_stress_test_weight; n++) {
       form_start_scan_vector(pageData, STRESS_SCAN_CYCLE_COUNT);
       for (i = 0; i < STRESS_PARA_CYCLE_COUNT * wordsPerVector; i++)  {
          m = i % wordsPerVector;
          writeDramWord(pageData, m, test_pattern2_vmc[m]);
       }
       flushVLCtoDram(pageData);
   }

   for (i = 0; i < post_count * wordsPerVector; i++)  {
       m = i % wordsPerVector;
       writeDramWord(pageData, m, test_pattern2_vmc[m]);
   }

   //*************************************************************************
   //* Add extra parallel vector line which will be forced to fail to verify
   //* whether vector run reaches this point.
   //*************************************************************************
#  if (DEBUG_CASE_ENABLE)
   writeDramWord(pageData, 0, 0x00020001);
   writeDramWord(pageData, 1, 0x00000000);
   writeDramWord(pageData, 2, 0x00000001);
   writeDramWord(pageData, 3, 0x00000000);
   writeDramWord(pageData, 4, 0x00000000);
   writeDramWord(pageData, 5, 0x00000000);
   writeDramWord(pageData, 6, 0x00000000);
#  endif // DEBUG_CASE_ENABLE

   flushVLCtoDram(pageData);

   scan_address = start_address + pre_count + post_count + 1 +
                     (NUM_SCAN_ERROR_INJECT * m_stress_test_weight *
                     (STRESS_PARA_CYCLE_COUNT+1));

   mc_scan_form_vectors(pageData, scan_address, bus_width,
                    (STRESS_SCAN_CYCLE_COUNT + 2) * NUM_SCAN_ERROR_INJECT *
                    m_stress_test_weight);

} // end CSCScanDiag::mc_pattern_preparation2

//****************************************************************************
//* Form scan vectors and write to proper address in DRAM
//****************************************************************************
void
CSCScanDiag::mc_scan_form_vectors(
 csc::UINT32    pageData,
 csc::UINT32    address,
 csc::UINT32    bus_width,
 csc::UINT32    count
)
{

   csc::UINT32    i;
   csc::UINT32    j;
   csc::UINT32    k;
   csc::UINT32    line;
   csc::UINT32    test_scan_pattern[7];

   //*************************************************************************
   //* for (i=0; i<count*wordsPerVector; i++)  {
   //*     if ((i%wordsPerVector)<wordsPerVector)  {
   //*         writeDramWord(pageData, (i%wordsPerVector),
   //*                            test_pattern2_vmc[ i%wordsPerVector ]);
   //*        }
   //*    }
   //*************************************************************************

   //*************************************************************************
   //* The scan vector has to start from vector address aligned by max bus
   //* width.
   //* This information is not shown explicitly in any document. I got this
   //* by guessing and worked fine.
   //*************************************************************************
   k = address % 16;
   address += (16 - k);
   m_start_scan_addr = address;

   //*************************************************************************
   //* Set all pins drive low and compare low
   //* Set extra line of vectors for needed usages.
   //*************************************************************************
   if (count % 72) {
       line = count / 72 + 2;
   }
   else {
       line = count / 72 + 1;
   }

   setVectorAddress(pageData, address);
   memset(test_scan_pattern, 0, NUM_WORDS_PER_VECT * sizeof(csc::UINT32));

   for (i = 0; i < line; i++) {
       for (j = 0; j < bus_width; j++) {
           test_scan_pattern[0] |= j;
           for (k = 0; k < (csc::UINT32)NUM_WORDS_PER_VECT; k++) {
               writeDramWord(pageData, k, test_scan_pattern[k]);
           }
           test_scan_pattern[0] = 0;
       }
       flushVLCtoDram(pageData);
   }

} // end CSCScanDiag::mc_scan_form_vectors


//****************************************************************************
//* Clean up the contents of all registers of VMC_SCAN_ID
//* New Code
//****************************************************************************
void
CSCScanDiag::mc_scan_cleanup_scan_id(void)
{

   unsigned int    i;

   for (i = 0; i < 48; i++) {
       pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_SCAN_ID + 4 * i,0);
       pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_SCAN_ID + 4 * i,0);
   }

} // CSCScanDiag::mc_scan_cleanup_scan_id


//****************************************************************************
//* mode : 0  - any  1 of 16 scan bus active
//*        1  - any  2 of 16 scan bus active
//*        2  - any  4 of 16 scan bus active
//*        3  - any  8 of 16 scan bus active
//*        4  - any 16 of 16 scan bus active
//****************************************************************************
void
CSCScanDiag::mc_scan_setup_csr(csc::UINT32 mode)
{

#  if (SUPPORT_32_SCAN_CHAIN)
   if (mode > 4) return;
   mode &= 0x00000007;
#  else
   if (mode > 3) return;
   mode &= 0x00000003;
#  endif

   mode |= 0x00000080;
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_SCAN_CSR, mode);
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_SCAN_CSR, mode);

} // end CSCScanDiag::mc_scan_setup_csr


//****************************************************************************
//* scan_in_out = 0x01 ==> scan in  enable
//* scan_in_out = 0x02 ==> scan out enable
//* New Code
//****************************************************************************
void
CSCScanDiag::mc_scan_setup_chan_id(
 csc::UINT32    channel,
 csc::UINT32    bus_id,
 int            scan_in_out
)
{

   csc::UINT32    temp = 0;

   if (scan_in_out & 0x01) {
       temp |= 0x00000008;
   }
   if (scan_in_out & 0x02) {
       temp |= 0x00000010;
   }

#  if (SUPPORT_32_SCAN_CHAIN)
   if (bus_id) {
       csc::UINT32    data = 0;

       data  = (bus_id & 0x08) << 2;
       temp |= data;
       temp |= (bus_id & 0x00000007);
   }
#  else // SUPPORT_32_SCAN_CHAIN
   if (bus_id) temp |= (bus_id & 0x00000007);
#  endif // SUPPORT_32_SCAN_CHAIN

   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0,
                          A_VMC_SCAN_ID + 4 * channel, temp);
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1,
                          A_VMC_SCAN_ID + 4 * channel, temp);

} // end CSCScanDiag::mc_scan_setup_chan_id


//****************************************************************************
//* Setup the starting address of scan and the offset of the current line.
//*  New Code
//****************************************************************************
void
CSCScanDiag::mc_scan_setup_address(csc::UINT32 run_ptr, csc::UINT32 offset)
{

   run_ptr &= 0x00FFFFFF;
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_SCAN_RUN_PTR, run_ptr);
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_SCAN_RUN_PTR, run_ptr);

   //***************************************************************************
   //* If offset is greater than 71, the offset is ignored.
   //***************************************************************************
   if (offset >= 72) {
       offset = 0;
   }

   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0,A_VMC_SCAN_RUN_OFFSET,offset);
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1,A_VMC_SCAN_RUN_OFFSET,offset);

} // end CSCScanDiag::mc_scan_setup_address


#if (SUPPORT_32_SCAN_CHAIN)
//****************************************************************************
//* To check whether the board is 32 or 16 scan chain support
//****************************************************************************
void
CSCScanDiag::findMaxBusWidth(void)
{

   csc::UINT32          readback;

   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_SCAN_CSR, 0x084);
   pDPIN96->readPageDPIN96Reg( dpin96::Page_MemCtrl_0, A_VMC_SCAN_CSR, readback);
   if (readback & 0x04) {
       m_max_bus_width = 16;
   }
   else {
       m_max_bus_width = 8;
   }
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_SCAN_CSR, 0x080);

} // end CSCScanDiag::findMaxBusWidth
#endif  // SUPPORT_32_SCAN_CHAIN

//****************************************************************************
//* Run a pattern burst of at least 8K vectors, to test out
//* background reload of SRAM, as well as DRAM refresh.
//* load_dram argument indicates whether to load the pattern data into DRAM,
//* or simply run the pattern burst repeatedly, allowing us to check the
//* data retention capability of DRAM.
//****************************************************************************
CSC::Diag::teDiagResult
CSCScanDiag::mc_basic_pattern_burst(
 csc::UINT32  section,
 int          brdOffset,
 bool         load_dram
)
{

   static unsigned int expectFailCount[48];

   int          match;
   unsigned int attemp;
   unsigned int end_attemp;
   csc::UINT32  chan_id;
   //csc::UINT32  omniPage;
   //csc::UINT32  omniSection;
   csc::UINT32  ICsection;
   //csc::UINT32  mcPage;
   //csc::UINT32  mcSection;
   csc::UINT32  ICpage;
   csc::UINT32  expectLFSR[MAX_SCAN_BUS_WIDTH + 1];
   csc::UINT32  numFail         = 0;
   const int    omniAllPage     = dpin96::Page_Omni_All;
   const int    omniAllSection  = OMNI;
   const int    mcAllPage       = dpin96::Page_MemCtrl_All;
   CSC::Diag::teDiagResult result          = CSC::Diag::keCalDiagPass;
   int          allPins         = pDPIN96->getVPM()->getBoardAll();

   //***********************************************************************
   //* Create scan bus mapping array
   //* If channel is not assigned in parameter file, the random number
   //* generator will provide the channel number;
   //* Since today's date is used as the seed, the selected channels will
   //* be the same for the same day test.
   //***********************************************************************
   time_t currTime;
   time(&currTime);
   struct tm gmtimeBuf;
   struct tm *time_data = gmtime_r(&currTime, &gmtimeBuf);
   unsigned int seed = time_data->tm_year * 200 + (time_data->tm_mon + 1) * 100 + time_data->tm_mday;

   for (unsigned int i = 0; i < MAX_SCAN_BUS_WIDTH; i++) {
       if (i < m_scan_bus_width) {
           if (m_scan_bus_chan_map[i] == 999) {
               while (1) {
                   match   = 0;
                   chan_id = rand_r(&seed) % 48;
                   for (unsigned int j = 0; j < MAX_SCAN_BUS_WIDTH; j++) {
                       if (chan_id == m_scan_bus_chan_map[j]) {
                           match = 1;
                           break;
                       }
                   }
                   if (match == 0) {
                       break;
                   }
               }
               m_scan_bus_chan_map[i] = chan_id;
           }
       }
       else {
           m_scan_bus_chan_map[i] = 9999;
       }
   }

	sprintf(m_speBuf, "MCFPGA VMC scan test, Asic %u", section); 
	//m_DCInterface->m_dlog->DLogSubtitle( m_speBuf );

   int        num_cycles_to_run     = m_num_vectors_functional - 1;
   static int pattern_start_address = m_start_address;

   //***********************************************************************
   //* If we are changing the start address, then we must
   //* load DRAM on every loop iteration (pattern burst).
   //***********************************************************************
   if (m_address_increment != 0)  {
      load_dram = true;
   }

   setSlice(section - MCFPGA0);

   switch (section)  {
       case MCFPGA0:
       case OMNI0:
           //omniPage    = dpin96::Page_Omni_0;
           //omniSection = OMNI0;
           //mcPage      = dpin96::Page_MemCtrl_0;
           break;
       case MCFPGA1:
       case OMNI1:
           //omniPage    = dpin96::Page_Omni_1;
           //omniSection = OMNI1;
           //mcPage      = dpin96::Page_MemCtrl_1;
           break;
       default:
           cerr << "Unknown MC section selected in mc_vmc_scan_test." << endl;
           break;
   }

   //mcSection = section;
   ICpage    = dpin96::Page_IC_0;
   ICsection = IC0;

   initDpin96Board(brdOffset);

   setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);

   //***********************************************************************
   //* load vector memory
   //***********************************************************************
   load_test_pattern_basic(mcAllPage, pattern_start_address,
                          m_num_vectors_functional, m_scan_bus_width,
                          expectFailCount, expectLFSR, load_dram);

   end_attemp = NUM_SCAN_ERROR_INJECT + num_cycles_to_run / 0x0080000;

   //***********************************************************************
   //* Set SF fail loopback from IC to Omni.
   //***********************************************************************
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   //***********************************************************************
   //* Then do my setups, although some of these may be redundant.
   //***********************************************************************
   setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run + 1,
                      pattern_start_address + (m_num_vectors_functional - 1) );
   setup_history_ram(omniAllPage, brdOffset);

   setup_period_ram(omniAllPage);

   setup_tset(omniAllPage, cd_vplist.get());
   setup_fset(omniAllPage, cd_vplist.get());

   //***********************************************************************
   //* Set pin electronics (PATE) driver & comparator levels.
   //***********************************************************************
   setup_pe(ICpage, 0);
   setup_pe(ICpage, allPins);

   for (attemp = NUM_SCAN_ERROR_INJECT; attemp <= end_attemp; attemp++) {

      //***********************************************************************
      //* Seed the Linear Feedback Shift Reg (LFSR).
      //* It contains the post-run fail signature.
      //* Be sure to set the VP list first.
      //* Init the LFSR _before loading the pattern!  BJW, 2005-03-28
      //***********************************************************************
      pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
      pRT->w_rt_LFSR_init(0);
      pRT->w_rt_vp_set_vp(RT_VP_NULL);

      //***********************************************************************
      //* Inject faults to the vectors
      //***********************************************************************
      scan_inject_faults_basic(mcAllPage, m_num_vectors_functional,
                m_scan_bus_width, expectLFSR, expectFailCount, attemp);

      setup_deep_capture(mcAllPage, pattern_start_address, num_cycles_to_run);

      //***********************************************************************
      //* Reset sequencer and setup vector run
      //***********************************************************************
      prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address,
                                  min(m_num_vectors_functional, 2048));
      prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address,
                                  min(m_num_vectors_functional, 2048));

      //***********************************************************************
      //* Display Omni configuration immediately prior to pattern start.
      //* dumpOmniConfig(omniPage, brdOffset);
      //***********************************************************************

      //***********************************************************************
      //* PG reset -- write to 1, then write back to zero.
      //***********************************************************************
      pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
      PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1);
      // MicroSecDelay::wait(1);
      pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

      //***********************************************************************
      //* Set up start scan address, the offset is hardcoded;
      //* Note: The address setup has to be put immediately before vector run,
      //*       otherwise the scan data will not function properly.
      //***********************************************************************
#     if (SUPPORT_32_SCAN_CHAIN)
      mc_scan_setup_address(m_start_scan_addr, m_offset_scan_addr);
#     else
      mc_scan_setup_address(m_start_scan_addr, 0);
#     endif

      //***********************************************************************
      //* trigger pattern burst
      //* pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
      //***********************************************************************
      pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);

      //***********************************************************************
      //* Wait for pattern run to finish before exiting the
      //* program:  this is important if you want to capture
      //* a complete signal scan in DSIM.
      //***********************************************************************
      numFail += check_pg_busy(dpin96::Page_Omni_0, num_cycles_to_run);
      if (n_board_chnl > 48)  {
          numFail += check_pg_busy(dpin96::Page_Omni_1, 10);
      }

      //***********************************************************************
      //* Stop the omni pattern burst, and shut down the pipe to cache
      //* on MCFPGA.
      //***********************************************************************
      pRT->w_K2write(omniAllSection, R_OM_PG_STOP, 0x1);

      //*****************************************************************
      //* disable run mode
      //*****************************************************************
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR,0x0080);
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR,0x0080);
      PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1);
      // CSCUtilImpl::DMD_wait(1.0e-06);

      int testID = 0;

      numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
      if (n_board_chnl > 48)  {
          testID = m_DCInterface->m_dlog->getTestID() + 10;
          numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
      }

      testID = (m_DCInterface->m_dlog->getTestID() / 10000 + 1) * 10000;
      numFail += displayFailSignature(dpin96::Page_Omni_0, brdOffset,
                          num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
      if (n_board_chnl > 48)  {
          testID += 520;
          numFail += displayFailSignature(dpin96::Page_Omni_1, brdOffset,
                          num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
      }

      scan_channel_data_restore(mcAllPage, m_scan_bus_width, expectFailCount);
   }  // for (attemp)

   //***********************************************************************
   //* read history ram and compare important fields vs. expect data.
   //***********************************************************************

   pattern_start_address += m_address_increment;

   if (numFail > 0)  {
       result = CSC::Diag::keCalDiagFail;
   }

   return(result);

} // end CSCScanDiag::mc_basic_pattern_burst

//****************************************************************************
//* Run a pattern burst of at least 8K vectors, to test out
//* background reload of SRAM, as well as DRAM refresh.
//* load_dram argument indicates whether to load the pattern data into DRAM,
//* or simply run the pattern burst repeatedly, allowing us to check the
//* data retention capability of DRAM.
//****************************************************************************
CSC::Diag::teDiagResult
CSCScanDiag::mc_scan_streaming_verify(
 csc::UINT32  section,
 int          brdOffset,
 bool         load_dram
)
{

   static unsigned int expectFailCount[48];

   int          match;
   csc::UINT32  chan_id;
   //csc::UINT32  omniPage;
   //csc::UINT32  omniSection;
   csc::UINT32  ICsection;
   //csc::UINT32  mcPage;
   //csc::UINT32  mcSection;
   csc::UINT32  ICpage;
   csc::UINT32  expectLFSR[MAX_SCAN_BUS_WIDTH + 1];
   csc::UINT32  numFail           = 0;
   const int    omniAllPage       = dpin96::Page_Omni_All;
   const int    omniAllSection    = OMNI;
   const int    mcAllPage         = dpin96::Page_MemCtrl_All;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   int          allPins           = pDPIN96->getVPM()->getBoardAll();

   //***********************************************************************
   //* Create scan bus mapping array
   //* If channel is not assigned in parameter file, the random number
   //* generator will provide the channel number;
   //* Since today's date is used as the seed, the selected channels will
   //* be the same for the same day test.
   //***********************************************************************
   time_t currTime;
   time(&currTime);
   struct tm gmtimeBuf;
   struct tm *time_data = gmtime_r(&currTime, &gmtimeBuf);
   unsigned int seed = time_data->tm_year * 200 + (time_data->tm_mon + 1) * 100 + time_data->tm_mday;

   for (unsigned int i = 0; i < MAX_SCAN_BUS_WIDTH; i++) {
       if (i < m_scan_bus_width) {
           if (m_scan_bus_chan_map[i] == 999) {
               while (1) {
                   match   = 0;
                   chan_id = rand_r(&seed) % 48;
                   for (unsigned int j = 0; j < MAX_SCAN_BUS_WIDTH; j++) {
                       if (chan_id == m_scan_bus_chan_map[j]) {
                           match = 1;
                           break;
                       }
                   }
                   if (match == 0) {
                       break;
                   }
               }
               m_scan_bus_chan_map[i] = chan_id;
           }
       }
       else {
           m_scan_bus_chan_map[i] = 9999;
       }
   }

	/*sprintf(m_speBuf, "MCFPGA VMC scan test, Asic %d", section);
	m_DCInterface->m_dlog->DLogSubtitle( m_speBuf );*/

   if (m_max_bus_width < 16) {
       /*sout << "The test requires DPIN96 supporting scan chain 16, test skip."
            << " slot:" << pDPIN96->getSlot() << endl;
       m_DCInterface->LogMessage(1,sout);*/
       m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, "", "The test requires DPIN96 supporting scan chain 16, test skip.");
       return(result);
   }

   int        num_cycles_to_run     = m_num_vectors_functional - 1;
   static int pattern_start_address = m_start_address;

   //***********************************************************************
   //* If we are changing the start address, then we must
   //* load DRAM on every loop iteration (pattern burst).
   //***********************************************************************
   if (m_address_increment != 0)  {
      load_dram = true;
   }

   setSlice(section - MCFPGA0);

   switch (section)  {
       case MCFPGA0:
       case OMNI0:
           //omniPage    = dpin96::Page_Omni_0;
           //omniSection = OMNI0;
           //mcPage      = dpin96::Page_MemCtrl_0;
           break;
       case MCFPGA1:
       case OMNI1:
           //omniPage    = dpin96::Page_Omni_1;
           //omniSection = OMNI1;
           //mcPage      = dpin96::Page_MemCtrl_1;
           break;
       default:
           cerr << "Unknown MC section selected in mc_vmc_scan_test." << endl;
           break;
   }

   //mcSection = section;
   ICpage    = dpin96::Page_IC_0;
   ICsection = IC0;

   initDpin96Board(brdOffset);

   setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);

   //***********************************************************************
   //* Then do my setups, although some of these may be redundant.
   //***********************************************************************
   setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run + 1,
                      pattern_start_address + (m_num_vectors_functional - 1) );
   setup_history_ram(omniAllPage, brdOffset);

   setup_period_ram(omniAllPage);

   setup_tset(omniAllPage, cd_vplist.get());
   setup_fset(omniAllPage, cd_vplist.get());

   //***********************************************************************
   //* load vector memory
   //***********************************************************************
   load_test_pattern_streaming(mcAllPage, pattern_start_address,
                          m_num_vectors_functional, m_scan_bus_width,
                          expectFailCount, expectLFSR, load_dram);

   //***********************************************************************
   //* Set SF fail loopback from IC to Omni.
   //***********************************************************************
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   //***********************************************************************
   //* Set pin electronics (PATE) driver & comparator levels.
   //***********************************************************************
   setup_pe(ICpage, 0);
   setup_pe(ICpage, allPins);

   //***********************************************************************
   //* Seed the Linear Feedback Shift Reg (LFSR).
   //* It contains the post-run fail signature.
   //* Be sure to set the VP list first.
   //* Init the LFSR _before loading the pattern!  BJW, 2005-03-28
   //***********************************************************************
   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   pRT->w_rt_LFSR_init(0);
   pRT->w_rt_vp_set_vp(RT_VP_NULL);

   setup_deep_capture(mcAllPage, pattern_start_address, num_cycles_to_run);

   //***********************************************************************
   //* Reset sequencer and setup vector run
   //***********************************************************************
   prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address,
                                  min(m_num_vectors_functional, 2048));
   prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address,
                                  min(m_num_vectors_functional, 2048));

   //***********************************************************************
   //* Display Omni configuration immediately prior to pattern start.
   //* dumpOmniConfig(omniPage, brdOffset);
   //***********************************************************************

   //***********************************************************************
   //* PG reset -- write to 1, then write back to zero.
   //***********************************************************************
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1);
   // MicroSecDelay::wait(1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

   //***********************************************************************
   //* Set up start scan address, the offset is hardcoded;
   //* Note: The address setup has to be put immediately before vector run,
   //*       otherwise the scan data will not function properly.
   //***********************************************************************
   mc_scan_setup_address(m_start_scan_addr, 0);

   //***********************************************************************
   //* trigger pattern burst
   //* pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
   //***********************************************************************
   pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);

   //***********************************************************************
   //* Wait for pattern run to finish before exiting the
   //* program:  this is important if you want to capture
   //* a complete signal scan in DSIM.
   //***********************************************************************
   numFail += check_pg_busy(dpin96::Page_Omni_0, num_cycles_to_run);
   if (n_board_chnl > 48)  {
       numFail += check_pg_busy(dpin96::Page_Omni_1, 10);
   }

   //***********************************************************************
   //* Stop the omni pattern burst, and shut down the pipe to cache
   //* on MCFPGA.
   //***********************************************************************
   pRT->w_K2write(omniAllSection, R_OM_PG_STOP, 0x1);

   //*****************************************************************
   //* disable run mode
   //*****************************************************************
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR,0x0080);
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR,0x0080);
   PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1);

   int testID = 0;
   numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
   if (n_board_chnl > 48)  {
       testID = m_DCInterface->m_dlog->getTestID() + 10;
       numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
   }

   testID = (m_DCInterface->m_dlog->getTestID() / 10000 + 1) * 10000;
   numFail += displayFailSignature(dpin96::Page_Omni_0, brdOffset,
                       num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   if (n_board_chnl > 48)  {
       testID += 520;
       numFail += displayFailSignature(dpin96::Page_Omni_1, brdOffset,
                       num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   }

   //***********************************************************************
   //* read history ram and compare important fields vs. expect data.
   //***********************************************************************

   pattern_start_address += m_address_increment;

   if (numFail > 0)  {
       result = CSC::Diag::keCalDiagFail;
   }

   return(result);

} // end CSCScanDiag::mc_scan_streaming_verify


//****************************************************************************
//*
//****************************************************************************
CSC::Diag::teDiagResult
CSCScanDiag::scan_stress_burst(
 csc::UINT32  section,
 int          brdOffset,
 bool         load_dram
)
{

   static unsigned int expectFailCount[48];

   int          match;
   csc::UINT32  chan_id;
   //csc::UINT32  omniPage;
   //csc::UINT32  omniSection;
   csc::UINT32  ICsection;
   //csc::UINT32  mcPage;
   //csc::UINT32  mcSection;
   csc::UINT32  ICpage;
   csc::UINT32  expectLFSR[MAX_SCAN_BUS_WIDTH + 1];
   csc::UINT32  numFail           = 0;
   const int    omniAllPage       = dpin96::Page_Omni_All;
   const int    omniAllSection    = OMNI;
   const int    mcAllPage         = dpin96::Page_MemCtrl_All;
   int          allPins           = pDPIN96->getVPM()->getBoardAll();
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;

   //***********************************************************************
   //* Create scan bus mapping array
   //* If channel is not assigned in parameter file, the random number
   //* generator will provide the channel number;
   //* Since today's date is used as the seed, the selected channels will
   //* be the same for the same day test.
   //***********************************************************************
   time_t currTime;
   time(&currTime);
   struct tm gmtimeBuf;
   struct tm *time_data = gmtime_r(&currTime, &gmtimeBuf);
   unsigned int seed = time_data->tm_year * 200 + (time_data->tm_mon + 1) * 100 + time_data->tm_mday;

   for (unsigned int i = 0; i < MAX_SCAN_BUS_WIDTH; i++) {
       if (i < m_scan_bus_width) {
           if (m_scan_bus_chan_map[i] == 999) {
               while (1) {
                   match   = 0;
                   chan_id = rand_r(&seed) % 48;
                   for (unsigned int j = 0; j < MAX_SCAN_BUS_WIDTH; j++) {
                       if (chan_id == m_scan_bus_chan_map[j]) {
                           match = 1;
                           break;
                       }
                   }
                   if (match == 0) {
                       break;
                   }
               }
               m_scan_bus_chan_map[i] = chan_id;
           }
       }
       else {
           m_scan_bus_chan_map[i] = 9999;
       }
   }

	sprintf(m_speBuf, "MCFPGA VMC scan test, Asic %u", section);   
	//m_DCInterface->m_dlog->DLogSubtitle( m_speBuf );

   static int pattern_start_address = m_start_address;

   //***********************************************************************
   //* If we are changing the start address, then we must
   //* load DRAM on every loop iteration (pattern burst).
   //***********************************************************************
   if (m_address_increment != 0)  {
      load_dram = true;
   }

   setSlice(section - MCFPGA0);

   switch (section)  {
       case MCFPGA0:
       case OMNI0:
           //omniPage    = dpin96::Page_Omni_0;
           //omniSection = OMNI0;
           //mcPage      = dpin96::Page_MemCtrl_0;
           break;
       case MCFPGA1:
       case OMNI1:
           //omniPage    = dpin96::Page_Omni_1;
           //omniSection = OMNI1;
           //mcPage      = dpin96::Page_MemCtrl_1;
           break;
       default:
           cerr << "Unknown MC section selected in mc_vmc_scan_test." << endl;
           break;
   }

   //mcSection = section;
   ICpage    = dpin96::Page_IC_0;
   ICsection = IC0;

   initDpin96Board(brdOffset);

   setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);

   //***********************************************************************
   //* load vector memory
   //***********************************************************************
   load_test_pattern_stress(mcAllPage, pattern_start_address,
                          m_scan_bus_width, expectFailCount, expectLFSR,
                          load_dram);

   //***********************************************************************
   //* Set SF fail loopback from IC to Omni.
   //***********************************************************************
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   //***********************************************************************
   //* Then do my setups, although some of these may be redundant.
   //***********************************************************************
   setup_uram(omniAllPage, pattern_start_address, m_stress_total_cycles,
                      pattern_start_address + (m_stress_total_cycles - 1) );
   setup_history_ram(omniAllPage, brdOffset);

   setup_period_ram(omniAllPage);

   setup_tset(omniAllPage, cd_vplist.get());
   setup_fset(omniAllPage, cd_vplist.get());

   //***********************************************************************
   //* Set pin electronics (PATE) driver & comparator levels.
   //***********************************************************************
   setup_pe(ICpage, 0);
   setup_pe(ICpage, allPins);

   //***********************************************************************
   //* Seed the Linear Feedback Shift Reg (LFSR).
   //* It contains the post-run fail signature.
   //* Be sure to set the VP list first.
   //* Init the LFSR _before loading the pattern!  BJW, 2005-03-28
   //***********************************************************************
   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   pRT->w_rt_LFSR_init(0);
   pRT->w_rt_vp_set_vp(RT_VP_NULL);

   //***********************************************************************
   //* Inject faults to the vectors
   //***********************************************************************
   scan_inject_faults_stress(mcAllPage, m_scan_bus_width, expectLFSR,
                                                          expectFailCount);

   setup_deep_capture(mcAllPage, pattern_start_address,
                        m_stress_total_cycles);

   //***********************************************************************
   //* Reset sequencer and setup vector run
   //***********************************************************************
   prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address,
                               min(m_stress_total_cycles, 2048));
   prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address,
                               min(m_stress_total_cycles, 2048));

   //***********************************************************************
   //* Display Omni configuration immediately prior to pattern start.
   //* dumpOmniConfig(omniPage, brdOffset);
   //***********************************************************************

   //***********************************************************************
   //* PG reset -- write to 1, then write back to zero.
   //***********************************************************************
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

   //***********************************************************************
   //* Set up start scan address, the offset is hardcoded;
   //* Note: The address setup has to be put immediately before vector run,
   //*       otherwise the scan data will not function properly.
   //***********************************************************************
   mc_scan_setup_address(m_start_scan_addr, 0);

   //***********************************************************************
   //* trigger pattern burst
   //* pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
   //***********************************************************************
   pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);

   //***********************************************************************
   //* Wait for pattern run to finish before exiting the
   //* program:  this is important if you want to capture
   //* a complete signal scan in DSIM.
   //***********************************************************************
   numFail += check_pg_busy(dpin96::Page_Omni_0, 10);
   if (n_board_chnl > 48)  {
       numFail += check_pg_busy(dpin96::Page_Omni_1, 10);
   }

   //***********************************************************************
   //* Stop the omni pattern burst, and shut down the pipe to cache
   //* on MCFPGA.
   //***********************************************************************
   pRT->w_K2write(omniAllSection, R_OM_PG_STOP, 0x1);

   //*****************************************************************
   //* disable run mode
   //*****************************************************************
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR,0x0080);
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR,0x0080);
   PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1);

   int testID = 0;
   numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
   if (n_board_chnl > 48)  {
       testID = m_DCInterface->m_dlog->getTestID() + 10;
       numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
   }

   testID = (m_DCInterface->m_dlog->getTestID() / 10000 + 1) * 10000;
   numFail += displayFailSignature(dpin96::Page_Omni_0, brdOffset,
                                   m_stress_total_cycles, expectFailCount, expectLFSR, testID);
   if (n_board_chnl > 48)  {
       testID = m_DCInterface->m_dlog->getTestID() + 10;
       numFail += displayFailSignature(dpin96::Page_Omni_1, brdOffset,
                                       m_stress_total_cycles, expectFailCount, expectLFSR, testID);
   }

// scan_channel_data_restore(mcAllPage, m_scan_bus_width, expectFailCount);

   //***********************************************************************
   //* read history ram and compare important fields vs. expect data.
   //***********************************************************************

   pattern_start_address += m_address_increment;

   if (numFail > 0)  {
       result = CSC::Diag::keCalDiagFail;
   }

   return(result);

} // end CSCScanDiag::scan_stress_burst


// Added by Ben White, 2005-APR-26
// This will embed a version string in the compiled code.

#if defined(DEBUG_MODE)
std::string CSCScanDiag::m_buildFlavor = "Diags library compiled for FLAVOR=debug";
#endif

#if defined(RELEASE_MODE)
std::string CSCScanDiag::m_buildFlavor = "Diags library compiled for FLAVOR=release";
#endif

