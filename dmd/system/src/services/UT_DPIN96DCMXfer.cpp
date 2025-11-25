
/**
 *  Copyright(C) Credence Systems Corporation 2006.
 *  All rights reserved.
 *
 *  UT_DPIN96DCMXfer - unit test of DPIN96DCMXfer
 * 
 *
 *
 * @author C Ko
 * @version 10/05/2006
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
#include "CDPIN96RegDef.h"

#include "CSCMessageDriverInterface.h"

#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"
#include "testerbus/hwaccess/HWContext.h"       // HWContext
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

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


bool testDPIN96DCMXfer(Core::InstrumentInfo const * instInfo, Core::RegisterBus & dmdBus, int mod, int slot, bool simulation);
void create_DCM_Fail_DiagonalVec( UINT32* pData, UINT32 buffRec, UINT32 vecCnt );
void create_DCM_Capture_DiagonalVec( UINT32 *pData, UINT32 buffSize, UINT32 vecCnt );
void create_DCM_Mix_DiagonalVec( UINT32 *pData, UINT32 buffSize, UINT32 vecCnt );
void write_DCM_mem( UINT32 startVecAddr, UINT32 vecCnt, UINT32 *pData, Core::RegisterBus & dmdBus );
void dump_data_to_file( fstream &fOut, UINT32 vecCnt, UINT32 *pData, UINT32 dwordPerVec );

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
              Core::InstrumentInfo const * instInfo(pMsgDrvIf->getInstInfoObj( module, slot));
              Core::RegisterBus & dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"));
              if (UT_ServicesUtil::isOnline()){
                  if ( (slot== 0) || (slot == 0) ) {
                  
                      cout << "test module" << showbase << hex << module << "\tslot" << slot << endl; 
                      if( testDPIN96DCMXfer(instInfo, dmdBus, module,  slot, false) == false ){
                          result = 4;
                      }
                      //break;
                  }
              }
          
#ifdef CSC_BENCHMARK_EN
              runBenchMarkTest(instInfo, module, slot, false);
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
        cout << "UT_DPIN96DCMXfer Test PASSED!" << endl;
    }else{
        cout << "UT_DPIN96DCMXfer Test FAILED!" << endl;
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

bool testDPIN96DCMXfer(
    Core::InstrumentInfo const * instInfo,
    Core::RegisterBus & dmdBus,
    int mod,
    int slot,
    bool simulation)
{

    CSCDPIN96CardImp        *pCardImp       = 0;
    bool                    status          = true;

    if (simulation)
        return false;

    pCardImp = new CSCDPIN96CardImp(instInfo, mod, slot, "");

    unsigned long startAddr    =  0;
    unsigned long scalar       =  4;
    // DMA block size 65280
    // DCM capture side has 3 DWORDS per vector
    
    unsigned long userVecCount = 256;
    unsigned long buffBlk      = userVecCount * 3;  // size in DWord 
    unsigned long *pData       = new unsigned long[(buffBlk + 1) * scalar];
    unsigned long *pResData    = new unsigned long[(buffBlk + 1) * scalar];
    UINT32   mc_num            = 0;

    // DCM_Fail Test
    memset(pData, 0, buffBlk * sizeof(unsigned long) * scalar);
    memset(pResData, 0, buffBlk * sizeof(unsigned long) * scalar);
    create_DCM_Fail_DiagonalVec( pData, buffBlk * scalar, userVecCount * scalar );
    write_DCM_mem( 0, userVecCount, pData, dmdBus );    
    for( mc_num =0; mc_num < 2; mc_num++ ) {
      memset( pResData, 0, buffBlk * sizeof(unsigned long) );
      cout << "MC number = " << mc_num << endl;
      cout <<  "number of vector to be transfer : " << 256 << "\tData Size= " << 256 * 12 << endl;
      status = pCardImp->run_DCM_96Bit_Xfer( startAddr,
					     256,
					     pResData,
					     mc_num,
					     2 );                  
      fstream fOut;
      char tempBuff[128];
      sprintf(tempBuff, "UT_DCM_FCM_Xfer_%d_%d_mc_num%d.txt",mod, slot, (unsigned int) mc_num );
      fOut.open( tempBuff, ios::out );      
      dump_data_to_file( fOut, userVecCount, pResData, 3 );           
      fOut.close();
    }


    // DCM_Capture Test
    memset(pData, 0, buffBlk * sizeof(unsigned long) * scalar);
    memset(pResData, 0, buffBlk * sizeof(unsigned long) * scalar);
    create_DCM_Capture_DiagonalVec( pData, buffBlk * scalar, userVecCount * scalar );
    write_DCM_mem( 0, userVecCount, pData, dmdBus );    
    for( mc_num =0; mc_num < 2; mc_num++ ) {
      memset( pResData, 0, buffBlk * sizeof(unsigned long) );
      cout << "MC number = " << mc_num << endl;
      cout <<  "number of vector to be transfer : " << 256 << "\tData Size= " << 256 * 12 << endl;
      status = pCardImp->run_DCM_96Bit_Xfer( startAddr,
					     256,
					     pResData ,
					     mc_num,
					     1 );                  
      fstream fOut;
      char tempBuff[128];
      sprintf(tempBuff, "UT_DCM_Capture_Xfer_%d_%d_mc_num%d.txt",mod, slot, (unsigned int) mc_num );
      fOut.open( tempBuff, ios::out );      
      dump_data_to_file( fOut, userVecCount, pResData, 3 );           
      fOut.close();
    }

    // Mixture FCM/DCM Test
    memset(pData, 0, buffBlk * sizeof(unsigned long) * scalar);
    memset(pResData, 0, buffBlk * sizeof(unsigned long) * scalar);
    create_DCM_Mix_DiagonalVec( pData, buffBlk * scalar, userVecCount * scalar );
    write_DCM_mem( 0, userVecCount, pData, dmdBus );    
    for( mc_num =0; mc_num < 2; mc_num++ ) {
      memset( pResData, 0, buffBlk * sizeof(unsigned long) );
      cout << "MC number = " << mc_num << endl;
      cout <<  "number of vector to be transfer : " << 256 << "\tData Size= " << 256 * 12 << endl;
      status = pCardImp->run_DCM_96Bit_Xfer( startAddr,
					     256,
					     pResData ,
					     mc_num,
					     2);                  
      fstream fOut;
      char tempBuff[128];
      sprintf(tempBuff, "UT_DCM_Mix_Xfer_%d_%d_mc_num%d.txt",mod, slot, (unsigned int) mc_num );
      fOut.open( tempBuff, ios::out );      
      dump_data_to_file( fOut, userVecCount, pResData, 3 );           
      fOut.close();
    }

    delete []pData;
    pData = 0;
   
    delete []pResData;
    pResData = 0;
    
    if( pCardImp ){
        delete pCardImp;
        pCardImp = 0;
    }    
  
    return status;
}


void create_DCM_Fail_DiagonalVec( UINT32 *pData, UINT32 buffSize, UINT32 vecCnt )
{
    UINT32 *pTemp = pData;
    const unsigned long vecRec = 3;

    UINT32 temp0 = 0x1;
    UINT32 temp1 = 0x10000; // bit[63::48]
    UINT32 temp1_inc = 0x10000;                           
    UINT32 temp2 = 0x1;     // bit[64] fail data
    for( UINT32 i=0; i < vecCnt; i++ ) {
        for( UINT32 j=0; j < vecRec; j++ ) {
            switch( j ) {
            case 0:
                if (temp0 == 0) {
                    temp0 = 0x1;
                }
                *pTemp = temp0;
                temp0  = temp0 << 1;
                break;
            case 1:
                *pTemp = temp1;
                temp1 += temp1_inc;
                break;
            case 2:
                *pTemp = temp2;
                break;
            }
            pTemp++;
        }
    }
}


void create_DCM_Capture_DiagonalVec( UINT32 *pData, UINT32 buffSize, UINT32 vecCnt )
{
    UINT32 *pTemp = pData;
    const unsigned long vecRec = 3;

    UINT32 temp0 = 0x80000000;
    UINT32 temp1 = 0x40000; // bit[63::48]
    UINT32 temp1_inc = 0x10000;                           
    UINT32 temp2 = 0x2;     // bit[65] stored data type
    for( UINT32 i=0; i < vecCnt; i++ ) {
        for( UINT32 j=0; j < vecRec; j++ ) {
            switch( j ) {
            case 0:
                if (temp0 == 0) {
                    temp0 = 0x80000000;
                }
                *pTemp = temp0;
                temp0  = temp0 >> 1;
                break;
            case 1:
                *pTemp = temp1;
                temp1 += temp1_inc;
                break;
            case 2:
                *pTemp = temp2;
                break;
            }
            pTemp++;
        }
    }
}

void create_DCM_Mix_DiagonalVec( UINT32 *pData, UINT32 buffSize, UINT32 vecCnt )
{
    UINT32 *pTemp = pData;
    const unsigned long vecRec = 3;

    UINT32 temp0 = 0x1;
    UINT32 temp1 = 0x10000; // bit[63::48]
    UINT32 temp1_inc = 0x10000;                           
    for( UINT32 i=0; i < vecCnt; i++ ) {
        for( UINT32 j=0; j < vecRec; j++ ) {
            switch( j ) {
            case 0:
                if (temp0 == 0) {
                    temp0 = 0x1;
                }
                *pTemp = temp0;
                temp0  = temp0 << 1;
                break;
            case 1:
                *pTemp = temp1;
                temp1 += temp1_inc;
                break;
            case 2:
	      if( (i % 2 ) == 0 ) {
		*pTemp = 0x1;
	      } else {
		*pTemp = 0x2;
	      }
	      break;
            }
            pTemp++;
        }
    }
}



void write_DCM_mem( UINT32 startAddr, UINT32 vecCnt, UINT32 *pUserData, Core::RegisterBus & dmdBus )
{

  UINT32 regAddr  = 0x0;
  UINT32 regData  = 0x0;
  UINT32 regPage  = 0x0;

  for( UINT32 mc_num =0; mc_num < 2; mc_num++ ) {

      switch( mc_num ){
      case 0:
          regPage = dpin96::Page_MemCtrl_0;
          break;
      case 1:
          regPage = dpin96::Page_MemCtrl_1;
      default:
          break;
      }
  
      const UINT32 VMC_CLC_CACHE_SIZE = 3;
  
      // VMC_VLC_CSR
      regAddr = A_VMC_CLC_CSR;
      regData = dpin96::VMC_AUTO_FETCH_N_FLUSH;
      UT_ServicesUtil::writePageReg( regPage, regAddr, regData, dmdBus);
  
      // VMC_VLD_PTR
      regAddr = A_VMC_CLC_PTR;
      regData = startAddr;
      UT_ServicesUtil::writePageReg( regPage, regAddr, regData, dmdBus);
  
      // dummy read
      // wait for VMC_CLC_PTR
      UINT32 dummyData;
      UT_ServicesUtil::readPageReg( regPage, A_VMC_CLC_CSR, dummyData, dmdBus);


      UINT32 *pData   = pUserData;
      for( UINT32 vecIndex=0; vecIndex < vecCnt; vecIndex++ ) {
          regAddr = A_VMC_CLC_DIRECT_ACCESS_0;
          for( UINT32 vecOffset =0; vecOffset < VMC_CLC_CACHE_SIZE; vecOffset++ ) {
              UT_ServicesUtil::writePageReg( regPage, regAddr, *pData, dmdBus);     
              regAddr = regAddr + 8;
              pData++;
          }
    
          if( vecIndex != (vecCnt -1 ) ) {
              // inc vector
              UT_ServicesUtil::writePageReg( regPage, A_VMC_CLC_CSR, dpin96::VMC_INC_PTR_VAL, dmdBus );
          }
      }    
  
  
      // flush the last portion to DRAM
      regAddr = A_VMC_CLC_CSR;
      regData = dpin96::VMC_FLUSH_NOW_VAL;
      UT_ServicesUtil::writePageReg( regPage, regAddr, regData, dmdBus );

      // dummy read 
      // wait for VMC_CRLC_CSR flush to dram
      UT_ServicesUtil::readPageReg( regPage, A_VMC_CLC_CSR, dummyData, dmdBus);
  }
}

void dump_data_to_file( fstream &fOut, UINT32 userVecCnt, UINT32 *pData, UINT32 dwordPerVec )
{
  unsigned long *pTemp = pData;
  for( unsigned long i =0; i < userVecCnt; i++ ){
    
    for( unsigned long j=0; j < dwordPerVec; j++ ) {
      if(  j % 3 == 0  ) {
	fOut << "index " << setw( 4 ) << i << "\tData:";
      }
      
      fOut  << showbase << hex << setw(12) << *pTemp << "\t";
      if( j % 3 == 2 ) {
	fOut << endl;
      }
      pTemp++;
    }
  }
}
