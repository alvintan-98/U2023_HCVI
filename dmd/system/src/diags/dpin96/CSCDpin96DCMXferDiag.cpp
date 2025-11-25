
#include <iostream>
#include <string.h>
#include <sstream>
#include <stddef.h>
#include <stdlib.h>
#include <set>
#include <vector>
#include <map>
#include "UtilImpl.h"
#include <string>
#include "CSCDpin96DCMXferDiag.h"


///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

#include "TestIDRegistry_chk.h"

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo
#include "registers/DPIN96.h" // For /vobs/idrivers/XDB/DMD/derived/register/

using namespace std;
using namespace csc;
using namespace CSC::DMD;
using namespace CSC::Diag::Dpin96;
using namespace CSC::Diag;
using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;

static char testTitleStr[]={"TX MODE,WORD #,CAP MODE,TEST PAT,MC NUM,PAT SIZE,TEST TIME,RESULT"};


CSCDpin96DCMXferDiag::CSCDpin96DCMXferDiag()
{
  m_MsgIf	= CSCMessageDriverInterface::getInstance();
	pTHConfig	= CSCTHConfigMap::getInstance();
	//initial the contains object pointer
  m_dpin96CardImp = 0;
  m_pDCMScramble = 0;
  m_pVecBlkTrnsp = 0;
}



CSCDpin96DCMXferDiag::~CSCDpin96DCMXferDiag ( )
{
	if (m_dpin96CardImp) {
		delete m_dpin96CardImp;
		m_dpin96CardImp = 0;
	}
	if( m_pDCMScramble ){
		delete m_pDCMScramble;
		m_pDCMScramble = 0;
	}
	if( m_pVecBlkTrnsp ){
		delete m_pVecBlkTrnsp;
		m_pVecBlkTrnsp = 0;
	}
}

// There are only 2 level of verbose in this object
// on = 1
// off = 0
void
CSCDpin96DCMXferDiag::setVerbose( unsigned char verboseLevel ){
	verboseLvl = verboseLevel;
}

/*
Where startAddr is 	the offset to the DCM start
			pUserData is 	the pointer to the pattern memory you have created
			vecCnt is 		the number of vector you want to write to the DCM
			mc_num is 		the MC number
			timetable is 	a structure for all the performance time. Use zero if you don't want performance time info
*/
void
CSCDpin96DCMXferDiag::write_DCM_mem( UINT32 startAddr, UINT32 vecCnt, UINT32 mc_num,
	UINT32 *pUserData, TIMEPERF *timeTable ){


	struct timeval startTime, stopTime;
	struct timezone startZone, stopZone;
	UINT32 regAddr  = 0x0;
	UINT32 regData  = 0x0;
	UINT32 regPage  = 0x0;
	const UINT32 VMC_CLC_CACHE_SIZE = 3;

		switch( mc_num ){
			case 0:
				regPage = dpin96::Page_MemCtrl_0;
				break;
			case 1:
				regPage = dpin96::Page_MemCtrl_1;
			default:
				break;
		}

		// VMC_VLC_CSR
		regAddr = A_VMC_CLC_CSR;
		regData = dpin96::VMC_AUTO_FETCH_N_FLUSH;
		m_dpin96CardImp->writePageDPIN96Reg( regPage, regAddr, regData );
		//UT_ServicesUtil::writePageReg( regPage, regAddr, regData, pDevDrv);

		// VMC_VLD_PTR
		regAddr = A_VMC_CLC_PTR;
		regData = startAddr;
		m_dpin96CardImp->writePageDPIN96Reg( regPage, regAddr, regData );
		//UT_ServicesUtil::writePageReg( regPage, regAddr, regData, pDevDrv);

		// dummy read
		// wait for VMC_CLC_PTR
		UINT32 dummyData;
		m_dpin96CardImp->readPageDPIN96Reg( regPage, A_VMC_CLC_CSR, dummyData);
		//UT_ServicesUtil::readPageReg( regPage, A_VMC_CLC_CSR, dummyData, pDevDrv);


		UINT32 *pData   = pUserData;
		gettimeofday( &startTime, &startZone );
		for( UINT32 vecIndex=0; vecIndex < vecCnt; vecIndex++ ) {
			regAddr = A_VMC_CLC_DIRECT_ACCESS_0;
			for( UINT32 vecOffset =0; vecOffset < VMC_CLC_CACHE_SIZE; vecOffset++ ) {
				m_dpin96CardImp->writePageDPIN96Reg( regPage, regAddr, *pData );
				regAddr = regAddr + 8;
				pData++;
			}

			if( vecIndex != (vecCnt -1 ) ) {
			// inc vector
				m_dpin96CardImp->writePageDPIN96Reg( regPage, A_VMC_CLC_CSR, dpin96::VMC_INC_PTR_VAL );
				//UT_ServicesUtil::writePageReg( regPage, A_VMC_CLC_CSR, dpin96::VMC_INC_PTR_VAL, pDevDrv );
			}
		}
		if( timeTable ){
			gettimeofday(&stopTime, &stopZone);
			//calculate the time different
			timeTable->DCMWrite_t = ( stopTime.tv_sec - startTime.tv_sec ) * 1000000 +
				( stopTime.tv_usec - startTime.tv_usec );
		}

		// flush the last portion to DRAM
		regAddr = A_VMC_CLC_CSR;
		regData = dpin96::VMC_FLUSH_NOW_VAL;
		m_dpin96CardImp->writePageDPIN96Reg( regPage, regAddr, regData );
		//UT_ServicesUtil::writePageReg( regPage, regAddr, regData, pDevDrv );

		// dummy read
		// wait for VMC_CRLC_CSR flush to dram
		m_dpin96CardImp->readPageDPIN96Reg( regPage, A_VMC_CLC_CSR, dummyData );
		//UT_ServicesUtil::readPageReg( regPage, A_VMC_CLC_CSR, dummyData, pDevDrv);
		m_dpin96CardImp->readPageDPIN96Reg( regPage, A_VMC_CAPTURE_COUNT, dummyData );
}

void
CSCDpin96DCMXferDiag::create_DCMpattern( UINT32 *patPtr,
	UINT32 patMode, UINT32 vecCnt ){

	UINT32 *pTemp = patPtr;
	const csc::UINT32 vecRec = 3;

	UINT32 temp0 = 0x80000000;
	UINT32 temp1 = 0x40000000;
	UINT32 temp2 = 0x20000000;

	if( patMode == INCREMENTAL ){
		temp0 = 1;
		temp1 = 2;
		temp2 = 3;
	}
	for( UINT32 i=0; i < vecCnt; i++ ) {
		for( UINT32 j=0; j < vecRec; j++ ) {
			switch( j ) {
				case 0:
					if( patMode == INCREMENTAL ){
						temp0 += 1;
						*pTemp = temp0;
					}else{
						if (temp0 == 0) {
							temp0 = 0x80000000;
						}
						if( patMode == WALKING_1S ){
							*pTemp = temp0;
						}else{
							*pTemp = ~temp0;
						}
						temp0  = temp0 >> 1;
					}
					break;
				case 1:
					if( patMode == INCREMENTAL ){
						temp1 += 1;
						*pTemp = temp1;
					}else{
						if (temp1 == 0) {
							temp1 = 0x40000000;
						}
						if( patMode == WALKING_1S ){
							*pTemp = temp1;
						}else{
							*pTemp = ~temp1;
						}
						temp1  = temp1 >> 1;
					}
					break;
				case 2:
					if( patMode == INCREMENTAL ){
						temp2 += 1;
						*pTemp = temp2;
					}else{
						if (temp2 == 0x0) {
							temp2 = 0x20000000;
						}
						if( patMode == WALKING_1S ){
							*pTemp = temp2;
						}else{
							*pTemp = ~temp2;
						}
						temp2  = temp2 >> 1 ;
					}
					if( i%3 == 1){
					//every 2nd vector is data tagged
						*pTemp = (*pTemp & ~0x80000003 ) | 0x2;
					}else if ( i%3 == 2){
						//every 3rd vector is failed tagged
						*pTemp = (*pTemp & ~0x80000003 ) | 0x1;
					}else{
						*pTemp = (*pTemp & ~0x80000003 );
					}
			}
			pTemp++;
		}
	}
}

/*
Where dcmXferMode is 			the transfer mode
			startAddr_in is 		the offset from the beginning of the DCM memory
			userVecCount_in  is the number of vector the scrambler of IC will search thru
			pData is 						the pointer of the returned result
			wordSelect select 	which word to transfer out of the 3 word-vector ( ONLY in 32 bit mode "DATA_SCRAMBLE")
			filterMode is 			the filter used during searching
			timetable is 	a 		structure for all the performance time. Use zero if you don't want performance time info
*/
XferError CSCDpin96DCMXferDiag::runDCMXfer( UINT32  dcmXferMode, const csc::UINT32 startAddr_in,
		const csc::UINT32 userVecCount_in,
		csc::UINT32 *pData, UINT32 mc_num,
		const csc::UINT32 wordSelect,
		CSC::DMD::CSCCaptureMode filterMode,
		TIMEPERF *timeTable,
		int startLog ){
	struct timeval startTime_total, stopTime_total;
	struct timeval stopTime_host;
	struct timeval startTime_sess, stopTime_sess;
	struct timezone startZone, stopZone;
	UINT32 FILTER_DATA_TYPE = 0x208000;
	UINT32 wordSel = 0;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(m_dpin96CardImp->getDmdRegBus());
	using namespace DMD_DPIN96::DMD;

	bool fstatus = false;

	if(  m_testerMode == csc::keOnline ){

		switch( filterMode ) {
			case CAPTURE_ALL:
				FILTER_DATA_TYPE = (FILTER_DATA_TYPE & 0xFFFFFFF0 ) | dpin96::VMC_FILTER_ALL;
				break;

			case CAPTURE_TAGGED:
				FILTER_DATA_TYPE = (FILTER_DATA_TYPE & 0xFFFFFFF0 ) | dpin96::VMC_FILTER_TYPE_DATA_ONLY;
				break;

			case CAPTURE_FAILS:
				FILTER_DATA_TYPE = (FILTER_DATA_TYPE & 0xFFFFFFF0 ) | dpin96::VMC_FILTER_TYPE_ERROR_ONLY;
				break;

			case CAPTURE_TAGGED_AND_FAILS:
				break;
		}
		UINT32 TRANSFER_CSR0; /* set the transfer mode */
		m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_DCM_TRANSFER_CSR0, TRANSFER_CSR0 );
		TRANSFER_CSR0 = (TRANSFER_CSR0 & DCM_XFERMODE_MASK) | ( dcmXferMode & ~DCM_XFERMODE_MASK );
		m_dpin96CardImp->writePageDPIN96Reg(  dpin96::Page_IC_0, A_IC_DCM_TRANSFER_CSR0, TRANSFER_CSR0 );

		csc::UINT32 recSizeInWord = 1;
		if((dcmXferMode & DCM_VECSIZE_MASK) == DATA_SCRAMBLE){
			//FOR this mode, only 32bit is mapped from each vector
			recSizeInWord = 1;
		}else if ((dcmXferMode & DCM_VECSIZE_MASK) == BITMAP ){
			//For this mode, only 64bit is mapped from each vector
			recSizeInWord = 2;
		}else{
			//For raw 96 mode, all 96 bit will be mapped
			recSizeInWord = 3;
		}
		if( timeTable ){
			timeTable->nSession = 0;
		}

		fstatus = fstatus || (!m_pDCMScramble->writeDCM_Scram_Source( mc_num));
		gettimeofday( &startTime_total, &startZone );

		//loop to read the hw in max size possible for each loop.
		for(unsigned int curVec(0); curVec < userVecCount_in; ) {

		    m_pVecBlkTrnsp->reset_vmc_dcm_csr();
			m_pVecBlkTrnsp->set_DCM_range_start( startAddr_in + curVec);
			m_pVecBlkTrnsp->set_DCM_range_stop( startAddr_in + userVecCount_in );

			if((dcmXferMode & 0x3 )==DATA_SCRAMBLE){
			//if this is 32 bit mode, look at the byte select parameter
				if( wordSelect != 0x3 ){
					wordSel = (wordSelect | SELECT_ENABLE ) << WORD_SELECT_BIT;
					//merge in the FILTER_DATA_TYPE
					FILTER_DATA_TYPE |= wordSel;
				}else{
					if( startLog ){
						dbgout<<"Invalid word selection";
						LogFail(DiagSupportLib::GetSlotNumber(), TR_NO_INT, 0, DiagSupportLib::GetExternalName(), sout);
					}
					return XFER_FAILED;
				}
			}
			m_pVecBlkTrnsp->set_vmc_dcm_csr( FILTER_DATA_TYPE );

			gettimeofday(&startTime_sess, &startZone);
		    try {
				Cosmos::ArrayOfInt darr((int*)&pData[curVec*recSizeInWord],
										((userVecCount_in-curVec)*recSizeInWord), false);
				reg.dmaRead(DPIN96_IC::IC_DCM_SCRAM_CSR0, darr);
			}
			catch(Cosmos::BaseException &err) {
				if( startLog ){
					dbgout<<"Xfer timeout:"<<err.getErrorData().getDetail();
					LogFail(DiagSupportLib::GetSlotNumber(), TR_NO_INT, 0, DiagSupportLib::GetExternalName(), sout);
				}
				m_pDCMScramble->DCM_Scram_Abort();
				m_pVecBlkTrnsp->setMC_MACRO_Mode(CSCDPIN96VecBlkTrnsp_RevC::KeMC_DPIN96_Macro_Mode_ABC);
				return XFER_TIMEOUT;
			}
			if( timeTable ){
				gettimeofday(&stopTime_sess, &stopZone);
				//calculate the time different
				timeTable->PCIXfer_sess_t += ( stopTime_sess.tv_sec - startTime_sess.tv_sec ) * 1000000 +
					( stopTime_sess.tv_usec - startTime_sess.tv_usec );
				timeTable->nSession += 1;	//for average transfer time calculation
			}
			if( timeTable ){
				gettimeofday(&stopTime_host, &stopZone);
				//calculate the time different
				//use same session start time for reference
				timeTable->HostXfer_t += ( stopTime_host.tv_sec - startTime_sess.tv_sec ) * 1000000 +
					( stopTime_host.tv_usec - startTime_sess.tv_usec );
			}
			//advance the buffer pointers and indexes
			// Determine how much data was read in one DMA burst.
			unsigned int rdSize(reg.read(DPIN96_IC::IC_DCM_SCRAM_CURR_LENGTH)/sizeof(int));
			curVec += (rdSize / recSizeInWord); // Move our vec point to next section.
		} //end of the loop
		if( timeTable ){
			gettimeofday( &stopTime_total, &stopZone );
			timeTable->TotalXfer_t = ( stopTime_total.tv_sec - startTime_total.tv_sec ) * 1000000 +
				( stopTime_total.tv_usec - startTime_total.tv_usec );
		}
		// temp solution
		UINT32 busyData = 0x0;
		fstatus = fstatus || (!m_dpin96CardImp->readPageDPIN96Reg(
			dpin96::Page_IC_0, A_IC_SRDS_BSY ,busyData));
		if( busyData != 0 ){
			if( startLog ){
				dbgout << "before Scram_Abort,  busy bit = " << hex << showbase << busyData ;
				LogFail(DiagSupportLib::GetSlotNumber(), TR_NO_INT, 0, DiagSupportLib::GetExternalName(), sout);
			}
			m_pDCMScramble->DCM_Scram_Abort();
			CSCUtilImpl::DMD_wait(0.001 );
		}
		busyData = 0;
		fstatus = fstatus || (!m_dpin96CardImp->readPageDPIN96Reg(
                                  dpin96::Page_IC_0, A_IC_SRDS_BSY ,busyData));
	}
	if( fstatus ){
		return XFER_FAILED;
	}
	return XFER_PASSED;
}

int CSCDpin96DCMXferDiag::checkPat( UINT32* patPtr, UINT32 wordSelect,
    UINT32* resPtr, int nVector, UINT32 xferMode, UINT32 filterMode,  unsigned int startTestID, const char * comment1){

	UINT32 VECTOR_MAP_SIZE = 0;
	UINT32 wordSel = 0xff;
	UINT32 srcIndex = 0;
	int nvectChk;

    //DLog variables
    unsigned int testID = startTestID;

	if((xferMode & DCM_VECSIZE_MASK) == DATA_SCRAMBLE){
		//FOR this mode, only 32bit is mapped from each vector
		VECTOR_MAP_SIZE = 1;
		wordSel = wordSelect;
	}else if ((xferMode & DCM_VECSIZE_MASK) == BITMAP ){
		//For this mode, only 64bit is mapped from each vector
		VECTOR_MAP_SIZE = 2;
	}else{
		//For raw 96 mode, all 96 bit will be mapped
		VECTOR_MAP_SIZE = 3;
	}
	if( patPtr && resPtr ){
#if 0
		if( nVector * VECTOR_SIZE > MAX_XFER_LEN ){
			dbgout<<"Vector Length "<<hex<<nVector * VECTOR_MAP_SIZE<<", Exceed limit of "<<hex<<MAX_XFER_LEN;
			LogMessage(1,sout);
			return -1;
		}
#endif
		if( filterMode != CAPTURE_ALL ){
			nvectChk = nVector/3;	//we only check 1/3 of the total vector search in DCM
		}else{
			nvectChk = nVector;
		}
		for( int index=0; index < nvectChk ; index++){
			//we have to offset to the right source vector for comparison
			if( filterMode == CAPTURE_FAILS ){
				//index into the failed tagged vector
				srcIndex = index * 3 + 2;
			}else if( filterMode == CAPTURE_TAGGED ){
				//index into the data vector
				srcIndex = index * 3 + 1;
			}else {
				srcIndex = index;
			}
			if(( wordSel == 0 ) || ( wordSel == 0xff )){
			//the scrambler will send in word 0 as
				if( patPtr[srcIndex * VECTOR_SIZE] != resPtr[index*VECTOR_MAP_SIZE] ){
					dbgout<<"Pattern matching failed at 1st location "<<hex<<index<< " " ;
					dbgout<<"expected "<<hex<<patPtr[srcIndex * VECTOR_SIZE]
						<<" got "<<hex<<resPtr[index*VECTOR_MAP_SIZE];
					LogFail(DiagSupportLib::GetSlotNumber(), TR_NO_INT, testID + 1, DiagSupportLib::GetExternalName(), sout);
					return -1;
				}
			}else if((wordSel == 1)||(VECTOR_MAP_SIZE==1)){
				//compare the 2nd word in the original pattern
				if( patPtr[srcIndex * VECTOR_SIZE+1] != resPtr[index*VECTOR_MAP_SIZE] ){
					dbgout<<"Pattern matching failed at 1st location "<<hex<<index<< " " ;
					dbgout<<"expected "<<hex<<patPtr[srcIndex* VECTOR_SIZE+1]
						<<" got "<<resPtr[index*VECTOR_MAP_SIZE];
					LogFail(DiagSupportLib::GetSlotNumber(), TR_NO_INT, testID + 2, DiagSupportLib::GetExternalName(), sout);
					return -1;
				}
			}else if((wordSel == 2)||(VECTOR_MAP_SIZE==1)){
				//compare the 3rd word in the original pattern
				if( patPtr[srcIndex * VECTOR_SIZE+2] != resPtr[index*VECTOR_MAP_SIZE] ){
					dbgout<<"Pattern matching failed at 1st location "<<hex<<index<< " " ;
					dbgout<<"expected "<<hex<<patPtr[srcIndex* VECTOR_SIZE+2]
						<<" got "<<resPtr[index*VECTOR_MAP_SIZE];
					LogFail(DiagSupportLib::GetSlotNumber(), TR_NO_INT, testID + 3, DiagSupportLib::GetExternalName(), sout);
					return -1;
				}
			}


			if(VECTOR_MAP_SIZE >= 2){
				UINT32 tempWord = 0;
				if( VECTOR_MAP_SIZE == 2){
					tempWord = (patPtr[srcIndex* VECTOR_SIZE +1]>>16)|(patPtr[srcIndex* VECTOR_SIZE+2]<<16);
				}else{
					tempWord = patPtr[srcIndex * VECTOR_SIZE +1];
				}


				//compare the 2nd byte
				if( tempWord != resPtr[index*VECTOR_MAP_SIZE + 1]){
					dbgout<<"Pattern matching failed at 2nd location 0x"<<hex<<index<< " " ;
					dbgout<<"expected "<<hex<<tempWord
						<<" got "<<hex<<resPtr[index *VECTOR_MAP_SIZE + 1];
					LogFail(DiagSupportLib::GetSlotNumber(), TR_NO_INT, testID + 4, DiagSupportLib::GetExternalName(), sout);

					//for( int j=index-1; j<index+4;j++){
						//dbgout<<hex<<resPtr[j*VECTOR_MAP_SIZE]<<" "<<resPtr[j*VECTOR_MAP_SIZE+1]<<" "<<resPtr[j*VECTOR_MAP_SIZE+2]<<endl;
					//}
					//for( int k=srcIndex-1; k<srcIndex+4; k++){
						//dbgout<<hex<<patPtr[k*VECTOR_MAP_SIZE]<<" "<<patPtr[k*VECTOR_MAP_SIZE+1]<<" "<<patPtr[k*VECTOR_MAP_SIZE+2]<<endl;
					//}
					return -1;
				}
			}
			if(VECTOR_MAP_SIZE == 3){
				//compare the 3rd byte
				if( patPtr[srcIndex * VECTOR_SIZE +2] != resPtr[index*VECTOR_MAP_SIZE + 2]){
					dbgout<<"Pattern matching failed at 3rd location "<<hex<<index<< " " ;
					dbgout<<"expected "<<hex<<patPtr[srcIndex * VECTOR_SIZE +2]
						<<" got "<<hex<<resPtr[index *VECTOR_MAP_SIZE + 2];
					LogFail(DiagSupportLib::GetSlotNumber(), TR_NO_INT, testID + 5, DiagSupportLib::GetExternalName(), sout);
					return -1;
				}
			}
		}
	}else{
		dbgout<<"Invalid pattern buffer";
		LogFail(DiagSupportLib::GetSlotNumber(), TR_NO_INT, testID + 6, DiagSupportLib::GetExternalName(), sout);
		return -1;
	}
    m_dlog->DLog(
        testID,
        comment1,
        1,
        1,
        1,
        U_INT,
        " Passed",
        DiagSupportLib::GetSlotNumber(),
        TR_NO_INT);

	return 0;
}





bool
CSCDpin96DCMXferDiag::init( unsigned int slot)
{
	p_slot   = slot;


        Core::InstrumentInfo const * instInfo(m_MsgIf->getInstInfoObj(slot));
	// create services layer card imp to access the registers.
	m_dpin96CardImp = new CSCDPIN96CardImp(instInfo, p_slot, " ");
	m_pDCMScramble = new CSCDPIN96DCMScramble(instInfo, p_slot);
	m_pVecBlkTrnsp = new CSCDPIN96VecBlkTrnsp_RevC(instInfo, p_slot);

	m_testerMode = pTHConfig->get_THConfigMode();

	if ( m_pVecBlkTrnsp->init()== false) {
		sout<<"m_pVecBlkTrnsp->init failed";
		LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
		return false;
	}

	if ( m_pDCMScramble->init()== false) {
		sout<<"m_pDCMScramble->init failed";
		LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
		return false;
	}
	//set the verbose to off
	verboseLvl = 0;
	return true;
}

#define MAX_PERF_TESTSIZE 1024 * 1024
/*********************************************************
 * Performance test function
 * This will test the speed and the size
 * The Max size is normal the size of the DCM memory
 * interVal is the offset increase to the DCM start each loop
 *********************************************************/
int CSCDpin96DCMXferDiag::perfTest( UINT32 sizeMax, UINT32 interVal, unsigned int &startTestID ){
	int index = 0;
	UINT32 startAddr=0;
	UINT32 vectCnt;
	int result;
	TIMEPERF timeTable;

	UINT32* patPtr = new UINT32 [ 1+ MAX_PERF_TESTSIZE*VECTOR_SIZE];
	UINT32*  resPtr = new UINT32 [ 1+ MAX_PERF_TESTSIZE*VECTOR_SIZE];
	//We are going to use 96bit RAW mode for the test
	//transfer size test
	//transfer size is increase from 1k, 4k, 16k, 128K, 256K, 512K, 1M vector
	UINT32 sizeArray[]={1024, 4*1024, 16*1024, 128*1024, 256*1024, 512*1024,
		MAX_PERF_TESTSIZE, 0};
	//sout<<"board size is 0x"<<hex<<sizeMax<<endl;
	result = 0;
	for( startAddr = 0; (startAddr+MAX_PERF_TESTSIZE) < sizeMax; startAddr += interVal ){
		//we move the test from DCM offset 0 to 15MB/31MB
		index = 0;
		while( sizeArray[index] ){
			vectCnt = sizeArray[index];
			//record the start time
			/*sout<<"Start at vector address 0x"<<hex<<startAddr<<" Trasnfer size is 0x"<<
				vectCnt<<" vectors"<<endl;
			LogMessage(1,sout);*/
			result |= modTest( patPtr, resPtr, INCREMENTAL, vectCnt, startAddr, RAW_96BIT,
                              0, 0, CAPTURE_ALL, &timeTable, startTestID, "" );
			result |= modTest( patPtr, resPtr, INCREMENTAL, vectCnt, startAddr,
                              BITMAP| BYPASS_SCRAM1 | BYPASS_SCRAM0, 0, 0, CAPTURE_ALL, &timeTable, startTestID, "" );
			result |= modTest( patPtr, resPtr, INCREMENTAL, vectCnt, startAddr,
                              DATA_SCRAMBLE | BYPASS_SCRAM0, 0, 0, CAPTURE_ALL, &timeTable, startTestID, "" );
		#if 0
			if( result < 0 ){
				if( patPtr )
					delete []patPtr;
				if( resPtr )
					delete []resPtr;
				return result;
			}
		#endif
			index++;
		}
	}
		delete []patPtr;
		delete []resPtr;
	return result;
}


/*********************************************************
 * This is a standard test module
 * It is design that it is flexible to control
 * all different mode of test on the DCM to Host xfer path
 *********************************************************/
int CSCDpin96DCMXferDiag::modTest( UINT32* patPtr, UINT32* resPtr,
	UINT32 patMode,	//pattern mode
	UINT32 vecCnt,	//number of vector in the DCm to be xferred
	UINT32 startAddr,	//DCM start address
	UINT32 dcmXferMode,	//DCM transfer mode
	UINT32 mc_num,	//MC#
	UINT32 word_select,	//word selector for which word in the 3 word vector to be xferred
	CSC::DMD::CSCCaptureMode filterMode,
	TIMEPERF* timeTable,
    unsigned int &startTestID,
    const char * comment){

	char resultMsg[300];
	char tmpStr[20];
	char *resultPtr;
	int result, res;
    unsigned int testID = startTestID;

	resultPtr = resultMsg;
	memset( resultMsg, 0x20, 300); /* fill the string with space */
	memset( patPtr, 0, MAX_XFER_LEN * sizeof(csc::UINT32));
	memset( resPtr, 0, MAX_XFER_LEN * sizeof(csc::UINT32));
	memset( timeTable, 0, sizeof( TIMEPERF ));
	if((dcmXferMode & 0x3) == DATA_SCRAMBLE ){
		int wordn = word_select;
		if( word_select == 3){
			//if word selected is 3, it is regard as word 2
			wordn = 2;
		}
		memcpy(resultPtr, "SCRAMBLE", strlen("SCRAMBLE"));
		resultPtr += FIELD_SIZE;
		tmpStr[0]=wordn+0x30;
		memcpy(resultPtr, tmpStr, 1 );
	} else if((dcmXferMode & 0x3) == RAW_96BIT ){
		memcpy( resultPtr, "RAW_96BIT", strlen("RAW_96BIT"));
		resultPtr += FIELD_SIZE;
		memcpy(resultPtr, "N/A", strlen("N/A"));
	}else if((dcmXferMode & 0x3) == BITMAP ){
		memcpy( resultPtr, "BITMAP", strlen("BITMAP"));
		resultPtr += FIELD_SIZE;
		memcpy( resultPtr,"N/A", strlen("N/A"));
	}
	resultPtr += FIELD_SIZE;
	if(filterMode == CAPTURE_ALL ){
		memcpy( resultPtr, "ALL", strlen("ALL"));
	}else if(filterMode == CAPTURE_FAILS){
		memcpy( resultPtr, "FAILS", strlen("FAILS"));
	}else if( filterMode == CAPTURE_TAGGED ){
		memcpy( resultPtr, "DATA", strlen("DATA"));
	}
	resultPtr += FIELD_SIZE;
	if( patMode == 0){
		memcpy( resultPtr, "Walk 0", strlen("Walk 0"));
	}else if( patMode == 1){
		memcpy( resultPtr, "Walk 1", strlen("Walk 1"));
	}else{
		memcpy( resultPtr, "Incremental", strlen("Incremental"));
	}
	resultPtr += FIELD_SIZE;
	//prepare the message for output
	tmpStr[0]=mc_num+0x30;
	memcpy(resultPtr, tmpStr, 1);
	resultPtr += FIELD_SIZE;
 	sprintf( tmpStr, "0x%lu", vecCnt * VECTOR_SIZE * sizeof(signed int));
	memcpy(resultPtr, tmpStr, strlen(tmpStr));
	resultPtr += FIELD_SIZE;
	create_DCMpattern( patPtr, patMode, vecCnt );
	write_DCM_mem(startAddr, vecCnt, mc_num, patPtr, timeTable);
	m_pDCMScramble->DCM_Scram_Reset();
	result = runDCMXfer( dcmXferMode, startAddr, vecCnt, resPtr, mc_num,
		word_select, filterMode, timeTable, 1 );
	if( timeTable ){
		float aveSessTime;

		/* only show total time at this time */
		aveSessTime = ((float)timeTable->DCMWrite_t)/1000000;
		sprintf( tmpStr, "%fS", aveSessTime);
		memcpy( resultPtr, tmpStr, strlen(tmpStr));
		resultPtr += FIELD_SIZE;
#if 0
		aveSessTime = timeTable->PCIXfer_sess_t/timeTable->nSession;
		dbgout<<"  "<<timeTable->nSession<<" session is transferred"<<endl;
		dbgout<<dec<<"   Average DMA transfer time = "<<aveSessTime/1000000<<"S "<<
			aveSessTime/1000<<"mS "<<aveSessTime%1000<<"uS"<<endl;
		aveSessTime = timeTable->HostXfer_t/timeTable->nSession;
		dbgout<<"   Average DMA transfer to host time ="<<aveSessTime/1000000<<"S "<<
			aveSessTime/1000<<"mS "<<aveSessTime%1000<<"uS"<<endl;
		aveSessTime = timeTable->TotalXfer_t;
		dbgout<<"   Total transfer time = "<<aveSessTime/1000000<<"S "<<
			aveSessTime/1000<<"mS "<<aveSessTime%1000<<"uS"<<endl;
		aveSessTime = timeTable->DCMWrite_t;
		dbgout<<"   DCM write time = "<<aveSessTime/1000000<<"S "<<
			aveSessTime/1000<<"mS "<<aveSessTime%1000<<"uS"<<endl;
#endif
	}
    // dbgout<<resultMsg;
    // LogMessage(1,sout);
	if( result != XFER_PASSED ){
        m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, testID + 7, "", "XFER_FAILED");
		//sprintf(resultPtr,"XFER_FAILED");
		res = -1;
	}else{
		res = checkPat( patPtr, word_select, resPtr,
			vecCnt, dcmXferMode, filterMode, testID, comment);
		if( res < 0){
			//sprintf(resultPtr,"**MATCH FAILED**");
#ifdef OUT_DEBUG
			for( int i=0; i<128; i+=3){
				if( patPtr[i] == 0){
					break;
				}
				sout<<hex<<patPtr[i]<<" "<<patPtr[i+1]<<" "<<patPtr[i+2]<<endl;
			}
			sout<<"resPtr"<<endl;
			for( int l=0; l<128;){
				if( resPtr[l] == 0){
					break;
				}
				sout<<hex<<resPtr[l];
				l++;
				if(((dcmXferMode & 0x3) == BITMAP)||((dcmXferMode & 0x3) == RAW_96BIT)){
					sout<<" "<<resPtr[l];
					l++;
				}
				if((dcmXferMode & 0x3) == RAW_96BIT ){
					sout<<" "<<resPtr[l];
					l++;
				}
				sout<<endl;
			}
#endif
		}else{
			//sprintf(resultPtr, "PASSED");
		}
	}
	//dbgout<<resultMsg<<endl;
	//LogMessage(1,sout);
    startTestID += 10;
	return res;
	}
int
CSCDpin96DCMXferDiag::runTest ( )
{
	//csc::UINT32   dpin96_Rev;
	csc::UINT32   regData;
	int 	result, maxboardSize;

 	string   brdType;
	string   btype;
	char     slot[5];
	UINT32	*patPtr, *resPtr ;
	TIMEPERF timeList;


	//dpin96_Rev = 0x0;
	regData = 0x0;

	btype = "    ";
	sprintf(slot,   "s%-3u", p_slot);//32_to_64_porting
#if 0
	m_dpin96CardImp->getMCVersion ( 0, rev, ver, build );
	/* check for firmware version support */
	if( m_dpin96CardImp->getVMemDepth()==CSCCardImpBase::VM_32M ){
		/* if it is 32 MB board */
		rev_c = 5;
		ver_c = 3;
		build_c = 3;
	}else{
		rev_c = 4;
		ver_c = 5;
		build_c = 7;
	}
	NoTest = FALSE;
	if( rev < rev_c ){
		NoTest = TRUE;
	}else if(( ver < ver_c )&&( rev == rev_c )){
		NoTest = TRUE;
	}else if(( build < build_c )&&( rev == rev_c )&&( ver == ver_c )){
		NoTest = TRUE;
	}
	if( NoTest == TRUE ){
		sout<<"The VMC version:"<< rev << "." << ver << "." << build
			<< " does not support this test"<<endl;
    sout<<"Required at least version:"<< rev_c << "." << ver_c << "." << build_c<<endl;
		LogMessage(1,sout);
		return keTR_NONE;
	}
	/* the second part of the test requires 4.6.1 firwmare of for 16MB board */
	if( m_dpin96CardImp->getVMemDepth()==CSCCardImpBase::VM_16M ){
		rev_c = 4;
		ver_c = 6;
		build_c = 1;
	}
#endif
	if( m_dpin96CardImp->getVMemDepth()==CSCCardImpBase::VM_32M ){
		maxboardSize = 32 *1024*1024 ;
	}else{
		maxboardSize = 16 *1024*1024 ;
	}
	brdType = btype + slot;   //build name
	/*dbgout<< "Testing DCM data xfer in slot "<< slot << "..."<< endl << endl;
	LogMessage(1,sout);*/
	patPtr = new csc::UINT32[ MAX_XFER_LEN ];	/* input pattern buffer */
	resPtr = new csc::UINT32[ MAX_XFER_LEN ];	/* test result pattern buffer */
	csc::UINT32 startAddr = 0;  //we are starting at the beginning of the DCM  capture RAM

	result = 0;
	setVerbose( DEBUG_ON );
	// diagPrintMgr( testTitleStr, PLAIN_TITLE );
	//reset the VMC CLC register
	for( int mmc=0; mmc<2; mmc++ ){
		UINT32 page;

		if (mmc)
			page = dpin96::Page_MemCtrl_0;
		else
			page = dpin96::Page_MemCtrl_1;
		m_dpin96CardImp->writePageDPIN96Reg( page, A_VMC_CLC_CSR, dpin96::VMC_CSR_RESET );
		/* dummy read */
		m_dpin96CardImp->readPageDPIN96Reg( page, A_VMC_CLC_CSR, regData );
		MicroSecDelay::wait(100);
	}
    unsigned int testID = 0;
	//sout<<"***Size and Performance Test***"<<endl;
	result |= perfTest( maxboardSize, 4*1024*1024, testID );
	//sout<<"***Transfer Mode test***"<<endl;
	//************** Test the 96 bit raw transfer mode *****************
	//CAPTURE_ALL filter
	result |= modTest( patPtr, resPtr, WALKING_1S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		RAW_96BIT, 0, 0,  CAPTURE_ALL, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_0S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		RAW_96BIT, 0, 0,  CAPTURE_ALL, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_1S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		RAW_96BIT, 1, 0,  CAPTURE_ALL, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_0S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		RAW_96BIT, 1, 0,  CAPTURE_ALL, &timeList, testID, "" );
	//CAPTURE_FAILS filter
	result |= modTest( patPtr, resPtr, WALKING_1S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		RAW_96BIT, 0, 0,  CAPTURE_FAILS, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_0S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		RAW_96BIT, 0, 0,  CAPTURE_FAILS, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_1S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		RAW_96BIT, 1, 0,  CAPTURE_FAILS, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_0S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		RAW_96BIT, 1, 0,  CAPTURE_FAILS, &timeList, testID, "" );
	//CAPTURE DATA filter
	result |= modTest( patPtr, resPtr, WALKING_1S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		RAW_96BIT, 0, 0,  CAPTURE_TAGGED, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_0S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		RAW_96BIT, 0, 0,  CAPTURE_TAGGED, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_1S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		RAW_96BIT, 1, 0,  CAPTURE_TAGGED, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_0S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		RAW_96BIT, 1, 0,  CAPTURE_TAGGED, &timeList, testID, "" );
	//*********************************************************************
	//************** Test the 64 bit raw transfer mode *****************
	//CAPTURE_ALL filter
	result |= modTest( patPtr, resPtr, WALKING_1S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		BITMAP | BYPASS_SCRAM1 | BYPASS_SCRAM0, 0, 0,  CAPTURE_ALL, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_0S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		BITMAP | BYPASS_SCRAM1 | BYPASS_SCRAM0, 0, 0,  CAPTURE_ALL, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_1S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		BITMAP | BYPASS_SCRAM1 | BYPASS_SCRAM0, 1, 0,  CAPTURE_ALL, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_0S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		BITMAP | BYPASS_SCRAM1 | BYPASS_SCRAM0, 1, 0,  CAPTURE_ALL, &timeList, testID, "" );
	//CAPTURE_FAILS filter
	result |= modTest( patPtr, resPtr, WALKING_1S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		BITMAP | BYPASS_SCRAM1 | BYPASS_SCRAM0, 0, 0,  CAPTURE_FAILS, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_0S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		BITMAP | BYPASS_SCRAM1 | BYPASS_SCRAM0, 0, 0,  CAPTURE_FAILS, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_1S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		BITMAP | BYPASS_SCRAM1 | BYPASS_SCRAM0, 1, 0,  CAPTURE_FAILS, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_0S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		BITMAP | BYPASS_SCRAM1 | BYPASS_SCRAM0, 1, 0,  CAPTURE_FAILS, &timeList, testID, "" );
	//CAPTURE DATA filter
	result |= modTest( patPtr, resPtr, WALKING_1S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		BITMAP | BYPASS_SCRAM1 | BYPASS_SCRAM0, 0, 0,  CAPTURE_TAGGED, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_0S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		BITMAP | BYPASS_SCRAM1 | BYPASS_SCRAM0, 0, 0,  CAPTURE_TAGGED, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_1S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		BITMAP | BYPASS_SCRAM1 | BYPASS_SCRAM0, 1, 0,  CAPTURE_TAGGED, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_0S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		BITMAP | BYPASS_SCRAM1 | BYPASS_SCRAM0, 1, 0,  CAPTURE_TAGGED, &timeList, testID, "" );
	//*********************************************************************
	//************** Test the 32 bit raw transfer mode *****************
	//CAPTURE_ALL filter
	result |= modTest( patPtr, resPtr, WALKING_1S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		DATA_SCRAMBLE | BYPASS_SCRAM0 , 0, 0,  CAPTURE_ALL, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_0S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		DATA_SCRAMBLE | BYPASS_SCRAM0 , 0, 0,  CAPTURE_ALL, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_1S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		DATA_SCRAMBLE | BYPASS_SCRAM0 , 1, 0,  CAPTURE_ALL, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_0S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		DATA_SCRAMBLE | BYPASS_SCRAM0 , 1, 0,  CAPTURE_ALL, &timeList, testID, "" );
#if 0  /* the firmware is not working in word-select mode */
	//CAPTURE_FAILS filter
	result |= modTest( patPtr, resPtr, WALKING_1S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		DATA_SCRAMBLE | BYPASS_SCRAM0 , 0, 1,  CAPTURE_FAILS, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_0S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		DATA_SCRAMBLE | BYPASS_SCRAM0 , 0, 1,  CAPTURE_FAILS, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_1S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		DATA_SCRAMBLE | BYPASS_SCRAM0 , 1, 1,  CAPTURE_FAILS, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_0S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		DATA_SCRAMBLE | BYPASS_SCRAM0 , 1, 1,  CAPTURE_FAILS, &timeList, testID, "" );
	//CAPTURE DATA filter
	result |= modTest( patPtr, resPtr, WALKING_1S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		DATA_SCRAMBLE | BYPASS_SCRAM0 , 0, 2,  CAPTURE_TAGGED, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_0S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		DATA_SCRAMBLE | BYPASS_SCRAM0 , 0, 2,  CAPTURE_TAGGED, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_1S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		DATA_SCRAMBLE | BYPASS_SCRAM0 , 1, 2,  CAPTURE_TAGGED, &timeList, testID, "" );
	result |= modTest( patPtr, resPtr, WALKING_0S,
		WALKING_1_VECTOR_NUMBER, startAddr,
		DATA_SCRAMBLE | BYPASS_SCRAM0 , 1, 2,  CAPTURE_TAGGED, &timeList, testID, "" );
	//*********************************************************************
#endif
	//reset the VMC CLC register
	for( int mmc=0; mmc<2; mmc++ ){
		UINT32 page;

		if (mmc)
			page = dpin96::Page_MemCtrl_0;
		else
			page = dpin96::Page_MemCtrl_1;
		m_dpin96CardImp->writePageDPIN96Reg( page, A_VMC_CLC_CSR, dpin96::VMC_CSR_RESET );
		/* dummy read */
		m_dpin96CardImp->readPageDPIN96Reg( page, A_VMC_CLC_CSR, regData );
		MicroSecDelay::wait(100);
	}


		delete [] patPtr;
		delete [] resPtr;

	return ( result >= 0 ) ? keTR_PASSED : keTR_FAILED;
}

void
CSCDpin96DCMXferDiag::registerTask()
{
// 	Register("MC DCM data transfer Test",
//          keTSKTYPE_DIAGNOSTICS,
//          ((std::string(__FILE__) + std::string(__func__)).c_str()),
//          "REV000",
//          // description:
//          "Test DCM data transfer to host");

//          DeclareTargetType(csc::keInstrumentType_DPin96);

}

int
CSCDpin96DCMXferDiag::runTask()
{
	int result1;
	int resultPass = 0;
	int resultFail = 0;

	// Get Slot of the board being tested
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
	const char* taskName = "DCM data transfer Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
        int iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		try {
			this->init(iSlot);
			result1 = this->runTest();
			if (result1 == keTR_PASSED)
				++resultPass;
			else
				++resultFail;
		}   // try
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

