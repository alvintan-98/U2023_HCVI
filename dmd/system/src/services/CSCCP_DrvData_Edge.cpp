#include "CSCCP_DrvData_Edge.h"

#include <cstdio>
#include <cstring>

using namespace std;
using namespace csc;

const char MASK_DD  = 0xfe;
const char MASK_HIZ = 0xfd;
const UINT32 DD_POS =    0;
const UINT32 HIZ_POS=    1;
const UINT32 EDGE_BUFF_SIZE= 2;

CSCCP_DrvData_Edge::CSCCP_DrvData_Edge():
  m_uiTsetTime(0)
{
  m_pData = new char[EDGE_BUFF_SIZE];
  memset( m_pData, 0, EDGE_BUFF_SIZE );
}

CSCCP_DrvData_Edge::CSCCP_DrvData_Edge(const CSCCP_DrvData_Edge &src)
{
  if( &src != this ) {
    m_uiTsetTime = src.m_uiTsetTime;
    m_pData = new char[EDGE_BUFF_SIZE];
    memcpy(m_pData, src.m_pData, EDGE_BUFF_SIZE -1 );
  }

}

CSCCP_DrvData_Edge::~CSCCP_DrvData_Edge()
{
  delete []m_pData;
}

CSCCP_DrvData_Edge & CSCCP_DrvData_Edge::operator = (CSCCP_DrvData_Edge & rhs )
{
  if ( this != &rhs ) {
    m_uiTsetTime = rhs.m_uiTsetTime;
    memcpy( m_pData, rhs.m_pData, EDGE_BUFF_SIZE -1 ); 
  }
  return *this;

}

void CSCCP_DrvData_Edge::setDD_data( char bitData )
{
  if( bitData &(~MASK_DD ) ){
    *m_pData = (*m_pData & MASK_DD) | (~MASK_DD);
  } else {
    *m_pData = (*m_pData & MASK_DD) | 0x0;
  }
}


void CSCCP_DrvData_Edge::setHIZ_data( char bitData)
{
  if( bitData ) {
    *m_pData = (*m_pData & MASK_HIZ ) | (~MASK_HIZ);
  } else {
    *m_pData = (*m_pData & MASK_HIZ ) | 0x0;
  }
}


void CSCCP_DrvData_Edge::setTsetTime( csc::UINT32 tsetTime )
{
  m_uiTsetTime = tsetTime;
}


std::ostream& operator << (std::ostream &os, const CSCCP_DrvData_Edge &obj )
{
  char tempBuff[8];
  os << "</CSCCP_DrvData_Edge:" << endl;
  sprintf( tempBuff, " %02x ", (unsigned char) *(obj.m_pData) );
  os << tempBuff;
  return os;
}
