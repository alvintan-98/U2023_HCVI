#include <iostream>
#include <fstream>
#include "CSCFICMImpl.h"
#include "CSCFICMTbl.h"
#include "CSCFICMTblForce.h"
#include "CSCFICMTblCmp.h"
#include "CSCFICMTblDont.h"
#include "CSCWaveSchemePerEvent.h"
#include "CSCWaveSchemePerElemental.h"
#include "CSCWaveSchemePerSignals.h"
#include "CSCWaveSchemePerCycle.h"
#include "CSCWaveSchemeCycleCollection.h"
#include "CSCWaveSchemePerSite.h"

bool construct_WaveScheme( CSCWaveSchemePerSite *pSite);

bool testFICM();

bool testGetMapFunc( CSCWaveSchemePerSite *pSite );
bool testGetMapCycleCollection( CSCWaveSchemeCycleCollection *pCycCollection );
bool testGetMapCycle( CSCWaveSchemePerCycle *pCycle );
bool testGetMapSignals( CSCWaveSchemePerSignals *pSignal );
bool testGetMapElemental( CSCWaveSchemePerElemental *pElem );
bool testGetMapEvent( CSCWaveSchemePerEvent *pEvent );

bool testGetPtrFunc( CSCWaveSchemePerSite *pSite );
bool testGetPtrCycleCollection( CSCWaveSchemeCycleCollection *pCycCollection );
bool testGetPtrCycle( CSCWaveSchemePerCycle *pCycle );
bool testGetPtrSignals( CSCWaveSchemePerSignals *pSignal );
bool testGetPtrElemental( CSCWaveSchemePerElemental *pElem );
bool testGetPtrEvent( CSCWaveSchemePerEvent *pEvent );
bool testMemUsage();


bool construct_site( csc::UINT32 siteNum,
		     std::vector<csc::SignalID> &vecGrpSigID,
		     std::vector<csc::SignalID> &vecElementalSigID,
		     std::vector<csc::Channel>  &vecChannel,
		     CSCWaveSchemePerSite *pSite,
		     csc::CycleCount cycStart,
		     csc::CycleCount cycEnd);


bool construct_cycleCollection( std::vector<csc::SignalID> &vecGrpSigID,
				std::vector<csc::SignalID> &vecElementalSigID,
				std::vector<csc::Channel>    &vecChannel,
				CSCWaveSchemeCycleCollection *pCycleCollection,
				csc::CycleCount cycStart,
				csc::CycleCount cycEnd);

bool construct_cycle( csc::CycleCount cyc,
		      std::vector<csc::SignalID> &grpSigID, 
		      std::vector<csc::SignalID> &vecElementalSigID,
		      std::vector<csc::Channel> &vecChannel,
		      CSCWaveSchemePerCycle *pWaveCycle );

bool construct_signal( csc::CycleCount cyc,
		       csc::SignalID grpSigID,
		       std::vector<csc::SignalID> &vecElementalSigID,
		       std::vector<csc::Channel> &vecChannel,
		       CSCWaveSchemePerSignals *pWaveSignal );

bool construct_elemental( csc::CycleCount cyc,
			  csc::SignalID elementalSigID,
			  csc::Channel chanNum,
			  CSCWaveSchemePerElemental *pWaveElemental );

bool construct_edge( csc::UINT32 uiData,
		     csc::keTG_Edge tgEdge,
		     CSCWaveSchemePerEvent *pWaveEvent );

bool construct_edge_NRZ( csc::UINT32 uiData,
			 csc::keTG_Edge tgEdge,
			 CSCWaveSchemePerEvent *pWaveEvent );

bool construct_edge_RZ( csc::UINT32 uiData,
			csc::keTG_Edge tgEdge,
			CSCWaveSchemePerEvent *pWaveEvent );


using namespace std;
using namespace csc;

#define OUTPUT_DIR "."
#define OUTPUT_FILENAME "Out_UT_WaveScheme.txt"
#define GOLDEN_DIR "."
#define GOLDEN_FILENAME "GOLDEN_UT_WaveScheme.txt"

// global variable definition
const csc::SignalID  gSigID0     = 0x502;
const csc::SignalID  gSigID1     = 0x503;
const csc::SignalID  gElemSigID0 = 0x602;
const csc::SignalID  gElemSigID1 = 0x603;

const csc::keTG_Edge gTG_Edge0   = (csc::keTG_Edge) 0;
const csc::keTG_Edge gTG_Edge1   = (csc::keTG_Edge) 1;
const csc::keTG_Edge gTG_Edge2   = (csc::keTG_Edge) 2;
const csc::keTG_Edge gTG_Edge3   = (csc::keTG_Edge) 3;
fstream fOut;

int main()
{
 
  fOut.open ( OUTPUT_FILENAME, fstream::out );
  if ( !fOut.is_open() ) {
    cout << "Error can not open output file " << endl;
    return -1;
  }

  if( testFICM() == false ) {
    fOut << "Error at testFICM() " << endl;
    return -1;
  }

  CSCWaveSchemePerSite *pSite0 = new CSCWaveSchemePerSite;
  if( construct_WaveScheme(pSite0) == false ) {
    fOut << "Error at construct_WaveScheme" << endl;
    return -1;
  }


  fOut << "********** LastEvent *****" << endl;
  fOut << "Argument List Sig ID = " << gSigID0 << endl;
  fOut << "Elemental Sig ID = " << gElemSigID0 << endl;
  fOut << "Edge= " << gTG_Edge1 << endl;
  CycleCount currCyc = 0;
  CSCWaveSchemePerEvent *pLastEvent =pSite0->getLastEvent( currCyc, gSigID0, gElemSigID0, gTG_Edge1 );
  if( pLastEvent != 0 ){
    fOut << *pLastEvent;
  }


  fOut << "********** testGetMapFunc *****************" << endl;
  testGetMapFunc( pSite0 );

  fOut << "********** testGetPtrFunc *****************" << endl;
  testGetPtrFunc( pSite0 );

  delete pSite0;
  

  testMemUsage();
  
  return 0;
}

bool construct_WaveScheme( CSCWaveSchemePerSite *pSite)
{
  CSCWaveSchemePerEvent *pEvent0 = new CSCWaveSchemePerEvent;
  pEvent0->setForce( 0x0 );
  pEvent0->setInhibit( 0x1 );
  pEvent0->setCompare( 0x0 );
  pEvent0->setCmpWindow( 0x0 );
  pEvent0->setMask( 0x3 );
  pEvent0->setTsetTime( 0x3 );
  fOut << showbase << hex;
  fOut << "********** CSCWaveSchemePerEvent dump Event 0" << endl;
  fOut << *pEvent0 << endl;

  CSCWaveSchemePerEvent *pEvent1 = new CSCWaveSchemePerEvent;
  pEvent1->setForce( 0x0 );
  pEvent1->setInhibit( 0x0 );
  pEvent1->setCompare( 0x0 );
  pEvent1->setCmpWindow( 0x1 );
  pEvent1->setMask( 0x1 );
  pEvent1->setTsetTime( 0x12);
  fOut << "********** CSCWaveSchemePerEvent dump Event 1" << endl;
  fOut << *pEvent1 << endl;

  CSCWaveSchemePerEvent *pEvent2 = new CSCWaveSchemePerEvent;
  pEvent2->setForce( 0x1 );
  pEvent2->setInhibit( 0x0 );
  pEvent2->setCompare( 0x0 );
  pEvent2->setCmpWindow( 0x0 );
  pEvent2->setMask( 0x1 );
  pEvent2->setTsetTime( 0x20);
  fOut << "********** CSCWaveSchemePerEvent dump Event 2" << endl;
  fOut << *pEvent2 << endl;

  CSCWaveSchemePerEvent *pEvent3 = new CSCWaveSchemePerEvent();
  pEvent3->setForce( 0x0 );
  pEvent3->setInhibit( 0x1 );
  pEvent3->setCompare( 0x0 );
  pEvent3->setCmpWindow( 0x0 );
  pEvent3->setMask( 0x0 );
  pEvent3->setTsetTime( 0x25);
  fOut << "********** CSCWaveSchemePerEvent dump Event 3" << endl;
  fOut << *pEvent3 << endl;

  CSCWaveSchemePerElemental *pElemental0 = new CSCWaveSchemePerElemental;  
  pElemental0->setElementalSig( gElemSigID0 );
  pElemental0->setTestResult( true );
  pElemental0->setChan( 0 );
  
  pElemental0->insert( gTG_Edge0, pEvent0 );
  pElemental0->insert( gTG_Edge1, pEvent2 );
  fOut << "********** CSCWaveSchemePerElemental dump signal 0" << endl;
  fOut << *pElemental0 << endl;

  CSCWaveSchemePerElemental *pElemental1 = new CSCWaveSchemePerElemental;  
  pElemental1->setElementalSig( gElemSigID1 );
  pElemental1->setTestResult( true );
  pElemental1->setChan( 1 );
  pElemental1->insert( gTG_Edge1, pEvent1 );
  pElemental1->insert( gTG_Edge3, pEvent3 );
  fOut << "********** CSCWaveSchemePerElemental dump signal 1" << endl;
  fOut << *pElemental1 << endl;

  CSCWaveSchemePerSignals *pPerSignals0 = new CSCWaveSchemePerSignals;
  pPerSignals0->insert( gSigID0 , pElemental0 );
  pPerSignals0->insert( gSigID0 , pElemental1 );
  fOut << "********** CSCWaveSchemePerSignals dump signal 0" << endl;
  fOut << *pPerSignals0 << endl;


  CSCWaveSchemePerCycle *pCycle0 = new CSCWaveSchemePerCycle;
  // construct signal id
  pCycle0->setPeriod( 2 );
  pCycle0->insert( gSigID0, pPerSignals0 );
  fOut << "********** CSCWaveSchemePerCycle dump pCycle0 " << endl;
  fOut << *pCycle0 << endl;

  CSCWaveSchemeCycleCollection *pCycCollection = new CSCWaveSchemeCycleCollection;
  pCycCollection->insert(0, pCycle0);
  fOut << "********** CSCWaveSchemeCycleCollection dump CycCollection0 " << endl;
  fOut << *pCycCollection << endl;
  
  pSite->setSite( 0 );
  pSite->setPeriodResolution( 0.000000010 );
  pSite->setCycleCollection( pCycCollection );
  fOut << "********** CSCWaveSchemePerSite dump Site 0" << endl;
  fOut << *pSite << endl;
  return true;
}

bool testGetMapFunc( CSCWaveSchemePerSite *pSite )
{
  fOut << "<**TestGetFunc " << endl;
  CSCWaveSchemeCycleCollection *pCycCollection= pSite->getCycleCollection();
  //fOut << *pCycCollection << endl;
  if( testGetMapCycleCollection( pCycCollection ) == false ) {
    cerr << "Error at testGetMapCycleCollection" << endl;
    return false;
  }

  fOut << "**>" << endl;
  return true;
}

bool testGetMapCycleCollection( CSCWaveSchemeCycleCollection *pCycCollection )
{
  fOut << "<**testGetCycCollection" << endl;
  
  std::map<csc::CycleCount, CSCWaveSchemePerCycle *> mapCycleScheme;
  std::map<csc::CycleCount, CSCWaveSchemePerCycle *>::iterator iter;
  mapCycleScheme =pCycCollection->getMapPerCycle();

  for( iter = mapCycleScheme.begin();
       iter != mapCycleScheme.end();
       ++iter ) {
    
    if( testGetMapCycle( iter->second ) == false ) {
      cerr << "Error testGetCycleCollection " << endl;
      return false;
    }

  }
  fOut << "**>" << endl;
  return true;
}
bool testGetMapCycle( CSCWaveSchemePerCycle *pCycle )
{
  fOut << "<**TestGetCycle" << endl;
  fOut << *pCycle << endl;
  map<csc::SignalID, CSCWaveSchemePerSignals *> mapSignal;
  map<csc::SignalID, CSCWaveSchemePerSignals *>::iterator mapSig_iter;

  mapSignal = pCycle->getMapPerSignals();
  for( mapSig_iter = mapSignal.begin();
       mapSig_iter != mapSignal.end();
       ++mapSig_iter ) {
    if ( testGetMapSignals( mapSig_iter->second ) == false) {
      fOut << "Error at testGetMapSignals " << endl;
      return false;
    }    
  }
  fOut << "**>" << endl;
  return true;
}

bool testGetMapSignals( CSCWaveSchemePerSignals *pSignal ) 
{
  fOut << "<**TestGetSignals" << endl;
  map<csc::SignalID,CSCWaveSchemePerElemental *> mapToElemental;
  map<csc::SignalID,CSCWaveSchemePerElemental *>::iterator iter;
         
  mapToElemental = pSignal->getMaptoElemental();
  for( iter = mapToElemental.begin();
       iter != mapToElemental.end();
       ++iter ) {
    if( testGetMapElemental( iter->second ) == false ) {
      fOut << "Error at testGetMapElemental " << endl;
      return false;
    }
  }

  fOut << "**>" << endl;
  return true;
}

bool testGetMapElemental( CSCWaveSchemePerElemental *pElem ) 
{
  fOut << "<**TestGetElemental" << endl;
  map<UINT32, CSCWaveSchemePerEvent *> mapEvent;
  map<UINT32, CSCWaveSchemePerEvent *>::iterator iter;
  mapEvent = pElem->getMapWaveformEdge();
  for( iter = mapEvent.begin();
       iter != mapEvent.end();
       ++iter ) {
    if( testGetMapEvent( iter->second ) == false ) {
      fOut << "Error at testGetMapEvent " << endl;
      return false;
    }

  }
  fOut << "**>" << endl;
  return true;
}

bool testGetMapEvent( CSCWaveSchemePerEvent *pEvent )
{
  fOut << "<**TestGetEvent" << endl;
  fOut << *pEvent;
  fOut << "**>" << endl;
  return true;
}

bool testGetPtrFunc( CSCWaveSchemePerSite *pSite )
{
  fOut << "<==TestGetPtrFunc" << endl;
  CSCWaveSchemeCycleCollection *pCycCollection = pSite->getCycleCollection();
  if( pCycCollection != 0 ) {
    if (testGetPtrCycleCollection( pCycCollection )== false ) {
      fOut << "Error at testGetPtrCycleCollection " << endl;
      return false;
    }
  } else {
    fOut << "Error at testGetPtrFunc " << endl;
    return false;
  }
  fOut << "==>" << endl;
  return true;
}

bool testGetPtrCycleCollection( CSCWaveSchemeCycleCollection *pCycCollection )
{
  fOut << "<==TestGetPtrCycleCollection" << endl;
  CSCWaveSchemePerCycle *pCyc = pCycCollection->getPerCycle( 0 );
  if( pCyc != 0 ) {
    if( testGetPtrCycle( pCyc ) == false ) {
      fOut << "Error at testGetPtrCycle " << endl;
      return false;
    }
  } else {
    fOut << "Error at testGetPtrCycleCollection " << endl;
    return false;
  }
  fOut << "==>" << endl;
  return true;
}

bool testGetPtrCycle( CSCWaveSchemePerCycle *pCycle )
{
  fOut << "<==TestGetPtrCycle" << endl;

  CSCWaveSchemePerSignals *pSignals = pCycle->getPerSignal( gSigID0 );
  if( pSignals != 0 ) {
    if (testGetPtrSignals( pSignals ) == false ) {
      fOut << "Error at testGetPtrSignals" << endl;
      return false;
    }
  } else {
    fOut << "Error at testGetPtrCycle" << endl;
    return false;
  }
  fOut << "==>" << endl;
  return true;
}
bool testGetPtrSignals( CSCWaveSchemePerSignals *pSignal )
{
  fOut << "<==TestGetPtrSignals" << endl;
  CSCWaveSchemePerElemental *pElemental = pSignal->getElemental( gSigID0 );
  if( pElemental != 0 ) {
    if( testGetPtrElemental( pElemental ) == false ) {
      fOut << "Error at testGetPtrElemental" << endl;
      return false;
    }
  } else {
    fOut << "Error at testGetPtrSignals" << endl;
    return false;
  }
  fOut << "==>" << endl;
  return true;
}
bool testGetPtrElemental( CSCWaveSchemePerElemental *pElem )
{
  fOut << "<==TestGetPtrEvent" << endl;
  CSCWaveSchemePerEvent *pEvent = pElem->getEdgeData( gTG_Edge0 );
  if( pEvent != 0 ) {
    if( testGetPtrEvent( pEvent ) == false ) {
      fOut << "Error at testGetPtrEvent" << endl;
      return false;
    }
  } else {
    fOut << "Error at testGetPtrElemental" << endl;
    return false;
  }
  fOut << "==>" << endl;
  return true;
}

bool testGetPtrEvent( CSCWaveSchemePerEvent *pEvent )
{
  fOut << "<==TestGetPtrEvent" << endl;
  fOut << *pEvent;
  fOut << "==>" << endl;
  return true;
}

bool testFICM()
{
  CSCFICMImpl *ptr;
  ptr = CSCFICMImpl::getInstance();

  const int data_size = 2;
  UINT08 data_src[data_size];
  // comp low
  cout << "*** FICM Compare Low ***" << endl;
  data_src[0]= 0x4;
  data_src[1]= 0x0;
  cout << ptr->getEvent( data_src[0], data_size ) << endl;
  cout << ptr->getEventName( data_src[0], data_size ) << endl;
  cout << endl;

  // comp mid band
  cout << "*** FICM Compare Mid Band ***" << endl;
  data_src[0] = 0x14;
  data_src[1] = 0x0;
  cout << ptr->getEvent( data_src[0], data_size ) << endl;
  cout << ptr->getEventName( data_src[0], data_size ) << endl;
  cout << endl;
 
  cout << "*** FICM Compare Valid ***" << endl;
  data_src[0] = 0x24;
  data_src[1] = 0x0;
  cout << ptr->getEvent( data_src[0], data_size ) << endl;
  cout << ptr->getEventName( data_src[0], data_size ) << endl;
  cout << endl;

  cout << "*** FICM Compare High ***" << endl;
  data_src[0] = 0x34;
  data_src[1] = 0x0;
  cout << ptr->getEvent( data_src[0], data_size ) << endl;
  cout << ptr->getEventName( data_src[0], data_size ) << endl;
  cout << endl;

  cout << "*** FICM Force Down ***" << endl;
  data_src[0] = 0x0;
  data_src[1] = 0x1;
  cout << ptr->getEvent( data_src[0], data_size ) << endl;
  cout << ptr->getEventName( data_src[0], data_size ) << endl;  
  cout << endl;

  cout << "*** FICM Force Up ***" << endl;
  data_src[0] = 0x1;
  data_src[1] = 0x1;
  cout << ptr->getEvent( data_src[0], data_size ) << endl;
  cout << ptr->getEventName( data_src[0], data_size ) << endl;  
  cout << endl;

  cout << "*** FICM Force VTT ***" << endl;
  data_src[0] = 0x2;
  data_src[1] = 0x1;
  cout << ptr->getEvent( data_src[0], data_size ) << endl;
  cout << ptr->getEventName( data_src[0], data_size ) << endl;  
  cout << endl;

  cout << "*** FICM Force SV ***" << endl;
  data_src[0] = 0x3;
  data_src[1] = 0x1;
  cout << ptr->getEvent( data_src[0], data_size ) << endl;
  cout << ptr->getEventName( data_src[0], data_size ) << endl;  
  cout << endl;

  cout << "*** FICM Force Off(HiZ) ***" << endl;
  data_src[0] = 0x4;
  data_src[1] = 0x3;
  cout << ptr->getEvent( data_src[0], data_size ) << endl;
  cout << ptr->getEventName( data_src[0], data_size ) << endl;  
  cout << endl;

  cout << "*** FICM Force DC ***" << endl;
  data_src[0] = 0xC;
  data_src[1] = 0x3;
  cout << ptr->getEvent( data_src[0], data_size ) << endl;
  cout << ptr->getEventName( data_src[0], data_size ) << endl;  
  cout << endl;

  return true;
}

bool testMemUsage()
{
  CSCWaveSchemePerSite *pSite = new CSCWaveSchemePerSite;

  UINT32 siteNum =0;
  vector<csc::SignalID> vecElementalSig;
  vector<csc::Channel>  vecChannel;

  for( int i=0; i < 56; i++ ) {
    vecElementalSig.push_back( 0x8000 + i );
    vecChannel.push_back( i );

  }

  //char tempChar[32];
  //cout << "before construction" << endl;
  //fflush(stdout); 
  //fgets(tempChar,32, stdin );
  construct_site( siteNum,
		  vecElementalSig,
		  vecElementalSig,
		  vecChannel,
		  pSite,
		  0,
		  1024);
		

  //cout << "after construction" << endl;
  //fflush(stdout);
  //fgets(tempChar, 32, stdin );
  delete pSite;
  return true;
}

bool construct_site( UINT32 siteNum,
		     vector<SignalID> &vecGrpSigID,
		     vector<SignalID> &vecElementalSigID,
		     vector<Channel>  &vecChannel,
		     CSCWaveSchemePerSite *pSite,
		     csc::CycleCount cycStart,
		     csc::CycleCount cycEnd)
{

  pSite->setSite( siteNum );
  pSite->setPeriodResolution(19.53125e-12 );
  CSCWaveSchemeCycleCollection *pCycleCollection = new CSCWaveSchemeCycleCollection();
  if( construct_cycleCollection( vecGrpSigID, vecElementalSigID, 
				 vecChannel, pCycleCollection,
				 cycStart, cycEnd )== false ) {
    delete pCycleCollection;
    return false;
  }

  pSite->setCycleCollection( pCycleCollection );
  return true;
}

bool construct_cycleCollection( vector<SignalID> &vecGrpSigID,
				vector<SignalID> &vecElementalSigID,
				vector<Channel> &vecChannel,
				CSCWaveSchemeCycleCollection *pCycleCollection,
				csc::CycleCount cycStart,
				csc::CycleCount cycEnd )
{
 
  csc::CycleCount index;
  for( index = cycStart; index <= cycEnd; ++index ) {

    CSCWaveSchemePerCycle *pWaveCycle = new CSCWaveSchemePerCycle;
    if (construct_cycle( index,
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

  
bool construct_cycle( csc::CycleCount cyc,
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
    if( construct_signal( cyc, *grp_iter, 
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
 
 
bool construct_signal( CycleCount cyc,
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
    if( construct_elemental( cyc, *sig_iter, *chan_iter,pSchemeElemental ) == false ){
      delete pSchemeElemental;
      return false;
    }
    pWaveSignal->insert( grpSigID, pSchemeElemental );
  }
  return true;
}
  
bool construct_elemental( CycleCount cyc,
			  SignalID elementalSigID,
			  Channel chanNum,
			  CSCWaveSchemePerElemental *pWaveElemental )
{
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
  return true;
}


bool construct_edge( UINT32 uiData, 
		     csc::keTG_Edge tgEdge,
		     CSCWaveSchemePerEvent *pWaveEvent )
{
  int uiMode =0;
  if( uiMode== 0 ) {
    // RZ_MODE
    construct_edge_RZ( uiData,
		       tgEdge,
		       pWaveEvent );
      


  } else {
    // NRZ mode
    construct_edge_NRZ( uiData,
			tgEdge,
			pWaveEvent );

  }
  return true;
}

bool construct_edge_NRZ( csc::UINT32 uiData,
			 csc::keTG_Edge tgEdge,
			 CSCWaveSchemePerEvent *pWaveEvent )
{
  if( uiData == 0 ) {
    // data = 0
    switch( tgEdge ) {
    case keTG_Edge_T0:
      // 0x100
      pWaveEvent->setTsetTime( 0x100 );      
      // LVM_HIZ
      pWaveEvent->setMask( 0x1 );
      pWaveEvent->setInhibit( 0x0 );
      break;
    case keTG_Edge_T1:
      // 0x200
      pWaveEvent->setTsetTime( 0x200 );
      //DLV_N_PRE_Z
      pWaveEvent->setMask( 0x1 );
      pWaveEvent->setForce( 0x0 );
      break;
    case keTG_Edge_T2:
      pWaveEvent->setTsetTime( 0x300 );
      // DC
      pWaveEvent->setMask(0x3);
      pWaveEvent->setInhibit(0x3);
      break;
    case keTG_Edge_T3:
      pWaveEvent->setTsetTime( 0x400 );
      // ELVN_MLO
      pWaveEvent->setMask(0x3);
      pWaveEvent->setInhibit(0x3);
      break;
    default:
      return false;
    }
  } else if (uiData == 1 ) {
    // data = 1

    switch( tgEdge ) {
    case keTG_Edge_T0:
      // 0x100
      pWaveEvent->setTsetTime( 0x100 );      
      // LVM_HIZ
      pWaveEvent->setMask( 0x1 );
      pWaveEvent->setInhibit( 0x0 );
      break;
    case keTG_Edge_T1:
      // 0x200
      pWaveEvent->setTsetTime( 0x200 );
      //DLV_N_PRE_Z
      pWaveEvent->setMask( 0x1 );
      pWaveEvent->setForce( 0x1 );
      break;
    case keTG_Edge_T2:
      pWaveEvent->setTsetTime( 0x300 );
      // DC
      pWaveEvent->setMask(0x3);
      pWaveEvent->setInhibit(0x3);
      break;
    case keTG_Edge_T3:
      pWaveEvent->setTsetTime( 0x400 );
      // ELVN_MLO
      pWaveEvent->setMask(0x3);
      pWaveEvent->setInhibit(0x3);
      break;
    default:
      return false;
    }
  } else if (uiData == 2 ) {
    // data = Z

    switch( tgEdge ) {
    case keTG_Edge_T0:
      // 0x100
      pWaveEvent->setTsetTime( 0x100 );      
      // LVM_HIZ
      pWaveEvent->setMask( 0x1 );
      pWaveEvent->setInhibit( 0x0 );
      break;
    case keTG_Edge_T1:
      // 0x200
      pWaveEvent->setTsetTime( 0x200 );
      //DLV_N_PRE_Z
      // ????
      pWaveEvent->setMask( 0x3 );
      pWaveEvent->setInhibit( 0x1 );
      //pWaveEvent->setForce( 0x0 );
      break;
    case keTG_Edge_T2:
      pWaveEvent->setTsetTime( 0x300 );
      // DC
      pWaveEvent->setMask(0x3);
      pWaveEvent->setInhibit(0x3);
      break;
    case keTG_Edge_T3:
      pWaveEvent->setTsetTime( 0x400 );
      // ELVN_MLO
      pWaveEvent->setMask(0x3);
      pWaveEvent->setInhibit(0x3);
      break;
    default:
      return false;
    }
  }
  return true;
}


bool construct_edge_RZ( csc::UINT32 uiData,
			csc::keTG_Edge tgEdge,
			CSCWaveSchemePerEvent *pWaveEvent )
{
  if( uiData == 0 ) {
    // data = 0 
    switch( tgEdge ) {
    case keTG_Edge_T0:
      pWaveEvent->setTsetTime( 0x150 );
      // LVM_HIZ
      pWaveEvent->setMask( 0x1 );
      pWaveEvent->setInhibit( 0x0 );
      break;
    case keTG_Edge_T1:
      pWaveEvent->setTsetTime( 0x250 );
      // DLV_N_PRE_Z
      pWaveEvent->setMask( 0x3 );
      //pWaveEvent->setForce( 0x0 );
      pWaveEvent->setInhibit( 0x1 );
      break;
    case keTG_Edge_T2:
      pWaveEvent->setTsetTime( 0x350 );
      // DC
      pWaveEvent->setMask(0x3);
      pWaveEvent->setInhibit(0x3);
      break;
    case keTG_Edge_T3:
      pWaveEvent->setTsetTime( 0x450 );
      // ELVN_MLO
      pWaveEvent->setMask(0x3);
      pWaveEvent->setInhibit(0x3);
      break;
    default:
      return false;
    }
  } else if (uiData== 1) {
    // data = 1
    switch( tgEdge ) {
    case keTG_Edge_T0:
      pWaveEvent->setTsetTime( 0x150 );
      // LVM_HIZ
      pWaveEvent->setMask( 0x1 );
      pWaveEvent->setInhibit( 0x0 );
      break;
    case keTG_Edge_T1:
      pWaveEvent->setTsetTime( 0x250 );
      // DL
      pWaveEvent->setMask( 0x1);
      pWaveEvent->setForce( 0x0 );
      break;
    case keTG_Edge_T2:
      pWaveEvent->setTsetTime( 0x350 );
      // DH
      pWaveEvent->setMask( 0x1);
      pWaveEvent->setForce( 0x1 );
      break;
    case keTG_Edge_T3:
      pWaveEvent->setTsetTime( 0x450 );
      // DL
      pWaveEvent->setMask( 0x1);
      pWaveEvent->setForce( 0x0 );
      break;
    default:
      return false;
    }
  } else if (uiData == 2) {
    // data = Z
    switch( tgEdge ) {
    case keTG_Edge_T0:
      pWaveEvent->setTsetTime( 0x150 );
      // LVM_HIZ
      pWaveEvent->setMask( 0x1 );
      pWaveEvent->setInhibit( 0x0 );
      break;
    case keTG_Edge_T1:
      pWaveEvent->setTsetTime( 0x250 );
      // N_PRE_Z
      pWaveEvent->setMask( 0x3 );
      pWaveEvent->setForce( 0x1 );
      break;
    case keTG_Edge_T2:
      pWaveEvent->setTsetTime( 0x350 );
      // DC
      pWaveEvent->setMask(0x3);
      pWaveEvent->setInhibit(0x3);
      break;
    case keTG_Edge_T3:
      pWaveEvent->setTsetTime( 0x450 );
      // ELVN_MLO
      pWaveEvent->setMask(0x3);
      pWaveEvent->setInhibit(0x3);
      break;
    default:
      return false;
    }
  }
  return true;
}
