/**
 *  Copyright(C) Credence Systems Corporation 2005.
 *  All rights reserved.
 *
 *  UT_DPIN96TG - unit test of DPIN96TGXX class
 * 
 * //<unitTestName>UT_DPIN96TG</unitTestName>
 * //<unitTestFiles>
 * //DPIN96CardImp.cpp
 * //</unitTestFiles>
 *
 * @author Charles Ko
 * @version 09/14/2005
 */
#include <iostream>
#include <fstream>
#include <iomanip>

#include "dmd_addr.h"
#include "CException.h"
#include "CSCGenericException.h"
#include "CscDmdApi.h"
#include "CDPIN96RegDef.h"
#include "CSCMessageDriverInterface.h"
#include "DPIN96TGTsetRam.h"
#include "DPIN96TGFsRam.h"
#include "DPIN96TGFmtLogRam.h"
#include "DPIN96TGPerRam.h"
#include "DPIN96TG.h"
#include "DPIN96TGImpl.h"

#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"
#include "DPIN96_BI.h"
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

bool testTGFmtLogRam( Core::InstrumentInfo const * instInfo, UINT32 mod, UINT32 slot, UINT32 brdOffset);
bool testTGFsRam( Core::InstrumentInfo const * instInfo, UINT32 mod, UINT32 slot, UINT32 brdOffset);
bool testTGTsetRam( Core::InstrumentInfo const * instInfo, UINT32 mod, UINT32 slot, UINT32 brdOffset );
bool testTGPerRam( Core::InstrumentInfo const * instInfo, UINT32 mod, UINT32 slot, UINT32 brdOffset );
bool testTGMain( Core::InstrumentInfo const * instInfo, UINT32 mod, UINT32 slot, UINT32 brdOffset );

const double resolution = 1.0e-9;

int main()
{
  int result =0;
  try {
    vector<UINT32> vec_mod;
    vector<UINT32>::const_iterator mod_iter;
    vector<UINT32> vec_slot;
    vector<UINT32>::const_iterator slot_iter;
    
    UT_ServicesUtil util;
    util.getTestHeadConfigMapByInstType( csc::keInstrumentType_DPin96, vec_mod, vec_slot );

    // board init
    CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance();
    pIManager->initIM();
    pIManager->initInstruments();
    pIManager->initCleanup();


    int i=0;
    for( mod_iter = vec_mod.begin(), slot_iter = vec_slot.begin();
	     mod_iter != vec_mod.end();
	     ++mod_iter, ++slot_iter )
    {
      
      if( UT_ServicesUtil::isOnline()== true ) {
          CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
          Core::InstrumentInfo const * instInfo(pMsgDrvIf->getInstInfoObj(*mod_iter, *slot_iter));
	
	  if(testTGFmtLogRam( instInfo, *mod_iter, *slot_iter, i) == false ){
	     result = 1;
	  }
	  if( testTGFsRam( instInfo, *mod_iter, *slot_iter, i) == false){
	     result = 2;
	  }
	  if( testTGTsetRam( instInfo, *mod_iter, *slot_iter, i) == false){
	     result = 3;
	  }
	  if( testTGPerRam( instInfo, *mod_iter, *slot_iter, i) == false) {
	     result = 4;
	  }
	  if( testTGMain( instInfo, *mod_iter, *slot_iter ,i) == false ) {
	     result = 5;
	  }
          i++;
      }
    }    
  }
  catch (CSCErrorException &e ) {
    result = 10;
  }
  
  catch(exception& e){
    cerr << e.what() << endl;
    result = 20;
  }
    
  if( result == 0 ){
    cout << "UT_DPIN96TG Test PASSED!" << endl;
  }else{
    cout << "UT_DPIN96TG Test FAILED!" << endl;
  }
  return result;
}

bool testTGFmtLogRam( Core::InstrumentInfo const * instInfo, UINT32 mod, UINT32 slot, UINT32 brdOffset)
{
  char tempBuff[128];
  fstream fOut, fRawOut;

  
  sprintf(tempBuff, "UT_TG_FMT_LOG_RAM_mod_%d_slot_%d_RAW.txt", (int)mod,
	  (int)slot );
  fRawOut.open(tempBuff, fstream::out );
  if( fRawOut.is_open() == false ) {
    cerr << "Error: can not open file " << tempBuff << endl;
    return false;
  }
  CSCDPIN96TGFmtLogRam *pFmtLogRam = new CSCDPIN96TGFmtLogRam(instInfo, brdOffset);
  pFmtLogRam->updateFromHardware();
  fRawOut << *pFmtLogRam << endl;
  fRawOut.close();


  sprintf(tempBuff, "UT_TG_FMT_LOG_RAM_mod_%d_slot_%d.txt", (int)mod,
	  (int)slot );
  fOut.open(tempBuff, fstream::out );
  if( fOut.is_open() == false ) {
    cerr << "Error: can not open file " << tempBuff << endl;
    return false;
  }

  UINT32 chanNum =0;
  UINT32 offset  =0;
  OMNI_TG_Fmt OmniFmt;
  for( chanNum = 0; chanNum < dpin96::IC_VPM_IO_CHAN_NUM ; chanNum++ ) {
    for( offset =0; offset <  S_TG_FMT_LOG_RAM0 ; offset++ ) {
      pFmtLogRam->getTGFmtLogRam( chanNum, offset, &OmniFmt );
      fOut << "chanNum = " << chanNum  << "\toffset= " << offset << endl;
      fOut << "\t\tTG_FMT_DD  = " << dpin96::arrkeTG_Fmt_Names[OmniFmt.TG_FMT_DD] << endl;
      fOut << "\t\tTG_FMT_MISC= " << dpin96::arrkeTG_Fmt_Names[OmniFmt.TG_FMT_MISC] << endl;      
      fOut << "\t\tTG_FMT_HIZ = " << dpin96::arrkeTG_Fmt_Names[OmniFmt.TG_FMT_HIZ] << endl;
    }
  }

  delete pFmtLogRam;
  fOut.close();
  cout << "TGFmtLogRam \tMod = " << mod << "\tSlot= " << slot  << "\tPASS" << endl;
  return true;
}

bool testTGFsRam( Core::InstrumentInfo const * instInfo, UINT32 mod, UINT32 slot, UINT32 brdOffset )
{
  char tempBuff[128];
  fstream fOut;
  
  sprintf(tempBuff, "UT_TG_FS_RAM_mod_%d_slot_%d.txt", (int)mod, (int)slot );
  fOut.open(tempBuff, fstream::out );
  if( fOut.is_open() == false ) {
    cerr << "Error: can not open file " << tempBuff << endl;
    return false;
  }
  CSCDPIN96TGFsRam *pTGFsRam = new CSCDPIN96TGFsRam(instInfo, brdOffset);
  pTGFsRam->updateFromHardware();

  fOut << *pTGFsRam << endl;
  csc::keTG_Edge tgEdge;
  UINT32 chanNum =0;
  UINT32 offset  =0;
 
  fOut << " ***** Fs Ram by API ***** " << endl; 
  for( chanNum =0; chanNum < dpin96::IC_VPM_IO_CHAN_NUM ; chanNum++ ) {
    for( offset =0; offset <   S_TG_FS_RAM ; offset++ ) {
      fOut << "chanNum = " << chanNum << "\toffset = " << offset << endl; 
      for( tgEdge = csc::keTG_Edge_First; tgEdge <= csc::keTG_Edge_Last;  ) {
	fOut << "\t Edge" << showbase << setw( 2) << tgEdge << ":"; 
	fOut <<  setw(8) << showbase << hex << pTGFsRam->getFsRamIndex( chanNum, offset, tgEdge );
	tgEdge = (csc::keTG_Edge)(tgEdge + 1);	
      }
      fOut << endl;
    }
  }

  delete pTGFsRam;
  fOut.close();
  cout << "TGFsRam \tMod = " << mod << "\tslot= " << slot << "\tPASS" << endl;
  return true;
}

bool testTGPerRam( Core::InstrumentInfo const * instInfo, UINT32 mod, UINT32 slot, UINT32 brdOffset )
{
  char tempBuff[128];
  fstream fOut;
  
  sprintf(tempBuff, "UT_TG_PER_RAM_mod_%d_slot_%d.txt", (int)mod, (int)slot );
  fOut.open(tempBuff, fstream::out );
  if( fOut.is_open() == false ) {
    cerr << "Error: can not open file " << tempBuff << endl;
    return false;
  }
  CSCDPIN96TGPerRam *pTGPerRam = new CSCDPIN96TGPerRam(instInfo, resolution);
  pTGPerRam->updateFromHardware();
  fOut << *pTGPerRam << endl;

  delete pTGPerRam;
  cout << "TGPerRAM \tMod = " << mod << "\tslot= " << slot << "\tPASS" << endl;
  return true;
}

bool testTGTsetRam( Core::InstrumentInfo const * instInfo, UINT32 mod, UINT32 slot, UINT32 brdOffset )
{
  char tempBuff[128];
  fstream fOut;
  
  sprintf(tempBuff, "UT_TG_TSET_RAM_DUMP_mod_%d_slot_%d.txt", (int)mod, (int)slot );
  fOut.open(tempBuff, fstream::out );
  if( fOut.is_open() == false ) {
    cerr << "Error: can not open file " << tempBuff << endl;
    return false;
  }


  CSCDPIN96TGTsetRam *pTGTsetRam = new CSCDPIN96TGTsetRam(instInfo, resolution, brdOffset);
  pTGTsetRam->updateFromHardware();
  fOut << *pTGTsetRam << endl;
  fOut.close();

  
  sprintf(tempBuff, "UT_TG_TSET_RAM_REAL_mod_%d_slot_%d.txt", (int)mod, (int)slot );
  fstream fReal;
  fReal.open(tempBuff, fstream::out );

  csc::keTG_Edge tgEdge;
  UINT32 chanNum = 0;
  UINT32 offset  = 0;
  UINT32 tsetVal = 0;
  
  
  for( chanNum =0; chanNum < dpin96::IC_VPM_IO_CHAN_NUM ; chanNum++ ) {
    for( offset =0; offset <  S_TG_FS_RAM ; offset++ ) {
      for( tgEdge = csc::keTG_Edge_First; tgEdge <= csc::keTG_Edge_Last;  ) {
	fReal << "TG_Edge = " << tgEdge << "\tchanNum = " << chanNum  << "\toffset= " << offset << endl;	
	pTGTsetRam->getTsetValue(chanNum, offset, tgEdge, tsetVal );
	fReal << "\ttSetVal = " << dec << setw(10) << showbase << tsetVal << "ps" << endl;
	tgEdge = (csc::keTG_Edge) (tgEdge + 1);
      }
    }
  }
  
  delete pTGTsetRam;
  fReal.close();


  cout << "TGTsetRam \tMod = " << mod << "\tslot= " << slot << "\tPASS" << endl;
  return true;
}

bool testTGMain( Core::InstrumentInfo const * instInfo, UINT32 mod, UINT32 slot, UINT32 brdOffset )
{

  char tempBuff[128];
  fstream fOut;
  
  sprintf(tempBuff, "UT_TG_Main_mod_%d_slot_%d.txt", (int)mod, (int)slot );
  fOut.open(tempBuff, fstream::out );
  if( fOut.is_open() == false ) {
    cerr << "Error: can not open file " << tempBuff << endl;
    return false;
  }

  double resolution = 1e-9;
  CSCDPIN96TGImpl *pTG = new CSCDPIN96TGImpl(instInfo, resolution, brdOffset, mod, slot);
  pTG->updateFromHardware();

  fOut << "DPIN96TG class " << endl;
  csc::keTG_Edge tgEdge;
  UINT32 chanNum =0;
  UINT32 offset  =0;
  
  fOut << " ***** TG_TS_RAM ***** " << endl;
  for( chanNum =0; chanNum < dpin96::IC_VPM_IO_CHAN_NUM ; chanNum++ ) {
    for( offset =0; offset < S_TG_TS_RAM_A  ; offset++ ) {
      fOut << "chanNum = " << showbase << chanNum << "\toffset= " << showbase << offset << endl;
      for( tgEdge = csc::keTG_Edge_First; tgEdge <= csc::keTG_Edge_Last;  ) {
	fOut << "Edge " << setw( 4 ) << tgEdge;
	fOut << "\t = " << setw( 8 ) << showbase << dec << pTG->getTset( chanNum, offset, tgEdge );
	fOut << "  ps" << endl;
	tgEdge = (csc::keTG_Edge) (tgEdge + 1 );
      }
      fOut << endl;
    }  
  }

  fOut << " ***** Kalos NMemonic Format ***** " << endl;
  for( chanNum =0; chanNum < dpin96::IC_VPM_IO_CHAN_NUM ; chanNum++ ) {
    for( offset =0; offset < S_TG_TS_RAM_A  ; offset++ ) {
      fOut << "chanNum = " << showbase << chanNum << "\toffset= " << showbase << offset << endl;
      for( tgEdge = csc::keTG_Edge_First; tgEdge <= csc::keTG_Edge_Last;  ) {
	fOut << "Edge " << setw( 4 ) << tgEdge;
	fOut << "\t = " << setw( 8 ) << pTG->getKalosNMemonicFormat( chanNum, offset, tgEdge );
	tgEdge = (csc::keTG_Edge) (tgEdge + 1 );
      }
      fOut << endl;
    }  
  }
  

  
  fOut << "***** TG_FMT_LOG_RAM ***** " << endl;
  for( chanNum =0; chanNum < dpin96::IC_VPM_IO_CHAN_NUM ; chanNum++ ) {
    for( offset =0; offset <  S_TG_FS_RAM ; offset++ ) {
      fOut << "chanNum = " << chanNum << "\toffset = " << offset << endl;
      for( tgEdge = csc::keTG_Edge_First; tgEdge <= csc::keTG_Edge_Last;  ) {	
	fOut << "\tEdge = " << tgEdge << endl;
	if( pTG->getFset_DrvExp(chanNum, offset, tgEdge ) ) {
	  fOut << "\t\tFset_DrvExp= DRV" << endl;
	} else {
	  fOut << "\t\tFset_DrvExp= Exp" << endl;
	}
	fOut << "\t\tFset_DD =  " << dpin96::arrkeTG_Fmt_Names[pTG->getFset_DD(chanNum, offset, tgEdge )] << endl;
	fOut << "\t\tFset_HIZ=  " << dpin96::arrkeTG_Fmt_Names[pTG->getFset_HIZ(chanNum, offset,tgEdge )] << endl;
	fOut << "\t\tFset_MISC= " << dpin96::arrkeTG_Fmt_Names[pTG->getFset_MISC(chanNum,offset, tgEdge)] << endl;
	tgEdge = (csc::keTG_Edge) (tgEdge + 1 );
      }
    }
  }

  cout << "TGMain Func \tMod = " << mod << "\tslot= " << slot << "\tPASS" << endl;
  return true;
}
