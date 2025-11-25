#include "CSCCP_VecDataCol.h"

using namespace std;             
using namespace csc;

CSCCP_VecDataCol::CSCCP_VecDataCol(): m_sigID(0)
{

}

CSCCP_VecDataCol::CSCCP_VecDataCol( CSCCP_VecDataCol & src)
{
  m_mapVecAddrToVecData = src.m_mapVecAddrToVecData;
  m_sigID               = src.m_sigID;
  m_vecResID            = src.m_vecResID;
  m_vecChannel          = src.m_vecChannel;

}

CSCCP_VecDataCol::~CSCCP_VecDataCol()
{

}

CSCCP_VecDataCol & CSCCP_VecDataCol::operator = ( CSCCP_VecDataCol & rhs )
{
  if( this != &rhs ) {
    m_mapVecAddrToVecData = rhs.m_mapVecAddrToVecData;
    m_sigID               = rhs.m_sigID;
    m_vecResID            = rhs.m_vecResID;
    m_vecChannel          = rhs.m_vecChannel;    
  }
  return *this;
}


inline csc::SignalID CSCCP_VecDataCol::getSignalID()
{
  return m_sigID;
}

void CSCCP_VecDataCol::insertVecData( csc::VecMemAddr index, CSCCP_VecData *pVecData )
{
#if 0
    CSCCP_VecData *pVecDataImp = new CSCCP_VecData(*pVecData);
    cout<<"CSCCP_VecDataCol::insertVecData New="<<pVecDataImp<<endl;
    m_mapVecAddrToVecData.insert( make_pair( index, pVecDataImp) );
#endif
    m_mapVecAddrToVecData.insert( make_pair( index, pVecData ) );
}

 CSCCP_VecData*  CSCCP_VecDataCol::getCycCntVecData( csc::CycleCount cycCnt)
{
	map<csc::CycleCount, CSCCP_VecData *>::iterator iter;
	iter = m_mapVecAddrToVecData.find( cycCnt );
	if( iter == m_mapVecAddrToVecData.end() ) {
		return 0;
	}
	return (iter->second);
}


void CSCCP_VecDataCol::clear()
{
    std::map<csc::CycleCount, CSCCP_VecData *>::iterator iter;
    for( iter = m_mapVecAddrToVecData.begin();
         iter!= m_mapVecAddrToVecData.end();
         ++iter ) {
        //cout<<"CSCCP_VecDataCol::clear:delete CSCCP_VecData="<<(iter->second)<<endl;
        delete iter->second;
    }
    m_mapVecAddrToVecData.clear();
}


void CSCCP_VecDataCol::getVecData( std::map<csc::VecMemAddr, CSCCP_VecData*> &mapCycToVec )
{
    mapCycToVec = m_mapVecAddrToVecData;
}


std::ostream& operator << (std::ostream&os, const CSCCP_VecDataCol &obj)
{

  os << "CSCCP_VecDataCol::" << endl;
  os << "map vmem Addr To VecData" << endl;
  std::map<csc::VecMemAddr, CSCCP_VecData *>::const_iterator iter;

  for( iter = obj.m_mapVecAddrToVecData.begin();
         iter!= obj.m_mapVecAddrToVecData.end();
         ++iter ) {
    os << "Cycle: " << iter->first << "\t";
    os << *(iter->second);
    os << endl;
  }
  os << endl;
  return os;
}

