#include "CSCCP_RestData.h"

CSCCP_RestData::CSCCP_RestData():
  m_dataType(keDataType_Cap )
{

}

CSCCP_RestData::CSCCP_RestData( CSCCP_RestData &src )
{
  m_dataType = src.m_dataType;

}

CSCCP_RestData::~CSCCP_RestData()
{

}

CSCCP_RestData & CSCCP_RestData::operator = ( CSCCP_RestData & rhs )
{
  if( &rhs != this ) {
    m_dataType = rhs.m_dataType;
  }
  return *this;
}


void CSCCP_RestData::setDataType( CSCCP_RestData::keDataType dataType )
{
  m_dataType = dataType;
}

