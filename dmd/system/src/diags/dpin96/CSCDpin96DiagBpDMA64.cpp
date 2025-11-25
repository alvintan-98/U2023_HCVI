#include "CSCDpin96DiagBpDMA64.h"

#include <iostream>
#include <string>
#include <sstream>
#include <set>
#include <vector>
#include <map>
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

#include "TestIDRegistry_chk.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "registers/DPIN96.h" // For /vobs/idrivers/XDB/DMD/derived/register/


#define PATTERN_SIZE  128 
static UINT64 kbuffer[PATTERN_SIZE];

using namespace std;
using namespace csc;
using namespace CSC::DMD;
using namespace CSC::Diag::Dpin96;

using namespace CSC::Diag;
using namespace LTXC;

CSCDpin96DiagBpDMA64::CSCDpin96DiagBpDMA64() 
{
   	m_MsgIf       = CSCMessageDriverInterface::getInstance();  
		m_dpin96CardImp = 0;
}



CSCDpin96DiagBpDMA64::~CSCDpin96DiagBpDMA64 ( )
{
	if (m_dpin96CardImp) {
		delete m_dpin96CardImp;
		m_dpin96CardImp = 0;
	}	
}


void 
CSCDpin96DiagBpDMA64::init(unsigned int slot)
{
	UINT32 addr;
	UINT32 data;
	unsigned int  index;
	csc::UINT64 one_pattern;

	p_slot   = slot;


	// create services layer card imp to access the registers.
	Core::InstrumentInfo const * instInfo(m_MsgIf->getInstInfoObj(slot));
	m_dpin96CardImp = new CSCDPIN96CardImp(instInfo, p_slot, " ");

	/* setup the pattern array */
	/* walking 1s */
	
		/* write to the Dpin history URAM */
	one_pattern = 1;
	for(index=0; index< PATTERN_SIZE/2; index++){
		/* write to the Dpin history URAM */
#if 1 
		m_dpin96CardImp->writePageDPIN96Reg(dpin96::Page_Omni_0, 
			A_PG_LT_FF_DAT0+index*8, one_pattern );
		m_dpin96CardImp->writePageDPIN96Reg(dpin96::Page_Omni_0, 
			A_PG_LT_FF_DAT0+index*8+4, one_pattern >>32 );
		m_dpin96CardImp->writePageDPIN96Reg(dpin96::Page_Omni_0, 
			A_PG_LT_FF_DAT0+(index+(PATTERN_SIZE/2))*8, ~one_pattern );
		m_dpin96CardImp->writePageDPIN96Reg(dpin96::Page_Omni_0, 
			A_PG_LT_FF_DAT0+(index+(PATTERN_SIZE/2))*8+4, (~one_pattern)>>32 );
#endif
		one_pattern = one_pattern << 1;
	}
}

int
CSCDpin96DiagBpDMA64::runTest ( )
{
	//unsigned int  dpin96_Rev;
	//unsigned int  regData;
	csc::UINT64 pattern;

 	string   brdType;
	string   btype;
	unsigned int index;
	char     slot[5];

	//dpin96_Rev = 0x0;
	//regData = 0x0;
	
	btype = "    ";
	sprintf(slot,   "s%-3u", p_slot);//32_to_64_porting
	brdType = btype + slot;   //build name
	sout<< "Testing 64 bit data xfer in slot "<< slot << "..."<< endl << endl;
	LogMessage(1,sout);

	using namespace DMD_DPIN96::DMD;
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(m_dpin96CardImp->getDmdRegBus());

	Cosmos::ArrayOfInt dmaArr((int*)(&kbuffer[0]), sizeof(kbuffer)/4, false);
	reg.dmaRead(DPIN96_OMNI::PG_LT_FF_DAT0_0, dmaArr);

	/* let verify the buffer for the walking one and zero */
	pattern = 1;
#if 1
	/* clear up the URAM after the test, otherwise it will cause hardware failure */
	for(index=0; index< PATTERN_SIZE; index++){
		/* write to the Dpin history URAM */
		m_dpin96CardImp->writePageDPIN96Reg(dpin96::Page_Omni_0, 
			A_PG_LT_FF_DAT0+index*4, 0 );
	}
#endif
	
#if 1
	for(index=0; index<PATTERN_SIZE/2; index++){
		
		sout << "0x" << hex << pattern;
		
		m_dlog->DLog(
			index,
			"Pattern",
			!((kbuffer[index] != pattern )||( kbuffer[index+PATTERN_SIZE/2]!= ~pattern)),
			true,
			true,
			U_INT,
			sout.str().c_str(),
			DiagSupportLib::GetSlotNumber(),
			TR_NO_INT);
		
		/*if(( kbuffer[index] != pattern )||
			( kbuffer[index+PATTERN_SIZE/2]!= ~pattern)){ 
			sout<<"Error: Result pattern mismatched!"<<endl;
			if( kbuffer[index] != pattern ){
				sout<<"Expect:"<<hex<<pattern<<"Got:"<<hex<<kbuffer[index]<<endl;
			}else{
				sout<<"Expect:"<<hex<<~pattern<<"Got:"<<hex
					<<kbuffer[index+PATTERN_SIZE/2]<<endl;
			}
			LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
			return keTR_FAILED;
		}*/
		pattern = pattern << 1;
		
		sout.str("");
	}
	//sout<<"Test passed"<<endl;	
#endif
	//LogMessage(1,sout);

	return keTR_PASSED; 
}

void
CSCDpin96DiagBpDMA64::registerTask()
{
 	// Register("64 bit Transfer Test",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "Test 64 data bit and PCI interrupt pin");

          // DeclareTargetType(csc::keInstrumentType_DPin96);

}

int 
CSCDpin96DiagBpDMA64::runTask()
{
   int result1(keTR_PASSED);
	
   // Get Slot of the board being tested
   std::vector<int> vSlot;
   int iSlot;
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "64 bit Transfer Test";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots. 
   iSlot = vSlot[0];
   DiagSupportLib::SetSlotNumber(iSlot);

   //check if this is the star back plane 
   CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
   if( !pTHConfig->isStarBPM()){
	   m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(),0,0,taskName, "This test is only for Star Backplane");
      return keTR_ABORTED;
   }
   
   try {
      this->init(iSlot);
      result1 = this->runTest();
   }   // try
   catch (CSCErrorException  &e)  {
     cerr << e.getMessage().c_str();
     cerr << e.getInternalMessage().c_str();
   }
   catch (exception  &e)  {
     cerr << e.what() << endl;
   }

   return(result1);

}

