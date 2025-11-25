#pragma once
#ifndef _CSCDPIN96CONCURRCOUNTER_H_
#define _CSCDPIN96CONCURRCOUNTER_H_

#include "DPIN96CardImp.h"
#include <set>
#include <vector>
#include <map>
//#include <string>
// #include <vector>
#include "dcTaskBase.h"



class CSCTHConfigMap;
class CSCMessageDriverInterface;



namespace CSC {
	namespace Diag {
		namespace Dpin96 {

	class CSCDpin96ConCurrCounter : public CTaskBase 
	{

 	public:

    		CSCDpin96ConCurrCounter();
    		~CSCDpin96ConCurrCounter();

    		void registerTask();

    		int runTask();

 	protected:
		int runTest();
		int compareCounters( 
			csc::UINT32 vecStart, csc::UINT32 vecSize,
			csc::UINT32 counterState, csc::UINT32 emuAddr,
			csc::UINT32& ctrOmni, csc::UINT32& ctrVmc, 
			csc::UINT32& ctrConCurr, csc::UINT32& ctrStatus, 
			csc::UINT32& conErrVal, csc::UINT32 runMode );
		int stepCounterTest( csc::UINT32 counterState, csc::UINT32 emuAddr,
			csc::UINT32 stepMode, csc::UINT32& vecStart,
			csc::UINT32& omniCtr, csc::UINT32& vmcCtr, 
			csc::UINT32& conCtr, csc::UINT32& conErrVal, csc::UINT32 nStep,
			const char* testStr, int index);
		int contCounterTest( csc::UINT32 counterState, csc::UINT32 emuAddr,
			const char* testStr, int index);
		void vectorVMSetup( unsigned int vecStart, unsigned int vecSize,
			unsigned int scalar );
		void VMCSequencer_Init( unsigned int vecStart );
		int run_controller( csc::UINT32 runmode, csc::UINT32 timeout );
		void genResult( csc::UINT32 vecStart, csc::UINT32 vecSize,
			csc::UINT32 counterState, csc::UINT32 emuAddr,
			csc::UINT32& omniCtr, csc::UINT32& vmcCtr, 
			csc::UINT32& conCtr, csc::UINT32& ctrStatus, 
			csc::UINT32& conErrVal );

	protected:
		
   		CSCMessageDriverInterface * m_MsgIf ;
    		csc::UINT32                 p_slot;
		std::stringstream    	    sout;		
   
    		void init(unsigned int p_slot);
		CSCDPIN96CardImp* m_dpin96CardImp;	

	};

	} // namespaced dpin96 
    } // namespace Diags
} // namespace CSC

#define STEP_RESTART 1
#define STEP_CONTINUE 0
#define STEP_NUM 8

#define RUNMODE_ENA  0x80
#define RUN_ENA   0x01 | RUNMODE_ENA
#define LOCAL_RUNMODE  0x02 | RUNMODE_ENA

#define STILSIZE_ENA  1<<22
#define STILSIZE_BIT  20
#define STILSIZE_15   (0x1 << STILSIZE_BIT) | STILSIZE_ENA

#define TAGGED_EMU_ADD  0x20000000
#define INTERACTIVE_MODE 0x80000000
#define TAGGED_VMC_VECTOR 0x80000000

#define VMCVECTORSTART_NUM 0
#define VMCVECTOR_SIZE 256

#define CONCUR_ERROR  0x1
#define TAGGED_ERROR  0x2
#define CAUSE_ERROR  0x4


/* sequencer control status register */
#define CTR_ENABLE_BIT  24
#define CTR_ENABLE	8<<CTR_ENABLE_BIT
#define CTR_ENABLE_CONCURRENT  4<<CTR_ENABLE_BIT
#define CTR_ENABLE_VMC	2<<CTR_ENABLE_BIT
#define CTR_ENABLE_OMNI 1<<CTR_ENABLE_BIT

#define CSR_STATUS_BIT  17
#define CSR_STATUS_MASK 0x7
	
/* local controller definitions */
#define PERIOD_BIT   16
#define PERIOD_ENA   0x80<<PERIOD_BIT
#define PERIOD_50NS  (0x4<<PERIOD_BIT )| PERIOD_ENA

#define LOOPBACK_BIT 0
#define LOOPBACK_ENA 0x80<<LOOPBACK_BIT
#define LOOPBACK_LOCAL  (0x4<<LOOPBACK_BIT) | LOOPBACK_ENA
#define USE_EMU_ADDR 0x4 | LOOPBACK_ENA

#define SEQOP_BIT  0x8
#define SEQOP_STEP 0x4<<SEQOP_BIT
#define SEQOP_START 0x1<<SEQOP_BIT
#define SEQOP_STOP 0x2<<SEQOP_BIT

#define RUNSTATUS_BIT 12
#define RUN_TIMEOUT 10

#define OPCODE_BIT 8
#define OPCODE_MASK 0x3<<OPCODE_BIT
#define OPCODE_EXIT 0x1f<<OPCODE_BIT
#define OPCODE_INC  0<<OPCODE_BIT

#endif //_CSCDPIN96CONCURRCOUNTER_H_
