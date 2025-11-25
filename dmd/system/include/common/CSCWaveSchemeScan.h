#ifndef CSC_WAVE_SCHEME_SCAN_
#define CSC_WAVE_SCHEME_SCAN_

#include <map>
#include <iostream>
#include "CSCBasicTypes.h"
#include "CSCInstrumentTypes.h"
#include <string>

class CSCWaveSchemeScan {
 public:
  CSCWaveSchemeScan();
  ~CSCWaveSchemeScan();

     //## Returns the only instance of this class.
  static CSCWaveSchemeScan* getInstance();


    //## Returns number of scan chains per board.
   csc::UINT32 getScanChainsPerBoard() const { return m_scanChainsPerBoard; }

   void  setScanChainsPerBoard(csc::UINT32 scanChainsPerBoard) {
        m_scanChainsPerBoard = scanChainsPerBoard;
   }

   //## Returns number of scan chains per board.
  csc::VecMemAddr getScanStartAddr() const { return m_scanStartAddr; }

   void  setScanStartAddr(csc::VecMemAddr scanStartAddr) {
        m_scanStartAddr = scanStartAddr;
   }

     //## Returns number of scan chains per board.
  csc::VecMemAddr getWaveStartAddr() const { return m_waveStartAddr; }

   void  setWaveStartAddr(csc::VecMemAddr waveStartAddr) {
        m_waveStartAddr = waveStartAddr;
   }

    //## For specified vmem region returns vmem address and offset for each scan in the region.
   void setScanShiftLocations( std::map<csc::VecMemAddr,std::pair<csc::VecMemAddr, csc::UINT32> > &mapVMemAddrToScanVMemLoc){
       m_mapVMemAddrToScanVMemLoc = mapVMemAddrToScanVMemLoc;
   }

   bool getScanShiftLocations(csc::VecMemAddr vecMemAddr, csc::VecMemAddr &scanMemAddr ,csc::UINT32 &offset);


    //## Returns number of scan chains per board.
   bool getScanWave() const { return m_bScanWave; }

   void  setScanWave(bool bScanWave) {
        m_bScanWave = bScanWave;
   }


  friend std::ostream& operator << (std::ostream&os,CSCWaveSchemeScan &obj);

 private:

    // sigleton implmentation.
  static CSCWaveSchemeScan* m_pInstance;

     //Vector memory address to scan DRAM location (Vmem addr and offset) map.
   std::map<csc::VecMemAddr,std::pair<csc::VecMemAddr, csc::UINT32> > m_mapVMemAddrToScanVMemLoc;

    //Number of scan chains per board.
   csc::UINT32 m_scanChainsPerBoard;
     //scan start address; .
   csc::VecMemAddr m_scanStartAddr;
      //Waveform start Vector Address
   csc::VecMemAddr m_waveStartAddr;
   //Only check the signalList selected by Waveform Tool
   bool m_bScanWave;


};

#endif
