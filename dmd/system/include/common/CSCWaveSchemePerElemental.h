#ifndef _CSC_WAVE_SCHEME_PER_ELEMENTAL_
#define _CSC_WAVE_SCHEME_PER_ELEMENTAL_

#include <map>
#include <iostream>
#include "CSCInstrumentTypes.h"
#include <string>
#include "CSCWaveSchemePerEvent.h"

// collection of per channel information

class CSCWaveSchemePerElemental {
 public:
  CSCWaveSchemePerElemental();
  CSCWaveSchemePerElemental( CSCWaveSchemePerElemental & src );
  ~CSCWaveSchemePerElemental();

  CSCWaveSchemePerElemental & operator = (CSCWaveSchemePerElemental & src );

  void setTestResult( bool result ) { m_bTestResult = result; }
  bool getTestResult() { return m_bTestResult; }

  void setChan( csc::UINT32 chan ) { m_uiChan = chan; }
  csc::UINT32 getChan() { return m_uiChan; }

  void setElementalSig( csc::SignalID sigID ) { m_elementalSigID = sigID; }
  csc::SignalID getElementalSig() { return m_elementalSigID; }

  void setResID( csc::ResID resID) { m_resID = resID; }
  csc::ResID getResID() { return m_resID; }

  bool insert( csc::UINT32 tgEdge, CSCWaveSchemePerEvent *pWaveEvent );
  bool remove( csc::UINT32 tgEdge );

  CSCWaveSchemePerEvent * getEdgeData( csc::UINT32 tgEdge );

  const std::map<csc::UINT32, CSCWaveSchemePerEvent *> & getMapWaveformEdge() {
    return m_mapTgEdgeToEvent;
  }

  CSCWaveSchemePerEvent *getLastEvent( csc::UINT32 currEdge );

  void clear();

  bool setZero();

  friend std::ostream& operator << (std::ostream&os,CSCWaveSchemePerElemental &obj);

 private:

  bool m_bTestResult;
  csc::UINT32 m_uiChan;             // channel identification
  csc::SignalID m_elementalSigID;
  csc::ResID m_resID;
  std::map< csc::UINT32, CSCWaveSchemePerEvent *> m_mapTgEdgeToEvent;

};

#endif
