#include "CSCFICMTblForce.h"
#include "CSCWaveScheme.h"

using namespace std;
using namespace csc;

CSCFICMTblForce::CSCFICMTblForce():
	m_uiStartPos(0),		
	m_uiEndPos(1)			
{		
  init();
}

CSCFICMTblForce::~CSCFICMTblForce()
{
  clear();
}

void CSCFICMTblForce::init()
{
  for( int i=0; i < 4; i++ ) {
    CSCFICMTblCell *ptr = new CSCFICMTblCell();
    ptr->m_data = 0;
    switch (i ) {
    case 0:
      ptr->m_enumNum = keEvent_ForceDown;
      ptr->name      = "ForceDown";
      break;
    case 1:
      ptr->m_enumNum = keEvent_ForceUp;
      ptr->name      = "ForceUp";
      break;
    case 2:
      ptr->m_enumNum = keEvent_ForceVTT;
      ptr->name      = "ForceVTT";
      break;
    case 3:
      ptr->m_enumNum = keEvent_ForceSV;
      ptr->name      = "ForceSV";
      break;
    }
    m_mapTblCell.insert( pair<UINT08, CSCFICMTblCell *>
			 (i, ptr) );
  }
}

void CSCFICMTblForce::clear()
{
  map<csc::UINT08, CSCFICMTblCell *>::iterator iter;
  for( iter =  m_mapTblCell.begin();
       iter != m_mapTblCell.end();
       ++iter ) {
    delete iter->second;
  }
  m_mapTblCell.clear();
}

int CSCFICMTblForce::getEvent( csc::UINT08 data )
{
  map<UINT08, CSCFICMTblCell *>::iterator iter;
  iter = m_mapTblCell.find( data );
  if( iter != m_mapTblCell.end() ){
    return iter->second->m_enumNum;
  }
  return 0;
}

string CSCFICMTblForce::getEventName( csc::UINT08 data )
{
  map<UINT08, CSCFICMTblCell *>::iterator iter;
  iter = m_mapTblCell.find( data );
  if( iter != m_mapTblCell.end() ){
    return iter->second->name;
  }
  return "";
}
