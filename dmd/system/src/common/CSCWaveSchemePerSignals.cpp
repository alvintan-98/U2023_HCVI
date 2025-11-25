#include "CSCWaveSchemePerSignals.h"

using namespace std;
using namespace csc;

CSCWaveSchemePerSignals::CSCWaveSchemePerSignals()
{

}

CSCWaveSchemePerSignals::CSCWaveSchemePerSignals(CSCWaveSchemePerSignals & src)
{

  map<SignalID, CSCWaveSchemePerElemental*>::iterator iter;
  for( iter  = src.m_mapSigIDtoElemental.begin();
       iter != src.m_mapSigIDtoElemental.end();
       ++iter ) {
    m_mapSigIDtoElemental.insert(pair<SignalID,CSCWaveSchemePerElemental *>
				 (iter->first, iter->second ));

  }
}


CSCWaveSchemePerSignals::~CSCWaveSchemePerSignals()
{
  clear();
}


CSCWaveSchemePerSignals & CSCWaveSchemePerSignals::operator = ( CSCWaveSchemePerSignals & src ) {

  if( &src != this ) {
    map<SignalID, CSCWaveSchemePerElemental*>::iterator iter;
    for( iter  = src.m_mapSigIDtoElemental.begin();
	 iter != src.m_mapSigIDtoElemental.end();
	 ++iter ) {
      m_mapSigIDtoElemental.insert(pair<SignalID,CSCWaveSchemePerElemental *>
				   (iter->first, iter->second ));

    }

  }
  return *this;
}

void CSCWaveSchemePerSignals::clear()
{
  map<SignalID, CSCWaveSchemePerElemental*>::iterator iter;
  for( iter  = m_mapSigIDtoElemental.begin();
       iter != m_mapSigIDtoElemental.end();
       ++iter ) {
    delete iter->second;
  }
  m_mapSigIDtoElemental.clear();

}

bool CSCWaveSchemePerSignals::setZero()
{
  map<SignalID, CSCWaveSchemePerElemental*>::iterator iter;
  for( iter  = m_mapSigIDtoElemental.begin();
       iter != m_mapSigIDtoElemental.end();
       ++iter ) {

    if( iter->second->setZero() == false ) {
      return false;
    }
  }
  return true;
}

CSCWaveSchemePerElemental *CSCWaveSchemePerSignals::getElemental( csc::SignalID sigID )
{
  map<SignalID, CSCWaveSchemePerElemental*>::iterator iter;
  iter = m_mapSigIDtoElemental.find( sigID );
  if( iter == m_mapSigIDtoElemental.end() ){
    return 0;
  }
  return (iter->second);
}

bool CSCWaveSchemePerSignals::insert(SignalID sigID, CSCWaveSchemePerElemental *pElemental )
{
  map<SignalID, CSCWaveSchemePerElemental*>::iterator iter;
  iter = m_mapSigIDtoElemental.find( sigID );
  if( iter != m_mapSigIDtoElemental.end() ){
    return false;
  }
  m_mapSigIDtoElemental.insert( pair<SignalID, CSCWaveSchemePerElemental *>
				(sigID, pElemental ));
  return true;

}

bool CSCWaveSchemePerSignals::remove( csc::SignalID sigID )
{
  map<SignalID, CSCWaveSchemePerElemental*>::iterator iter;
  iter = m_mapSigIDtoElemental.find( sigID );
  if( iter == m_mapSigIDtoElemental.end() ){
    return false;
  }
  delete iter->second;
  m_mapSigIDtoElemental.erase( iter );
  return true;
}


CSCWaveSchemePerEvent *
CSCWaveSchemePerSignals::getLastEvent( csc::SignalID sigID, csc::SignalID elemID, csc::keTG_Edge currEdge )
{
  map<SignalID, CSCWaveSchemePerElemental*>::iterator iter;
  iter = m_mapSigIDtoElemental.find( sigID );

  if( iter == m_mapSigIDtoElemental.end() ){
    return 0;
  }
  return (iter->second->getLastEvent( currEdge ));
}

CSCWaveSchemePerEvent *
CSCWaveSchemePerSignals::getCurrEvent( csc::SignalID sigID, csc::SignalID elemID, csc::keTG_Edge currEdge )
{
  map<SignalID, CSCWaveSchemePerElemental*>::iterator iter;
  iter = m_mapSigIDtoElemental.find( sigID );

  if( iter == m_mapSigIDtoElemental.end() ){
    return 0;
  }
  return (iter->second->getEdgeData( currEdge ));
}


std::ostream& operator << (std::ostream&os,CSCWaveSchemePerSignals &obj)
{
  ios:: fmtflags iosFlags = os.flags(ios::internal| ios::hex| ios::showbase );
  char cFill = os.fill('0');

  os << "</CSCWaveSchemePerSignals" << endl;
  map<SignalID,CSCWaveSchemePerElemental *>::const_iterator iter;
  for( iter  = obj.m_mapSigIDtoElemental.begin();
       iter != obj.m_mapSigIDtoElemental.end();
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
