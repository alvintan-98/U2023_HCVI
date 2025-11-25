#ifndef CSC_WAVE_SCHEME_PER_SIGNALS_H_
#define CSC_WAVE_SCHEME_PER_SIGNALS_H_

#include <map>
#include <iostream>
#include "CSCWaveSchemePerElemental.h"

class CSCWaveSchemePerSignals
{
 public:
  CSCWaveSchemePerSignals();
  CSCWaveSchemePerSignals( CSCWaveSchemePerSignals & src );
  ~CSCWaveSchemePerSignals();

  CSCWaveSchemePerSignals & operator = (CSCWaveSchemePerSignals & src );

  const std::map<csc::SignalID,CSCWaveSchemePerElemental *> & getMaptoElemental() {
    return m_mapSigIDtoElemental;
  }

  CSCWaveSchemePerElemental *getElemental( csc::SignalID sigID );

  bool insert( csc::SignalID sigID, CSCWaveSchemePerElemental *pElemental );
  bool remove( csc::SignalID sigID );

  CSCWaveSchemePerEvent *getLastEvent( csc::SignalID sigID, csc::SignalID elemID, csc::keTG_Edge currEdge );

  CSCWaveSchemePerEvent *getCurrEvent( csc::SignalID sigID, csc::SignalID elemID, csc::keTG_Edge currEdge );

  bool setZero();

  friend std::ostream& operator << (std::ostream&os,CSCWaveSchemePerSignals &obj);

 private:
  void clear();

  // It has to be an elemental signal ID
  std::map<csc::SignalID,CSCWaveSchemePerElemental *> m_mapSigIDtoElemental;

};


#endif
