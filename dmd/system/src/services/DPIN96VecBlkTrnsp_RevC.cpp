//
// Change log:
// 26-Feb-08  CSC00158236  dghahram   "duplicate CR CSC00101030" (non-DMA pattern load problem)
//

#include "DPIN96VecBlkTrnsp_RevC.h"
#include "climits"
#include "CSCDPIN96DRAMField.h"
#include <string>                            //    STL string class
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class
#include "dmd_addr.h"
#include "CSCBitScramble.h"
#include <string>
#include <cstring>
#include <iostream>                          //    stream classes
#include "CSCCP_VecFactory.h"
#include "CSCCP_VecLoop.h"
#include "CSCCP_VecRepeat.h"
#include "CSCWaveSchemeException.h"
#include "CSCWaveSchemeScan.h"
#include "CInstrumentManager.h"
#include "UtilImpl.h"
#include "CSCDPIN96Features.h"

#include "DPIN96_BI.h"
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo
#include "config/infrastructures/DmdInfrastruc/databus/DmdRegisterBus.h"
#include "cosmlib/exception/Abort.h"
#include "cosmlib/string_util/EnvAccess.h"

//#define DMD_DCM_TIMER_MEASUREMENT
#ifdef DMD_DCM_TIMER_MEASUREMENT
#include "timer.h"
#include <sys/types.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>
#include <limits.h>
#include <string.h>
#include <stdlib.h>
#include <sys/time.h>
#include <stdio.h>
#endif

#include "XDB/DMD/derived/registers/DPIN96.h"
                               
using namespace csc;
using namespace CSC::DMD;
using namespace LTXC;

#define DCM_DEBUG 0

namespace {

    CSCCP_VecRec* createVecRec(){
        return new CSCCP_VecRec( dpin96::IC_VPM_IO_CHAN_NUM);
    }

    CSCCP_VecRec* createVecLoop() {
        return new CSCCP_VecLoop( dpin96::IC_VPM_IO_CHAN_NUM );
    }

    CSCCP_VecRec* createVecRepeat() {
        return new CSCCP_VecRepeat( dpin96::IC_VPM_IO_CHAN_NUM );
    }

    CSCCP_VecRec* createVecScan() {
        return new CSCCP_VecScan( dpin96::IC_VPM_IO_CHAN_NUM );
    }

};

const UINT32 DES_NUM_PER_VMC       = 4;
const UINT32 DES_NUM_PER_BOARD     = 8;

const UINT32 DES_CSR_ENDIAN_EN     = 0x80;
const UINT32 DES_CSR_ENDIAN_MASK   = 0x40;
const UINT32 DES_CSR_WORDSIZE_MASK = 0x1f;
const UINT32 DES_CSR_WORDSIZE_EN   = 0x20; 
const UINT32 DES_CSR_FLUSH         = 0x2000;
const UINT32 DES_CSR_INIT          = 0x4000;
const UINT32 DES_CSR_RESET         = 0x8000;

// for VMC_CGEN_DES0 addr 0x805250
const UINT32 DES_DATA_CHAN_WR_EN  =  0x80;
const UINT32 DES_DATA_CHAN_EN     =  0x40;
const UINT32 DES_DATA_CHAN_MASK   =  0x3f;
const UINT32 DES_CTRL_CHAN_WR_EN  =  0x8000;
const UINT32 DES_CTRL_CHAN_EN     =  0x4000;
const UINT32 DES_CTRL_CHAN_MASK   =  0x3f00;
const UINT32 DES_CNTX_MOD_EN      =  0x80000;
const UINT32 DES_CNTX_MOD_MASK    =  0x70000;

const UINT32 DES_SEQNUM_EN       =  0x8000;
const UINT32 DES_SEQNUM_MASK     =  0xff;   

// for VMC_CGEN_CSR addr 0x805200
const UINT32 CGEN_CSR_EH_FILTER  =  0x40;
const UINT32 CGEN_CSR_USE_DES    =  0x20;
const UINT32 CGEN_CSR_WR_EN0     =  0x80;
const UINT32 CGEN_CSR_MASK0      =  0xff;
const UINT32 CGEN_CSR_INIT       =  0x8000;
const UINT32 CGEN_CSR_RESET      =  0x4000;

void dumpVMC_CGEN(void);
 
CSCDPIN96VecBlkTrnsp_RevC::CSCDPIN96VecBlkTrnsp_RevC(Core::InstrumentInfo const *instInfo, csc::UINT32 slot) :
    m_uiSlot( slot),
    DataPack_3bit(7),
    m_bPipeStatus(false),
    m_bVMC(false),
    m_fpga0( "MC0", 0, 0, 0 ),
    m_fpga1( "MC1", 0, 0, 0 ),
    m_pInstInfo(instInfo),
    m_dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"))
{
    m_uRamIndex    = 0;
    CSCTHConfigMap    *pTHConfig   = CSCTHConfigMap::getInstance();
    m_testerMode                   = pTHConfig->get_THConfigMode();


    CSCFPGAVersion vmcFPGA ( "MC0", 4, 0, 0 );
    CSCFPGAVersion vmcFPGA_32M ("MC0",5, 0, 0);
    CSCFPGAVersion vmcFPGA_64M ("MC0",6, 0, 0);
    

    if( m_testerMode == csc::keOnline ) {
      
      UINT32 uiMajor = 0;
      UINT32 uiMinor = 0;
      UINT32 uiBuild = 0;
      for (UINT32 mc_num =0; mc_num < 2; mc_num++ ) {
    if( getFirmwareRev( mc_num, uiMajor, uiMinor, uiBuild )== false){
      return;
    }

    if( mc_num == 0 ) {
      m_fpga0.setMajorVer( uiMajor );
      m_fpga0.setMinorVer( uiMinor );
      m_fpga0.setBuildVer( uiBuild );
    } else if( mc_num == 1) {
      m_fpga1.setMajorVer( uiMajor );
      m_fpga1.setMinorVer( uiMinor );
      m_fpga1.setBuildVer( uiBuild );
    }
      } 

      if( m_fpga0 > vmcFPGA ) {
        m_bVMC = true;
        if (m_fpga0 > vmcFPGA_32M) {
            m_VMsize=VMEM_DEPTH_64MILLION;
        }
        else if (m_fpga0 == vmcFPGA_32M) {
            m_VMsize=VMEM_DEPTH_32MILLION;
        }
        else {
            m_VMsize=VMEM_DEPTH_16MILLION;
        } 
      }
    }
    
    if (getenv("DMD_DPIN96_VMC") != NULL){
      m_bVMC = true;
    }

    const unsigned int vecRec = CSCDPIN96PVB::Inc;
    CSCCP_VecFactory::getInstance()->registerVec(vecRec, createVecRec );

    const unsigned int vecExit = CSCDPIN96PVB::Exit;
    CSCCP_VecFactory::getInstance()->registerVec(vecExit, createVecRec );


    const unsigned int vecRep = CSCDPIN96PVB::Return;
    CSCCP_VecFactory::getInstance()->registerVec(vecRep,  createVecRepeat );

    const unsigned int vecLoop1= CSCDPIN96PVB::LoopStart1;
    CSCCP_VecFactory::getInstance()->registerVec(vecLoop1 , createVecLoop );


    const unsigned int vecLoopEnd1= CSCDPIN96PVB::LoopEnd1;
    // treat as a regular vector
    CSCCP_VecFactory::getInstance()->registerVec(vecLoopEnd1 ,createVecRec );
    
    const unsigned int vecLoop2 = CSCDPIN96PVB::LoopStart2;
    CSCCP_VecFactory::getInstance()->registerVec(vecLoop2 , createVecLoop );


    const unsigned int vecLoopEnd2= CSCDPIN96PVB::LoopEnd2;
    // treat as a regular vector
    CSCCP_VecFactory::getInstance()->registerVec(vecLoopEnd2 ,createVecRec );


    const unsigned int vecScanRpt= CSCDPIN96PVB::ScanRpt;
   
    CSCCP_VecFactory::getInstance()->registerVec(vecScanRpt ,createVecScan );

    for (unsigned int i = 0; i < m_controlCacheSize; i++) {
	m_controlCache[0].entry[i].first = static_cast<UINT32>(-1);	// vmc0
	m_controlCache[0].entry[i].second = new UINT32[CSCDPIN96DRAMField::getLinkedRecSize()];
	m_controlCache[0].nextStore = -1;
	m_controlCache[0].lastAccess = -1;
	m_controlCache[1].entry[i].first = static_cast<UINT32>(-1);	// vmc1
	m_controlCache[1].entry[i].second = new UINT32[CSCDPIN96DRAMField::getLinkedRecSize()];
	m_controlCache[1].nextStore = -1;
	m_controlCache[1].lastAccess = -1;
    }
}


CSCDPIN96VecBlkTrnsp_RevC::~CSCDPIN96VecBlkTrnsp_RevC()
{
    const unsigned int vecRec = CSCDPIN96PVB::Inc;
    CSCCP_VecFactory::getInstance()->unregisterVec( vecRec );

    const unsigned int vecExit = CSCDPIN96PVB::Exit;
    CSCCP_VecFactory::getInstance()->unregisterVec( vecExit );


    const unsigned int vecRep = CSCDPIN96PVB::Return;
    CSCCP_VecFactory::getInstance()->unregisterVec( vecRep );

    const unsigned int vecLoop1= CSCDPIN96PVB::LoopStart1;
    CSCCP_VecFactory::getInstance()->unregisterVec( vecLoop1 );


    const unsigned int vecLoopEnd1= CSCDPIN96PVB::LoopEnd1;
    // treat as a regular vector
    CSCCP_VecFactory::getInstance()->unregisterVec( vecLoopEnd1 );
    
    const unsigned int vecLoop2 = CSCDPIN96PVB::LoopStart2;
    CSCCP_VecFactory::getInstance()->unregisterVec( vecLoop2 );


    const unsigned int vecLoopEnd2= CSCDPIN96PVB::LoopEnd2;
    // treat as a regular vector
    CSCCP_VecFactory::getInstance()->unregisterVec( vecLoopEnd2 );


    const unsigned int vecScanRpt= CSCDPIN96PVB::ScanRpt;
    CSCCP_VecFactory::getInstance()->unregisterVec(vecScanRpt);
    for (unsigned int i = 0; i < m_controlCacheSize; i++) {
	delete[] m_controlCache[0].entry[i].second;	// vmc0
	delete[] m_controlCache[1].entry[i].second;	// vmc1
    }

}

void CSCDPIN96VecBlkTrnsp_RevC::loadVector(csc::UINT32 startAddr, 
                       std::vector<csc::UINT64> &dataVec,
                       int vecType )
{
  
  CSCErrorHardwareFailureException e("hardware doesn't support ");
  e.setFormattedMessage(e.getFormat(), "hardware doesn't support");
  THROW_FORMAT(e);      

}


void CSCDPIN96VecBlkTrnsp_RevC::loadVector(csc::UINT32 startAddr, char *& arrVecData, csc::UINT32 uiWidth, 
                            csc::UINT32 uiDepth,int vecType )
{
     
    switch( vecType ){
    case KeLD_DPIN96_VectorType_MC0_3bits:
      if( m_bVMC ) {
    loadVector_vmc( startAddr, arrVecData, uiWidth, uiDepth, 0 );
      } else {
        loadVector_3Bit( startAddr, arrVecData, uiWidth, uiDepth, 0);
      }
      break;
    case KeLD_DPIN96_VectorType_MC1_3bits:
      if( m_bVMC ) {
    loadVector_vmc( startAddr, arrVecData, uiWidth, uiDepth, 1);
      } else {
    loadVector_3Bit( startAddr, arrVecData, uiWidth, uiDepth, 1);
      }
      break;
    case KeLD_DPIN96_VectorType_MC0_4bits:
      break;
    case KeLD_DPIN96_VectorType_MC1_4bits:  
      break;
    default:
      break;
    }    
}

void CSCDPIN96VecBlkTrnsp_RevC::readVector(csc::UINT32 startAddr, csc::UINT32 depth, std::vector<csc::UINT64> &dataVec, int vecType)
{
  CSCErrorHardwareFailureException e("hardware doesn't support ");
  e.setFormattedMessage(e.getFormat(), "hardware doesn't support ");
  THROW_FORMAT(e);
}


void CSCDPIN96VecBlkTrnsp_RevC::readVector(UINT32 startAddr, char *& pArrVecData, UINT32 uiWidth,
                    UINT32 uiDepth, int vecType) 
{
  
  switch( vecType ){
  case KeLD_DPIN96_VectorType_MC0_3bits:
    if( m_bVMC ) {
      readVector_vmc( startAddr, pArrVecData, uiWidth, uiDepth, 0);
    } else {
      readVector_3Bit( startAddr, pArrVecData, uiWidth, uiDepth, 0);
    }
    break;
  case KeLD_DPIN96_VectorType_MC1_3bits:
    if( m_bVMC ) {
      readVector_vmc( startAddr, pArrVecData, uiWidth, uiDepth, 1);
    } else {
      readVector_3Bit( startAddr, pArrVecData, uiWidth, uiDepth, 1);
    }
    break;
  case KeLD_DPIN96_VectorType_MC0_4bits:
    break;
  case KeLD_DPIN96_VectorType_MC1_4bits:
    break;
  default:
    break;
  }
  
}


void CSCDPIN96VecBlkTrnsp_RevC::loadVector_3Bit(UINT32 startAddr, char *& arrVecData, UINT32 uiWidth,
                            UINT32 uiDepth,UINT32 mc_num)
{
    
    bool fstatus    = false;
    UINT32 regAddr  = 0x0;
    UINT32 regData  = 0x0;
    UINT32 regPage  = 0x0;

    UINT32 *pData;

    pipeShutdown();
    setMC_MACRO_Mode(KeMC_DPIN96_Macro_Mode_ABC);
    pipeShutdown();

    switch( mc_num ){
    case 0:
        regPage = dpin96::Page_MemCtrl_0;
        break;
    case 1:
        regPage = dpin96::Page_MemCtrl_1;
    default:
        break;
    }

    // MC_DM_ADD_START_MAIN
    regAddr = A_MC_DM_ADD_START_MAIN;
    regData = startAddr;
    fstatus = fstatus || (!writeReg( regPage, regAddr, regData ));

    // MC_DM_ADD_START_LD
    regAddr = A_MC_DM_ADD_START_LD;
    regData = 1;
    fstatus = fstatus || (!writeReg( regPage, regAddr, regData ));

    // MC_DM_WR_DAT
    regAddr = A_MC_DM_WR_DAT;
    regData = startAddr;

    pData =  (UINT32 *) arrVecData;
    UINT32 offset = uiDepth * DataPack_3bit;
    for( unsigned int i=0; i < offset; i++ ){
        fstatus = fstatus || (!writeReg( regPage, regAddr, *pData ));
        pData++;
    }

    if ( fstatus == true) {
   
        CSCErrorHardwareFailureException e("loadVector_3Bit failure");
        e.setFormattedMessage(e.getFormat(), "read/write");
        THROW_FORMAT(e);
     }
}

void CSCDPIN96VecBlkTrnsp_RevC::loadVector_vmc( csc::UINT32 startAddr, 
                        char *& arrVecData,
                        csc::UINT32 uiWidth, 
                        csc::UINT32 uiDepth,
                        csc::UINT32 mc_num) 
{

    bool fstatus    = false;
    UINT32 regAddr  = 0x0;
    UINT32 regData  = 0x0;
    UINT32 regPage  = 0x0;

    UINT32 *pData;

    switch( mc_num ){
    case 0:
        regPage = dpin96::Page_MemCtrl_0;
        break;
    case 1:
        regPage = dpin96::Page_MemCtrl_1;
    default:
        break;
    }
    

    // VMC_VLC_CSR
    regAddr = A_VMC_VLC_CSR;
    regData = dpin96::VMC_AUTO_FETCH_N_FLUSH;
    fstatus = fstatus || (!writeReg( regPage, regAddr, regData));

    // VMC_VLD_PTR
    regAddr = A_VMC_VLD_PTR;
    regData = startAddr;
    fstatus = fstatus || (!writeReg( regPage, regAddr, regData));

    bool flag = false;
    int nCount =0;
    do {
      CSCUtilImpl::DMD_wait( 0.000001 );
      readReg( regPage, A_VMC_VLC_CSR, regData);
      regData = regData & 0x0f0000;
      // VMC_VLC_CSR valid bit checking
      if( regData ) {
    flag = true;
      }   
      if( nCount > 16 ) {
    CSCErrorHardwareFailureException e("loadVector_vmc failure");
    e.setFormattedMessage(e.getFormat(), "VMC_VLC_CSR valid bit time out");
    THROW_FORMAT(e);
      }
      nCount++;      
    } while( flag== false );

    pData   = (UINT32 *)arrVecData;
    for( UINT32 vecIndex=0; vecIndex < uiDepth; vecIndex++ ) {
      regAddr = A_VMC_VLC_DIRECT_ACCESS_0;
      for( UINT32 vecOffset =0; vecOffset < dpin96::VMC_VLC_CACHE_SIZE; vecOffset++ ) {
    fstatus = fstatus || (!writeReg( regPage, regAddr, *pData));     
    regAddr = regAddr + 8;
    pData++;
      }

      // inc vector
      if( vecIndex != (uiDepth-1 ) ){
    fstatus = fstatus || (!writeReg( regPage, A_VMC_VLC_CSR, dpin96::VMC_INC_PTR_VAL ));
      }
    }    


    // write the last portion to DRAM
    regAddr = A_VMC_VLC_CSR;
    regData = dpin96::VMC_FLUSH_NOW_VAL;
    fstatus = fstatus || (!writeReg( regPage, regAddr, regData));


    // dummy read is need it
    // wait for FLUSH operation
    nCount = 0;
    flag = false;
    UINT32 srcData=0;
    do {
      CSCUtilImpl::DMD_wait( 0.000001 );
      readReg( regPage, A_VMC_VLC_CSR, regData);
      srcData=regData;
      regData = regData & 0xf00000;
      // dirty bit validation
      if( regData== 0 ) {
    flag = true;
      }   
      if( nCount > 16 ) {
    CSCErrorHardwareFailureException e("loadVector_vmc failure");
    e.setFormattedMessage(e.getFormat(), "VMC_VLC_CSR dirty bit time out");
    THROW_FORMAT(e);
      }
      nCount++;      
    } while( flag== false );

    if ( fstatus == true) {
      
      CSCErrorHardwareFailureException e("loadVector_vmc failure");
      e.setFormattedMessage(e.getFormat(), "loadVector_vmc failure");
      THROW_FORMAT(e);
    }
    CheckVMCLockup(regPage,srcData);
    
}


void CSCDPIN96VecBlkTrnsp_RevC::readVector_vmc( UINT32  startAddr, 
                        char *&arrVecData, 
                        csc::UINT32 &uiWidth, 
                        csc::UINT32 uiDepth, 
                        csc::UINT32 mc_num)
{

  bool fstatus    = false;
  UINT32 regAddr  = 0x0;
  UINT32 regData  = 0x0;
  UINT32 regPage  = 0x0;
  
  UINT32 *pData;
  
  switch( mc_num ){
  case 0:
    regPage = dpin96::Page_MemCtrl_0;
    break;
  case 1:
    regPage = dpin96::Page_MemCtrl_1;
  default:
    break;
  }
  
  // VMC_VLC_CSR
  regAddr = A_VMC_VLC_CSR;
  regData = dpin96::VMC_AUTO_FETCH_N_FLUSH;
  fstatus = fstatus || (!writeReg( regPage, regAddr, regData));
  
  // VMC_VLD_PTR
  regAddr = A_VMC_VLD_PTR;
  regData = startAddr;
  fstatus = fstatus || (!writeReg( regPage, regAddr, regData));

  // dummy read
  // wait for VMC_VLD_PTR
  UINT32 dummyData;
  readReg(regPage, A_VMC_VLC_CSR, dummyData ); 

  // by Kaz suggestion to do the checking here
  CheckVMCLockup(regPage,dummyData);

  pData   = (UINT32 *)arrVecData;
  for( UINT32 vecIndex=0; vecIndex < uiDepth; vecIndex++ ) {
    regAddr = A_VMC_VLC_DIRECT_ACCESS_0;
    for( UINT32 vecOffset =0; vecOffset < dpin96::VMC_VLC_CACHE_SIZE; vecOffset++ ) {
      fstatus = fstatus || (!readReg( regPage, regAddr, *pData));  
      regAddr = regAddr + 8;
      pData++;
    }   

    if( vecIndex != (uiDepth -1 ) ){
      fstatus = fstatus || (!writeReg( regPage, A_VMC_VLC_CSR, dpin96::VMC_INC_PTR_VAL ));
    }
  }  
  
  if ( fstatus == true) {
    
    CSCErrorHardwareFailureException e("readDRAM_vmc failure");
    e.setFormattedMessage(e.getFormat(), "read/write");
    THROW_FORMAT(e);
  } 
}


void CSCDPIN96VecBlkTrnsp_RevC::loadDRAMtoMC(UINT32 startAddr)
{
    //std::cout << "Priming block # " << primeBlockNo << std::endl;
    bool fstatus;
    int iRetry;
    UINT32 regAddr, regData;

    if( !m_bVMC ) { 
      //  poll DRAM BYSY BIT before transfer
      regAddr = A_MC_DM_STAT;
      regData = 0;
      iRetry = 0;
      do
    {
      fstatus = readReg( dpin96::Page_MemCtrl_0, regAddr, regData );
      //  if operation is not finished yet, we need to wait
      regData = regData & M_MC_DM_STAT;
      if (regData == 1)   
        {
          if (iRetry < 100)
        {
          //  the whole operation should take 4K * 10ns = 40mksec
          CSCUtilImpl::DMD_wait(0.000020);
          ++iRetry;
        }
          else
        {
          fstatus = false;
        }
        }
    } while (fstatus && regData == 1);
      if (!fstatus){
        CSCErrorHardwareFailureException e("loadDRAMtoMC failed before priming");
        e.setFormattedMessage(e.getFormat(), "polling BUSY bit before priming");
        THROW_FORMAT(e);
      }
      //  poll DRAM BYSY BIT before transfer
      regAddr = A_MC_DM_STAT;
      regData = 0;
      iRetry = 0;
      do
    {
      fstatus = readReg( dpin96::Page_MemCtrl_1, regAddr, regData );
      //  if operation is not finished yet, we need to wait
      regData = regData & M_MC_DM_STAT;
      if (regData == 1)   
        {
          if (iRetry < 100)
        {
          //  the whole operation should take 4K * 10ns = 40mksec
          CSCUtilImpl::DMD_wait(0.000020);
          ++iRetry;
        }
          else
        {
          fstatus = false;
        }
        }
    } while (fstatus && regData == 1);
      if (!fstatus)
    {
      CSCErrorHardwareFailureException e("loadDRAMtoMC failed before priming");
      e.setFormattedMessage(e.getFormat(), "polling BUSY bit before priming");
      THROW_FORMAT(e);
    }
 

      
      regAddr = A_MC_DM_ADD_START_MAIN;
      regData = startAddr;
      if (!writeReg( dpin96::Page_MemCtrl_All, regAddr, regData ))
    {
      CSCErrorHardwareFailureException e("MC_DM_ADD_START_MAIN");
      e.setFormattedMessage(e.getFormat(), "read/write");
      THROW_FORMAT(e);
    }
      
      
      regAddr = A_MC_DM_ADD_START_LD;
      regData = 1;
      if (!writeReg( dpin96::Page_MemCtrl_All, regAddr, regData ))
    {
      CSCErrorHardwareFailureException e("MC_DM_ADD_START_MAIN");
      e.setFormattedMessage(e.getFormat(), "read/write");
      THROW_FORMAT(e);
    }

  
      
      //  start transfer
      regAddr = A_MC_CACHE_PIPE_CONTROL;
      regData = 0x1;
      if (!writeReg( dpin96::Page_MemCtrl_All, regAddr, regData ))
    {
      CSCErrorHardwareFailureException e("MC_CACHE_PIPE_CONTROL");
      e.setFormattedMessage(e.getFormat(), "read/write");
      THROW_FORMAT(e);
    }
      CSCUtilImpl::DMD_wait(0.000005);
      m_bPipeStatus = true;
      
    
      //  poll DRAM BYSY BIT after transfer
      regAddr = A_MC_DM_STAT;
      regData = 0;
      iRetry = 0;
      //int iCount = 0;
      do
    {
      fstatus = readReg( dpin96::Page_MemCtrl_0, regAddr, regData );
      //  if operation is not finished yet, we need to wait
      regData = regData & M_MC_DM_STAT;
      if (regData == 1)   
        {
          if (iRetry < 100)
        {
          //  the whole operation should take 4K * 10ns = 40mksec
          CSCUtilImpl::DMD_wait(0.000020);
          ++iRetry;
        }
          else
        {
          fstatus = false;
        }
        }
    } while (fstatus && (regData == 1));
      if (!fstatus)
    {
      CSCErrorHardwareFailureException e("loadDRAMtoMC failed after priming");
      e.setFormattedMessage(e.getFormat(), "polling BUSY bit after priming");
      THROW_FORMAT(e);
    }
      //  poll DRAM BYSY BIT after transfer
      regAddr = A_MC_DM_STAT;
      regData = 0;
      iRetry = 0;
      //iCount = 0;
      do
    {
#ifdef DSIM_SIMULATION
	  Cosmos::MicroSecDelay::wait(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister().getTag(0).get());
#endif
      fstatus = readReg( dpin96::Page_MemCtrl_1, regAddr, regData );
      //  if operation is not finished yet, we need to wait
      regData = regData & M_MC_DM_STAT;
      if (regData == 1)   
        {
          if (iRetry < 100)
        {
          //  the whole operation should take 4K * 10ns = 40mksec
          CSCUtilImpl::DMD_wait(0.000020);
          ++iRetry;
        }
          else
        {
          fstatus = false;
        }
        }
    } while (fstatus && (regData == 1));
      if (!fstatus)
    {
      CSCErrorHardwareFailureException e("loadDRAMtoMC failed after priming");
      e.setFormattedMessage(e.getFormat(), "polling BUSY bit after priming");
      THROW_FORMAT(e);
    }
      // if ( !m_bVMC )
    }  else {
      
      /*
    this code changes reflect JTC
      UINT32 regPage = dpin96::Page_MemCtrl_All;

      regAddr = A_VMC_VGEN_CSR;
      regData = 0x80;    // disable mode
      writeReg( regPage, regAddr, regData );

      regAddr = A_VMC_VGEN_CSR;
      regData = dpin96::VMC_CSR_RESET; // seq reset
      writeReg( regPage, regAddr, regData );
      
      regAddr = A_VMC_PVC_RUN_PTR;    
      regData = startAddr & M_VMC_PVC_RUN_PTR;
      if (!writeReg( regPage, regAddr, regData )){
    CSCErrorHardwareFailureException e("VMC_PVC_RUN_PTR");
    e.setFormattedMessage(e.getFormat(), "read/write");
    THROW_FORMAT(e);
      }    
      
      regAddr = A_VMC_VGEN_CSR;
      regData = 0x400;
      writeReg( regPage, regAddr, regData );
      
      CSCUtilImpl::DMD_wait(0.000002);
      
      regData = 0x81; // run mode 1
      writeReg( regPage, A_VMC_VGEN_CSR, regData );
      CSCUtilImpl::DMD_wait(0.000002);    
      */
                      
    }

}


bool CSCDPIN96VecBlkTrnsp_RevC::writeReg( UINT32 pageSel, UINT32 addr, csc::UINT32 data )
{
    // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, pageSel);
    reg.write(addr, data);
    return true;
}


bool CSCDPIN96VecBlkTrnsp_RevC::readReg( UINT32 pageSel, UINT32 addr, UINT32 &data)
{
    // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, pageSel);
    data = reg.read(addr);
    return true;
}


bool CSCDPIN96VecBlkTrnsp_RevC::busyDRAM( UINT32 mc_num )
{
  
  if( m_bVMC ) {
    return true;

  } else {
    
    UINT32 regAddr = 0x0;
    UINT32 regData = 0x0;
    UINT32 regPage = 0x0;

    UINT32 busyBit = 0x0;
    //UINT32 data    = 0x0;

    const UINT32 whichBusyBit = 0x01;
    const UINT32 MAX_TIME_OUT = 100;

#ifdef DSIM_SIMULATION
  
    // for Simulation only
    if( m_testerMode == csc::keSimulation ){
		Cosmos::MicroSecDelay::wait(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister().getTag(0).get());
    }
#endif

    switch( mc_num ){
     case 0:
         regPage = dpin96::Page_MemCtrl_0;
         break;
     case 1:
         regPage = dpin96::Page_MemCtrl_1;
     default:
         break;
    }

    regAddr = A_MC_DM_STAT;
    regData = 0;
    if(readReg( regPage, regAddr, regData ) == false ){
        return false;
    }
    regData = regData & M_MC_DM_STAT;    
    busyBit = regData & whichBusyBit;
    UINT32 timeOut = 0;
    do {
        if(!busyBit ) {
            break;
        }
        CSCUtilImpl::DMD_wait(0.00001);        

        //data = 0;
        if( readReg(regPage, regAddr, regData) == false ){
            return false;
        }
        regData = regData & 0x1;
        busyBit = regData & whichBusyBit;
        timeOut++;
        
    } while( timeOut < MAX_TIME_OUT);

    if (timeOut == MAX_TIME_OUT) {
        // Time out
        return false; 
    }
  }
  return true;
}


void CSCDPIN96VecBlkTrnsp_RevC::loadURam(UINT32 omni, UINT32 startAddr, char *& arrUramData, UINT32 uiWidth,
                            UINT32 uiDepth, UINT32 uiRamNum)
{
    UINT32 pageSel;
    UINT32 addr    = 0x0;
    UINT32 *pData   = (UINT32 *) arrUramData;
    if (omni == 0)
    {
        pageSel = dpin96::Page_Omni_0;
    }
    else
    {
        pageSel = dpin96::Page_Omni_1;
    }
    switch( uiRamNum ){
    case 0:
        addr  = A_PG_URAM0;
        break;
    case 1:
        addr = A_PG_URAM1;
        break;
    case 2:
        addr = A_PG_URAM2;
        break;
    case 3:
        addr = A_PG_URAM3;
        break;
    case 4:
        addr = A_PG_URAM4;
        break;
    case 5:
        addr = A_PG_URAM5;
        break;
    case 6:
        addr = A_PG_URAM6;
        break;
    case 7:
        addr = A_PG_URAM7;
        break;
    case 8:
        addr = A_PG_URAM8;
        break;
    case 9:
        addr = A_PG_URAM9;
        break;
    case 10:
        addr = A_PG_URAM10;
        break;
    case 11:
        addr = A_PG_URAM11;
        break;
    case 12:
        addr = A_PG_URAM12;
        break;
    case 13:
        addr = A_PG_URAM13;
        break;

    }
    if( burstWrite( pageSel, addr,  uiDepth, pData) == false ){
        // throw exception
        CSCErrorHardwareFailureException e("loadURam failure");
        e.setFormattedMessage(e.getFormat(), "load URAM");
        THROW_FORMAT(e);
    }
}

void CSCDPIN96VecBlkTrnsp_RevC::loadURam(UINT32 startAddr, char *& arrUramData, UINT32 uiWidth,
                            UINT32 uiDepth, UINT32 uiRamNum)
{
//bool   fstatus = false;

    UINT32 pageSel = 0x0;
    UINT32 addr    = 0x0;
      //UINT32 data    = 0x0;

    UINT32 *pData   = (UINT32 *) arrUramData;
    // broadcast to two omni chips
    pageSel         = dpin96::Page_Omni_All;

    switch( uiRamNum ){
    case 0:
        addr  = A_PG_URAM0;
        break;
    case 1:
        addr = A_PG_URAM1;
        break;
    case 2:
        addr = A_PG_URAM2;
        break;
    case 3:
        addr = A_PG_URAM3;
        break;
    case 4:
        addr = A_PG_URAM4;
        break;
    case 5:
        addr = A_PG_URAM5;
        break;
    case 6:
        addr = A_PG_URAM6;
        break;
    case 7:
        addr = A_PG_URAM7;
        break;
    case 8:
        addr = A_PG_URAM8;
        break;
    case 9:
        addr = A_PG_URAM9;
        break;
    case 10:
        addr = A_PG_URAM10;
        break;
    case 11:
        addr = A_PG_URAM11;
        break;
    case 12:
        addr = A_PG_URAM12;
        break;
    case 13:
        addr = A_PG_URAM13;
        break;

    }

    // assumption 2 omni has same URam setup
    /*
    for( int i=0; i < uiDepth ; i++ ){
        fstatus = fstatus || (!writeReg(  pageSel, addr,*pData  ));
        pData++;
        addr = addr + addrInc;
    }    
    */

    /*
    for( int i=0; i < uiDepth ; i++ )
    {
        printf("PAGE=%d, ADDR=%d, DATA=0x%x\n", pageSel, addr, *(pData + i));
    }
    */

    if( burstWrite( pageSel, addr,  uiDepth, pData) == false ){
        // throw exception
        CSCErrorHardwareFailureException e("loadURam failure");
        e.setFormattedMessage(e.getFormat(), "load URAM");
        THROW_FORMAT(e);
    }
    m_uRamIndex =  m_uRamIndex + uiDepth;

}



void CSCDPIN96VecBlkTrnsp_RevC::readVector_3Bit(UINT32 startAddr, char *& pArrVecData, UINT32 &uiWidth,
                            UINT32 uiDepth, UINT32 mc_num)
{
    bool   fstatus = false;

    UINT32 regPage  = 0x0;
    UINT32 regAddr  = 0x0;
    UINT32 regData  = 0x0;
    UINT32 *pData   = 0;
    
    switch( mc_num ){
    case 0:
        regPage = dpin96::Page_MemCtrl_0;
        break;
    case 1:
        regPage = dpin96::Page_MemCtrl_1;
    default:
        break;
    }

    pipeShutdown();
    setMC_MACRO_Mode(KeMC_DPIN96_Macro_Mode_ABC);
 
    // MC_DM_ADD_START_MAIN
    regAddr = A_MC_DM_ADD_START_MAIN;
    regData = startAddr;
    fstatus = fstatus || (!writeReg( regPage, regAddr, regData ));

    // MC_DM_ADD_START_LD
    regAddr = A_MC_DM_ADD_START_LD;
    regData = 1;
    fstatus = fstatus || (!writeReg( regPage, regAddr, regData ));

    // MC_DM_RD_DAT
    regAddr = A_MC_DM_RD_DAT;
    regData = startAddr;

    pData = (UINT32 *) pArrVecData;
        
    UINT32 offset = uiDepth * DataPack_3bit;
    for( unsigned int i=0; i < offset; i++ ){
    
        // read data from DRAM
        fstatus = fstatus || (!readReg( regPage, regAddr, *pData ));
        if( i < (offset-1) ){        
            pData++;
        }
    }    
    
    if( fstatus == true ){
        //throw exception
        CSCErrorHardwareFailureException e("readVector_3Bit failure");
        e.setFormattedMessage(e.getFormat(), "read vector");
        THROW_FORMAT(e);
    }
}



void CSCDPIN96VecBlkTrnsp_RevC::init64M()
{
    UINT32 regData  = 0x0;
    UINT32 regPage  = 0x0;
    regPage = dpin96::Page_MemCtrl_All;
    readReg(A_VMC_VLC_CSR,regPage,regData);
    regData = regData | 0x60000000;
    writeReg(regPage, A_VMC_VLC_CSR, regData );
    CSCUtilImpl::DMD_wait(0.00001 );    
}

bool CSCDPIN96VecBlkTrnsp_RevC::init()
{
    UINT32 regAddr  = 0x0;
    UINT32 regData  = 0x0;
    UINT32 regPage  = 0x0;
    bool   fstatus  = false;

    if(!m_bVMC ) {
      // MC_RST
      regAddr = A_MC_RST;
      regPage = dpin96::Page_MemCtrl_All;
      regData = 1;
      fstatus = fstatus || (!writeReg( regPage, regAddr, regData ));
      
      CSCUtilImpl::DMD_wait(0.00001 );
      
      //set up DRAM INIT
      regAddr = A_MC_DM_INIT;
      regPage = dpin96::Page_MemCtrl_All;
      regData = 1;
      fstatus = fstatus || (!writeReg( regPage, regAddr, regData ));
      
      CSCUtilImpl::DMD_wait(0.00001 );    
      // check if the current DRAM is busy
      fstatus = fstatus || (!busyDRAM( 0 ));
      
      // The default simulation only simulate one MC 
      if( m_testerMode == csc::keSimulation ){
		  Cosmos::MicroSecDelay::wait(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister().getTag(0).get());
        fstatus = fstatus || (!busyDRAM( 1 ));
      }
      
      // default macro mode
      setMC_MACRO_Mode(KeMC_DPIN96_Macro_Mode_ABC);
      
      // set failed by FC field
      setFailCaptureMode(0x2 );
      CSCUtilImpl::DMD_wait(0.00001 );  
      
      regPage= dpin96::Page_MemCtrl_All;
      regAddr = A_MC_CACHE_PIPE_CONTROL;
      regData = 0x4;
      fstatus = fstatus || (!writeReg( regPage, regAddr, regData ));
      CSCUtilImpl::DMD_wait(0.00001 );  
      
      // new to Rev C version. 
      // confirm with Dennys
      regPage= dpin96::Page_MemCtrl_All;
      regAddr = A_MC_DM_ADD_START_FC;
      regData = 0x0;
      fstatus = fstatus || (!writeReg( regPage, regAddr, regData ));
      CSCUtilImpl::DMD_wait(0.00001 );
      
    } else {

      regPage= dpin96::Page_MemCtrl_All;
      regAddr= A_VMC_RST;
      regData= 0x7 & M_VMC_RST;
      fstatus = fstatus || (!writeReg( regPage, regAddr, regData ));
      CSCUtilImpl::DMD_wait(0.00001 );

      hard_reset_cgen_csr();
      reset_capture_store_cache();
      setCaptureStorePtr(0);

      set_PVC_RUN_Base( 0x0 );
      CSCUtilImpl::DMD_wait( 0.000001);

      // This setup is for the signle VMC only
      fstatus = fstatus || (!writeReg( dpin96::Page_MemCtrl_0,
                       A_VMC_TRIG_FLG_EN,
                                       dpin96::VMC_TRIG_FLG_GFAIL));

    }
    
    if( fstatus == true ){
      return false;
    }
    
    return true;
}


bool CSCDPIN96VecBlkTrnsp_RevC::burstWrite(csc::UINT32 pageSel, csc::UINT32 addr, csc::UINT32 nElements, csc::UINT32 *pData) 
{ 
    // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, pageSel);
    Cosmos::ArrayOfInt data((int*) pData, nElements, false);
    //reg.postMemBlkWrite(addr, data);
    for(int i(0); i < data.size(); ++i)
        reg.write(addr + i*4, data[i]);
    return true;     
}


void CSCDPIN96VecBlkTrnsp_RevC::readControlDataFromMC(const UINT32 addr, UINT32* arrDRAMRec, csc::UINT32 regPage)
{
  if( m_bVMC ) {
    readControlDataFromMC_vmc( addr, arrDRAMRec, regPage );
  } else {
    readControlDataFromMC_3Bits( addr, arrDRAMRec, regPage );
  }

}

void CSCDPIN96VecBlkTrnsp_RevC::readControlDataFromMC_3Bits(const csc::UINT32 addr, 
                              csc::UINT32* arrDRAMRec, 
                              csc::UINT32 regPage)
{
    pipeShutdown();
    setMC_MACRO_Mode(KeMC_DPIN96_Macro_Mode_ABC);
    UINT32 regAddr, regData;

    // MC_DM_MCRO
    regAddr = A_MC_DM_MCRO;
    regData = 0;
    if (!writeReg(regPage, regAddr, regData))
    {
        CSCErrorHardwareFailureException e("write MC_DM_MCRO failure");
        e.setFormattedMessage(e.getFormat(), "write DRAM");
        THROW_FORMAT(e);
    }
    
    regAddr = A_MC_DM_ADD_START_MAIN;
    regData = addr;
    if (!writeReg(regPage, regAddr, regData))
    {
        CSCErrorHardwareFailureException e("write MC_DM_ADD_START_MAIN failure");
        e.setFormattedMessage(e.getFormat(), "write DRAM");
        THROW_FORMAT(e);
    }
    // MC_DM_ADD_MIN_LD
    regAddr = A_MC_DM_ADD_START_LD;
    regData = 1;
    if (!writeReg(regPage, regAddr, regData))
    {
        CSCErrorHardwareFailureException e("write MC_DM_ADD_START_LD failure");
        e.setFormattedMessage(e.getFormat(), "write DRAM");
        THROW_FORMAT(e);
    }
    // MC_DM_RD_DAT
    regAddr = A_MC_DM_RD_DAT;
    if (!readReg(regPage, regAddr, arrDRAMRec[0]) ||
        !readReg(regPage, regAddr, arrDRAMRec[1]) ||
        !readReg(regPage, regAddr, arrDRAMRec[2]) ||
        !readReg(regPage, regAddr, arrDRAMRec[3]) ||
        !readReg(regPage, regAddr, arrDRAMRec[4]) ||
        !readReg(regPage, regAddr, arrDRAMRec[5]) ||
        !readReg(regPage, regAddr, arrDRAMRec[6])   )
    {
        CSCErrorHardwareFailureException e("readTimingAttr failure");
        e.setFormattedMessage(e.getFormat(), "read DRAM");
        THROW_FORMAT(e);
    }    
}

void CSCDPIN96VecBlkTrnsp_RevC::readControlDataFromMC_vmc(const csc::UINT32 addr, 
                            csc::UINT32* arrDRAMRec, 
                            csc::UINT32 regPage)
{
  using namespace DMD_DPIN96::DMD;
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  reg.write(BI_PAGE, regPage);

  UINT32 regAddr  = 0x0;
  UINT32 regData  = 0x0;
  
  UINT32 *pData;
  
  // VMC_VLC_CSR
  regAddr = A_VMC_VLC_CSR;
  regData = dpin96::VMC_AUTO_FETCH_N_FLUSH;
  reg.write(regAddr, regData);
  
  // VMC_VLD_PTR
  regAddr = A_VMC_VLD_PTR;
  regData = addr;
  reg.write(regAddr, regData);

  // dummy read
  // wait for VMC_LVD_PTR
  UINT32 dummyData;
  dummyData = reg.read(A_VMC_VLC_CSR);

  pData   = (UINT32 *)arrDRAMRec;
  
  regAddr = A_VMC_VLC_DIRECT_ACCESS_0;
  // VMC optimization
  for( UINT32 vecOffset =0; vecOffset < 3; vecOffset++ ) {
  //for( UINT32 vecOffset =0; vecOffset < dpin96::VMC_VLC_CACHE_SIZE; vecOffset++ ) {
    *pData = reg.read(regAddr);
    regAddr = regAddr + 8;
    pData++;
  }
    
  //single vector no need to inc pointer
  //reg.write(A_VMC_VLC_CSR, dpin96::VMC_INC_PTR_VAL);  

  CheckVMCLockup(regPage,dummyData);

}

void CSCDPIN96VecBlkTrnsp_RevC::writeControlDataToMC(const csc::UINT32 addr, 
                             csc::UINT32* arrDRAMRec, 
                             csc::UINT32 regPage)
{
  if( m_bVMC ) {
    writeControlDataToMC_vmc( addr, arrDRAMRec, regPage );    
  } else {    
    writeControlDataToMC_3Bits(addr, arrDRAMRec, regPage );
  }

}

void CSCDPIN96VecBlkTrnsp_RevC::writeControlDataToMC_3Bits(const UINT32 addr, 
                               UINT32* arrDRAMRec, 
                               UINT32 regPage)
{
  pipeShutdown();
  setMC_MACRO_Mode(KeMC_DPIN96_Macro_Mode_ABC);
  
  UINT32 regAddr, regData;    
  regAddr = A_MC_DM_ADD_START_MAIN;
  regData = addr;
  if (!writeReg(regPage, regAddr, regData))
    {
      CSCErrorHardwareFailureException e("writeTimingAttr failure");
      e.setFormattedMessage(e.getFormat(), "write DRAM");
      THROW_FORMAT(e);
    }
  // MC_DM_ADD_MIN_D
  regAddr = A_MC_DM_ADD_START_LD;
  regData = 1;
  if (!writeReg(regPage, regAddr, regData))
    {
      CSCErrorHardwareFailureException e("writeTimingAttr failure");
      e.setFormattedMessage(e.getFormat(), "write DRAM");
      THROW_FORMAT(e);
    }
  // MC_DM_WR_DAT
  regAddr = A_MC_DM_WR_DAT;
  if (!writeReg(regPage, regAddr, arrDRAMRec[0]) ||
      !writeReg(regPage, regAddr, arrDRAMRec[1]) ||
      !writeReg(regPage, regAddr, arrDRAMRec[2]) ||
      !writeReg(regPage, regAddr, arrDRAMRec[3]) ||
      !writeReg(regPage, regAddr, arrDRAMRec[4]) ||
      !writeReg(regPage, regAddr, arrDRAMRec[5]) ||
      !writeReg(regPage, regAddr, arrDRAMRec[6]) )
    {
      CSCErrorHardwareFailureException e("writeTimingAttr failure");
      e.setFormattedMessage(e.getFormat(), "write DRAM");
      THROW_FORMAT(e);
    }
}

void CSCDPIN96VecBlkTrnsp_RevC::writeControlDataToMC_vmc(const csc::UINT32 addr, 
                             csc::UINT32* arrDRAMRec, 
                             csc::UINT32 regPage)
{
  using namespace DMD_DPIN96::DMD;
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  reg.write(BI_PAGE, regPage);

  UINT32 regAddr  = 0x0;
  UINT32 regData  = 0x0;  
  UINT32 *pData; 
  
  // VMC_VLC_CSR
  regAddr = A_VMC_VLC_CSR;
  regData = dpin96::VMC_AUTO_FETCH_N_FLUSH;
  reg.write(regAddr, regData);
  
  // VMC_VLD_PTR
  regAddr = A_VMC_VLD_PTR;
  regData = addr;
  reg.write(regAddr, regData);
  
  // dummy read
  // wait for VMC_VLD_PTR
  UINT32 dummyData;
  dummyData = reg.read(A_VMC_VLD_PTR);

  pData   = (UINT32 *)arrDRAMRec;

  regAddr = A_VMC_VLC_DIRECT_ACCESS_0;
  // VMC optimization
  for( UINT32 vecOffset =0; vecOffset < 3; vecOffset++ ) {
  //for( UINT32 vecOffset =0; vecOffset < dpin96::VMC_VLC_CACHE_SIZE; vecOffset++ ) {
    reg.write(regAddr, *pData);   
    regAddr = regAddr + 8;
    pData++;
  }
  
  // no need to increment vector
  //reg.write(A_VMC_VLC_CSR, dpin96::VMC_INC_PTR_VAL);    
  
  // write the last portion data to DRAM
  regAddr = A_VMC_VLC_CSR;
  regData = dpin96::VMC_FLUSH_NOW_VAL;
  reg.write(regAddr, regData);

  // dummy read wait for flush to DRAM
  dummyData = reg.read(A_VMC_VLC_CSR);

  CheckVMCLockup(regPage,dummyData);
}

void CSCDPIN96VecBlkTrnsp_RevC::writeControlData(const UINT32 addr, UINT32* pFSet, UINT32* pTSet,
    UINT32* pRepeatCount, UINT32* pICS, UINT32* pFCEnd,
    UINT32* pFCStart, UINT32* pSTILTag, UINT32* pCycleTypeErr,
    UINT32* pCycleTypeData, UINT32* pAssertScanData, 
    UINT32* pDCStart, UINT32* pDCEnd)
{
    //  read data from DRAM 0
    UINT32 arrDRAMRec[7];
    readControlData(addr, arrDRAMRec, dpin96::Page_MemCtrl_0);
    //  modify data

    // first word
    if ( pFSet || pTSet || pSTILTag) {
        if (pFSet) CSCDPIN96DRAMField::setFSet(arrDRAMRec, *pFSet);
        if (pTSet) CSCDPIN96DRAMField::setTSet(arrDRAMRec, *pTSet);
        if (pSTILTag) CSCDPIN96DRAMField::setXref(arrDRAMRec, *pSTILTag);
    }

    // second word
    if( pRepeatCount ) {
        if (pRepeatCount) CSCDPIN96DRAMField::setRepeatCount(arrDRAMRec, *pRepeatCount);
    }

    // third word
    if(  pICS ||  pFCEnd || pFCStart || pSTILTag || pCycleTypeErr ||
         pCycleTypeData ||  pAssertScanData || pDCStart || pDCEnd) {
        if (pICS) CSCDPIN96DRAMField::setICS(arrDRAMRec, *pICS);
        if (pFCEnd) CSCDPIN96DRAMField::setFCEnd(arrDRAMRec, *pFCEnd);
        if (pFCStart) CSCDPIN96DRAMField::setFCStart(arrDRAMRec, *pFCStart);
        if (pSTILTag) CSCDPIN96DRAMField::setXref(arrDRAMRec, *pSTILTag);
        if (pCycleTypeErr) CSCDPIN96DRAMField::setCycleTypeErr(arrDRAMRec, *pCycleTypeErr);
        if (pCycleTypeData) CSCDPIN96DRAMField::setCycleTypeData(arrDRAMRec, *pCycleTypeData);
        if (pAssertScanData) CSCDPIN96DRAMField::setAssertScanData(arrDRAMRec, *pAssertScanData);                         
        if (pDCStart) CSCDPIN96DRAMField::setDCStart(arrDRAMRec, *pDCStart);
        if (pDCEnd) CSCDPIN96DRAMField::setDCEnd(arrDRAMRec, *pDCEnd);
    }

    //  apply data
    //  write to MC 0
    writeControlData(addr, arrDRAMRec, dpin96::Page_MemCtrl_0);


    // read data from DRAM 1
    readControlData(addr, arrDRAMRec, dpin96::Page_MemCtrl_1);
    //  modify data

    // first word
    if ( pFSet || pTSet || pSTILTag) {
        if (pFSet) CSCDPIN96DRAMField::setFSet(arrDRAMRec, *pFSet);
        if (pTSet) CSCDPIN96DRAMField::setTSet(arrDRAMRec, *pTSet);
        if (pSTILTag) CSCDPIN96DRAMField::setXref(arrDRAMRec, *pSTILTag);
    }

    // second word
    if( pRepeatCount ) {
        if (pRepeatCount) CSCDPIN96DRAMField::setRepeatCount(arrDRAMRec, *pRepeatCount);
    }

    // third word
    if(  pICS ||  pFCEnd || pFCStart || pSTILTag || pCycleTypeErr ||
         pCycleTypeData ||  pAssertScanData || pDCStart || pDCEnd ) {
        if (pICS) CSCDPIN96DRAMField::setICS(arrDRAMRec, *pICS);
        if (pFCEnd) CSCDPIN96DRAMField::setFCEnd(arrDRAMRec, *pFCEnd);
        if (pFCStart) CSCDPIN96DRAMField::setFCStart(arrDRAMRec, *pFCStart);
        if (pSTILTag) CSCDPIN96DRAMField::setXref(arrDRAMRec, *pSTILTag);
        if (pCycleTypeErr) CSCDPIN96DRAMField::setCycleTypeErr(arrDRAMRec, *pCycleTypeErr);
        if (pCycleTypeData) CSCDPIN96DRAMField::setCycleTypeData(arrDRAMRec, *pCycleTypeData);
        if (pAssertScanData) CSCDPIN96DRAMField::setAssertScanData(arrDRAMRec, *pAssertScanData);                         
        if (pDCStart) CSCDPIN96DRAMField::setDCStart(arrDRAMRec, *pDCStart);
        if (pDCEnd) CSCDPIN96DRAMField::setDCEnd(arrDRAMRec, *pDCEnd);
    }
    //  write to MC 1
    writeControlData(addr, arrDRAMRec, dpin96::Page_MemCtrl_1);
}

void CSCDPIN96VecBlkTrnsp_RevC::writeControlData(const csc::UINT32 addr, csc::UINT32* arrDRAMRec, csc::UINT32 regPage)
{
    int vmcNum = -1;
    if (regPage == dpin96::Page_MemCtrl_0) vmcNum = 0;
    else if (regPage == dpin96::Page_MemCtrl_1) vmcNum = 1;

    if (vmcNum < 0 || arrDRAMRec == NULL)
        return;

    // write to hardware
    writeControlDataToMC(addr, arrDRAMRec, regPage);

    // look for address in cache and reuse entry if found
    UINT32* cacheData = NULL;
    VMCControlCache& cache = m_controlCache[vmcNum];
    if (cache.nextStore >= 0) {	// if nextStore < 0, cache is empty
	// search for address in cache
	for (int loc = 0; loc < m_controlCacheSize; loc++) {
	    if (cache.entry[loc].first == addr) {
		cacheData = cache.entry[loc].second;
                break;
            }
        }
    }

    // store in cache
    if (cacheData == NULL) {
	cache.nextStore = (cache.nextStore + 1) % m_controlCacheSize;
	cache.entry[cache.nextStore].first = addr;
	cacheData = cache.entry[cache.nextStore].second;
    }
    memcpy(cacheData, arrDRAMRec, CSCDPIN96DRAMField::getLinkedRecSize() * sizeof (UINT32));
}

void CSCDPIN96VecBlkTrnsp_RevC::readControlData(const csc::UINT32 addr, csc::UINT32* arrDRAMRec, csc::UINT32 regPage)
{
    int vmcNum = -1;
    if (regPage == dpin96::Page_MemCtrl_0) vmcNum = 0;
    else if (regPage == dpin96::Page_MemCtrl_1) vmcNum = 1;

    if (vmcNum < 0 || arrDRAMRec == NULL)
        return;

    // look for data in cache
    UINT32* cacheData = NULL;
    VMCControlCache& cache = m_controlCache[vmcNum];
    if (cache.nextStore >= 0) {	// if nextStore < 0, cache is empty
	// search for address in cache
	for (int loc = 0; loc < m_controlCacheSize; loc++) {
	    if (cache.entry[loc].first == addr) {
		cacheData = cache.entry[loc].second;
                break;
            }
        }
    }

    // if not in cache, read from hardware into cache
    if (cacheData == NULL) {
	cache.nextStore = (cache.nextStore + 1) % m_controlCacheSize;
	cache.entry[cache.nextStore].first = addr;
	cacheData = cache.entry[cache.nextStore].second;
	readControlDataFromMC(addr, cacheData, regPage);
    }

    memcpy(arrDRAMRec, cacheData, CSCDPIN96DRAMField::getLinkedRecSize() * sizeof (UINT32));
}


csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::getCaptureCycleCount()
{
    csc::UINT32 regPage= dpin96::Page_MemCtrl_0;
    csc::UINT32 regAddr;
    if(m_bVMC)
        regAddr= A_VMC_CAPTURE_COUNT_DC;
    else
        regAddr= A_MC_FC_CYC;
    csc::UINT32 data;
    readReg(regPage, regAddr, data);

    csc::UINT32 data1;
    regPage= dpin96::Page_MemCtrl_1;
    readReg(regPage, regAddr, data1);

    if( data != data1 ) {

        char tempBuff[128];
        sprintf(tempBuff, "getCaptureCycleCount() capture data count don't agree MC_0=%d \t MC_1=%d",
                (int)data, (int)data1 );
        CSCErrorHardwareFailureException e(tempBuff);
        e.setFormattedMessage(e.getFormat(), tempBuff );
        THROW_FORMAT(e);      
    }

    return data;
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::getCaptureCount_FC(csc::UINT32 mc_num)
{
  UINT32 regPage = getPageNum( mc_num );
  UINT32 data    = 0;
  readReg( regPage, A_VMC_CAPTURE_COUNT_FC, data )  ;
  //data = data & M_VMC_CAPTURE_COUNT_FC;
  return data;
  
}
  
csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::getCaptureCount_DC(csc::UINT32 mc_num)
{
  UINT32 regPage = getPageNum( mc_num );
  UINT32 data    = 0;
  readReg( regPage, A_VMC_CAPTURE_COUNT_DC, data );
  //data = data & M_VMC_CAPTURE_COUNT_DC;
  return data;

}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::getCaptureCount_TOTAL(csc::UINT32 mc_num)
{
  UINT32 regPage = getPageNum( mc_num );
  UINT32 data    = 0;
  readReg( regPage, A_VMC_CAPTURE_COUNT, data );
  return data;

}

void CSCDPIN96VecBlkTrnsp_RevC::readCaptureMemVector( UINT32 startAddr, char *& pArrVecData, 
                                                 UINT32 uiWidth, UINT32 uiDepth, int vecType) 
{
    //START_FUNC_TIMER(0);
    pipeShutdown();
    switch( vecType ){
    case KeLD_DPIN96_VectorType_MC0_3bits:
      if( m_bVMC ) {
    readCapMemVector_vmc( startAddr, pArrVecData, uiWidth, uiDepth, 0);
      } else {
        readCapMemVector_3Bit( startAddr, pArrVecData, uiWidth, uiDepth, 0);
      }
      break;
    case KeLD_DPIN96_VectorType_MC1_3bits:        
      if( m_bVMC ) {
    readCapMemVector_vmc( startAddr, pArrVecData, uiWidth, uiDepth, 1);
      } else {
    readCapMemVector_3Bit( startAddr, pArrVecData, uiWidth, uiDepth, 1);
      }
      break;
    case KeLD_DPIN96_VectorType_MC0_4bits:
        break;
    case KeLD_DPIN96_VectorType_MC1_4bits:
        break;
    default:
        break;
    }
    //STOP_FUNC_TIMER("CSCDPIN96VecBlkTrnsp_RevC::readCapMemVector", 0);

}



void CSCDPIN96VecBlkTrnsp_RevC::readCapMemVector_3Bit(UINT32 startAddr, char *& pArrVecData, 
                                                 UINT32 &uiWidth, UINT32 uiDepth, 
                                                 UINT32 mc_num)
{
    //START_FUNC_TIMER(0);
    bool   fstatus = false;

    const unsigned long long MASK_LOW32 = 0x00000000FFFFFFFFULL;
    const unsigned long long MASK_HI32  = 0xFFFFFFFF00000000ULL;
    UINT32 regPage     = 0x0;
    UINT32 regAddr     = 0x0;
    UINT32 regData     = 0x0;
    UINT32 tempData    = 0;
    unsigned long long *pLongData      = 0;
      //unsigned long long tempBuff        = 0;
    unsigned long long tempBuff_low    = 0;
    unsigned long long tempBuff_hi     = 0;

    switch( mc_num ){
    case 0:
        regPage = dpin96::Page_MemCtrl_0;
        break;
    case 1:
        regPage = dpin96::Page_MemCtrl_1;
    default:
        break;
    }

    pipeShutdown();
    setMC_MACRO_Mode(KeMC_DPIN96_Macro_Mode_D);
                     
    // MC_DM_ADD_START_MAIN
    regAddr = A_MC_DM_ADD_START_MAIN;
    regData = startAddr;
    fstatus = fstatus || (!writeReg( regPage, regAddr, regData ));

    // MC_DM_ADD_START_LD
    regAddr = A_MC_DM_ADD_START_LD;
    regData = 1;
    fstatus = fstatus || (!writeReg( regPage, regAddr, regData ));

    // MC_DM_RD_DAT
    regAddr = A_MC_DM_RD_DAT;
    regData = startAddr;

    pLongData = (unsigned long long *) pArrVecData;
    
//#define DCP_DEBUG
#ifdef DCP_DEBUG
    fstream fOut;
    char tempfileNameBuff[256];
    sprintf( tempfileNameBuff, "VecBlk_MC_%d.txt", mc_num );
    fOut.open( tempfileNameBuff, fstream::out );
    unsigned long long *pData64;
#endif

    
    // repleace with burst read
    //START_FUNC_TIMER(0)
    for( unsigned int i=0; i < uiDepth; i++ ){
    
        // read data from DRAM
        fstatus     = fstatus || (!readReg( regPage, regAddr, tempData ));        

#ifdef DCP_DEBUG
        fOut << std::showbase << std::hex << tempData << "\t";
#endif
        tempBuff_low = tempData & MASK_LOW32;
        fstatus      = fstatus || (!readReg( regPage, regAddr, tempData ));
#ifdef DCP_DEBUG
        fOut << std::showbase << std::hex << tempData << std::endl;
#endif

        tempBuff_hi    = tempData;
        tempBuff_hi    = (tempBuff_hi << 32 ) & MASK_HI32;
        //tempBuff    = tempBuff  & MASK_HI32;
        *pLongData  = tempBuff_hi | tempBuff_low;
#ifdef DCP_DEBUG
        pData64 = pLongData;
        fOut << "Data 64\t" << std::showbase << std::hex << *pData64 << std::endl;
#endif        
        pLongData++;

        // extra read need it. Hardarware will auto increment mem ptr
        readReg( regPage, regAddr, tempData );
    } 
    //STOP_FUNC_TIMER("CSCDPIN96VecBlkTrnsp_RevC::single_read", 0);
     

    if( fstatus == true ){
        CSCErrorHardwareFailureException e("readCapMemVector_3Bit failure");
        e.setFormattedMessage(e.getFormat(), "read vector");
        THROW_FORMAT(e);
    }
#ifdef DCP_DEBUG
    fOut.close();
#endif

    // Need to Set It back to the default mode (ABC)
    // Specify by Hardware Eng.
    setMC_MACRO_Mode(KeMC_DPIN96_Macro_Mode_ABC);
    //STOP_FUNC_TIMER("CSCDPIN96VecBlkTrnsp_RevC::readCapMemVector_3Bit", 0);



}

void CSCDPIN96VecBlkTrnsp_RevC::readCapMemVector_vmc(csc::UINT32 startAddr, char*& arrVecData, 
                             csc::UINT32 &uiWidth, csc::UINT32 uiDepth, 
                             csc::UINT32 mc_num )
{
  bool   fstatus = false;
  
  UINT32 regPage  = 0x0;
  UINT32 regData  = 0x0;
  UINT32 *pData   = 0;
  
  switch( mc_num ){
  case 0:
    regPage = dpin96::Page_MemCtrl_0;
    break;
  case 1:
    regPage = dpin96::Page_MemCtrl_1;
  default:
    break;
  }
  
  // auto fetch, flush, increment
  
  regData = dpin96::VMC_AUTO_FETCH_N_FLUSH;
  fstatus = fstatus || (!writeReg( regPage, A_VMC_CLC_CSR, regData ));
  
  regData = startAddr;
  fstatus = fstatus || (!writeReg( regPage, A_VMC_CLC_PTR, regData ));

  UINT32 dummyData;
  readReg( regPage, A_VMC_CLC_PTR, dummyData );  

  pData = (UINT32 *)arrVecData;

  UINT32 pTmpData0, pTmpData1, pTmpData2;
  UINT32 dataCount = 0;

  UINT32 captureDepth = getCaptureStorePtr( mc_num );
  UINT32 DC_count = getCaptureCount_DC( mc_num );

  bool dataTag;

  for( UINT32 vecIndex=0; vecIndex < captureDepth; vecIndex++ ) {


    // This api acquires per pin captured data which is bit 0 to 48
    readReg( regPage, A_VMC_CLC_DIRECT_ACCESS_0, pTmpData0 );

    readReg( regPage, A_VMC_CLC_DIRECT_ACCESS_1, pTmpData1 );

    // read extra word to check if it is for data capture because we mix fail capture as well  
    readReg( regPage, A_VMC_CLC_DIRECT_ACCESS_2, pTmpData2 );


    // check data capture bit which depends on the capture attribute  
    if (get_dcm_capture_attribute() <= 1) { //capture tag + offset
        dataTag = pTmpData2 & 0x2;
    } else { // capture cycles and others
        dataTag = (pTmpData2 >> 26) & 0x2;
    }

    if (dataTag) { // data capture bit is set
        *pData++ = pTmpData0;
        *pData++ = pTmpData1;
        dataCount++;
    }

    if( vecIndex != (captureDepth -1 ) ) {
      fstatus = fstatus || (!writeReg( regPage, A_VMC_CLC_CSR, dpin96::VMC_INC_PTR_VAL));
    }

    if ((dataCount == uiDepth) || (dataCount == DC_count)) {
        break;
    }
  }    
  
  if( fstatus == true ) {
    CSCErrorHardwareFailureException e("readCapMemVector_vmc failure");
    e.setFormattedMessage(e.getFormat(), "read vector");
    THROW_FORMAT(e);    
  }
}

void CSCDPIN96VecBlkTrnsp_RevC::readCapMem96Bits_vmc(
    csc::UINT32 startAddr,
    csc::UINT32 uiDepth, 
    csc::UINT32 mc_num,
    csc::UINT32 *&arrVecData)
{
  bool   fstatus = false;
  
  UINT32 regPage  = 0x0;
  UINT32 regData  = 0x0;
  UINT32 *pData   = 0;
  
  switch( mc_num ){
  case 0:
    regPage = dpin96::Page_MemCtrl_0;
    break;
  case 1:
    regPage = dpin96::Page_MemCtrl_1;
  default:
    break;
  }
  
  // auto fetch, flush, increment
  
  regData = dpin96::VMC_AUTO_FETCH_N_FLUSH;
  fstatus = fstatus || (!writeReg( regPage, A_VMC_CLC_CSR, regData ));
  
  regData = startAddr;
  fstatus = fstatus || (!writeReg( regPage, A_VMC_CLC_PTR, regData ));

  UINT32 dummyData;
  readReg( regPage, A_VMC_CLC_PTR, dummyData );  

  pData = (UINT32 *)arrVecData;

  UINT32 vmcCacheIncrement = 8;
  UINT32 addr;

  for( UINT32 vecIndex=0; vecIndex < uiDepth; vecIndex++ ) {

      addr = A_VMC_CLC_DIRECT_ACCESS_0 + (vecIndex % dpin96::VMC_CLC_CACHE_SIZE) * vmcCacheIncrement; 
      readReg( regPage, addr, *pData );
      pData++;

      // auto increment does not work, therefore we have to manually increment the address  
      if( (vecIndex % dpin96::VMC_CLC_CACHE_SIZE) == (dpin96::VMC_CLC_CACHE_SIZE -1 ) ) {
          fstatus = fstatus || (!writeReg( regPage, A_VMC_CLC_CSR, dpin96::VMC_INC_PTR_VAL));
      }
  }    
  
  if( fstatus == true ) {
    CSCErrorHardwareFailureException e("readCapMem96Bits_vmc failure");
    e.setFormattedMessage(e.getFormat(), "readCapMem96Bits_vmc");
    THROW_FORMAT(e);    
  }
}


void CSCDPIN96VecBlkTrnsp_RevC::setFailCaptureMode(UINT32 captureMode)
{
  bool fstatus  = false;
  UINT32 regData;
  UINT32 regAddr;
  
  captureMode &=  0xf;
  
  if(!m_bVMC){
    regData =  captureMode & M_MC_FC_MOD;
    regAddr  = A_MC_FC_MOD;
    fstatus = fstatus || (!writeReg( dpin96::Page_MemCtrl_All, regAddr, regData));
    
    CSCUtilImpl::DMD_wait(0.00001 );    
    // check if the current DRAM is busy
    fstatus = fstatus || (!busyDRAM( 0 ));
    
    // The default simulation only simulate one MC 
    if( m_testerMode != csc::keSimulation ){
		Cosmos::MicroSecDelay::wait(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister().getTag(0).get());
      fstatus = fstatus || (!busyDRAM( 1 ));
    }
  }
  else{
    regData =  captureMode  | 0x80 ;
    regAddr  = A_VMC_CGEN_CSR;
    fstatus = fstatus || (!writeReg( dpin96::Page_MemCtrl_All, regAddr, regData));
  }
}


UINT32 CSCDPIN96VecBlkTrnsp_RevC::getBitMode_DriveSide_VecSize(int bitMode)
{
    UINT32 result;
    
    // Note DPIN96 Rev C, All the bit Mode has 7 D-Words in the sourcing 
    // side DRAM memory
    switch( bitMode ){
    case 1:
        result = 28;
        break;
    case 2:
        result = 28;
        break;
    case 3:
        result = 28;
        break;
    case 4:
        result = 28;
        break;
    }

    return result;
}


UINT32 CSCDPIN96VecBlkTrnsp_RevC::getBitMode_Capture_VecSize(int bitMode)
{
    UINT32 result;

    // Note DPIN96 Rev C, All the bit Mode has 3 D-Words in the capture 
    // side DRAM memory
    switch( bitMode ){
    case 1:
        result = 12;
        break;
    case 2:
        result = 12;
        break;
    case 3:
        result = 12;
        break;
    case 4:
        result = 12;
        break;
    }

    return result;
}


void CSCDPIN96VecBlkTrnsp_RevC::setMC_MACRO_Mode(int macroMode )
{
  UINT32  regAddr;
  UINT32  regData;
  UINT32  regPage;
  bool    fstatus = false;
  
  if( !m_bVMC ) {
    regAddr = A_MC_DM_MCRO;
    regPage = dpin96::Page_MemCtrl_All;
    regData = macroMode & M_MC_DM_MCRO;
    fstatus = fstatus || (!writeReg( regPage, regAddr, regData ));
  } else {
    // VMC no equivalent register

  }
}

void CSCDPIN96VecBlkTrnsp_RevC::setMC_MACRO_Mode(int macroMode, UINT32 mc_num )
{
  UINT32  regAddr;
  UINT32  regData;
  UINT32  regPage = dpin96::Page_MemCtrl_0;
  bool    fstatus = false;
  
  if( !m_bVMC ) {
    switch( mc_num ){
    case 0:
      regPage = dpin96::Page_MemCtrl_0;
      break;
    case 1:
      regPage = dpin96::Page_MemCtrl_1;
    default:
      break;
    }
    
    regAddr = A_MC_DM_MCRO;
    regData = macroMode & M_MC_DM_MCRO;
    fstatus = fstatus || (!writeReg( regPage, regAddr, regData ));
  } else {
    // VMC no equivalent register
  }
}



bool CSCDPIN96VecBlkTrnsp_RevC::waitCleanBIBuffer()
{

  UINT32 biBufferDepth = 0x0;
  UINT32 timeOut = 0x0;
  
  CSCUtilImpl::DMD_wait(0.00001);
  biBufferDepth = getBIInstBuffDepth();
  
  if( biBufferDepth > 0 ){
#ifdef DMA_DEBUG
    std::cout << "BI_bufferDepth = " << biBufferDepth << std::endl;
#endif
    for( timeOut =0; timeOut < 100; timeOut++ ){
      CSCUtilImpl::DMD_wait(0.00001);
      biBufferDepth = getBIInstBuffDepth();
      if( biBufferDepth == 0 ){
    break;
      }
    }
    if (timeOut >= 100) {
      std::cout << "BI FIFO time out " << std::endl;
      return false; 
    }
  }
  return true;
}

UINT32 CSCDPIN96VecBlkTrnsp_RevC::getBIInstBuffDepth()
{
  UINT32 data;
  UINT32 addr= A_BI_FF_DPTH;
  UINT32 page= dpin96::Page_IC_0;
  
  readReg( page, addr, data );
  data = data & M_BI_FF_DPTH;
  return data;
}


void CSCDPIN96VecBlkTrnsp_RevC::pipeShutdown()
{
  if( m_bVMC ) {
    // VMC firmware doesn't have pipe
    return;
  }
  
  UINT32 data= 0x0;
  UINT32 addr= 0x0;
  UINT32 page= dpin96::Page_MemCtrl_All;
  bool status= true;
  
  if( m_bPipeStatus == true ) {
    
    busyDRAM( 0 );
    busyDRAM( 1 );
    
    page= dpin96::Page_MemCtrl_All;
    addr = A_MC_CACHE_PIPE_CONTROL;
    data = 0x4;
    status = writeReg( page, addr, data );
    if( status == false ) {
      CSCErrorHardwareFailureException e("pipeShutdown failured");
      e.setFormattedMessage(e.getFormat(), "MC Pipe Shutdonw");
      THROW_FORMAT(e);      
    }
    m_bPipeStatus = false;
    
    // specify by hardware doc
    CSCUtilImpl::DMD_wait(0.000004);
    
    busyDRAM( 0 );
    busyDRAM( 1 );
  }
}

void CSCDPIN96VecBlkTrnsp_RevC::forcePipeShutdown()
{
  if( m_bVMC ) {
    // VMC firmware doesn't have pipe
    return;
  }
  
  UINT32 data= 0x0;
  UINT32 addr= 0x0;
  UINT32 page= dpin96::Page_MemCtrl_All;
  bool status= true;
  

  busyDRAM( 0 );
  busyDRAM( 1 );
  
  page= dpin96::Page_MemCtrl_All;
  addr = A_MC_CACHE_PIPE_CONTROL;
  data = 0x4;
  status = writeReg( page, addr, data );
  if( status == false ) {
    CSCErrorHardwareFailureException e("pipeShutdown failured");
    e.setFormattedMessage(e.getFormat(), "MC Pipe Shutdonw");
    THROW_FORMAT(e);      
  }
  m_bPipeStatus = false;
  
  // specify by hardware doc
  CSCUtilImpl::DMD_wait(0.000004);
  
  busyDRAM( 0 );
  busyDRAM( 1 );

}


    
bool CSCDPIN96VecBlkTrnsp_RevC::set_Add_StartMain(csc::UINT32 value, csc::UINT32 mc_num)
{
  if( m_bVMC ) {
    UINT32 regPage = getPageNum( mc_num );
    UINT32 regAddr = A_VMC_DCM_RANGE_START;
    UINT32 regData = value & M_VMC_DCM_RANGE_START;
    return (writeReg( regPage, regAddr, regData ));

  } else {
    UINT32 regPage = getPageNum( mc_num );
    UINT32 regAddr = A_MC_DM_ADD_START_MAIN;
    UINT32 regData = value & M_MC_DM_ADD_START_MAIN;
    return (writeReg( regPage, regAddr, regData ));
  }
}
   
    
bool CSCDPIN96VecBlkTrnsp_RevC::set_Add_Start_LD( csc::UINT32 value, csc::UINT32 mc_num )
{
  if( m_bVMC ) {
    // VMC doesn't have equivalent register

    return true;
  } 
  
  UINT32 regPage = dpin96::Page_MemCtrl_0;
  UINT32 regAddr = A_MC_DM_ADD_START_LD;
  UINT32 regData = value & M_MC_DM_ADD_START_LD;
  if( mc_num == 0 ) {
    regPage = dpin96::Page_MemCtrl_0;
  }else {
    regPage = dpin96::Page_MemCtrl_1;
  }
  return (writeReg( regPage, regAddr, regData ));
}

    
bool CSCDPIN96VecBlkTrnsp_RevC::set_Add_Stop( csc::UINT32 value , csc::UINT32 mc_num)
{
  if( m_bVMC ) {
    UINT32 regPage = getPageNum( mc_num );
    UINT32 regAddr = A_VMC_DCM_RANGE_STOP;
    UINT32 regData = value & M_VMC_DCM_RANGE_STOP;

    
    return (writeReg( regPage, regAddr, regData ));

  } else {

    // this is the firmware bug of MC 3.0.0 series
    // this is magic number
    value = 16 * 1024 * 1024;

    UINT32 regPage = getPageNum( mc_num );
    UINT32 regAddr = A_MC_DM_ADD_STOP;
    UINT32 regData = value & M_MC_DM_ADD_STOP;

    
    return (writeReg( regPage, regAddr, regData ));
  }
}
    

bool CSCDPIN96VecBlkTrnsp_RevC::convDrvDataBuf( csc::UINT32 * pOmni0Out, 
                                                csc::UINT32 * pOmni1Out, 
                        csc::UINT32 vecCount,
                        const std::vector<csc::ResID>& vecResID,
                        const std::vector<csc::Channel>& vecChannel,
                        CSCCP_VecDataCol &dest,
                        csc::CycleCount startCyc,
                        csc::CycleCount cycCnt )
{

    ResID resID = 0;
    setSlotInResID(resID, m_uiSlot);
    csc::InstrumentTypeID instTypeID = createInstrumentTypeID(csc::keInstrumentType_DPin96, 0 );
    setInstrumentIDInResID( resID, instTypeID );
	std::vector<CSCCP_VecData *> vecCPData;


    convVecDataBufScan( resID, pOmni0Out, pOmni1Out, 
                    vecCount, vecResID, vecChannel, 
                    vecCPData, startCyc, cycCnt );

    expVecOpCodeScan( vecCPData, startCyc, cycCnt, dest ); 

	std::vector< CSCCP_VecData *>::iterator iter;
    //due toCSCCP_VecData *pVecData= new CSCCP_VecData( buffStoreBitSize ) in convVecDataBufScan function
    for( iter =  vecCPData.begin(); iter != vecCPData.end(); ++iter ) { 
        //std::cout<<"delete convDrvDataBuf:vecCPData="<<*iter<<std::endl;
        delete *iter;
     }
    vecCPData.clear();
    return true;
}


csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::getScanBusCount(csc::UINT32 mc_num)
{
  UINT32 data = 0,scanCount=1;
  UINT32 regPage = getPageNum(  mc_num );
  readReg( regPage,  A_VMC_SCAN_CSR, data );
  //0x7 for 16 scanChains per VMC
  //0x3 for 8 scanChains per VMC
  data = data & 0x7; 
  
  switch( data ){
    case 0:
        scanCount=1;
        break;
    case 1:
        scanCount=2;
        break;
    case 2:
        scanCount=4;
        break;
    case 3:
        scanCount=8;
        break;
    case 4:
        scanCount=16;
        break;
    default:
        std::cerr<<"Error..invalid Local Scan Width="<<data<<std::endl;
        break;
    }
    return scanCount;
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::getChanScanBusID(csc::UINT32 mc_num,csc::UINT32 chan)
{

  UINT32 data = 0,offset=0;
  UINT32 scanID=0;
  UINT32 addr= A_VMC_SCAN_ID;
  UINT32 regPage = getPageNum(  mc_num );

  if( chan >=S_VMC_SCAN_ID ) {
    std::cerr << "Error..chan excess 48" << std::endl;
  }

  addr=A_VMC_SCAN_ID+ 4*chan;
  readReg( regPage,  addr, data );
  offset=(data & 0x20)? 8: 0;  //0x27 mask for 16 scanChains per VMC 
  scanID =offset+ (data & 0x7);  //0x7  mask for 8 scanChains per VMC
  //std::cout<<"ScanBusID mc_num="<<mc_num<<",Chan="<<chan<<",ScanBusID="<<scanID<<std::endl;
  return scanID;
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::getChanScanType(csc::UINT32 mc_num,csc::UINT32 chan)
{
  UINT32 data = 0;
  UINT32 addr= A_VMC_SCAN_ID;
  UINT32 regPage = getPageNum(  mc_num );


  if( chan >=S_VMC_SCAN_ID ) {
    std::cerr << "Error..chan excess 48" << std::endl;
  }

  addr=A_VMC_SCAN_ID+ 4*chan;
  readReg( regPage,  addr, data );
  data = (data & 0x18)>>3;  // 1:ScanIn, 2:ScanOut, 3:ScanIO only for half Scan
  return data;
}


void CSCDPIN96VecBlkTrnsp_RevC::findScanChanList( 
                        const std::vector<csc::Channel>& vecChannel,
                        std::vector<csc::Channel>& scanChanList,
                        std::vector<csc::UINT32> & scanChanBit,
                        std::vector<csc::UINT32> & scanBusID,
                        std::vector<csc::UINT32> & scanChanType
                        )
{

   csc::UINT32 mc_num=0,j=0,chan;
   csc::UINT32 scanType,scanID;
   //csc::UINT32 maxScanCount=16; per VMC
   std::vector<csc::Channel>::const_iterator chan_iter;
   for(j=0,chan_iter  =  vecChannel.begin();chan_iter !=  vecChannel.end();++chan_iter,j++ ) {
        if( *chan_iter >= 48 ){
            mc_num=1;
            chan=*chan_iter- 48;
        } else {
            mc_num=0;
            chan=*chan_iter;
        }
        scanType=getChanScanType(mc_num,chan);
        if(scanType){
            scanID=getChanScanBusID(mc_num,chan);
            scanChanList.push_back(*chan_iter);
            scanChanBit.push_back(j);
            if(mc_num==0){
                scanBusID.push_back(scanID);
            }
            else{
                scanBusID.push_back(scanID);
            }
            scanChanType.push_back(scanType);
        }

    }
}


void CSCDPIN96VecBlkTrnsp_RevC::readScanBusID2BusAddr(const csc::VecMemAddr addr,csc::UINT32 mc_num, 
                                std::map<csc::UINT32, csc::UINT32>&scanID2Addr)
{
  
   UINT32 scanCount=getScanBusCount(mc_num);
    //std::cout<<"mc_num="<<mc_num<<"scanCount="<<scanCount<<std::endl;
   csc::VecMemAddr scanStartAddr = addr;
   std::map<csc::UINT32, csc::UINT32> scanID2BusAddr; 
   std::map<csc::UINT32, csc::UINT32>::const_iterator iter;

    UINT32 *data = new UINT32[CSCDPIN96DRAMField::getLinkedRecSize()]; //7 words
    char *pBuf = reinterpret_cast<char*>(data);
    int bitMode = 3;
    csc::UINT32 scanID,scanIDMask;
    unsigned int bitNum=CSCDPIN96DRAMField::getScanIdBitCount();  //4 bits wide;
    scanIDMask=static_cast<UINT32>((1 << bitNum)-1);
    
    UINT32 vecSize = getBitMode_DriveSide_VecSize(bitMode);
    for(UINT32 j=0; j< scanCount;j++){
        readVector(static_cast<UINT32>(scanStartAddr)+j, pBuf, vecSize, 1,
          mc_num < 1
          ? CSCDPIN96VecBlkTrnsp_RevC::KeLD_DPIN96_VectorType_MC0_3bits
          : CSCDPIN96VecBlkTrnsp_RevC::KeLD_DPIN96_VectorType_MC1_3bits);

        scanID = pBuf[0]&scanIDMask;
        iter = scanID2BusAddr.find( scanID);
        if( iter ==scanID2BusAddr.end() ) {
            scanID2BusAddr.insert( std::make_pair( scanID, j ) );
        }
    }
    scanID2Addr=scanID2BusAddr;    
    delete [] data;
}

void CSCDPIN96VecBlkTrnsp_RevC::scrambleScanBusAddr2ScanID( 
                        const csc::VecMemAddr addr,
                        std::vector<csc::Channel>& scanChanList,
                        std::vector<csc::UINT32> & scanBusID,
                        std::vector<csc::UINT32> & scanBusAddr
                        )
{
   csc::UINT32 mc_num=0;
  // csc::UINT32 maxScanCount=16;
   csc::UINT32 j=0,scanAddr,scanID;
   std::vector<csc::Channel>::const_iterator chan_iter;
   //assume both VMC0 and VMC1 have the same value of local scan bus width
   //scanCount=getScanBusCount(mc_num);
   scanBusAddr.clear();
   std::map<csc::UINT32, csc::UINT32> scanID2BusAddr_vmc0; 
   std::map<csc::UINT32, csc::UINT32> scanID2BusAddr_vmc1; 
   std::map<csc::UINT32, csc::UINT32>::iterator iter;

   //csc::VecMemAddr addr=8;
   bool Omni0Read_flag = false;
   bool Omni1Read_flag = false;
  
   for( chan_iter  =  scanChanList.begin();
        chan_iter !=  scanChanList.end();
        ++chan_iter ) {
       if( *chan_iter > 47 ){
           Omni1Read_flag = true;
       } else {
           Omni0Read_flag = true;
       }
     if( Omni1Read_flag && Omni0Read_flag) break;
   }
   if(Omni0Read_flag) readScanBusID2BusAddr(addr,0, scanID2BusAddr_vmc0);
   if(Omni1Read_flag) readScanBusID2BusAddr(addr,1, scanID2BusAddr_vmc1);


   for(j=0,chan_iter=  scanChanList.begin();
         chan_iter !=  scanChanList.end();
         ++chan_iter,j++ ) {

        if( *chan_iter >= 48 ){
            mc_num=1;
        } else {
            mc_num=0;
        }

        scanID=scanBusID[j];
        if(mc_num==0){     
            iter = scanID2BusAddr_vmc0.find( scanID);
            if( iter != scanID2BusAddr_vmc0.end() ) {
               scanAddr = iter->second;
               scanBusAddr.push_back(scanAddr);
            }
        }
        else {
            //scanID -=maxScanCount;
            iter = scanID2BusAddr_vmc1.find( scanID);
            if( iter != scanID2BusAddr_vmc1.end() ) {
               scanAddr = iter->second;
               scanBusAddr.push_back(scanAddr);
            }
        }
    }
}


void CSCDPIN96VecBlkTrnsp_RevC::readScanShiftDataBlock( 
    csc::UINT32* pOmni0Scan, csc::UINT32* pOmni1Scan, 
  csc::UINT32 offset, csc::UINT32 length,csc::Channel scanChan, csc::UINT32 scanBusAddr,
  std::vector<unsigned char>& bits)
{
   csc::UINT32 mc_num=0,scanCount/*,scanBus*/;
   csc::UINT32 skip;
   csc::UINT32 *pScanTemp;

   if( scanChan >= 48 ){
       mc_num=1;
       pScanTemp=pOmni1Scan;
       //scanBus=scanBusAddr;
    } else {
       mc_num=0;
       pScanTemp=pOmni0Scan;
       //scanBus=scanBusAddr;
   }
   scanCount=getScanBusCount(mc_num);
   //std::cout<<"scanCount="<<scanCount<<std::endl;
   skip=scanCount;
   csc::VecMemAddr scanAddr = 0;
   UINT32 stripeNumber = scanBusAddr;
   UINT32 vectWords=CSCDPIN96DRAMField::getLinkedRecSize();
   UINT32 *data = new UINT32[vectWords];
   memset(data,0,vectWords*sizeof(UINT32));
   while (length > 0) {
        memcpy(data,pScanTemp+(scanAddr + stripeNumber)*vectWords,vectWords*4); 
        //readScanVectorData(scanAddr + stripeNumber, scanChan, data);
        csc::UINT16 *data16 = reinterpret_cast<csc::UINT16*>(data);
        unsigned int wordNum = 0;
        // Skip over the scan ID;
        
        unsigned int bitNum = CSCDPIN96DRAMField::getScanIdBitCount();  //4 bits wide
        unsigned int vectorNum = 0;
        unsigned char scanBit = 0;
        unsigned char scanData = 0;
        std::vector<unsigned char>scanBits;

        unsigned int numScan =CSCDPIN96DRAMField::getNumScanVectorsPerAddress(); //72
        while (vectorNum < numScan){
           // unsigned int bit = (*(data16 + wordNum) & 1 << bitNum) > 0 ? 1 : 0;
            unsigned char bit = (unsigned char )((*(data16 + wordNum) & 1 << bitNum) > 0 ? 1 : 0);
            if (++bitNum == 16) {
                if (++wordNum == CSCDPIN96DRAMField::getLinkedRecSize()) {  //7 of words
                      // Second DRAM address.  Skip the scan ID;
                      bitNum = CSCDPIN96DRAMField::getScanIdBitCount(); //4 bits wide
                } else {
                        bitNum = 0;
                }
            }
            scanData |= bit << scanBit;
            if (++scanBit == CSCDPIN96DRAMField::getScanVectorBitCount()) {  //3
                scanBits.push_back(scanData);
                scanBit = 0;
                scanData = 0;
                ++vectorNum;
            }
        }
        unsigned int i = offset;
        numScan -= offset;
        offset = 0;
        for ( ; numScan > 0 && length > 0; ++i, --numScan, --length) {
            bits.push_back(scanBits[i]);
        }
        scanAddr += skip;
    }
    delete [] data;
}


void CSCDPIN96VecBlkTrnsp_RevC::readVecScanShiftDataBlock(CSCCP_VecScan *pVecRec)
{

    csc::VecMemAddr  scanAddr=0,scanLastAddr;

	std::vector<csc::Channel> scanChanList;
    std::vector<csc::UINT32> scanChanBit;
    std::vector<csc::UINT32> scanBusID;
    std::vector<csc::UINT32> scanBusAddr;
    std::vector<csc::UINT32> scanChanType;
    UINT32 offset=0,length=0;
    std::vector<unsigned char> scanIDData[MAX_SCAN_CHAIN_PER_VMC*2];
    UINT32 scanIDIndex,/*mc_num=0,scanMask,*/k;
    UINT32 scanChainPerBrd=pVecRec->getScanChainCount(); 
    
    scanAddr=pVecRec->getScanAbsAddr();
    scanLastAddr=pVecRec->getScanLastAddr();
    offset=pVecRec->getScanAddrOffset();
    length=pVecRec->getScanChainLength();
    pVecRec->getScanChannel(scanChanList);
    pVecRec->getScanChanBit(scanChanBit);
    pVecRec->getScanChainBusID(scanBusID);
    pVecRec->getScanChainBusAddr(scanBusAddr);
    pVecRec->getScanChanType(scanChanType);
    
    bool Omni0Read_flag = false;
    bool Omni1Read_flag = false;
	std::vector<csc::Channel>::const_iterator chan_iter;
    for( chan_iter  =  scanChanList.begin();
        chan_iter !=  scanChanList.end();
        ++chan_iter ) {
       if( *chan_iter > 47 ){
           Omni1Read_flag = true;
       } else {
           Omni0Read_flag = true;
       }
     if( Omni1Read_flag && Omni0Read_flag) break;
    }
    
    int bitMode = 3;
    UINT32 vecSize = getBitMode_DriveSide_VecSize( bitMode );     //7
    UINT32 vecWords =CSCDPIN96DRAMField::getLinkedRecSize();  //28
    //std::cout<<"vecWords="<<vecWords<<"vecSize="<<vecSize<<std::endl;  
    // Note need cycle calculator to convert Cyc to address
    csc::UINT32 vecCount  = (csc::UINT32) (scanLastAddr-scanAddr)+1;
    //csc::UINT32 MAX_VEC_BUFF     = vecCount  * vecSize + 1;
    csc::UINT32 MAX_VEC_BUFF     = vecCount  * vecWords + 1;
    csc::UINT32 *pBuffScanOmni0 = new csc::UINT32 [MAX_VEC_BUFF];
    csc::UINT32 *pBuffScanOmni1 = new csc::UINT32 [MAX_VEC_BUFF];
    
    memset( pBuffScanOmni0, 0, vecCount * vecSize );
    memset( pBuffScanOmni1, 0, vecCount * vecSize );
    
    char *pCharBuff0                = (char *)pBuffScanOmni0;
    char *pCharBuff1                = (char *)pBuffScanOmni1;
    
    if( Omni0Read_flag ) {
        readVector( (UINT32)scanAddr, pCharBuff0, vecSize, vecCount,
                  CSCDPIN96VecBlkTrnsp_RevC::KeLD_DPIN96_VectorType_MC0_3bits );  

        COSMOS_ABORT_CHECK("DPIN-VectorRead", "");
     }
     if( Omni1Read_flag ) {
        readVector( (UINT32) scanAddr, pCharBuff1, vecSize, vecCount,
                  CSCDPIN96VecBlkTrnsp_RevC::KeLD_DPIN96_VectorType_MC1_3bits );  

        COSMOS_ABORT_CHECK("DPIN-VectorRead", "");
     }
     //if(scanChainPerBrd<=8) scanMask=0x7;
    
     for(k=0; k < scanChanList.size(); k++ ){
         if(scanChanList[k]<48){
            scanIDIndex= scanBusID[k];
            //mc_num=0;
    
         }
         else {
            scanIDIndex=scanBusID[k]+MAX_SCAN_CHAIN_PER_VMC;
            //mc_num=1;
         }
    
         if(!scanIDData[scanIDIndex].size()){
            readScanShiftDataBlock( pBuffScanOmni0,pBuffScanOmni1,offset,length,scanChanList[k],
                                          scanBusAddr[k],scanIDData[scanIDIndex]);
         }
         /*if(scanChainPerBrd<=8){
                scanMask=0x7;
         }
         else {
           if(scanChanType[k]==1){
             scanMask=0x1 ; // 1:ScanIn, 2:ScanOut, 3:ScanIO only for half Scan
           }
           else if(scanChanType[k]==2){
             scanMask=0x6;
           }
    
         }*/
     }
     //std::vector<unsigned char> scanIDData[32];
     for(k=0;k<MAX_SCAN_CHAIN_PER_VMC*2;k++){
         if(scanIDData[k].size()){
          pVecRec->setScanShiftData(scanIDData[k],k);   
         }
     }
     delete []pBuffScanOmni0;
     delete []pBuffScanOmni1; 
//#define _DEBUG_VECSCAN  
#ifdef _DEBUG_VECSCAN  
std::cout << *pVecRec;

#endif
     

}

bool CSCDPIN96VecBlkTrnsp_RevC::convVecDataBufScan( csc::ResID resID, 
                        csc::UINT32* pOmni0Out, 
                        csc::UINT32* pOmni1Out, 
                        csc::UINT32 vecCount,
                        const std::vector<csc::ResID>& vecResID,
                        const std::vector<csc::Channel>& vecChannel,
                        std::vector<CSCCP_VecData *> &vecCPData,
                        csc::CycleCount startCyc,
                        csc::CycleCount cycCnt)
{
    

    bool Omni0Read_flag = false;
    bool Omni1Read_flag = false;
    std::vector<csc::Channel>::const_iterator chan_iter;
    for( chan_iter  =  vecChannel.begin();
         chan_iter !=  vecChannel.end();
         ++chan_iter ) {
        if( *chan_iter > 47 ){
            Omni1Read_flag = true;
        } else {
            Omni0Read_flag = true;
        }
    }
//#define _DEBUG_SCAN 
#ifdef _DEBUG_SCAN 
    std::string fileOut = "ScanLogFile.txt";
    std::fstream logs; 
    logs.open( fileOut.c_str(), fstream::out);
    if (!logs.is_open()){
       std::cerr << "Error can not open ScanLogFile.txt" << std::endl;
       return 1;
    }
#endif
    CSCWaveSchemeScan* pSchemScan = CSCWaveSchemeScan::getInstance();
    bool bScanWaveEngine=false;
    csc::VecMemAddr  scanStartAddr=0;

    std::vector<csc::Channel> scanChanList;
    std::vector<csc::UINT32> scanChanBit;
    std::vector<csc::UINT32> scanBusID;
    std::vector<csc::UINT32> scanBusAddr;
    std::vector<csc::UINT32> scanChanType;
    //Only check if scan block selected by Waveform Tool.
    bScanWaveEngine=pSchemScan->getScanWave();
    scanStartAddr=pSchemScan->getScanStartAddr();

    VecMemAddr scanAddr=0,scanLastAddr=0,waveStartAddr=0;
    UINT32 scanChainCout=0,offset=0,scanLastOffset=0;

    if(bScanWaveEngine==true){
        findScanChanList(vecChannel, scanChanList,scanChanBit,scanBusID,scanChanType);
        if(scanChanList.size()>0){
              scrambleScanBusAddr2ScanID( scanStartAddr,scanChanList,scanBusID,scanBusAddr);
        }
    }

    CSCBitScramble *pScramble = new CSCBitScramble();
    pScramble->init(resID, vecResID, vecChannel, dpin96::MC_PPIN_SEC_SIZE * 2  ); 

    csc::UINT32 i =0;
    char mem_a[dpin96::MC_PPIN_SEC_SIZE * 2];
    char mem_b[dpin96::MC_PPIN_SEC_SIZE * 2];
    char mem_c[dpin96::MC_PPIN_SEC_SIZE * 2];

    char mem_a_res[dpin96::MC_PPIN_SEC_SIZE * 2];
    char mem_b_res[dpin96::MC_PPIN_SEC_SIZE * 2];
    char mem_c_res[dpin96::MC_PPIN_SEC_SIZE * 2];

    char*    pOmni0Temp = (char *)pOmni0Out;
    char*    pOmni1Temp = (char *)pOmni1Out;
    char*    pPinData;

    UINT32   buffStoreBitSize = vecChannel.size();
    std::vector<CSCCP_VecData *>::iterator iter;
    vecCPData.reserve( vecCount );
    for( i=0, iter = vecCPData.begin();  i < vecCount; i++, ++iter ) {
      UINT32 uiOpCode = CSCDPIN96DRAMField::getVMCOpCode((csc::UINT32*) pOmni0Temp);
      UINT32 uiOpArg    = CSCDPIN96DRAMField::getRepeatCount((csc::UINT32*) pOmni0Temp) + 2;
      UINT32 uiFSet   = CSCDPIN96DRAMField::getFSet((csc::UINT32*) pOmni0Temp);
      UINT32 uiTSet   = CSCDPIN96DRAMField::getTSet((csc::UINT32*) pOmni0Temp);  
      CSCCP_VecData *pVecData =  0;  
        if( Omni0Read_flag || Omni1Read_flag ) {
            memset( &mem_a[0], 0 , sizeof(mem_a));
            memset( &mem_b[0], 0 , sizeof(mem_b));
            memset( &mem_c[0], 0 , sizeof(mem_c));
            memset( &mem_a_res[0], 0 , sizeof(mem_a_res));
            memset( &mem_b_res[0], 0 , sizeof(mem_b_res));
            memset( &mem_c_res[0], 0 , sizeof(mem_c_res));
            pVecData = new CSCCP_VecData( buffStoreBitSize );
        }

        if( Omni0Read_flag ) {
            pVecData->setOffset( startCyc + i );
      // From VMC CBS spec, repeat code alway plus 2.
     //pVecData->setRepCnt( uiRepCnt );
            pVecData->setOpArg( uiOpArg );
            pVecData->setTSet(  uiTSet  );
            pVecData->setFSet(  uiFSet );
            pVecData->setOpCode(uiOpCode );
            pPinData = pOmni0Temp;
            pPinData += dpin96::MC_CTRL_BYTE_CNT;
            memcpy(&mem_a[0], pPinData, dpin96::MC_PPIN_SEC_SIZE); 
            pPinData += dpin96::MC_PPIN_SEC_SIZE;
            memcpy(&mem_b[0], pPinData, dpin96::MC_PPIN_SEC_SIZE);
            pPinData += dpin96::MC_PPIN_SEC_SIZE;
            memcpy(&mem_c[0], pPinData, dpin96::MC_PPIN_SEC_SIZE);
        } 

        if( Omni1Read_flag ) {
            if( Omni0Read_flag ) {
          csc::Slot    slot    = ::getSlot(resID);
                if(  pVecData->getOpArg() != ( CSCDPIN96DRAMField::getRepeatCount((csc::UINT32*)pOmni1Temp)+2) ){
        CSCErrorServiceInconsistentInMC e ("CSCDPIN96VecBlkTrnsp_RevC::convVecDataBuf");
        e.setFormattedMessage(e.getFormat(), slot, "RepeatCount");
        THROW_FORMAT(e);        
          }
          
                if(  pVecData->getTSet() !=  CSCDPIN96DRAMField::getTSet((csc::UINT32*)pOmni1Temp) ){
        CSCErrorServiceInconsistentInMC e ("CSCDPIN96VecBlkTrnsp_RevC::convVecDataBuf");
        e.setFormattedMessage(e.getFormat(), slot, "TSet");
        THROW_FORMAT(e);        
          }
                if(  pVecData->getFSet() != CSCDPIN96DRAMField::getFSet((csc::UINT32*)pOmni1Temp) ){
        CSCErrorServiceInconsistentInMC e ("CSCDPIN96VecBlkTrnsp_RevC::convVecDataBuf");
        e.setFormattedMessage(e.getFormat(), slot, "FSet");
        THROW_FORMAT(e);    
          }
          
                if(  pVecData->getOpCode() != (UINT32) (CSCDPIN96DRAMField::getVMCOpCode((csc::UINT32*)pOmni1Temp)) ){
        CSCErrorServiceInconsistentInMC e ("CSCDPIN96VecBlkTrnsp_RevC::convVecDataBuf");
        e.setFormattedMessage(e.getFormat(), slot, "VMCOpCode");
        THROW_FORMAT(e);        
          }
            }else {
          pVecData->setOffset( startCyc + i );
          pVecData->setOpArg(CSCDPIN96DRAMField::getRepeatCount((csc::UINT32*)pOmni1Temp)+2);
          pVecData->setTSet(  CSCDPIN96DRAMField::getTSet((csc::UINT32*)pOmni1Temp));
          pVecData->setFSet(  CSCDPIN96DRAMField::getFSet((csc::UINT32*)pOmni1Temp));
          pVecData->setOpCode(CSCDPIN96DRAMField::getVMCOpCode((csc::UINT32*)pOmni1Temp));
            }
        
            pPinData = pOmni1Temp;
            pPinData += dpin96::MC_CTRL_BYTE_CNT;
            memcpy(&mem_a[6], pPinData, dpin96::MC_PPIN_SEC_SIZE); 
            pPinData += dpin96::MC_PPIN_SEC_SIZE;
            memcpy(&mem_b[6], pPinData, dpin96::MC_PPIN_SEC_SIZE);
            pPinData += dpin96::MC_PPIN_SEC_SIZE;
            memcpy(&mem_c[6], pPinData, dpin96::MC_PPIN_SEC_SIZE);
        }
        if( Omni0Read_flag || Omni1Read_flag ) {

            // disscramble data        
            pScramble->execute( &mem_a[0], resID, dpin96::MC_PPIN_SEC_SIZE * 2, &mem_a_res[0] );
            pVecData->setBuffA( (unsigned char*)mem_a_res, buffStoreBitSize );

            pScramble->execute( &mem_b[0], resID, dpin96::MC_PPIN_SEC_SIZE * 2, &mem_b_res[0] );
            pVecData->setBuffB( (unsigned char*)mem_b_res, buffStoreBitSize );
      
            pScramble->execute( &mem_c[0], resID, dpin96::MC_PPIN_SEC_SIZE * 2, &mem_c_res[0] );
            pVecData->setBuffC( (unsigned char*)mem_c_res, buffStoreBitSize );  

           if(pVecData->getOpCode()==CSCDPIN96PVB::ScanRpt ){
         
               scanChainCout=pSchemScan->getScanChainsPerBoard(); //compiler's info from -SC16, -SC32, not hardware reading
               scanStartAddr=pSchemScan->getScanStartAddr();
               if(scanChainCout){
                   waveStartAddr =  pSchemScan->getWaveStartAddr();
                   pSchemScan->getScanShiftLocations(waveStartAddr+i,scanAddr,offset);

#ifdef _DEBUG_SCAN 
              logs << "RevC:Wave Start address= " << waveStartAddr << 
                      ",Scan Start address= " << scanStartAddr << 
                      ",ScanChainsPerBoard= " <<scanChainCout << std::endl;
              logs << "RevC:Scan Shift at address " << waveStartAddr+i << " is loaded @ " 
                      << scanAddr << ":" << offset << std::endl;

#endif

              }
               scanLastAddr=scanAddr;
               //CR159942 for pure signals on Omni2 
               uiOpArg=pVecData->getOpArg();
               scanLastOffset=offset+uiOpArg;
               unsigned int numScan =CSCDPIN96DRAMField::getNumScanVectorsPerAddress(); //72
               if(scanLastOffset%numScan) scanLastAddr=scanAddr+(scanLastOffset/numScan+1)*getScanBusCount(0);
               else scanLastAddr=scanAddr+(scanLastOffset/numScan)*getScanBusCount(0);
               pVecData->setScanWaveEngine(bScanWaveEngine);
               pVecData->setScanChainCount( scanChainCout);        
               pVecData->setScanChainLength( uiOpArg );
               pVecData->setScanAddrOffset( offset); 
               pVecData->setScanAbsAddr( scanAddr); 
               pVecData->setScanLastAddr( scanLastAddr); 
               pVecData->setScanChannel( scanChanList); 
               pVecData->setScanChanBit( scanChanBit);
               pVecData->setScanChanType( scanChanType); 
               pVecData->setScanChainBusAddr( scanBusAddr); 
               pVecData->setScanChainBusID( scanBusID); 
          
          
#ifdef _DEBUG_SCAN 
      UINT32 k;
      char strScan[256];
      char *ptrScan;
      ptrScan= mem_a;
      logs << "befor execute  mem_a= ";
      for(k=0; k <  dpin96::MC_PPIN_SEC_SIZE * 2; k++ ) {
        sprintf ( strScan, "%02x ", (unsigned char )* ptrScan);
        logs << strScan;
        ptrScan++;
      }
     logs << std::endl;
      ptrScan= mem_a_res;
      logs << "Before Mask Scan mem_a_res= ";
      for(k=0; k <  dpin96::MC_PPIN_SEC_SIZE * 2; k++ ) {
        sprintf ( strScan, "%02x ", (unsigned char )* ptrScan);
        logs << strScan;
        ptrScan++;
      }
     logs << std::endl;
      ptrScan= mem_b;
      logs << "befor execute  mem_b= ";
      for(k=0; k <  dpin96::MC_PPIN_SEC_SIZE * 2; k++ ) {
        sprintf ( strScan, "%02x ", (unsigned char )* ptrScan);
        logs << strScan;
        ptrScan++;
      }
     logs << std::endl;
      ptrScan= mem_b_res;
      logs << "Before Mask Scan mem_b_res= ";
      for(k=0; k <  dpin96::MC_PPIN_SEC_SIZE * 2; k++ ) {
        sprintf ( strScan, "%02x ", (unsigned char )*ptrScan);
        logs << strScan;
        ptrScan++;
      }
      logs << std::endl;
      ptrScan= mem_c;
      logs << "befor execute  mem_c= ";
      for(k=0; k <  dpin96::MC_PPIN_SEC_SIZE * 2; k++ ) {
        sprintf ( strScan, "%02x ", (unsigned char )* ptrScan);
        logs << strScan;
        ptrScan++;
      }
     logs << std::endl;
      ptrScan= mem_c_res;
      logs << "Before Mask Scan mem_c_res= ";
      for(k=0; k <  dpin96::MC_PPIN_SEC_SIZE * 2; k++ ) {
        sprintf ( strScan, "%02x ", (unsigned char )* ptrScan);
        logs << strScan;
        ptrScan++;
      }
      logs << std::endl;
#endif
          pVecData->maskScanChainData();

#ifdef _DEBUG_SCAN 
          std::cout << "RevC:Last Scan Shift is loaded @ " << scanLastAddr << std::endl;
          logs << "RevC:Last Scan Shift is loaded @ " << scanLastAddr << std::endl;
          logs << *pVecData;
#endif

      }

      vecCPData.insert( iter, pVecData );
    }
    pOmni0Temp += dpin96::MC_OMNI_VEC_BYTE_CNT;
    pOmni1Temp += dpin96::MC_OMNI_VEC_BYTE_CNT; 
    } // end of for loop vecCPData
    
    delete pScramble;

#ifdef _DEBUG_SCAN     
if(scanChanList.size()>0){
        logs << "Real Last Scan Shift is loaded @ " << scanLastAddr << std::endl;
    }
    logs.close();
#endif

    return true;
}

bool CSCDPIN96VecBlkTrnsp_RevC::expVecOpCodeScan( std::vector<CSCCP_VecData *> &vecCPData, 
                                              csc::CycleCount startCyc,
                                              csc::CycleCount cycCnt,
                                              CSCCP_VecDataCol &dest )
{
   
    CSCCP_VecFactory *pVecFactor = CSCCP_VecFactory::getInstance();
    std::vector<CSCCP_VecData *>::iterator iter;

    std::vector< CSCCP_VecRec *> vecRec;
    std::vector< CSCCP_VecRec *>::iterator recIter;

    for( iter =  vecCPData.begin();iter != vecCPData.end();++iter ) {

        UINT32 opCode = (*iter)->getOpCode();
        CSCCP_VecRec* pVecRec =pVecFactor->createVec( opCode );
        std::vector<CSCCP_VecRec *> vecRecSection;
        chunkVectorScan( vecCPData,iter,opCode,vecRecSection );
        pVecRec->insertVecRec( vecRecSection ); 
        vecRec.push_back( pVecRec );

        if( (opCode != CSCDPIN96PVB::LoopStart1)&& (opCode != CSCDPIN96PVB::LoopStart2) ) {
            std::vector< CSCCP_VecRec *>::iterator iterSec;
            for( iterSec =  vecRecSection.begin();iterSec != vecRecSection.end();++iterSec ) {  
                // cout<<std::hex<<"Print vecRecSection CSCCP_VecRec="<<*iterSec<<std::endl;
                // std::cout <<*(*iterSec)<<std::endl;
                //std::cout<<std::hex<<"delete vecRecSection CSCCP_VecRec="<<*iterSec<<std::endl;
                delete *iterSec;
            }
        vecRecSection.clear();
     }
        
    }

    for( recIter =  vecRec.begin();recIter != vecRec.end();++recIter ) {
        (*recIter)->setExp( true ); 
    }

    unsigned long long currCyc = startCyc;
    for( recIter =  vecRec.begin();recIter != vecRec.end();++recIter ) {
        std::vector< CSCCP_VecData *> currExpData;
        std::vector< CSCCP_VecData *>::iterator iter;
        (*recIter)->getExpVecData( currExpData );
        for( iter =   currExpData.begin();iter !=  currExpData.end();++iter ) {
            dest.insertVecData( currCyc, *iter );
            currCyc++;
        }
    }

    for( recIter =  vecRec.begin(); recIter != vecRec.end(); ++recIter ) {
        //std::cout<<std::hex<<"Clear vecRec CSCCP_VecRec="<<*recIter<<std::endl;
        (*recIter)->clear();
    }

    //std::cout<< "expVecOpCodeScan, currCyc="<<currCyc<<",startCyc="<<startCyc<<std::endl;
    return true;
}

bool CSCDPIN96VecBlkTrnsp_RevC::chunkVectorScan( std::vector<CSCCP_VecData *>& vecData,
                                             std::vector<CSCCP_VecData *>::iterator &iter,
                                             csc::UINT32 opCode,
                                             std::vector<CSCCP_VecRec *>& vecRec )
{
    UINT32 uiLoopLevel  = 0;
    UINT32 uiStopOpcode = 0;
    bool   bEndFlag     = false;
    switch( opCode ) {
    case CSCDPIN96PVB::Inc:
    case CSCDPIN96PVB::Exit:
        break;
    case CSCDPIN96PVB::Return:
    case CSCDPIN96PVB::ScanRpt:
        // repeat
        break;
    case CSCDPIN96PVB::LoopStart1:
        uiLoopLevel  = 1;
        uiStopOpcode = CSCDPIN96PVB::LoopEnd1;
        bEndFlag     = true;
        break;
    case CSCDPIN96PVB::LoopStart2:
        uiLoopLevel  = 2;
        uiStopOpcode = CSCDPIN96PVB::LoopEnd2;
        bEndFlag     = true;
        break;
    }

    CSCCP_VecFactory *pVecFactor = CSCCP_VecFactory::getInstance();
    UINT32 currOpCode = 0;
    if( bEndFlag ) {
 
        for( int i=0  ;iter != vecData.end(); iter++, i++) {
            currOpCode = (*iter)->getOpCode();
            if( uiStopOpcode == currOpCode ) {
                // VMC required an additional cycle
                // for LoopStart1 and LoopStart2
                CSCCP_VecRec *pVecRec =pVecFactor->createVec( currOpCode );
                pVecRec->insertVecData( *iter );
                vecRec.push_back( pVecRec );   

                ++iter;
                CSCCP_VecRec *pVecRec1 =pVecFactor->createVec( currOpCode );
                pVecRec1->insertVecData( *iter );
                vecRec.push_back( pVecRec1 );   
                break;
            }
            CSCCP_VecRec *pVecRec =pVecFactor->createVec( currOpCode );
            pVecRec->insertVecData( *iter );
            if( (i == 0 ) &&
                ((currOpCode == CSCDPIN96PVB::LoopStart1) ||(currOpCode == CSCDPIN96PVB::LoopStart2))
                ) {
                dynamic_cast<CSCCP_VecLoop*>(pVecRec)->setLoopLevel( uiLoopLevel );
                vecRec.push_back( pVecRec );

            } else if( (i != 0 ) &&
                ((currOpCode == CSCDPIN96PVB::LoopStart1) ||(currOpCode == CSCDPIN96PVB::LoopStart2))
                ) {

                switch( currOpCode ) {
                case CSCDPIN96PVB::LoopStart1:
                    dynamic_cast<CSCCP_VecLoop*>(pVecRec)->setLoopLevel( 1 );
                    break;
                case CSCDPIN96PVB::LoopStart2:
                    dynamic_cast<CSCCP_VecLoop*>(pVecRec)->setLoopLevel( 2 );
                    break;
                }

                std::vector<CSCCP_VecRec *> vecMyRec;
                chunkVector( vecData,
                             iter,
                             currOpCode,
                             vecMyRec );
                pVecRec->insertVecRec( vecMyRec ); 
                vecRec.push_back( pVecRec );

            }else {
            
                vecRec.push_back( pVecRec );
            }
        }
        if( iter == vecData.end() ) {
      CSCErrorWaveSchemeUnsupportedOpCode e("CSCDPIN96VecBlkTrnsp_RevC::chunkVector.");   
      e.setFormattedMessage(e.getFormat(), uiStopOpcode);
      THROW_FORMAT(e); 
            return false;
        }
    } else {
        // regular vector
        CSCCP_VecRec *pVecRec =pVecFactor->createVec( (*iter)->getOpCode() );
        pVecRec->insertVecData( *iter );
        if(opCode==CSCDPIN96PVB::ScanRpt&& ((*iter)->getScanWaveEngine())){
           CSCCP_VecScan *pVecScan=dynamic_cast<CSCCP_VecScan *>(pVecRec);
           readVecScanShiftDataBlock(pVecScan); 
        }
        vecRec.push_back( pVecRec );
    }
    return true;
}


bool CSCDPIN96VecBlkTrnsp_RevC::chunkVector( std::vector<CSCCP_VecData *>& vecData,
                                             std::vector<CSCCP_VecData *>::iterator &iter,
                                             csc::UINT32 opCode,
                                             std::vector<CSCCP_VecRec *>& vecRec )
{
    UINT32 uiLoopLevel  = 0;
    UINT32 uiStopOpcode = 0;
    bool   bEndFlag     = false;
    switch( opCode ) {
    case CSCDPIN96PVB::Inc:
    case CSCDPIN96PVB::Exit:
        break;
    case CSCDPIN96PVB::Return:
        // repeat
        break;
    case CSCDPIN96PVB::LoopStart1:
        uiLoopLevel  = 1;
        uiStopOpcode = CSCDPIN96PVB::LoopEnd1;
        bEndFlag     = true;
        break;
    case CSCDPIN96PVB::LoopStart2:
        uiLoopLevel  = 2;
        uiStopOpcode = CSCDPIN96PVB::LoopEnd2;
        bEndFlag     = true;
        break;
    }

    CSCCP_VecFactory *pVecFactor = CSCCP_VecFactory::getInstance();
    UINT32 currOpCode = 0;
    if( bEndFlag ) {
 
        for( int i=0  ;
             iter != vecData.end();
             iter++, i++) {
            currOpCode = (*iter)->getOpCode();
            if( uiStopOpcode == currOpCode ) {

                // VMC required an additional cycle
                // for LoopStart1 and LoopStart2
                CSCCP_VecRec *pVecRec =pVecFactor->createVec( currOpCode );
                pVecRec->insertVecData( *iter );
                vecRec.push_back( pVecRec );   

                ++iter;
                CSCCP_VecRec *pVecRec1 =pVecFactor->createVec( currOpCode );
                pVecRec1->insertVecData( *iter );
                vecRec.push_back( pVecRec1 );   
                break;
            }
            CSCCP_VecRec *pVecRec =pVecFactor->createVec( currOpCode );
            pVecRec->insertVecData( *iter );
            if( (i == 0 ) &&
                ((currOpCode == CSCDPIN96PVB::LoopStart1) ||(currOpCode == CSCDPIN96PVB::LoopStart2))
                ) {
                dynamic_cast<CSCCP_VecLoop*>(pVecRec)->setLoopLevel( uiLoopLevel );
                vecRec.push_back( pVecRec );

            } else if( (i != 0 ) &&
                ((currOpCode == CSCDPIN96PVB::LoopStart1) ||(currOpCode == CSCDPIN96PVB::LoopStart2))
                ) {

                switch( currOpCode ) {
                case CSCDPIN96PVB::LoopStart1:
                    dynamic_cast<CSCCP_VecLoop*>(pVecRec)->setLoopLevel( 1 );
                    break;
                case CSCDPIN96PVB::LoopStart2:
                    dynamic_cast<CSCCP_VecLoop*>(pVecRec)->setLoopLevel( 2 );
                    break;
                }

                std::vector<CSCCP_VecRec *> vecMyRec;
                chunkVector( vecData,
                             iter,
                             currOpCode,
                             vecMyRec );
                pVecRec->insertVecRec( vecMyRec ); 
                vecRec.push_back( pVecRec );

            }else {
            
                vecRec.push_back( pVecRec );
            }
        }
        if( iter == vecData.end() ) {
      CSCErrorWaveSchemeUnsupportedOpCode e("CSCDPIN96VecBlkTrnsp_RevC::chunkVector.");   
      e.setFormattedMessage(e.getFormat(), uiStopOpcode);
      THROW_FORMAT(e); 
            return false;
        }
    } else {
        // regular vector
        CSCCP_VecRec *pVecRec =pVecFactor->createVec( (*iter)->getOpCode() );
        pVecRec->insertVecData( *iter );
        vecRec.push_back( pVecRec );
    }
    return true;
}

bool CSCDPIN96VecBlkTrnsp_RevC::loadChannelMap(char *&arrChanMap, csc::UINT32 uiWidth,csc::UINT32 uiDepth)
{
  
  if( m_bVMC ) {

    //#define DEBUG_CHANNEL_MAP
#ifdef DEBUG_CHANNEL_MAP
	std::fstream fOut;
    char tempfileNameBuff[256];
    sprintf( tempfileNameBuff, "loadChannelMap_slot%d.txt", m_uiSlot );
    fOut.open( tempfileNameBuff, fstream::out );
    fOut << std::showbase << std::hex << std::endl;
#endif    
    
    bool fstatus  = false;
    UINT32 *pData = (UINT32*) arrChanMap;
    UINT32 addr   = A_VMC_SIGNAL_ID; //A_VMC_SIGNAL_ID
    UINT32 pageNum= dpin96::Page_MemCtrl_0;
    UINT32 i      = 0;
    for( i=0; i < 48; i++ ) {
      *pData  = (*pData | 0x1000 ) & 0xFFFFFFFF;
      fstatus = fstatus || (!writeReg( pageNum, addr, *pData));
#ifdef DEBUG_CHANNEL_MAP
      fOut << std::showbase << std::hex;
      fOut << pageNum << "\t" << addr << "\t" <<*pData << std::endl;
#endif
      addr +=4;
      pData++;
    }
    
    pageNum = dpin96::Page_MemCtrl_1;
    addr    = A_VMC_SIGNAL_ID;
    for( i= 48; i < 96; i++ ) {
      *pData  = (*pData | 0x1000 ) & 0xFFFFFFFF;
      fstatus = fstatus || (!writeReg( pageNum, addr, *pData));    
#ifdef DEBUG_CHANNEL_MAP
      fOut << std::showbase << std::hex;
      fOut << pageNum << "\t" << addr << "\t" <<*pData << std::endl;
#endif
      addr +=4;
      pData++;
      
    }
#ifdef DEBUG_CHANNEL_MAP    
    fOut.close();
#endif
  }

  return true;
}


namespace {
	int const PLD_MAP_OFFS  = 0x0500001; // Patload XLATE window is whole 5Meg window.
	int const PLD_MAP_DEST  = 0xB800000; // PatLoad destination is Both VMC's
	int const VMC_MAP_MASK  = 0x0ff0000; // VMC has a tight map of 32K, but use 64k as smallest.
	int const VMC_ADDR_MASK = 0x000ffff;
	int const PLD_ADDR_OFFS = 0x0500000; 
}

//**********************************************************************
//* This routine is used by diag software of DMA tarnsfer verification. 
//**********************************************************************
bool CSCDPIN96VecBlkTrnsp_RevC::loadDMADataParVector(csc::UINT32 unit,
													 csc::VecMemAddr startAddr, 
													 csc::UINT32 pvs_size,
													 unsigned char *buff)
{
    if (m_testerMode == csc::keOffline) {    
        // this operation is for online mode only.
        return false;
    }

	using namespace DMD_DPIN96::DMD;
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );

	// Setup VMC 0 or 1 for pattern load.
	unsigned int addrOffs(0);
    if(unit != 0) addrOffs = DPIN96_VMC::VMC_VLD_CSR_1 - DPIN96_VMC::VMC_VLD_CSR_0;

	reg.write((DPIN96_VMC::VMC_VLD_CSR_0 + addrOffs), dpin96::VMC_CSR_RESET);
	reg.write((DPIN96_VMC::VMC_VLC_CSR_0 + addrOffs), dpin96::VMC_CSR_RESET);
	reg.write((DPIN96_VMC::VMC_VLC_CSR_0 + addrOffs), dpin96::VMC_AUTO_FETCH_N_FLUSH);
	reg.write((DPIN96_VMC::VMC_VLD_CSR_0 + addrOffs), 0x080); // Enable CRC checking
	reg.write((DPIN96_VMC::VMC_VLD_PTR_0 + addrOffs), startAddr);
	reg.read(DPIN96_VMC::VMC_VLC_CSR_0 + addrOffs); // dummy read to wait VLD_PTR

	enum { DmaBlockSize = 64 * 1024 };
	for(unsigned int curPos(0); curPos < pvs_size; curPos += DmaBlockSize) {
		unsigned int rdSize(pvs_size - curPos);
		if (rdSize > DmaBlockSize)
			rdSize = DmaBlockSize;

		Cosmos::ConstArrayOfInt dmaArr((int*)(&buff[curPos]), rdSize/4, false);
		reg.dmaWrite((DPIN96_VMC::VMC_PVL_STREAM_0 + addrOffs), dmaArr);
	}
	return true;
}


csc::VecMemAddr CSCDPIN96VecBlkTrnsp_RevC::loadUODVectors(UINT32* pvsBuf,UINT32 startAddr, UINT32 pvsSize)
{
	using namespace DMD_DPIN96::DMD;
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus( m_dmdBus );

	// Setup XLATE Table 0 for PatternLoad broadcast to both VMC's
	reg.write(DPIN96_BI::BI_XLATE_MASK0, VMC_MAP_MASK);
	reg.write(DPIN96_BI::BI_XLATE_BASE0, PLD_MAP_OFFS);
	reg.write(DPIN96_BI::BI_XLATE_DEST0, PLD_MAP_DEST);

	bool doDma(Cosmos::EnvAccess::getInt("DPIN_DMA_PATLOAD", true)); // Dma enabled by default.
	if (dynamic_cast<Diamond::DmdRegisterBus*>(&m_dmdBus))
		doDma = false; // D10 system cannot use DMA, StarFabric thrashes when two instrument use DMA at same time.
	bool usedDma(doDma);
	for(int trys(0); trys < 2; ++trys) {
		// Setup VMC's for pattern load. Clears CRC checker.
		reg.write(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_VLD_CSR_0 & VMC_ADDR_MASK), dpin96::VMC_CSR_RESET);
		reg.write(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_VLC_CSR_0 & VMC_ADDR_MASK), dpin96::VMC_CSR_RESET);
		reg.write(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_VLC_CSR_0 & VMC_ADDR_MASK), dpin96::VMC_AUTO_FETCH_N_FLUSH);
		reg.write(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_VLD_PTR_0 & VMC_ADDR_MASK), startAddr);
		reg.read(DPIN96_VMC::VMC_VLC_CSR_0); // dummy read to wait VLD_PTR

		//- The following code mys be moved to PVS 
		reg.write(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_PVL_STREAM_0 & VMC_ADDR_MASK), 0x0); //PVS NOOP  
		reg.write(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_PVL_STREAM_0 & VMC_ADDR_MASK), 0x1); //PVS Reset
		reg.write(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_PVL_STREAM_0 & VMC_ADDR_MASK), 0x0); //PVS NOOP  

		if (doDma) { // Diamondx (Phoenix) system can do multi-thread DMA directly to 9656. use it.
			Cosmos::ConstArrayOfInt dmaArr((int*)pvsBuf, pvsSize, false);
			reg.dmaWrite(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_PVL_STREAM_0 & VMC_ADDR_MASK), dmaArr);
		}
		else { // D10 system. PIO is fastest method and is threadable.
			for(unsigned int i(0); i < pvsSize; ++i) 
				reg.write(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_PVL_STREAM_0 & VMC_ADDR_MASK), pvsBuf[i]);
		}
		reg.write(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_VLC_CSR_0 & VMC_ADDR_MASK), dpin96::VMC_FLUSH_NOW_VAL);
		waitCleanBIBuffer();

		unsigned int vld_csr0(reg.read(DPIN96_VMC::VMC_VLD_CSR_0));
		unsigned int vld_csr1(reg.read(DPIN96_VMC::VMC_VLD_CSR_1));
		bool failed(((vld_csr0 | vld_csr1) & 0x40000) != 0);
		if (failed) { // Do a dummy write to the BI_FW_REV=1 for a err Sync.
			// NOTE This is the same register registered to the test Register list used by busSmash.
			reg.write(DPIN96_BI::BI_FW_REV, 0x1);
		}
		if (trys > 0) {
			if (failed) std::cout<<"ERROR::PatternLoad CRC corruption detected";
			else        std::cout<<"WARN::PatternLoad CRC corruption recovered";
			std::cout<<" on "<<trys+1<<" try using PIO. ";
			if (usedDma) std::cout<<"First try used DMA. ";
			std::cout<<*m_pInstInfo;
			if (failed) std::cout<<" VLD_CSR0/1="<<std::hex<<vld_csr0<<"/"<<vld_csr1<<std::dec;
			std::cout<<std::endl;
			break; // Always break on second try.
		}
		else if (!failed) break; // first try passed.

		doDma = false; // Disable Dma and try again.
	}

    return startAddr + 0/*pvb_cnt*/;
}


csc::VecMemAddr CSCDPIN96VecBlkTrnsp_RevC::loadUODScanVectors(UINT32* svsBuf,UINT32 startAddr, UINT32 svsSize)
{
	using namespace DMD_DPIN96::DMD;
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus( m_dmdBus );

	// Setup XLATE Table 0 for PatternLoad broadcast to both VMC's
	reg.write(DPIN96_BI::BI_XLATE_MASK0, VMC_MAP_MASK);
	reg.write(DPIN96_BI::BI_XLATE_BASE0, PLD_MAP_OFFS);
	reg.write(DPIN96_BI::BI_XLATE_DEST0, PLD_MAP_DEST);

	bool doDma(Cosmos::EnvAccess::getInt("DPIN_DMA_PATLOAD", true)); // Dma enabled by default.
	if (dynamic_cast<Diamond::DmdRegisterBus*>(&m_dmdBus))
		doDma = false; // D10 system cannot use DMA, StarFabric thrashes when two instrument use DMA at same time.
	bool usedDma(doDma);
	for(int trys(0); trys < 2; ++trys) {
		// Setup VMC's for pattern load.
		reg.write(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_VLD_CSR_0 & VMC_ADDR_MASK), dpin96::VMC_CSR_RESET);
		reg.write(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_VLC_CSR_0 & VMC_ADDR_MASK), dpin96::VMC_CSR_RESET);
		reg.write(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_VLC_CSR_0 & VMC_ADDR_MASK), dpin96::VMC_AUTO_FETCH_N_FLUSH);
		reg.write(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_VLD_PTR_0 & VMC_ADDR_MASK), startAddr);
		reg.read(DPIN96_VMC::VMC_VLC_CSR_0); // dummy read to wait VLD_PTR

		//- The following code mys be moved to SVS 
		//IF WE DO THIS (RESET) THE SCAN POINTER INCREMENTS TO THE WRONG ADDRESS
		reg.write(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_SVL_STREAM_0 & VMC_ADDR_MASK), 0x0); //SVS NOOP  
		reg.write(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_SVL_STREAM_0 & VMC_ADDR_MASK), 0x1); //SVS Reset
		reg.write(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_SVL_STREAM_0 & VMC_ADDR_MASK), 0x0); //SVS NOOP  

		if (doDma) { // Diamondx (Phoenix) system can do multi-thread DMA directly to 9656. use it.
			Cosmos::ConstArrayOfInt dmaArr((int*)svsBuf, svsSize, false);
			reg.dmaWrite(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_SVL_STREAM_0 & VMC_ADDR_MASK), dmaArr);
		}
		else { 						// D10 system. PIO is fastest method and is threadable.
			for(unsigned int i(0); i < svsSize; ++i) 
				reg.write(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_SVL_STREAM_0 & VMC_ADDR_MASK), svsBuf[i]);
		}
		reg.write(PLD_ADDR_OFFS|(DPIN96_VMC::VMC_VLC_CSR_0 & VMC_ADDR_MASK), dpin96::VMC_FLUSH_NOW_VAL);
		waitCleanBIBuffer();

		unsigned int vld_csr0(reg.read(DPIN96_VMC::VMC_VLD_CSR_0));
		unsigned int vld_csr1(reg.read(DPIN96_VMC::VMC_VLD_CSR_1));
		bool failed(((vld_csr0 | vld_csr1) & 0x40000) != 0);
		if (failed) { // Do a dummy write to the BI_FW_REV=1 for a err Sync.
			// NOTE This is the same register registered to the test Register list used by busSmash.
			reg.write(DPIN96_BI::BI_FW_REV, 0x1);
		}
		if (trys > 0) {
			if (failed) std::cout<<"ERROR::ScanLoad CRC corruption detected";
			else        std::cout<<"WARN::ScanLoad CRC corruption recovered";
			std::cout<<" on "<<trys+1<<" try using PIO. ";
			if (usedDma) std::cout<<"First try used DMA. ";
			std::cout<<*m_pInstInfo;
			if (failed) std::cout<<" VLD_CSR0/1="<<std::hex<<vld_csr0<<"/"<<vld_csr1<<std::dec;
			std::cout<<std::endl;
			break; // Always break on second try.
		}
		else if (!failed) break; // first try passed.

		doDma = false; // Disable Dma and try again.
	}

    return startAddr + 0/*pvb_cnt*/;
}


bool CSCDPIN96VecBlkTrnsp_RevC::getFirmwareRev( csc::UINT32 mc_num, csc::UINT32 &major, 
                        csc::UINT32 &minor, csc::UINT32 &build )
{
  UINT32 regPage = getPageNum ( mc_num );
  UINT32 regData = 0;

  if( readReg( regPage, A_VMC_FW_REV, regData )== false ){
    return false;
  }

  if((regData == 0xFFFFFFFF) || (regData == 0xFFFFFF )){
    return false;
  }
  major = (regData >> 16) & 0xFF;
  minor = (regData >> 8 ) & 0xFF;
  build =  regData & 0xFF;
  return true;
}


void CSCDPIN96VecBlkTrnsp_RevC::setEnableDataCaptureMarker(
    const std::vector<csc::VecMemAddr>& startAddrList, 
                               const std::vector<csc::VecMemAddr>& endAddrList)
{

  std::vector<VecMemAddr>::const_iterator startIter;
  std::vector<VecMemAddr>::const_iterator endIter;

  if(!m_bVMC){
  UINT32 uiFC_Start = 0x1;
  UINT32 uiFC_End   = 0x1;
       for(startIter = startAddrList.begin(), endIter = endAddrList.begin();
           startIter != startAddrList.end();
           ++startIter, ++endIter ){

                writeControlData((UINT32)(*startIter), 0, 0, 0, 0, 0        , &uiFC_Start, 0, 0, 0, 0, 0, 0);
                writeControlData((UINT32)(*endIter),   0, 0, 0, 0, &uiFC_End, 0          , 0, 0, 0, 0, 0, 0);
       }

      // fix for firmware MC FPGA 1.1.4 to 1.1.8
      UINT32 uiCycTypeData = 0x1;
      for( startIter = startAddrList.begin(), endIter = endAddrList.begin();
           startIter != startAddrList.end();
           ++startIter, ++endIter ){
           for( UINT32 uiAddr = (UINT32) (*startIter); uiAddr <= (UINT32) (*endIter);
                uiAddr++ ){
                          writeControlData(uiAddr, 0, 0, 0, 0, 0, 0, 0, 0, &uiCycTypeData, 0, 0, 0);
           }
      }
  } 
  else{
      
    UINT32 uiStart = 0x1;
    UINT32 uiEnd   = 0x1;
    
    for(startIter = startAddrList.begin(), endIter = endAddrList.begin();
    startIter != startAddrList.end();
         ++startIter, ++endIter){
        setDC_Start( (UINT32) (*startIter), uiStart);
        setDC_End(   (UINT32) (*endIter),   uiEnd  );
    }
  }
}

void CSCDPIN96VecBlkTrnsp_RevC::setDataCaptureMarker( const std::vector<csc::VecMemAddr>& addrList, bool enable)
{

    std::vector<VecMemAddr>::const_iterator startIter;
    UINT32 uiStart, uiEnd;
    if ( enable ) {
        uiStart = 0x1;
        uiEnd = 0x1;
    }
    else {
        uiStart = 0x0;
        uiEnd = 0x0;
    }

    if(!m_bVMC){
        for(startIter = addrList.begin(); startIter != addrList.end(); ++startIter){
            writeControlData((UINT32)(*startIter), 0, 0, 0, 0, 0, &uiStart, 0, 0, 0, 0, 0, 0);
            writeControlData((UINT32)(*startIter), 0, 0, 0, 0, &uiEnd, 0, 0, 0, 0, 0, 0, 0);
        }

        if ( !enable ) return;
        // fix for firmware MC FPGA 1.1.4 to 1.1.8
        UINT32 uiCycTypeData = 0x1;
        for( startIter = addrList.begin(); startIter != addrList.end(); ++startIter ){
            UINT32 uiAddr = (UINT32) (*startIter);
            writeControlData(uiAddr, 0, 0, 0, 0, 0, 0, 0, 0, &uiCycTypeData, 0, 0, 0);
        }
    }
    else{
        for(startIter = addrList.begin(); startIter != addrList.end(); ++startIter){
                setDC_Start_End( (UINT32) (*startIter), uiStart, uiEnd);
        }
    }
}


void CSCDPIN96VecBlkTrnsp_RevC::setEnableDataCaptureMarker(
    const std::vector<csc::VecMemAddr>& startAddrList,
    const std::vector<csc::VecMemAddr>& endAddrList,
    const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
    const std::vector<CSC::DMD::CSCMatchCaptureMode> &matchCaptureModeList)
{
                                                                                                                                                 
  std::vector<VecMemAddr>::const_iterator startIter;
  std::vector<VecMemAddr>::const_iterator endIter;
  std::vector<CSC::DMD::CSCCaptureMode>::const_iterator modeIter;
  std::vector<CSC::DMD::CSCMatchCaptureMode>::const_iterator matchModeIter;
                                                                                                                                                 
  if(!m_bVMC){
  UINT32 uiFC_Start = 0x1;
  UINT32 uiFC_End   = 0x1;
       for(startIter = startAddrList.begin(), endIter = endAddrList.begin();
           startIter != startAddrList.end();
           ++startIter, ++endIter ){
                                                                                                                                                 
                writeControlData((UINT32)(*startIter), 0, 0, 0, 0, 0        , &uiFC_Start, 0, 0, 0, 0, 0, 0);
                writeControlData((UINT32)(*endIter),   0, 0, 0, 0, &uiFC_End, 0          , 0, 0, 0, 0, 0, 0);
       }
                                                                                                                                                 
      // fix for firmware MC FPGA 1.1.4 to 1.1.8
      UINT32 uiCycTypeData = 0x1;
      for( startIter = startAddrList.begin(), endIter = endAddrList.begin();
           startIter != startAddrList.end();
           ++startIter, ++endIter ){
           for( UINT32 uiAddr = (UINT32) (*startIter); uiAddr <= (UINT32) (*endIter);
                uiAddr++ ){
                          writeControlData(uiAddr, 0, 0, 0, 0, 0, 0, 0, 0, &uiCycTypeData, 0, 0, 0);
           }
      }
  }
  else{
                                                                                                                                                 
    CSC::DMD::CSCMatchCaptureMode matchMode = CSCInstrumentManager::getIMInstance()->getMatchCaptureMode();
                                                                                                                                                 
    for(startIter = startAddrList.begin(), endIter = endAddrList.begin(),
        modeIter = captureModeList.begin(), matchModeIter = matchCaptureModeList.begin();
         startIter != startAddrList.end();
         ++startIter, ++endIter, ++modeIter, ++matchModeIter ){

        if (matchMode == AS_DEFINED_IN_ADD) {
            setupDCMMarkerWithMatchMode( *matchModeIter, *modeIter, *startIter, *endIter, 1);
        } else {
            setupDCMMarkerWithMatchMode( matchMode, *modeIter, *startIter, *endIter, 1);
        }
    }
  }
}

void CSCDPIN96VecBlkTrnsp_RevC::setDisableDataCaptureMarker(
    const std::vector<csc::VecMemAddr>& startAddrList,
    const std::vector<csc::VecMemAddr>& endAddrList,
    const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
    const std::vector<CSC::DMD::CSCMatchCaptureMode> &matchCaptureModeList )
{
                                                                                                                                                 
  std::vector<VecMemAddr>::const_iterator startIter;
  std::vector<VecMemAddr>::const_iterator endIter;
  std::vector<CSC::DMD::CSCCaptureMode>::const_iterator modeIter;
  std::vector<CSC::DMD::CSCMatchCaptureMode>::const_iterator matchModeIter;
                                                                                                                                                 
  if(!m_bVMC){
  UINT32 uiFC_Start = 0x0;
  UINT32 uiFC_End   = 0x0;
       for(startIter = startAddrList.begin(), endIter = endAddrList.begin();
           startIter != startAddrList.end();
           ++startIter, ++endIter ){
                                                                                                                                                 
                writeControlData((UINT32)(*startIter), 0, 0, 0, 0, 0        , &uiFC_Start, 0, 0, 0, 0, 0, 0);
                writeControlData((UINT32)(*endIter),   0, 0, 0, 0, &uiFC_End, 0          , 0, 0, 0, 0, 0, 0);
       }
  }
  else{
       CSC::DMD::CSCMatchCaptureMode matchMode = CSCInstrumentManager::getIMInstance()->getMatchCaptureMode();
                                                                                                                                                 
       for(startIter = startAddrList.begin(), endIter = endAddrList.begin(),
           modeIter = captureModeList.begin(), matchModeIter = matchCaptureModeList.begin();
            startIter != startAddrList.end();
            ++startIter, ++endIter, ++modeIter, ++matchModeIter ){

           if (matchMode == AS_DEFINED_IN_ADD) {
               setupDCMMarkerWithMatchMode(*matchModeIter, *modeIter, *startIter, *endIter, 0);
           } else {
               setupDCMMarkerWithMatchMode(matchMode, *modeIter, *startIter, *endIter, 0);
           }
       }
  }
}

void CSCDPIN96VecBlkTrnsp_RevC::setDisableDataCaptureMarker(
    const std::vector<csc::VecMemAddr>& startAddrList,
    const std::vector<csc::VecMemAddr>& endAddrList)
{

  std::vector<VecMemAddr>::const_iterator startIter;
  std::vector<VecMemAddr>::const_iterator endIter;

  if(!m_bVMC){
  UINT32 uiFC_Start = 0x0;
  UINT32 uiFC_End   = 0x0;
       for(startIter = startAddrList.begin(), endIter = endAddrList.begin();
           startIter != startAddrList.end();
           ++startIter, ++endIter ){

                writeControlData((UINT32)(*startIter), 0, 0, 0, 0, 0        , &uiFC_Start, 0, 0, 0, 0, 0, 0);
                writeControlData((UINT32)(*endIter),   0, 0, 0, 0, &uiFC_End, 0          , 0, 0, 0, 0, 0, 0);
       }
  }
  else{
       UINT32 uiStart = 0x0;
       UINT32 uiEnd   = 0x0;

       for(startIter = startAddrList.begin(), endIter = endAddrList.begin();
            startIter != startAddrList.end(); 
            ++startIter, ++endIter){
           setDC_Start( (UINT32) (*startIter), uiStart);
           setDC_End(   (UINT32) (*endIter),   uiEnd  );
       }
  }
}


void CSCDPIN96VecBlkTrnsp_RevC::setVectorRunPtr( csc::UINT32 vecAddr )
{
  if( m_bVMC ) {
    UINT32 regData = vecAddr & M_VMC_PVC_RUN_PTR;
    writeReg( dpin96::Page_MemCtrl_All, A_VMC_PVC_RUN_PTR, regData);
  } 
}


void CSCDPIN96VecBlkTrnsp_RevC::set_vmc_vgen_csr(UINT32 data)
{
  data = data & M_VMC_VGEN_CSR;
  writeReg( dpin96::Page_MemCtrl_All, A_VMC_VGEN_CSR, data);
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_vmc_vgen_csr(csc::UINT32 mc_num )
{
  UINT32 data = 0x0;
  UINT32 regPage = getPageNum( mc_num );

  readReg( regPage, A_VMC_VGEN_CSR, data );
  data = data & M_VMC_VGEN_CSR;
  return data;
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_vmc_vgen_omnitag_count(csc::UINT32 mc_num)
{
  UINT32 data = 0x0;
  UINT32 regPage = getPageNum( mc_num );
  readReg( regPage, A_VMC_VGEN_TAGGED_COUNT_OMNI, data );
  data = data & M_VMC_VGEN_TAGGED_COUNT_OMNI;
  return data;
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_vmc_vgen_vmctag_count(csc::UINT32 mc_num)
{
  UINT32 data = 0x0;
  UINT32 regPage = getPageNum( mc_num );
  readReg( regPage, A_VMC_VGEN_TAGGED_COUNT_VMC, data );
  data = data & M_VMC_VGEN_TAGGED_COUNT_VMC;
  return data;
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_vmc_vgen_concurrent_count(csc::UINT32 mc_num)
{
  UINT32 data = 0x0;
  UINT32 regPage = getPageNum( mc_num );
  readReg( regPage, A_VMC_VGEN_CONCURRENT_COUNT, data );
  data = data & M_VMC_VGEN_CONCURRENT_COUNT;
  return data;
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_vmc_vgen_firsterror_count(csc::UINT32 mc_num)
{
  UINT32 data = 0x0;
  UINT32 regPage = getPageNum( mc_num );
  readReg( regPage, A_VMC_VGEN_CONCURRENT_ERR_VAL, data );
  data = data & M_VMC_VGEN_CONCURRENT_ERR_VAL;
  return data;
}

void CSCDPIN96VecBlkTrnsp_RevC::setCaptureStorePtr(csc::VecMemAddr  vecAddr )
{
  UINT32 regData = vecAddr & M_VMC_CSC_PTR;
  writeReg( dpin96::Page_MemCtrl_All, A_VMC_CSC_PTR, regData);
}

csc::VecMemAddr CSCDPIN96VecBlkTrnsp_RevC::getCaptureStorePtr( csc::UINT32 mc_num )
{
  UINT32 regPage = getPageNum( mc_num );
  UINT32 regData = 0;
  readReg( regPage, A_VMC_CSC_PTR, regData );
  regData = regData & M_VMC_CSC_PTR;
  return regData;
}

void CSCDPIN96VecBlkTrnsp_RevC::reset_capture_store_cache()
{

  UINT32 data = dpin96::VMC_CSR_RESET;
  writeReg( dpin96::Page_MemCtrl_All, A_VMC_CSC_CSR, data);

  // wait for reset
  CSCUtilImpl::DMD_wait(0.000004);

  writeReg( dpin96::Page_MemCtrl_All, A_VMC_CSC_CSR,
          dpin96::VMC_AUTO_FETCH_N_FLUSH );
}

void CSCDPIN96VecBlkTrnsp_RevC::flush_now_capture_store_cache()
{

    UINT32 statusData0 = 0, statusData1 = 0;

    // extra dummy read is required
    readReg( dpin96::Page_MemCtrl_0, A_VMC_CSC_CSR, statusData0 );
    writeReg( dpin96::Page_MemCtrl_All, A_VMC_CSC_CSR, dpin96::VMC_FLUSH_NOW_VAL );

    // poll until the dirty bits are clear
    int counter = 0;
    do
    {
        const UINT32 VMC_FLUSH_DIRTY_VAL = 0x03300000; // clctl_sm and dirty fields of the CLC_CSR register

        readReg( dpin96::Page_MemCtrl_0, A_VMC_CSC_CSR, statusData0 );
        readReg( dpin96::Page_MemCtrl_1, A_VMC_CSC_CSR, statusData1 );
        if ((statusData0 & VMC_FLUSH_DIRTY_VAL) == 0 && (statusData1 & VMC_FLUSH_DIRTY_VAL) == 0)
            break;
        CSCUtilImpl::DMD_wait(1.0e-4); // wait 10uS
    }
    while (++counter < 100);
    if( counter >= 100 ) 
    {
        CSCErrorHardwareFailureException e("flush_now_capture_store_cache() failure");
        e.setFormattedMessage(e.getFormat(), "VMC_VLC_CSR valid bit time out");
        THROW_FORMAT(e);
    }
}

void CSCDPIN96VecBlkTrnsp_RevC::dumpVMC_CGEN()
{
    UINT32 statusData = 0;
        UINT32 pageSel;

    std::cout << std::endl;
        int i,j;
        for ( j = 0; j < 2; ++j) {

            if (j) {
        pageSel = dpin96::Page_MemCtrl_1;
                std::cout << "pageSel dpin96::Page_MemCtrl_1 " << std::endl;
      }
            else {
              pageSel = dpin96::Page_MemCtrl_0;
                std::cout << "pageSel dpin96::Page_MemCtrl_0 " << std::endl;
            }

            //          dirty  valid reset  flash fetch now         flash fetch auto
            // 0000 0000 00dd  00vv  r000         00xx       1000      00xx
            readReg( pageSel, A_VMC_CSC_CSR, statusData);
            std::cout << std::hex <<"\tA_VMC_CSC_CSR = 0x" << statusData <<std::endl;

            //               dirty  reset init flush          endian  size
            // 0000 0000 0000 dddd      1110           0000  1n1s      ssss
            readReg( pageSel, A_VMC_CGEN_DES_CSR, statusData);
            std::cout << std::hex <<"\tA_VMC_CGEN_DES_CSR = 0x" << statusData <<std::endl;

            readReg( pageSel, A_VMC_DCM_DES_FILTER, statusData);
            std::cout << "\tA_VMC_DCM_DES_FILTER = 0x" << statusData <<std::endl;

            readReg( pageSel, A_VMC_DCM_DES_SEQNUM, statusData);
            std::cout << "\tA_VMC_DCM_DES_SEQNUM = 0x" << statusData <<std::endl;

            readReg( pageSel, A_VMC_CGEN_DES_SEQNUM, statusData);
            std::cout << std::hex <<"\tA_VMC_CGEN_DES_SEQNUM = 0x" << statusData <<std::endl;

            //        residual  context ctrl ctrl_channel enable_data data_channel
            // 0000 000r rrrr    1ccc       1ecc  cccc     1edd dddd
            for (i = 0 ; i < 4; ++i) {
                readReg( pageSel, A_VMC_CGEN_DES0 + i*8, statusData);
                std::cout << std::hex <<"\tA_VMC_CGEN_DES" << i << " = 0x" << statusData <<std::endl;
            }

            readReg( pageSel, A_VMC_CGEN_DES_COUNT, statusData);
            std::cout << std::hex <<"\tA_VMC_CGEN_DES_COUNT = 0x" << statusData  <<std::endl;

            for (i = 0 ; i < 4; ++i) {
                readReg( pageSel, A_VMC_CGEN_DES0_COUNT + i*8, statusData);
                std::cout << std::hex <<"\tA_VMC_CGEN_DES" << i << "_COUNT = 0x" << statusData  <<std::endl;
            }

            //   fifo         debug mode  s_reset h_reset      filter deser
            // ffff ffff ffff  dddd           rh..        ....     1fd.     ....
            readReg( pageSel, A_VMC_CGEN_CSR, statusData);
            std::cout << std::hex <<"\tA_VMC_CGEN_CSR = 0x" << statusData << std::endl;

            readReg( pageSel, A_VMC_CAPTURE_COUNT, statusData);
      std::cout << "\tA_VMC_CAPTURE_COUNT = 0x" << std::hex <<statusData << std::endl;

        readReg( pageSel, A_VMC_CAPTURE_COUNT_DC, statusData);
      std::cout << "\tA_VMC_CAPTURE_COUNT_DC = 0x" << statusData << std::endl;

            readReg( pageSel, A_VMC_CAPTURE_COUNT_FC, statusData);
      std::cout << "\tA_VMC_CAPTURE_COUNT_FC = 0x" << statusData <<std::endl;

      //==============BEGIN -  Added by Kui Gong ====================
      readReg( pageSel, A_VMC_CGEN_ARM_ADDR, statusData);
      std::cout << "\tA_VMC_CGEN_ARM_ADDR = 0x" << statusData <<std::endl;

      readReg( pageSel, A_VMC_CGEN_CAPTURE_LENGTH, statusData);
      std::cout << "\tA_VMC_CGEN_CAPTURE_LENGTH = 0x" << statusData <<std::endl;

      readReg( pageSel, A_VMC_CGEN_CYCLE_COUNT, statusData);
      std::cout << "\tA_VMC_CGEN_CYCLE_COUNT = 0x" << statusData <<std::endl;

      readReg( pageSel, A_VMC_CGEN_INPUT_FILTER_CSR, statusData);
      std::cout << "\tA_VMC_CGEN_INPUT_FILTER_CSR = 0x" << statusData <<std::endl;

      readReg( pageSel, A_VMC_CGEN_TRIGGER_COUNT, statusData);
      std::cout << "\tA_VMC_CGEN_TRIGGER_COUNT = 0x" << statusData <<std::endl;

      readReg( pageSel, A_VMC_CSC_PTR, statusData);
      std::cout << "\tA_VMC_CSC_PTR = 0x" << statusData <<std::endl;

      readReg( pageSel, A_VMC_DCM_CSR, statusData);
      std::cout << "\tA_VMC_DCM_CSR = 0x" << statusData <<std::endl;

      readReg( pageSel, A_VMC_DCM_HIT_COUNT, statusData);
      std::cout << "\tA_VMC_DCM_HIT_COUNT = 0x" << statusData <<std::endl;
      //================END - Added by Kui Gong =====================
    }


}


void CSCDPIN96VecBlkTrnsp_RevC::set_DCM_range_start( csc::UINT32 vecAddr )
{
    UINT32 data = vecAddr & M_VMC_DCM_RANGE_START;
    writeReg( dpin96::Page_MemCtrl_All, A_VMC_DCM_RANGE_START, data); 
}


void CSCDPIN96VecBlkTrnsp_RevC::set_DCM_range_start( csc::UINT32 vecAddr, csc::UINT32 mc_num )
{
  UINT32 regPage = getPageNum( mc_num );
  UINT32 data = vecAddr & M_VMC_DCM_RANGE_START;
  writeReg( regPage, A_VMC_DCM_RANGE_START, data); 
}


void CSCDPIN96VecBlkTrnsp_RevC::set_DCM_range_stop( csc::UINT32 vecAddr )
{
    if( vecAddr > m_VMsize )
        vecAddr = m_VMsize - 1;    
    UINT32 data = vecAddr & M_VMC_DCM_RANGE_STOP;
    writeReg( dpin96::Page_MemCtrl_All, A_VMC_DCM_RANGE_STOP, data); 
}

void CSCDPIN96VecBlkTrnsp_RevC::set_DCM_range_stop( csc::UINT32 vecAddr, csc::UINT32 mc_num )
{

    if( vecAddr > m_VMsize )
        vecAddr = m_VMsize - 1;    
 
    UINT32 regPage = getPageNum( mc_num );
    UINT32 data = vecAddr & M_VMC_DCM_RANGE_STOP;
    writeReg( regPage, A_VMC_DCM_RANGE_STOP, data); 
}


void CSCDPIN96VecBlkTrnsp_RevC::reset_vmc_dcm_csr()
{
  UINT32 data = 0x100000;
  writeReg( dpin96::Page_MemCtrl_All, A_VMC_DCM_CSR, data);
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_vmc_dcm_csr(csc::UINT32 mc_num)
{
  UINT32 data = 0x0;
  UINT32 regPage = getPageNum( mc_num );

  readReg( regPage, A_VMC_DCM_CSR, data );
  data = data & M_VMC_DCM_CSR;
  return data;
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_vmc_dcm_hit_count(csc::UINT32 mc_num)
{
  UINT32 data = 0x0;
  UINT32 regPage = getPageNum( mc_num );

  readReg( regPage, A_VMC_DCM_HIT_COUNT, data );
  data = data & M_VMC_DCM_HIT_COUNT;
  return data;
}

     
void CSCDPIN96VecBlkTrnsp_RevC::setScanRunPtr( csc::UINT32 scanPtr )
{
  UINT32 data = scanPtr & M_VMC_SCAN_RUN_PTR;
  writeReg( dpin96::Page_MemCtrl_All, A_VMC_SCAN_RUN_PTR, data);   
}

     
void  CSCDPIN96VecBlkTrnsp_RevC::setScanOffset( csc::UINT32 scanOffset )
{
  UINT32 data = scanOffset & M_VMC_SCAN_RUN_OFFSET;
  writeReg( dpin96::Page_MemCtrl_All, A_VMC_SCAN_RUN_OFFSET, data);   
}
     

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::getPageNum( csc::UINT32 mc_num )
{
  UINT32 regPage = dpin96::Page_MemCtrl_0;
  switch( mc_num ) {
  case 0:
    regPage = dpin96::Page_MemCtrl_0;
    break;
  case 1:
    regPage = dpin96::Page_MemCtrl_1;
    break;
  default:
    regPage = 0;
  }
  
  return regPage;
}

void CSCDPIN96VecBlkTrnsp_RevC::load_scan_id( UINT32 *pScanID0, UINT32 *pScanID1,
					      UINT32 scan_id_size , bool unload)
{
    bool fstatus = false;
    if( scan_id_size > S_VMC_SCAN_ID ) {
	std::cerr << "Error.. size excess " << std::endl;
    }

    UINT32 regPage = getPageNum( 0 );
    UINT32 *pTempData;
    UINT32 addr;
    for( UINT32 i=0; i < 2; i++ ) {
	regPage = getPageNum( i );
	if( i == 0 ) {
	    pTempData = pScanID0;
	} else {
	    pTempData = pScanID1;
	}
    
	addr = A_VMC_SCAN_ID;
	for( UINT32 j=0; j < S_VMC_SCAN_ID; j++ ) {
	    if(!unload) {
		//*pTempData = *pTempData & M_VMC_SCAN_ID;
		fstatus = fstatus ||(!writeReg( regPage, addr, *pTempData ));
	    }
	    else {
		if(*pTempData != 0) {
		    // clear it if it was not 0
		    fstatus = fstatus ||(!writeReg( regPage, addr, 0 ));
		}
	    }
	    if( j != S_VMC_SCAN_ID ) {
		pTempData++;
		addr += 4;
	    }
	} // for j   
    } // for i
}

void CSCDPIN96VecBlkTrnsp_RevC::load_scan_cfg_bus( UINT32 *pScanBus0, 
						   UINT32 *pScanBus1,
						   UINT32 scan_cfg_size)
{
  bool fstatus = false;
  if( scan_cfg_size > S_VMC_SCAN_CFG_BUS ) {
    std::cerr << "Error.. size excess " << std::endl;
  }

  // reset config bus
  const UINT32 RESET_CONFIG_BUS = 0x4000;
  writeReg( dpin96::Page_MemCtrl_All, A_VMC_VLD_CSR, RESET_CONFIG_BUS );

  UINT32 regPage = getPageNum( 0 );
  UINT32 *pTempData;
  UINT32 addr;
  //UINT32 scanCount = getScanBusCount(0);
  for( UINT32 i=0; i < 2; i++ ) {
    regPage = getPageNum( i );
    if( i == 0 ) {
      pTempData = pScanBus0;
    } else {
      pTempData = pScanBus1;
    }
    
    addr = A_VMC_SCAN_CFG_BUS;

    //write the real  number of chains, instead of  maximum
    //for( UINT32 j=0; j < S_VMC_SCAN_CFG_BUS; j++ ) {
    for (UINT32 j = 0; j < scan_cfg_size; j++) {
	//*pTempData = *pTempData & M_VMC_SCAN_CFG_BUS;
	fstatus = fstatus ||(!writeReg( regPage, addr, *pTempData ));
	if( j != S_VMC_SCAN_CFG_BUS ) {
	    pTempData++;
	    addr += 4;
	}
    } // for j   
  } // for i
}

void CSCDPIN96VecBlkTrnsp_RevC::setScanMode( csc::UINT32 uiData )
{
  UINT32 data = uiData & M_VMC_SCAN_CSR;
  writeReg( dpin96::Page_MemCtrl_All, A_VMC_SCAN_CSR, data); 
}


void CSCDPIN96VecBlkTrnsp_RevC::set_vmc_dcm_csr( csc::UINT32 uiData )
{
  UINT32 data = uiData & M_VMC_DCM_CSR;
  writeReg( dpin96::Page_MemCtrl_All, A_VMC_DCM_CSR, data);
}


void CSCDPIN96VecBlkTrnsp_RevC::set_vmc_dcm_csr_mode( UINT32 filterMode, 
                                                      UINT32 filterType )
{
    const UINT32 filter_wr_enable = 0x8000;
    UINT32 regData;

    filterType    = filterType & 0xf;
    filterMode    = (filterMode & 0x7 ) << 12;
    regData       =  filter_wr_enable | filterType | filterMode; 

    writeReg( dpin96::Page_MemCtrl_All, A_VMC_DCM_CSR, regData);
}
void CSCDPIN96VecBlkTrnsp_RevC::reset_cgen_csr()
{
    
  UINT32 data = dpin96::VMC_CSR_RESET;
  writeReg( dpin96::Page_MemCtrl_All, A_VMC_CGEN_CSR, data );
}


void CSCDPIN96VecBlkTrnsp_RevC::set_PVC_RUN_Base( csc::UINT32 value )
{
  UINT32 data = value;
  writeReg( dpin96::Page_MemCtrl_All, A_VMC_PVC_RUN_BASE, data);
}


void  CSCDPIN96VecBlkTrnsp_RevC::seVMC_Stat_Flg_Clr(csc::UINT32 value )
{
  UINT32 data = value & M_VMC_STAT_FLG_CLR;
  writeReg(  dpin96::Page_MemCtrl_All, A_VMC_STAT_FLG_CLR, data);    
}

void  CSCDPIN96VecBlkTrnsp_RevC::setVMC_Stat_Flg_Set( csc::UINT32 value )
{
  UINT32 data = value & M_VMC_STAT_FLG_SET;
  writeReg(  dpin96::Page_MemCtrl_All, A_VMC_STAT_FLG_SET, data);    
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::getVMC_Stat_Flg( csc::UINT32 mc_num )
{
  UINT32 data = 0x0;
  UINT32 regPage = getPageNum( mc_num );
  readReg(regPage, A_VMC_STAT_FLG, data);
  data = data & M_VMC_STAT_FLG;
  return data;
}

void CSCDPIN96VecBlkTrnsp_RevC::setVMC_Trig_Flg_En( csc::UINT32 value )
{
  // set value but unconditionally enable the VMC pattern generation of sequencer trigger flag 1 and 7 (frame)
  UINT32 data = (0x82 | value) & M_VMC_TRIG_FLG_EN;
  writeReg(  dpin96::Page_MemCtrl_All, A_VMC_TRIG_FLG_EN, data); 
}


// this api supports for VMC firmware only
// It reads, modify for both mc in same boards
void CSCDPIN96VecBlkTrnsp_RevC::setFC_Start( csc::VecMemAddr vecAddr, csc::UINT32 value )
{

  // D69
  value = value & 0x1;
  value = value << 5;
  UINT32 mc_num = 0;
  UINT32 regData= 0;
  readVectorMem_vmc( vecAddr, &regData,  keVMC_VEC_ACCESS_2, mc_num );
  regData = (regData & 0xFFFFFFDF  ) | value;
  writeVectorMem_vmc( vecAddr, regData,  keVMC_VEC_ACCESS_2, mc_num );

  mc_num = 1;
  regData= 0;
  readVectorMem_vmc( vecAddr, &regData,  keVMC_VEC_ACCESS_2, mc_num );
  regData = (regData & 0xFFFFFFDF) | value;
  writeVectorMem_vmc( vecAddr, regData,  keVMC_VEC_ACCESS_2, mc_num );
}


// this api supports for VMC firmware only
// It reads, modify for both mc in same boards
void CSCDPIN96VecBlkTrnsp_RevC::setFC_End( csc::VecMemAddr vecAddr, csc::UINT32 value )
{
  // D70
  value = value & 0x1;
  value = value << 6;
  UINT32 mc_num = 0;
  UINT32 regData;
  readVectorMem_vmc( vecAddr, &regData,  keVMC_VEC_ACCESS_2, mc_num );
  regData = (regData & 0xFFFFFFBF) | value;
  writeVectorMem_vmc( vecAddr, regData,  keVMC_VEC_ACCESS_2, mc_num );

  mc_num = 1;
  readVectorMem_vmc( vecAddr, &regData,  keVMC_VEC_ACCESS_2, mc_num );
  regData = (regData & 0xFFFFFFBF) | value;
  writeVectorMem_vmc( vecAddr, regData,  keVMC_VEC_ACCESS_2, mc_num );

}


// this api supports for VMC firmware only
// It reads, modify for both mc in same boards
void CSCDPIN96VecBlkTrnsp_RevC::setDC_Start( csc::VecMemAddr vecAddr, csc::UINT32 value )
{
  // D67
  value = value & 0x1;
  value = value << 3;
  UINT32 mc_num = 0;
  UINT32 regData = 0;
  readVectorMem_vmc( vecAddr, &regData,  keVMC_VEC_ACCESS_2, mc_num );
  regData = (regData & 0xFFFFFFF7) | value;
  writeVectorMem_vmc( vecAddr, regData,  keVMC_VEC_ACCESS_2, mc_num );

  mc_num  = 1;
  regData = 0;
  readVectorMem_vmc( vecAddr, &regData,  keVMC_VEC_ACCESS_2, mc_num );
  regData = (regData & 0xFFFFFFF7) | value;
  writeVectorMem_vmc( vecAddr, regData,  keVMC_VEC_ACCESS_2, mc_num );
}


// this api supports for VMC firmware only
// It reads, modify for both mc in same boards
void CSCDPIN96VecBlkTrnsp_RevC::setDC_End( csc::VecMemAddr vecAddr, csc::UINT32 value )
{
  // D68
  value = value & 0x1;
  value = value << 4;
  UINT32 mc_num = 0;
  UINT32 regData= 0;
  readVectorMem_vmc( vecAddr, &regData,  keVMC_VEC_ACCESS_2, mc_num );
  regData = (regData & 0xFFFFFFEF) | value;
  writeVectorMem_vmc( vecAddr, regData,  keVMC_VEC_ACCESS_2, mc_num );

  mc_num = 1;
  regData= 0;
  readVectorMem_vmc( vecAddr, &regData,  keVMC_VEC_ACCESS_2, mc_num );
  regData = (regData & 0xFFFFFFEF) | value;
  writeVectorMem_vmc( vecAddr, regData,  keVMC_VEC_ACCESS_2, mc_num );

}
//
// this is for UOD support to set DCStart/End in same addr.
void CSCDPIN96VecBlkTrnsp_RevC::setDC_Start_End( csc::VecMemAddr vecAddr, csc::UINT32 startValue, csc::UINT32 endValue )
{
  // D67
  startValue = startValue & 0x1;
  startValue = startValue << 3;
  // D68
  endValue = endValue & 0x1;
  endValue = endValue << 4;
 
  csc::UINT32 value = 0;
  value = startValue | endValue;
  UINT32 mc_num = 0;
  UINT32 regData = 0;
  readVectorMem_vmc( vecAddr, &regData,  keVMC_VEC_ACCESS_2, mc_num );
  regData = (regData & 0xFFFFFFE7) | value;
  writeVectorMem_vmc( vecAddr, regData,  keVMC_VEC_ACCESS_2, mc_num );

  mc_num  = 1;
  regData = 0;
  readVectorMem_vmc( vecAddr, &regData,  keVMC_VEC_ACCESS_2, mc_num );
  regData = (regData & 0xFFFFFFE7) | value;
  writeVectorMem_vmc( vecAddr, regData,  keVMC_VEC_ACCESS_2, mc_num );
}


csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::getTset( csc::VecMemAddr vecAddr, csc::UINT32 mc_num )
{
  // D15:8
  UINT32 regData;
  readVectorMem_vmc( vecAddr, &regData,  keVMC_VEC_ACCESS_0, mc_num );
  regData = (regData >> 8) & 0xff;
  return regData;
}


void CSCDPIN96VecBlkTrnsp_RevC::getTsetFset(csc::VecMemAddr vecAddr, csc::UINT32 mc_num,  csc::UINT32& uiTsetFset)
{
  UINT32 regData;
  readVectorMem_vmc( vecAddr, &regData,  keVMC_VEC_ACCESS_0, mc_num );
  uiTsetFset = regData & 0xffff;

}

// This api supports VMC firmare only
// It is designed for fast write of partial/(32bits) vector memory change
void CSCDPIN96VecBlkTrnsp_RevC::writeVectorMem_vmc( csc::VecMemAddr vecAddr, 
                            csc::UINT32 value, 
                            csc::UINT32 vecAccess, 
                            csc::UINT32 mc_num )
{
  UINT32 regPage =  getPageNum( mc_num );
  UINT32 regAddr =  0;
  UINT32 destAddr=  0;
  UINT32 regData =  0;
  switch( vecAccess ){
  case keVMC_VEC_ACCESS_0:
    destAddr = A_VMC_VLC_DIRECT_ACCESS_0;
    break;
  case keVMC_VEC_ACCESS_1:
    destAddr = A_VMC_VLC_DIRECT_ACCESS_1;
    break;
  case keVMC_VEC_ACCESS_2:
    destAddr = A_VMC_VLC_DIRECT_ACCESS_2;
    break;
  case keVMC_VEC_ACCESS_3:
    destAddr = A_VMC_VLC_DIRECT_ACCESS_3;
    break;
  case keVMC_VEC_ACCESS_4:
    destAddr = A_VMC_VLC_DIRECT_ACCESS_4;
    break;
  case keVMC_VEC_ACCESS_5:
    destAddr = A_VMC_VLC_DIRECT_ACCESS_5;
    break;
  case keVMC_VEC_ACCESS_6:
    destAddr = A_VMC_VLC_DIRECT_ACCESS_6;
    break;
  }

  using namespace DMD_DPIN96::DMD;
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  reg.write(BI_PAGE, regPage);

  // VMC_VLC_CSR
  regAddr = A_VMC_VLC_CSR;
  regData = dpin96::VMC_AUTO_FETCH_N_FLUSH;
  reg.write(regAddr, regData);
  
  // VMC_VLD_PTR
  regAddr = A_VMC_VLD_PTR;
  regData = vecAddr;
  reg.write(regAddr, regData);

  // dummy read is needed 
  bool flag  = false;
  int nCount = 0;
  UINT32 statusData =0;
  if (m_testerMode == csc::keOnline) {  // online mode only
  do {
    CSCUtilImpl::DMD_wait(0.000001);    
    statusData = reg.read(A_VMC_VLC_CSR);  

    statusData = statusData & 0x0f0000;
    // VMC_VLC_CSR valid bit checking
    if( statusData ) {
      flag = true;
    }   
    if( nCount > 16 ) {
      CSCErrorHardwareFailureException e("writeVectorMem_vmc failure");
      e.setFormattedMessage(e.getFormat(), "VMC_VLC_CSR valid bit time out");
      THROW_FORMAT(e);
    }
    nCount++;      
  } while( flag== false );
  }
  // write data into vector cache
  reg.write(destAddr, value);
  
  // no INC pointer necessary 
  //reg.write(A_VMC_VLC_CSR, dpin96::VMC_INC_PTR_VAL);
  
  // flush data to DRAM
  regAddr = A_VMC_VLC_CSR;
  regData = dpin96::VMC_FLUSH_NOW_VAL;
  reg.write(regAddr, regData);
  
  // dummy read is needed
  // wait for DRAM FLUSH operation
  nCount = 0;
  flag = false;
  UINT32 srcData=0;
  if (m_testerMode == csc::keOnline) {  // online mode only
  do {
    CSCUtilImpl::DMD_wait( 0.000001 );
    statusData = reg.read(A_VMC_VLC_CSR);  
    srcData=statusData;
    statusData = statusData & 0xf00000;
    // dirty bit validation
    if( statusData== 0 ) {
      flag = true;
    }   
    if( nCount > 16 ) {
      CSCErrorHardwareFailureException e("writeVectorMem_vmc failure");
      e.setFormattedMessage(e.getFormat(), "VMC_VLC_CSR dirty bit time out");
      THROW_FORMAT(e);
    }
    nCount++;      
  } while( flag== false );
  }

  CheckVMCLockup(regPage, srcData);

}

// This api supports VMC firmare only
// It is designed for fast read of partial/(32bits) vector memory
void  CSCDPIN96VecBlkTrnsp_RevC::readVectorMem_vmc( csc::VecMemAddr vecAddr, 
                            csc::UINT32 *pValue, 
                            csc::UINT32 vecAccess, 
                            csc::UINT32 mc_num)
{

  UINT32 regPage =  getPageNum( mc_num );
  UINT32 regAddr =  0;
  UINT32 destAddr=  0;
  UINT32 regData =  0;
  switch( vecAccess ){
  case   keVMC_VEC_ACCESS_0:
    destAddr = A_VMC_VLC_DIRECT_ACCESS_0;
    break;
  case keVMC_VEC_ACCESS_1:
    destAddr = A_VMC_VLC_DIRECT_ACCESS_1;
    break;
  case keVMC_VEC_ACCESS_2:
    destAddr = A_VMC_VLC_DIRECT_ACCESS_2;
    break;
  case keVMC_VEC_ACCESS_3:
    destAddr = A_VMC_VLC_DIRECT_ACCESS_3;
    break;
  case keVMC_VEC_ACCESS_4:
    destAddr = A_VMC_VLC_DIRECT_ACCESS_4;
    break;
  case keVMC_VEC_ACCESS_5:
    destAddr = A_VMC_VLC_DIRECT_ACCESS_5;
    break;
  case keVMC_VEC_ACCESS_6:
    destAddr = A_VMC_VLC_DIRECT_ACCESS_6;
    break;   
  }

  using namespace DMD_DPIN96::DMD;
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  reg.write(BI_PAGE, regPage);

  // VMC_VLC_CSR
  regAddr = A_VMC_VLC_CSR;
  regData = dpin96::VMC_AUTO_FETCH_N_FLUSH;
  reg.write(regAddr, regData);
  
  // VMC_VLD_PTR
  regAddr = A_VMC_VLD_PTR;
  regData = vecAddr;
  reg.write(regAddr, regData);

  // dummy read is needed 
  bool flag  = false;
  int nCount = 0;
  UINT32 statusData =0;
  UINT32 srcData=0;

  if (m_testerMode == csc::keOnline) {  // online mode only
  do {
    CSCUtilImpl::DMD_wait(0.000001);
    statusData = reg.read(A_VMC_VLC_CSR); 
    srcData=statusData;
    statusData = statusData & 0x0f0000;
    // VMC_VLC_CSR valid bit checking
    if( statusData ) {
      flag = true;
    }   
    if( nCount > 16 ) {
      CSCErrorHardwareFailureException e("readVectorMem_vmc failure");
      e.setFormattedMessage(e.getFormat(), "VMC_VLC_CSR valid bit time out");
      THROW_FORMAT(e);
    }
    nCount++;      
  } while( flag== false );
  }

  // read data from vector cache
  *pValue = reg.read(destAddr);  
  CheckVMCLockup(regPage, srcData);

}

inline
void CSCDPIN96VecBlkTrnsp_RevC::CheckVMCLockup(csc::UINT32 regPage, csc::UINT32& regData)
{
   if ((regData&dpin96::VMC_CSR_STATE_MASK)) {


        using namespace DMD_DPIN96::DMD;
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus( m_dmdBus );
        reg.write(BI_PAGE, regPage);
        regData = reg.read(A_VMC_VLC_CSR);
        if (regData&dpin96::VMC_CSR_STATE_MASK)
        {
            // lockup happen 
            // display message 
            char msg[80];
            sprintf(msg, "VMC_%u : VMC lockup detected", m_uiSlot);

            std::cout << msg<< std::endl;
            // first try to set the reset bit
            //regData |= 0x00008000; // set reset bit 
            regData |= dpin96::VMC_CSR_RESET;
            reg.write(A_VMC_VLC_CSR, regData);

            // Check again
            regData = reg.read(A_VMC_VLC_CSR);
            if (regData&dpin96::VMC_CSR_STATE_MASK) {
                regData = reg.read(A_VMC_VLC_CSR);
                if (regData&dpin96::VMC_CSR_STATE_MASK) {
                    // throw an exception
                    sprintf(msg, "VMC_%u : VMC is in lockup State", m_uiSlot);
                    std::cout << msg <<std::endl;
                      CSCErrorHardwareFailureException e("VMC Lockup");
                      e.setFormattedMessage(e.getFormat(), msg);
                      THROW_FORMAT(e);
                      return;


                }              

            }
            // reset clear the lockup condition
            sprintf(msg, "VMC_%u : VMC reset. VMC lock up has been cleared ... ", m_uiSlot);
            std::cout << msg<< std::endl;


        }
    }
}

inline
bool CSCDPIN96VecBlkTrnsp_RevC::IsVMCIdle(csc::UINT32 regPage, csc::UINT32& regData)
{

    //std::cout << "Inside CSCDPIN96VecBlkTrnsp_RevC::IsVMCIdle" << std::endl;
 
    //if ((regData&0x03000000)==0x0) {
    readReg( regPage, A_VMC_VLC_CSR, regData);
    if (regData&dpin96::VMC_CSR_STATE_MASK) {
        return false;
    }
    else
    {
        return true;
    }
  
}

void CSCDPIN96VecBlkTrnsp_RevC::VMCLockupChecking(csc::UINT32 mc_num)
{
    csc::UINT32 regPage=getPageNum(mc_num);

    csc::UINT32 regData;
    readReg( regPage, A_VMC_VLC_CSR, regData);

    CheckVMCLockup(regPage, regData);

}

void CSCDPIN96VecBlkTrnsp_RevC::hard_reset_cgen_csr()
{
    if(m_bVMC){ // only for new VMC
        UINT32 data = 0x4000;
        writeReg( dpin96::Page_MemCtrl_All, A_VMC_CGEN_CSR, data );
    }
}


void CSCDPIN96VecBlkTrnsp_RevC::enable_enhanced_dcm_filter()
{
    UINT32 data = 0;
    readReg(dpin96::Page_MemCtrl_0, A_VMC_CGEN_CSR, data);
    data = data | CGEN_CSR_EH_FILTER |  CGEN_CSR_WR_EN0; 
    writeReg( dpin96::Page_MemCtrl_All, A_VMC_CGEN_CSR, data );
}

void CSCDPIN96VecBlkTrnsp_RevC::set_dcm_capture_attribute(csc::UINT32 ctrlBit, int mc_num)
{
    UINT32 addr = A_VMC_CGEN_INPUT_FILTER_CSR;
    UINT32 data, storeMode;
    if (m_bVMC) {
        switch (mc_num) {
        case 1:
                readReg(dpin96::Page_MemCtrl_0, addr, data);
                storeMode = (data >> 20) & 0x3;
                data = (((0x8 | storeMode) << 4) | ctrlBit) << 16;
                writeReg(dpin96::Page_MemCtrl_0, addr, data);
                break;
        case 2:
                readReg(dpin96::Page_MemCtrl_1, addr, data);
                storeMode = (data >> 20) & 0x3;
                data = (((0x8 | storeMode) << 4) | ctrlBit) << 16;
                writeReg(dpin96::Page_MemCtrl_1, addr, data);
                break;  
        case 3:
        default:
                readReg(dpin96::Page_MemCtrl_0, addr, data);
                storeMode = (data >> 20) & 0x3;
                data = (((0x8 | storeMode) << 4) | ctrlBit) << 16;
                writeReg(dpin96::Page_MemCtrl_All, addr, data);
                break;
        }
    }
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_dcm_capture_attribute(int mc_num)
{
    UINT32 addr = A_VMC_CGEN_INPUT_FILTER_CSR;
    UINT32 data, ctrlBit = 0;
    if (m_bVMC) {
        switch  ( mc_num ) {
        case 1:
        case 3: 
        default:
                readReg(dpin96::Page_MemCtrl_0, addr, data);
                break;
        case 2:
                readReg(dpin96::Page_MemCtrl_1, addr, data);
                break;
        }
        
        ctrlBit = (data >> 16) & 0x7;
    }
    return ctrlBit;
}


void CSCDPIN96VecBlkTrnsp_RevC::set_dcm_arm_ctrl(csc::UINT32 ctrlBit)
{
    UINT32 addr = A_VMC_CGEN_INPUT_FILTER_CSR;
    UINT32 data, trigCtrlBit;
    if (m_bVMC) {
        readReg(dpin96::Page_MemCtrl_0, addr, data);
        trigCtrlBit = (data >> 4) & 0x7;
        data =  ((0x8 | trigCtrlBit) << 4) | ctrlBit ; 
        writeReg(dpin96::Page_MemCtrl_0, addr, data);

        readReg(dpin96::Page_MemCtrl_1, addr, data);
        trigCtrlBit = (data >> 4) & 0x7;
        data =  ((0x8 | trigCtrlBit) << 4) | ctrlBit ;
        writeReg(dpin96::Page_MemCtrl_1, addr, data);
    }
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_dcm_arm_ctrl()
{
    UINT32 addr = A_VMC_CGEN_INPUT_FILTER_CSR;
    UINT32 data, ctrlBit = 0;
    if (m_bVMC) {
        readReg(dpin96::Page_MemCtrl_0, addr, data);
        ctrlBit = data & 0x7;
    }
    return ctrlBit;
}


void CSCDPIN96VecBlkTrnsp_RevC::set_dcm_trig_ctrl(csc::UINT32 ctrlBit)
{
    UINT32 addr = A_VMC_CGEN_INPUT_FILTER_CSR;
    UINT32 data, armCtrlBit;
    if (m_bVMC) {
        readReg(dpin96::Page_MemCtrl_0, addr, data);
        armCtrlBit = data & 0x7;
        data =  ((0x8 | ctrlBit) << 4) | armCtrlBit ; 
        writeReg(dpin96::Page_MemCtrl_0, addr, data);

        readReg(dpin96::Page_MemCtrl_1, addr, data);
        armCtrlBit = data & 0x7;
        data =  ((0x8 | ctrlBit) << 4) | armCtrlBit ;
        writeReg(dpin96::Page_MemCtrl_1, addr, data);
    }
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_dcm_trig_ctrl()
{
    UINT32 addr = A_VMC_CGEN_INPUT_FILTER_CSR;
    UINT32 data, ctrlBit = 0;
    if (m_bVMC) {
        readReg(dpin96::Page_MemCtrl_0, addr, data);
        ctrlBit = (data >> 4) & 0x7;
    }
    return ctrlBit;
}

void CSCDPIN96VecBlkTrnsp_RevC::reset_dcm_arm_trig()
{
    UINT32 addr = A_VMC_CGEN_INPUT_FILTER_CSR;
    UINT32 data;
    if (m_bVMC) {
        data = 0x91; // arm & trigger always
        writeReg(dpin96::Page_MemCtrl_All, addr, data);
    }
}

void CSCDPIN96VecBlkTrnsp_RevC::set_dcm_stop_counter(csc::UINT32 stopCounter)
{
    UINT32 addr = A_VMC_CGEN_CAPTURE_LENGTH;
    UINT32 data = stopCounter;
    if (m_bVMC) {
        writeReg(dpin96::Page_MemCtrl_All, addr, data);
    }
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_dcm_stop_counter()
{
    csc::UINT32 stopCounter = 0;
    UINT32 addr = A_VMC_CGEN_CAPTURE_LENGTH;
    UINT32 data = 0;
    if (m_bVMC) {
        readReg(dpin96::Page_MemCtrl_0, addr, data);
    }
    stopCounter = data;
    return stopCounter;
}

void CSCDPIN96VecBlkTrnsp_RevC::enable_dcm_stop_counter()
{
    UINT32 addr = A_VMC_CGEN_INPUT_FILTER_CSR;
    UINT32 data, context;
    if (m_bVMC) {
        readReg(dpin96::Page_MemCtrl_0, addr, data);
        context = (data >> 16) & 0x7;
        data = (0x90 | context) << 16;
        writeReg(dpin96::Page_MemCtrl_0, addr, data);  

        readReg(dpin96::Page_MemCtrl_1, addr, data);
        context = (data >> 16) & 0x7;
        data = (0x90 | context) << 16;
        writeReg(dpin96::Page_MemCtrl_1, addr, data);
    }
}

void CSCDPIN96VecBlkTrnsp_RevC::disable_dcm_stop_counter()
{
    UINT32 addr = A_VMC_CGEN_INPUT_FILTER_CSR;
    UINT32 data, context;
    if (m_bVMC) {
        readReg(dpin96::Page_MemCtrl_0, addr, data);
        context = (data >> 16) & 0x7;
        data = (0x80 | context) << 16;  
        writeReg(dpin96::Page_MemCtrl_0, addr, data);

        readReg(dpin96::Page_MemCtrl_1, addr, data);
        context = (data >> 16) & 0x7;
        data = (0x80 | context) << 16;
        writeReg(dpin96::Page_MemCtrl_1, addr, data);
    }
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_dcm_stop_counter_status()
{
    UINT32 addr = A_VMC_CGEN_INPUT_FILTER_CSR;
    UINT32 data = 0;
    if (m_bVMC) {
        readReg(dpin96::Page_MemCtrl_0, addr, data);
        data = (data >> 20) & 0x3;  
    }
    return data;
}

void CSCDPIN96VecBlkTrnsp_RevC::set_dcm_arm_addr(unsigned long long vMemAddr)
{
    UINT32 addr = A_VMC_CGEN_ARM_ADDR;
    UINT32 data = vMemAddr;
    if (m_bVMC) {
        writeReg(dpin96::Page_MemCtrl_All, addr, data);
    }
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_dcm_arm_addr()
{
    UINT32 addr = A_VMC_CGEN_ARM_ADDR;
    UINT32 data;
    if (m_bVMC) {
        readReg(dpin96::Page_MemCtrl_0, addr, data);
    }
    return data;
}

void CSCDPIN96VecBlkTrnsp_RevC::set_dcm_trig_cycle(csc::UINT32 cycle)
{
    UINT32 addr = A_VMC_CGEN_TRIGGER_COUNT;
    UINT32 data = cycle;
    if (m_bVMC) {
        writeReg(dpin96::Page_MemCtrl_All, addr, data);
    }
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_dcm_trig_cycle()
{
    UINT32 addr = A_VMC_CGEN_TRIGGER_COUNT;
    UINT32 data = 0;
    if (m_bVMC) {
        readReg(dpin96::Page_MemCtrl_0, addr, data);
    }
    return data;
}

void CSCDPIN96VecBlkTrnsp_RevC::set_dcm_qualify_mode(csc::UINT32 mode)
{
    UINT32 addr = A_VMC_CGEN_INPUT_FILTER_CSR;
    UINT32 data;
    if (m_bVMC) {
        readReg(dpin96::Page_MemCtrl_0, addr, data);
        data = (0x80 | mode) << 8;  
        writeReg(dpin96::Page_MemCtrl_0, addr, data);

        readReg(dpin96::Page_MemCtrl_1, addr, data);
        data = (0x80 | mode) << 8;
        writeReg(dpin96::Page_MemCtrl_1, addr, data);
    }
}


void CSCDPIN96VecBlkTrnsp_RevC::setupDCMMarkerWithMatchMode(
    CSCMatchCaptureMode matchMode,
    CSCCaptureMode captureMode,
    UINT32 startAddr,
    UINT32 endAddr,
    UINT32 value)
{
    std::map<csc::VecMemAddr, csc::UINT32> matchLoops;
    std::map<csc::VecMemAddr, csc::UINT32>::iterator matchIter;
    CSCInstrumentManager::getIMInstance()->getMatchLoopsVmem(matchLoops);
    if (matchMode != CAPTURE_ONLY_MATCH_CYCLES)  {
        if (captureMode == CSC::DMD::CAPTURE_ALL) {
            setDC_Start(startAddr,value);
            setDC_End(endAddr,value);
        } else if (captureMode == CSC::DMD::CAPTURE_FAILS) {
            setFC_Start(startAddr,value);
            setFC_End(endAddr,value);
        }
    } else { // only capture match cycles
        for (matchIter = matchLoops.begin(); matchIter != matchLoops.end(); ++matchIter) {
            if ( (matchIter->first > startAddr) && (matchIter->first < endAddr) ) { // has match loops
                if (captureMode == CSC::DMD::CAPTURE_ALL) {
                    setDC_Start(matchIter->first, value);
                    setDC_End(matchIter->first, value);
                } else if (captureMode == CSC::DMD::CAPTURE_FAILS) {
                    setFC_Start(matchIter->first, value);
                    setFC_End(matchIter->first, value);
                }
            }
        }
    }
    if (matchMode == NEVER_CAPTURE) {
        for (matchIter = matchLoops.begin(); matchIter != matchLoops.end(); ++matchIter) {
            if ( (matchIter->first > startAddr) && (matchIter->first < endAddr) ) { // has match loops
                if (captureMode == CSC::DMD::CAPTURE_ALL) {
                    setDC_End(matchIter->first - 1, value);
                    setDC_Start(matchIter->first + 1, value);
                } else if (captureMode == CSC::DMD::CAPTURE_FAILS) {
                    setFC_End(matchIter->first - 1, value);
                    setFC_Start(matchIter->first + 1, value);
                }
            }
        }
    }
}

void CSCDPIN96VecBlkTrnsp_RevC::resetDeserializer()
{

    disableDeserializers();

    // CGEN_CSR mode + enable_des_mode
    writeReg( dpin96::Page_MemCtrl_All, 
              A_VMC_CGEN_CSR, 
              CGEN_CSR_WR_EN0 | CGEN_CSR_EH_FILTER | CGEN_CSR_USE_DES );

    UINT32 regAddr = A_VMC_CGEN_DES0;
    // from DES0 to DES3
    for( int i=0; i < 4; i++ ) {
      // disable all ctrl and data channel
        writeReg( dpin96::Page_MemCtrl_All, 
                  regAddr, 
                  (DES_DATA_CHAN_WR_EN | DES_CTRL_CHAN_WR_EN ) 
                );
        regAddr= regAddr + 8;
    }

    //writeReg( dpin96::Page_MemCtrl_All, A_VMC_DCM_DES_FILTER, 0x0 );

    writeReg( dpin96::Page_MemCtrl_All, A_VMC_CGEN_CSR, 0xE0 );

    writeReg( dpin96::Page_MemCtrl_All, A_VMC_CGEN_INPUT_FILTER_CSR, 0x808291 );

    //  DES glbl reset ( des_init ) 
    writeReg( dpin96::Page_MemCtrl_All, A_VMC_CGEN_DES_CSR, DES_CSR_RESET );
    //writeReg( dpin96::Page_MemCtrl_All, A_VMC_CGEN_DES_CSR, 0xE000 );

}

void CSCDPIN96VecBlkTrnsp_RevC::configDeserializer( unsigned int wordSize, 
                                                    bool endianMode, 
                                                    unsigned int* arrDESSignal)
{
    UINT32 regData;


    int ii = 0;
    UINT32 regAddr;

    // setup VMC0 Data Channel
    for( ii =0, regAddr = A_VMC_CGEN_DES0; ii < 4 ; ii++ ){
        regData = 0x0;
        if(arrDESSignal[ii] <= dpin96::IC_VPM_IO_CHAN_NUM ) {

            regData = arrDESSignal[ii] & DES_DATA_CHAN_MASK;
            regData = regData | DES_DATA_CHAN_WR_EN | DES_DATA_CHAN_EN;

            regData = regData | DES_CNTX_MOD_EN | (0x1 << 16);   // context mode =>cyc cnt
        } else {

            regData = DES_DATA_CHAN_WR_EN;
        }
        writeReg( dpin96::Page_MemCtrl_0, regAddr, regData );
        regAddr = regAddr + 0x8;
    }

    // setup VMC1 Data Channel
    for( ii =4, regAddr = A_VMC_CGEN_DES0; ii < 8 ; ii++ ){
        regData = 0x0;
        if(arrDESSignal[ii] <= dpin96::IC_VPM_IO_CHAN_NUM ) {

            regData = (arrDESSignal[ii] - 48 ) & DES_DATA_CHAN_MASK;
            regData = regData | DES_DATA_CHAN_WR_EN | DES_DATA_CHAN_EN;

            regData = regData | DES_CNTX_MOD_EN | (0x1<< 16);   // context mode =>cyc cnt
        } else {

            regData = DES_DATA_CHAN_WR_EN;
        }
        writeReg( dpin96::Page_MemCtrl_1, regAddr, regData );
        regAddr = regAddr + 0x8;
    }

    regData = (endianMode << 6 ) & DES_CSR_ENDIAN_MASK;
    wordSize--;
    regData = regData | (wordSize & DES_CSR_WORDSIZE_MASK );
    regData = regData | DES_CSR_ENDIAN_EN | DES_CSR_WORDSIZE_EN; 
    writeReg( dpin96::Page_MemCtrl_All, A_VMC_CGEN_DES_CSR, regData );


    writeReg( dpin96::Page_MemCtrl_All, A_VMC_CGEN_DES_CSR, DES_CSR_INIT );
}


void CSCDPIN96VecBlkTrnsp_RevC::setupFrameSignal(unsigned int* arrDESFrameSignal)
{
    UINT32 regData;
    UINT32 regAddr;

    int ii;

    // setup VMC0 CTRL Channel
    for( ii =0, regAddr = A_VMC_CGEN_DES0; ii < 4 ; ii++ ){
        regData = 0x0;
        if(arrDESFrameSignal[ii] <= dpin96::IC_VPM_IO_CHAN_NUM ) {

            regData = (arrDESFrameSignal[ii] << 8 )  & DES_CTRL_CHAN_MASK;
            regData = regData | DES_CTRL_CHAN_WR_EN | DES_CTRL_CHAN_EN;
        } else {

            regData = DES_CTRL_CHAN_WR_EN;
        }
        writeReg( dpin96::Page_MemCtrl_0, regAddr, regData );
        regAddr = regAddr + 0x8;
    }

    // setup VMC1 CTRL Channel
    for( ii =4, regAddr = A_VMC_CGEN_DES0; ii < 8 ; ii++ ){
        regData = 0x0;
        if(arrDESFrameSignal[ii] <= dpin96::IC_VPM_IO_CHAN_NUM ) {

            regData = ((arrDESFrameSignal[ii] - 48) << 8 ) & DES_CTRL_CHAN_MASK;
            regData = regData | DES_CTRL_CHAN_WR_EN | DES_CTRL_CHAN_EN;
        } else {

            regData = DES_CTRL_CHAN_WR_EN;
        }
        writeReg( dpin96::Page_MemCtrl_1, regAddr, regData );
        regAddr = regAddr + 0x8;
    }

    writeReg( dpin96::Page_MemCtrl_All, A_VMC_CGEN_DES_CSR, DES_CSR_INIT );
}


void CSCDPIN96VecBlkTrnsp_RevC::disableDeserializers()
{
    //bool fstatus  = false;
    UINT32 regData;
    UINT32 regAddr;

    regAddr = A_VMC_CGEN_CSR;
    /*fstatus =*/ readReg( dpin96::Page_MemCtrl_0, regAddr, regData );
    //regData = regData & 0xFFFDF;
    regData = (regData & 0xDF) | 0x80;
    writeReg( dpin96::Page_MemCtrl_All, regAddr, regData );

    //Reset, init and flush to deserializer
    regAddr = A_VMC_CGEN_DES_CSR;
    /*fstatus =*/ readReg( dpin96::Page_MemCtrl_0, regAddr, regData );
    regData = regData | 0xE000;
    writeReg( dpin96::Page_MemCtrl_All, regAddr, regData );
   
    regAddr = A_VMC_CGEN_DES0;
    // from DES0 to DES3
    for( int i=0; i < 4; i++ ) {
      // disable all ctrl and data channel
        writeReg( dpin96::Page_MemCtrl_All, regAddr, 0x8080 );
        regAddr= regAddr + 8;
    }

    // disalbe output filter
    writeReg( dpin96::Page_MemCtrl_All, A_VMC_DCM_DES_FILTER, 0x0 );

}

void CSCDPIN96VecBlkTrnsp_RevC::enableDeserializerMode()
{
    //UINT32 data = CGEN_CSR_WR_EN0 | CGEN_CSR_USE_DES | CGEN_CSR_EH_FILTER;
    //writeReg( dpin96::Page_MemCtrl_All, A_VMC_CGEN_CSR, data );

    // quick test need to change func name
    //writeReg( dpin96::Page_MemCtrl_All, A_VMC_CGEN_DES_CSR, DES_CSR_RESET );
}


void 
CSCDPIN96VecBlkTrnsp_RevC::setDESOutputFilter( UINT32 mc_num, std::vector<UINT32> vecDesNum )
{
    std::vector<UINT32 >::const_iterator iter;

    UINT32 regPage = getPageNum( mc_num );
    UINT32 regData = 0;
    for( iter =  vecDesNum.begin(), regData = 0;
         iter != vecDesNum.end();
         ++iter   ) {
        if( mc_num == 0 ) {
            if( *iter > DES_NUM_PER_VMC ) {
                CSCErrorDPIN96DCMXferSetup e("Deserializer setup");
                e.setFormattedMessage(e.getFormat(), "");
                THROW_FORMAT(e);
            }
            regData = regData | ( 0x1 << (*iter) );

        } else {

            if( (*iter > (DES_NUM_PER_BOARD -1 ) )  || (*iter < DES_NUM_PER_VMC ) )  {
                CSCErrorDPIN96DCMXferSetup e("Seserailizer setup");
                e.setFormattedMessage(e.getFormat(), "");
                THROW_FORMAT(e);
            }

            regData = regData | ( 0x1 << ((*iter) - DES_NUM_PER_VMC ) );
        }

    } 

    writeReg( regPage , A_VMC_DCM_DES_FILTER, regData );
}


void CSCDPIN96VecBlkTrnsp_RevC::setDESSeqNum( bool enableFlag, UINT32 seqNum)
{
    UINT32 regData = 0x0;
    if( enableFlag ) {
        regData = DES_SEQNUM_EN;
    }
    regData = regData | ( seqNum & DES_SEQNUM_MASK );
    writeReg( dpin96::Page_MemCtrl_All, A_VMC_DCM_DES_SEQNUM, regData );
}


void CSCDPIN96VecBlkTrnsp_RevC::des_flush_now_cache(bool bVMC0, bool bVMC1)
{
    UINT32 regData;

    const int MAX_FLUSH_NUM = 8;
    int   i = 0;

    // des_glbl_flush
    writeReg( dpin96::Page_MemCtrl_All , A_VMC_CGEN_DES_CSR,  0x2000);
    if( bVMC0 ) {
        for( i=0; i < MAX_FLUSH_NUM; i++ ) {
            readReg( dpin96::Page_MemCtrl_0 , A_VMC_CGEN_DES_CSR,  regData );
            if( (regData & 0xf0000) == 0x0 ) {
                break;
            } 
        }    
        if ( i >= MAX_FLUSH_NUM ) {
            std::cerr << "Error: DES VMC0 flush error" << std::endl;
        }
    }

    if( bVMC1 ) {
        for( i=0; i < MAX_FLUSH_NUM; i++ ) {
            readReg( dpin96::Page_MemCtrl_1 , A_VMC_CGEN_DES_CSR,  regData );
            if( (regData & 0xf0000) == 0x0 ) {
                break;
            } 
        }    
        if ( i >= MAX_FLUSH_NUM ) {
            std::cerr << "Error: DES VMC1 flush error" << std::endl;
        }
    }


    // disable run mode
    writeReg( dpin96::Page_MemCtrl_All , A_VMC_VGEN_CSR,  0x80 );

    // flush capture cache
    writeReg( dpin96::Page_MemCtrl_All , A_VMC_CSC_CSR,  0x200 );
    if( bVMC0 ) {
        for( i=0; i < MAX_FLUSH_NUM; i++ ) {

            readReg( dpin96::Page_MemCtrl_0 , A_VMC_CSC_CSR,  regData );
            if( (regData & 0x300000 ) == 0x0 ) {
                break;
            } 
        }    
        if ( i >= MAX_FLUSH_NUM ) {
            std::cerr << "Error: CSC_CSR VMC0 flush error" << std::endl;
        }
    }

    if( bVMC1 ) {
        for( i=0; i < MAX_FLUSH_NUM ; i++ ) {
            readReg( dpin96::Page_MemCtrl_1 , A_VMC_CSC_CSR,  regData );
            if( (regData & 0x300000 ) == 0x0 ) {
                break;
            } 
        }    
        if ( i >= MAX_FLUSH_NUM ) {
            std::cerr << "Error: CSC_CSR VMC1 flush error" << std::endl;
        }
    }
}

void CSCDPIN96VecBlkTrnsp_RevC::set_vmc_ignore_fail_count(csc::UINT32 ignoreCount)
{
    UINT32 addr = A_VMC_FCC_IFC;
    writeReg(dpin96::Page_MemCtrl_All, addr, ignoreCount);
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_vmc_ignore_fail_count()
{
    UINT32 addr = A_VMC_FCC_IFC;
    UINT32 data = 0;
    readReg(dpin96::Page_MemCtrl_0, addr, data);
    return data;
}

void CSCDPIN96VecBlkTrnsp_RevC::set_vmc_ignore_fail_count_enable(bool flag)
{
    UINT32 addr = A_VMC_FCC_CSR;
    UINT32 bit = 0x20;
    UINT32 fieldWriteEnable = 0x80;
    UINT32 data = (flag ? bit : 0) | fieldWriteEnable;
    writeReg(dpin96::Page_MemCtrl_All, addr, data);
}

bool CSCDPIN96VecBlkTrnsp_RevC::get_vmc_ignore_fail_count_enable()
{
    UINT32 addr = A_VMC_FCC_CSR;
    UINT32 data = 0;
    readReg(dpin96::Page_MemCtrl_0, addr, data);
    return (data & 0x20) ? true : false;
}

void CSCDPIN96VecBlkTrnsp_RevC::set_vmc_trigger_on_count(csc::UINT32 trigCount)
{
    // set the counter value on both VMCs (but we'll only route the trigger on one VMC)
    writeReg(dpin96::Page_MemCtrl_All, A_VMC_FCC_TRC, trigCount);
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_vmc_trigger_on_count()
{
    UINT32 addr = A_VMC_FCC_TRC;
    UINT32 data = 0;
    readReg(dpin96::Page_MemCtrl_0, addr, data);
    return data;
}

void CSCDPIN96VecBlkTrnsp_RevC::set_vmc_trigger_on_count_enable(bool flag)
{
    UINT32 addr = A_VMC_FCC_CSR;
    UINT32 bit = 0x200;
    UINT32 fieldWriteEnable = 0x800;
    UINT32 data = (flag ? bit : 0) | fieldWriteEnable;
    writeReg(dpin96::Page_MemCtrl_All, addr, data);
}

bool CSCDPIN96VecBlkTrnsp_RevC::get_vmc_trigger_on_count_enable()
{
    UINT32 addr = A_VMC_FCC_CSR;
    UINT32 data = 0;
    readReg(dpin96::Page_MemCtrl_0, addr, data);
    return (data & 0x200) ? true : false;
}

void CSCDPIN96VecBlkTrnsp_RevC::set_vmc_max_fail_mode_enable(bool flag)
{
    UINT32 addr = A_VMC_FCC_CSR;
    UINT32 bit = 0x1000;
    UINT32 fieldWriteEnable = 0x2000;
    UINT32 data = (flag ? bit : 0) | fieldWriteEnable;
    writeReg(dpin96::Page_MemCtrl_All, addr, data);
}

bool CSCDPIN96VecBlkTrnsp_RevC::get_vmc_max_fail_mode_enable()
{
    UINT32 addr = A_VMC_FCC_CSR;
    UINT32 data = 0;
    readReg(dpin96::Page_MemCtrl_0, addr, data);
    return (data & 0x1000) ? true : false;
}

void CSCDPIN96VecBlkTrnsp_RevC::connect_pattern_trigger(csc::UINT32 vmcNum, csc::UINT32 eventLine, bool isPGMaster)
{
    const unsigned rteN = 3;  // fixed assignment to user rte3 between VMC and IC FPGAs

    vmcNum = vmcNum > 1 ? 1 : vmcNum;
    eventLine = eventLine > 7 ? 7 : eventLine;

    UINT32 vmcPage = (vmcNum == 0) ? dpin96::Page_MemCtrl_0 : dpin96::Page_MemCtrl_1;
    UINT32 icReg = (vmcNum == 0) ? A_IC_VMC0_EVENT_IO_CTRL : A_IC_VMC1_EVENT_IO_CTRL;
    UINT32 rteSelect = 8 + (vmcNum * 4) + rteN;

    // enable the VMC to send the trigger on internal VMC/IC route line rteN
    writeReg(vmcPage, A_VMC_RTE_IO_CTRL, 0xc9 << (rteN * 8));
    // enable the IC to receive the trigger on rteN and send it to the given eventLine
    writeReg(dpin96::Page_IC_All, icReg, 0x80 << (rteN * 8));
    writeReg(dpin96::Page_IC_All, A_IC_BI_EVENT_OUT_CTRL, (0x100 << eventLine) | rteSelect);
    
    UINT32 data(0);
    if (!isPGMaster && !CSCTHConfigMap::getInstance()->isStarBPM()) {   
        UINT32 trigMask(1 << eventLine); 
        trigMask <<= 24;
        readReg(dpin96::Page_Omni_All, A_BI_TRG_BKPL, data);
        data = (data & 0xff000000) | (trigMask) | 0x00800000; // set individual Trigger Tristate Disable for this line
    }
    data = (data | 0x00000020); // disconnect Trigger0-7 from the backplane
    writeReg(dpin96::Page_Omni_All, A_BI_TRG_BKPL,data);

    // forward the event from the IC to the backplane
    writeReg(dpin96::Page_Omni_All, A_BI_EVENT_CSR, 0x81);
    writeReg(dpin96::Page_Omni_All, A_BI_IC_EVENT_CTRL, ((0x1 << eventLine) << 12) | (0x1 << eventLine));
    writeReg(dpin96::Page_Omni_All, A_BI_EVENT_CSR, 0x80);
}

void CSCDPIN96VecBlkTrnsp_RevC::disconnect_pattern_trigger(csc::UINT32 vmcNum, csc::UINT32 eventLine)
{
    const unsigned rteN = 3;  // fixed assignment to user rte3 between VMC and IC FPGAs

    vmcNum = vmcNum > 1 ? 1 : vmcNum;
    eventLine = eventLine > 7 ? 7 : eventLine;

    UINT32 vmcPage = (vmcNum == 0) ? dpin96::Page_MemCtrl_0 : dpin96::Page_MemCtrl_1;
    UINT32 icReg = (vmcNum == 0) ? A_IC_VMC0_EVENT_IO_CTRL : A_IC_VMC1_EVENT_IO_CTRL;

    // disable the VMC to send the trigger on internal VMC/IC route line rteN
    writeReg(vmcPage, A_VMC_RTE_IO_CTRL, 0x80 << (rteN * 8));
    // disable the IC to receive the trigger on rteN and send it to the given eventLine
    writeReg(dpin96::Page_IC_All, icReg, 0x80 << (rteN * 8));
    writeReg(dpin96::Page_IC_All, A_IC_BI_EVENT_OUT_CTRL, (0x100 << eventLine));
    writeReg(dpin96::Page_IC_All, A_IC_BI_EVENT_OUT_CTRL, 0x202); // restore value for pin triggering
    // disable event from the IC to the backplane
    writeReg(dpin96::Page_Omni_All, A_BI_EVENT_CSR, 0x81);
    writeReg(dpin96::Page_Omni_All, A_BI_IC_EVENT_CTRL, ((0x1 << eventLine) << 12) | (0x0 << eventLine));
    writeReg(dpin96::Page_Omni_All, A_BI_EVENT_CSR, 0x80);
}

void CSCDPIN96VecBlkTrnsp_RevC::set_vmc_stop_on_fail_enable(bool flag)
{
    UINT32 addr = A_VMC_FCC_CSR;
    UINT32 bit = 0x4;
    UINT32 fieldWriteEnable = 0x8;
    UINT32 data = (flag ? bit : 0) | fieldWriteEnable;
    writeReg(dpin96::Page_MemCtrl_All, addr, data);
}

bool CSCDPIN96VecBlkTrnsp_RevC::get_vmc_stop_on_fail_enable()
{
    UINT32 addr = A_VMC_FCC_CSR;
    UINT32 data = 0;
    readReg(dpin96::Page_MemCtrl_0, addr, data);
    return (data & 0x4) ? true : false;
}

void CSCDPIN96VecBlkTrnsp_RevC::set_vmc_fcc_register_enable(bool flag)
{
    UINT32 addr = A_VMC_FUNC_CSR;
    UINT32 data = flag ? 0xc000F : 0xc0002; // master enable UOD modes
    writeReg(dpin96::Page_MemCtrl_All, addr, data);

    // set or unset the Instrument Controller (IC) to generate an external rte2 event from internal event 6
    writeReg(dpin96::Page_IC_All, A_IC_VMC0_EVENT_IO_CTRL, flag ? 0x80c600c4 : 0x00800000);
    writeReg(dpin96::Page_IC_All, A_IC_VMC1_EVENT_IO_CTRL, flag ? 0x80c600c4 : 0x00800000);
    // set or unset the VMC to receive an external rte2 event as an internal BOCF event
    writeReg(dpin96::Page_MemCtrl_All, A_VMC_RTE_IO_CTRL, 0x00800000);
    writeReg(dpin96::Page_MemCtrl_All, A_VMC_RTE_IN_CSR0, flag ? 0x000e0c00 : 0x00080000);

    static bool isPhoenix(!Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"));
    if(!isPhoenix)
        return;

    //IFAIL and FRAME event path
    writeReg(dpin96::Page_MemCtrl_0, A_VMC_RTE_IO_CTRL_1, 0xcfc7); // RTE5 output trg 7 frame, RTE4 output ifail

    writeReg(dpin96::Page_IC_All, A_BI_PAGE, 0x4);  
    writeReg(dpin96::Page_IC_All, A_IC_BI_EVENT_OUT_CTRL, 0x8005);  // send vmc0 rte5 on Trigger 7 to BI

    writeReg(dpin96::Page_IC_All, A_BI_EVENT_CSR, 0x81);
    writeReg(dpin96::Page_IC_All, A_BI_IC_EVENT_CTRL, 0x80080);  // send Trigger 7 to bkpl
    writeReg(dpin96::Page_IC_All, A_BI_EVENT_CSR, 0x80);
    writeReg(dpin96::Page_IC_All, A_IC_SF_BRD_LOOP_EN, 0x81);  // a 1 disables loopback, 0x80 for Mixed Digital in Phoenix

    writeReg(dpin96::Page_IC_All, A_BI_TRG_BKPL, 0xFF800000);  // In phoenix enable all triggers to cpid
}

bool CSCDPIN96VecBlkTrnsp_RevC::get_vmc_fcc_register_enable()
{
    UINT32 addr = A_VMC_FUNC_CSR;
    UINT32 data = 0;
    readReg(dpin96::Page_MemCtrl_0, addr, data);
    return (data & 0x1) ? true : false;
}

void CSCDPIN96VecBlkTrnsp_RevC::set_vmc_ignore_fail_toggle_enable(bool flag)
{
    UINT32 addr = A_VMC_FUNC_CSR;
    UINT32 data = flag ? 0xc : 0x8;
    writeReg(dpin96::Page_MemCtrl_All, addr, data);
}

bool CSCDPIN96VecBlkTrnsp_RevC::get_vmc_ignore_fail_toggle_enable()
{
    UINT32 addr = A_VMC_FUNC_CSR;
    UINT32 data = 0;
    readReg(dpin96::Page_MemCtrl_0, addr, data);
    return (data & 0x4) ? true : false;
}

void CSCDPIN96VecBlkTrnsp_RevC::set_vmc_match_cycle_count_disable(bool flag)
{
    UINT32 addr = A_VMC_FUNC_CSR;
    UINT32 data = flag ? 0x30 : 0x20;
    writeReg(dpin96::Page_MemCtrl_All, addr, data);
}

bool CSCDPIN96VecBlkTrnsp_RevC::get_vmc_match_cycle_count_disable()
{
    UINT32 addr = A_VMC_FUNC_CSR;
    UINT32 data = 0;
    readReg(dpin96::Page_MemCtrl_0, addr, data);
    return (data & 0x10) ? true : false;
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_vmc_test_cycle_counter()
{
    UINT32 addr = A_VMC_FCC_TSTCB;
    UINT32 data = 0;
    readReg(dpin96::Page_MemCtrl_0, addr, data);
    return data;
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_vmc_seq_curr_iptr()
{
    UINT32 addr = A_VMC_SEQ_CURR_IPTR;
    UINT32 data = 0;
    readReg(dpin96::Page_MemCtrl_0, addr, data);
    return data;
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_vmc_inhibit_cycle_counter()
{
	UINT32 addrA = A_VMC_FCC_TSTCA; // without TCI
	UINT32 countA = 0;
	readReg(dpin96::Page_MemCtrl_0, addrA, countA);

	UINT32 addrB = A_VMC_FCC_TSTCB; // with TCI
	UINT32 countB = 0;
	readReg(dpin96::Page_MemCtrl_0, addrB, countB);
	return (countA - countB);
}

csc::UINT32 CSCDPIN96VecBlkTrnsp_RevC::get_vmc_pin_fail_counter(csc::UINT32 mc_num, csc::UINT32 chan)
{
    UINT32 addr = A_VMC_PFC_FAIL_COUNT + (chan * sizeof(UINT32));
    UINT32 data = 0;
    if (mc_num < 2 && chan < S_VMC_PFC_FAIL_COUNT) {
        readReg(getPageNum(mc_num), addr, data);
    }
    return data;
}

void CSCDPIN96VecBlkTrnsp_RevC::get_vmc_pin_fail_flag(std::vector<csc::UINT32> & failFlag)
{
    using namespace DMD_DPIN96::DMD;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );

    failFlag.resize(4);

    //Cosmos::CpuTickTime startTime;

    for (int i(0); i < 2; ++i) {
            failFlag[i] = reg.read(DPIN96_VMC_32MEG::VMC_PFC_FAIL_FLAG_0 + i*sizeof(UINT32));    // VMC0
            failFlag[i + 2] = reg.read(DPIN96_VMC_32MEG::VMC_PFC_FAIL_FLAG_1 + i*sizeof(UINT32)); // VMC1
    }
    
    //double execTime(Cosmos::CpuTickTime().time(startTime));
    //std::cout << "CSCDPIN96VecBlkTrnsp_RevC::get_vmc_pin_fail_flag() - execTime: " << Cosmos::SecondsValue(execTime) << std::endl;
}

const UINT32 TSSR_CSR_SAVE           = 0x1;
const UINT32 TSSR_CSR_RESTORE        = 0x2;
const UINT32 TSSR_CSR_VMC1           = 0x4;
const UINT32 TSSR_CSR_WE             = 0x8;
const UINT32 TSSR_CSR_RESET          = 0x10;
const UINT32 TSSR_CSR_CLEAR_TSETS    = 0x20;
const UINT32 TSSR_CSR_CLEAR_FSETS    = 0x40;
const UINT32 TSSR_CSR_RESTORE_ERROR  = 0x01000000;

const UINT32 CLC_CSR_RESET           = 0x8000;
const UINT32 CLC_CSR_BUSY            = 0x03000000;

const UINT32 DCM_CSR_RESET           = 0x100000;
const UINT32 DCM_CSR_SEARCH          = 0x00200000;

const UINT32 BITS_PER_UINT32         = 8 * sizeof(UINT32);

void CSCDPIN96VecBlkTrnsp_RevC::set_timing_stored_state_tset_bitmap(const std::vector<csc::UINT32> & timesets)
{
    UINT32 tsetMap[S_IC_TSSR_TSET_MAP] = {0};

    // build local bitmap based on caller-supplied timesets
    std::vector<UINT32>::const_iterator itr;
    for (itr = timesets.begin(); itr != timesets.end(); itr++) {
        if (*itr > 255) {
            CSCErrorInvalidParam e("Invalid timeset");
            e.setFormattedMessage(e.getFormat(), "timeset > 255");
            THROW_FORMAT(e);
        }
        tsetMap[*itr / BITS_PER_UINT32] |= 1 << (*itr % BITS_PER_UINT32);
    }

    // clear hardware tset bitmap then write only non-zero tsetMap entries to hardware
    writeReg(dpin96::Page_IC_0, A_IC_TSSR_CSR, TSSR_CSR_CLEAR_TSETS);
    for (UINT32 i = 0; i < S_IC_TSSR_TSET_MAP; i++) {
        if (tsetMap[i] != 0) {
            writeReg(dpin96::Page_IC_0, A_IC_TSSR_TSET_MAP + (i * sizeof(UINT32)), tsetMap[i]);
        }
    }
}

void CSCDPIN96VecBlkTrnsp_RevC::get_timing_stored_state_tset_bitmap(std::vector<csc::UINT32> & timesets)
{
    UINT32 data = 0;

    timesets.clear();
    for (UINT32 i = 0; i < S_IC_TSSR_TSET_MAP; i++) {
        readReg(dpin96::Page_IC_0, A_IC_TSSR_TSET_MAP + (i * sizeof(UINT32)), data);
        for (UINT32 bitNum = 0; data != 0; bitNum++, data >>= 1) {
            if (data & 0x1) {
                timesets.push_back((i * BITS_PER_UINT32) + bitNum);
            }
        }
    }
}

void CSCDPIN96VecBlkTrnsp_RevC::set_timing_stored_state_fset_bitmap(const std::vector<csc::UINT32> & formatSets)
{
    UINT32 fsetMap[S_IC_TSSR_FSET_MAP] = {0};

    // build local bitmap based on caller-supplied formatSets
    std::vector<UINT32>::const_iterator itr;
    for (itr = formatSets.begin(); itr != formatSets.end(); itr++) {
        if (*itr > 255) {
            CSCErrorInvalidParam e("Invalid format set");
            e.setFormattedMessage(e.getFormat(), "format set > 255");
            THROW_FORMAT(e);
        }
        fsetMap[*itr / BITS_PER_UINT32] |= 1 << (*itr % BITS_PER_UINT32);
    }

    // clear hardware fset bitmap then write only non-zero fsetMap entries to hardware
    writeReg(dpin96::Page_IC_0, A_IC_TSSR_CSR, TSSR_CSR_CLEAR_FSETS);
    for (UINT32 i = 0; i < S_IC_TSSR_FSET_MAP; i++) {
        if (fsetMap[i] != 0) {
            writeReg(dpin96::Page_IC_0, A_IC_TSSR_FSET_MAP + (i * sizeof(UINT32)), fsetMap[i]);
        }
    }
}

void CSCDPIN96VecBlkTrnsp_RevC::get_timing_stored_state_fset_bitmap(std::vector<csc::UINT32> & formatSets)
{
    UINT32 data = 0;

    formatSets.clear();
    for (UINT32 i = 0; i < S_IC_TSSR_FSET_MAP; i++) {
        readReg(dpin96::Page_IC_0, A_IC_TSSR_FSET_MAP + (i * sizeof(UINT32)), data);
        for (UINT32 bitNum = 0; data != 0; bitNum++, data >>= 1) {
            if (data & 0x1) {
                formatSets.push_back((i * BITS_PER_UINT32) + bitNum);
            }
        }
    }
}

void CSCDPIN96VecBlkTrnsp_RevC::start_save_timing_stored_state(csc::VecMemAddr captStartAddr, csc::UINT32 mc_num)
{
    using namespace DMD_DPIN96::DMD;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );

    m_vmcPage = getPageNum(mc_num);

    // save content of virtual pin map location 8191 because the save hardware will overwrite it
    reg.write(BI_PAGE, dpin96::Page_Omni_0);
    m_omni0_vpRam0 = reg.read(A_OM_VP_RAM0+(8191<<2));
    m_omni0_vpRam1 = reg.read(A_OM_VP_RAM1+(8191<<2));
    reg.write(BI_PAGE, dpin96::Page_Omni_1);
    m_omni1_vpRam0 = reg.read(A_OM_VP_RAM0+(8191<<2));
    m_omni1_vpRam1 = reg.read(A_OM_VP_RAM1+(8191<<2));

    // set the Omni channel register to the last virtual pin map location, which will be repeatedly
    // modified by the stored state capture hardware as it saves the requested data.
    reg.write(BI_PAGE, dpin96::Page_Omni_All);
    reg.write(A_OM_CH_REG, 8191);

    // reset the Capture Load Controller and wait for it to complete
    reg.write(BI_PAGE, m_vmcPage);
    reg.write(A_VMC_CLC_CSR, CLC_CSR_RESET);

    CSCUtilImpl::DMD_wait(0.0001);

    // Set the VMC to auto-fetch and auto-flush as it writes the timing registers to DCM memory.
    // And set the VMC to auto-increment the capture address on the third 32-bit word written.
    reg.write(A_VMC_CLC_CSR, dpin96::VMC_AUTO_FETCH_N_FLUSH);
    reg.write(A_VMC_CLC_AUTO_INC, 0x4);
  
    // set the DCM location where the timing register data will be saved
    reg.write(A_VMC_CLC_PTR, captStartAddr);

    // wait for hardware to be ready
    UINT32 data;
    do {
        data = reg.read(A_VMC_CLC_CSR);
    } while (data & CLC_CSR_BUSY);

    // initiate the save operation
    data = TSSR_CSR_WE | TSSR_CSR_SAVE | ((mc_num == 0) ? 0 : TSSR_CSR_VMC1);
    reg.write(BI_PAGE, dpin96::Page_IC_0);
    reg.write(A_IC_TSSR_CSR, data);
}

void CSCDPIN96VecBlkTrnsp_RevC::end_save_timing_stored_state(csc::VecMemAddr captStartAddr, csc::UINT32 mc_num)
{
    using namespace DMD_DPIN96::DMD;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );

    // wait for hardware to finish the save operation
    int timeout = 10000;   // 1S with wait time of 100uS
    int loopCnt = 0;
    UINT32 numRecords = 0;
    UINT32 data = 0;

    // read first...hardware may already be done saving
    reg.write(BI_PAGE, dpin96::Page_IC_0);
    data = reg.read(A_IC_TSSR_CSR);

    while (data & TSSR_CSR_SAVE) {
        usleep(100);
        loopCnt++;
        data = reg.read(A_IC_TSSR_CSR);
        if (--timeout < 0) {
            char msg[256];
            numRecords = reg.read(A_IC_TSSR_MEMORY_SIZE);
            sprintf(msg, "save_timing_stored_state() timeout; records transferred = %d",
                (unsigned) numRecords & 0xffff);
            CSCErrorHardwareFailureException e(msg);
            e.setFormattedMessage(e.getFormat(), msg);
            THROW_FORMAT(e);
        }
    }
    // numRecords = reg.read(A_IC_TSSR_MEMORY_SIZE);
    // printf("TSS Save: Busy Count = %d, Num Records = %d\n", loopCnt, (unsigned) numRecords & 0xffff);

    // flush any data left in the DCM cache to capture memory
    reg.write(BI_PAGE, m_vmcPage);
    reg.write(A_VMC_CLC_CSR, dpin96::VMC_FLUSH_NOW_VAL);

    // wait for hardware to be ready
    do {
        data = reg.read(A_VMC_CLC_CSR);
    } while (data & CLC_CSR_BUSY);

    // restore the virtual pin map locations
    reg.write(BI_PAGE, dpin96::Page_Omni_0);
    reg.write(A_OM_VP_RAM0+(8191<<2), m_omni0_vpRam0);
    reg.write(A_OM_VP_RAM1+(8191<<2), m_omni0_vpRam1);
    reg.write(BI_PAGE, dpin96::Page_Omni_1);
    reg.write(A_OM_VP_RAM0+(8191<<2), m_omni1_vpRam0);
    reg.write(A_OM_VP_RAM1+(8191<<2), m_omni1_vpRam1);
}

void CSCDPIN96VecBlkTrnsp_RevC::start_restore_timing_stored_state(csc::VecMemAddr captStartAddr, csc::UINT32 mc_num)
{
    using namespace DMD_DPIN96::DMD;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );

    m_vmcPage = getPageNum(mc_num);

    // save content of virtual pin map location 8191 because the restore hardware will overwrite it
    reg.write(BI_PAGE, dpin96::Page_Omni_0);
    m_omni0_vpRam0 = reg.read(A_OM_VP_RAM0+(8191<<2));
    m_omni0_vpRam1 = reg.read(A_OM_VP_RAM1+(8191<<2));
    reg.write(BI_PAGE, dpin96::Page_Omni_1);
    m_omni1_vpRam0 = reg.read(A_OM_VP_RAM0+(8191<<2));
    m_omni1_vpRam1 = reg.read(A_OM_VP_RAM1+(8191<<2));

    // set the Omni channel register to the last virtual pin map location, which will be repeatedly
    // modified by the stored state restore hardware as it restores the requested data.
    reg.write(BI_PAGE, dpin96::Page_Omni_All);
    reg.write(A_OM_CH_REG, 8191);

    // I don't know why, but it's necessary to read the VMC before setting up and executing the restore.
    // Without reading the VMC, the restore operation will lock up, transferring zero records.  Replacing
    // this instruction with a 1mS wait does not solve the problem, so it's an FPGA logic issue, not a
    // timing problem.
    UINT32 data = 0;
    reg.write(BI_PAGE, m_vmcPage);
    data = reg.read(A_VMC_DCM_CSR);

    // Reset the DCM before further setup
    reg.write(A_VMC_DCM_CSR, DCM_CSR_RESET);

    // Set the DCM location from which the data will be restored.  Restoring is actually done as a type
    // of search operation so a start/stop range is programmed.  Start the search operation.
    reg.write(A_VMC_DCM_RANGE_START, captStartAddr);
    reg.write(A_VMC_DCM_RANGE_STOP, captStartAddr + 0x9001);  // 0x9001 is max possible store size
    reg.write(A_VMC_DCM_CSR, DCM_CSR_SEARCH);  // start the search

    // clear any prior restore error status, then initiate the restore operation
    reg.write(BI_PAGE, dpin96::Page_IC_0);
    reg.write(A_IC_TSSR_CSR, TSSR_CSR_RESTORE_ERROR);
    data = TSSR_CSR_WE | TSSR_CSR_RESTORE | ((mc_num == 0) ? 0 : TSSR_CSR_VMC1);
    reg.write(A_IC_TSSR_CSR, data);
}

void CSCDPIN96VecBlkTrnsp_RevC::end_restore_timing_stored_state(csc::VecMemAddr captStartAddr, csc::UINT32 mc_num)
{
    using namespace DMD_DPIN96::DMD;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );

    // wait for hardware to finish the restore operation
    int timeout = 10000;   // 1S with wait time of 100uS
    int loopCnt = 0;
    UINT32 numRecords = 0;
    UINT32 data = 0;

    // Read now, may already be done restoring
    reg.write(BI_PAGE, dpin96::Page_IC_0);
    data = reg.read(A_IC_TSSR_CSR);
    while (data & TSSR_CSR_RESTORE) {
        // removed by ERT134753 - usleep(100);
        loopCnt++;
        data = reg.read(A_IC_TSSR_CSR);
        if (--timeout < 0) {
            char msg[256];
            readReg(dpin96::Page_IC_0, A_IC_TSSR_MEMORY_SIZE, numRecords);
            sprintf(msg, "restore_timing_stored_state() timeout; records transferred = %d",
                (unsigned) numRecords & 0xffff);
            CSCErrorHardwareFailureException e(msg);
            e.setFormattedMessage(e.getFormat(), msg);
            THROW_FORMAT(e);
        }
    }
    // readReg(dpin96::Page_IC_0, A_IC_TSSR_MEMORY_SIZE, numRecords);
    // printf("TSS Restore: Busy Count = %d, Num Records = %d\n", loopCnt, (unsigned) numRecords & 0xffff);

    if (data & TSSR_CSR_RESTORE_ERROR) {
        char msg[256];
        numRecords = reg.read(A_IC_TSSR_MEMORY_SIZE);
        sprintf(msg, "restore_timing_stored_state() error; records transferred = %d, TSSR_CSR = 0x%x",
            (unsigned) numRecords & 0xffff, (unsigned) data);
        CSCErrorHardwareFailureException e(msg);
        e.setFormattedMessage(e.getFormat(), msg);
        THROW_FORMAT(e);
    }

    // restore the virtual pin map locations
    reg.write(BI_PAGE, dpin96::Page_Omni_0);
    reg.write(A_OM_VP_RAM0+(8191<<2), m_omni0_vpRam0);
    reg.write(A_OM_VP_RAM1+(8191<<2), m_omni0_vpRam1);
    reg.write(BI_PAGE, dpin96::Page_Omni_1);
    reg.write(A_OM_VP_RAM0+(8191<<2), m_omni1_vpRam0);
    reg.write(A_OM_VP_RAM1+(8191<<2), m_omni1_vpRam1);
}

void CSCDPIN96VecBlkTrnsp_RevC::get_num_timing_stored_state_records_transferred(int & records, int & headers)
{
    UINT32 data = 0;

    readReg(dpin96::Page_IC_0, A_IC_TSSR_MEMORY_SIZE, data);
    records = data & 0xffff;
    headers = (data >> 16) & 0x3fff;
}

void CSCDPIN96VecBlkTrnsp_RevC::initScanBusID(csc::UINT32 mc_num, const csc::VecMemAddr startAddr, csc::UINT32 numAddr, csc::UINT32 scanBusID )
{
    bool fstatus    = false;
    UINT32 regAddr  = 0x0;
    UINT32 regData  = 0x0;
    UINT32 regPage  = 0x0;

    switch( mc_num ){
    case 0:
        regPage = dpin96::Page_MemCtrl_0;
        break;
    case 1:
        regPage = dpin96::Page_MemCtrl_1;
    default:
        break;
    }
    

    // VMC_VLC_CSR
    regAddr = A_VMC_VLC_CSR;
    regData = dpin96::VMC_AUTO_FETCH_N_FLUSH;
    fstatus = fstatus || (!writeReg( regPage, regAddr, regData));

    // VMC_VLD_PTR
    regAddr = A_VMC_VLD_PTR;
    regData = startAddr;
    fstatus = fstatus || (!writeReg( regPage, regAddr, regData));

    bool flag = false;
    int nCount =0;
    do {
	CSCUtilImpl::DMD_wait( 0.000001 );
	readReg( regPage, A_VMC_VLC_CSR, regData);
	regData = regData & 0x0f0000;
	// VMC_VLC_CSR valid bit checking
	if( regData ) {
	    flag = true;
	}   
	if( nCount > 16 ) {
	    CSCErrorHardwareFailureException e("loadVector_vmc failure");
	    e.setFormattedMessage(e.getFormat(), "VMC_VLC_CSR valid bit time out");
	    THROW_FORMAT(e);
	}
	nCount++;      
    } while( flag== false );

    for( UINT32 vecIndex=0; vecIndex < numAddr; vecIndex++ ) {
	regAddr = A_VMC_VLC_DIRECT_ACCESS_0;
	fstatus = fstatus || (!writeReg( regPage, regAddr, scanBusID));
	regAddr = A_VMC_VLC_DIRECT_ACCESS_3;
	fstatus = fstatus || (!writeReg( regPage, regAddr, scanBusID << 16));

	// inc vector
	if( vecIndex != (numAddr-1 ) ){
	    fstatus = fstatus || (!writeReg( regPage, A_VMC_VLC_CSR, dpin96::VMC_INC_PTR_VAL ));
	}
    }    


    // write the last portion to DRAM
    regAddr = A_VMC_VLC_CSR;
    regData = dpin96::VMC_FLUSH_NOW_VAL;
    fstatus = fstatus || (!writeReg( regPage, regAddr, regData));


    // dummy read is need it
    // wait for FLUSH operation
    nCount = 0;
    flag = false;
    UINT32 srcData=0;
    do {
	CSCUtilImpl::DMD_wait( 0.000001 );
	readReg( regPage, A_VMC_VLC_CSR, regData);
	srcData=regData;
	regData = regData & 0xf00000;
	// dirty bit validation
	if( regData== 0 ) {
	    flag = true;
	}   
	if( nCount > 16 ) {
	    CSCErrorHardwareFailureException e("loadVector_vmc failure");
	    e.setFormattedMessage(e.getFormat(), "VMC_VLC_CSR dirty bit time out");
	    THROW_FORMAT(e);
	}
	nCount++;      
    } while( flag== false );

    if ( fstatus == true) {
      
	CSCErrorHardwareFailureException e("loadVector_vmc failure");
	e.setFormattedMessage(e.getFormat(), "loadVector_vmc failure");
	THROW_FORMAT(e);
    }
    CheckVMCLockup(regPage,srcData);
}

void CSCDPIN96VecBlkTrnsp_RevC::reset_scan_cfg_bus_VMC_VLD_CSR()
{
    UINT32 regData = dpin96::VMC_CSR_SCAN_CFG_BUS_RESET;
    writeReg(dpin96::Page_MemCtrl_All, A_VMC_VLD_CSR, regData );
}


