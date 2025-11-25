#ifndef _DMD_WF_CAPTURE_SUPPORT_H
#define _DMD_WF_CAPTURE_SUPPORT_H

#include <vector>
#include <map>
#include <string>
#include <stack>

#include "DMD_WFCompiler.h"
#include "CSCWaveToolCompareLevel.h"
#include "CInstrumentManager.h"
#include <set>
#include "dev/UTLWFCaptureSupport.h" // for UTLWFCaptureVoltageType

class ResetException : public std::exception { 
public:
  virtual const char* what() const throw() { return "User Reset occurred"; } 
};

class DMD_WFCPContext {
 public:
  DMD_WFCPContext();
  ~DMD_WFCPContext();

  struct DCM_CONTEXT {
      CSC::DMD::CSCDCMArm armCtrl;
      unsigned long long armAddr;
      CSC::DMD::CSCDCMTrig trigCtrl;
      unsigned int trigCyc;
      CSC::DMD::CSCEnableStatus stopCounterStatus;
      unsigned int stopCounter;   
      CSC::DMD::CSCDCMAttr capAttr;
      unsigned long long capStartAddr;
      std::vector<csc::VecMemAddr> capAddrs;
	  CSC::DMD::CSCCaptureMode captureMode;
  };

  void saveContext(const utl_IPinML &pins,
                   int start,
                   int capStartAddr,
                   int count);

  void setNewContext();

  void restoreContext();
  bool Valid() { return m_validContext; }
  unsigned int getCapMemoryAddr();

  void sweepEdgeOnFly( int iteration,
                       const std::vector<int> &vecElementalSig, 
                       csc::CycleCount realCycCnt,
		       int maxSample, 
		       double deltaTime,
		       std::vector<CSCWaveToolCompareLevel *> &capSigLevels );

  void save_voltage(const utl_IPinML &pins);
  void setVoltage( csc::SignalID sigId,
		   double voltValue,
		   double range );

  void restore_voltage();
  void save_dcm();
  void restore_dcm();

  // set DCM range which is interest by wavetool
  void setWaveTool_dcm( std::vector<csc::VecMemAddr> &startAddrList,
		std::vector<csc::VecMemAddr> &endAddrList,
        csc::CycleCount startCyc, csc::CycleCount endCyc );
  
  // disable those DCM setup which specified by waveform tool
  void disableWaveTool_dcm(  std::vector<csc::VecMemAddr> &startAddrList,
			     std::vector<csc::VecMemAddr> &endAddrList );
			
  void saveDCMCapturePtr();
  void restoreDCMCapturePtr();

  // save the original edge data
  // get the sweelable edges
  void getSweepableEdges( const utl_IPinML &pins );

  void setSweepableEdges();

  void restoreSweepableEdges();

  double getMaxPeriod();

  void SetInstrumentInfo(void *instrumentPtr, int timeOut, int objId, int site);

  // execute pattern burst, DCM record the cycle, vmem addr and tset/fset. 
  void setupForCaptureBurst(const utl_IPinML &pins, int start, int capStartAddr, int count);
  void readCapInfo(const utl_IPinML &pins, int start, int count);

  const std::set<std::pair<csc::UINT32, csc::UINT32> > & getTsetFsets() { return m_tsetFsets; }
  const std::map<int, csc::VecMemAddr> & getCycVmemMap() { return m_mapCycVmem; }
  const std::map<csc::VecMemAddr, csc::UINT32> & getVmemPeriod() { return m_mapVmemPeriod; }
  void getStartStopCycle(int  &startCycle, int &stopCycle) { 
        if ( !m_mapCycVmem.empty() ) {
            startCycle = m_mapCycVmem.begin()->first; 
            stopCycle = m_mapCycVmem.rbegin()->first;
        }
  }
  const std::vector<bool> &getVecInvalidFormat() { return m_vecInvalidFormat; }
 private:

  csc::VecMemAddr m_dcmCapturePtr;

  bool m_bDCMRestore;
  std::map<csc::UINT32, double> m_mapSigVohVal;
  std::map<csc::UINT32, double> m_mapSigRange;
  std::map<csc::UINT32, double> m_mapSigVolVal;
  std::vector<csc::UINT32> m_sigDisComparatorList;
  std::map<csc::VecMemAddr, csc::UINT32> m_mapVmemPeriod;
  std::map<int, csc::VecMemAddr> m_mapCycVmem;
  std::set<std::pair<csc::UINT32, csc::UINT32> > m_tsetFsets;
  std::vector<bool> m_vecInvalidFormat;

  // map between sigName to <FSet, Edge>
  std::map<int, std::map<csc::UINT32, signed int> > m_mapSweepableFsetEdge;
  // map between sigName to <Tset, Edge>
  std::map<int, std::map<csc::UINT32, signed int> > m_mapTsetEdge;

  std::vector<std::string> m_vecDCM_startLabelNameList;
  std::vector<std::string> m_vecDCM_endLabelNameList;

  DCM_CONTEXT m_dcm;
  int m_pgid;
  CSCInstrumentType *m_instrumentType;
  int m_hwType;
  CSCInstrumentManager *m_pIM;
  csc::VecMemAddr m_seqStartAddr;
  csc::VecMemAddr m_seqStopAddr;
  DMD_WFCompiler *m_wfCompiler;
  unsigned int m_capMemoryAddr;
  unsigned int m_WFCaptureObjID;
  int m_site;

  int m_capStartAddr;
  int m_start;
  int m_count;
  bool m_validContext;
  bool m_contextSaved;
};

class DMD_WFCPTrilevelTransInfo {
   public:
        DMD_WFCPTrilevelTransInfo(int pgid) : m_pgid(pgid) {}
        ~DMD_WFCPTrilevelTransInfo() {}
        int GetPgid() { return m_pgid; }
        std::vector<std::pair<double, char> >&GetTransitionVector() { return m_transitionTimeStatePairs; }
   private:
        int m_pgid;
        std::vector<std::pair<double, char> > m_transitionTimeStatePairs;
};

class DMD_WFCPScopeTransInfo {
   public:
        DMD_WFCPScopeTransInfo(int pgid) : m_pgid(pgid) {}
        ~DMD_WFCPScopeTransInfo() {}
        int GetPgid() { return m_pgid; }
        std::vector<std::pair<double, char> >&GetTransitionVector() { return m_transSampleStatePairs; }
   private:
        int m_pgid;
        std::vector<std::pair<double, char> > m_transSampleStatePairs;
};

class DMD_WFCPManager {
 public:
  static DMD_WFCPManager * getInstance();

  ~DMD_WFCPManager();

  bool CaptureInProgress() { return m_captureInProgress; }

  void setFocus_Actual( csc::UINT32 siteNum,
			double deltaTime,
                        const utl_IPinML &pins);

  void getTransInfoFromCaptureMemory(int nSample); // number of samples per voltage level

  void getWaveSchemeData_Actual(  
     int iteration,
     int nSample
     );
  
  bool release_Actual();

  DMD_WFCPContext * getContext() { if ( !m_pContext ) m_pContext = new DMD_WFCPContext(); return m_pContext; }
  void fillResponseDatalogStream(std::map<csc::SignalID, DMD_WFCPTrilevelTransInfo *> &info);
  void fillScopeDatalogStream(std::map<csc::SignalID, DMD_WFCPScopeTransInfo *> &info, 
                              double resoVal, int level);
  void processCompareLevels(const utl_IPinML &pins, double vol, UTLWFCaptureVoltageType volType, double voh, UTLWFCaptureVoltageType vohType);

  void processCompareLevels(const utl_IPinML &pins,double vol, double voh);

  double getDuration();
  
  void removeContext();

  const double getPeriodResolution() const;
  unsigned int getNumSamples(double resolution);

 private:

  DMD_WFCPManager();

  DMD_WFCPManager(DMD_WFCPManager &src );

  DMD_WFCPManager& operator = (DMD_WFCPManager & src );

  void checkElementalSig_Actual(const utl_IPinML &pins);

  bool setCycleRange_Actual( csc::CycleCount startCyc, csc::CycleCount endCyc);


  bool construct_site_act( csc::UINT32 siteNum,
			   std::vector<csc::SignalID> &vecGrpSigID,
			   std::vector<csc::SignalID> &vecElementalSigID,
			   std::vector<csc::Channel>  &vecChannel );
  
  bool construct_cycleCollection_act( std::vector<csc::SignalID> &vecGrpSigID,
				      std::vector<csc::SignalID> &vecElementalSigID,
				      std::vector<csc::Channel>    &vecChannel,
				      CSCWaveSchemeCycleCollection *pCycleCollection  );
  
  bool construct_cycle_act( csc::CycleCount cyc,
			    std::vector<csc::SignalID> &grpSigID, 
			    std::vector<csc::SignalID> &vecElementalSigID,
			    std::vector<csc::Channel> &vecChannel,
			    CSCWaveSchemePerCycle *pWaveCycle );
  
  bool construct_signal_act( csc::CycleCount cyc,
			     csc::SignalID grpSigID,
			     std::vector<csc::SignalID> &vecElementalSigID,
			     std::vector<csc::Channel> &vecChannel,
			     CSCWaveSchemePerSignals *pWaveSignal );
  
  bool construct_elemental_act( csc::CycleCount cyc,
				csc::SignalID elementalSigID,
				csc::Channel chanNum,
				CSCWaveSchemePerElemental *pWaveElemental );
  
  void check_TriLevel_DCM_Limit( csc::CycleCount startCyc,
				 csc::CycleCount endCyc,
				 csc::UINT32 nSample,
				 double sampleRate);

  void clearActualDataMem();

  csc::UINT32 m_uiMode;

  // Actual Waveform 
  CSCWaveSchemePerSite *m_pWaveSchemePerSite_act;
  csc::UINT32 m_uiFocusCnt_act;
  csc::CycleCount m_cycStart_act;
  csc::CycleCount m_cycEnd_act;
  csc::CycleCount m_cycPrevEnd_act;
  double          m_voltRange_act;
  std::vector<CSCWaveToolCompareLevel *> m_vecCapSigLevels;
  std::vector<csc::SignalID> m_vecElementalSig_act;
  std::vector<csc::UINT32>   m_vecChannel_act;
  std::vector<double>        m_vecVoltage;
  double          m_deltaTime_act;
  csc::UINT32 m_uiSite_act;
  CSCInstrumentType *m_pInstrument;

  // mapping between cycle and vector memory address
  // m_cycOffset is the first element of mapping
  // using stl::vector instead of stl::map to speed up performance
  csc::CycleCount m_cycOffset;      
  std::vector<csc::VecMemAddr> m_vecCycVecMemAddr;

  DMD_WFCPContext *m_pContext;
  static DMD_WFCPManager *m_pInstance;
  std::vector<int> m_pgids;
  std::map<csc::keEvent, int> m_statesTransMap;
  bool m_captureInProgress;
  //
  // Capture inputs
  unsigned int m_nSamples; // number of samples per voltage level of capture
  csc::CycleCount m_startCyc;           // start/stop cycles from the last executed burst;
  csc::CycleCount m_stopCyc;
  std::stack<unsigned int> m_savedCaptureAddresses;
};

#endif
