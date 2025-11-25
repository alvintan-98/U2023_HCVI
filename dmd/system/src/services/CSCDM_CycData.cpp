#include "CSCDM_CycData.h"

using namespace std;
using namespace csc;

CSCDM_CycData::CSCDM_CycData()
{

}

CSCDM_CycData::CSCDM_CycData( CSCDM_CycData & src )
{
  map< csc::CycleCount, CSCDM_DeltaData *>::iterator iter;
  for( iter =  src.m_mapCycDelta.begin();
       iter != src.m_mapCycDelta.end();
       ++iter ) {
    m_mapCycDelta.insert( make_pair( iter->first, iter->second ) );
  }

}

CSCDM_CycData::~CSCDM_CycData()
{
  map< CycleCount, CSCDM_DeltaData *>::iterator iter;
  for( iter =  m_mapCycDelta.begin();
       iter != m_mapCycDelta.end();
       ++iter ) {
    delete iter->second;
  }
  m_mapCycDelta.clear();

}

CSCDM_CycData & CSCDM_CycData::operator = ( CSCDM_CycData & rhs )
{
  if( this != &rhs ) {
    map< CycleCount, CSCDM_DeltaData *>::iterator iter;
    for( iter =  rhs.m_mapCycDelta.begin();
	 iter != rhs.m_mapCycDelta.end();
	 ++iter ) {
      m_mapCycDelta.insert( make_pair( iter->first, iter->second));
    }
  }

  return *this;
}


void CSCDM_CycData::insert( csc::CycleCount cyc, double deltaT, csc::UINT32 event )
{
  map< CycleCount, CSCDM_DeltaData *>::iterator iter;
  iter = m_mapCycDelta.find( cyc );
  if( iter == m_mapCycDelta.end() ) {
    // no found
    CSCDM_DeltaData *pMyDelta = new CSCDM_DeltaData;
    pMyDelta->insertData( deltaT, event );
    m_mapCycDelta.insert( make_pair( cyc, pMyDelta ));
  }else {
    // found
    iter->second->setData( deltaT, event );
  }
  return;
}


void CSCDM_CycData::setData( csc::CycleCount cyc, double deltaT, csc::UINT32 event )
{
  map< CycleCount, CSCDM_DeltaData *>::iterator iter;
  iter = m_mapCycDelta.find( cyc );
  if( iter != m_mapCycDelta.end() ) {
    iter->second->setData( deltaT, event );
  }else {
    insert( cyc, deltaT, event );
  }
  return;
}

void CSCDM_CycData::optimizeEvent()
{
  map< csc::CycleCount, CSCDM_DeltaData * >::iterator iter;
  for( iter =  m_mapCycDelta.begin();
       iter != m_mapCycDelta.end();
       ++iter ) {
    iter->second->optimizeEvent();
  }

}

void CSCDM_CycData::getOptimizeEventMap( csc::CycleCount cyc, std::map<double, csc::UINT32>& mapOptData)
{
  map< CycleCount, CSCDM_DeltaData *>::iterator iter;
  iter = m_mapCycDelta.find( cyc );
  if( iter != m_mapCycDelta.end() ) {
    iter->second->getOptimizeEventMap( mapOptData );
  }
}

