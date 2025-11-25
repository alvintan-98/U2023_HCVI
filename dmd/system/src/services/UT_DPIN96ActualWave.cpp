
/**
 *  Copyright(C) Credence Systems Corporation 2006.
 *  All rights reserved.
 *
 *  UT_DPIN96ActualWave - unit test
 * 
 *
 *
 * @author C Ko
 * @version 10/22/2006
 */

#include <iostream>
#include <fstream>
#include <iomanip>
#include "CException.h"
#include "CSCGenericException.h"
#include "CscDmdApi.h"
#include "CSCBasicTypes.h"
#include "CSCInstrumentTypes.h"
                               
#include "DPIN96CardImp.h"
#include "DPIN96DCMScramble.h"
#include "CInstrumentManager.h"
#include "CDPIN96RegDef.h"
#include "CSCMessageDriverInterface.h"
#include "testerbus/instrument/InstrumentInfo.h"

#ifdef CSC_BENCHMARK_EN
#include "CSCTracer.h"
#endif

#include "UT_ServicesUtil.h"

using namespace std;
using namespace csc;
using namespace LTXC;

bool testDPIN96ActualWave(
    Core::InstrumentInfo const * instInfo,
    int mod,
    int slot,
    bool simulation);
void createSigGrp( vector<SignalID> &vecElementalSigID, 
		   vector<ResID>    &vecResID, 
		   vector<Channel>  &vecChannel, 
		   vector<double>   &vecLevels,
		   unsigned long    mod,
		   unsigned long    slot );

bool construct_site_act( UINT32 siteNum,
			 vector<SignalID> &vecGrpSigID,
			 vector<SignalID> &vecElementalSigID,
			 vector<Channel>  &vecChannel,
			 csc::CycleCount cycStart,
			 csc::CycleCount cycEnd,
			 CSCWaveSchemePerSite *pWaveSchemePerSite);

bool construct_cycleCollection_act( vector<SignalID> &vecGrpSigID,
				    vector<SignalID> &vecElementalSigID,
				    vector<Channel> &vecChannel,
				    csc::CycleCount cycStart,
				    csc::CycleCount cycEnd,
				    CSCWaveSchemeCycleCollection *pCycleCollection  );

bool construct_cycle_act( csc::CycleCount cyc,
			  std::vector<csc::SignalID> &vecGrpSigID,
			  std::vector<csc::SignalID> &vecElementalSigID,
			  std::vector<csc::Channel> &vecChannel,
			  CSCWaveSchemePerCycle *pWaveCycle );

bool construct_signal_act( CycleCount cyc,
			   SignalID grpSigID,
			   vector<SignalID> &vecElementalSigID,
			   vector<Channel> &vecChannel,
			   CSCWaveSchemePerSignals *pWaveSignal );

bool construct_elemental_act( CycleCount cyc,
			      SignalID elementalSigID,
			      Channel chanNum,
			      CSCWaveSchemePerElemental *pWaveElemental );


int main(int argc, char** argv )
{
  cout << "UT_DPIN96ActualWave" << endl;
    int result = 0;
    //bool errFlag = false;
    
    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    vector<CSCTHConfigMap::SlotConfigMap> slotConfigMapVec;
    vector<CSCTHConfigMap::SlotConfigMap>::iterator  configIter;

    //for benchmarking purposes

    pMsgDrvIf->getTestHeadConfig( slotConfigMapVec );
    
    try {
      //      CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance();
      //      pIManager->initIM();
      //      pIManager->initInstruments();
      //      pIManager->initCleanup();
      int module = 0;
      int slot   = 0;
      int n      = 0;
      int brdOffset = 0;
      teInstrumentType instType;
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
	      if ( (slot== 0) || (slot == 0) ) {
		
		cout << "test module" << showbase << hex << module << "\tslot" << slot << endl; 
		if( testDPIN96ActualWave( pMsgDrvIf->getInstInfoObj(module, slot), module, slot, false) == false ) {
		  result = 4;
		}
		break;
	      }
	    }	    	    	    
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
        cout << "UT_DPIN96ActualWave Test PASSED!" << endl;
    }else{
        cout << "UT_DPIN96ActualWave Test FAILED!" << endl;
    }
    return result;



}

bool testDPIN96ActualWave(
    Core::InstrumentInfo const * instInfo,
    int mod,
    int slot,
    bool simulation)
{

    CSCDPIN96CardImp        *pCardImp       = 0;

    if (simulation == true){
        //pCardImp = new CSCDPIN96CardImp(instInfo, mod, slot, "");        
    }else{
        pCardImp = new CSCDPIN96CardImp(instInfo, mod, slot, "");        
    }

    unsigned long siteNum        =  0;
    csc::VecMemAddr startVecAddr =  0;
    csc::VecMemAddr vecCount     =  0;
    std::vector<csc::SignalID> vecElementalSigID;
    std::vector<csc::ResID>    vecResID;
    std::vector<csc::Channel>  vecChannel;
    std::vector<double>        vecLevels;
    double deltaTime         = 1e-9;
    csc::UINT32 nSample      = 50;
    csc::CycleCount startCyc = 1;
    csc::CycleCount cycSize  = 1024; // number of cycle will be capture
    CSCWaveSchemePerSite *pSchemePerSite = new CSCWaveSchemePerSite;

    createSigGrp( vecElementalSigID, 
		  vecResID, 
		  vecChannel, 
		  vecLevels, 
		  (unsigned long )mod, 
		  (unsigned long )slot );


    vecCount = cycSize * nSample * vecLevels.size();
    
    construct_site_act( siteNum,
			vecElementalSigID,
			vecElementalSigID,
			vecChannel,
			startCyc,
			startCyc+cycSize,
			pSchemePerSite);

    /*
    pCardImp->getActualWaveSchemeBySite( siteNum,
					 startVecAddr, 
					 vecCount, 
					 vecElementalSigID,
					 vecResID, 
					 vecChannel,
					 vecLevels,
					 deltaTime,
					 nSample,
					 startCyc,
					 cycSize,
					 pSchemePerSite);

    fstream fWave;
    fWave.open( "Wave.txt", ios_base::out );
    fWave << pSchemePerSite->print( fWave, 1, 32, 0x5001006 );
    fWave.close();
    */


    UINT32 *pData0;
    UINT32 *pData1;
    UINT32 *pTempData;
    UINT32 mc_num;
    for( mc_num =0; mc_num < dpin96::OMNI_COUNT; mc_num++ ) {
      
      switch( mc_num ) {
      case 0:
	pData0 = new UINT32[(vecCount+1) * dpin96::VMC_CLC_CACHE_SIZE]; 
	memset( pData0, 0, (vecCount+1) * dpin96::VMC_CLC_CACHE_SIZE );
	pTempData = pData0;
	break;
      case 1:
	pData1 = new UINT32[(vecCount+1) * dpin96::VMC_CLC_CACHE_SIZE];
	memset( pData1, 0, (vecCount+1) * dpin96::VMC_CLC_CACHE_SIZE );
	pTempData = pData1;
	break;
      }
      
      // assuem restore pointer has been handle in other methods    
      // get all data
      pCardImp->run_DCM_96Bit_Xfer( startVecAddr,
				    vecCount,
				    pTempData,
				    mc_num,
				    0 );  
    }
    
#define _UT_DEBUG_ACTUAL_RAW
#ifdef _UT_DEBUG_ACTUAL_RAW
    fstream fOut_0;
    fstream fOut_1;
    UINT32 i,j;
    fOut_0.open( "raw_0.txt",  ios_base::out );
    pTempData = pData0;
    UINT32 iMax = vecCount * 3;
    for( i=0, j=0; i <= iMax; i++ ) {
      if( i % 3 == 0 ) {
	//if( i%cycSize == 0 ){
        //      j++;
        //  }
	  fOut_0 << setw(10)  << showbase << dec << j << "\t";
          fOut_0 << setw(10) << showbase << dec << (j/cycSize) << "\t";
          fOut_0 << setw(8) << showbase << hex << pTempData << "\t";
	  j++;
      }
      fOut_0 << showbase << hex << setw(10) << *pTempData << "\t";
      
      if( i % 3 == 2 ) {
          fOut_0 << endl;
      }
      pTempData++;
    }
    fOut_0.close();
    
    /*
    fOut_1.open( "raw_1.txt",  ios_base::out );
    pTempData = pData1;
    UINT32 iMax = vecCount * 3;
    for( i=0; i < iMax; i++ ) {
      if( i % 3 == 0 ) {
          fOut_1 << setw(10) << showbase << hex << (i%cycSize) << "\t";
          fOut_1 << setw(8) << showbase << hex << pTempData << "\t";
      }
      fOut_1 << showbase << hex << setw(10) << *pTempData << "\t";
      
      if( i % 3 == 2 ) {
	fOut_1 << endl;
    }
      pTempData++;
    }
    fOut_1.close();
    */
#endif    
    
    
    
    CSCDM_ChanData *pChanData = new CSCDM_ChanData;
    pCardImp->convActualWaveBuf( pData0,  pData1, vecCount, 
				 vecElementalSigID,
				 vecResID, 
				 vecChannel,
				 vecLevels,
				 deltaTime,
				 nSample,
				 startCyc,
				 cycSize,
				 pChanData);

    pChanData->convWaveScheme( vecElementalSigID,
			       vecChannel,
			       vecResID,
			       startCyc,
			       cycSize,
			       pSchemePerSite );
    
    fstream fScheme6;
    fScheme6.open( "WaveScheme_chan6.txt", ios_base::out );
    fScheme6 << pSchemePerSite->print( fScheme6, 1, 32, 0x5001006 );
    fScheme6.close(); 

    fstream fScheme33;
    fScheme33.open( "WaveScheme_chan33.txt", ios_base::out );
    fScheme33 << pSchemePerSite->print( fScheme33, 1, 32, 0x5001021 );
    fScheme33.close(); 

    fstream fScheme81;
    fScheme81.open( "WaveScheme_chan81.txt", ios_base::out );
    fScheme81 << pSchemePerSite->print( fScheme81, 1, 32, 0x5001051 );
    fScheme81.close();

    delete []pData0;
    delete []pData1;
    delete pChanData;


    if( pCardImp ){
        delete pCardImp;
        pCardImp = 0;
    }    

    return true;
}

void createSigGrp( vector<SignalID> &vecElementalSigID, 
		   vector<ResID>    &vecResID, 
		   vector<Channel>  &vecChannel, 
		   vector<double>   &vecLevels,
		   unsigned long mod,
		   unsigned long slot)
{
  vecElementalSigID.clear();
  vecResID.clear();
  vecChannel.clear();
  vecLevels.clear();

  csc::InstrumentTypeID instrumentTypeID= createInstrumentTypeID(csc::keInstrumentType_DPin96, 0);

  //IDATA_Grp_PINS = 'Sig0006 + Sig0007 + Sig0028 + Sig0033 +
  //                 Sig0012 + Sig0029 + Sig0034 + Sig0027 +
  //		     Sig0009 + Sig0036';	      
  csc::SignalID sig06 = createSignalID(instrumentTypeID, 1024 * 4 + 6);
  csc::SignalID sig07 = createSignalID(instrumentTypeID, 1024 * 4 + 7);    
  csc::SignalID sig28 = createSignalID(instrumentTypeID, 1024 * 4 + 28);
  csc::SignalID sig33 = createSignalID(instrumentTypeID, 1024 * 4 + 33);
  csc::SignalID sig54 = createSignalID(instrumentTypeID, 1024 * 4 + 54);
  csc::SignalID sig55 = createSignalID(instrumentTypeID, 1024 * 4 + 55);
  csc::SignalID sig76 = createSignalID(instrumentTypeID, 1024 * 4 + 76);
  csc::SignalID sig81 = createSignalID(instrumentTypeID, 1024 * 4 + 81);
  vecElementalSigID.push_back( sig06 );
  vecElementalSigID.push_back( sig07 );
  vecElementalSigID.push_back( sig28 );
  vecElementalSigID.push_back( sig33 );
  vecElementalSigID.push_back( sig54 );
  vecElementalSigID.push_back( sig55 );
  vecElementalSigID.push_back( sig76 );
  vecElementalSigID.push_back( sig81 );

  vecChannel.push_back( 6  );
  vecChannel.push_back( 7  );
  vecChannel.push_back( 28 );
  vecChannel.push_back( 33 );
  vecChannel.push_back( 54 );
  vecChannel.push_back( 55 );
  vecChannel.push_back( 76 );
  vecChannel.push_back( 81 );

  csc::ResID resID;
  setChassisInResID(resID,  csc::Chassis (mod));
  setSlotInResID(   resID,  csc::Slot(slot));
  vecResID.push_back( resID );
  vecResID.push_back( resID );
  vecResID.push_back( resID );
  vecResID.push_back( resID );
  vecResID.push_back( resID );
  vecResID.push_back( resID );
  vecResID.push_back( resID );
  vecResID.push_back( resID );
 
  // 75% and 25%
  vecLevels.push_back( 0.75 );
  vecLevels.push_back( 2.25 );
  
}

bool construct_site_act( UINT32 siteNum,
			 vector<SignalID> &vecGrpSigID,
			 vector<SignalID> &vecElementalSigID,
			 vector<Channel>  &vecChannel,
			 csc::CycleCount cycStart,
			 csc::CycleCount cycEnd,
			 CSCWaveSchemePerSite *pWaveSchemePerSite)
{

  pWaveSchemePerSite->setSite( siteNum );
  pWaveSchemePerSite->setPeriodResolution(19.53125e-12 );
  CSCWaveSchemeCycleCollection *pCycleCollection = new CSCWaveSchemeCycleCollection();
  if( construct_cycleCollection_act( vecGrpSigID, 
				     vecElementalSigID, 
				     vecChannel, 
				     cycStart,
				     cycEnd,
				     pCycleCollection )== false ) {
    delete pCycleCollection;
    return false;
  }

  pWaveSchemePerSite->setCycleCollection( pCycleCollection );
  return true;
}

bool construct_cycleCollection_act( vector<SignalID> &vecGrpSigID,
				    vector<SignalID> &vecElementalSigID,
				    vector<Channel> &vecChannel,
				    csc::CycleCount cycStart,
				    csc::CycleCount cycEnd,
				    CSCWaveSchemeCycleCollection *pCycleCollection  )
{
 
  csc::CycleCount index;
  for( index = cycStart; index <= cycEnd; ++index ) {

    CSCWaveSchemePerCycle *pWaveCycle = new CSCWaveSchemePerCycle;
    if (construct_cycle_act( index,
			     vecGrpSigID,
			     vecElementalSigID, 
			     vecChannel, 
			     pWaveCycle )== false ){
      delete pWaveCycle;
      return false;
    }
    pCycleCollection->insert( index, pWaveCycle );
  }
  return true;
}

  
bool construct_cycle_act( csc::CycleCount cyc,
			  std::vector<csc::SignalID> &vecGrpSigID,
			  std::vector<csc::SignalID> &vecElementalSigID,
			  std::vector<csc::Channel> &vecChannel,
			  CSCWaveSchemePerCycle *pWaveCycle )
{
  vector<SignalID>::const_iterator grp_iter;
  vector<SignalID>::const_iterator ele_iter;
  vector<Channel>::const_iterator  chan_iter;

  vector<SignalID> vecLocElementalSigID;
  vector<Channel>  vecLocChannel;

 
  for( grp_iter = vecGrpSigID.begin(), ele_iter = vecElementalSigID.begin(),
	 chan_iter = vecChannel.begin();
       grp_iter != vecGrpSigID.end();
       ++grp_iter, ++ele_iter, ++chan_iter ) {
    CSCWaveSchemePerSignals *pWaveSignal = new CSCWaveSchemePerSignals;
    vecLocElementalSigID.push_back( *ele_iter );
    vecLocChannel.push_back( *chan_iter );
    if( construct_signal_act( cyc, *grp_iter, 
			      vecLocElementalSigID, 
			      vecLocChannel, 
			      pWaveSignal ) == false ){
      delete pWaveSignal;
      return false;
    }
    vecLocElementalSigID.clear();
    vecLocChannel.clear();
    pWaveCycle->insert( *grp_iter, pWaveSignal ); 
  
  }
  return true;
}
 
 
bool construct_signal_act( CycleCount cyc,
			   SignalID grpSigID,
			   vector<SignalID> &vecElementalSigID,
			   vector<Channel> &vecChannel,
			   CSCWaveSchemePerSignals *pWaveSignal )
{

  vector<SignalID>::iterator sig_iter;
  vector<Channel>::iterator  chan_iter;
  if( vecChannel.size() != vecElementalSigID.size() ){
    return false;
  }

  for( sig_iter =  vecElementalSigID.begin(), chan_iter = vecChannel.begin();
       sig_iter != vecElementalSigID.end();
       ++sig_iter, ++chan_iter ) {
    CSCWaveSchemePerElemental *pSchemeElemental = new CSCWaveSchemePerElemental();
    if( construct_elemental_act( cyc, *sig_iter, *chan_iter,pSchemeElemental ) == false ){
      delete pSchemeElemental;
      return false;
    }
    pWaveSignal->insert( grpSigID, pSchemeElemental );
  }
  return true;
}
  
bool construct_elemental_act( CycleCount cyc,
			      SignalID elementalSigID,
			      Channel chanNum,
			      CSCWaveSchemePerElemental *pWaveElemental )
{
  /*
  csc::keTG_Edge tgEdge;
  for( tgEdge = csc::keTG_Edge_First; tgEdge <= csc::keTG_Edge_Last; ) {
    CSCWaveSchemePerEvent *pWaveEvent = new CSCWaveSchemePerEvent();
    pWaveEvent->setTG_Edge( tgEdge );
    // empty event

    pWaveElemental->insert( tgEdge, pWaveEvent );
    pWaveElemental->setChan( chanNum );
    pWaveElemental->setElementalSig( elementalSigID );
    
    tgEdge = (csc::keTG_Edge ) (tgEdge + 1 );
  }
  */
  return true;
}


