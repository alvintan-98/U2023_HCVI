////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2009 by LTX-Credence,        //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX-Credence reserves all rights, title and interest with respect to        //
//    copying, modification or the distribution of such software programs and     //
//    associated documentation.                                                   //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module: HSIO_LBFuncTest.cxx
//
// Purpose: Contains HSIO LBFunc Test definition.
//
// History:
//          2009/09/16 Adel Sawaya.  Rev. 1.0  Created
//
////////////////////////////////////////////////////////////////////////////////////

#include "HSIO_LBFuncTest.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"

#include "LbSupport.h"          // For LbLogHeader()

//#include "PatternLoad.hxx"
#include "HsioDcvPattern.hxx"


#include <etic/EVe_SerdesVoltagePpmu.hxx>


//#include "diagLoaders.hxx"
//#include "diagRunPattern.hxx"

#define VIH_SET 1.5
#define VIL_SET 0.0
#define VTERM_SET 0.75
#define VOD_SET 0.0

#define LOOPBACK_AUTONUM        -10

#define NUM_OF_RPT_WALK1        10
#define NUM_OF_RPT_WALK0        10
#define NUM_OF_RPT_K28p5         4000

//The following definitions are the bit mapps for SERRORST
#define SD_FAIL_STATUS0 0x1
#define SD_FAIL_STATUS1 0x2
#define SD_FAIL_STATUS2 0x4
#define SD_FAIL_STATUS3 0x8
#define SD_ACQ_FIFO_OVERFLOW0 0x10
#define SD_ACQ_FIFO_OVERFLOW1 0x20
#define SD_ACQ_FIFO_OVERFLOW2 0x40
#define SD_ACQ_FIFO_OVERFLOW3 0x80
#define SD_CMP_FIFO_OVERFLOW0 0x100
#define SD_CMP_FIFO_OVERFLOW1 0x200
#define SD_CMP_FIFO_OVERFLOW2 0x400
#define SD_CMP_FIFO_OVERFLOW3 0x800
#define SD_MATCH_TIMEOUT0 0x1000
#define SD_MATCH_TIMEOUT1 0x2000
#define SD_MATCH_TIMEOUT2 0x4000
#define SD_MATCH_TIMEOUT3 0x8000
#define SD_LAPIS_CDRLOCK   0x10000
#define SD_LAPIS_SIGDET    0x20000
#define SD_TRACK_ERROR     0x40000
#define SD_SDRAM_CPU_FAULT 0x80000
//End of definitions for SERRORST

extern boolean isExtendedMode;

HSIO_LBFuncTest::HSIO_LBFuncTest(from_dcv_controller* dcvData, EV_Pgid  pinId, boolean dataLogRaw, EnabledTests testEn, 
								 boolean tglK28_5En, boolean PRBS7En) : DcvTask(dcvData) {
	_pinId = pinId;	
	_testEnabled =testEn;
	_dataLogRaw=dataLogRaw;
	_Tgl_K28_5En= tglK28_5En;
	_PRBS7En= PRBS7En;
	
	for (int i=0; i<2560; i++){
		installedPins[i]=false;
	}
	
	int pinMapTemp[]={18,19,16,17,22,23,20,21,26,27,24,25,30,31,28,29,
					  2,3,0,1,6,7,4,5,10,11,8,9,14,15,12,13};
	for (int j=0; j<32; j++){
		pinMap[j]=pinMapTemp[j];
	}
	sd0Pins=ev_PG_Allocate(BASE_SHMINFO); //to store all slots SD0 pins (0~15)
	sd1Pins= ev_PG_Allocate(BASE_SHMINFO); //to store all slots SD1 pins (16~31)

} 

HSIO_LBFuncTest::~HSIO_LBFuncTest(){
	ev_PG_Deallocate((int)sd0Pins);
	ev_PG_Deallocate((int)sd1Pins);
}


void HSIO_LBFuncTest::setup()
{
}

void HSIO_LBFuncTest::cleanup()
{
}

// Input the Hsio pins 12045~12300.
//return true if the pin is SD0
boolean  HSIO_LBFuncTest::isPinInSD0(int thisHsioChan){
	int pinOnCard= getPinNumberOnCard(thisHsioChan);
	if (pinOnCard<16)
		return true;
	return false;
}


// Input the Hsio pins 12045~12300.
//return true if the adjacent pin is available
boolean  HSIO_LBFuncTest::isThisPinPaired(int thisHsioChan){
	int pinOnCard= getPinNumberOnCard(thisHsioChan);
	int chNum= getChanNum(thisHsioChan );	// return: Channel number on the on the system (from 0-255)
	int adjPin= pinMap[pinOnCard] + (chNum&0xfe0);
		
	return installedPins[adjPin];
}

boolean	 HSIO_LBFuncTest::loadPatAndStart( const char patFile[]){

	HsioDcvPattern pat ;
	double value = 0 ;
	if (EVt_CONNECTED_TO_TESTER == FALSE)  // if not on HW	
		return true ;
	if ( false == pat.dcvPatLoad(patFile) ) 
		return false ;

	//	EV_BreakPoint(" Before dcvPatLaunch ..");

	if ( false == pat.dcvPatLaunch(false /* bool block */, 0 /* uInt timeoutMsi */) )
		return false ;

	return true;




}


boolean findBitMatchTgl(int data, boolean dlogRaw, int slot, int ch){
	boolean testStatus = true;

	int patTgl[]={0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1}; // 20 bits
	int data20[20];
	int numOfMatches=0; //need 20 matches to pass
	int patidx=0;

	for (int i=0; i<20; i++){ 
		data20[i]=	(data&(0x80000>>i))? 1:0;	
	}
	
	for (int k=0; k<20; k++){  // loop on the 
		numOfMatches=0;
		for (int j=0; j<20; j++){  // loop on the 
			patidx=k+j;
			if (patidx>19) // reset to the beginning of the pattern
				patidx-=20;
			
			if (data20[j] == patTgl[patidx]) 
				numOfMatches++;
			else 
				continue;
		}
		if (numOfMatches==20)
			break;
	}
	//	char  msg[64];
	//	sprintf (msg,"numOfMatches = %d", numOfMatches  );
	//	tester->DLogTestMessage(0, msg);

	if (numOfMatches<20)
		testStatus=false;

	if((dlogRaw)||(testStatus==false)){
        unsigned const buflen=256;
		char msg3[buflen], msg4[buflen];
		sprintf (msg3,"%d.%d Expected= ", slot, ch);
		sprintf (msg4,"%d.%d Acquired= ", slot, ch);
		for (int i=0; i<20; i++){ 
			char msg3a[buflen];
			char msg4a[buflen];
			snprintf(msg3a, buflen, "%s%d",msg3,patTgl[i]);
			snprintf(msg4a, buflen, "%s%d",msg4,data20[i]);
			strncpy(msg3, msg3a, buflen);
			strncpy(msg4, msg4a, buflen);
		}
		{
			char msg3a[buflen];
			char msg4a[buflen];
			snprintf(msg3a, buflen, "%s\n", msg3);
			snprintf(msg4a, buflen, "%s\n", msg4);
			strncpy(msg3, msg3a, buflen);
			strncpy(msg4, msg4a, buflen);
			printf(msg3);
			printf(msg4);
		}
	}
	
	return testStatus;
}

boolean findBitMatch28_5(int data, boolean dlogRaw, int slot, int ch){
	boolean testStatus = true;
	//memory rep. of 0xA0D7C is equivalent to a symbol 0xfa followed by 0x305 as output
	//by BERT
	int pat28_5[]={ 
				1,0,1,0,
				0,0,0,0,
				1,1,0,1,
				0,1,1,1,
				1,1,0,0
				}; // 20 bits
	int data20[20];
	int numOfMatches=0; //need 20 matches to pass
	int patidx=0;

	for (int i=0; i<20; i++){ 
		data20[i]=	(data&(0x80000>>i))? 1:0;	
	}

	for (int k=0; k<20; k++){  // loop on the 
		numOfMatches=0;
		for (int j=0; j<20; j++){  // loop on the 
			patidx=k+j;
			//	if (patidx>19) // reset to the beginning of the pattern
			//	patidx-=20;
			patidx%=20;
			
			if (data20[j] == pat28_5[patidx]) 
				numOfMatches++;
			else 
				continue;
		}
		if (numOfMatches==20)
			break;
	}
	//	char  msg[64];
	//	sprintf (msg,"numOfMatches = %d", numOfMatches  );
	//	tester->DLogTestMessage(0, msg);

	if (numOfMatches<20)
		testStatus=false;

	if((dlogRaw)||(testStatus==false)){
		unsigned const buflen=256;
		char msg3[buflen], msg4[buflen];
		sprintf (msg3,"%d.%d Expected= ", slot, ch);
		sprintf (msg4,"%d.%d Acquired= ", slot, ch);
		for (int i=0; i<20; i++){ 
			char msg3a[buflen];
			char msg4a[buflen];
			snprintf(msg3a, buflen, "%s%d",msg3,pat28_5[i]);
			snprintf(msg4a, buflen, "%s%d",msg4,data20[i]);
			strncpy(msg3, msg3a, buflen);
			strncpy(msg4, msg4a, buflen);
		}
		{
			char msg3a[buflen];
			char msg4a[buflen];
			snprintf(msg3a, buflen, "%s\n", msg3);
			snprintf(msg4a, buflen, "%s\n", msg4);
			strncpy(msg3, msg3a, buflen);
			strncpy(msg4, msg4a, buflen);
			printf(msg3);
			printf(msg4);
		}
	}

	return testStatus;
}

boolean findBitMatchPRBS7(short unsigned int dataArr[], int RptCntLen, boolean dLogRaw, int slot, int ch){
	boolean testStatus = true;

	int PRBS7_M0=0x407EF9EB;
	int PRBS7_M1=0x86E98AC1;
	int PRBS7_M2=0x78ED9290;
	int PRBS7_M3=0x9CB4466A;

	int prbs7Length=127;
	int patPRBS7[prbs7Length]; // 127 bits
	int dataInLength=RptCntLen*10; //1270 bits
	int data1270[dataInLength];

	for (int i=0, sft=0; i<prbs7Length; i++, sft++){ 
		if (i<32)
			patPRBS7[i]=	(PRBS7_M0&(0x80000000>>sft))? 1:0; // it is inverted
		else if (i<64)
			patPRBS7[i]=	(PRBS7_M1&(0x80000000>>sft))? 1:0;// it is inverted
		else if (i<96)
			patPRBS7[i]=	(PRBS7_M2&(0x80000000>>sft))? 1:0;// it is inverted
		else 
			patPRBS7[i]=	(PRBS7_M3&(0x80000000>>sft))? 1:0;// it is inverted
			
		if (sft==32) // reset mod
			sft=0;
	}



	int numOfMatches=0; //need all 1270 bits to matches for a pass
	int patidx=0, elem=0;

	for (int i=0, sft=0; i<dataInLength; i++, sft++){
		data1270[i]=	(dataArr[elem]&(0x1<<sft))? 1:0;
		if (sft==9){ // reset mod and increment elem
			sft=-1;
			elem++;
		}
	}

	for (int k=0; k<prbs7Length; k++){  
		numOfMatches=0;
		for (int j=0; j<dataInLength; j++){  
			patidx=k+j;
			patidx%=prbs7Length;
			
			if (data1270[j] == patPRBS7[patidx]) 
				numOfMatches++;
			else 
				continue;
		}
		if (numOfMatches==dataInLength)
			break;
	}

	if (numOfMatches<dataInLength)
		testStatus=false;

	if ((dLogRaw)||(testStatus==false)){
		char  msg[prbs7Length*3];
		sprintf (msg,"%d.%d Expected= ", slot, ch);
		for (int i=0; i<prbs7Length; i++) {
			char msg2[prbs7Length*3];
			snprintf (msg2, (prbs7Length*3), "%s%d",msg, patPRBS7[i]);
			strncpy(msg, msg2, (prbs7Length*3));
		}
		strncat (msg, " \n", (prbs7Length*3));
		printf(msg);
		//	tester->DLogTestMessage(0, msg);

		char  msg1[dataInLength*2];
		sprintf (msg1,"%d.%d Acquired= ", slot, ch);
		for (int i=0; i<dataInLength; i++) {
			char msg1a[dataInLength*2];
			snprintf (msg1a, (dataInLength*2), "%s%d",msg1, data1270[i]);
			strncpy(msg1, msg1a, (dataInLength*2));
		}
		
		strncat (msg1, " \n", (dataInLength*2));
		printf(msg1);
	}

	
	return testStatus;
}

boolean findBitMatchUserPat(short unsigned int dataArr[], int RptCntLen, boolean dLogRaw, int slot, int ch){
	boolean testStatus = true;


	int expectedPat=0x2B1; // this one goes right to left 
	int expectPatLength=10;
	int dataInLength = expectPatLength*RptCntLen;
	int expectedPatArr[expectPatLength]; // 10 bits
	int acquiredPatArr[dataInLength]; // 20 bits


	for (int i=0; i<expectPatLength; i++){ 
		expectedPatArr[i]=	(expectedPat&(0x1<<i))? 1:0;	
	}

	for (int rpt=0; rpt <RptCntLen; rpt++){
		for (int i=0; i<expectPatLength; i++){ 
			int tmpp=	(dataArr[rpt]&(0x1<<i))? 1:0;	
			acquiredPatArr[i+(rpt*expectPatLength)]=tmpp;	
		}
	}
	

	int numOfMatches=0; //need all 20 bits to matche for a pass
	int patidx=0, elem=0;


	for (int k=0; k<expectPatLength; k++){  
		numOfMatches=0;
		for (int j=0; j<dataInLength; j++){  
			patidx=k+j;
			patidx%=dataInLength;
			
			if (acquiredPatArr[j] == expectedPatArr[patidx]) 
				numOfMatches++;
			else 
				continue;
		}
		if (numOfMatches==dataInLength)
			break;
	}

	if (numOfMatches<dataInLength)
		testStatus=false;

	if ((dLogRaw)||(testStatus==false)){
		char  msg[expectPatLength*3];
		sprintf (msg,"%d.%d Expected= ", slot, ch);
		for (int i=0; i<expectPatLength; i++) {
			char msg2[expectPatLength*3];
			snprintf (msg2, (expectPatLength*3), "%s%d",msg, expectedPatArr[i]);
			strncpy (msg, msg2, (expectPatLength*3));
		}
		strncat (msg, " \n", (expectPatLength*3));
		printf(msg);

		char  msg1[dataInLength*2];
		snprintf (msg1, (dataInLength*2), "%d.%d Acquired= ", slot, ch);
		for (int i=0; i<dataInLength; i++) {
			char msg1a[dataInLength*2];
			snprintf (msg1a, (dataInLength*2), "%s%d",msg1, acquiredPatArr[i]);
			strncpy (msg1, msg1a, (expectPatLength*3));
		}
		
		strncat (msg1, " \n", (dataInLength*2));
		printf(msg1);
	}

	
	return testStatus;
}


// This function takes the first pattern from the SDRAM and compares it to the right pattern TGL,K28.5 or PRBS7.
// It patterns needs to be the same and it is OK to be shifted.
// Then it verifies that the pattern repeats in SDRAM.
boolean HSIO_LBFuncTest::compareRslts (int testId, char buff1[],  int StartVec, int RptCntLen, int burstLength,
									   short  unsigned int readData[], int  slot, int pinOnCard, subtests testNum){
	boolean testStatus = true;
	short  unsigned int firstDataPat[RptCntLen];
	char  msg[64], failedBits[256];
	
	// save the first pattern. This pattern will be used to compare to the rest of the patterns
	for (int vec=(StartVec*2), vecPat=0; (vec<(RptCntLen+(StartVec*2))) && (vecPat<RptCntLen); vec++, vecPat++){
		firstDataPat[vecPat] = readData[vec];
	}
	
	int data20=firstDataPat[0] | (firstDataPat[1]<<10);
	//	int data20=firstDataPat[0];
	//data20= data20<<10;
	//data20|=firstDataPat[1];

	//	char msg1[512];
	//	sprintf (msg1,"firstDtaPat[0]=0x%3x, firstDtaPat[1]=0x%3x, data20=0x%6x \n",firstDataPat[0], firstDataPat[1], data20);
	//printf(msg1);

	switch( testNum)
		{
		case TGL:
			if (!findBitMatchTgl(data20, _dataLogRaw, slot, pinOnCard ) ){
				sprintf (msg,"Failed on Symbol# %d Indx# %d; TGL symbol is not correct", StartVec*2, StartVec);
				testStatus &=tester->DLog(testId, msg, 1,
										  0, 0,U_INT, buff1, slot, pinOnCard); 
				return false;
			}
			break;
		case K28_5:
			if (!findBitMatch28_5(data20, _dataLogRaw, slot, pinOnCard ) ){
				sprintf (msg,"Failed on Symbol# %d Indx# %d; K28.5 symbol is not correct", StartVec*2, StartVec);
				testStatus &=tester->DLog(testId, msg, 1,
										  0, 0, U_HEX32, buff1, slot, pinOnCard); 
				return false;
			}
			break;
			
		case PRBS7:
			if (!findBitMatchPRBS7(firstDataPat, RptCntLen, _dataLogRaw, slot, pinOnCard ) ){
				sprintf (msg,"Failed on Symbol# %d Indx# %d; PRBS7 symbol is not correct", StartVec*2, StartVec);
				testStatus &=tester->DLog(testId, msg, 1,
										  0, 0, U_HEX32, buff1, slot, pinOnCard); 
				return false;
			}
			
			break;						
		case USR_Pat:
			if (!findBitMatchUserPat(firstDataPat, RptCntLen, _dataLogRaw, slot, pinOnCard ) ){
				sprintf (msg,"Failed on Symbol# %d Indx# %d; User Pat symbol is not correct", StartVec*2, StartVec);
				testStatus &=tester->DLog(testId, msg, 1,
										  0, 0, U_INT, buff1, slot, pinOnCard); 
				return false;
			}
			
			break;	
		}			
		//	loop on the captured data and compare the patterns
	for (int vec=(StartVec*2), vecPat=0; (vec<burstLength) && (vecPat<RptCntLen); vec++, vecPat++){
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( false );
		getBadBits(firstDataPat[vecPat],readData[vec], vec, pinOnCard, failedBits);
		snprintf (msg,sizeof(msg),"Symbol# %d; Mem Indx# %d %s", vec, vec/2, failedBits);
		testStatus &=tester->DLog(testId, msg, readData[vec],
								  firstDataPat[vecPat], firstDataPat[vecPat], U_HEX16,buff1, slot, pinOnCard); 

		//reset the counter of vecPat
			if (vecPat>(RptCntLen-2))
			vecPat=-1;
	}//for (int vec=(Rpt
	
	return testStatus;
}
	


boolean HSIO_LBFuncTest::testSDRam(int testId, evPinIterator pinInfo, int expectStartVec,
								   int expectRptLen, int burstLength, char buff1[], boolean isSD1Rcv, subtests testNum){
	char buff[128];	
	//	int32 dataRd=0x0;
	boolean testStatus = true;
	int32 SD_SDRAM_DATA_S0 = 0x3ff;
	//	int	startingAddr=(expectStartVec -16);
	int	startingAddr=16;
	int elem = 0;
	boolean isFail=false;
	EV_Pgid currPin;
		int maxNumOfCmp=8, cmpNum=0;

	short  unsigned int readData[maxNumOfCmp][burstLength];

	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( false );
		int32 hsioChan = currPin.GetTCResource(1);

		if (isSD1Rcv){
			//if (isPinInSD0( hsioChan) ||   /* run on SD1 channels only (pins18~30) */
			if (isDriverChannel( hsioChan) || /* run on Receive channels only */
				(!isThisPinPaired (hsioChan)) ) /* Check if the paired pin exists in the configuration. */
				continue;
		}
		else{
			//	if (!isPinInSD0( hsioChan) ||   /* run on SD0 channels only */
			if (	isDriverChannel( hsioChan) || /* run on Receive channels only */
				(!isThisPinPaired (hsioChan)) ) /* Check if the paired pin exists in the configuration. */
				continue;	
		}

		int slot= getDigitalSlotNum( hsioChan);
		int pinOnCard= getPinNumberOnCard(hsioChan);

		if ( false == waitForBpestBusy(currPin, BPEST_ANY_BUSY) ) { // polling
			printf("in testSDRam timeout on bpest for pin %d on slot %d\n", pinOnCard, slot );
			testStatus = false ;
		}
		else { //Read burst
			/* testStatus&= */ BurstReadSDRAM(slot, pinOnCard, readData[cmpNum], startingAddr, burstLength, currPin);
			testStatus&=compareRslts (testId, buff1, expectStartVec, expectRptLen, burstLength, 
				readData[cmpNum], slot, pinOnCard, testNum); // check if pattern matches
		}
		cmpNum++;
		if (cmpNum> (maxNumOfCmp-1))
			cmpNum=0;
	}

	// display SDRAM
	if (_dataLogRaw){
	char  msg[1040], tab[32];
	for( int vec=0; vec < burstLength; vec++){
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( false );
		if ((vec/2)<10)
			sprintf (tab,"   ");
		else if ((vec/2)<100)
			sprintf (tab,"  ");
		else if ((vec/2)<1000)
			sprintf (tab," ");

		sprintf (msg,"%d %s     0x%3x          0x%3x          0x%3x          0x%3x          0x%3x          0x%3x          0x%3x          0x%3x   ", 
				 vec/2,tab, readData[0][vec], readData[1][vec],readData[2][vec],readData[3][vec], readData[4][vec], readData[5][vec],readData[6][vec],readData[7][vec]);
		tester->DLogTestMessage(1, msg);	
	}
	}
	return testStatus;
}

boolean HSIO_LBFuncTest::testBRam(int testId, evPinIterator pinInfo, int expectStartVec,
								   int expectRptLen, int dataLength, char buff1[], boolean isSD1Rcv, subtests testNum){
	char buff[128];	
	//	int32 dataRd=0x0;
	boolean testStatus = true;
	int32 SD_SDRAM_DATA_S0 = 0x3ff;
	//	int	startingAddr=(expectStartVec -16);
	int	startingAddr=0;
	int elem = 0;
	boolean isFail=false;
	EV_Pgid currPin;
	int maxNumOfCmp=8, cmpNum=0;
	int32 readDataBit_32 =0;
	short  unsigned int readData[maxNumOfCmp][dataLength];

	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( false );
		int32 hsioChan = currPin.GetTCResource(1);

		if (isSD1Rcv){
			//if (isPinInSD0( hsioChan) ||   /* run on SD1 channels only (pins18~30) */
			if (isDriverChannel( hsioChan) || /* run on Receive channels only */
				(!isThisPinPaired (hsioChan)) ) /* Check if the paired pin exists in the configuration. */
				continue;
		}
		else{
			//	if (!isPinInSD0( hsioChan) ||   /* run on SD0 channels only */
			if (	isDriverChannel( hsioChan) || /* run on Receive channels only */
				(!isThisPinPaired (hsioChan)) ) /* Check if the paired pin exists in the configuration. */
				continue;	
		}

		int slot= getDigitalSlotNum( hsioChan);
		int pinOnCard= getPinNumberOnCard(hsioChan);

		if ( false == waitForBpestBusy(currPin, BPEST_ANY_BUSY)) { // polling
			printf("in testBRam timeout on bpest for pin %d on slot %d\n", pinOnCard, slot );
			testStatus = false ;
		}

		
		//	BurstReadSDRAM( slot, pinOnCard, readData[cmpNum], startingAddr, burstLength, currPin ); //Read burst
		tr_write_int ( SRXBRIX, _pinId, startingAddr, 0) ; //  set the start address
		for( int idx=0; idx<(dataLength-1); idx+=2){
			readDataBit_32 =  tr_read_int (TPA_0, SRXBRD, currPin, 0) ; // read the bram data.
			readData[cmpNum][idx] =readDataBit_32 & 0x3ff;
			readData[cmpNum][idx+1] =(readDataBit_32>>16) & 0x3ff;
		}
		
		testStatus&=compareRslts (testId, buff1, expectStartVec, expectRptLen, dataLength, readData[cmpNum], slot, pinOnCard, testNum); // check if pattern matches
		
		cmpNum++;
		if (cmpNum> (maxNumOfCmp-1))
			cmpNum=0;
	}

	// display BRAM
	if (_dataLogRaw){
	char  msg[1040], tab[32];
	for( int vec=0; vec < dataLength; vec++){
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( false );
		if ((vec/2)<10)
			sprintf (tab,"   ");
		else if ((vec/2)<100)
			sprintf (tab,"  ");
		else if ((vec/2)<1000)
			sprintf (tab," ");

		sprintf (msg,"%d %s     0x%3x          0x%3x          0x%3x          0x%3x          0x%3x          0x%3x          0x%3x          0x%3x   ", 
				 vec/2,tab, readData[0][vec], readData[1][vec],readData[2][vec],readData[3][vec], readData[4][vec], readData[5][vec],readData[6][vec],readData[7][vec]);
		tester->DLogTestMessage(1, msg);	
	}
	}
	return testStatus;
}


DcvStatus HSIO_LBFuncTest::testForceAcquire(evPinIterator pinInfo){
 
	boolean testStatus = true;
	int slot =0;
	EV_Pgid currPin;
	char buff[128];	
	HsioPinGroupFilter filtBySlot(_pinId, 5); //one per board
	evPinIterator pinInfoBySlot(filtBySlot.DlogGroup());
	
	//const char* patToLoad[]={"K28_5.pat","HsioPatternTxRxLoopBack6_28.pat"};
	const char* patToLoad[]={"Toggle_01.pat","K28_5.pat","PRBS7.pat"};
	const char* bRamPatToLoad[]={"BRam_Toggle_01.pat","BRam_K28_5.pat","BRam_PRBS7.pat"};
	//	const char* patToLoad[]={"Toggle_01.pat","K28_5.pat"};

	subtests subtests[]={ TGL, K28_5, PRBS7};
	boolean subtestsEnabled[]={_Tgl_K28_5En, _Tgl_K28_5En, _PRBS7En};
	
	//	const char* patToLoad[]={"Walking1Rx0.pat", "Walking1Rx1.pat"};
	int ecpectStartVec[]={16,16, 16};
	int expectRptCntLen[]={2, 2, 127};
	int burstLength = 0;
	int numberOfRPT[]={160,160,20};
	int patToLoadNum= sizeof(patToLoad)/ sizeof(patToLoad[0]);

   	for (int patNum=0; patNum<patToLoadNum; patNum++){
		if (!subtestsEnabled[patNum])
			continue;
		sprintf (buff,"%s to SDRam",patToLoad[patNum]);
		tester->DLogTestSubtitle(buff);
		
		if ( loadPatAndStart(patToLoad[patNum])){
			// loop on all SD0 Receive and retreive the pass fail info and report any failure.
			
			burstLength = (expectRptCntLen[patNum] * numberOfRPT[patNum])+(ecpectStartVec[patNum]*2);		
			
			testStatus &= testSDRam(10, pinInfo, ecpectStartVec[patNum],expectRptCntLen[patNum], burstLength,
									buff, false, subtests[patNum]);
		}
		else{// force a fail
			pinInfoBySlot.Start();
			int32 hsioChan, slot,pinOnCard; 
			for (currPin = pinInfoBySlot.Next(); !pinInfoBySlot.Done(); currPin = pinInfoBySlot.Next()) {  //Check group.
				hsioChan = currPin.GetTCResource(1);
				slot= getDigitalSlotNum( hsioChan);
				pinOnCard= getPinNumberOnCard(hsioChan);
				testStatus &=tester->DLog(abs(LOOPBACK_AUTONUM*100), " Pattern loading/Start error", 1,
													  0, 0, U_HEX32, bRamPatToLoad[patNum], slot, pinOnCard); 
			}
		}
	}
		
	// Test Bram	
	for (int patNum=0; patNum<patToLoadNum; patNum++){
		if (!subtestsEnabled[patNum])
			continue;
		sprintf (buff,"%s to BRam",bRamPatToLoad[patNum]);
		tester->DLogTestSubtitle(buff);
		
		if ( loadPatAndStart(bRamPatToLoad[patNum])){
			// loop on all SD0 Receive and retreive the pass fail info and report any failure.
			
			burstLength = (expectRptCntLen[patNum] * numberOfRPT[patNum])+(ecpectStartVec[patNum]*2);		
			
			testStatus &= testBRam(20, pinInfo, ecpectStartVec[patNum],expectRptCntLen[patNum], burstLength,
								   buff, false, subtests[patNum]);
		}
		else{// force a fail
			pinInfoBySlot.Start();
			int32 hsioChan, pinOnCard; 
			for (currPin = pinInfoBySlot.Next(); !pinInfoBySlot.Done(); currPin = pinInfoBySlot.Next()) {  //Check group.
				hsioChan = currPin.GetTCResource(1);
				slot= getDigitalSlotNum( hsioChan);
				pinOnCard= getPinNumberOnCard(hsioChan);
				testStatus &=tester->DLog(abs(LOOPBACK_AUTONUM*200), " Pattern loading/Start error", 1,
													  0, 0, U_HEX32, bRamPatToLoad[patNum], slot, pinOnCard); 
			}
		}
	}

	serdes_disconnect_pins(_pinId, EV_SERDES_DCL, 1000e-6); // opto-FET settling delay
	int patNum=1; //K28.5
	sprintf (buff,"%s to BRam, AC Coupling",bRamPatToLoad[patNum]);
	tester->DLogTestSubtitle(buff);
	if ( loadPatAndStart(bRamPatToLoad[patNum])){
		// loop on all SD0 Receive and retreive the pass fail info and report any failure.
		
		burstLength = (expectRptCntLen[patNum] * numberOfRPT[patNum])+(ecpectStartVec[patNum]*2);		
		
		testStatus &= testBRam(20, pinInfo, ecpectStartVec[patNum],expectRptCntLen[patNum], burstLength,
							   buff, false, subtests[patNum]);
	}
	else{
		pinInfoBySlot.Start();
		int32 hsioChan, pinOnCard; 
		for (currPin = pinInfoBySlot.Next(); !pinInfoBySlot.Done(); currPin = pinInfoBySlot.Next()) {  //Check group.
			hsioChan = currPin.GetTCResource(1);
			slot= getDigitalSlotNum( hsioChan);
			pinOnCard= getPinNumberOnCard(hsioChan);
			testStatus &=tester->DLog(abs(LOOPBACK_AUTONUM*300), " Pattern loading/Start error", 1,
												  0, 0, U_HEX32, bRamPatToLoad[patNum], slot, pinOnCard); 
		}
	}
	
	// Test the drive from SDRam to RCV SDRam
	
	/*	const char* sDramToSDramPatToLoad="SDRam0ToSDRam1.pat";
	int ecpectStartVec1=16;
	int expectRptCntLen1= 2;
	burstLength = 0;
	int numberOfRPT1=160;	
 
		sprintf (buff,"%s Drive SDRam to SRam",sDramToSDramPatToLoad);
		tester->DLogTestSubtitle(buff);
		
		if ( loadPatAndStart(sDramToSDramPatToLoad)){
			// loop on all SD0 Receive and retreive the pass fail info and report any failure.
			
			burstLength = (expectRptCntLen1 * numberOfRPT1)+(ecpectStartVec1*2);		
			
			testStatus &= testSDRam2(40, pinInfo, ecpectStartVec1,expectRptCntLen1, burstLength,
									buff, true, USR_Pat);
		}
		else
			testStatus =false;

	*/
	
	if ( testStatus == true )
		return DcvPass ;
	else 
		return DcvFail ;


}

boolean HSIO_LBFuncTest::testCompare( evPinIterator pinInfo, char buff[]){
	EV_Pgid currPin;
	int slot =0;
	char buff1[128], subTitle[256];	
	boolean testStatus = true;

	sprintf (subTitle,"Compare %s", buff);
	tester->DLogTestSubtitle(subTitle);

    int32 failStatArr[]={SD_FAIL_STATUS0, SD_FAIL_STATUS1, SD_FAIL_STATUS2, SD_FAIL_STATUS3};
    int32 cmpOvrFlowArr[]={SD_CMP_FIFO_OVERFLOW0, SD_CMP_FIFO_OVERFLOW1, SD_CMP_FIFO_OVERFLOW2, SD_CMP_FIFO_OVERFLOW3};

	int32 rdReg_SERRORST = 0x0;
	int32 rdReg_SFLCOUNT, rdReg_SFIRSTFL0, rdReg_SFIRSTFL1 ;

	unsigned int rslt = 1;
	int pinOnCard=0; // pin from 0~31

	// loop on all SD0 Receive and retreive the pass/fail info and report any failure.
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		int32 hsioChan = currPin.GetTCResource(1);

		if (!isPinInSD0( hsioChan) ||   /* run on SD0 channels only */
			isDriverChannel( hsioChan) || /* run on Receive channels only */
			(!isThisPinPaired (hsioChan)) ) /* Check if the paired pin exists in the configuration. */
			continue;

		slot= getDigitalSlotNum( hsioChan);
		pinOnCard= getPinNumberOnCard(hsioChan);

		//	if ((pinOnCard==2)||(pinOnCard==18)){ // read once per SD
		//	rdReg_SERRORST = tr_read_int (TPA_0, SERRORST, currPin, 0) ; //fmt16
			//if(pinOnCard==2)
				//rdReg=0x55678;
		//	}

		rdReg_SERRORST = tr_read_int (TPA_0, SERRORST, currPin, 0) ; //fmt16
		rdReg_SFLCOUNT = tr_read_int (TPA_0, SFLCOUNT, currPin, 0) ;//fmt4
		rdReg_SFIRSTFL0 = tr_read_int (TPA_0, SFIRSTFL0, currPin, 0) ;//fmt4
		rdReg_SFIRSTFL1 = tr_read_int (TPA_0, SFIRSTFL1, currPin, 0) ;//fmt4

		rslt = rdReg_SERRORST & (failStatArr[(pinOnCard&0xf)>>2] | cmpOvrFlowArr[(pinOnCard&0xf)>>2] | SD_TRACK_ERROR | SD_SDRAM_CPU_FAULT);

		sprintf (buff1," Drv Pin=%d, SERRORST=0x%x, SFLCOUNT=0x%x, SFIRSTFL0=0x%x, SFIRSTFL1=0x%x", 
				 pinMap[getPinNumberOnCard(hsioChan)], rdReg_SERRORST, rdReg_SFLCOUNT, rdReg_SFIRSTFL0, rdReg_SFIRSTFL1);

		testStatus &= tester->DLog(10, buff, rslt,
									 STISTATUS_OK, STISTATUS_OK, U_INT, buff1, slot, pinOnCard);
	}

	return testStatus;
}


DcvStatus HSIO_LBFuncTest::testAttributes(evPinIterator pinInfo, evPinIterator pinInfoBySD){

	boolean testStatus = true, patLoaded=true;
	int32 noMask32 = 0xFFFFFFFF;
	
	char buff[128];	
	int32 dataRd=0x0;
	
	//The following 4 arrays need to have the same sequences of elements.
	const char* testTitles[]={"TGL_SD0", "TGL_SD1", "PRBS7_SD0", "PRBS7_SD1", "PRBS15_SD0", "PRBS15_SD1", 
							  "PRBS23_SD0", "PRBS23_SD1", "PRBS31_SD0", "PRBS31_SD1", "A0SD0", "A0SD1", "A1_SD0", "A1_SD1"};	

	subtests subtestsEnabled[]={ TGL_SD0, TGL_SD1, PRBS7_SD0,  PRBS7_SD1, PRBS15_SD0, PRBS15_SD1, 
								 PRBS23_SD0, PRBS23_SD1, PRBS31_SD0, PRBS31_SD1, A0_SD0, A0_SD1, A1_SD0, A1_SD1};

	const char* patToLoad[]={"ToggleTx.pat","ToggleRx.pat","PRBS7Tx.pat","PRBS7Rx.pat","PRBS15Tx.pat","PRBS15Rx.pat",
					   "PRBS23Tx.pat","PRBS23Rx.pat","PRBS31Tx.pat","PRBS31Rx.pat","All0Tx.pat","All0Rx.pat","All1Tx.pat","All1Rx.pat"};

	boolean SD0Drive[]={false, true, false, true, false, true, 
						false, true, false, true, false, true, false, true};

	int subtestsEnabledlen= sizeof(subtestsEnabled)/sizeof(subtestsEnabled[0]);
	
	for (int tst=0; tst<subtestsEnabledlen; tst++){
		sprintf (buff,"%s", testTitles[tst]);
		//	patLoaded = loadPatAndStart(patToLoad[tst&0xfe], patToLoad[(tst&0xfe)+1]/*inc every 2*/ );
		if (patLoaded)
			testStatus&= testCompare(  pinInfo, buff);			
	}

	if ( testStatus == true )
		return DcvPass ;
	else 
		return DcvFail ;
	
	
}

void setLevels_( EV_Pgid AllPins){

	double value = 0 ;

	dcv_load_hsio_cal (false ); //load real cal

	serdes_disconnect_pins(AllPins, EV_SERDES_DCL, 1000e-6); // opto-FET settling delay
 
	serdes_levels(		AllPins,	// const EV_Pgid &pin_def,
							VIL_SET,		// tr_float_t vil,
						   VIH_SET,		// tr_float_t vih,
						TR_NO_FLOAT	,		// tr_float_t vob	,
							TR_NO_FLOAT,// tr_float_t vcom,
							0,			// tr_float_t emphasis,
						   VOD_SET,		// tr_float_t vod,
							VTERM_SET,		// tr_float_t vref,
							0			// tr_float_t equalization,
                 );

	serdes_connect_pins( 	AllPins,	// const EV_Pgid &pin_def,
							EV_SERDES_DCL,   // dc couple
							0.001);
}


// return one of these: DcvPass, DcvFail, DcvHalted, DcvNeedReCal, DcvNotDone 
DcvStatus HSIO_LBFuncTest::Test()
{
	DcvStatus status = DcvPass ;  //pass
	int totalTests = 0;
	int totalFails = 0;
	HsioPinGroupFilter filtByPin(_pinId, 0); //32 per board
	evPinIterator pinInfo(filtByPin.DlogGroup());

	HsioPinGroupFilter filtByPair(_pinId, 1); //16 per board
	evPinIterator pinInfoByPair(filtByPair.DlogGroup());

	HsioPinGroupFilter filtByLane(_pinId, 2); //8 per board
	evPinIterator pinInfoByLane(filtByLane.DlogGroup());

	HsioPinGroupFilter filtBySD(_pinId, 4); //2 per board
	evPinIterator pinInfoBySD(filtBySD.DlogGroup());
	
	HsioPinGroupFilter filtBySlot(_pinId, 5); //one per board
	evPinIterator pinInfoBySlot(filtBySlot.DlogGroup());

	//	UTL_RESOURCE_MANAGER* UtlResourceManager = UTL_RESOURCE_MANAGER::instance();

	//	tr_write_int(EXECMODE,~0, 0x30000, 0);// enable a delay of 2us in HSIO for every tr_write 

	// this fixed the problem where the PRBS7 would fail the first time if PRBS31 was run before it
	tr_write_int ( STXDPCTL, _pinId, (0x0)| (0xAA114), 0) ; // Reset the TX data path control.. ??????
		
	setLevels_(_pinId);
	tr_write_int ( SERRORST, _pinId, 0x100000, 0) ; //  clear the CPU fault.

	int Lane=0;
		pinInfoByLane.Start();
	for (EV_Pgid currPin = pinInfoByLane.Next(); !pinInfoByLane.Done(); currPin = pinInfoByLane.Next()) {  //Check group.
		//	clear the SDRam
		int32 hsioChan = currPin.GetTCResource(1);
		Lane = (getPinNumberOnCard(hsioChan)>>2);
		tr_write_int(SSDRIX, currPin, 0x0, 0); // write address SDRAM
		tr_write_int ( SRXBRIX, _pinId,  0x0, 0) ; //  set the start address of bRam
		for( int dataIx=0; dataIx<1500; dataIx++){
			tr_write_int(SSDRDA,currPin, Lane | (Lane<<16) , 0); // write the data
			tr_write_int(SSDRDA,currPin, (Lane<<1) | (Lane<<17) , 0); // write the data
			tr_write_int(SSDRDA,currPin, (Lane<<2) | (Lane<<18) , 0); // write the data
		
			tr_write_int(SRXBRD,currPin, Lane | (Lane<<16) , 0); // write the Bram data
			tr_write_int(SRXBRD,currPin, (Lane<<1) | (Lane<<17) , 0); // write the Bram data
			tr_write_int(SRXBRD,currPin, (Lane<<2) | (Lane<<18) , 0); // write the Bram data
			
		}
		int slot= getDigitalSlotNum( hsioChan);
		WaitWithSlotWrite(1000, slot);// wait 1mS for settling	
		for( int dataIx=0; dataIx<1500; dataIx++)
			tr_write_int(SSDRDA,currPin, Lane | (Lane<<16), 0); // write the data
			WaitWithSlotWrite(1000, slot);// wait 1mS for settling	
		for( int dataIx=0; dataIx<1500; dataIx++)
			tr_write_int(SSDRDA,currPin, Lane | (Lane<<16), 0); // write the data
			WaitWithSlotWrite(1000, slot);// wait 1mS for settling	
		for( int dataIx=0; dataIx<1500; dataIx++)
			tr_write_int(SSDRDA,currPin, Lane | (Lane<<16), 0); // write the data
			WaitWithSlotWrite(1000, slot);// wait 1mS for settling	
	}


	//figure out how many channels are enabled.
	// create the SD0 and SD1 pin groups.
		pinInfo.Start();
	for (EV_Pgid currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {  //Check group.
		int32 hsioChan = currPin.GetTCResource(1);
		installedPins[getChanNum(hsioChan)] = true;

		if (isPinInSD0(hsioChan))
			sd0Pins+=currPin;// pins 0~15 for all slots
		else
			sd1Pins+=currPin;// pins 16~17 for all slots	
	}


	/*
	evPinIterator temppinInfo(sd1Pins);
char bufftmp[128];	
		pinInfo.Start();
	for (EV_Pgid tmpcurrPin = temppinInfo.Next(); !temppinInfo.Done(); tmpcurrPin = temppinInfo.Next()) {  //Check group.

		int32 hsioChan = tmpcurrPin.GetTCResource(1);
			int slot= getDigitalSlotNum( hsioChan);
			int pintmp=getPinNumberOnCard(hsioChan);
			sprintf (bufftmp,"Slot=%d Pin=%d",slot, pintmp);
	tester->DLogTestSubtitle(bufftmp);

	}
return (status);	
	*/



	switch (_testEnabled )
		{
		case _HsioForceAcquireChkEnable_:
			status =testForceAcquire( pinInfoByPair ); 
			break;
		case _HsioPatternAttributeChkEnable_:
			status =testAttributes( pinInfoByPair, pinInfoBySD); 
			break;
		}
	return (status);		
	
}
