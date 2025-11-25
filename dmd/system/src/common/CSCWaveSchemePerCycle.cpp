#include "CSCWaveSchemePerCycle.h"

using namespace std;
using namespace csc;
CSCWaveSchemePerCycle::CSCWaveSchemePerCycle():
  m_uiPeriod(0),
  m_uiVectorTag(0),
  m_uiTagOffset(0)
{

}

CSCWaveSchemePerCycle::CSCWaveSchemePerCycle( CSCWaveSchemePerCycle& src )
{
  m_uiPeriod    = src.m_uiPeriod;
  m_uiVectorTag = src.m_uiVectorTag;
  m_uiTagOffset = src.m_uiTagOffset;
  std::map<csc::SignalID, CSCWaveSchemePerSignals *>::iterator iter;
  for( iter = src.m_mapPerSignals.begin() ;
       iter!= src.m_mapPerSignals.end();
       ++iter ) {
    m_mapPerSignals.insert(pair<csc::SignalID, CSCWaveSchemePerSignals*>
			   ( iter->first, iter->second));
  }
}

CSCWaveSchemePerCycle::~CSCWaveSchemePerCycle()
{
  clear();
}

CSCWaveSchemePerCycle& CSCWaveSchemePerCycle::operator =(CSCWaveSchemePerCycle& src )
{
  m_uiPeriod    = src.m_uiPeriod;
  m_uiVectorTag = src.m_uiVectorTag;
  m_uiTagOffset = src.m_uiTagOffset;
  if( &src != this ) {
    map<SignalID, CSCWaveSchemePerSignals*>::iterator iter;
    for( iter  = src.m_mapPerSignals.begin();
	 iter != src.m_mapPerSignals.end();
	 ++iter ) {
      m_mapPerSignals.insert(pair<SignalID,CSCWaveSchemePerSignals *>
			     (iter->first, iter->second ));
    }
  }
  return *this;
}

void CSCWaveSchemePerCycle::clear()
{
  std::map<csc::SignalID, CSCWaveSchemePerSignals *>::iterator iter;
  for( iter = m_mapPerSignals.begin() ;
       iter!= m_mapPerSignals.end();
       ++iter ) {
    delete iter->second;
  }
  m_mapPerSignals.clear();

}


bool CSCWaveSchemePerCycle::insert( csc::SignalID sigID, CSCWaveSchemePerSignals *pSchemeSignals )
{
  map<SignalID, CSCWaveSchemePerSignals*>::iterator iter;
  iter = m_mapPerSignals.find( sigID );
  if( iter != m_mapPerSignals.end() ) {
    return false;
  }
  m_mapPerSignals.insert(pair<SignalID, CSCWaveSchemePerSignals*>
			 (sigID, pSchemeSignals));
  return true;
}

bool CSCWaveSchemePerCycle::remove( csc::SignalID sigID )
{
  map<SignalID, CSCWaveSchemePerSignals*>::iterator iter;
  iter = m_mapPerSignals.find( sigID );
  if( iter == m_mapPerSignals.end() ) {
    return false;
  }
  delete iter->second;
  m_mapPerSignals.erase( iter );
  return true;
}

CSCWaveSchemePerSignals * CSCWaveSchemePerCycle::getPerSignal( csc::SignalID sigID )
{
  map<SignalID, CSCWaveSchemePerSignals*>::iterator iter;
  iter = m_mapPerSignals.find( sigID );
  if( iter == m_mapPerSignals.end() ) {
    return 0;
  }
  return (iter->second);

}

CSCWaveSchemePerEvent* CSCWaveSchemePerCycle::getLastEvent( csc::SignalID sigID,
							    csc::SignalID elemID,
							    csc::keTG_Edge currEdge )
{
  map<SignalID, CSCWaveSchemePerSignals*>::iterator iter;
  iter = m_mapPerSignals.find( sigID );
  if( iter == m_mapPerSignals.end() ) {
    return 0;
  }
  return (iter->second->getLastEvent( sigID, elemID, currEdge ));
}

CSCWaveSchemePerEvent* CSCWaveSchemePerCycle::getCurrEvent( csc::SignalID sigID,
							    csc::SignalID elemID,
							    csc::keTG_Edge currEdge )
{
  map<SignalID, CSCWaveSchemePerSignals*>::iterator iter;
  iter = m_mapPerSignals.find( sigID );
  if( iter == m_mapPerSignals.end() ) {
    return 0;
  }
  return (iter->second->getCurrEvent( sigID, elemID, currEdge ));
}


ostream& operator << (std::ostream&os, CSCWaveSchemePerCycle &obj)
{
  ios:: fmtflags iosFlags = os.flags(ios::internal| ios::hex| ios::showbase );
  char cFill = os.fill('0');

  os << "</CSCWaveSchemePerCycle" << endl;
  UINT32 tempData = obj.m_uiPeriod >> 6;
  os << "m_uiPeriod= " << dec <<  (tempData * 1.25E-9) << " sec" << endl;
  os << "m_uiPeriod(raw)= " << hex << showbase << obj.m_uiPeriod << endl;
  map<SignalID,CSCWaveSchemePerSignals *>::const_iterator iter;
  for( iter  = obj.m_mapPerSignals.begin();
       iter != obj.m_mapPerSignals.end();
       ++iter ) {
    os << "SigID= " << iter->first << endl;
    os << *(iter->second);
  }
  os << "/>" << endl;

  // restore stream
  os.fill(cFill);
  os.flags(iosFlags);

  return os;
}
