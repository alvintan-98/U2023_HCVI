#ifndef _CSCCP_VEC_SCAN
#define _CSCCP_VEC_SCAN

#include <ostream>
#include "CSCCP_VecRec.h"
#include <string>
#include <vector>

class CSCCP_VecScan: public CSCCP_VecRec {
 public:

  CSCCP_VecScan( csc::UINT32 buffLen );
  CSCCP_VecScan( CSCCP_VecScan &src );
  ~CSCCP_VecScan();

  CSCCP_VecScan & operator = (CSCCP_VecScan &rhs );
  virtual void assign( CSCCP_VecRec *pVecRec );

  virtual void setExp( bool bExp );
  virtual void setExp( bool bExp, csc::CycleCount &currCyc, csc::CycleCount totalCyc );
  virtual void setVecData( CSCCP_VecData &vecData );

  virtual void getExpVecData( std::vector< CSCCP_VecData *> &vecExpData );

  virtual void insertVecData( CSCCP_VecData *pVecData );
  virtual void insertVecRec( std::vector< CSCCP_VecRec *> &vecRec );


  csc::UINT32 getRepeatCnt() { return m_uiRepeatCnt; }

  virtual void setScanWaveEngine(bool bScanWaveEngine){
    m_uiScanWaveEngine = bScanWaveEngine;
  }
  
  virtual bool getScanWaveEngine() {
    return m_uiScanWaveEngine;
  }

  virtual void setScanChainCount( csc::UINT32 scanChainCount) {
    m_uiScanChainCount = scanChainCount;
  }
  
  virtual csc::UINT32 getScanChainCount() {
    return m_uiScanChainCount;
  }

  virtual void setScanChainLength( csc::UINT32 scanShiftLength); 
   // m_uiScanShiftLength = scanShiftLength;
  //}


  virtual csc::UINT32 getScanChainLength() {
   return m_uiScanShiftLength;
  }

  virtual void setScanAddrOffset( csc::UINT32 scanAddrOffset) {
    m_uiScanAddrOffset = scanAddrOffset;
  }
  
  virtual csc::UINT32 getScanAddrOffset() {
    return m_uiScanAddrOffset;
  }

  virtual void setScanAbsAddr( csc::VecMemAddr scanAbsAddr) {
    m_uiScanAbsAddr = scanAbsAddr;
  }
  
  virtual csc::VecMemAddr getScanAbsAddr() {
    return m_uiScanAbsAddr;
  }


  virtual void setScanLastAddr( csc::VecMemAddr scanLastAddr) {
    m_uiScanLastAddr = scanLastAddr;
  }
  
  virtual csc::VecMemAddr getScanLastAddr() {
    return m_uiScanLastAddr;
  }

  virtual void setScanChannel( std::vector<csc::UINT32>&scanChannel) {
    m_uiScanChannel = scanChannel;
  }
  
  virtual void getScanChannel(std::vector<csc::UINT32>&scanChannel) {
    scanChannel= m_uiScanChannel;
  }
  virtual void setScanChanBit( std::vector<csc::UINT32>&scanChanBit) {
    m_uiScanChanBit = scanChanBit;
  }

  virtual void getScanChanBit(std::vector<csc::UINT32>&scanChanBit) {
    scanChanBit= m_uiScanChanBit;
  }

  virtual void setScanChanType( std::vector<csc::UINT32>&scanChanType) {
    m_uiScanChanType = scanChanType;
  }

  virtual void getScanChanType(std::vector<csc::UINT32>&scanChanType) {
    scanChanType= m_uiScanChanType;
  }
  virtual void setScanChainBusAddr( std::vector<csc::UINT32>&scanChainBusAddr) {
    m_uiScanChainBusAddr = scanChainBusAddr;
  }

  virtual void getScanChainBusAddr(std::vector<csc::UINT32>&scanChainBusAddr) {
    scanChainBusAddr= m_uiScanChainBusAddr;
  }

  virtual void setScanChainBusID( std::vector<csc::UINT32>&scanChainBusID) {
    m_uiScanChainBusID = scanChainBusID;
  }

  virtual void getScanChainBusID(std::vector<csc::UINT32>&scanChainBusID) {
    scanChainBusID= m_uiScanChainBusID;
  }

  virtual void setScanShiftData( std::vector<csc::UINT08>&scanShiftData,csc::UINT32 index) {
    if(index <MAX_SCAN_CHAIN_PER_VMC*2){
        m_scanShiftData[index] = scanShiftData;
    }
    else std::cout<<"setScanShiftData:index is over"<<(MAX_SCAN_CHAIN_PER_VMC*2)<<std::endl;
  }

  virtual void getScanShiftData(std::vector<csc::UINT08>&scanShiftData,csc::UINT32 index) {
     if(index <MAX_SCAN_CHAIN_PER_VMC*2){
         scanShiftData= m_scanShiftData[index];
     }
     else std::cout<<"getScanShiftData:index is over"<<(MAX_SCAN_CHAIN_PER_VMC*2)<<std::endl;
  }

  csc::UINT32 getSubLeave();


  friend std::ostream& operator << (std::ostream&os, CSCCP_VecScan &obj);
 
 protected:

  csc::UINT32 m_uiRepeatCnt;
  bool m_uiScanWaveEngine;
  csc::UINT32 m_uiScanShiftLength;
  csc::UINT32 m_uiScanChainCount;
  csc::UINT32 m_uiScanAddrOffset;
  csc::VecMemAddr m_uiScanAbsAddr;
  csc::VecMemAddr m_uiScanLastAddr;

  std::vector<csc::UINT32> m_uiScanChannel;
  std::vector<csc::UINT32> m_uiScanChanBit;
  std::vector<csc::UINT32> m_uiScanChanType;
  std::vector<csc::UINT32> m_uiScanChainBusAddr;
  std::vector<csc::UINT32> m_uiScanChainBusID;
  std::vector<csc::UINT08> m_scanShiftData[MAX_SCAN_CHAIN_PER_VMC*2];
};


#endif
