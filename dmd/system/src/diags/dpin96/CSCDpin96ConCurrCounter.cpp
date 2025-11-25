#include "CSCDpin96ConCurrCounter.h"

#include <iostream>
#include <string>
#include <sstream>
#include <unistd.h>
#include <set>
#include <vector>
#include <map>

///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

#include "TestIDRegistry_chk.h"


using namespace std;
using namespace csc;
using namespace CSC::DMD;
using namespace CSC::Diag::Dpin96;
using namespace CSC::Diag;
using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;

CSCDpin96ConCurrCounter::CSCDpin96ConCurrCounter() 
{
 	m_MsgIf       = CSCMessageDriverInterface::getInstance();  
	m_dpin96CardImp = 0;
}



CSCDpin96ConCurrCounter::~CSCDpin96ConCurrCounter ( )
{
	if (m_dpin96CardImp) {
		delete m_dpin96CardImp;
		m_dpin96CardImp = 0;
	}	
}
void CSCDpin96ConCurrCounter::vectorVMSetup( unsigned int vecStart,
	unsigned int vecSize, unsigned int scalar ){

	unsigned int nVector, vecStop;
	UINT32 value;

	vecStop = vecStart + vecSize;
	/* reset the VLC and the VLD */
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VLC_CSR, dpin96::VMC_CSR_RESET );	
	MicroSecDelay::wait( 1000);
	/* set to auto fetch and auto flush */
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VLC_CSR, dpin96::VMC_AUTO_FETCH_N_FLUSH );

	/* set the VLC vector pointer */
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VLD_PTR, vecStart );
	for( nVector = vecStart; nVector < vecStop-1; nVector++){
		/* we put all 0 into the vector, except the last one */	
		m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
			A_VMC_VLC_DIRECT_ACCESS_0, ((nVector/scalar)%2)?0:0x80000000);
		m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
			A_VMC_VLC_DIRECT_ACCESS_1, 0);
		m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
			A_VMC_VLC_DIRECT_ACCESS_2, 0x11110000);
		m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
			A_VMC_VLC_DIRECT_ACCESS_3, 0x11111111);
		m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
			A_VMC_VLC_DIRECT_ACCESS_4, 0x22222222);
		m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
			A_VMC_VLC_DIRECT_ACCESS_5, 0x33332222);
		m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
			A_VMC_VLC_DIRECT_ACCESS_6, 0x33333333);
		/* increment the vector pointer */
		m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
			A_VMC_VLC_CSR, dpin96::VMC_INC_PTR_VAL );
	}
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VLC_DIRECT_ACCESS_0, 0);
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VLC_DIRECT_ACCESS_1, 1);
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VLC_DIRECT_ACCESS_2, 0x11111f00);
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VLC_DIRECT_ACCESS_3, 0x11111111);
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VLC_DIRECT_ACCESS_4, 0x22222222);
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VLC_DIRECT_ACCESS_5, 0x33332222);
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VLC_DIRECT_ACCESS_6, 0x33333333);

	/* flush the change into the RAM */
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VLC_CSR, dpin96::VMC_FLUSH_NOW_VAL );
	/* a dummy read */
	m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VLC_CSR, value );
}

void CSCDpin96ConCurrCounter::VMCSequencer_Init( unsigned int vecStart ){

	UINT32 result;
	
	/* reset the sequencer */
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_CSR, dpin96::VMC_CSR_RESET);
	/* a dummy read */
	m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_CSR, result );
	MicroSecDelay::wait( 100);
	
	/* set the run vector base to 0*/
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_PVC_RUN_BASE, 0);

	/* set the start vector address pointer in the VMC */
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_PVC_RUN_PTR, vecStart );
	/* set to disable mode */
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_CSR, RUNMODE_ENA );	
	/* initialize the sequencer */ 
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_CSR, 0x400 );
	/* performs 2 dummy read after seq init */
	m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_CSR, result );
	m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_CSR, result );
	MicroSecDelay::wait( 100);
	/* set to run enable mode */
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_CSR, RUN_ENA );	
	/* set the sequencer to local run mode */
	/* a dummy read */
	m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_CSR, result );
	

	/* set the local controller register */
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_LOCAL_CTRLR, LOOPBACK_LOCAL | PERIOD_50NS | 
		USE_EMU_ADDR );

	/* reset the OMNI emu address */
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_DBG_EMU_ADDR, 0);
		
}

void 	
CSCDpin96ConCurrCounter::init(unsigned int slot)
{
	p_slot = slot;

         Core::InstrumentInfo const * instInfo(m_MsgIf->getInstInfoObj(slot));
   
	// create services layer card imp to access the registers.
	m_dpin96CardImp = new CSCDPIN96CardImp(instInfo, slot, " ");
	m_dpin96CardImp->init(0);
	
	/*setup the vector in the VM first */
	vectorVMSetup(VMCVECTORSTART_NUM, VMCVECTOR_SIZE, 4 );

	/* setup the sequencer */
	VMCSequencer_Init(VMCVECTORSTART_NUM);

	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_CSR, LOCAL_RUNMODE | RUN_ENA | STILSIZE_15);	
	

}
int CSCDpin96ConCurrCounter::run_controller( UINT32 runmode, UINT32 timeout ){

	UINT32 runstatus;
	
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_LOCAL_CTRLR, runmode );

	/* make sure the controller is not in running state */
	while( timeout-- ){
		m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_MemCtrl_0,
			A_VMC_VGEN_LOCAL_CTRLR, runstatus );
		if((runstatus & (1<<RUNSTATUS_BIT))==0){
			break;
		}
	}	
	if( timeout==0){
		m_dlog->DLogTestMessage(1,"Local controller Timeout");
		return -1;
	}
	return 0;
} 
			
/* this routine will step the VMC sequencer for 1 vector,
   and do the compare of the counters and status with the 
   input number
*/
int CSCDpin96ConCurrCounter::compareCounters( 
	UINT32 vecStart, UINT32 vecSize,
	UINT32 counterState, UINT32 emuAddr,
	UINT32& ctrOmni, UINT32& ctrVmc, 
	UINT32& ctrConCurr, UINT32& ctrStatus, UINT32& conErrVal, UINT32 runMode ){
	UINT32 counter, status, result, errVal;

	/* generate the result from the vector */
	
	genResult( vecStart, vecSize, counterState, emuAddr,
		ctrOmni, ctrVmc, ctrConCurr, ctrStatus, conErrVal );
	
	if( runMode == SEQOP_STEP ){
		/* only if this is stepping mode, then 
 			it will be set inside the routine,
			if it is the run mode, it need to be set 
			outside of the routine
		*/
		result = run_controller( runMode, RUN_TIMEOUT);
		if( result < 0){
			return 1;
		}
	}
	/* read the all the counters and status value */
	/* read the OMNI counter */
	m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_TAGGED_COUNT_OMNI, counter );
	if( counter != ctrOmni ){
		sout<<"Omni counter failed, expected "<<dec<<ctrOmni<<" got "<<counter<<endl;
		LogMessage(1,sout);
		return 1;
	}
	/*read the vmc counter */
	m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_TAGGED_COUNT_VMC, counter );
	if( counter != ctrVmc ){
		sout<<"VMC counter failed, expected "<<dec<<ctrVmc<<" got "<<counter<<endl;
		LogMessage(1,sout);
		return 1;
	}
	/* read the concurrent counter */
	m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_CONCURRENT_COUNT, counter );
	if( counter != ctrConCurr ){
		sout<<"concurrent counter failed, expected "<<dec
			<<ctrConCurr<<" got "<<counter<<endl;
		LogMessage(1,sout);
		return 1;
	}
	/* read the counter status register */
	m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_CSR, status );
	status = (status >>CSR_STATUS_BIT) & CSR_STATUS_MASK;
	if( status != ctrStatus ){
		sout<<"Counter status failed, expected "<<ctrStatus<<" got "<<status<<endl;
		LogMessage(1,sout);
		return 1;
	}
	/* read the counter error value register */
	m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_MemCtrl_0,
    A_VMC_VGEN_CONCURRENT_ERR_VAL, errVal );
		if( errVal != conErrVal ){
			sout<<"Counter Err Value failed, expected "<<conErrVal<<" got "
				<<errVal<<endl;
			LogMessage(1,sout);
			return 1;
		}	
			
	return 0;
}

/****************************************
 * generate result for the concurrent counter
 * the result will be used to compare with 
 * the actual reading from the registers
 ****************************************/
void CSCDpin96ConCurrCounter::genResult( UINT32 vecStart, UINT32 vecSize,
	UINT32 counterState, UINT32 emuAddr,
	UINT32& omniCtr, UINT32& vmcCtr, UINT32& conCtr, UINT32& ctrStatus,
	UINT32& conErrVal ){

	int nVector, vecStop;
	int omniState=0; 
	int vmcState=0;
	UINT32 value;

	vecStop = vecStart + vecSize;	
	if( counterState == 0){
		/* if no counters is enable, left everything alone and exit */
		return ;
	}	
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VLD_PTR, vecStart );
	for( nVector = vecStart; nVector < vecStop; nVector++){
		/* for Omni counter */
		omniState=0;
		if((counterState & CTR_ENABLE_OMNI )&&(emuAddr & TAGGED_EMU_ADD)){
			/* if counter is enable */
			omniState=1;
		}
		/* update the counter with state */
		omniCtr+= omniState;
		/* read all the vector content */
		m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_MemCtrl_0,
			A_VMC_VLC_DIRECT_ACCESS_0, value);
		vmcState=0;
		if((counterState & CTR_ENABLE_VMC )&&( value & TAGGED_VMC_VECTOR)){	
			vmcState=1;
		}
		vmcCtr+=vmcState;
		/* update the concurrent counter */
		if((counterState & CTR_ENABLE_CONCURRENT)&&( vmcState & omniState )){
			conCtr++;
		}
		/* update the concurrent counter status register */
		if( counterState == (CTR_ENABLE_CONCURRENT | CTR_ENABLE_VMC | CTR_ENABLE_OMNI)){
			if(!((conCtr==omniCtr)&&(omniCtr==vmcCtr))){
				/* if all the counter are not equal */
				/* on the first occurrence of the Concurrent error status */
				if((ctrStatus & 0x1)==0){
					ctrStatus |= 1;
					/* copy the concurrent counter in save register */
					conErrVal = conCtr;
					if( omniState ==0){
						ctrStatus &= ~CAUSE_ERROR;
					}else if( vmcState == 0){
						ctrStatus |= CAUSE_ERROR;
					}
				}
			}
		}		
		if((counterState & (CTR_ENABLE_VMC | CTR_ENABLE_OMNI))== 
				(CTR_ENABLE_VMC | CTR_ENABLE_OMNI)){
			/* update the Tagged error bit **/
			ctrStatus = ctrStatus & ( CONCUR_ERROR | CAUSE_ERROR );
			if(!(omniCtr==vmcCtr)){
				/* if all the counter are not equal */
				ctrStatus |= 2;
			}
		}
		/* there is an exit vector Op code in this vector */
		m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_MemCtrl_0,
			A_VMC_VLC_DIRECT_ACCESS_2, value );
		if(( value & OPCODE_MASK )==OPCODE_EXIT ){
			/* if this is a exit code */
			break;
		}			 		
		/* increment the vector pointer */
		m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
			A_VMC_VLC_CSR, dpin96::VMC_INC_PTR_VAL );
	}		
	return;
}	
	
	
/****************************************
 * continue counter test
 *
 * this test will set the VMC sequencer to run through 
 * all the vectors in the VM until it exit
 ****************************************/
int CSCDpin96ConCurrCounter::contCounterTest(UINT32 counterState,
	UINT32 emuAddr, const char *testStr, int index ){
	int result =0;
	UINT32 omniCtr, vmcCtr, conCtr, ctrStatus, conErrVal;
	omniCtr=vmcCtr=conCtr=ctrStatus=conErrVal=0;

	VMCSequencer_Init(VMCVECTORSTART_NUM);	
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_CSR, LOCAL_RUNMODE | RUN_ENA | STILSIZE_15);


	/* enable/disable  counters */
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_CSR, CTR_ENABLE | counterState); 
	/* setup the EMU address */
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_DBG_EMU_ADDR, emuAddr );
	/* start the VMC sequencer to run */
	result |= run_controller(SEQOP_START, RUN_TIMEOUT* VMCVECTOR_SIZE);

	/* compare the counters reading */
	result |= compareCounters( 
		VMCVECTORSTART_NUM, VMCVECTOR_SIZE, counterState, emuAddr,
		omniCtr, vmcCtr, conCtr, ctrStatus, conErrVal, SEQOP_START);

	m_dlog->DLog(
		index,
		testStr,
		!(result),
		true,
		true,
		U_INT,
		"",
		DiagSupportLib::GetSlotNumber(),
		TR_NO_INT);
	
	return result;
} 
	
/****************************************
 * step counter test
 * by stepping the VMC sequencer, this test will
 * make sure that at each step all the concurrent counter
 * reading are as expected
 ****************************************/	
int CSCDpin96ConCurrCounter::stepCounterTest( UINT32 counterState,
	UINT32 emuAddr, UINT32 stepMode, UINT32& vecStart,
	UINT32& omniCtr, UINT32& vmcCtr, UINT32& conCtr, UINT32& conErrVal,
	UINT32 nStep, const char* testStr, int index ){
	
	int result =0;	
	UINT32 ctrStatus;
	if( stepMode == STEP_RESTART ){
		omniCtr=vmcCtr=conCtr=ctrStatus=conErrVal=0;
		/* setup the sequencer */
		VMCSequencer_Init(VMCVECTORSTART_NUM);
		m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
			A_VMC_VGEN_CSR, LOCAL_RUNMODE | RUN_ENA | STILSIZE_15);	
	}
	if( nStep > VMCVECTOR_SIZE ){
		sout<<"Step exceed number of vectors"<<endl;
		sout<<"number of steps="<<nStep<<" number of vectors="<<VMCVECTOR_SIZE<<endl;
		LogMessage(1,sout);
		return 1;
	}
	if( nStep + vecStart > VMCVECTORSTART_NUM + VMCVECTOR_SIZE ){
		sout<<"Step vector out of limits"<<endl;
		LogMessage(1,sout);
		return 1;
	}	
	/* enable/disable the counters */
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
		A_VMC_VGEN_CSR, CTR_ENABLE | counterState );

	for( UINT32 loop=0; loop< nStep; loop++){	
		int scalar;
		UINT32 emuTaggedAddr;
		/* start the test */
		/* step the vector *and compare the counter result*/
		/* no tagged vector */
		/* tag the debug emu register for OMNI */ 
		if(emuAddr & INTERACTIVE_MODE ){
			scalar=emuAddr&(~INTERACTIVE_MODE);
			emuTaggedAddr=((loop/scalar)%2)?0:TAGGED_EMU_ADD;
		}else{
			emuTaggedAddr = emuAddr;
		}
		m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_0,
			A_VMC_VGEN_DBG_EMU_ADDR, emuTaggedAddr );
		result |= compareCounters( 
			vecStart, 1, counterState, emuTaggedAddr,
			omniCtr, vmcCtr, conCtr, ctrStatus, conErrVal, SEQOP_STEP);
		vecStart++;
	}

	m_dlog->DLog(
		index,
		testStr,
		!(result),
		true,
		true,
		U_INT,
		"",
		DiagSupportLib::GetSlotNumber(),
		TR_NO_INT);
		
	return result;
}
		

int
CSCDpin96ConCurrCounter::runTest ( )
{
        //unsigned int  dpin96_Rev;
	//unsigned int  regData;

 	string   brdType;
	string   btype;
	char     slot[5];
	UINT32   omniCtr, vmcCtr, conCtr, conErrVal, vecStart, emuAddr;
	int result = 0;
	//dpin96_Rev = 0x0;
	//regData = 0x0;
	
	btype = "    ";
	sprintf(slot,   "s%-3u", p_slot);//32_to_64_porting
	brdType = btype + slot;   //build name
	/*sout<< "Concurrent Counters tests in slot "<< slot << "..."<< endl << endl;
	
	LogMessage(1,sout);*/

	/***** stepping tests ******/
	vecStart=VMCVECTORSTART_NUM;
	//emuAddr = 0
	emuAddr = TAGGED_EMU_ADD;
	result |= stepCounterTest(		
		0, 
		emuAddr,
		STEP_RESTART, vecStart, omniCtr, vmcCtr, conCtr, conErrVal, STEP_NUM,
		"No Counter Test",
		0);
	emuAddr = INTERACTIVE_MODE | 2;
	result |= stepCounterTest(
		CTR_ENABLE_CONCURRENT|CTR_ENABLE_VMC|CTR_ENABLE_OMNI, 
		emuAddr,
		STEP_CONTINUE, vecStart, omniCtr, vmcCtr, conCtr, conErrVal, STEP_NUM,
		"All Counters Test with emuAddr pattern 2",10);
	emuAddr = INTERACTIVE_MODE | 4;
	result |= stepCounterTest(
		CTR_ENABLE_CONCURRENT|CTR_ENABLE_VMC|CTR_ENABLE_OMNI, 
		emuAddr,
		STEP_CONTINUE, vecStart, omniCtr, vmcCtr, conCtr, conErrVal, STEP_NUM,
		"All Counters Test with emuAddr pattern 4",10);
		emuAddr = TAGGED_EMU_ADD;
	result |= stepCounterTest(
		CTR_ENABLE_CONCURRENT|CTR_ENABLE_VMC,
		emuAddr,
		STEP_CONTINUE, vecStart, omniCtr, vmcCtr, conCtr, conErrVal, STEP_NUM,
		"VMC & ConCurrent Counters Test",10);
	result |= stepCounterTest(
		CTR_ENABLE_CONCURRENT | CTR_ENABLE_OMNI, 
		emuAddr,
		STEP_CONTINUE, vecStart, omniCtr, vmcCtr, conCtr, conErrVal, STEP_NUM,
		"OMNI & ConCurrent Counters Test",10);
	result |= stepCounterTest(
		CTR_ENABLE_CONCURRENT, 
		emuAddr,
		STEP_CONTINUE, vecStart, omniCtr, vmcCtr, conCtr, conErrVal, STEP_NUM,
		"Concurrent Counters only Test",10);
	result |= stepCounterTest(
		CTR_ENABLE_VMC|CTR_ENABLE_OMNI, 
		emuAddr,
		STEP_CONTINUE, vecStart, omniCtr, vmcCtr, conCtr, conErrVal, STEP_NUM,
		"OMNI & VMC Counters Test",10);
	result |= stepCounterTest(
		CTR_ENABLE_VMC, 
		emuAddr,
		STEP_CONTINUE, vecStart, omniCtr, vmcCtr, conCtr, conErrVal, STEP_NUM,
		"VMC Counter only Test",10);
	result |= stepCounterTest(
		CTR_ENABLE_OMNI, 
		emuAddr,
		STEP_CONTINUE, vecStart, omniCtr, vmcCtr, conCtr, conErrVal, STEP_NUM,
		"OMNI Counter only Test",10);

	result |= contCounterTest( 
		CTR_ENABLE_CONCURRENT|CTR_ENABLE_VMC|CTR_ENABLE_OMNI,
		TAGGED_EMU_ADD, "All Counters Test",10);
	result |= contCounterTest(
		CTR_ENABLE_CONCURRENT|CTR_ENABLE_VMC,
		TAGGED_EMU_ADD, "VMC & ConCurrent Counters Test",10);
	result |= contCounterTest(
		CTR_ENABLE_CONCURRENT|CTR_ENABLE_OMNI,
		TAGGED_EMU_ADD, "OMNI & ConCurrent Counters Test",10);
	result |= contCounterTest(
		CTR_ENABLE_VMC|CTR_ENABLE_OMNI,
		TAGGED_EMU_ADD, "OMNI & VMC Counters Test",10);
	result |= contCounterTest(
		CTR_ENABLE_CONCURRENT,
		TAGGED_EMU_ADD, "ConCurrent Counter only Test",10);
	result |= contCounterTest(
		CTR_ENABLE_VMC,
		TAGGED_EMU_ADD, "VMC Counter only Test",10);
	result |= contCounterTest(
		CTR_ENABLE_OMNI,
		TAGGED_EMU_ADD, "OMNI Counter only Test",10);
	
	if( result ){
		return keTR_FAILED;
	}else{	
		return keTR_PASSED; 
	}
}

void
CSCDpin96ConCurrCounter::registerTask()
{
 	// Register("ConCurrent Counter Test",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "Test the concurrent counter for vector generation");

          // DeclareTargetType(csc::keInstrumentType_DPin96);

}

int 
CSCDpin96ConCurrCounter::runTask()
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
	const char* taskName = "ConCurrent Counter Test";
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
	return(result1);

}

