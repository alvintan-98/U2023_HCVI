#include "CSCDM_DeltaData.h"
#include <iostream>

using namespace std;
using namespace csc;
  
UINT32 CSCDM_DeltaData::m_uiNSample = 0;

CSCDM_DeltaData::CSCDM_DeltaData():
  m_dIncDelta(0)
{

}
  
CSCDM_DeltaData::CSCDM_DeltaData( CSCDM_DeltaData & src )
{
  m_dIncDelta = src.m_dIncDelta;
  map< double, UINT32 >::iterator iter;
  for( iter =  src.m_mapData.begin();
       iter != src.m_mapData.end();
       ++iter ) {
    m_mapData.insert( make_pair( iter->first, iter->second) );
  }

  for( iter =  src.m_mapOptData.begin();
       iter != src.m_mapOptData.end();
       ++iter ) {
    m_mapOptData.insert( make_pair( iter->first, iter->second) );
  }

}
  
CSCDM_DeltaData::~CSCDM_DeltaData()
{
  m_mapData.clear();
  m_mapOptData.clear();

}
  

CSCDM_DeltaData & CSCDM_DeltaData::operator = ( CSCDM_DeltaData & rhs )
{
  if( this != &rhs ) {
    m_dIncDelta = rhs.m_dIncDelta;
    map< double, UINT32 >::iterator iter;
    for( iter =  rhs.m_mapData.begin();
	 iter != rhs.m_mapData.end();
	 ++iter ) {
      m_mapData.insert( make_pair( iter->first, iter->second) );
    }
    
    for( iter =  rhs.m_mapOptData.begin();
	 iter != rhs.m_mapOptData.end();
	 ++iter ) {
      m_mapOptData.insert( make_pair( iter->first, iter->second) );
    }
  }

  return *this;
}

void CSCDM_DeltaData::insertData( double deltaT, csc::UINT32 event )
{
  map< double, UINT32 >::iterator iter= m_mapData.find( deltaT );
  if( iter == m_mapData.end() ) {
    // not found
    m_mapData.insert( make_pair( deltaT, event ) );
  } else {
    iter->second= event;
  }
  return;
}
  

void CSCDM_DeltaData::setData( double deltaT, csc::UINT32 event )
{
  map<double, UINT32 >::iterator iter;
  iter = m_mapData.find( deltaT );
  if( iter != m_mapData.end() ) {
    // found
    iter->second= event;
  } else {
    // no found
    insertData( deltaT, event );
  }

  return;
}
  
void CSCDM_DeltaData::optimizeEvent()
{

  m_mapOptData.clear();

  map< double, UINT32 >::iterator iter;
  m_mapOptData.insert( make_pair( m_mapData.begin()->first, 
				  m_mapData.begin()->second ) );
  UINT32 tempEvent = m_mapData.begin()->second;
  for( iter =  m_mapData.begin();
       iter != m_mapData.end();
       ++iter ) {
    if( tempEvent != iter->second ) {
      m_mapOptData.insert( make_pair( iter->first, iter->second) );
      tempEvent = iter->second;
    }    
  }


}
  

void CSCDM_DeltaData::getOptimizeEventMap( map<double, UINT32> &mapOptData )
{
  mapOptData = m_mapOptData;
}

