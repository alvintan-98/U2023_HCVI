#include "CSCWaveSchemeScan.h"

using namespace std;
using namespace csc;


CSCWaveSchemeScan * CSCWaveSchemeScan::m_pInstance= 0;

CSCWaveSchemeScan::CSCWaveSchemeScan():
m_scanChainsPerBoard(0),
m_scanStartAddr(0),
m_bScanWave(false)
{

}

CSCWaveSchemeScan::~CSCWaveSchemeScan()
{

  m_mapVMemAddrToScanVMemLoc.clear();
}


CSCWaveSchemeScan *CSCWaveSchemeScan::getInstance()
{
    if (!m_pInstance ){
        m_pInstance = new CSCWaveSchemeScan();
    }
    return m_pInstance;
}


bool CSCWaveSchemeScan::getScanShiftLocations(csc::VecMemAddr vecMemAddr, csc::VecMemAddr &scanMemAddr,csc::UINT32 &offset)
{
  std::map<csc::VecMemAddr, std::pair<csc::VecMemAddr, csc::UINT32> >::const_iterator iter;
  iter= m_mapVMemAddrToScanVMemLoc.find(vecMemAddr);
  if(iter != m_mapVMemAddrToScanVMemLoc.end()){
      scanMemAddr=iter->second.first;
      offset=iter->second.second;
     // cout << " CSCWaveSchemeScan:Scan Shift at address " << iter->first << " is loaded @ "
     //<< iter->second.first << ":" << iter->second.second << endl;
      return true;
  }
  else{
    cout<<"Unknown ScanShiftLocations"<<endl;
#if 0
     CSCErrorUnknownScanShiftLocations e("Unknown ScanShiftLocations");
     e.c(e.getFormat(), vecMemAddr);
     THROW_FORMAT(e);
#endif
    return false;
  }
}

ostream& operator << (std::ostream&os,CSCWaveSchemeScan &obj)
{
  ios:: fmtflags iosFlags = os.flags(ios::internal| ios::hex| ios::showbase );
  char cFill = os.fill('0');

  os << "</CSCWaveSchemeScan" << endl;

  os << "Scan chains per board " <<obj.m_scanChainsPerBoard << endl;
  os << "Scan Start Address " << obj.m_scanStartAddr << endl;


  map<csc::VecMemAddr, pair<csc::VecMemAddr, csc::UINT32> >::const_iterator iter;
  for (iter =obj.m_mapVMemAddrToScanVMemLoc.begin(); iter !=obj.m_mapVMemAddrToScanVMemLoc.end(); ++iter)
  {
     os << "Scan Shift at address " << iter->first << " is loaded @ "
     << iter->second.first << ":" << iter->second.second << endl;
  }

  os << "/>" << endl;

  // restore stream
  os.fill(cFill);
  os.flags(iosFlags);
  return os;
}


