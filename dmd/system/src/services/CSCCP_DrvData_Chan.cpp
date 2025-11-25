#include "CSCCP_DrvData_Chan.h"

using namespace std;
using namespace csc;

CSCCP_DrvData_Chan::CSCCP_DrvData_Chan():
  m_uiChan(0)
{

}


CSCCP_DrvData_Chan::~CSCCP_DrvData_Chan()
{
  clear();
}

void CSCCP_DrvData_Chan::setChan( csc::UINT32 chan )
{
  m_uiChan = chan;
}


void CSCCP_DrvData_Chan::clear()
{
  map<csc::keTG_Edge, CSCCP_DrvData_Edge *>::iterator iter;
  for( iter  = m_mapTgEdge.begin();
       iter != m_mapTgEdge.end();
       ++iter ) {
    if( iter->second ) {
      delete iter->second;
    }
  }
  m_mapTgEdge.clear();
}

void CSCCP_DrvData_Chan::insert( csc::keTG_Edge tgEdge, CSCCP_DrvData_Edge *pDrvEdge)
{
  map<csc::keTG_Edge, CSCCP_DrvData_Edge*>::iterator iter;
  iter = m_mapTgEdge.find( tgEdge );
  if ( iter ==  m_mapTgEdge.end() ) {
    m_mapTgEdge.insert( make_pair( tgEdge, pDrvEdge ) );
  } else {
    // allow this ??

  }
}


bool CSCCP_DrvData_Chan::getLastEvent( CSCCP_DrvData_Edge *pDataEdge)
{
  map<csc::keTG_Edge, CSCCP_DrvData_Edge*>::reverse_iterator iter;
  iter = m_mapTgEdge.rbegin();
  if( m_mapTgEdge.size() ) {
    *pDataEdge = *(iter->second);
    return true;
  }
  return false;
}
bool CSCCP_DrvData_Chan::getPrevEdge( csc::keTG_Edge tgEdge, CSCCP_DrvData_Edge *pDataEdge)
{
  csc::keTG_Edge prevEdge;
  if( tgEdge == csc::keTG_Edge_First ){
    return false;
  }
  prevEdge = (csc::keTG_Edge)(tgEdge - 1);
  map<csc::keTG_Edge, CSCCP_DrvData_Edge*>::iterator iter;
  iter = m_mapTgEdge.find(prevEdge);
  if( iter == m_mapTgEdge.end() ) {
    return false;
  }
  *pDataEdge = *(iter->second);
  return true;

}

std::ostream& operator << (std::ostream &os, const CSCCP_DrvData_Chan &obj )
{
  /*
  map<csc::keTG_Edge, CSCCP_DrvData_Edge * >::iterator iter;
  os << "</CSCCP_DrvData_Chan: " << endl;
  
  iter = obj.m_mapTgEdge.begin();
 
  for( iter  = obj.m_mapTgEdge.begin();
       iter != obj.m_mapTgEdge.end();
       ++iter ) {
    os << " TG_Edge = " << iter->first << endl;
    os << iter->second;
  }
  */
  os << "/>" << endl;
  return os;
}
