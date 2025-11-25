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
// Module: HSIO_RegisterTest.cxx
//
// Purpose: Contains HSIO Register Test definition.
//
// History:
//          2011/07/18 armkhach SPR 135809 Added HSIO_Memmory_Test function
//                                         to use it in UNISON
//          2009/08/21 Adel Sawaya.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////
#include "HSIO_RegisterTest.hxx"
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
#include "vx6Register.hxx"
#include <stdio.h>
#include "HsioDcvLibrary.hxx"

#include "diagOpVar.hxx"                // for DiagOpVar

/*******************************************************************/
/******************** Initiallize data References ******************/
/*******************************************************************/
boolean isExtendedMode=false;

const char* SUBTEST_TITLE[] = {"AllOnes", "AllZeros", "Alternating_0F", "Alternating_F0",
							   "Alternating_A5", "Alternating_5A", "Alternating_69", "Alternating_96", "WalkingOne", "WalkingZero"};

const VX6_RegisterDiagnostics::RegGenericEnum _genericEnumArr[]= {VX6_RegisterDiagnostics::AllOnes,VX6_RegisterDiagnostics::AllZeros,
																  VX6_RegisterDiagnostics::Alternating_0F ,VX6_RegisterDiagnostics::Alternating_F0,
																  VX6_RegisterDiagnostics::Alternating_A5, VX6_RegisterDiagnostics::Alternating_5A ,
																  VX6_RegisterDiagnostics::Alternating_69 ,VX6_RegisterDiagnostics::Alternating_96,
																  VX6_RegisterDiagnostics::WalkingOne, VX6_RegisterDiagnostics::WalkingZero };

tm_rslt _testResult=NO_TEST;
boolean  _testEnabled=FALSE;
int _numberOfTests[]={0,0};
int _numberOfFails[]={0,0};
dcv_RegisterTest _testFunction;
int _writeData =0;
int _testHead=0;
evc_Pgid _pinId_;
int _genericInt=0;
VX6_RegisterDiagnostics::RegGenericEnum _genericEnum (_genericEnumArr[0]);
int _boardId = PEXBID;
int _boardRev =0;
int _crossTalkBoardId =PEXBID;
EV_String _boardName[] = {"HSIO"};
int _testRegister=APFDAT;
boolean _notUseSkipList=FALSE;
BaseSymbol* _exactInt;
boolean _debugMode=FALSE;
boolean	_loop=FALSE; 
boolean	_writeOrRead=FALSE; 
char	_debugRegister ;
int _debugData=0;
//DiagCriteriaInt  _memLogger;
char _subTestTitle;
boolean isSimulate=!EVt_CONNECTED_TO_TESTER;

vx6RegisterContext::vx6RegisterContext() : 
	TestResult(&_testResult),
	TestEnabled(&_testEnabled),
	NumberOfTests(_numberOfTests),
	NumberOfFails ( _numberOfFails ),
	TestFunction (&_testFunction),
	WriteData (&_writeData),
	TestHead(_testHead),
	pinInfo(0, _pinId_),
	genericEnum(&_genericEnum),
	genericInt (&_genericInt),
	BoardId (_boardId),
	BoardRev (&_boardRev),
	CrossTalkBoardId ( _crossTalkBoardId),
	BoardName ((EV_String*)_boardName ),
	CrossTalkBoardName ((EV_String*) _boardName ),
	TestRegister (_testRegister  ),
	NotUseSkipList (_notUseSkipList),
//	ExactInteger (& _exactInt ),
	DebugMode (_debugMode),
	Loop (_loop),
	WriteOrRead (_writeOrRead),
	DebugRegister (&_debugRegister ),
	DebugData (_debugData),
	number_of_columns (1),
	col (0),
	simulateMode(isSimulate),
	//	MemLogger(_memLogger),
	SubTestTitle(&_subTestTitle)
{}

vx6RegisterContext::~vx6RegisterContext() {};

// Sinse the members are const, they need to be initialized either in this function or in the constructor.
void vx6RegisterContext::SetupExecute() {
	genericEnum[0]=_genericEnum; // Subtest to execute
	DebugMode=false;
};

/*to enable and disable tests*/
static boolean isTestEnabled(int tstNum){
	
	boolean isExtended=false;
	
	boolean shortTestEnabled[] = {
		true,   /*  AllOnes*/
		true,   /*  AllZeros*/
		true,  /*  Alternating_0F*/
		true,  /*  Alternating_F0*/
		true,  /*  Alternating_A5*/
		true,  /*  Alternating_5A*/
		true,  /*  Alternating_69*/
		true,  /*  Alternating_96*/
		false,  /*  WalkingOne*/
		false   /*  WalkingZero*/};
	
	boolean shortTestEnabled1[] = {
		true,   /*  AllOnes*/
		true,   /*  AllZeros*/
		false,  /*  Alternating_0F*/
		false,  /*  Alternating_F0*/
		false,  /*  Alternating_A5*/
		false,  /*  Alternating_5A*/
		false,  /*  Alternating_69*/
		false,  /*  Alternating_96*/
		false,  /*  WalkingOne*/
		false   /*  WalkingZero*/};	
	boolean fullTestEnabled[] = {
		true,  /*  AllOnes*/
		true,  /*  AllZeros*/
		true,  /*  Alternating_0F*/
		true,  /*  Alternating_F0*/
		true,  /*  Alternating_A5*/
		true,  /*  Alternating_5A*/
		true,  /*  Alternating_69*/
		true,  /*  Alternating_96*/
		true,  /*  WalkingOne*/
		true   /*  WalkingZero*/};
	
	// make sure the element requested is within the array length
	if (tstNum<0)
		return false;
	else if (tstNum<(sizeof(shortTestEnabled) / sizeof(shortTestEnabled[0]))){ 
		if (isExtendedMode){
			return fullTestEnabled[tstNum];
		}
		else{
			return shortTestEnabled[tstNum];
		}
	}
	return false;		
}

void HSIO_RegisterTest::setup()
{
}

void HSIO_RegisterTest::cleanup()
{
}

/* This diag is called from the method BasicChk and it uses the dcv_VX6RegisterTest class 
   to test the register on the HSIO.It initialize the vx6RegisterContext structure and passes
   it to the register test routine. The routine is called multiple times depending if a full
   version of the test is run or the long version (see isTestEnabled() function ). 
*/
DcvStatus HSIO_RegisterTest::Test()
{
	vx6RegisterContext regctxt;
	bool status = true ;  //pass
	int totalTests = 0;
	int totalFails = 0;
	regctxt.SubTestTitle   = new char[50];
	memset (regctxt.SubTestTitle, (char)0, sizeof(char)*50);
	EV_Pgid currPin;

	DiagOpVar        ExtMode("ExtendedMode", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
    isExtendedMode  = ExtMode.Boolean();
	
	//	printf("\nExperiment regctx After Setup - regctx.genericEnum)= %d", *regctxt.genericEnum) ;

	HsioPinGroupFilter filtByPin(_pinId, 0);// filter per pin
	DiagPinInfo dPinInfo(0,(evc_Pgid)filtByPin.DlogGroup());
	HsioPinGroupFilter filtBySlot(_pinId, 5); //one per board
	evPinIterator pinInfoBySlot(filtBySlot.DlogGroup());
	HsioPinGroupFilter filtBySD(_pinId, 4); //one per SD
	evPinIterator pinInfoBySD(filtBySD.DlogGroup());

	regctxt.pinInfo.~DiagPinInfo(); // deallocating the old pgId



	regctxt.pinInfo=dPinInfo;
	/*
printf("\n******************Experiment  On the PinInfo ....") ;

for (int i = 0; i < 256; i++){
		evc_Pgid pgId = dPinInfo.pinGroup.GetPgid(i);
		int pinNo = pgId.GetTCResource() - HSIOTX1P;
		if ( pinNo > -1 ){
			//if (hsioPin==pinNo)
			printf("\nHsioPin == pinNo == %d", pinNo) ;

			
		}
	}
printf("\n******************DONE Experiment  On the PinInfo ....") ;
return DcvFail ;
	*/

	int subTestArraySize = { sizeof(SUBTEST_TITLE) / sizeof(SUBTEST_TITLE[0]) };
	int genericEnumArraySize = { sizeof(_genericEnumArr) / sizeof(_genericEnumArr[0]) };

	//depends on the subtests enabled, loop on all subtests.
	for (int subTst=0; (subTst < subTestArraySize) && (subTst <genericEnumArraySize); subTst++){

		tr_write_int(EXECMODE,~0, 0x30000, 0);// enable a delay of 2us in HSIO for every tr_write 

		pinInfoBySD.Start();
		for (currPin = pinInfoBySD.Next(); !pinInfoBySD.Done(); currPin = pinInfoBySD.Next())   {  
			int32 hsioChan = currPin.GetTCResource(1);
			int slot= getDigitalSlotNum( hsioChan);
			// to R/W PMU and Lodi levels registers without affecting the actual DAC levels
			tr_write_int(BPEINH,currPin, 0x3, 0);
			waitForBpestBusy(currPin, BPEST_ANY_BUSY); //Make sure the components are not busy

			// to R/W PMU levels registers without affecting the actual DAC levels
			tr_write_int(BPEINH,currPin, 0x3, 0);// writing it twice per board should not hurt anything
			// to R/W  Lodi levels registers without affecting the actual DAC levels
			tr_write_int(SLVLCTRL,currPin, 0x3, 0);
		}

		if (tr_sp->reset_flag != EVs_RUN_MODE) 
			break;
		if (!isTestEnabled(subTst)) //skip the subtest if it is not enabled
			continue;

		sprintf(regctxt.SubTestTitle, "  %s\n", SUBTEST_TITLE[subTst]);
		regctxt.MemLogger.displaySubTitle(regctxt.SubTestTitle);

		_genericEnum=_genericEnumArr[subTst];// using a global variable to set the subtest to execute
		regctxt.SetupExecute(); // set the subtest in regctxt structure.
		
		regctxt.NumberOfFails[0]=0; //reset the numOfFails
		regctxt.NumberOfTests[0]=0; //reset the numOfTests

		runRegisterTest(regctxt); // do the test 

		totalFails		       += regctxt.NumberOfFails[0];
		totalTests		       += regctxt.NumberOfTests[0];
		regctxt.TestResult[0]     = regctxt.NumberOfFails[0] ? FAIL : regctxt.NumberOfTests[0] ? PASS : NO_TEST;
		//regctxt.MemLogger.displayFailPinList();
	}

	//regctxt.MemLogger.displayTestSummary();
	delete [] regctxt.SubTestTitle;
	
	status  = totalFails ?  false : true ;

	if ( status == true ) 
		return DcvPass ;
	else 
		return DcvFail ;
	
}

CCV_STATE HSIO_Register_Test(int intPgid)
{
    from_dcv_controller dcvData ;
    dcvData.type = DcvCheckType; 
    dcvData.registry = localHsioRegistry_ck ;

    evc_Pgid testPins = evc_Pgid(intPgid);

    dcvData.title="hsiox_ck:Register"; 
    HSIO_RegisterTest regDiag(&dcvData, testPins);
    return DcvTask::convertStatus(regDiag.runDcvTask());
}
