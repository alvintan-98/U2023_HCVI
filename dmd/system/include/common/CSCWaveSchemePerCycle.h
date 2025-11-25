#ifndef _CSC_WAVE_SCHEME_PER_CYCLE_H_
#define _CSC_WAVE_SCHEME_PER_CYCLE_H_

#include <string>
#include <ostream>
#include <map>
#include "CSCWaveSchemePerSignals.h"

class CSCWaveSchemePerCycle {

 public:

  CSCWaveSchemePerCycle( );
  CSCWaveSchemePerCycle( CSCWaveSchemePerCycle &src );
  ~CSCWaveSchemePerCycle();

  CSCWaveSchemePerCycle & operator = (CSCWaveSchemePerCycle & src );

  void setPeriod( csc::UINT32 period ){
    m_uiPeriod = period;
  }
  csc::UINT32 getPeriod() { return m_uiPeriod; }

  bool insert( csc::SignalID sigID, CSCWaveSchemePerSignals *pSchemeSignals );
  bool remove( csc::SignalID sigID );
  CSCWaveSchemePerSignals * getPerSignal( csc::SignalID sigID );

  const std::map<csc::SignalID, CSCWaveSchemePerSignals *> & getMapPerSignals()
    { return m_mapPerSignals; }

  CSCWaveSchemePerEvent* getLastEvent( csc::SignalID sigID,
				       csc::SignalID elemID,
				       csc::keTG_Edge currEdge );

  CSCWaveSchemePerEvent* getCurrEvent( csc::SignalID sigID,
				       csc::SignalID elemID,
				       csc::keTG_Edge currEdge );

  void setVectorTag( csc::UINT32 vecTag ) { m_uiVectorTag = vecTag; }
  csc::UINT32 getVecTag() { return m_uiVectorTag; }

  void setTagOffset( csc::UINT32 tagOffset ) { m_uiTagOffset = tagOffset; }
  csc::UINT32 getTagOffset() { return m_uiTagOffset; }

  void clear();
  friend std::ostream& operator << (std::ostream&os, CSCWaveSchemePerCycle &obj);
 private:

  std::map<csc::SignalID, CSCWaveSchemePerSignals *> m_mapPerSignals;
  csc::UINT32  m_uiPeriod;  // qunatified from period resolution
  csc::UINT32  m_uiVectorTag;
  csc::UINT32  m_uiTagOffset;
};

#endif
