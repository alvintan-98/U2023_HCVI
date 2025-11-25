//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDcmDeserDiag.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2008 Credence Systems Corporation
//
// Version: 2.0
// 
// Date:	
// Author:  Cheng-Wei Lee 
//
// Description: This file is used to implement the diagnostic software
//		for DCM deserializer. 
//             
//
// 09/15/08 CWL: Created
//

#include <iostream>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "cd_pg.h"
#include "system/include/diags/dpin96/temp_datalog.h"

#include "DibuTriggerRouter.h"
#include "UtilImpl.h"
#include "CSCDcmDeserDiag.h"
#include "PhxUtils.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

//****************************************************************
//* If you want to enable bus log, you have to enable
//* PCI_BUS_LOG_ENABLE and add a line
//* -l$(LIB_RTOM_BASENAME) to DYNAMIC_LIBS under makefile.
//****************************************************************
#define	PCI_BUS_LOG_ENABLE	0

#define DCM_DESER_ENABLE	1
#define DCM_FIRMWARE_BUG	0

#if (PCI_BUS_LOG_ENABLE)
#include "CSCDirect.h"
#endif



using namespace	std;
using LTXC::Cosmos::MicroSecDelay;

#define NUMBER_OF_VECTOR_RUN	1000
#define NUMBER_OF_DES_CHAN	4

//**************************************************************************
//* If you want to change the testing channels, you should be resposible
//* to put the proper values to the following five lines. You have to 
//* make sure the gap number can keep the same required number of
//* deserialized channels under test. 
//* 
//* Note : The DPIN96 has two sets of Omni and VMC, the maximum number of
//*        channel is 48 instead of 96. 
//**************************************************************************
#define	FIRST_DES_CHAN_DEFINE	5
#define	DES_CHAN_GAP4_DEFINE	7	// 4 DES channels
#define	DES_CHAN_GAP3_DEFINE	15	// 3 DES channels
#define	DES_CHAN_GAP2_DEFINE	25	// 2 DES channels
#define	DES_CHAN_GAP1_DEFINE	45	// 1 DES channels

#define	FIRST_DES_FAULT_DEFINE	100
#define	DES_FAULT_GAP_DEFINE	20
#define NUMBER_OF_FAULTS	36

#define VLC_CACHE_ADDR        	A_VMC_VLC_DIRECT_ACCESS_0
#define CLC_CACHE_ADDR        	A_VMC_CLC_DIRECT_ACCESS_0
#define VMC_CACHE_INCREMENT   	8

const csc::UINT32	DES_CHAN_GAP_DEFINE[4]  = {
						  DES_CHAN_GAP1_DEFINE,
						  DES_CHAN_GAP2_DEFINE,
						  DES_CHAN_GAP3_DEFINE,
						  DES_CHAN_GAP4_DEFINE
						};
const csc::UINT32	SIZE_WRITE_ENABLE	= 0x00000020;
const csc::UINT32	ENDIAN_WRITE_ENABLE	= 0x00000080;
const csc::UINT32	BIG_ENDIAN_ENABLE	= 0x00000040;
const csc::UINT32	DES_FLUSH_BIT		= 0x00002000;
const csc::UINT32	DES_RESET_BIT		= 0x00008000;
const csc::UINT32	DES_DIRTY_FLAG_MASK	= 0x000F0000;

const csc::UINT32	CGEN_CSR_SET_MODE_EN	= 0x00000080;
const csc::UINT32	CGEN_CSR_USE_DESER	= 0x00000020;
const csc::UINT32	CGEN_CSR_SOFT_REAET	= 0x00008000;

const csc::UINT32	CGEN_DES_WR_CHAN_EN	= 0x00000080;
const csc::UINT32	CGEN_DES_CHAN_MASK	= 0x0000003F;
const csc::UINT32	CGEN_DES_CHAN_EN	= 0x00000040;
const csc::UINT32	CGEN_DES_WR_C_CHAN_EN	= 0x00008000;
const csc::UINT32	CGEN_DES_C_CHAN_MASK	= 0x00003F00;
const csc::UINT32	CGEN_DES_C_CHAN_EN	= 0x00004000;
const csc::UINT32	CGEN_DES_WR_MODE_EN	= 0x00080000;
const csc::UINT32	CGEN_DES_MODE_MASK	= 0x00070000;
const csc::UINT32	CGEN_DES_RESID_CNT_MASK	= 0x01F00000;

const csc::UINT32	CGEN_DES_CSR_INIT	= 0x00004000;

const unsigned int   	NUM_WORDS_PER_VECT      = 7;
const unsigned int   	NUM_WORDS_PER_CAPTURE   = 3;

static csc::UINT32 test_pattern_vmc_1[] = {
   // STV=1 on all vectors
   // Same STIL tag on each vector
   // Drive Lo, Compare Lo, no repeats.
   //   w0          w1         w2          w3          w4          w5          w6
   0x00020000, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   //                      0x00000001   D64-64 = STV
   //			   0x00000008	D67-67 = DC start
   //			   0x00000010	D68-68 = DC end
   //			   0x00000020	D69-69 = FC start
   //			   0x00000040	D70-70 = FC end
   //                      0x00001F00   D72-76 = opcode
   };

//****************************************************************************
//* This vector samples are used for control channel test only.
//* The control channel is set to channel one for this test.
//* If you want to use some other channel as the control channel, you have
//* to modify the contents of test_pattern_vmc_2.
//****************************************************************************
const unsigned int	DES_CONTROL_CHANNEL        = 1;
const unsigned int	DES_CHAN_GAP_FOR_CNTL_TEST = 1;

static csc::UINT32 test_pattern_vmc_2[] = {
      0x00020000, 0x00000000, 0x00000001, 0x00000000, 0x00000002, 0x00000000,
      0x00000000,
   };

//**************************************************************************
//* Constructer
//**************************************************************************
CSCDcmDeserializeDiag::CSCDcmDeserializeDiag(
   int 		slot,
   CTaskBase *	DCInterface
)
{
   m_slot        = slot;
   m_DCInterface = DCInterface;
   m_maxFailCount = 20;

   pDPIN96 = 0;

   setSlot(slot);
   sout.clear();

   // The initialization has been done in taskDpin96Diag.cpp
   // init(slot, 0);

   m_capMemSTILtag    = new unsigned short[m_MemDepth];
   m_capMemSTILoffset = new unsigned short[m_MemDepth];

} // end CSCDcmDeserializeDiag::CSCDcmDeserializeDiag

//**************************************************************************
//* Destructer
//**************************************************************************
CSCDcmDeserializeDiag::~CSCDcmDeserializeDiag()
{

   if (m_capMemSTILtag != 0)  {
      delete [] m_capMemSTILtag;
      m_capMemSTILtag = 0;
   }

   if (m_capMemSTILoffset != 0)  {
      delete [] m_capMemSTILoffset;
      m_capMemSTILoffset = 0;
   }

   if (pDPIN96 != 0) {
	   delete pDPIN96;
	   pDPIN96 = 0;
   }

} // end CSCDcmDeserializeDiag::~CSCDcmDeserializeDiag

//**************************************************************************
//* Do the initialization
//**************************************************************************
int
CSCDcmDeserializeDiag::init(
   unsigned int 	slot, 
   unsigned int 	slice
)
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
		   if (pDPIN96 == 0)
              pDPIN96 = new CSCDPIN96CardImp(itr->second.get_m_instInfoPtr(), slot, "");
           pDPIN96->disableMultiSite();

           m_MemDepth = pDPIN96->getFeature()->getVectorMemoryDepth();

           pRT = pDPIN96->getKalosRT();
           setSlot(slot);
           setSlice(slice);
           m_boardOffset = itr->second.get_m_sequence();

           /*sout << "Running MCFPGA diags for DPIN96 (slot) (" << slot << ")" << endl;
           m_DCInterface->LogMessage(1,sout);*/

           pRT->w_rt_init_vars();
           /*sout << "n_board_chnl=" << n_board_chnl << " n_omni=" << n_omni 
		<< endl;
           m_DCInterface->LogMessage(1,sout);*/

           chk_pg_1brd_offset_cd_vplist_init(m_boardOffset);

           pDPIN96->readPageDPIN96Reg(dpin96::Page_MemCtrl_0, A_MC_REV, mcRev);
			sprintf(m_speBuf, "--     Firmware Rev 0x%08x", mcRev);   
			//m_DCInterface->m_dlog->DLogSubtitle( m_speBuf );			

           // checkFirmware();

           break;
        }
      }
   }

   // getEnvir();
   std::string m_s_period;
   const char *chTemp = 0;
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





   return 0;

} // end CSCDcmDeserializeDiag::init

//**************************************************************************
//* The entry point from the task
//**************************************************************************
CSC::Diag::teDiagResult 
CSCDcmDeserializeDiag::runTest(csc::UINT32 section, int brdOffset)
{

   //csc::UINT32 	omniPage;
   //csc::UINT32 	omniSection;
   csc::UINT32 	ICsection;
   //csc::UINT32 	mcPage;
   //csc::UINT32 	mcSection;
   csc::UINT32 	ICpage;
   const int 	omniAllPage    = dpin96::Page_Omni_All;
   const int 	omniAllSection = OMNI;
   const int 	mcAllPage      = dpin96::Page_MemCtrl_All;

   int 			   allPins = pDPIN96->getVPM()->getBoardAll();
   unsigned int 	   expectFailCount[48];
   unsigned int 	   expectLFSR[48];
   unsigned int		   width;
   unsigned int		   des_chan_count;
   unsigned int		   chan;
   unsigned int		   i;
   unsigned int		   k;
   unsigned int		   m;
   unsigned int		   dpin16M;
   csc::UINT32	   rev;
   csc::UINT32	   ver;
   csc::UINT32	   build;
   CSCDPIN96Features *     feature;
   CSC::Diag::teDiagResult result  = CSC::Diag::keCalDiagPass;
   csc::UINT32  	   numFail = 0;
   //bool			   pass;
   unsigned int    testID = 10;

   m_start_address          = 0;
   m_num_vectors_functional = NUMBER_OF_VECTOR_RUN;

	//m_DCInterface->m_dlog->DLogSubtitle( "DCM Deserializer Diagnostics" );
	int num_cycles_to_run = m_num_vectors_functional - 1;

   int pattern_start_address = m_start_address;

   setSlice(section - MCFPGA0);
   switch (section)  {
   case MCFPGA0:
   case OMNI0:
      //omniPage    = dpin96::Page_Omni_0;
      //omniSection = OMNI0;
      //mcPage      = dpin96::Page_MemCtrl_0;
      //mcSection   = section;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      //mcSection   = section;
      ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in mc_basic_pattern_burst." << endl;
      break;
   }

   initDpin96Board(brdOffset);

   if (pDPIN96->getFeature()->getVectorMemoryDepth() == VMEM_DEPTH_16MILLION) {
      dpin16M = 1;
   }
   else {
      dpin16M = 0;
   }

   //*********************************************************************
   //* Check the firmware version whether DCM deserializer is supported. *
   //*********************************************************************
   pDPIN96->getMCVersion(0, rev, ver, build);
   if (dpin16M == 0) {
      if ((rev * 10000 + ver * 100 + build) < (5 * 10000 + 3 * 100 + 5)) {
         sout << endl 
	   << "**************************************************************"
	   << endl
	   << "* Warning: The firmware version of VMC must be 5.3.5 and up. "
	   << endl
	   << "*          The current VMC version is " << rev << "."
	   << ver << "." << build << endl
	   << "**************************************************************"
	   << endl << endl;
         m_DCInterface->LogMessage(1,sout);
         //*****************************************************************
         //* We do not stop program here. Users should know what they are 
         //* doing here.
         //*****************************************************************
         //return CSC::Diag::keCalDiagAborted;
      }
   }
   else {
      if ((rev * 10000 + ver * 100 + build) < (4 * 10000 + 6 * 100 + 5)) {
         sout << endl 
	   << "**************************************************************"
	   << endl
	   << "* Warning: The firmware version of VMC must be 4.6.5 and up. "
	   << endl
	   << "*          The current VMC version is " << rev << "."
	   << ver << "." << build << endl
	   << "**************************************************************"
	   << endl << endl;
         m_DCInterface->LogMessage(1,sout);
         //*****************************************************************
         //* We do not stop program here. Users should know what they are 
         //* doing here.
         //*****************************************************************
         //return CSC::Diag::keCalDiagAborted;
      }
   }
   
   setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
   // Set SF fail loopback from IC to Omni.
   pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);

   // Then do my setups, although some of these may be redundant.
   setup_uram(omniAllPage, pattern_start_address, num_cycles_to_run+1,
      pattern_start_address+(m_num_vectors_functional - 1) );
   setup_history_ram(omniAllPage, brdOffset);

   setup_period_ram(omniAllPage);

   setup_tset(omniAllPage, cd_vplist.get(), 0);
   setup_fset(omniAllPage, cd_vplist.get());

   //************************************************************************
   //* Loop from one deserialized channel up to four deserialized channels
   //************************************************************************
   for (k = 0; k < 4; k++) {

      //*************************************************
      //* Calculate number of deserialize channel used. *
      //*************************************************
      for (des_chan_count = 0, chan = FIRST_DES_CHAN_DEFINE;
	   (chan < 48) && (des_chan_count < NUMBER_OF_DES_CHAN);
	   chan += DES_CHAN_GAP_DEFINE[k], des_chan_count++) ;

      //**********************************************************
      //* Test big endian and little endian
      //**********************************************************
      for (unsigned int endian = 0; endian < 2; endian++) {

	 //********************************************************
	 //* Test data capture width of 8, 16 and 32 bits
	 //********************************************************
         for (unsigned int index = 0; index < 3; index++) {
             width = 8 << index;
	     if (index == 1) width += 1;

	     /*sout << endl << endl << "=== DCM Deserializer Test: Capture width "
	          << width <<", "; */
         sout << "Capture width " << width <<", ";
	     if (endian == 1) {
	        sout << "Big endian, "; 
	     }
	     else {
	        sout << "Little endian, "; 
	     }
	     //sout << k + 1 << " Deserialized channel(s) ===" << endl << endl;
         sout << k + 1 << " Deserialized channel(s) ";
         m_DCInterface->m_dlog->DLogSubtitle(sout.str().c_str());
         sout.str("");

#if (PCI_BUS_LOG_ENABLE)
		 // Enable logging, output in file defined from setenv SIM_TRACE_FILE
		 //  To start disabled, use setenv SIM_TRACE_ENABLE 0
		 Core::TesterBusIf().enableLog();
#endif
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

             //***********************************************************
             // There clean up is not necessary, but it is very useful   *
             // for debugging. I can use it to confirm whether the DCM   *
             // capture is working.    				         *
             //***********************************************************
             cleanDcm(mcAllPage);

             load_test_pattern(mcAllPage, pattern_start_address,
                  m_num_vectors_functional, expectFailCount, expectLFSR,
	          des_chan_count, k);

             setup_deep_capture(mcAllPage, pattern_start_address,
      				m_num_vectors_functional);

#	     if (DCM_DESER_ENABLE)
             // Software reset
             dcm_deser_reset(mcAllPage);

             for (i = 0; i < NUMBER_OF_DES_CHAN; i++) {
                if (i < des_chan_count) {
		   // control channel is not used here.
                   setup_deser_chan_mode(mcAllPage, i,
			FIRST_DES_CHAN_DEFINE + (DES_CHAN_GAP_DEFINE[k]*i),
			1000, 0);
	        }
	        else {
            clear_deser_chan_mode(mcAllPage, i);
 	        }
             }

             setup_dcm_deser_size(mcAllPage, width);
             setup_dcm_deser_endian(mcAllPage, endian);

             //*****************************************************
             //* Enable deserializer filter on all 4 channels.	*
             //*****************************************************
             pDPIN96->writePageDPIN96Reg(mcAllPage, A_VMC_DCM_DES_FILTER, 0x0F);

             //*****************************************************************
             //* You must do deserialize init before each burst, otherwise you *
             //* may not see to be captured.				       *
             //*****************************************************************
             pDPIN96->writePageDPIN96Reg(mcAllPage, A_VMC_CGEN_DES_CSR,
					CGEN_DES_CSR_INIT);
#	     endif  // DCM_DESER_ENABLE

             // transfer dram to sram (prime)
             prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address,
				min(m_num_vectors_functional, 2048));
             prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address,
				min(m_num_vectors_functional, 2048));

             // PG reset -- write to 1, then write back to zero.
             pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
             PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1);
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

             // disable run mode
             pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0,A_VMC_VGEN_CSR,
				0x0080);
             pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1,A_VMC_VGEN_CSR,
				0x0080);
             CSCUtilImpl::DMD_wait(1.0e-06);
             
             numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset, testID);
             if (n_board_chnl > 48)  {
                 numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset, testID);
             }
             numFail += displayFailSignature(dpin96::Page_Omni_0, brdOffset,
                                             num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
             if (n_board_chnl > 48)  {
                numFail += displayFailSignature(dpin96::Page_Omni_1, brdOffset,
                                                num_cycles_to_run+1, expectFailCount, expectLFSR, testID);
             }

             if (numFail > 0)  {
	        /*sout << " ==== Vector run failed (" << numFail << "). ====" 
		     << endl;
                m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);*/
                result = CSC::Diag::keCalDiagFail;
	
                // Flush the data
                dcm_deser_flush(mcAllPage);
                //continue commented to avoid different output in different situations
                //continue;
             }

             // read history ram and compare important fields vs. expect data.

             // Flush the data
             dcm_deser_flush(mcAllPage);

	     //pass = true;
 	     sout << "CH[";
	     for (m = 0; m < k + 1; m++) {
	        sout << setw(2) 
		     << DES_CHAN_GAP_DEFINE[k]*m+FIRST_DES_CHAN_DEFINE;
	        if (m != k) sout << ",";
	     }
 	     sout << "] ";/*", capture width " << width << " bits, ";

	     if (endian) {
	        sout << "big endian ";
	     }
	     else {
	        sout << "Little endian ";
	     }*/
         //m_DCInterface->LogMessage(1,sout);
	     if (CompareDcmResult(dpin96::Page_MemCtrl_0, pattern_start_address,
	         m_num_vectors_functional, FIRST_DES_CHAN_DEFINE,
	         DES_CHAN_GAP_DEFINE[k], FIRST_DES_FAULT_DEFINE,
	         DES_FAULT_GAP_DEFINE, width, endian, des_chan_count, testID, sout.str().c_str())==false) {
	        //sout << "FAIL" << endl;
	        //pass   = false;
                result = CSC::Diag::keCalDiagFail;
	     }
             else {
	        //sout << "PASS" << endl;
	     }
         sout.str("");

 	     //sout << endl << "CH[";
         sout << "CH[";
	     for (m = 0; m < k + 1; m++) {
	        sout << setw(2)
		     << DES_CHAN_GAP_DEFINE[k]*m+FIRST_DES_CHAN_DEFINE+48;
	        if (m != k) sout << ",";
	     }
 	     sout << "] ";/*", capture width " << width << " bits, ";
	     if (endian) {
	        sout << "big endian ";
	     }
	     else {
	        sout << "Little endian ";
	     }*/

         //m_DCInterface->LogMessage(1,sout);
	     if (CompareDcmResult(dpin96::Page_MemCtrl_1, pattern_start_address,
	         m_num_vectors_functional, FIRST_DES_CHAN_DEFINE,
	         DES_CHAN_GAP_DEFINE[k], FIRST_DES_FAULT_DEFINE,
	         DES_FAULT_GAP_DEFINE, width, endian, des_chan_count, testID, sout.str().c_str())==false) {
	        //sout << "FAIL" << endl;
	        //pass   = false;
                result = CSC::Diag::keCalDiagFail;
	     }
	     else {
	        //sout << "PASS" << endl;
	     }
         sout.str("");

/*             int ret = m_DCInterface->ReportMsrmntResult(
				(pass == true) ? keTR_PASSED : keTR_FAILED);
             if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
                string str = m_DCInterface->GetName();
                str += " Interrupted by User\n";
                m_DCInterface->Trace( str.c_str(), keDCTRACE_ALL);

                // Put the tester in a safe state and...
                return(result);
             }
*/
			bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
			if (reset_pushed)
			{
				string str ( DiagSupportLib::GetExternalName() );   // base class member func
				str += " Interrupted by User\n";
				m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
				return(result);
			}

#if (PCI_BUS_LOG_ENABLE)
			// Disable logging, output in file defined from setenv SIM_TRACE_FILE
			Core::TesterBusIf().disableLog(); 
#endif
         }  // index
      }	    // endian
   }        // for (k = 0; k < ....

   //**********************************************************************
   //* Testing for DCM deserialize control channel
   //**********************************************************************
   sout << " DCM Deserializer Test for control channel: Capture width 32,"
        << " Big endian, 4 Deserialized channel(s) ";
   m_DCInterface->m_dlog->DLogSubtitle(sout.str().c_str());
   sout.str("");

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

   //***********************************************************
   // There clean up is not necessary, but it is very useful   *
   // for debugging. I can use it to confirm whether the DCM   *
   // capture is working.    				         *
   //***********************************************************
   cleanDcm(mcAllPage);

   load_simple_pattern(mcAllPage, pattern_start_address);

   setup_deep_capture(mcAllPage, pattern_start_address, 1000);

   // Software reset
   dcm_deser_reset(mcAllPage);

   for (i = 0; i < 4; i++) {
      setup_deser_chan_mode(mcAllPage, i,
		FIRST_DES_CHAN_DEFINE + DES_CHAN_GAP_FOR_CNTL_TEST * i,
		DES_CONTROL_CHANNEL, 0);
   }

   //************************************************
   //* 32-bit wide is used
   //************************************************
   setup_dcm_deser_size(mcAllPage, width);

   //************************************************
   //* Big endian
   //************************************************
   setup_dcm_deser_endian(mcAllPage, 1);

   //*****************************************************
   //* Enable deserializer filter on all 4 channels.	*
   //*****************************************************
   pDPIN96->writePageDPIN96Reg(mcAllPage, A_VMC_DCM_DES_FILTER, 0x0F);

   //*****************************************************************
   //* You must do deserialize init before each burst, otherwise you *
   //* may not see to be captured.				       *
   //*****************************************************************
   pDPIN96->writePageDPIN96Reg(mcAllPage, A_VMC_CGEN_DES_CSR, CGEN_DES_CSR_INIT);

   // transfer dram to sram (prime)
   prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address,
		   min(m_num_vectors_functional, 2048));
   prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address,
		   min(m_num_vectors_functional, 2048));

   // PG reset -- write to 1, then write back to zero.
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

   // trigger pattern burst
   pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);

   // Wait for pattern run to finish before exiting the
   // program:  this is important if you want to capture
   // a complete signal scan in DSIM.  
   numFail += check_pg_busy(dpin96::Page_Omni_0, 1000);
   if (n_board_chnl > 48)  {
       numFail += check_pg_busy(dpin96::Page_Omni_1, 1000);
   }
   // Stop the omni pattern burst, and shut down the pipe to cache
   // on MCFPGA.
   pRT->w_K2write(omniAllSection, R_OM_PG_STOP, 0x1);

   // disable run mode
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0,A_VMC_VGEN_CSR, 0x0080);
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1,A_VMC_VGEN_CSR, 0x0080);
   CSCUtilImpl::DMD_wait(1.0e-06);

   // Flush the data
   dcm_deser_flush(mcAllPage);

   //pass = true;
   sout << "CH[";
   for (m = 0; m < 4; m++) {
      sout << setw(2) 
           << FIRST_DES_CHAN_DEFINE + DES_CHAN_GAP_FOR_CNTL_TEST * m;
      if (m != 3) sout << ",";
   }
   sout << "] ";//", capture width 32 bits, big endian : ";
   //m_DCInterface->LogMessage(1,sout);
   if (CompareSimpleResult(dpin96::Page_MemCtrl_0, testID, sout.str().c_str()) == false) {
      //sout << "FAIL" << endl;
      //pass   = false;
      result = CSC::Diag::keCalDiagFail;
   }
   else {
      //sout << "PASS" << endl;
   }

   sout.str("");
   sout << "CH[";
   for (m = 0; m < 4; m++) {
      sout << setw(2)
           << FIRST_DES_CHAN_DEFINE + DES_CHAN_GAP_FOR_CNTL_TEST * m;
      if (m != 3) sout << ",";
   }
   sout << "] ";//", capture width 32 bits, big endian : ";
   //m_DCInterface->LogMessage(1,sout);
   if (CompareSimpleResult(dpin96::Page_MemCtrl_1, testID, sout.str().c_str()) == false) {
      //sout << "FAIL" << endl;
      //pass   = false;
      result = CSC::Diag::keCalDiagFail;
   }
   else {
      //sout << "PASS" << endl;
   }
   sout.str("");

//   m_DCInterface->ReportMsrmntResult(
//			(pass == true) ? keTR_PASSED : keTR_FAILED);
   return(result);

} // end CSCDcmDeserializeDiag::runTest

//**************************************************************************
//* This routine may not be necessary, but I have to reconfirm it.
//**************************************************************************
void
CSCDcmDeserializeDiag::prime_from_dram(csc::UINT32 pageData, csc::UINT32 addr,
			csc::UINT32 count )
{

   assert(pDPIN96 != 0);

   // Disable run mode, in order to write to other VGEN ctrl bits.
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0080);

   // Reset the VMC sequencer
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x8000);
   // Set vector start addr pointer
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_PVC_RUN_PTR, addr);
   // Init the VMC sequencer.  How does this differ from a reset?
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0400);
   CSCUtilImpl::DMD_wait(10.0E-06);
   // set run mode #1 (MCFPGA compatible)
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0081);
   CSCUtilImpl::DMD_wait(10.0E-06);

} // end CSCDcmDeserializeDiag::prime_from_dram

//**************************************************************************
//* This routine is used check Omni page status
//**************************************************************************
int
CSCDcmDeserializeDiag::check_pg_busy(unsigned int pageData, csc::UINT64 timeout)
{

   csc::UINT32  	pgStatus;
   const unsigned int	PG_BUSY = 1;

   if ((n_board_chnl <= 48) && (pageData == dpin96::Page_Omni_1))  {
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
         sleep(26);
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

} // end CSCDcmDeserializeDiag::check_pg_busy


//**************************************************************************
//* This routine is used to dump contents of history RAM. It is useful 
//* to verify whether the inject faults are working.
//**************************************************************************
int
CSCDcmDeserializeDiag::dumpHistoryRAM(csc::UINT32 omniPage, int brdOffset, unsigned int& testID)
{
   csc::UINT32  channelIndex;
   //csc::UINT32  lastChannel;
   bool         pass;
   string       pf_string;
   csc::UINT32  numFail = 0;

   if ((n_board_chnl <= 48) && (omniPage == dpin96::Page_Omni_1))  {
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
   so << "History RAM central data - Omni " << omniPage << " ";//<< endl;

   unsigned int section = pDPIN96->convertPageToSection(omniPage);

   /*sout << showbase << dec;

   sout << setw(4)  << " " << setw(14)  << " HST_DAT4";
   sout << setw(14) <<  " HST_CYC_CNTR" << setw(14) << " Expect";
   sout << setw(14) << " HST_LVM_ADD"   << setw(14) << " HST_LVM_CYC" << endl;*/
   //m_DCInterface->LogMessage(1,sout);
   unsigned int end_addr = pRT->w_K2read(section, R_PG_HST_ADD);
   for (unsigned int i=0; i<end_addr; i++)  {
      int dat4      = pRT->w_K2readOffset(section, R_PG_HST_DAT4, i);
      int cycCnt    = pRT->w_K2readOffset(section, R_PG_HST_CYC_CNTR, i);
      int lvmaddr   = pRT->w_K2readOffset(section, R_PG_HST_LVM_ADD, i);
      int lvmcyc    = pRT->w_K2readOffset(section, R_PG_HST_LVM_CYC, i);
      char buff[256] = "";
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

   }
   int overflow = pRT->w_K2read(section, R_PG_HST_OVER);
   if (overflow != 0)  {
      sout << "PG_HST_OVER indicates history RAM overflow occurred." << endl;
      m_DCInterface->LogMessage(1,sout);
   }

   return(numFail);

} // end CSCDcmDeserializeDiag::dumpHistoryRAM

//**************************************************************************
//* This routine is used to verify whether vecotr run works properly.
//**************************************************************************
int
CSCDcmDeserializeDiag::displayFailSignature(
   csc::UINT32 	   page, 
   int 		   brdOffset,
   int 		   expectCycCount, 
   unsigned int *  expectFailCount, 
   unsigned int *  expectLFSR,
   unsigned int&   testID
)
{
   csc::UINT32     sig;
   csc::UINT32 *   failCountA;
   csc::UINT32 *   failCountB;
   csc::UINT32     channelIndex;
   csc::UINT32     lastChannel(0);
   csc::UINT32     numFail = 0;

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
   so << "Fail Signature & post-run data - Omni " << page << " ";//endl;
   //m_DCInterface->LogMessage(1,sout);

   unsigned int section = pDPIN96->convertPageToSection(page);

   csc_rt::UINT numChannels = cd_vplist.get()[0];
   failCountA = new csc_rt::UINT[numChannels];
   failCountB = new csc_rt::UINT[numChannels];

   //sout << showbase << dec;

   int cycCnt = pRT->w_K2read(section, R_PG_CYC_CNTR);
   bool pass = true;
   pass = m_DCInterface->m_dlog->DLog(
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
   pass = m_DCInterface->m_dlog->DLog(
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
   pass = m_DCInterface->m_dlog->DLog(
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

   pRT->w_rt_tg_get_fcnt(RT_TG_CNT_B, cd_vplist.get(), failCountA, failCountB);

   //int previous_sig = -1;
   //char  buff[256];
   for (unsigned int chan=channelIndex; chan<lastChannel ; chan++)  {
      unsigned sect_chan;

      sect_chan = chan % 48;

      pRT->w_rt_vp_set_vp(chan);
      // sout << getSlotSlice() << " Ch " << setw(2) << chan << "  " ;
      sig       = pRT->w_K2read(section, R_TG_FP_LF_SHFT);
      unsigned int rawfailCount = pRT->w_K2read(section, R_TG_FP_FC_B);
      // Omni fail counters are effectively only 16 bits wide.
      // The 17th bit is an overflow flag??
      rawfailCount = rawfailCount & 0xFFFF;
      /*sout << "  Fcnt B: " << setw(3) << rawfailCount ;
      sout << "  LFSR " << hex << showbase << sig << dec << "  ";
      sprintf(buff, "%s Ch %4d   Fcnt B: %3d  LFSR 0x%04lx",
         getSlotSlice(), chan,  rawfailCount, sig);*/

      pRT->w_rt_vp_set_vp(RT_VP_NULL);
      pass = m_DCInterface->m_dlog->DLog(
		  testID,
		  so.str().c_str(),
		  rawfailCount,
		  expectFailCount[sect_chan],
		  expectFailCount[sect_chan],
		  U_INT,
		  " Fail Count",
		  DiagSupportLib::GetSlotNumber(),
		  chan);
	  
	  pass &= m_DCInterface->m_dlog->DLog(
		  testID + 5,
		  so.str().c_str(),
		  sig,
		  expectLFSR[sect_chan],
		  expectLFSR[sect_chan],
		  U_HEX32,
		  " LFSR",
		  DiagSupportLib::GetSlotNumber(),
		  chan);
	  
	  if(!pass){
		  numFail++;
	  }
	  
	  testID += 10;

      //previous_sig = sig;
   }

   delete [] failCountA;
   delete [] failCountB;

   return(numFail);

} // end CSCDcmDeserializeDiag::displayFailSignature


//**************************************************************************
//* Initialize the DPIN96
//**************************************************************************
void
CSCDcmDeserializeDiag::initDpin96Board(int brdOffset)
{

   /*sout << " begin DPIN96 init " << endl;
   sout << " init this brd as board offset " << brdOffset << endl;
   m_DCInterface->LogMessage(1,sout);*/
   pDPIN96->init(brdOffset);
   pRT->w_rt_vp_init(brdOffset);
   pDPIN96->enableComparator(dpin96::SIG_SysAll);
   // The next line is not needed when Omni internal loopback is used.
   //pDPIN96->driverEnable(dpin96::SIG_SysAll);

   /*sout << " end DPIN96 init " << endl;
   m_DCInterface->LogMessage(1,sout);*/

} // end CSCDcmDeserializeDiag::initDpin96Board

//**************************************************************************
//*
//**************************************************************************
void
CSCDcmDeserializeDiag::setOmniLoopback(RtTgErrLoop mode)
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

} // end CSCDcmDeserializeDiag::setOmniLoopback

//**************************************************************************
//* Program uram
//**************************************************************************
void
CSCDcmDeserializeDiag::setup_uram(
   csc::UINT32 	pageData, 
   int 		startAddr,
   csc::UINT32 	cycCount, 
   csc::UINT32 	stopAddr, 
   bool 	ecr_en
)
{

   char buf[1024];
   const int loadAddr = 0;               // URAM data load address

   pRT->w_rt_asm_init(TRUE);

   sprintf(buf, "0:   lrp=1 ld@boc rpt no_cyc fca_rst fcb_rst");
   pRT->w_rt_asm_uram(buf);

   startAddr |= 0x80000000;

   sprintf(buf, "1:   next if [lv]  lvmstart=%lu lvmcount=%u ",
				(unsigned long) startAddr, cycCount);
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
      m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
   }

   // Set pattern starting location
   pRT->w_K2write(section, R_PG_URAM_ADD, loadAddr);

} // end CSCDcmDeseoializeDiag::setup_uram

//**************************************************************************
//* Prepare history RAM for the next vector run
//**************************************************************************
void
CSCDcmDeserializeDiag::setup_history_ram(csc::UINT32 pageData, int brdOffset)
{

   const int    HISTORY_RAM_DEPTH = S_PG_HST_RAM_ALL;
   unsigned int section           = pDPIN96->convertPageToSection(pageData);
   UINT64       arm_val[1]        = {0xFFFFFFFF};

   // clear history RAM data.  The PG_HST_RAM_ALL register will write
   // to the full width of history RAM at a given address.
   for (int i=0; i<HISTORY_RAM_DEPTH; i++) {
      m_histCycCnt[i] = 0;
   }
   pRT->w_rt_hist_clear(section);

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

} // end CSCDcmDeserializeDiag::setup_history_ram

//**************************************************************************
//* Set up period
//**************************************************************************
void
CSCDcmDeserializeDiag::setup_period_ram(csc::UINT32 pageData)
{
   unsigned int section = pDPIN96->convertPageToSection(pageData);
   unsigned int nPeriod;
   unsigned int nPeriodVerify;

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

   setPeriod(nPeriod);

} // end CSCDcmDeserializeDiag::setup_period_ram

//**************************************************************************
//*
//**************************************************************************
void
CSCDcmDeserializeDiag::setup_tset(
   csc::UINT32 		pageData, 
   csc_rt::UINT *	vplist, 
   unsigned int* 	pMiniCal
)
{
 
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
      t2[i] = 0;           // DH/DL at 0 nsec

      if(pMiniCal && (i >= chnl_first && i <= chnl_last))
      {
          t3[i] =  t2[i] + pulse_width;           // DL 

          //strobe Min - 156ps , Max 925ps
          t4[i] =  t2[i] + pMiniCal[i-chnl_first] + (pulse_width/2);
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

} // end CSCDcmDeserializeDiag::setup_tset

//**************************************************************************
//*
//**************************************************************************
void
CSCDcmDeserializeDiag::setup_fset(csc::UINT32 pageData, csc_rt::UINT *vplist)
{
   int i;

   const int numChannels = vplist[0];
   RtTgFmt  *f1 = new RtTgFmt[numChannels];
   RtTgFmt  *f2 = new RtTgFmt[numChannels];
   RtTgFmt  *f3 = new RtTgFmt[numChannels];
   RtTgFmt  *f4 = new RtTgFmt[numChannels];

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

} // end CSCDcmDeserializeDiag::setup_fset

//**************************************************************************
//* Set up default values for PE
//**************************************************************************
void
CSCDcmDeserializeDiag::setup_pe(csc::UINT32 pageData, csc::UINT32 channels)
{

   const double   range = 8.0;
   const double   vih   = 5.0;
   const double   vil   = 0.0;
   const double   voh   = 3.5;
   const double   vol   = 1.5;

   unsigned int section = pDPIN96->convertPageToSection(pageData);
   int nullPins = dpin96::IC_VPM_SYS_NULL;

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

} // end CSCDcmDeserializeDiag::setup_pe

//**************************************************************************
//* Specify the data collection endian type for DCM
//*
//* Big Endian    : 1
//* Little Endian : 0
//**************************************************************************
void
CSCDcmDeserializeDiag::setup_dcm_deser_endian(
   csc::UINT32 	pageData,
   unsigned int big_endian
)
{

   if (big_endian) {
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_DES_CSR,
				ENDIAN_WRITE_ENABLE | BIG_ENDIAN_ENABLE);
   }
   else {
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_DES_CSR,ENDIAN_WRITE_ENABLE);
   }

} // end CSCDcmDeserializeDiag::setup_dcm_deser_endian

//**************************************************************************
//* The software reset for DCM deserializer
//**************************************************************************
void
CSCDcmDeserializeDiag::dcm_deser_reset(csc::UINT32 pageData)
{

      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_DES_CSR, DES_RESET_BIT);

} // end CSCDcmDeserializeDiag::dcm_deser_reset

//**************************************************************************
//* Flush the DCM deserializer buffer
//**************************************************************************
void
CSCDcmDeserializeDiag::dcm_deser_flush(csc::UINT32 pageData)
{

   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_DES_CSR, DES_FLUSH_BIT);
   CSCUtilImpl::DMD_wait(1.0E-06);
   pDPIN96->writePageDPIN96Reg(pageData, 0x805104, 0x200);

} // end CSCDcmDeserializeDiag::dcm_deser_flush

//**************************************************************************
//* Specify the data width under DCM
//*
//* The valid widthes are 8, 16 and 32 bits
//**************************************************************************
void
CSCDcmDeserializeDiag::setup_dcm_deser_size(
   csc::UINT32 	pageData,
   unsigned int size
)
{

   if (size < 8)  size = 8;
   if (size > 32) size = 32;

   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_DES_CSR,
				((size - 1) | SIZE_WRITE_ENABLE) );


} // end CSCDcmDeserializeDiag::setup_dcm_deser_size

//**************************************************************************
//* Enable DCM deserializer mode of the designated channel
//*
//* If ctrl_chan >= 48, then control channel is NOT used.
//**************************************************************************
void
CSCDcmDeserializeDiag::setup_deser_chan_mode(
   csc::UINT32 	pageData,
   unsigned int deser_chan,
   unsigned int	data_chan,
   unsigned int ctrl_chan,
   unsigned int mode
)
{

   csc::UINT32	data;

   data = (data_chan & CGEN_DES_CHAN_MASK) | CGEN_DES_WR_CHAN_EN |
	  CGEN_DES_WR_MODE_EN | ((mode << 16) & CGEN_DES_MODE_MASK) |
	  CGEN_DES_CHAN_EN;
   if (ctrl_chan < 48) {
      data = data | CGEN_DES_WR_C_CHAN_EN | CGEN_DES_C_CHAN_EN |
	  			((ctrl_chan << 8) & CGEN_DES_C_CHAN_MASK);
   }
   
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_DES0 + (deser_chan * 8),
	  data);

} // end CSCDcmDeserializeDiag::setup_deser_chan_mode

//**************************************************************************
//* Disable DCM deserializer mode of the designated channel
//**************************************************************************
void
CSCDcmDeserializeDiag::clear_deser_chan_mode(
   csc::UINT32 	pageData,
   unsigned int des_chan
)
{

   csc::UINT32	data;

   data = CGEN_DES_WR_CHAN_EN | CGEN_DES_WR_MODE_EN | CGEN_DES_WR_C_CHAN_EN;
   
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_DES0 + (des_chan * 8), data);

} // end CSCDcmDeserializeDiag::clear_deser_chan_mode

//**************************************************************************
//* Set DCM for deserialized data capture
//**************************************************************************
void
CSCDcmDeserializeDiag::setup_deep_capture(
   csc::UINT32 	pageData,
   csc::UINT32 	addr, 
   csc::UINT32 	count
)
{

   // CGEN software reset
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_CSR, CGEN_CSR_SOFT_REAET);
   // set mode 2:  capture all vectors between FC_start and FC_end
   // Turn on deserialize feature
#  if (DCM_DESER_ENABLE)
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_CSR, 
		CGEN_CSR_SET_MODE_EN | CGEN_CSR_USE_DESER | 0x00A2);
#  else
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_CSR, 
		CGEN_CSR_SET_MODE_EN | 0x00A2);
#  endif  // DCM_DESER_ENABLE

   // Set capture load ptr to 0 (start of capture ram).
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CSC_PTR, 0x0000);

   // Tag capture all
   set_vector_tag(pageData, addr, 0, 0, 1);
   set_vector_tag(pageData, addr, count, 0, 0);

   // This is the temp fix for firmware, we may take that away later.
#  if ((!DCM_DESER_ENABLE) && (!DCM_FIRMWARE_BUG))
   pDPIN96->writePageDPIN96Reg(pageData, 0x805200, 0xC0 ); // CWLEE without serdes
// pDPIN96->writePageDPIN96Reg(pageData, 0x805200, 0xE0 ); // CWLEE with serdes
   pDPIN96->writePageDPIN96Reg(pageData, 0x805230, 0x8191); // CWLEE
#  endif

} // end CSCDcmDeserializeDiag::setup_deep_capture

//**************************************************************************
//*
//**************************************************************************
int
CSCDcmDeserializeDiag::check_bi_fifo_busy(unsigned int timeout)
{

   csc::UINT32  		fifoDepth;
   const unsigned int         	MAX_DEPTH = 1;

   CSCMessageDriverInterface *	p_msgDvr  =
				CSCMessageDriverInterface::getInstance();
   CSCTesterMode  *		tmode     = CSCTesterMode::getInstance();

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
      CSCUtilImpl::DMD_wait(10.0E-06);
      timeout--;
   }
   // sout << endl;

   if (timeout == 0)  {
      cerr << "Warning:  timeout occurred in check_bi_fifo_busy()!" << endl;
      return (-1);
   }

   return(0);

} // end CSCDcmDeserializeDiag::check_bi_fifo_busy

//**************************************************************************
//*
//**************************************************************************
void
CSCDcmDeserializeDiag::setPeriod(unsigned int p)
{

   m_period = p;

} // end CSCDcmDeserializeDiag::setPeriod


//**************************************************************************
//*
//**************************************************************************
unsigned int
CSCDcmDeserializeDiag::getPeriod(unsigned int& per)
{
   per = m_period;
   return per;
} // end CSCDcmDeserializeDiag::getPeriod

//**************************************************************************
//*
//**************************************************************************
double
CSCDcmDeserializeDiag::getPeriod(double& per)
{
   per = (double) (m_period * (double) RtActivePeriod::Instance()->getActivePeriodLSB());
   return( per );
} // end CSCDcmDeserializeDiag::getPeriod

//**************************************************************************
//* Check data loading status of vector RAM
//**************************************************************************
bool
CSCDcmDeserializeDiag::check_VLD_busy(unsigned int page,
				      unsigned int csr_timeout)
{
   unsigned int singlePage;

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

   return(false);

} // end CSCDcmDeserializeDiag::check_VLD_busy

//**************************************************************************
//* 
//**************************************************************************
void
CSCDcmDeserializeDiag::mc_init(csc::UINT32 pageData)
{

    /*sout << "Now doing MC init for VMC " << endl;
    m_DCInterface->LogMessage(1,sout);*/
    // Andy says that VMC_RST is currently a no-op.  2006-FEB-03.
    pDPIN96->writePageDPIN96Reg(pageData, A_VMC_RST, 1);

   // do not poll MC_DM_STAT, just wait 10 usec, per Dennis Meyer, 2005-04-27
   CSCUtilImpl::DMD_wait(10.0E-06);

} // end CSCDcmDeserializeDiag::mc_init

//**************************************************************************
//* Tag the vectors for capture
//*
//* type  : 0  ==> capture all
//*         1  ==> capture fail
//* start : 0 ==> capture end
//*         1 ==> capture begin
//**************************************************************************
void
CSCDcmDeserializeDiag::set_vector_tag(
   csc::UINT32 		pageData,
   csc::UINT32 	start_addr, 
   csc::UINT32 	count,
   csc::UINT32 	type,
   csc::UINT32 	start
)
{

   csc::UINT32 		data0;
   csc::UINT32 		data1;
   csc::UINT32 	vlcAddr;

   // set auto-fetch & flush
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x0083);

   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, (start_addr + count));
   check_VLD_busy(pageData);
 
   vlcAddr = VLC_CACHE_ADDR + (2 * VMC_CACHE_INCREMENT);
   pDPIN96->readPageDPIN96Reg(dpin96::Page_MemCtrl_0, vlcAddr, data0);
   pDPIN96->readPageDPIN96Reg(dpin96::Page_MemCtrl_1, vlcAddr, data1);

   if (type == 0) { // capture all
      if (start) {  // capture begine
          data0 |= 0x08;
          data1 |= 0x08;
      }
      else {	    // capture end
          data0 |= 0x010;
          data1 |= 0x010;
      }
   }
   else {           // capture fail
      if (start) {  // capture begine
          data0 |= 0x020;
          data1 |= 0x020;
      }
      else {	    // capture end
          data0 |= 0x040;
          data1 |= 0x040;
      }
   }

   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, vlcAddr, data0);
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, vlcAddr, data1);

   // Flush once after last write.
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x200);
   check_VLD_busy(pageData);

} // end CSCDcmDeserializeDiag::set_vector_tag

//**************************************************************************
//* Inject the faults to the loaded vecotr memory. 
//**************************************************************************
void
CSCDcmDeserializeDiag::inject_fail_data(
   csc::UINT32 		pageData,
   csc::UINT32	start_addr,
   csc::UINT32	count,
   csc::UINT32	start_chan,
   csc::UINT32	chan_gap,
   csc::UINT32	first_fault_cycle,
   csc::UINT32	fault_gap,
   unsigned int * 	expectFailCount,
   unsigned int * 	expectLFSR,
   unsigned int		des_chan_count
)
{

   unsigned int		i;
   unsigned int		j;
   unsigned int		k;
   csc::UINT32	chan;
   csc::UINT32	fault;
   csc::UINT32	data[7];
   csc::UINT32	vlcAddr;
   unsigned int 	numbits        = count + 100;
   csc_rt::RT_BIT *	bitStream[48];
   int failCycle = 0;

   for (i = 0; i < 48; i++) {
      expectLFSR[i]      = 0;
      expectFailCount[i] = 0;
      bitStream[i] = new csc_rt::RT_BIT[numbits];
      for (j = 0; j < numbits; j++)  {
         bitStream[i][j] = 0;
      }
   }

   //***************************************************
   //* Inject 36 faults to the existing pattern data
   //***************************************************
   for (i = 1; i <= NUMBER_OF_FAULTS; i++)  {
      unsigned int foffset;
      unsigned int faddr;
      unsigned int n;
      unsigned int m;

      for (j = 0; j < 7; j++) {
         data[j] = test_pattern_vmc_1[j];
      }

      foffset = first_fault_cycle + (i - 1) * fault_gap;

      // absolute addr of fail vector
      faddr  = foffset + start_addr;
      if (foffset > count)  {
         break;
      }

      //***************************************************************
      //* The first few faults will only go to selected deserialed 
      //* channels, otherwise the faults will apply to all the 
      //* deserialized channels.
      //***************************************************************
      if (i > des_chan_count)   n = des_chan_count;
      else			n = i;

      for (m=0, chan=start_chan; (chan < 48)&&(m < n); chan += chan_gap,m++) {
         j       = chan / 32 + 4;
         k       = chan % 32;
         fault   = 0x01 << k;
         data[j] = data[j] | fault;
         bitStream[chan][foffset] = 1;
         expectFailCount[chan]++;
      }

      m_histCycCnt[failCycle] = foffset;
      failCycle++;

      // Set DRAM start address & flush to DRAM
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, faddr);
      check_VLD_busy(pageData);

      for (j = 0; j < 7; j++)  {
         vlcAddr = A_VMC_VLC_DIRECT_ACCESS_0 + (j * 8);
         pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, data[j]);
      }

      // Flush once after last write.
      pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x200);
      check_VLD_busy(pageData);
   }

   //******************************************************
   //* Calculate the expected LFSR
   //******************************************************
   for (i = 0; i < 48; i++) {
      pRT->w_rt_LFSR_init(0);
      expectLFSR[i] = pRT->w_rt_LFSR_calc((csc_rt::UINT) count, bitStream[i]);
      delete [] bitStream[i];
   }

   /*sout << "Planted failing vectors." << endl;
   m_DCInterface->LogMessage(1,sout);*/
   m_DCInterface->CheckState();

}  // end CSCDcmDeserializeDiag::inject_fail_data

//**************************************************************************
//* Get data from capture memory and compare with the expected data
//* This is used for control channel test only.
//**************************************************************************
bool
CSCDcmDeserializeDiag::CompareSimpleResult(csc::UINT32	pageData, unsigned int& testID, const char * comment)
{

   bool		 	status = true;
   csc::UINT32 	m;

   csc::UINT32 	data1[16];
   csc::UINT32 	data2[16] = {
		0x00000888, 0x00000444, 0x00000222, 0x00000111,
		0x88888000, 0x44444000, 0x22222000, 0x11111000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000
	     };

   // Reset CLC
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CLC_CSR, 0x8000);
   // set auto-fetch & flush
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CLC_CSR, 0x0083);
   // set vector start addr
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CLC_PTR, 0);
   // Set Auto increment
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CLC_AUTO_INC, 0x010);

   for (unsigned int j = 0; j < 16; j++) {
       pDPIN96->readPageDPIN96Reg(pageData, A_VMC_CLC_DIRECT_ACCESS_0, data1[j]);
   }

   //***********************************************************************
   //* We only display data once the memory comparison fail
   //***********************************************************************
   if (memcmp(data1, data2, 16) != 0) {
      sout << endl;
      sout << " Address    Reading      Expectation" << endl;
      sout << "========== ==========    ===========" << endl;
      m = 0;
      for (csc::UINT32 a = 0; a <= 4; a++) {
         for (csc::UINT32 b = 0; b < 4; b++) {
            if(a*b > m_maxFailCount){
                break;
            }
            if (b == 0) {
	       sout << hex << setw(10) << a << " ";
            }
            else {
	       sout << "           ";
            }
            sout << hex << setw(10) << data1[m] << "    ";
            sout << hex << setw(10) << data2[m] << endl;

            m++;
            m_DCInterface->LogMessage(1,sout);
         }
      }
      status = false;
   }
   m_DCInterface->m_dlog->DLog(testID,comment,status,true,true,U_INT," Compare Simple Result",DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   if(!status){
      m_DCInterface->LogMessage(1,sout);
   }

   testID += 10;

   return (status);

} // end CSCDcmDeserializeDiag::CompareSimpleResult
 
//**************************************************************************
//* Get data from capture memory and compare with the expected data
//**************************************************************************
bool
CSCDcmDeserializeDiag::CompareDcmResult(
   csc::UINT32 		pageData,
   csc::UINT32 		start_addr, 
   csc::UINT32 		count,
   csc::UINT32	start_chan,
   csc::UINT32	chan_gap,
   csc::UINT32	first_fault_cycle,
   csc::UINT32	fault_gap,
   csc::UINT32	width,
   bool			big_endian,
   unsigned int		des_chan,
   unsigned int		&testID,
   const char *     comment
)
{

   bool			status = true;
   csc::UINT32 *	data1;
   csc::UINT32 *	data2;
   csc::UINT32	start;
   csc::UINT32	end;
   csc::UINT32 	m;
   csc::UINT32 	n;
   csc::UINT32 	cycle;
   csc::UINT32	index;
   csc::UINT32	shift;
   csc::UINT32	bit;

   data1 = new csc::UINT32[(NUMBER_OF_VECTOR_RUN / width + 1) * des_chan];
   data2 = new csc::UINT32[(NUMBER_OF_VECTOR_RUN / width + 1) * des_chan];

   memset(data1, 0,
	(NUMBER_OF_VECTOR_RUN / width + 1) * des_chan * sizeof(csc::UINT32));

   start = first_fault_cycle / width;
   end   = (first_fault_cycle + fault_gap * NUMBER_OF_FAULTS) / width;
   
   index = 0;
   cycle = first_fault_cycle;
   n     = cycle / width;

   if (big_endian) {
      bit = 0x01 << (width - 1);
   }
   else {
      bit = 0x01;
   }

   for (csc::UINT32 i = 0; i < NUMBER_OF_FAULTS; i++) {
      m = cycle / width;
      if (m > n) {
	 n = m;
      }
      shift = cycle % width; 
      if (big_endian) {
         data1[des_chan * n] |= (bit >> shift);
         if (index < des_chan) {
	    if (index >= 1) {
               data1[des_chan * n + 1] |= (bit >> shift);
	    }
	    if (index >= 2) {
               data1[des_chan * n + 2] |= (bit >> shift);
	    }
	    if (index >= 3) {
               data1[des_chan * n + 3] |= (bit >> shift);
	    }
         }
         else {
	    for (unsigned int k = 1; k < des_chan; k++) {
               data1[des_chan * n + k] |= (bit >> shift);
 	    }
         }
      }
      else {
         data1[des_chan * n] |= (bit << shift);
         if (index < des_chan) {
	    if (index >= 1) {
               data1[des_chan * n + 1] |= (bit << shift);
	    }
	    if (index >= 2) {
               data1[des_chan * n + 2] |= (bit << shift);
	    }
	    if (index >= 3) {
               data1[des_chan * n + 3] |= (bit << shift);
	    }
         }
         else {
	    for (unsigned int k = 1; k < des_chan; k++) {
               data1[des_chan * n + k] |= (bit << shift);
 	    }
         }
      }

      cycle += fault_gap;
      index++;
   }

   // Reset CLC
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CLC_CSR, 0x8000);
   // set auto-fetch & flush
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CLC_CSR, 0x0083);
   // set vector start addr
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CLC_PTR, 0);
   // Set Auto increment
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CLC_AUTO_INC, 0x010);

   for (unsigned int j = 0; j < (end - start + 1) * des_chan; j++) {
       pDPIN96->readPageDPIN96Reg(pageData, A_VMC_CLC_DIRECT_ACCESS_0, data2[j]);
   }

   //***********************************************************************
   //* We only display data once the memory comparison fail
   //***********************************************************************
   if (memcmp(data1, data2,
		(end - start + 1) * des_chan * sizeof(csc::UINT32)) != 0) {
      sout << endl;
      sout << " Address    Reading      Expectation" << endl;
      sout << "========== ==========    ===========" << endl;
      m = 0;
      for (csc::UINT32 a = start; a <= end; a++) {
         for (csc::UINT32 b = 0; b < des_chan; b++) {
            if(a*b > m_maxFailCount){
               break;
            }
            if (b == 0) {
	       sout << hex << setw(10) << a << " ";
            }
            else {
	       sout << "           ";
            }
            sout << hex << setw(10) << data2[m] << "    ";
            sout << hex << setw(10) << data1[m] << endl;

            m++;
         }
      }
      
      status = false;
   }   
   m_DCInterface->m_dlog->DLog(testID, comment ,status,true,true,U_INT," Compare Dcm Result",DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   if(!status){
       m_DCInterface->LogMessage(1,sout);
   }
   testID += 10;
   delete [] data1;
   delete [] data2;

   return (status);

} // end CSCDcmDeserializeDiag::CompareDcmResult

//**************************************************************************
//* Loading simple pattern to vector memory for control channel testing
//* All faults injected are hard coded. If you want to change the way to
//* inject faults, you have also modify the comparison patterns in the 
//* function CompareSimpleResult.
//* The hard code pattern may not be a good idea, but all the DCM
//* deserializer mechanism has been verified before control channel test.
//* I only need make a very simple test to verify control channel without
//* considering flexibility.
//**************************************************************************
void
CSCDcmDeserializeDiag::load_simple_pattern(
   csc::UINT32 		pageData,
   csc::UINT32 		start_addr
)
{

   unsigned int		i;
   unsigned int		j;
   unsigned int		word;
   unsigned int		bit;
   unsigned int		chan;
   unsigned int 	vlcAddr;
   csc::UINT32	data[2];
   const unsigned int 	wordsPerVector = NUM_WORDS_PER_VECT;

   mc_init(pageData);

   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x0083);
   // Write 7th word and address incrment automatically
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_AUTO_INC, 0x040);
   // set vector start addr
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, start_addr);
   check_VLD_busy(pageData);

   // write 100 vectors
   for (i = 0; i < 100; i++)  {
      for (j = 0; j < wordsPerVector; j++) {
         vlcAddr = VLC_CACHE_ADDR + (j * VMC_CACHE_INCREMENT);
         pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, test_pattern_vmc_1[j]);
      }
   }

   // write 100 vectors fail on channel 1
   for (i = 0; i < 100; i++)  {
      for (j = 0; j < wordsPerVector; j++) {
         vlcAddr = VLC_CACHE_ADDR + (j * VMC_CACHE_INCREMENT);
         pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, test_pattern_vmc_2[j]);
      }
   }
  
   // write 800 vectors
   for (i = 0; i < 800; i++)  {
      for (j = 0; j < wordsPerVector; j++) {
         vlcAddr = VLC_CACHE_ADDR + (j * VMC_CACHE_INCREMENT);
         pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, test_pattern_vmc_1[j]);
      }
   }

   // Flush once after last write.
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x200);
   check_VLD_busy(pageData);

   // Write word 5 will auto increment address
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_AUTO_INC, 0x020);
   // Inject faults from vectot 120
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, start_addr + 120);
   check_VLD_busy(pageData);

   // Inject 30 fault vectors
   for (i = 0, j = 0; i < 30; i++) {
       data[0] = 0x02; data[1] = 0;
       chan = FIRST_DES_CHAN_DEFINE + DES_CHAN_GAP_FOR_CNTL_TEST * j;
       word = chan / 32;
       bit  = chan % 32;
       data[word] |= (0x01 << bit);
       vlcAddr = VLC_CACHE_ADDR + (4 * VMC_CACHE_INCREMENT);
       pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, data[0]);
       vlcAddr = VLC_CACHE_ADDR + (5 * VMC_CACHE_INCREMENT);
       pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, data[1]);
       j++;
       if (j == 4) j = 0;
   }

   // Flush once after last write.
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x200);
   check_VLD_busy(pageData);

   // This statement must be added to deactivate auto increment.
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_AUTO_INC, 0x00);

} // end CSCDcmDeserializeDiag::load_simple_pattern

//**************************************************************************
//*  Loading pattern to vector memory and inject faults
//**************************************************************************
void
CSCDcmDeserializeDiag::load_test_pattern(
   csc::UINT32 		pageData,
   csc::UINT32 		start_addr, 
   csc::UINT32 		count,
   unsigned int * 	expectFailCount,
   unsigned int * 	expectLFSR,
   unsigned int		des_chan_count,
   unsigned int		des_gap_index
)
{

   unsigned int 	vlcAddr;
   unsigned int 	i;
   unsigned int 	j;
   const unsigned int 	wordsPerVector = NUM_WORDS_PER_VECT;

   /*sout << "Loading " << dec << count << " vectors to DRAM at addr "
        << hex << start_addr << endl;
   m_DCInterface->LogMessage(1,sout);*/

   mc_init(pageData);

   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x0083);
   // Write 7th word and address incrment automatically
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_AUTO_INC, 0x040);
   // set vector start addr
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, start_addr);
   check_VLD_busy(pageData);

   // Load 1 extra vector at the end, to hopefully fix an
   // "X" data problem observed in the DSIM signal scan.
   const int extra=1;

   // Write data to DRAM.
   // First, initialize the entire DRAM area (as specified by count)
   // to the zero (background) pattern.
   // Skip the actual loading of DRAM (which can be slow) if the
   // caller did not request it.
   for (i = 0; i < (count+extra); i++)  {
      for (j = 0; j < wordsPerVector; j++) {
         vlcAddr = VLC_CACHE_ADDR + (j * VMC_CACHE_INCREMENT);
         pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, test_pattern_vmc_1[j]);
      }
   }
   // Flush once after last write.
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x200);
   check_VLD_busy(pageData);

   inject_fail_data(pageData, start_addr, count, FIRST_DES_CHAN_DEFINE,
		DES_CHAN_GAP_DEFINE[des_gap_index], FIRST_DES_FAULT_DEFINE,
		DES_FAULT_GAP_DEFINE, expectFailCount, expectLFSR,
		des_chan_count);

} // end CSCDcmDeserializeDiag::load_test_pattern

//**************************************************************************
//*
//**************************************************************************
unsigned int
CSCDcmDeserializeDiag::getBoardOffset(void)
{

   return(m_boardOffset);

} // end CSCDcmDeserializeDiag::getBoardOffset

//**************************************************************************
//* Initialize the pecified capture memeory space to 0xFFFFFFFF
//**************************************************************************
void
CSCDcmDeserializeDiag::cleanDcm(csc::UINT32 pageData)
{

   unsigned int		offset;
   unsigned int 	vlcAddr;
   unsigned int 	data;
   unsigned int 	i;

   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CLC_CSR, 0x0083);
   // Write 7th word and address incrment automatically
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CLC_AUTO_INC, 0x004);
   // set vector start addr
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CLC_PTR, 0);
   check_VLD_busy(pageData);

   data = 0xFFFFFFFF;
   for (i = 0; i < (500*3); i++)  {
      offset = i % 3;
      vlcAddr = A_VMC_CLC_DIRECT_ACCESS_0 + (offset * 8);
      pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, data);
   }
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CLC_CSR, 0x200);

} // end CSCDcmDeserializeDiag::cleanDcm
