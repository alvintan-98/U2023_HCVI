
//************************************************************************
//                                                                        
//   Revision Information:                  
//                                               
//   $Revision: 1 $                              
//   $Date: $                                              	
//   $Author: cko $                                                  
//                                         
//************************************************************************
//                                                                        
//   $Workfile: UT_InstrumentManager.cpp $                                 
//                                                                        
//------------------------------------------------------------------------
//                                                                        
//   Copyright(c) Credence Systems Inc., 2001                             
//                                                                        
//   Version:       1.0                                                   
//                                                                        
//   Date:          July, 31, 2003                                         
//                                                                        
//   Author:        Charles Ko
//                                                                        
//   Description:   The UnitTest for the Instrument Manager
//                  It reads information from Signal Map file, generates S
//                  Site map tables and write the tables' contents into a 
//                  as sets of 0s and 1s so it represents a memory image o
//                                                                        
//                                                                        
//------------------------------------------------------------------------
//                                                                        
//   Change log:                                                          
//                                                                        
//   Date       Rev ID.     Author              Description               
//   --------   ----------  ------              --------------------------
//   9/10/2003     1.1      cko                 Change               
//  10/06/2003     1.2      cko                 Move to services layer without RTOM
//   5/18/2006     1.3      cko                 Add APG APIs                                                                      
//                                                                        
//========================================================================
                                                                          
#include <iostream>                          //    cout, cin, cerr        
#include <vector>
#include <fstream>                           //    file stream            
#include "CSCBasicTypes.h"                     
#include <sys/stat.h>                        //    for mkdir()            
#include <sys/types.h>                       //    for mkdir()    
#include <unistd.h>                          //    for usleep()
#include "CSCRM_ResMap.h"                    //    CSCRM_ResMap class     
#include "CSCRM_SigSiteMap.h"                //    CSCRM_SigSiteMap class 
#include "CSCRM_ResourceInfo.h"              //    CSCRM_ResourceInfo clas
#include "CSCRM_ServicesResMapInterfaceImpl.h" //   CSCRM_ServicesResMapIn
#include "CInstrumentManager.h"              //    CSCInstrumentManager cl
#include "CInstrumentType.h"
#include "OutputImpl.h"
#include "CSCMessageDriverInterface.h"
#include "CInstrumentException.h"
#include "idTranslations.h"                  //    ID translations
#include "UT_ServicesUtil.h"
#include "CSCStreamHandler.h"
#include "CSCAPGCounterGroupBase.h"
#include "CSCAPGMiscCountersBase.h"
#include "CSCAPGDataGenInMuxBase.h"
#include "CSCAPGDataGenRamBase.h"
#include "rt_common.h"
#include "dmd_addr.h"

#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"
#include "testerbus/hwaccess/HWContext.h"       // HWContext
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

#include "cosmlib/time/MicroSecDelay.h"

using namespace csc;                                                      
using namespace std;                                                      
using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;

#define START_SCREEN    "Unit test for InstrumentManager \n" \
" Copyright(c) Credence Systems Inc., 2003"                
void OnlineTest() throw (domain_error);
void resMapsetup();

void IMOnlineTest(CSCInstrumentManager* pIManager  ) throw (domain_error);
void set_getAPIsTest(CSCInstrumentManager* pIManager  );
void getCGCounters(CSCInstrumentManager* pIManager );

void getCGCmp(CSCInstrumentManager* pIManager );
void getLoopCounters(CSCInstrumentManager* pIManager );

void createAPGCounters(CSCAPGCounterGroupBlockBase &apgCounterGrpBlock) throw (domain_error );
void createAPGMiscCounter( CSCAPGMiscCountersGroupBase &apgMisCounter) throw (domain_error);
void createAPGDataGenInMux_DG_M( CSCAPGDataGenInMuxGroupBase &apgInMuxGroupBase ) throw (domain_error);
void createAPGDataGenInMux_DG_N( CSCAPGDataGenInMuxGroupBase &apgInMuxGroupBase ) throw (domain_error);
void deleteAPGDataGenInMux(CSCAPGDataGenInMuxGroupBase &apgInMuxGroupBase ) throw (domain_error);
void createAPGScramTopoInMux(CSCAPGScramTopoInMuxGroupBase& topoInMux )throw (domain_error);
void deleteAPGScramTopoInMux(CSCAPGScramTopoInMuxGroupBase& topoInMux )throw (domain_error);
void createAPGScrambleRAM( CSCAPGScrambleRamGroupBase& scramRam ) throw (domain_error);
void deleteAPGScrambleRAM( CSCAPGScrambleRamGroupBase& scramRam ) throw (domain_error);
void createAPGTopoRAM(CSCAPGTopoRamGroupBase& topoRam) throw (domain_error);
void deleteAPGTopoRAM(CSCAPGTopoRamGroupBase& topoRam) throw (domain_error);

void createAPGDataSetRAM_M( CSCAPGDataGenRamBlockBase &apgGenRam) throw (domain_error);
void deleteAPGDataSetRAM_M( CSCAPGDataGenRamBlockBase &apgGenRam) throw (domain_error);
void createAPGDataSetRAM_N( CSCAPGDataGenRamBlockBase &apgGenRam) throw (domain_error);
void deleteAPGDataSetRAM_N( CSCAPGDataGenRamBlockBase &apgGenRam) throw (domain_error);

//<unitTestName>UT_InstrumentManager</unitTestName>
//<unitTestFiles>
//CInstrumentType.h
//CInstrumentType.cpp
//CInstrumentManager.h
//CInstrumentManager.cpp
//DPIN96Type.h
// DPIN96CardImp.h
//</unitTestFiles>


UT_ServicesUtil *pUtil;

void resMapSetup() {

    vector<UINT32> vec_mod;
    vector<UINT32> vec_slot;
    vector<UINT32> vec_brdOffset;
    vector<csc::teInstrumentType> vec_instType;
  
    if( pUtil->getTestHeadConfigMapByInstType( csc::keInstrumentType_DPin96, 
                                               vec_mod, 
                                               vec_slot ) == false ) {
        cerr << "Error: UT_ServicesUtil::getTestHeadConfigMapByInstType() " << endl;
        return; 
    }

    vector<UINT32>::iterator iter;
    UINT32 i =0;
    for( iter = vec_slot.begin(); iter != vec_slot.end(); ++iter ) {
        vec_brdOffset.push_back(i++);
        vec_instType.push_back(csc::keInstrumentType_DPin96 );
    }

    pUtil->createDiagonalResMap(vec_mod, 
                                vec_slot, 
                                vec_instType, 
                                vec_brdOffset);
  
}


void resMapUpdate(teInstrumentType instType,
                  UINT32 grpID  ) {

    UINT32 module;
    UINT32 slot;
    vector<UINT32> vec_mod;
    vector<UINT32> vec_slot;
    if( pUtil->getTestHeadConfigMapByInstType( instType, vec_mod, vec_slot ) == false ) {
        cerr << "Error: UT_ServicesUtil::getTestHeadConfigMapByInstType() " << endl;
        return; 
    }

    vector<UINT32>::iterator iter;
    if( vec_mod.size() != 0 ) {
        module = vec_mod[0];
    }

    if( vec_slot.size() != 0 ) {
        slot= vec_slot[0];
    }


    pUtil->updateResMap(   module,
                             slot,
                         instType,
                            grpID );

}

void resMapUpdateTest()
{

    CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance();
    UINT32 GRP_ID_ARRAY[4]= { 0x10, 0x20, 0x30, 0x40 };

    vector<UINT32> vec_mod;
    vector<UINT32> vec_slot;
    UINT32 module;
    UINT32 slot;
   

    //
    // detech the test head 
    if( pUtil->getTestHeadConfigMapByInstType(  csc::keInstrumentType_DPin96, 
                                                vec_mod, 
                                                vec_slot ) == false ) {
        cerr << "Error: UT_ServicesUtil::getTestHeadConfigMapByInstType() " << endl;
        return; 
    }

    if( vec_mod.size() != 0 ) {
        module = vec_mod[0];
    }

    if( vec_slot.size() != 0 ) {
        slot= vec_slot[0];
    }


    // update resource map 
    for( int i=0; i < 4; i++ ) { 

        map<ResID, set<SignalID> > mapResSigID;
        UINT32 grpID = GRP_ID_ARRAY[i];

        pUtil->updateResMap(    module,
                                slot,
                                csc::keInstrumentType_DPin96,
                                grpID  );

        //resMapUpdate(  csc::keInstrumentType_DPin96, grpID);
        csc::InstrumentTypeID instrumentType_ID = createInstrumentTypeID( csc::keInstrumentType_DPin96, 0);
        csc::UINT32   resource_ID = (instrumentType_ID & 0xFFFF) << 16;
        csc::SignalID uiSignalID  = (instrumentType_ID << 16) | grpID;

        set<csc::SignalID> sigIds;
        sigIds.insert(uiSignalID);
        mapResSigID.insert(pair<ResID,set<SignalID> >( resource_ID, sigIds ));
        pIManager->updateResource( mapResSigID );
    }

    // read back from HW
    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    Core::InstrumentInfo const * instInfo(pMsgDrvIf->getInstInfoObj( module, slot));
    Core::RegisterBus & dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"));
    UINT32 regData;
    UINT32 regAddr;

    for( int ii=0; ii < 4; ii++ ) {
      
 
        regAddr = A_IC_VP_MAP_RAM + ((GRP_ID_ARRAY[ii] + 4096) * 4 ); 
        UT_ServicesUtil::readPageReg(dpin96::Page_IC_0, regAddr, regData, dmdBus);
        if( regData != 0x555555 ) {
            cerr << hex;
            cerr << "ERROR: at addr = 0x" << regAddr << "\tdata=" << regData ;
            cerr << "\tpage = 0x" << dpin96::Page_IC_0 << "index= " << ii << endl;
        }
        regAddr = A_IC_VP_MAP_RAM1 + ((GRP_ID_ARRAY[ii] + 4096) * 4); 
        UT_ServicesUtil::readPageReg(dpin96::Page_IC_0, regAddr, regData, dmdBus);
        if( regData != 0x555555 ) {
            cerr << hex;
            cerr << "ERROR: at addr = 0x" << regAddr << "\tdata=" << regData ;
            cerr << "\tpage = 0x" << dpin96::Page_IC_0 << "index= " << ii << endl;
        }
 
        regAddr = A_IC_VP_MAP_RAM2 + ((GRP_ID_ARRAY[ii] + 4096) * 4); 
        UT_ServicesUtil::readPageReg(dpin96::Page_IC_0, regAddr, regData, dmdBus);
        if( regData != 0x555555 ) {
            cerr << hex;
            cerr << "ERROR: at addr = 0x" << regAddr << "\tdata=" << regData ;
            cerr << "\tpage = 0x" << dpin96::Page_IC_0 << "index= " << ii << endl;
        }
 
        regAddr = A_IC_VP_MAP_RAM3 + ((GRP_ID_ARRAY[ii] + 4096) * 4 ); 
        UT_ServicesUtil::readPageReg(dpin96::Page_IC_0, regAddr, regData, dmdBus);
        if( regData != 0x555555 ) {
            cerr << hex;
            cerr << "ERROR: at addr = 0x" << regAddr << "\tdata=" << regData ;
            cerr << "\tpage = 0x" << dpin96::Page_IC_0 << "index= " << ii << endl;
        }
 
        regAddr = A_IC_VP_MAP_RAM + ((GRP_ID_ARRAY[ii] + 4096) * 4 ); 
        UT_ServicesUtil::readPageReg(dpin96::Page_Omni_0, regAddr, regData, dmdBus);
        if( regData != 0x555555 ) {
            cerr << hex;
            cerr << "ERROR: at addr = 0x" << regAddr << "\tdata=" << regData ;
            cerr << "\tpage = 0x" << dpin96::Page_Omni_0 << "index= " << ii << endl;
        }
        regAddr = A_IC_VP_MAP_RAM1 + ((GRP_ID_ARRAY[ii] + 4096) * 4); 
        UT_ServicesUtil::readPageReg(dpin96::Page_Omni_0 , regAddr, regData, dmdBus);
        if( regData != 0x555555 ) {
            cerr << hex;
            cerr << "ERROR: at addr = 0x" << regAddr << "\tdata=" << regData;
            cerr << "\tpage = 0x" << dpin96::Page_Omni_0 << "index= " << ii << endl;
        }
 
        regAddr = A_IC_VP_MAP_RAM + ((GRP_ID_ARRAY[ii] + 4096) * 4 ); 
        UT_ServicesUtil::readPageReg(dpin96::Page_Omni_1 , regAddr, regData, dmdBus);
        if( regData != 0x555555 ) {
            cerr << hex;
            cerr << "ERROR: at addr = 0x" << regAddr << "\tdata=" << regData ;
            cerr << "\tpage = 0x" << dpin96::Page_Omni_1 << "index= " << ii << endl;
        }
        regAddr = A_IC_VP_MAP_RAM1 + ((GRP_ID_ARRAY[ii] + 4096) * 4); 
        UT_ServicesUtil::readPageReg(dpin96::Page_Omni_1 , regAddr, regData, dmdBus);
        if( regData != 0x555555 ) {
            cerr << hex;
            cerr << "ERROR: at addr = 0x" << regAddr << "\tdata=" << regData ;
            cerr << "\tpage = 0x" << dpin96::Page_Omni_1 << "index= " << ii << endl;
        }
 
    }
}
int main(int argc, char* argv[])
{
    std::cout << START_SCREEN << endl;
    //int timerSetup = 0;
    
    int    result = 0;
    CSCOutputImpl *msg = CSCOutputImpl::getInstance();
    //CSCRM_ServicesResMapInterfaceImpl* pResMap =CSCRM_ServicesResMapInterfaceImpl::getInterface();
    CSCOutputHandler *streamHandler = new CSCStreamHandler;

    msg->addHandler(streamHandler);


    pUtil = new UT_ServicesUtil;
 
    try{
        CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance();
        cout << " Init begin" <<endl;
        pIManager->initIM();
        cout << " initInstrument " <<endl;
        pIManager->initInstruments();
        cout << " initCleanup " << endl;
        pIManager->initCleanup();
        cout << "resMapSetup " <<endl;
        resMapSetup();
        cout << "load init" <<endl;
        pIManager->loadInit();
        cout << "SOT" << endl;
        pIManager->sot();
        IMOnlineTest( pIManager );

        OnlineTest();
        pIManager->eot();

        cout << "resMapUpdate Test" << endl;
        resMapUpdateTest();

        cout << "unload" << endl;
        pIManager->unload();
        pIManager->detachedInstrumentManager();
        cout << "test case done" << endl;
    }
    catch (CSCErrorException &e ){
        result = 3;
        CSCOutputImpl *msg = CSCOutputImpl::getInstance();
        msg->output(csc::Error_T, e.getMessage().c_str());
        msg->output(csc::Error_T,"UT_InstrumentManager unit test fail.\n");
    }

     
    catch (std::domain_error &ex)
    {
        //    output error description
        std::cerr << "UT_InstruementManager unit test fail. \n";
        std::cerr << ex.what() << endl;
        result = 2;
    }
   
    delete pUtil;
  
    return result;
}

void OnlineTest() throw (domain_error)
{
    CSCRM_ServicesResMapInterfaceImpl* pResMapIfImpl = CSCRM_ServicesResMapInterfaceImpl::getInterface();
    CSCRM_ResMapInterface *pRsMap      = pResMapIfImpl->getResMapInterface();      
    csc::UINT32 instTypeCount          = pRsMap->getInstrumentTypeCount();
    csc::UINT32 i                      = 0;


    for( i=0; i < instTypeCount; ++i ) {
        CSCRM_InstrumentTypeInfo *pInsTypeInfo= pRsMap->getInstrumentTypeInfo( i ); 
        csc::teInstrumentType   instrType = pInsTypeInfo->getType();
        switch( instrType ){

        case csc:: keInstrumentType_DPS16:
            break;
        case csc:: keInstrumentType_DPin96:
           break;
        default:
           break;
        }
    }


         
   
}

void IMOnlineTest(CSCInstrumentManager* pIManager )
    throw (domain_error)
{
    int siteCount = 1;
    UINT32 siteBits[8]= { 0, 0, 0, 0, 0, 0, 0, 0}; // 256 % 32 = 8 
    siteBits[0] = 0x1;

    CSCAPGCounterGroupBlockBase   apgCounterGrpBlock;
    CSCAPGMiscCountersGroupBase   apgMisCounter;
    CSCAPGDataGenInMuxGroupBase   apgInMuxGroupBase_DG_M;
    CSCAPGDataGenInMuxGroupBase   apgInMuxGroupBase_DG_N;
    CSCAPGScramTopoInMuxGroupBase apgScramTopoInMux;
    CSCAPGScrambleRamGroupBase    apgScramRam;
    CSCAPGTopoRamGroupBase        apgTopoRam;
    CSCAPGDataGenRamBlockBase     apgGenRam_M;
    CSCAPGDataGenRamBlockBase     apgGenRam_N;

    try {
    
        createAPGCounters( apgCounterGrpBlock );        
        createAPGMiscCounter( apgMisCounter );
        createAPGDataGenInMux_DG_M(apgInMuxGroupBase_DG_M );
        createAPGDataGenInMux_DG_N(apgInMuxGroupBase_DG_N );
        createAPGScramTopoInMux(   apgScramTopoInMux );
        createAPGScrambleRAM( apgScramRam );
        createAPGTopoRAM( apgTopoRam);

        createAPGDataSetRAM_M( apgGenRam_M );
        createAPGDataSetRAM_N( apgGenRam_N );

    } catch (std::domain_error &ex) {                           
        //    output error description                             
        std::cerr << ex.what() << endl;                                
        throw domain_error("creation of APG data structure \n");
    }                                  


    int size = 0;
    CSCInstrumentType **ppInstType;

    try {

        pIManager->setQualifySite(siteCount, siteBits);


        pIManager->getQualifySite(siteCount, siteBits);
        
        pIManager->getArrayOfInstTypePtr( ppInstType, size );
     
        pIManager->loadAPGCounterGroups( apgCounterGrpBlock );
        pIManager->loadAPGMiscCounters( apgMisCounter );
        pIManager->loadAPGDataGenInMuxes( apgInMuxGroupBase_DG_M );
        pIManager->loadAPGDataGenInMuxes( apgInMuxGroupBase_DG_N );
        pIManager->loadAPGScramTopoInMuxes( apgScramTopoInMux );
        pIManager->loadAPGScrambleRam( apgScramRam);
        pIManager->loadAPGTopoRAM( apgTopoRam );
        pIManager->loadAPGDataSetRAM(apgGenRam_M);
        pIManager->loadAPGDataSetRAM(apgGenRam_N);
        set_getAPIsTest(pIManager);


        MicroSecDelay::wait(100);
        bool runStatus = true;
        pIManager->getSeqRunStatus(runStatus);
        if( runStatus == true ) {
            cerr << "Sequencer is busy" << endl;
            throw domain_error("Sequencer is busy \n");
        }

        unsigned long startAddress = 0;
        vector<csc::UINT32> vecJMPNum;
        vector<csc::VecMemAddr> vecAddr;       
        pIManager->setSeqStartAddress( startAddress, 0, 0, 0, true, vecJMPNum, vecAddr);
       
        csc::SeqMemAddr seqCurrAddress = 1;
        pIManager->getSeqCurrentAddress( seqCurrAddress );


        pIManager->getSeqRunStatus(runStatus );
        if( runStatus == true ) {
            cerr << "Sequencer is busy" << endl;
            throw domain_error("Sequencer is busy \n");
        }

        MicroSecDelay::wait(2000000);
        pIManager->getSeqRunStatus(runStatus);
        if( runStatus == true ) {
            MicroSecDelay::wait( 10000000 );
            pIManager->getSeqRunStatus(runStatus);
            if( runStatus == true ) {            
                cerr << "Sequencer is busy before FailStatus" << endl;
                throw domain_error("Sequencer is busy before getFail status\n");
            }
        }
 
        bool status = true;
        pIManager->getSeqFailStatus(status);
        
        unsigned long periodOffset = 0;
        csc::PeriodValue setPeriod    = 1E-6;
        csc::PeriodValue getPeriod    = 0;
        pIManager->setPeriod(periodOffset, setPeriod);
        
        
        pIManager->getPeriod(periodOffset, getPeriod);
        
        //csc::Site siteNum = 0;
        vector<csc::SignalID> failSignalList;
        //pIManager->getPPmuFailSignals( siteNum, failSignalList);
        


        unsigned long cycleCnt = 100;
        pIManager->setTimeout(cycleCnt);
        
    } 
    catch (CSCErrorException &e ){
        CSCOutputImpl *msg = CSCOutputImpl::getInstance();
        msg->output(csc::Error_T,e.getMessage().c_str());
        msg->output(csc::Error_T,"UT_InstrumentManager unit test fail.\n");
        throw domain_error("IMOnlineTest test fail \n");
    }
    catch (std::domain_error &ex)
    {
         //    output error description
         std::cerr << ex.what() << endl;
         throw domain_error("IMOnlineTest test fail \n");
    }

     deleteAPGDataGenInMux( apgInMuxGroupBase_DG_M );
     deleteAPGDataGenInMux( apgInMuxGroupBase_DG_N );
     deleteAPGScramTopoInMux(   apgScramTopoInMux );
     deleteAPGScrambleRAM( apgScramRam );
     deleteAPGTopoRAM( apgTopoRam);

     deleteAPGDataSetRAM_M( apgGenRam_M );
     deleteAPGDataSetRAM_N( apgGenRam_N );


}
void getLoopCounters(CSCInstrumentManager* pIManager )
{
    CSC::DMD::CSCAPGLoopCounter lc;
    csc::UINT32 lp;
    csc::UINT32 rblp;
    for (int i = (int)CSC::DMD::APG_LC0; i<=(int)CSC::DMD::APG_LC3; i++) {
        lc = (CSC::DMD::CSCAPGLoopCounter)i;
        lp=lc<<2+1; 
     
        //pIManager->setAPGLoopCounter(lc, lp);
        pIManager->getAPGLoopCounter(lc, rblp);
        if (lp!=rblp) {
            std::cout << " get/setAPGLoopCounter function lp:" << lp << " rblp: " << rblp <<endl;
        }
        else
            std::cout << " get/setAPGCounterGroupCounter function lc "<< lc<< " PASS" <<endl;
    }

}

void getCGCounters(CSCInstrumentManager* pIManager )
{

    CSC::DMD::CSCAPGCounterGroup cg;
    csc::UINT32 z, y, x;
    csc::UINT32 rbz, rby, rbx;
    for (int i=(int)CSC::DMD::APG_CGA; cg<=(int)CSC::DMD::APG_CGF; i++) {
        cg = (CSC::DMD::CSCAPGCounterGroup)i;
        z=((int)cg<<2)+3; y=((int)cg<<2)+2; x=((int)cg<<2)+1; 
     
        //pIManager->setAPGCounterGroupCounter(cg, z, y, x);
        pIManager->getAPGCounterGroupCounter(cg, rbz, rby, rbx);
        if (z!=rbz || y!=rby || x!=rbx) {
            std::cout << " get/setAPGCounterGroupCounter function rbz:" << rbz << " rby: " << rby << " rbx : " << rbx <<endl;
        }
        else
            std::cout << " get/setAPGCounterGroupCounter function cg "<< cg << " PASS" <<endl;
    }

}
void getCGCmp(CSCInstrumentManager* pIManager )
{

    CSC::DMD::CSCAPGCounterGroup cg;
    csc::UINT32 z, y, x;
    csc::UINT32 rbz, rby, rbx;
    for (int i=(int)CSC::DMD::APG_CGA; i<=(int)CSC::DMD::APG_CGF; i++) {
        cg = (CSC::DMD::CSCAPGCounterGroup)i;
        z=((int)cg<<2)+3; y=((int)cg<<2)+2; x=((int)cg<<2)+1; 
     
        pIManager->setAPGCounterGroupCmp(cg, z, y, x);
        pIManager->getAPGCounterGroupCmp(cg, rbz, rby, rbx);
        if (z!=rbz || y!=rby || x!=rbx) {
            std::cout << " get/setAPGCounterGroupCmp function rbz:" << rbz << " rby: " << rby << " rbx : " << rbx <<endl;
        }
        else
            std::cout << " get/setAPGCounterGroupCmp function cg "<< cg << " PASS" <<endl;
    }

}
void set_getAPIsTest(CSCInstrumentManager* pIManager )
{
    // set/get counter groups counter
    CSC::DMD::CSCAPGCounterGroup cg;
    csc::UINT32 z, y, x;
    csc::UINT32 rbz, rby, rbx;
    for (int i=(int)CSC::DMD::APG_CGA; i<=(int)CSC::DMD::APG_CGF; i++) {
        cg = (CSC::DMD::CSCAPGCounterGroup)i;
        z=((int)cg<<2)+3; y=((int)cg<<2)+2; x=((int)cg<<2)+1; 
     
        pIManager->setAPGCounterGroupCounter(cg, z, y, x);
        pIManager->getAPGCounterGroupCounter(cg, rbz, rby, rbx);
        if (z!=rbz || y!=rby || x!=rbx) {
            std::cout << " get/setAPGCounterGroupCounter function error: z : "<<z <<" rbz:" << rbz <<" y: " <<y << " rby: " << rby << " x: " << x<<" rbx : " << rbx <<endl;
        }
        else
            std::cout << " get/setAPGCounterGroupCounter function cg "<< cg << " PASS" <<endl;
    }
    // set/get counter groups compare
 
    for (int i=(int)CSC::DMD::APG_CGA; i<=(int)CSC::DMD::APG_CGF; i++) {
        cg = (CSC::DMD::CSCAPGCounterGroup)i;
        z=((int)cg<<2)+3; y=((int)cg<<2)+2; x=((int)cg<<2)+1; 
     
        pIManager->setAPGCounterGroupCmp(cg, z, y, x);
        pIManager->getAPGCounterGroupCmp(cg, rbz, rby, rbx);
        if (z!=rbz || y!=rby || x!=rbx) {
            std::cout << " get/setAPGCounterGroupCmp function error: z : "<<z <<" rbz:" << rbz <<" y: " <<y << " rby: " << rby << " x: " << x<<" rbx : " << rbx <<endl;
        }
        else
            std::cout << " get/setAPGCounterGroupCmp function cg "<< cg << " PASS" <<endl;
    }
    // set/get counter groups eanble

    for (int i=(int)CSC::DMD::APG_CGA; i<=(int)CSC::DMD::APG_CGF; i++) {
        cg = (CSC::DMD::CSCAPGCounterGroup)i;
        z=cg<<2+3; y=cg<<2+2; x=cg<<2+1; 
     
        pIManager->setAPGCounterGroupMsk(cg, z, y, x);
        pIManager->getAPGCounterGroupMsk(cg, rbz, rby, rbx);
        if (z!=rbz || y!=rby || x!=rbx) {
            std::cout << " get/setAPGCounterGroupMsk function error: z : "<<z <<" rbz:" << rbz <<" y: " <<y << " rby: " << rby << " x: " << x<<" rbx : " << rbx <<endl;
        }
        else
            std::cout << " get/setAPGCounterGroupMsk function cg "<< cg << " PASS" <<endl;
    }

    // set/get counter groups preset
 
    for (int i=(int)CSC::DMD::APG_CGA; i<=(int)CSC::DMD::APG_CGF; i++) {
        cg = (CSC::DMD::CSCAPGCounterGroup)i;
        z=((int)cg<<2)+3; y=((int)cg<<2)+2; x=((int)cg<<2)+1; 
     
        pIManager->setAPGCounterGroupPre(cg, z, y, x);
        pIManager->getAPGCounterGroupPre(cg, rbz, rby, rbx);
        if (z!=rbz || y!=rby || x!=rbx) {
            std::cout << " get/setAPGCounterGroupPre function error: z : "<<z <<" rbz:" << rbz <<" y: " <<y << " rby: " << rby << " x: " << x<<" rbx : " << rbx <<endl;
        }
        else
            std::cout << " get/setAPGCounterGroupPre function cg "<< cg << " PASS" <<endl;
    }

    //Loop counter
    CSC::DMD::CSCAPGLoopCounter lc;
    csc::UINT32 lp;
    csc::UINT32 rblp;
    for (int i=(int)CSC::DMD::APG_LC0; i<=(int)CSC::DMD::APG_LC3; i++) {
        lc = (CSC::DMD::CSCAPGLoopCounter)i;
        lp=(lc<<2+1); 
     
        pIManager->setAPGLoopCounter(lc, lp);
        pIManager->getAPGLoopCounter(lc, rblp);
        if (lp!=rblp ) {
            std::cout << " get/setAPGLoopCounter function error: loop counter : " <<lc<< " lp: "<<lp <<" rblp:" << rblp <<endl;

        }
        else 
            std::cout << " get/setAPGLoopCounter function : loop counter  : "<< lc  << " PASS" << endl;

    }

    csc::UINT32 addr;
    //Dgran counter
    /*
    int dg;
    csc::UINT32 addr;
    unsigned long long  word;
    unsigned long long  rbword;
    for (addr=0; addr<64; addr++) {
        for (int i=(int)CSC::DMD::APG_DGA; i<=(int)CSC::DMD::APG_DGB; i++) {
            dg = i;
            word=word<<2+3; 
         
            pIManager->setAPGDgramOutWord((CSC::DMD::CSCAPGDG)dg, addr, word);
            pIManager->getAPGDgramOutWord((CSC::DMD::CSCAPGDG)dg, addr, rbword);
            if (word != rbword) {
                std::cout << " get/setAPGDgram function error: addr : " << addr << " dg : " << dg << " word : "<< word <<" rbword:" << rbword <<endl;
            }
            else
                std::cout << " get/setAPGDgram function addr : " << addr << " dg : " << dg << " PASS" <<endl;
    
        }
    }

    for (addr=0; addr<64; addr++) {
        for (dg=CSC::DMD::APG_DGA; dg<=CSC::DMD::APG_DGB; dg++) {
            word = 0x555531111ULL; 
         
            pIManager->setAPGDgramInWord((CSC::DMD::CSCAPGDG)dg, addr, word);
            pIManager->getAPGDgramInWord((CSC::DMD::CSCAPGDG)dg, addr, rbword);
            if (word != rbword) {
                std::cout << " get/setAPGDgram Input Data Word function error: addr : " << addr << " dg : " << dg << " word : "<< word <<" rbword:" << rbword <<endl;
            }
            else {
                std::cout << " get/setAPGDgram Input Data Wordfunction addr : " << addr << " dg : " << dg << " PASS" <<endl;
            } 
        }
    }
    */

    //Modify Uram
    csc::UINT32 fd ;
    csc::UINT32 val;
    csc::UINT32 rbval;
    for (addr=0; addr<=16; addr++) {
        for (fd=(long)CSC::DMD::X_LOADFIELD; fd<=(long)CSC::DMD::Z_LOADFIELD; fd++) {
            val=(fd<<2+1); 
         
            pIManager->modifyUramLoadValField(addr, (CSC::DMD::CSCUramLoadField)fd, val);
            pIManager->getUramLoadValField(addr, (CSC::DMD::CSCUramLoadField)fd, rbval);
            if (val!=rbval) {
                std::cout << " get/modifyUramLoadValField function error: addr : "<<addr<<" field :"<<(CSC::DMD::CSCUramLoadField)fd << " val:" <<val <<" rbval : " <<rbval << endl;
            }
            else
                std::cout << " get/modifyUramLoadValField function : addr : "<<addr<<" field :"<<(CSC::DMD::CSCUramLoadField)fd  << " PASS" <<endl;
    
        }

    }
   
}


void createAPGCounters(CSCAPGCounterGroupBlockBase &apgCounterGrpBlock) throw (domain_error )
{

    // Note: this is fake data, It just serves for software testing purpose
    apgCounterGrpBlock.m_patternName = "UT_InstrumentManager";

    
    // ???
    apgCounterGrpBlock.m_omni        = OMNI;

    CSCAPGCounterGroupSetBase   apgCounterGrpSetA;
    CSCAPGCounterGroupSetBase   apgCounterGrpSetB;
    CSCAPGCounterGroupSetBase   apgCounterGrpSetC;
    CSCAPGCounterGroupSetBase   apgCounterGrpSetD;
    CSCAPGCounterGroupSetBase   apgCounterGrpSetE;
    CSCAPGCounterGroupSetBase   apgCounterGrpSetF;

    apgCounterGrpSetA.m_ID = CSCAPGCounterGroupSetBase::CounterGroupA;
    apgCounterGrpSetA.m_counter.m_x  = 0x0;
    apgCounterGrpSetA.m_counter.m_y  = 0x1;
    apgCounterGrpSetA.m_counter.m_z  = 0x2;
    apgCounterGrpSetA.m_preset.m_x   = 0x3;
    apgCounterGrpSetA.m_preset.m_y   = 0x4;
    apgCounterGrpSetA.m_preset.m_z   = 0x5;
    apgCounterGrpSetA.m_compare.m_x  = 0x6;
    apgCounterGrpSetA.m_compare.m_x  = 0x7;
    apgCounterGrpSetA.m_compare.m_x  = 0x8;
    apgCounterGrpSetA.m_enable.m_x   = 0x9;
    apgCounterGrpSetA.m_enable.m_x   = 0xA;
    apgCounterGrpSetA.m_enable.m_x   = 0xB;
    apgCounterGrpSetA.m_index.m_x    = 0xC;
    apgCounterGrpSetA.m_index.m_x    = 0xD;
    apgCounterGrpSetA.m_index.m_x    = 0xE;
    apgCounterGrpBlock.m_CGSets.push_back(apgCounterGrpSetA ); 

    apgCounterGrpSetB.m_ID = CSCAPGCounterGroupSetBase::CounterGroupB;
    apgCounterGrpSetB.m_counter.m_x  = 0x10;
    apgCounterGrpSetB.m_counter.m_y  = 0x11;
    apgCounterGrpSetB.m_counter.m_z  = 0x12;
    apgCounterGrpSetB.m_preset.m_x   = 0x13;
    apgCounterGrpSetB.m_preset.m_y   = 0x14;
    apgCounterGrpSetB.m_preset.m_z   = 0x15;
    apgCounterGrpSetB.m_compare.m_x  = 0x16;
    apgCounterGrpSetB.m_compare.m_y  = 0x17;
    apgCounterGrpSetB.m_compare.m_z  = 0x18;
    apgCounterGrpSetB.m_enable.m_x   = 0x19;
    apgCounterGrpSetB.m_enable.m_y   = 0x1A;
    apgCounterGrpSetB.m_enable.m_z   = 0x1B;
    apgCounterGrpSetB.m_index.m_x    = 0x1C;
    apgCounterGrpSetB.m_index.m_y    = 0x1D;
    apgCounterGrpSetB.m_index.m_z    = 0x1E;
    apgCounterGrpBlock.m_CGSets.push_back(apgCounterGrpSetB ); 


    apgCounterGrpSetC.m_ID = CSCAPGCounterGroupSetBase::CounterGroupC;
    apgCounterGrpSetC.m_counter.m_x  = 0x20;
    apgCounterGrpSetC.m_counter.m_y  = 0x21;
    apgCounterGrpSetC.m_counter.m_z  = 0x22;
    apgCounterGrpSetC.m_preset.m_x   = 0x23;
    apgCounterGrpSetC.m_preset.m_y   = 0x24;
    apgCounterGrpSetC.m_preset.m_z   = 0x25;
    apgCounterGrpSetC.m_compare.m_x  = 0x26;
    apgCounterGrpSetC.m_compare.m_y  = 0x27;
    apgCounterGrpSetC.m_compare.m_z  = 0x28;
    apgCounterGrpSetC.m_enable.m_x   = 0x29;
    apgCounterGrpSetC.m_enable.m_y   = 0x2A;
    apgCounterGrpSetC.m_enable.m_z   = 0x2B;
    apgCounterGrpSetC.m_index.m_x    = 0x2C;
    apgCounterGrpSetC.m_index.m_y    = 0x2D;
    apgCounterGrpSetC.m_index.m_z    = 0x2E;
    apgCounterGrpBlock.m_CGSets.push_back(apgCounterGrpSetC ); 


    apgCounterGrpSetD.m_ID = CSCAPGCounterGroupSetBase::CounterGroupD;
    apgCounterGrpSetD.m_counter.m_x  = 0x30;
    apgCounterGrpSetD.m_counter.m_y  = 0x31;
    apgCounterGrpSetD.m_counter.m_z  = 0x32;
    apgCounterGrpSetD.m_preset.m_x   = 0x33;
    apgCounterGrpSetD.m_preset.m_y   = 0x34;
    apgCounterGrpSetD.m_preset.m_z   = 0x35;
    apgCounterGrpSetD.m_compare.m_x  = 0x36;
    apgCounterGrpSetD.m_compare.m_y  = 0x37;
    apgCounterGrpSetD.m_compare.m_z  = 0x38;
    apgCounterGrpSetD.m_enable.m_x   = 0x39;
    apgCounterGrpSetD.m_enable.m_y   = 0x3A;
    apgCounterGrpSetD.m_enable.m_z   = 0x3B;
    apgCounterGrpSetD.m_index.m_x    = 0x3C;
    apgCounterGrpSetD.m_index.m_y    = 0x3D;
    apgCounterGrpSetD.m_index.m_z    = 0x3E;
    apgCounterGrpBlock.m_CGSets.push_back(apgCounterGrpSetD ); 


    apgCounterGrpSetE.m_ID = CSCAPGCounterGroupSetBase::CounterGroupE;
    apgCounterGrpSetE.m_counter.m_x  = 0x40;
    apgCounterGrpSetE.m_counter.m_y  = 0x41;
    apgCounterGrpSetE.m_counter.m_z  = 0x42;
    apgCounterGrpSetE.m_preset.m_x   = 0x43;
    apgCounterGrpSetE.m_preset.m_y   = 0x44;
    apgCounterGrpSetE.m_preset.m_z   = 0x45;
    apgCounterGrpSetE.m_compare.m_x  = 0x46;
    apgCounterGrpSetE.m_compare.m_y  = 0x47;
    apgCounterGrpSetE.m_compare.m_z  = 0x48;
    apgCounterGrpSetE.m_enable.m_x   = 0x49;
    apgCounterGrpSetE.m_enable.m_y   = 0x4A;
    apgCounterGrpSetE.m_enable.m_z   = 0x4B;
    apgCounterGrpSetE.m_index.m_x    = 0x4C;
    apgCounterGrpSetE.m_index.m_y    = 0x4D;
    apgCounterGrpSetE.m_index.m_z    = 0x4E;
    apgCounterGrpBlock.m_CGSets.push_back(apgCounterGrpSetE ); 


    apgCounterGrpSetF.m_ID = CSCAPGCounterGroupSetBase::CounterGroupF;
    apgCounterGrpSetF.m_counter.m_x  = 0x50;
    apgCounterGrpSetF.m_counter.m_y  = 0x51;
    apgCounterGrpSetF.m_counter.m_z  = 0x52;
    apgCounterGrpSetF.m_preset.m_x   = 0x53;
    apgCounterGrpSetF.m_preset.m_y   = 0x54;
    apgCounterGrpSetF.m_preset.m_z   = 0x55;
    apgCounterGrpSetF.m_compare.m_x  = 0x56;
    apgCounterGrpSetF.m_compare.m_y  = 0x57;
    apgCounterGrpSetF.m_compare.m_z  = 0x58;
    apgCounterGrpSetF.m_enable.m_x   = 0x59;
    apgCounterGrpSetF.m_enable.m_y   = 0x5A;
    apgCounterGrpSetF.m_enable.m_z   = 0x5B;
    apgCounterGrpSetF.m_index.m_x    = 0x5C;
    apgCounterGrpSetF.m_index.m_y    = 0x5D;
    apgCounterGrpSetF.m_index.m_z    = 0x5E;
    apgCounterGrpBlock.m_CGSets.push_back(apgCounterGrpSetF ); 



}

void createAPGMiscCounter( CSCAPGMiscCountersGroupBase &apgMisCounter) throw (domain_error)
{
    apgMisCounter.m_set.rpt_cnt = 0;
    apgMisCounter.m_set.lc0_cnt = 1;
    apgMisCounter.m_set.lc1_cnt = 2;
    apgMisCounter.m_set.lc2_cnt = 3;
    apgMisCounter.m_set.lc3_cnt = 4;
    apgMisCounter.m_set.cyc_boc = 0; // 1 bits
    apgMisCounter.m_set.cyc_cmp = 1;
    apgMisCounter.m_set.cyc_stop= 0;
    apgMisCounter.m_set.cyc_cnt = 5;
    apgMisCounter.m_set.ref_boc = 1; // 1 bits
    apgMisCounter.m_set.ref_addr= 4;
    apgMisCounter.m_set.ref_cnt = 8;
}

void createAPGDataGenInMux_DG_M(CSCAPGDataGenInMuxGroupBase &apgInMuxGroupBase ) throw (domain_error)
{
    apgInMuxGroupBase.m_block.omni = OMNI;
    apgInMuxGroupBase.m_block.id   = IDR_K2_PG_DGINMUX;
    apgInMuxGroupBase.m_block.dg   = CSCAPGDataGenRamBlockBase::RT_DG_M;
    apgInMuxGroupBase.m_block.len  = 1;

    PG_DGINMUX_SET m_set0;
    PG_DGINMUX_SET m_set1;
    unsigned int *bitlist0  = new unsigned int[4];
    bitlist0[0] = 3;
    bitlist0[1] = 0;
    bitlist0[2] = 1;
    bitlist0[3] = 2;
    unsigned int *datalist0 = new unsigned int[3];
    // first 6 bits;
    datalist0[0] = 1 << 5;
    datalist0[1] = 1 << 4;
    datalist0[2] = 1 << 3;

    unsigned int *bitlist1  = new unsigned int[7];
    bitlist1[0] = 6;
    bitlist1[1] = 0;
    bitlist1[2] = 1;
    bitlist1[3] = 2;
    bitlist1[4] = 3;
    bitlist1[5] = 4;
    bitlist1[6] = 5;

    unsigned int *datalist1 = new unsigned int[6];
    datalist1[0] = 1;
    datalist1[1] = 1 << 1;
    datalist1[2] = 1 << 2;
    datalist1[3] = 1 << 3;
    datalist1[4] = 1 << 4;
    datalist1[5] = 1 << 5;
   

    m_set0.mux = CSCAPGCmnConstants::DGInMuxInJ;
    m_set0.flexGate = 0;
    m_set0.bitlist  = bitlist0;
    m_set0.datalist = datalist0; 
    apgInMuxGroupBase.m_sets.push_back( m_set0 );

    m_set1.mux = CSCAPGCmnConstants::DGInMuxInK;
    m_set1.flexGate = 0;
    m_set1.bitlist  = bitlist1;
    m_set1.datalist = datalist1;
    apgInMuxGroupBase.m_sets.push_back( m_set1 );

    PG_DGINMUX_SET m_set2;
    unsigned int *bitlist2  = new unsigned int[4];
    bitlist2[0] = 3;
    bitlist2[1] = 0;
    bitlist2[2] = 1;
    bitlist2[3] = 2;

    unsigned int *datalist2 = new unsigned int[3];
    datalist2[0] = 0x3;
    datalist2[1] = 0x3 << 1;
    datalist2[2] = 0x3 << 2;

    m_set2.mux = CSCAPGCmnConstants::DGInMuxCoinX;
    m_set2.flexGate= 0;
    m_set2.bitlist = bitlist2;
    m_set2.datalist= datalist2;
    apgInMuxGroupBase.m_sets.push_back( m_set2 );
}


void deleteAPGDataGenInMux(CSCAPGDataGenInMuxGroupBase &apgInMuxGroupBase ) throw (domain_error)
{
    vector<PG_DGINMUX_SET>::iterator iter;
    for( iter =  apgInMuxGroupBase.m_sets.begin();
         iter != apgInMuxGroupBase.m_sets.end();
         ++iter ) {
        delete [](iter->bitlist);
        delete [](iter->datalist);
    }
    apgInMuxGroupBase.m_sets.clear();

}

void createAPGDataGenInMux_DG_N(CSCAPGDataGenInMuxGroupBase &apgInMuxGroupBase ) throw (domain_error)
{
    apgInMuxGroupBase.m_block.omni = OMNI;
    apgInMuxGroupBase.m_block.id   = IDR_K2_PG_DGINMUX;
    apgInMuxGroupBase.m_block.dg   = CSCAPGDataGenRamBlockBase::RT_DG_N;
    apgInMuxGroupBase.m_block.len  = 1;


    PG_DGINMUX_SET m_set0;
    PG_DGINMUX_SET m_set1;
    unsigned int *bitlist0  = new unsigned int[17];
    bitlist0[0]  = 16;
    bitlist0[1]  = 15;
    bitlist0[2]  = 14;
    bitlist0[3]  = 13;
    bitlist0[4]  = 12;
    bitlist0[5]  = 11;
    bitlist0[6]  = 10;
    bitlist0[7]  =  9;
    bitlist0[8]  =  8;
    bitlist0[9]  =  7;
    bitlist0[10] =  6;
    bitlist0[11] =  5;
    bitlist0[12] =  4;
    bitlist0[13] =  3;
    bitlist0[14] =  2;
    bitlist0[15] =  1;
    bitlist0[16] =  0;

    unsigned int *datalist0 = new unsigned int[16];
    datalist0[0] = 0;
    datalist0[1] = 1;
    datalist0[2] = 2;
    datalist0[3] = 3;
    datalist0[4] = 4;
    datalist0[5] = 5;
    datalist0[6] = 6;
    datalist0[7] = 7;
    datalist0[8] = 8;
    datalist0[9] = 9;
    datalist0[10] = 10;
    datalist0[11] = 11;
    datalist0[12] = 12;
    datalist0[13] = 13;
    datalist0[14] = 14;
    datalist0[15] = 15;
  
    m_set0.mux = CSCAPGCmnConstants::DGInMuxCoinY;
    m_set0.flexGate = 0;
    m_set0.bitlist  = bitlist0;
    m_set0.datalist = datalist0; 
    apgInMuxGroupBase.m_sets.push_back( m_set0 );

    unsigned int *bitlist1  = new unsigned int[4];
    bitlist1[0] = 3;
    bitlist1[1] = 15;
    bitlist1[2] = 14;
    bitlist1[3] = 13;
    unsigned int *datalist1 = new unsigned int[3];
    datalist1[0] = 0;
    datalist1[1] = 1;
    datalist1[2] = 2;

    // flex gate
    m_set1.mux = CSCAPGCmnConstants::DGInMuxFlexGate;
    m_set1.flexGate = 0xa;
    m_set1.bitlist  = bitlist1;
    m_set1.datalist = datalist1; 
    apgInMuxGroupBase.m_sets.push_back( m_set1 );


}

void createAPGScramTopoInMux(CSCAPGScramTopoInMuxGroupBase& topoInMux )throw (domain_error)
{


//void loadAPGScramTopoInMuxes(CSCAPGScramTopoInMuxGroupBase& scramTopoMuxes);
    topoInMux.m_block.omni = OMNI;
    topoInMux.m_block.id   = IDR_K2_PG_DGINMUX;
    topoInMux.m_block.len  = 8;

    PG_SCRAM_TOPO_INMUX_SET m_set0;
    PG_SCRAM_TOPO_INMUX_SET m_set1;
    PG_SCRAM_TOPO_INMUX_SET m_set2;
    PG_SCRAM_TOPO_INMUX_SET m_set3;
    PG_SCRAM_TOPO_INMUX_SET m_set4;
    PG_SCRAM_TOPO_INMUX_SET m_set5;
    PG_SCRAM_TOPO_INMUX_SET m_set6;
    PG_SCRAM_TOPO_INMUX_SET m_set7;

    m_set0.resource = 0x1;  // TOPO_M
    m_set0.topoOff  = 0;
    unsigned int *bitlist0  = new unsigned int[9];
    bitlist0[0]  =  8;
    bitlist0[1]  =  0;
    bitlist0[2]  =  1;
    bitlist0[3]  =  2;
    bitlist0[4]  =  3;
    bitlist0[5]  =  4;
    bitlist0[6]  =  5;
    bitlist0[7]  =  6;
    bitlist0[8]  =  7;
    m_set0.bitlist  = bitlist0;
    unsigned int *datalist0 = new unsigned int[8];
    datalist0[0]  =  0x0;
    datalist0[1]  =  0x1;
    datalist0[2]  =  0x2;
    datalist0[3]  =  0x3;
    datalist0[4]  =  0x4;
    datalist0[5]  =  0x5;
    datalist0[6]  =  0x6;
    datalist0[7]  =  0x7;
    datalist0[8]  =  0x8;
    m_set0.datalist = datalist0;

    m_set1.resource = 0x2; // TOPO_N
    m_set1.topoOff  = 0;
    unsigned int *bitlist1  = new unsigned int[9];
    m_set1.bitlist  = bitlist1;
    bitlist1[0]  =  0x8;
    bitlist1[1]  =  0x0;
    bitlist1[2]  =  0x1;
    bitlist1[3]  =  0x2;
    bitlist1[4]  =  0x3;
    bitlist1[5]  =  0x4;
    bitlist1[6]  =  0x5;
    bitlist1[7]  =  0x6;
    bitlist1[8]  =  0x7;

    unsigned int *datalist1 = new unsigned int[8];
    // valid bit 0 to 5
    datalist1[0]  =  0x3f;
    datalist1[1]  =  0x3e;
    datalist1[2]  =  0x3d;
    datalist1[3]  =  0x3c;
    datalist1[4]  =  0x3b;
    datalist1[5]  =  0x3a;
    datalist1[6]  =  0x39;
    datalist1[7]  =  0x38;
    m_set1.datalist = datalist1;

    m_set2.resource = 0x4;  // AG1_SCRAMA
    m_set2.topoOff  = 0;
    unsigned int *bitlist2  = new unsigned int[11];
    bitlist2[0]  = 10;
    bitlist2[1]  =  0;
    bitlist2[2]  =  1;
    bitlist2[3]  =  2;
    bitlist2[4]  =  3;
    bitlist2[5]  =  4;
    bitlist2[6]  =  5;
    bitlist2[7]  =  6;
    bitlist2[8]  =  7;
    bitlist2[9]  =  8;
    bitlist2[10] =  9;
    m_set2.bitlist  = bitlist2;

    unsigned int *datalist2 = new unsigned int[10];
    // valid bit 0 to 5
    datalist2[0]  =  0x0;
    datalist2[1]  =  0x1;
    datalist2[2]  =  0x2;
    datalist2[3]  =  0x4;
    datalist2[4]  =  0x8;
    datalist2[5]  =  0x10;
    datalist2[6]  =  0x20;
    datalist2[7]  =  0x0;
    datalist2[8]  =  0x1;
    datalist2[9]  =  0x2;
    m_set2.datalist = datalist2;

    m_set3.resource = 0x8; // AG1_SCRAMB
    m_set3.topoOff  = 0;
    unsigned int *bitlist3  = new unsigned int[11];
    bitlist3[0]  = 10;
    bitlist3[1]  =  0;
    bitlist3[2]  =  1;
    bitlist3[3]  =  2;
    bitlist3[4]  =  3;
    bitlist3[5]  =  4;
    bitlist3[6]  =  5;
    bitlist3[7]  =  6;
    bitlist3[8]  =  7;
    bitlist3[9]  =  8;
    bitlist3[10] =  9;
    m_set3.bitlist  = bitlist3;
    unsigned int *datalist3 = new unsigned int[10];
    // valid bit 0 to 5
    datalist3[0]  =  0x3;
    datalist3[1]  =  0x6;
    datalist3[2]  =  0xC;
    datalist3[3]  =  0x18;
    datalist3[4]  =  0x30;
    datalist3[5]  =  0x21;
    datalist3[6]  =  0x3;
    datalist3[7]  =  0x6;
    datalist3[8]  =  0xC;
    datalist3[9]  =  0x18;
    m_set3.datalist = datalist3;

    m_set4.resource = 0x10; // AG1_SCRAMC
    m_set4.topoOff  = 0;
    unsigned int *bitlist4  = new unsigned int[11];
    bitlist4[0]  = 10;
    bitlist4[1]  =  0;
    bitlist4[2]  =  1;
    bitlist4[3]  =  2;
    bitlist4[4]  =  3;
    bitlist4[5]  =  4;
    bitlist4[6]  =  5;
    bitlist4[7]  =  6;
    bitlist4[8]  =  7;
    bitlist4[9]  =  8;
    bitlist4[10] =  9;
    m_set4.bitlist  = bitlist4;
    unsigned int *datalist4 = new unsigned int[10];
    // valid bit 0 to 5
    datalist4[0]  =  0x15;
    datalist4[1]  =  0x2a;
    datalist4[2]  =  0x15;
    datalist4[3]  =  0x2a;
    datalist4[4]  =  0x15;
    datalist4[5]  =  0x2a;
    datalist4[6]  =  0x15;
    datalist4[7]  =  0x2a;
    datalist4[8]  =  0x15;
    datalist4[9]  =  0x2a;
    m_set4.datalist = datalist4;

    m_set5.resource = 0x20;  // AG2_SCRAMA
    m_set5.topoOff  = 0;
    unsigned int *bitlist5  = new unsigned int[11];
    bitlist5[0]  = 10;
    bitlist5[1]  =  0;
    bitlist5[2]  =  1;
    bitlist5[3]  =  2;
    bitlist5[4]  =  3;
    bitlist5[5]  =  4;
    bitlist5[6]  =  5;
    bitlist5[7]  =  6;
    bitlist5[8]  =  7;
    bitlist5[9]  =  8;
    bitlist5[10] =  9;
    m_set5.bitlist  = bitlist5;
    unsigned int *datalist5 = new unsigned int[10];
    // valid bit 0 to 5
    datalist5[0]  =  0x20;
    datalist5[1]  =  0x10;
    datalist5[2]  =  0x08;
    datalist5[3]  =  0x04;
    datalist5[4]  =  0x02;
    datalist5[5]  =  0x01;
    datalist5[6]  =  0x20;
    datalist5[7]  =  0x10;
    datalist5[8]  =  0x08;
    datalist5[9]  =  0x04;
    m_set5.datalist = datalist5;

    m_set6.resource = 0x40;  // AG2_SCRAMB
    m_set6.topoOff  = 0;
    unsigned int *bitlist6  = new unsigned int[11];
    bitlist6[0]  = 10;
    bitlist6[1]  =  0;
    bitlist6[2]  =  1;
    bitlist6[3]  =  2;
    bitlist6[4]  =  3;
    bitlist6[5]  =  4;
    bitlist6[6]  =  5;
    bitlist6[7]  =  6;
    bitlist6[8]  =  7;
    bitlist6[9]  =  8;
    bitlist6[10] =  9;
    m_set6.bitlist  = bitlist6;
    unsigned int *datalist6 = new unsigned int[10];
    // valid bit 0 to 5
    datalist6[0]  =  0x30;
    datalist6[1]  =  0x18;
    datalist6[2]  =  0x0C;
    datalist6[3]  =  0x06;
    datalist6[4]  =  0x03;
    datalist6[5]  =  0x01;
    datalist6[6]  =  0x30;
    datalist6[7]  =  0x18;
    datalist6[8]  =  0x0C;
    datalist6[9]  =  0x06;
    m_set6.datalist = datalist6;

    m_set7.resource = 0x80;  // AG2_SCRAMC
    m_set7.topoOff  = 0;
    unsigned int *bitlist7  = new unsigned int[11];
    bitlist7[0]  = 10;
    bitlist7[1]  =  0;
    bitlist7[2]  =  1;
    bitlist7[3]  =  2;
    bitlist7[4]  =  3;
    bitlist7[5]  =  4;
    bitlist7[6]  =  5;
    bitlist7[7]  =  6;
    bitlist7[8]  =  7;
    bitlist7[9]  =  8;
    bitlist7[10] =  9;
    m_set7.bitlist  = bitlist7;
    unsigned int *datalist7 = new unsigned int[10];
    datalist7[0]  =  0x2a;
    datalist7[1]  =  0x15;
    datalist7[2]  =  0x2a;
    datalist7[3]  =  0x15;
    datalist7[4]  =  0x2a;
    datalist7[5]  =  0x15;
    datalist7[6]  =  0x2a;
    datalist7[7]  =  0x15;
    datalist7[8]  =  0x2a;
    datalist7[9]  =  0x15;
    m_set7.datalist = datalist7;

    topoInMux.m_sets.push_back( m_set0 );
    topoInMux.m_sets.push_back( m_set1 );
    topoInMux.m_sets.push_back( m_set2 );
    topoInMux.m_sets.push_back( m_set3 );
    topoInMux.m_sets.push_back( m_set4 );
    topoInMux.m_sets.push_back( m_set5 );
    topoInMux.m_sets.push_back( m_set6 );
    topoInMux.m_sets.push_back( m_set7 );
}


void deleteAPGScramTopoInMux(CSCAPGScramTopoInMuxGroupBase& topoInMux )throw (domain_error)
{
  vector<PG_SCRAM_TOPO_INMUX_SET>::iterator iter;
  for( iter =  topoInMux.m_sets.begin();
       iter != topoInMux.m_sets.end();
       ++iter ) {
      delete [](iter->bitlist);
      delete [](iter->datalist);
  }
  topoInMux.m_sets.clear();

}

void createAPGScrambleRAM( CSCAPGScrambleRamGroupBase& scramRam ) throw (domain_error)
{

    unsigned int i =0;
    scramRam.m_block.omni = OMNI;
    scramRam.m_block.id   = IDR_K2_PG_SCRAMBLE_RAM;
    scramRam.m_block.len  = 0;

    PG_SCRAMBLE_RAM_SET m_set0;
    PG_SCRAMBLE_RAM_SET m_set1;
    PG_SCRAMBLE_RAM_SET m_set2;
    PG_SCRAMBLE_RAM_SET m_set3;
    PG_SCRAMBLE_RAM_SET m_set4;
    PG_SCRAMBLE_RAM_SET m_set5;

    m_set0.scrambleRAM = 0x1; // RAM_A
    m_set0.scr         = RT_SCR_M;
    m_set0.startaddr   = 0x0;
    m_set0.endaddr     = S_PG_SCR_RAM_MA-1;
    unsigned int *datalist0 = new unsigned int[S_PG_SCR_RAM_MA+1];
    memset( datalist0, 0, sizeof(unsigned int) * S_PG_SCR_RAM_MA );
    for( i=0; i < S_PG_SCR_RAM_MA; i++ ) {
        datalist0[i] = i & M_PG_SCR_RAM_MA;
    }
    m_set0.datalist    = datalist0;


    m_set1.scrambleRAM = 0x2; // RAM_B
    m_set1.scr         = RT_SCR_M;
    m_set1.startaddr   = 0x0;
    m_set1.endaddr     = S_PG_SCR_RAM_MB-1;
    unsigned int *datalist1 = new unsigned int[S_PG_SCR_RAM_MB+1];
    memset( datalist1, 0, sizeof(unsigned int) * S_PG_SCR_RAM_MB );

    for( i=0; i < S_PG_SCR_RAM_MA; i++ ) {
        datalist1[i] = (i+1) & M_PG_SCR_RAM_MB;
    }
    m_set1.datalist    = datalist1;

    m_set2.scrambleRAM = 0x4; // RAM_C
    m_set2.scr         = RT_SCR_M;
    m_set2.startaddr   = 0x0;
    m_set2.endaddr     = S_PG_SCR_RAM_MC-1;
    unsigned int *datalist2 = new unsigned int[S_PG_SCR_RAM_MC+1];
    memset( datalist2, 0, sizeof(unsigned int) * S_PG_SCR_RAM_MC );
    for( i=0; i < S_PG_SCR_RAM_MA; i++ ) {
        datalist2[i] = (i+2) & M_PG_SCR_RAM_MC;
    }
    m_set2.datalist    = datalist2;

    //

    m_set3.scrambleRAM = 0x1; // RAM_A
    m_set3.scr         = RT_SCR_N;
    m_set3.startaddr   = 0x0;
    m_set3.endaddr     = S_PG_SCR_RAM_MA-1;
    unsigned int *datalist3 = new unsigned int[S_PG_SCR_RAM_MA+1];
    memset( datalist3, 0, sizeof(unsigned int) * S_PG_SCR_RAM_MA );
    for( i=0; i < S_PG_SCR_RAM_MA; i++ ) {
        datalist3[i] = (i+3 ) & M_PG_SCR_RAM_MA;
    }
    m_set3.datalist    = datalist3;


    m_set4.scrambleRAM = 0x2; // RAM_B
    m_set4.scr         = RT_SCR_N;
    m_set4.startaddr   = 0x0;
    m_set4.endaddr     = S_PG_SCR_RAM_MB-1;
    unsigned int *datalist4 = new unsigned int[S_PG_SCR_RAM_MB+1];
    memset( datalist4, 0, sizeof(unsigned int) * S_PG_SCR_RAM_MB );

    for( i=0; i < S_PG_SCR_RAM_MA; i++ ) {
        datalist4[i] = (i+4) & M_PG_SCR_RAM_MB;
    }
    m_set4.datalist    = datalist4;

    m_set5.scrambleRAM = 0x4; // RAM_C
    m_set5.scr         = RT_SCR_N;
    m_set5.startaddr   = 0x0;
    m_set5.endaddr     = S_PG_SCR_RAM_MC-1;
    unsigned int *datalist5 = new unsigned int[S_PG_SCR_RAM_MC+1];
    memset( datalist5, 0, sizeof(unsigned int) * S_PG_SCR_RAM_MC );
    for( i=0; i < S_PG_SCR_RAM_MA; i++ ) {
        datalist5[i] = (i+5) & M_PG_SCR_RAM_MC;
    }
    m_set5.datalist    = datalist5;

    scramRam.m_sets.push_back( m_set0 );
    scramRam.m_sets.push_back( m_set1 );
    scramRam.m_sets.push_back( m_set2 );
    scramRam.m_sets.push_back( m_set3 );
    scramRam.m_sets.push_back( m_set4 );
    scramRam.m_sets.push_back( m_set5 );

    scramRam.m_block.len = scramRam.m_sets.size();

}


void deleteAPGScrambleRAM( CSCAPGScrambleRamGroupBase& scramRam ) throw (domain_error)
{
    vector<PG_SCRAMBLE_RAM_SET>::iterator iter;
    for( iter =  scramRam.m_sets.begin();
         iter != scramRam.m_sets.end();
         ++iter ) {
        delete [](iter->datalist);
    }
    scramRam.m_sets.clear();
}

void createAPGTopoRAM(CSCAPGTopoRamGroupBase& topoRam) throw (domain_error)
{ 
    topoRam.m_block.omni = OMNI;
    topoRam.m_block.id   = IDR_K2_PG_TOPO_RAM;
    topoRam.m_block.len  = 0;

    unsigned int i;
    PG_TOPO_RAM_SET m_setM;
    PG_TOPO_RAM_SET m_setN;

    m_setM.topo      = RT_TOPO_M;
    m_setM.startaddr = 0;
    m_setM.endaddr   = S_PG_TP_RAM0_M-1;
    unsigned int *datalist_M0 = new unsigned int[S_PG_TP_RAM0_M+1];
    unsigned int *datalist_M1 = new unsigned int[S_PG_TP_RAM1_M+1];
    for( i=0; i < S_PG_TP_RAM0_M; i++ ) {
        datalist_M0[i] = i & M_PG_TP_RAM0_M;
    }
    for( i=0; i < S_PG_TP_RAM1_M; i++ ) {
        datalist_M1[i] = (i+1) & M_PG_TP_RAM1_M;
    }
    m_setM.b17_0     = datalist_M0;
    m_setM.b35_18    = datalist_M1;


    m_setN.topo      = RT_TOPO_N;
    m_setN.startaddr = 0;
    m_setN.endaddr   = S_PG_TP_RAM0_N-1;
    unsigned int *datalist_N0 = new unsigned int[S_PG_TP_RAM0_N+1];
    unsigned int *datalist_N1 = new unsigned int[S_PG_TP_RAM1_N+1];
    unsigned int j;
    for( i=0, j= M_PG_TP_RAM0_N; i < S_PG_TP_RAM0_N; i++, j-- ) {
        datalist_N0[i] = j & M_PG_TP_RAM0_N;        
    }
    for( i=0, j= M_PG_TP_RAM1_N; i < S_PG_TP_RAM1_M; i++, j-- ) {
        datalist_N1[i] = (j-1) & M_PG_TP_RAM1_N;
    }
    m_setN.b17_0     = datalist_N0;
    m_setN.b35_18    = datalist_N1;

    topoRam.m_sets.push_back( m_setM );
    topoRam.m_sets.push_back( m_setN );
    topoRam.m_block.len = topoRam.m_sets.size();
}



void deleteAPGTopoRAM(CSCAPGTopoRamGroupBase& topoRam) throw (domain_error)
{
    vector<PG_TOPO_RAM_SET>::iterator iter;
    for( iter =  topoRam.m_sets.begin();
         iter != topoRam.m_sets.end();
         ++iter ) {
        delete [](iter->b35_18);
        delete [](iter->b17_0);
    }
    topoRam.m_sets.clear();
}


void createAPGDataSetRAM_M( CSCAPGDataGenRamBlockBase &apgGenRam) throw (domain_error)
{
    apgGenRam.m_omni          = OMNI;
    apgGenRam.m_dataGen       = RT_DG_M;
    apgGenRam.m_lengthTransRow= S_PG_DG_RAM0_M-1;

    //apgGenRam.m_transpose
    unsigned int **pptr = new unsigned int * [CSCAPGDataGenRamSetBase::RowSize];
    unsigned int k =0;
    for( int i=0; i < CSCAPGDataGenRamSetBase::RowSize; i++ ) {
        pptr[i] = new unsigned int[apgGenRam.m_lengthTransRow];
        memset( pptr[i], 0 , sizeof(int) * apgGenRam.m_lengthTransRow );
        unsigned int *ptr = pptr[i];
        for( unsigned int j=0; j < apgGenRam.m_lengthTransRow; j++ ) {
            *ptr = k++;
            ptr++;
        }
    }

    apgGenRam.m_transpose = pptr;
}

void deleteAPGDataSetRAM_M( CSCAPGDataGenRamBlockBase &apgGenRam) throw (domain_error)
{

    unsigned int **pptr = apgGenRam.m_transpose;
    unsigned int *ptr;
    for( int i=0; i < CSCAPGDataGenRamSetBase::RowSize; i++) {
        ptr = pptr[i];
        delete []ptr;
    }
    delete pptr;
    apgGenRam.m_transpose      = 0;
    apgGenRam.m_lengthTransRow = 0;
}


void createAPGDataSetRAM_N( CSCAPGDataGenRamBlockBase &apgGenRam) throw (domain_error)
{
    apgGenRam.m_omni          = OMNI;
    apgGenRam.m_dataGen       = RT_DG_N;
    apgGenRam.m_lengthTransRow= S_PG_DG_RAM0_M-1;

    //apgGenRam.m_transpose
    unsigned int **pptr = new unsigned int * [CSCAPGDataGenRamSetBase::RowSize];
    unsigned int k =0;
    for( int i=0; i < CSCAPGDataGenRamSetBase::RowSize; i++ ) {
        pptr[i] = new unsigned int[apgGenRam.m_lengthTransRow];
        memset( pptr[i], 0 , sizeof(int) * apgGenRam.m_lengthTransRow );
        unsigned int *ptr = pptr[i];
        for( unsigned int j=0; j < apgGenRam.m_lengthTransRow; j++ ) {
            *ptr = k++ + 1;
            ptr++;
        }
    }

    apgGenRam.m_transpose = pptr;
}


void deleteAPGDataSetRAM_N( CSCAPGDataGenRamBlockBase &apgGenRam) throw (domain_error)
{

    unsigned int **pptr = apgGenRam.m_transpose;
    unsigned int *ptr;
    for( int i=0; i < CSCAPGDataGenRamSetBase::RowSize; i++ ) {
        ptr = pptr[i];
        delete []ptr;
    }
    delete pptr;
    apgGenRam.m_transpose      = 0;
    apgGenRam.m_lengthTransRow = 0;
}




