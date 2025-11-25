
#include <iostream>
#include <fstream>

#include "CInstrumentInfo.h"
#include "CException.h"
#include "CSCGenericException.h"

#include "CDPIN96RegDef.h"
#include "DPIN96CardImp.h"
#include "DPIN96VPM.h"
#include "CInstrumentManager.h"

#include "CSCMessageDriverInterface.h"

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

#ifdef DIAMOND_LINUX
	#include <unistd.h>
	#include <sys/types.h>
	#include <sys/stat.h>
    #include <errno.h>
#endif

using namespace std;
using namespace csc;
using namespace LTXC;

//<unitTestName>UT_DPIN96VPM </unitTestName>
//<unitTestFiles>
//DPIN96CardImp.h
//DPIN96CardImp.cpp
//DPIN96VPM.h
//DPIN96VPM.cpp
//</unitTestFiles>
bool check_IC_VPM( CSCDPIN96VPM &vpm, std::iostream& fOut, int module, int slot, int brdOffset );
bool check_OMNI_VPM(  std::iostream& fOut, int module, int slot, int brdOffset, Core::RegisterBus & dmdBus );


bool check_IC_VPM_loadSysSysDiagMap(CSCDPIN96VPM &vpm, std::iostream& fOut, int brdOffset ); 
bool check_IC_VPM_loadSysDefMap( CSCDPIN96VPM &vpm, std::iostream& fOut, int brdOffset );
bool check_IC_VPM_loadBrdDefMap (CSCDPIN96VPM &vpm, std::iostream& fOut, int brdOffset );


bool check_OMNI_VPM_loadSysSysDiagMap( Core::RegisterBus & dmdBus, std::iostream& fOut, int brdOffset ); 
bool check_OMNI_VPM_loadSysDefMap( Core::RegisterBus & dmdBus, std::iostream& fOut, int brdOffset );
bool check_OMNI_VPM_loadBrdDefMap (Core::RegisterBus & dmdBus, std::iostream& fOut, int brdOffset );
bool readPageReg( UINT32 page, UINT32 addr, UINT32 &data, Core::RegisterBus & dmdBus);
bool writePageReg(UINT32 page, UINT32 addr, UINT32 data, Core::RegisterBus & dmdBus);


CSCDPIN96VPM *pVPM;

// Description:
//  This unit test tries to test VPM set up. This test is intent for online mode
//  offline mode will not check the content of memory
//

int main()
{

	cout << "UT_DPIN96VPM  " << endl;
    int result = 0;


    pVPM        = 0;
    if( UT_ServicesUtil::isSimulation() == true ){
        cout << "Warning:: UT_DPIN96VPM is not for simulation test" << endl;
        return 0;
    }

    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    //CSCTHConfigMap *pTHConfig            = CSCTHConfigMap::getInstance();
    vector<CSCTHConfigMap::SlotConfigMap> slotConfigMapVec;
    vector<CSCTHConfigMap::SlotConfigMap>::iterator  configIter;

    pMsgDrvIf->getTestHeadConfig( slotConfigMapVec );

    try {
    
      //CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance();
        //pIManager->initIM();
        //pIManager->initInstruments();
        //pIManager->initCleanup();
        //if( (UT_ServicesUtil::isOnline()) || (UT_ServicesUtil::isSimulation()) ){

        int module = 0;
        int slot   = 6;
        int n      = 0;
        int brdOffset = 0;
        char filNameBuff[64];
        //char tempBuff[128];
        csc::teInstrumentType instType;
        //csc::UINT32 data;
        fstream fOut;

        for( configIter= slotConfigMapVec.begin(), brdOffset =0; 
                    configIter != slotConfigMapVec.end();
                         ++configIter ){
                  
            module  = configIter->get_m_module();
            slot    = configIter->get_m_slot();
            instType= configIter->get_m_instrumentType();
            n       = module * csc::KMAX_SLOT + slot;

            if( instType == csc::keInstrumentType_DPin96 ){

                Core::InstrumentInfo const * instInfo(pMsgDrvIf->getInstInfoObj( module, slot));
                Core::RegisterBus & dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"));
                pVPM = new CSCDPIN96VPM( instInfo, module, slot, brdOffset, dpin96::IC_VPM_User_StartGrp);
                if(pVPM->sys_Assign() == false ){

                    fOut.close();
                    delete pVPM;
                    throw domain_error("vpm sys_assing error");                        
                }

                std::string dumpFile("VPMInit" );
                pVPM->dumpSysVpm( dumpFile );
                    
                if( UT_ServicesUtil::isOnline()== true ){
                    
                    sprintf( filNameBuff, "D96VPMInitOut_m%d_s%d.txt", module, slot);
                     fOut.open( filNameBuff, fstream::out);

                     #ifdef DIAMOND_LINUX
                     chmod( filNameBuff ,S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH ); 
                     #endif

                    if( check_IC_VPM( *pVPM, fOut, module, slot, brdOffset ) == false) {

                            delete pVPM;
                            throw domain_error("dsim/hardware read error ");
                    }


                    // VPM transfer from IC to OMNI
                    // Wait for Dennis firmware
                    //pVPM->vpmTransfer();
                    UINT32 utilDiagonal     = pVPM->getUtil_DiagMapOffset();
                    UINT32 ioDiagonalOffset = pVPM->getIO_DiagMapOffset();
                    pVPM->setVPDiagonal_Base(utilDiagonal);
                    pVPM->setVPUtilDiag_Base(ioDiagonalOffset);

                    if( check_OMNI_VPM(  fOut, module, slot, brdOffset, dmdBus ) == false) {

                        delete pVPM;
                        throw domain_error("dsim/hardware read error ");
                    }

                    fOut.close();
          

                }
                brdOffset++;

                if( pVPM ) {
                    delete pVPM;
                    pVPM = 0;
                }
            } // if instType == csc::keInstrumentType_DPin96 
          
        }
    } catch (CSCErrorException &e ) {
        result = 10;

    } catch (std::domain_error &ex){
    
        //    output error description
        std::cerr << ex.what() << endl;
        result = 10;
    }


    if( result == 0 ) {
        cout << "test is PASS " << endl;
    } else {
        cout << "test is FAIL " << endl;
    }


    if( pVPM ) {
        delete pVPM;
        pVPM = 0;
    }

    return result;
}


bool check_IC_VPM( CSCDPIN96VPM &vpm, std::iostream& fOut, int module, int slot, int brdOffset )
{
    
    if( check_IC_VPM_loadSysSysDiagMap( vpm, fOut, brdOffset )== false ){
        return false;
    }
    
    if( check_IC_VPM_loadSysDefMap( vpm, fOut, brdOffset ) == false ){
        return false;
    }

    if( check_IC_VPM_loadBrdDefMap( vpm, fOut, brdOffset ) == false ){
        return false;
    }
    return true;

 
}



bool check_IC_VPM_loadSysDefMap( CSCDPIN96VPM &vpm, std::iostream& fOut, int brdOffset )
{


    bool   fstatus = false;
    UINT32 addr    = 0x0;
    UINT32 pageNum = dpin96::Page_IC_0; 
    UINT32 pData   = 0x0;



    UINT32 grpNo = 0x00;
    fOut << showbase << "IC_LoadSysDefMap " << endl;

    //loadSysDefMap
    for( grpNo =  dpin96::IC_VPM_SYS_DEF_SIG_Start;
         grpNo <= dpin96::IC_VPM_SYS_DEF_SIG_End;
         grpNo++ ){

         UINT32 offsetAddr = grpNo * 4;
         addr = A_IC_VP_MAP_RAM | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "addr = " << hex << addr << "\tgrp= " << dec << grpNo << "\tData = " << hex << pData << endl;
         pData = 0;

         addr = A_IC_VP_MAP_RAM1 | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "addr = " << hex << addr << "\tgrp= " << dec << grpNo << "\tData = " << hex << pData << endl;
         pData = 0;


         addr = A_IC_VP_MAP_RAM2 | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "addr = " << hex << addr << "\tgrp= " << dec << grpNo << "\tData = " << hex << pData << endl;
         pData = 0;


         addr = A_IC_VP_MAP_RAM3 | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "addr = " << hex << addr << "\tgrp= " << dec << grpNo << "\tData = " << hex << pData << endl;
         pData = 0;


         if( fstatus == true ){
             return false;
         }
    }

     return true;

}



bool check_IC_VPM_loadBrdDefMap (CSCDPIN96VPM &vpm, std::iostream& fOut, int brdOffset ){

    bool   fstatus = false;

     UINT32 addr = 0x0;
     UINT32 grpNo= 0x0;
     UINT32 pageNum= dpin96::Page_IC_0;
     UINT32 pData = 0x0 ;

     fOut << showbase << "IC_LoadBrdDefMap " << endl;

     UINT32 startGrpNo = dpin96::IC_VPM_SYS_BRD_DEF_Start + brdOffset * dpin96::IC_VPM_SYS_BRD_DEF_NUM; 
     for( grpNo = startGrpNo;
          grpNo <= startGrpNo + dpin96::IC_VPM_SYS_BRD_DEF_NUM;
          grpNo++ ){

         UINT32 offsetAddr = grpNo * 4;
         addr = A_IC_VP_MAP_RAM | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
                 
         fOut << "addr = " << hex << addr << "\tgrp= " << dec << grpNo << "\tData = " << hex << pData << endl;
         pData = 0;

   
         addr = A_IC_VP_MAP_RAM1 | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "addr = " << hex << addr << "\tgrp= " << dec << grpNo << "\tData = " << hex << pData << endl;
         pData = 0;


         addr = A_IC_VP_MAP_RAM2 | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "addr = " << hex << addr << "\tgrp= " << dec << grpNo << "\tData = " << hex << pData << endl;         
         pData = 0;


         addr = A_IC_VP_MAP_RAM3 | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "addr = " << hex << addr << "\tgrp= " << dec << grpNo << "\tData = " << hex << pData << endl;
         pData = 0;

       
         if( fstatus == true ){
             return false;
         }
     }

     return true;
}


bool check_IC_VPM_loadSysSysDiagMap(CSCDPIN96VPM &vpm, std::iostream& fOut, int brdOffset )
{
    bool   fstatus = false;

    UINT32 addr = 0x0;
    UINT32 grpNo= 0x0;
    UINT32 pageNum= dpin96::Page_IC_0;
    UINT32 pData = 0x0 ;

    //UINT32 startGrpNo = vpm.getIO_DiagMapOffset();
    UINT32 startGrpNo = 0;

    fOut << "IC_loadSysSysDiagMap" << showbase << endl;

    // check for enter 4K memory
    for( grpNo = startGrpNo;
         grpNo < 4096;
          //grpNo <= startGrpNo + dpin96::IC_VPM_IO_CHAN_NUM ;
          grpNo++ ){

         UINT32 offsetAddr = grpNo * 4;
         addr = A_IC_VP_MAP_RAM | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
                 
         fOut << "addr = " << hex << addr << "\tgrp= " << dec << grpNo << "\tData = " << hex << pData << endl;
         pData = 0;

   
         addr = A_IC_VP_MAP_RAM1 | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "addr = " << hex << addr << "\tgrp= " << dec << grpNo << "\tData = " << hex << pData << endl;
         pData = 0;


         addr = A_IC_VP_MAP_RAM2 | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "addr = " << hex << addr << "\tgrp= " << dec << grpNo << "\tData = " << hex << pData << endl;         
         pData = 0;


         addr = A_IC_VP_MAP_RAM3 | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "addr = " << hex << addr << "\tgrp= " << dec << grpNo << "\tData = " << hex << pData << endl;
         pData = 0;

       
         if( fstatus == true ){
             return false;
         }
     }

     return true;
}

bool check_OMNI_VPM(  std::iostream& fOut, int module, int slot, int brdOffset, Core::RegisterBus & dmdBus )
{

    if( check_OMNI_VPM_loadSysSysDiagMap( dmdBus, fOut, brdOffset )== false ){
        return false;
    }
    
    if( check_OMNI_VPM_loadSysDefMap( dmdBus, fOut, brdOffset ) == false ){
        return false;
    }

    if( check_OMNI_VPM_loadBrdDefMap( dmdBus, fOut, brdOffset ) == false ){
        return false;
    }
    
    return true;
}


bool check_OMNI_VPM_loadSysSysDiagMap( Core::RegisterBus & dmdBus, std::iostream& fOut, int brdOffset )
{
    bool   fstatus = false;

    UINT32 addr = 0x0;
    UINT32 grpNo= 0x0;
    UINT32 pageNum= dpin96::Page_Omni_0;;
    UINT32 pData = 0x0 ;

    //UINT32 startGrpNo = pVPM->getIO_DiagMapOffset();

    fOut << "OMNI_loadSysSysDiagMap" << showbase << endl;


    for( int i=0; i < 2; i++ ){

        switch(i){
        case 0:
            pageNum = dpin96::Page_Omni_0 ;
            fOut << "OMNI 0 " << endl;
            break;
        case 1:
            pageNum = dpin96::Page_Omni_1 ;
            fOut << "OMNI 1 " << endl;
            break;
        default:
            break;
        }

        // check for entire 4K ram
        for( grpNo = 0;
             grpNo < 4096;
             grpNo++ ){

            UINT32 offsetAddr = grpNo * 4;
            addr = A_OM_VP_RAM0 | offsetAddr;
            fstatus = fstatus || (!readPageReg( pageNum, addr, pData, dmdBus));
                 
            fOut << "addr = " << hex << addr << "\tgrp= " << dec << grpNo << "\tData = " << hex << pData << endl;
            pData = 0;

   
            addr = A_OM_VP_RAM1 | offsetAddr;
            fstatus = fstatus || (!readPageReg( pageNum, addr, pData, dmdBus));
            fOut << "addr = " << hex << addr << "\tgrp= " << dec << grpNo << "\tData = " << hex << pData << endl;
            pData = 0;
        }
    }

    if( fstatus == true ){
        return false;
        
    }
     
    return true;
}

bool check_OMNI_VPM_loadSysDefMap( Core::RegisterBus & dmdBus, std::iostream& fOut, int brdOffset )
{

    bool   fstatus = false;
    UINT32 addr    = 0x0;
    UINT32 pageNum = dpin96::Page_Omni_0; 
    UINT32 pData   = 0x0;



    UINT32 grpNo = 0x00;
    fOut << showbase << "OMNI_LoadSysDefMap " << endl;

    for( int i=0; i < 2; i++ ){

        switch(i){
        case 0:
            pageNum = dpin96::Page_Omni_0 ;
            fOut << "OMNI 0 " << endl;
            break;
        case 1:
            pageNum = dpin96::Page_Omni_1 ;
            fOut << "OMNI 1 " << endl;
            break;
        default:
            break;
        }
    
        //loadSysDefMap
        for( grpNo =  dpin96::IC_VPM_SYS_DEF_SIG_Start;
             grpNo <= dpin96::IC_VPM_SYS_DEF_SIG_End;
             grpNo++ ){

            UINT32 offsetAddr = grpNo * 4;
            addr = A_OM_VP_RAM0  | offsetAddr;
            fstatus = fstatus || (!readPageReg( pageNum, addr, pData, dmdBus));
            fOut << "addr = " << hex << addr << "\tgrp= " << dec << grpNo << "\tData = " << hex << pData << endl;
            pData = 0;

            addr = A_OM_VP_RAM1 | offsetAddr;
            fstatus = fstatus || (!readPageReg( pageNum, addr, pData, dmdBus));
            fOut << "addr = " << hex << addr << "\tgrp= " << dec << grpNo << "\tData = " << hex << pData << endl;
            pData = 0;
        }
    }


    if( fstatus == true ){
              return false;
    }
     
    fOut << endl;
    return true;

  
}
bool check_OMNI_VPM_loadBrdDefMap (Core::RegisterBus & dmdBus, std::iostream& fOut, int brdOffset )
{

    bool   fstatus = false;

    UINT32 addr   = 0x0;
    UINT32 grpNo  = 0x0;
    UINT32 pageNum= dpin96::Page_Omni_0;;
    UINT32 pData  = 0x0 ;

    fOut << showbase << "OMNI_LoadSysDefMap " << endl;

    for( int i=0; i < 2; i++ ){

        switch(i){
        case 0:
            pageNum = dpin96::Page_Omni_0 ;
            fOut << "OMNI 0 " << endl;
            break;
        case 1:
            pageNum = dpin96::Page_Omni_1 ;
            fOut << "OMNI 1 " << endl;
            break;
        default:
            break;
        }

        UINT32 startGrpNo = dpin96::IC_VPM_SYS_BRD_DEF_Start + brdOffset * dpin96::IC_VPM_SYS_BRD_DEF_NUM; 
        for( grpNo = startGrpNo;
             grpNo <= startGrpNo + dpin96::IC_VPM_SYS_BRD_DEF_NUM;
             grpNo++ ){

            UINT32 offsetAddr = grpNo * 4;
            addr = A_OM_VP_RAM0  | offsetAddr;
            fstatus = fstatus || (!readPageReg( pageNum, addr, pData, dmdBus));
                 
            fOut << "addr = " << hex << addr << "\tgrp= " << dec << grpNo << "\tData = " << hex << pData << endl;
            pData = 0;

   
            addr = A_OM_VP_RAM0  | offsetAddr;
            fstatus = fstatus || (!readPageReg( pageNum, addr, pData, dmdBus));
            fOut << "addr = " << hex << addr << "\tgrp= " << dec << grpNo << "\tData = " << hex << pData << endl;
            pData = 0;
        }
    }

    if( fstatus == true ){
        return false;
         
    }

    fOut << endl;
    return true;
}

bool readPageReg( UINT32 page, UINT32 addr, UINT32 &data, Core::RegisterBus & dmdBus)
{
    // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );
    reg.write(BI_PAGE, page);
    data = reg.read(addr);
    return true;
}

bool writePageReg(UINT32 page, UINT32 addr, UINT32 data, Core::RegisterBus & dmdBus)
{
    // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );
    reg.write(BI_PAGE, page);
    reg.write(addr, data);
    return true;
}
