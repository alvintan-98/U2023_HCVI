#include "CSCBitScrambleRec.h"
#include <iostream>

#include <cstdio>
#include <cstring>

using namespace csc;
using namespace std;

inline UINT32 getByteOffs(UINT32 uiBit)
{
    //  return uiBit / BYTE_SIZE
    return (uiBit >> 3);
}   
    
inline UINT32 getBitOffs(UINT32 uiBit)
{
    return (uiBit & 0x07);
}   

CSCBitScrambleRec::CSCBitScrambleRec( unsigned int dataLen ):
  m_uiDataLen( dataLen)
{
  m_pSrcDataMask = new char[dataLen];
  m_pDesDataMask = new char[dataLen];
  memset( m_pSrcDataMask, 0, dataLen );
  memset( m_pDesDataMask, 0, dataLen );
}

CSCBitScrambleRec::CSCBitScrambleRec( CSCBitScrambleRec &src):
  m_uiDataLen(src.m_uiDataLen)
{
  m_pSrcDataMask = new char[m_uiDataLen];
  m_pDesDataMask = new char[m_uiDataLen];
  memcpy( m_pSrcDataMask, src.m_pSrcDataMask, m_uiDataLen );
  memcpy( m_pDesDataMask, src.m_pDesDataMask, m_uiDataLen );
}

CSCBitScrambleRec::~CSCBitScrambleRec()
{
  delete []m_pSrcDataMask;
  delete []m_pDesDataMask;
}
  
bool CSCBitScrambleRec::setDesDataBitPos( csc::UINT32 uiBitPos )
{
  UINT32 uiOffset = getByteOffs( uiBitPos );
  UINT32 uiMask   = ( 1 << getBitOffs(uiBitPos));
  if( uiOffset > m_uiDataLen ){
    return false;
  }
  m_pDesDataMask[uiOffset] |= uiMask;
  return true;

}

bool CSCBitScrambleRec::setSrcDataBitPos( csc::UINT32 uiBitPos )
{
  UINT32 uiOffset = getByteOffs( uiBitPos );
  UINT32 uiMask   = ( 1 << getBitOffs(uiBitPos));
  if( uiOffset > m_uiDataLen ){
    return false;
  }
  m_pSrcDataMask[uiOffset] |= uiMask;
  return true;

}

// it should call and operation
bool CSCBitScrambleRec::bit_AND_srcData( char *pData, csc::UINT32 dataLen )          {
  if( dataLen != m_uiDataLen ) {
    cerr << "Invalid Parameter" << endl;
    return false;
  }

  UINT32 i;
  char *pTemp     = m_pSrcDataMask;
  const char *pCliChar  = pData;
  for( i=0; i < dataLen; i++ ) {
    if( (*pTemp & *pCliChar) ){
      return true;
    }
    pTemp++;
    pCliChar++;
  }
  return false;
}


bool CSCBitScrambleRec::comp_ScrambleData( char *pInpData, csc::UINT32 dataLen, char * pOutData )
{
  if( dataLen > m_uiDataLen ) {
    cerr << "Input error " << endl;
    return false;
  }

  char *pTempDesMask = m_pDesDataMask;
  char *pTempInp  = pOutData;
  for (UINT32 i=0; i < dataLen; i++ ) {
    *pTempInp |= *pTempDesMask;

    pTempDesMask++;
    pTempInp++;
  }
  return true;
}


