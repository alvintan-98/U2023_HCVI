#ifndef CSCDM_CHAN_DATA_H
#define CSCDM_CHAN_DATA_H

#include "CSCDM_CycData.h"
#include "CSCWaveSchemePerSite.h"
#include <map>
#include <vector>

class CSCDM_ChanData {
 public:
  CSCDM_ChanData();
  CSCDM_ChanData( CSCDM_ChanData & src );
  ~CSCDM_ChanData();

  CSCDM_ChanData & operator = ( CSCDM_ChanData & rhs );

  void setDeltaTime( double deltaTime );


  void insert( csc::UINT32 chan, csc::CycleCount cyc, double deltaT, csc::UINT32 event );


  void setData( csc::UINT32 chan, csc::CycleCount cyc, double deltaT, csc::UINT32 event );
  void optimizeEvent();


  void getOptimizeEventMap( csc::UINT32 chan, csc::CycleCount cyc, std::map<double, csc::UINT32>& mapOptData);

  bool convWaveScheme( std::vector<csc::SignalID> &vecElementalSigID,
		       std::vector<csc::ResID> &vecResID,
		       std::vector<csc::Channel> &vecChannel,
		       csc::CycleCount cycStart,
		       csc::CycleCount cycSize,
		       CSCWaveSchemePerSite *pWaveSite);


 private:

  bool wave_construct_cycleCollection( CSCWaveSchemePerSite *pSchemePerSite,
				       std::vector<csc::SignalID> &vecElementalSigID,
				       std::vector<csc::ResID> &vecResID,
				       std::vector<csc::Channel> &vecChannel,
				       csc::CycleCount cycStart,
				       csc::CycleCount cycSize,
				       CSCWaveSchemeCycleCollection *pCycleCollection );

  bool wave_construct_cycle( CSCWaveSchemePerSite *pSchemePerSite,
			     std::vector<csc::SignalID> &vecElementalSigID,
			     std::vector<csc::ResID> &vecResID,
			     std::vector<csc::Channel> &vecChannel,
			     csc::CycleCount currCyc,
			     CSCWaveSchemePerCycle *pSchemeCycle );
  
  bool wave_construct_signals( CSCWaveSchemePerSite *pSchemePerSite,
			       csc::SignalID &elementalSigID,
			       csc::Channel  &channel,
			       csc::ResID resID,
			       csc::CycleCount currCyc,
			       CSCWaveSchemePerSignals *pSchemeSignal );
  
  bool wave_construct_elemental( CSCWaveSchemePerSite *pSchemePerSite,
				 csc::SignalID &elementalSigID,
				 csc::Channel &channel,
				 csc::ResID resID,
				 csc::CycleCount currCyc,
				 CSCWaveSchemePerElemental *pSchemeElemental );
  double m_deltaTime;
  std::map<csc::UINT32, CSCDM_CycData *> m_mapChanCyc;

};

#endif
