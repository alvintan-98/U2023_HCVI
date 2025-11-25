/**********************************************************************
 * Module:  MCDramDiag.cpp
 *
 * Author:  Ben White
 *          Copyright 2005, Credence Systems Corporation
 *
 * Purpose: DPIN96 Vector Memory DRAM/SRAM Diagnostics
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
#include "cosmlib/exception/BaseException.h"

#include "climits"
#include <vector>
#include <string>
#include "DibuTriggerRouter.h"
#include <map>

#include "CSCMCDramDiag.h"
#include "CDPin96BoardDiag.h"         // DP96_MAX_PINS

#include <sys/time.h>

#define CSC_BENCHMARK_EN
#include "CSCTracer.h"
#include <cstdio>
#include <stdexcept>
#include "CSCHostInfo.h"
#include<iostream>
#include <sstream>
#include "PhxUtils.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>


#define STREAM_LOAD_FAULTS     60

#if (STREAM_LOADING_TEST_ENABLE)
const unsigned int      type_loading_direct = 0;
const unsigned int      type_loading_stream = 1;
#endif

// 2004-JUN-22:  burst write works on hardware and in DSIM (with extra waits).
//               burst read has failures in hardware, and causes DSIM to hang.
#define BURST_WRITE  (1)
#define BURST_READ   (1)
#undef  BURST_WRITE
#undef  BURST_READ

using namespace std;
using LTXC::Cosmos::MicroSecDelay;

//#undef DPIN96_REV_C
//#define DPIN96_REV_C 1
//#define DPIN96_VMC  1
//#undef DPIN96_VMC

// Modify this constant when we want to activate the fix of CR 99575.
const csc::UINT32  OLD_REV_DRAM_MAPPING = 0xFFFFFFFF;  // 0x00040303;

const unsigned int EXP_PER_LOOP_SIZE   = 1000000;

const double INFINITE = 1e+99;

const csc::UINT32	VMC_VLC_CSR_ADRS		= 0x00804080;
const csc::UINT32	VMC_VLC_CSR_RAM_TYPE	= 0x80000000;
const csc::UINT32	VMC_VLC_CSR_64M_VEC		= 0x40000000;
const csc::UINT32	VMC_VLC_CSR_VEC_DEPTH	= 0x20000000; // Software setting

#if defined(DPIN96_REV_B)
   const int NUM_WORDS_PER_VECT    = 6;
#else
   const int NUM_WORDS_PER_VECT    = 7;
   const int NUM_WORDS_PER_CAPTURE = 3;
#endif

// TODO:  Add these to dmd_addr.h
//  The "alt" address is used to work-around a bug in the BI firmware.
#define A_VMC_VLC_DIRECT_ACCESS_ALT  A_VMC_VLC_DIRECT_ACCESS_0
#define A_VMC_CLC_DIRECT_ACCESS_ALT  A_VMC_CLC_DIRECT_ACCESS_0

// Choose one of the above two incr values, depending on which
// access port we are using.
#if 1
#define VLC_CACHE_ADDR        A_VMC_VLC_DIRECT_ACCESS_ALT
#define CLC_CACHE_ADDR        A_VMC_CLC_DIRECT_ACCESS_ALT
#define VMC_CACHE_INCREMENT   (8)
#else
#define VLC_CACHE_ADDR        A_VMC_VLC_DIRECT_ACCESS
#define CLC_CACHE_ADDR        A_VMC_CLC_DIRECT_ACCESS
#define VMC_CACHE_INCREMENT   (4)
#endif



// This is the rev B pattern definition.
// Pattern is shown here 6 words per line for readability.
// Lower 48 bits are vector control data; uper 144 bits are // per-channel vector data.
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
//   D69-69:  FC_start  (fail capture start)
//   D70-70:  FC_end    (fail capture end)
//   D71-71:  Assert Scan Data
//   D72-75:  Op code (see definitions in Sierra)
//
// Per-channel vector data definitions are (from the DPIN96 Timing SRS):
//   D80-127:   M/A port data  (INH)
//   D128-175:  N/B port data  (data)
//   D176-223:  O/C port data  (mask)

// Rev VMC:
//   D71-71:  spare
//   D72-76:  Op code
//   D76-79:  spare
//   Opcodes:  0=increment, 1=repeat, 2=scan incr, 3=scan rpt, 4=loop1 head,
//   5=loop2 head, 8=jump, 0xc=LoopTo1, 0xd=LoopTo2, 0x10=CLoad

// Pattern2 is a "do nothing" or background pattern that can be
// loaded repeatedly.  It uses a drive low (fset = 1) and compare
// low (channel data = x00 binary) pattern, which should always pass.
// Again, see the Timing SRS for more explanation.

// Vector format for DPIN96 MC Rev C firmware.
static csc::UINT32 test_pattern2_rev_c[] = {
   // STV=1 on all vectors
   // Same STIL tag on each vector
   // Drive Lo, Compare Lo, no repeats.
   //   w0          w1         w2          w3          w4          w5          w6
   0x00020000, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };

// Vector format for DPIN96 MC Rev C firmware.
static csc::UINT32 test_pattern2_vmc[] = {
   // STV=1 on all vectors
   // Same STIL tag on each vector
   // Drive Lo, Compare Lo, no repeats.
   //   w0          w1         w2          w3          w4          w5          w6
   0x00020000, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   //                      0x00000001   D64-64 = STV
   //                      0x00001F00   D72-76 = opcode
   };

static csc::UINT32 test_pattern_exit_vmc[] = {
   // STV=1 on all vectors
   // Same STIL tag on each vector
   // Drive Lo, Compare Lo, no repeats.
   // Opcode 1F = halt/exit
   //   w0          w1         w2          w3          w4          w5          w6
   0x99990000, 0x00000000, 0x00001F01, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   //                      0x00000001   D64-64 = STV
   //                      0x00001F00   D72-76 = opcode
   };


static csc::UINT32 test_pattern_ce_rev_c[] = {
  // STV=1 on all vectors
   // Same STIL tag on each vector
   // Drive Lo, Compare Lo, no repeats.
   //   w0          w1         w2          w3          w4          w5          w6
   0x00020001, 0x00001999, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
static csc::UINT32 test_pattern_ce_vmc[] = {
   // STV=1 on all vectors
   // Same STIL tag on each vector
   // Drive Lo, Compare Lo, no repeats.
   //   w0          w1         w2          w3          w4          w5          w6
   0x00020001, 0x00001999, 0x00000101, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   //          0x00000001               D32-63 = operand (rpt count)
   //                      0x00000001   D64-64 = STV
   //                      0x00001F00   D72-76 = opcode  (01=repeat)
   };

static csc::UINT32 test_pattern2a[] = {
   // STV=1 on all vectors
   // Same STIL tag on each vector (0x1234)
   // Drive Lo, Compare Lo, no repeats.
   //   w0          w1         w2          w3          w4          w5          w6
   0x12340000, 0x00000000, 0x00000010, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
const int NUM_VECTORS_PATTERN2A =
   (sizeof(test_pattern2a)/(sizeof(csc::UINT32)*7));

static csc::UINT32 test_pattern_loopStart_rev_c[] = {
   // STV=0 on all vectors
   // Same STIL tag = 3 (loop start)
   // Drive Hi (data-independent), Compare Lo, opcode = loop start (0x8).
   // Loop count = 0, this will be inserted dynamically.
   //   w0          w1         w2          w3          w4          w5          w6
   0x00030001, 0x00000000, 0x00000801, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
static csc::UINT32 test_pattern_loopStart_vmc[] = {
   // STV=0 on all vectors
   // Same STIL tag = 3 (loop start)
   // Drive Hi (data-independent), Compare Lo, opcode = loop1 head (0x04).
   // Loop count = 0, this will be inserted dynamically.
   //   w0          w1         w2          w3          w4          w5          w6
   0x00030001, 0x00000000, 0x00000401, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   //                            1F    Opcode, D72:76
   };

static csc::UINT32 test_pattern_loopEnd_rev_c[] = {
   // STV=1 on all vectors
   // Same STIL tag = 4 (loop 1 end)
   // Drive Hi (data-independent), Compare Lo, opcode = loop 1 end (0xF).
   // Loop count = X (don't care).
   //   w0          w1         w2          w3          w4          w5          w6
   0x00040001, 0x00000000, 0x00000F01, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
static csc::UINT32 test_pattern_loopEnd_vmc[] = {
   // STV=1 on all vectors
   // Same STIL tag = 4 (loop 1 end)
   // Drive Hi (data-independent), Compare Lo, opcode = loopto 1 end (0x0C).
   // Loop count = X (don't care).
   //   w0          w1         w2          w3          w4          w5          w6
   0x00040001, 0x00000000, 0x00000C01, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   //                            1F    Opcode, D72:76
   };



// offical xtor for SPE controller rev 2
CSCMCDramDiag::CSCMCDramDiag(int slot, CTaskBase *DCInterface) :
   m_firmwareLevel (keDpin96_unknown)

{
   m_slot   = slot;
   m_DCInterface = DCInterface;

   setSlot(slot);
   sout.clear();
   // Note:  this is a big allocation here (16 million units each).  Hopefully
   // it won't cause out-of-memory problems.
   m_capMemSTILtag    = new unsigned short[MAX_CAPTURE_MEMORY_DEPTH];
   m_capMemSTILoffset = new unsigned short[MAX_CAPTURE_MEMORY_DEPTH];

   m_strTemp = "";
   initCounter();
}

// Dtor
CSCMCDramDiag::~CSCMCDramDiag()
{
   if (m_capMemSTILtag != 0)  {
      delete [] m_capMemSTILtag;
      m_capMemSTILtag = 0;
   }
   if (m_capMemSTILoffset != 0)  {
      delete [] m_capMemSTILoffset;
      m_capMemSTILoffset = 0;
   }

   m_s_pattern_basic.clear();
   m_s_pattern_stress.clear();
   sout.flush();

   m_s_datalog_level.clear();
   m_s_dram_start_addr.clear();
   m_s_dram_num_vectors.clear();
   m_s_num_vectors_stat.clear();
   m_s_num_vectors_func.clear();
   m_s_max_addr_bit.clear();
   m_s_start_addr.clear();
   m_s_addr_inc.clear();
   m_s_max_fail.clear();
   m_s_mc_init.clear();
   m_s_period.clear();
   m_s_period_decr.clear();
   m_s_reload_count.clear();
   m_s_num_loops.clear();
   m_s_lastRepeat.clear();
   m_s_quick.clear();
   m_strTemp.clear();

   pDPIN96 = 0;
   pRT = 0;
   m_DCInterface = 0;

   m_capMemtypePassFail = 0;
   m_capMemtypeDUTdata = 0;
   m_capMemChanData = 0;
}


static char myToUpper(char c)
{
   // re-cast the type, and call the system
   // version of toupper().
   int n = toupper((int) c);
   return ((char ) n);
}


// Parse / interpret environment variables pertaining to MC diags.
//##ModelId=4194F3F80398
void CSCMCDramDiag::UpdateCharParams()
{
   char  datalog_level[255];
   csc::UINT32  regData;

   const char *chTemp = 0;
   if(!DiagSupportLib::GetCharParameter("DATALOG_LEVEL", chTemp )){
	   chTemp = "";
   }

   m_s_datalog_level = chTemp;
   if ((m_s_datalog_level.c_str() == 0) || (m_s_datalog_level == ""))  {
      m_datalog_level = keDatalogAll;
   }
   else  {
      strcpy(datalog_level , m_s_datalog_level.c_str() );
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
            m_datalog_level = keDatalogPass; }
   }

   if(!DiagSupportLib::GetCharParameter("DRAM_TEST_START_ADDR", chTemp )){
	  chTemp = "";
   }
   m_s_dram_start_addr = chTemp;
   if ((m_s_dram_start_addr.c_str() == 0) || (m_s_dram_start_addr == ""))  {
      m_dram_test_start_addr = 0;
   }
   else  {
      m_dram_test_start_addr = strtol(m_s_dram_start_addr.c_str(), 0, 16) + 0;
   }

   if(!DiagSupportLib::GetCharParameter("DRAM_TEST_NUM_VECTORS", chTemp )){
	   chTemp = "";
   }
   m_s_dram_num_vectors = chTemp;
   if ((m_s_dram_num_vectors.c_str() == 0) || (m_s_dram_num_vectors == ""))  {
      //m_dram_test_start_addr = 65536;
       m_dram_test_num_vectors = 65536;
   }
   else  {
      m_dram_test_num_vectors = strtol(m_s_dram_num_vectors.c_str(), 0, 10) + 0;
   }

   if(!DiagSupportLib::GetCharParameter("NUM_VECTORS_STATIC", chTemp )){
	   chTemp = "";
   }
   m_s_num_vectors_stat = chTemp;
   if ((m_s_num_vectors_stat.c_str() == 0) || (m_s_num_vectors_stat == ""))  {
      m_num_vectors_static = 8192;
   }
   else  {
      // convert num vectors string to integer, and assume the value is
      // decimal.
      m_num_vectors_static = strtol(m_s_num_vectors_stat.c_str(), 0, 10) + 0;
   }

   ///<SPR_128061>	This parameter is commented in the "dcParams.xml" file
   if(!DiagSupportLib::GetCharParameter("MAX_ADDR_BIT", chTemp )){
	   chTemp = "";
   }
   m_s_max_addr_bit = chTemp;
   ///</SPR_128061>
   if ((m_s_max_addr_bit.c_str() == 0) || (m_s_max_addr_bit == ""))  {
      unsigned int depth = pDPIN96->getFeature()->getVectorMemoryDepth();
	switch ( depth ) {
		case VMEM_DEPTH_16MILLION :
			m_max_addr_bit = 23;
		break;
		case VMEM_DEPTH_32MILLION :
			m_max_addr_bit = 24;
		break;
		case VMEM_DEPTH_64MILLION :
			pDPIN96->readPageDPIN96Reg( dpin96::Page_MemCtrl_0, VMC_VLC_CSR_ADRS, regData );
			bool _64Menabled =
				regData & VMC_VLC_CSR_RAM_TYPE
					&&
				regData & VMC_VLC_CSR_64M_VEC
					&&
				regData & VMC_VLC_CSR_VEC_DEPTH ;
			if ( _64Menabled ){
				m_max_addr_bit = 25;
			}
			else{
				m_max_addr_bit = 24 ;
			}
			break;
	}
   }
   else  {
      // convert string to integer, and assume the value is decimal.
      m_max_addr_bit = strtol(m_s_max_addr_bit.c_str(), 0, 10) + 0;
   }

   if(!DiagSupportLib::GetCharParameter("NUM_VECTORS_FUNCTIONAL", chTemp )){
	   chTemp = "";
   }
   m_s_num_vectors_func = chTemp;
   if ((m_s_num_vectors_func.c_str() == 0) || (m_s_num_vectors_func == ""))  {
      m_num_vectors_functional = 8192;
   }
   else  {
      // convert num vectors string to integer, and assume the value is
      // decimal.
      m_num_vectors_functional = strtol(m_s_num_vectors_func.c_str(), 0, 10) + 2;
   }

   if(!DiagSupportLib::GetCharParameter("START_ADDR", chTemp )){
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

   if(!DiagSupportLib::GetCharParameter("ADDR_INC", chTemp )){
	   chTemp = "";
   }
   m_s_addr_inc = chTemp;
   if ((m_s_addr_inc.c_str() == 0) || (m_s_addr_inc == ""))  {
      m_address_increment = 0;
   }
   else  {
      m_address_increment = strtol(m_s_addr_inc.c_str(), 0, 16);
   }

   if(!DiagSupportLib::GetCharParameter("MAX_FAIL", chTemp )){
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

   if(!DiagSupportLib::GetCharParameter("INIT", chTemp )){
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
      // convert period string to integer, and assume the value is hex.
      setPeriod((unsigned int) strtol(m_s_period.c_str(), 0, 16));
   }

   if(!DiagSupportLib::GetCharParameter("PERIOD_DECR", chTemp )){
	   chTemp = "";
   }
   m_s_period = chTemp;
   if ((m_s_period.c_str() == 0) || (m_s_period == ""))  {
      // default is not to do any auto-decrement.
      m_period_decr = ((unsigned int) 0);
   }
   else  {
      // convert auto-decr string to integer, and assume the value is hex.
      m_period_decr = ((unsigned int) strtol(m_s_period.c_str(), 0, 16));
   }

   if(!DiagSupportLib::GetCharParameter("RELOAD_COUNT", chTemp )){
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


   if(!DiagSupportLib::GetCharParameter("NUM_LOOPS", chTemp )){
	   chTemp = "";
   }
   m_s_num_loops = chTemp;
   if ((m_s_num_loops.c_str() == 0) || (m_s_num_loops == ""))  {
      m_num_loops = 1000;
   }
   else  {
      // convert num loops string to integer, and assume the value is
      // decimal.
      m_num_loops = strtol(m_s_num_loops.c_str(), 0, 10) ;
   }

   // Calculate default sleep interval for use in simulation runs.
   // It depends on the number of channels being simulated.
   m_sleep_interval = ((n_board_chnl / 8) + 1) * 2;

   // Replace the default vector pattern with the user-specified
   // patterns, if any.
   m_s_pattern_basic.resize( NUM_WORDS_PER_VECT );
   for (int i=0; i < NUM_WORDS_PER_VECT; i++)  {
      stringstream propertyName;
      propertyName << "MC_BASIC_PATTERN" << i;
      if(!DiagSupportLib::GetCharParameter(propertyName.str().c_str(), chTemp )){
		  chTemp = "";
	  }
      m_s_pattern_basic[i] = chTemp;
      if ((m_s_pattern_basic[i].c_str() == 0) || (m_s_pattern_basic[i] == ""))  {
         // test_pattern2[i] = default value;
      }
      else  {
         // convert pattern string to unsigned int.  Assume the value is hex.
         test_pattern2_rev_c[i] =  strtoul(m_s_pattern_basic[i].c_str(), 0, 16);
         test_pattern2_vmc[i]   = test_pattern2_rev_c[i];
      }
   }

   m_s_pattern_stress.resize( NUM_WORDS_PER_VECT );
      for (int i=0; i < NUM_WORDS_PER_VECT; i++)  {
      stringstream propertyName;
      propertyName << "DRAM_STRESS_PATTERN" << i;
      if(!DiagSupportLib::GetCharParameter(propertyName.str().c_str(), chTemp )){
		  chTemp = "";
	  }
      m_s_pattern_stress[i] = chTemp;
   }

	///<SPR_128061> Does not exist in the "dcParams.xml" file
   if(!DiagSupportLib::GetCharParameter("LAST_REPEAT", chTemp )){
	   chTemp = "";
   }
	m_s_lastRepeat = chTemp;
	///</SPR_128061>
	if(!DiagSupportLib::GetCharParameter( "TEST_DETAIL_LEVEL", chTemp )){
		chTemp = "";
	}
	m_s_quick = chTemp;

}


void CSCMCDramDiag::setFirmwareLevel(teFirmwareLevel level)
{
   // Set the flag indicating if the hardware is VMC firmware or other.
   m_firmwareLevel = level;
}

CSCMCDramDiag::teFirmwareLevel CSCMCDramDiag::getFirmwareLevel(void)
{
   // Return a flag indicating if the hardware is VMC firmware or other.
   return(m_firmwareLevel);
}

// Use the same rules for determining firmware revision as used in the
// CSCDPIN96VecBlkTrnsp_RevC class.  That's where this function was copied
// from.
void CSCMCDramDiag::checkFirmware( )
{
    setFirmwareLevel(keDpin96_unknown);
    CSCFPGAVersion m_fpga0( "MC0", 0, 0, 0 );
    CSCFPGAVersion m_fpga1( "MC1", 0, 0, 0 );
    csc::UINT32  mcPage;

    CSCTHConfigMap    *pTHConfig   = CSCTHConfigMap::getInstance();
    csc::teOnlineMode testerMode   = pTHConfig->get_THConfigMode();


    CSCFPGAVersion vmcFPGA ( "MC0", 4, 0, 0 );

    if ( testerMode == csc::keOnline ) {

      csc::UINT32 uiMajor = 0;
      csc::UINT32 uiMinor = 0;
      csc::UINT32 uiBuild = 0;
      for (csc::UINT32 mc_num =0; mc_num < 2; mc_num++ ) {
         switch (mc_num) {
         case 0:
            mcPage      = dpin96::Page_MemCtrl_0;
            break;
         case 1:
            mcPage      = dpin96::Page_MemCtrl_1;
            break;
         default:
            cerr << "Unknown MC num selected in " << __func__ << endl;
            break;
         }

        if ( getFirmwareRev( mcPage, uiMajor, uiMinor, uiBuild ) == false) {
          return;
        }

        if( mc_num == 0 ) {
          m_fpga0.setMajorVer( uiMajor );
          m_fpga0.setMinorVer( uiMinor );
          m_fpga0.setBuildVer( uiBuild );
        } else if( mc_num == 1) {
          m_fpga1.setMajorVer( uiMajor );
          m_fpga1.setMinorVer( uiMinor );
          m_fpga1.setBuildVer( uiBuild );
        }
      }

      if( m_fpga0 > vmcFPGA ) {
         setFirmwareLevel(keDpin96_VMC);
      }
      else {
         setFirmwareLevel(keDpin96_Rev_C);
      }
    }

    if (getenv("DMD_DPIN96_VMC") != NULL){
       setFirmwareLevel(keDpin96_VMC);
    }


}

bool CSCMCDramDiag::getFirmwareRev( csc::UINT32 mcPage, csc::UINT32 &major,
         csc::UINT32 &minor, csc::UINT32 &build )
{
   csc::UINT32 regData = 0;

   if ( pDPIN96->readPageDPIN96Reg( mcPage, A_VMC_FW_REV, regData ) == false ) {
      return false;
   }

   if ((regData == 0xFFFFFFFF) || (regData == 0xFFFFFF )) {
      return false;
   }
   major = (regData >> 16) & 0xFF;
   minor = (regData >> 8 ) & 0xFF;
   build =  regData & 0xFF;
   return true;
}




//##ModelId=4194F3F902F0
void CSCMCDramDiag::setBoardOffset(unsigned int offset)
{
   m_boardOffset = offset;
}

//##ModelId=4194F3F902F9
unsigned int CSCMCDramDiag::getBoardOffset(void)
{
   return(m_boardOffset);
}

void CSCMCDramDiag::initCounter(int maxFail){

    m_passCount = 0;
    m_failCount = 0;

    m_maxFailCount = maxFail;
}

int CSCMCDramDiag::MCDramDiag_init(unsigned int slot, unsigned int slice)
{
   csc::UINT32  mcRev;

   switch (PhxUtils::whatTrigger()) // KRB SPR 133928
   {
    case PhxUtils::trig_phoenix  : break;
    case PhxUtils::trig_d10_bus  : // same call in both cases
    case PhxUtils::trig_d10_star :
        DibuTriggerRouter::routeOneInstTrigger(slot, slot);
        break;
   }

   // Which instrument (device) to test?  Loop through all boards
   // in the testhead, and test those which are Dpin96 type.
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
           /*sout << "n_board_chnl=" << n_board_chnl << " n_omni=" << n_omni << endl;
           m_DCInterface->LogMessage(1,sout);*/

           chk_pg_1brd_offset_cd_vplist_init(getBoardOffset());

           pDPIN96->readPageDPIN96Reg(dpin96::Page_MemCtrl_0, A_MC_REV, mcRev);
			//char         buf_spe[256];
			//sprintf(buf_spe, "--     Firmware Rev 0x%08x", (int)mcRev);
			//m_DCInterface->m_dlog->DLogSubtitle( buf_spe );

           checkFirmware();

           break;
        }
      }
   }

   ///<SPR_128061> Is "UpdateCharParams" call necessary?
   // getEnvir();
   UpdateCharParams();
   ///</SPR_128061>

   return 0;
}


void CSCMCDramDiag::MCDramDiag_cleanup()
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
   pRT = 0;
}


// Reset the memory controller, and init DRAM.
// Gerald says we need to do this once per process,
// or perhaps once per power-up.
//##ModelId=4194F3F8033F
void CSCMCDramDiag::mc_init(csc::UINT32 pageData)
{
   static bool first_time  = true;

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

   switch (getFirmwareLevel()) {
      case keDpin96_Rev_C:
         //sout << "Now doing MC init for rev C " << endl;
         //m_DCInterface->LogMessage(1,sout);
         pDPIN96->writePageDPIN96Reg(pageData, A_MC_RST, 1);
         pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_INIT, 1);
         break;
      case keDpin96_VMC:
         //sout << "Now doing MC init for VMC " << endl;
         //m_DCInterface->LogMessage(1,sout);
         // Andy says that VMC_RST is currently a no-op.  2006-FEB-03.
         pDPIN96->writePageDPIN96Reg(pageData, A_VMC_RST, 1);
         break;
      default:
         //sout << "Unknown firmware - not doing any MC reset " << endl;
         //m_DCInterface->LogMessage(1,sout);
         break;
   }

   //***********************************************************************
   //* Check firmware level of MC
   //***********************************************************************

   for ( int mc_num = 0 ; mc_num < 2; ++mc_num) {
       csc::UINT32 level = pDPIN96->getMCVersion(mc_num);
       if (level > OLD_REV_DRAM_MAPPING) m_newDramMapping[mc_num] = 1;
       else                              m_newDramMapping[mc_num] = 0;
   }

   // do not poll MC_DM_STAT, just wait 10 usec, per Dennis Meyer, 2005-04-27
   PhxUtils::DmdBus_waitSecDly(m_slot, 10.0E-06);
}

// This function will wait until MC_DM_STAT (the Dram
// busy flag) goes low, or until the specified number
// of loop iterations has timed out.  This routine
// assumes that MC_DM_STAT is already high (1) upon
// entry.  If you don't want to blindly assume that,
// then call wait_for_dram_busy().
//##ModelId=4194F3F80348
int CSCMCDramDiag::check_dram_busy(unsigned int pageData, unsigned int timeout)
{
   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_Rev_C) {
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

      // Add a dummy read 
      pDPIN96->readPageDPIN96Reg(pageData, A_MC_DM_STAT, dramStatus);
      if (tmode->getTesterMode() == csc::keSimulation)  {
         sleep(m_sleep_interval);
      }
      else  {
         PhxUtils::DmdBus_waitMicroSecDly(m_slot, 10);
      }

      dramStatus = DRAM_BUSY;
      while ((dramStatus == DRAM_BUSY) && (timeout > 0))  {
         pDPIN96->readPageDPIN96Reg(pageData, A_MC_DM_STAT, dramStatus);
         // sout << "." ;
         if (tmode->getTesterMode() == csc::keSimulation)  {
            sleep(m_sleep_interval);
         }
         else  {
            PhxUtils::DmdBus_waitMicroSecDly(m_slot, 1000);
         }
         timeout--;
      }
      // sout << endl;

      if (timeout == 0)  {
         cerr << "Warning:  timeout occurred in check_dram_busy()!" << endl;
         return (-1);
      }
   }

   return(0);
}



// Check to see if a pattern is running in Omni.
// This checks a single omni only!
//##ModelId=4194F3F8035D
int CSCMCDramDiag::check_pg_busy(unsigned int pageData, csc::UINT64 timeout)
{
   csc::UINT32  pgStatus;
   const unsigned int    PG_BUSY = 1;

   if ((n_board_chnl <= 48)  && (pageData == dpin96::Page_Omni_1))  {
      return(0);
   }

   CSCTesterMode  *tmode = CSCTesterMode::getInstance();

   // Add a dummy read
   pDPIN96->readPageDPIN96Reg(pageData, A_PG_STAT, pgStatus);
   PhxUtils::DmdBus_waitMicroSecDly(m_slot, 10);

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
         PhxUtils::DmdBus_waitMicroSecDly(m_slot, 1000);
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
}


// Check the status of the main DPIN96 instruction FIFO.
// It is 512 words (instructions) deep, but here we will
// pause if the (current) depth exceeds 8 words.
//##ModelId=4194F3F8037B
int CSCMCDramDiag::check_bi_fifo_busy(unsigned int timeout)
{
   csc::UINT32  fifoDepth;
   const unsigned int    MAX_DEPTH = 1;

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
      PhxUtils::DmdBus_waitSecDly(m_slot, 10.0E-06);
      timeout--;
   }
   // sout << endl;

   if (timeout == 0)  {
      cerr << "Warning:  timeout occurred in check_bi_fifo_busy()!" << endl;
      return (-1);
   }

   return(0);
}

void CSCMCDramDiag::increment_VLC_addr(csc::UINT32 pageData, csc::UINT32 offset)
{
   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_VMC) {
      //double delay = 20.0E-06;    // wait interval, in seconds
      //int    timeout = 10;        // BI timeout interval, in units of loop count.

      if ((offset % NUM_WORDS_PER_VECT) == (NUM_WORDS_PER_VECT - 1))  {
         // Increment the vector memory pointer.
         pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x400);
         //PhxUtils::DmdBus_waitSecDly(m_slot, delay);
         //check_bi_fifo_busy(timeout);
      }
   }
}


// Same as above, but operates on Capture memory.
void CSCMCDramDiag::increment_CLC_addr(csc::UINT32 pageData, csc::UINT32 offset)
{
   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_VMC) {
      //double delay = 20.0E-06;    // wait interval, in seconds
      //int    timeout = 10;        // BI timeout interval, in units of loop count.

      if ((offset % (NUM_WORDS_PER_CAPTURE)) == (NUM_WORDS_PER_CAPTURE - 1))  {
         // Increment the vector memory pointer.
         pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CLC_CSR, 0x400);
         //PhxUtils::DmdBus_waitSecDly(m_slot, delay);
         //check_bi_fifo_busy(timeout);
      }
   }
}

// Return value:  true = busy or timeout occurred.
//                false = not busy.
bool CSCMCDramDiag::check_VLD_busy(unsigned int page, unsigned int csr_timeout)
{
   unsigned int singlePage;

   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_VMC) {
      csc::UINT32 csr_busy = 0xffffffff;

      // Broadcast read is not allowed.  Check one page (memory controller) at
      // a time, regardless of page select value supplied by the caller.
      // Check lower memory controller (0).

      for (singlePage = dpin96::Page_MemCtrl_0;
           singlePage <= dpin96::Page_MemCtrl_1; singlePage++) {

         while (((csr_busy & 0x3000000) != 0) && (csr_timeout > 0)) {
            pDPIN96->readPageDPIN96Reg(singlePage, A_VMC_VLC_CSR, csr_busy);
            csr_timeout--;
         }
         if (csr_timeout == 0) {
            sout << "Warning:  timeout while setting VMC_VLD_PTR for page "
            << singlePage << " ! " << endl;
            m_DCInterface->LogMessage(1,sout);
            return(true);
         }
      }
   }

   return(false);
}


// Similar to check_VLD_busy, but checks the capture memory pointer status.
// Return value:  true = busy or timeout occurred.
//                false = not busy.
bool CSCMCDramDiag::check_CLC_busy(unsigned int page, unsigned int csr_timeout)
{
   unsigned int singlePage;

   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_VMC) {
      csc::UINT32 csr_busy = 0xffffffff;

      // Broadcast read is not allowed.  Check one page (memory controller) at
      // a time, regardless of page select value supplied by the caller.
      // Check lower memory controller (0).

      for (singlePage = dpin96::Page_MemCtrl_0;
           singlePage <= dpin96::Page_MemCtrl_1; singlePage++) {

         while (((csr_busy & 0x3000000) != 0) && (csr_timeout > 0)) {
            pDPIN96->readPageDPIN96Reg(page, A_VMC_CLC_CSR, csr_busy);
            csr_timeout--;
         }
         if (csr_timeout == 0) {
            sout << "Warning:  timeout while setting VMC_CLC_PTR for page"
            << singlePage << " ! " << endl;
            m_DCInterface->LogMessage(1,sout);
            return(true);
         }
      }
   }
   return(false);
}


//##ModelId=4194F3F803CC
bool CSCMCDramDiag::write_dram_data(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 pattern, csc::UINT32 count, csc::UINT32 macro,
      csc::UINT32 vecWidth)
{
   csc::UINT32  expectData;
   const int block_addr = (addr >> 11) & 0xFFF;
   bool bResult = true;    // true == pass, false == fail

   // The following steps come from the MC FPGA overview slides.

   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_Rev_C) {
      // Specify DRAM macro
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_MCRO, macro);
   }

   // Set DRAM start address
   /*sout << "Loading " << dec << count << " words to DRAM at addr "
        << hex << addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   if (setVectorAddress(pageData, addr) == false) {
      bResult = false;
   }

   // In VMC, each cache location has its own address, so you can't just write
   // to the same addr 7 times.
   for (unsigned int i=0; i<count; i++)  {
      expectData = i | (block_addr<<RAM_DATA_SHIFT);
      expectData = expectData ^ pattern;
      writeDramWord(pageData, (i%NUM_WORDS_PER_VECT), expectData);
   }
   // Flush once after last write.
   flushVLCtoDram(pageData);

   return(bResult);

}


bool CSCMCDramDiag::write_walk1_data(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 pattern, csc::UINT32 count, csc::UINT32 macro,
      csc::UINT32 vecWidth)
{
   csc::UINT32  expectData;
   bool  result = true;       // true == success, false = fail

   // Set DRAM start address
   /*sout << "Loading " << dec << count << " words to DRAM at addr "
        << hex << addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Start testing at addr == 8; no need to test addr == 0,1,2,4.
   for (unsigned addrBit=3; addrBit<=m_max_addr_bit; addrBit++) {
      unsigned testAddr = 1 << addrBit ;
      unsigned vectorAddr;
      // Test 3 locations at each vector address bit boundary.
      for (vectorAddr = testAddr-1; vectorAddr < testAddr+2; vectorAddr++) {
         if (setVectorAddress(pageData, vectorAddr) == false) {
            result = false;
         }

         unsigned j = testAddr - vectorAddr;

         for (unsigned i=0; i< (unsigned) NUM_WORDS_PER_VECT; i++) {
            // cout << "vectorAddr " << hex << showbase << vectorAddr << "  word " << hex << i << endl;
            expectData = ((i+j)&0xFFFF) | (addrBit << RAM_DATA_SHIFT);
            expectData = expectData ^ pattern;
            writeDramWord(pageData, i, expectData);
         }

         // Flush after each vector (7 words).
         flushVLCtoDram(pageData);
      }
   }

   return(result);

}


bool CSCMCDramDiag::write_capture_ram_walk1_data(csc::UINT32 pageData,
      csc::UINT32 addr,
      csc::UINT32 pattern, csc::UINT32 count)
{
   csc::UINT32  expectData;
   bool  result = true;       // true == success, false = fail

   // Set DRAM start address
   /*sout << "Loading " << dec << count << " words to Capture Mem at addr "
        << hex << addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Start testing at addr == 8; no need to test addr == 0,1,2,4.
   for (unsigned addrBit=3; addrBit<=m_max_addr_bit; addrBit++) {
      unsigned testAddr = 1 << addrBit ;
      unsigned vectorAddr;
      // Test 3 locations at each vector address bit boundary.
      for (vectorAddr = testAddr-1; vectorAddr < testAddr+2; vectorAddr++) {
         if (setCaptureAddress(pageData, vectorAddr) == false) {
            result = false;
         }
         unsigned j = testAddr - vectorAddr;

         for (unsigned i=0; i< (unsigned) NUM_WORDS_PER_CAPTURE; i++) {
            //cout << "vectorAddr " << hex << showbase << vectorAddr << "  word " << hex << i << endl;
            expectData = ((i+j)&0xFFFF) | (addrBit << RAM_DATA_SHIFT);
            expectData = expectData ^ pattern;
            writeCaptureWord(pageData, i, expectData);
         }

         // Flush after each vector (7 words).
         flushCLCtoDram(pageData);
      }
   }

   return(result);

}


bool CSCMCDramDiag::write_dram_stress_data(csc::UINT32 pageData,
      csc::UINT32 addr,
      csc::UINT32 *pattern, csc::UINT32 count,
      csc::UINT32 vecWidth)
{
   csc::UINT32  expectData;
   bool bResult = true;    // true == pass, false == fail

   // Set DRAM start address
   /*sout << "Loading " << dec << count << " words to DRAM at addr "
        << hex << addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_Rev_C) {
      // Specify DRAM macro
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_MCRO, MC_DRAM_MACRO_SOURCE_DATA);
   }

   if (setVectorAddress(pageData, addr) == false) {
      bResult = false;
   }

   // Write data to DRAM.
   for (unsigned int i=0; i<count; i++)  {
      expectData = pattern[i%NUM_WORDS_PER_VECT];
      writeDramWord(pageData, (i%NUM_WORDS_PER_VECT), expectData);
   }
   // Flush once after last write.
   flushVLCtoDram(pageData);

   return(bResult);
}


bool CSCMCDramDiag::write_capture_ram_stress_data(csc::UINT32 pageData,
      csc::UINT32 addr,
      csc::UINT32 *pattern, csc::UINT32 count,
      csc::UINT32 vecWidth)
{
   csc::UINT32  expectData;
   bool bResult = true;    // true == pass, false == fail

   // Set DRAM start address
   /*sout << "Loading " << dec << count << " words to DRAM at addr "
        << hex << addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   if (setCaptureAddress(pageData, addr) == false) {
      return(false);
   }

   // Write data to DRAM.
   for (unsigned int i=0; i<count; i++)  {
      expectData = pattern[i%NUM_WORDS_PER_CAPTURE];
      writeCaptureWord(pageData, (i%NUM_WORDS_PER_CAPTURE), expectData);
   }
   // Flush once after last write.
   flushCLCtoDram(pageData);

   return(bResult);
}

bool
CSCMCDramDiag::isNewDramMapping ( csc::UINT32 pageData )
{
    bool newDramMapping = true;

    switch ( pageData ) {
    case dpin96::Page_MemCtrl_0:
	newDramMapping = m_newDramMapping[ 0 ];
	break;
    case dpin96::Page_MemCtrl_1:
	newDramMapping = m_newDramMapping[ 1 ];
	break;
    case dpin96::Page_MemCtrl_All:
	newDramMapping = m_newDramMapping[ 0 ];
	break;
    default: assert ( 0 );
    }

    return newDramMapping;
}

void
CSCMCDramDiag::print_dram_data_headers(csc::UINT32 pageData)
{
   char   buf[256];

   // Print datalog headers for the DRAM R/W test and other diags that use the
   // same datalog format.
   if ( isNewDramMapping(pageData) == false) {
       sprintf(buf, "%10s %4s %6s  %9s  %9s",
                "Vect", "    ", "    ", "Actual", "Expect");
       m_DCInterface->m_dlog->DLogTestMessage(1, buf);
       sprintf(buf, "%10s %4s %6s  %9s  %9s %10s",
                "Addr", "Word", "DRAM", "Data",   "Data", "Result");
       m_DCInterface->m_dlog->DLogTestMessage(1, buf);
       sprintf(buf, "%10s %4s %6s  %9s  %9s %10s",
                 "----------", "----", "------", "---------",   "---------", "----------");
   }
   else {
       sprintf(buf, "%10s %4s %5s  %9s  %9s",
                "Vect", "    ", "    ", "Actual", "Expect");
       m_DCInterface->m_dlog->DLogTestMessage(1, buf);
       sprintf(buf, "%10s %4s %5s  %9s  %9s %10s",
                "Addr", "Word", "DRAM", "Data",   "Data", "Result");
       m_DCInterface->m_dlog->DLogTestMessage(1, buf);
       sprintf(buf, "%6s  %10s %4s %5s  %9s  %9s %10s",
                "------", "----------", "----", "-----", "---------",   "---------", "----------"); // 32_to_64_porting 
   }
   m_DCInterface->m_dlog->DLogTestMessage(1, buf);

}

// Compare one word (32 bits) of DRAM readback data with the expected value.
// Log the output using the DRAM R/W diag datalog format.
// Input Arguments:
//       expect:  expect data
//       actual:  actual (hardware readback) data
//       addr:    vector memory address (pass by ref, may be modified).
//       vectorWidth:  number of 32-bit words in one row / vector.
// Return value:
//       true:   pass (actual == expect)
//       false:  fail (actual != expect)
int CSCMCDramDiag::compare_dram_data(csc::UINT32 pageData, csc::UINT32 expect,
      csc::UINT32  actual,
      csc::UINT32& addr,
      csc::UINT32  vectorWidth,
      csc::UINT32  start_addr)
{

   bool result = (actual == expect);
   if(!result){
       m_failCount++;
   }else{
       m_passCount++;
   }

   unsigned int dramLow=0, dramHigh=0;
   char buf[256];

   // These arrays map a dram CPU word location into a physical DRAM chip
   // number.
   const unsigned int dramLowMap[]  = {1, 3, 5, 7, 2, 4, 6};
   const unsigned int dramHighMap[] = {2, 4, 6, 1, 3, 5, 7};

   unsigned int word =  addr%vectorWidth;
   if ( isNewDramMapping(pageData) == false) {
       assert(word <= (sizeof(dramLowMap) / sizeof(dramLowMap[0])));
       assert(word <= (sizeof(dramHighMap) / sizeof(dramHighMap[0])));
       dramLow  = dramLowMap[word];
       dramHigh = dramHighMap[word];

       //sprintf(buf, "%s DRAM low-level RW: vec addr=0x%08x word=%d dram=%d/%d act=0x %04lx/%04lx  exp=0x %04lx/%04lx",

       sprintf(buf, "0x%08x %4d  %2d/%2d  %04x/%04x  %04x/%04x",
                        (addr/vectorWidth)+start_addr, word,
                        dramHigh, dramLow,
                        (actual >> 16) & 0xFFFF, (actual) & 0xFFFF,
                        (expect >> 16) & 0xFFFF, (expect) & 0xFFFF );  // 32_to_64_porting
   }
   else {
       sprintf(buf, "0x%08x %4d %5d  %04x/%04x  %04x/%04x",
                        (addr/vectorWidth)+start_addr, word, word + 1,
                        (actual >> 16) & 0xFFFF, (actual) & 0xFFFF,
                        (expect >> 16) & 0xFFFF, (expect) & 0xFFFF ); // 32_to_64_porting
   }

   if (result == false)  {
      strcat(buf, " ** FAIL ** ");
      if(m_failCount == 1){
          print_dram_data_headers(pageData);
      }
      if(m_failCount < m_maxFailCount){
        m_DCInterface->m_dlog->DLogTestMessage(1, buf);
      }
#     if (PIN_FAIL_FLAG_ENABLE)
      m_pinFailFlag = 1;
#     endif
   }
   else  {
      /*strcat(buf, "    PASS    ");
      m_DCInterface->m_dlog->DLogTestMessage(1, buf);*/
   }

/*   int ret = m_DCInterface->ReportMsrmntResult((result == true) ? keTR_PASSED : keTR_FAILED);
   if (ret == keCMD_REPEAT_MEASUREMENT) {
       {
          addr--;
       }
       m_DCInterface->m_dlog->DLogTestMessage(1, "Repeating the measurement\n");

       //continue;
   }
   else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
       string str = m_DCInterface->GetName();
       str += " Interrupted by User\n";
       m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());

       // Put the tester in a safe state and...
       return ret;
   }
*/
	bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
	if (reset_pushed)
	{
		string str ( DiagSupportLib::GetExternalName() );   // base class member func
		str += " Interrupted by User\n";
		m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
		return keTR_ABORTED;
	}

	///<SPR_128061> Return ReportMsrmntResult
	//return(ret);
	return 1;
	///</SPR_128061>
}


// Compare one word (32 bits) of capture RAM readback data with the expected
// value.  Log the output using the DRAM R/W diag datalog format.
// Input Arguments:
//       expect:  expect data
//       actual:  actual (hardware readback) data
//       addr:    vector memory address (pass by ref, may be modified).
//       vectorWidth:  number of 32-bit words in one row / vector.
// Return value:
//       true:   pass (actual == expect)
//       false:  fail (actual != expect)
int CSCMCDramDiag::compare_capture_mem_data(csc::UINT32 pageData,
      csc::UINT32  expect,
      csc::UINT32  actual,
      csc::UINT32& addr,
      csc::UINT32  vectorWidth,
      csc::UINT32  start_addr)
{
   unsigned int dramLow, dramHigh;
   char buf[256];

   bool result = (actual == expect);
   if(!result){
       m_failCount++;
   }else{
       m_passCount++;
   }

   // These arrays map a dram CPU word location into a physical DRAM chip
   // number.  For capture memory, the mapping is unknown at this time.
   //    bjw, 2006-09-22.
   const unsigned int dramLowMap[]  = {0, 0, 0};
   const unsigned int dramHighMap[] = {0, 0, 0};

   unsigned int word =  addr%vectorWidth;

   if ( isNewDramMapping(pageData) == false) {
       assert(word <= (sizeof(dramLowMap) / sizeof(dramLowMap[0])));
       assert(word <= (sizeof(dramHighMap) / sizeof(dramHighMap[0])));
       dramLow  = dramLowMap[word];
       dramHigh = dramHighMap[word];

       //sprintf(buf, "%s DRAM low-level RW: vec addr=0x%08x word=%d dram=%d/%d act=0x %04lx/%04lx  exp=0x %04lx/%04lx",

       sprintf(buf, "0x%08x %4d  %2d/%2d  %04x/%04x  %04x/%04x",
                        (addr/vectorWidth)+start_addr, word,
                        dramHigh, dramLow,
                        (actual >> 16) & 0xFFFF, (actual) & 0xFFFF,
                        (expect >> 16) & 0xFFFF, (expect) & 0xFFFF ); // 32_to_64_porting
   }
   else {
       sprintf(buf, "0x%08x %4d %5d  %04x/%04x  %04x/%04x",
                        (addr/vectorWidth)+start_addr,
                        word, dramLowMap[word],
                        (actual >> 16) & 0xFFFF, (actual) & 0xFFFF,
                        (expect >> 16) & 0xFFFF, (expect) & 0xFFFF ); // 32_to_64_porting
   }

   if (result == false)  {
      strcat(buf, " ** FAIL ** ");
      if(m_failCount == 1){
          print_dram_data_headers(pageData);
      }
      if(m_failCount < m_maxFailCount){
          m_DCInterface->m_dlog->DLogTestMessage(1, buf);
      }
#     if (PIN_FAIL_FLAG_ENABLE)
      m_pinFailFlag = 1;
#     endif
   }
   else  {
      /*strcat(buf, "    PASS    ");
      m_DCInterface->m_dlog->DLogTestMessage(1, buf);*/
   }

/*   int ret = m_DCInterface->ReportMsrmntResult((result == true) ? keTR_PASSED : keTR_FAILED);
   if (ret == keCMD_REPEAT_MEASUREMENT) {
       {
          addr--;
       }
       m_DCInterface->m_dlog->DLogTestMessage(1, "Repeating the measurement\n");

       //continue;
   }
   else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
       string str = m_DCInterface->GetName();
       str += " Interrupted by User\n";
       m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());

       // Put the tester in a safe state and...
       return ret;
   }
*/
	bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
	if (reset_pushed)
	{
		string str ( DiagSupportLib::GetExternalName() );   // base class member func
		str += " Interrupted by User\n";
		m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
		return keTR_ABORTED;
	}

	///<SPR_128061> Return ReportMsrmntResult
	//return(ret);
	return 1;
	///</SPR_128061>
}


//##ModelId=4194F3F9001E
csc::UINT32
CSCMCDramDiag::read_dram_data(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 pattern, csc::UINT32 count, csc::UINT32 macro,
      csc::UINT32 vecWidth, int testID, const char* comment)
{
   csc::UINT32  expectData=0;
   csc::UINT32  readData=0;
   const int block_addr = (addr >> 11) & 0xFFF;
   int result=0;
   initCounter();

   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_Rev_C) {
      // Specify DRAM macro
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_MCRO, macro);
   }
   // Set DRAM start address
   bool bResult = setVectorAddress(pageData, addr);
   if (bResult == false) {
      result = keCMD_STOP;
   }

   //print_dram_data_headers(pageData);

   // Read data from DRAM.
   // 'count' must be an integer multiple of 6 (rev B) or 7 (rev C).
   for (csc::UINT32 i=0; i<count; i++)  {
      readDramWord(pageData, (i%NUM_WORDS_PER_VECT), readData);

      expectData = i | (block_addr<<RAM_DATA_SHIFT);
      expectData = expectData ^ pattern;

      result = compare_dram_data(pageData, expectData, readData,
         i, NUM_WORDS_PER_VECT, addr);

      if ((result != keCMD_CONTINUE) && (result != keCMD_REPEAT_MEASUREMENT)) {
         break;
      }

      //sprintf(buf, "%s DRAM low-level RW: vec addr=0x%08x word=%d dram=%d/%d act=0x %04lx/%04lx  exp=0x %04lx/%04lx",

   }

   char comment2[255] = "";
   sprintf(comment2, "%s Read ", comment);

   m_DCInterface->m_dlog->DLog(
       testID,
       comment2,
       m_passCount,
       m_passCount+m_failCount,
       m_passCount+m_failCount,
       U_INT,
       " Passed Address Count",
       DiagSupportLib::GetSlotNumber(),
       TR_NO_INT
       );

   return( result );
}


csc::UINT32
CSCMCDramDiag::read_walk1_data(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 pattern, csc::UINT32 count, csc::UINT32 macro,
      csc::UINT32 vecWidth, int testID, const char * comment)
{
   csc::UINT32  expectData=0;
   csc::UINT32  readData=0;
   int result(keCMD_CONTINUE);
   CSCTesterMode  *tmode = CSCTesterMode::getInstance();

   //print_dram_data_headers(pageData);
   initCounter();

   // Start testing at addr == 8; no need to test addr == 0,1,2,4.
   for (unsigned addrBit=3; addrBit<=m_max_addr_bit; addrBit++) {
      unsigned addr = 1 << addrBit ;

      // Set DRAM start address; test 3 locations at each vector address bit
      // boundary.
      for (unsigned vectorAddr = addr-1; vectorAddr < addr+2; vectorAddr++) {
         unsigned j = addr - vectorAddr;
         bool bResult = setVectorAddress(pageData, vectorAddr);
         if (bResult == false) {
            result = keCMD_STOP;
         }

         for (csc::UINT32 i=0; i< (unsigned) NUM_WORDS_PER_VECT; i++) {
            //cout << "vectorAddr " << hex << showbase << vectorAddr << "  word " << hex << i << endl;
            readDramWord(pageData, i, readData);
            expectData = ((i+j)&0xFFFF) | (addrBit << RAM_DATA_SHIFT);
            expectData = expectData ^ pattern;
            if (tmode->getTesterMode() == csc::keSimulation || tmode->getTesterMode() == csc::keOffline)  {
                readData = expectData;  // avoid valgrind error
            }

            csc::UINT32 linearAddress = (vectorAddr*NUM_WORDS_PER_VECT)+i;
            result = compare_dram_data(pageData, expectData, readData,
               linearAddress, NUM_WORDS_PER_VECT);

            if ((result != keCMD_CONTINUE) &&
               (result != keCMD_REPEAT_MEASUREMENT)) {
               break;
            }
         }

         // Flush after each group of 3 writes.
         flushVLCtoDram(pageData);
      }
   }

   char comment2[255] = "";
   sprintf(comment2, "%s Read Walk - 1 ", comment);

   m_DCInterface->m_dlog->DLog(
       testID,
       comment2,
       m_passCount,
       m_passCount+m_failCount,
       m_passCount+m_failCount,
       U_INT,
       " Passed Address Count",
       DiagSupportLib::GetSlotNumber(),
       TR_NO_INT);

   return( result );
}


csc::UINT32
CSCMCDramDiag::read_capture_ram_walk1_data(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 pattern, csc::UINT32 count, int testID, const char *comment)
{
   csc::UINT32  expectData;
   csc::UINT32  readData;
   int result(keCMD_CONTINUE);

   //print_dram_data_headers(pageData);
   initCounter();

   // Start testing at addr == 8; no need to test addr == 0,1,2,4.
   for (unsigned addrBit=3; addrBit<=m_max_addr_bit; addrBit++) {
      unsigned testAddr = 1 << addrBit ;

      // Set DRAM start address; test 3 locations at each vector address bit
      // boundary.
      for (unsigned vectorAddr = testAddr-1; vectorAddr < testAddr+2;
               vectorAddr++) {
         unsigned j = testAddr - vectorAddr;
         bool bResult = setCaptureAddress(pageData, vectorAddr);
         if (bResult == false) {
            result = keCMD_STOP;
         }

         for (csc::UINT32 i=0; i< (unsigned) NUM_WORDS_PER_CAPTURE; i++) {
            //cout << "vectorAddr " << hex << showbase << vectorAddr << "  word " << hex << i << endl;
            readCaptureWord(pageData, i, readData);
            expectData = ((i+j)&0xFFFF) | (addrBit << RAM_DATA_SHIFT);
            expectData = expectData ^ pattern;

            csc::UINT32 linearAddress = (vectorAddr*NUM_WORDS_PER_CAPTURE)+i;
            result = compare_dram_data(pageData, expectData, readData,
               linearAddress, NUM_WORDS_PER_CAPTURE);

            if ((result != keCMD_CONTINUE) &&
               (result != keCMD_REPEAT_MEASUREMENT)) {
               break;
            }
         }

         // Flush after each group of 3 writes.
         flushCLCtoDram(pageData);
      }
   }

   m_DCInterface->m_dlog->DLog(
       testID,
       comment,
       m_passCount,
       m_passCount+m_failCount,
       m_passCount+m_failCount,
       U_INT,
       " Passed Address Count",
       DiagSupportLib::GetSlotNumber(),
       TR_NO_INT);

   return( result );
}


csc::UINT32
CSCMCDramDiag::read_dram_stress_data(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 *pattern, csc::UINT32 count,
      csc::UINT32 vecWidth, int testID, const char* comment)
{
   csc::UINT32  expectData;
   csc::UINT32  readData;
   int result;
   initCounter();

   // Set DRAM start address
   bool bResult = setVectorAddress(pageData, addr);
   if (bResult == false) {
      result = keCMD_STOP;
   }

   //print_dram_data_headers(pageData);

   // Read data from DRAM.
   // 'count' must be an integer multiple of 6 (rev B) or 7 (rev C).
   for (csc::UINT32 i=0; i<count; i++)  {
      readDramWord(pageData, (i%NUM_WORDS_PER_VECT), readData);

      expectData = pattern[i%NUM_WORDS_PER_VECT];

      result = compare_dram_data(pageData, expectData, readData,
         i, NUM_WORDS_PER_VECT, addr);

      if ((result != keCMD_CONTINUE) && (result != keCMD_REPEAT_MEASUREMENT)) {
         break;
      }


   }

   char comment2[255] = "";
   sprintf(comment2, "%s Read Dram Stress Test ", comment);

   m_DCInterface->m_dlog->DLog(
       testID,
       comment2,
       m_passCount,
       m_passCount+m_failCount,
       m_passCount+m_failCount,
       U_INT,
       " Passed Address Count",
       DiagSupportLib::GetSlotNumber(),
       TR_NO_INT
           );

   return(result);
}


csc::UINT32
CSCMCDramDiag::read_capture_ram_stress_data(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 *pattern, csc::UINT32 count,
      csc::UINT32 vecWidth, int testID, const char *comment)
{
   csc::UINT32  expectData;
   csc::UINT32  readData;
   int          result(keCMD_CONTINUE);
   initCounter();

   // Set DRAM start address
   setCaptureAddress(pageData, addr);

   //print_dram_data_headers(pageData);

   // Read data from DRAM.
   // 'count' must be an integer multiple of 3.
   for (csc::UINT32 i=0; i<count; i++)  {
      unsigned int word =  i%NUM_WORDS_PER_CAPTURE;
      readCaptureWord(pageData, word, readData);

      expectData = pattern[word];

      result = compare_capture_mem_data(pageData, expectData, readData,
         i, NUM_WORDS_PER_CAPTURE, addr);

      if ((result != keCMD_CONTINUE) && (result != keCMD_REPEAT_MEASUREMENT)) {
         break;
      }
   }

   char comment2[255] = "";
   sprintf(comment2,"%s Read Capture Ram Stress Data ", comment);

   m_DCInterface->m_dlog->DLog(
       testID,
       comment2,
       m_passCount,
       m_passCount+m_failCount,
       m_passCount+m_failCount,
       U_INT,
       " Passed Address Count",
       DiagSupportLib::GetSlotNumber(),
       TR_NO_INT
           );

   return(result);
}

//##ModelId=4194F3F80316
CSC::Diag::teDiagResult
CSCMCDramDiag::dram_low_level_test(csc::UINT32 section, int testID)
{

   const unsigned int   startAddr  = m_dram_test_start_addr;
   const unsigned int   depth      = (unsigned int)(pDPIN96->getVMemDepth());
   int                  dram_macro = 0;
   unsigned int         vcount     = m_dram_test_num_vectors;
   int                  REPEAT_CNT_3BIT_TEST=0;
   CSC::Diag::teDiagResult testResult = CSC::Diag::keCalDiagPass;

   if ((startAddr + m_dram_test_num_vectors) > depth) {
       vcount = depth - startAddr;
   }

   REPEAT_CNT_3BIT_TEST  = vcount * NUM_WORDS_PER_VECT;

   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_Rev_C) {
      // (DPIN96_REV_C)
      dram_macro = MC_DRAM_MACRO_SOURCE_DATA;
   }

   csc::UINT32   result = CSC::Diag::keCalDiagPass;
   csc::UINT32  pattern=0;

   csc::UINT32  pageData=0;
   char buf[256];

   //sprintf(buf, "DRAM data R/W test, Asic %lu", section);
	//m_DCInterface->m_dlog->DLogSubtitle( buf );
#  if (PIN_FAIL_FLAG_ENABLE)
   m_pinFailFlag = 0;
#  endif

   assert((section==MCFPGA0) || (section==MCFPGA1));
   assert(pDPIN96 != 0);
   setSlice(section - MCFPGA0);

   switch (section)  {
   case MCFPGA0:
      pageData = dpin96::Page_MemCtrl_0;
      break;
   case MCFPGA1:
      pageData = dpin96::Page_MemCtrl_1;
      break;
   default:
      break;
   }

   mc_init(pageData);

   pattern = 0x00000000;
   //sprintf(buf, "Vec width = 3 bit, Pattern = 0x%08lx", pattern);
   sprintf(buf, "Asic %u Vec width = 3 bit, Pattern = 0x%08x", section, pattern);  // 32_to_64_porting
	//m_DCInterface->m_dlog->DLogSubtitle( buf );

   write_dram_data(pageData, startAddr, pattern, REPEAT_CNT_3BIT_TEST,
      dram_macro, MC_VEC_WIDTH_3BIT);
   // Now, read back the data to verify correct loading of DRAM.
   result = read_dram_data(pageData, startAddr, pattern, REPEAT_CNT_3BIT_TEST,
      dram_macro, MC_VEC_WIDTH_3BIT, testID + 10, buf);
   if (result != keCMD_CONTINUE) {
      testResult = CSC::Diag::keCalDiagFail;
      //return(CSC::Diag::keCalDiagFail);
   }


   // Repeat test with a different background pattern.
   pattern = 0xFFFFFFFF;
   sprintf(buf, "Asic %u Vec width = 3 bit, Pattern = 0x%08x", section, pattern);  // 32_to_64_porting
   //sprintf(buf, "Vec width = 3 bit, Pattern = 0x%08lx", pattern);
	//m_DCInterface->m_dlog->DLogSubtitle( buf );

   write_dram_data(pageData, startAddr, pattern, REPEAT_CNT_3BIT_TEST,
      dram_macro, MC_VEC_WIDTH_3BIT);
   result = read_dram_data(pageData, startAddr, pattern, REPEAT_CNT_3BIT_TEST,
      dram_macro, MC_VEC_WIDTH_3BIT, testID + 20, buf);
   if (result != keCMD_CONTINUE) {
       testResult = CSC::Diag::keCalDiagFail;
      //return(CSC::Diag::keCalDiagFail);
   }

   if(testResult == CSC::Diag::keCalDiagFail){
       return CSC::Diag::keCalDiagFail;
   }

#  if (PIN_FAIL_FLAG_ENABLE)
   if (!m_pinFailFlag) {
       return(CSC::Diag::keCalDiagPass);
   }
   else {
       return(CSC::Diag::keCalDiagFail);
   }
#  else
   return(CSC::Diag::keCalDiagPass);
#  endif

}


CSC::Diag::teDiagResult
CSCMCDramDiag::dram_walk1_test(csc::UINT32 section, int testID)
{
   int REPEAT_CNT_3BIT_TEST;
   int dram_macro = MC_DRAM_MACRO_SOURCE_DATA;
   REPEAT_CNT_3BIT_TEST  = m_num_vectors_static*7;
   dram_macro = 0;  // don't care
   const int startAddr = m_start_address;
   csc::UINT32   result = CSC::Diag::keCalDiagPass;
   CSC::Diag::teDiagResult  testResult = CSC::Diag::keCalDiagPass;
   bool          bResult;

   csc::UINT32  pageData(0);
   csc::UINT32  pattern;
   char buf[256];

   //sprintf(buf, "DRAM walk 1 addr test, Asic %lu", section);
	//m_DCInterface->m_dlog->DLogSubtitle( buf );
#  if (PIN_FAIL_FLAG_ENABLE)
   m_pinFailFlag = 0;
#  endif

   assert((section==MCFPGA0) || (section==MCFPGA1));
   assert(pDPIN96 != 0);
   setSlice(section - MCFPGA0);

   switch (section)  {
   case MCFPGA0:
      pageData = dpin96::Page_MemCtrl_0;
      break;
   case MCFPGA1:
      pageData = dpin96::Page_MemCtrl_1;
      break;
   default:
      break;
   }

   mc_init(pageData);

   pattern = 0x00000000;
   sprintf(buf, "Asic %u Pattern = 0x%08x", section, pattern); // 32_to_64_porting
	//m_DCInterface->m_dlog->DLogSubtitle( buf );

   bResult = write_walk1_data(pageData, startAddr, pattern,
      REPEAT_CNT_3BIT_TEST, dram_macro, MC_VEC_WIDTH_3BIT);
   if (! m_DCInterface->m_dlog->DLog( testID, buf, bResult, true, true, U_INT, " Write Walk-1 Data",
                                   DiagSupportLib::GetSlotNumber(), TR_NO_INT)) {
      testResult = CSC::Diag::keCalDiagFail;
      //return(CSC::Diag::keCalDiagFail);
   }
   // Now, read back the data to verify correct loading of DRAM.
   result = read_walk1_data(pageData, startAddr, pattern, REPEAT_CNT_3BIT_TEST,
      dram_macro, MC_VEC_WIDTH_3BIT, testID + 10, buf);
   if (result != keCMD_CONTINUE) {
      testResult = CSC::Diag::keCalDiagFail;
      //return(CSC::Diag::keCalDiagFail);
   }


   // Repeat test with a different background pattern.
   pattern = 0xFFFFFFFF;
   sprintf(buf, "Asic %u Pattern = 0x%08x", section, pattern); // 32_to_64_porting
	//m_DCInterface->m_dlog->DLogSubtitle( buf );

   bResult = write_walk1_data(pageData, startAddr, pattern,
      REPEAT_CNT_3BIT_TEST, dram_macro, MC_VEC_WIDTH_3BIT);
   if (! m_DCInterface->m_dlog->DLog( testID + 20, buf, bResult, true, true, U_INT, " Write Walk-1 Data",
                                   DiagSupportLib::GetSlotNumber(), TR_NO_INT)) {
      testResult = CSC::Diag::keCalDiagFail;
      //return(CSC::Diag::keCalDiagFail);
   }
   result = read_walk1_data(pageData, startAddr, pattern, REPEAT_CNT_3BIT_TEST,
      dram_macro, MC_VEC_WIDTH_3BIT, testID + 30, buf);
   if (result != keCMD_CONTINUE) {
      testResult = CSC::Diag::keCalDiagFail;
      //return(CSC::Diag::keCalDiagFail);
   }

   if(testResult == CSC::Diag::keCalDiagFail){
       return CSC::Diag::keCalDiagFail;
   }

#  if (PIN_FAIL_FLAG_ENABLE)
   if (!m_pinFailFlag) {
       return(CSC::Diag::keCalDiagPass);
   }
   else {
       return(CSC::Diag::keCalDiagFail);
   }
#  else
   return(CSC::Diag::keCalDiagPass);
#  endif

}


CSC::Diag::teDiagResult
CSCMCDramDiag::dram_stress_test(csc::UINT32 section, int testID)
{
#if defined(DPIN96_REV_B)
   const int MC_VEC_XOR_OFF        = 0x0;
#endif

   const unsigned int   startAddr  = m_dram_test_start_addr;
   const unsigned int   depth      = (unsigned int)(pDPIN96->getVMemDepth());
   unsigned int         vcount     = m_dram_test_num_vectors;
   int                  REPEAT_CNT_3BIT_TEST;
   CSC::Diag::teDiagResult testResult = CSC::Diag::keCalDiagPass;

   if ((startAddr + m_dram_test_num_vectors) > depth) {
       vcount = depth - startAddr;
   }

   REPEAT_CNT_3BIT_TEST  = vcount * NUM_WORDS_PER_VECT;

   csc::UINT32   result = CSC::Diag::keCalDiagPass;


   csc::UINT32  pageData(0);
   csc::UINT32  pattern[NUM_WORDS_PER_VECT];
   char buf[256];

   //sprintf(buf, "DRAM Stress Test, Asic %lu", section);
	//m_DCInterface->m_dlog->DLogSubtitle( buf );
   //m_DCInterface->m_dlog->DLogSubtitle( buf );
#  if (PIN_FAIL_FLAG_ENABLE)
   m_pinFailFlag = 0;
#  endif

   assert((section==MCFPGA0) || (section==MCFPGA1));
   assert(pDPIN96 != 0);
   setSlice(section - MCFPGA0);

   switch (section)  {
   case MCFPGA0:
      pageData = dpin96::Page_MemCtrl_0;
      break;
   case MCFPGA1:
      pageData = dpin96::Page_MemCtrl_1;
      break;
   default:
      break;
   }

   // Need to init once, per Gerald, 4/20/04
   mc_init(pageData);

   for (int i=0; i < NUM_WORDS_PER_VECT; i++)  {
      stringstream propertyName;
      propertyName << "MC_DIAGS/DRAM_STRESS_PATTERN" << i;
      if ((m_s_pattern_stress[i].c_str() == 0) || (m_s_pattern_stress[i] == ""))  {
         pattern[i] = 0;
      }
      else  {
         // convert pattern string to integer, and assume the value is hex.
         pattern[i] =  strtoul(m_s_pattern_stress[i].c_str(), 0, 16);
      }
   }

   sprintf(buf, "Asic %u, %zu bit pattern = 0x%08x %08x %08x %08x %08x %08x ", section,   // 32_to_64_porting
      sizeof(csc::UINT32) * 8 * NUM_WORDS_PER_VECT,
      pattern[0], pattern[1], pattern[2], pattern[3], pattern[4], pattern[5]);
	//m_DCInterface->m_dlog->DLogSubtitle( buf );
   //m_DCInterface->m_dlog->DLogSubtitle( buf );

   write_dram_stress_data(pageData, startAddr, pattern, REPEAT_CNT_3BIT_TEST,
      MC_VEC_WIDTH_3BIT);
   // Now, read back the data to verify correct loading of DRAM.
   result = read_dram_stress_data(pageData, startAddr, pattern, REPEAT_CNT_3BIT_TEST,
      MC_VEC_WIDTH_3BIT, testID + 10, buf);
   if (result != keCMD_CONTINUE) {
      testResult = CSC::Diag::keCalDiagFail;
      //return(CSC::Diag::keCalDiagFail);
   }

   // Repeat test with an inverted background pattern.
   for (int i=0; i < NUM_WORDS_PER_VECT; i++)  {
      pattern[i] = ~pattern[i];
   }
   sprintf(buf, "Asic %u %zu bit pattern = 0x%08x %08x %08x %08x %08x %08x ", section,   // 32_to_64_porting
      sizeof(csc::UINT32) * 8 * NUM_WORDS_PER_VECT,
      pattern[0], pattern[1], pattern[2], pattern[3], pattern[4], pattern[5]);
	//m_DCInterface->m_dlog->DLogSubtitle( buf );
   //m_DCInterface->m_dlog->DLogSubtitle( buf );

   write_dram_stress_data(pageData, startAddr, pattern, REPEAT_CNT_3BIT_TEST,
      MC_VEC_WIDTH_3BIT);
   result = read_dram_stress_data(pageData, startAddr, pattern, REPEAT_CNT_3BIT_TEST,
      MC_VEC_WIDTH_3BIT, testID + 20, buf);
   if (result != keCMD_CONTINUE) {
      testResult = CSC::Diag::keCalDiagFail;
      //return(CSC::Diag::keCalDiagFail);
   }

   if(testResult == CSC::Diag::keCalDiagFail){
       return CSC::Diag::keCalDiagFail;
   }
#  if (PIN_FAIL_FLAG_ENABLE)
   if (!m_pinFailFlag) {
       return(CSC::Diag::keCalDiagPass);
   }
   else {
       return(CSC::Diag::keCalDiagFail);
   }
#  else
   return(CSC::Diag::keCalDiagPass);
#  endif
}


// Similar to the regular dram_stress_test(), but this
// diag tests the DRAM capture memory, which is 96 bits wide.
CSC::Diag::teDiagResult
CSCMCDramDiag::dram_stress_test_capture(csc::UINT32 section, int testID)
{
   //bool bResult = true;    // true == pass, false == fail

   const unsigned int   startAddr  = m_dram_test_start_addr;
   const unsigned int   depth      = (unsigned int)(pDPIN96->getVMemDepth());
   unsigned int         vcount     = m_dram_test_num_vectors;
   int                  REPEAT_CNT;
   CSC::Diag::teDiagResult testResult = CSC::Diag::keCalDiagPass;

   if ((startAddr + m_dram_test_num_vectors) > depth) {
       vcount = depth - startAddr;
   }

   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
   case CSCMCDramDiag::keDpin96_VMC:
      // capture mem is 96 bits wide
      REPEAT_CNT  = vcount * NUM_WORDS_PER_CAPTURE;
      break;
   default:
      REPEAT_CNT  = 0;
      break;
   }

   csc::UINT32    result = CSC::Diag::keCalDiagPass;


   csc::UINT32  pageData(0);
   csc::UINT32  pattern[NUM_WORDS_PER_VECT];
   char buf[256];

   //sprintf(buf, "Capture Memory Stress Test, Asic %lu", section);
	//m_DCInterface->m_dlog->DLogSubtitle( buf );
   //m_DCInterface->m_dlog->DLogSubtitle( buf );
#  if (PIN_FAIL_FLAG_ENABLE)
   m_pinFailFlag = 0;
#  endif

   assert((section==MCFPGA0) || (section==MCFPGA1));
   assert(pDPIN96 != 0);
   setSlice(section - MCFPGA0);

   switch (section)  {
   case MCFPGA0:
      pageData = dpin96::Page_MemCtrl_0;
      break;
   case MCFPGA1:
      pageData = dpin96::Page_MemCtrl_1;
      break;
   default:
      break;
   }

   mc_init(pageData);

   for (int i=0; i < NUM_WORDS_PER_VECT; i++)  {
      stringstream propertyName;
      propertyName << "MC_DIAGS/DRAM_STRESS_PATTERN" << i;
      if ((m_s_pattern_stress[i].c_str() == 0) || (m_s_pattern_stress[i] == ""))  {
         pattern[i] = 0;
      }
      else  {
         // convert pattern string to integer, and assume the value is hex.
         pattern[i] =  strtoul(m_s_pattern_stress[i].c_str(), 0, 16);
      }
   }

#if 1
   sprintf(buf, "Asic %u, %zu bit pattern = 0x%08x %08x %08x ", section,   // 32_to_64_porting
      sizeof(csc::UINT32) * 8 * NUM_WORDS_PER_CAPTURE,
      pattern[0], pattern[1], pattern[2]);
   //m_DCInterface->m_dlog->DLogSubtitle( buf );

   /*bResult =*/ write_capture_ram_stress_data(pageData, startAddr,
      pattern, REPEAT_CNT, MC_VEC_WIDTH_3BIT);
   // Now, read back the data to verify correct loading of DRAM.
   result = read_capture_ram_stress_data(pageData, startAddr, pattern, REPEAT_CNT,
      MC_VEC_WIDTH_3BIT, testID + 10, buf);
   if (result != keCMD_CONTINUE) {
      testResult = CSC::Diag::keCalDiagFail;
      //return(CSC::Diag::keCalDiagFail);
   }
   // Read back twice, to see whether the failure is intermittent.  2005-05-06
   PhxUtils::DmdBus_waitMicroSecDly(m_slot, 20);
   sprintf(buf, "Asic %u, %zu bit pattern = 0x%08x %08x %08x, Second Read ", section,   // 32_to_64_porting
           sizeof(csc::UINT32) * 8 * NUM_WORDS_PER_CAPTURE,
           pattern[0], pattern[1], pattern[2]);
   result = read_capture_ram_stress_data(pageData, startAddr, pattern, REPEAT_CNT,
      MC_VEC_WIDTH_3BIT, testID + 20, buf);
   if (result != keCMD_CONTINUE) {
      testResult = CSC::Diag::keCalDiagFail;
      //return(CSC::Diag::keCalDiagFail);
   }

   // Repeat test with an inverted background pattern.
   for (int i=0; i < NUM_WORDS_PER_VECT; i++)  {
      pattern[i] = ~pattern[i];
   }
   sprintf(buf, "Asic %u, %zu bit pattern = 0x%08x %08x %08x ", section,  // 32_to_64_porting
      sizeof(csc::UINT32) * 8 * NUM_WORDS_PER_CAPTURE,
      pattern[0], pattern[1], pattern[2]);
   //m_DCInterface->m_dlog->DLogSubtitle( buf );

   /*bResult =*/ write_capture_ram_stress_data(pageData, startAddr,
      pattern, REPEAT_CNT, MC_VEC_WIDTH_3BIT);
   result = read_capture_ram_stress_data(pageData, startAddr, pattern, REPEAT_CNT,
      MC_VEC_WIDTH_3BIT, testID + 30, buf);
   if (result != keCMD_CONTINUE) {
      testResult = CSC::Diag::keCalDiagFail;
      //return(CSC::Diag::keCalDiagFail);
   }
   // Read back twice, to see whether the failure is intermittent.  2005-05-06
   PhxUtils::DmdBus_waitMicroSecDly(m_slot, 20);
   sprintf(buf, "Asic %u, %zu bit pattern = 0x%08x %08x %08x, Second Read ", section,  // 32_to_64_porting
           sizeof(csc::UINT32) * 8 * NUM_WORDS_PER_CAPTURE,
           pattern[0], pattern[1], pattern[2]);
   result = read_capture_ram_stress_data(pageData, startAddr, pattern, REPEAT_CNT,
      MC_VEC_WIDTH_3BIT, testID + 40, buf);
   if (result != keCMD_CONTINUE) {
      testResult = CSC::Diag::keCalDiagFail;
      //return(CSC::Diag::keCalDiagFail);
   }
#endif


   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_Rev_C) {
      // Park the DRAM port in "normal" mode when done, i.e. vector data.
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_MCRO, 0);
   }

   if(testResult == CSC::Diag::keCalDiagFail){
       return CSC::Diag::keCalDiagFail;
   }

#  if (PIN_FAIL_FLAG_ENABLE)
   if (!m_pinFailFlag) {
       result = CSC::Diag::keCalDiagPass;
   }
   else {
       result = CSC::Diag::keCalDiagFail;
   }
#  endif

   return(static_cast<CSC::Diag::teDiagResult>(result));
}


// Similar to the regular dram_walk1_test(), but this
// diag tests the DRAM capture memory, which is 96 bits wide.
CSC::Diag::teDiagResult
CSCMCDramDiag::dram_walk1_test_capture(csc::UINT32 section, int testID)
{
   //bool bResult = true;    // true == pass, false == fail


   int REPEAT_CNT;

   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
   case CSCMCDramDiag::keDpin96_VMC:
      // capture mem is 96 bits wide
      REPEAT_CNT  = m_num_vectors_static*NUM_WORDS_PER_CAPTURE;
      break;
   default:
      REPEAT_CNT  = 0;
      break;
   }

   const int startAddr = m_start_address;
   csc::UINT32    result = CSC::Diag::keCalDiagPass;
   CSC::Diag::teDiagResult  testResult = CSC::Diag::keCalDiagPass;


   csc::UINT32  pageData(0);
   csc::UINT32  pattern;
   char buf[256] = "";

   //sprintf(buf, "Walk-1 Address Test for Capture Memory, Asic %lu", section);
	//m_DCInterface->m_dlog->DLogSubtitle( buf );

   assert((section==MCFPGA0) || (section==MCFPGA1));
   assert(pDPIN96 != 0);
   setSlice(section - MCFPGA0);
#  if (PIN_FAIL_FLAG_ENABLE)
   m_pinFailFlag = 0;
#  endif

   switch (section)  {
   case MCFPGA0:
      pageData = dpin96::Page_MemCtrl_0;
      break;
   case MCFPGA1:
      pageData = dpin96::Page_MemCtrl_1;
      break;
   default:
      break;
   }

   mc_init(pageData);

   pattern = 0x00000000;
#if 1
   sprintf(buf, "Asic %u, Pattern = 0x%08x ", section, pattern);   // 32_to_64_porting
	//m_DCInterface->m_dlog->DLogSubtitle( buf );

   /*bResult =*/ write_capture_ram_walk1_data(pageData, startAddr,
      pattern, REPEAT_CNT);
   // Now, read back the data to verify correct loading of DRAM.
   result = read_capture_ram_walk1_data(pageData, startAddr,
      pattern, REPEAT_CNT, testID + 10, buf);
   if (result != keCMD_CONTINUE) {
      testResult = CSC::Diag::keCalDiagFail;
      //return(CSC::Diag::keCalDiagFail);
   }
   // Read back twice, to see whether the failure is intermittent.  2005-05-06
   PhxUtils::DmdBus_waitSecDly(m_slot, 20.0E-06);
   sprintf(buf, "Asic %u, Pattern = 0x%08x, Second Read ", section, pattern);   // 32_to_64_porting
   result = read_capture_ram_walk1_data(pageData, startAddr,
      pattern, REPEAT_CNT, testID + 20, buf);
   if (result != keCMD_CONTINUE) {
      testResult = CSC::Diag::keCalDiagFail;
      //return(CSC::Diag::keCalDiagFail);
   }

   // Repeat test with an inverted background pattern.
   for (int i=0; i < NUM_WORDS_PER_VECT; i++)  {
      pattern = ~pattern;
   }
   sprintf(buf, "Asic %u, Pattern = 0x%08x ", section, pattern);  // 32_to_64_porting
	//m_DCInterface->m_dlog->DLogSubtitle( buf );

   /*bResult =*/ write_capture_ram_walk1_data(pageData, startAddr,
      pattern, REPEAT_CNT);
   result = read_capture_ram_walk1_data(pageData, startAddr,
      pattern, REPEAT_CNT, testID + 30, buf);
   if (result != keCMD_CONTINUE) {
      testResult = CSC::Diag::keCalDiagFail;
      //return(CSC::Diag::keCalDiagFail);
   }
   // Read back twice, to see whether the failure is intermittent.  2005-05-06
   PhxUtils::DmdBus_waitSecDly(m_slot, 20.0E-06);
   sprintf(buf, "Asic %u, Pattern = 0x%08x, Second Read ", section, pattern);  // 32_to_64_porting
   result = read_capture_ram_walk1_data(pageData, startAddr,
      pattern, REPEAT_CNT, testID + 40, buf);
   if (result != keCMD_CONTINUE) {
      testResult = CSC::Diag::keCalDiagFail;
      //return(CSC::Diag::keCalDiagFail);
   }
#endif


   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_Rev_C) {
      // Park the DRAM port in "normal" mode when done, i.e. vector data.
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_MCRO, 0);
   }

   if(testResult == CSC::Diag::keCalDiagFail){
       return CSC::Diag::keCalDiagFail;
   }

#  if (PIN_FAIL_FLAG_ENABLE)
   if (!m_pinFailFlag) {
       result = CSC::Diag::keCalDiagPass;
   }
   else {
       result = CSC::Diag::keCalDiagFail;
   }
#  endif

   return(static_cast<CSC::Diag::teDiagResult>(result));
}


// Set up the minimum necessities in history RAM for purposes
// of running the MC to OMNI transfer test:
//     - Clear history RAM
//     - Log all vectors / cycles

//##ModelId=4194F3F900CA
void CSCMCDramDiag::setup_history_ram(csc::UINT32 pageData, int brdOffset)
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
   m_DCInterface->LogMessage(1,sout);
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


void CSCMCDramDiag::setupFailCaptureMem(csc::UINT32 pageData,
      csc::UINT32 brdOffset)
{
   // Reset the capture mem logic, for good measure.
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_CSR, 0x8000);
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CSC_CSR,  0x8000);

   // Set VMC capture mode, using DRAM vector bits 67-70
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_CSR, 0x82);
   // Set capture start address
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CSC_PTR, 0);
}

// Program Omni timeset ram (TG_TS_RAM) -- this version uses RTlib functions
//##ModelId=4194F3F900D5
void CSCMCDramDiag::setup_tset(csc::UINT32 pageData, csc_rt::UINT *vplist, unsigned int* pMiniCal)
{
//
   const unsigned int pulse_width = 156;
   const int numChannels = vplist[0];
   csc_rt::UINT  *t1 = new csc_rt::UINT[numChannels];
   csc_rt::UINT  *t2 = new csc_rt::UINT[numChannels];
   csc_rt::UINT  *t3 = new csc_rt::UINT[numChannels];
   csc_rt::UINT  *t4 = new csc_rt::UINT[numChannels];
   int  i;
   unsigned int section = pDPIN96->convertPageToSection(pageData);

   int chnl_first = m_boardOffset * n_board_chnl;
   int chnl_last = chnl_first + n_board_chnl - 1;

#if 0 & defined(DEBUG_MODE)
   sout << " setup_tset_rt " << endl;
   m_DCInterface->LogMessage(1,sout);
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

   // Tip from Emil:  Until we have working cal,
   // use edge times that are multiples of 2.5 nsec.

   // Tip from Ted:  do not place two edges at the same time,
   // even if one of them is disabled.  Also, don't place
   // edges at 0.0 (BOC), for reasons too complicated to
   // explain here.
   for (i=0; i<numChannels; i++)  {
      t1[i] = 0;
      t2[i] = 0;           // DH/DL at 0 nsec

      if(pMiniCal && (i >= chnl_first && i <= chnl_last))
      {
          t3[i] =  t2[i] + pulse_width;           // DL
          //t4[i] =  t2[i] + pMiniCal[i-chnl_first] + 156;    //strobe Min - 156ps , Max 925ps
          t4[i] =  t2[i] + pMiniCal[i-chnl_first] + (pulse_width/2);    //strobe Min - 156ps , Max 925ps
      }
      else
      {
          t3[i] =  7500;    // DL at 7.5nsec
          t4[i] =  5000;    // strobe at 5.0 nsec
      }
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


// Program PATE V100 pin electronics
//##ModelId=4194F3F900DF
void CSCMCDramDiag::setup_pe(csc::UINT32 pageData, csc::UINT32 channels)
{
   const double  range = 8.0;
   const double   vih = 5.0;
   const double   vil = 0.0;
   const double   voh = 3.5;
   const double   vol = 1.5;

   unsigned int section = pDPIN96->convertPageToSection(pageData);
   int nullPins = dpin96::IC_VPM_SYS_NULL;

#if 0 & defined(DEBUG_MODE)
   sout << " setup_pe " << endl;
   m_DCInterface->LogMessage(1,sout);
#endif

   // Set channel reg to point to all channels entry of VPM.
   //pDPIN96->writePageDPIN96Reg(pageData, A_IC_CH_REG, channels);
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
}


// Program Omni format ram (TG_FS_RAM) -- this version uses RTlib functions
//##ModelId=4194F3F900F1
void CSCMCDramDiag::setup_fset(csc::UINT32 pageData, csc_rt::UINT *vplist)
{
   int i;

   const int numChannels = vplist[0];
   RtTgFmt  *f1 = new RtTgFmt[numChannels];
   RtTgFmt  *f2 = new RtTgFmt[numChannels];
   RtTgFmt  *f3 = new RtTgFmt[numChannels];
   RtTgFmt  *f4 = new RtTgFmt[numChannels];

#if 0 & defined(DEBUG_MODE)
   sout << " setup_fset " << endl;
   m_DCInterface->LogMessage(1,sout);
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
     pRT->w_K2writeOffset(section, R_TG_FMT_LOG_RAM1,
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


// Program Omni format ram -- similar to setup_fset, but this version uses
// vector-based drive data (from lvm_m) instead of format-based drive data.
// It also redefines some entries in the Fmt Logic RAM, so that all three
// per-channel bits (M,N,O) can be used as drive data, depending on the Fset
// you choose.
void CSCMCDramDiag::setup_fset_lvm(csc::UINT32 pageData, csc_rt::UINT *vplist)
{
   int i;

   const int numChannels = vplist[0];
   RtTgFmt  *f1 = new RtTgFmt[numChannels];
   RtTgFmt  *f2 = new RtTgFmt[numChannels];
   RtTgFmt  *f3 = new RtTgFmt[numChannels];
   RtTgFmt  *f4 = new RtTgFmt[numChannels];

#if 0 & defined(DEBUG_MODE)
   sout << " setup_fset_lvm " << endl;
   m_DCInterface->LogMessage(1,sout);
#endif

   unsigned int section = pDPIN96->convertPageToSection(pageData);

#if 1
     // for FSET 1
     // BJW, 2006-03-02:  Add a new custom format only for diags, which takes
     // drive data from the "N" bit.  We'll redefine DLV_N (0x9) for this
     // purpose.  Make it behave just like DLV_M (0x8), except for swapping M
     // and N.  Drive is controlled by bits 0-3 of TG_FMT_LOG_RAM0.  Expect is
     // not active for this format.

      pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
      pRT->w_K2writeOffset(section, R_TG_FMT_LOG_RAM0,
         (csc_rt::UINT) (RT_FMT_DLV_N & 0x3F), 0x00000009);
      pRT->w_K2writeOffset(section, R_TG_FMT_LOG_RAM1,
         (csc_rt::UINT) (RT_FMT_DLV_N & 0x3F), 0x81210000);
      pRT->w_rt_vp_set_vp(RT_VP_NULL);

     // for FSET 1
     // BJW, 2006-03-02:  Add a new custom format only for diags, which takes
     // expect data from the "M" bit.  Drive data is not active for this
     // format.  Mask data still comes from the "O" bit.  We'll redefine
     // EDMDUT (0x3C) for this purpose.  Make it operate just like ELVN_MLO
     // (0x3B), except for swapping M and N.  Hi Comparator Expect is
     // controlled by bits 15-18 of TG_FMT_LOG_RAM0, and Lo Comparator by bits
     // 20-23.

      pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
      pRT->w_K2writeOffset(section, R_TG_FMT_LOG_RAM0,
         (csc_rt::UINT) (RT_FMT_EDMDUT & 0x3F), 0x0843DEF);
      pRT->w_K2writeOffset(section, R_TG_FMT_LOG_RAM1,
         (csc_rt::UINT) (RT_FMT_EDMDUT & 0x3F), 0x10A4840);
      pRT->w_rt_vp_set_vp(RT_VP_NULL);
#endif
#if 1
     // for FSET 2
     // BJW, 2006-03-02:  Add a new custom strobe format only for diags, which
     // takes mask data (Ignore Fail) from the "M" bit, and expect data from
     // the "N" bit.  Drive data is not active for this format.  We'll
     // redefine MASK_M (0x3D) for this purpose.  Make it behave just like
     // ELVN_MLO (0x3B), except for swapping M and O.  Mask is controlled by
     // bits 16-19 of TG_FMT_LOG_RAM1, expect is controlled by bits 15-18 and
     // 20-23 of TG_FMT_LOG_RAM0.

      pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
      pRT->w_K2writeOffset(section, R_TG_FMT_LOG_RAM0,
         (csc_rt::UINT) (RT_FMT_MASK_M & 0x3F), 0x094BDEF);
      pRT->w_K2writeOffset(section, R_TG_FMT_LOG_RAM1,
         (csc_rt::UINT) (RT_FMT_MASK_M & 0x3F), 0x1284840);
      pRT->w_rt_vp_set_vp(RT_VP_NULL);

     // for FSET 2
     // BJW, 2006-03-02:  Add a new custom format only for diags, which takes
     // drive data from the "O" bit, and mask data from the "M"
     // bit.  Expect data is not active for this format.  We'll redefine DLV_O
     // (0x0A) for this purpose.  Make it behave just like DLV_M (0x08),
     // except for swapping M and O.  Drive is controlled by bits 0-3 of
     // TG_FMT_LOG_RAM0, Mask is controlled by bits 16-19 of TG_FMT_LOG_RAM1.

      pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
      pRT->w_K2writeOffset(section, R_TG_FMT_LOG_RAM0,
         (csc_rt::UINT) (RT_FMT_DLV_O & 0x3F), 0x0A);
      pRT->w_K2writeOffset(section, R_TG_FMT_LOG_RAM1,
         (csc_rt::UINT) (RT_FMT_DLV_O & 0x3F), 0x81410000);
      pRT->w_rt_vp_set_vp(RT_VP_NULL);
#endif

   // Using examples from Table 2 of the DPIN96 timing SRS, program
   // edges 1 to DIS_EDGE.
   // Program edge 2 and 3 to G2L  (drv low unconditional, in RZ format)
   // Program edge 4 to ELVN_MLVO  (expect data = dataport N, mask bit =
   //     dataport O)

   for (i=0; i<numChannels; i++)  {
      f1[i] = (RtTgFmt) RT_FMT_DIS_EDGE;
      f2[i] = RT_FMT_DLV_M;
      f3[i] = RT_FMT_DL;
      f4[i] = RT_FMT_ELVN_MLO;

   }

   // FSET 0 -- using all standard formats in this fset.
   for (int i=0; i<1; i++)  {
      pRT->w_rt_tg_set_f1(vplist, i, f1);
      pRT->w_rt_tg_set_f2(vplist, i, f2);
      pRT->w_rt_tg_set_f3(vplist, i, f3);
      pRT->w_rt_tg_set_f4(vplist, i, f4);
   }

   for (i=0; i<numChannels; i++)  {
      f1[i] = (RtTgFmt) RT_FMT_DIS_EDGE;
      f2[i] = RT_FMT_DLV_N;    // as modified above
      f3[i] = RT_FMT_DL;
      f4[i] = RT_FMT_EDMDUT;   // as modified above
   }

   // FSET 1 - driving from N data on TG edge 2, and expect from M data.
   //          mask from O data.
   for (int i=1; i<2; i++)  {
      pRT->w_rt_tg_set_f1(vplist, i, f1);
      pRT->w_rt_tg_set_f2(vplist, i, f2);
      pRT->w_rt_tg_set_f3(vplist, i, f3);
      pRT->w_rt_tg_set_f4(vplist, i, f4);
   }

   for (i=0; i<numChannels; i++)  {
      f1[i] = (RtTgFmt) RT_FMT_DIS_EDGE;
      f2[i] = RT_FMT_DLV_O;   // as modified above
      f3[i] = RT_FMT_DL;
      f4[i] = RT_FMT_MASK_M;
   }

   // FSET 2 - driving from 'O' data on TG edge 2, expect on N, mask on M.
   for (int i=2; i<3; i++)  {
      pRT->w_rt_tg_set_f1(vplist, i, f1);
      pRT->w_rt_tg_set_f2(vplist, i, f2);
      pRT->w_rt_tg_set_f3(vplist, i, f3);
      pRT->w_rt_tg_set_f4(vplist, i, f4);
   }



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
void CSCMCDramDiag::setPeriod(unsigned int p)
{
   m_period = p;
}

void CSCMCDramDiag::setPeriod(double per)
{
   // This formula will truncate to the nearest integer period.
   // To do: add some error checking for legal period values.
   m_period = (unsigned int) rint((per / (double) RtActivePeriod::Instance()->getActivePeriodLSB()));
}

unsigned int CSCMCDramDiag::getPeriod(unsigned int& per)
{
   per = m_period;
   return per;
}

double CSCMCDramDiag::getPeriod(double& per)
{
   per = (double) (m_period * (double) RtActivePeriod::Instance()->getActivePeriodLSB());
   return( per );
}

double CSCMCDramDiag::getPeriodExp(double& per)
{
   per = (double) (m_period * (double) RT_TG_PER_EXP_LSB);
   return( per );
}

//##ModelId=4194F3F900FB
void CSCMCDramDiag::setup_period_ram(csc::UINT32 pageData)
{
   unsigned int section = pDPIN96->convertPageToSection(pageData);
   unsigned int nPeriod;
   unsigned int nPeriodVerify;

#if 0 & defined(DEBUG_MODE)
   sout << " setup_period_ram " << endl;
   m_DCInterface->LogMessage(1,sout);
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
   m_DCInterface->LogMessage(1,sout);*/
   pRT->w_K2writeOffset(section, R_TG_PER_RAM, 0, nPeriod);
   pRT->w_K2writeOffset(section, R_TG_PER_RAM, 1, nPeriod);
   nPeriodVerify = pRT->w_K2readOffset(section, R_TG_PER_RAM, 0);
   if (nPeriodVerify != nPeriod)  {
      sout << "Period readback != programmed value!!!  "
           << (nPeriodVerify * RtActivePeriod::Instance()->getActivePeriodLSB()) << endl;
      m_DCInterface->LogMessage(1,sout);
   }

   // Auto-decrement for the next run (i.e. for next pattern burst).
   // We decrement (rather than increment), so our diagnostics can
   // start with the easier (slower) periods first, and then gradually
   // run faster.
   nPeriod -= m_period_decr;
   setPeriod(nPeriod);

}

void CSCMCDramDiag::setup_period_exp_ram(csc::UINT32 pageData)
{
   unsigned int section = pDPIN96->convertPageToSection(pageData);
   unsigned int nPeriod;
   unsigned int nPeriodVerify;

#if 0 & defined(DEBUG_MODE)
   sout << " setup_period_ram " << endl;
   m_DCInterface->LogMessage(1,sout);
#endif

   // First clear all period RAM data.
   //for (int i=0; i<PERIOD_RAM_DEPTH; i++)
   for (int i=0; i<9; i++) {
      pRT->w_K2writeOffset(section, R_TG_PER_EXP_RAM, i, 0);
      check_bi_fifo_busy(10);
   }

   // Now set periods 0 and 1 to the specified value.
   // Present fail (PF) capture mode requires a period > 380 nsec for one
   // omni, or 680 nsec for two omni operation.
   getPeriodExp(cd_period);  // floating point period value
   getPeriod(nPeriod);   // same period value, but integer hardware format
   char buf[100]={0};
   /*sprintf(buf, " period value = %2.9e seconds, or %.8lf nsec.\n", cd_period, cd_period / 1.0E-09 );
   m_DCInterface->m_dlog->DLogTestMessage(1, buf);*/
   pRT->w_K2writeOffset(section, R_TG_PER_EXP_RAM, 0, nPeriod);
   pRT->w_K2writeOffset(section, R_TG_PER_EXP_RAM, 1, nPeriod);
   nPeriodVerify = pRT->w_K2readOffset(section, R_TG_PER_EXP_RAM, 0);
   if (nPeriodVerify != nPeriod)  {
      sout << "Period readback != programmed value!!!  "
           << (nPeriodVerify * RT_TG_PER_EXP_LSB) << endl;
      m_DCInterface->LogMessage(1,sout);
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
void CSCMCDramDiag::setup_uram(csc::UINT32 pageData, int startAddr,
      csc::UINT32 cycCount, csc::UINT32 stopAddr, bool ecr_en )
{
   char buf[1024];
   const int loadAddr = 0;               // URAM data load address

#if 0 & defined(DEBUG_MODE)
   sout << " setup_uram_rt " << endl;
   m_DCInterface->LogMessage(1,sout);
#endif

   pRT->w_rt_asm_init(TRUE);

   sprintf(buf, "0:   lrp=1 ld@boc rpt no_cyc fca_rst fcb_rst");
   pRT->w_rt_asm_uram(buf);

   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
   case CSCMCDramDiag::keDpin96_VMC:
      // Starting with MCFPGA rev "C" firmware, bit D31 of PG_URAM9 tells
      // the MCFPGA to jump to the specified vec mem address.
      // D31 == 0 means continue (increment)
      // D31 == 1 means branch to the address specified in D0:23.
      startAddr |= 0x80000000;
      break;
   default:
      break;
   }

   sprintf(buf, "1:   next if [lv]  lvmstart=%u lvmcount=%u ", (unsigned int) startAddr, cycCount);
   strcat(buf,  "eset=0  stv lcnt lvm fca_en fcb_en ecr  ");
   if (ecr_en == true)  {
      // Enable external capture ram (aka deep capture memory).
      strcat(buf,  "ecr  ");
   }
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, "2:   lrp=1 rpt no_cyc stop " );
   if (ecr_en == true)  {
      // Enable external capture ram (aka deep capture memory).
      strcat(buf,  "ecr  ");
   }
   pRT->w_rt_asm_uram(buf);

   unsigned int section = pDPIN96->convertPageToSection(pageData);
   int status = pRT->w_rt_asm_load(section, loadAddr);
   if (status == ERROR)  {
      sout << endl << "Error:  URAM assemble/load error," << __FILE__ << ", "
      << __LINE__ << endl << endl;
      m_DCInterface->LogMessage(1,sout);
   }

   // Set pattern starting location
   pRT->w_K2write(section, R_PG_URAM_ADD, loadAddr);

}

// Load the URAM program for fail_last_vector diag.  Similiar to the regular
// URAM setup, but in this case, the last vector executed comes from DRAM.
// i.e. the channel data comes from DRAM.  The 'stop' command itself must
// come from URAM, of course.
void CSCMCDramDiag::setup_uram_alternate(csc::UINT32 pageData, int startAddr,
      csc::UINT32 cycCount, csc::UINT32 stopAddr, bool ecr_en )
{
   char buf[1024];
   const int loadAddr = 0;               // URAM data load address

   pRT->w_rt_asm_init(TRUE);

   sprintf(buf, "0:   lrp=1 ld@boc rpt no_cyc fca_rst fcb_rst");
   pRT->w_rt_asm_uram(buf);

   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
   case CSCMCDramDiag::keDpin96_VMC:
      // Starting with MCFPGA rev "C" firmware, bit D31 of PG_URAM9 tells
      // the MCFPGA to jump to the specified vec mem address.
      // D31 == 0 means continue (increment)
      // D31 == 1 means branch to the address specified in D0:23.
      startAddr |= 0x80000000;
      // Don't set the branch bit on the stop vector.  I'm not sure why...
      stopAddr |= 0x00000000;
      break;
   default:
      break;
   }

   sprintf(buf, "1:   next if [lv]  lvmstart=%u lvmcount=%u ",  // 32_to_64_porting
      (unsigned int) startAddr, cycCount-1);
   strcat(buf,  "eset=0  stv lcnt lvm fca_en fcb_en  ");
   if (ecr_en == true)  {
      // Enable external capture ram (aka deep capture memory).
      strcat(buf,  "ecr  ");
   }
   pRT->w_rt_asm_uram(buf);

   //sprintf(buf, "2:   lrp=1 rpt no_cyc stop " );
   sprintf(buf, "2:   lvmstart=%u lvmcount=%u stop ", stopAddr, 1);
   strcat(buf,  "eset=0  stv lcnt lvm fca_en fcb_en  ");
   if (ecr_en == true)  {
      // Enable external capture ram (aka deep capture memory).
      strcat(buf,  "ecr  ");
   }
   pRT->w_rt_asm_uram(buf);

   unsigned int section = pDPIN96->convertPageToSection(pageData);
   int status = pRT->w_rt_asm_load(section, loadAddr);
   if (status == ERROR)  {
      sout << endl << "Error:  URAM assemble/load error," << __FILE__ << ", "
      << __LINE__ << endl << endl;
      m_DCInterface->LogMessage(1,sout);
   }

   // Set pattern starting location
   pRT->w_K2write(section, R_PG_URAM_ADD, loadAddr);

}


// Load the URAM program for the VMC sequencer test.
void CSCMCDramDiag::setup_uram_vmc(csc::UINT32 pageData, int startAddr,
      csc::UINT32 cycCount, csc::UINT32 stopAddr, bool ecr_en )
{
   char buf[1024];
   const int loadAddr = 0;               // URAM data load address

#if 0 & defined(DEBUG_MODE)
   sout << " setup_uram_vmc " << endl;
   m_DCInterface->LogMessage(1,sout);
#endif

   pRT->w_rt_asm_init(TRUE);

   sprintf(buf, "0:   lrp=1 ld@boc rpt no_cyc fca_rst fcb_rst");
   pRT->w_rt_asm_uram(buf);

#if defined(DPIN96_REV_C) || defined(DPIN96_VMC)
   // Starting with MCFPGA rev "C" firmware, bit D31 of PG_URAM9 tells
   // the MCFPGA to jump to the specified vec mem address.
   // D31 == 0 means continue (increment)
   // D31 == 1 means branch to the address specified in D0:23.
   startAddr |= 0x80000000;
#endif

   // Major difference between basic MC diags and the VMC sequencer test is
   // this:  we branch on [!dram], i.e. dram not busy signal, rather than
   // branch when lvm counter == 0.  Lvmcount is now a don't-care, I believe.
   sprintf(buf, "1:   next if [dram]  lvmstart=%u lvmcount=%u ",
      (unsigned int) startAddr, 0);
   strcat(buf,  "eset=0  stv lcnt lvm fca_en fcb_en  ");
   if (ecr_en == true)  {
      // Enable external capture ram (aka deep capture memory).
      strcat(buf,  "ecr  ");
   }
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, "2:   lrp=1 rpt no_cyc stop " );
   if (ecr_en == true)  {
      // Enable external capture ram (aka deep capture memory).
      strcat(buf,  "ecr  ");
   }
   pRT->w_rt_asm_uram(buf);

   unsigned int section = pDPIN96->convertPageToSection(pageData);
   int status = pRT->w_rt_asm_load(section, loadAddr);
   if (status == ERROR)  {
      sout << endl << "Error:  URAM assemble/load error," << __FILE__ << ", "
      << __LINE__ << endl << endl;
      m_DCInterface->LogMessage(1,sout);
   }

   // Set pattern starting location
   pRT->w_K2write(section, R_PG_URAM_ADD, loadAddr);

}


// Load the URAM program for diags -- using RT lib functions.
//##ModelId=4194F3F900FD
void CSCMCDramDiag::setup_uram2(csc::UINT32 pageData, int startAddr,
      csc::UINT64 cycCount, csc::UINT32 stopAddr, bool ecr_en )
{
   char buf[1024];
   const int loadAddr = 0;               // URAM data load address
   int ip = 0;

#if 0 & defined(DEBUG_MODE)
   sout << " setup_uram_rt " << endl;
   m_DCInterface->LogMessage(1,sout);
#endif

   pRT->w_rt_asm_init(TRUE);

   sprintf(buf, "%d:   lrp=1 ld@boc rpt no_cyc fca_rst fcb_rst", ip++);
   pRT->w_rt_asm_uram(buf);

   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
   case CSCMCDramDiag::keDpin96_VMC:
      // Starting with MCFPGA rev "C" firmware, bit D31 of PG_URAM9 tells
      // the MCFPGA to jump to the specified vec mem address.
      // D31 == 0 means continue (increment)
      // D31 == 1 means branch to the address specified in D0:23.
      startAddr |= 0x80000000;
      break;
   default:
      break;
   }

   for(unsigned int i = 0; i < cycCount / ~0U; i++ )
   {
	sprintf(buf, "%d:   next if [lv]  lvmstart=%u lvmcount=%u ", ip++, (unsigned int) startAddr, ~0U);
	strcat(buf,  "eset=0  stv lcnt lvm fca_en fcb_en  ");
	if (ecr_en == true)  {
		// Enable external capture ram (aka deep capture memory).
		strcat(buf,  "ecr  ");
	}
	pRT->w_rt_asm_uram(buf);
   }
   if(cycCount % ~0U)
   {
	sprintf(buf, "%d:   next if [lv]  lvmstart=%u lvmcount=%u ", ip++, (unsigned int) startAddr, (unsigned int)(cycCount % ~0U));
	strcat(buf,  "eset=0  stv lcnt lvm fca_en fcb_en  ");
	if (ecr_en == true)  {
		// Enable external capture ram (aka deep capture memory).
		strcat(buf,  "ecr  ");
	}
	pRT->w_rt_asm_uram(buf);
   }

   sprintf(buf, "%d:   lrp=1 rpt no_cyc stop ", ip);
   if (ecr_en == true)  {
      // Enable external capture ram (aka deep capture memory).
      strcat(buf,  "ecr  ");
   }
   pRT->w_rt_asm_uram(buf);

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


// Pattern3 is a vector containing a force fail condition that can be
// loaded at selected locations in DRAM.
#if defined(DPIN96_REV_B)
static const csc::UINT32 test_pattern3[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   0x10000001, 0x000000FE, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
#endif
static const csc::UINT32 test_pattern3_rev_c[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   0xDEAD0001, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
static const csc::UINT32 test_pattern3_vmc[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   0xDEAD0001, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   //                      0x00000001   D64-64 = STV
   //                      0x00001F00   D72-76 = opcode
   };

static const csc::UINT32 test_pattern3_ce_rev_c[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   0xDEAD0001, 0x0000FFFF, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
static const csc::UINT32 test_pattern3_ce_vmc[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   0xDEAD0001, 0x0000FFFF, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   //          0xFFFFFFFF               D32-63 = operand (rpt count)
   //                      0x00000001   D64-64 = STV
   //                      0x00001F00   D72-76 = opcode
   };


static const csc::UINT32 test_pattern_capture_fail[] = {
   // STV=0 on all vectors (D64)
   // Same STIL tag on each vector (0x1234)
   // Drive Hi (using data-independent format), Compare Lo, no repeat.
   // FC_START = D69, FC_END = D70
   // D68:  cycle type = data
   // D67:  cycle type = error
   0x12340001, 0x00000000, 0x00000071, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   //0x12340001, 0x00000000, 0x00000009, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };



// Pattern4 is a vector containing a 'repeat 3'  that can be
// loaded at selected locations in DRAM.
static const csc::UINT32 repeat3_rev_c[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo.
   0x007F0001, 0x00000003, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
static const csc::UINT32 repeat3_vmc[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo.
   // For VMC, actual # cycles = Repeat count + 2, e.g. Rpt-1 yields 3 cycles.
   0x007F0001, 0x00000001, 0x00000101, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   //                      0x00000001   D64-64 = STV
   //                      0x00001F00   D72-76 = opcode  (01=repeat)
   };


// Pattern4 is a vector containing a 'repeat 3'  that can be
// loaded at selected locations in DRAM.
static const csc::UINT32 repeatVector_rev_c[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo.
   0x007F0001, 0x00000003, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   };
static const csc::UINT32 repeatVector_vmc[] = {
   // STV=0 on all vectors
   // Same STIL tag on each vector
   // Drive Hi (using data-independent format), Compare Lo.
   // For VMC, actual # cycles = Repeat count + 2, e.g. Rpt-1 yields 3 cycles.
   0x007F0001, 0x00000003, 0x00000101, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   //                      0x00000001   D64-64 = STV
   //                      0x00001F00   D72-76 = opcode  (01=repeat)
   };



//##ModelId=4194F3F900AD
void CSCMCDramDiag::incrementPtr(int& ptr,
      int lowerLimit, int upperLimit)
{
   ptr++;
   if (ptr > upperLimit)  {
      ptr = lowerLimit;
   }
   if (ptr < lowerLimit)  {
      ptr = upperLimit;
   }
}


//##ModelId=4194F3F900BF
void CSCMCDramDiag::decrementPtr(int& ptr,
      int lowerLimit, int upperLimit)
{
   ptr--;
   if (ptr > upperLimit)  {
      ptr = lowerLimit;
   }
   if (ptr < lowerLimit)  {
      ptr = upperLimit;
   }
}

//****************************************************************************
//*
//****************************************************************************
#if (STREAM_LOADING_TEST_ENABLE)
void
CSCMCDramDiag::load_test_pattern_thru_loader(
   csc::UINT32          pageData,
   csc::UINT32          start_addr,
   csc::UINT32          count,
   unsigned int &       expectFailCount,
   csc::UINT32 &        expectLFSR,
   bool                 load_dram
)
{
   unsigned int i;
   // bitStream is used to calculate the LFSR expect value.
   unsigned int numbits         = count + 32768;
   csc_rt::RT_BIT *bitStream    = new csc_rt::RT_BIT[numbits];
   int failCycle                = 0;

   csc::UINT32 preserv(0);
   csc::UINT32 pattern_head[]   = { 0xc5c05f14, 0x0000112f };
   csc::UINT32 pattern_tail[]   = { 0x00000005, 0xffffffff };
   csc::UINT32 pattern_odd[]    = {
        0x00010216, 0x00000000, 0x00010000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0xfafa0007,
   };
   csc::UINT32 pattern_even[]   = {
        0x00010216, 0x00000000, 0x00010000, 0x00000000, 0x00000000, 0x00000000,
        0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff,
        0xfafa0007,
   };

   for (i=0; i<numbits; i++)  {
      bitStream[i] = 0;
   }

   /*sout << " Loading " << dec << count << " vectors to DRAM at addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   mc_init(pageData);

   CSCTesterMode  *tmode = CSCTesterMode::getInstance();

   // Skip in simulation
   if (tmode->getTesterMode() == csc::keOffline)
     return;

   for (unsigned int chan = 0; chan < 96; chan++) {
       pDPIN96->writePageDPIN96Reg(pageData, A_VMC_SIGNAL_ID + chan * 4,
                                0x1000 | chan);
   }

   // Reset VLD status register
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_CSR, 0x8000);
   // Set to auto fetch and flush
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x0083);
   // Start to load pattern from the vector address specified.
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, start_addr);
   // Disable CRC checking
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_CSR, 0x0081);

   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_PVL_STREAM, pattern_head[0]);
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_PVL_STREAM, count);

#  if (STREAM_LOAD_FAULTS)
   unsigned int   gap             = count / (STREAM_LOAD_FAULTS * 2);
   unsigned int   next_vect       = 1;
   unsigned int   change_flag     = 0;
   unsigned int   fault_counter   = 0;

   failCycle       = 0;
   expectFailCount = STREAM_LOAD_FAULTS;
#  endif  // STREAM_LOAD_FAULTS


   for (i=0; i<count; i++) bitStream[i] = 0;

   for (unsigned int n = 0; n < count / 2; n++)
      {
       unsigned int       m;

#      if (STREAM_LOAD_FAULTS)
       if ((next_vect == n) && (fault_counter < STREAM_LOAD_FAULTS))
          {
           preserv        = pattern_odd[2];
           pattern_odd[2] = 0xDEAD0001;
           change_flag    = 1;
           fault_counter++;
          }
#      endif

       for (m = 0; m < 13; m++)
          {
           pDPIN96->writePageDPIN96Reg(pageData, A_VMC_PVL_STREAM, pattern_odd[m]);
          }
       for (m = 0; m < 13; m++)
          {
           pDPIN96->writePageDPIN96Reg(pageData, A_VMC_PVL_STREAM, pattern_even[m]);
          }

#      if (STREAM_LOAD_FAULTS)
       if (change_flag)
          {
           bitStream[n * 2]        = 1;
           m_histCycCnt[failCycle] = n * 2;
           failCycle++;
           pattern_odd[2]          = preserv;
           change_flag             = 0;
           next_vect              += gap;
          }
#      endif
      }
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_PVL_STREAM, pattern_tail[0]);
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_PVL_STREAM, pattern_tail[1]);

   expectLFSR      = pRT->w_rt_LFSR_calc((csc_rt::UINT) count, bitStream);

   delete [] bitStream;

} // end CSCMCDramDiag::load_test_pattern_thru_loader

#endif  // STREAM_LOADING_TEST_ENABLE

// This function loads a binary test pattern (i.e. vector data)
// into DRAM in the specified DPIN96 board and memory controller.
// It uses a very low-level approach.
// This func always uses DRAM macro 0 (SABC) and 3-bit vector
// width mode.
// Count must be an integer multiple of 6.

void CSCMCDramDiag::load_test_pattern_basic(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int& expectFailCount,
      csc::UINT32& expectLFSR, bool load_dram )
{
   unsigned int i;
   const unsigned int wordsPerVector = NUM_WORDS_PER_VECT;
   // bitStream is used to calculate the LFSR expect value.
   unsigned int numbits = count + 32768;
   csc_rt::RT_BIT *bitStream = new csc_rt::RT_BIT[numbits];
   int failCycle = 0;

   for (i=0; i<numbits; i++)  {
      bitStream[i] = 0;
   }

   /*sout << " Loading " << dec << count << " vectors to DRAM at addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   mc_init(pageData);

   setVectorAddress(pageData, start_addr);

   // Load 1 extra vector at the end, to hopefully fix an
   // "X" data problem observed in the DSIM signal scan.
   const int extra=1;

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by count)
   // to the zero (background) pattern.
   // Skip the actual loading of DRAM (which can be slow) if the
   // caller did not request it.
   if (load_dram == true)  {
      for (i=0; i<(count+extra)*wordsPerVector; i++)  {
         if ((i%wordsPerVector)<wordsPerVector)  {
            switch (getFirmwareLevel())  {
            case CSCMCDramDiag::keDpin96_Rev_C:
               writeDramWord(pageData,
                  (i%wordsPerVector), test_pattern2_rev_c[ i%wordsPerVector ]);
               break;
            case CSCMCDramDiag::keDpin96_VMC:
               writeDramWord(pageData,
                  (i%wordsPerVector), test_pattern2_vmc[ i%wordsPerVector ]);
               break;
            default:
               break;
            }
         }
      }
      flushVLCtoDram(pageData);

   }
   /*sout << "Loading " << dec << extra
        << " extra vector(s) at end of pattern." << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Tag all vectors as pass initially.
   for (i=0; i<count; i++)  {
      bitStream[i] = 0;
   }

   // Now, store the "failing" vector at selected locations,
   // namely, at every (2**n) + 1 vector.
   //sout << showbase << hex ;
   for (i=1; i<26; i++)  {
      unsigned int foffset = ((1<<i) + 1);    // offset of fail vector from pat start
      unsigned int faddr   = foffset + start_addr;   // absolute addr of fail vector
      if (foffset > count)  {
         break;
      }
      bitStream[foffset] = 1;
      m_histCycCnt[failCycle] = foffset;
      failCycle++;

      check_dram_busy(pageData, 10);

#if 0 & defined(DEBUG_MODE)
      sout << "Loading fail vector at address " << faddr << endl;
      m_DCInterface->LogMessage(1,sout);
      m_DCInterface->CheckState();
#endif

      // Set DRAM start address & flush to DRAM
      setVectorAddress(pageData, faddr);

      for (unsigned int j=0; j<(wordsPerVector); j++)  {
         switch (getFirmwareLevel())  {
         case CSCMCDramDiag::keDpin96_Rev_C:
            writeDramWord(pageData, (j%wordsPerVector), test_pattern3_rev_c[j]);
            break;
         case CSCMCDramDiag::keDpin96_VMC:
            writeDramWord(pageData, (j%wordsPerVector), test_pattern3_vmc[j]);
            break;
         default:
            break;
         }
      }
      flushVLCtoDram(pageData);
   }
   // And, another fail at 'num_vectors - 3' (at Gerald's request).
   // But, only do this if there are > 20 vectors.
   if (count > 20)  {
      check_dram_busy(pageData, 10);
      unsigned int faddr = (start_addr + count) - 3;
      /*sout << "Loading fail vector at address " << faddr << endl;
      m_DCInterface->LogMessage(1,sout);*/
      m_DCInterface->CheckState();
      bitStream[faddr - start_addr] = 1;
      m_histCycCnt[failCycle] = faddr - start_addr;
      failCycle++;

      setVectorAddress(pageData, faddr);

      for (unsigned int j=0; j<(wordsPerVector); j++)  {
         switch (getFirmwareLevel())  {
         case CSCMCDramDiag::keDpin96_Rev_C:
            writeDramWord(pageData, (j%NUM_WORDS_PER_VECT), test_pattern3_rev_c[j]);
            break;
         case CSCMCDramDiag::keDpin96_VMC:
            writeDramWord(pageData, (j%NUM_WORDS_PER_VECT), test_pattern3_vmc[j]);
            break;
         default:
            break;
         }
      }
      flushVLCtoDram(pageData);
      i++;
   }

   // Swap the last two cycle count expect data, since the fails were
   // planted "out of order."
   if ((failCycle >= 2) && (m_histCycCnt[failCycle-2] > m_histCycCnt[failCycle-1]))  {
      int temp1 = m_histCycCnt[failCycle-1];
      m_histCycCnt[failCycle-1] = m_histCycCnt[failCycle-2];
      m_histCycCnt[failCycle-2] = temp1;
   }

   expectLFSR = pRT->w_rt_LFSR_calc((csc_rt::UINT) count, bitStream);

   //sout << dec ;
   expectFailCount = i-1;
   /*sout << "Planted " <<  expectFailCount << " failing vectors at addr (2**n)+1 .";
   sout << endl;
   sout << "Expect LFSR value =  " << hex << expectLFSR << dec << endl;
   m_DCInterface->LogMessage(1,sout);*/
   m_DCInterface->CheckState();

   delete [] bitStream;
}

// Guess / estimate the number of no-op vectors required after the VMC exit
// opcode.  The number is dependent on the tester period, and is determined
// empirically.  Although it's deterministic, it's a rather complex and
// undocumented function of Omni behavior.
unsigned int CSCMCDramDiag::guessNoOpCount(unsigned int period)
{
   struct lookupType {
      unsigned int period;
      unsigned int noOpCount;
   }  ;

   // Here's the lookup table.  It must be maintained in sorted order (by
   // period)!
   struct lookupType lookup[] = {
#if 0
      {10.0E-09, 11},
      {10.0195E-09, 11},
      {10.996E-09, 10},
      {11.9922E-09, 10},
      {12.5E-09, 9},
      {15.0E-09, 8},
      {17.5E-09, 7},
      {25.0E-09, 6},
      {33.33E-09, 5},
      {80.00E-09, 4},
      {100.00E-09, 3},
#endif
      {0x0200, 10},     //  10.000  nsec
      {0x0201, 10},     //  10.0195
      {0x0233,  9},     //  10.996
      {0x0266,  9},     //  11.9922
      {0x0280,  8},     //  12.5
      {0x0300,  7},     //  15.0
      {0x0380,  6},     //  17.5
      {0x0400,  6},     //  20.0
      {0x0401,  6},     //  20.0195
      {0x0500,  5},     //  25.0
      {0x06AB,  4},     //  33.33
      {0x0800,  4},     //  40.0
      {0x1000,  3},     //  80.0
      {0x1400,  2},     // 100.0

   };
   unsigned int tableSize = sizeof(lookup) / sizeof(lookup[0]);
   unsigned int ret = 2;   // 3 is the minimum # of no-ops

   for (unsigned int i=0; i<tableSize; i++) {
      if (period <= lookup[i].period) {
         ret = lookup[i].noOpCount ;
         //m_DCInterface->LogMessage(1,sout);
         break;
      }
   }

   return (ret);

}

void CSCMCDramDiag::load_test_pattern_vmc_seq(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int& expectFailCount,
      csc::UINT32& expectLFSR, bool load_dram )
{
   unsigned int i;
   const unsigned int wordsPerVector = NUM_WORDS_PER_VECT;
   // Number of no-op vectors required after a VMC exit / halt vector.
   int no_op_count;
   unsigned int temp1;
   no_op_count = guessNoOpCount(getPeriod(temp1));

   unsigned int numExitVectors = 1;
   // bitStream is used to calculate the LFSR expect value.
   unsigned int numCycles = count + numExitVectors + no_op_count;
   csc_rt::RT_BIT *bitStream = new csc_rt::RT_BIT[numCycles];
   int failCycle = 0;

   for (i=0; i<numCycles; i++)  {
      bitStream[i] = 0;
   }

   /*sout << " Loading " << dec << count << " vectors to DRAM at addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   mc_init(pageData);

   setVectorAddress(pageData, start_addr);

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by count)
   // to the zero (background) pattern.
   // Skip the actual loading of DRAM (which can be slow) if the
   // caller did not request it.

   if (load_dram == true)  {

      /*sout << "Loading " << dec << count
           << " vector(s) in body of pattern." << endl;
      m_DCInterface->LogMessage(1,sout);*/
      for (i=0; i<(count)*wordsPerVector; i++)  {
         if ((i%wordsPerVector)<wordsPerVector)  {
            writeDramWord(pageData,
               (i%wordsPerVector), test_pattern2_vmc[ i%wordsPerVector ]);
         }
      }

      /*sout << "Loading " << dec << numExitVectors
           << " exit vector(s)." << endl;
      m_DCInterface->LogMessage(1,sout);*/
      // Load the VMC exit vector (the halt vector)
      for (i=0; i<(numExitVectors)*wordsPerVector; i++)  {
         if ((i%wordsPerVector)<wordsPerVector)  {
            writeDramWord(pageData,
               (i%wordsPerVector), test_pattern_exit_vmc[ i%wordsPerVector ]);
         }
      }

      /*sout << "Loading " << dec << no_op_count
           << " vector(s) after the exit vector." << endl;
      m_DCInterface->LogMessage(1,sout);*/
      // Load 16 No-op vectors after the exit vector.
      for (i=0; i<(no_op_count)*wordsPerVector; i++)  {
         if ((i%wordsPerVector)<wordsPerVector)  {
            writeDramWord(pageData,
               (i%wordsPerVector), test_pattern2_vmc[ i%wordsPerVector ]);
         }
      }

      flushVLCtoDram(pageData);

   }
   // Tag all vectors as pass initially.
   for (i=0; i<numCycles; i++)  {
      bitStream[i] = 0;
   }

   // Now, store the "failing" vector at selected locations,
   // namely, at every (2**n) + 1 vector.
   //sout << showbase << hex ;
   for (i=1; i<24; i++)  {
      unsigned int foffset = ((1<<i) + 1);    // offset of fail vector from pat start
      unsigned int faddr   = foffset + start_addr;   // absolute addr of fail vector
      if (foffset > count)  {
         break;
      }
      bitStream[foffset] = 1;
      m_histCycCnt[failCycle] = foffset;
      failCycle++;

      check_dram_busy(pageData, 10);

#if 0 & defined(DEBUG_MODE)
      sout << "Loading fail vector at address " << faddr << endl;
      m_DCInterface->LogMessage(1,sout);
      m_DCInterface->CheckState();
#endif

      // Set DRAM start address & flush to DRAM
      setVectorAddress(pageData, faddr);

      for (unsigned int j=0; j<(wordsPerVector); j++)  {
         writeDramWord(pageData, (j%wordsPerVector), test_pattern3_vmc[j]);
      }
      flushVLCtoDram(pageData);
   }
   // And, another fail at 'num_vectors - 3' (at Gerald's request).
   // But, only do this if there are > 20 vectors.
   if (count > 20)  {
#if defined(DPIN96_REV_C)
      check_dram_busy(pageData, 10);
#endif
      unsigned int faddr = (start_addr + count) - 3;
      /*sout << "Loading fail vector at address " << faddr << endl;
      m_DCInterface->LogMessage(1,sout);*/
      m_DCInterface->CheckState();
      bitStream[faddr - start_addr] = 1;
      m_histCycCnt[failCycle] = faddr - start_addr;
      failCycle++;

      setVectorAddress(pageData, faddr);

      for (unsigned int j=0; j<(wordsPerVector); j++)  {
         writeDramWord(pageData, (j%NUM_WORDS_PER_VECT), test_pattern3_vmc[j]);
      }
      flushVLCtoDram(pageData);
      i++;
   }

   // Swap the last two cycle count expect data, since the fails were
   // planted "out of order."
   if (m_histCycCnt[failCycle-2] > m_histCycCnt[failCycle-1])  {
      int temp1 = m_histCycCnt[failCycle-1];
      m_histCycCnt[failCycle-1] = m_histCycCnt[failCycle-2];
      m_histCycCnt[failCycle-2] = temp1;
   }

   expectLFSR = pRT->w_rt_LFSR_calc((csc_rt::UINT) numCycles, bitStream);

   //sout << dec ;
   expectFailCount = i-1;
   /*sout << "Planted " <<  expectFailCount << " failing vectors at addr (2**n)+1 .";
   sout << endl;
   sout << "Expect LFSR value =  " << hex << expectLFSR << dec << endl;
   m_DCInterface->LogMessage(1,sout);*/
   m_DCInterface->CheckState();

   delete [] bitStream;
}


void CSCMCDramDiag::load_test_pattern_ce(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int& expectFailCount,
      csc::UINT32& expectLFSR, bool load_dram )
{
   unsigned int i;
   const unsigned int wordsPerVector = NUM_WORDS_PER_VECT;
   // bitStream is used to calculate the LFSR expect value.
   unsigned int numbits = count + 32768;
   csc_rt::RT_BIT *bitStream = new csc_rt::RT_BIT[numbits];
   int failCycle = 0;

   for (i=0; i<numbits; i++)  {
      bitStream[i] = 0;
   }

   /*sout << " Loading " << dec << count << " vectors to DRAM at addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   mc_init(pageData);

   setVectorAddress(pageData, start_addr);

   // Load 1 extra vector at the end, to hopefully fix an
   // "X" data problem observed in the DSIM signal scan.
   const int extra=1;

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by count)
   // to the zero (background) pattern.
   // Skip the actual loading of DRAM (which can be slow) if the
   // caller did not request it.
   if (load_dram == true)  {
      for (i=0; i<(count+extra)*wordsPerVector; i++)  {
         if ((i%wordsPerVector)<wordsPerVector)  {
            switch (getFirmwareLevel())  {
            case CSCMCDramDiag::keDpin96_Rev_C:
               writeDramWord(pageData, (i%wordsPerVector),
                  test_pattern_ce_rev_c[ i%wordsPerVector ]);
               break;
            case CSCMCDramDiag::keDpin96_VMC:
               writeDramWord(pageData, (i%wordsPerVector),
                  test_pattern_ce_vmc[ i%wordsPerVector ]);
               break;
            default:
               break;
            }
         }
      }
      flushVLCtoDram(pageData);

   }
   /*sout << "Loading " << dec << extra
        << " extra vector(s) at end of pattern." << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Tag all vectors as pass initially.
   for (i=0; i<count; i++)  {
      bitStream[i] = 0;
   }

   // Now, store the "failing" vector at selected locations,
   // namely, at every (2**n) + 1 vector.
   //sout << showbase << hex ;
   for (i=1; i<24; i++)  {
      unsigned int foffset = ((1<<i) + 1);    // offset of fail vector from pat start
      unsigned int faddr   = foffset + start_addr;   // absolute addr of fail vector
      if (foffset > count)  {
         break;
      }
      bitStream[foffset] = 1;
      m_histCycCnt[failCycle] = foffset;
      failCycle++;

      check_dram_busy(pageData, 10);

#if 0 & defined(DEBUG_MODE)
      sout << "Loading fail vector at address " << faddr << endl;
      m_DCInterface->LogMessage(1,sout);
      m_DCInterface->CheckState();
#endif

      // Set DRAM start address & flush to DRAM
      setVectorAddress(pageData, faddr);

      for (unsigned int j=0; j<(wordsPerVector); j++)  {
         switch (getFirmwareLevel())  {
         case CSCMCDramDiag::keDpin96_Rev_C:
            writeDramWord(pageData, (j%wordsPerVector),
               test_pattern3_ce_rev_c[j]);
            break;
         case CSCMCDramDiag::keDpin96_VMC:
            writeDramWord(pageData, (j%wordsPerVector),
               test_pattern3_ce_vmc[j]);
            break;
         default:
            break;
         }
      }
      flushVLCtoDram(pageData);
   }
   // And, another fail at 'num_vectors - 3' (at Gerald's request).
   // But, only do this if there are > 20 vectors.
   if (count > 20)  {
      check_dram_busy(pageData, 10);
      unsigned int faddr = (start_addr + count) - 3;
      /*sout << "Loading fail vector at address " << faddr << endl;
      m_DCInterface->LogMessage(1,sout);*/
      m_DCInterface->CheckState();
      bitStream[faddr - start_addr] = 1;
      m_histCycCnt[failCycle] = faddr - start_addr;
      failCycle++;

      setVectorAddress(pageData, faddr);

      for (unsigned int j=0; j<(wordsPerVector); j++)  {
         switch (getFirmwareLevel())  {
         case CSCMCDramDiag::keDpin96_Rev_C:
            writeDramWord(pageData, (j%NUM_WORDS_PER_VECT),
               test_pattern3_ce_rev_c[j]);
            break;
         case CSCMCDramDiag::keDpin96_VMC:
            writeDramWord(pageData, (j%NUM_WORDS_PER_VECT),
               test_pattern3_ce_vmc[j]);
            break;
         default:
            break;
         }
      }
      flushVLCtoDram(pageData);
      i++;
   }

   // Swap the last two cycle count expect data, since the fails were
   // planted "out of order."
   if (m_histCycCnt[failCycle-2] > m_histCycCnt[failCycle-1])  {
      int temp1 = m_histCycCnt[failCycle-1];
      m_histCycCnt[failCycle-1] = m_histCycCnt[failCycle-2];
      m_histCycCnt[failCycle-2] = temp1;
   }

   expectLFSR = pRT->w_rt_LFSR_calc((csc_rt::UINT) count, bitStream);

   //sout << dec ;
   expectFailCount = i-1;
   /*sout << "Planted " <<  expectFailCount << " failing vectors at addr (2**n)+1 .";
   sout << endl;
   sout << "Expect LFSR value =  " << hex << expectLFSR << dec << endl;
   m_DCInterface->LogMessage(1,sout);*/
   m_DCInterface->CheckState();

   delete [] bitStream;
}

// Load the vector pattern used for the M,N,O bit walk test.
void CSCMCDramDiag::load_test_pattern_bit_walk(csc::UINT32 pageData,
      csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int *expectFailCount,
      csc::UINT32 *expectLFSR, UINT *vplist, bool load_dram )
{
   unsigned int i, j;
   const unsigned int wordsPerVector = NUM_WORDS_PER_VECT;
   const unsigned int n_omni_chnl    = 48;
   // bitStream is used to calculate the LFSR expect value.  There will be a
   // unique LFSR value for each channel in this diagnostic.
   unsigned int numbits = count + 1;
   csc_rt::RT_BIT bitStream[n_omni_chnl][numbits];
   int failCycle = 0;

   // Tag all vectors as pass initially.
   memset(bitStream, 0, n_omni_chnl*numbits*sizeof(bitStream[0][0]));
   memset(expectFailCount, 0, n_omni_chnl*sizeof(expectFailCount[0]));

   /*sout << " Loading " << dec << count << " vectors to DRAM at addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   mc_init(pageData);

   setVectorAddress(pageData, start_addr);

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by count)
   // to the zero (background) pattern.
   // Skip the actual loading of DRAM (which can be slow) if the
   // caller did not request it.
   if (load_dram == true)  {
      // v stands for vector
      unsigned int  data[NUM_WORDS_PER_VECT];
	  
	  //initalize data
	  for(int i = 0 ; i < NUM_WORDS_PER_VECT ; ++i)
		  data[i] = 0;
	  
      for (unsigned int v=0; v<count; v++)  {

            // Figure out where to put the single '1' in this vector, to
            // achieve the walking 1 effect.  The total vector width is 224
            // bits, with drive data (M) from D80-127, expect data (N) from
            // 128-175, and mask data (O) from 176-223.
            unsigned int  ch = (v/2) % n_omni_chnl;   // 0 <= channel < 48

            // Start with the same all-pass background pattern used in the MC
            // basic diag.
            switch (getFirmwareLevel())  {
            case CSCMCDramDiag::keDpin96_Rev_C:
               memcpy(data, test_pattern2_rev_c,
                  sizeof(data[0])*NUM_WORDS_PER_VECT);
               break;
            case CSCMCDramDiag::keDpin96_VMC:
               memcpy(data, test_pattern2_vmc,
                  sizeof(data[0])*NUM_WORDS_PER_VECT);
               break;
            default:
               break;
            }

            if ((v%2) == 0)  {
               // Even-numbered vectors have a single walk-one bit in drive,
               // expect, or mask (M, N, or O, respectively).
               if ((v%288) < 96)  {
                  // M bit
                  if (ch < 16)  {
                     data[2] = data[2] | 1 << (ch+16);
                  }
                  else {
                     data[3] = data[3] | 1 << (ch-16);
                  }
               }
               else if ((v%288) < 192)  {
                  // N bit
                  data[0] = data[0] | 1;    // Fset 1;
                  if (ch < 32)  {
                     data[4] = data[4] | 1 << (ch);
                  }
                  else {
                     data[5] = data[5] | 1 << (ch-32);
                  }
               }
               else if ((v%288) < 288)  {
                  // O  bit
                  data[0] = data[0] | 2;    // Fset 2;
                  if (ch < 16)  {
                     data[5] = data[5] | 1 << (ch+16);
                  }
                  else {
                     data[6] = data[6] | 1 << (ch-16);
                  }
               }
               bitStream[ch][v] = 1;
               expectFailCount[ch]++;
               if (failCycle<63)  {
                  m_histCycCnt[failCycle] = v;
               }
               failCycle++;
            }   // if v%2
            else  {
               // Odd-numbered vectors have the default all-zero passing data
               // pattern.  That is, pad data.
            }

            for (j=0; j<wordsPerVector; j++)  {
               writeDramWord(pageData, (j%NUM_WORDS_PER_VECT), data[j]);
            }
      }
      flushVLCtoDram(pageData);

   }

   //sout << dec ;
   ASSERT (*vplist == n_omni_chnl);
   for (i=0; i<n_omni_chnl; i++) {
      // Init the LFSR before each call to LFSR_calc.   BJW, 2006-03-01
      pRT->w_rt_vp_set_vp(*++vplist);
      pRT->w_rt_LFSR_init(0);
      pRT->w_rt_vp_set_vp(RT_VP_NULL);

      expectLFSR[i] = pRT->w_rt_LFSR_calc((csc_rt::UINT) count, bitStream[i]);
#if 0
      if (i<5) {
         sout << "Ch " << i ;
         sout << "  expect LFSR value =  " << hex << expectLFSR[i] << dec << endl;
         m_DCInterface->LogMessage(1,sout);
         m_DCInterface->CheckState();
      }
#endif
   }


}

// Load the 'quiescent' vector pattern used in the alternate Omni/MC during
// the M,N,O bit walk test.  No drive/compare data, and no fails.
void CSCMCDramDiag::load_test_pattern_quiescent(csc::UINT32 pageData,
      csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int *expectFailCount,
      csc::UINT32 *expectLFSR, UINT *vplist, bool load_dram )
{
   unsigned int i, j;
   const unsigned int wordsPerVector = NUM_WORDS_PER_VECT;
   const unsigned int n_omni_chnl    = 48;
   // bitStream is used to calculate the LFSR expect value.  There will be a
   // unique LFSR value for each channel in this diagnostic.
   unsigned int numbits = count + 1;
   csc_rt::RT_BIT bitStream[n_omni_chnl][numbits];

   // Tag all vectors as pass initially.
   memset(bitStream, 0, n_omni_chnl*numbits*sizeof(bitStream[0][0]));
   memset(expectFailCount, 0, n_omni_chnl*sizeof(expectFailCount[0]));

   /*sout << " Loading " << dec << count << " vectors to DRAM at addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   mc_init(pageData);

   setVectorAddress(pageData, start_addr);

   // Load 1 extra vector at the end, to hopefully fix an
   // "X" data problem observed in the DSIM signal scan.
   const int extra=0;

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by count)
   // to the zero (background) pattern.
   // Skip the actual loading of DRAM (which can be slow) if the
   // caller did not request it.
   if (load_dram == true)  {
      // v stands for vector
      unsigned int  data[NUM_WORDS_PER_VECT];
	  
	  // initalize data
	  for(int i = 0 ; i < NUM_WORDS_PER_VECT ; ++i)
		  data[i] = 0;
	  
      for (unsigned int v=0; v<(count+extra); v++)  {

            // Start with the same all-pass background pattern used in the MC
            // basic diag.
            switch (getFirmwareLevel())  {
            case CSCMCDramDiag::keDpin96_Rev_C:
               memcpy(data, test_pattern2_rev_c,
                  sizeof(data[0])*NUM_WORDS_PER_VECT);
               break;
            case CSCMCDramDiag::keDpin96_VMC:
               memcpy(data, test_pattern2_vmc,
                  sizeof(data[0])*NUM_WORDS_PER_VECT);
               break;
            default:
               break;
            }


            for (j=0; j<wordsPerVector; j++)  {
               writeDramWord(pageData, (j%NUM_WORDS_PER_VECT), data[j]);
            }
      }
      flushVLCtoDram(pageData);

   }

   //sout << dec ;
   ASSERT(n_omni_chnl == *vplist);
   for (i=0; i<n_omni_chnl; i++) {
      // Init the LFSR before each call to LFSR_calc.   BJW, 2006-03-01
      pRT->w_rt_vp_set_vp(*++vplist);
      pRT->w_rt_LFSR_init(0);
      pRT->w_rt_vp_set_vp(RT_VP_NULL);

      expectLFSR[i] = pRT->w_rt_LFSR_calc((csc_rt::UINT) count, bitStream[i]);
#if 0
      if (i<5) {
         sout << "Ch " << i ;
         sout << "  expect LFSR value =  " << hex << expectLFSR[i] << dec << endl;
         m_DCInterface->LogMessage(1,sout);
         m_DCInterface->CheckState();
      }
#endif
   }


}


// Load a test pattern with a fail on the last vector.
// Some other vectors also have fails.
void CSCMCDramDiag::load_test_pattern_fail_last_vec
(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int& expectFailCount,
      csc::UINT32& expectLFSR, bool load_dram )
{
   unsigned int i;
   const unsigned int wordsPerVector = NUM_WORDS_PER_VECT;
   // bitStream is used to calculate the LFSR expect value.
   unsigned int numbits = count + 32768;
   csc_rt::RT_BIT *bitStream = new csc_rt::RT_BIT[numbits];
   int failCycle = 0;

   for (i=0; i<numbits; i++)  {
      bitStream[i] = 0;
   }

   /*sout << " Loading " << dec << count << " vectors to DRAM at addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   mc_init(pageData);

   // The following steps come from the MC FPGA overview slides.

   setVectorAddress(pageData, start_addr);

   // Load 1 extra vector at the end, to hopefully fix an
   // "X" data problem observed in the DSIM signal scan.
   const int extra=1;

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by count)
   // to the zero (background) pattern.
   // Skip the actual loading of DRAM (which can be slow) if the
   // caller did not request it.
   if (load_dram == true)  {
      for (i=0; i<(count+extra)*wordsPerVector; i++)  {
         if ((i%wordsPerVector)<wordsPerVector)  {
            switch (getFirmwareLevel())  {
            case CSCMCDramDiag::keDpin96_Rev_C:
               writeDramWord(pageData,
                  (i%wordsPerVector), test_pattern2_rev_c[ i%wordsPerVector ]);
               break;
            case CSCMCDramDiag::keDpin96_VMC:
               writeDramWord(pageData,
                  (i%wordsPerVector), test_pattern2_vmc[ i%wordsPerVector ]);
               break;
            default:
               break;
            }
         }

      }
      flushVLCtoDram(pageData);
   }
   /*sout << "Loading " << dec << extra
        << " extra vector(s) at end of pattern." << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Tag all vectors as pass initially.
   for (i=0; i<count; i++)  {
      bitStream[i] = 0;
   }

   // Now, store the "failing" vector at selected locations,
   // namely, at every (2**n) + 1 vector.
   //sout << showbase << hex ;
   for (i=1; i<24; i++)  {
      unsigned int foffset = ((1<<i) + 1);    // offset of fail vector from pat start
      unsigned int faddr   = foffset + start_addr;   // absolute addr of fail vector
      if (foffset > count)  {
         break;
      }
      bitStream[foffset] = 1;
      m_histCycCnt[failCycle] = foffset;
      failCycle++;

      check_dram_busy(pageData, 10);

#if 0 & defined(DEBUG_MODE)
      sout << "Loading fail vector at address " << faddr << endl;
      m_DCInterface->LogMessage(1,sout);
      m_DCInterface->CheckState();
#endif

      // Set DRAM start address & flush to DRAM
      setVectorAddress(pageData, faddr);

      for (unsigned int j=0; j<(wordsPerVector); j++)  {
         switch (getFirmwareLevel())  {
         case CSCMCDramDiag::keDpin96_Rev_C:
            writeDramWord(pageData, (j%wordsPerVector), test_pattern3_rev_c[j]);
            break;
         case CSCMCDramDiag::keDpin96_VMC:
            writeDramWord(pageData, (j%wordsPerVector), test_pattern3_vmc[j]);
            break;
         default:
            break;
         }
      }
      flushVLCtoDram(pageData);
   }
   // And, another fail at 'num_vectors - 0', which is the main
   // point of this diagnostic.
   {
      check_dram_busy(pageData, 10);
      unsigned int faddr = (start_addr + count) - 0;
      /*sout << "Loading fail vector at address " << faddr << endl;
      m_DCInterface->LogMessage(1,sout);*/
      m_DCInterface->CheckState();
      bitStream[faddr - start_addr] = 1;
      m_histCycCnt[failCycle] = faddr - start_addr;
      failCycle++;
      setVectorAddress(pageData, faddr);
      for (unsigned int j=0; j<(wordsPerVector); j++)  {
         switch (getFirmwareLevel())  {
         case CSCMCDramDiag::keDpin96_Rev_C:
            writeDramWord(pageData, (j%wordsPerVector), test_pattern3_rev_c[j]);
            break;
         case CSCMCDramDiag::keDpin96_VMC:
            writeDramWord(pageData, (j%wordsPerVector), test_pattern3_vmc[j]);
            break;
         default:
            break;
         }
      }
      flushVLCtoDram(pageData);
      i++;
   }


   // Swap the last two cycle count expect data, since the fails were
   // planted "out of order."
   // This will fail if the last vector falls on a (2**n)+1 address.
   if (m_histCycCnt[failCycle-2] > m_histCycCnt[failCycle-1])  {
      int temp1 = m_histCycCnt[failCycle-1];
      m_histCycCnt[failCycle-1] = m_histCycCnt[failCycle-2];
      m_histCycCnt[failCycle-2] = temp1;
   }

   expectLFSR = pRT->w_rt_LFSR_calc((csc_rt::UINT) count+1, bitStream);

   //sout << dec ;
   expectFailCount = i-1;
   /*sout << "Planted " <<  expectFailCount << " failing vectors at addr (2**n)+1 .";
   sout << endl;
   sout << "Expect LFSR value =  " << hex << expectLFSR << dec << endl;
   m_DCInterface->LogMessage(1,sout);*/
   m_DCInterface->CheckState();

   delete [] bitStream;
}


// Load a test pattern with walking '1' fails.
// Use two diagonal stripes (offset by 7 ? channels), to catch possible
// fail sync problems between two omni's:  fails on exactly two channels
// (different slices), on the same vector.
void CSCMCDramDiag::load_test_pattern_fail_per_channel
(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int *expectFailCount,
      csc::UINT32 *expectLFSR, int brdOffset, bool load_dram )
{
   unsigned int chan;
   // two channels for 2 diagonals
   signed int chanA, chanB;
   const unsigned int diagonalOffset = 8;
   unsigned int i;
   const unsigned int last_chan = DP96_MAX_PINS;   // 48 chan per Omni * 2
   const unsigned int wordsPerVector = NUM_WORDS_PER_VECT;
   // bitStream is used to calculate the LFSR expect value.
   // Compute / maintain a LFSR value for each omni channel.
   // Allocate enough elements to allow for 2 slices (2 omni's) worth
   // of data, since load_test_pattern_fail_per_channel will be called twice.
   unsigned int numbits = (count) + 10;
   csc_rt::RT_BIT *bitStream[last_chan];
   //m_DCInterface->LogMessage(1,sout);
   for (chan=0; chan<last_chan; chan++)  {
      bitStream[chan] = new csc_rt::RT_BIT[numbits];
      // Tag all vectors / cycles as pass initially.
      memset((void *) bitStream[chan], 0, numbits * sizeof(bitStream[0][0]));
      expectFailCount[chan] = 0;
   }
   unsigned int failCycle = 0;
   static csc::UINT32 test_pattern_rev_c[] = {
      // STV=1 on all vectors
      // Same STIL tag on each vector
      // Drive Lo, Compare Lo, do not mask.
      //   w0          w1         w2          w3          w4          w5          w6
      0x00020000, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
      };
   static csc::UINT32 test_pattern_vmc[] = {
      // STV=1 on all vectors
      // Same STIL tag on each vector
      // Drive Lo, Compare Lo, no repeats.
      //   w0          w1         w2          w3          w4          w5          w6
      0x00020000, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
      //                      0x00000001   D64-64 = STV
      //                      0x00001F00   D72-76 = opcode
      };

   /*sout << " Loading " << dec << count << " vectors to DRAM at addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   mc_init(pageData);

   setVectorAddress(pageData, start_addr);

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by count)
   // to the "background" pattern, for both slices (both MCFPGA).
   // Skip the actual loading of DRAM (which can be slow) if the
   // caller did not request it.
   if (load_dram == true)  {
      for (i=0; i<(count)*wordsPerVector; i++)  {
         if ((i%wordsPerVector)<wordsPerVector)  {
            switch (getFirmwareLevel())  {
            case CSCMCDramDiag::keDpin96_Rev_C:
               writeDramWord(pageData,
                  (i%wordsPerVector), test_pattern_rev_c[ i%wordsPerVector ]);
               break;
            case CSCMCDramDiag::keDpin96_VMC:
               writeDramWord(pageData,
                  (i%wordsPerVector), test_pattern_vmc[ i%wordsPerVector ]);
               break;
            default:
               break;
            }
         }
      }
      flushVLCtoDram(pageData);
   }

   // Now, plant the fail at selected locations,
   // namely, at channel = vector addr, and channel = vector addr + 7.
   //sout << showbase << hex ;
   unsigned int vecAddr;
   for (vecAddr=0+start_addr; vecAddr<(count+start_addr); vecAddr++)  {
#if 0
      if ((vecAddr > HISTORY_RAM_DEPTH))  {
         sout << "vecAddr > HISTORY_RAM_DEPTH, breaking out of loop." << endl;
         m_DCInterface->LogMessage(1,sout);
         break;
      }
#endif
      // Plant no fails on the first vector.  Make sure Omni can detect
      // 'all pass' correctly.
      chanA = (vecAddr - 1) ;
      chanB = (vecAddr - diagonalOffset) ;
      if (chanA > static_cast<signed int>(last_chan))  {
         chanA = chanA % last_chan;
      }
      if (chanB > static_cast<signed int>(last_chan))  {
         chanB = chanB % last_chan;
      }
      {
         bool fail_this_vector = false;
         assert(vecAddr < numbits);
         if ((chanA >= 0) && (chanA < static_cast<signed int>(last_chan)))  {
            // Only plant a fail if 0 <= chan <= 96
            bitStream[chanA][vecAddr] = 1;
            expectFailCount[chanA]++;
            fail_this_vector = true;
#if 0
            sout << "Planting fail on chan " << chanA << " at address " << vecAddr << endl;
#endif
         }
         if ((chanB >= 0) && (chanB < static_cast<signed int>(last_chan)))  {
            bitStream[chanB][vecAddr] = 1;
            expectFailCount[chanB]++;
            fail_this_vector = true;
#if 0
            sout << "Planting fail on chan " << chanB << " at address " << vecAddr << endl;
#endif
         }
#if 0
         m_DCInterface->LogMessage(1,sout);
         m_DCInterface->CheckState();
#endif
         if ((fail_this_vector == true) && (failCycle < HISTORY_RAM_DEPTH))  {
            m_histCycCnt[failCycle] = vecAddr;
            failCycle++;
         }
      }

      check_dram_busy(pageData, 10);

      // Set DRAM start address for the current slice only.
      // Program vector data for channel A (the first diagonal).
      // This is complicated, because sometimes, both channels (i.e both
      // diagonals) will be in the same Omni, and sometimes they'll be in
      // different Omni's.
      unsigned int chanAPage = (chanA < static_cast<signed int>(last_chan/2)) ?
            dpin96::Page_MemCtrl_0 : dpin96::Page_MemCtrl_1 ;
      unsigned int chanBPage = (chanB < static_cast<signed int>(last_chan/2)) ?
            dpin96::Page_MemCtrl_0 : dpin96::Page_MemCtrl_1 ;

      bool chanAvalid = true;
      bool chanBvalid = true;
      if ((chanA < 0) || (chanA >= static_cast<signed int>(last_chan)))  {
         chanAvalid = false;
      }
      if ((chanB < 0) || (chanB >= static_cast<signed int>(last_chan)))  {
         chanBvalid = false;
      }

      // Program one vector of data for both diagonal stripes
      if ((chanAPage == chanBPage) && (chanAvalid == true) &&
          (chanBvalid == true))  {
         setVectorAddress(chanAPage, vecAddr);

         // Determine the location of the compare bit for channel 'i' within the
         // current vector.  The compare (N) bits are located from 128-175.
         // That falls within words 4 through 5 (starting from zero).
         //unsigned int n_word;    // choose word
         unsigned int n_bit;     // choose bit within the word
         unsigned int data4 = 0x00000000;
         unsigned int data5 = 0x00000000;
         unsigned int vecData[7] = {0,0,0,0,0,0,0};

         // Compute the N-bit (compare bit) pattern first for channel A,
         // then 'or' it with the N-bit pattern for channel B.
         unsigned int omni_channel = (chanA % (last_chan / 2));
         if (omni_channel<32)  {
            //n_word = 5;   // Vector word 5 (range is 0 .. 7)
            n_bit  = omni_channel;
            data4 = data4 | (1 << n_bit);
         }
         else  {
            //n_word = 6;
            n_bit  = omni_channel-32;
            data5 = data5 | (1 << n_bit);
         }
         omni_channel = (chanB % (last_chan / 2));
         if (omni_channel<32)  {
            //n_word = 5;   // Vector word 5 (range is 0 .. 7)
            n_bit  = omni_channel;
            data4 = data4 | (1 << n_bit);
         }
         else  {
            //n_word = 6;
            n_bit  = omni_channel-32;
            data5 = data5 | (1 << n_bit);
         }

         for (unsigned int j=0; j<(wordsPerVector); j++)  {
            if ((j==4))  {
               vecData[j] = data4;
            }
            else if ((j==5))  {
               vecData[j] = data5;
            }
            else {
               switch (getFirmwareLevel())  {
               case CSCMCDramDiag::keDpin96_Rev_C:
                  vecData[j] = test_pattern_rev_c[j];
                  break;
               case CSCMCDramDiag::keDpin96_VMC:
                  vecData[j] = test_pattern_vmc[j];
                  break;
               default:
                  break;
               }
            }
         }

         for (unsigned int j=0; j<(wordsPerVector); j++)  {
            writeDramWord(chanAPage, (j%wordsPerVector), vecData[j]);
         }
         flushVLCtoDram(chanAPage);
      }  // chanAPage == chanBPage
      else  {
         // The two channels to be programmed lie in different MCFPGA's.
         setVectorAddress(pageData, vecAddr);

         // Determine the location of the compare bit for channel 'i' within the
         // current vector.  The compare (N) bits are located from 128-175.
         // That falls within words 4 through 5 (starting from zero).
         //unsigned int n_word;
         unsigned int n_bit;
         unsigned int data4 = 0x00000000;
         unsigned int data5 = 0x00000000;
         unsigned int vecDataA[7] = {0,0,0,0,0,0,0};
		 unsigned int vecDataB[7] = {0,0,0,0,0,0,0};

         // There's only 48 chan per Omni.  We want a walk-1 pattern
         // across both slices.
         unsigned int omni_channel = (chanA % (last_chan / 2));
         if (omni_channel<32)  {
            //n_word = 5;   // Vector word 5 (range is 0 .. 7)
            n_bit  = omni_channel;
            data4 = data4 | (1 << n_bit);
         }
         else  {
            //n_word = 6;
            n_bit  = omni_channel-32;
            data5 = data5 | (1 << n_bit);
         }

         for (unsigned int j=0; j<(wordsPerVector); j++)  {
            if ((j==4))  {
               vecDataA[j] = data4;
            }
            else if ((j==5))  {
               vecDataA[j] = data5;
            }
            else {
               switch (getFirmwareLevel())  {
               case CSCMCDramDiag::keDpin96_Rev_C:
                  vecDataA[j] = test_pattern_rev_c[j];
                  break;
               case CSCMCDramDiag::keDpin96_VMC:
                  vecDataA[j] = test_pattern_vmc[j];
                  break;
               default:
                  break;
               }
            }
         }


         data4 = data5 = 0;
         omni_channel = (chanB % (last_chan / 2));
         if (omni_channel<32)  {
            //n_word = 5;   // Vector word 5 (range is 0 .. 7)
            n_bit  = omni_channel;
            data4 = data4 | (1 << n_bit);
         }
         else  {
            //n_word = 6;
            n_bit  = omni_channel-32;
            data5 = data5 | (1 << n_bit);
         }

         for (unsigned int j=0; j<(wordsPerVector); j++)  {
            if ((j==4))  {
               vecDataB[j] = data4;
            }
            else if ((j==5))  {
               vecDataB[j] = data5;
            }
            else {
               switch (getFirmwareLevel())  {
               case CSCMCDramDiag::keDpin96_Rev_C:
                  vecDataB[j] = test_pattern_rev_c[j];
                  break;
               case CSCMCDramDiag::keDpin96_VMC:
                  vecDataB[j] = test_pattern_vmc[j];
                  break;
               default:
                  break;
               }
            }
         }

         for (unsigned int j=0; j<(wordsPerVector); j++)  {
            if (chanAvalid == true)  {
               writeDramWord(chanAPage, (j%wordsPerVector), vecDataA[j]);
               flushVLCtoDram(chanAPage);
            }
            if (chanBvalid == true)  {
               writeDramWord(chanBPage, (j%wordsPerVector), vecDataB[j]);
               flushVLCtoDram(chanBPage);
            }
         }
      }  // chanB
   }  // for (vecAddr ...)

   for (chan=0; chan<last_chan; chan++)  {
      // Seed the Linear Feedback Shift Reg (LFSR).
      // It contains the post-run fail signature.
      // Be sure to set the VP list first.
      pRT->w_rt_vp_set_vp(chan + (DP96_MAX_PINS*brdOffset));
      pRT->w_rt_LFSR_init(0);
      pRT->w_rt_vp_set_vp(RT_VP_NULL);

      assert(chan < last_chan);
      expectLFSR[chan] = pRT->w_rt_LFSR_calc((csc_rt::UINT) count, bitStream[chan]);
      m_DCInterface->CheckState();
   }

   /*sout << dec ;
   sout << "Planted " <<  expectFailCount[0] << " failing vectors on channel 0 .";
   sout << endl;
   m_DCInterface->LogMessage(1,sout);*/
   m_DCInterface->CheckState();

   for (chan=0; chan<last_chan; chan++)  {
      assert(chan < last_chan);
      delete [] bitStream[chan];
   }
}

// Explicitly clear a specified portion of DRAM, in case executable
// vectors were loaded there previously.
void CSCMCDramDiag::clear_dram(csc::UINT32 pageData,
   csc::UINT32 start_addr, csc::UINT32 count )
{
   unsigned int i;
   const unsigned int wordsPerVector = NUM_WORDS_PER_VECT;
   static csc::UINT32 test_pattern[] = {
      // STV=1 on all vectors
      // Same STIL tag on each vector
      // Drive Lo, Compare Lo, do not mask.
      //   w0          w1         w2          w3          w4          w5          w6
      0x00020000, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
      };


   /*sout << " Clearing " << dec << count << " vectors in DRAM at addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   mc_init(pageData);

   // The following steps come from the MC FPGA overview slides.

   setVectorAddress(pageData, start_addr);

   // Write data to DRAM.
   {
      for (i=0; i<(count)*wordsPerVector; i++)  {
         if ((i%wordsPerVector)<wordsPerVector)  {
            writeDramWord(pageData,
               (i%wordsPerVector), test_pattern[ i%wordsPerVector ]);
         }

      }
      flushVLCtoDram(pageData);
   }
}


// Explicitly clear a specified portion of DRAM capture memory.
void CSCMCDramDiag::clear_capture_memory(csc::UINT32 pageData,
   csc::UINT32 start_addr, csc::UINT32 count )
{
   unsigned int i;
   const unsigned int wordsPerVector = 3;  // 96 bits
   static csc::UINT32 pattern[wordsPerVector] = {
      //   w0          w1         w2
      0x00000000, 0x00000000, 0x00000000,
      };


   /*sout << " Clearing " << dec << count << " vectors in capture RAM at addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   mc_init(pageData);

   // The following steps come from the MC FPGA overview slides.

   setCaptureAddress(pageData, start_addr);

   // Write data to DRAM.
   {
      for (i=0; i<(count)*wordsPerVector; i++)  {
         if ((i%wordsPerVector)<wordsPerVector)  {
            pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_WR_DAT,
               pattern[ i%(wordsPerVector) ]);
         }

      }
   }

   // Restore Macro setting for subsequent access.
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_MCRO, MC_DRAM_MACRO_SOURCE_DATA);
}

// This function loads a binary test pattern (i.e. vector data)
// into DRAM in the specified DPIN96 board and memory controller.
// It uses a very low-level approach.
// vecDepth must be an integer multiple of 7 (DRAM vector width, in words).
void CSCMCDramDiag::load_test_pattern_loop2(csc::UINT32 pageData,
      csc::UINT32 start_addr,
      csc::UINT32 vecDepth, unsigned int loopSize,
      unsigned int loopCount, csc::UINT64& cycleCount, bool load_dram )
{
   unsigned int i;
   const unsigned int wordsPerVector = NUM_WORDS_PER_VECT;

   // Define the loop attributes for this diagnostic.
   // Loop size includes the loop start & stop vectors.
   unsigned int loopStart = 0;

#if 0 & defined(DEBUG_MODE)
   sout << " Loading " << dec << vecDepth << " vectors to DRAM at addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);
#endif

   mc_init(pageData);

   setVectorAddress(pageData, start_addr);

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
         switch (getFirmwareLevel())  {
         case CSCMCDramDiag::keDpin96_Rev_C:
            writeDramWord(pageData,
               (i%wordsPerVector), test_pattern2_rev_c[ i%wordsPerVector ]);
            break;
         case CSCMCDramDiag::keDpin96_VMC:
            writeDramWord(pageData,
               (i%wordsPerVector), test_pattern2_vmc[ i%wordsPerVector ]);
            break;
         default:
            break;
         }
      }
      flushVLCtoDram(pageData);
   }
#if 0 & defined(DEBUG_MODE)
   sout << "Loading " << dec << extra
        << " extra vector(s) at end of pattern." << endl;
   m_DCInterface->LogMessage(1,sout);
#endif

   insertLoop2(pageData, loopStart, loopStart + loopSize - 1, loopCount);
   cycleCount = ((csc::UINT64)loopCount) * ((csc::UINT64)loopSize);
}


// This function loads a binary test pattern (i.e. vector data)
// into DRAM in the specified DPIN96 board and memory controller.
// It uses a very low-level approach.
// vecDepth must be an integer multiple of 7 (DRAM vector width, in words).
void CSCMCDramDiag::load_test_pattern_loop1(csc::UINT32 pageData,
      csc::UINT32 start_addr,
      csc::UINT32 vecDepth, csc::UINT32& expectFailCount,
      csc::UINT32& expectLFSR, csc::UINT32& cycleCount, bool load_dram )
{
   unsigned int i;
   const unsigned int wordsPerVector = NUM_WORDS_PER_VECT;

   // Define the loop attributes for this diagnostic.
   // Loop size includes the loop start & stop vectors.
   const unsigned int numLoops = 2;
   const unsigned int loopSize[numLoops] = {6, 6};
   const unsigned int loopCount[numLoops] = {2, 2};
   // SPR167515
   // Move the loop from the bottom of the pattern data to allow some 
   // cusion for the vector run to stop. Otherwise the fail count may not be able to
   // be recorded.
   // The original line was
   // unsigned int loopStart[numLoops] = {0, vecDepth-loopSize[1]};
   unsigned int loopStart[numLoops] = {0, vecDepth-loopSize[1] - 20};

   // bitStream is used to calculate the LFSR expect value.
   int numCycles = vecDepth;
   for (i=0; i<numLoops; i++)  {
      if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_Rev_C)  {
         // Subtract 1 from loop count, because the 1st pass
         // through the loop is already counted in 'vecDepth.'
         numCycles += (loopSize[i] * (loopCount[i] - 1));
      }
      if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_VMC)  {
         // Add 2 to loop count, because loop count 0 yields two complete
         // passes through the loop.
         numCycles += (loopSize[i] * (loopCount[i] + 2));
      }
   }

   // Allocate the bit stream for calculating LFSR signature,
   // and tag all vectors as pass initially.
   const unsigned int bitStreamSize = numCycles;
   csc_rt::RT_BIT *bitStream = new csc_rt::RT_BIT[bitStreamSize];
   // memset operates on bytes, so multiply by sizeof RT_BIT.
   memset(bitStream, 0, bitStreamSize * sizeof(csc_rt::RT_BIT));


#if 0 & defined(DEBUG_MODE)
   sout << " Loading " << dec << vecDepth << " vectors to DRAM at addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);
#endif

   mc_init(pageData);

   setVectorAddress(pageData, start_addr);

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
         switch (getFirmwareLevel())  {
         case CSCMCDramDiag::keDpin96_Rev_C:
            writeDramWord(pageData,
               (i%wordsPerVector), test_pattern2_rev_c[ i%wordsPerVector ]);
            break;
         case CSCMCDramDiag::keDpin96_VMC:
            writeDramWord(pageData,
               (i%wordsPerVector), test_pattern2_vmc[ i%wordsPerVector ]);
            break;
         default:
            break;
         }
      }
      flushVLCtoDram(pageData);
   }
#if 0 & defined(DEBUG_MODE)
   sout << "Loading " << dec << extra
        << " extra vector(s) at end of pattern." << endl;
   m_DCInterface->LogMessage(1,sout);
#endif

   csc::UINT32 histRamPtr = 0;
   cycleCount = 0;
   expectFailCount = 0;
   for (i=0; i<numLoops; i++)  {
      unsigned int loopEnd = loopStart[i] + loopSize[i] - 1;
      insertLoop(pageData, loopStart[i], loopEnd, loopCount[i],
         1,  // loopLevel, no nested loops for now.
         cycleCount, expectFailCount, bitStream, bitStreamSize, histRamPtr);

      // Account for the cycles run between this loop and
      // the next one.
      if (i == (numLoops-1))  {
         cycleCount += vecDepth - loopEnd - 1;
      }
      else  {
         cycleCount += loopStart[i+1] - loopEnd - 1;
      }
      // Added to avoid crash on simulator
      CSCTesterMode  *tmode = CSCTesterMode::getInstance();
      if (tmode->getTesterMode() == csc::keSimulation || tmode->getTesterMode() == csc::keOffline)  {
         cycleCount = bitStreamSize;
      }
      assert(cycleCount <= bitStreamSize);
   }


   expectLFSR = pRT->w_rt_LFSR_calc((csc_rt::UINT) cycleCount, bitStream);

#if 0
   sout << "BitStream contents = " << endl;
   for (i=0; i<cycleCount; i++)  {
      sout << i << "   " << (char) (bitStream[i] + 0x30) << endl;
   }
   m_DCInterface->LogMessage(1,sout);
#endif

   /*sout << dec ;
   sout << "Planted " <<  expectFailCount << " failing cycles on loop start/end vectors.";
   sout << endl;
   sout << "Expect LFSR value =  " << hex << expectLFSR << dec << endl;
   m_DCInterface->LogMessage(1,sout);*/

   delete [] bitStream;
}


// This function loads a binary test pattern (i.e. vector data)
// into DRAM in the specified DPIN96 board and memory controller.
// It uses a very low-level approach.
// This func always uses DRAM macro 0 (SABC).
// vecDepth must be an integer multiple of 7 (DRAM vector width, in words).
void CSCMCDramDiag::load_test_pattern_loop_boundary(csc::UINT32 pageData,
      csc::UINT32 start_addr,
      csc::UINT32 vecDepth, csc::UINT32& expectFailCount,
      csc::UINT32& expectLFSR, csc::UINT32& cycleCount, bool load_dram )
{
   unsigned int i;
   const unsigned int wordsPerVector = NUM_WORDS_PER_VECT;

   // Define the loop attributes for this diagnostic.
   // Loop size includes the loop start & stop vectors.
   const unsigned int numLoops = 8;
   const unsigned int loopSize[numLoops] = {118, 119, 120, 121,
                                            122, 123, 124, 125};
   const unsigned int loopCount[numLoops] = {2, 255, 2, 2, 2, 2, 2, 2};
         unsigned int loopStart[numLoops] = {0, 125, 250, 400, 600, 800, 1000,
                                             vecDepth-loopSize[numLoops-1]};

   // bitStream is used to calculate the LFSR expect value.
   int numCycles = vecDepth;
   for (i=0; i<numLoops; i++)  {
      if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_Rev_C)  {
         // Subtract 1 from loop count, because the 1st pass
         // through the loop is already counted in 'vecDepth.'
         numCycles += (loopSize[i] * (loopCount[i] - 1));
      }
      if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_VMC)  {
         // Add 2 to loop count, because loop count 0 yields two complete
         // passes through the loop.
         numCycles += (loopSize[i] * (loopCount[i] + 2));
      }
   }

   // Allocate the bit stream for calculating LFSR signature,
   // and tag all vectors as pass initially.
   const unsigned int bitStreamSize = numCycles;
   csc_rt::RT_BIT *bitStream = new csc_rt::RT_BIT[bitStreamSize];
   // memset operates on bytes, so multiply by sizeof RT_BIT.
   memset(bitStream, 0, bitStreamSize * sizeof(csc_rt::RT_BIT));


#if 0 & defined(DEBUG_MODE)
   sout << " Loading " << dec << vecDepth << " vectors to DRAM at addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);
#endif

   mc_init(pageData);

   setVectorAddress(pageData, start_addr);

   // Load 1 extra vector at the end, to hopefully fix an
   // "X" data problem observed in the DSIM signal scan.
   const int extra=1;
   unsigned int lastVector = (vecDepth+extra);

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by vecDepth)
   // to the zero (background) pattern.
   // Skip the actual loading of DRAM (which can be slow) if the
   // caller did not request it.
   if (load_dram == true)  {
      for (i=0; i<lastVector*wordsPerVector; i++)  {
         switch (getFirmwareLevel())  {
         case CSCMCDramDiag::keDpin96_Rev_C:
            writeDramWord(pageData,
               (i%wordsPerVector), test_pattern2_rev_c[ i%wordsPerVector ]);
            break;
         case CSCMCDramDiag::keDpin96_VMC:
            writeDramWord(pageData,
               (i%wordsPerVector), test_pattern2_vmc[ i%wordsPerVector ]);
            break;
         default:
            break;
         }
      }
      flushVLCtoDram(pageData);
   }
#if 0 & defined(DEBUG_MODE)
   sout << "Loading " << dec << extra
        << " extra vector(s) at end of pattern." << endl;
   m_DCInterface->LogMessage(1,sout);
#endif

   csc::UINT32 histRamPtr = 0;
   cycleCount = 0;
   expectFailCount = 0;
   for (i=0; i<numLoops; i++)  {
      unsigned int loopEnd = loopStart[i] + loopSize[i] - 1;
      insertLoop(pageData, loopStart[i], loopEnd, loopCount[i],
         1,  // loopLevel, no nested loops for now.
         cycleCount, expectFailCount, bitStream, bitStreamSize, histRamPtr);

      // Account for the cycles run between this loop and
      // the next one.
      if (i == (numLoops-1))  {
         cycleCount += vecDepth - loopEnd - 1;
      }
      else  {
         cycleCount += loopStart[i+1] - loopEnd - 1;
      }
      // Added to avoid crash on simulator
      CSCTesterMode  *tmode = CSCTesterMode::getInstance();
      if (tmode->getTesterMode() == csc::keSimulation || tmode->getTesterMode() == csc::keOffline)  {
          cycleCount = bitStreamSize;
      }
      assert(cycleCount <= bitStreamSize);
   }

#if 1
   // Set capture start address on first vector.
   setDC_startVector(pageData, start_addr);
   // Set capture stop address on last vector.
   setDC_stopVector(pageData, lastVector-1);
#else
   // Set capture start address on first vector.
   setFC_startVector(pageData, start_addr);
   // Set capture stop address on last vector.
   setFC_stopVector(pageData, lastVector-1);
#endif


   expectLFSR = pRT->w_rt_LFSR_calc((csc_rt::UINT) cycleCount, bitStream);

#if 0
   sout << "BitStream contents = " << endl;
   for (i=0; i<cycleCount; i++)  {
      sout << i << "   " << (char) (bitStream[i] + 0x30) << endl;
   }
   m_DCInterface->LogMessage(1,sout);
#endif

   /*sout << dec ;
   sout << "Planted " <<  expectFailCount << " failing cycles on loop start/end vectors.";
   sout << endl;
   sout << "Expect LFSR value =  " << hex << expectLFSR << dec << endl;
   m_DCInterface->LogMessage(1,sout);*/

   delete [] bitStream;
}



// Plant the Data Capture start flag on the specified vector in DRAM.  This
// function will preserve the previous state of other bits in that vector.
// You can configure VMC for data capture (all tagged vectors) or fail capture
// (DUT fails only), but not both at the same time.
// Return true == success, false == fail.
bool CSCMCDramDiag::setDC_startVector(csc::UINT32 pageData, csc::UINT32 addr)
// Set capture start address on first vector.
{
   bool bResult = true;
   csc::UINT32 data;

   // Broadcast read from two Mem controllers is not allowed.  If both
   // MC are selected, then, do one at a time.
   if (pageData == dpin96::Page_MemCtrl_All) {
      bResult = bResult && setDC_startVector(dpin96::Page_MemCtrl_0, addr) ;
      bResult = bResult && setDC_startVector(dpin96::Page_MemCtrl_1, addr) ;
   }
   else {

      if (setVectorAddress(pageData, addr) == false)  {
         bResult = false;
      }
      readDramWord(dpin96::Page_MemCtrl_0,  2, data );

      if (setVectorAddress(pageData, addr) == false)  {
         bResult = false;
      }
      writeDramWord(pageData, 2, DC_START | data );
      flushVLCtoDram(pageData);
   }

   return(bResult);
}

// Plant the Data Capture stop flag on the specified vector in DRAM.  This
// function will preserve the previous state of other bits in that vector.
// Return true == success, false == fail.
bool CSCMCDramDiag::setDC_stopVector(csc::UINT32 pageData, csc::UINT32 addr)
// Set capture stop address on last vector.
{
   bool bResult = true;
   csc::UINT32 data;

   // Broadcast read from two Mem controllers is not allowed.  If both
   // MC are selected, then, do one at a time.
   if (pageData == dpin96::Page_MemCtrl_All) {
      bResult = bResult && setDC_stopVector(dpin96::Page_MemCtrl_0, addr) ;
      bResult = bResult && setDC_stopVector(dpin96::Page_MemCtrl_1, addr) ;
   }
   else {

      if (setVectorAddress(pageData, addr) == false)  {
         bResult = false;
      }
      readDramWord(dpin96::Page_MemCtrl_0,  2, data );

      if (setVectorAddress(pageData, addr) == false)  {
         bResult = false;
      }
      writeDramWord(pageData, 2, DC_STOP | data );
      flushVLCtoDram(pageData);
   }

   return(bResult);
}


// Plant the Fail Capture start flag on the specified vector in DRAM.  This
// function will preserve the previous state of other bits in that vector.
// You can configure VMC for data capture (all tagged vectors) or fail capture
// (DUT fails only), but not both at the same time.
// Return true == success, false == fail.
bool CSCMCDramDiag::setFC_startVector(csc::UINT32 pageData, csc::UINT32 addr)
// Set capture start address on first vector.
{
   bool bResult = true;
   csc::UINT32 data;

   // Broadcast read from two Mem controllers is not allowed.  If both
   // MC are selected, then, do one at a time.
   if (pageData == dpin96::Page_MemCtrl_All) {
      bResult = bResult && setFC_startVector(dpin96::Page_MemCtrl_0, addr) ;
      bResult = bResult && setFC_startVector(dpin96::Page_MemCtrl_1, addr) ;
   }
   else {

      if (setVectorAddress(pageData, addr) == false)  {
         bResult = false;
      }
      readDramWord(dpin96::Page_MemCtrl_0,  2, data );

      if (setVectorAddress(pageData, addr) == false)  {
         bResult = false;
      }
      writeDramWord(pageData, 2, FC_START | data );
      flushVLCtoDram(pageData);
   }

   return(bResult);
}

// Plant the Fail Capture stop flag on the specified vector in DRAM.  This
// function will preserve the previous state of other bits in that vector.
// Return true == success, false == fail.
bool CSCMCDramDiag::setFC_stopVector(csc::UINT32 pageData, csc::UINT32 addr)
// Set capture stop address on last vector.
{
   bool bResult = true;
   csc::UINT32 data;

   // Broadcast read from two Mem controllers is not allowed.  If both
   // MC are selected, then, do one at a time.
   if (pageData == dpin96::Page_MemCtrl_All) {
      bResult = bResult && setFC_stopVector(dpin96::Page_MemCtrl_0, addr) ;
      bResult = bResult && setFC_stopVector(dpin96::Page_MemCtrl_1, addr) ;
   }
   else {

      if (setVectorAddress(pageData, addr) == false)  {
         bResult = false;
      }
      readDramWord(dpin96::Page_MemCtrl_0,  2, data );

      if (setVectorAddress(pageData, addr) == false)  {
         bResult = false;
      }
      writeDramWord(pageData, 2, FC_STOP | data );
      flushVLCtoDram(pageData);
   }

   return(bResult);
}


void CSCMCDramDiag::load_test_pattern_fail_cap_mem(
      csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int& expectFailCount,
      csc::UINT32& expectLFSR, bool load_dram )
{
   unsigned int i;
   csc::UINT32 wordsPerVector = NUM_WORDS_PER_VECT;
   // bitStream is used to calculate the LFSR expect value.
   unsigned int numbits = count + 32768;
   csc_rt::RT_BIT *bitStream = new csc_rt::RT_BIT[numbits];
   int failCycle = 0;

   for (i=0; i<numbits; i++)  {
      bitStream[i] = 0;
   }

   /*sout << " Loading " << dec << count << " vectors to DRAM at addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   mc_init(pageData);

   // The following steps come from the MC FPGA overview slides.

   // Set up vector width
   setVectorAddress(pageData, start_addr);

   // Load 1 extra vector at the end, to hopefully fix an
   // "X" data problem observed in the DSIM signal scan.
   const int extra=1;

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by count)
   // to the zero (background) pattern.
   // Skip the actual loading of DRAM (which can be slow) if the
   // caller did not request it.
   if (load_dram == true)  {
      for (i=0; i<(count+extra)*wordsPerVector; i++)  {
         if ((i%wordsPerVector)<wordsPerVector)  {

            unsigned int data = test_pattern2a[ i%(wordsPerVector) ];
#if 0
            if (i==2)  {
               // set FC_start, bit D69
               data = data | 0x0020;
            }
            else if (i == (((count+extra)*wordsPerVector) - 5)) {
               // set FC_stop, bit D70
               data = data | 0x0040;
            }
#endif

            pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_WR_DAT, data);
         }

      }
   }
   /*sout << "Loading " << dec << extra
        << " extra vector(s) at end of pattern." << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // Tag all vectors as pass initially.
   for (i=0; i<count; i++)  {
      bitStream[i] = 0;
   }

   // Now, store the "failing" vector at selected locations,
   // namely, at every (2**n) + 1 vector.
   //sout << showbase << hex ;
   for (i=1; i<24; i++)  {
      unsigned int foffset = ((1<<i) + 1);    // offset of fail vector from pat start
      unsigned int faddr   = foffset + start_addr;   // absolute addr of fail vector
      if (foffset > count)  {
         break;
      }

      // Store predicted fail cycle counter for use in LFSR calculation and
      // history RAM dump.
      bitStream[foffset] = 1;
      m_histCycCnt[failCycle] = foffset;
      // Store predicted fail cycle counter for external (deep) capture RAM.
      // Since MCFPGA resets the cyc cntr whenever the STIL tag changes, we
      // use the same STIL tag throughout in this diag.  As Duane says, think
      // of this counter as a "STIL offset".
      m_capMemSTILtag[failCycle] = test_pattern_capture_fail[0] >> 16;
      // Increment the fail cycle counter after all predictions are done.
      failCycle++;

      check_dram_busy(pageData, 10);

#if 0 & defined(DEBUG_MODE)
      sout << "Loading fail vector at address " << faddr << endl;
      m_DCInterface->LogMessage(1,sout);
      m_DCInterface->CheckState();
#endif

      // Set DRAM start address & flush to DRAM
      setVectorAddress(pageData, faddr);

      for (unsigned int j=0; j<(wordsPerVector); j++)  {
         pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_WR_DAT,
            test_pattern_capture_fail[j]);
      }
   }
   // And, another fail at 'num_vectors - 3' (at Gerald's request).
   // But, only do this if there are > 20 vectors.
   if (count > 20)  {
      check_dram_busy(pageData, 10);
      unsigned int faddr = (start_addr + count) - 3;
      /*sout << "Loading fail vector at address " << faddr << endl;
      m_DCInterface->LogMessage(1,sout);*/
      m_DCInterface->CheckState();
      bitStream[faddr - start_addr] = 1;
      m_histCycCnt[failCycle] = faddr - start_addr;
      m_capMemSTILtag[failCycle] = test_pattern_capture_fail[0] >> 16;
      failCycle++;

      setVectorAddress(pageData, faddr);

      for (unsigned int j=0; j<(wordsPerVector); j++)  {
         pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_WR_DAT,
            test_pattern_capture_fail[j]);
      }
      i++;
   }

   // Swap the last two cycle count expect data, since the fails were
   // planted "out of order."
   if (m_histCycCnt[failCycle-2] > m_histCycCnt[failCycle-1])  {
      int temp1 = m_histCycCnt[failCycle-1];
      m_histCycCnt[failCycle-1] = m_histCycCnt[failCycle-2];
      m_histCycCnt[failCycle-2] = temp1;

      temp1 = m_capMemSTILtag[failCycle-1];
      m_capMemSTILtag[failCycle-1] = m_capMemSTILtag[failCycle-2];
      m_capMemSTILtag[failCycle-2] = temp1;
   }

   expectLFSR = pRT->w_rt_LFSR_calc((csc_rt::UINT) count, bitStream);

   //sout << dec ;
   expectFailCount = i-1;
   /*sout << "Planted " <<  expectFailCount << " failing vectors at addr (2**n)+1 .";
   sout << endl;
   sout << "Expect LFSR value =  " << hex << expectLFSR << dec << endl;
   m_DCInterface->LogMessage(1,sout);*/
   m_DCInterface->CheckState();

   delete [] bitStream;
}




// Repeat test pattern
//##ModelId=4194F3F9014B
void CSCMCDramDiag::load_test_pattern3(csc::UINT32 pageData,
      csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int& expectCycCount,
      unsigned int& expectFailCount, csc::UINT32& expectLFSR )
{
   unsigned int i;
   int numRepeatVectors = 0;
   int approxNumRepeatVectors = 0;
   unsigned int approxCycCount = 0;
   int histRamPtr = 0;
   const unsigned int wordsPerVector = NUM_WORDS_PER_VECT;
   expectFailCount = 0;

   /*sout << " Loading " << count << " vectors to DRAM at start addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // The approx number is used for allocating the array.  We overestimate to
   // make sure there's enough array elements.
   approxNumRepeatVectors = ((int) (log((double) count) / log(2.0))) + 10;
   approxCycCount = (count + (approxNumRepeatVectors*30));

   // bitStream is used to calculate the LFSR expect value.
   csc_rt::RT_BIT *bitStream = new
      csc_rt::RT_BIT[approxCycCount];
   // Tag all vectors as pass initially.
   for (i=0; i<approxCycCount; i++)  {
      bitStream[i] = 0;
   }

   mc_init(pageData);

   setVectorAddress(pageData, start_addr);

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by count)
   // to the background pattern.
   for (i=0; i<count*wordsPerVector; i++)  {
      if ((i%wordsPerVector)<wordsPerVector)  {
         switch (getFirmwareLevel())  {
         case CSCMCDramDiag::keDpin96_Rev_C:
            writeDramWord(pageData,
               (i%NUM_WORDS_PER_VECT), test_pattern2_rev_c[ i%wordsPerVector ]);
            break;
         case CSCMCDramDiag::keDpin96_VMC:
            writeDramWord(pageData,
               (i%NUM_WORDS_PER_VECT), test_pattern2_vmc[ i%wordsPerVector ]);
            break;
         default:
            break;
         }
      }
   }
   flushVLCtoDram(pageData);

   // Now, store the "repeat" vector at selected locations,
   // namely, at every (2**n) + 1 vector.
   // "i" is the vector address index.
   // "c" is the cycle count index.
   int c;
   //sout << showbase << hex ;
   for (i=0, c=2; i<26; i++)  {
      unsigned int roffset = ((1<<i) + 1);    // offset of repeat vector from pat start
      if (roffset > count)  {
         break;
      }
      else if (roffset == count)  {
         roffset -= 1;
      }
      int raddr   = roffset + start_addr;   // absolute addr of repeat vector

      check_dram_busy(pageData, 10);

      /*sout << "Loading repeat vector at address " << raddr << endl;
      m_DCInterface->LogMessage(1,sout);*/
      // Set DRAM start address & flush to DRAM
      setVectorAddress(pageData, raddr);
      for (unsigned int j=0; j<wordsPerVector; j++)  {
         csc::UINT32  data(0);
         switch (getFirmwareLevel())  {
            case CSCMCDramDiag::keDpin96_Rev_C:
               data = repeat3_rev_c[j];
               break;
            case CSCMCDramDiag::keDpin96_VMC:
               data = repeat3_vmc[j];
               break;
            default:
               break;
         }
         if ((roffset == count-1) && (j==0))  {
            // Fset = 1 (drive hi, force fail)
            data = 0x00000001;
         }
         if ((roffset == count-1) && (j==1))  {
            // Repeat cnt = 1
            data = 0x00000001;
         }
         writeDramWord(pageData, (j%NUM_WORDS_PER_VECT), data);
      }
      flushVLCtoDram(pageData);

      numRepeatVectors++;

      for (unsigned int ii=0; ii<3; ii++)  {
#if 0 & defined(DEBUG)
         sout << "Loading repeat vector at cycle " << c << endl;
         m_DCInterface->LogMessage(1,sout);
#endif   // (DEBUG)
         if (histRamPtr < 63) {
            m_histCycCnt[histRamPtr] = c;
            incrementPtr(histRamPtr, 0, 63);
         }
         bitStream[c++] = 1;
         expectFailCount++;
      }

      if ((roffset == count-1))  {
         /*sout << "Loading repeat-0 vector at final cycle " << c << endl;
         m_DCInterface->LogMessage(1,sout);*/
         // back up and erase the fail signature for cycles 2 and 3.
         bitStream[--c] = 0;
         bitStream[--c] = 0;
         expectFailCount--;
         expectFailCount--;
         if (histRamPtr < 63) {
            decrementPtr(histRamPtr, 0, 63);
            m_histCycCnt[histRamPtr] = 0;
            decrementPtr(histRamPtr, 0, 63);
            m_histCycCnt[histRamPtr] = 0;
         }
      }

      // Now, account for all the remaining cycles in this iteration
      // of the for loop.
      int addressDiff = (1<<(i+1)) - roffset;
      c += addressDiff ;
   }

   //sout << dec ;
#if 0
   expectFailCount = (numRepeatVectors * 3);
   expectFailCount -= 2;  // Account for Repeat-1 as the last repeat vector.
#endif
   // Add 1 for the "stop" vector in URAM.
   expectCycCount = count + (numRepeatVectors * 2) - 2;
   /*sout << "Planted " <<  numRepeatVectors << " repeat-3 vectors at addr (2**n)+1 .";
   sout << endl;
   sout << "Expected Cycle Count = " << expectCycCount << endl;
   sout << "Expected Fail  Count = " << expectFailCount << endl;*/

   expectLFSR = pRT->w_rt_LFSR_calc((csc_rt::UINT) expectCycCount, bitStream);
   //sout << "Expect LFSR value =  " << hex << expectLFSR << dec << endl;
   //m_DCInterface->LogMessage(1,sout);

   delete [] bitStream;
}

void CSCMCDramDiag::insertLoop(csc::UINT32 mcPage,
      csc::UINT32 loopStart, csc::UINT32 loopEnd, csc::UINT32 loopCount,
      csc::UINT32 loopLevel, csc::UINT32& cycleCount,
      csc::UINT32& expectFailCount, csc_rt::RT_BIT *bitStream,
      size_t bitStreamSize,
      csc::UINT32& histRamPtr)
{

   // "i" is the vector address index.
   /*sout << showbase << hex ;
   m_DCInterface->LogMessage(1,sout);*/
   check_dram_busy(mcPage, 10);

#if 0 & defined(DEBUG_MODE)
   sout << "Loading Loop Start vector (w/fail) at DRAM address " << hex << loopStart << endl;
   m_DCInterface->LogMessage(1,sout);
#endif
   // Set DRAM start address & flush to DRAM
   setVectorAddress(mcPage, loopStart);
   for (int j=0; j<NUM_WORDS_PER_VECT; j++)  {
      csc::UINT32  data(0);
      switch (getFirmwareLevel())  {
      case CSCMCDramDiag::keDpin96_Rev_C:
         data = test_pattern_loopStart_rev_c[j];
         break;
      case CSCMCDramDiag::keDpin96_VMC:
         data = test_pattern_loopStart_vmc[j];
         break;
      default:
         break;
      }
      if (j==1)  {
         // "OR" the loop count into bit locations D32-63.
         switch (getFirmwareLevel())  {
            case CSCMCDramDiag::keDpin96_Rev_C:
            case CSCMCDramDiag::keDpin96_VMC:
               data = loopCount;
               break;
            default:
               break;
         }

      }
      writeDramWord(mcPage, (j%NUM_WORDS_PER_VECT), data);
   }
   flushVLCtoDram(mcPage);

#if 0 & defined(DEBUG_MODE)
   sout << "Loading Loop End vector (w/fail) at DRAM address " << hex << loopEnd << endl;
   m_DCInterface->LogMessage(1,sout);
#endif
   loopCount &= 0xFFFFFFFF;
   // Set DRAM start address & flush to DRAM
   setVectorAddress(mcPage, loopEnd);
   for (int j=0; j<NUM_WORDS_PER_VECT; j++)  {
      csc::UINT32  data(0);
      switch (getFirmwareLevel())  {
      case CSCMCDramDiag::keDpin96_Rev_C:
         data = test_pattern_loopEnd_rev_c[j];
         break;
      case CSCMCDramDiag::keDpin96_VMC:
         data = test_pattern_loopEnd_vmc[j];
         break;
      default:
         break;
      }
      writeDramWord(mcPage, (j%NUM_WORDS_PER_VECT), data);
   }
   flushVLCtoDram(mcPage);
   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_VMC)  {
      // The loop end vector must be swapped with the preceding vector in
      // DRAM, in order to satisfy instruction pre-fetch requirements.
      // Since reading DRAM is required to do a swap, we can't use broadcast
      // (i.e. can't swap both MCFPGA slices at once).
      switch (mcPage) {
      case dpin96::Page_MemCtrl_0:
         swapDramOpcodes(mcPage, loopEnd-1, loopEnd);
         break;
      case dpin96::Page_MemCtrl_1:
         swapDramOpcodes(mcPage, loopEnd-1, loopEnd);
         break;
      case dpin96::Page_MemCtrl_All:
         swapDramOpcodes(dpin96::Page_MemCtrl_0, loopEnd-1, loopEnd);
         swapDramOpcodes(dpin96::Page_MemCtrl_1, loopEnd-1, loopEnd);
         break;
      default:
         break;
      }
   }


   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_Rev_C)  {
      // A repeat count of 0 behaves the same as 1:  one pass thru the loop.
      if (loopCount == 0)  {
         loopCount = 1;
      }
   }
   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_VMC)  {
      // Loop count of 'n' yields n+2 passes through the loop at run time.
      loopCount += 2;
   }

   // Simulate the loop, so we know where the fails will be.
   // All cycles leading up to the loop start are pass vectors.
   csc::UINT32 cyc=0;
   csc::UINT32 loop1=0;
   csc::UINT32 loopSize = loopEnd - loopStart + 1;
   cyc = cycleCount;
   for (loop1=0; loop1<loopCount; loop1++)  {
      // Expect a fail on the loop start vector, for each loop iteration.
      if (histRamPtr < 64)  {
         m_histCycCnt[histRamPtr] = cyc;
         // incrementPtr((int &) histRamPtr, 0, 63);
         histRamPtr++;
      }
      if (cyc >= bitStreamSize) {
        std::stringstream buff;
        buff << "bitStream array overflow, file " << __FILE__ << ", line = " << __LINE__;
        COSMOS_THROW(LTXC::Cosmos::RuntimeError, "", buff.str());
      }
      else
      bitStream[cyc] = 1;
      expectFailCount++;
      cyc++;

      // The vectors inside the loop are pass vectors.  Don't count
      // the loop start and end vectors.

      for (unsigned int j=0; j<loopSize-2; j++)  {
         cyc++;
      }

      // Expect a fail on the loop end vector, for each loop iteration.
      if (histRamPtr < 64)  {
         m_histCycCnt[histRamPtr] = cyc;
         // incrementPtr((int &) histRamPtr, 0, 63);
         histRamPtr++;
      }
      if (cyc >= bitStreamSize) {
        std::stringstream buff;
        buff << "bitStream array overflow, file " << __FILE__ << ", line = " << __LINE__;
        COSMOS_THROW(LTXC::Cosmos::RuntimeError, "", buff.str());
      }
      else
      bitStream[cyc] = 1;
      expectFailCount++;
      cyc++;
   }

   cycleCount = cyc;


}



void CSCMCDramDiag::insertLoop2(csc::UINT32 mcPage,
      csc::UINT32 loopStart, csc::UINT32 loopEnd, csc::UINT32 loopCount)
{
   // "i" is the vector address index.
   /*sout << showbase << hex ;
   m_DCInterface->LogMessage(1,sout);*/
   check_dram_busy(mcPage, 10);

#if 0 & defined(DEBUG_MODE)
   sout << "Loading Loop Start vector (w/fail) at DRAM address " << hex << loopStart << endl;
   m_DCInterface->LogMessage(1,sout);
#endif
   // Set DRAM start address & flush to DRAM
   setVectorAddress(mcPage, loopStart);
   for (int j=0; j<NUM_WORDS_PER_VECT; j++)  {
      csc::UINT32  data(0);
      switch (getFirmwareLevel())  {
      case CSCMCDramDiag::keDpin96_Rev_C:
         data = test_pattern_loopStart_rev_c[j];
         break;
      case CSCMCDramDiag::keDpin96_VMC:
         data = test_pattern_loopStart_vmc[j];
         break;
      default:
         break;
      }
      if (j==1)  {
         // "OR" the loop count into bit locations D32-63.
         if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_Rev_C ||
			 getFirmwareLevel() == CSCMCDramDiag::keDpin96_VMC )
		 {
  			if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_Rev_C)  {
				// A repeat count of 0 behaves the same as 1:  one pass thru the loop.
				if (loopCount == 0)  {
					loopCount = 1;
				}
			}
			if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_VMC)  {
				// Loop count of 'n' yields n+2 passes through the loop at run time.
				loopCount -= 2;
			}
            data = loopCount;
         }
      }
      writeDramWord(mcPage, (j%NUM_WORDS_PER_VECT), data);
   }
   flushVLCtoDram(mcPage);

#if 0 & defined(DEBUG_MODE)
   sout << "Loading Loop End vector (w/fail) at DRAM address " << hex << loopEnd << endl;
   m_DCInterface->LogMessage(1,sout);
#endif
   // Set DRAM start address & flush to DRAM
   setVectorAddress(mcPage, loopEnd);
   for (int j=0; j<NUM_WORDS_PER_VECT; j++)  {
      csc::UINT32  data(0);
      switch (getFirmwareLevel())  {
      case CSCMCDramDiag::keDpin96_Rev_C:
         data = test_pattern_loopEnd_rev_c[j];
         break;
      case CSCMCDramDiag::keDpin96_VMC:
         data = test_pattern_loopEnd_vmc[j];
         break;
      default:
         break;
      }
      writeDramWord(mcPage, (j%NUM_WORDS_PER_VECT), data);
   }
   flushVLCtoDram(mcPage);
   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_VMC)  {
      // The loop end vector must be swapped with the preceding vector in
      // DRAM, in order to satisfy instruction pre-fetch requirements.
      // Since reading DRAM is required to do a swap, we can't use broadcast
      // (i.e. can't swap both MCFPGA slices at once).
      switch (mcPage) {
      case dpin96::Page_MemCtrl_0:
         swapDramOpcodes(mcPage, loopEnd-1, loopEnd);
         break;
      case dpin96::Page_MemCtrl_1:
         swapDramOpcodes(mcPage, loopEnd-1, loopEnd);
         break;
      case dpin96::Page_MemCtrl_All:
         swapDramOpcodes(dpin96::Page_MemCtrl_0, loopEnd-1, loopEnd);
         swapDramOpcodes(dpin96::Page_MemCtrl_1, loopEnd-1, loopEnd);
         break;
      default:
         break;
      }
   }
}

// DRAM utility function to set the starting address.
bool
CSCMCDramDiag::setVectorAddress(unsigned int pageData,
   unsigned int startAddr)
{
   bool result = true;   // true == success, false == failure
   bool VLCstat;         // opposite sense:  false == success, true == failure

#if defined(DPIN96_REV_B)
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_VEC_WDTH, MC_VEC_WIDTH_3BIT);
   // Specify DRAM macro
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_MCRO, MC_DRAM_MACRO_SABC);
   // Specify data compression mode
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_VEC_XOR_MOD, MC_VEC_XOR_OFF);
   // Set DRAM start address
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_MIN, start_addr);
   // flush address to DRAM
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_MIN_LD, 1);
#endif

   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x4);
      PhxUtils::DmdBus_waitSecDly(m_slot, 1.0e-06);
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_MCRO, MC_DRAM_MACRO_SOURCE_DATA);
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_MAIN, startAddr);
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_LD, 1);
      break;
   case CSCMCDramDiag::keDpin96_VMC:
      // set auto-fetch & flush
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x0083);
      // set vector start addr
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, startAddr);
      VLCstat = check_VLD_busy(pageData);
      if (VLCstat == true)  {
         result = false;
      }
      break;
   default:
      break;
   }

   return(result);

}

// Utility function to set the DRAM capture memory starting address.
bool CSCMCDramDiag::setCaptureAddress(unsigned int pageData,
   unsigned int startAddr)
{
   bool bResult = true;    // true == pass, false == fail

   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x4);
      PhxUtils::DmdBus_waitSecDly(m_slot, 1.0e-06);
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_MCRO, MC_DRAM_MACRO_CAPTURE_DATA);
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_MAIN, startAddr);
      // flush address to DRAM
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_LD, 1);
      break;
   case CSCMCDramDiag::keDpin96_VMC:
      // set auto-fetch & flush
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CLC_CSR, 0x0083);
      // set vector start addr
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CLC_PTR, startAddr);

      if (check_CLC_busy(pageData) == true) {
         bResult = false;
      }
      break;
   default:
      break;
   }

   return(bResult);
}

// A utility function that swaps opcodes for two vectors in DRAM.  We only
// want to swap opcode and parameter fields, not the whole vector!   This is
// necessary for VMC instruction pre-fetch requirements. The vectors to be
// swapped to not need to be located in the same cache page.
void CSCMCDramDiag::swapDramOpcodes(unsigned int page,
   unsigned int addr1, unsigned int addr2)
{
   int   i;
   csc::UINT32   temp1[NUM_WORDS_PER_VECT], temp2[NUM_WORDS_PER_VECT];
   csc::UINT32   opcode1, opcode2;
   csc::UINT32   operand1, operand2;

   // Read both vectors into CPU memory.
   setVectorAddress(page, addr1);
   for (i=1; i<3; i++)  {
      readDramWord(page, i, temp1[i]);
   }
   setVectorAddress(page, addr2);
   for (i=1; i<3; i++)  {
      readDramWord(page, i, temp2[i]);
   }

   // Swap the opcodes from vector 1 and 2, and 'OR' in the other bit-fields
   // from the current vector.
   opcode1 =  (temp2[2] & 0x1F) | temp1[2];
   opcode2 =  (temp1[2] & 0x1F) | temp2[2];

   // Swap parameter fields, which reside in a whole 32-bit word.
   operand1 = temp1[1];
   operand2 = temp2[1];

   // Write data out to addr2 first, since this does not require re-loading
   // the cache.
   setVectorAddress(page, addr2);
#if 0
   for (i=2; i<3; i++)  {
      writeDramWord(page, i, temp1[i]);
   }
#endif
   writeDramWord(page, 1, operand1);
   writeDramWord(page, 2, opcode1);
   flushVLCtoDram(page);

   // Now write out vector 2 to addr1, and the swap will be complete.
   setVectorAddress(page, addr1);
#if 0
   for (i=2; i<3; i++)  {
      writeDramWord(page, i, temp2[i]);
   }
#endif
   writeDramWord(page, 1, operand2);
   writeDramWord(page, 2, opcode2);
   flushVLCtoDram(page);
}

// A utility function that writes just one word (out of a 7 word vector) to
// DRAM.  The input arg wordOffset indicates which of the 7 words is to be
// written.
void CSCMCDramDiag::writeDramWord(unsigned int pageData,
   unsigned int wordOffset, unsigned int data)
{
   assert(wordOffset < static_cast<unsigned int>(NUM_WORDS_PER_VECT));

   unsigned int vlcAddr ;
   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_VMC:
      vlcAddr =
         VLC_CACHE_ADDR + (((wordOffset%NUM_WORDS_PER_VECT)) * VMC_CACHE_INCREMENT);
      pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, data);
      increment_VLC_addr(pageData, wordOffset);
      break;
   case CSCMCDramDiag::keDpin96_Rev_C:
   default:  // also rev B
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_WR_DAT, data);
      break;
   }
}

// A utility function that writes just one word (out of a 3 word block) to
// capture RAM.  The input arg wordOffset indicates which of the 3 words is to
// be written.
void CSCMCDramDiag::writeCaptureWord(unsigned int pageData,
   unsigned int wordOffset, unsigned int data)
{
   assert(wordOffset < static_cast<unsigned int>(NUM_WORDS_PER_CAPTURE));

   // Write data to DRAM.
   unsigned int vlcAddr ;
   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
      // After 3 writes, MC_FPGA automatically dumps data to DRAM, and DRAM
      // addr ptr automatically increments by 1.
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_WR_DAT, data);
      break;
   case CSCMCDramDiag::keDpin96_VMC:
      // In VMC, each cache location has its own address, so you can't just
      // write to the same addr 7 times.
      vlcAddr = CLC_CACHE_ADDR +
         (((wordOffset%NUM_WORDS_PER_CAPTURE)) * VMC_CACHE_INCREMENT);
      pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, data);
      increment_CLC_addr(pageData, wordOffset);
      break;
   default:
      break;
   }
}

// A utility function that reads just one word (out of a 7 word vector) from
// DRAM.  The input arg wordOffset indicates which of the 7 words is to be
// read.
void CSCMCDramDiag::readDramWord(unsigned int pageData,
   unsigned int wordOffset, csc::UINT32& data)
{
   assert(wordOffset < static_cast<unsigned int>(NUM_WORDS_PER_VECT));

   unsigned int vlcAddr ;
   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
      pDPIN96->readPageDPIN96Reg(pageData, A_MC_DM_RD_DAT, data);
      break;
   case CSCMCDramDiag::keDpin96_VMC:
      // In VMC, each cache location has its own address, so you can't just
      // read from the same addr 7 times.
      vlcAddr = VLC_CACHE_ADDR +
         (((wordOffset%NUM_WORDS_PER_VECT)) * VMC_CACHE_INCREMENT);
      pDPIN96->readPageDPIN96Reg(pageData, vlcAddr, data);
      increment_VLC_addr(pageData, wordOffset);
      break;
   default:
      break;
   }
}

// A utility function that reads just one word (out of a 3 word block) from
// DRAM.  The input arg wordOffset indicates which of the 3 words is to be
// read.
void CSCMCDramDiag::readCaptureWord(unsigned int pageData,
   unsigned int wordOffset, csc::UINT32& data)
{
   assert(wordOffset < static_cast<unsigned int>(NUM_WORDS_PER_VECT));

   unsigned int clcAddr ;
   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
      pDPIN96->readPageDPIN96Reg(pageData, A_MC_DM_RD_DAT, data);
      break;
   case CSCMCDramDiag::keDpin96_VMC:
      clcAddr = CLC_CACHE_ADDR +
         (((wordOffset%NUM_WORDS_PER_CAPTURE)) * VMC_CACHE_INCREMENT);
      pDPIN96->readPageDPIN96Reg(pageData, clcAddr, data);
      increment_CLC_addr(pageData, wordOffset);
      break;
   default:
      break;
   }
}

// Flush the vector load cache out to DRAM.  This is only necessary after the
// last write in a contiguous block of vectors, but it doesn't hurt to do it
// more frequently.
void CSCMCDramDiag::flushVLCtoDram(unsigned int pageData)
{
   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
      // no action needed for REV C.
      break;
   case CSCMCDramDiag::keDpin96_VMC:
      // Flush once after last write.
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x200);
      check_VLD_busy(pageData);
      break;
   default:
      break;
   }
}

// Flush the capture load cache out to DRAM.  This is only necessary after the
// last write in a contiguous block of vectors, but it doesn't hurt to do it
// more frequently.
void CSCMCDramDiag::flushCLCtoDram(unsigned int pageData)
{
   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
      // no action needed for REV C.
      break;
   case CSCMCDramDiag::keDpin96_VMC:
      // Flush once after last write.
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CLC_CSR, 0x200);
      break;
   default:
      break;
   }
}
   // Flush once after last write.

//##ModelId=4194F3F90169
void CSCMCDramDiag::insertRepeatVector(int pageData, int repeatCount, int startAddr,
      int num_vectors, int& cycleCount, unsigned int& expectFailCount,
      csc_rt::RT_BIT *bitStream, int& histRamPtr, bool failVector)
{
   const int wordsPerVector = NUM_WORDS_PER_VECT;

   // "i" is the vector address index.
   //sout << showbase << hex ;
   // for (int i=startAddr; i<startAddr+1; i++)  {
      int raddr   = startAddr;   // absolute addr of repeat vector
      check_dram_busy(pageData, 10);

#if 0
      sout << "Loading repeat-" << dec << repeatCount << " vector at addr "
           << raddr << endl;
      m_DCInterface->LogMessage(1,sout);
#endif
      // Set DRAM start address & flush to DRAM
      setVectorAddress(pageData, raddr);

      for (int j=0; j<wordsPerVector; j++)  {
         csc::UINT32  data(0);
         switch (getFirmwareLevel())  {
         case CSCMCDramDiag::keDpin96_Rev_C:
            data = repeatVector_rev_c[j];
            break;
         case CSCMCDramDiag::keDpin96_VMC:
            data = repeatVector_vmc[j];
            break;
         default:
            break;
         }
         if (j==1)  {
            // Insert the repeat count into bit locations 32-63.
            data = repeatCount;
         }

         // Make selected vectors "pass" vectors.
         if ((j==0) && (failVector == false))  {
            data = data & 0xFFFFFF00;
         }
         writeDramWord(pageData, (j%NUM_WORDS_PER_VECT), data);
      }
      flushVLCtoDram(pageData);

#if 0
      sout << "Loading repeat-" << dec << repeatCount << " vector at cycle "
           << cycleCount << endl;
      m_DCInterface->LogMessage(1,sout);
#endif

      switch (getFirmwareLevel())  {
      case CSCMCDramDiag::keDpin96_Rev_C:
         // A repeat count of 0 behaves the same as 1:  the vector
         // executes 1 cycle.
         if (repeatCount == 0)  {
            repeatCount = 1;
         }
         break;
      case CSCMCDramDiag::keDpin96_VMC:
         // Actual # of cycles = rpt count + 2.
         repeatCount += 2;
         break;
      default:
         break;
      }

      for (int k=0; k<repeatCount; k++)  {
         if (failVector == true)  {
            if (histRamPtr < 64)  {
               m_histCycCnt[histRamPtr] = cycleCount+k;
               //incrementPtr(histRamPtr, 0, 63);
               histRamPtr++;
            }
            bitStream[cycleCount+k] = 1;
            expectFailCount++;
         }

      }
      cycleCount += repeatCount;
   // }
}

//##ModelId=4194F3F901CE
void CSCMCDramDiag::load_test_pattern4(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 num_vectors, unsigned int& expectCycCount,
      unsigned int& expectFailCount, csc::UINT32& expectLFSR )
{
   unsigned int i;
   int numRepeatVectors = 0;
   int approxNumRepeatVectors = 0;
   unsigned int approxCycCount = 0;
   int histRamPtr = 0;
   const unsigned int wordsPerVector = NUM_WORDS_PER_VECT;

   expectFailCount = 0;
   // Initial or "base" cycle count.  We'll add repeat counts later.
   expectCycCount = num_vectors;

   /*sout << " Loading " << num_vectors << " vectors to DRAM at start addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // The approx number is used for allocating the array.  We overestimate to
   // make sure there's enough array elements.
   approxNumRepeatVectors = ((int) (log((double) num_vectors) / log(2.0))) + 50;
   approxCycCount = (num_vectors + (approxNumRepeatVectors*128) + 8192);

   // bitStream is used to calculate the LFSR expect value.
   csc_rt::RT_BIT *bitStream = new
      csc_rt::RT_BIT[approxCycCount];
   // Tag all vectors as pass initially.
   for (i=0; i<approxCycCount; i++)  {
      bitStream[i] = 0;
   }

   mc_init(pageData);

   // The following steps come from the MC FPGA overview slides.

#if defined(DPIN96_REV_B)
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
#endif

   setVectorAddress(pageData, start_addr);

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by num_vectors)
   // to the background pattern.
   for (i=0; i<num_vectors*wordsPerVector; i++)  {
      switch (getFirmwareLevel())  {
      case CSCMCDramDiag::keDpin96_Rev_C:
         break;
      case CSCMCDramDiag::keDpin96_VMC:
         pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_WR_DAT,
            test_pattern2_vmc[ i%wordsPerVector ]);
         break;
      default:
         break;
      }

   }


   int c = 0;    // cycle of first repeat vector.
   int offset = 0;
   int rpt = 2;
   insertRepeatVector(pageData, rpt, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += rpt-1;

   // Now, account for all the intervening cycles between repeat vectors.
   c += 5 ;

   offset = 6;
   insertRepeatVector(pageData, 5, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 5-1;

   // Now, account for all the intervening cycles between repeat vectors.
   c += 1 ;

   // Vector Mem address 7,8,9 are for 3 back-to-back repeats.
   offset = 7;
   // c-- is necessary to keep the bookkeeping straight
   // for back-to-back repeat vectors.
   c--;
   insertRepeatVector(pageData, 3, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 3-1;

   offset = 8;
   insertRepeatVector(pageData, 3, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 3-1;

   offset = 9;
   insertRepeatVector(pageData, 25, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 25-1;

   c += 1;

   // Vector Mem address 11,12,13 are used for the blink test:
   // RPT - No RPT - RPT.
   offset = 11;
   insertRepeatVector(pageData, 3, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 3-1;

   c += 1;

   offset = 13;
   insertRepeatVector(pageData, 3, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 3-1;

   // Now, account for all the intervening cycles between repeat vectors.
   c += (2047-13) - 1 ;

   offset = 2047;
   insertRepeatVector(pageData, 3, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 3-1;

   offset = 2048;
   insertRepeatVector(pageData, 3, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 3-1;

   // Now, account for all the intervening cycles between repeat vectors.
   c += (4095-2048) - 1 ;

   offset = 4095;
   insertRepeatVector(pageData, 5, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 5-1;

   offset = 4096;
   insertRepeatVector(pageData, 5, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 5-1;

   // Now, account for all the intervening cycles between repeat vectors.
   c += (6143-4096) - 1 ;

   offset = 6143;
   insertRepeatVector(pageData, 5, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 5-1;

   offset = 6144;
   insertRepeatVector(pageData, 5, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 5-1;

   // Test all 12 bits in the Repeat count field.
   c += 3;
   offset = 6148;
   insertRepeatVector(pageData, 0x8, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 0x8-1;

   c += 3;
   offset = 6152;
   insertRepeatVector(pageData, 0x10, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 0x10-1;

   c += 3;
   offset = 6156;
   insertRepeatVector(pageData, 0x20, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 0x10-1;

   c += 3;
   offset = 6160;
   insertRepeatVector(pageData, 0x40, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 0x40-1;

   c += 3;
   offset = 6164;
   insertRepeatVector(pageData, 0x80, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 0x80-1;

   c += 3;
   offset = 6168;
   insertRepeatVector(pageData, 0x100, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 0x100-1;

   c += 3;
   offset = 6172;
   insertRepeatVector(pageData, 0x200, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 0x200-1;

   c += 3;
   offset = 6176;
   insertRepeatVector(pageData, 0x400, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 0x400-1;

   c += 3;
   offset = 6180;
   insertRepeatVector(pageData, 0x800, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 0x800-1;

   // Test max repeat count.

   c += 3;
   offset = 6184;
   insertRepeatVector(pageData, 0xFFF, offset+start_addr, num_vectors,
         c, expectFailCount, bitStream, histRamPtr, true);
   numRepeatVectors++;
   expectCycCount += 0xFFF-1;

   //sout << dec ;
   // Add 1 for the "stop" vector in URAM.
   /*sout << "Planted " <<  numRepeatVectors << " repeat vectors in pattern.";
   sout << endl;
   sout << "Expected Cycle Count = " << expectCycCount << endl;
   sout << "Expected Fail  Count = " << expectFailCount << endl;*/

   expectLFSR = pRT->w_rt_LFSR_calc((csc_rt::UINT) expectCycCount, bitStream);
   /*sout << "Expect LFSR value =  " << hex << expectLFSR << dec << endl;
   m_DCInterface->LogMessage(1,sout);*/

   delete [] bitStream;
}


#define max(a,b)  (((a) > (b)) ? (a) : (b))
#define min(a,b)  (((a) < (b)) ? (a) : (b))

void CSCMCDramDiag::load_test_pattern_progressive_rpt(csc::UINT32 pageData,
      csc::UINT32 start_addr,
      csc::UINT32 num_vectors, unsigned int& expectCycCount,
      unsigned int& expectFailCount, csc::UINT32& expectLFSR )
{
   unsigned int i;
   int numRepeatVectors = 0;
   unsigned int approxNumRepeatVectors = 0;
   unsigned int approxCycCount = 0;
   int histRamPtr = 0;
   const int wordsPerVector = NUM_WORDS_PER_VECT;

   expectFailCount = 0;
   // Initial or "base" cycle count.  We'll add repeat counts later.
   if (num_vectors > 4096)  {
      num_vectors = 4096;
   }
   expectCycCount = num_vectors;

   /*sout << " Loading " << num_vectors << " vectors to DRAM at start addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   // The approx number is used for allocating the array.  We overestimate to
   // make sure there's enough array elements.
   approxNumRepeatVectors = (num_vectors);
   approxCycCount = 0;
   for (i=0; i<approxNumRepeatVectors+2; i++)  {
      approxCycCount += i;
   }
   approxCycCount += 4096;
   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_VMC:
      approxCycCount += approxNumRepeatVectors*2;
   case CSCMCDramDiag::keDpin96_Rev_C:
      break;
   default:
      break;
   }

   // bitStream is used to calculate the LFSR expect value.
   unsigned int bitStreamAllocSize = approxCycCount;
   csc_rt::RT_BIT *bitStream = new
      csc_rt::RT_BIT[bitStreamAllocSize];
   // Tag all vectors as pass, initially.
   for (i=0; i<approxCycCount; i++)  {
      assert(i < bitStreamAllocSize);
      bitStream[i] = 0;
   }

   mc_init(pageData);

   setVectorAddress(pageData, start_addr);

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by num_vectors)
   // to the background pattern.
   for (i=0; i<num_vectors*wordsPerVector; i++)  {
      switch (getFirmwareLevel())  {
      case CSCMCDramDiag::keDpin96_Rev_C:
         writeDramWord(pageData,
            (i%NUM_WORDS_PER_VECT), test_pattern2_rev_c[i%NUM_WORDS_PER_VECT]);
         break;
      case CSCMCDramDiag::keDpin96_VMC:
         writeDramWord(pageData,
            (i%NUM_WORDS_PER_VECT), test_pattern2_vmc[ i%NUM_WORDS_PER_VECT ]);
         break;
      default:
         break;
      }

   }
   flushVLCtoDram(pageData);


   int cycle  = 0;  // starting cycle count of the repeat vector.
   int offset = 0;  // DRAM addr of the repeat vector.
   for (i=0; i<num_vectors; i++)  {
      unsigned int rptCount = max(0, i);
      assert((cycle+rptCount) < bitStreamAllocSize);
      insertRepeatVector(pageData, rptCount, offset+start_addr, num_vectors,
            cycle, expectFailCount, bitStream, histRamPtr,
            // Make odd vectors fail, even vectors pass
            ((offset%2)==1) ? true : false);
      numRepeatVectors++;
      offset++;
   }
   expectCycCount = cycle;

   sout << dec ;
   // Add 1 for the "stop" vector in URAM.
   /*sout << "Planted " <<  numRepeatVectors << " repeat vectors in pattern.";
   sout << endl;
   sout << "Expected Cycle Count = " << expectCycCount << endl;
   sout << "Expected Fail  Count = " << expectFailCount << endl;*/

   // The Omni fail counters are only 16 bits wide, so mask
   // off the expect value accordingly.
   expectFailCount = expectFailCount & 0xFFFF;
   /*sout << "Masked Exp Fail  Count = " << expectFailCount << endl;*/

   expectLFSR = pRT->w_rt_LFSR_calc((csc_rt::UINT) expectCycCount, bitStream);
   /*sout << "Expect LFSR value =  " << hex << expectLFSR << dec << endl;
   m_DCInterface->LogMessage(1,sout);*/

   delete [] bitStream;
}


void CSCMCDramDiag::setup_deep_capture(csc::UINT32 pageData,
      csc::UINT32 addr, csc::UINT32 count)
{
   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_VMC)  {

      // CGEN reset
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_CSR, 0x8000);
      // set mode 2:  capture all vectors between FC_start and FC_end
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_CSR, 0x0082);

      // Set capture load ptr to 0 (start of capture ram).
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CSC_PTR, 0x0000);

      // Tag first vector with DC_start (D67, word 2 in the cache line).
      // DC = data capture, FC = fail capture.
      // set auto-fetch & flush
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x0083);
      // set vector start addr
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, 0);
      check_VLD_busy(pageData);

      for (unsigned int i=2; i<3; i++)  {
         unsigned int data(0);
         switch (getFirmwareLevel())  {
         case CSCMCDramDiag::keDpin96_Rev_C:
            data = test_pattern2_rev_c[(i%NUM_WORDS_PER_VECT)];
            break;
         case CSCMCDramDiag::keDpin96_VMC:
            data = test_pattern2_vmc[(i%NUM_WORDS_PER_VECT)];
            break;
         default:
            break;
         }
         unsigned int vlcAddr = VLC_CACHE_ADDR + (((i%NUM_WORDS_PER_VECT)) * VMC_CACHE_INCREMENT);
         data = data | 0x0008;   // (D67, DC_start)
         pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, data);
      }
      // Flush once after last write.  Auto-flush applies when incrementing, not
      // when changing the VLD_PTR.
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x200);

      // Tag last vector with DC_end (D70).
      // set vector start addr
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, (addr+count));
      check_VLD_busy(pageData);

      for (unsigned int i=2; i<3; i++)  {
         unsigned int data(0);
         switch (getFirmwareLevel())  {
         case CSCMCDramDiag::keDpin96_Rev_C:
            data = test_pattern2_rev_c[(i%NUM_WORDS_PER_VECT)];
            break;
         case CSCMCDramDiag::keDpin96_VMC:
            data = test_pattern2_vmc[(i%NUM_WORDS_PER_VECT)];
            break;
         default:
            break;
         }
         unsigned int vlcAddr = VLC_CACHE_ADDR + (((i%NUM_WORDS_PER_VECT)) * VMC_CACHE_INCREMENT);
         data = data | 0x0010;   // (D68, FC_end)
         pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, data);
      }

      // Flush once after last write.
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x200);
   }

}

// This function is used to manually prime the vectors into the memory
// controller.  This is necessary to make sure vector data is present when a
// pattern burst starts.
void CSCMCDramDiag::prime_from_dram(csc::UINT32 pageData,
      csc::UINT32 addr, csc::UINT32 count )
{
   assert(pDPIN96 != 0);

#if defined(DPIN96_REV_B)
   const int MC_DMA_DRAM_TO_SRAM   = 0x0;
   // For 3-bit vector width mode, repeat count must be a multiple
   // of 6.  For 4-bit mode, it must be a multiple of 8.


   // 5/25/04:  must wait for 'not busy' status before starting DMA transfer.
   check_dram_busy(pageData, 10);

   /*sout << "Programming register " << hex << A_MC_RELOAD_COUNT << dec <<
           " to " << m_reload_count << endl;
   m_DCInterface->LogMessage(1,sout);*/
   pDPIN96->writePageDPIN96Reg(pageData, A_MC_RELOAD_COUNT, m_reload_count);
   csc::UINT32 checkData;
   pDPIN96->readPageDPIN96Reg(pageData, A_MC_RELOAD_COUNT, checkData);
   if (checkData != m_reload_count)  {
      sout << "Reload Count readback failed:  " << checkData << endl;
      m_DCInterface->LogMessage(1,sout);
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
   m_DCInterface->LogMessage(1,sout);*/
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

   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
      // 5/25/04:  must wait for 'not busy' status before starting DMA transfer.
      check_dram_busy(pageData, 10);

      pDPIN96->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x4);
      PhxUtils::DmdBus_waitSecDly(m_slot, 1.0e-06);
      // Set DRAM start address
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_MAIN, addr);
      // flush address to DRAM
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_LD, 1);
      // start
      //sout << "Priming from dram addr " << hex << addr << dec << endl;
      //m_DCInterface->LogMessage(1,sout);
      // Write bit D0 to prime the cache / start the pipe.
      // But first, make sure the pipe has been shut down (bit D2).
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x4);
      PhxUtils::DmdBus_waitSecDly(m_slot, 1.0e-06);
      pDPIN96->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x1);
      PhxUtils::DmdBus_waitSecDly(m_slot, 4.0e-06);

      // check status again
      //wait_for_dram_busy(pageData, 100);
      check_dram_busy(pageData, 10);
      break;
   case CSCMCDramDiag::keDpin96_VMC:
      // set auto-fetch & flush
      //pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x0083);
      // set vector start addr
      //pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, addr);
      //check_VLD_busy(pageData);

      // start
      //sout << "Priming from dram addr " << hex << addr << dec << endl;
      //m_DCInterface->LogMessage(1,sout);
      // Disable run mode, in order to write to other VGEN ctrl bits.
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0080);

      // Reset the VMC sequencer
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x8000);
      // Set vector start addr pointer
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_PVC_RUN_PTR, addr);
      // Init the VMC sequencer.  How does this differ from a reset?
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0400);
      PhxUtils::DmdBus_waitSecDly(m_slot, 10.0E-06);
      // set run mode #1 (MCFPGA compatible)
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0081);
      PhxUtils::DmdBus_waitSecDly(m_slot, 10.0E-06);
      break;

   default:
      break;
   }
}

//##ModelId=4194F3F90247
int CSCMCDramDiag::dumpHistoryRAM(csc::UINT32 omniPage, int brdOffset, unsigned int &testID)
{
   csc::UINT32  channelIndex;
   //csc::UINT32  lastChannel;
   bool         pass;
   //bool         datalog;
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

   //sout << showbase << dec;

   //sout << setw(4) << " " << setw(14) << " HST_DAT4";
   //sout << setw(14) <<  " HST_CYC_CNTR" << setw(14) << " Expect";
   //sout << setw(14) << " HST_LVM_ADD" << setw(14) << " HST_LVM_CYC" << endl;
   //m_DCInterface->LogMessage(1,sout);
   unsigned int end_addr = pRT->w_K2read(section, R_PG_HST_ADD);

   for (unsigned int i=0; i<end_addr; i++)  {
      int dat4   = pRT->w_K2readOffset(section, R_PG_HST_DAT4, i);
      int cycCnt = pRT->w_K2readOffset(section, R_PG_HST_CYC_CNTR, i);
      int lvmaddr   = pRT->w_K2readOffset(section, R_PG_HST_LVM_ADD, i);
      int lvmcyc    = pRT->w_K2readOffset(section, R_PG_HST_LVM_CYC, i);
	  char buff[255] = "";
	  sprintf(buff," DAT4: 0x%x LVM_ADD: 0x%x, LVM_CYC: 0x%x", dat4, lvmaddr, lvmcyc);

	  bool pass = m_DCInterface->m_dlog->DLog(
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
      }*/

      /*datalog = false;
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
      }*/

      /*sout << dec << setw(4) << i << hex ;
      sout << setw(14) << dat4 ;
      sout << setw(14) << cycCnt ;
      sout << setw(14) << m_histCycCnt[i] ;
      sout << setw(14) << lvmaddr ;
      sout << setw(14) << lvmcyc  ;
      sout << setw(8)  << pf_string;
      sout << endl;
      m_DCInterface->LogMessage(1,sout);*/

/*      int ret = m_DCInterface->ReportMsrmntResult((pass == true) ? keTR_PASSED : keTR_FAILED);
      if (ret == keCMD_REPEAT_MEASUREMENT) {
          // Because of MCFPGA block read requirements, we can only
          // repeat measurement on a block boundary.
          m_DCInterface->m_dlog->DLogTestMessage(1, "Repeat Measurement is not possible in this diag.\n");

          continue;
      }
      else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
          string str = m_DCInterface->GetName();
          str += " Interrupted by User\n";
          m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());

          // Put the tester in a safe state and...
          return(numFail);
      }
*/
		bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );   // base class member func
			str += " Interrupted by User\n";
			m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
			return(numFail);
		}


   }
   int overflow    = pRT->w_K2read(section, R_PG_HST_OVER);
   if (overflow != 0)  {
      sout << "PG_HST_OVER indicates history RAM overflow occurred." << endl;
      m_DCInterface->LogMessage(1,sout);
   }

#if 0 & defined(DEBUG)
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
            unsigned int hst_ram = pRT->w_K2readOffset(section, R_TG_HST_RAM, i);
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
#endif // (DEBUG)

   return(numFail);
}


// Display the fail signature from LFSR.
// Display for just a few channels, not all 48, for now.
//##ModelId=4194F3F90259
int CSCMCDramDiag::displayFailSignature(csc::UINT32 page, int brdOffset,
      int expectCycCount, unsigned int expectFailCount, unsigned int expectLFSR, unsigned int testID)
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
   so << "Fail Signature & post-run data - OMNI " << page << " ";
   //m_DCInterface->LogMessage(1,sout);

   unsigned int section = pDPIN96->convertPageToSection(page);

   csc_rt::UINT numChannels = cd_vplist.get()[0];
   failCountA = new csc_rt::UINT[numChannels];
   failCountB = new csc_rt::UINT[numChannels];


   int cycCnt = pRT->w_K2read(section, R_PG_CYC_CNTR);
   int sof = pRT->w_K2read(section, R_PG_HST_MOD_SOF);
   int stv = pRT->w_K2read(section, R_PG_HST_MOD_STV);

   CSCTesterMode  *tmode = CSCTesterMode::getInstance();

   if (tmode->getTesterMode() == csc::keOffline)
     cycCnt = expectCycCount;

   bool pass = true;
   pass = m_DCInterface->m_dlog->DLog(
	   testID,
	   so.str().c_str(),
	   cycCnt,
	   expectCycCount,
	   expectCycCount,
	   U_INT,
	   "PG_CYC_CNTR",
	   DiagSupportLib::GetSlotNumber(),
	   TR_NO_INT);

   if (!pass){
      numFail++;
   }
   testID += 10;

   pass = m_DCInterface->m_dlog->DLog(
	   testID,
	   so.str().c_str(),
	   sof,
	   1,
	   1,
	   U_INT,
	   "PG_HST_MOD_SOF",
	   DiagSupportLib::GetSlotNumber(),
	   TR_NO_INT);

	if (!pass){
		   numFail++;
	}
	testID += 10;

	pass = m_DCInterface->m_dlog->DLog(
		testID,
		so.str().c_str(),
		stv,
		1,
		1,
		U_INT,
		"PG_HST_MOD_STV",
		DiagSupportLib::GetSlotNumber(),
		TR_NO_INT);

	if (!pass){
		numFail++;
	}
	testID += 10;

   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_Rev_C)  {
      int bufstat = pRT->w_K2read(section, R_MC_DM_BUF_STAT_VEC);
      bufstat &= 0x03;

	  pass = m_DCInterface->m_dlog->DLog(
		  testID,
		  so.str().c_str(),
		  bufstat,
		  0,
		  0,
		  U_INT,
		  "R_MC_DM_BUF_STAT_VEC",
		  DiagSupportLib::GetSlotNumber(),
		  TR_NO_INT);

	  teDcLogLevel logLevel;
	  if (!pass){
		  numFail++;
	  }
	  testID += 10;
   }

#if defined(MC_SCAN_FEATURE)
   bufstat = pRT->w_K2read(section, R_MC_DM_BUF_STAT_VEC_SUB);
   bufstat &= 0x03;

   pass = m_DCInterface->m_dlog->DLog(
	   testID,
	   so.str().c_str(),
	   bufstat,
	   0,
	   0,
	   U_INT,
	   "R_MC_DM_BUF_STAT_VEC_SUB",
	   DiagSupportLib::GetSlotNumber(),
	   TR_NO_INT);

   teDcLogLevel logLevel;
   if (!pass){
	   numFail++;
   }
   testID += 10;

   bufstat = pRT->w_K2read(section, R_MC_DM_BUF_STAT_SCAN);
   bufstat &= 0x03;

   pass = m_DCInterface->m_dlog->DLog(
	   testID,
	   so.str().c_str(),
	   bufstat,
	   0,
	   0,
	   U_INT,
	   "R_MC_DM_BUF_STAT_SCAN",
	   DiagSupportLib::GetSlotNumber(),
	   TR_NO_INT);

   teDcLogLevel logLevel;
   if (!pass){
	   numFail++;
   }
   testID += 10;
#endif

   pRT->w_rt_tg_get_fcnt(RT_TG_CNT_B, cd_vplist.get(), failCountA, failCountB);

   //int previous_sig = -1;
   char  buff[256];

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
      //sprintf(buff, "%s Ch %4d   Fcnt B: %3d  LFSR 0x%04lx",
         //getSlotSlice(), chan,  rawfailCount, sig);

	  //sprintf(buff, "Ch: %4d Fcnt B: %3d  LFSR: 0x%04lx",
			  //chan,rawfailCount, sig);

      pRT->w_rt_vp_set_vp(RT_VP_NULL);

      /*if ((rawfailCount == expectFailCount) && (sig == expectLFSR))  {
         strcat(buff, "  PASS  ");
         logLevel = keDCLOG_PASS;
      }
      else {
         strcat(buff, " *FAIL* ");
         logLevel = keDCLOG_FAIL;
         numFail++;
      }*/

	  pass = m_DCInterface->m_dlog->DLog(
		  testID,
		  so.str().c_str(),
		  rawfailCount,
		  expectFailCount,
		  expectFailCount,
		  U_INT,
		  "Fail Count",
		  DiagSupportLib::GetSlotNumber(),
		  chan);

	  pass &= m_DCInterface->m_dlog->DLog(
		  testID + 5,
		  so.str().c_str(),
		  sig,
		  expectLFSR,
		  expectLFSR,
		  U_HEX32,
		  "LFSR",
		  DiagSupportLib::GetSlotNumber(),
		  chan);

	  if(!pass){
		  numFail++;
	  }

      //m_DCInterface->m_dlog->DLogTestMessage(1, buff);
      //sout << endl;

/*      int ret = m_DCInterface->ReportMsrmntResult((logLevel == keDCLOG_PASS) ? keTR_PASSED : keTR_FAILED);
      if (ret == keCMD_REPEAT_MEASUREMENT) {
          // Because of MCFPGA block read requirements, we can only
          // repeat measurement on a block boundary.
          m_DCInterface->m_dlog->DLogTestMessage(1, "Repeat Measurement is not possible in this diag.\n");

          continue;
      }
      else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
          string str = m_DCInterface->GetName();
          str += " Interrupted by User\n";
          m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());

          // Put the tester in a safe state and...
          delete [] failCountA;
          delete [] failCountB;
          return(numFail);
      }
*/
		bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );   // base class member func
			str += " Interrupted by User\n";
			m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
			delete [] failCountA;
			delete [] failCountB;
			return(numFail);
		}

      //previous_sig = sig;
   }

   delete [] failCountA;
   delete [] failCountB;

   return(numFail);
}


// Display the fail signature from LFSR.
// Similar to displayFailSignature(), but the expected LFSR value
// can be different for each channel, so the input arg is declared
// and handled differently.
int CSCMCDramDiag::displayFailSignaturePerChannel(csc::UINT32 page,
      int brdOffset, int expectCycCount,
      unsigned int *expectFailCount, csc::UINT32 *expectLFSR, unsigned int &testID)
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

   sout.str("");
   sout << "Fail Signature & post-run data - Omni " << dec << page << " "; //<< endl;
   //m_DCInterface->LogMessage(1,sout);

   unsigned int section = pDPIN96->convertPageToSection(page);

   csc_rt::UINT numChannels = cd_vplist.get()[0];
   failCountA = new csc_rt::UINT[numChannels];
   failCountB = new csc_rt::UINT[numChannels];

   int cycCnt = pRT->w_K2read(section, R_PG_CYC_CNTR);

   bool pass = true;
   pass = m_DCInterface->m_dlog->DLog(
	   testID,
	   sout.str().c_str(),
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
   //teDcLogLevel logLevel;


   int sof = pRT->w_K2read(section, R_PG_HST_MOD_SOF);
   pass = m_DCInterface->m_dlog->DLog(
	   testID,
	   sout.str().c_str(),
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
   pass = m_DCInterface->m_dlog->DLog(
	   testID,
	   sout.str().c_str(),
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

   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_Rev_C)  {
      int bufstat = pRT->w_K2read(section, R_MC_DM_BUF_STAT_VEC);
      bufstat &= 0x03;
      pass = m_DCInterface->m_dlog->DLog(
	      testID,
	      sout.str().c_str(),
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
   }

#if defined(MC_SCAN_FEATURE)
   bufstat = pRT->w_K2read(section, R_MC_DM_BUF_STAT_VEC_SUB);
   bufstat &= 0x03;

   pass = m_DCInterface->m_dlog->DLog(
	   testID,
	   sout.str().c_str(),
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

   pass = m_DCInterface->m_dlog->DLog(
	   testID,
	   sout.str().c_str(),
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
   char  buff[256];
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
      unsigned int boardChannel = chan % DP96_MAX_PINS;
      //sprintf(buff, "%s Ch %4d   Fcnt B: %3d exp %3d  LFSR 0x%04lx exp 0x%04lx",
         //getSlotSlice(), chan,  rawfailCount, expectFailCount[boardChannel],
         //sig, expectLFSR[boardChannel]);

      pRT->w_rt_vp_set_vp(RT_VP_NULL);

      pass = m_DCInterface->m_dlog->DLog(
		  testID,
		  sout.str().c_str(),
		  rawfailCount,
		  expectFailCount[boardChannel],
		  expectFailCount[boardChannel],
		  U_INT,
		  "Fail Count",
		  DiagSupportLib::GetSlotNumber(),
		  chan);

	  pass &= m_DCInterface->m_dlog->DLog(
		  testID + 5,
		  sout.str().c_str(),
		  sig,
		  expectLFSR[boardChannel],
		  expectLFSR[boardChannel],
		  U_HEX32,
		  "LFSR",
		  DiagSupportLib::GetSlotNumber(),
		  chan);

	  if(!pass){
		  numFail++;
	  }

      testID += 10;

      //sout << endl;

/*      int ret = m_DCInterface->ReportMsrmntResult((logLevel == keDCLOG_PASS) ? keTR_PASSED : keTR_FAILED);
      if (ret == keCMD_REPEAT_MEASUREMENT) {
          // Because of MCFPGA block read requirements, we can only
          // repeat measurement on a block boundary.
          m_DCInterface->m_dlog->DLogTestMessage(1, "Repeat Measurement is not possible in this diag.\n");

          continue;
      }
      else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
          string str = m_DCInterface->GetName();
          str += " Interrupted by User\n";
          m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());

          // Put the tester in a safe state and...
          delete [] failCountA;
          delete [] failCountB;
          return(numFail);
      }
*/
		bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );   // base class member func
			str += " Interrupted by User\n";
			m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
			delete [] failCountA;
			delete [] failCountB;
			return(numFail);
		}

      //previous_sig = sig;
   }
   sout.str("");

   delete [] failCountA;
   delete [] failCountB;

   return(numFail);
}


// Display the contents of VMC deep capture memory, when configured for
// "capture all" (i.e. regardless of fail status).
csc::UINT32
CSCMCDramDiag::dumpDataCaptureMem(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 numRecords, csc::UINT32 expectCycleCount, unsigned int &testID)
{
   csc::UINT32  readData[3];
   csc::UINT32  numFail = 0;
   char         buf[256];
   teDcLogLevel pf = keDCLOG_PASS;
   string       pf_string;
   //unsigned int  STILtag;
   //unsigned char typePassFail;
   //unsigned char typeDUTdata;
   //unsigned int  STILoffset;
   csc::UINT64  chanData;

   setCaptureAddress(pageData, (unsigned int) addr);

   pDPIN96->readPageDPIN96Reg(pageData, A_VMC_CAPTURE_COUNT, numRecords);
   bool pass = m_DCInterface->m_dlog->DLog(
		  testID,
		  "Num Cycles Captured",
		  numRecords,
		  expectCycleCount,
		  expectCycleCount,
		  U_HEX32,
		  "",
		  DiagSupportLib::GetSlotNumber(),
		  TR_NO_INT);
   if(!pass){
      numFail++;
   }
   testID += 10;

   // Headers:
   /*sprintf(buf, "%s       %8s   %8s   %8s   %6s    %12s %s \n",
      "      ", "  addr  ", "STILtag", "STILofst", "PF/DUT", "Chan Data",
      "Result" );

   m_DCInterface->m_dlog->DLogTestMessage(1, buf);*/

   // Read data from capture DRAM.
   for (unsigned int i=0; i < numRecords; i++)  {
      // # of words read must be an integer multiple of 3 (rev C).
      readCaptureWord(pageData, 0, readData[0]);
      readCaptureWord(pageData, 1, readData[1]);
      readCaptureWord(pageData, 2, readData[2]);
      // Per-Channel data is in D00-D47
      chanData     = (readData[0] | ((readData[1] && 0x0000FFFF) << 16));
      //STILtag      = (readData[1] & 0xFFFF0000) >> 16;  // D48-D63
      //typePassFail = (readData[2] & 0x00000001) >> 0;   // D64
      //typeDUTdata  = (readData[2] & 0x00000002) >> 1;   // D65
      //STILoffset   = (readData[2] & 0x3FFFFFFC) >> 2;   // D66-D93

      // Use the expect data for history ram cyc cnt.  It should be
      // the same as Fail capture memory.

      char buffer[255] = "";
      sprintf(buffer, "Address 0x%x, Chan Data 0x%lx ", addr+i, chanData); 

      pass = m_DCInterface->m_dlog->DLog(
          testID,
          buffer,
          numRecords,
          expectCycleCount,
          expectCycleCount,
          U_HEX32,
          " STILtag",
          DiagSupportLib::GetSlotNumber(),
          TR_NO_INT);
      pass &= m_DCInterface->m_dlog->DLog(
          testID + 3,
          buffer,
          numRecords,
          expectCycleCount,
          expectCycleCount,
          U_HEX32,
          " STILofst",
          DiagSupportLib::GetSlotNumber(),
          TR_NO_INT);
      pass &= m_DCInterface->m_dlog->DLog(
          testID + 6,
          buffer,
          numRecords,
          expectCycleCount,
          expectCycleCount,
          U_HEX32,
          " PF",
          DiagSupportLib::GetSlotNumber(),
          TR_NO_INT);
      pass &= m_DCInterface->m_dlog->DLog(
          testID + 9,
          buffer,
          numRecords,
          expectCycleCount,
          expectCycleCount,
          U_HEX32,
          " DUT",
          DiagSupportLib::GetSlotNumber(),
          TR_NO_INT);

      testID += 10;

      if(!pass){
          numFail++;
      }

      /*if ((m_capMemSTILtag[i] == STILtag) &&
          (m_capMemSTILoffset[i] == STILoffset) &&
          (m_capMemtypePassFail[i] == typePassFail) &&
          (m_capMemtypeDUTdata[i]  == typeDUTdata) ) {
         pf = keDCLOG_PASS;
         pf_string = " PASS ";
      }
      else {
         pf = keDCLOG_FAIL;
         pf_string = "*FAIL*";
         numFail++;
      }

      sprintf(buf, "%s :  0x%08lx  0x%08x  0x%08x  %3s%3s  0x%012llx %s\n",
         getSlotSlice(), addr+i, STILtag, STILoffset,
         (typePassFail ? "PF"  : "   "),
         (typeDUTdata  ? "DUT" : "   "),
         chanData,
         pf_string.c_str() );
      m_DCInterface->m_dlog->DLogTestMessage(1, buf);*/

      if (numFail > m_max_fail)  {
         break;
      }

/*      int ret = m_DCInterface->ReportMsrmntResult((pf == keDCLOG_PASS) ? keTR_PASSED : keTR_FAILED);
      if (ret == keCMD_REPEAT_MEASUREMENT) {
          // Because of MCFPGA block read requirements, we can only
          // repeat measurement on a block boundary.
          m_DCInterface->m_dlog->DLogTestMessage(1, "Repeat Measurement is not possible in this diag.\n");

          continue;
      }
      else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
          string str = m_DCInterface->GetName();
          str += " Interrupted by User\n";
          m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());

          // Put the tester in a safe state and...
          return(numFail);
      }
*/
		bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );   // base class member func
			str += " Interrupted by User\n";
			m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
			return(numFail);
		}

   }

   return(numFail);
}

//##ModelId=4194F3F9028B
void CSCMCDramDiag::initDpin96Board(int brdOffset)
{
   // init the channel map (VPM)
   // Arg '0' indicates this is the first DPIN96 board in the testhead.
   // '1' would indicate the 2nd board, etc.
   // Initialize each board just once, not once per omni.

   /*static bool board_initialized[MAX_BOARDS] = {
      false, false, false, false, false, false, false, false,
      false, false, false, false, false, false, false, false,
      false, false, false, false, false, false, false, false,
      false, false, false, false, false, false, false, false,
      false, false, false, false, false, false, false, false
      };*/

   // if (board_initialized[brdOffset] == false)  {  }

   // Need to init every time, because other diagnostics can
   // fudge up the state of the DPIN96.
   {
      /*sout << " begin DPIN96 init " << endl;
      sout << " init this brd as board offset " << brdOffset << endl;
      m_DCInterface->LogMessage(1,sout);*/
      pDPIN96->init(brdOffset);
      pRT->w_rt_vp_init(brdOffset);
      pDPIN96->enableComparator(dpin96::SIG_SysAll);
      // The next line is not needed when Omni internal loopback is used.
      //pDPIN96->driverEnable(dpin96::SIG_SysAll);

      CSCTesterMode  *tmode = CSCTesterMode::getInstance();

      if (tmode->getTesterMode() == csc::keSimulation)  {
         // supplemental_init(dpin96::Page_Omni_0, brdOffset);
      }

      //board_initialized[brdOffset] = true;
      /*sout << " end DPIN96 init " << endl;
      m_DCInterface->LogMessage(1,sout);*/
   };

}

//##ModelId=4194F3F9028D
void CSCMCDramDiag::setOmniLoopback(RtTgErrLoop mode)
{
   CSCTesterMode  *tmode = CSCTesterMode::getInstance();
   if (tmode->getTesterMode() == csc::keSimulation || tmode->getTesterMode() == csc::keOffline)  {
      return;
   }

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

   pRT->w_rt_set_err_loop(cd_vplist.get(), mask);

   delete [] mask;
}


// Run the MC basic functional at various period values.
// Load DRAM for the first iteration, but not thereafter.
CSC::Diag::teDiagResult
CSCMCDramDiag::mc_period_test(csc::UINT32 section, int brdOffset)
{
   CSC::Diag::teDiagResult  tempResult = CSC::Diag::keCalDiagFail;
   CSC::Diag::teDiagResult  overallResult = CSC::Diag::keCalDiagPass;
   int  numFail = 0;

   // All period values are in seconds.
   // Period generator LSB = 19.53125 psec.
   double period_list[] = {
      10.0E-09,             // 10 nsec, fastest omni period
      10.01953125E-09,
      19.98046876E-09,
      20.0E-09,
      20.01953125E-09,
      33.33333E-09,
      100.0E-09,
      // Now, try each of the bits in the Period RAM.  We don't
      // try this for periods smaller than 10 nsec, since periods
      // that short are not allowed.  They must be tested indirectly,
      // and that's left for a future diagnostic.
      40.0E-09,
      80.0E-09,
      160.0E-09,
      320.0E-09,
      640.0E-09,
      1.28E-06,   // 1.28 usec
      2.56E-06,
      5.12E-06,
      10.24E-06,
      20.48E-06,
      40.96E-06,
      81.92E-06,
      163.84E-06,  // 163.84 usec
      // Now try the longest possible period value, i.e. all one's set
      // in the period register.
      327.67998E-06
   };
   const int NUM_PERIODS =
   (sizeof(period_list) / (sizeof(period_list[0])));
   int testID = 10;

   setPeriod(period_list[0]);
   tempResult = mc_basic_pattern_burst(section, brdOffset, true /*load_dram*/, testID);
   if (tempResult != CSC::Diag::keCalDiagPass)  {
      numFail++;
   }

   int num_periods;
   string strQuick( m_s_quick );
   transform (strQuick.begin(), strQuick.end(), strQuick.begin(),
      &myToUpper);
   m_s_quick = strQuick.c_str();
   if (m_s_quick == "QUICK")  {
      num_periods = NUM_PERIODS - 8;
   }
   else if (m_s_quick == "STANDARD")  {
      num_periods = NUM_PERIODS - 4;
   }
   else {
      num_periods = NUM_PERIODS;
   }
   if (num_periods < 0)  {
      num_periods = 0;
   }

   for (int i=1; i<num_periods; i++)  {
      setPeriod(period_list[i]);
      tempResult = mc_basic_pattern_burst(section, brdOffset, false, testID);
      if (tempResult != CSC::Diag::keCalDiagPass)  {
         numFail++;
      }

/*      int ret = m_DCInterface->ReportMsrmntResult((tempResult == CSC::Diag::keCalDiagPass) ? keTR_PASSED : keTR_FAILED);
      if (ret == keCMD_REPEAT_MEASUREMENT) {
          // Because of MCFPGA block read requirements, we can only
          // repeat measurement on a block boundary.
          m_DCInterface->m_dlog->DLogTestMessage(1, "Repeating last pattern burst.\n");
          i--;
          continue;
      }
      else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
          string str = m_DCInterface->GetName();
          str += " Interrupted by User\n";
          m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());

          // Put the tester in a safe state and...
          if (numFail > 0)  {
             overallResult = CSC::Diag::keCalDiagFail;
          }
          return(overallResult);
      }
*/
		bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );   // base class member func
			str += " Interrupted by User\n";
			m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
			return(overallResult);
		}

   }

   /*sout << "MC Multi-Period Test:  " << (num_periods - numFail) << " out of "
        << num_periods << " tests passed." << endl;
   m_DCInterface->LogMessage(1,sout);*/

   if (numFail > 0)  {
      overallResult = CSC::Diag::keCalDiagFail;
   }

   return(overallResult);
}

// Run the MC basic functional at various period values.
// Load DRAM for the first iteration, but not thereafter.
CSC::Diag::teDiagResult
CSCMCDramDiag::mc_period_exp_test(csc::UINT32 section, int brdOffset)
{
   // All period values are in seconds.
   // Period exp generator LSB = 0.07629 psec.
   unsigned int period_list[] = {
      0x20000,	//10.0E-09,             // 10 nsec, fastest omni period
	  0x20001,	//10.00007629E-09,
	  0x20002,	//10.00015259E-09,
	  0x20004,	//10.00030518E-09,
	  0x20008,	//10.00061035E-09,
	  0x20010,	//10.00122070E-09,
	  0x20020,	//10.00244141E-09,
	  0x20040,	//10.00488281E-09,
	  0x20080,	//10.00976563E-09,


//	  0x20100,	//10.01953125E-09,
//	  0x20200,	//10.03906250E-09,
//	  0x20400,	//10.07812500E-09,
//	  0x20800,	//10.15625000E-09,
//	  0x21000,	//10.31250000E-09,
//	  0x22000,	//10.62500000E-09,
//	  0x24000,	//11.25000000E-09,
//	  0x28000,	//12.50000000E-09,
   };
   const int num_periods = (sizeof(period_list) / (sizeof(period_list[0])));

   CSC::Diag::teDiagResult  tempResult = CSC::Diag::keCalDiagFail;
   CSC::Diag::teDiagResult  overallResult = CSC::Diag::keCalDiagPass;

   double dCycle = (double)EXP_PER_LOOP_SIZE * (double)m_num_loops;

   double dExpPer = 0.0;

   double dMeasPer = 0.0;

   int  numFail = 0;
   // Mesured time in us
   double dMeasTime = INFINITE;

   double dPrevMeasTime = 0.0;

   double dPrevExpTestTime = 0.0;

   double dExpTestTime = 0.0;

   double dError = 0.0;

   char buf[100]={0};

   bool pass = true;
   int testID = 0;

   sout.str("");
   sout << "Asic " << section ;
   sout << " Loop size = " << EXP_PER_LOOP_SIZE  ;
   sout << " Loop count = " << m_num_loops ;
   sprintf(buf,"%.lf", dCycle);
   sout << "    Cycle count = " << buf ;
   //sout << endl;
   m_DCInterface->m_dlog->DLogSubtitle(sout.str().c_str());
   sout.str("");

   setPeriod(period_list[0]);
   dMeasTime = exp_period_loop(section, brdOffset, true /*load_dram*/);

   sprintf(buf,"Period 0x%x ", period_list[0]);
   pass = m_DCInterface->m_dlog->DLog(
       testID,
       buf,
       dMeasTime,
       1 - INFINITE,
       INFINITE - 1,
       U_s,
       " Measured Time",
       DiagSupportLib::GetSlotNumber(),
       TR_NO_INT
           );

   testID += 10;
   if(!pass){numFail++;}

   /*if (dMeasTime == INFINITE)  {
      numFail++;
   }*/
   getPeriodExp(dExpPer);

   dExpTestTime = dExpPer * dCycle;

   dMeasPer = ((dPrevExpTestTime - (dMeasTime - dPrevMeasTime)) / dCycle) * 1e-6 ;
   dError = dMeasPer - dExpPer;

    /*sout << endl;
    sout << "Test time in seconds" << endl;
    sout << "mesasured    \texpected     \tdiff       " << endl;
    sout << "=============\t=============\t========   " << endl;
//    sout << "==MS ";
    sprintf(buf,
            "%.6lf \t %.6lf \t %.6lf ",
            dMeasTime,
            dExpTestTime,
            dMeasTime - dExpTestTime);

    sout << buf << endl;;
    sout << endl;*/

    dPrevMeasTime = dMeasTime;
    dPrevExpTestTime = dExpTestTime;

    for (int i=1; i < num_periods; i++)  {
      setPeriod(period_list[i]);
      dMeasTime = exp_period_loop(section, brdOffset, false);

      sprintf(buf,"Period 0x%x ", period_list[i]);

      pass = m_DCInterface->m_dlog->DLog(
          testID,
          buf,
          dMeasTime,
          1 - INFINITE,
          INFINITE - 1,
          U_s,
          " Measured Time",
          DiagSupportLib::GetSlotNumber(),
          TR_NO_INT
              );
      if(!pass){numFail++;}

      /*if (dMeasTime == INFINITE)  {
         numFail++;
      }*/

      getPeriodExp(dExpPer);
      dExpTestTime = dExpPer * dCycle;

      /*sout << endl;
      sout << "Test time in seconds" << endl;
      sout << "mesasured     \t expected     \t diff     \t delta   " << endl;
      sout << "============= \t =============\t ======== \t ========" << endl;
//      sout << "==MS ";

      sprintf(buf, "%.6lf      \t %.6lf    \t %.6lf   \t %.6lf",
              dMeasTime,
              dExpTestTime,
              dMeasTime - dExpTestTime,
              dMeasTime - dPrevMeasTime);

      sout << buf << endl;*/

      dMeasPer = (dPrevExpTestTime + (dMeasTime - dPrevMeasTime)) / dCycle ;

      dError = dMeasPer - dExpPer;

      /*sout << endl;
      sout << "Period in nanoseconds" << endl;
      sout << "Measured       \t Expected       \t Error      " << endl;
      sout << "=============  \t =============  \t ========   " << endl;
//      sout << "--ns ";
      sprintf(buf, "%2.6lf      \t %2.6lf       \t %1.6lf          ", dMeasPer * 1e+9, dExpPer * 1e+9, dError * 1e+9);
      sout << buf ;*/

      pass = m_DCInterface->m_dlog->DLog(
          testID + 5,
          buf,
          dError,
          - RT_TG_PER_EXP_LSB / 2,
          RT_TG_PER_EXP_LSB / 2,
          U_s,
          " Error",
          DiagSupportLib::GetSlotNumber(),
          TR_NO_INT
          );

      testID += 10;

      if(!pass){
          numFail++;
      }

      /*if (dError > (RT_TG_PER_EXP_LSB / 2) || dError < -(RT_TG_PER_EXP_LSB / 2))
      {
         tempResult = CSC::Diag::keCalDiagFail;
         numFail++;
         sout << " *FAIL* ";
      }
      else
      {
         tempResult = CSC::Diag::keCalDiagPass;
         sout << " PASS ";
      }

      sout << endl;*/
      /*sout << endl;

      m_DCInterface->LogMessage(1,sout);*/


      dPrevMeasTime = dMeasTime;
      dPrevExpTestTime = dExpTestTime;

/*      int ret = m_DCInterface->ReportMsrmntResult((tempResult == CSC::Diag::keCalDiagPass) ? keTR_PASSED : keTR_FAILED);
      if (ret == keCMD_REPEAT_MEASUREMENT) {
          // Because of MCFPGA block read requirements, we can only
          // repeat measurement on a block boundary.
          m_DCInterface->m_dlog->DLogTestMessage(1, "Repeating last pattern burst.\n");
          i--;
          continue;
      }
      else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
          string str = m_DCInterface->GetName();
          str += " Interrupted by User\n";
          m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());

          // Put the tester in a safe state and...
          if (numFail > 0)  {
             overallResult = CSC::Diag::keCalDiagFail;
          }
          return(overallResult);
      }
*/
	bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
	if (reset_pushed)
	{
		string str ( DiagSupportLib::GetExternalName() );   // base class member func
		str += " Interrupted by User\n";
		m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
		return(overallResult);
	}
   }
   /*sout << "MC / Omni Expanded Period Bits Test:  " << (num_periods - 1 - numFail) << " out of "
        << num_periods - 1 << " tests passed." << endl;
   m_DCInterface->LogMessage(1,sout);*/

   if (numFail > 0)  {
      overallResult = CSC::Diag::keCalDiagFail;
   }

   return(overallResult);
}

// Test a basic loop, using guidelines provided by Dennis Meyer
// in DPIN96LoopTestingAndLimitations.doc, 2005-05-17.  For now,
// the major limitation to remember is that loops must be at least
// 6 vectors long, including the loop start and stop vectors.
CSC::Diag::teDiagResult
CSCMCDramDiag::mc_loop_test(csc::UINT32 section, int brdOffset, bool load_dram)
{
   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   csc::UINT32 ICsection;
   //csc::UINT32 mcPage;
   csc::UINT32 mcSection(0);
   csc::UINT32 ICpage;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;
   const int mcAllPage      = dpin96::Page_MemCtrl_All;
   int allPins = pDPIN96->getVPM()->getBoardAll();
   //static unsigned int expectFailCount;
   csc::UINT32 expectFailCount;
   csc::UINT32 expectLFSR;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;

	char         buf_spe[256];
	sprintf(buf_spe, "MCFPGA Basic Loop test, Asic %d", (int)section);
	//m_DCInterface->m_dlog->DLogSubtitle( buf_spe );
   csc::UINT32  num_cycles_to_run = m_num_vectors_functional - 1;

   static int pattern_start_address = m_start_address;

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
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      mcSection   = section;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in mc_loop_test." << endl;
      break;
   }

   initDpin96Board(brdOffset);

   setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
   // Set SF fail loopback from IC to Omni.
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   // Then do my setups, although some of these may be redundant.
   setup_history_ram(omniAllPage, brdOffset);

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
   load_test_pattern_loop1(mcAllPage, pattern_start_address,
      m_num_vectors_functional, expectFailCount, expectLFSR,
      num_cycles_to_run, load_dram );
   //setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run+1,
   //   pattern_start_address+(m_num_vectors - 1) );
   setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run,
      pattern_start_address+(m_num_vectors_functional - 1) );

   // transfer dram to sram (prime)
   prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address, min(m_num_vectors_functional, 2048));
   prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address, min(m_num_vectors_functional, 2048));

   // Display Omni configuration immediately prior to pattern start.
   // dumpOmniConfig(omniPage, brdOffset);

   // PG reset -- write to 1, then write back to zero.
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   PhxUtils::DmdBus_waitMicroSecDly(m_slot, 1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

   // trigger pattern burst
   // pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
   pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);
   // alternate trigger possibilities
   //pDPIN96->writePageDPIN96Reg(pageData, A_SYS_PG_START, 1);
   //pDPIN96->writePageDPIN96Reg(pageData, A_IC_PG_STRT, 1);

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
   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
      pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
      break;
   case CSCMCDramDiag::keDpin96_VMC:
      // disable run mode
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);
      break;
   default:
      break;
   }
   PhxUtils::DmdBus_waitSecDly(m_slot, 1.0e-06);
   PhxUtils::DmdBus_waitSecDly(m_slot, 1.0e-06);

   unsigned int testID = 10;
   numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
   if (n_board_chnl > 48)  {
      numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
   }
   testID = 10000;
   numFail += displayFailSignature(dpin96::Page_Omni_0, brdOffset,
         num_cycles_to_run, expectFailCount, expectLFSR, testID);
   if (n_board_chnl > 48)  {
      numFail += displayFailSignature(dpin96::Page_Omni_1, brdOffset,
            num_cycles_to_run, expectFailCount, expectLFSR, testID);
   }

   // read history ram and compare important fields vs. expect data.

   pattern_start_address += m_address_increment;

   if (numFail > 0)  {
      result = CSC::Diag::keCalDiagFail;
   }
   return(result);
}

double
CSCMCDramDiag::exp_period_loop(csc::UINT32 section, int brdOffset, bool load_dram)
{
   // Define the loop attributes for this diagnostic.
   // Loop size includes the loop start & stop vectors.
   const unsigned int loopSize = EXP_PER_LOOP_SIZE;
   const unsigned int loopCount = m_num_loops;
   double dMeasTime = 0;

   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   csc::UINT32 ICsection;
   //csc::UINT32 mcPage;
   csc::UINT32 mcSection(0);
   csc::UINT32 ICpage;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;
   const int mcAllPage      = dpin96::Page_MemCtrl_All;
   int allPins = pDPIN96->getVPM()->getBoardAll();

   	char         buf_spe[256];
	/*sprintf(buf_spe, "MCFPGA Basic Loop test, Asic %d", (int)section);
	m_DCInterface->m_dlog->DLogSubtitle( buf_spe );*/

   csc::UINT64  num_cycles_to_run = m_num_vectors_functional - 1;

   static int pattern_start_address = m_start_address;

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
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      mcSection   = section;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in mc_loop_test." << endl;
      break;
   }

   initDpin96Board(brdOffset);

   setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
   // Set SF fail loopback from IC to Omni.
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   // Then do my setups, although some of these may be redundant.
   setup_history_ram(omniAllPage, brdOffset);

   setup_period_exp_ram(omniAllPage);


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
   load_test_pattern_loop2(mcAllPage, pattern_start_address,
      m_num_vectors_functional, loopSize, loopCount,
      num_cycles_to_run, load_dram );
   //setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run+1,
   //   pattern_start_address+(m_num_vectors - 1) );
   setup_uram2(omniAllPage, pattern_start_address, num_cycles_to_run,
      pattern_start_address+(m_num_vectors_functional - 1) );

   // transfer dram to sram (prime)
   prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address, min(m_num_vectors_functional, 2048));
   prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address, min(m_num_vectors_functional, 2048));

   // Display Omni configuration immediately prior to pattern start.
   // dumpOmniConfig(omniPage, brdOffset);

   // PG reset -- write to 1, then write back to zero.
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   PhxUtils::DmdBus_waitMicroSecDly(m_slot, 1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

   //CSCTRACER_TMRSTART( "w_rt_pg_start" );

//#define GETTIMEOFDAY
#ifdef GETTIMEOFDAY
   struct timeval  tBeg, tEnd;
   gettimeofday(&tBeg, NULL);
#else
   CSCTRACER_TMRSTART( "Test time" );
#endif

   // trigger pattern burst
   // pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
   pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);
   // alternate trigger possibilities
   //pDPIN96->writePageDPIN96Reg(pageData, A_SYS_PG_START, 1);
   //pDPIN96->writePageDPIN96Reg(pageData, A_IC_PG_STRT, 1);


   // Wait for pattern run to finish before exiting the
   // program:  this is important if you want to capture
   // a complete signal scan in DSIM.
#if 0 & defined(DEBUG)
   char buf[60];
   sprintf(buf, "num_cycles_to_run = %Lu\n", num_cycles_to_run);
   m_DCInterface->m_dlog->DLogTestMessage(1, buf);
#endif

   if(check_pg_busy(dpin96::Page_Omni_0, num_cycles_to_run))
	   dMeasTime = INFINITE;

   if (n_board_chnl > 48)  {
      if(check_pg_busy(dpin96::Page_Omni_1, num_cycles_to_run))
		dMeasTime = INFINITE;
   }

#ifdef GETTIMEOFDAY
   gettimeofday(&tEnd, NULL);

   if(dMeasTime != INFINITE)
        dMeasTime = ((tEnd.tv_sec * 1e+6 +  tEnd.tv_usec) -
                     (tBeg.tv_sec * 1e+6 +  tBeg.tv_usec)) * 1e-6 ;
#else
   string strCpuSpeed = CSCHostInfo::getCpuSpeed();
   double dCpuSpeed = strtod(strCpuSpeed.c_str(), NULL)  * 1e+6;
   double dTestTime = CSCTRACER_TMREND( "Test time", "");
   if(dMeasTime != INFINITE)
        dMeasTime = dTestTime / dCpuSpeed;
#endif

   //sout << "--- Measured time by CSCTRACER " << CSCTRACER_TMREND( "w_rt_pg_start", "") << endl;
   //m_DCInterface->LogMessage(sout, keDCLOG_ALL);

  // Stop the omni pattern burst, and shut down the pipe to cache
   // on MCFPGA.
   pRT->w_K2write(omniAllSection, R_OM_PG_STOP, 0x1);
   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
      pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
      break;
   case CSCMCDramDiag::keDpin96_VMC:
      // disable run mode
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);
      break;
   default:
      break;
   }

   PhxUtils::DmdBus_waitSecDly(m_slot, 1.0e-06);
   PhxUtils::DmdBus_waitSecDly(m_slot, 1.0e-06);
   return(dMeasTime);
}


// Test a loop that is approx 120 vectors long, which is the
// size of the loop cache.
CSC::Diag::teDiagResult
CSCMCDramDiag::mc_loop_boundary_test(csc::UINT32 section,
   int brdOffset, bool load_dram)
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

   	char         buf_spe[256];
	sprintf(buf_spe, "MCFPGA Loop Boundary test, Asic %d", (int)section);
	//m_DCInterface->m_dlog->DLogSubtitle( buf_spe );

   // There is a min # of vectors, because of the number of loops
   // we are inserting.
   csc::UINT32  num_vectors = max(m_num_vectors_functional, 2048);
   csc::UINT32  num_cycles_to_run = num_vectors - 1;

   static int pattern_start_address = m_start_address;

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
      cerr << "Unknown MC section selected in mc_loop_boundary_test." << endl;
      break;
   }

   initDpin96Board(brdOffset);

   setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
   // Set SF fail loopback from IC to Omni.
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   // Then do my setups, although some of these may be redundant.
   setup_history_ram(omniAllPage, brdOffset);
   setupFailCaptureMem(mcAllPage, brdOffset);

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

   // load vector memory -- 8K+1 vectors, with occasional fails planted.
   load_test_pattern_loop_boundary(mcAllPage, pattern_start_address,
      num_vectors, expectFailCount, expectLFSR,
      num_cycles_to_run, load_dram );
   setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run,
      pattern_start_address+(num_vectors - 1) );

   // transfer dram to sram (prime)
   prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address, min(num_vectors, 2048));
   prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address, min(num_vectors, 2048));

   // PG reset -- write to 1, then write back to zero.
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   PhxUtils::DmdBus_waitMicroSecDly(m_slot, 1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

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
   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
      pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
      break;
   case CSCMCDramDiag::keDpin96_VMC:
      // disable run mode
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);
      PhxUtils::DmdBus_waitSecDly(m_slot, 1.0e-06);
      break;
   default:
      break;
   }

   // read history ram and compare important fields vs. expect data.
   unsigned int testID = 10;
   numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
   if (n_board_chnl > 48)  {
      numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
   }
   testID = 10000;
   numFail += displayFailSignature(dpin96::Page_Omni_0, brdOffset,
         num_cycles_to_run, expectFailCount, expectLFSR, testID);
   if (n_board_chnl > 48)  {
      numFail += displayFailSignature(dpin96::Page_Omni_1, brdOffset,
            num_cycles_to_run, expectFailCount, expectLFSR, testID);
   }

#if 0
   testID = 20000;
   numFail += dumpDataCaptureMem(dpin96::Page_MemCtrl_0,  0,  // Cap mem start addr
         expectFailCount, num_cycles_to_run, testID);
   if (n_board_chnl > 48)  {
      numFail += dumpDataCaptureMem(dpin96::Page_MemCtrl_1, 0, expectFailCount, num_cycles_to_run, testID);
   }
#endif


   pattern_start_address += m_address_increment;

   if (numFail > 0)  {
      result = CSC::Diag::keCalDiagFail;
   }
   return(result);
}


// Test the functionality of fail capture DRAM.  Run a pattern
// with fails occuring at known locations, and compare fail capture
// memory for the correct data.
CSC::Diag::teDiagResult
CSCMCDramDiag::mc_fail_capture_test(csc::UINT32 section, int brdOffset, bool load_dram)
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
   unsigned int expectFailCount;
   csc::UINT32 expectLFSR;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;

   	char         buf_spe[256];
	sprintf(buf_spe, "MCFPGA Fail Capture functional test, Asic %d", (int)section);
	//m_DCInterface->m_dlog->DLogSubtitle( buf_spe );

   int pattern_start_address = m_start_address;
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
      cerr << "Unknown MC section selected in mc_fail_capture_test." << endl;
      break;
   }

   initDpin96Board(brdOffset);

   // Do not include Pin Electronics in the signal loop.
   setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
   // Set SF fail loopback from IC to Omni.
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   // Then do my setups, although some of these may be redundant.
   bool ecr_en = true;   // enable external capture ram
   setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run+1,
      pattern_start_address+(num_vectors - 1), ecr_en );
   setup_history_ram(omniAllPage, brdOffset);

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

   clear_capture_memory(mcAllPage, 0, m_num_vectors_functional);
   // load vector memory, with occasional fails planted.
   load_test_pattern_fail_cap_mem(mcAllPage, pattern_start_address,
      num_vectors, expectFailCount, expectLFSR, load_dram );

   // transfer dram to sram (prime)
   prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address, min(num_vectors, 2048));
   prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address, min(num_vectors, 2048));

   // PG reset -- write to 1, then write back to zero.
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   PhxUtils::DmdBus_waitMicroSecDly(m_slot, 1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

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
   PhxUtils::DmdBus_waitSecDly(m_slot, 1.0e-06);

   // read history ram and compare important fields vs. expect data.

   unsigned int testID = 10;
   numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
   if (n_board_chnl > 48)  {
      numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
   }
   testID = 10000;
   numFail += displayFailSignature(dpin96::Page_Omni_0, brdOffset,
         num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   if (n_board_chnl > 48)  {
      numFail += displayFailSignature(dpin96::Page_Omni_1, brdOffset,
            num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   }
   testID = 20000;
   numFail += dumpDataCaptureMem(dpin96::Page_MemCtrl_0,  0,  // Cap mem start addr
         expectFailCount, num_cycles_to_run+1, testID);
   if (n_board_chnl > 48)  {
       numFail += dumpDataCaptureMem(dpin96::Page_MemCtrl_1, 0, expectFailCount, num_cycles_to_run+1, testID);
   }

   pattern_start_address += m_address_increment;

   if (numFail > 0)  {
      result = CSC::Diag::keCalDiagFail;
   }

   return(result);
}


// Run a pattern burst of at least 8K vectors, to test out
// background reload of SRAM, as well as DRAM refresh.
// load_dram argument indicates whether to load the pattern data into DRAM,
// or simply run the pattern burst repeatedly, allowing us to check the
// data retention capability of DRAM.
CSC::Diag::teDiagResult
CSCMCDramDiag::mc_basic_pattern_burst(csc::UINT32 section, int brdOffset, bool load_dram, int &startTestID, unsigned int loading_type, unsigned int* pMiniCal)
{
   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   csc::UINT32 ICsection;
   //csc::UINT32 mcPage;
   csc::UINT32 mcSection=0;
   csc::UINT32 ICpage=0;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;
   const int mcAllPage      = dpin96::Page_MemCtrl_All;
   // num_cycles should be the sum of the # of vectors, plus the sum total of
   // all repeat counts in the pattern.
   int allPins = pDPIN96->getVPM()->getBoardAll();
   static unsigned int expectFailCount;//TODO: This variable used without initialization
   csc::UINT32 expectLFSR=0;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;

	//sprintf(buf_spe, "MCFPGA basic pattern burst test, Asic %d", (int)section);
	//m_DCInterface->m_dlog->DLogSubtitle( buf_spe );

   int num_cycles_to_run = m_num_vectors_functional - 1;

   static int pattern_start_address = m_start_address;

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
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      mcSection   = section;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in mc_basic_pattern_burst." << endl;
      break;
   }

   initDpin96Board(brdOffset);

   setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
   // Set SF fail loopback from IC to Omni.
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   // Then do my setups, although some of these may be redundant.
   setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run+1,
      pattern_start_address+(m_num_vectors_functional - 1) );
   setup_history_ram(omniAllPage, brdOffset);

   setup_period_ram(omniAllPage);

   setup_tset(omniAllPage, cd_vplist.get(), pMiniCal);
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

#  if (STREAM_LOADING_TEST_ENABLE)
   if (loading_type == type_loading_stream) {
       load_test_pattern_thru_loader(mcAllPage, pattern_start_address,
           m_num_vectors_functional, expectFailCount, expectLFSR, load_dram );
   }
   else {
       load_test_pattern_basic(mcAllPage, pattern_start_address,
           m_num_vectors_functional, expectFailCount, expectLFSR, load_dram );
   }
#  else    // STREAM_LOADING_TEST_ENABLE
   load_test_pattern_basic(mcAllPage, pattern_start_address,
        m_num_vectors_functional, expectFailCount, expectLFSR, load_dram );
#  endif   //STREAM_LOADING_TEST_ENABLE

   setup_deep_capture(mcAllPage, pattern_start_address,
      m_num_vectors_functional);

   // transfer dram to sram (prime)
   prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address, min(m_num_vectors_functional, 2048));
   prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address, min(m_num_vectors_functional, 2048));

   // Display Omni configuration immediately prior to pattern start.
   // dumpOmniConfig(omniPage, brdOffset);

   // PG reset -- write to 1, then write back to zero.
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   PhxUtils::DmdBus_waitMicroSecDly(m_slot, 1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

   // trigger pattern burst
   // pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
   pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);
   // alternate trigger possibilities
   //pDPIN96->writePageDPIN96Reg(pageData, A_SYS_PG_START, 1);
   //pDPIN96->writePageDPIN96Reg(pageData, A_IC_PG_STRT, 1);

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
   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
      pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
      break;
   case CSCMCDramDiag::keDpin96_VMC:
      // disable run mode
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);
      break;
   default:
      break;
   }
   PhxUtils::DmdBus_waitSecDly(m_slot, 1.0e-06);

   unsigned int startID = startTestID;
   unsigned int testID = startID + 10000;
   numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
   if (n_board_chnl > 48)  {
       numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
   }
   testID = startID + 20000;
   numFail += displayFailSignature(dpin96::Page_Omni_0, brdOffset,
                                   num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   if (n_board_chnl > 48)  {
      numFail += displayFailSignature(dpin96::Page_Omni_1, brdOffset,
                                      num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   }

   startTestID = testID;

   // read history ram and compare important fields vs. expect data.

   pattern_start_address += m_address_increment;

   if (numFail > 0)  {
      result = CSC::Diag::keCalDiagFail;
   }
   return(result);
}


// Test the ability of Omni to "hand-off" sequencing to the VMC, and of the
// VMC to return control to Omni at the proper cycle.
CSC::Diag::teDiagResult
CSCMCDramDiag::vmc_sequencer_basic(csc::UINT32 section, int brdOffset, bool load_dram)
{
   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   csc::UINT32 ICsection;
   //csc::UINT32 mcPage;
   csc::UINT32 mcSection(0);
   csc::UINT32 ICpage;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;
   const int mcAllPage      = dpin96::Page_MemCtrl_All;
   // num_cycles should be the sum of the # of vectors, plus the sum total of
   // all repeat counts in the pattern.
   int allPins = pDPIN96->getVPM()->getBoardAll();
   static unsigned int expectFailCount;
   csc::UINT32 expectLFSR;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;

	char         buf_spe[256];
	sprintf(buf_spe, "VMC Sequencer pattern burst test, Asic %d", (int)section);
	m_DCInterface->m_dlog->DLogSubtitle( buf_spe );

   int num_cycles_to_run = m_num_vectors_functional - 1;

   static int pattern_start_address = m_start_address;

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
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      mcSection   = section;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in vmc_sequencer_basic." << endl;
      break;
   }

   initDpin96Board(brdOffset);

   setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
   // Set SF fail loopback from IC to Omni.
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   // Then do my setups, although some of these may be redundant.
   setup_uram_vmc(omniAllPage, pattern_start_address, num_cycles_to_run+1,
      pattern_start_address+(m_num_vectors_functional - 1), false );
   setup_history_ram(omniAllPage, brdOffset);

   setup_period_ram(omniAllPage);

   setup_tset(omniAllPage, cd_vplist.get());
   setup_fset(omniAllPage, cd_vplist.get());


   // TO DO:
   // Set pin electronics (PATE) driver & comparator levels.
   // Technically, this is not needed for a loopback diag, but it is helpful
   // if you want to see the waveforms on a scope.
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
   load_test_pattern_vmc_seq(mcAllPage, pattern_start_address,
      m_num_vectors_functional, expectFailCount, expectLFSR, load_dram );
#if 0
   setup_deep_capture(mcAllPage, pattern_start_address,
      m_num_vectors_functional);
#endif

   // transfer dram to sram (prime)
   prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address, min(m_num_vectors_functional, 2048));
   prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address, min(m_num_vectors_functional, 2048));

   // Display Omni configuration immediately prior to pattern start.
   // dumpOmniConfig(omniPage, brdOffset);

   // PG reset -- write to 1, then write back to zero.
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   PhxUtils::DmdBus_waitMicroSecDly(m_slot, 1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

   // trigger pattern burst
   // pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
   pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);
   // alternate trigger possibilities
   //pDPIN96->writePageDPIN96Reg(pageData, A_SYS_PG_START, 1);
   //pDPIN96->writePageDPIN96Reg(pageData, A_IC_PG_STRT, 1);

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
#if defined(DPIN96_REV_C)
   pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
#endif
#if defined(DPIN96_VMC)
   // disable run mode
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);
#endif
   PhxUtils::DmdBus_waitSecDly(m_slot, 1.0e-06);

   // read history ram and compare important fields vs. expect data.
   unsigned int testID = 0;
   numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
   if (n_board_chnl > 48)  {
      numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
   }
   testID = 10000;
   unsigned int temp1;
   int numNoOpCycles = guessNoOpCount(getPeriod(temp1));
   numFail += displayFailSignature(dpin96::Page_Omni_0, brdOffset,
         num_cycles_to_run+2+numNoOpCycles, expectFailCount, expectLFSR, testID);
   if (n_board_chnl > 48)  {
      numFail += displayFailSignature(dpin96::Page_Omni_1, brdOffset,
            num_cycles_to_run+2+numNoOpCycles, expectFailCount, expectLFSR, testID);
   }

   pattern_start_address += m_address_increment;

   if (numFail > 0)  {
      result = CSC::Diag::keCalDiagFail;
   }
   return(result);
}


// Like the MC basic test, but it includes many repeat vectors, so the pattern
// will run for a long time.  Intended for CE emissions testing, or any time
// when you need a pattern burst to run continuously.
CSC::Diag::teDiagResult
CSCMCDramDiag::mc_ce(csc::UINT32 section, int brdOffset, bool load_dram)
{
   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   csc::UINT32 ICsection;
   //csc::UINT32 mcPage;
   csc::UINT32 mcSection(0);
   csc::UINT32 ICpage;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;
   const int mcAllPage      = dpin96::Page_MemCtrl_All;
   // num_cycles should be the sum of the # of vectors, plus the sum total of
   // all repeat counts in the pattern.
   int allPins = pDPIN96->getVPM()->getBoardAll();
   static unsigned int expectFailCount;
   csc::UINT32 expectLFSR;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;

	char         buf_spe[256];
	sprintf(buf_spe, "MCFPGA long pattern burst test, Asic %d", (int)section);
	m_DCInterface->m_dlog->DLogSubtitle( buf_spe );

   int num_cycles_to_run = m_num_vectors_functional*0x1999 - 1;

   static int pattern_start_address = m_start_address;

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
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      mcSection   = section;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in mc_ce." << endl;
      break;
   }

   initDpin96Board(brdOffset);

   setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
   // Set SF fail loopback from IC to Omni.
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   // Then do my setups, although some of these may be redundant.
   setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run+1,
      pattern_start_address+(m_num_vectors_functional - 1) );
   setup_history_ram(omniAllPage, brdOffset);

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
   load_test_pattern_ce(mcAllPage, pattern_start_address,
      m_num_vectors_functional, expectFailCount, expectLFSR, load_dram );
   setup_deep_capture(mcAllPage, pattern_start_address,
      m_num_vectors_functional);

   // transfer dram to sram (prime)
   prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address, min(m_num_vectors_functional, 2048));
   prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address, min(m_num_vectors_functional, 2048));

   // Display Omni configuration immediately prior to pattern start.
   // dumpOmniConfig(omniPage, brdOffset);

   // PG reset -- write to 1, then write back to zero.
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   PhxUtils::DmdBus_waitMicroSecDly(m_slot, 1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

   // trigger pattern burst
   // pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
   pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);
   // alternate trigger possibilities
   //pDPIN96->writePageDPIN96Reg(pageData, A_SYS_PG_START, 1);
   //pDPIN96->writePageDPIN96Reg(pageData, A_IC_PG_STRT, 1);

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
   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
      pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
      break;
   case CSCMCDramDiag::keDpin96_VMC:
      // disable run mode
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);
      break;
   default:
      break;
   }
   PhxUtils::DmdBus_waitSecDly(m_slot, 1.0e-06);

   unsigned int testID = 0;
   numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
   if (n_board_chnl > 48)  {
      numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
   }
   testID = 10000;
   numFail += displayFailSignature(dpin96::Page_Omni_0, brdOffset,
         num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   if (n_board_chnl > 48)  {
      numFail += displayFailSignature(dpin96::Page_Omni_1, brdOffset,
            num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   }

   // read history ram and compare important fields vs. expect data.

   pattern_start_address += m_address_increment;

   if (numFail > 0)  {
      result = CSC::Diag::keCalDiagFail;
   }
   return(result);
}


// Similar to MC basic pattern burst, but uses vector data (not fset) to
// drive, compare, and mask, on one channel at a time.  This test puts a '1'
// on a single bit of vector data, while holding all other channels at '0' for
// that vector, then walks the one across all channels.  Every vector has a
// single failing channel.  Checks History RAM, omni fail counter, and LFSR
// for correct execution.");
CSC::Diag::teDiagResult
CSCMCDramDiag::mc_bit_walk_test(csc::UINT32 section, int brdOffset, bool load_dram)
{
   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   csc::UINT32 ICsection;
   //csc::UINT32 mcPage;
   csc::UINT32 mcSection(0);
   csc::UINT32 ICpage;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;
   // num_cycles should be the sum of the # of vectors, plus the sum total of
   // all repeat counts in the pattern.
   int allPins = pDPIN96->getVPM()->getBoardAll();
   unsigned int expectFailCount[DP96_MAX_PINS];;
   csc::UINT32 expectLFSR[DP96_MAX_PINS];
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;

   // Allow for a 'pad' vector between each walk bit vector.
   int num_vectors = 144 * 2;

	char         buf_spe[256];
	sprintf(buf_spe, "MCFPGA M,N,O bit walk test, Asic %d", (int)section);
	//m_DCInterface->m_dlog->DLogSubtitle( buf_spe );

   int num_cycles_to_run = num_vectors - 1;

   static int pattern_start_address = m_start_address;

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
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      mcSection   = section;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in mc_bit_walk_test." << endl;
      break;
   }

   initDpin96Board(brdOffset);

   setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
   // Set SF fail loopback from IC to Omni.
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   // Then do my setups, although some of these may be redundant.
   setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run+1,
      pattern_start_address+(num_vectors - 1) );
   setup_history_ram(omniAllPage, brdOffset);

   setup_period_ram(omniAllPage);

   setup_tset(omniAllPage, cd_vplist.get());
   setup_fset_lvm(omniAllPage, cd_vplist.get());


   // TO DO:
   // Set pin electronics (PATE) driver & comparator levels.
   setup_pe(ICpage, 0);
   setup_pe(ICpage, allPins);

   // Let the pattern loaders seed the LFSR with
   // a real list of channels for each of the two OMNI's KRB 2011-05-10
   UINT
       vp_split[2][49] = {{0},{0}},
       *pcd = cd_vplist.get(), *pspl;

   for (int j = 1; j <= *cd_vplist.get(); ++j)
   {
       pspl = vp_split[(*++pcd / 48) & 1];
       pspl[++*pspl] = *pcd;
   }
   // Load vector memory.  Put the walk-one pattern in one slice (one MCFPGA),
   // and use a quiescent pattern in the other slice.  Both slices must run a
   // pattern burst at the same time, however.
   load_test_pattern_bit_walk(dpin96::Page_MemCtrl_0, pattern_start_address,
      num_vectors, expectFailCount, expectLFSR, vp_split[0], load_dram );
   load_test_pattern_quiescent(dpin96::Page_MemCtrl_1, pattern_start_address,
      num_vectors, &expectFailCount[48], &expectLFSR[48], vp_split[1], load_dram );

   // Don't do external (deep) capture -- it requires alteration of the first
   // and last vectors.
   //setup_deep_capture(mcAllPage, pattern_start_address, num_vectors);

   // transfer dram to sram (prime)
   prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address, min(num_vectors, 2048));
   prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address, min(num_vectors, 2048));

   // Display Omni configuration immediately prior to pattern start.
   // dumpOmniConfig(omniPage, brdOffset);

   // PG reset -- write to 1, then write back to zero.
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   PhxUtils::DmdBus_waitMicroSecDly(m_slot, 1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

   // trigger pattern burst
   // pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
   pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);
   // alternate trigger possibilities
   //pDPIN96->writePageDPIN96Reg(pageData, A_SYS_PG_START, 1);
   //pDPIN96->writePageDPIN96Reg(pageData, A_IC_PG_STRT, 1);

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
   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
      pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
      break;
   case CSCMCDramDiag::keDpin96_VMC:
      // disable run mode
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);
      break;
   default:
      break;
   }
   PhxUtils::DmdBus_waitSecDly(m_slot, 1.0e-06);

   // read history ram and compare important fields vs. expect data.
   unsigned int testID = 0;
   numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
   if (n_board_chnl > 48)  {
      numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
   }
   testID = 10000;
   numFail += displayFailSignaturePerChannel(dpin96::Page_Omni_0, brdOffset,
         num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   if (n_board_chnl > 48)  {
      numFail += displayFailSignaturePerChannel(dpin96::Page_Omni_1, brdOffset,
            num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   }

   // Now, do it all over again, except make slice 1 active, and slice 0
   // quiescent.
   {
	char         buf_spe[256];
	sprintf(buf_spe, "MCFPGA M,N,O bit walk test, Asic %d", (int)section+1);
	//m_DCInterface->m_dlog->DLogSubtitle( buf_spe );

      // Then do my setups, although some of these may be redundant.
      setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run+1,
         pattern_start_address+(num_vectors - 1) );
      setup_history_ram(omniAllPage, brdOffset);

      setup_period_ram(omniAllPage);

      setup_tset(omniAllPage, cd_vplist.get());
      setup_fset_lvm(omniAllPage, cd_vplist.get());


      // TO DO:
      // Set pin electronics (PATE) driver & comparator levels.
      setup_pe(ICpage, 0);
      setup_pe(ICpage, allPins);

      // Load vector memory.  Put the walk-one pattern in one slice (one MCFPGA),
      // and use a quiescent pattern in the other slice.  Both slices must run a
      // pattern burst at the same time, however.
      load_test_pattern_quiescent(dpin96::Page_MemCtrl_0, pattern_start_address,
         num_vectors, expectFailCount, expectLFSR, vp_split[0], load_dram );
      load_test_pattern_bit_walk(dpin96::Page_MemCtrl_1, pattern_start_address,
         num_vectors, &expectFailCount[48], &expectLFSR[48], vp_split[1], load_dram );

      // transfer dram to sram (prime)
      prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address, min(num_vectors, 2048));
      prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address, min(num_vectors, 2048));

      // PG reset -- write to 1, then write back to zero.
      pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
      PhxUtils::DmdBus_waitMicroSecDly(m_slot, 1);
      pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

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
      switch (getFirmwareLevel())  {
      case CSCMCDramDiag::keDpin96_Rev_C:
         pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
         break;
      case CSCMCDramDiag::keDpin96_VMC:
         // disable run mode
         pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
         pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);
         break;
      default:
         break;
      }
      PhxUtils::DmdBus_waitSecDly(m_slot, 1.0e-06);

      testID = 50000;
      // read history ram and compare important fields vs. expect data.
      numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
      if (n_board_chnl > 48)  {
         numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
      }
      testID = 60000;
      numFail += displayFailSignaturePerChannel(dpin96::Page_Omni_0, brdOffset,
            num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
      if (n_board_chnl > 48)  {
         numFail += displayFailSignaturePerChannel(dpin96::Page_Omni_1, brdOffset,
               num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
      }
   }


   pattern_start_address += m_address_increment;

   if (numFail > 0)  {
      result = CSC::Diag::keCalDiagFail;
   }
   return(result);
}


// The "basic" repeat test.
//##ModelId=4194F3F902A9
CSC::Diag::teDiagResult
CSCMCDramDiag::mc_repeat_test(csc::UINT32 section, int brdOffset, bool load_dram)
{
   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   csc::UINT32 mcSection(0);
   //csc::UINT32 mcPage;
   csc::UINT32 ICpage;
   csc::UINT32 ICsection;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;
   const int mcAllPage      = dpin96::Page_MemCtrl_All;
   // num_cycles should be the sum of the # of vectors, plus the sum total of
   // all repeat counts in the pattern.
   int allPins = pDPIN96->getVPM()->getBoardAll();
   static unsigned int expectFailCount = 0;
   static unsigned int expectCycCount;
   static csc::UINT32 expectLFSR;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;

	char         buf_spe[256] = "";
	sprintf(buf_spe, "MCFPGA simple repeat func test, Asic %d", (int)section);
	//m_DCInterface->m_dlog->DLogSubtitle( buf_spe );

   int num_cycles_to_run = m_num_vectors_functional - 1;

   static int pattern_start_address = m_start_address;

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
      mcSection   = MCFPGA0;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      mcSection   = MCFPGA1;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in mc_repeat_test." << endl;
      break;
   }


   initDpin96Board(brdOffset);

   setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
   // Set SF fail loopback from IC to Omni.
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   setup_history_ram(omniAllPage, brdOffset);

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

   // load vector memory -- 8K+1 vectors, with occasional repeats planted.
   if (load_dram == true)  {
      load_test_pattern3(mcAllPage, pattern_start_address,
         m_num_vectors_functional, expectCycCount, expectFailCount, expectLFSR );
   }
   num_cycles_to_run = expectCycCount - 1;

   // Then do my setups, although some of these may be redundant.
   setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run+1,
      pattern_start_address+(m_num_vectors_functional - 1) );
   // transfer dram to sram (prime)
   prime_from_dram(mcAllPage, pattern_start_address,
   min(m_num_vectors_functional, 2048));

   // Display Omni configuration immediately prior to pattern start.
   // dumpOmniConfig(omniAllPage, brdOffset);

   // PG reset -- write to 1, then write back to zero.
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   PhxUtils::DmdBus_waitMicroSecDly(m_slot, 1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

   // trigger pattern burst
   // pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
   pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), 0);
   // alternate trigger possibilities
   //pDPIN96->writePageDPIN96Reg(pageData, A_SYS_PG_START, 1);
   //pDPIN96->writePageDPIN96Reg(pageData, A_IC_PG_STRT, 1);

   // Wait for pattern run to finish before exiting the
   // program:  this is important if you want to capture
   // a complete signal scan in DSIM.
   numFail += check_pg_busy(dpin96::Page_Omni_0, num_cycles_to_run);
   if (n_board_chnl > 48)  {
      numFail += check_pg_busy(dpin96::Page_Omni_1, 10);
   }
   pRT->w_K2write(omniAllSection, R_OM_PG_STOP, 0x1);
   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_Rev_C)  {
      pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
   }

   unsigned int testID = 0;
   numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
   if (n_board_chnl > 48)  {
      numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
   }
   testID = 10000;
   numFail += displayFailSignature(dpin96::Page_Omni_0, brdOffset,
         num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   if (n_board_chnl > 48)  {
      numFail += displayFailSignature(dpin96::Page_Omni_1, brdOffset,
            num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   }

   // read history ram and compare important fields vs. expect data.

   pattern_start_address += m_address_increment;

   if (numFail > 0)  {
      result = CSC::Diag::keCalDiagFail;
   }
   return(result);
}


// Test multiple repeats.
//##ModelId=4194F3F902B4
CSC::Diag::teDiagResult
CSCMCDramDiag::mc_mult_repeat_test(csc::UINT32 section, int brdOffset, bool load_dram)
{
   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   //csc::UINT32 mcPage;
   csc::UINT32 mcSection(0);
   csc::UINT32 ICpage;
   csc::UINT32 ICsection;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;
   const int mcAllPage      = dpin96::Page_MemCtrl_All;
   // num_cycles should be the sum of the # of vectors, plus the sum total of
   // all repeat counts in the pattern.
   int allPins = pDPIN96->getVPM()->getBoardAll();
   static unsigned int expectFailCount = 0;
   static unsigned int expectCycCount;
   static csc::UINT32 expectLFSR;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;

   // Diag name change, 2005-MAY-15
	char         buf_spe[256];
	sprintf(buf_spe, "MCFPGA Repeat on 1st Vector func test, Asic %u", section);  
	m_DCInterface->m_dlog->DLogSubtitle( buf_spe );

   int num_vectors = m_num_vectors_functional;
   if (num_vectors < 8192)  {
      num_vectors = 8192;
   }
   int num_cycles_to_run = num_vectors - 1;

   static int pattern_start_address = m_start_address;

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
      mcSection   = MCFPGA0;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      mcSection   = MCFPGA1;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in mc_mult_repeat_test." << endl;
      break;
   }


   initDpin96Board(brdOffset);

   setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
   // Set SF fail loopback from IC to Omni.
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   setup_history_ram(omniAllPage, brdOffset);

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

   // load vector memory -- 8K+1 vectors, with occasional repeats planted.
   if (load_dram == true)  {
      load_test_pattern4(mcAllPage, pattern_start_address,
         num_vectors, expectCycCount, expectFailCount, expectLFSR );
   }
   num_cycles_to_run = expectCycCount - 1;

   // Then do my setups, although some of these may be redundant.
   setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run+1,
      pattern_start_address+(num_vectors - 1) );
   // transfer dram to sram (prime)
   prime_from_dram(mcAllPage, pattern_start_address, min(num_vectors, 2048));

   // Display Omni configuration immediately prior to pattern start.
   // dumpOmniConfig(omniAllPage, brdOffset);

   // PG reset -- write to 1, then write back to zero.
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   PhxUtils::DmdBus_waitMicroSecDly(m_slot, 1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

   // trigger pattern burst
   // pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
   pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), 0);
   // alternate trigger possibilities
   //pDPIN96->writePageDPIN96Reg(pageData, A_SYS_PG_START, 1);
   //pDPIN96->writePageDPIN96Reg(pageData, A_IC_PG_STRT, 1);

   // Wait for pattern run to finish before exiting the
   // program:  this is important if you want to capture
   // a complete signal scan in DSIM.
   numFail += check_pg_busy(dpin96::Page_Omni_0, num_cycles_to_run);
   if (n_board_chnl > 48)  {
      numFail += check_pg_busy(dpin96::Page_Omni_1, 10);
   }
   pRT->w_K2write(omniAllSection, R_OM_PG_STOP, 0x1);
   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_Rev_C)  {
      pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
   }

   unsigned int testID = 0;
   numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
   if (n_board_chnl > 48)  {
      numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
   }
   testID = 10000;
   numFail += displayFailSignature(dpin96::Page_Omni_0, brdOffset,
         num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   if (n_board_chnl > 48)  {
      numFail += displayFailSignature(dpin96::Page_Omni_1, brdOffset,
            num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   }

   // read history ram and compare important fields vs. expect data.

   pattern_start_address += m_address_increment;

   if (numFail > 0)  {
      result = CSC::Diag::keCalDiagFail;
   }
   return(result);
}


// Duplicate Charles Ko's test:  Repeat count = DRAM vector address.
//##ModelId=4194F3F902C7
CSC::Diag::teDiagResult
CSCMCDramDiag::mc_progressive_repeat(csc::UINT32 section, int brdOffset, bool load_dram)
{
   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   //csc::UINT32 mcPage;
   csc::UINT32 mcSection(0);
   csc::UINT32 ICpage;
   csc::UINT32 ICsection;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;
   const int mcAllPage      = dpin96::Page_MemCtrl_All;
   // num_cycles should be the sum of the # of vectors, plus the sum total of
   // all repeat counts in the pattern.
   int allPins = pDPIN96->getVPM()->getBoardAll();
   static unsigned int expectFailCount = 0;
   static unsigned int expectCycCount;
   static csc::UINT32 expectLFSR;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;

	char         buf_spe[256];
	sprintf(buf_spe, "MCFPGA Progressive repeat func test, Asic %u", section); 
	//m_DCInterface->m_dlog->DLogSubtitle( buf_spe );

   int num_vectors = m_num_vectors_functional;
   int num_cycles_to_run = num_vectors - 1;

   static int pattern_start_address = m_start_address;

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
      mcSection   = MCFPGA0;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      mcSection   = MCFPGA1;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in mc_progressive_repeat." << endl; break;
   }


   initDpin96Board(brdOffset);

   setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
   // Set SF fail loopback from IC to Omni.
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   setup_history_ram(omniAllPage, brdOffset);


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

   // load vector memory -- 8K+1 vectors, with occasional repeats planted.
   if (load_dram == true)  {
      load_test_pattern_progressive_rpt(mcAllPage, pattern_start_address,
         num_vectors, expectCycCount, expectFailCount, expectLFSR );
   }
   num_cycles_to_run = expectCycCount - 1;

   // Then do my setups, although some of these may be redundant.
   setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run+1,
      pattern_start_address+(num_vectors - 1) );
   // transfer dram to sram (prime)
   prime_from_dram(mcAllPage, pattern_start_address, min(num_vectors, 2048));

   // PG reset -- write to 1, then write back to zero.
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   PhxUtils::DmdBus_waitMicroSecDly(m_slot, 1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

   // trigger pattern burst
   pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), 0);

   // Wait for pattern run to finish before exiting the
   // program:  this is important if you want to capture
   // a complete signal scan in DSIM.
   numFail += check_pg_busy(dpin96::Page_Omni_0, num_cycles_to_run);
      numFail += check_pg_busy(dpin96::Page_Omni_1, 10);
   pRT->w_K2write(omniAllSection, R_OM_PG_STOP, 0x1);
   if (getFirmwareLevel() == CSCMCDramDiag::keDpin96_Rev_C)  {
      pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
   }
   unsigned int testID = 0;
   numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
   numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
   testID = 10000;
   numFail += displayFailSignature(dpin96::Page_Omni_0, brdOffset,
         num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   numFail += displayFailSignature(dpin96::Page_Omni_1, brdOffset,
         num_cycles_to_run+1, expectFailCount, expectLFSR, testID);

   // read history ram and compare important fields vs. expect data.

   pattern_start_address += m_address_increment;

   if (numFail > 0)  {
      result = CSC::Diag::keCalDiagFail;
   }
   return(result);
}

CSC::Diag::teDiagResult
CSCMCDramDiag::mc_fail_last_vec(csc::UINT32 section, int brdOffset, bool load_dram)
{
   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   csc::UINT32 ICsection;
   //csc::UINT32 mcPage;
   csc::UINT32 mcSection(0);
   csc::UINT32 ICpage;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;
   const int mcAllPage      = dpin96::Page_MemCtrl_All;
   // num_cycles should be the sum of the # of vectors, plus the sum total of
   // all repeat counts in the pattern.
   int allPins = pDPIN96->getVPM()->getBoardAll();
   static unsigned int expectFailCount;
   csc::UINT32 expectLFSR;
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;

	char         buf_spe[256];
	sprintf(buf_spe, "MCFPGA Fail on Last Vector diag, Asic %u", section);  
	//m_DCInterface->m_dlog->DLogSubtitle( buf_spe );
   int num_cycles_to_run = m_num_vectors_functional ;

   static int pattern_start_address = m_start_address;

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
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      mcSection   = section;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in " << __func__ << endl;
      break;
   }

   initDpin96Board(brdOffset);

   setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
   // Set SF fail loopback from IC to Omni.
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   // Then do my setups, although some of these may be redundant.
   setup_uram_alternate(omniAllPage,
      pattern_start_address, num_cycles_to_run+1,
      pattern_start_address+(m_num_vectors_functional - 0) );
   setup_history_ram(omniAllPage, brdOffset);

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
   load_test_pattern_fail_last_vec(mcAllPage, pattern_start_address,
      m_num_vectors_functional, expectFailCount, expectLFSR, load_dram );

   // transfer dram to sram (prime)
   prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address, min(m_num_vectors_functional, 2048));
   prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address, min(m_num_vectors_functional, 2048));

   // Display Omni configuration immediately prior to pattern start.
   // dumpOmniConfig(omniPage, brdOffset);

   // PG reset -- write to 1, then write back to zero.
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   PhxUtils::DmdBus_waitMicroSecDly(m_slot, 1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

   // trigger pattern burst
   // pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
   pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);
   // alternate trigger possibilities
   //pDPIN96->writePageDPIN96Reg(pageData, A_SYS_PG_START, 1);
   //pDPIN96->writePageDPIN96Reg(pageData, A_IC_PG_STRT, 1);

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
   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
      pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
      break;
   case CSCMCDramDiag::keDpin96_VMC:
      // disable run mode
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);
      break;
   default:
      break;
   }
   PhxUtils::DmdBus_waitSecDly(m_slot, 1.0e-06);
   unsigned int testID = 0;
   numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
   if (n_board_chnl > 48)  {
      numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
   }
   testID = 10000;
   numFail += displayFailSignature(dpin96::Page_Omni_0, brdOffset,
         num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   if (n_board_chnl > 48)  {
      numFail += displayFailSignature(dpin96::Page_Omni_1, brdOffset,
            num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
   }

   // read history ram and compare important fields vs. expect data.

   pattern_start_address += m_address_increment;

   if (numFail > 0)  {
      result = CSC::Diag::keCalDiagFail;
   }
   return(result);
}


CSC::Diag::teDiagResult
CSCMCDramDiag::mc_fail_per_channel(csc::UINT32 section, int brdOffset, bool load_dram)
{
   //csc::UINT32 omniPage;
   //csc::UINT32 omniSection;
   csc::UINT32 ICsection;
   //csc::UINT32 mcPage;
   csc::UINT32 mcSection(0);
   csc::UINT32 ICpage;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;
   // num_cycles should be the sum of the # of vectors, plus the sum total of
   // all repeat counts in the pattern.
   int allPins = pDPIN96->getVPM()->getBoardAll();
   static unsigned int expectFailCount[DP96_MAX_PINS];
   csc::UINT32 expectLFSR[DP96_MAX_PINS];
   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;

	char         buf_spe[256];
	sprintf(buf_spe, "MCFPGA Fail per Channel diag, Asic %u", section); 
	//m_DCInterface->m_dlog->DLogSubtitle( buf_spe );
   // Small, fixed # vectors for this diagnostic, because it runs slow.
   int num_vectors = 291;
   int num_cycles_to_run = num_vectors ;

   static int pattern_start_address = m_start_address;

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
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      mcSection   = section;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in " << __func__ << endl;
      break;
   }

   initDpin96Board(brdOffset);

   setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
   // Set SF fail loopback from IC to Omni.
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   // Then do my setups, although some of these may be redundant.
   setup_uram_alternate(omniAllPage,
      pattern_start_address, num_cycles_to_run,
      pattern_start_address+(num_vectors - 1) );
   setup_history_ram(omniAllPage, brdOffset);

   setup_period_ram(omniAllPage);

   setup_tset(omniAllPage, cd_vplist.get());
   setup_fset(omniAllPage, cd_vplist.get());


   // TO DO:
   // Set pin electronics (PATE) driver & comparator levels.
   setup_pe(ICpage, 0);
   setup_pe(ICpage, allPins);

   // In this diag, the LFSR will be seeded & calculated on a per-channel
   // basis, from inside of load_test_pattern_fail_per_channel().
   //pRT->w_rt_LFSR_init(0);

   clear_dram(dpin96::Page_MemCtrl_0,
      pattern_start_address, num_vectors);
   clear_dram(dpin96::Page_MemCtrl_1,
      pattern_start_address, num_vectors);

   // Load vector memory -- both MCFPGA slices.
   load_test_pattern_fail_per_channel(dpin96::Page_MemCtrl_All,
      pattern_start_address, num_vectors,
      expectFailCount, expectLFSR, brdOffset, load_dram );

   // transfer dram to sram (prime)
   prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address, min(num_vectors, 2048));
   prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address, min(num_vectors, 2048));

   // Display Omni configuration immediately prior to pattern start.
   // dumpOmniConfig(omniPage, brdOffset);

   // PG reset -- write to 1, then write back to zero.
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   PhxUtils::DmdBus_waitMicroSecDly(m_slot, 1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

   // trigger pattern burst
   // pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
   pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);
   // alternate trigger possibilities
   //pDPIN96->writePageDPIN96Reg(pageData, A_SYS_PG_START, 1);
   //pDPIN96->writePageDPIN96Reg(pageData, A_IC_PG_STRT, 1);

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
   switch (getFirmwareLevel())  {
   case CSCMCDramDiag::keDpin96_Rev_C:
      pRT->w_K2write(mcSection, R_MC_CACHE_PIPE_CONTROL, 0x4);
      break;
   case CSCMCDramDiag::keDpin96_VMC:
      // disable run mode
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
      pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);
      break;
   default:
      break;
   }
   PhxUtils::DmdBus_waitSecDly(m_slot, 1.0e-06);
   unsigned int testID = 0;
   numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
   if (n_board_chnl > 48)  {
      numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
   }
   testID = 10000;
   numFail += displayFailSignaturePerChannel(dpin96::Page_Omni_0, brdOffset,
         num_cycles_to_run, expectFailCount, expectLFSR, testID);
   if (n_board_chnl > 48)  {
      numFail += displayFailSignaturePerChannel(dpin96::Page_Omni_1, brdOffset,
            num_cycles_to_run, expectFailCount, expectLFSR, testID);
   }

   // read history ram and compare important fields vs. expect data.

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
   CSC::Diag::teDiagResult result(keCalDiagPass);

   stringstream sout;

   // Get the 0 based slot numbers
   slot = 0;

   try  {
      //
      // Create diag class instance here.
      //
      CSCMCDramDiag *myDiag = new CSCMCDramDiag(config, slot);

      sout << "Calling MCDramDiag_init for slot  (" << slot << ")" << endl;
      m_DCInterface->LogMessage(1,sout);
      myDiag->MCDramDiag_init(slot, 0);    // 0 = slice



      //
      // Run the test (task) here.
      //
      int brdOffset = myDiag->getBoardOffset();
      //result = myDiag->mc_basic_pattern_burst(MCFPGA0, brdOffset, true);
      //result = myDiag->mc_repeat_test(MCFPGA0, brdOffset, true);
      //result = myDiag->mc_mult_repeat_test(MCFPGA0, brdOffset, true);
      //result = myDiag->mc_progressive_repeat(MCFPGA0, brdOffset, true);
      //result = myDiag->mc_progressive2(MCFPGA0, brdOffset, true);
      result = myDiag->mc_branch_test(MCFPGA0, brdOffset, true);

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


   if (result == CSC::Diag::keCalDiagFail)  {
      sout << endl << " *FAIL* " << endl;
   }
   else  {
      sout << endl << "  PASS  " << endl;
   }
   m_DCInterface->LogMessage(1,sout);


   config.clear();


}
#endif


// Added by Ben White, 2005-APR-26
// This will embed a version string in the compiled code.
#if defined(DPIN96_REV_B)
std::string CSCMCDramDiag::m_boardVers = "Diags library compiled for DPIN96_REV_B";
#endif

#if defined(DPIN96_REV_C)
std::string CSCMCDramDiag::m_boardVers = "Diags library compiled for DPIN96_REV_C";
#endif

#if 0 & defined(DEBUG_MODE)
std::string CSCMCDramDiag::m_buildFlavor = "Diags library compiled for FLAVOR=debug";
#endif

#if defined(RELEASE_MODE)
std::string CSCMCDramDiag::m_buildFlavor = "Diags library compiled for FLAVOR=release";
#endif

