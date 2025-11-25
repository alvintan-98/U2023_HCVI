#ifndef CSC_WAVE_SCHEME_CYCLE_COLLECTION_
#define CSC_WAVE_SCHEME_CYCLE_COLLECTION_

#include "CSCWaveSchemePerCycle.h"
#include <map>

class CSCWaveSchemeCycleCollection {
 public:
  CSCWaveSchemeCycleCollection();
  CSCWaveSchemeCycleCollection( CSCWaveSchemeCycleCollection& src );
  ~CSCWaveSchemeCycleCollection();

  CSCWaveSchemeCycleCollection& operator =( CSCWaveSchemeCycleCollection & src );

  bool insert( csc::CycleCount cycCnt, CSCWaveSchemePerCycle *pPerCycle );
  bool remove( csc::CycleCount cycCnt );
  CSCWaveSchemePerCycle * getPerCycle( csc::CycleCount  cycCnt );

  const std::map<csc::CycleCount, CSCWaveSchemePerCycle*> & getMapPerCycle()
    { return m_mapCycleScheme; }

  CSCWaveSchemePerEvent* getLastEvent( csc::CycleCount currCyc,
				       csc::SignalID sigID,
				       csc::SignalID elemID,
				       csc::keTG_Edge currEdge );

  CSCWaveSchemePerEvent* getCurrEvent ( csc::CycleCount currCyc,
					csc::SignalID sigID,
					csc::SignalID elemID,
					csc::keTG_Edge currEdge );

  friend std::ostream& operator << (std::ostream&os,
				    CSCWaveSchemeCycleCollection &obj);

 private:


  std::map<csc::CycleCount, CSCWaveSchemePerCycle *> m_mapCycleScheme;
};

#endif
