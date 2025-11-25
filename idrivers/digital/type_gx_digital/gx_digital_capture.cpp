/*************************************************************************\
* (c) Copyright 2014-2014, Xcerra Corporation                             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Xcerra.  Unless otherwise agreed to in       *
*   writing by Xcerra, you have no license to use or exploit this         *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Xcerra.                 *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "gx_digital.h"
#include "GX_WFCaptureSupport.h"
#include "UTL_CosmosExceptions.h"
#include "dev/UTLDigitalSupport.h"
#include "Profiler/Region_Timer.hxx"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "UnisonDriver.h"

//#define GX1_WFC_DEBUG

using namespace LTXC;

namespace {
  UTL_PROPERTY_MANAGER *propMgr = NULL;

  // This property is used to save any hardware state (e.g. compare levels) that needs
  // to be restored after the capture.
  //
  // This property is also used to gather information about the burst execution
  // The property will be called twice with a burst execution in between the two calls.
  //
  // Iteration 0 should store MP1 hardware state.
  // Iteration 1 should do nothing.
  // This property is used for both waveform capture and pattern debug
  //
  // Inputs:
  //     UTL_WFCaptureStruct.objectId - the object ID used to instantiate the UTLWFCapture model support class
  //     UTL_WFCaptureStruct.iteration - 0 = before burst execution, 1 = after burst execution
  class GX_WFCP_SAVE : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    GX_WFCP_SAVE() :
      UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_DT_WFCP_SAVE,
                                static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)) {
    }
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };

  // This property is used to restore any hardware state which was saved during
  // DIGITAL_PR_DT_WFCP_SAVE.
  // This property is used for both waveform capture and pattern debug
  class GX_WFCP_RESTORE : public UTL_PROPERTY_STRUCT
  {
  public:
    GX_WFCP_RESTORE() :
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
  class GX_WFCP_PROGRESS_CALC : public UTL_PROPERTY_STRUCT
  {
  public:
    GX_WFCP_PROGRESS_CALC() :
      UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_WFCP_PROGRESS_CALC,
                          static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)) {
    }
    void Read(UTL_GENERIC_STRUCT &value);
  };

  class GX_WFCP_TRI_LEVEL_EXEC : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    GX_WFCP_TRI_LEVEL_EXEC() :
      UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_DT_WFCP_TRI_LEVEL_EXEC,
                                static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)) {
    }
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

  private:
//    typedef std::set<int> InvalidSliceSet; // <sliceID>
//    InvalidSliceSet invalidSlices; // <sliceID, isInvalid>
  };

  // This property generates the scope log trace of the waveform capture.
  class GX_WFCP_SCOPE_EXEC : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    GX_WFCP_SCOPE_EXEC() :
      UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_DT_WFCP_SCOPE_EXEC,
                                static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)) {
    }
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };
}

void GX_WFCP_SAVE::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

  UTL_WFCaptureStruct const &val(static_cast<UTL_WFCaptureStruct const &>(value));
  // GX only need iteration0 to saves hardware state (no pattern execution like D96)
  if (val.iteration)
    return;

  try {
    // filter passed in pins to gx hwattr
    utl_IPinML gxPins(pins);
    gxPins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
    // do not filter by site since some context are per segment thus siteless
    GX_WFCManager *wfcpMgr(GX_WFCManager::getInstance());
    wfcpMgr->saveContext(gxPins);
  }
  UTL_COSMOS_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "Property", this->GetName());
}

void GX_WFCP_RESTORE::Write(UTL_GENERIC_STRUCT const &value)
{
  Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

  try {
    GX_WFCManager::getInstance()->restoreContext();
    GX_WFCManager::releaseInstance();
  }
  UTL_COSMOS_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "Property", this->GetName());
}

// No Validation of Resolution, always between LSB and period (per slice)
void GX_WFCP_PROGRESS_CALC::Read(UTL_GENERIC_STRUCT &value)
{
  Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

  UTL_WFCaptureProgressCalcStruct &val(static_cast<UTL_WFCaptureProgressCalcStruct &>(value));
  UTLWFCaptureSupport wfCapture(val.wfCaptureId);
  UTLWFCaptureGlobalParams globalParams(wfCapture.GetGlobalParams());
  try {
    utl_HWAttr GX_HWAttr(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
    GX_WFCManager *wfcpMgr(GX_WFCManager::getInstance());

    // Get the responseLog / scopeLog enables
    bool trilevelEnabled(false), scopeEnabled(false); // true if this slice contains rows with trilevel/scope
    // No need to iterate per slice since numBursts depends only on resolution vs. sample period and burst duration vs DCM size (all these variables are not slice dependent)
    for (int idx(0), numRows(wfCapture.GetNumRows()); idx < numRows && !(trilevelEnabled && scopeEnabled); ++idx) {
      UTLWFCaptureRowParams rowParams(wfCapture.GetRowParams(idx));
      if (rowParams.rowType != UTLWFCaptureRowDisabled) {
        utl_IPinML rowIPinML(UTL_GetInternalPinML(rowParams.pins));
        // rowParams.pins prevalidated, filter by hwtype and site
        if (rowIPinML.GetHWTypes(globalParams.site).Contains(GX_HWAttr)) {
          trilevelEnabled |= rowParams.rowType == UTLWFCaptureRowTrilevel;
          scopeEnabled    |= rowParams.rowType == UTLWFCaptureRowScope;
        }
        // else skip if row does not contain any GX1 pins
      }
      // else skip if row is not enabled
    }

    // Get the aproximated number of bursts per pair of voltage levels
    // resolution, duration, phaseIdxMax and numBursts (sliceless) are stored here
    int const numBurstsPerLevel((!trilevelEnabled && !scopeEnabled) ? -1 :
                                wfcpMgr->getNumBursts(globalParams.resolution, globalParams.duration));
    UTL_WFCaptureProgressCalcPerDriverStruct &wfcpd(val.GetResultStruct(GX_DIGITAL_DRIVER::GetDriver()));
    wfcpd.numResponseIterations = (!trilevelEnabled) ? 0 : numBurstsPerLevel;
    // scope mode processes levels two at a time, so round the number of vsteps up to the next even number    wfcpd.numScopeIterations = 0;
    wfcpd.numScopeIterations = (!scopeEnabled) ? 0 : numBurstsPerLevel * wfcpMgr->getVSteps(globalParams.numberVoltageSteps);
#ifdef GX1_WFC_DEBUG
    std::cout <<"GX1_WFCP_PROGRESS_CALC::Read numResponseIterations="<<wfcpd.numResponseIterations<<", numScopeIterations="<<wfcpd.numScopeIterations<<std::endl;
#endif
  }
  UTL_COSMOS_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), globalParams.site, "Property", this->GetName());
}

void GX_WFCP_TRI_LEVEL_EXEC::Write(utl_IPinML const& pins, UTL_GENERIC_STRUCT const& value)
{
    Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

    UTL_WFCaptureStruct& val(static_cast<UTL_WFCaptureStruct&>(const_cast<UTL_GENERIC_STRUCT&>(value)));
    UTLWFCaptureSupport wfCapture(val.objectId);
    UTLWFCaptureGlobalParams globalParams(wfCapture.GetGlobalParams());
    if (!pins.GetHWTypes(globalParams.site).Contains(GX_DIGITAL_DRIVER::GetGXHWAttrFilter()))
        return;

    GX_WFCManager *wfcpMgr(GX_WFCManager::getInstance());
    try
    {
        int const iteration(val.iteration);
        if (iteration > 0 && !wfcpMgr->CaptureInProgress()) // the capture is completed, nothing to do
            return;

        // get the wave data.
        // capturing could be differ with value which comes from the tool
        GX_WFCManager::TransInfoMap pgidTransInfos;
        if (iteration == 0) // First execution, only set up capture
        {
            // GX_WFCManager will select GX1 pins
            wfcpMgr->setupResponseCapture(val.objectId, pins);
            wfcpMgr->calcPipelineOffset();
        }
        else // report the wave data captured from previous iteration
        {
            Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            // GX_WFCManager keeps track of last burst/phase
            wfcpMgr->fillResponseDatalogStream(hwc, pgidTransInfos);
            double const resolution(wfcpMgr->getHwResolution());
            for (GX_WFCManager::TransInfoMap::const_iterator ttr(pgidTransInfos.begin()), tEnd(pgidTransInfos.end()); ttr != tEnd; ++ttr)
                wfCapture.TrilevelReportWaveform(wfcpMgr->getPhaseIdx(), ttr->first, 3, resolution, ttr->second.timeStates);
        }

        // isLasBurst is valid only after fillResponseDatalogStream
        val.captureNotComplete = !wfcpMgr->isLastBurst();

        if (val.captureNotComplete) // Setup for the next burst
            wfcpMgr->setupNextBurst(val.objectId);
        else // finalize results at last phase
        {
            for (GX_WFCManager::TransInfoMap::const_iterator ttr(pgidTransInfos.begin()), tEnd(pgidTransInfos.end()); ttr != tEnd; ++ttr)
                wfCapture.TrilevelFinalizeWaveform(ttr->first, globalParams.duration, GX_RESOLUTION_DC);
            wfcpMgr->releaseCapture();
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), globalParams.site, "Property", this->GetName());
}

void GX_WFCP_SCOPE_EXEC::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

  UTL_WFCaptureStruct &val(static_cast<UTL_WFCaptureStruct &>(const_cast<UTL_GENERIC_STRUCT &>(value)));
  UTLWFCaptureSupport wfCapture(val.objectId);
  UTLWFCaptureGlobalParams globalParams(wfCapture.GetGlobalParams());
  if (!pins.GetHWTypes(globalParams.site).Contains(GX_DIGITAL_DRIVER::GetGXHWAttrFilter()))
    return;

  GX_WFCManager *wfcpMgr(GX_WFCManager::getInstance());
  try {
    int const iteration(val.iteration);
    if (iteration > 0 && !wfcpMgr->CaptureInProgress()) // the capture is completed, nothing to do
      return;

#ifdef GX1_WFC_DEBUG
    std::cout <<"GX_WFCP_SCOPE_EXEC::Write iteration="<<iteration<<std::endl;
#endif

    GX_WFCManager::TransInfoMap pgidTransInfos;
		if (iteration == 0) { // First execution, only set up capture
      // GX_WFCManager will select GX1 pins
      wfcpMgr->setupScopeCapture(val.objectId, pins);
      wfcpMgr->calcPipelineOffset();
    }
    else { // report the wave data captured from previous iteration
      Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
      // GX_WFCManager keeps track of last burst/phase/vstep
      wfcpMgr->fillScopeDatalogStream(hwc, pgidTransInfos);
      double const resolution(wfcpMgr->getHwResolution());
      for (GX_WFCManager::TransInfoMap::const_iterator ttr(pgidTransInfos.begin()), tEnd(pgidTransInfos.end()); ttr != tEnd; ++ttr) {
        GX_WFCManager::TransInfo const &transInfo(ttr->second);
        wfCapture.ScopeReportWaveform(wfcpMgr->getPhaseIdx(), ttr->first, 3, resolution,
                                      transInfo.vol, transInfo.voh,
                                      transInfo.timeStates);
      }
    }

    // isLasBurst is valid only after fillResponseDatalogStream
    val.captureNotComplete = !wfcpMgr->isLastBurst();
#ifdef GX1_WFC_DEBUG
    std::cout <<"  captureNotComplete="<<val.captureNotComplete<<std::endl;
#endif

    if (val.captureNotComplete) {// Setup for the next burst
      wfcpMgr->setupNextBurst(val.objectId); // call first
      wfcpMgr->setupNextStep(); // call second since it depends on setups in setupNextBurst
    }
    else { // finalize results at last phase, last vstep
      for (GX_WFCManager::TransInfoMap::const_iterator ttr(pgidTransInfos.begin()), tEnd(pgidTransInfos.end()); ttr != tEnd; ++ttr)
        wfCapture.ScopeFinalizeWaveform(ttr->first, globalParams.duration, GX_RESOLUTION_DC);
#ifdef GX1_WFC_DEBUG
    std::cout <<"  ScopeFinalize"<<std::endl;
#endif
      wfcpMgr->releaseCapture();
    }
  }
  UTL_COSMOS_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), globalParams.site, "Property", this->GetName());
}

//**********************************************************************************
void GX_DIGITAL_DRIVER::InitializeCapture()
{
    propMgr = GetPropertyManager();

    RegisterProperty (new GX_WFCP_PROGRESS_CALC());
    RegisterProperty (new GX_WFCP_TRI_LEVEL_EXEC());
    RegisterProperty (new GX_WFCP_SCOPE_EXEC());
    RegisterProperty (new GX_WFCP_SAVE ());
    RegisterProperty (new GX_WFCP_RESTORE());
}

