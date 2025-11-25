#include "CSCFICMTblDont.h"
#include "CSCWaveScheme.h"

using namespace std;
using namespace csc;

CSCFICMTblDont::CSCFICMTblDont()
{
  init();
}

CSCFICMTblDont::~CSCFICMTblDont()
{
  clear();
}

void CSCFICMTblDont::init()
{
  for( int i=0; i < 4; i++ ) {
    CSCFICMTblCell *ptr = new CSCFICMTblCell();
    switch (i ) {
    case 0:
   #if 0  //for old timing system
      ptr->m_enumNum = keEvent_DC;
      ptr->name      = "DC";
   #endif
  #if 1  //for new timing system
      ptr->m_enumNum = keEvent_ForceOff;
      ptr->name      = "ForceOff";
  #endif
      ptr->m_data    = 0x0;
      break;
    case 1:
      ptr->m_enumNum = keEvent_DC;
      ptr->name      = "DC";
      ptr->m_data    = 0x1;
      break;
    case 2:
      ptr->m_enumNum = keEvent_ForceOff;
      ptr->name      = "ForceOff";
      ptr->m_data    = 0x2;
      break;
    case 3:
      ptr->m_enumNum = keEvent_DC;
      ptr->name      = "DC"; // HiZ
      ptr->m_data    = 0x3;
      break;
    }
    m_mapTblCell.insert( pair<UINT08, CSCFICMTblCell *> 
			 (ptr->m_data, ptr ));
  }
}

void CSCFICMTblDont::clear()
{
  map<csc::UINT08, CSCFICMTblCell *>::iterator iter;
  for( iter =  m_mapTblCell.begin();
       iter != m_mapTblCell.end();
       ++iter ) {
    delete iter->second;
  }
  m_mapTblCell.clear();
}

int CSCFICMTblDont::getEvent( csc::UINT08 data )
{
  map<UINT08, CSCFICMTblCell *>::iterator iter;
  iter = m_mapTblCell.find( data );
  if( iter != m_mapTblCell.end() ){
    return iter->second->m_enumNum;
  }
  return 0;
}

string CSCFICMTblDont::getEventName( csc::UINT08 data )
{
  map<UINT08, CSCFICMTblCell *>::iterator iter;
  iter = m_mapTblCell.find( data );
  if( iter != m_mapTblCell.end() ){
    return iter->second->name;
  }
  return "";
}
