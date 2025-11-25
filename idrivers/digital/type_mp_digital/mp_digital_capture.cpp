/*************************************************************************\
* (c) Copyright 2014-2014, Xcerra Corporation                             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Xcerra.  Unless otherwise agreed to in       *
*   writing by Xcerra, you have no license to use or exploit this         *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Xcerra.                 *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "mp_digital.h"
#include "MP_WFCaptureSupport.h"
#include "UTL_CosmosExceptions.h"
#include "dev/UTLDigitalSupport.h"
#include "support_lib/mp_digital/burst_support/MP_BurstLoader.h"
#include "support_lib/mp_digital/pattern_support/MP_Plid.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include <set>
#include "dev/UTLWFCaptureSupport.h"  // for UTLWFCaptureSupport
#include "UnisonDriver.h"

using namespace LTXC;
using namespace LTXC::MP;

namespace {
  UTL_PROPERTY_MANAGER *propMgr = NULL;

  // 4GByte (2^32) DCM memory module but only half for data capture (2^31)
  // Data capture block = 8 bits cycle data * 72 channels + 64 bits info (cycle count + address + type)
  //                    = 64 bits * 10 words (1 word = 64 bits = 8 * 8 Bytes)
  //                    = 8 Bytes * 10 (containing 8 cycle data)
  // Max number of full DCM blocks DCM_MAX = floor(2GByte / 80 Bytes) = 26,843,545
  // Max number of capture cycles = DCM_MAX * 8 cycles = 214,748,360
  unsigned int const CYCLE_LENGTH_MAX(((static_cast<unsigned int>(1)<<31) / 80) << 3);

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
  class MP1_WFCP_SAVE : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    MP1_WFCP_SAVE() :
      UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_DT_WFCP_SAVE,
                                static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)) {
    }
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };

  // This property is used to restore any hardware state which was saved during
  // DIGITAL_PR_DT_WFCP_SAVE.
  // This property is used for both waveform capture and pattern debug
  class MP1_WFCP_RESTORE : public UTL_PROPERTY_STRUCT
  {
  public:
    MP1_WFCP_RESTORE() :
      UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_WFCP_RESTORE,
                          static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)) {
    }
    void Write(UTL_GENERIC_STRUCT const &value);
  };

  // This property allows the digital type driver to report to the global
  // driver the total number of pattern executions for response log
  // that will be required to perform the capture on this digital type.
  //
  // Inputs:
  //   UTL_WFCaptureProgressCalcStruct.wfCaptureId - the object ID used to instantiate the UTLWFCapture model support class
  //
  // Outputs:
  //   UTL_WFCaptureProgressCalcPerDriverStruct.numResponseIterations - number of iterations required for response log
  class MP1_WFCP_PROGRESS_CALC : public UTL_PROPERTY_STRUCT
  {
  public:
    MP1_WFCP_PROGRESS_CALC() :
      UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_WFCP_PROGRESS_CALC,
                          static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)) {
    }
    void Read(UTL_GENERIC_STRUCT &value);
  };

  // This property generates the response log trace of the waveform capture.
  // The process is broken up into pattern executions which are executed at
  // the global driver level. The number of executions is the value determined
  // in the DIGITAL_PR_DT_WFCP_PROGRESS_CALC property + 1. The additional iteration
  // allows the driver to collect results from the final pattern execution and
  // report the final waveform to the model support object.
  //
  // Each time this property is called, it needs to gather results from the
  // previous pattern execution and set up the hardware for the next pattern
  // execution.
  //
  // Inputs:
  //   UTL_WFCaptureStruct.objectId - the object ID used to instantiate the UTLWFCapture model support class
  //   UTL_WFCaptureStruct.iteration - which iteration of the pattern executions is being executed.
  //
  // Outputs:
  //   There are no outputs via the property interface. The result waveform is passed into the model support
  //   layer via the UTLWFCaptureResult model support object.
  class MP1_WFCP_TRI_LEVEL_EXEC : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    MP1_WFCP_TRI_LEVEL_EXEC() :
      UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_DT_WFCP_TRI_LEVEL_EXEC,
                                static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)) {
    }
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

  private:
    typedef std::set<int> InvalidSliceSet; // <sliceID>
    InvalidSliceSet invalidSlices; // <sliceID, isInvalid>
  };
  MP1_WFCP_TRI_LEVEL_EXEC *mp1TriLevelExec(0);

  // This property generates the scope log trace of the waveform capture.
  // On MP1 digital this mode is not supported.
  class MP1_WFCP_SCOPE_EXEC : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    MP1_WFCP_SCOPE_EXEC() :
      UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_DT_WFCP_SCOPE_EXEC,
                                static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)) {
    }
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };
}

void MP1_WFCP_SAVE::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_WFCaptureStruct const &val(static_cast<UTL_WFCaptureStruct const &>(value));
  // MP only need iteration0 to saves hardware state (no pattern execution like D96)
  if (val.iteration)
    return;

  try {
    //TODO store timeout per site?
    MP_WFCPContext *context(MP_WFCPManager::getInstance()->getContext());
    if (!context)
      return;

    // filter passed in pins to mp hwattr
    utl_IPinML mpPins(pins);
    mpPins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());
    // do not filter by site since some context are per segment thus siteless
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, mpPins.GetFilteredTesterBusResource());
    context->save(hwc);
  }
  UTL_COSMOS_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "Property", this->GetName());
}

void MP1_WFCP_RESTORE::Write(UTL_GENERIC_STRUCT const &value)
{
  try {
    MP_WFCPManager *wfcpMgr(MP_WFCPManager::getInstance());
    MP_WFCPContext *context(wfcpMgr->getContext());
    if (!context)
      return;

    context->restore();
    wfcpMgr->correctUISlip(); // workaround for MP hardware issue
    wfcpMgr->removeContext();
  }
  UTL_COSMOS_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "Property", this->GetName());
}

// No Validation of Resolution, always between LSB and period (per slice)

void MP1_WFCP_PROGRESS_CALC::Read(UTL_GENERIC_STRUCT &value)
{
  UTL_WFCaptureProgressCalcStruct &val(static_cast<UTL_WFCaptureProgressCalcStruct &>(value));
  UTLWFCaptureSupport wfCapture(val.wfCaptureId);
  UTLWFCaptureGlobalParams globalParams(wfCapture.GetGlobalParams());
  try {
    UTL_WFCaptureProgressCalcPerDriverStruct &wfcpd(val.GetResultStruct(MP_DIGITAL_DRIVER::GetDriver()));
    MP_WFCPManager *wfcpMgr(MP_WFCPManager::getInstance());
    utl_HWAttr MP_HWAttr(MP_DIGITAL_DRIVER::GetHwAttrFilter());

    int maxTrilevelIterations(0), maxScopeIterations(0);
    wfcpd.numResponseIterations = maxTrilevelIterations;
    wfcpd.numScopeIterations = maxScopeIterations;
    bool trilevelEnabled(false), scopeEnabled(false); // true if this slice contains rows with trilevel/scope
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    UTLDigitalSliceIter sliceItr(ActBurstSupport.GetDigitalSliceIter());
    for (sliceItr.Begin(MP_HWAttr); !sliceItr.End(); ++sliceItr) {
      UTLDigitalSlice const &slice(*sliceItr);
      PinML slicePinML(ActBurstSupport.GetPins(slice));
      // Get the responseLog / scopeLog enables
      for (int idx(0), numRows(wfCapture.GetNumRows()); idx < numRows && !(trilevelEnabled && scopeEnabled); ++idx) {
        UTLWFCaptureRowParams rowParams = wfCapture.GetRowParams(idx);
        if (rowParams.rowType != UTLWFCaptureRowDisabled) {
          PinML rowPinML = rowParams.pins * slicePinML; // intersection of row pins and slice pins
          if (rowPinML.ValidGroup()) {
            utl_IPinML rowIPinML = UTL_GetInternalPinML(rowPinML);
            if (rowIPinML.GetHWTypes(globalParams.site).Contains(MP_HWAttr)) {
              trilevelEnabled |= rowParams.rowType == UTLWFCaptureRowTrilevel;
              scopeEnabled    |= rowParams.rowType == UTLWFCaptureRowScope;
            }
            // else skip if row does not contain any Tornado pins
          }
          // else skip if row does not contain any slice pins
        }
        // else skip if row is not enabled
      }

        if (trilevelEnabled || scopeEnabled)
        {
            Core::Resource rsrc = UTL_GetInternalPinML(slicePinML).GetFilteredTesterBusResource(); // filter by mp slice
            Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);

            int numIterations(wfcpMgr->getNumIterations(slice, globalParams.resolution));

            // Get the number of iterations per voltage level
            // period, resolution and nIterations per slice are stored here
            if (trilevelEnabled)
            {
                int trilevelIterationsThisSlice(numIterations); // 1 voltage level for tri-level exec
                if (trilevelIterationsThisSlice > maxTrilevelIterations)
                    maxTrilevelIterations = trilevelIterationsThisSlice;
            }
            if (scopeEnabled) // only one compare level
            {
                int scopeIterationsThisSlice(numIterations * globalParams.numberVoltageSteps);
                if (scopeIterationsThisSlice > maxScopeIterations)
                    maxScopeIterations = scopeIterationsThisSlice;
            }
        }
    }
    if (maxTrilevelIterations > wfcpd.numResponseIterations)
        wfcpd.numResponseIterations = maxTrilevelIterations;
    if (maxScopeIterations > wfcpd.numScopeIterations)
        wfcpd.numScopeIterations = maxScopeIterations;
    //std::cout <<"MP1_WFCP_PROGRESS_CALC::Read numResponseIterations="<<wfcpd.numResponseIterations<<", numScopeIterations="<<wfcpd.numScopeIterations<<std::endl;
  }
  UTL_COSMOS_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), globalParams.site, "Property", this->GetName());
}

// pins contains the union of all the enabled response rows pins of the current concurrent test context
void MP1_WFCP_TRI_LEVEL_EXEC::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  MP_WFCPManager *wfcpMgr(MP_WFCPManager::getInstance());
  MP_WFCPContext *context(wfcpMgr->getContext());
  if (!context)
    return;

  UTL_WFCaptureStruct const &val(static_cast<UTL_WFCaptureStruct const &>(value));
  UTLWFCaptureSupport wfCapture(val.objectId);
  UTLWFCaptureGlobalParams globalParams(wfCapture.GetGlobalParams()); // get capture parameters.
  utl_HWAttr MP_HWAttr(MP_DIGITAL_DRIVER::GetHwAttrFilter());
  if (!pins.GetHWTypes(globalParams.site).Contains(MP_HWAttr))
    return;
  utl_IPinML mpPins(pins);
  mpPins.SetFilter(MP_HWAttr); // all the enabled response rows pins of the current concurrent test context of type mp

  try {
    int const iteration(val.iteration);
    if (!iteration) // reset invalid slice flags at iteration0
      invalidSlices.clear();

    Core::Resource const &siteRsrc(Core::ResourceManager::Reference().getSiteGroup(globalParams.site));
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    UTLDigitalSliceIter sliceItr(ActBurstSupport.GetDigitalSliceIter());
    for (sliceItr.Begin(MP_HWAttr); !sliceItr.End(); ++sliceItr) {
      UTLDigitalSlice const &slice(*sliceItr);
      if (iteration && invalidSlices.count(slice)) // fail any validation done at iteration0
        continue;

      PinML slicePinML(ActBurstSupport.GetPins(slice)); // slice mp pins
      Core::Resource rsrc(mpPins.GetFilteredTesterBusResource()); // all enabled response rows mp pins of the current concurrent test context
      rsrc &= UTL_GetInternalPinML(slicePinML).GetFilteredTesterBusResource(); // filter by mp slice
      rsrc &= siteRsrc; // filter by current site
      if (rsrc.empty())
        continue;

      Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      MP_WFCPManager::PgidTimeStatesMap timeStates;

      unsigned int numIterations(wfcpMgr->getNumIterations(slice, globalParams.resolution));
      if (!numIterations || iteration > numIterations) // no capture or the capture is complete, nothing to do
        continue;

      // First execution, set up levels if needed and capture
      if (iteration == 0) {
        //handle compare level:
        // 1 compare only, use high only
        // if no voh change flag, bypass
        // if high = value, apply level value
        // if high = ratio no current level block, apply level
        // Note: this is called in row loop, thus last row setup wins for duplicate setups
        Core::Resource rsrc1; // filled in if any row with Tornado pins had response log enabled
        // row loop for setting compare levels only, pins already dealed with
        for (int idx(0), numRows(wfCapture.GetNumRows()); idx < numRows; ++idx) {
          UTLWFCaptureRowParams const &rowParams(wfCapture.GetRowParams(idx));
          // skip if row is not enabled nor tri level
          if (rowParams.rowType == UTLWFCaptureRowDisabled)
            continue;

          // skip if row does not contain any Tornado pins
          PinML rowPinML(rowParams.pins * slicePinML); // intersection of row pins and slice pins that contains MP pins only
          if (!rowPinML.ValidGroup())
            continue;
          // warning: rowPins is not filtered to current display site but current active sites
          utl_IPinML rowPins(UTL_GetInternalPinML(rowPinML));
          Core::Resource rsrcRow(rowPins.GetFilteredTesterBusResource());
          rsrcRow &= mpPins.GetFilteredTesterBusResource();
          rsrcRow &= siteRsrc; // filter by current site
          if (rsrcRow.empty())
            continue;
          rsrc1 += rsrcRow;

          if (rowParams.highVoltageType == UTLWFCaptureRatioVoltage) {
            Core::HWContext::ResourcePusher pushit(hwc, rsrcRow);
            wfcpMgr->setupCompareLevelsByRatio(hwc, rowParams.high /*ratio*/);
          }
          else if (rowParams.highVoltageType == UTLWFCaptureFixedVoltage) {
            // cannot easily use Voh write property due to iPinML not filtered by site
            // thus need to validate Voh here (not in Validate method for speed performance)
            UTL_PROPERTY_MANAGER::StuffContext stuffer
                (propMgr, DIGITAL_PR_VOH, MP_DIGITAL_DRIVER::Get_MP_HWType());
            if (!propMgr->ValidateProperty(DIGITAL_PR_VOH, rowPins, FloatM1D(rowPins.GetNumPins(), rowParams.high)))
              invalidSlices.insert(slice);
            else {
              Core::HWContext::ResourcePusher pushit(hwc, rsrcRow);
              wfcpMgr->setupCompareLevels(hwc, rowParams.high /*voh voltage*/);
            }
          }
        }
        rsrc1 -= rsrc; // filter by current site
        if (!rsrc1.empty()) { //TODO remove once fully tested that always same rsrcs
          invalidSlices.insert(slice);
          std::cout<<"Resource mismatch diffRsrc="<<rsrc1<<std::endl;
          UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "resource mismatch",
                          *propMgr->GetCurrentPins(), NO_SITES,
                          "Property", this->GetName(),
                          __FILE__, __LINE__);
          continue;
        }

        // Get and calculate capture parameters
        UTLWFCaptureSliceParams sliceParams(wfCapture.GetSliceParams(*sliceItr));
        int startCycle(-1); // start cycle for trigger on count
        int startLabelAddr(-1); // start address for trigger on label (-1 if trigger on count)
        int cycleLength(-1); // stop field = cycle length
        if (sliceParams.startTriggerType == UTLWFCaptureTriggerCount) // trigger on cycle count
          // Notice that there is no check for startCycle since it's unlikely to reach CGEN_TRIG_CNT_VAL (2^32-1)
          startCycle = sliceParams.startCycle;
        else { // trigger on label
          MP_Plid plid(sliceParams.startPlid, *sliceItr);
          int pid = plid.GetParallelPID();
          unsigned int startAddr(0xFFFFFFFF), len(0xFFFFFFFF);
          if (MP_MTDPatternAllocator::Instance()->GetPatternInfo(pid, startAddr, len))
            // Notice that there is no check for startLabelAddr since it's unlikely to reach CGEN_ARM_ADR_ADR (2^30-1)
              startLabelAddr = (plid.GetVectorOffset()/8)*21 + startAddr;
        }

        if (sliceParams.stopTriggerType == UTLWFCaptureTriggerCount) { // stop on cycle length
          cycleLength = sliceParams.cycleCount;
          // cycleLength guarranted by caller to be modulo 8 (data ratio 8)
          if (cycleLength < 1 || cycleLength >= CYCLE_LENGTH_MAX) {
            //TODO may use staged capture instead
            invalidSlices.insert(slice);
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Stop on count value out of range on MP1",
                            *propMgr->GetCurrentPins(), NO_SITES,
                            "Property", this->GetName(),
                            "Stop on count", UnsignedS(cycleLength),
                            "Min", UnsignedS(1),
                            "Max", UnsignedS(CYCLE_LENGTH_MAX),
                            __FILE__, __LINE__);
          }
        }
        else { // stop on label not supported
          invalidSlices.insert(slice);
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Stop on address not supported on MP1",
                          *propMgr->GetCurrentPins(), NO_SITES,
                          "Property", this->GetName(),
                          __FILE__, __LINE__);
        }

        // startCycle/startLabelAddr and cycleLength per cycle are stored here
        wfcpMgr->setupCapture(slice, hwc, startLabelAddr, startCycle, cycleLength, sliceParams.refTime);
      }
      else { // report the wave data captured from previous iteration
        wfcpMgr->getWaveSchemeData_Actual(slice, hwc, iteration - 1, timeStates);
        double const resolution(wfcpMgr->getContext()->getResolution(slice));
        for (MP_WFCPManager::PgidTimeStatesMap::const_iterator ttr(timeStates.begin()), tEnd(timeStates.end()); ttr != tEnd; ++ttr)
          // Instruction from P. Reiter for MP1 with a single comparator is a special case:
          // Dual states reported as tristates with
          //  pf_mask as "3= compare high and low" and
          //  sample states as "1=high, 2=low"
          wfCapture.TrilevelReportWaveform(iteration, ttr->first, 3, resolution, ttr->second);
      }
      if (iteration < numIterations) // Setup for the next pattern execution
        wfcpMgr->setupNextIteration(slice, hwc, iteration);
      else if (iteration == numIterations) { // After last pattern execution, finalize results
        double const duration(wfcpMgr->getContext()->getDuration(slice));
        double const period(wfcpMgr->getContext()->getPeriod(slice));
        for (MP_WFCPManager::PgidTimeStatesMap::const_iterator ttr(timeStates.begin()), tEnd(timeStates.end()); ttr != tEnd; ++ttr)
          wfCapture.TrilevelFinalizeWaveform(ttr->first, duration, period);
      }
    }
    wfcpMgr->correctUISlip(); // workaround for MP hardware issue
  }
  UTL_COSMOS_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), globalParams.site, "Property", this->GetName());
}

void MP1_WFCP_SCOPE_EXEC::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  // do not support scope mode for now
  if (!static_cast<UTL_WFCaptureStruct const &>(value).iteration)
    UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Scope mode is not supported on MP1 digital");
  // scope is just a TRI_LEVEL_EXEC response but with different result report mechanism thus cannot call
 // mp1TriLevelExec->Write(pins, value);
}

void MP_DIGITAL_DRIVER::InitializeCapture()
{
  propMgr = GetPropertyManager();
  RegisterProperty(new MP1_WFCP_SAVE());
  RegisterProperty(new MP1_WFCP_RESTORE());
  RegisterProperty(new MP1_WFCP_PROGRESS_CALC());
  RegisterProperty(mp1TriLevelExec = new MP1_WFCP_TRI_LEVEL_EXEC());
  RegisterProperty(new MP1_WFCP_SCOPE_EXEC());
}
