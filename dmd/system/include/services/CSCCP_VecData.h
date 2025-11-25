#ifndef _CSCCP_VEC_DATA_H
#define _CSCCP_VEC_DATA_H

#include "CSCBasicTypes.h"
#include <string>
#include <vector>

#define MAX_SCAN_CHAIN_PER_VMC  16

class CSCCP_VecData {
  
 public:
  
  CSCCP_VecData(csc::UINT32 buffBitLen);
  CSCCP_VecData( CSCCP_VecData &src );
  virtual ~CSCCP_VecData();

  CSCCP_VecData & operator = (CSCCP_VecData & src );
  
  virtual void setOffset(csc::UINT32 offset) {
    m_uiOffset = offset;
  }
  
  virtual csc::UINT32 getOffset() {
    return m_uiOffset;
  }
  
  virtual void setOpCode(csc::UINT32 opCode) {
    m_uiOpCode = opCode;
  }
  
  virtual csc::UINT32 getOpCode() {
    return m_uiOpCode;
  }
  

  virtual void setOpArg(csc::UINT32 uiArg) {
    m_uiArg = uiArg;
  }
   
  virtual csc::UINT32 getOpArg() {
    return m_uiArg;
  }

  /*
  virtual void setRepCnt(csc::UINT32 repCnt) {
    m_uiRepCnt = repCnt;
  }
  
  virtual csc::UINT32 getRepCnt() {
    return m_uiRepCnt;
  }
  */
  
  virtual void setFSet( csc::UINT32 fSet) {
    m_uiFSet = fSet;
  }
  
  virtual csc::UINT32 getFSet() {
    return m_uiFSet;
  }
    
  virtual void setTSet( csc::UINT32 tSet) {
    m_uiTSet = tSet;
  }
  
  virtual csc::UINT32 getTSet() {
    return m_uiTSet;
  }
  
  virtual csc::UINT32 getBuffSizeInBit() {
    return m_uiBuffBitLen;
  }

  virtual csc::UINT32 getBuffSizeInByte() {
    return  m_uiBuff_Byte_size;
  }

  virtual void setPeriod( double period ) {
    m_dPeriod = period;
  }

  virtual double getPeriod() {
    return m_dPeriod;
  }

  virtual void setBuffA( unsigned char *pData, const csc::UINT32 dataBitLen );

  virtual void getBuffA( unsigned char *pData, const csc::UINT32 dataBitLen );

  virtual void setBuffB( unsigned char *pData, const csc::UINT32 dataBitLen );

  virtual void getBuffB( unsigned char *pData, const csc::UINT32 dataBitLen );

  virtual void setBuffC( unsigned char *pData, const csc::UINT32 dataBitLen );

  virtual void getBuffC( unsigned char *pData, const csc::UINT32 dataBitLen );

  friend std::ostream& operator << (std::ostream&os, const CSCCP_VecData &obj);

  //Added for scan pattern waveform display

  virtual void setScanWaveEngine(bool bScanWaveEngine){
    m_bScanWaveEngine = bScanWaveEngine;
  }
  
  virtual bool getScanWaveEngine() {
    return m_bScanWaveEngine;
  }

  virtual void setScanChainCount( csc::UINT32 scanChainCount) {
    m_scanChainCount = scanChainCount;
  }
  
  virtual csc::UINT32 getScanChainCount() {
    return m_scanChainCount;
  }

  virtual void setScanChainLength( csc::UINT32 scanShiftLength) {
    m_scanShiftLength = scanShiftLength;
  }
  
  virtual csc::UINT32 getScanChainLength() {
    return m_scanShiftLength;
  }

  virtual void setScanAddrOffset( csc::UINT32 scanAddrOffset) {
    m_scanAddrOffset = scanAddrOffset;
  }
  
  virtual csc::UINT32 getScanAddrOffset() {
    return m_scanAddrOffset;
  }

  virtual void setScanAbsAddr( csc::VecMemAddr scanAbsAddr) {
    m_scanAbsAddr = scanAbsAddr;
  }
  
  virtual csc::VecMemAddr getScanAbsAddr() {
    return m_scanAbsAddr;
  }


  virtual void setScanLastAddr( csc::VecMemAddr scanLastAddr) {
    m_scanLastAddr = scanLastAddr;
  }
  
  virtual csc::VecMemAddr getScanLastAddr() {
    return m_scanLastAddr;
  }

  virtual void setScanChannel( std::vector<csc::UINT32>&scanChannel) {
    m_scanChannel = scanChannel;
  }
  
  virtual void getScanChannel(std::vector<csc::UINT32>&scanChannel) {
    scanChannel= m_scanChannel;
  }
  virtual void setScanChanBit( std::vector<csc::UINT32>&scanChanBit) {
    m_scanChanBit = scanChanBit;
  }

  virtual void getScanChanBit(std::vector<csc::UINT32>&scanChanBit) {
    scanChanBit= m_scanChanBit;
  }

  virtual void setScanChanType( std::vector<csc::UINT32>&scanChanType) {
    m_scanChanType = scanChanType;
  }

  virtual void getScanChanType(std::vector<csc::UINT32>&scanChanType) {
    scanChanType= m_scanChanType;
  }
  virtual void setScanChainBusAddr( std::vector<csc::UINT32>&scanChainBusAddr) {
    m_scanChainBusAddr = scanChainBusAddr;
  }

  virtual void getScanChainBusAddr(std::vector<csc::UINT32>&scanChainBusAddr) {
    scanChainBusAddr= m_scanChainBusAddr;
  }

  virtual void setScanChainBusID( std::vector<csc::UINT32>&scanChainBusID) {
    m_scanChainBusID = scanChainBusID;
  }

  virtual void getScanChainBusID(std::vector<csc::UINT32>&scanChainBusID) {
    scanChainBusID= m_scanChainBusID;
  }
  virtual void maskScanChainData(void);
  virtual void setBuffDataBitByPos(unsigned char bitData_a,unsigned char bitData_b,unsigned char bitData_c, csc::UINT32 uiBitPos);

 protected:

  csc::UINT32 m_uiOffset;  //offset address from DRAM
  csc::UINT32 m_uiOpCode;
  csc::UINT32 m_uiArg;     //opcode argument
  csc::UINT32 m_uiFSet;
  csc::UINT32 m_uiTSet;
  csc::UINT32 m_uiBuffBitLen;
  csc::UINT32 m_uiBuff_Byte_size;
  double      m_dPeriod;
  unsigned char* m_pBuffA;
  unsigned char* m_pBuffB;
  unsigned char* m_pBuffC;

  // scan 
  bool m_bScanWaveEngine;
  csc::UINT32 m_scanShiftLength;
  csc::UINT32 m_scanChainCount;
  csc::UINT32 m_scanAddrOffset;
  csc::VecMemAddr m_scanAbsAddr;
  csc::VecMemAddr m_scanLastAddr;
  std::vector<csc::UINT32> m_scanChannel;
  std::vector<csc::UINT32> m_scanChanBit;
  std::vector<csc::UINT32> m_scanChanType;
  std::vector<csc::UINT32> m_scanChainBusAddr;
  std::vector<csc::UINT32> m_scanChainBusID;

};

#endif
