#include "CSCCP_DrvData.h"

using namespace std;
using namespace csc;

inline csc::UINT32 getByteSize(csc::UINT32 bitSize ) {
    return (bitSize % 8) ? (bitSize / 8 + 1 ): (bitSize/ 8 );
}

const char MASK_DD  = 0xfe;
const char MASK_HIZ = 0xfd;

CSCCP_DrvData::CSCCP_DrvData( )
{

}

CSCCP_DrvData::CSCCP_DrvData( CSCCP_DrvData & src ) 
{

}


CSCCP_DrvData::~CSCCP_DrvData() 
{
 
}


CSCCP_DrvData& CSCCP_DrvData::operator = (CSCCP_DrvData & rhs )
{
  if ( this != &rhs ) {

 
  }
  return *this;
}


void CSCCP_DrvData::insert( csc::UINT32 chan, CSCCP_DrvData_Chan *pDrvChan)
{
  map<UINT32, CSCCP_DrvData_Chan *>::iterator iter;
  iter = m_mapDrvChan.find( chan );
  if ( iter ==  m_mapDrvChan.end() ) {
    m_mapDrvChan.insert( make_pair( chan, pDrvChan ) );
  } else {
    // allow this ??

  }
}


bool CSCCP_DrvData::getLastEvent( csc::UINT32 chan, CSCCP_DrvData_Edge *pDataEdge)
{
  map<UINT32, CSCCP_DrvData_Chan *>::iterator iter;
  iter = m_mapDrvChan.find( chan );
  if ( iter !=  m_mapDrvChan.end() ) {
    return (iter->second->getLastEvent(pDataEdge));
  }
#ifdef VCD_DEBUG
  cerr << "no such channel " << chan << endl;
#endif
  return false;

}

bool CSCCP_DrvData::getPreviousEvent( csc::UINT32 chan, csc::keTG_Edge tgEdge, 
				      CSCCP_DrvData_Edge *pDataEdge )
{
  map<UINT32, CSCCP_DrvData_Chan *>::iterator iter;
  iter = m_mapDrvChan.find( chan );
  if ( iter !=  m_mapDrvChan.end() ) {
    return( iter->second->getPrevEdge(tgEdge, pDataEdge));
  }
#ifdef VCD_DEBUG
  cerr << "no usch channel " << chan << endl;
#endif
  return false;
}

std::ostream& operator << (std::ostream &os, const CSCCP_DrvData &obj )
{
  os << "<CSCCP_DrvData:" << endl;
 
  map<UINT32, CSCCP_DrvData_Chan *>::const_iterator iter;
  
  for( iter  = obj.m_mapDrvChan.begin();
       iter != obj.m_mapDrvChan.end();
       ++iter ) {
    os << "channel num= " << iter->first << endl;
    os << iter->second;
  }
  os << "\n >" ;
  os << endl;

  return os;
}

