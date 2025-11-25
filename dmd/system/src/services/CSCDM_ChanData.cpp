#include "CSCDM_ChanData.h"

using namespace std;
using namespace csc;

CSCDM_ChanData::CSCDM_ChanData():
  m_deltaTime(0)
{

}
  
CSCDM_ChanData::CSCDM_ChanData( CSCDM_ChanData & src )
{
  m_deltaTime = src.m_deltaTime;
  map<UINT32, CSCDM_CycData *>::iterator iter;
  for( iter =  src.m_mapChanCyc.begin();
       iter != src.m_mapChanCyc.end();
       ++iter ) {
    m_mapChanCyc.insert( make_pair( iter->first, iter->second));
  }

}
  
CSCDM_ChanData::~CSCDM_ChanData()
{
  map<UINT32, CSCDM_CycData *>::iterator iter;
  for( iter =  m_mapChanCyc.begin();
       iter != m_mapChanCyc.end();
       ++iter ) {
    delete iter->second;
  }  
  m_mapChanCyc.clear();

}

  
CSCDM_ChanData & CSCDM_ChanData::operator = ( CSCDM_ChanData & rhs )
{
  if( this != &rhs ) {
    m_deltaTime = rhs.m_deltaTime;
    map<UINT32, CSCDM_CycData *>::iterator iter;
    for( iter =  rhs.m_mapChanCyc.begin();
	 iter != rhs.m_mapChanCyc.end();
	 ++iter ) {
      m_mapChanCyc.insert( make_pair( iter->first, iter->second));
    }
  }
  return *this;
}


void CSCDM_ChanData::setDeltaTime( double deltaTime )
{
  m_deltaTime = deltaTime;
}


void CSCDM_ChanData::insert( csc::UINT32 chan, csc::CycleCount cyc, double deltaT, csc::UINT32 event )
{

  map<UINT32, CSCDM_CycData *>::iterator iter;
  iter = m_mapChanCyc.find( chan );
  if( iter == m_mapChanCyc.end() ) {
    // no found
    CSCDM_CycData *pCycData = new CSCDM_CycData;
    pCycData->insert( cyc, deltaT, event );
    m_mapChanCyc.insert( make_pair( chan, pCycData ));
  } else {
    // found
    iter->second->setData( cyc, deltaT, event );
  }
  return;

}


void CSCDM_ChanData::setData( csc::UINT32 chan, csc::CycleCount cyc, double deltaT, csc::UINT32 event )
{
  map<UINT32, CSCDM_CycData *>::iterator iter;
  iter =m_mapChanCyc.find( chan );
  if ( iter != m_mapChanCyc.end() ) {
    iter->second->setData( cyc, deltaT, event );
    return;
  }
  insert( chan, cyc, deltaT, event );

}

void CSCDM_ChanData::optimizeEvent()
{
  map<UINT32, CSCDM_CycData *>::iterator iter;
  for( iter = m_mapChanCyc.begin();
       iter != m_mapChanCyc.end();
       ++iter ) {
    iter->second->optimizeEvent();
  }
}

void CSCDM_ChanData::getOptimizeEventMap( UINT32 chan, CycleCount cyc, map<double, UINT32>& mapOptData)
{
  map<UINT32, CSCDM_CycData *>::iterator iter;
  iter = m_mapChanCyc.find( chan );
  if( iter != m_mapChanCyc.end() ) {
    iter->second->getOptimizeEventMap( cyc, mapOptData );
  }

}


bool CSCDM_ChanData::convWaveScheme(  vector<SignalID> &vecElementalSigID,
				      vector<ResID> &vecResID,
				      vector<Channel> &vecChannel, 
				      csc::CycleCount startCyc,
				      csc::CycleCount cycSize,
				      CSCWaveSchemePerSite *pSchemePerSite )
{
  CSCWaveSchemeCycleCollection *pCycleCollection = pSchemePerSite->getCycleCollection();
  if( pCycleCollection ) {
    if( wave_construct_cycleCollection( pSchemePerSite,
					vecElementalSigID,
					vecResID,
					vecChannel,
					startCyc,
					cycSize,
					pCycleCollection ) == false ) {
      return false;
    }
  }
  return true;
}

  
bool CSCDM_ChanData::wave_construct_cycleCollection( CSCWaveSchemePerSite *pSchemePerSite,
						     vector<SignalID> &vecElementalSigID,
						     vector<ResID> &vecResID,
						     vector<Channel> &vecChannel,
						     csc::CycleCount cycStart,
						     csc::CycleCount cycSize,
						     CSCWaveSchemeCycleCollection *pCycleCollection )
{
  csc::CycleCount cycCnt;
  csc::CycleCount maxCycCnt = cycStart + cycSize;
  for( cycCnt = cycStart; cycCnt < maxCycCnt; cycCnt++ ) {
    CSCWaveSchemePerCycle *pSchemeCycle = pCycleCollection->getPerCycle( cycCnt );
    if( pSchemeCycle ) {
      if( wave_construct_cycle( pSchemePerSite, 
				vecElementalSigID,
				vecResID,
				vecChannel,
				cycCnt,
				pSchemeCycle ) == false ) {
	return false;
      }
    }
  }

  return true;
}
bool CSCDM_ChanData::wave_construct_cycle( CSCWaveSchemePerSite *pSchemePerSite,
					   vector<SignalID> &vecElementalSigID,
					   vector<ResID> &vecResID,
					   vector<Channel> &vecChannel,
					   CycleCount currCyc,
					   CSCWaveSchemePerCycle *pSchemeCycle )
{
  vector<SignalID>::const_iterator sig_iter;
  vector<Channel>::const_iterator chan_iter;
  vector<ResID>::const_iterator res_iter;
  for( sig_iter =  vecElementalSigID.begin(), chan_iter = vecChannel.begin(), res_iter= vecResID.begin();
       sig_iter != vecElementalSigID.end();
       ++sig_iter, ++chan_iter, ++res_iter) {
    CSCWaveSchemePerSignals *pSchemeSignals = pSchemeCycle->getPerSignal( *sig_iter );
    if( pSchemeSignals ) {
      csc::SignalID sigID = *sig_iter;
      csc::Channel  chan  = *chan_iter;
      csc::ResID   resID  = *res_iter;
      if( wave_construct_signals( pSchemePerSite,
				  sigID,
				  chan,
				  resID,
				  currCyc,
				  pSchemeSignals )== false ) {
	return false;
      }
    }
  }
  
  return true;
}

bool CSCDM_ChanData::wave_construct_signals( CSCWaveSchemePerSite *pSchemePerSite,
					     SignalID &elementalSigID,
					     Channel  &channel,
					     csc::ResID resID,
					     CycleCount currCyc,
					     CSCWaveSchemePerSignals *pSchemeSignal )
{

  CSCWaveSchemePerElemental *pSchemeElemental = pSchemeSignal->getElemental( elementalSigID );
  if( pSchemeElemental ) {
    if( wave_construct_elemental( pSchemePerSite,
				  elementalSigID,
				  channel,
				  resID,
				  currCyc,
				  pSchemeElemental ) == false ) {
      return false;
    }

  }
  return true;
}

bool CSCDM_ChanData::wave_construct_elemental( CSCWaveSchemePerSite *pSchemePerSite,
					       SignalID &elementalSigID,
					       Channel &channel,
					       csc::ResID resID,
					       CycleCount currCyc,
					       CSCWaveSchemePerElemental *pSchemeElemental )
{
  
  map<double, UINT32> mapOptData;
  map<double, UINT32>::iterator iter;
  getOptimizeEventMap( channel, currCyc,  mapOptData);
  double periodResolution = pSchemePerSite->getPeriodResolution();
  
  pSchemeElemental->setChan( channel );
  pSchemeElemental->setElementalSig(elementalSigID); 
  pSchemeElemental->setResID( resID );

  UINT32 i;
  for( iter=  mapOptData.begin(), i=0;
       iter!= mapOptData.end();
       ++iter, i++) {
    double deltaT   = iter->first;
    deltaT = deltaT *  m_deltaTime;
    UINT32 tSetTime = (UINT32 ) (deltaT / periodResolution);
    UINT08 transData= (UINT08) (iter->second & 0xff );
    CSCWaveSchemePerEvent *pWaveEvent = new CSCWaveSchemePerEvent();
    pWaveEvent->setTG_Edge( i );
    pWaveEvent->setTsetTime( tSetTime);
    pWaveEvent->setTrans( transData );

    // empty event
    if( pSchemeElemental->insert( i, pWaveEvent ) == false ) {
      delete pWaveEvent;
      return false;
    }

  }
  return true;
}

