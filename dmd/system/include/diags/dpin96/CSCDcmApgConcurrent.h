#pragma once
/*
*	Test Module:  CSCDcmApgConcurrent.h
*
*	Description:
*
*	Requirements:
*
*/

#if !defined( __CSC_DCM_APG_CONCUR_TEST_H__ )
#define __CSC_DCM_APG_CONCUR_TEST_H__


#include <string>

#include <vector>
#include<iostream>
#include <sstream>

#include "map"
#include "CSCMCDramDiag.h"
#include "CSCOmniDiag.h"

#include "CSCScramblerFuncTest.h"


#define U32 csc::UINT32
#define U64 csc::UINT64
#define CHAN_PER_LINE 8


#define DIS_EDGE ((RtTgFmt)0x40)


#if defined(DPIN96_REV_B)
   const int NUM_WORDS_PER_VECT    = 6;
#else
   const int NUM_WORDS_PER_VECT    = 7;
   const int NUM_WORDS_PER_CAPTURE = 3;
#endif

/* below are lines copied from DramDiag.cpp    hle 5/9/08   */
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



/* time lapse during pg execution before timeout is trigger */
//#define omni_sleep_interval = ((96 / 8) + 1) * 2;

class CTaskBase;

namespace CSC {
	namespace Diag {

		//class CTaskBase;

		class CSCDcmApgConcurrent  : public CSCDynamicFormatLogic  {

			public:
				CSCDcmApgConcurrent();
				~CSCDcmApgConcurrent();
				teDiagResult Test();

			private:
				int 				m_slot;

				CTaskBase                     	*m_DCInterface;
				CSCOmniDiag 			*m_OmniDiag;
                                DiagDisplayUtil			*m_displayUtil;
     				CSCTHConfigMap                	*pTHConfig;
				CSCMessageDriverInterface     	*m_MsgIf ;
				csc::teOnlineMode 		m_testerMode;
     				CSCDPIN96DCMScramble 		*m_pDCMScramble;
				CSCScramblerFuncTest    	*m_pScramFunc;
				Dpin96::CSCDpin96DCMXferDiag    *m_dp96DcmXfer;

				CSCMCDramDiag			*m_DramDiag;

				CSCMCDcmDiagNew          	*m_DcmDiagNew;

				//CSCDPIN96VecBlkTrnsp     	*m_pVecBlkTrnsp;

				int setup_vp();			// virtual pin mapping sets up
				int setup_uram();		// set up uram

				void timingAndFormats();	// set up timing and format

				bool 	setup_lvm();		// set up logic vector memory (LVM)
				bool 	setup_dcm();		// set up deep capture memory. (DCM)
				bool 	runPatburst();		// main flow of the test
				int 	runTask();		// set up smc task
				void 	registerTask();		// link task to smc tree in either sys/dctaskTree.xml or sys/intDctaskTree.xml
				void 	resrc_init();        	// initialize resources to move dcm data to host
				void 	ApgDiag_cleanup();		// clean up pointer data

				teDiagResult
				apg_concur_burst_test	(	U32 		section,
								int 		brdOffset,
								U32 		strtAdd,
								U32		cycCnt,
								bool 		ecr_en,
                                unsigned int testID,
                                const char* comment);

				void setOmniLoopback 	( 	RtTgErrLoop 	mode 		);

				void setup_uram_concur 	( 	U32 		pageData,
								int 		startAddr,
								U32 		cycCount,
								bool 		ecr_en 		);

                                void setup_history_ram(		U32 		pageData,
								int 		brdOffset	);

				void load_lvm_pattern_bit_walk(	U32 		pageData,
      								U32 		start_addr,
      								U32 		count,
								unsigned int 	*expectFailCount,
      								U32 		*expectLFSR,
								bool 		load_dram 	);

				void load_lvm_quiescent_pattern(U32 		pageData,
      								U32 		start_addr,
      								U32 		count,
								unsigned int 	*expectFailCount,
      								U32 		*expectLFSR,
								bool 		load_dram 	);


				void setup_deep_capture	(	U32 		pageData,
								bool		captFailOnly,
      								U32 		startAdd,
								U32 		vecCnt  	);

				int check_pg_busy	(	unsigned int 	pageData,
								U64 		timeout		);

				int dpin96MemDepthCheck ( );

				bool fpgaRevCheck 	( int memDepthIdx );


				bool scramOutMap1(int m_slot,
								bool		concur_test,
	    			 				U32 		vecCnt,
								U32 		startAdd 	);

				void createScramMapMemDat (	int 		patNumb,
								int 		ofsetNum,
								int 		inWidth,
								U32 		*pData		);

				bool loadFormats	(	int 		testcase,
								U08& 		drv_fmt,
								U08& 		exp_fmt		);

				void genExpTestData 	(	U32 		startAdd,
								U32 		vecCnt,
								bool            concur_test,
								U32 		*pExpect	);

				bool compareTestResult	(	int 		vecCnt,
								U32 		*recvPt,
								U32 		*exPt		);

				void setup_uram_concur1 ( 	U32 		pageData,
								int 		startAddr,
								U32 		cycCount,
								bool 		ecr_en 		);

				void setup_uram_concur2 ( 	U32 		pageData,
								int 		startAddr,
								U32 		cycCount,
								bool 		ecr_en 		);


				void setup_uram_loopCntr ( 	int 		cnt_value,
								int 		loopCnter_id,
								int     	load_instr	);

				void setup_EcrMux	 ( 	int		rows,
								int 		cols,
								int		dat		);

				void  lvm_pattern_concur1(	U32 		pageData,
      								int		start_addr,
      								U32 		count,
								bool 		load_dram 	);

				/*
				void setup_pg_dg_Dword   (	U32 		pageData,
      								int		start_addr,
      								U64 		count         	); */

				void setup_pg_dg_set   (	U32 		pageData,
      								int		start_addr,
      								U64 		count         	);

				void dg_Dword_setup	(	U32 	pageData,
								int 	dg_type         	);

				void dg_ram6_setup	(	U32 	pageData,
								int 	dg_type	         	);

				void enable_concur_counter(	U32 pageData,
								U32 regVal			);


				bool check_concur_counter(	U32 pageData,
								U32 expTagOmniCnt,
								U32 expTagVmcCnt,
								U32 expConcurCnt,
								bool concur_check,
								int diagMsgEna      		);

				void dg_init		(	U32 	pageData,
								int     size	        	);

				int get_brd_offset      (                                       );

		};

	} // name space Diag
} // namespace CSC


#endif // __CSC_DCM_APG_CONCUR_TEST_H__

