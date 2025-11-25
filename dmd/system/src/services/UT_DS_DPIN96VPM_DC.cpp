//**************************************************************
//
//  Revision Information:
//
//  $Revision: 1 $
//  $Date:  06/16/04 $
//  $Author:    cko $
//
//**************************************************************
//
//  $Workfile:   UT_DS_VPM_DC.cpp$
//
//--------------------------------------------------------------
//
//  Copyright(C) Credence Systems Inc., 2003
//
//  Version:     1.0
//
//  Date:        08/21/03
//
//  Author:      cko
//
//  Description: A unit test of DSIM enabled in Service Layer
//
//  USAGE NOTES
//  Requirements for successful execution of this program.
//
//  * companion program "$DMD/bin/dsim" is running in an
//  	xterm
//  * DMD_TESTER_MODE environment variable is set to "simulation"
//
//--------------------------------------------------------------

#include <cstdlib>
#include <iostream>
#include <string>
#include "dmd_addr.h"
#include "CSCTesterMode.h"
#include "UT_ServicesUtil.h"

#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"
#include "DPIN96_BI.h"
#include "testerbus/hwaccess/HWContext.h"       // HWContext
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo
#include "cosmlib/time/MicroSecDelay.h"

using namespace std;
using namespace csc;
using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;


bool instController_Test( Core::RegisterBus & dmdBus );
bool planetATE_Test     ( Core::RegisterBus & dmdBus );
bool MC_WriteTest       ( Core::RegisterBus & dmdBus );
bool MC_ReadTest        ( Core::RegisterBus & dmdBus );
bool isPeBusy           ( Core::RegisterBus & dmdBus );
bool isDRAMBusy         ( Core::RegisterBus & dmdBus );
bool dummyRead          ( Core::RegisterBus & dmdBus );
bool OMNI_Test          ( Core::RegisterBus & dmdBus );


const csc::UINT32 g_DATA_1= 0x11111111;
const csc::UINT32 g_DATA_2= 0x22222222;
const csc::UINT32 g_DATA_3= 0x44444444;
const csc::UINT32 g_DATA_4= 0x88888888;
const csc::UINT32 g_DATA_5= 0x55555555;
const csc::UINT32 g_DATA_6= 0xAAAAAAAA;

int main(int argc, char *argv[])
{

    int result =0;

    cout << "UT_DSIM " << showbase << hex << endl;

    if (argc > 1){
        cout << " Usage: " << argv[0] << endl;
	exit(1);
    }

    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    vector<CSCTHConfigMap::SlotConfigMap> slotConfigMapVec;
    vector<CSCTHConfigMap::SlotConfigMap>::iterator  configIter;

    int Dpin96BrdOffset =0;

    pMsgDrvIf->getTestHeadConfig( slotConfigMapVec );
    for( configIter= slotConfigMapVec.begin(), Dpin96BrdOffset =0; 
         configIter != slotConfigMapVec.end();
         ++configIter )
    {

         int module                 = configIter->get_m_module();
         int slot                   = configIter->get_m_slot();
         teInstrumentType instType  = configIter->get_m_instrumentType();

         if( instType == csc::keInstrumentType_DPin96 ){

            Core::InstrumentInfo const * instInfo(pMsgDrvIf->getInstInfoObj( module, slot));
            Core::RegisterBus & dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"));
            if( planetATE_Test( dmdBus ) == false ) {
                cout << "Planet ATE test failed" << endl;
                result = 1;
            }
            Dpin96BrdOffset++;
            break;
        }
    }

    if ( Dpin96BrdOffset == 0) {
        cerr << "No DPIN96Brd has been found \n" << endl;
        exit(2);
    }
   
    if (result == 0)
        cout << "UT_DSIM test passed" << endl;
    else
        cout << "UT_DSIM test failed " << endl;
    return result;

} // EOF



bool instController_Test( Core::RegisterBus & dmdBus)
{
    bool      DBUG_ = true;
    csc::UINT pageSel;
    csc::UINT addr;
    csc::UINT readData;
    csc::UINT writeData;

    // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );

    cout << endl;
    cout << "Instrument Controller Test " << endl;
    addr    = 0x830000;           // VP_RAM3
    pageSel = 0x4;                // IC_0 

    reg.write(BI_PAGE, pageSel);
    readData = reg.read(addr);
    if (DBUG_)
        cout << "UT_DSIM read addr:" << addr << " data: " << readData << "\n";

    writeData = 0x123456;
    reg.write(addr, writeData);
    if (DBUG_)
        cout << "UT_DSIM write addr:" << addr << " data: " << writeData << "\n";

    readData = reg.read(addr);
    if (DBUG_)
        cout << "UT_DSIM read addr:" << addr << " data: " << readData << "\n";

    readData &= 0xFFFFFF;
    writeData &= 0xFFFFFF;
    if( writeData !=  readData ) {
        cout << "Inst Controller read/write error @ addr " << addr  << endl;
    }
    return true;
}

bool planetATE_Test( Core::RegisterBus & dmdBus )
{

    UINT32 page  = dpin96::Page_IC_0;
    UINT32 addr  = 0x0;
    UINT32 data  = 0x0;
    //UINT32 offset=   4; 
    UINT32 vpmIndex =0;

    cout << endl;
    cout << "PlanetATE Controller Test " << endl;

    vpmIndex = 4096;
    addr = A_IC_VP_MAP_RAM + vpmIndex * 4;
    data = 0x01 & M_IC_VP_MAP_RAM;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    addr = A_IC_VP_MAP_RAM1 + vpmIndex * 4;
    data = 0x00;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    addr = A_IC_VP_MAP_RAM2 + vpmIndex * 4;
    data = 0x00;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    addr = A_IC_VP_MAP_RAM3 + vpmIndex * 4;
    data = 0x00;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    
    vpmIndex= 4097; // 4097
    addr = A_IC_VP_MAP_RAM + vpmIndex * 4;
    data = 0x02 & M_IC_VP_MAP_RAM;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    addr = A_IC_VP_MAP_RAM1 + vpmIndex * 4;
    data = 0x00;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    addr = A_IC_VP_MAP_RAM2 + vpmIndex * 4;
    data = 0x00;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    addr = A_IC_VP_MAP_RAM3 + vpmIndex * 4;
    data = 0x00;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );
     

    vpmIndex= 4098; // 4098
    addr = A_IC_VP_MAP_RAM + vpmIndex * 4;
    data = 0x04 & M_IC_VP_MAP_RAM;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    addr = A_IC_VP_MAP_RAM1 + vpmIndex * 4;
    data = 0x00;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );
          
    addr = A_IC_VP_MAP_RAM2 + vpmIndex * 4;
    data = 0x00;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    addr = A_IC_VP_MAP_RAM3 + vpmIndex * 4;
    data = 0x00;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );


    
    vpmIndex = 4099; // 4099  all pins
    addr = A_IC_VP_MAP_RAM + vpmIndex * 4;
    data = 0xffffffff & M_IC_VP_MAP_RAM;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );
       
    addr = A_IC_VP_MAP_RAM1 + vpmIndex * 4;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    addr = A_IC_VP_MAP_RAM2 + vpmIndex * 4;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    addr = A_IC_VP_MAP_RAM3 + vpmIndex * 4;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    
    vpmIndex = 4100; // 4100 pin 1 & pin 2
    data = 0x6 & M_IC_VP_MAP_RAM;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );
       
    data = 0x0;
    addr = A_IC_VP_MAP_RAM1 + vpmIndex * 4;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    data = 0x0;
    addr = A_IC_VP_MAP_RAM2 + vpmIndex * 4;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    data = 0x0;
    addr = A_IC_VP_MAP_RAM3 + vpmIndex * 4;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    isPeBusy( dmdBus ); 


    // broacast all pins to 0x7fffff
    data = 4099 ;
    addr = A_IC_CH_REG;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    data = 0x5555;
    addr = A_PE_LVL_DVH;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    isPeBusy( dmdBus );
    
    
    // write pin 1 & pin 2 data 0x320000
    data = 4100 ;
    addr = A_IC_CH_REG;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    data = 0x3113;
    addr = A_PE_LVL_DVH;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    isPeBusy( dmdBus );

    // read all pin
    data = 4099 ;
    addr = A_IC_CH_REG;
    UT_ServicesUtil::writePageReg(page, addr, data , dmdBus);
    
    data = 0x00;
    addr = A_PE_LVL_DVH;
    UT_ServicesUtil::readPageReg(page, addr, data, dmdBus );
    cout << "PIN 0 data = " << data << endl;

    isPeBusy( dmdBus );

     // read pin 1
    data = 4097 ;
    addr = A_IC_CH_REG;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    data = 0x00;
    addr = A_PE_LVL_DVH;
    UT_ServicesUtil::readPageReg(page, addr, data, dmdBus );
    cout << "PIN 1 data = " << data << endl;


    isPeBusy( dmdBus );
    // read pin 2
    data = 4098 ;
    addr = A_IC_CH_REG;
    UT_ServicesUtil::writePageReg(page, addr, data, dmdBus );

    data = 0x00;
    addr = A_PE_LVL_DVH;
    UT_ServicesUtil::readPageReg(page, addr, data, dmdBus );
    cout << "PIN2 data = " << data << endl;

    return true;
}


bool MC_WriteTest( Core::RegisterBus & dmdBus )
{
    csc::UINT pageSel;
    csc::UINT addr;
    csc::UINT readData;
    csc::UINT writeData;

    // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );

    cout << endl;
    cout << "MC_Write_Test" << endl;
     
    pageSel    = 0x8;                 // MC IC_0
    // MC_DM_INI
    addr = 0x803000;
    writeData   = 0x1;
    reg.write(BI_PAGE, pageSel);
    reg.write(addr, writeData);
    cout << "MC_DM_INI ( " << addr << " ) \tData="  << writeData << endl;

    dummyRead( dmdBus );

    // MC_VEC_WDTH
    addr = 0x801060;
    writeData = 0x0;
    reg.write(addr, writeData);
    cout << "MC_VEC_WDTH ( " << addr << " ) \tData="  << writeData << endl;

    addr = 0x803048;
    writeData = 0x0;  // macro S/A/B/C
    reg.write(addr, writeData);
    cout << "MD_DM_MCRO ( " << addr << " ) \tData="  << writeData << endl;

    // MC_VEC_XOR_MOD
    addr = 0x802008;
    writeData = 0x0;
    reg.write(addr, writeData);
    cout << "MD_VEC_XOR_MOD ( " << addr << " ) \tData="  << writeData << endl;

    // MC_DM_ADD_MIN
    addr = 0x80301C;
    writeData   = 0x5;
    reg.write(addr, writeData);
    cout << "MD_DM_ADD_MIN ( " << addr << " ) \tData="  << writeData << endl;

    addr = 0x80301C;
    readData = reg.read(addr);
    cout << "MC_DM_ADD_MIN = " << readData << endl;

    // MC_DM_ADD_MIN_LD
    addr = 0x803028;
    writeData   = 0x1;
    reg.write(addr, writeData);
    cout << "MD_DM_ADD_MIN_LD ( " << addr << " ) \tData="  << writeData << endl;

    dummyRead( dmdBus);

    // MC_DM_WR_DAT
    addr = 0xB00000;
    writeData = g_DATA_1;
    reg.write(addr, writeData);
    cout << "MD_DM_WR_DAT ( " << addr << " ) \tData="  << writeData << endl;

    addr = 0xB00000;
    writeData = g_DATA_2;
    reg.write(addr, writeData);
    cout << "MD_DM_WR_DAT ( " << addr << " ) \tData="  << writeData << endl;

    addr = 0xB00000;
    writeData = g_DATA_3;
    reg.write(addr, writeData);
    cout << "MD_DM_WR_DAT ( " << addr << " ) \tData="  << writeData << endl;

    addr = 0xB00000;
    writeData = g_DATA_4;
    reg.write(addr, writeData);
    cout << "MD_DM_WR_DAT ( " << addr << " ) \tData="  << writeData << endl;

    addr = 0xB00000;
    writeData = g_DATA_5;
    reg.write(addr, writeData);
    cout << "MD_DM_WR_DAT ( " << addr << " ) \tData="  << writeData << endl;

    addr = 0xB00000;
    writeData = g_DATA_6;
    reg.write(addr, writeData);
    cout << "MD_DM_WR_DAT ( " << addr << " ) \tData="  << writeData << endl;

    // MC_PRIM_SM
    addr = 0x803045;
    writeData = 0;  // block 0
    reg.write(addr, writeData);
    cout << "MD_PRIM_SM ( " << addr << " ) \tData="  << writeData << endl;

    isDRAMBusy( dmdBus );

    return true;
}


bool MC_ReadTest( Core::RegisterBus & dmdBus )
{
    bool status(true);
    csc::UINT pageSel;
    csc::UINT addr;
    csc::UINT readData;
    csc::UINT writeData;

    // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );

    cout << endl;
    cout << "MC_Read_Test" << endl;

    pageSel    = 0x8;                 // MC IC_0

    dummyRead( dmdBus );

    // MC_VEC_WDTH 3 bit Mode
    addr = 0x801060;
    writeData   = 0x0;
    reg.write(addr, writeData);
    cout << "MD_MC_VEC_WDTH ( " << addr << " ) \tData="  << writeData << endl;

    // MC_DM_MCRO
    addr = 0x803048;
    readData = reg.read(addr); 
    cout << "MD_DM_MCRO ( " << addr << " ) \tData="  << readData << endl;
    
    // MC_VEC_XOR_MOD
    addr = 0x802008;
    writeData = 0x0;
    reg.write(addr, writeData);
    cout << "MD_VEC_XOR_MOD ( " << addr << " ) \tData="  << writeData << endl;

    // MC_DM_ADD_MIN
    addr = 0x80301C;
    writeData  = 0x5;
    reg.write(addr, writeData);
    cout << "MD_DM_ADD_MIN ( " << addr << " ) \tData="  << writeData << endl;

    // MC_DM_ADD_MIN_LD
    addr = 0x803028;
    writeData = 0x1;
    reg.write(addr, writeData);
    cout << "MD_DM_ADD_MIN_LD ( " << addr << " ) \tData="  << writeData << endl;

    dummyRead( dmdBus );

    // MC_DM_RD_DAT
    addr = 0x00B80000;
    readData = reg.read(addr);
    cout << "MC_DM_RD_DAT Read 1( " << addr << " ) \tData="  << readData << endl;
    if( g_DATA_1 != readData ){
        cout << "DRAM read error @ word 1 " << endl;
        status = false;
    }


    addr = 0x00B80000;
    readData = reg.read(addr);
    cout << "MC_DM_RD_DAT Read 2( " << addr << " ) \tData="  << readData << endl;
    if( g_DATA_2 != readData ){
        cout << "DRAM read error @ word 2 " << endl;
        status = false;
    }

    addr = 0x00B80000;
    reg.read(addr);
    cout << "MC_DM_RD_DAT Read 3( " << addr << " ) \tData="  << readData << endl;
    if( g_DATA_3 != readData ){
        cout << "DRAM read error @ word 3 " << endl;
        status = false;
    }

    addr = 0x00B80000;
    readData = reg.read(addr);
    cout << "MC_DM_RD_DAT Read 4( " << addr << " ) \tData="  << readData << endl;
    if( g_DATA_4 != readData ){
        cout << "DRAM read error @ word 4 " << endl;
        status = false;
    }

    addr = 0x00B80000;
    readData = reg.read(addr);
    cout << "MC_DM_RD_DAT Read 5( " << addr << " ) \tData="  << readData << endl;
    if( g_DATA_5 != readData ){
        cout << "DRAM read error @ word 5 " << endl;
        status = false;
    }

    addr = 0x00B80000;
    readData = reg.read(addr);
    cout << "MC_DM_RD_DAT Read 6( " << addr << " ) \tData="  << readData << endl;
    if( g_DATA_6 != readData ){
        cout << "DRAM read error @ word 6 " << endl;
        status = false;
    }
    return status;
}
bool isDRAMBusy( Core::RegisterBus & dmdBus )
{
    dummyRead( dmdBus );

    cout << "DRAM Busy " << endl;

    csc::UINT pageSel;
    csc::UINT addr;
    csc::UINT readData;

    // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );

    csc:: UINT32 timeOut      = 0x00;
    csc:: UINT32 max_time_out = 0x1000;
    csc::UINT32 whichBusyBit  = 0x1;
    csc::UINT32 busyBit       = 0x00;

    // Read back register IC_SRDS_BSY
    //brdAddr = dpin96::IC_SRDS_BSY; 
    //data = 0;

    addr = 0x803018; // MC_DM_STAT
    pageSel = 0x8;
    reg.write(BI_PAGE, pageSel);

    readData = reg.read(addr);
    cout << "DRAM Busy=\t" << addr << "\tdata = " <<  readData << endl;
  
    busyBit = readData & whichBusyBit;
    do {
        if(!busyBit ) {
            break;
        }
        MicroSecDelay::wait(1);


        readData = reg.read(addr);
        cout << "DRAM Busy=\t" << addr << "\tdata = " <<  readData << endl;

        busyBit = readData & whichBusyBit;
        timeOut++;
        
    } while( timeOut < max_time_out);

    if (timeOut == max_time_out) {
        // Time out
        return false; 
    }

    return false;

}

bool isPeBusy( Core::RegisterBus & dmdBus )
{
    dummyRead( dmdBus );

    cout << "PeBusy " << endl;

    csc::UINT pageSel;
    csc::UINT addr;
    csc::UINT readData;

    // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );

    //bool status = true;
    csc:: UINT32 timeOut      = 0x00;
    csc:: UINT32 max_time_out = 0x1000;
    csc::UINT32 whichBusyBit  = 0x2;
    csc::UINT32 busyBit       = 0x00;

    // Read back register IC_SRDS_BSY
    //brdAddr = dpin96::IC_SRDS_BSY; 
    //data = 0;

    addr = A_IC_SRDS_BSY; // dpin96::IC_SRDS_BSY
    pageSel = 0x4;
    reg.write(BI_PAGE, pageSel);
    readData = reg.read(addr);
  
    busyBit = readData & whichBusyBit;
    do {
        if(!busyBit ) {
            break;
        }
        MicroSecDelay::wait(1);

        reg.read(addr);

        busyBit = readData & whichBusyBit;
        timeOut++;
        
    } while( timeOut < max_time_out);

    if (timeOut == max_time_out) {
        // Time out
        return false; 
    }

    return false;

}

bool dummyRead( Core::RegisterBus & dmdBus )
{
    csc::UINT pageSel;
    csc::UINT addr;

    // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );

    addr = 0x80008C; // dpin96::IC_SRDS_BSY
    pageSel = 0x4;
    reg.write(BI_PAGE, pageSel);
    reg.read(addr);

    return true;
}



bool OMNI_Test( Core::RegisterBus & dmdBus )
{
    csc::UINT pageSel;
    csc::UINT addr;
    csc::UINT readData;
    csc::UINT writeData;

    // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );

    bool                   DBUG_ = true;

    cout << "Omni Chip " << endl;
    pageSel = 0x0;
    addr = 0x800060;              // Loop Counter Zero
    reg.write(BI_PAGE, pageSel);
    readData = reg.read(addr);
    if (DBUG_)
        cout << "UT_DSIM read addr:" << addr << " data: " << readData << "\n";
    writeData = readData;
    reg.write(addr, writeData);
    if (DBUG_)
        cout << "UT_DSIM write addr:" << addr << " data: " << writeData << "\n";

    readData = reg.read(addr);
    if (DBUG_)
        cout << "UT_DSIM read addr:" << addr << " data: " << readData << "\n";

    writeData = readData + 0xf;
    reg.write(addr, writeData);
    if (DBUG_)
        cout << "UT_DSIM write addr:" << addr << " data: " << writeData << "\n";

    readData = reg.read(addr);
    if (DBUG_)
        cout << "UT_DSIM read addr:" << addr << " data: " << readData << "\n";

    if( writeData != readData ){
        cout << "UT_DSIM failed! " << writeData << " != " << readData << "\n";
        return false;
    }

    return true;

}
