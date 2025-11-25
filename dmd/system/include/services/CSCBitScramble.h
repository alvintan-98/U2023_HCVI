#pragma once
#ifndef _CSC_BIT_SCRAMBLE_H_
#define _CSC_BIT_SCRAMBLE_H_

#include "CSCBitScrambleRec.h"
#include <iostream>
#include <vector>


class CSCBitScramble{

 public:
  CSCBitScramble();
  ~CSCBitScramble();

  // Note 
  // vecChannel sequence is LSB as in STIL File Signal Map definition  
  void init( const csc::ResID resID,
             const std::vector<csc::ResID>& vecResID,
             const std::vector<csc::Channel>& vecChannel, 
             const csc::UINT32 dataLen );

  void execute( char* pDataInp,
		csc::ResID resID, csc::UINT32 dataLen,
		char * pDataOut );

  void clear();


 private:

  csc::UINT32  m_uiDataLen;
  csc::UINT32  m_uiRecNum;
  csc::ResID   m_resID;
  csc::Slot    m_slot;
  CSCBitScrambleRec **m_pScramRec;

};

#endif
