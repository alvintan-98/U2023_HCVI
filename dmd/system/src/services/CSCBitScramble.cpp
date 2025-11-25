#include "CSCBitScramble.h"
#include "idTranslations.h"
#include <iostream>

using namespace std;
using namespace csc;

CSCBitScramble::CSCBitScramble():
  m_uiDataLen(0),
  m_uiRecNum(0),
  m_resID(0),
  m_slot(0),
  m_pScramRec(0)
{


}

CSCBitScramble::~CSCBitScramble()
{
  clear();
}

void CSCBitScramble::init( const csc::ResID resID,
                           const std::vector<csc::ResID> &vecResID,
                           const std::vector<csc::Channel> &vecChannel,
                           const csc::UINT32 dataLen)
{
  if( (vecResID.size() != vecChannel.size() ) && 
      (vecResID.size() != 0 )){
    cerr << "Error passing parameter" << endl;
    return;
  }

  m_resID = resID;
  m_slot    = getSlot( m_resID );

  std::vector<csc::ResID>::const_iterator   resIter;
  std::vector<csc::Channel>::const_iterator chanIter;

  UINT32 i =0;
  if( m_pScramRec ){
    clear();
  }

  m_uiDataLen = dataLen;
  m_uiRecNum  = vecChannel.size();

  m_pScramRec = new CSCBitScrambleRec* [m_uiRecNum];
  for( i=0; i < m_uiRecNum; i++ ) {
    m_pScramRec[i] = new CSCBitScrambleRec( m_uiDataLen);
  }

  UINT32 desMaskPos = 0;
  i =0;
  
  for(chanIter =  vecChannel.begin(), desMaskPos = 0, resIter = vecResID.begin();
      chanIter != vecChannel.end();
      ++resIter, ++chanIter, ++desMaskPos) {
    csc::Slot    resSlot    = getSlot( *resIter ); 
    
    //if( *resIter == m_resID ) {
    if (m_slot == resSlot) {
      m_pScramRec[i]->setSrcDataBitPos(*chanIter );
      m_pScramRec[i]->setDesDataBitPos(desMaskPos);
    }
    i++;
  }
  
}


void CSCBitScramble::execute( char* pDataInp,
			      csc::ResID resID, csc::UINT32 dataLen,
			      char * pDataOut ) 
{

  csc::Slot    slot   = getSlot( resID );

  if (m_slot != slot) { 
    return;
  }

  for( UINT32 i=0; i < m_uiRecNum; i++ ) {
    if( m_pScramRec[i]->bit_AND_srcData( pDataInp, dataLen ) == true ){
      // update from loop up table
      m_pScramRec[i]->comp_ScrambleData( pDataInp, dataLen, pDataOut );
    }

  }

}

void CSCBitScramble::clear() 
{
  for( UINT32 i=0; i < m_uiRecNum; i++ ) {
    delete m_pScramRec[i];
    m_pScramRec[i] = 0;
  }
  delete []m_pScramRec;

}

