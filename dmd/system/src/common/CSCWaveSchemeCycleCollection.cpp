#include "CSCWaveSchemeCycleCollection.h"

using namespace std;
using namespace csc;

CSCWaveSchemeCycleCollection::CSCWaveSchemeCycleCollection()
{

}

CSCWaveSchemeCycleCollection::CSCWaveSchemeCycleCollection(CSCWaveSchemeCycleCollection &src)
{
  map<csc::CycleCount, CSCWaveSchemePerCycle *>::iterator iter;
  for( iter = src.m_mapCycleScheme.begin();
       iter != src.m_mapCycleScheme.end();
       ++iter ) {
    m_mapCycleScheme.insert(pair< CycleCount, CSCWaveSchemePerCycle *>
			    (iter->first, iter->second));

  }
}

CSCWaveSchemeCycleCollection::~CSCWaveSchemeCycleCollection()
{
  map<csc::CycleCount, CSCWaveSchemePerCycle *>::iterator iter;
  for( iter = m_mapCycleScheme.begin();
       iter != m_mapCycleScheme.end();
       ++iter ) {
    delete iter->second;
    iter->second = 0;
  }
  m_mapCycleScheme.clear();
}

CSCWaveSchemeCycleCollection& CSCWaveSchemeCycleCollection::operator =(CSCWaveSchemeCycleCollection &src)
{
  if( &src != this ) {
    map<csc::CycleCount, CSCWaveSchemePerCycle *>::iterator iter;
    for( iter = src.m_mapCycleScheme.begin();
	 iter != src.m_mapCycleScheme.end();
	 ++iter ) {
      CSCWaveSchemePerCycle *pCyc = new CSCWaveSchemePerCycle( *(iter->second) );
      m_mapCycleScheme.insert(pair< CycleCount, CSCWaveSchemePerCycle *>
			      (iter->first, pCyc));
    }
  }
  return *this;
}

bool CSCWaveSchemeCycleCollection::insert( csc::CycleCount cycCnt, CSCWaveSchemePerCycle *pPerCycle)
{
  map<csc::CycleCount, CSCWaveSchemePerCycle *>::iterator iter;
  iter = m_mapCycleScheme.find( cycCnt );
  if( iter != m_mapCycleScheme.end() ) {
    return false;
  }
  m_mapCycleScheme.insert( pair<csc::CycleCount, CSCWaveSchemePerCycle *>
			   ( cycCnt, pPerCycle));
  return true;
}

bool CSCWaveSchemeCycleCollection::remove( csc::CycleCount cycCnt )
{
  map<csc::CycleCount, CSCWaveSchemePerCycle *>::iterator iter;
  iter = m_mapCycleScheme.find( cycCnt );
  if( iter == m_mapCycleScheme.end() ) {
    return false;
  }
  delete iter->second;
  m_mapCycleScheme.erase( iter );
  return true;
}

CSCWaveSchemePerCycle * CSCWaveSchemeCycleCollection::getPerCycle( csc::CycleCount  cycCnt )
{
  map<csc::CycleCount, CSCWaveSchemePerCycle *>::iterator iter;
  iter = m_mapCycleScheme.find( cycCnt );
  if( iter == m_mapCycleScheme.end() ) {
    return 0;
  }
  return (iter->second);
}

CSCWaveSchemePerEvent* CSCWaveSchemeCycleCollection::getLastEvent( csc::CycleCount currCyc,
								   csc::SignalID sigID,
								   csc::SignalID elemID,
								   csc::keTG_Edge currEdge )
{
  if (m_mapCycleScheme.size() == 0 ) {
    return 0;
  }

  if( currEdge == keTG_Edge_T0 ) {

    csc::CycleCount prevCyc = currCyc - 1;
    csc::keTG_Edge  prevEdge= keTG_Edge_Last;
    return (getCurrEvent( prevCyc,
			  sigID,
			  elemID,
			  prevEdge ));
  }

  map<CycleCount, CSCWaveSchemePerCycle *>::iterator iter;
  iter = m_mapCycleScheme.find( currCyc );
  if( iter == m_mapCycleScheme.end() ) {
    return 0;
  }

  return (iter->second->getLastEvent( sigID,
				      elemID,
				      currEdge ));
}

CSCWaveSchemePerEvent* CSCWaveSchemeCycleCollection::getCurrEvent( csc::CycleCount currCyc,
								   csc::SignalID sigID,
								   csc::SignalID elemID,
								   csc::keTG_Edge currEdge )
{

  map<CycleCount, CSCWaveSchemePerCycle *>::iterator iter;
  iter = m_mapCycleScheme.find( currCyc );
  if( iter == m_mapCycleScheme.end() ) {
    return 0;
  }

  return (iter->second->getCurrEvent( sigID,
				      elemID,
				      currEdge ));
}

ostream& operator << (std::ostream&os,CSCWaveSchemeCycleCollection &obj)
{
  ios:: fmtflags iosFlags = os.flags(ios::internal| ios::hex| ios::showbase );
  char cFill = os.fill('0');

  os << "</CSCWaveSchemeCycleCollection" << endl;

  map<csc::CycleCount, CSCWaveSchemePerCycle *>::iterator iter;
  for( iter = obj.m_mapCycleScheme.begin();
       iter != obj.m_mapCycleScheme.end();
       ++iter ) {
    os << "CycleCount = " << iter->first << endl;
    os << *iter->second;
  }

  os << "/>" << endl;

  // restore stream
  os.fill(cFill);
  os.flags(iosFlags);
  return os;
}
