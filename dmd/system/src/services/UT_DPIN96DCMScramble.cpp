
/**
 *  Copyright(C) Credence Systems Corporation 2005.
 *  All rights reserved.
 *
 *  UT_DPIN96DCMBusMaster - unit test of DPIN96DCMBusMaster
 * 
 * //<unitTestName>UT_DPIN96DCMScramble</unitTestName>
 * //<unitTestFiles>
 * //DPIN96CardImp.cpp
 * //</unitTestFiles>
 *
 * @author C Ko
 * @version 05/24/2005
 */
#include <iostream>
#include <fstream>

#include "CInstrumentInfo.h"
#include "CException.h"
#include "CSCGenericException.h"
#include "CscDmdApi.h"
                               
#include "DPIN96CardImp.h"
#include "DPIN96DCMScramble.h"
#include "CInstrumentManager.h"

#include "CSCMessageDriverInterface.h"

#include "testerbus/instrument/InstrumentInfo.h"

#ifdef CSC_BENCHMARK_EN
#include "CSCTracer.h"
#endif

#include "UT_ServicesUtil.h"

#ifdef DIAMOND_LINUX
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#endif
#include "csc_rt.h"

using namespace std;
using namespace csc;
using namespace LTXC;

//constants for benchmarking
#ifdef CSC_BENCHMARK_EN
///double CPU_SPEED = 2395.902;  //MHz  
#endif


bool testDPIN96DCMScramble(
    Core::InstrumentInfo const * instInfo,
    int mod,
    int slot,
    bool simulation);

int main()
{
  //int timerSetup = 0;	
    int result = 0;
    //bool errFlag = false;
    
    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    //CSCTHConfigMap *pTHConfig            = CSCTHConfigMap::getInstance();
    vector<CSCTHConfigMap::SlotConfigMap> slotConfigMapVec;
    vector<CSCTHConfigMap::SlotConfigMap>::iterator  configIter;

    //for benchmarking purposes
#ifdef CSC_BENCHMARK_EN
     CSCTRACER_SETCLKRATE(CPU_SPEED); //MHz
#endif

    pMsgDrvIf->getTestHeadConfig( slotConfigMapVec );
    
    try {
      //CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance();
//      pIManager->initIM();
//      pIManager->initInstruments();
//      pIManager->initCleanup();
      int module = 0;
      int slot   = 0;
      int n      = 0;
      int brdOffset = 0;
      //char filNameBuff[64];
      //char tempBuff[128];
      teInstrumentType instType;
      //UINT32 data;
      fstream fOut;
      for( configIter = slotConfigMapVec.begin(), brdOffset=0;
           configIter != slotConfigMapVec.end();
           ++configIter ){
          module  = configIter->get_m_module();
          slot    = configIter->get_m_slot();
          instType= configIter->get_m_instrumentType();
          n       = module * KMAX_SLOT + slot;
        
          if (instType == csc::keInstrumentType_DPin96){
              if (UT_ServicesUtil::isOnline()){
                  if ( (slot== 0) || (slot == 1) ) {
                  
                      cout << "test module" << showbase << hex << module << "\tslot" << slot << endl; 
                      if( testDPIN96DCMScramble(pMsgDrvIf->getInstInfoObj(module, slot), module,  slot, false) == false ){
                          result = 4;
                      }
                      //break;
                  }
              }
          
#ifdef CSC_BENCHMARK_EN
              runBenchMarkTest(pMsgDrvIf->getInstInfoObj(module, slot), module, slot, false);
#endif
          
          }else if (UT_ServicesUtil::isSimulation()){
          
#ifdef CSC_BENCHMARK_EN
          
#endif
        }else{
            // primarily an online / simulation test
#ifdef CSC_BENCHMARK_EN
            runBenchMarkTest(0, 0, 0, true);
#endif
        }
      }
      
    } 

    catch (CSCErrorException &e ) {
      result = 10;
    }

    catch(exception& e){
      cerr << e.what() << endl;
      result = 12;
    }


    if( result == 0 ){
        cout << "UT_DPIN96DCMScramble Test PASSED!" << endl;
    }else{
        cout << "UT_DPIN96DCMScramble Test FAILED!" << endl;
    }
    return result;
}

#ifdef CSC_BENCHMARK_EN
void runBenchMarkTest(Core::InstrumentInfo const * instInfo, int mod, int slot, bool simulation){
    //
    //  instantiate DPIN96CardImp and exercise its'
    //  load{Period, Timing, Format} methods as well as
    //  set/get Timing and set/get Period
    //
}
#endif

bool testDPIN96DCMScramble(
    Core::InstrumentInfo const * instInfo,
    int mod,
    int slot,
    bool simulation)
{

    CSCDPIN96CardImp        *pCardImp       = 0;
    //CSCDPIN96DCMScramble    *pDCMScramble   = 0;
    bool                    status          = true;

    if (!simulation)
        pCardImp = new CSCDPIN96CardImp(instInfo, mod, slot, "");

    for (int j=0; j < 8; j++) {


        unsigned long startAddr    =  0x1997a1;
        // (64 * 1024) /4  =16384 
        // 128/ 4  = 32
        // 16384 - 32 * 10 = 16064
        unsigned long userVecCount = 16064  + (128/4) * (j+ 2);
        unsigned long buffSizeBlk  = userVecCount * 2;   // twice of data
        unsigned long *pData       = new unsigned long[buffSizeBlk + 1];
        memset( pData, 0, buffSizeBlk );

        unsigned long *pTemp  = pData;
        unsigned int i=0;
        for( i=0; i < buffSizeBlk; i++ ) {
            if( i % 2 ){
                *pTemp = 0xaaaaaaaa;
            }else {
                *pTemp = 0x55555555;
            }
            pTemp++;
        }


	UINT32 mc_num =0;
	cout << "MC number = " << mc_num << endl;
        cout <<  "number of vector to be transfer : " << userVecCount << "\tData Size= " << userVecCount * 4 << endl;
        status = pCardImp->runHW_DCM_Scram_Xfer( startAddr, 
                                                 userVecCount,  
                                                 pData, 
                                                 mc_num,        
                                                 CSC::Services::DCM_SCRAMBL_48BIT,  
                                                 CSC::Services::DCM_FILTER_DATA_ONLY, 
                                                 CSC::Services::REC_SIZE_32BIT, 
                                                 false 
                                                ); 

        fstream fOut;
        char tempBuff[128];
        sprintf(tempBuff, "DCMScramble_%d_%d_run%d.txt",mod, slot,j );
        fOut.open( tempBuff, ios::out );

        pTemp = pData;
        for( i =0; i < buffSizeBlk; i++ ){
            fOut << "index " << setw( 4 ) << i;
            fOut << "\tdata =" << showbase << hex << setw(10) << *pTemp << endl;
            pTemp++;
        }
        fOut.close();


        delete []pData;
        pData = 0;
    }

    
    if( pCardImp ){
        delete pCardImp;
        pCardImp = 0;
    }    


  
    return status;
}


