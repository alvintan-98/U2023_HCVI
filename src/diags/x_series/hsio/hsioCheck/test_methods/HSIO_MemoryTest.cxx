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
// Module: HSIO_MemoryTest.cxx
//
// Purpose: Contains HSIO Memory Test definition.
//
// History:
//          2011/07/06 armkhach      SPR 135809 Added HSIO_Memmory_Test function
//                                              to use it in UNISON
//          2009/08/25 Adel Sawaya.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#include "diagOpVar.hxx"
#include "memDiag.hxx"
#include "HSIO_MemoryTest.hxx"
#include "HsioDcvLibrary.hxx"
#include "UDSDiagSupport.h"  //For UDS Diag Support Lib

/*******************************************************************/
/******************** Initiallize data References ******************/
/*******************************************************************/
extern boolean isExtendedMode;

// The elements on the following arrays should be initialized in the following order.
const int32 ADDR_REG_ARR[] =     {SJITTERIX,STXSLIX,SRXSLIX,STXSPIX,SRXSPIX,STXSOIX,SRXSOIX,STXSAIX,SRXSAIX,STXDSRCIX, S10PN10PAD,S10P10PNAD,SRXBRIX,STXBRIX,SSDRIX};
const int32 WRDATA_REG_ARR[] =   {SJITTERDA,STXSLDA,SRXSLDA,STXSPDA,SRXSPDA,STXSODA,SRXSODA,STXSADA,SRXSADA,STXDSRCDA,S10PN10PDA,S10P10PNDA,SRXBRD,STXBRD,SSDRDA};
const int32 WRPROTECT_REG_ARR[]= {0x0,      0x0,    0x0,    0x0,    0x0,    0x20000400,0x20000400,0x40,0x40,0x0,      0x0,       0x0,       0x0,   0x0,   0x0,     0x04000400};
const uint32_t WRMASK_REG_ARR[]    ={0xffffffff,0xffffffff,0xffffffff,0xffffffff,0xffffffff,0x1fffe3ff,0x1fffe3ff,0x3c,0x3c,0xffffffff,0x3ff,0x3ff,0xffffffff,0xffffffff,0xffffffff,0x03ff03ff};

const char* MEMSUBTEST_PAT_TITLE[] = {"IncrPatTest", "DecrPatTest", "Prime13Test", 
									  "Prime13NotTest", "AlternatingA5Test", "Alternating5ATest"};
const int MEMSUBTEST_PAT[]={33,34,13,13,2,2}; // needs to stay in sequence
boolean SUBTST_ENABLED[] = {
		true,  /* IncrPatTest */
		true,  /* DecrPatTest */
		true,  /* Prime13Test */
		true,  /* Prime13NotTest */
		true,  /* AlternatingA5Test*/
		true,  /* Alternating5ATest */};
	
unsigned int _data[]={0x00000000, 0x11111111, 0x22222222, 0x33333333, 0x44444444, 0x55555555, 0x66666666,
			          0x77777777, 0x88888888, 0x99999999, 0xaaaaaaaa, 0xbbbbbbbb, 0xcccccccc, 0xdddddddd,
			          0xeeeeeeee, 0xffffffff};

VX6MemDiags _M_md;
evc_Pgid _M_pinId;
boolean _M_fullTest =true;
boolean _M_useAllPinWrite=false;// don't use all pin writes because the SSDRDA Index is fmt16 and the data is fmt4.
boolean _M_uniquePinMemWrite=false;
boolean _M_autoIncrement=true;
int _M_majorCarrySpan=32;
const char* _M_patternFile;
const char* _M_timingFile;
boolean _M_periodStepEnable=false;
tr_float_t* _M_periodStart;
tr_float_t* _M_periodStop;
tr_float_t* _M_periodStep;
int _M_patternSelection=33; //33,34,13,13,2,2
boolean _M_simulateErrors=false;
int _M_noDataElements=0;
int _data_00=0x0;
int _data_01=0x0;
int _data_02=0x0;
int _data_03=0x0;
int _data_04=0x0;
int _data_05=0x0;
int _data_06=0x0;
int _data_07=0x0;
int _data_08=0x0;
int _data_09=0x0;
int _data_10=0x0;
int _data_11=0x0;
int _data_12=0x0;
int _data_13=0x0;
int _data_14=0x0;
int _data_15=0x0;
int _data_16=0x0;
int _data_17=0x0;
int _data_18=0x0;
int _data_19=0x0;
int _data_20=0x0;
int _data_21=0x0;
int _data_22=0x0;
int _data_23=0x0;
int _data_24=0x0;
int _data_25=0x0;
int _data_26=0x0;
int _data_27=0x0;
int _data_28=0x0;
int _data_29=0x0;
int _data_30=0x0;
int _data_31=0x0;
tm_rslt _M_testResult=NO_TEST;
int _M_noOfMemoriesTested=0;
int _M_noOfFailedMemories=0;
int _M_firstWordAddress=0;
int _M_endWordAddress=1024;
boolean _M_useInstalledForConfig=false;
int  _M_addressRegProtectBits=0;
int _M_writeProtectBits=0;
int _M_mask=0xffffffff;
int _M_pinIncrement=4;
char _M_idReg[]="PEXBID";
char _M_boardName[] = {"HSIO"};
int32 _M_addressRegInfo = SJITTERIX;
int32 _M_writeDataRegInfo = SJITTERDA;
int32 _M_readDataRegInfo= SJITTERDA;
int _M_firstPin=0; // TODO: change it to the correct pin starts
///int _M_endPin=presentPinArraySize;// TODO: change it to the correct pin end
int _M_loopStart=WriteOperation;
int _M_endLoop=EndOperation;
int _M_noVectPerWord=1;

// The folowing constructor is implementing the structure defined in /vobs/src/include/VX6/memDiagContext.hxx.
memDiagContext::memDiagContext(const char* TestMethodName) :
	DiagContextBase(TestMethodName), 
	md(_M_md), 
	number_of_columns(1),                           // number of argument coulmns. Will always be 1 for HSIO.
	head(ev_ts->TesterHWConfig.GetTestHead()),      // head number. 
	pinInfo(head, _M_pinId),                        // pin information.
	fullTest( _M_fullTest ),                        // Major Carry when false, Full when true.
	//md.TestMode == VX6MemDiags::FullReadCompare),
	useAllPinWrite( &_M_useAllPinWrite),            // Use All pin write if true.
	uniquePinMemWrite(&_M_uniquePinMemWrite),       // When true, Write unique values into adjacent pin memories at the same address.
	autoIncrement(  true),                          // Increment manually if true.
	majorCarrySpan( _M_majorCarrySpan),             // When major carry mode, span of memory centered on integral powers of two to test (plus one). 
	PatternFile( (EV_String*)_M_patternFile ),      
	TimingFile(  (EV_String*) _M_timingFile),       
	PeriodStepEnable( &_M_periodStepEnable ),
	PeriodStart( _M_periodStart  ),
	PeriodStop(_M_periodStop),
	PeriodStep(_M_periodStep),
	patternSelection(&_M_patternSelection),         // Pattern to use in test.
	simulateErrors(_M_simulateErrors),
	noDataElements(&_M_noDataElements),             // Number of Data Elements.
	data_00(&_data_00),
	data_01(&_data_01),
	data_02(&_data_02),
	data_03(&_data_03),
	data_04(&_data_04),
	data_05(&_data_05),
	data_06(&_data_06),
	data_07(&_data_07),
	data_08(&_data_08),
	data_09(&_data_09),
	data_10(&_data_10),
	data_11(&_data_11),
	data_12(&_data_12),
	data_13(&_data_13),
	data_14(&_data_14),
	data_15(&_data_15),
	data_16(&_data_16),
	data_17(&_data_17),
	data_18(&_data_18),
	data_19(&_data_19),
	data_20(&_data_20),
	data_21(&_data_21),
	data_22(&_data_22),
	data_23(&_data_23),
	data_24(&_data_24),
	data_25(&_data_25),
	data_26(&_data_26),
	data_27(&_data_27),
	data_28(&_data_28),
	data_29(&_data_29),
	data_30(&_data_30),
	data_31(&_data_31),
	testResult(&_M_testResult),                     // Test result entity in Test Tool.
	noOfMemoriesTested(&_M_noOfMemoriesTested),
	noOfFailedMemories(&_M_noOfFailedMemories),
	firstWordAddress(_M_firstWordAddress),
	endWordAddress( _M_endWordAddress),
	useInstalledForConfig(_M_useInstalledForConfig),
	addressRegProtectBits(_M_addressRegProtectBits), 
	writeProtectBits( _M_writeProtectBits),
	mask(  _M_mask),
	pinIncrement( _M_pinIncrement), 
	idReg( _M_idReg),
	BdName((NewString)_M_boardName),
	//firstPin(_M_firstPin),
    //endPin(_M_endPin),
	loopStart(_M_loopStart),                        // indicates operations to be perfomed in.
	endLoop (_M_endLoop),                           // One beyond the last operation to be performed.
	noVectPerWord(_M_noVectPerWord),
	tpaIntfc(), args(*tpaIntfc.getArgsPtr()) 
{}

/*to enable and disable tests*/
static boolean isTestEnabled(int tstNum){
	
	boolean shortTestEnabled[] = {
		true,   /* IncrPatTest */
		true,   /* DecrPatTest */
		true,  /* Prime13Test */
		true,  /* Prime13NotTest */
		true, /* AlternatingA5Test*/
		true,  /* Alternating5ATest */};
	
	boolean fullTestEnabled[] = {
		true,  /* IncrPatTest */
		true,  /* DecrPatTest */
		true,  /* Prime13Test */
		true,  /* Prime13NotTest */
		true,  /* AlternatingA5Test*/
		true,  /* Alternating5ATest */};
	
	// make sure the element requested is within the array length
	if (tstNum<0)
		return false;
	else if (tstNum<(sizeof(shortTestEnabled) / sizeof(shortTestEnabled[0]))){ 
		if (isExtendedMode){
			return (fullTestEnabled[tstNum] && SUBTST_ENABLED[tstNum]);
		}
		else{
			return (shortTestEnabled[tstNum]&& SUBTST_ENABLED[tstNum]);
		}
	}
	return false;			
}

void HSIO_MemoryTest::setup()
{
}

void HSIO_MemoryTest::cleanup()
{
}

/* This diag is called from the method BasicChk and it uses the MEM class 
   to test the memories on the HSIO.It initialize the memDiagContext structure and passes
   it to the memory test routine (to the TPA). The routine is called multiple times depending if a full
   version of the test is run or the long version (see isTestEnabled() function ). 
   Return one of these: DcvPass, DcvFail, DcvHalted
*/
DcvStatus HSIO_MemoryTest::Test()
{
	bool status = true ;  //pass
	int totalTests = 0;
	int totalFails = 0;  
	memDiagContext memCtxt("HSIOMemDiags");
	bool isHalted=false;
	EV_Pgid currPin;
	//EV_Pgid testPins(EV_Pgid::NameToPin("ALL_serdes")); 

	evPinIterator pinInfo_Iter( _pinId);
	int i ;
	memCtxt.column=0;
	memCtxt.columnName   = new char[100];
	char subTitle[256];

	//	UTL_RESOURCE_MANAGER* UtlResourceManager = UTL_RESOURCE_MANAGER::instance();

	DiagOpVar        ExtMode("ExtendedMode", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
    isExtendedMode  = ExtMode.Boolean();

	memCtxt.criteria.set(HexFormat);
	memCtxt.criteria.setErrorPresent(); 

	//	HsioPinGroupFilter filtByPin(_pinId, 0);// filter per pin
	//	DiagPinInfo dPinInfo(0,(evc_Pgid)filtByPin.DlogGroup());
	//	memCtxt.pinInfo=dPinInfo;

	int memIdx=0; //Need to loop on all mems available
	int AddPatArraySize = { sizeof(ADDR_REG_ARR) / sizeof(ADDR_REG_ARR[0]) }; //Numbers of Address memories to be tested
	int DataPatArraySize = { sizeof(WRDATA_REG_ARR) / sizeof(WRDATA_REG_ARR[0]) }; //Numbers of Data memories to be tested

	DiagRegInfoIterator iter; 
	const DiagRegInfo*  p;

	// The following are used by all version of the memory diagnostic.
	
	memCtxt.args.bits.fullTest         = memCtxt.fullTest;
	memCtxt.args.LoopCount             = 1;
	memCtxt.args.bits.write            = 1;
	memCtxt.args.BdName                = _M_boardName;

	// Loop on all memory blocks
	for (memIdx=0; ((memIdx < AddPatArraySize) && (memIdx < DataPatArraySize )); memIdx++){
		if(_MemToTest!=WRDATA_REG_ARR[memIdx]) 
			continue;

		boolean notFoundAddr=true, notFoundData=true;
		for (p = iter.startLoop(); p&&(notFoundAddr||notFoundData); p = iter.nextNode()) { // loop until address and Index is found
			if(ADDR_REG_ARR[memIdx]==p->regId){
				memCtxt.addressRegInfo=p;
				notFoundAddr=false;
			}
			if (WRDATA_REG_ARR[memIdx]==p->regId){
				// printf("Find %-17s ", p->name);
				memCtxt.writeDataRegInfo=p;
				memCtxt.readDataRegInfo=p;
				memCtxt.mask=(p->read_mask)&(p->write_mask)&WRMASK_REG_ARR[memIdx];
				notFoundData=false;
				memCtxt.pinIncrement=p->format;
				memCtxt.writeProtectBits=WRPROTECT_REG_ARR[memIdx];
			}	  
		}
	
		memCtxt.args.addressRegister       = memCtxt.addressRegInfo->regId;
		memCtxt.args.mask                  = memCtxt.mask; 
		memCtxt.args.writeProtectBits      = memCtxt.writeProtectBits;   
		memCtxt.args.addressRegProtectBits = memCtxt.addressRegProtectBits;
		memCtxt.args.dataRegister = memCtxt.writeDataRegInfo->regId;


	   for (i = 0; i < PinsPerTpa; i++) 
		   memCtxt.present[i] = FALSE;
  
	   int fmtFlt= ((memCtxt.pinIncrement&0x20)==0x20)? 5 : ((memCtxt.pinIncrement&0x10)==0x10)? 4 :
		   ((memCtxt.pinIncrement&0x8)==0x8)? 3 : ((memCtxt.pinIncrement&0x4)==0x4)? 2 :
		   ((memCtxt.pinIncrement&0x2)==0x2)? 1 : ((memCtxt.pinIncrement&0x1)==0x1)? 0: 2;
	   
	   HsioPinGroupFilter filtByPinIncr(_pinId, fmtFlt);
	   evPinIterator pinInfoByPinIncr(filtByPinIncr.DlogGroup());
		pinInfoByPinIncr.Start();	
		int firstHsioRes = UTL_GetFirstHsioResource();
		for (currPin = pinInfoByPinIncr.Next(); !pinInfoByPinIncr.Done(); currPin = pinInfoByPinIncr.Next()){
			int32 hsioChan = currPin.GetTCResource(1);
			int32 hsioInstPin =  hsioChan - firstHsioRes; //0..255
			if (hsioInstPin<PinsPerTpa)
				memCtxt.present[hsioInstPin]=true;
		}
		
		//Calculate firstPin and endPin
		//NOTE: This is actually the first and last instance of whatever format
		//we are testing.  For example, when using testing a format 16 memory,
		//the max endPin value will be 31 for a 512 pin system.
		for (i = 0; (i < PinsPerTpa) && !memCtxt.present[i]; i++) ;
		memCtxt.firstPin = i;

		for (i = PinsPerTpa - 1; (i >= 0) && !memCtxt.present[i]; i--) ;
		memCtxt.endPin   = (i + 1);
		for (int k=0; k<6; k++){
			SUBTST_ENABLED[k]=true;
		}
		memCtxt.autoIncrement=true;

		if (memCtxt.readDataRegInfo->regId==SSDRDA){ // this is the 64M memory
			memCtxt.noVectPerWord=1; // I think this will skip addresses and the test will be fatser
			if (!DiagSupportLib::GetCharParameter("MemDepth", memCtxt.endWordAddress))
			{
				memCtxt.endWordAddress=0x2000;
			}
		}
		else if ((memCtxt.readDataRegInfo->regId==SRXBRD)||(memCtxt.readDataRegInfo->regId==STXBRD)){
			memCtxt.endWordAddress=0x2000;//8192
			memCtxt.noVectPerWord=1;//8;
		}
		else if (memCtxt.readDataRegInfo->regId==SJITTERDA){
			memCtxt.endWordAddress=0x200; //512
			memCtxt.noVectPerWord=1;
		}
		else if ((memCtxt.readDataRegInfo->regId==S10P10PNDA)||(memCtxt.readDataRegInfo->regId==S10PN10PDA)){
			memCtxt.autoIncrement=false;
			memCtxt.endWordAddress=0x400; //1024
			memCtxt.noVectPerWord=1;
		}
		else if (memCtxt.readDataRegInfo->regId==STXDSRCDA){
			memCtxt.endWordAddress=0xf; //16
			memCtxt.noVectPerWord=1;
		}
		else {
			memCtxt.endWordAddress=0x400; //1024
			memCtxt.noVectPerWord=1;	
		}



		//depends on the subtests enabled, loop on all subtests.
		//loop on all patterns to be tested.
		int memSubTestArraySize = { sizeof(MEMSUBTEST_PAT_TITLE) / sizeof(MEMSUBTEST_PAT_TITLE[0]) };
		for (int subTst=0; subTst < memSubTestArraySize; subTst++){
			if (tr_sp->reset_flag != EVs_RUN_MODE) {
				isHalted=true;
				break;
			}
			if (!isTestEnabled(subTst)) //skip the subtest if it is not enabled
				continue;
			
			sprintf(subTitle, "%s(%dof%d) %s ",(char*)memCtxt.readDataRegInfo->name , (memIdx+1),AddPatArraySize,
					MEMSUBTEST_PAT_TITLE[subTst]);
			memCtxt.columnName=subTitle;
			memCtxt.patternSelection[0]=MEMSUBTEST_PAT[subTst];
			memCtxt.noOfMemoriesTested[0]=memCtxt.noOfFailedMemories[0]=0;

			memCtxt.noDataElements[0]=0;
			if (!strcmp(MEMSUBTEST_PAT_TITLE[subTst],"Prime13Test")){
				memCtxt.noDataElements[0]=13;
				for (int nodlem=0;nodlem<memCtxt.noDataElements[0];nodlem++)
					memCtxt.args.Pat[nodlem]=_data[nodlem];
			}
			if(!strcmp(MEMSUBTEST_PAT_TITLE[subTst],"Prime13NotTest")){
				memCtxt.noDataElements[0]=13;
				for (int nodlem=0, nodlem_not=12;nodlem<memCtxt.noDataElements[0];nodlem++,nodlem_not--)
					memCtxt.args.Pat[nodlem]=_data[nodlem_not];
			}
			if (!strcmp(MEMSUBTEST_PAT_TITLE[subTst],"AlternatingA5Test")){
				memCtxt.noDataElements[0]=2;
				memCtxt.args.Pat[0]= 0xaaaa5555;
				memCtxt.args.Pat[1]= 0x5555aaaa;
				memCtxt.data_00[0]=0x5555aaaa;
			}
			if(!strcmp(MEMSUBTEST_PAT_TITLE[subTst],"Alternating5ATest")){
				memCtxt.noDataElements[0]=2;
				memCtxt.args.Pat[0]= 0x5555aaaa;
				memCtxt.args.Pat[1]= 0xaaaa5555;
				memCtxt.data_00[0]=0x5555aaaa;
			}			

			memCtxt.determineTargetMemoryRange();
			domemDiag(memCtxt);
			if (tr_sp->reset_flag != EVs_RUN_MODE){
				isHalted=true;
				continue;
			}

			totalTests += memCtxt.noOfMemoriesTested[0];
			totalFails += memCtxt.noOfFailedMemories[0];

			//memCtxt.criteria.displayFailPinList();
		}

	} // for (memIdx=0;

	//	memCtxt.criteria.displayTestSummary();
	//delete [] memCtxt.columnName;

	system_reset((ev_RTLS_sys_resources) (RESET_DCV));
	
	if (isHalted) // if the reset is pushed.
		return DcvHalted;

	status  = totalFails ?  false : true ;

	if ( status == true ) 
		return DcvPass ;
	else 
		return DcvFail ;
}

// ==========================================
// Begin code moved over from TM
// ==========================================

CCV_STATE HSIO_Memory_Test(int intPgid)
{
	from_dcv_controller dcvData ;
	dcvData.type = DcvCheckType; 
	dcvData.registry= localHsioRegistry_ck ;

	EV_Pgid testPins = EV_Pgid(intPgid);
	dcvData.PinG = &testPins;

	tr_write_int(EXECMODE,~0, 0x30000, 0);// enable a delay of 2us in HSIO for every tr_write 
	
	const char *taskName;
	if (!DiagSupportLib::GetTaskParameter("DCV_TASK_NAME", taskName, "_NO_TASK_")){
		cout << "DiagSupportLib::GetTaskParameter() for " << taskName << " could not be found" << endl ;
		return CCV_NOT_RUN;
	}
	dcvData.title = taskName;  //"hsiox_ck:Mem SJITTERDA, etc"; 
	typedef map <std::string, int32> nameTrans_type;
	nameTrans_type nameTrans;
	//Build translation table of task names to int32
	nameTrans["hsiox_ck:Mem SJITTERDA"]  = SJITTERDA;
	nameTrans["hsiox_ck:Mem STXSLDA"]    = STXSLDA;
	nameTrans["hsiox_ck:Mem SRXSLDA"]    = SRXSLDA;
	nameTrans["hsiox_ck:Mem STXSPDA"]    = STXSPDA;
	nameTrans["hsiox_ck:Mem SRXSPDA"]    = SRXSPDA;
	nameTrans["hsiox_ck:Mem STXSODA"]    = STXSODA;
	nameTrans["hsiox_ck:Mem SRXSODA"]    = SRXSODA;
	nameTrans["hsiox_ck:Mem STXSADA"]    = STXSADA;
	nameTrans["hsiox_ck:Mem SRXSADA"]    = SRXSADA;
	nameTrans["hsiox_ck:Mem STXDSRCDA"]  = STXDSRCDA;
	nameTrans["hsiox_ck:Mem S10PN10PDA"] = S10PN10PDA;
	nameTrans["hsiox_ck:Mem S10P10PNDA"] = S10P10PNDA;
	nameTrans["hsiox_ck:Mem SRXBRD"]     = SRXBRD;
	nameTrans["hsiox_ck:Mem STXBRD"]     = STXBRD;
	nameTrans["hsiox_ck:Mem SSDRDA"]     = SSDRDA;
	
	int32 taskSelect;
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

	//Create instance of task
	HSIO_MemoryTest memoryDiag(&dcvData, testPins, taskSelect);
	//Run task
	return DcvTask::convertStatus(memoryDiag.runDcvTask());
}
