#include "CSCFICMTblTrans.h"
#include "CSCWaveScheme.h"

using namespace std;
using namespace csc;

CSCFICMTblTrans::CSCFICMTblTrans():
	m_uiStartPos(0),		
	m_uiEndPos(1)			
{		
  init();
}

CSCFICMTblTrans::~CSCFICMTblTrans()
{
  clear();
}

void CSCFICMTblTrans::init()
{
  for( int i=0; i < 4; i++ ) {
    CSCFICMTblCell *ptr = new CSCFICMTblCell();
    ptr->m_data = 0;
    switch (i ) {
      // 2 bits representation for two level of comparator
      // bit high means fail
      // bit low means pass
    case 0:
      ptr->m_enumNum = keEventTrans_L;
      ptr->name      = "Trans_L";
      break;
    case 1:
      // Note: bit high means fail
      // fail at level 1
      // pass at level 2
      ptr->m_enumNum = keEventTrans_Unknown;
      ptr->name      = "Trans_Unknown";
      break;
    case 2:
      // Note: bit high means fail
      // pass at level 1
      // fail at level 2
      ptr->m_enumNum = keEventTrans_M;
      ptr->name      = "Trans_M";
      break;
    case 3:
      ptr->m_enumNum = keEventTrans_H;
      ptr->name      = "Trans_H";
      break;
    }
    m_mapTblCell.insert( pair<UINT08, CSCFICMTblCell *>
			 (i, ptr) );
  }
}

void CSCFICMTblTrans::clear()
{
  map<csc::UINT08, CSCFICMTblCell *>::iterator iter;
  for( iter =  m_mapTblCell.begin();
       iter != m_mapTblCell.end();
       ++iter ) {
    delete iter->second;
  }
  m_mapTblCell.clear();
}

int CSCFICMTblTrans::getEvent( csc::UINT08 data )
{
  map<UINT08, CSCFICMTblCell *>::iterator iter;
  iter = m_mapTblCell.find( data );
  if( iter != m_mapTblCell.end() ){
    return iter->second->m_enumNum;
  }
  return 0;
}

string CSCFICMTblTrans::getEventName( csc::UINT08 data )
{
  map<UINT08, CSCFICMTblCell *>::iterator iter;
  iter = m_mapTblCell.find( data );
  if( iter != m_mapTblCell.end() ){
    return iter->second->name;
  }
  return "";
}
