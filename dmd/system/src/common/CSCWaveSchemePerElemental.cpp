#include "CSCWaveSchemePerElemental.h"

using namespace std;
using namespace csc;

CSCWaveSchemePerElemental::CSCWaveSchemePerElemental():
  m_bTestResult(true),
  m_uiChan(0),
  m_elementalSigID(0),
  m_resID(0)
{

}

CSCWaveSchemePerElemental::CSCWaveSchemePerElemental( CSCWaveSchemePerElemental & src )
{
  m_bTestResult    = src.m_bTestResult;
  m_uiChan         = src.m_uiChan;
  m_elementalSigID = src.m_elementalSigID;
  m_resID          = src.m_resID;
}

CSCWaveSchemePerElemental::~CSCWaveSchemePerElemental()
{
  clear();
}

CSCWaveSchemePerElemental & CSCWaveSchemePerElemental::operator = (CSCWaveSchemePerElemental & src )
{
  if( &src != this ) {
    m_bTestResult   = src.m_bTestResult;
    m_uiChan        = src.m_uiChan;
    m_elementalSigID= src.m_elementalSigID;
    m_resID         = src.m_resID;
    map<UINT32,CSCWaveSchemePerEvent *>::iterator iter;
    for( iter = src.m_mapTgEdgeToEvent.begin();
	 iter != src.m_mapTgEdgeToEvent.end();
	 ++iter ) {
      m_mapTgEdgeToEvent.insert(pair<UINT32,CSCWaveSchemePerEvent*>
					(iter->first, iter->second));

    }
  }
  return *this;
}

bool CSCWaveSchemePerElemental::insert(UINT32 tgEdge, CSCWaveSchemePerEvent *pWaveEvent )
{
  map<UINT32,CSCWaveSchemePerEvent *>::iterator iter;
  iter = m_mapTgEdgeToEvent.find( tgEdge);
  if( iter != m_mapTgEdgeToEvent.end() ) {
    return false;
  }

  m_mapTgEdgeToEvent.insert(pair<UINT32, CSCWaveSchemePerEvent*>
			    (tgEdge, pWaveEvent));

  return true;
}

bool CSCWaveSchemePerElemental::remove( UINT32 tgEdge )
{
  map<UINT32,CSCWaveSchemePerEvent *>::iterator iter;
  iter = m_mapTgEdgeToEvent.find( tgEdge);
  if( iter == m_mapTgEdgeToEvent.end() ) {
    return false;
  }
  m_mapTgEdgeToEvent.erase( tgEdge );
  return true;

}

CSCWaveSchemePerEvent * CSCWaveSchemePerElemental::getEdgeData( UINT32 tgEdge )
{
  map<UINT32,CSCWaveSchemePerEvent *>::iterator iter;
  iter =  m_mapTgEdgeToEvent.find( tgEdge);
  if( iter == m_mapTgEdgeToEvent.end() ) {
    return 0;
  }
  return (iter->second);
}


void CSCWaveSchemePerElemental::clear()
{
  map<UINT32,CSCWaveSchemePerEvent *>::iterator iter;
  for( iter  = m_mapTgEdgeToEvent.begin();
       iter != m_mapTgEdgeToEvent.end();
       ++iter ) {
    delete iter->second;
  }
  m_mapTgEdgeToEvent.clear();

}

bool CSCWaveSchemePerElemental::setZero()
{
  m_bTestResult = true;
  m_uiChan      =    0;
  m_elementalSigID = 0;
  map<UINT32,CSCWaveSchemePerEvent *>::iterator iter;
  for( iter  = m_mapTgEdgeToEvent.begin();
       iter != m_mapTgEdgeToEvent.end();
       ++iter ) {
    if( iter->second->setZero() == false ) {
      return false;
    }
  }
  return true;
}
CSCWaveSchemePerEvent *CSCWaveSchemePerElemental::getLastEvent( UINT32 currEdge )
{
  if( currEdge == keTG_Edge_T0 ) {
    return 0;
  }

  if( m_mapTgEdgeToEvent.size() <= 1 ) {
    return 0;
  }

  csc::keTG_Edge prevEdge = (csc::keTG_Edge) (currEdge - 1);
  map<UINT32,CSCWaveSchemePerEvent *>::iterator iter;
  iter =  m_mapTgEdgeToEvent.find( prevEdge );
  if( iter == m_mapTgEdgeToEvent.end() ) {
    return 0;
  }

  return ( iter->second );
}

ostream& operator << (std::ostream&os,CSCWaveSchemePerElemental &obj)
{
  ios:: fmtflags iosFlags = os.flags(ios::internal| ios::hex| ios::showbase );
  char cFill = os.fill('0');

  os << "</CSCWaveSchemePerElementaly" << endl;
  os << "elemental sigID= " << obj.m_elementalSigID << endl;
  os << "channel id     = " << obj.m_uiChan << endl;
  os << "test result    = " << obj.m_bTestResult << endl;
  map<UINT32,CSCWaveSchemePerEvent *>::const_iterator iter;
  for( iter  = obj.m_mapTgEdgeToEvent.begin();
       iter != obj.m_mapTgEdgeToEvent.end();
       ++iter ) {
    os << "Edge= " << iter->first << endl;
    os << *(iter->second);
  }
  os << "/>" << endl;

  // restore stream
  os.fill(cFill);
  os.flags(iosFlags);

  return os;
}
