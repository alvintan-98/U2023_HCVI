#pragma once
#if !defined ( __CSCDPIN96DCMXFERDIAG_H___)
#define __CSCDPIN96DCMXFERDIAG_H___

#include <sstream>
//#include <string>
// #include <vector>

#include "DPIN96CardImp.h"
#include <set>
#include <vector>
#include <map>
#include "dcTaskBase.h"

//constant definitions
enum dcmTest {
	WALKING_0S = 0,
	WALKING_1S,
	INCREMENTAL,
};

enum dcmMode {
	DATA_SCRAMBLE = 0,
	RAW_96BIT,
	BITMAP,	//BITMAP bit should go with BYPASS_SCRAM1 bit
	BYPASS_SCRAM0 = 1<<4,
	BYPASS_SCRAM1 = 1<<5
};

enum XferError{
	XFER_PASSED = 0,
	XFER_TIMEOUT,
	XFER_CRC_MISMATCHED,
	XFER_LIMIT_EXCEEDED,
	XFER_FAILED
};

struct TIMEPERF{
	csc::UINT32 DCMWrite_t;
	csc::UINT32 TotalXfer_t;	//time for the whole  Xfer
	csc::UINT32 PCIXfer_sess_t; //time per hardware DMA Xfer each loop
	csc::UINT32 nSession;	//number of session xferred
	csc::UINT32 HostXfer_t;	//time for transfer to the host
	};
namespace CSC {
	namespace Diag {
		namespace Dpin96 {

	class CSCDpin96DCMXferDiag : public CTaskBase
	{

 	public:

    		CSCDpin96DCMXferDiag ();
    		~CSCDpin96DCMXferDiag( );

    		void registerTask();
    		bool init(unsigned int p_slot);

		void setVerbose( unsigned char level );

		void write_DCM_mem( csc::UINT32 startAddr, csc::UINT32 vecCnt,
			csc::UINT32 mc_num, csc::UINT32 *pUserData,
			TIMEPERF* timeTable );

		void create_DCMpattern( csc::UINT32 *patPtr, csc::UINT32 patMode,
			csc::UINT32 vecCnt);

		XferError runDCMXfer( csc::UINT32 dcmXferMode,
			const csc::UINT32 startAddr_in,
			const csc::UINT32 userVecCount_in,
			csc::UINT32 *pData, csc::UINT32 mc_num,
			const csc::UINT32 wordSelect,// only for 32bit mode
			CSC::DMD::CSCCaptureMode filterMode,
			TIMEPERF* timeTable,
			int startLog = 0 );

		int checkPat( csc::UINT32* patPtr,  csc::UINT32 wordSelect,
			csc::UINT32* resPtr, int nVector, csc::UINT32 dcmXferMode,
			csc::UINT32 filterMode, unsigned int startTestID, const char * comment1);

		int  modTest( csc::UINT32* patPtr, csc::UINT32* resPtr,
			csc::UINT32 patMode, //pattern mode
			csc::UINT32 vecCnt,  //number of vector in the DCm to be xferred
			csc::UINT32 startAddr, //DCM start address
			csc::UINT32 dcmXferMode, //DCM transfer mode
			csc::UINT32 mc_num,  //MC#
			csc::UINT32 word_select, //word selector
			CSC::DMD::CSCCaptureMode filterMode,
			TIMEPERF* timeTable,
            unsigned int &startTestID,
            const char * comment);

		int perfTest(csc::UINT32 sizeMax,
			csc::UINT32 interVal, unsigned int &startTestID);
	protected:

   		CSCMessageDriverInterface * m_MsgIf ;
    		csc::UINT32                 p_slot;
		std::stringstream    	    sout;
		csc::teOnlineMode 	m_testerMode;
		CSCDPIN96DCMScramble 	*m_pDCMScramble;
		CSCDPIN96VecBlkTrnsp_RevC *m_pVecBlkTrnsp;
		CSCTHConfigMap *pTHConfig;
		unsigned char 	verboseLvl;
		int runTest();
		int runTask();


   	 	CSCDPIN96CardImp* m_dpin96CardImp;

	};

	} // namespace dibu
    } // namespace Diags
} // namespace CSC

#define PASSTHRU_SCRAMBLER 1	//96bit mode
#define MAX_XFER_LEN  64 * 1024   //in bytes

#define VECTOR_SIZE 3
#define WALKING_1_VECTOR_NUMBER  32  //the length of the total byte must > 128
#define WALKING_0_VECTOR_NUMBER WALKING_1_VECTOR_NUMBER

#define dbgout   if( verboseLvl ) \
			sout

#define DEBUG_ON 1
#define DEBUG_OFF 0

#define DCM_XFERMODE_MASK  0xffffffcc
#define DCM_VECSIZE_MASK   0x3
#define WORD_SELECT_BIT 16
#define SELECT_ENABLE 0x8

#define PLAIN_TITLE 1
#define ENHANCE_TITLE 2
#define FIELD_SIZE 12

#endif // _CSCDPIN96DCMXFERDIAG4_H_
