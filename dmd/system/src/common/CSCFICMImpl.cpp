#include "CSCFICMImpl.h"
#include "CSCFICMTblCmp.h"
#include "CSCFICMTblForce.h"
#include "CSCFICMTblDont.h"
#include "CSCFICMTblTrans.h"

using namespace csc;
using namespace std;


CSCFICMImpl* CSCFICMImpl::m_pInstance = 0; 

CSCFICMImpl::CSCFICMImpl()
{
  init();
}

CSCFICMImpl::CSCFICMImpl( CSCFICMImpl &src )
{
  // private method
}


CSCFICMImpl::~CSCFICMImpl()
{
  m_pInstance = 0;
  clear();
}

CSCFICMImpl *
CSCFICMImpl::getInstance()
{
  if (!m_pInstance ){
    m_pInstance = new CSCFICMImpl();
  }
  return m_pInstance;
}

void CSCFICMImpl::init()
{
  for( int i=0; i < 5; i++ ) {
    CSCFICMTbl *ptr;
    switch( i ) {
    case 0:
      //ilegal
      ptr = new CSCFICMTblDont();
      m_vecFICMTbl.push_back( ptr );
      break;
    case 1:
      ptr = new CSCFICMTblCmp();
      m_vecFICMTbl.push_back( ptr );
      break;
    case 2:
      ptr = new CSCFICMTblForce();
      m_vecFICMTbl.push_back( ptr );
      break;
    case 3:
      ptr = new CSCFICMTblDont();
      m_vecFICMTbl.push_back( ptr );
      break;
    case 4:
      ptr = new CSCFICMTblTrans();
      m_vecFICMTbl.push_back( ptr );
    }
  }
  
}	

void CSCFICMImpl::clear()
{
  vector<CSCFICMTbl*>::iterator iter;
  for( iter = m_vecFICMTbl.begin();
       iter != m_vecFICMTbl.end();
       ++iter ) {
    delete *iter;
  }
  m_vecFICMTbl.clear();

}

bool CSCFICMImpl::isTrans( csc::UINT08 &data, int data_size) 
{
  if( data_size >= 2 ) {
    UINT08 *ptrTemp = &data;
    ptrTemp++;

    // bit 12 mask
    if( *ptrTemp & 0x10 ) {
      return true;
    }
    return false;
  }
  return false;

}

int CSCFICMImpl::getEvent( csc::UINT08 &data, int data_size )
{
  UINT08 data_des = 0;
  if( isTrans(data, data_size) ) {
    UINT08 *transPtr =&data;
    transPtr++;
    data_des = ((*transPtr) >> 2 ) & 0x3;
    return (m_vecFICMTbl[4]->getEvent( data_des ));    
  }


  UINT08 *ptr =&data;
  UINT08 tempChar = *ptr & 0x4;
  ptr++;
  UINT08 tempChar2= *ptr & 0x1;
  tempChar = ((tempChar >> 2) | (tempChar2 << 1 )) & 0x3;
  
  switch( tempChar ) {
  case 0:
    // ilegal
    break;
  case 1:
    //compare bit 4-7
    data_des = (data >> 4 ) & 0xff;
    return( m_vecFICMTbl[1]->getEvent( data_des ));
    break;
  case 2:
    // force bit 0-1
    data_des = data & 0x3;
    return (m_vecFICMTbl[2]->getEvent( data_des ));
    break;
  case 3:
    // don't bit 9, bit 3
    data_des = (data >> 3 ) & 0x1;
    ptr = &data;
    ptr++;
    data_des = (*ptr & 0x2 ) | data_des;
    return (m_vecFICMTbl[3]->getEvent( data_des ));
    break;
  }

  return 0;
}

std::string CSCFICMImpl::getEventName( csc::UINT08 &data, int data_size )
{

  UINT08 data_des = 0;
  if( isTrans(data, data_size) ) {
    UINT08 *transPtr =&data;
    transPtr++;
    data_des = ((*transPtr) >> 2 ) & 0x3;
    return (m_vecFICMTbl[4]->getEventName( data_des ));    
  }

  // FICM model
  // Force        bit 0,1
  // Inhibit      bit 2,3
  // Compare      bit 4,5
  // Window mode  bit 6,7
  // Mask         bit 8,9


  // check FICM table in SSV
  UINT08 *ptr =&data;
  UINT08 tempChar = *ptr & 0x4;
  ptr++;
  UINT08 tempChar2= *ptr & 0x1;
  // bit2 and bit8
  tempChar = ((tempChar>> 2) | (tempChar2 << 1 )) & 0x3;
  
  switch( tempChar ) {
  case 0:
    // ilegal
    break;
  case 1:
    //compare bit 4-7
    data_des = (data >> 4 ) & 0xff;
    return( m_vecFICMTbl[1]->getEventName( data_des ));
    break;
  case 2:
    // force bit 0-1
    data_des = data & 0x3;
    return (m_vecFICMTbl[2]->getEventName( data_des ));
    break;
  case 3:
    // don't bit 9, bit 3
    data_des = (data >> 3 ) & 0x1;
    ptr = &data;
    ptr++;
    data_des = (*ptr & 0x2 ) | data_des;
    return (m_vecFICMTbl[3]->getEventName( data_des ));
    break;
  }

  return "";
}
