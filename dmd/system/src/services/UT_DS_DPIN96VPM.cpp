// Description: This Unit Test is to test DPIN96 VPM simulation only. User can checks VPM for 
//              one channel mode or normal mode. The result of test will report in the 
//              window console.
//
//  To set up simulation Mode :  setenv DMD_TESTER_MODE = simulation
//  To set up One Channel Mode:  setenv DMD_ONECHANNEL_MODE
//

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

//<unitTestName>UT_DPIN96VPM </unitTestName
//<unitTestFiles>
//DPIN96CardImp.h
//DPIN96CardImp.cpp
//DPIN96VPM.h
//DPIN96VPM.cpp
//</unitTestFiles>


#define GOLDEN_FILE_PATH  "$DMD/tools/unitTestSupportFiles/Services" 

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

bool  bOneChannelMode = false;

std::string strGoldenOut_oneChannel (GOLDEN_FILE_PATH"/UT_DS_DPIN96VPM_OneChannel.txt" );
std::string strGoldenOut ( GOLDEN_FILE_PATH"/UT_DS_DPIN96VPM_Default.txt" );

char filNameBuff[64];

//std::string strTestOutFile;

// Description: This test is for DSIM only
//
//

int main()
{

	cout << "DS_DPIN96VPM  " << endl;

    if (getenv("DMD_ONECHANNEL_MODE") != NULL){
        bOneChannelMode = true;
    }

    int result = 0;


    if ((getenv("DMD_TESTER_MODE") != NULL) && (strcmp(getenv("DMD_TESTER_MODE"), "simulation") == 0)){
        (CSCTesterMode::getInstance())->setTesterMode(csc::keSimulation);
    }else{
        cout << " ERROR: \"DMD_TESTER_MODE\" environment variable not set to simulation." << endl;
        exit(1);
    }
   

    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    //CSCTHConfigMap *pTHConfig            = CSCTHConfigMap::getInstance();
    vector<CSCTHConfigMap::SlotConfigMap> slotConfigMapVec;
    vector<CSCTHConfigMap::SlotConfigMap>::iterator  configIter;

    pMsgDrvIf->getTestHeadConfig( slotConfigMapVec );

    try {
    
      //CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance(); 
        if( slotConfigMapVec.empty() ){
            cerr << "No board has been found in Test Head Configuration Map ! " << endl;
            return false;
        }
        configIter = slotConfigMapVec.begin();

        if( UT_ServicesUtil::isSimulation() ){

            int module = configIter->get_m_module();
            int slot   = configIter->get_m_slot();
            //int n      = 0;
            int brdOffset = configIter->get_m_sequence();
            //char tempBuff[128];
            //csc::teInstrumentType instType = configIter->get_m_instrumentType();
            //csc::UINT32 data;
            fstream fOut;

                  
            if( bOneChannelMode == false ) {            
                sprintf( filNameBuff, "UT_DS_DPIN96VPM_m%d_s%d.txt", module, slot);
            } else {
                sprintf( filNameBuff, "UT_DS_DPIN96VPM_m%d_s%d_onechannel.txt", module, slot);
            }

            fOut.open( filNameBuff, fstream::out);

            #ifdef DIAMOND_LINUX
            chmod( filNameBuff ,S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH ); 
            #endif


            Core::InstrumentInfo const * instInfo(pMsgDrvIf->getInstInfoObj( module, slot));
            Core::RegisterBus & dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"));
            pVPM = new CSCDPIN96VPM( instInfo, module, slot, brdOffset, dpin96::IC_VPM_User_StartGrp);
            pVPM->setBrdOffset( brdOffset);

            if(pVPM->sys_Assign() == false ){
                fOut.close();
                throw domain_error("vpm sys_assing error");                        
            }


            std::string dumpFile("VPMInit" );
            pVPM->dumpSysVpm( dumpFile );
                    
            if( check_IC_VPM( *pVPM, fOut , module, slot, brdOffset ) == false) {
                throw domain_error("dsim/hardware read error ");
            }
                    
            
            // VPM transfer from IC to OMNI
            // Hardware doesn't support
            //pVPM->vpmTransfer();
            //UINT32 utilDiagonal     = pVPM->getUtil_DiagMapOffset();
            //UINT32 ioDiagonalOffset = pVPM->getIO_DiagMapOffset();
            //pVPM->setVPDiagonal_Base(utilDiagonal);
            //pVPM->setVPUtilDiag_Base(ioDiagonalOffset);

            if( check_OMNI_VPM(  fOut, module, slot, brdOffset, dmdBus ) == false) {
                throw domain_error("dsim/hardware read error ");
            }

            fOut.close();
          

            if( pVPM ) {
                delete pVPM;
                pVPM = 0;
            }
        
        }  // isSimulation()


    } catch (CSCErrorException &e ) {
        result = 10;

    } catch (std::domain_error &ex){
    
        //    output error description
        std::cerr << ex.what() << endl;
        result = 10;
    }

    //filNameBuff[64]
    char diffCmd[265];
    int  diffRst;

    if( bOneChannelMode == true ){
    
        sprintf( diffCmd, "diff %s %s", filNameBuff, strGoldenOut_oneChannel.c_str() );
        diffRst = system(diffCmd);
    }

    if( (result == 0) && (diffRst == 0 ) ) {
        cout << "test is PASS " << endl;
    } else {
        cout << "test is FAIL " << endl;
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
         fOut << "IC_RAM0 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
         pData = 0;

         addr = A_IC_VP_MAP_RAM1 | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "IC_RAM1 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
         pData = 0;


         addr = A_IC_VP_MAP_RAM2 | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "IC_RAM2 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
         pData = 0;


         addr = A_IC_VP_MAP_RAM3 | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "IC_RAM3 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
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

     if( bOneChannelMode== true ) {
         return true;
     }

     fOut << showbase << "IC_LoadBrdDefMap " << endl;

     UINT32 startGrpNo = dpin96::IC_VPM_SYS_BRD_DEF_Start + brdOffset * dpin96::IC_VPM_SYS_BRD_DEF_NUM; 
     for( grpNo = startGrpNo;
          grpNo <= startGrpNo + dpin96::IC_VPM_SYS_BRD_DEF_NUM;
          grpNo++ ){

         UINT32 offsetAddr = grpNo * 4;
         addr = A_IC_VP_MAP_RAM | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "IC_RAM0 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
         pData = 0;

   
         addr = A_IC_VP_MAP_RAM1 | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "IC_RAM1 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
         pData = 0;


         addr = A_IC_VP_MAP_RAM2 | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "IC_RAM2 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
         pData = 0;


         addr = A_IC_VP_MAP_RAM3 | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "IC_RAM3 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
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

    UINT32 startGrpNo = vpm.getIO_DiagMapOffset();

    fOut << "IC_loadSysSysDiagMap" << showbase << endl;
    for( grpNo = startGrpNo;
          grpNo <= startGrpNo + dpin96::IC_VPM_IO_CHAN_NUM ;
          grpNo++ ){

         UINT32 offsetAddr = grpNo * 4;
         addr = A_IC_VP_MAP_RAM | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "IC_RAM0 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
         pData = 0;

   
         addr = A_IC_VP_MAP_RAM1 | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));         
         fOut << "IC_RAM1 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
         pData = 0;


         addr = A_IC_VP_MAP_RAM2 | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "IC_RAM2 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
         pData = 0;


         addr = A_IC_VP_MAP_RAM3 | offsetAddr;
         fstatus = fstatus || (!vpm.readDPIN96Reg( pageNum, addr, pData));
         fOut << "IC_RAM3 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
         pData = 0;

       
         if( fstatus == true ){
             return false;
         }

         if( bOneChannelMode== true ) {
              // only first channel 
              break;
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

    UINT32 offsetAddr = 0;
    UINT32 addr       = 0x0;
    UINT32 grpNo      = 0x0;
    UINT32 pageNum    = dpin96::Page_Omni_0;;
    UINT32 pData      = 0x0 ;

    UINT32 startGrpNo = pVPM->getIO_DiagMapOffset();

    fOut << "OMNI_loadSysSysDiagMap" << showbase << endl;


    for( grpNo = startGrpNo;
         grpNo <= startGrpNo + dpin96::IC_VPM_IO_CHAN_NUM ;
         grpNo++ ){
            
        // OMNI 0
        offsetAddr = grpNo * 4;
        pageNum = dpin96::Page_Omni_0;
        addr    = A_OM_VP_RAM0 | offsetAddr;
        fstatus = fstatus || (!readPageReg( pageNum, addr, pData, dmdBus));                 
        fOut << "OMNI0 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
        pData = 0;

   
        addr    = A_OM_VP_RAM1 | offsetAddr;
        pageNum = dpin96::Page_Omni_0;
        fstatus = fstatus || (!readPageReg( pageNum, addr, pData, dmdBus));
        fOut << "OMNI0 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
        pData = 0;

        if( bOneChannelMode ) {
            // doesn't simulatte second omni
            break;
        }



        // OMNI 1
        offsetAddr = grpNo * 4;
        pageNum    = dpin96::Page_Omni_1;
        addr       = A_OM_VP_RAM0 | offsetAddr;
        fstatus    = fstatus || (!readPageReg( pageNum, addr, pData, dmdBus));                 
        fOut << "OMNI1 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
        pData = 0;

        addr    = A_OM_VP_RAM1 | offsetAddr;
        pageNum = dpin96::Page_Omni_1;
        fstatus = fstatus || (!readPageReg( pageNum, addr, pData, dmdBus));
        fOut << "OMNI1 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
        pData = 0;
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
    UINT32 offsetAddr = 0x0;
    fOut << showbase << "OMNI_LoadSysDefMap " << endl;

      
    //loadSysDefMap
    for( grpNo =  dpin96::IC_VPM_SYS_DEF_SIG_Start;
             grpNo <= dpin96::IC_VPM_SYS_DEF_SIG_End;
             grpNo++ ){
        
        offsetAddr = grpNo * 4;
        addr = A_OM_VP_RAM0  | offsetAddr;
        pageNum = dpin96::Page_Omni_0;
        fstatus = fstatus || (!readPageReg( pageNum, addr, pData, dmdBus));
        fOut << "OMNI0 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
        pData = 0;

        addr = A_OM_VP_RAM1 | offsetAddr;
        pageNum = dpin96::Page_Omni_0;
        fstatus = fstatus || (!readPageReg( pageNum, addr, pData, dmdBus));
        fOut << "OMNI0 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
        pData = 0;

        if( bOneChannelMode == false ){
        
            offsetAddr = grpNo * 4;
            addr = A_OM_VP_RAM0  | offsetAddr;
            pageNum = dpin96::Page_Omni_1;
            fstatus = fstatus || (!readPageReg( pageNum, addr, pData, dmdBus));  
            fOut << "OMNI1 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
            pData = 0;

            addr = A_OM_VP_RAM1 | offsetAddr;
            pageNum = dpin96::Page_Omni_1;
            fstatus = fstatus || (!readPageReg( pageNum, addr, pData, dmdBus));
            fOut << "OMNI1 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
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

    if( bOneChannelMode== true ) {
        return true;
     }
    
    fOut << showbase << "OMNI_LoadSysDefMap " << endl;

    UINT32 offsetAddr = 0x0;

    UINT32 startGrpNo = dpin96::IC_VPM_SYS_BRD_DEF_Start + brdOffset * dpin96::IC_VPM_SYS_BRD_DEF_NUM; 
    for( grpNo = startGrpNo;
         grpNo <= startGrpNo + dpin96::IC_VPM_SYS_BRD_DEF_NUM;
         grpNo++ ){

        offsetAddr = grpNo * 4;
        pageNum = dpin96::Page_Omni_0;
        addr    = A_OM_VP_RAM0  | offsetAddr;
        fstatus = fstatus || (!readPageReg( pageNum, addr, pData, dmdBus));            
        fOut << "OMNI0 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
        pData = 0;

   
        addr = A_OM_VP_RAM0  | offsetAddr;
        pageNum = dpin96::Page_Omni_0;
        fstatus = fstatus || (!readPageReg( pageNum, addr, pData, dmdBus));
        fOut << "OMNI0 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
        pData = 0;


        if( bOneChannelMode == true ) {
            // only first channel in omni
            // no for second omni
            return true;
        }
        
        offsetAddr = grpNo * 4;
        pageNum = dpin96::Page_Omni_1;
        addr    = A_OM_VP_RAM0  | offsetAddr;
        fstatus = fstatus || (!readPageReg( pageNum, addr, pData, dmdBus));            
        fOut << "OMNI1 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
        pData = 0;

   
        addr = A_OM_VP_RAM0  | offsetAddr;
        pageNum = dpin96::Page_Omni_1;
        fstatus = fstatus || (!readPageReg( pageNum, addr, pData, dmdBus));
        fOut << "OMNI1 grp= " << dec << setw(4) << grpNo << "\taddr = " << hex << setw(8) << addr << "\tData = " << hex << pData << endl;
        pData = 0;
        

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
