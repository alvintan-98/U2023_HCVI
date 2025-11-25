#ifndef _CSCBITSCRAMBLE_REC_H
#define _CSCBITSCRAMBLE_REC_H

#include "CSCBasicTypes.h"

class CSCBitScrambleRec {
 public:
  //CSCBitScrambleRec() {};
  CSCBitScrambleRec( unsigned int dataLen );
  CSCBitScrambleRec( CSCBitScrambleRec &src );
  ~CSCBitScrambleRec();

  bool setDesDataBitPos( csc::UINT32 uiBitPos );
  bool setSrcDataBitPos( csc::UINT32 uiBitPos );

  // bit wide and operation between given passing data and
  // m_pSrcDataMask data member
  // Return false if the OR operation's result is 0
  // Return true  if the OR operation's result is not 0
  bool bit_AND_srcData( char *pData, csc::UINT32 dataLen );


  bool comp_ScrambleData( char *pInpData, csc::UINT32 dataLen, char *pDataOut);
  csc::UINT32 getDataLen() { return m_uiDataLen; }


 private:
  csc::UINT32  m_uiDataLen;
  char *m_pSrcDataMask;
  char *m_pDesDataMask;

};


#endif
