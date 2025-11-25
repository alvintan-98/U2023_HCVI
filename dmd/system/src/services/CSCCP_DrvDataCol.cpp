#include "CSCCP_DrvDataCol.h"

using namespace std;             
using namespace csc;

CSCCP_DrvDataCol::CSCCP_DrvDataCol(): m_sigID(0), m_sigName("")
{
  setDataType( CSCCP_RestData::keDataType_Drv );
}

CSCCP_DrvDataCol::CSCCP_DrvDataCol( CSCCP_DrvDataCol & src)
{
  m_mapVecAddrToDrvData = src.m_mapVecAddrToDrvData;
  m_mapVecAddrToPeriod  = src.m_mapVecAddrToPeriod;
  m_sigID               = src.m_sigID;
  m_sigName             = src.m_sigName;
  m_vecResID            = src.m_vecResID;
  m_vecChannel          = src.m_vecChannel;
  setDataType( CSCCP_RestData::keDataType_Drv );
}

CSCCP_DrvDataCol::~CSCCP_DrvDataCol()
{
  m_mapVecAddrToDrvData.clear();
  m_mapVecAddrToPeriod.clear();
}

CSCCP_DrvDataCol & CSCCP_DrvDataCol::operator = ( CSCCP_DrvDataCol & rhs )
{
  if( this != &rhs ) {
    m_mapVecAddrToDrvData = rhs.m_mapVecAddrToDrvData;
    m_mapVecAddrToPeriod  = rhs.m_mapVecAddrToPeriod;
    m_sigID               = rhs.m_sigID;
    m_sigName             = rhs.m_sigName;
    m_vecResID            = rhs.m_vecResID;
    m_vecChannel          = rhs.m_vecChannel;    
    setDataType( CSCCP_RestData::keDataType_Drv );
  }
  return *this;
}

void CSCCP_DrvDataCol::setSignalID( csc::SignalID sigID ) 
{
  m_sigID = sigID;
}

inline csc::SignalID CSCCP_DrvDataCol::getSignalID()
{
  return m_sigID;
}


void CSCCP_DrvDataCol::insertDrvData( csc::VecMemAddr index, CSCCP_DrvData *pDrvData )
{
    m_mapVecAddrToDrvData.insert( make_pair( index, pDrvData ) );
}


void CSCCP_DrvDataCol::insertPeriod( csc::VecMemAddr vecAddr, csc::UINT32 period)
{
    m_mapVecAddrToPeriod.insert( make_pair( vecAddr, period ) );
}    


void CSCCP_DrvDataCol::setVecChannel( std::vector<csc::Channel>& vecChannel )
{
    m_vecChannel.clear();
    m_vecChannel = vecChannel;
}
    
void CSCCP_DrvDataCol::getVecChannel( std::vector<csc::Channel>& vecChannel )
{
    vecChannel= m_vecChannel;
}

bool CSCCP_DrvDataCol::getLastEvent( csc::VecMemAddr vecAddr, csc::UINT32 chan,
				     CSCCP_DrvData_Edge *pDataEdge )
{
  map<csc::VecMemAddr, CSCCP_DrvData *>::iterator iter;
  iter =m_mapVecAddrToDrvData.find( vecAddr );
  if( iter != m_mapVecAddrToDrvData.end() ) {
    return (iter->second->getLastEvent( chan, pDataEdge ));
  }
#ifdef VCD_DEBUG
  cerr << "Error not such vec addr " << endl;
#endif
  return false;
}

bool CSCCP_DrvDataCol::getPreviousEvent( csc::VecMemAddr vecAddr, csc::UINT32 chan, 
					 csc::keTG_Edge tgEdge, CSCCP_DrvData_Edge *pDataEdge )
{
  
  map<csc::VecMemAddr, CSCCP_DrvData *>::iterator iter;
  iter =m_mapVecAddrToDrvData.find( vecAddr );
  if( iter != m_mapVecAddrToDrvData.end() ) {
    if(iter->second->getPreviousEvent( chan, tgEdge, pDataEdge )== false){
      if( (vecAddr -1 ) >= 0 ) {
	getLastEvent( vecAddr -1 , chan, pDataEdge );
	return true;
      } else {
	return false;
      }
    }
  }
#ifdef VCD_DEBUG
  cerr << "No such vec addr in the map" << endl;
#endif
  return false;
}

std::ostream& operator << (std::ostream&os, const CSCCP_DrvDataCol &obj)
{

  os << "CSCCP_DrvDataCol::" << endl;
  os << "map CycCle To DrvData" << endl;
  std::map<csc::VecMemAddr, CSCCP_DrvData *>::const_iterator iter;

  for( iter = obj.m_mapVecAddrToDrvData.begin();
         iter!= obj.m_mapVecAddrToDrvData.end();
         ++iter ) {
    os << "Cycle: " << iter->first << "\t";
    os << *(iter->second);
    os << endl;
  }
  os << endl;
  return os;
}


