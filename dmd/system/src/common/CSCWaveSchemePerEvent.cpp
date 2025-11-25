#include "CSCWaveSchemePerEvent.h"
#include "CSCInstrumentTypes.h"
#include "CSCFICMImpl.h"
#include <iostream>

#include <cstring>
#include <cstdio>

using namespace csc;
using namespace std;

// bit 0:1 Force
// bit 2:3 Inhibit
// bit 4:5 Compare (hi/lo/z/valid)
// bit 6:7 Window (open/close)
// bit 8:9 Mask   (on/off)
//UINT08 CSCWaveSchemePerEvent::m_uiForceMask  = 0x3;
//UINT08 CSCWaveSchemePerEvent::m_uiInhibitMask= 0xC;
//UINT08 CSCWaveSchemePerEvent::m_uiCmpareMask = 0x30;
//UINT08 CSCWaveSchemePerEvent::m_uiCmpWndMask = 0xC0;

CSCWaveSchemePerEvent::CSCWaveSchemePerEvent():
  m_uiTsetTime(0),
  m_uiTgEdge(csc::keTG_Edge_T0)
{
  m_pData = new UINT08[2];
  memset( m_pData, 0, m_uiDataSize );
}

CSCWaveSchemePerEvent::CSCWaveSchemePerEvent( CSCWaveSchemePerEvent &src)
{
  m_pData = new UINT08[m_uiDataSize];
  memset( m_pData, 0, m_uiDataSize );
  memcpy( m_pData, src.m_pData, m_uiDataSize );

  m_uiTsetTime = src.m_uiTsetTime;
  m_uiTgEdge   = src.m_uiTgEdge;

}

CSCWaveSchemePerEvent::~CSCWaveSchemePerEvent()
{
  if( m_pData ) {
    delete []m_pData;
    m_pData = 0;
  }
}

CSCWaveSchemePerEvent & CSCWaveSchemePerEvent::operator=(CSCWaveSchemePerEvent & src){
  if( &src != this ) {
    delete []m_pData;
    m_pData = new UINT08[m_uiDataSize];
    memcpy( m_pData, src.m_pData, sizeof(UINT08) * m_uiDataSize );
    m_uiTsetTime = src.m_uiTsetTime;
    m_uiTgEdge   = src.m_uiTgEdge;
  }
  return *this;
}

csc::keEvent CSCWaveSchemePerEvent::getEvent()
{

  CSCFICMImpl *pFICM = CSCFICMImpl::getInstance();
#if 0
  if( m_uiTgEdge ==  csc::keTG_Edge_T0 ) {
    // this is temp assumption
    if( pFICM->getEvent( *m_pData, m_uiDataSize )==  keEvent_DC ) {
      return csc::keEvent_ForceOff;
    }
  }

#endif
  return(  (csc::keEvent) pFICM->getEvent( *m_pData, m_uiDataSize ));
}

void CSCWaveSchemePerEvent::setForce( csc::UINT08 bitData )
{
  bitData = bitData & m_uiForceMask;
  m_pData[0] = ((m_pData[0] & (~m_uiForceMask)) | bitData );
}

UINT08 CSCWaveSchemePerEvent::getForce()
{
  return ( m_pData[0] & 0x3 );
}

void CSCWaveSchemePerEvent::setInhibit( csc::UINT08 bitData )
{
  bitData = (bitData << 2 ) & 0xC;
  m_pData[0] = ((m_pData[0] & (~m_uiInhibitMask)) | bitData );
}

UINT08 CSCWaveSchemePerEvent::getInhibit()
{
  return ( (m_pData[0] >> 2 ) & 0x3 );
}

void CSCWaveSchemePerEvent::setCompare( csc::UINT08 bitData  )
{
  bitData = (bitData << 4 ) & m_uiCmpareMask;
  m_pData[0] = ((m_pData[0] & (~m_uiCmpareMask)) | bitData );
}


UINT08 CSCWaveSchemePerEvent::getCompare()
{
  return ((m_pData[0] >> 4 ) & 0x3 );
}

csc::UINT08 CSCWaveSchemePerEvent::getCmpWindow()
{
  return ((m_pData[0] >> 6 ) & 0x3 );
}

void CSCWaveSchemePerEvent::setMask( csc::UINT08 bitData )
{
  bitData = bitData & 0x3;
  m_pData[1] = m_pData[1] & 0xC;
  m_pData[1] = m_pData[1] | bitData;

}

UINT08 CSCWaveSchemePerEvent::getMask()
{
  return ( m_pData[1] & 0x3 );
}

void CSCWaveSchemePerEvent::setTrans( csc::UINT08 bitData )
{
  bitData = (bitData << 2 ) & 0xC;
  m_pData[1] = ((m_pData[1] & 0xF3) | bitData );
  m_pData[1] = m_pData[1] | 0x10; // bit 12
}

UINT08 CSCWaveSchemePerEvent::getTrans()
{
  return ( (m_pData[1] >> 2 ) & 0x3 );
}

void CSCWaveSchemePerEvent::setTsetTime( csc::UINT32 tsetTime )
{
  m_uiTsetTime = tsetTime;
}

csc::UINT32 CSCWaveSchemePerEvent::getTsetTime()
{
  return m_uiTsetTime;
}

void CSCWaveSchemePerEvent::setTG_Edge( csc::UINT32 edge)
{
  m_uiTgEdge = edge;
}

bool CSCWaveSchemePerEvent::setZero()
{
  m_uiTsetTime= 0;
  m_uiTgEdge  = csc::keTG_Edge_T0;
  memset( m_pData, 0, m_uiDataSize );
  return true;
}

ostream& operator << (ostream&os, CSCWaveSchemePerEvent &obj)
{
  ios:: fmtflags iosFlags = os.flags(ios::internal| ios::hex| ios::showbase );
  char cFill = os.fill('0');

  char tempBuff[32];
  os << "</CSCWaveFormExprPerEvent:" << endl;
  UINT32 tempData = obj.m_uiTsetTime >> 6;
  os << "TsetTime: " << (tempData * 1.25E-9) << " sec" << endl;
  os << "TsetTime(Raw)" << hex << showbase << obj.m_uiTsetTime << endl;
  sprintf( tempBuff, "Force : %02x ", (unsigned char) obj.getForce() );
  os << tempBuff << endl;
  sprintf( tempBuff, "InHibi: %02x ", (unsigned char) obj.getInhibit() );
  os << tempBuff << endl;
  sprintf( tempBuff, "Compar: %02x ", (unsigned char) obj.getCompare() );
  os << tempBuff << endl;
  sprintf( tempBuff, "CmpWnd: %02x ", (unsigned char) obj.getCmpWindow() );
  os << tempBuff << endl;
  sprintf( tempBuff, "Mask  : %02x ", (unsigned char) obj.getMask() );
  os << tempBuff << endl;
  sprintf( tempBuff, "Trans : %02X ", (unsigned char) obj.getTrans() );
  os << tempBuff << endl;
  CSCFICMImpl *pFICM = CSCFICMImpl::getInstance();
  os << "Event Name: " << pFICM->getEventName( *(obj.m_pData), obj.m_uiDataSize );
  os << endl;
  os << "Event Num:" << pFICM->getEvent( *(obj.m_pData), obj.m_uiDataSize) << endl;
  os << "/>" << endl;
  // restore stream
  os.fill(cFill);
  os.flags(iosFlags);
  return os;
}
