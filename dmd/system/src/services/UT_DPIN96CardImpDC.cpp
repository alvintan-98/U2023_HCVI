#include <iostream>
#include <fstream>

#include "CInstrumentInfo.h"
#include "CException.h"
#include "CSCGenericException.h"
#include "CscDmdApi.h"
                               
#include "DPIN96CardImp.h"
#include "CInstrumentManager.h"

#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"
#include "DPIN96_BI.h"
#include "testerbus/hwaccess/HWContext.h"       // HWContext
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

#include "testerbus/instrument/InstrumentInfo.h"

#ifdef DIAMOND_LINUX
	#include <unistd.h>
	#include <sys/types.h>
	#include <sys/stat.h>
    #include <errno.h>
#endif
#include "csc_rt.h"
#include "dmd_addr.h"
#include "cosmlib/time/MicroSecDelay.h"

using namespace std;
using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;

int testDPIN96DCPPmuADC(
  Core::InstrumentInfo const * instInfo,
  int mod,
  int slot,
  bool simulation);
int testRegReadWrite(Core::RegisterBus & dmdBus, int mod, int slot);
csc::teOnlineMode isOnline();
bool dummyRead( Core::RegisterBus & dmdBus );
bool isPeBusy( Core::RegisterBus & dmdBus );
int result = 0;

int main()
{
    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    vector<CSCTHConfigMap::SlotConfigMap> slotConfigMapVec;
    vector<CSCTHConfigMap::SlotConfigMap>::iterator  configIter;

    pMsgDrvIf->getTestHeadConfig( slotConfigMapVec );

    csc::teInstrumentType instType;

    int module, slot, n;
    
    try {        
        csc::teOnlineMode theOnlineMode = isOnline();
        if (theOnlineMode == csc::keOnline) {
            CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance();
            pIManager->initIM();
            pIManager->initInstruments();
            pIManager->initCleanup();
            for( configIter = slotConfigMapVec.begin(); configIter != slotConfigMapVec.end();
			                    configIter++ ){

                module  = configIter->get_m_module();
	        slot    = configIter->get_m_slot();
	        instType= configIter->get_m_instrumentType();
	        n       = module * csc::KMAX_SLOT + slot;
                Core::InstrumentInfo const * instInfo(pMsgDrvIf->getInstInfoObj( module, slot));

	        switch( instType ){
                case csc::keInstrumentType_DPin96:
                    if (testDPIN96DCPPmuADC(instInfo, module, slot, false) != 0) {
		        cout << "Fail on testDPIN96DCPPmuADC() function" << endl;
			result = 1;
                    }
		    break;

	        default:
	            break;
	        }
	    }
        }    
        else if( theOnlineMode == csc::keOffline){
	    // primarily an online / simulation test
	    ;
        }
        else if( theOnlineMode == csc::keSimulation ){
            if (testDPIN96DCPPmuADC(0, 0, 0, true) != 0){
                cout << "Test DPIN96 DC/PinPMU/ADC on DSIM Failes." << endl;
                result = 1;
            }
	}
        else {
            cout << "Unknown test mode from isOnline() function." << endl;
        }
    } 
    catch (CSCErrorException &e ) {
        result = 10;
    }

    if( result == 0 ){
        cout << "UT_DPIN96CardImpDC Test PASSED!" << endl;
    }else{
        cout << "UT_DPIN96CardImpDC Test FAILED!" << endl;
    }
    return result;
}

bool dummyRead( Core::RegisterBus & dmdBus )
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );
    reg.write(BI_PAGE, 0x4);
    reg.read(0x80008C); // dpin96::IC_SRDS_BSY
    return true;
}

bool isPeBusy( Core::RegisterBus & dmdBus )
{
    csc:: UINT32 timeOut      = 0x00;
    csc:: UINT32 max_time_out = 0x1000;
    csc::UINT32 whichBusyBit  = 0x2;
    csc::UINT32 busyBit       = 0x00;

    dummyRead( dmdBus );  // Why do I need this?

    cout << "Check if PE is Busy " << endl;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );
    reg.write(BI_PAGE, 0x4);
    csc::UINT addr = 0x80008C; // dpin96::IC_SRDS_BSY
    csc::UINT readData = reg.read(addr);
    cout << "Pate Busy" << addr << "\tdata = " <<  readData << endl;
  
    busyBit = readData & whichBusyBit;
    do {
        if(!busyBit ) {
            break;
        }
        MicroSecDelay::wait(1);

        readData = reg.read(addr);
        cout << "Pate is still Busy." << addr << "\tdata = " <<  readData << endl;

        busyBit = readData & whichBusyBit;
        timeOut++;
        
    } while( timeOut < max_time_out);

    if (timeOut == max_time_out) {
        // Time out
        cout << "Time out on Pate Busy." << endl;
	return false;
    }

    return true;
}

// set/get API test
int testRegReadWrite(Core::RegisterBus & dmdBus, int mod, int slot)
{
    csc::UINT pageSel;
    csc::UINT addr;
    csc::UINT32 writeData;
    csc::UINT32 readData;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );
    
    cout << endl;
    cout << "Test DC/PPmu set/get APIs" << endl;

    // load channel to VPM used for API test.    
	// Note: here only load data to VPM reserved system segment, not user area.
    // WHY NOT???
    pageSel = 0x4;                 // IC_0 
    reg.write(BI_PAGE, pageSel);

    // assign first channel to first address of VPM (sys segment)
    cout << "Assign first channel to first address of VPM (sys segment)." << endl; 
    cout << " Write to VPM:" << endl;

    addr = A_IC_VP_MAP_RAM; // ram 0
    writeData = 0x1;      // load first channel (channel 0)
    reg.write(addr, writeData);
    cout << "data = " << hex << writeData << "@ addr = " << hex << addr << endl; 

    dummyRead(dmdBus);

    addr = A_IC_VP_MAP_RAM1; // ram1
    writeData = 0x0;
    reg.write(addr, writeData);
    cout << "data = " << hex << writeData << "@ addr = " << hex << addr << endl; 

    dummyRead(dmdBus);

    addr = A_IC_VP_MAP_RAM2;  // ram2
    writeData = 0x0;
    reg.write(addr, writeData);
    cout << "data = " << writeData << "@ addr = " << hex << addr << endl; 

    dummyRead(dmdBus);

    addr = A_IC_VP_MAP_RAM3;  // ram3
    writeData   = 0x0;
    reg.write(addr, writeData);
    cout << "data = " << hex << writeData << "@ addr = " << hex << addr << endl; 
    
    dummyRead(dmdBus);

    // Read back data from VPM
    cout << "Read back data from the address above from VPM." << endl;
    cout << "Read back " << endl;

    pageSel = 0x4;
    reg.write(BI_PAGE, pageSel);
    addr = A_IC_VP_MAP_RAM;   // Ram0
    readData = reg.read(addr);
    cout << "VPM RAM 0 addr = " << hex << addr << "\tdata = " << hex << readData << endl;

    addr = A_IC_VP_MAP_RAM1;  // ram1
    readData = reg.read(addr);
    cout << "VPM RAM 1 addr = " << hex << addr << "\tdata = " << hex << readData << endl;

    addr = A_IC_VP_MAP_RAM2; // ram 2
    readData = reg.read(addr);

    cout << "VPM RAM 2 addr = " << hex << addr << "\tdata = " << hex <<  readData << endl;

    addr = A_IC_VP_MAP_RAM3;   // ram 3
    readData = reg.read(addr);
    cout << "VPM RAM 3 addr = " << hex << addr << "\tdata = " << hex <<  readData << endl;
    cout << endl;
    
    // assign second channel to second address of VPM (sys segment)
    cout << "Assign second channel to second address of VPM (sys segment)." << endl; 
    cout << " Write to VPM:" << endl;

    addr = A_IC_VP_MAP_RAM + (1 << 2); // ram 0
    writeData = 0x2;      // load second channel (channel 0)
    reg.write(addr, writeData);
    cout << "data = " << hex << writeData << "@ addr = " << hex << addr << endl; 
 
    dummyRead(dmdBus);

    addr = A_IC_VP_MAP_RAM1 + (1 << 2); // ram1
    writeData   = 0x0;
    reg.write(addr, writeData);
    cout << "data = " << hex << writeData << "@ addr = " << hex << addr << endl; 

    dummyRead(dmdBus);

    addr = A_IC_VP_MAP_RAM2 + (1 << 2);  // ram2
    writeData = 0x0;
    reg.write(addr, writeData);
    cout << "data = " << writeData << "@ addr = " << hex << addr << endl; 
                        
    dummyRead(dmdBus);

    addr = A_IC_VP_MAP_RAM3 + (1 << 2);  // ram3
    writeData = 0x0;
    reg.write(addr, writeData);
    cout << "data = " << hex << writeData << "@ addr = " << hex << addr << endl; 

    // Read back data from VPM
    cout << "Read back data from the address above from VPM." << endl;
    cout << "Read back " << endl;

    pageSel = 0x4;
    reg.write(BI_PAGE, pageSel);
    addr = A_IC_VP_MAP_RAM + (1 << 2);   // Ram0
    readData = reg.read(addr);
    cout << "VPM RAM 0 addr = " << hex << addr << "\tdata = " << hex << readData << endl;

    addr = A_IC_VP_MAP_RAM1 + (1 << 2);  // ram1
    readData = reg.read(addr);
    cout << "VPM RAM 1 addr = " << hex << addr << "\tdata = " << hex << readData << endl;

    addr = A_IC_VP_MAP_RAM2 + (1 << 2); // ram 2
    readData = reg.read(addr);
    cout << "VPM RAM 2 addr = " << hex << addr << "\tdata = " << hex << readData << endl;

    addr = A_IC_VP_MAP_RAM3 + (1 << 2);   // ram 3
    readData = reg.read(addr);
    cout << "VPM RAM 3 addr = " << hex << addr << "\tdata = " << hex << readData << endl;
    cout << endl;
    
    // Load user signal id to VPM (USER segment)
    // Load user signal id to VPM (USER segment)
    cout << "Load user signal to VPM. Assign first channel to first signal " << endl; 
    cout << " Write to VPM:" << endl;

    addr = A_IC_VP_MAP_RAM + (0x1000 << 2); // ram 0. User signal start from 4096
    writeData = 0x1;      // load first channel (channel 0)
    reg.write(addr, writeData);
    cout << "data = " << hex << writeData << "@ addr = " << hex << addr << endl; 
        
    dummyRead(dmdBus);

    addr = A_IC_VP_MAP_RAM1 + (0x1000 << 2); // ram1
    writeData   = 0x0;
    reg.write(addr, writeData);
    cout << "data = " << hex << writeData << "@ addr = " << hex << addr << endl; 

    dummyRead(dmdBus);

    addr = A_IC_VP_MAP_RAM2 + (0x1000 << 2);  // ram2
    writeData   = 0x0;
    reg.write(addr, writeData);
    cout << "data = " << writeData << "@ addr = " << hex << addr << endl; 
                        
    dummyRead(dmdBus);

    addr = A_IC_VP_MAP_RAM3 + (0x1000 << 2);  // ram3
    writeData   = 0x0;
    reg.write(addr, writeData);
    cout << "data = " << hex << writeData << "@ addr = " << hex << addr << endl; 

    // Read back data from VPM
    cout << "Read back data from the address above from VPM." << endl;
	cout << "Read back " << endl;

    pageSel = 0x4;
    reg.write(BI_PAGE, pageSel);
    addr = A_IC_VP_MAP_RAM + (0x1000 << 2);   // Ram0
    readData = reg.read(addr);
    cout << "VPM RAM 0 addr = " << hex << addr << "\tdata = " << hex << readData << endl;

    addr = A_IC_VP_MAP_RAM1 + (0x1000 << 2);  // ram1
    readData = reg.read(addr);
    cout << "VPM RAM 1 addr = " << hex << addr << "\tdata = " << hex << readData << endl;

    addr = A_IC_VP_MAP_RAM2 + (0x1000 << 2); // ram 2
    readData = reg.read(addr);
    cout << "VPM RAM 2 addr = " << hex << addr << "\tdata = " << hex << readData << endl;

    addr = A_IC_VP_MAP_RAM3 + (0x1000 << 2);   // ram 3
    readData = reg.read(addr);
    cout << "VPM RAM 3 addr = " << hex << addr << "\tdata = " << hex << readData << endl;
    cout << endl;

    // Load second signal
    cout << "Load user signal to VPM. Assign second channel to second signal " << endl; 
    cout << " Write to VPM:" << endl;

    addr = A_IC_VP_MAP_RAM + (0x1000 << 2) + (1 << 2); // ram 0. User signal start from 4096
    writeData   = 0x2;      // load second channel (channel 1)
    reg.write(addr, writeData);
    cout << "data = " << hex << writeData << "@ addr = " << hex << addr << endl; 
        
    dummyRead(dmdBus);

    addr = A_IC_VP_MAP_RAM1 + (0x1000 << 2) + (1 << 2); // ram1
    writeData = 0x0;
    reg.write(addr, writeData);
    cout << "data = " << hex << writeData << "@ addr = " << hex << addr << endl; 

    dummyRead(dmdBus);

    addr = A_IC_VP_MAP_RAM2 + (0x1000 << 2) + (1 << 2);  // ram2
    writeData = 0x0;
    reg.write(addr, writeData);
    cout << "data = " << writeData << "@ addr = " << hex << addr << endl; 
                        
    dummyRead(dmdBus);

    addr = A_IC_VP_MAP_RAM3 + (0x1000 << 2) + (1 << 2);  // ram3
    writeData   = 0x0;
    reg.write(addr, writeData);
    cout << "data = " << hex << writeData << "@ addr = " << hex << addr << endl; 

    // Read back data from VPM
    cout << "Read back data from the address above from VPM." << endl;
    cout << "Read back " << endl;

    pageSel    = 0x4;
    reg.write(BI_PAGE, pageSel);
    addr = A_IC_VP_MAP_RAM + (0x1000 << 2) + (1 << 2);   // Ram0
    readData = reg.read(addr);
    cout << "VPM RAM 0 addr = " << hex << addr << "\tdata = " << hex << readData << endl;

    addr = A_IC_VP_MAP_RAM1 + (0x1000 << 2) + (1 << 2);  // ram1
    readData = reg.read(addr);
    cout << "VPM RAM 1 addr = " << hex << addr << "\tdata = " << hex << readData << endl;

    addr = A_IC_VP_MAP_RAM2 + (0x1000 << 2) + (1 << 2); // ram 2
    readData = reg.read(addr);
    cout << "VPM RAM 2 addr = " << hex << addr << "\tdata = " << hex << readData << endl;

    addr = A_IC_VP_MAP_RAM3 + (0x1000 << 2) + (1 << 2);   // ram 3
    readData = reg.read(addr);
    cout << "VPM RAM 3 addr = " << hex << addr << "\tdata = " << hex << readData << endl;
    cout << endl;

    dummyRead(dmdBus);

    // Write a data to Planet ATE.
    cout << "Write a data to Planet ATE. " << endl;

    addr = A_IC_CH_REG; // IC_CH_REG
    writeData   = 4096;      
    reg.write(addr, writeData);

    addr = A_PE_CPU_FORCE; // PE_CPU_FORCE
    writeData = 0x3;   // 6 bits for even channel
    reg.write(addr, writeData);
    cout << "Addr = " << hex << addr << ";   Data = " << hex << writeData << endl;

    isPeBusy( dmdBus ); // Wait for Pate write complete.

    dummyRead(dmdBus);
    
    // write another data to another address
    cout << "Write another data to another address" << endl;
    addr = A_PE_DRV_CNTL; //
    writeData = 0x2;   // Planet data is 16 bit data
    reg.write(addr, writeData);
    cout << "Addr = " << hex << addr << ";   Data = " << hex << writeData << endl;

    isPeBusy( dmdBus ); // Wait for Pate write complete.
    dummyRead(dmdBus);

    cout << " Read back data. " << endl;
    addr = A_PE_CPU_FORCE; // PE_CPU_FORCE
    readData = reg.read(addr);
    cout << "Read back @ addr = " << hex << addr << "\t, data = " << hex << readData << endl;

    cout << "Read back data from Central CPU_FORCE register: addr = " << hex << addr << "\t, data = " << hex << readData << endl; 

    return result;
}

int testDPIN96DCPPmuADC(
    Core::InstrumentInfo const * instInfo,
    int mod,
    int slot,
    bool simulation)
{
    Core::RegisterBus & dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"));
    bool status = testRegReadWrite(dmdBus, mod, slot);
    
    return status;

}

csc::teOnlineMode isOnline()
{
    CSCTHConfigMap *pTHConfig            = CSCTHConfigMap::getInstance();
    csc::teOnlineMode thOnLineMode       = pTHConfig->get_THConfigMode();
    return thOnLineMode;
}


