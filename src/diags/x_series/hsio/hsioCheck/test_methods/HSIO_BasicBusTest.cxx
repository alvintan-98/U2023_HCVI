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
// Module: HSIO_BasicBusTest.cxx
//
// Purpose: Contains HSIO BasicBus Test definition.
//
// History:
//          2009/09/16 Adel Sawaya.  Rev. 1.0  Created
//
////////////////////////////////////////////////////////////////////////////////////

#include "HSIO_BasicBusTest.hxx"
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
#include "HsioLapisFreq.hxx"
#include <etic/EVe_SerdesConnect.hxx>

#include "Source/IDrivers/InitTester.h"//GetIDriverPointer(TH_SLOT_HSIO)
#include "LbSupport.h"          // For LbLogHeader()
#include <sstream>
#include "HsioDcvPattern.hxx"
#include "Hsio_LodiTemperature.hxx"
#include "UDSDiagSupport.h"  //For UDS Diag Support Lib
#include "DcvDlogControl.h"             // for DCV::DcvDlogControl::GetDlogLevel()
#include "Unison.h"
#include "SYSTEMDiag.h" //For UTL_SYSTEMDIAG

#include "instrument_generic/generic/Instrument.h"         // for Core::Instrument
#include "testerbus/manager/InstrumentTable.h"    // for Core::InstrumentTable

using namespace LTXC;
using namespace DCV;

#define BASICBUSCK_AUTONUM        -1
#define TOTAL_DATALOG_DISPLAY 10

extern boolean isExtendedMode;
static void setHSIODds(EV_Pgid pg, unsigned int data0, unsigned int data1, unsigned int inst)
{
    tr_write_int(BDDSDAT0, pg, data0,0); // Set initial Lapis master select
    tr_write_int(BDDSDAT1, pg, data1,0); // Set initial Lapis RX channel polarity
    tr_write_int(BDDSINST, pg, inst,0); // Set initial Lapis RX channel polarity
    // waitHSIOBusy(pg, BPEST, 0x80, 0x0, 10); // Wait till DDS not busy
	waitForBpestBusy(pg, BPEST_RC_DDS_BUSY ) ;
}

static void initRiderCard(EV_Pgid pg)
{
		tr_write_int(BRSTCTRL, pg, 0x100,0); //  PURST for clock module and DDS
		setHSIODds(pg, 0x4010, 0, 0x900); // Set serial communication
		setHSIODds(pg, 0x790017, 0, 0x901); // Set additional parameters
		setHSIODds(pg, 0x68000000, 0x989, 0x906); // Set reference loop to 2^30 Hz
		setHSIODds(pg, 0x9020099, 0, 0xB10); // Set serial communication
		setHSIODds(pg, 0x90, 0, 0xB11); // Set main power down, disable unused logic
		setHSIODds(pg, 0x65000000, 0x1DCD, 0xB14); // Set main FTW to 500Mhz
}
void HSIO_BasicBusTest::setup()
{
}

void HSIO_BasicBusTest::cleanup()
{
}

boolean refClockTest_( int32 dPin, int slot, EV_Pgid currPinId){
	boolean testStatus = true;
	int32 mask32 = 0xFFFFFFFF;
	char dlogStrMode[64];
	char dlogStr[128];
	int32 rdval, rdBusy;
	int32 regWriteMask32;  // regReadMask32;
	int32 errval, *errptr = &errval;
	char regName_str[64];
	int32 DataToWriteLSB[]={0x00004010, 0x00790017, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x68000000, 
							0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
							0x00000099, 0x00000090, 0x00040012, 0x00010000, 0x65000000, 0x00000005, 0x000001FF,
							0x00000000, 0x00000000 };

	int32 DataToWriteMSB[]={0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000989, 
							0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
							0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00001DCD, 0x00000000, 0x00000000, 
							0x00000000, 0x00000000 };

	int32 DataDefaulted[]={false, false, true, true, true, true, false, 
							true, true, true, true, true, true, true,
						   false, false, true, true, false, true, true, 
						   true, true};

	int32 expected=0;
	int data=0;
	
	int32 instToWrite=0;
	int32 writeMaskRefDDS=  0x800|0x000|0x100|0x000; //SEL_WE|SEL_Ref | Inst_WE|Write
	int32 writeMaskMainDDS= 0x800|0x200|0x100|0x000; //SEL_WE|SEL_MAIN | Inst_WE|Write


	int cntr=0, inst=0;
	int DataToWritelen= sizeof(DataToWriteLSB)/sizeof(DataToWriteLSB[0]);

	// Reset for Reference and Main DDS on Clock Module RiserCard, Clears all DDS accumulators and resets all DDS registers to their default value.
	tr_write_int(BRSTCTRL, currPinId, 0x0100, 0); 
		
	//load the data and instructions to the refClk rider card. 
	for (data=0; data<DataToWritelen; data++, inst++){ 
		// for Phx the clock module in the Hsio is missing the refDDS therefore we should skip from testing it on Phx system.
		if (isPhxTH())
			if ((inst<0xE))
			 continue;
     
		if (inst==0xE){ // skip 0xE and 0xF and switch to MainDDS instructions
			inst=0x10;
		}

		if (inst>=0xE){ // skip 0xE and 0xF and switch to MainDDS instructions
			instToWrite=inst|writeMaskMainDDS;
		}
		else //ref DDS Instruction
			instToWrite=inst|writeMaskRefDDS;
		
		if (DataDefaulted[data])// do not write the defaulted data
			continue;

		tr_write_int(BDDSDAT0, currPinId, DataToWriteLSB[data], 0); // write Data LSB	
		tr_write_int(BDDSDAT1, currPinId, DataToWriteMSB[data], 0); // write Data MSB	 
		tr_write_int(BDDSINST, currPinId, instToWrite, 0); // Send the instruction

		if (!waitForBpestBusy(currPinId, BPEST_RC_DDS_BUSY )){ //if it times out, force a fail.
			expected=0;
			testStatus &= tester->DLog(BASICBUSCK_AUTONUM , NULL, 1, 
								   expected, expected, U_HEX32, "DDS Busy bit has timed out @ Inst WR", slot, 1);
		}

		/*	char  subTestStr[128];
		sprintf (subTestStr,"W BDDSDAT0 0x%x; W BDDSDAT1 0x%x; W BDDSINST 0x%x; rdBusy=0x%x, data=%d", 
				 DataToWriteLSB[data],DataToWriteMSB[data], instToWrite, rdBusy, data);
		tester->DLogTestSubtitle(subTestStr);
		*/
	}

	//read back the data
	int32 readMaskRefDDS=  0x800|0x000|0x100|0x080;  //SEL_WE|SEL_Ref | Inst_WE|Read
	int32 readMaskMainDDS= 0x800|0x200|0x100|0x080;  //SEL_WE|SEL_MAIN | Inst_WE|Read
	for (data=0,inst=0; data<DataToWritelen; data++, inst++){ 
		// for Phx the clock module in the Hsio is missing the refDDS therefore we should skip from testing it on Phx system.
		if (isPhxTH())
			if ((inst<0xE))
			 continue;

		if (inst==0xE) // skip 0xE and 0xF.
			inst=0x10;

		if (inst>=0xE){ // MainDDS instructions
			instToWrite=readMaskMainDDS|inst;
			sprintf(dlogStrMode, " Main DDS");
		}
		else{ //ref DDS Instruction
			instToWrite=readMaskRefDDS|inst;
			sprintf(dlogStrMode, " Ref DDS");
		}

		tr_write_int(BDDSINST, currPinId, instToWrite, 0); // send the instruction
		if (!waitForBpestBusy(currPinId, BPEST_RC_DDS_BUSY)){ //if it times out, force a fail.
			expected=0;
			testStatus &= tester->DLog(BASICBUSCK_AUTONUM , NULL, 1, 
								   expected, expected, U_HEX32, "DDS Busy bit has timed out @ Inst RD", slot, 1);
		}
		rdBusy = tr_read_int(TPA_0, BPEST, currPinId, errptr); // read the instruction

		//Read LSB
		rdval = tr_read_int(TPA_0,BDDSDAT0, currPinId, errptr)& mask32; // read the instruction

		if (inst==0x10)
			rdval&=0x0000ffff; // The 16 MSB bits are for the part rev. 
				
		expected =  DataToWriteLSB[data] & mask32;
		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
			rdval = expected;
		sprintf(dlogStr, "%s BDDSDAT0 LSB @ BDDSINST Inst# Ox%03X; rdBusy_BPEST=Ox%06X", dlogStrMode,inst, rdBusy);
		testStatus &= tester->DLog(abs(BASICBUSCK_AUTONUM) , NULL, rdval, 
								   expected, expected, U_HEX32, dlogStr, slot, 1);

		//Read MSB
		rdval = tr_read_int(TPA_0,BDDSDAT1, currPinId, errptr)& mask32; // read the instruction
		expected =  DataToWriteMSB[data] & mask32;
		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
			rdval = expected;

		sprintf(dlogStr, "%s BDDSDAT1 MSB @ BDDSINST Inst# Ox%03X; rdBusy_BPEST=Ox%06X", dlogStrMode,inst, rdBusy);
		testStatus &= tester->DLog(BASICBUSCK_AUTONUM , NULL, rdval, 
								   expected, expected, U_HEX32, dlogStr, slot, 1);
	}

	// Reset for Reference and Main DDS on Clock Module RiserCard, Clears all DDS accumulators and resets all DDS registers to their default value.
	// tr_write_int(BRSTCTRL, currPinId, 0x0100, 0);
	initRiderCard(currPinId);
	return testStatus;
}

boolean SSDramTest_(reg_names regIndx, reg_names regData, int32 dPin, int slot, EV_Pgid currPinId, boolean dataLogRaw){
	boolean testStatus = true;
	int32 mask32 = 0x07ff07ff, indexMask=0xFFFFFFFF;
	int32 rdval;
	int32 regWriteMask32;  // regReadMask32;
	int32 errval, *errptr = &errval;
	char regName_str[64];
	int32 IndexsToTest[]={0x0, 0x10, 0x26, 0x36, 0x4a, 0x55, 0x83,0x200,0x321,0x451, 0x521, 0x777, 0x872, 0x1f81, 0x3521, 0x11111,0x3ffff00};
	uint32_t DataToWrite[]={0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x5A5A5A5A, 0xA5A5A5A5, 0x11111111, 0x22222222, 0x44444444,0x88888888};
	//const char* MemTestPat[] = {"AllZeroes", "AllOnes", "Alternating5ATest", "AlternatingA5Test"};
	unsigned int addr=0;
	int32 expected =0;
	int indx=0, data=0;
	char			comment[256];
	const char* SDRAM_BitIO[]={"SDR_IO_21-12_09-00","SDR_IO_45-36_33-24",
							   "SDR_IO_69-60_57-48","SDR_IO_93-84_81-72"};
	int testId=abs(BASICBUSCK_AUTONUM);
	//if( !getReginfo(regData, &regName_str[0], &mask32, &WrBitProtect )){
	//	return false;
	//}
	int dataInc=0, cntr=0;
	int DataToWritelen= sizeof(DataToWrite)/sizeof(DataToWrite[0]);
	int numOfFailsPerLanePerIndx=0;
	boolean isFail=false;

	if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation, 
		indexMask = 0x3ff; // in simulation the memory tested is very short.

	for (int dataLp=0; dataLp<DataToWritelen; dataLp++){ 
		//load the memory with the data 
		for (indx=0; indx<(sizeof(IndexsToTest)/sizeof(IndexsToTest[0])); indx++){
			WaitWithSlotWrite(100, slot);// wait 100uS for settling	
			tr_write_int(regIndx, currPinId, (IndexsToTest[indx]&indexMask), 0); // write address

			for (dataInc=dataLp; dataInc<DataToWritelen; dataInc++ ){ 
				regWriteMask32 = (DataToWrite[dataInc] & mask32); 
				WaitWithSlotWrite(100, slot);// wait 100uS for settling	

				tr_write_int(regData, currPinId, regWriteMask32, 0); // Write the data and Auto-increment the address
			}
		}
		WaitWithSlotWrite(200, slot);// wait 200uS for settling	

		//read back the data
		for (indx=0; indx<(sizeof(IndexsToTest)/sizeof(IndexsToTest[0])); indx++){
			unsigned int addr= IndexsToTest[indx];
			tr_write_int(regIndx, currPinId, (addr&indexMask), 0); // write address
			for (int dataCnt=dataLp,dataInc=0; dataCnt<DataToWritelen; dataCnt++){ 
				rdval = tr_read_int(TPA_0, regData, currPinId, errptr) & mask32; // Auto increment
				expected =  (DataToWrite[dataCnt] & mask32);
				if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation, 
					rdval= expected;
				isFail= ( rdval!= expected);
				if ((dataLogRaw) || isFail){
					if (isFail)
						numOfFailsPerLanePerIndx++;
					//Don't display more than 10 failing datalogs unless datalog raw
					if ((numOfFailsPerLanePerIndx > TOTAL_DATALOG_DISPLAY) && (!dataLogRaw)) 
						continue;
					
					sprintf(comment,"Address: 0x%x, SDBitLoc= %s", addr+dataInc, SDRAM_BitIO[(addr+dataInc)%4]);
					testStatus &= tester->DLog(testId, NULL, rdval, 
											   expected, expected, U_HEX32, comment, slot, dPin);
				}
				testId=BASICBUSCK_AUTONUM;
				dataInc++; // Auto increment
			}
		}
	}
	// Datalog the number of fails, if it is 0 then it is a pass
	sprintf (comment,"Number of fails. ");
	tester->DLog(testId+10, comment, numOfFailsPerLanePerIndx,
							  STISTATUS_OK, STISTATUS_OK, U_INT, NULL, slot, dPin);
				 
	return testStatus;
}

boolean slidingBitTestBigReg_ (int offset, int32 dPin, int slot,  const char *regName_str){
	boolean testStatus = true;
	char dlogStr[128];
	unsigned short regWrite16;  
	unsigned short regWriteMask16;  
	//int32 rdval;
	unsigned short *reg_ptr, reg_val;
	unsigned short errval, *errptr = &errval;
	int j;
	// WALKING ONES
	int16 mask16 = 0xFFFF;
	StiHsio *hsio;
  	int testId=abs(BASICBUSCK_AUTONUM);

	hsio = (StiHsio *)GetIDriverPointer(TH_SLOT_HSIO);
	// WALKING ONES
	regWrite16 = 0x0000;

	reg_ptr = &reg_val;
	sprintf(dlogStr, "%s Walking 1 Test for BigBus", regName_str);
	for (j = 0; j < 16; j++){
		
		if (((1<<j)&mask16)==0)  // Only test the masked bits
			continue;
		//if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);
		
		regWrite16 = 1 << j;
		regWriteMask16 = (regWrite16 & mask16); 
		
		hsio->WriteRegister(slot, offset, regWriteMask16);
		hsio->ReadRegister(slot, offset, reg_ptr, true);
		
		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation  
			reg_val=regWriteMask16;
		
		testStatus &= tester->DLog(testId, NULL, reg_val, 
								   regWriteMask16, regWriteMask16, U_HEX16, dlogStr, slot, dPin);
	}
	testId+=50;
	// WALKING ZEROS
	regWrite16 = 0xFFFF;
	sprintf(dlogStr, "%s Walking 0 Test for BigBus", regName_str);
	for (j = 0; j < 16; j++){
		if (((0x8000 >> j)&mask16)==0)  // Only test the masked bits
			continue;
		//if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);
		
		regWrite16 = 0xFFFF - (0x8000 >> j);
		regWriteMask16 = (regWrite16 & mask16);
		hsio->WriteRegister(slot, offset, regWriteMask16);
		hsio->ReadRegister(slot, offset, reg_ptr, true);
		
		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation  
			reg_val=regWriteMask16;
		testStatus &= tester->DLog( testId, NULL, reg_val, 
								   regWriteMask16, regWriteMask16, U_HEX16, dlogStr, slot, dPin);
	}
	hsio->WriteRegister(slot, offset, 0x0000);
	return(testStatus);
}  //slidingBitTestBigReg_


boolean slidingBitTestHugeReg_ (reg_names regName, int32 dPin, int slot, EV_Pgid currPinId){
	boolean testStatus = true;
	char dlogStr[128], dlogStr2[128];
	int32 regWrite32;  //, regRead32;
	int32 regWriteMask32;  //, regReadMask32;
	int32 rdval;
	int32 errval, *errptr = &errval;
	int j;
	//DiagRegInfo*  regInfo;
	char regName_str[64];
	int32 mask32 = 0xFFFFFFFF;
	int32 WrBitProtect=0x0;
	int testId=abs(BASICBUSCK_AUTONUM);

	// WALKING ONES
	regWrite32 = 0x00000000;

	if( !getReginfo(regName, &regName_str[0], &mask32, &WrBitProtect )){
		return false;
	}

	sprintf(dlogStr, "%s Walking 1", regName_str);
	for (j = 0; j < 32; j++){
		if (((1<<j)&mask32)==0)  // Only test the masked bits
			continue;
		
		regWrite32 = 1 << j;
		regWriteMask32 = (regWrite32 & mask32); 
		tr_write_int(regName, currPinId, regWriteMask32|WrBitProtect, 0);
		//	int32 rdvalPolling = tr_read_int(TPA_0, BPEST, currPinId, errptr);
		//	sprintf(dlogStr2, " BPEST = 0x%lx",rdvalPolling);
		if ((BPMUDIAG==regName)||(BPMUUDCAL==regName))
			tr_write_int(regName, currPinId, 0, 0); // it should not do anything. becasue the write bit is not selected
		
		rdval = tr_read_int(TPA_0, regName, currPinId, errptr) & mask32;
		
		testStatus &= tester->DLog(testId , NULL, rdval, 
								   regWriteMask32, regWriteMask32, U_HEX32, dlogStr, slot, dPin);
	}
	
	testId+=50;
	// WALKING ZEROS
	regWrite32 = 0xFFFFFFFF;
	sprintf(dlogStr, "%s Walking 0", regName_str);
	for (j = 0; j < 32; j++){
		if (((0x80000000 >> j)&mask32)==0)  // Only test the masked bits
			continue;
		//if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);
		
		regWrite32 = 0xFFFFFFFF - (0x80000000 >> j);
		
		regWriteMask32 = (regWrite32 & mask32);
		tr_write_int(regName, currPinId, regWriteMask32|WrBitProtect, 0);
		//	int32 rdvalPolling = tr_read_int(TPA_0, BPEST, currPinId, errptr) ;
		//	sprintf(dlogStr2, " BPEST = 0x%lx",rdvalPolling);
		
		rdval = tr_read_int(TPA_0, regName, currPinId, errptr) & mask32;
		testStatus &= tester->DLog(testId, NULL, rdval, 
								   regWriteMask32, regWriteMask32, U_HEX32, dlogStr, slot, dPin);
	}
	tr_write_int(regName, currPinId, 0x00000000 | WrBitProtect, 0); //reset register to all zeros
	
	return (testStatus) ;
	
}  //slidingBitTestHugeReg_

#define HSIO_BOARD_ID 1253
#define HSIO_LODI_ID 0x10
#define HSIO_Lapis_ID 0x9
#define BOARDID 0x0
#define BIREVBB 0x8
#define BSDREV  0x12

DcvStatus testBoardId( evPinIterator pinInfo, evPinIterator pinInfoByLane, evPinIterator pinInfoBySD){

	boolean testStatus = true;
	unsigned short *reg_ptr, read_Bid;
	//unsigned short *reg_ptrBibb, read_BibbFpga, *reg_ptrSD, read_SDFpga;
	int32 errval, *errptr = &errval;
	int  slot =0, dPin=0;
	EV_Pgid currPin;
	StiHsio *hsio;
	char dlogStr[128];
	int32 read_BibbFpga, read_SDFpga;

	hsio = (StiHsio *)GetIDriverPointer(TH_SLOT_HSIO);
    reg_ptr = &read_Bid;
	

    pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next())   {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		
		int32 hsioChan = currPin.GetTCResource(1);
		
		slot= getDigitalSlotNum( hsioChan);				
		dPin=getPinNumberOnCard( hsioChan);
		
		//	hsio->ReadRegister(slot, BIREVBB, reg_ptrBibb, true);
		//hsio->ReadRegister(slot, BSDREV, reg_ptrSD , true);
		 read_BibbFpga = tr_read_int(TPA_0, BREVHS, currPin, errptr); // read the Lodi Rev.
		 read_SDFpga = tr_read_int(TPA_0, SFPGAREV, currPin, errptr); // read the Lodi Rev.

		sprintf(dlogStr, "Slot=%d; Bibb FPGA=0x%x ; SD FPGA=0x%x ",slot, read_BibbFpga, read_SDFpga);
		tester->DLogTestMessage(1, dlogStr); // print the Bibb and theSD rev
		
		hsio->ReadRegister(slot, BOARDID, reg_ptr, true);
		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
			read_Bid= HSIO_BOARD_ID; 
		
		testStatus &= tester->DLog(abs(BASICBUSCK_AUTONUM) , NULL, read_Bid, 
								   HSIO_BOARD_ID, HSIO_BOARD_ID, U_HEX16, "  HSIO ID Readback", slot, dPin);
		
	}

	int32 read_Lid, read_Lid2;
	//	int32 errval, *errptr = &errval;
	char  subTestStr[128];

	sprintf (subTestStr,"Lapis RevID Test");
	tester->DLogTestSubtitle(subTestStr);
	pinInfoBySD.Start();
	for (currPin = pinInfoBySD.Next(); !pinInfoBySD.Done(); currPin = pinInfoBySD.Next())   {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		
		int32 hsioChan = currPin.GetTCResource(1);
		
		slot= getDigitalSlotNum( hsioChan);				
		dPin=getPinNumberOnCard( hsioChan);
		
		read_Lid= tr_read_int(TPA_0, IDLO, currPin, errptr) ; // read the Lodi Rev.
		read_Lid2= tr_read_int(TPA_0, IDHI, currPin, errptr); // read the Lodi Rev.

		sprintf(dlogStr, "  Lapis ID Readback; IDLO (raw) =0x%x ; IDHI (raw) =0x%x ",read_Lid, read_Lid2); //Display raw value

		if (EVt_CONNECTED_TO_TESTER == FALSE){  // if simulation
			read_Lid= 0; 
			read_Lid2= HSIO_Lapis_ID;
		}
		
		testStatus &= tester->DLog(abs(BASICBUSCK_AUTONUM+10) , "IDLO", (read_Lid & 0xff), 
								   0, 0, U_HEX16, dlogStr, slot, dPin);
		
		testStatus &= tester->DLog(abs(BASICBUSCK_AUTONUM+20) , "IDHI" , (read_Lid2 & 0xff) , 
								   HSIO_Lapis_ID, HSIO_Lapis_ID, U_HEX16, dlogStr, slot, dPin);
		
	}

	sprintf (subTestStr,"LODI RevID Test");
	tester->DLogTestSubtitle(subTestStr);
	pinInfoByLane.Start();
	for (currPin = pinInfoByLane.Next(); !pinInfoByLane.Done(); currPin = pinInfoByLane.Next())   {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		
		int32 hsioChan = currPin.GetTCResource(1);
		
		slot= getDigitalSlotNum( hsioChan);				
		dPin=getPinNumberOnCard( hsioChan);
		
		read_Lid= tr_read_int(TPA_0, LOID, currPin, errptr); // read the Lodi Rev.

		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
			read_Lid= HSIO_LODI_ID; 
		
		testStatus &= tester->DLog(abs(BASICBUSCK_AUTONUM+30) , NULL, read_Lid, 
								   HSIO_LODI_ID, HSIO_LODI_ID, U_HEX16, "  Lodi ID Readback", slot, dPin);
		
	}


	if ( testStatus == true )
		return DcvPass ;
	else 
		return DcvFail ;
}

static string Modules[] = {
	"Lower 0",
	"Lower 1",
	"Lower 2",
	"Upper 0",
	"Upper 1",
	"Upper 2" };
void reportDefectiveSdramModule(int err, string testTitle, int tid, EV_Pgid sd, int slot, int pin)
{
	ostringstream s;
	unsigned int mod ;
	for ( int data_word = 0 ; data_word < 3 ; data_word++ ) {
		if ( err ) {
			unsigned int addr = tr_read_int(TPA_0, SSDRBEA, sd, 0 ) ; 
			tr_write_int(SSDRBCSR,	sd, (data_word + 0x4) << 6,		0 ) ;
			unsigned int data = tr_read_int(TPA_0, SSDRBED, sd,	0 ) ;
			if ( data == 0 ) continue ;
			if ( data & 0xffff ) {
				mod = 2*data_word ;
				s << Modules[mod]  << " is defective." ;
				s.setf(ios::hex, ios::basefield); s.setf(ios::showbase);
				s << " Lower Error bit(s) " << ( data&0x0ffff ) << " address " << addr << endl ;
				s.setf(ios::dec, ios::basefield); s.setf(ios::showbase);
			}
			if ( data & 0xffff0000 ) {
				mod = 2*data_word + 1 ;
				s << Modules[mod] << " is defective." ;
				s.setf(ios::hex, ios::basefield); s.setf(ios::showbase);
				s << " Upper Error bit(s) " << ( (data&0xffff0000)>>16 ) << " address " << addr << endl ;
				s.setf(ios::dec, ios::basefield); s.setf(ios::showbase);
			}
		}
		else
			s << Modules[2*data_word] << ", " << Modules[2*data_word+1] << " (0..5) no errors" ;
		tester->DLog( tid + data_word, testTitle.c_str(), err, 0, 0, U_HEX16, s.str(), slot, pin );
		s.flush(); s.seekp(0,ios::beg);
	}
}
DcvStatus setPeriodTest( EV_Pgid slots, EV_Pgid SDs, EV_Pgid pins, string testTitle , DiagRegistry* dcvRegistry ) 
{
	HsioDcvPattern pat; 
	char* PatternFile = getenv("EV_DCV_PAT_FILE");
	char defaultPatFile[] = "/tmp/HsioParseTest.pat" ;
	if (  PatternFile == NULL ){
		printf("dcv pattern file expected to be /tmp/HsioParseTest.pat");
		PatternFile = defaultPatFile ;
	}
	else{
	}
	if ( false == pat.dcvPatLoad(PatternFile) ) {
		HsioLapisFreq		Freq ;
		char* s;
		double freq1 = 2.0e9, freq2 = 4.0e9 ;
		EV_Pgid Lapis0(EV_Pgid::NameToPin("HsioAllLapis0")) ;
		EV_Pgid Lapis1(EV_Pgid::NameToPin("HsioAllLapis1")) ;
		XS_N_EVe_VerifyPinGroup(Lapis0); //loads pingroup to hardware
		XS_N_EVe_VerifyPinGroup(Lapis1); //loads pingroup to hardware
		if ( getenv("EV_DCV_HSIO_FREQ1")  ){
			s=getenv("EV_DCV_HSIO_FREQ1");
			printf("%s", s);
			if ( 1 != sscanf(getenv("EV_DCV_HSIO_FREQ1"),"%lg", &freq1 ) )  
				freq1 = 2.0e9 ;
		}
		if ( getenv("EV_DCV_HSIO_FREQ2")  )
			if ( 1 != sscanf(getenv("EV_DCV_HSIO_FREQ2"),"%lg", &freq2 ) )  
				freq2 = 2.0e9 ;
		Freq.setDualFreq(Lapis0, freq1, Lapis1, freq2 );
	}
	pat.forceStartBist(pins, pins);
	return DcvPass ;
}
DcvStatus testSdramBist( EV_Pgid slots, EV_Pgid SDs, EV_Pgid pins, string testTitle , DiagRegistry* dcvRegistry )
{
	DcvStatus status = DcvPass;
	unsigned int busy_rb  ;
	int timeout, baseTestId = dcvRegistry->startTestID ;
	UTL_RESOURCE_MANAGER* utl = UTL_RESOURCE_MANAGER::instance();	//don't know how to use this yet...
																	//so I use slotTable constants instead
	evPinIterator SlotIter(slots);
	evPinIterator SdIter(SDs);
	evPinIterator PinIter(pins);
	StiHsio *hsio;
	EV_Pgid sd ;
	unsigned int csr[] = { 0x0c, 0x0d, 0x0e, 0x0f } ;

	if ( getenv("EV_CALL_PERIOD_SET") != 0 ) 
		return setPeriodTest( slots, SDs, pins, testTitle , dcvRegistry ) ;

	hsio = (StiHsio *)GetIDriverPointer(TH_SLOT_HSIO);

	SdIter.Start();
	for (timeout = 100 , sd  = SdIter.Next() ; !SdIter.Done(); sd = SdIter.Next() , timeout = 100  ) {
		for ( int pattern = 0 ; pattern < 4 ; pattern++ ) {
			if (tr_sp->reset_flag != EVs_RUN_MODE) return( DcvHalted );
			int ix = sd.GetTCResource();  //- HSIOTX1P;
			int pin = getPinNumberOnCard(ix);  //ix % HSIO_INST_PIN_QTY;
			int slot = getDigitalSlotNum(ix);  //slotTable[ix / HSIO_INST_PIN_QTY];
			int tid = baseTestId + (pattern*10) ;

			tr_write_int(SSDRIX,	sd, 0, 		0 );		//start address 0
			tr_write_int(SSBCNT,	sd, 0x3FFFFFF,	0 );		//max size - all sdram
			tr_write_int(SSDRBCSR,	sd, csr[pattern],		0 );		//alternate pattern, and go
			WaitWithSlotWrite(2, slot);// wait 2uS for settling	

			ostringstream s;

			do {
				busy_rb = tr_read_int(TPA_0, SSDRBCSR, sd, 0 );
				busy_rb &= 0x10 ;
				if ( busy_rb ) WaitWithSlotWrite(100000, slot); //total of 1sec
			}
			while ( busy_rb && ( timeout-- > 0 )) ;
			// printf("busy bit timeout value is %d\n", timeout ) ;
			if ( timeout <= 0 ) { //bist busy for too long
				//timeout failure here means a bad SD (at least), need to identify slot and SD
				s << "Timout in testSdramBist file "<< __FILE__ << " line# " <<  __LINE__ ; 
				tester->DLog( tid + 0, testTitle.c_str(), 0, 1, 9, U_us, s.str(), slot, pin );
				return DcvFail ;
			}
			else{
				s << "BIST done for SD pointed by the following slot/pin information " ;
				tester->DLog( tid + 0, testTitle.c_str(), 1, 1, 1, U_INT, s.str(), slot, pin );
			}
			ostringstream oStr;

			int err = tr_read_int(TPA_0, SSDRBCSR, sd, 0 ) ;
			err &= 0x20 ;
			oStr << "Error read from SD_BIST_CSR pointed to by following slot/pin info - patten " << ( 0x3 & csr[pattern] ) ;
			tester->DLog( tid + 1, testTitle.c_str(), err, 0, 0, U_HEX16, oStr.str(), slot, pin );
			reportDefectiveSdramModule(err, testTitle, tid + 2, sd, slot, pin);
			if ( err ) status = DcvFail ;
		}
	}
	return status ; 
}

double	ADCIntToVolts(int32 temperature_int32){
	double voltage=0.0, tempR=0.0;

	if (temperature_int32>=0x8000){
		tempR= (double) (temperature_int32 -32768);
		voltage= (tempR * 153.0e-6)-2.5;
	}
	else{
		tempR= (double) temperature_int32;
		voltage= (tempR * 153.0e-6)+2.5;
	}

	return voltage;
}

DcvStatus testTemperature( EV_Pgid pinId){

	boolean testStatus = true;
	double min_temp_value = 5.0;
	double max_temp_value = 70.0;
	int slot =0;
	EV_Pgid currPin;
	double temperature;
 	char  subTestStr[128], info[128];
	StiHsio *hsio;

	HsioPinGroupFilter filtBySlot(pinId, 5);
	evPinIterator pinInfoBySlot(filtBySlot.DlogGroup());

	sprintf (subTestStr," Board Temperature Test (I2C)");
	tester->DLogTestSubtitle(subTestStr);
	
	hsio = (StiHsio *)GetIDriverPointer(TH_SLOT_HSIO);
	
	pinInfoBySlot.Start();
	for (currPin = pinInfoBySlot.Next(); !pinInfoBySlot.Done(); currPin = pinInfoBySlot.Next())   {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		
		int32 hsioChan = currPin.GetTCResource(1);
		
		// Only test the first pin on every HSIO Slot.
		slot= getDigitalSlotNum( hsioChan);				
		if ( isPhxTH() ) temperature = UTL_SYSTEMDIAG::GetTempSensor(slot, 1, 35.0); 
		else temperature =	hsio->ReadTemperature(slot,1);
		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
			temperature = 30.0; 
 
		testStatus &= tester->DLog(abs(BASICBUSCK_AUTONUM), "HSIO Board Temp", temperature,
								   min_temp_value, max_temp_value, U_deg_C, NULL, slot, getPinNumberOnCard( hsioChan));	
	}
	min_temp_value = 20.0;
	max_temp_value = 110.0; // for the lodi
	switch (LodiTemperature(pinId, max_temp_value, abs(BASICBUSCK_AUTONUM-50)))
        {
            case DcvPass   : break;
            case DcvFail   : testStatus = false; break;
            case DcvHalted : return DcvHalted;
        }

 	int32 errval, *errptr = &errval;
 	boolean busy=true;
 	int32 temperature_int32;
 	double voltage=0.0, Va=0.0, Vb=0.0;
 	int32 ADCSampleNum=1024; // number of ADC samples.
 	int32 BPMUMON_Rstore, BPMUMD_Rstore, BPMUCHDIAG_Rstore;
        int32 BPMUMON_Msk=0x600, BPMUMD_Msk=0x600, BPMUCHDIAG_Msk=0xFF;
        int32 BPMUMON_WR=0x400, BPMUMD_WR=0x400, BPMUCHDIAG_WR=0x50;

	min_temp_value = 15.0; // for the Pluto KB 9/10/10
	max_temp_value = 60.0; // for the Pluto
	
	HsioPinGroupFilter filtByPluto(pinId, 3);
	evPinIterator pinInfoByPluto(filtByPluto.DlogGroup());
	int32 ADC_PMU0_TEMP=0x1000;// bit 12 PLuto0 (PPMU) temperature select, shifting this bit left will select the next Pluto (0~3)
	int PlutoNum=0;

	//Get an alternate measurement of the Pluto Temperature. 
	//It's two separate measurements, so is less dependant on ADC cal and ground reference issues.

	sprintf (subTestStr," PLUTO(PPMU) Temperature Test (ADC) Alt Meas");
	tester->DLogTestSubtitle(subTestStr);

		pinInfoByPluto.Start();
	for (currPin = pinInfoByPluto.Next(); !pinInfoByPluto.Done(); currPin = pinInfoByPluto.Next()){  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );

		int32 hsioChan = currPin.GetTCResource(1);
		
		slot= getDigitalSlotNum( hsioChan);
		int pinOnCard=getPinNumberOnCard( hsioChan); //0~31
		PlutoNum= pinOnCard>>3; //0~3

		BPMUMON_Rstore = tr_read_int(TPA_0, BPMUMON, currPin, errptr);
		BPMUMD_Rstore = tr_read_int(TPA_0, BPMUMD, currPin, errptr); 
		BPMUCHDIAG_Rstore = tr_read_int(TPA_0, BPMUCHDIAG, currPin, errptr); 
		tr_write_int(BCHCTL, currPin, 0x3 , 0); //  Enable Channel selection by hardware control register
		tr_write_int(BCHSEL, currPin,  0x1<<pinOnCard, 0); // HW CH SEL 
		tr_write_int(BADCMUXHI, currPin, 0x4, 0); // connects ADC to pmu monitor output
		tr_write_int(BADCMUXLO, currPin, 0x8 , 0); //connects instrument gnd to monitor output
		tr_write_int(BPMUMON, currPin,0x600 , 0); //BI_PMU_SEL_MON_OE, Select between EXT_MON_OE  orCPU_MON_EN
		tr_write_int(BPMUMD, currPin,  0x600, 0); // Calibration bypassed on PMU_ADC measurement
		WaitWithSlotWrite(1000, slot);// wait 1mS for settling	

		//~~~~~~ Meas Va  ~~~~~~~~~//
		tr_write_int(BPMUCHDIAG, currPin,  0x7A, 0);  //Va-Tj |  BI_PMU_SEL_MU_DIAG
		WaitWithSlotWrite(1000, slot);// wait 1mS for settling	
		waitForBpestBusy(currPin, BPEST_ANY_BUSY);

		tr_write_int(BPMUADC, currPin, ADCSampleNum, 0); // set the number of samples
		if (EVt_CONNECTED_TO_TESTER == FALSE){  // if simulation
			temperature_int32= 0xfad6; //2.31v
			busy=false;
		}
		else{
			busy= !waitForBpestBusy(currPin, BPEST_ANY_BUSY);
			temperature_int32 = tr_read_int(TPA_0, BPMUADC, currPin, errptr); // read the ADC Meas
		}
		Va= ADCIntToVolts(temperature_int32);
		sprintf (info," PLUTO(PPMU) AltVa.");		
		testStatus &= 	tester->DLog(abs(BASICBUSCK_AUTONUM-200),  info, Va,
									1.2 , 4.5, U_V, NULL, slot, getPinNumberOnCard( hsioChan));

		//~~~~~~ Meas Vb  ~~~~~~~~~//
		tr_write_int(BPMUCHDIAG, currPin,  0x7B, 0); //Vb-Tj |  BI_PMU_SEL_MU_DIAG
		WaitWithSlotWrite(1000, slot);// wait 1mS for settling	
		waitForBpestBusy(currPin, BPEST_ANY_BUSY);

		tr_write_int(BPMUADC, currPin, ADCSampleNum, 0); // set the number of samples
		if (EVt_CONNECTED_TO_TESTER == FALSE){  // if simulation
			temperature_int32= 0xf6c6; //2.15V
			busy=false;
		}
		else{
			busy |= !waitForBpestBusy(currPin, BPEST_ANY_BUSY);
			temperature_int32 = tr_read_int(TPA_0, BPMUADC, currPin, errptr); // read the ADC Meas
		}
		Vb= ADCIntToVolts(temperature_int32);
		sprintf (info," PLUTO(PPMU) AltVb");	// KB 9/10/10	
		testStatus &= 	tester->DLog(abs(BASICBUSCK_AUTONUM-300),  info, Vb,
									1.2 , 4.5, U_V, NULL, slot, getPinNumberOnCard( hsioChan));



		sprintf (info," PLUTO(PPMU) Temp Alt."); // KB 9/10/10
				temperature = (Va-Vb)*1637 -221;
		
		if (busy){
			testStatus &= tester->DLog(abs(BASICBUSCK_AUTONUM-400), info, temperature,
									   min_temp_value, max_temp_value, U_deg_C, " *The ADC is busy doing measurement On Va/Vb", slot, getPinNumberOnCard( hsioChan));
		}
		else{
			testStatus &= tester->DLog( abs(BASICBUSCK_AUTONUM-400), info, temperature,
										min_temp_value, max_temp_value, U_deg_C, NULL, slot, getPinNumberOnCard( hsioChan));
		}
		tr_write_int(BCHCTL, currPin, 0x2 , 0); //  Disable Channel selection by hardware control register
		tr_write_int(BPMUMON, currPin, (BPMUMON_Rstore&BPMUMON_Msk) | BPMUMON_WR , 0);// Restore
		tr_write_int(BPMUMD, currPin, (BPMUMD_Rstore&BPMUMD_Msk) | BPMUMD_WR, 0); // Restore
		tr_write_int(BPMUCHDIAG, currPin, (BPMUCHDIAG_Rstore&BPMUCHDIAG_Msk) | BPMUCHDIAG_WR, 0);  // Restore
				waitForBpestBusy(currPin, BPEST_ANY_BUSY);

	}
	
		
	if ( testStatus == true )
		return DcvPass ;
	else 
		return DcvFail ;
}

boolean measureAndDlog(int testId, int slot, EV_Pgid currPin, int32 ADCSampleNum,
					   const char * vrefArrStr, double vrefNorm, int hsioChan, double minL, double maxL){

	boolean testStatus = true;
	double voltage=0.0;
	char  info[256];
	int32 ANY_BUSY=0x80000000; 
 	boolean busy=true;
	int32 adcRaw;
	int32 errval, *errptr = &errval;

	tr_write_int(BPMUADC, currPin, ADCSampleNum, 0); // set the number of samples
			
	busy= !waitForBpestBusy(currPin, BPEST_ANY_BUSY);
	adcRaw = tr_read_int(TPA_0, BPMUADC, currPin, errptr); // read the raw ADC Measurement
	
	voltage= ADCIntToVolts(adcRaw);
	
	if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
		voltage=vrefNorm;
	
	sprintf (info," %s @%2.2fV.", vrefArrStr, vrefNorm);
	
	// We are seeing a 750 uS to 1mS delay on the datalogging.
	if (busy){
		testStatus &= tester->DLog(testId, info, voltage,
								   minL, maxL, U_V, " *The ADC is busy doing measurement", slot, getPinNumberOnCard( hsioChan));
	}
	else{
		testStatus &= tester->DLog(testId, info, voltage,
								   minL, maxL, U_V, NULL, slot, getPinNumberOnCard( hsioChan));
	}
	return testStatus;
}


DcvStatus testPwrMonitor( EV_Pgid pinId){

	boolean testStatus = true;
	double min_temp_value = 5.0;
	double max_temp_value = 70.0;
	int slot =0;
	EV_Pgid currPin;
	double temperature;
 	char  subTestStr[128], info[128];
	StiHsio *hsio;

	HsioPinGroupFilter filtBySlot(pinId, 5);
	evPinIterator pinInfoBySlot(filtBySlot.DlogGroup());

	HsioPinGroupFilter filtBySD(pinId, 4); //2 per board
	evPinIterator pinInfoBySD(filtBySD.DlogGroup());

	//sprintf (subTestStr,"Voltage Monitor Test (ADC)");
	//tester->DLogTestSubtitle(subTestStr);
	int32 ANY_BUSY=0x80000000; 
	int32 errval, *errptr = &errval;
	boolean busy=true;
	int maxCount=0;
	double voltage=0.0;
	int32 ADCSampleNum=1024; // number of ADC samples.
	int32 BPMUMON_Rstore, BPMUMD_Rstore, BPMUCHDIAG_Rstore, BREFDAC_Rstore, SLAPVBGCR_Rstore, BLAPVBG_Rstore, readReg;
	//int32 BPMUMON_WR=0x400, BPMUMD_WR=0x400, BPMUCHDIAG_WR=0x50;
	int32 BPMUMON_Msk=0x600, BPMUMD_Msk=0x600, BPMUCHDIAG_Msk=0xFF;
	int32 BPMUMON_WR=0x400, BPMUMD_WR=0x400, BPMUCHDIAG_WR=0x50;
	
        const char* vMonitorArrStr[]=
        {"VM_P4V8",  "VM_P3V3",   "VM_P1V8",   "VM_N3V3, Gain=0.5",  "N1V5_L", "VREF2V5", "VREF2V5LVL", "VREF2V5INT", 
            "VREF3V0", "SD1_2T", "SD0_2T", "GND1"};

        int32  vMonitorArr[]=                                       /*PPMU2_TJ*/
        {0x08000000, 0x04000000,  0x02000000,  0x01000000,           0x4000,    0x100,    0x200,         0x400,        
            0x800,     0x40,      0x20,     0x80 };
                                                                                                        
        double vMonitorArrLow[]=                                                                        
        {4.546,      3.135,       1.71,        -1.733,               -1.742,    2.375,    2.375,         2.375,        
            2.85,      1.0,       1.0,      -0.05 };   //       5% KB 10/13/10
        double vMonitorArrHigh[]=                                                                       
        {5.025,      3.465,       1.89,        -1.567,               -1.23,     2.625,    2.625,         2.625,        
            3.15,      1.6,       1.6,      0.05 };    //5%
		
	int numOfvMonitorArr= sizeof(vMonitorArr)/sizeof(vMonitorArr[0]);
	int testId=BASICBUSCK_AUTONUM;


		// initialize the inhibit mode.
	// EV_BreakPoint("Stopping before inh");
  //	tr_write_int(SLVLCTRL, filtBySD.DlogGroup(), 0x2, 0); // Levels for the DAC controller are allowed to update the DACs
  //	tr_write_int(BLVLINHL, filtBySD.DlogGroup(), 0xaaaaaaaa, 0); // turn off channel level inhibit.
  //	tr_write_int(BLVLINHH, filtBySD.DlogGroup(), 0xaaaaaaaa, 0); // turn off  channel level inhibit. 

	serdes_connect_pins (pinId, EV_SERDES_DCL, 4000e-6); //To remove the inhibit
	waitForBpestBusy(filtBySD.DlogGroup(), BPEST_ANY_BUSY);

	pinInfoBySlot.Start();
	for (currPin = pinInfoBySlot.Next(); !pinInfoBySlot.Done(); currPin = pinInfoBySlot.Next()){  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		
		int32 hsioChan = currPin.GetTCResource(1);
		slot= getDigitalSlotNum( hsioChan);
		int pinOnCard=getPinNumberOnCard( hsioChan); //0~31
		double vref_nom = 3.0;

		BPMUMD_Rstore = tr_read_int(TPA_0, BPMUMD, currPin, errptr);
		testId=abs(BASICBUSCK_AUTONUM);

		for (int numOfV=0; numOfV<numOfvMonitorArr; numOfV++){

			//		setup the mux
			tr_write_int(BADCMUXHI, currPin, vMonitorArr[numOfV], 0); // set the ADC MuX to the right Lodi
			tr_write_int(BADCMUXLO, currPin, 0x8 , 0); // Tied to Ground
			tr_write_int(BPMUMD, currPin,  0x600, 0); // Calibration bypassed on PMU_ADC measurement
			
			waitForBpestBusy(currPin, BPEST_ANY_BUSY);
			
			tr_write_int(BPMUADC, currPin, ADCSampleNum, 0); // set the number of samples
			
			busy= !waitForBpestBusy(currPin, BPEST_ANY_BUSY);
			
			voltage= ADCIntToVolts(tr_read_int(TPA_0, BPMUADC, currPin, errptr));

			if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
				voltage=((vMonitorArrHigh[numOfV] - vMonitorArrLow[numOfV])/2)+ vMonitorArrLow[numOfV];
			
			sprintf (info," %s", vMonitorArrStr[numOfV]);
			
			// We are seeing a 750 uS to 1mS delay on the datalogging.
			if (busy){
				testStatus &= tester->DLog(testId, info, voltage,
										   vMonitorArrLow[numOfV], vMonitorArrHigh[numOfV], U_V, " *The ADC is busy doing measurement", slot, getPinNumberOnCard( hsioChan));
			}
			else{
				testStatus &= tester->DLog(testId, info, voltage,
										  vMonitorArrLow[numOfV], vMonitorArrHigh[numOfV], U_V, NULL, slot, getPinNumberOnCard( hsioChan));
			}
			testId=BASICBUSCK_AUTONUM;
			
		}//for (int numOfV=0;..
		
		tr_write_int(BCHCTL, currPin, 0x2 , 0); //  Disable Channel selection by hardware control register
		tr_write_int(BPMUMD, currPin, (BPMUMD_Rstore&BPMUMD_Msk) | BPMUMD_WR, 0); // Restore

		waitForBpestBusy(currPin, BPEST_ANY_BUSY);
	}


	sprintf (subTestStr,"RefDac and BandGap");
	tester->DLogTestSubtitle(subTestStr);

	//EV_BreakPoint("Stopping before RefDac and BandGap");

	const char* vrefArrStr="Ref_DAC";
	const char* BGapArrStr[]={"Bandgap_tweak0", "Bandgap_tweak1"};
	int32 vrefArr[]={0x1, 0x2};
	int32 bandGapArr[]={0x1000, 0x2000};
	int maxNumOftests=2; //one for RefDac and one for BandGap.
	double delta_gn=0.02; // 2% KB 9/10/10
        double delta_off = 200e-3; // KB from the D/A data sheet
	double vrefNorm[]={0.5,1.0,1.4,2.1,2.3,2.5,3.0,3.5,3.8};
	double vBGNorm[]={0.0,0.70};
	double  vBGNormArrLow[]={-0.1, 0.6}; // +/-100mV
	double  vBGNormArrHigh[]={0.1, 0.8}; // +/-100mV
						

	int dacNum=0; // there are 2 dac refs on each board.
	int  numOfvBGNormArr= sizeof(vBGNorm)/sizeof(vBGNorm[0]);
	int32 LapisVbg=0x0;
	int numOfvrefNormArr= sizeof(vrefNorm)/sizeof(vrefNorm[0]);
	
	pinInfoBySD.Start();
	for (currPin = pinInfoBySD.Next(); !pinInfoBySD.Done(); currPin = pinInfoBySD.Next()){  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		
		int32 hsioChan = currPin.GetTCResource(1);
		slot= getDigitalSlotNum( hsioChan);
		int pinOnCard=getPinNumberOnCard( hsioChan); //0~31
		
		if (pinOnCard <16)
			dacNum=0; // Ref_Dac0, Bandgap_tweak0
		else 
			dacNum=1; // Ref_DAC1, Bandgap_tweak1

		BPMUMD_Rstore = tr_read_int(TPA_0, BPMUMD, currPin, errptr);
		BREFDAC_Rstore = tr_read_int(TPA_0, BREFDAC, currPin, errptr);
		SLAPVBGCR_Rstore = tr_read_int(TPA_0, SLAPVBGCR, currPin, errptr);
		BLAPVBG_Rstore = tr_read_int(TPA_0, BLAPVBG, currPin, errptr);

		//		setup the mux
		tr_write_int(BADCMUXHI, currPin, vrefArr[dacNum], 0); // set the ADC MuX to the right Ref Dac
		tr_write_int(BADCMUXLO, currPin, 0x8 , 0); // Tied to Ground
		tr_write_int(BPMUMD, currPin,  0x600, 0); // Calibration bypassed on PMU_ADC measurement
		
		waitForBpestBusy(currPin, BPEST_ANY_BUSY);
		
		//Test Ref Dac 0 and 1.
		testId=abs(BASICBUSCK_AUTONUM-30);
		for (int numOfV=0; numOfV<numOfvrefNormArr; numOfV++){
		
			tr_write_float(BREFDAC,currPin, vrefNorm[numOfV], 0); // set the RefDac voltage
			waitForBpestBusy(currPin, BPEST_ANY_BUSY);
			
			testStatus &= measureAndDlog
			   (testId, slot, currPin,ADCSampleNum,vrefArrStr, vrefNorm[numOfV],hsioChan, 
                             vrefNorm[numOfV]-(vrefNorm[numOfV]*delta_gn +delta_off) , 
                             vrefNorm[numOfV]+(vrefNorm[numOfV]*delta_gn +delta_off) );
			testId=BASICBUSCK_AUTONUM-30;
			
		}//for (int numOfV=0;..
		

		// test Band Gap Tweak 0 and 1.
		//		setup the mux
		tr_write_int(BADCMUXHI, currPin,bandGapArr[dacNum], 0); // set the ADC MuX to the right BandGap
		waitForBpestBusy(currPin, BPEST_ANY_BUSY);

		testId=abs(BASICBUSCK_AUTONUM-60+(4*dacNum));

		for (int numOfV=0; numOfV<numOfvBGNormArr; numOfV++){
			
			LapisVbg = int32 (vBGNorm[numOfV] * 4096.0); // transfer float voltage to hex 
			tr_write_int(BLAPVBG, currPin, (LapisVbg&0xffff), 0); // set the BandGap voltage
			waitForBpestBusy(currPin, BPEST_ANY_BUSY);
		
// 			readReg = tr_read_int(TPA_0, BLAPVBG, currPin, errptr); // read the raw ADC Measurement
			sprintf (info,"%s", BGapArrStr[dacNum]);

// 			readReg = tr_read_int(TPA_0, SLAPVBGCR, currPin, errptr); // read the raw ADC Measurement
// 			sprintf (info,"%s .SLAPVBGCR=0x%x", info, readReg);
			
			testStatus &= measureAndDlog(testId, slot, currPin,ADCSampleNum,info,vBGNorm[numOfV],hsioChan, vBGNormArrLow[numOfV], vBGNormArrHigh[numOfV]);
			testId=BASICBUSCK_AUTONUM-60;
		}

		tr_write_int(BCHCTL, currPin, 0x2 , 0); //  Disable Channel selection by hardware control register
		tr_write_int(BPMUMD, currPin, (BPMUMD_Rstore&BPMUMD_Msk) | BPMUMD_WR, 0); // Restore
		tr_write_int(BREFDAC, currPin, BREFDAC_Rstore, 0); // Restore
		tr_write_int(SLAPVBGCR, currPin, SLAPVBGCR_Rstore, 0); // Restore
		tr_write_int(BLAPVBG, currPin, BLAPVBG_Rstore, 0); // Restore
		waitForBpestBusy(currPin, BPEST_ANY_BUSY);
	}
	/*
	// The following is to restore the HW to DUT safe.
	tr_write_int(SLVLCTRL, filtBySD.DlogGroup(), 0x3, 0); // Levels for the DAC controller are not allowed to update the DACs
	tr_write_int(BLVLINHL, filtBySD.DlogGroup(), 0xffffffff, 0); // switch channel level to inhibit mode.
	tr_write_int(BLVLINHH, filtBySD.DlogGroup(), 0xffffffff, 0); // switch channel level to inhibit mode.
*/
	serdes_disconnect_pins(pinId, EV_SERDES_DCL, 700e-6); // opto-FET settling delay		
	waitForBpestBusy(filtBySD.DlogGroup(), BPEST_ANY_BUSY);
	
	if ( testStatus == true )
		return DcvPass ;
	else 
		return DcvFail ;
}

DcvStatus testEeprom(evPinIterator pinInfo)
{
	EV_Pgid currPin;
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next())
	{
		int32 hsioChan = currPin.GetTCResource(1);
		int slot = getDigitalSlotNum(hsioChan);				
		Core::Instrument *m_instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		std::cout << "Slot " << slot << ": " << m_instr->getId() << std::endl;
		GenericDlog::DLogPassMessage(slot, TR_NO_INT, BASICBUSCK_AUTONUM, "", ""); // Sets status (no output)
	}
	return DcvPass;
}

DcvStatus testDataBus(evPinIterator pinInfo){

	boolean testStatus = true;
	int slot =0;
	EV_Pgid currPin;

	//Do not change the element order of the following arrays
	reg_names Addr_Reg_Arr[] = {BDIAGHS, SDIAG, DIAGHI, LORXMD, BPMUDIAG, BPMUUDCAL};
	RegFormatType Format_Arr[] = {REGFMT32,REGFMT16,REGFMT16,REGFMT04,REGFMT08,REGFMT08 }; // Register formats

	int AddRegSize = { sizeof(Addr_Reg_Arr) / sizeof(Addr_Reg_Arr[0]) }; 

	// Loop on the registers to test for the Huge Space access
	//
	for (int regNum=0; regNum < AddRegSize; regNum++){
		pinInfo.Start();
		for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {  //Check group.
			if (tr_sp->reset_flag != EVs_RUN_MODE)
				return( DcvHalted );
			int32 hsioChan = currPin.GetTCResource(1);
			
			if ( isFirstChannelFmt(hsioChan,Format_Arr[regNum])) {
				slot= getDigitalSlotNum( hsioChan);								
				if (!slidingBitTestHugeReg_(Addr_Reg_Arr[regNum], getPinNumberOnCard( hsioChan), slot, currPin)) {			
					testStatus = false;
				}
			}
		}
	}

	if ( testStatus == true )
			return DcvPass ;
	else 
			return DcvFail ;
}


DcvStatus testBigDataBus(evPinIterator pinInfo ){

	boolean testStatus = true;
	int slot =0;
	EV_Pgid currPin;

	int BigBus_Reg_Arr[] = {10, 19};
	const char* BigBus_Reg_Arr_str[] = {"BDIAG", "BSDIAG"};

	int AddBigRegSize = { sizeof(BigBus_Reg_Arr) / sizeof(BigBus_Reg_Arr[0]) }; 

	// Loop on the registers to test for the Big Space access
	//
	for (int regNum=0; regNum < AddBigRegSize; regNum++){
		pinInfo.Start();
		for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {  //Check group.
			int32 hsioChan = currPin.GetTCResource(1);
			if (tr_sp->reset_flag != EVs_RUN_MODE)
				return( DcvHalted );
			slot= getDigitalSlotNum( hsioChan);				
			if (!slidingBitTestBigReg_(BigBus_Reg_Arr[regNum], getPinNumberOnCard( hsioChan), slot, BigBus_Reg_Arr_str[regNum])) {			
				testStatus = false;	
			}
		}
	}
	if ( testStatus == true )
			return DcvPass ;
	else 
			return DcvFail ;

}


DcvStatus testSSDRDA (evPinIterator pinInfo, evPinIterator pinInfoBySD, evPinIterator pinInfoByLane, boolean dataLogRaw){

	boolean testStatus = true;
	int slot =0;
	EV_Pgid currPin;

		//Check the SDRAM. SSDRIX for index and SSDRDA for the data
	pinInfo.Start();

	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		int32 hsioChan = currPin.GetTCResource(1);
		slot= getDigitalSlotNum( hsioChan);				
		if (!SSDramTest_(SSDRIX,SSDRDA, getPinNumberOnCard( hsioChan), slot, currPin, dataLogRaw )) {			
			testStatus = false;
		}
	}
	
#if 0	
	char  subTestStr[128];
	//sprintf (subTestStr," Testing Basic Mems One Dimention");
	//	tester->DLogTestSubtitle(subTestStr);

	const char* Mem_Reg_Arr_str[] = {"BDCRHCAL", "BDRSCAL","BVSFTNCAL","BVSFTPCAL", "BVCTRMCAL"/*, "BDRHCAL"*/ };
	reg_names Data_Reg_Arr[] = {BDCRHCAL, BDRSCAL,BVSFTNCAL,BVSFTPCAL, BVCTRMCAL };

	int numOfMem= sizeof(Data_Reg_Arr)/sizeof(Data_Reg_Arr[0]);

	for (int memNum=0; memNum<numOfMem; memNum++){
		sprintf (subTestStr," Testing Basic Mems One Dimention For Mem=%s",Mem_Reg_Arr_str[memNum]);
		tester->DLogTestSubtitle(subTestStr);

		pinInfoByLane.Start();
		for (currPin = pinInfoByLane.Next(); !pinInfoByLane.Done(); currPin = pinInfoByLane.Next()) {  //Check group.
			if (tr_sp->reset_flag != EVs_RUN_MODE)
				return( DcvHalted );
			int32 hsioChan = currPin.GetTCResource(1);

			waitForBpestBusy(currPin , BPEST_ANY_BUSY); //Make sure the components are not busy
			// to R/W PMU levels registers without affecting the actual DAC levels
			tr_write_int(BPEINH,currPin, 0x3, 0);// writing it twice per board should not hurt anything
			// to R/W  Lodi levels registers without affecting the actual DAC levels
			tr_write_int(SLVLCTRL,currPin, 0x3, 0);
			waitForBpestBusy(currPin, BPEST_ANY_BUSY); //Make sure the components are not busy
			
			slot= getDigitalSlotNum( hsioChan);				
			if (!SMemTest_(BPECALSEL,Data_Reg_Arr[memNum],getPinNumberOnCard( hsioChan), slot,currPin, 0, true, Mem_Reg_Arr_str[memNum])) { 
				testStatus = false;
			}
			
			if (!SMemTest_(BPECALSEL,Data_Reg_Arr[memNum],getPinNumberOnCard( hsioChan), slot,currPin, 0, false, Mem_Reg_Arr_str[memNum])){ 
				testStatus = false;
			}
		}
	}
	#endif

	if ( testStatus == true )
			return DcvPass ;
	else 
			return DcvFail ;
}


DcvStatus testClockRiderReg(evPinIterator pinInfo){

	boolean testStatus = true;
	int slot =0;
	EV_Pgid currPin;

	//Check the SDRAM. SSDRIX for index and SSDRDA for the data
	pinInfo.Start();

	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		int32 hsioChan = currPin.GetTCResource(1);

		slot= getDigitalSlotNum( hsioChan);				
		if (!refClockTest_( getPinNumberOnCard( hsioChan), slot, currPin)) {			
			testStatus = false;
		}
	}
		
	if ( testStatus == true )
			return DcvPass ;
	else 
			return DcvFail ;
}

boolean HSIO_BasicBusTest::burstTest_( unsigned int slot, unsigned int pinOnCard, EV_Pgid currPinId){
	boolean testStatus = true;
	unsigned int burstLength=0, StartIndx=0;
	EV_Pgid currPin;
	char dlogStr[128], dlogRaw[128], failedBits[256];
	boolean isFail=false;
	int32 indexMask=0xFFFFFFFF;
	int numOfFailsPerLanePerIndx=0;

	unsigned int dataLengthArr[]={0xa00, 0x3000}; // multiple data length.
	//unsigned int IndexsToTest[]={0x0, /*0x70000,*/ 0x550030}; // Addresses
	unsigned int IndexsToTest[]={0x0, /*0xb0000,*/ 0x550030}; // Addresses
	short unsigned int dataToWrite[]={0x3FF, 0x0, 0x3FF, 0x15a, 0x2a5, 0x0}; // Pattern data
	int32 mask32 = 0x07ff07ff;
	int32 dataToWrite_20Bit =0x0;

	int dataLengthArrlen= sizeof(dataLengthArr)/sizeof(dataLengthArr[0]);
	int indexToTestlen= sizeof(IndexsToTest)/sizeof(IndexsToTest[0]);
	int dataToWritelen= sizeof(dataToWrite)/sizeof(dataToWrite[0]);
	//dataToWritelen=2;

	if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation, 
		indexMask = 0x3ff; // in simulation the memory tested is very short.

	for (int dataL=0; dataL <dataLengthArrlen; dataL++){ // Run on multiple data lengths
		
		burstLength = dataToWritelen * dataLengthArr[dataL];
		 short unsigned int expectedData[burstLength];
		 short  unsigned int readData[burstLength*2];
		 //STEPREG *readData = new STEPREG[(burstLength*4) + 2];
		 // memset (readData, 0, burstLength * 4 * sizeof (STEPREG));

		 for (int indx=0; indx<indexToTestlen; indx++){ //Run on multiple addresses
			 StartIndx=IndexsToTest[indx];
			 waitForBpestBusy(currPinId, BPEST_ANY_BUSY);
			 
			 tr_write_int(SSDRIX, currPinId, (StartIndx & indexMask), 0); // write address
			 for (int i=0; i<burstLength; i+=2){
				 if (tr_sp->reset_flag != EVs_RUN_MODE)
					 return( false );
				 int exp = i%dataToWritelen;
				 int exp1 = (i+1)%dataToWritelen;
				 expectedData[i]= dataToWrite[exp]; //Set the expected data for Symbol0
				 //expectedData[i]=i;
				 //Watch out for array overflow. This will happen when there is an odd number of burst length
				 if ((i+1)<burstLength){	 
					 expectedData[i+1]= dataToWrite[exp1]; //Set the expected data for Symbol1
					 //expectedData[i+1]=i+1;
					 dataToWrite_20Bit =(((expectedData[i+1]<<16)|expectedData[i]) & mask32);
				 }
				 else {
					 
					 dataToWrite_20Bit =((expectedData[i]) & mask32); 
				 }
				 //	 sprintf(dlogRaw, "Slot=%d; Pin=%d; dataL =%d; burstLength=%d;exp=%d, exp1=%d, dataToWrite_20Bit=0x%x; expectedData[%d]=%d, expectedData[%d]=%d",slot, pinOnCard, dataL, burstLength, exp, exp1, dataToWrite_20Bit, i, expectedData[i], (i+1), expectedData[i+1]);
				 //  if ((i<20)|| (i>(burstLength-20))|| (i==(445)))
				 //	 tester->DLogTestMessage(1, dlogRaw);
				 
				 	 tr_write_int(SSDRDA, currPinId, dataToWrite_20Bit, 0); // Write the 20 bit data and Auto-increment the address
			 }
			 waitForBpestBusy(currPinId, BPEST_ANY_BUSY);
			 BurstReadSDRAM( slot, pinOnCard, readData, StartIndx, burstLength, currPinId); //Read burst
			 numOfFailsPerLanePerIndx=0;
			 for (int bCnt=0; bCnt<burstLength; bCnt++){
				 readData[bCnt] &= mask32;
				 if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
					 readData[bCnt]  = expectedData[bCnt];
				 
				 isFail= (readData[bCnt] != expectedData[bCnt]);
				 if ((_dataLogRaw) || isFail){
					 if (isFail)
						 numOfFailsPerLanePerIndx++;
					 //Don't display more than 10 failing datalogs unless datalog raw
					 if ((numOfFailsPerLanePerIndx > TOTAL_DATALOG_DISPLAY) && (!_dataLogRaw)) 
						 continue;

					 getBadBits(expectedData[bCnt],readData[bCnt], bCnt, pinOnCard, failedBits);
					 snprintf(dlogRaw, sizeof(dlogRaw), "Index=%d, BurstNumber=%d %s",StartIndx, bCnt, failedBits);
					 testStatus &= tester->DLog(abs(BASICBUSCK_AUTONUM) , NULL, readData[bCnt] , 
												expectedData[bCnt] , expectedData[bCnt], U_HEX16, dlogRaw, slot, pinOnCard);
					 if (tr_sp->reset_flag != EVs_RUN_MODE)
						 return( false );
				 }
			 }
			 // Datalog the number of fails, if it is 0 then it is a pass
			 sprintf (dlogStr,"Number of fails. Index=%d, Burstlength=%d",StartIndx, burstLength);
			 tester->DLog(abs(BASICBUSCK_AUTONUM)+10, dlogStr, numOfFailsPerLanePerIndx,
						  STISTATUS_OK, STISTATUS_OK, U_INT, NULL, slot, pinOnCard);
			 
		 }//for (int indx=0;
		 //delete [] readData ;
	}//for (int dataL=0;
	
	return testStatus;
}

DcvStatus HSIO_BasicBusTest::testBurst (evPinIterator pinInfo ){

	boolean testStatus = true;
	int slot =0;
	EV_Pgid currPin;
	
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		int32 hsioChan = currPin.GetTCResource(1);
	
		slot= getDigitalSlotNum( hsioChan);	

		if (!burstTest_(  slot, getPinNumberOnCard( hsioChan), currPin)) {			
			testStatus = false;
		}
		
		if (testStatus){ // if passed
			if (DCV::DcvDlogControl::GetDlogLevel() != DCV::DLOG_ON) { // if datalog is not "all"
				printf("."); 
			}
		}
	}
	if (testStatus){ // if passed
		if (DCV::DcvDlogControl::GetDlogLevel() != DCV::DLOG_ON) { // if datalog is not "all"
			printf("\n"); 
		}
	}

	if ( testStatus == true )
		return DcvPass ;
	else 
		return DcvFail ;
}

// return one of these: DcvPass, DcvFail, DcvHalted, DcvNeedReCal, DcvNotDone 
DcvStatus HSIO_BasicBusTest::Test()
{
	DcvStatus status = DcvPass ;  //pass
	int totalTests = 0;
	int totalFails = 0;
	HsioPinGroupFilter filtByPin(_pinId, 0); //32 per board
	evPinIterator pinInfo(filtByPin.DlogGroup());

	HsioPinGroupFilter filtByPairs(_pinId, 1); //16 per board
	evPinIterator pinInfoByPairs(filtByPairs.DlogGroup());

	HsioPinGroupFilter filtByLane(_pinId, 2); //8 per board
	evPinIterator pinInfoByLane(filtByLane.DlogGroup());

	HsioPinGroupFilter filtBySD(_pinId, 4); //2 per board
	evPinIterator pinInfoBySD(filtBySD.DlogGroup());

	HsioPinGroupFilter filtBySlot(_pinId, 5); //one per board
	evPinIterator pinInfoBySlot(filtBySlot.DlogGroup());



	
	//	UTL_RESOURCE_MANAGER* UtlResourceManager = UTL_RESOURCE_MANAGER::instance();
	
	switch (_testEnabled )
		{
		case _HsioBoardIDChkEnable_:
			status =testBoardId(  pinInfoBySlot, pinInfoByLane, pinInfoBySD); 
			break;
		case _HsioPwrMonitorChkEnable_:
			status =testPwrMonitor(  _pinId ); 
			break;
		case _HsioTemperatureChkEnable_:
			status =testTemperature(  _pinId ); 
			break;
		case _HsioEEpromChkEnable_:
			status =testEeprom(  pinInfoBySlot); 
			break;
		case _HsioDataBusChkEnable_:
			status =testDataBus(  pinInfo); 
			break;
		case _HsioBigDataBusChkEnable_:
			status =testBigDataBus( pinInfoBySlot); 
			break;
		case _HsioSSDRDABasicChkEnable_:
			status =testSSDRDA( pinInfoByLane, pinInfoBySD, pinInfoByLane, _dataLogRaw); 
			break;
		case _HsioDDSClockRiderChkEnable_:
			status =testClockRiderReg( pinInfoBySlot); 
			break;
		case _HsioBistChkEnable_:
			status =testSdramBist(  filtBySlot.DlogGroup() , filtBySD.DlogGroup() , filtByPin.DlogGroup() , testTitle, dcvRegistry ); 
			break;		
		case _HsioBurstChkEnable_:
			status =testBurst( pinInfoByLane ); 
			break;	
		}
	return (status);		
	
}

// ==========================================
// Begin code moved over from TM
// ==========================================

	CCV_STATE HSIO_BasicBus_Test(int intPgid)
	{
		from_dcv_controller dcvData ;
		dcvData.type = DcvCheckType; 
		dcvData.registry= localHsioRegistry_ck ;

		EV_Pgid testPins = EV_Pgid(intPgid);
		dcvData.PinG = &testPins;

		const char *taskName;
		if (!DiagSupportLib::GetTaskParameter("DCV_TASK_NAME", taskName, "_NO_TASK_")){
			cout << "DiagSupportLib::GetTaskParameter() for DCV_TASK_NAME could not be found" << endl ;
			return CCV_NOT_RUN;
		}
		dcvData.title = taskName;  //"hsiox_ck:BoardId, etc"; 
		typedef map <std::string, HSIO_BasicBusTest::EnabledTests> nameTrans_type;
		nameTrans_type nameTrans;
		//Build translation table of task names to enums
		nameTrans["hsiox_ck:BoardId"]       = HSIO_BasicBusTest::_HsioBoardIDChkEnable_;
		nameTrans["hsiox_ck:Power Monitor"] = HSIO_BasicBusTest::_HsioPwrMonitorChkEnable_;
		nameTrans["hsiox_ck:Temperature"]   = HSIO_BasicBusTest::_HsioTemperatureChkEnable_;
		nameTrans["hsiox_ck:Eeprom"]        = HSIO_BasicBusTest::_HsioEEpromChkEnable_;
		nameTrans["hsiox_ck:DataBus"]       = HSIO_BasicBusTest::_HsioDataBusChkEnable_;
		nameTrans["hsiox_ck:BigDataBus"]    = HSIO_BasicBusTest::_HsioBigDataBusChkEnable_;
		nameTrans["hsiox_ck:SSDRDA Basic"]  = HSIO_BasicBusTest::_HsioSSDRDABasicChkEnable_;
		nameTrans["hsiox_ck:ClockRiderReg"] = HSIO_BasicBusTest::_HsioDDSClockRiderChkEnable_;
		nameTrans["hsiox_ck:Sdram Bist"]    = HSIO_BasicBusTest::_HsioBistChkEnable_;
		nameTrans["hsiox_ck:Burst"]         = HSIO_BasicBusTest::_HsioBurstChkEnable_;

		HSIO_BasicBusTest::EnabledTests taskSelect;
		nameTrans_type::const_iterator it = nameTrans.find(taskName);
		if (it != nameTrans.end())
		{
			taskSelect = it->second;
		}
		else
		{
			cout << taskName << " is not found in nameTrans table" << endl ;
			return CCV_NOT_RUN;
		}

		bool dlogRaw = false;
		if (!DiagSupportLib::GetCharParameter("dlogRaw", dlogRaw)){
			cout << "dlogRaw is not found as a characterization parameter " << endl ;
			dlogRaw = false;
		}
		//Create instance of task
		HSIO_BasicBusTest BasicBusDiag(&dcvData, testPins, dlogRaw, taskSelect);
		//Run task
		return DcvTask::convertStatus(BasicBusDiag.runDcvTask());
	}
