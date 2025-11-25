// ************************************+**************************************** 
// pd_digital_capture.cpp
// This is the physical driver for PD3x digital type to handle capture tool properties
// ***************************************************************************** 

#include "pd_digital.h"
#include "PD_WFCaptureSupport.h"
#include "UTL_CosmosExceptions.h"
#include "dev/UTLDigitalSupport.h"
#include "Profiler/Region_Timer.hxx"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "UnisonDriver.h"



using namespace LTXC;

namespace {
  UTL_PROPERTY_MANAGER *propMgr = NULL;

  // This property is used to save any hardware state (e.g. compare levels) that needs
  // to be restored after the capture.
  //
  // This property is also used to gather information about the burst execution
  // The property will be called twice with a burst execution in between the two calls.
  //
  // Iteration 0 should store the hardware state.
  // Iteration 1 should do nothing.
  // This property is used for both waveform capture and pattern debug
  //
  // Inputs:
  //     UTL_WFCaptureStruct.objectId - the object ID used to instantiate the UTLWFCapture model support class
  //     UTL_WFCaptureStruct.iteration - 0 = before burst execution, 1 = after burst execution
  class PD_WFCP_SAVE : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    PD_WFCP_SAVE() :
      UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_DT_WFCP_SAVE,
                                static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)) {
    }
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };

  // This property is used to restore any hardware state which was saved during
  // DIGITAL_PR_DT_WFCP_SAVE.
  // This property is used for both waveform capture and pattern debug
  class PD_WFCP_RESTORE : public UTL_PROPERTY_STRUCT
  {
  public:
    PD_WFCP_RESTORE() :
      UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_WFCP_RESTORE,
                          static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)) {
    }
    void Write(UTL_GENERIC_STRUCT const &value);
  };

  // This property allows the digital type driver to report to the global
  // driver the total number of pattern executions that will be required
  // to perform the capture on this digital type. The number of pattern
  // executions is broken up into number of executions for response low
  // (tri-level exec) and the number of executions for scope log.
  //
  // Inputs:
  //    UTL_WFCaptureProgressCalcStruct.wfCaptureId - the object ID used to instantiate the UTLWFCaptureSupport model support class
  //
  // Outputs:
  //    UTL_WFCaptureProgressCalcPerDriverStruct.numResponseIterations - number of iterations required for response log
  //    UTL_WFCaptureProgressCalcPerDriverStruct.numScopeIterations    - number of iterations required for scope log
  class PD_WFCP_PROGRESS_CALC : public UTL_PROPERTY_STRUCT
  {
  public:
    PD_WFCP_PROGRESS_CALC() :
      UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_WFCP_PROGRESS_CALC,
                          static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)) {
    }
    void Read(UTL_GENERIC_STRUCT &value);
  };

  class PD_WFCP_TRI_LEVEL_EXEC : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    PD_WFCP_TRI_LEVEL_EXEC() :
      UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_DT_WFCP_TRI_LEVEL_EXEC,
                                static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)) {
    }
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };

  // This property generates the scope log trace of the waveform capture.
  class PD_WFCP_SCOPE_EXEC : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    PD_WFCP_SCOPE_EXEC() :
      UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_DT_WFCP_SCOPE_EXEC,
                                static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)) {
    }
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };
}

void PD_WFCP_SAVE::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

  UTL_WFCaptureStruct const &val(static_cast<UTL_WFCaptureStruct const &>(value));
  // PD only need iteration0 to saves hardware state (no pattern execution like D96/GX)
  if (val.iteration)
    return;

  try {
    // filter passed in pins to pd hwattr
    utl_IPinML pdPins(pins);
    pdPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
    // do not filter by site since some context are per segment thus siteless
    PD_WFCManager *wfcpMgr(PD_WFCManager::getInstance());
    wfcpMgr->saveContext(pdPins);
  }
  UTL_COSMOS_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "Property", this->GetName());
}

void PD_WFCP_RESTORE::Write(UTL_GENERIC_STRUCT const &value)
{
  Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

  try {
    PD_WFCManager::getInstance()->restoreContext();
    PD_WFCManager::releaseInstance();
  }
  UTL_COSMOS_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "Property", this->GetName());
}

void PD_WFCP_PROGRESS_CALC::Read(UTL_GENERIC_STRUCT &value)
{
  Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

  UTL_WFCaptureProgressCalcStruct &val(static_cast<UTL_WFCaptureProgressCalcStruct &>(value));
  UTLWFCaptureSupport wfCapture(val.wfCaptureId);
  UTLWFCaptureGlobalParams globalParams(wfCapture.GetGlobalParams());
  try {
    utl_HWAttr PD_HWAttr(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
    PD_WFCManager *wfcpMgr(PD_WFCManager::getInstance());

    // Get the responseLog / scopeLog enables
    bool trilevelEnabled(false), scopeEnabled(false); 
    for (int idx(0), numRows(wfCapture.GetNumRows()); idx < numRows && !(trilevelEnabled && scopeEnabled); ++idx) {
      UTLWFCaptureRowParams rowParams(wfCapture.GetRowParams(idx));
      if (rowParams.rowType != UTLWFCaptureRowDisabled) {
        utl_IPinML rowIPinML(UTL_GetInternalPinML(rowParams.pins));
        // rowParams.pins prevalidated, filter by hwtype and site
        if (rowIPinML.GetHWTypes(globalParams.site).Contains(PD_HWAttr)) {
          trilevelEnabled |= rowParams.rowType == UTLWFCaptureRowTrilevel;
          scopeEnabled    |= rowParams.rowType == UTLWFCaptureRowScope;
        }
        // else skip if row does not contain any PD pins
      }
      // else skip if row is not enabled
    }

    // Get the aproximated number of bursts per pair of voltage levels
    int const numBurstsPerLevel((!trilevelEnabled && !scopeEnabled) ? -1 :
                                wfcpMgr->getNumBursts(globalParams.resolution, globalParams.duration));
    UTL_WFCaptureProgressCalcPerDriverStruct &wfcpd(val.GetResultStruct(PD_DIGITAL_DRIVER::GetDriver()));
    wfcpd.numResponseIterations = (!trilevelEnabled) ? 0 : numBurstsPerLevel;
    wfcpd.numScopeIterations = (!scopeEnabled) ? 0 : numBurstsPerLevel * wfcpMgr->getVSteps(globalParams.numberVoltageSteps);
#ifdef PD_WFC_DEBUG
    std::cout <<"PD_WFCP_PROGRESS_CALC::Read numResponseIterations="<<wfcpd.numResponseIterations<<", numScopeIterations="<<wfcpd.numScopeIterations<<std::endl;
#endif
  }
  UTL_COSMOS_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), globalParams.site, "Property", this->GetName());
}

void PD_WFCP_TRI_LEVEL_EXEC::Write(utl_IPinML const& pins, UTL_GENERIC_STRUCT const& value)
{
    Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

    UTL_WFCaptureStruct& val(static_cast<UTL_WFCaptureStruct&>(const_cast<UTL_GENERIC_STRUCT&>(value)));
    UTLWFCaptureSupport wfCapture(val.objectId);
    UTLWFCaptureGlobalParams globalParams(wfCapture.GetGlobalParams());
    if (!pins.GetHWTypes(globalParams.site).Contains(PD_DIGITAL_DRIVER::GetPDHWAttrFilter()))
        return;

    PD_WFCManager *wfcpMgr(PD_WFCManager::getInstance());
    try
    {
        int const iteration(val.iteration);

#ifdef PD_WFC_DEBUG
    std::cout <<"PD_WFCP_TRI_LEVEL_EXEC::Write iteration="<<iteration<<std::endl;
#endif
        if (iteration > 0 && !wfcpMgr->CaptureInProgress()) // the capture is completed, nothing to do
            return;

        // get the wave data.
        // capturing could be differ with value which comes from the tool
        PD_WFCManager::TransInfoMap pgidTransInfos;
        if (iteration == 0) // First execution, only set up capture
        {
            // PD_WFCManager will select PD pins
            wfcpMgr->setupResponseCapture(val.objectId, pins);
            //wfcpMgr->calcPipelineOffset(); // Mahesh revisit if we need this for PD
        }
        else // report the wave data captured from previous iteration
        {
            Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            wfcpMgr->fillResponseDatalogStream(hwc, pgidTransInfos);
            double const resolution(wfcpMgr->getHwResolution());
            for (PD_WFCManager::TransInfoMap::const_iterator ttr(pgidTransInfos.begin()), tEnd(pgidTransInfos.end()); ttr != tEnd; ++ttr)
                wfCapture.TrilevelReportWaveform(wfcpMgr->getPhaseIdx(), ttr->first, 3, resolution, ttr->second.timeStates);
        }

        // isLasBurst is valid only after fillResponseDatalogStream
        val.captureNotComplete = !wfcpMgr->isLastBurst();
#ifdef PD_WFC_DEBUG
    std::cout <<"  captureNotComplete="<<val.captureNotComplete<<std::endl;
#endif

        if (val.captureNotComplete) // Setup for the next burst
            wfcpMgr->setupNextBurst(val.objectId);
        else // finalize results at last phase
        {
            for (PD_WFCManager::TransInfoMap::const_iterator ttr(pgidTransInfos.begin()), tEnd(pgidTransInfos.end()); ttr != tEnd; ++ttr)
                wfCapture.TrilevelFinalizeWaveform(ttr->first, globalParams.duration, PD_RESOLUTION_DC);
#ifdef PD_WFC_DEBUG
    std::cout <<"  TrilevelFinalize"<<std::endl;
#endif
            wfcpMgr->releaseCapture();
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), globalParams.site, "Property", this->GetName());
}

void PD_WFCP_SCOPE_EXEC::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

  UTL_WFCaptureStruct &val(static_cast<UTL_WFCaptureStruct &>(const_cast<UTL_GENERIC_STRUCT &>(value)));
  UTLWFCaptureSupport wfCapture(val.objectId);
  UTLWFCaptureGlobalParams globalParams(wfCapture.GetGlobalParams());
  if (!pins.GetHWTypes(globalParams.site).Contains(PD_DIGITAL_DRIVER::GetPDHWAttrFilter()))
    return;

  PD_WFCManager *wfcpMgr(PD_WFCManager::getInstance());
  try {
    int const iteration(val.iteration);

#ifdef PD_WFC_DEBUG
    std::cout <<"PD_WFCP_SCOPE_EXEC::Write iteration="<<iteration<<std::endl;
#endif
    if (iteration > 0 && !wfcpMgr->CaptureInProgress()) // the capture is completed, nothing to do
      return;

    PD_WFCManager::TransInfoMap pgidTransInfos;
    if (iteration == 0) { // First execution, only set up capture
      wfcpMgr->setupScopeCapture(val.objectId, pins);
      // wfcpMgr->calcPipelineOffset();  // Mahesh revisit if we need this for PD
    }
    else { // report the wave data captured from previous iteration
      Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
      // GX_WFCManager keeps track of last burst/phase/vstep
      wfcpMgr->fillScopeDatalogStream(hwc, pgidTransInfos);
      double const resolution(wfcpMgr->getHwResolution());
      for (PD_WFCManager::TransInfoMap::const_iterator ttr(pgidTransInfos.begin()), tEnd(pgidTransInfos.end()); ttr != tEnd; ++ttr) {
        PD_WFCManager::TransInfo const &transInfo(ttr->second);
        wfCapture.ScopeReportWaveform(wfcpMgr->getPhaseIdx(), ttr->first, 3, resolution,
                                      transInfo.vol, transInfo.voh,
                                      transInfo.timeStates);
      }
    }

    // isLasBurst is valid only after fillResponseDatalogStream
    val.captureNotComplete = !wfcpMgr->isLastBurst();
#ifdef PD_WFC_DEBUG
    std::cout <<"  captureNotComplete="<<val.captureNotComplete<<std::endl;
#endif

    if (val.captureNotComplete) {// Setup for the next burst
      wfcpMgr->setupNextBurst(val.objectId); // call first
      wfcpMgr->setupNextStep(); // call second since it depends on setups in setupNextBurst
    }
    else { // finalize results at last phase, last vstep
      for (PD_WFCManager::TransInfoMap::const_iterator ttr(pgidTransInfos.begin()), tEnd(pgidTransInfos.end()); ttr != tEnd; ++ttr)
        wfCapture.ScopeFinalizeWaveform(ttr->first, globalParams.duration, PD_RESOLUTION_DC);
#ifdef PD_WFC_DEBUG
    std::cout <<"  ScopeFinalize"<<std::endl;
#endif
      wfcpMgr->releaseCapture();
    }
  }
  UTL_COSMOS_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), globalParams.site, "Property", this->GetName());
}

//**********************************************************************************
void PD_DIGITAL_DRIVER::InitializeCapture()
{
    propMgr = GetPropertyManager();

    RegisterProperty (new PD_WFCP_PROGRESS_CALC());
    RegisterProperty (new PD_WFCP_TRI_LEVEL_EXEC());
    RegisterProperty (new PD_WFCP_SCOPE_EXEC());
    RegisterProperty (new PD_WFCP_SAVE ());
    RegisterProperty (new PD_WFCP_RESTORE());
}

