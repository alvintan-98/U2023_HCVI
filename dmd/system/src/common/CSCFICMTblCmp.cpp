#include "CSCFICMTblCmp.h"
#include "CSCWaveScheme.h"

using namespace std;
using namespace csc;

CSCFICMTblCmp::CSCFICMTblCmp():
  m_uiStartPos(4),
  m_uiEndPos(7)
{
  init();
}

CSCFICMTblCmp::~CSCFICMTblCmp()
{
  clear();
}

void CSCFICMTblCmp::init()
{
  for( int i=0; i < 4; i++ ) {
    CSCFICMTblCell *ptr = new CSCFICMTblCell();
    switch (i ) {
    case 0:
      ptr->m_enumNum = keEvent_CompareLow;
      ptr->name      = "CompareLow";
      ptr->m_data    = 0x0;
      break;
    case 1:
      ptr->m_enumNum = keEvent_CompareMidBand;
      ptr->name      = "ComapreMidBand";
      ptr->m_data    = 0x1;
      break;
    case 2:
      ptr->m_enumNum = keEvent_CompareValid;
      ptr->name      = "CompareValid";
      ptr->m_data    = 0x2;
      break;
    case 3:
      ptr->m_enumNum = keEvent_CompareHigh;
      ptr->name      = "CompareHigh";
      ptr->m_data    = 0x3;
      break;
    }
    m_mapTblCell.insert( pair<UINT08, CSCFICMTblCell *>
			 (i, ptr) );
  }
}

void CSCFICMTblCmp::clear()
{
  map<csc::UINT08, CSCFICMTblCell *>::iterator iter;
  for( iter =  m_mapTblCell.begin();
       iter != m_mapTblCell.end();
       ++iter ) {
    delete iter->second;
  }
  m_mapTblCell.clear();
}

int CSCFICMTblCmp::getEvent( csc::UINT08 data )
{
  map<UINT08, CSCFICMTblCell *>::iterator iter;
  iter = m_mapTblCell.find( data );
  if( iter != m_mapTblCell.end() ){
    return iter->second->m_enumNum;
  }
  return 0;
}

string CSCFICMTblCmp::getEventName( csc::UINT08 data )
{
  map<UINT08, CSCFICMTblCell *>::iterator iter;
  iter = m_mapTblCell.find( data );
  if( iter != m_mapTblCell.end() ){
    return iter->second->name;
  }
  return "";
}
