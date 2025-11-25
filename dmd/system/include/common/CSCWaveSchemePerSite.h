#ifndef _CSC_WAVE_SCHEME_PER_SITE_
#define _CSC_WAVE_SCHEME_PER_SITE_

#include <ostream>
#include "CSCWaveSchemeCycleCollection.h"

class CSCWaveSchemePerSite {
 public:
  CSCWaveSchemePerSite();
  CSCWaveSchemePerSite( CSCWaveSchemePerSite & src );
  ~CSCWaveSchemePerSite();

  CSCWaveSchemePerSite & operator = (CSCWaveSchemePerSite & src );

  void setSite( csc::UINT32 site) { m_uiSite = site; }
  csc::UINT32 getSite() { return m_uiSite; }

  void setCycleCollection( CSCWaveSchemeCycleCollection *pCycCollection );
  CSCWaveSchemeCycleCollection *getCycleCollection() { return m_pCycleCollection; }

  void setPeriodResolution( double periodResol ) { m_dPeriodResolution = periodResol; }
  double getPeriodResolution() { return m_dPeriodResolution; }

  void setStartCyc( csc::CycleCount startCyc){ m_usrStartCyc = startCyc; }
  void setEndCyc( csc::CycleCount endCyc){ m_usrEndCyc = endCyc; }

  csc::CycleCount getStartCyc() const { return m_usrStartCyc; };
  csc::CycleCount getEndCyc() const { return m_usrEndCyc; }


  CSCWaveSchemePerEvent* getLastEvent( csc::CycleCount currCyc,
				       csc::SignalID sigID,
				       csc::SignalID elemID,
				       csc::keTG_Edge currEdge );


  friend std::ostream& operator << (std::ostream&os, CSCWaveSchemePerSite &obj);

 private:

  csc::UINT32 m_uiSite;
  double      m_dPeriodResolution;
  CSCWaveSchemeCycleCollection *m_pCycleCollection;
  csc::CycleCount m_usrStartCyc;
  csc::CycleCount m_usrEndCyc;

};

#endif
