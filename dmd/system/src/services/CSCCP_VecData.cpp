#include "CSCCP_VecData.h"
#include <ostream>
#include <iostream>

#include <cstring>
#include <cstdio>

using namespace std;
using namespace csc;

inline UINT32 getByteOffs(UINT32 uiBit)
{
    //  return uiBit / BYTE_SIZE
    return (uiBit >> 3);
}   
    
inline UINT32 getBitOffs(UINT32 uiBit)
{
    return (uiBit & 0x07);  //0-7
}  

inline void getDataBitByPos(unsigned char *pSrcData,unsigned char *pDesData, UINT32 uiBitPos )
{
  UINT32 uiOffset = getByteOffs( uiBitPos );
  UINT32 uiMask   = ( 1 << getBitOffs(uiBitPos));

 
  *pDesData =  pSrcData[uiOffset] & uiMask;
  *pDesData = *pDesData >> getBitOffs(uiBitPos);
}


inline void setDataBitByPos(unsigned char *pSrcData,unsigned char bitData, UINT32 uiBitPos )
{
  UINT32 uiOffset = getByteOffs( uiBitPos );
  UINT32 uiMask   = ( 1 << getBitOffs(uiBitPos));
  unsigned char desData;
  if(bitData){
       desData= pSrcData[uiOffset]|uiMask;
       pSrcData[uiOffset]=desData;
  }
  else{
      UINT32 revMask =(~uiMask) & 0xFF;
      desData=pSrcData[uiOffset]&revMask;
      pSrcData[uiOffset]=desData;
  }
}

inline csc::UINT32 getByteSize(csc::UINT32 bitSize ) {
    return (bitSize % 8) ? (bitSize / 8 + 1 ): (bitSize/ 8 );
}

CSCCP_VecData::CSCCP_VecData( csc::UINT32 buffBitLen ): 
    m_uiOffset(0),
    m_uiOpCode(0),
    m_uiArg(0),
    m_uiFSet(0),
    m_uiTSet(0),
    m_uiBuffBitLen( buffBitLen ),
    m_uiBuff_Byte_size(0),
    m_dPeriod(0),
    m_bScanWaveEngine(false),
    m_scanShiftLength(0),
    m_scanChainCount(0),
    m_scanAddrOffset(0),
    m_scanAbsAddr(0),
    m_scanLastAddr(0)
{
    m_uiBuff_Byte_size =  getByteSize( buffBitLen );
                          
    m_pBuffA = new unsigned char[m_uiBuff_Byte_size + 1 ];
    m_pBuffB = new unsigned char[m_uiBuff_Byte_size + 1 ];
    m_pBuffC = new unsigned char[m_uiBuff_Byte_size + 1 ];

    memset( m_pBuffA, 0, m_uiBuff_Byte_size );
    memset( m_pBuffB, 0, m_uiBuff_Byte_size );
    memset( m_pBuffC, 0, m_uiBuff_Byte_size );
}

CSCCP_VecData::CSCCP_VecData( CSCCP_VecData & src ) 
{

    m_uiOffset = src.m_uiOffset;
    m_uiOpCode = src.m_uiOpCode;
    m_uiArg    = src.m_uiArg;
    m_uiFSet   = src.m_uiFSet;
    m_uiTSet   = src.m_uiTSet;
    m_uiBuffBitLen = src.m_uiBuffBitLen;
    m_uiBuff_Byte_size = src.m_uiBuff_Byte_size;
    m_dPeriod          = src.m_dPeriod;

    m_bScanWaveEngine=src.m_bScanWaveEngine;
    m_scanShiftLength=src.m_scanShiftLength;
    m_scanChainCount=src.m_scanChainCount;
    m_scanAddrOffset=src.m_scanAddrOffset;
    m_scanAbsAddr=src.m_scanAbsAddr;
    m_scanLastAddr=src.m_scanLastAddr;

    m_scanChannel=src.m_scanChannel;
    m_scanChanBit=src.m_scanChanBit;
    m_scanChanType=src.m_scanChanType;
    m_scanChainBusAddr=src.m_scanChainBusAddr;
    m_scanChainBusID=src.m_scanChainBusID;
   
                          
    m_pBuffA = new unsigned char[m_uiBuff_Byte_size + 1 ];
    m_pBuffB = new unsigned char[m_uiBuff_Byte_size + 1 ];
    m_pBuffC = new unsigned char[m_uiBuff_Byte_size + 1 ];
  
    memcpy( m_pBuffA, src.m_pBuffA, m_uiBuff_Byte_size );
    memcpy( m_pBuffB, src.m_pBuffB, m_uiBuff_Byte_size );
    memcpy( m_pBuffC, src.m_pBuffC, m_uiBuff_Byte_size );
}


CSCCP_VecData::~CSCCP_VecData() 
{
    delete []m_pBuffA;
    delete []m_pBuffB;
    delete []m_pBuffC;
    
    m_scanChannel.clear();
    m_scanChanBit.clear();
    m_scanChanType.clear();
    m_scanChainBusAddr.clear();
    m_scanChainBusID.clear();
}


CSCCP_VecData& CSCCP_VecData::operator = (CSCCP_VecData & rhs )
{
    if ( this != &rhs ) {

        if( m_uiBuffBitLen != rhs.m_uiBuffBitLen ) {
            delete []m_pBuffA;
            delete []m_pBuffB;
            delete []m_pBuffC;
      
            m_pBuffA = new unsigned char[rhs.m_uiBuff_Byte_size + 1 ];
            m_pBuffB = new unsigned char[rhs.m_uiBuff_Byte_size + 1 ];
            m_pBuffC = new unsigned char[rhs.m_uiBuff_Byte_size + 1 ];
        }
      
        m_uiOffset = rhs.m_uiOffset;
        m_uiOpCode = rhs.m_uiOpCode;
        m_uiArg    = rhs.m_uiArg;
        m_uiFSet   = rhs.m_uiFSet;
        m_uiTSet   = rhs.m_uiTSet;
        m_uiBuffBitLen = rhs.m_uiBuffBitLen;
        m_uiBuff_Byte_size = rhs.m_uiBuff_Byte_size;
        m_dPeriod          = rhs.m_dPeriod;

        m_bScanWaveEngine=rhs.m_bScanWaveEngine;
        m_scanShiftLength=rhs.m_scanShiftLength;
        m_scanChainCount=rhs.m_scanChainCount;
        m_scanAddrOffset=rhs.m_scanAddrOffset;
        m_scanAbsAddr=rhs.m_scanAbsAddr;
        m_scanLastAddr=rhs.m_scanLastAddr;

        m_scanChannel=rhs.m_scanChannel;
        m_scanChanBit=rhs.m_scanChanBit;
        m_scanChanType=rhs.m_scanChanType;
        m_scanChainBusAddr=rhs.m_scanChainBusAddr;
        m_scanChainBusID=rhs.m_scanChainBusID;
        

        memcpy( m_pBuffA, rhs.m_pBuffA, m_uiBuff_Byte_size );
        memcpy( m_pBuffB, rhs.m_pBuffB, m_uiBuff_Byte_size );
        memcpy( m_pBuffC, rhs.m_pBuffC, m_uiBuff_Byte_size );
    }
    return *this;
}

void CSCCP_VecData::setBuffA( unsigned char *pData, const csc::UINT32 dataBitLen )
{
    UINT32 dataLen = getByteSize( dataBitLen );
    if( dataLen > m_uiBuff_Byte_size ) {
        cerr << "Error: Out of Range" << endl;
        return;
    }
    memset( m_pBuffA, 0, dataLen );
    memcpy( m_pBuffA, pData, dataLen );
}

void CSCCP_VecData::getBuffA( unsigned char *pData, const csc::UINT32 dataBitLen )
{

    UINT32 dataLen = getByteSize( dataBitLen );
    if( dataLen >  m_uiBuff_Byte_size ) {
        cerr << "Error: Out of Range" << endl;
        return;
    }
    memset( pData, 0, dataLen);
    memcpy( pData, m_pBuffA, dataLen );
}

void CSCCP_VecData::setBuffB( unsigned char *pData, const csc::UINT32 dataBitLen )
{

    UINT32 dataLen = getByteSize(dataBitLen );
    if( dataLen > m_uiBuff_Byte_size ) {
        cerr << "Error: Out of Range" << endl;
        return;
    }
    memset( m_pBuffB, 0, dataLen );
    memcpy( m_pBuffB, pData, dataLen );
}


void CSCCP_VecData::getBuffB( unsigned char *pData, const csc::UINT32 dataBitLen )
{

    UINT32 dataLen = getByteSize( dataBitLen );

    if( dataLen > m_uiBuff_Byte_size ) {
        cerr << "Error: Out of Range" << endl;
        return;
    }
    memset( pData, 0, dataLen );
    memcpy( pData, m_pBuffB, dataLen );  
}

void CSCCP_VecData::setBuffC( unsigned char *pData, const csc::UINT32 dataBitLen )
{

    UINT32 dataLen = getByteSize( dataBitLen );
    if( dataLen > m_uiBuff_Byte_size ) {
        cerr << "Error: Out of Range" << endl;
        return;
    }
    memset( m_pBuffC, 0, dataLen );
    memcpy( m_pBuffC, pData, dataLen );
}

  
void CSCCP_VecData::getBuffC( unsigned char *pData, const csc::UINT32 dataBitLen )
{

    UINT32 dataLen = getByteSize( dataBitLen );
    if( dataLen >  m_uiBuff_Byte_size ) {
        cerr << "Error: Out of Range" << endl;
        return;
    }
    memset( pData, 0, dataLen );
    memcpy( pData, m_pBuffC, dataLen );
}

void CSCCP_VecData::maskScanChainData(void)
{
   vector<csc::UINT32>::const_iterator bit_iter;
   UINT32 bitLoc;
   
   for(bit_iter=  m_scanChanBit.begin();
         bit_iter !=  m_scanChanBit.end();
         ++bit_iter) {
          bitLoc=*bit_iter;
       setDataBitByPos(m_pBuffA,0, bitLoc );
       setDataBitByPos(m_pBuffB,0, bitLoc );
       setDataBitByPos(m_pBuffC,0, bitLoc );
   }
}


void CSCCP_VecData::setBuffDataBitByPos(unsigned char bitData_a,unsigned char bitData_b,unsigned char bitData_c, UINT32 bitLoc)
{
      if(bitData_a){
          setDataBitByPos(m_pBuffA,bitData_a, bitLoc );
      }
      if(bitData_b){
          setDataBitByPos(m_pBuffB,bitData_b, bitLoc );
      }
      if(bitData_c){
          setDataBitByPos(m_pBuffC,bitData_c, bitLoc );
      }

}



std::ostream& operator << (std::ostream &os, const CSCCP_VecData &obj )
{
    os << "CSCCP_VecData:" << endl;
    os << "m_uiOffset= " << hex << showbase << obj.m_uiOffset;
    os << "\tm_uiOpcode= " << hex << showbase << obj.m_uiOpCode;
    os << endl;
    os << "m_uiArg= " << hex << showbase << obj.m_uiArg;
    os << "\tm_uiFset  = " << hex << showbase << obj.m_uiFSet;
    os << endl;
    os << "m_uiTSet  = " << hex << showbase << obj.m_uiTSet;
    os << endl;
    os << "m_uiBuffBitLen = " << hex << showbase << obj.m_uiBuffBitLen;
    os << "\tm_uiBuff_Byte_Size= " << hex << showbase << obj.m_uiBuff_Byte_size;
    os << endl;
    os << "m_dPeriod = " << obj.m_dPeriod << endl;
 

    UINT32 i;
    char str[256];
    unsigned char *pTemp;

    os << "m_pBuffA= ";
    pTemp = obj.m_pBuffA;
    for ( i=0; i < obj.m_uiBuff_Byte_size; i++ ) {
        sprintf(str, "%02x ", (unsigned char )*pTemp);
        os << str;
        pTemp++;	    
    }
    os << endl;

    os << "m_pBuffB= ";
    pTemp = obj.m_pBuffB;
    for ( i=0; i < obj.m_uiBuff_Byte_size; i++ ) {
        sprintf(str, "%02x ", (unsigned char )*pTemp);
        os << str;
        pTemp++;	    
    }
    os << endl;


    os << "m_pBuffC= ";
    pTemp = obj.m_pBuffC;
    for ( i=0; i < obj.m_uiBuff_Byte_size; i++ ) {
        sprintf(str, "%02x ", (unsigned char )*pTemp);
        os << str;
        pTemp++;	    
    }
    os << endl;

    vector<UINT32> scanChannel=obj.m_scanChannel;
    if(scanChannel.size()){

        os << "m_bScanWaveEngine= " << dec << showbase << obj.m_bScanWaveEngine;
        os << endl;
        os << "m_scanShiftLength= " << dec << showbase << obj.m_scanShiftLength;
        os << endl;
        os << "m_scanChainCount  = " << dec << showbase << obj.m_scanChainCount;
        os << endl;
        os << "m_scanAbsAddr = " << dec << showbase << obj.m_scanAbsAddr;
        os << "\tm_scanAddrOffset= " << dec << showbase << obj.m_scanAddrOffset;
        os << endl;
    
        os << "m_scanChannel= ";
        //vector<UINT32> scanChannel=obj.m_scanChannel;
        for ( i=0; i < scanChannel.size(); i++ ) {
            sprintf(str, "%02d ", (unsigned char )scanChannel[i]);
            os << str;       
        }
        os << endl;
    
        os << "m_scanChanBit= ";
        vector<UINT32> scanChanBit=obj.m_scanChanBit;
        for ( i=0; i < scanChanBit.size(); i++ ) {
            sprintf(str, "%02d ", (unsigned char )scanChanBit[i]);
            os << str;       
        }
        os << endl;
    
        os << "m_scanChanType= ";
        vector<UINT32>scanChanType=obj.m_scanChanType;
        for ( i=0; i < scanChanType.size(); i++ ) {
            sprintf(str, "%02d ", (unsigned char )scanChanType[i]);
            os << str;       
        }
        os << endl;
    
        os << "m_scanChainBusID= ";
        vector<UINT32> scanChainBusID=obj.m_scanChainBusID;
        for ( i=0; i < scanChainBusID.size(); i++ ) {
            sprintf(str, "%02d ", (unsigned char )scanChainBusID[i]);
            os << str;       
        }
        os << endl;
    
    
        os << "m_scanChainBusAddr= ";
        vector<UINT32> scanChainBusAddr=obj.m_scanChainBusAddr;
        for ( i=0; i < scanChainBusAddr.size(); i++ ) {
            sprintf(str, "%02d ", (unsigned char )scanChainBusAddr[i]);
            os << str;       
        }
        os << endl;
    }

    return os;
}
