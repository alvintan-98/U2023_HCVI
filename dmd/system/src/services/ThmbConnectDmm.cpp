/**
 *  Copyright(C) Credence Systems Gmbh 2007.
 *  All rights reserved.
 *
 *  ThmbConnectDmm
 * 
 *  Description:   A small tool to switch the relays in the thmb to connect the DMM
 *                 to the bucket. This progam is used by the connectToBucket method
 *                 of the hp meter. Have written a sperate program to prevent depenedencies
 *		   used in the smc.
 *
 *  @author B. Heibler
 *  @reversion 10/08/2007
 *
 *  **********************************************************************
 */                                                               
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include "CSCKalosRT.h"
#include "rt_common.h"
#include "CSCMessageDriverInterface.h"
#include "dmd_addr.h"
#include "UtilImpl.h"
#include "CSCRT_DPIN96RT.h"
#include "rt_common.h"           //for enum values for omni formats               
#include "Util.h"                // wait()
#include "CSCBitScramble.h"
#include "CDPIN96RegDef.h"
#include <sstream>
#include <THMBInterfaceImp.h>

#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"
#include "testerbus/hwaccess/HWContext.h"       // HWContext
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

using namespace std;
using namespace csc;
using namespace CSC::Services::THMB;
using namespace LTXC;

#define DIBU_MODULE 0
#define DIBU_SLOT   9

const unsigned int BPM0_OFFS      = 0x4000;
const unsigned int BPM1_OFFS      = 0x4800;
const unsigned int BPM2_OFFS      = 0x5000;
const unsigned int BPM3_OFFS      = 0x5800;
const unsigned int THMB_OFFS      = 0x6000;


#define THMB_ID     4

#define PAGE_REG    0xFC
#define WORD_SIZE   4

const csc::UINT32 THMB_CAL_RLY0               = 0x0080;
const csc::UINT32 THMB_CAL_RLY1               = 0x0084;

unsigned long g_moduleOffs[] = { 
    BPM0_OFFS, 
    BPM1_OFFS, 
    BPM2_OFFS, 
    BPM3_OFFS, 
    THMB_OFFS 
};


unsigned int readBPMReg(Core::RegisterBus & dmdBus, unsigned int  module, unsigned int  address)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );
    unsigned int data = reg.read(g_moduleOffs[module] + address) & 0xFFFF;
 
    //  wait default delay
    CSCUtilImpl::DMD_wait(1.0e-6);
    return data;
}

void writeBPMReg(Core::RegisterBus & dmdBus, unsigned int module, unsigned int address, unsigned int data)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );
    reg.write(g_moduleOffs[module] + address, data);

    //  wait default delay
    CSCUtilImpl::DMD_wait(1.0e-6);
}

int main(int argc, char *argv[])
{
    try
    {
        int connectModule = 0;
    
        if(argc > 1)
	{
  	   connectModule = atol(argv[1]);
	}
    
        
        CSCMessageDriverInterface *pMsgDrvIF = CSCMessageDriverInterface::getInstance();
        Core::InstrumentInfo const * instInfo(pMsgDrvIF->getInstInfoObj(DIBU_MODULE, DIBU_SLOT));
	THMBInterfaceImp * thmb;
	
	if (! instInfo) {
	#ifdef DEBUG_MODE
 	   printf ("ThmbConnectDmm: No DIBU Detected nothing to do\n");
	#endif
	   exit(0);
	}
        
	if (!readBPMReg(instInfo->getInstr().getBus().getRegisterBus("DmdBus"), 0, 0xC) & 0x1) {
	#ifdef DEBUG_MODE	
	   printf ("ThmbConnectDmm: No THMB Detected nothing to do\n");
        #endif
	   exit(0);
        }

	thmb = new THMBInterfaceImp(instInfo, 0, false); // restored duplicated header files removed

        printf ("ThmbConnectDmm: Connecting DMM to bucket %d\n", connectModule);

	switch(connectModule)
	{
		case 0:
	  	  thmb->switchRelay(K1|K2|K3|K4|K17|K18);
  		  break;
		case 1:
	  	  thmb->switchRelay(K5|K6|K7|K8|K19|K20);
  		  break;
		case 2:
	  	  thmb->switchRelay(K9|K10|K11|K12|K21|K22);
  		  break;
		case 3:
	  	  thmb->switchRelay(K13|K14|K15|K16|K23|K24);
  		  break;
		default:
	          thmb->switchRelay(0);
	}
    }
    catch (CSCException& ex)
    {
        cerr << "ERROR: " << ex.getMessage() << endl;
    }
    catch (exception& ex)
    {
        cerr << "ERROR: " << ex.what() << endl;
    }
	CSCException::clearException();

    return 1;
}

