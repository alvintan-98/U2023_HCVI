/*************************************************************************\
* (c) Copyright 2014-2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* PD VI Physical driver                                                   *
\*************************************************************************/

#include "pd.h"
#include <cmath>
#include "config/infrastructures/PhxInfrastruc/databus/CpiStatusPoolerSupport.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "XDB/Phoenix/derived/registers/PHX_PD1.h"
#include <Profiler/Region_Timer.hxx>

using namespace LTXC;
using namespace LTXC::PHX_PD1::SEG1::PDIG;

namespace {
  class TerminateMeasure: public Phoenix::CpiStatusCleaner {
  public:
    TerminateMeasure() : Phoenix::CpiStatusCleaner() {}
    virtual ~TerminateMeasure() {}

    void clean(Core::Register &reg, std::string const &name) {
      if ("MEAS_BUSY" == name)
        reg.write(MEASURE_CSR, MEASURE_CSR_STOP_WE |  MEASURE_CSR_STOP);
    }

    private:
      TerminateMeasure(TerminateMeasure const &) = delete;
      TerminateMeasure &operator=(TerminateMeasure const &) = delete;
  };


  int isDebug() {
    static int debug = !!::getenv("PD_DEBUG");
    return debug;
  }
}

void PD_PR_INITIALIZE::Write(utl_IPinML const &pins, int const &)
{
  VI_SOURCE_TYPE const sourceType(prSourceType->GetInitValue());

  prTimeout->InitializeCache(); // single value: faster to just reinit

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::HWContext::ResourcePusher push(hwc, pins.GetFilteredTesterBusResource());
  initForce(hwc);
  int numPins(pins.GetNumPins());
  prConnectSetup->Write(pins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, VIConnectPathM1D(numPins, VI_TO_DUT), VIConnectModeM1D(numPins, VI_MODE_VM), UTL_VOID));
  Phoenix::CpiStatusPooler status(hwc, "DAC_BUSY,SWITCH_BUSY");
  Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(hwc.getResource())); // segRsrcTimedOut has same lifetime as status
  if (segRsrcTimedOut.any()) {
    std::ostringstream msg;
    msg << "Timeout waiting for DAC or switch connection settling times for resources " << segRsrcTimedOut;
    COSMOS_THROW(Cosmos::RuntimeError, "DAC or SWITCH timeout", msg.str());
  }

  utl_IPinMLIter pinItr;
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    utl_IPinML segPins(pins);
    segPins.FilterToTesterBusRsrc(*segItr);
    pinItr = segPins.Begin();
    int const instBoard(indexerBoard->GetPinInstance(*pinItr)); // per seg

    for (pinItr = segPins.Begin(); !pinItr.End(); ++pinItr)
      prSourceType->SetCache(pinItr->GetInstance(), sourceType);

    // connect priorly done outside of seg loop: open for the pins only, not all

    if (!prMeasTrigStateStart->IsRedundant(instBoard, CONNECT_OFF) ||
        ! prMeasTrigStateStep->IsRedundant(instBoard, CONNECT_OFF)) {
      reg.setResource(segItr.getFirstResourceItem());
      reg.write(MEASURE_CSR, MEASURE_CSR_HWTRIG_WE | MEASURE_CSR_HWTRIG_EN_WE);
      prMeasTrigStateStart->SetCache(instBoard, CONNECT_OFF);
      prMeasTrigStateStep->SetCache(instBoard, CONNECT_OFF);
      prMeasTrigSyncRefStart->SetCache(instBoard, "");
      prMeasTrigSyncRefStep->SetCache(instBoard, "");
      prMeasTrigSyncLineStart->SetCache(instBoard, PD_SYNCLINE_INVALID);
      prMeasTrigSyncLineStep->SetCache(instBoard, PD_SYNCLINE_INVALID);
    }
  }
  prMeasInit->Write(pins, 0);
}

PD_PR_CONNECT_SETUP::PD_PR_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {
}

bool PD_PR_CONNECT_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_VI_CONNECT_STRUCT const &val(static_cast<UTL_VI_CONNECT_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_DISCONNECT_TASK:
    // nothing is passed in so there is nothing to validate
    break;
  case UTL_VI_CONNECT_TASK: {
    // atomic validation
    // call all validates even if one fails
    bool isPass(propMgr->ValidateProperty(VI_PR_CONNECT_PATH, pins, val.Path));
    isPass &= propMgr->ValidateProperty(VI_PR_HS_CONNECT_MODE, pins, val.HSMode);
    if (!isPass)
      return false;
    // inter-dependent validation
    // Validation of per segment modes VI_MODE_LOCAL and VI_MODE_THROUGH
    // to ensure that all pins of a segment have the same per segment mode.
    // No issue for per pin mode VI_MODE_VM, its validation was done in above atomic validation.
    Core::Resource rsrcSegModeLocal, rsrcSegModeThrough;
    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter modeItr(val.HSMode, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      VI_CONNECT_MODE mode(static_cast<VI_CONNECT_MODE>(*modeItr));
      Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
      if (VI_MODE_LOCAL == mode || VI_MODE_THROUGH == mode) // validate mode per segment
        ((VI_MODE_LOCAL == mode) ? rsrcSegModeLocal : rsrcSegModeThrough) += rsrc.getFirstResourceItem().getRegisterBus().getRsrcId(); // retrieve unique id for segment
    }
    if (rsrcSegModeLocal.hasIntersect(rsrcSegModeThrough)) {
      rsrcSegModeLocal &= rsrcSegModeThrough;
      std::ostringstream msg;
      msg << "Connect Modes 'VI_MODE_LOCAL' or 'VI_MODE_THROUGH' must be mutually exclusive in instrument segment " << rsrcSegModeLocal.getFirstResourceItem().getRegisterBus().getName();
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
        msg.str().c_str(),
        *propMgr->GetCurrentPins(), NO_SITES,
        "Property", this->GetName(),
        propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), val.HSMode,
        __FILE__, __LINE__);
      return false;
    }
    break;
  }
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (PD/VI_CONNECT)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
  }
  return true;
}

PD_PR_TRIGGER_CONNECT::PD_PR_TRIGGER_CONNECT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
  prMeasTrigStateStart = 0;
  prMeasTrigStateStep = 0;
  prMeasTrigSyncRefStart = 0;
  prMeasTrigSyncRefStep = 0;
  prMeasTrigSyncLineStart = 0;
  prMeasTrigSyncLineStep = 0;
  indexerBoard = 0;
}

bool PD_PR_TRIGGER_CONNECT::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_VI_TRIGGER_CONNECT_STRUCT const &val(static_cast<UTL_VI_TRIGGER_CONNECT_STRUCT const &>(value));
  VITriggerTypeS const &type(val.Type);
  switch (val.Task) {
  case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK: {
    StringM1D syncRef(pins.GetNumPins(), StringM(val.SyncRef));
    // call all validates even if one fails
    bool isPass(true);
    if (type == VI_TRIGGER_START) {
      isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_START,      pins, syncRef);
      isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START, pins, val.SyncRefLine);
    }
    else if (type == VI_TRIGGER_STEP) {
      isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_STEP,       pins, syncRef);
      isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP,  pins, val.SyncRefLine);
    }
    if (!isPass)
      return false;
    // warning: no break here to continue validation in case DISCONNECT
  }
  case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
    // atomic validation
    if (type != VI_TRIGGER_START && type != VI_TRIGGER_STEP) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "Out of Range",
                      *propMgr->GetCurrentPins(), NO_SITES,
                      "Property", this->GetName(),
                      "Task", IntS(val.Task),
                      "Type", type,
                      __FILE__, __LINE__);
      return false;
    }
    // inter-dependent validation
    // No Validation of per segment syncRef type and SyncRefLine since they are passed in as XxxS
    break;
  case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
    break;
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (PD/TRIGGER_CONNECT)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
  }
  return true;
}

void PD_PR_TRIGGER_CONNECT::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_VI_TRIGGER_CONNECT_STRUCT const &val(static_cast<UTL_VI_TRIGGER_CONNECT_STRUCT const &>(value));
  //VITriggerTypeS const &type(val.Type);
  bool const isTypeStart(val.Type == VI_TRIGGER_START);
  StringS const &syncRef(val.SyncRef);
  utl_IPinMLIter pinItr;
  utl_IRIntM1DIter syncLineItr(val.SyncRefLine, pinItr);
  switch (val.Task) {
  case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
    // If here syncRef is always set
    // syncRef and SyncRefLine are guaranteed to be valid by caller
    if (isTypeStart) {
      // loop per pin is ok here, hw still is written once per board thanks to cache updated with indexerBoard
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int const inst(indexerBoard->GetPinInstance(*pinItr));
        int const syncLine(*syncLineItr);
        // detect is any value is modified
        if (prMeasTrigStateStart->IsRedundant(inst, CONNECT_ON) &&
            prMeasTrigStateStep->IsRedundant(inst, CONNECT_OFF) &&
            prMeasTrigSyncRefStart->IsRedundant(inst, syncRef) &&
            prMeasTrigSyncRefStep->IsRedundant(inst, ""))
          continue; // nothing has changed, nothing to do for this pin

        Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
        unsigned regSyncLine((syncLine << MEASURE_CSR_HWTRIG_OFFSET) & MEASURE_CSR_HWTRIG);
        reg.setResource(pinItr->GetTesterBusResourceItem());
        reg.write(MEASURE_CSR, MEASURE_CSR_HWTRIG_WE | regSyncLine | MEASURE_CSR_HWTRIG_EN_WE | MEASURE_CSR_HWTRIG_EN);
        // Need to update the cache AFTER a successful write to the hw
        prMeasTrigStateStart->SetCache(inst, CONNECT_ON);
        prMeasTrigStateStep->SetCache(inst, CONNECT_OFF);
        prMeasTrigSyncRefStart->SetCache(inst, syncRef);
        prMeasTrigSyncRefStep->SetCache(inst, "");
        prMeasTrigSyncLineStart->SetCache(inst, syncLine);
        prMeasTrigSyncLineStep->SetCache(inst, PD_SYNCLINE_INVALID);
      }
    }
    else { // VI_TRIGGER_STEP
      // loop per pin is ok here, hw still is written once per board thanks to cache updated with indexerBoard
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int const inst(indexerBoard->GetPinInstance(*pinItr));
        int const syncLine(*syncLineItr);
        // detect is any value is modified
        if (prMeasTrigStateStart->IsRedundant(inst, CONNECT_OFF) &&
            prMeasTrigStateStep->IsRedundant(inst, CONNECT_ON) &&
            prMeasTrigSyncRefStart->IsRedundant(inst, "") &&
            prMeasTrigSyncRefStep->IsRedundant(inst, syncRef))
          continue; // nothing has changed, nothing to do for this pin

        Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
        unsigned regSyncLine((syncLine << MEASURE_CSR_HWTRIG_OFFSET) & MEASURE_CSR_HWTRIG);
        reg.setResource(pinItr->GetTesterBusResourceItem());
        reg.write(MEASURE_CSR, MEASURE_CSR_HWTRIG_WE | regSyncLine | MEASURE_CSR_HWTRIG_EN_WE | MEASURE_CSR_HWTRIG_EN);

        // Need to update the cache AFTER a successful write to the hw
        prMeasTrigStateStart->SetCache(inst, CONNECT_OFF);
        prMeasTrigStateStep->SetCache(inst, CONNECT_ON);
        prMeasTrigSyncRefStart->SetCache(inst, "");
        prMeasTrigSyncRefStep->SetCache(inst, syncRef);
        prMeasTrigSyncLineStart->SetCache(inst, PD_SYNCLINE_INVALID);
        prMeasTrigSyncLineStep->SetCache(inst, syncLine);
      }
    }
    break;
  case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
    // loop per pin is ok here, hw still is written once per board thanks to cache updated with indexerBoard
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int const inst(indexerBoard->GetPinInstance(*pinItr));
      // detect is any value is modified
      if (prMeasTrigStateStart->IsRedundant(inst, CONNECT_OFF) &&
          prMeasTrigStateStep->IsRedundant(inst, CONNECT_OFF) &&
          prMeasTrigSyncRefStart->IsRedundant(inst, "") &&
          prMeasTrigSyncRefStep->IsRedundant(inst, ""))
        continue; // nothing has changed, nothing to do for this pin

      Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
      reg.setResource(pinItr->GetTesterBusResourceItem());
      reg.write(MEASURE_CSR, MEASURE_CSR_HWTRIG_WE | MEASURE_CSR_HWTRIG_EN_WE);

      // Need to update the cache AFTER a successful write to the hw
      prMeasTrigStateStart->SetCache(inst, CONNECT_OFF);
      prMeasTrigStateStep->SetCache(inst, CONNECT_OFF);
      prMeasTrigSyncRefStart->SetCache(inst, "");
      prMeasTrigSyncRefStep->SetCache(inst, "");
      prMeasTrigSyncLineStart->SetCache(inst, PD_SYNCLINE_INVALID);
      prMeasTrigSyncLineStep->SetCache(inst, PD_SYNCLINE_INVALID);
    }
    break;
  default: // validate guarantees never here
    break;
  }
}

PD_PR_MEASURE_TRIGGER_DELAY::PD_PR_MEASURE_TRIGGER_DELAY(int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, double mini, double maxi, double init, UTL_PROPERTY_PINBASE_INDEXER const &idxer) :
  PD_PR_FLOAT_PM1D(propertyId, usageFlags, maxRsrcPerBucket, mini, maxi, init, idxer)
{
}

void PD_PR_MEASURE_TRIGGER_DELAY::Write(utl_IPinML const &pins, FloatM1D const &value)
{
  Core::Resource rsrcDelay;
  double delayStore(DBL_MAX);
  // warning: measure trigger delay values are per segment; last SetMeasureTriggerDelay() wins
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter delayItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    double delay(*delayItr);
    int inst(GetIndexer().GetPinInstance(*pinItr));
    // detect is any value is modified
    if (IsRedundant(inst, delay))
      continue; // nothing has changed, nothing to do for this pin
    Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
    // Validation of per segment measure trigger delay
    // to ensure that all pins of a segment have the same measure trigger delay value per segment
    Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment
    if (rsrcDelay.hasIntersect(segRsrcId) && delayStore != DBL_MAX && delayStore != delay) {
      std::ostringstream msg;
      msg << "Measure Trigger Delay value must be mutually exclusive per instrument segment. Measure Trigger "
          << delay << "s for resource " << rsrc.getName() << " does not match measure trigger delay " << delayStore << "s in segment " << rsrcDelay.getFirstResourceItem().getRegisterBus().getName();
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
                      msg.str().c_str(),
                      *propMgr->GetCurrentPins(), NO_SITES,
                      this->GetName(), value,
                      __FILE__, __LINE__);
      return;
    }
    else if (rsrcDelay.hasIntersect(segRsrcId))
      continue;
    else {
      rsrcDelay +=segRsrcId;
      delayStore = delay;
    }

    Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
    reg.setResource(rsrc);
    unsigned regValue(convertDouble2Int(delay, PD_MEASURE_TRIGGER_DELAY_LSB));
    if (regValue) { // delay
      regValue = (regValue << TRIG_DLY_VAL_OFFSET) & TRIG_DLY_VAL;
      regValue |= TRIG_DLY_EN | TRIG_DLY_VAL_WE;
    }
    // else no delay
    reg.write(TRIG_DLY, TRIG_DLY_EN_WE | regValue);

    SetCache(inst, delay);
  }
}

PD_PR_FORCEV_SETUP::PD_PR_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
  prConnectSetup = 0;
}

PD_PR_MEASURE_INITIALIZE::PD_PR_MEASURE_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
{
  prMeasTrigDelay = 0;
  prMeasureInvalid = 0;
  prMeasureMode = 0;
  prMeasureType = 0;
  prMeasureAvgCount = 0;
  prMeasureSamples = 0;
  prMeasureSamplePeriod = 0;
  indexerBoard = 0;
}

void PD_PR_MEASURE_INITIALIZE::Write(utl_IPinML const &pins, int const &value)
{
  VI_MEASURE_MODE const mode(prMeasureMode->GetInitValue());
  VI_MEASURE_TYPE const type(prMeasureType->GetInitValue());
  unsigned const samples(prMeasureSamples->GetInitValue());
  double const period(prMeasureSamplePeriod->GetInitValue());
  unsigned const avg(prMeasureAvgCount->GetInitValue());
  double const measTrigDelay(prMeasTrigDelay->GetInitValue());
  double const measInvalid(prMeasureInvalid->GetInitValue());

  utl_IPinMLIter pinItr;
  Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
  for (Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
    utl_IPinML segPins(pins);
    segPins.FilterToTesterBusRsrc(*segItr);
    reg.setResource(segItr.getFirstResourceItem());
    pinItr = segPins.Begin();
    int const inst(indexerBoard->GetPinInstance(*pinItr)); // all params are per seg

    if (!prMeasureMode->IsRedundant(inst, mode))
      prMeasureMode->SetCache(inst, mode);
    if (!prMeasureType->IsRedundant(inst, type))
      prMeasureType->SetCache(inst, type);

    if (!prMeasureSamplePeriod->IsRedundant(inst, period)) {
      reg.write(SAMPLE_INT, SAMPLE_INT_VAL_WE | ((SAMPLE_INT_VAL_DEF << SAMPLE_INT_VAL_OFFSET) & SAMPLE_INT_VAL));
      prMeasureSamplePeriod->SetCache(inst, period);
    }
    if (!prMeasureSamples->IsRedundant(inst, samples) ||
        !prMeasureAvgCount->IsRedundant(inst, avg)) {
      reg.write(TRIG_SIZE, (samples << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
      reg.write(MEASURE_SIZE, (samples << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
      reg.write(AVG_SIZE, (avg << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
      prMeasureSamples->SetCache(inst, avg);
      prMeasureAvgCount->SetCache(inst, avg);
    }
    if (!prMeasTrigDelay->IsRedundant(inst, measTrigDelay)) {
      reg.write(TRIG_DLY, TRIG_DLY_EN_WE);
      prMeasTrigDelay->SetCache(inst, measTrigDelay);
    }
    for (; !pinItr.End(); ++pinItr) {
      int const inst(pinItr->GetInstance());
      if (!prMeasureInvalid->IsRedundant(inst, measInvalid))
        prMeasureInvalid->SetCache(inst, measInvalid);
    }
  }
}



PD_PR_MEASURE_DELAY::PD_PR_MEASURE_DELAY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, double mini, double maxi, double init, UTL_PROPERTY_PINBASE_INDEXER const &idxer) :
  PD_PR_FLOAT_PM1D(propertyId, usageFlags, maxRsrcPerBucket, mini, maxi, init, idxer)
{
    prMeasureMinDelay = 0;
}


void PD_PR_MEASURE_DELAY::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
	utl_IPinMLIter pinItr;
	utl_IRWFloatM1DIter minItr(min, pinItr);
	utl_IRWFloatM1DIter maxItr(max, pinItr);
	for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
	{
        int instance(GetIndexer().GetPinInstance(*pinItr));
	    *maxItr =  PD_MEASURE_SAMPLE_PERIOD_MAX;
	    *minItr =  ( (prMeasureMinDelay->GetCache( instance ) == PD_MEASURE_MIN_DELAY_MAX) ? PD_MEASURE_SAMPLE_PERIOD_320_CHANNELS_MIN : PD_MEASURE_SAMPLE_PERIOD_MIN );
	}
}

PD_PR_MEASURE_SETUP::PD_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
  prConnectSetup = 0;
  prMeasTrigStateStart = 0;
  prMeasTrigStateStep = 0;
  prMeasureMode = 0;
  prMeasureType = 0;
  prMeasureAvgCount = 0;
  prMeasureSamples = 0;
  prMeasureSamplePeriod = 0;
  prTimeout = 0;
  indexerBoard = 0;
}

bool PD_PR_MEASURE_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_VI_MEASURE_SETUP_STRUCT const &val(static_cast<UTL_VI_MEASURE_SETUP_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_MEASURE_START_TASK: {
    // call all validates even if one fails
    bool isPass(propMgr->ValidateProperty(VI_PR_MEASURE_TYPE, pins, VIMeasureTypeM1D(pins.GetNumPins(), VIMeasureTypeM(val.MeasType))));
    isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_MODE, pins, val.MeasMode);
    isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, val.Samples);
    isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_DELAY, pins, val.Delay);
    isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_VRANGE, pins, val.Range);
    if (val.SamplesAverageCount != UTL_VOID)
      isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, pins, val.SamplesAverageCount);
    if (!isPass)
      return false;
    bool isModeScalar = (val.MeasMode.GetDataConfig() == SV_SCALAR_S) ? true : false;
    utl_IPinMLIter pinItr;
    int numPins = pins.GetNumPins();
    VI_MEASURE_TYPE type(val.MeasType);

    Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
    Core::Resource rsrcStore;
    typedef std::map<int, unsigned> ValByRsrcMap; // <resID, value>
    ValByRsrcMap modeStore;
    utl_IREnumM1DIter modeItr(val.MeasMode, pinItr);
    utl_IRUnsignedM1DIter sampleIter(val.Samples, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        VI_MEASURE_MODE mode(static_cast<VI_MEASURE_MODE>(*modeItr));
        int inst(indexerBoard->GetPinInstance(*pinItr));
        Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
        // Validation of per segment val
        // to ensure that all pins of a segment have the same value per segment
        Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment

        unsigned const samples(*sampleIter);
        // TODO:::: to different the max measurements based on which ADC_MODE and which instrument:PD1 or PR2
        if (type == VI_MEASURE_V_SEQUENTIAL_CONTINUITY || type == VI_MEASURE_V_SEQUENTIAL_LEAKAGE) {
            if (  ((mode == VI_MEASURE_AVERAGE) && (samples < PD_MEASURE_SAMPLES_AVGCOUNT_MAX) && (numPins > PD_MEASURE_SAMPLES_MAX))  // hw average 
               || ((mode == VI_MEASURE_SAMPLES) || (samples >= PD_MEASURE_SAMPLES_AVGCOUNT_MAX)) && (numPins > (PD_MEASURE_SAMPLES_MAX/samples)) ) 
            {
                std::ostringstream msg;
                msg << "Invalid combination of Measure Mode: " << IntS(mode) << " and Number of Samples = " << samples << ", Numper of Pins = " << numPins << " for Measure Type:" << IntS(type) ;
                UTL_ReportError(UTL_ERR_INVALID_SETUP,
                               msg.str().c_str(),
                               *propMgr->GetCurrentPins(), NO_SITES,
                               this->GetName(), IntS(type),
                              __FILE__, __LINE__);
                return false;
            }
        } 
        if (!isModeScalar) {
            int const segId(segRsrcId.getMask().first());
            if (rsrcStore.hasIntersect(segRsrcId) && modeStore.count(segId) && modeStore.at(segId) != (unsigned)mode) {
                std::ostringstream msg;
                msg << "Measure Mode value must be mutually exclusive per instrument segment. Measure Mode "
                    << IntS(mode) << " for resource " << rsrc.getName() << " does not match measure mode " << IntS(modeStore.at(segId)) << " in segment " << rsrcStore.getFirstResourceItem().getRegisterBus().getName();
                UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                msg.str().c_str(),
                                *propMgr->GetCurrentPins(), NO_SITES,
                                this->GetName(), IntS(type),
                                __FILE__, __LINE__);
                return false;
            }
            else if (rsrcStore.hasIntersect(segRsrcId))
                continue;
            else {
                rsrcStore +=segRsrcId;
                modeStore.insert(ValByRsrcMap::value_type(segId, (unsigned)(mode)));
            }
        }
    }

    break;
  }
  case UTL_VI_ATOMIC_MEASURE_START_TASK: {
    // call all validates even if one fails
    bool isPass(propMgr->ValidateProperty(VI_PR_MEASURE_TYPE, pins, VIMeasureTypeM1D(pins.GetNumPins(), VIMeasureTypeM(val.MeasType))));
    isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_MODE, pins, val.MeasMode);
    if (!isPass)
      return false;
    break;
  }
  case UTL_VI_MEASURE_SAMPLES_TASK:
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, val.Samples))
      return false;
    break;
  case UTL_VI_MEASURE_DELAY_TASK: {
    // NOTE::: Dont validate here for delay value as it is also depend on minDelay, so wait validation until ::Write method
    //if (!propMgr->ValidateProperty(VI_PR_MEASURE_DELAY, pins, val.Delay))
    //  return false;
    break;
  }
  case UTL_VI_MEASURE_VAVERAGE_TASK:
  case UTL_VI_MEASURE_VSAMPLES_TASK:
    break; // nothing to validate
  case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, pins, val.SamplesAverageCount))
      return false;
    break;
  case UTL_VI_MEASURE_VRANGE_TASK: // ignore
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_VRANGE, pins, val.Range))
      return false;
    break;
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (PD/MEASURE_SETUP)", UTL_VOID, NO_SITES,
      "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
  }
  return true;
}

void PD_PR_MEASURE_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
//  LTXC::Core::TesterBusIf().enableLog();
  Region_Timer rt( "PD_PR_MEASURE_SETUP::Write", __FILE__, __LINE__, 0 ); 

  bool const isSim(Core::TesterBusIf().isSimMode());
  // measure trigger/samples/avgCnt rules are described in http://pdeng.ltx.com/projects/UTL/Worksheets/VIMeasureModels.xls
  UTL_VI_MEASURE_SETUP_STRUCT const &val(static_cast<UTL_VI_MEASURE_SETUP_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_MEASURE_START_TASK:
    // write new params
    if (val.Range != UTL_VOID)
      writeMeasVRange(pins, val.Range);
    if (val.Samples != UTL_VOID)
      writeSamples(pins, val.Samples);
    if (val.Delay != UTL_VOID)  {
      if (val.MinDelay != UTL_VOID) 
        writePeriod(pins, val.Delay, val.MinDelay);
      else {
        FloatM1D minDelayM1D(pins.GetNumPins(), PD_MEASURE_MIN_DELAY_MAX);     // Default to 320 channel mode if not set
        writePeriod(pins, val.Delay, minDelayM1D);
      } 
    } 
    if (val.SamplesAverageCount != UTL_VOID)
      writeSamplesAverageCount(pins, val.SamplesAverageCount); // cache in any case
    // continue on to atomic meas where params were not changed
  case UTL_VI_ATOMIC_MEASURE_START_TASK: {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
    Phoenix::CpiStatusPooler status(hwc, "DAC_BUSY,SWITCH_BUSY");
    Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(rsrc)); // segRsrcTimedOut has same lifetime as status
    if (segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Timeout waiting for DAC or switch connection settling times for resources " << segRsrcTimedOut;
      COSMOS_THROW(Cosmos::RuntimeError, "DAC or SWITCH timeout", msg.str());
    }
    Core::Resource rsrcStatusSwitch;
    VI_MEASURE_TYPE type(val.MeasType);

    utl_IPinMLIter pinItr;
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      Core::Resource const &segRsrcId(segItr.getRsrcId()); // all rsrcs of segment (not filtered with user rsrcs)
      utl_IREnumM1DIter modeItr(val.MeasMode, pinItr);
      pinItr = segPins.Begin();
      int const inst(indexerBoard->GetPinInstance(*pinItr)); // all params are per seg
      VI_MEASURE_MODE mode(static_cast<VI_MEASURE_MODE>(*modeItr));
      unsigned const samples(prMeasureSamples->GetCache(inst));
      // will use measureMinDelay to set correct ADC_MODE
      double const measureMinDelay(prMeasureMinDelay->GetCache(inst));
      //std::cout << "Measure Min Delay = " << MeasureMinDelay << std::endl;
      switch (type) {
        case VI_MEASURE_V_SEQUENTIAL_CONTINUITY:
        {
           measureVSequential(segItr, segPins, samples, mode, measureMinDelay, rsrcStatusSwitch, false);
           break;
        }
        case VI_MEASURE_V_SEQUENTIAL_LEAKAGE:
        {
           measureVSequential(segItr, segPins, samples, mode, measureMinDelay, rsrcStatusSwitch, true);
           break;
        }
        default:
        {
           //std::cout << std::endl << "*****measureManual******"<<std::endl;
           reg.setResource(segItr.getFirstResourceItem());
           reg.write(RDSIZE_ALT, (RDSIZE_ALT_ENABLE_WE | RDSIZE_ALT_ENABLE));
           if (measureMinDelay == PD_MEASURE_MIN_DELAY_MIN) {
               reg.write(CNV_RESYNC_INT, SAMPLE_INT_VAL_DEF_160CHANNEL_MODE);
               reg.write(ADC_CFG, ADC_CFG_HIGH_SAMPLE_RATE_VAL);
           } else {
               reg.write(CNV_RESYNC_INT, SAMPLE_INT_VAL_DEF);
               reg.write(ADC_CFG, ADC_CFG_LOW_SAMPLE_RATE_VAL);
           }
           Core::HwStatus::TagPtr AdcCfgTag(reg.getTag(0));
           if (!isSim)
               AdcCfgTag->append(Core::HwStatus::Event(reg.getStatusItem("ADCCFG_BUSY"), Core::HwStatus::IsClear), 100);
           reg.waitForTag(AdcCfgTag);
           reg.write(MEASURE_SIZE, (samples << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
           if (prMeasTrigStateStep->GetCache(inst) == CONNECT_ON) { // step trigger
              reg.write(TRIG_SIZE, (samples << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
              reg.write(MEASURE_SIZE, (PD_MEASURE_SAMPLES_DEF << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
              unsigned const avgCnt(prMeasureAvgCount->GetCache(inst));
              reg.write(AVG_SIZE, (avgCnt << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
              reg.write(MEASURE_CSR, MEASURE_CSR_TRIG_ERR | MEASURE_CSR_ARM_WE |  MEASURE_CSR_ARM); // clear trig err and arm trigger
           }
           else { // start or no trigger
              reg.write(TRIG_SIZE, (PD_MEASURE_SAMPLES_DEF << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
              if (mode == VI_MEASURE_AVERAGE && samples < PD_MEASURE_SAMPLES_AVGCOUNT_MAX) { // use hw accum
                 reg.write(MEASURE_SIZE, (PD_MEASURE_SAMPLES_DEF << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
                 reg.write(AVG_SIZE, (samples << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
              }
              else { // samples mode or avg > 128
                 reg.write(MEASURE_SIZE, (samples << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
                 reg.write(AVG_SIZE, (PD_MEASURE_SAMPLES_AVGCOUNT_DEF << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
              }
              if (prMeasTrigStateStart->GetCache(inst) == CONNECT_ON) // start trigger
                 reg.write(MEASURE_CSR, MEASURE_CSR_TRIG_ERR | MEASURE_CSR_ARM_WE |  MEASURE_CSR_ARM); // clear trig err, arm trigger
              else // soft trigger
              {
                 reg.write(MEASURE_CSR, MEASURE_CSR_TRIG_ERR | MEASURE_CSR_TRIGGER_WE |  MEASURE_CSR_TRIGGER | MEASURE_CSR_ARM_WE |  MEASURE_CSR_ARM); // clear trig err, arm and send soft trigger
              }
          }
          break;
        }
      }
      prMeasureType->SetCache(inst, type);
      prMeasureMode->SetCache(inst, mode);
    }
    if (rsrcStatusSwitch.any()) {
      Phoenix::CpiStatusPooler status(hwc, "SWITCH_BUSY");
      Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(rsrcStatusSwitch)); // segRsrcTimedOut has same lifetime as status
      if (segRsrcTimedOut.any()) {
        std::ostringstream msg;
        msg << "Timeout waiting for switch connection settling time for resources " << segRsrcTimedOut;
        COSMOS_THROW(Cosmos::RuntimeError, "SWITCH timeout", msg.str());
      }
    }
    break;
  }
  case UTL_VI_MEASURE_SAMPLES_TASK:
    writeSamples(pins, val.Samples);
    break;
  case UTL_VI_MEASURE_DELAY_TASK:
    if (val.Delay != UTL_VOID) {
      if (val.MinDelay != UTL_VOID)
        writePeriod(pins, val.Delay, val.MinDelay);
      else {
        FloatM1D minDelayM1D (pins.GetNumPins(), PD_MEASURE_MIN_DELAY_MAX);  // Default to 320 channel mode if not set
        writePeriod(pins, val.Delay, minDelayM1D);
      }
    }
    break;
  case UTL_VI_MEASURE_VAVERAGE_TASK: {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
    Phoenix::CpiStatusPooler status(hwc, "DAC_BUSY,SWITCH_BUSY");
    Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(rsrc)); // segRsrcTimedOut has same lifetime as status
    if (segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Timeout waiting for DAC or switch connection settling times for resources " << segRsrcTimedOut;
      COSMOS_THROW(Cosmos::RuntimeError, "DAC or SWITCH timeout", msg.str());
    }

    utl_IPinMLIter pinItr;
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      pinItr = segPins.Begin();
      int const inst(prMeasureSamples->GetIndexer().GetPinInstance(*pinItr)); // per seg
      unsigned const samples(prMeasureSamples->GetCache(inst)); // per seg
      // will use measureMinDelay to set correct ADC_MODE
      double const measureMinDelay(prMeasureMinDelay->GetCache(inst));
      reg.setResource(segItr.getFirstResourceItem());
      reg.write(RDSIZE_ALT, (RDSIZE_ALT_ENABLE_WE | RDSIZE_ALT_ENABLE));
      //std::cout << "Measure Min Delay = " << measureMinDelay << std::endl;
      if (measureMinDelay == PD_MEASURE_MIN_DELAY_MIN) {
          reg.write(CNV_RESYNC_INT, SAMPLE_INT_VAL_DEF_160CHANNEL_MODE);
          reg.write(ADC_CFG, ADC_CFG_HIGH_SAMPLE_RATE_VAL);
      } else {
          reg.write(CNV_RESYNC_INT, SAMPLE_INT_VAL_DEF);
          reg.write(ADC_CFG, ADC_CFG_LOW_SAMPLE_RATE_VAL);
      }
      Core::HwStatus::TagPtr AdcCfgTag(reg.getTag(0));
      if (!isSim)
          AdcCfgTag->append(Core::HwStatus::Event(reg.getStatusItem("ADCCFG_BUSY"), Core::HwStatus::IsClear), 100);
      reg.waitForTag(AdcCfgTag);
      if (samples < PD_MEASURE_SAMPLES_AVGCOUNT_MAX) { // use hw accum
        reg.write(TRIG_SIZE, (PD_MEASURE_SAMPLES_DEF << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
        reg.write(MEASURE_SIZE, (PD_MEASURE_SAMPLES_DEF << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
        reg.write(AVG_SIZE, (samples << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
      }
      else { // use sw avg
        // TODO could be enhanced to use hw/sw accum to perform avg, for now make it simple
        reg.write(TRIG_SIZE, (PD_MEASURE_SAMPLES_DEF << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
        reg.write(MEASURE_SIZE, (samples << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
        reg.write(AVG_SIZE, (PD_MEASURE_SAMPLES_AVGCOUNT_DEF << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
      }
      
      reg.write(MEASURE_CSR, MEASURE_CSR_TRIG_ERR | MEASURE_CSR_TRIGGER_WE |  MEASURE_CSR_TRIGGER | MEASURE_CSR_ARM_WE |  MEASURE_CSR_ARM); // clear trig err, arm and send soft trigger
      prMeasureMode->SetCache(inst, VI_MEASURE_AVERAGE);
      prMeasureType->SetCache(inst, 0);
    }
    break;
  }
  case UTL_VI_MEASURE_VSAMPLES_TASK: {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
    Phoenix::CpiStatusPooler status(hwc, "DAC_BUSY,SWITCH_BUSY");
    Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(rsrc)); // segRsrcTimedOut has same lifetime as status
    if (segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Timeout waiting for DAC or switch connection settling times for resources " << segRsrcTimedOut;
      COSMOS_THROW(Cosmos::RuntimeError, "DAC or SWITCH timeout", msg.str());
    }

    utl_IPinMLIter pinItr;
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      pinItr = segPins.Begin();
      int const inst(prMeasureSamples->GetIndexer().GetPinInstance(*pinItr)); // per seg
      unsigned const samples(prMeasureSamples->GetCache(inst)); // per seg
      // will use measureMinDelay to set correct ADC_MODE
      double const measureMinDelay(prMeasureMinDelay->GetCache(inst));
      reg.setResource(segItr.getFirstResourceItem());
      reg.write(RDSIZE_ALT, (RDSIZE_ALT_ENABLE_WE | RDSIZE_ALT_ENABLE));
      //std::cout << "Measure Min Delay = " << measureMinDelay << std::endl;
      if (measureMinDelay == PD_MEASURE_MIN_DELAY_MIN) {
          reg.write(CNV_RESYNC_INT, SAMPLE_INT_VAL_DEF_160CHANNEL_MODE);
          reg.write(ADC_CFG, ADC_CFG_HIGH_SAMPLE_RATE_VAL);
      } else {
          reg.write(CNV_RESYNC_INT, SAMPLE_INT_VAL_DEF);
          reg.write(ADC_CFG, ADC_CFG_LOW_SAMPLE_RATE_VAL);
      }
      //std::cout << "Measure Min Delay = " << measureMinDelay << std::endl;
      Core::HwStatus::TagPtr AdcCfgTag(reg.getTag(0));
      if (!isSim)
          AdcCfgTag->append(Core::HwStatus::Event(reg.getStatusItem("ADCCFG_BUSY"), Core::HwStatus::IsClear), 100);
      reg.waitForTag(AdcCfgTag);
      reg.write(TRIG_SIZE, (PD_MEASURE_SAMPLES_DEF << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
      reg.write(MEASURE_SIZE, (samples << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
      reg.write(AVG_SIZE, (PD_MEASURE_SAMPLES_AVGCOUNT_DEF << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
      reg.write(MEASURE_CSR, MEASURE_CSR_TRIG_ERR | MEASURE_CSR_TRIGGER_WE |  MEASURE_CSR_TRIGGER | MEASURE_CSR_ARM_WE |  MEASURE_CSR_ARM); // clear trig err, arm and send soft trigger

      prMeasureMode->SetCache(inst, VI_MEASURE_SAMPLES);
      prMeasureType->SetCache(inst, 0);
    }
    break;
  }
  case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
    writeSamplesAverageCount(pins, val.SamplesAverageCount);
    break;
  case UTL_VI_MEASURE_VRANGE_TASK:
    writeMeasVRange(pins, val.Range);
    break;
  default: // validate guarantees never here
    break;
  }
//  LTXC::Core::TesterBusIf().disableLog();
}

void PD_PR_MEASURE_SETUP::measureVSequential(Core::SegmentRsrcIter &segItr, utl_IPinML &segPins, unsigned const samples, VI_MEASURE_MODE measMode, double const measureMinDelay, Core::Resource &rsrcStatusSwitch, const bool isLeakage)
{
    Region_Timer rt( "PD_PR_MEASURE_SETUP::measureVSequential", __FILE__, __LINE__, 0 ); 
//std::cout << std::endl << "*****measureVSequential******"<<std::endl;
    Core::SitelessHwResource &rsrcContLocal = prConnectSetup->rsrcContLocal;
    Core::SitelessHwResource &rsrcContThrough = prConnectSetup->rsrcContThrough;
    Core::SitelessHwResource &rsrcLeakLocal= prConnectSetup->rsrcLeakLocal;
    Core::SitelessHwResource &rsrcLeakThrough = prConnectSetup->rsrcLeakThrough;
    
    Core::Resource const &segRsrcId(segItr.getRsrcId()); // all rsrcs of segment (not filtered with user rsrcs)
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Phoenix::CpiStatusPooler statusSwitch(hwc, "SWITCH_BUSY");
    Phoenix::CpiStatusPooler statusMeas(hwc, "MEAS_BUSY", TerminateMeasure());
    Core::Register &reg(hwc.getRegister());
    bool const isSim(Core::TesterBusIf().isSimMode());
    // Setup location measure size, samples
    reg.setResource(segItr.getFirstResourceItem());
    reg.write(RDSIZE_ALT, (RDSIZE_ALT_ENABLE_WE | RDSIZE_ALT_ENABLE));
    if (measureMinDelay == PD_MEASURE_MIN_DELAY_MIN) {
        reg.write(CNV_RESYNC_INT, SAMPLE_INT_VAL_DEF_160CHANNEL_MODE);
        reg.write(ADC_CFG, ADC_CFG_HIGH_SAMPLE_RATE_VAL);
    } else {
        reg.write(CNV_RESYNC_INT, SAMPLE_INT_VAL_DEF);
        reg.write(ADC_CFG, ADC_CFG_LOW_SAMPLE_RATE_VAL);
    }
    Core::HwStatus::TagPtr AdcCfgTag(reg.getTag(0));
    if (!isSim)
        AdcCfgTag->append(Core::HwStatus::Event(reg.getStatusItem("ADCCFG_BUSY"), Core::HwStatus::IsClear), 100);
    reg.waitForTag(AdcCfgTag);
    int numPins((*segItr).getNumResourceItems());     
    if (measMode == VI_MEASURE_AVERAGE && samples < PD_MEASURE_SAMPLES_AVGCOUNT_MAX) { // use hw accum
        reg.write(MEASURE_SIZE, (PD_MEASURE_SAMPLES_DEF << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
        reg.write(TRIG_SIZE, (numPins << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
        reg.write(AVG_SIZE, (samples << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
    }
    else { // measMode == SAMPLES or samples >= 128 = PD_MEASURE_SAMPLES_AVGCOUNT_MAX
        reg.write(MEASURE_SIZE, (samples << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
        reg.write(TRIG_SIZE, (numPins << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
        reg.write(AVG_SIZE, (PD_MEASURE_SAMPLES_AVGCOUNT_DEF << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
    }
    // Arm
    reg.write(MEASURE_CSR, MEASURE_CSR_TRIG_ERR | MEASURE_CSR_ARM_WE |  MEASURE_CSR_ARM); // clear trig err and arm trigger

    // segment relays
    unsigned cpsw0(0), cpsw1(0), cpsw2(0);
    bool isContLocal(segRsrcId.hasIntersect(rsrcContLocal));
    bool isContThru(segRsrcId.hasIntersect(rsrcContThrough));
    bool isLeakLocal(segRsrcId.hasIntersect(rsrcLeakLocal));
    bool isLeakThru(segRsrcId.hasIntersect(rsrcLeakThrough));
    if (isLeakThru || isContThru) {
        cpsw0 = CPSW_ST0_VF_OS3_PMU0_WE | CPSW_ST0_VF_OS2_PMU0_WE | CPSW_ST0_VF_OS1_PMU0_WE | CPSW_ST0_VF_OS0_PMU0_WE; // open
        if (isLeakThru)
            cpsw1 = CPSW_ST1_PMU1_TIE_PT_WE | CPSW_ST1_VF_LK1_TIE_PT_WE | CPSW_ST1_VF_LK0_TIE_PT_WE; // open
    }
    if (isLeakage) { // leakage local
        if (!isLeakLocal && !isLeakThru) 
           cpsw1 |= CPSW_ST1_VF_LK1_BUF_LK1_WE | CPSW_ST1_VF_LK1_BUF_LK1 | CPSW_ST1_VF_LK0_BUF_LK0_WE | CPSW_ST1_VF_LK0_BUF_LK0; // close
           
    } else { // continuity local
        if (!isContLocal && !isContThru) 
            cpsw2 = CPSW_ST2_VF_BUF_OS3_WE | CPSW_ST2_VF_BUF_OS3 | CPSW_ST2_VF_BUF_OS2_WE | CPSW_ST2_VF_BUF_OS2 | CPSW_ST2_VF_BUF_OS1_WE | CPSW_ST2_VF_BUF_OS1 | CPSW_ST2_VF_BUF_OS0_WE | CPSW_ST2_VF_BUF_OS0; // close
    }
    if (cpsw0 || cpsw1 || cpsw2)
    {
        if (isDebug()) {
            std::ostringstream stm; stm << "\n// setup per segment switch rsrc="<< (*segItr);std::cout <<stm.str()<< std::endl; segItr.getRegisterBus().tracerMark(stm.str());
        }
        if (cpsw0) reg.write(CPSW_ST0, cpsw0);
        if (cpsw1) reg.write(CPSW_ST1, cpsw1);
        if (cpsw2) reg.write(CPSW_ST2, cpsw2);
        reg.write(CPSW_CSR, CPSW_CSR_PROG);
        statusSwitch.append(reg, usTimeoutMaxDacSwitch);
        rsrcStatusSwitch += *segItr;
    }
    
    bool needSegResource = false;
    // channel relays
    unsigned restoreRegValChSw(0);
    for (utl_IPinMLIter pinIter=segPins.Begin(); !pinIter.End(); ++pinIter) {

        Region_Timer rt( "PD_PR_MEASURE_SETUP::measureVSequentialPinLoop", __FILE__, __LINE__, 0 ); 
        unsigned regValChSw(0);
        restoreRegValChSw = 0;
        int inst(pinIter->GetInstance());
        Core::ResourceItem const &rsrcItem(pinIter->GetTesterBusResourceItem());
        bool isLocalLeak(rsrcLeakLocal.hasIntersect(rsrcItem));
        bool isLocalCont(rsrcContLocal.hasIntersect(rsrcItem));
        if (isLeakage) {
            if (!isLocalLeak) {
                if (isLocalCont) { // if it currently close continuity 
                    regValChSw = CHSW_STATE_OSSW_ST_WE;
                    restoreRegValChSw = CHSW_STATE_LKSW_ST_WE | CHSW_STATE_OSSW_ST_WE | CHSW_STATE_OSSW_ST;
                }
                regValChSw |= CHSW_STATE_LKSW_ST_WE | CHSW_STATE_LKSW_ST;
            }
        } else {
            if (!isLocalCont) {
                if (isLocalLeak) { // if it is currently close leakage
                    regValChSw = CHSW_STATE_LKSW_ST_WE;
                    restoreRegValChSw = CHSW_STATE_OSSW_ST_WE | CHSW_STATE_LKSW_ST_WE | CHSW_STATE_LKSW_ST;
                }
                regValChSw |= CHSW_STATE_OSSW_ST | CHSW_STATE_OSSW_ST_WE;
            }
        }

        // Connect pin relay if needed
        if (regValChSw) {
            if (isDebug()) {
                std::ostringstream stm;stm << "\n// close switch rsrc="<< rsrcItem;std::cout << stm.str()<< std::endl;segItr.getRegisterBus().tracerMark(stm.str());
            }
            reg.setResource(rsrcItem);
            reg.write(CHSW_STATE, regValChSw);
            reg.setResource(segItr.getFirstResourceItem());
            reg.write(CHSW_CSR, CHSW_CSR_PROG);
            statusSwitch.append(reg, usTimeoutMaxDacSwitch);
            rsrcStatusSwitch += rsrcItem;
            needSegResource = false;
        }
        if (rsrcStatusSwitch.any()) {
            if (isDebug()) {
                std::ostringstream stm;stm << "\n// waiting for switches rsrc="<< rsrcStatusSwitch;std::cout << stm.str()<< std::endl;segItr.getRegisterBus().tracerMark(stm.str());
            }
            if (needSegResource)  {
                reg.setResource(segItr.getFirstResourceItem());
                needSegResource = false;
            }
            rsrcStatusSwitch.clear();
            Core::Resource const &segRsrcTimedOut(statusSwitch.waitAndCheckTimeout(segRsrcId)); // segRsrcTimedOut has same lifetime as status
            if (segRsrcTimedOut.any()) {
              std::ostringstream msg;
              msg << "Timeout waiting for switch connection settling time for resources " << segRsrcTimedOut;
              COSMOS_THROW(Cosmos::RuntimeError, "SWITCH timeout", msg.str());
            }
        } else {
            if (needSegResource) {
                reg.setResource(segItr.getFirstResourceItem()); // set correct resource for soft trigger
                needSegResource = false;
            }
        }
        // soft trigger
        if (isDebug()) {
            {std::ostringstream stm; stm << "\n// soft trigger append and wait rsrc="<< rsrcItem;std::cout << stm.str()<< std::endl;segItr.getRegisterBus().tracerMark(stm.str());}
        }
        reg.write(MEASURE_CSR, MEASURE_CSR_TRIG_ERR | MEASURE_CSR_TRIGGER_WE |  MEASURE_CSR_TRIGGER); // send soft trigger

        Core::Resource const &segRsrcTimedOut(statusMeas.appendWaitAndCheckTimeout(segRsrcId, prTimeout->GetCache() * 1e6)); // segRsrcTimedOut has same lifetime as status
        if (segRsrcTimedOut.any()) {
          std::ostringstream msg;
          msg << "Timeout waiting for capture done for resources " << segRsrcTimedOut;
          COSMOS_THROW(Cosmos::RuntimeError, "MEAS_BUSY timeout", msg.str());
        }
        // Restore pin relay if needed
        if (restoreRegValChSw) {
            if (isDebug()) {
                {std::ostringstream stm; stm << "\n// restore switch rsrc="<< rsrcItem;std::cout << stm.str()<< std::endl;segItr.getRegisterBus().tracerMark(stm.str());}
            }
            reg.setResource(rsrcItem);
            reg.write(CHSW_STATE, restoreRegValChSw);
            needSegResource = true;
            rsrcStatusSwitch += rsrcItem;
        }
    }
    // Disarm
    if (needSegResource) 
        reg.setResource(segItr.getFirstResourceItem());
    reg.write(MEASURE_CSR, MEASURE_CSR_TRIG_ERR | MEASURE_CSR_ARM_WE );
    // Restore segment relays
    if (cpsw0 || cpsw1 || cpsw2) {
        unsigned rest_cpsw0(0), rest_cpsw1(0), rest_cpsw2(0);
        if (isContLocal || isContThru) {
            rest_cpsw2 = CPSW_ST2_VF_BUF_OS3_WE | CPSW_ST2_VF_BUF_OS2_WE | CPSW_ST2_VF_BUF_OS1_WE | CPSW_ST2_VF_BUF_OS0_WE; // open
            rest_cpsw2 |= CPSW_ST2_VF_BUF_OS3 | CPSW_ST2_VF_BUF_OS2 | CPSW_ST2_VF_BUF_OS1 | CPSW_ST2_VF_BUF_OS0; // close
            reg.write(CPSW_ST2, rest_cpsw2);
            if (isContThru) {
                rest_cpsw0 = CPSW_ST0_VF_OS3_PMU0_WE | CPSW_ST0_VF_OS2_PMU0_WE | CPSW_ST0_VF_OS1_PMU0_WE | CPSW_ST0_VF_OS0_PMU0_WE; // open
                rest_cpsw0 |= CPSW_ST0_VF_OS3_PMU0 | CPSW_ST0_VF_OS2_PMU0 | CPSW_ST0_VF_OS1_PMU0 | CPSW_ST0_VF_OS0_PMU0; // close
                reg.write(CPSW_ST0, rest_cpsw0);
            }
        }
        if (isLeakLocal || isLeakThru) {
            rest_cpsw1 = CPSW_ST1_PMU1_TIE_PT_WE | CPSW_ST1_VF_LK1_BUF_LK1_WE | CPSW_ST1_VF_LK0_BUF_LK0_WE | CPSW_ST1_VF_LK1_TIE_PT_WE | CPSW_ST1_VF_LK0_TIE_PT_WE; // open  
            rest_cpsw1 |= CPSW_ST1_VF_LK1_BUF_LK1 | CPSW_ST1_VF_LK0_BUF_LK0; // close
            if (isLeakThru)
                rest_cpsw1 |= CPSW_ST1_PMU1_TIE_PT | CPSW_ST1_VF_LK1_TIE_PT | CPSW_ST1_VF_LK0_TIE_PT; // close
            reg.write(CPSW_ST1, rest_cpsw1);
        }
        if (restoreRegValChSw) {
            reg.write(CPSW_CSR, CPSW_CSR_PROG);
            statusSwitch.append(reg, usTimeoutMaxDacSwitch);
            rsrcStatusSwitch += *segItr;
        }
    }
    //std::cout << "++++++Sequential Write "  << std::endl;
    //std::cout << "MEASURE_SIZE " << reg.read(MEASURE_SIZE)  << " TRIG_SIZE " << reg.read(TRIG_SIZE) << " AVG_SIZE " << reg.read(AVG_SIZE)<<std::endl;
    //std::cout << "MEASURE_CNT " << reg.read(MEASURE_CNT) << " TRIG_CNT " << reg.read(TRIG_CNT)  << " AVG_CNT " << reg.read(AVG_CNT)<< std::endl;
}

void PD_PR_MEASURE_SETUP::writeSamples(utl_IPinML const &pins, UnsignedM1D const &value)
{
  Core::Resource rsrcStore;
  unsigned valStore(PD_MEASURE_SAMPLES_MAX);
  // warning: values are per segment; last SetMeasureXxx() wins
  utl_IPinMLIter pinItr;
  utl_IRUnsignedM1DIter valItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    unsigned const val(*valItr);
    int inst(indexerBoard->GetPinInstance(*pinItr));
    // detect is any value is modified
    if (prMeasureSamples->IsRedundant(inst, val))
      continue; // nothing has changed, nothing to do for this pin
    Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
    // Validation of per segment val
    // to ensure that all pins of a segment have the same value per segment
    Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment
    if (rsrcStore.hasIntersect(segRsrcId) && valStore != PD_MEASURE_SAMPLES_MAX && valStore != val) {
      std::ostringstream msg;
      msg << "Measure Samples value must be mutually exclusive per instrument segment. Measure Samples "
          << val << "s for resource " << rsrc.getName() << " does not match measure samples " << valStore << "s in segment " << rsrcStore.getFirstResourceItem().getRegisterBus().getName();
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
                      msg.str().c_str(),
                      *propMgr->GetCurrentPins(), NO_SITES,
                      this->GetName(), value,
                      __FILE__, __LINE__);
      return;
    }
    else if (rsrcStore.hasIntersect(segRsrcId))
      continue;
    else {
      rsrcStore +=segRsrcId;
      valStore = val;
    }
    prMeasureSamples->SetCache(inst, val);
  }
}

void PD_PR_MEASURE_SETUP::writePeriod(utl_IPinML const &pins, FloatM1D const &value, FloatM1D const &minDelay)
{
  Core::Resource rsrcStore;
  double valStore(DBL_MAX);

  typedef std::map<int, double> ValByRsrcMap; // <resID, value>
  ValByRsrcMap rangeRsrcStore;
  Core::Resource minDelayRsrcStore;
  bool isMeasureMinDelayScalar = (minDelay.GetDataConfig() == SV_SCALAR_S) ? true : false;
  Core::Resource pdPinMode160Rsrcs("PD_PIN_MODE_160");
  // warning: values are per segment; last SetMeasureXxx() wins
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter valItr(value, pinItr);
  utl_IRFloatM1DIter minDelayItr(minDelay, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    bool delayUpdateNeeded = false;    
    bool minDelayUpdateNeeded = false;
    double const val(*valItr);
    double const measureMinDelay(*minDelayItr);
    int inst(indexerBoard->GetPinInstance(*pinItr));
    Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
    //std::cout << "pinName = " << rsrc.getName() << " inst = " << inst << std::endl;
    Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment
    // detech if any minDelay value is changed
    if (!prMeasureMinDelay->IsRedundant(inst, measureMinDelay)) {
        if (!isMeasureMinDelayScalar)   {
            int const segId(segRsrcId.getMask().first());
            if (minDelayRsrcStore.hasIntersect(segRsrcId) && rangeRsrcStore.count(segId) && rangeRsrcStore.at(segId) != measureMinDelay) {
                std::ostringstream msg;
                msg << "Measure Min Delay value must be mutually exclusive per instrument segment. Measure Min Delay "
                    << measureMinDelay << " for resource " << rsrc.getName() << " does not match Measure Min Delay " << rangeRsrcStore.at(segId) << " in segment " << minDelayRsrcStore.getFirstResourceItem().getRegisterBus().getName();
                UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                msg.str().c_str(),
                                *propMgr->GetCurrentPins(), NO_SITES,
                                this->GetName(),
                                __FILE__, __LINE__);
                return;
            }
            else if (minDelayRsrcStore.hasIntersect(segRsrcId))
                continue;
            else {
                minDelayRsrcStore +=segRsrcId;
                rangeRsrcStore.insert(ValByRsrcMap::value_type(segId, measureMinDelay));
            }
        }
        // validate 4-channels mode @4.12us
        if ((measureMinDelay >= PD_MEASURE_MIN_DELAY_MIN) && (measureMinDelay < PD_MEASURE_MIN_DELAY_MAX)) {
            if (pdPinMode160Rsrcs.isExclusive(rsrc))
            {
                UTL_ReportError (UTL_ERR_INVALID_PIN,
                    "Invalid pin setup for measure min delay ",
                    *pinItr,
                    "Value", 			FloatS(measureMinDelay),
                    __FILE__, __LINE__);
                return;
            } 
        } else {  // in 8-channel mode, minimum measure delay must be 8.19us not 4.12us
            if (val >= PD_MEASURE_SAMPLE_PERIOD_MIN && val < PD_MEASURE_SAMPLE_PERIOD_320_CHANNELS_MIN) {
                std::ostringstream msg;
                msg << "Measure Delay is out of range: 8.19us to 128us for 320-channel mode.  "
                    << "Measure Delay for resource " << rsrc.getName() << "is " << val;
                UTL_ReportError (UTL_ERR_INVALID_SETUP,
                                 msg.str().c_str(),
                                 *propMgr->GetCurrentPins(), NO_SITES,
                                 this->GetName(),
                                 __FILE__, __LINE__);
                return;
            }
        }
        minDelayUpdateNeeded = true;
    }
    // detect if measure delay value is modified
    if (!prMeasureSamplePeriod->IsRedundant(inst, val)) {
        //Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
        // Validation of per segment val
        // to ensure that all pins of a segment have the same value per segment
        if (rsrcStore.hasIntersect(segRsrcId) && valStore != DBL_MAX && valStore != val) {
          std::ostringstream msg;
          msg << "Measure Delay value must be mutually exclusive per instrument segment. Measure Delay "
              << val << "s for resource " << rsrc.getName() << " does not match measure delay " << valStore << "s in segment " << rsrcStore.getFirstResourceItem().getRegisterBus().getName();
          UTL_ReportError(UTL_ERR_INVALID_SETUP,
                          msg.str().c_str(),
                          *propMgr->GetCurrentPins(), NO_SITES,
                          this->GetName(), value,
                          __FILE__, __LINE__);
          return;
        }
        else if (rsrcStore.hasIntersect(segRsrcId))
          continue;
        else {
          rsrcStore +=segRsrcId;
          valStore = val;
        }
        // val priorily validated against limit
        Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
        unsigned int regValue(convertDouble2Int(val, PD_MEASURE_SAMPLE_PERIOD_LSB));
        reg.setResource(rsrc);
        // Due to SPR163152, we need to subtract 1 prior to program to hw
        regValue -= 1; // 10ns adjusted
        reg.write(SAMPLE_INT, SAMPLE_INT_VAL_WE | (regValue << SAMPLE_INT_VAL_OFFSET) & SAMPLE_INT_VAL);
        delayUpdateNeeded = true;
    }
    // everything ok, now update cache
    if (minDelayUpdateNeeded) 
        prMeasureMinDelay->SetCache(inst, ((measureMinDelay < PD_MEASURE_MIN_DELAY_MAX) ? PD_MEASURE_MIN_DELAY_MIN : PD_MEASURE_MIN_DELAY_MAX));
    if (delayUpdateNeeded) 
        prMeasureSamplePeriod->SetCache(inst, val);
    
  }
}

void PD_PR_MEASURE_SETUP::writeSamplesAverageCount(utl_IPinML const &pins, UnsignedM1D const &value)
{
  Core::Resource rsrcStore;
  unsigned valStore(PD_MEASURE_SAMPLES_AVGCOUNT_MAX);
  // warning: values are per segment; last SetMeasureXxx() wins
  utl_IPinMLIter pinItr;
  utl_IRUnsignedM1DIter valItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    unsigned const val(*valItr);
    int inst(indexerBoard->GetPinInstance(*pinItr));
    // detect is any value is modified
    if (prMeasureAvgCount->IsRedundant(inst, val))
      continue; // nothing has changed, nothing to do for this pin
    Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
    // Validation of per segment val
    // to ensure that all pins of a segment have the same value per segment
    Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment
    if (rsrcStore.hasIntersect(segRsrcId) && valStore != PD_MEASURE_SAMPLES_AVGCOUNT_MAX && valStore != val) {
      std::ostringstream msg;
      msg << "Measure Samples Average Count value must be mutually exclusive per instrument segment. Measure Samples Average Count "
          << val << "s for resource " << rsrc.getName() << " does not match measure samples average count " << valStore << "s in segment " << rsrcStore.getFirstResourceItem().getRegisterBus().getName();
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
                      msg.str().c_str(),
                      *propMgr->GetCurrentPins(), NO_SITES,
                      this->GetName(), value,
                      __FILE__, __LINE__);
      return;
    }
    else if (rsrcStore.hasIntersect(segRsrcId))
      continue;
    else {
      rsrcStore +=segRsrcId;
      valStore = val;
    }
    // hw register set at measure/startMeasure

    prMeasureAvgCount->SetCache(inst, val);
  }
}

void PD_PR_MEASURE_CLEAR::Write(utl_IPinML const &pins, int const &value)
{
  // nothing to do
}

void PD_PR_READ_MEASURE_AVERAGE::Read(utl_IPinML const &pins, FloatM1D &value)
{
//std::cout << std::endl << "*****ReadAverage******"<<std::endl;

//  LTXC::Core::TesterBusIf().enableLog();
  Region_Timer rt( "PD_PR_READ_MEASURE_AVERAGE::Read", __FILE__, __LINE__, 0 ); 

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  Phoenix::CpiStatusPooler status(hwc, "MEAS_BUSY", TerminateMeasure());
  Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, prTimeout->GetCache() * 1e6)); // segRsrcTimedOut has same lifetime as status
  utl_IPinMLIter pinItr;
  bool const isSim(Core::TesterBusIf().isSimMode());
  Cosmos::ArrayOfInt dataArr;
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    if (segRsrcTimedOut.hasIntersect(segItr.getRsrcId())) { // timed out: set to measure invalid
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      utl_IRWFloatM1DIter itr(value, pinItr);
      for (pinItr = segPins.Begin(); !pinItr.End(); ++pinItr)
        *itr = prMeasureInvalid->GetCache(pinItr->GetInstance());
    }
    else {
      int numRsrc((*segItr).getNumResourceItems());          
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      pinItr = segPins.Begin();
      int const inst(indexerBoard->GetPinInstance(*pinItr)); // all params are per seg
      VI_MEASURE_TYPE const type(prMeasureType->GetCache(inst));
      double const vmeasRange(prVMeasureRange->GetCache(inst));
      double const measureMinDelay(prMeasureMinDelay->GetCache(inst));
      reg.setResource(segItr.getFirstResourceItem());
      unsigned hwsize(reg.read(MEASURE_CNT));
      double invMeas = prMeasureInvalid->GetCache(inst);
      if (isSim)
        hwsize = reg.read(TRIG_SIZE) * reg.read(MEASURE_SIZE);
      if (hwsize <= 0)
        continue;
      bool extRead = false;
      unsigned maxChannelsRead = (prMeasureMinDelay->GetCache(inst) == PD_MEASURE_MIN_DELAY_MIN) ? HALF_VI_CHANNELS_PER_BOARD_PD1 : MAX_VI_CHANNELS_PER_BOARD_PD1;
      //unsigned maxChannelsRead = MAX_VI_CHANNELS_PER_BOARD_PD1;
      if (reg.read(RDSIZE_ALT) & RDSIZE_ALT_ENABLE) {
          extRead = true;
      //    std::cout << "***** EXTENAL READ ***** " << std::endl;
      }
      if (isDebug()) {
          std::cout << "********************  PD_PR_MEASURE_AVERAGE::Read() **********************" << std::endl;
          std::cout<<"maxChannelsRead = " << maxChannelsRead << " hwsize = "<< hwsize << " TRIG_SIZE="<<reg.read(TRIG_SIZE) <<" AVG_SIZE="<<reg.read(AVG_SIZE)<<" MEAS_SIZE="<<reg.read(MEASURE_SIZE)
                   <<"\tTRIG_CNT="<<reg.read(TRIG_CNT) <<" AVG_CNT="<<reg.read(AVG_CNT) <<" MEAS_CNT="<<reg.read(MEASURE_CNT)<<std::endl;
          std::cout << "********************  End PD_PR_MEASURE_AVERAGE::Read() **********************" << std::endl;
      }
       
      unsigned hwRawSize(hwsize * maxChannelsRead);
      // retrieve capture
      if (hwRawSize > dataArr.size())
        dataArr.resize(hwRawSize);
      Cosmos::ArrayOfInt rawData(dataArr.getBuffer(), hwRawSize, false);
      reg.write(RDSIZE_ALT, RDSIZE_ALT_ENABLE_WE | RDSIZE_ALT_ENABLE | RDSIZE_ALT_VAL_WE | ((hwsize & RDSIZE_ALT_VAL) << RDSIZE_ALT_VAL_OFFSET));          
      if ((hwsize == 1) && (numRsrc < 16)) {
          for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) // go through all resources of this segment
          {
              int channel = rItr.getInstrRelativeId();             
              int chanIndex = (measureMinDelay == PD_MEASURE_MIN_DELAY_MIN) ? (channel % 4) + ((channel/8) * 4) : channel;
              Cosmos::ArrayOfInt chanData(&rawData[chanIndex*hwsize], hwsize, false);

              // loop to recover from dma interrupt
              long long TryLimit = 3;
              for (int tryCount(TryLimit); tryCount > 0; ) {
                  try {
                      reg.setResource(segItr.getFirstResourceItem());
                      reg.write(DDRDAT_P, chanIndex * PD_MEASURE_SAMPLES_MAX);
                      reg.dmaRead(DDRDAT, chanData); 
                      tryCount = 0; // Good dma, terminate try loop.
                  }
                  catch (LTXC::Cosmos::DmaInterrupt& err) {
                      if (--tryCount <= 0) {
                          err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                          throw err;
                      }
                  }
                  Cosmos::BaseException::clearException();
              }
          } 
      }
      else if (((hwsize <= 10) && (numRsrc >= 16)) || ((hwsize <= 100) && (numRsrc >= 180)) || ((hwsize >= 128) && (numRsrc >= 192))
          || ((measureMinDelay == PD_MEASURE_MIN_DELAY_MIN) && (hwsize >= 128) && (numRsrc > 100))) {
          
          // loop to recover from dma interrupt
          long long TryLimit = 3;
          for (int tryCount(TryLimit); tryCount > 0; ) {
              try {
                  reg.setResource(segItr.getFirstResourceItem());
                  reg.write(DDRDAT_P, 0);
                  reg.dmaRead(DDRDAT, rawData); 
                  tryCount = 0; // Good dma, terminate try loop.
              }
              catch (LTXC::Cosmos::DmaInterrupt& err) {
                  if (--tryCount <= 0) {
                      err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                      throw err;
                  }
              }
              Cosmos::BaseException::clearException();
          }
                   
      } else {      
          Core::DmaAccessBuffer dmabuff(reg, numRsrc); // segItr.numItems());
          for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) // go through all resources of this segment
          {
              int channel = rItr.getInstrRelativeId();             
              int chanIndex = (measureMinDelay == PD_MEASURE_MIN_DELAY_MIN) ? ((channel % 4) + ((channel/8) * 4)) : channel;
              dmabuff.write(DDRDAT_P, chanIndex * PD_MEASURE_SAMPLES_MAX);
              Cosmos::ArrayOfInt chanData(&rawData[chanIndex*hwsize], hwsize, false);
              dmabuff.postDmaRead(DDRDAT, chanData);               
          }
          dmabuff.doDma();
          dmabuff.clear();
      }
      
      // fill in value 
      unsigned const avg((prMeasTrigStateStep->GetCache(inst) == CONNECT_ON) ?  prMeasureAvgCount->GetCache(inst) : prMeasureAvgCount->GetInitValue());
      unsigned const numSamples(prMeasureSamples->GetCache(inst) * avg); // per seg
      PD::PDCalData &calData(PD::PDCalData::reference(segItr.getInstrInfo()));
      //std::cout<<"hwsize= " << hwsize << " numSamples =" << numSamples << " avg = " << avg << std::endl;      
      //std::cout<<std::endl;

      Core::Resource pdPinMode160Rsrcs("PD_PIN_MODE_160");
      utl_IRWFloatM1DIter itr(value, pinItr);
      int index=0;
      for (; !pinItr.End(); ++pinItr, ++index) {
        int pinIdx = (*pinItr).GetPinIndex();
        int rsrcRelId(pinItr->GetTesterBusResourceItem().getInstrRelativeId());
        Core::Resource pinRsrc((*pinItr).GetTesterBusResourceItem());            
        int const inst((*pinItr).GetInstance());
        double const vmeasValOffset(getVmeasValOffset(vmeasRange));
        int const rangeIdx(vmeasRange <= PD_VRANGE_10V ? PD::RANGEV_10V : PD::RANGEV_20V);
        Cosmos::ConstArrayOfDouble const &calCoeff((calData.useDefaults[PD::PDCalData::PPMU_MV]) ? calData.ppmu.mv.getDefault() : calData.ppmu.mv.getElement()[rangeIdx][rsrcRelId].getDArray());
        
        int bound8 = rsrcRelId/8;
        unsigned int idx = (measureMinDelay == PD_MEASURE_MIN_DELAY_MIN) ? (((rsrcRelId % 4) + (bound8 * 4)) * hwsize) : (rsrcRelId * hwsize);
        unsigned int datai;

        if ((measureMinDelay == PD_MEASURE_MIN_DELAY_MIN) && !pdPinMode160Rsrcs.hasIntersect(pinRsrc)) {
            UTL_ReportError (UTL_ERR_INVALID_PIN,
                "Invalid pin setup for measure min delay ",
                *pinItr,
                "Value", 			FloatS(measureMinDelay),
                __FILE__, __LINE__);    
            return;
        } else {
            if ( (type == VI_MEASURE_V_SEQUENTIAL_CONTINUITY) || (type == VI_MEASURE_V_SEQUENTIAL_LEAKAGE) ) {
                int numSites((*segItr).getNumSites());
                if (numSamples < PD_MEASURE_SAMPLES_AVGCOUNT_MAX) { // use hw accum
                    idx += index; // rsrcRelId;
                    datai = rawData[idx];
                    if (isDebug() > 1) std::cout << "index = " << index << " pinIndex = " << pinIdx << " data[" << idx << "] = " << convertInt2Double(datai, PD_MEASURE_SAMPLE_LSB) << std::endl;                    
                } else { // sw average, need to accumulate
                    //std::cout << "index = " << index << " idx = "  << idx <<  " jdx = " << (idx + hwsize - 1) << " rsrcRelId = " << rsrcRelId << std::endl;
                    idx += index * numSamples;
                    datai = rawData[idx];
                    if (isDebug() > 1) std::cout << "index = " << index << " pinIndex = " << pinIdx << std::endl;
                    for (unsigned int jdx=idx; jdx < idx+numSamples; ++jdx)    {
                        //std::cout << "index = " << index << " idx = "  << idx <<  " jdx = " << jdx << " rsrcRelId = " << rsrcRelId << " datai = " << datai << std::endl;                
                        datai += static_cast<int>(rawData[jdx]);
                        if (isDebug() > 1) std::cout << " idx = "  << idx <<  " datai[" << jdx << "] = " << convertInt2Double(rawData[jdx], PD_MEASURE_SAMPLE_LSB) << std::endl;                                            
                    }   
                }
            } else {
                datai = rawData[idx];
                for (unsigned int jdx(idx + hwsize - 1); jdx > idx; --jdx)
                    datai += static_cast<int>(rawData[jdx]);
            }
            *itr = applyCalCoeffs((convertInt2Double(datai, PD_MEASURE_SAMPLE_LSB) / numSamples + vmeasValOffset), calCoeff);
            //std::cout << "resultPtr[" << index <<"] = " << *itr;
        }
        if (isDebug()) {
            std::ostringstream stm; 
            stm<<" S"<<pinItr->GetBoardSlot()<<" PinIdx="<<pinIdx<<" rsrcRelId="<<rsrcRelId<< " idx="<<idx<<": hw=0x"<<std::hex<<rawData[idx]<<" accum=0x"<<datai<<std::dec<<" / "<<numSamples<<" = "<<(convertInt2Double(datai, PD_MEASURE_SAMPLE_LSB) / numSamples + vmeasValOffset)<<" -> "<<(*itr)<<" hwsize="<<hwsize<<" samples="<<prMeasureSamples->GetCache(indexerBoard->GetPinInstance(*pinItr))<<" avg="<<prMeasureAvgCount->GetCache(indexerBoard->GetPinInstance(*pinItr))<<" coeffs=("<<calCoeff[Core::InstrCal::COEFF_C0]<<","<<calCoeff[Core::InstrCal::COEFF_C1]<<","<<calCoeff[Core::InstrCal::COEFF_C2]<<","<<calCoeff[Core::InstrCal::COEFF_C3]<<")"<<std::endl;
            segItr.getRegisterBus().tracerMark(stm.str());
            std::cout<<stm.str();
        }
      }
    }
  }
//  LTXC::Core::TesterBusIf().disableLog();

}

void PD_PR_READ_MEASURE_SAMPLES::Read(utl_IPinML const &pins, FloatM2D &value)
{
//std::cout << std::endl << "*****ReadSamples******"<<std::endl;
//  LTXC::Core::TesterBusIf().enableLog();
  Region_Timer rt( "PD_PR_READ_MEASURE_SAMPLES::Read", __FILE__, __LINE__, 0 ); 
  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Phoenix::CpiStatusPooler status(hwc, "MEAS_BUSY", TerminateMeasure());
  Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, prTimeout->GetCache() * 1e6)); // segRsrcTimedOut has same lifetime as status
  utl_IPinMLIter pinItr;
  bool const isSim(Core::TesterBusIf().isSimMode());
  Cosmos::ArrayOfInt dataArr;
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    unsigned numSamples(value.GetSize(1));                            
    //std::cout<<*segItr<<": numSamples="<<numSamples << " value.GetSize(0) =" << value.GetSize(0) << "value.GetSize(1) =" << value.GetSize(1) << "value.GetSize(2) =" <<value.GetSize(2)<<std::endl;
    if (segRsrcTimedOut.hasIntersect(segItr.getRsrcId())) { // timed out: set to measure invalid
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      pinItr = segPins.Begin();
      int const inst(indexerBoard->GetPinInstance(*pinItr));
      unsigned const samples(prMeasureSamples->GetCache(inst)); // per seg
      //std::cout<<" timeout samples="<<samples<<std::endl;
      for (; !pinItr.End(); ++pinItr) {
        double const measInvalid(prMeasureInvalid->GetCache(pinItr->GetInstance()));
        double *resultPtr, *resultEnd;
        FloatS2DRef tmpRef(value[pinItr->GetSite()]);
        tmpRef.GetPointers(resultPtr, resultEnd);
        unsigned jdxOffset(pinItr->GetPinIndex() * numSamples);
        for (unsigned int jdx(jdxOffset); jdx < (jdxOffset + samples); ++jdx)
          resultPtr[jdx] = measInvalid;
      }
    }
    else {
      int numRsrc((*segItr).getNumResourceItems());
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      pinItr = segPins.Begin();
      int const inst(indexerBoard->GetPinInstance(*pinItr)); // all params are per seg
      double const vmeasRange(prVMeasureRange->GetCache(inst));
      double invMeas = prMeasureInvalid->GetCache(inst);
      double const measureMinDelay(prMeasureMinDelay->GetCache(inst));
      VI_MEASURE_TYPE const type(prMeasureType->GetCache(inst));
      reg.setResource(segItr.getFirstResourceItem());
      unsigned hwsize(reg.read(MEASURE_CNT));
      if (isSim)
        hwsize = reg.read(TRIG_SIZE) * reg.read(MEASURE_SIZE);
      if (hwsize <= 0)
        continue;
      unsigned arrLimit(numSamples);
      if ( (type == VI_MEASURE_V_SEQUENTIAL_CONTINUITY) || (type == VI_MEASURE_V_SEQUENTIAL_LEAKAGE) ) 
          arrLimit = numSamples * numRsrc;
      if (hwsize > arrLimit) // limit to user requested num samples
          hwsize = arrLimit;
      bool extRead = false;
      unsigned maxChannelsRead = (prMeasureMinDelay->GetCache(inst) == PD_MEASURE_MIN_DELAY_MIN) ? HALF_VI_CHANNELS_PER_BOARD_PD1 : MAX_VI_CHANNELS_PER_BOARD_PD1;
      if (reg.read(RDSIZE_ALT) & RDSIZE_ALT_ENABLE) {
          extRead = true;
          //std::cout << "***** EXTENAL READ ***** " << std::endl;
      }
      if (isDebug()) {
          std::cout << "********************  PD_PR_MEASURE_SAMPLES::Read() **********************" << std::endl;
          std::cout<<"maxChannelsRead = " << maxChannelsRead << " hwsize = "<< hwsize << " TRIG_SIZE="<<reg.read(TRIG_SIZE) <<" AVG_SIZE="<<reg.read(AVG_SIZE) <<" MEAS_SIZE="<<reg.read(MEASURE_SIZE)
                   <<"\tTRIG_CNT="<<reg.read(TRIG_CNT) <<" AVG_CNT="<<reg.read(AVG_CNT) <<" MEAS_CNT="<<reg.read(MEASURE_CNT)<<std::endl;
          std::cout << "********************  End PD_PR_MEASURE_SAMPLES::Read() **********************" << std::endl;
      }
      
      unsigned hwRawSize(hwsize * maxChannelsRead);
      // retrieve capture
      if (hwRawSize > dataArr.size())
        dataArr.resize(hwRawSize);
      Cosmos::ArrayOfInt rawData(dataArr.getBuffer(), hwRawSize, false);      
      reg.write(RDSIZE_ALT, RDSIZE_ALT_ENABLE_WE | RDSIZE_ALT_ENABLE | RDSIZE_ALT_VAL_WE | ((hwsize & RDSIZE_ALT_VAL) << RDSIZE_ALT_VAL_OFFSET));          

      if ((hwsize == 1) && (numRsrc < 16)) {
          for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) // go through all resources of this segment
          {
              int channel = rItr.getInstrRelativeId();             
              int chanIndex = (measureMinDelay == PD_MEASURE_MIN_DELAY_MIN) ? (channel % 4) + ((channel/8) * 4) : channel;
              Cosmos::ArrayOfInt chanData(&rawData[chanIndex*hwsize], hwsize, false);
              
              // loop to recover from dma interrupt
              long long TryLimit = 3;
              for (int tryCount(TryLimit); tryCount > 0; ) {
                  try {
                      reg.setResource(segItr.getFirstResourceItem());
                      reg.write(DDRDAT_P, chanIndex * PD_MEASURE_SAMPLES_MAX);
                      reg.dmaRead(DDRDAT, chanData); 
                      tryCount = 0; // Good dma, terminate try loop.
                  }
                  catch (LTXC::Cosmos::DmaInterrupt& err) {
                      if (--tryCount <= 0) {
                          err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                          throw err;
                      }
                  }
                  Cosmos::BaseException::clearException();
              }
          } 
      }
      else if (((hwsize <= 10) && (numRsrc >= 16)) || ((hwsize <= 100) && (numRsrc >= 180)) || ((hwsize >= 128) && (numRsrc >= 192)) 
          || ((measureMinDelay == PD_MEASURE_MIN_DELAY_MIN) && (hwsize >= 128) && (numRsrc > 100))) { 

          // loop to recover from dma interrupt
          long long TryLimit = 3;
          for (int tryCount(TryLimit); tryCount > 0; ) {
              try {
                  reg.setResource(segItr.getFirstResourceItem());
                  reg.write(DDRDAT_P, 0);
                  reg.dmaRead(DDRDAT, rawData);          
                  tryCount = 0; // Good dma, terminate try loop.
              }
              catch (LTXC::Cosmos::DmaInterrupt& err) {
                  if (--tryCount <= 0) {
                      err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                      throw err;
                  }
              }
              Cosmos::BaseException::clearException();
          }

      } else {
          Core::DmaAccessBuffer dmabuff(reg, numRsrc); // segItr.numItems());
          for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) // go through all resources of this segment
          {
              int channel = rItr.getInstrRelativeId();             
              int chanIndex = (measureMinDelay == PD_MEASURE_MIN_DELAY_MIN) ? ((channel % 4) + ((channel/8) * 4)) : channel;
              dmabuff.write(DDRDAT_P, chanIndex * PD_MEASURE_SAMPLES_MAX);
              Cosmos::ArrayOfInt chanData(&rawData[chanIndex*hwsize], hwsize, false);
              dmabuff.postDmaRead(DDRDAT, chanData);               
          }
          dmabuff.doDma();
          dmabuff.clear();
      }
      // fill in value
      PD::PDCalData &calData(PD::PDCalData::reference(segItr.getInstrInfo()));
      SITE site(MAX_SUPPORTED_SITES);
      double *resultPtr, *resultEnd;

      if (isDebug()) {
          std::cout<<std::endl;
      }
      Core::Resource pdPinMode160Rsrcs("PD_PIN_MODE_160");
      int index = 0;

      unsigned const avgCnt((prMeasTrigStateStep->GetCache(inst) == CONNECT_ON) ?  prMeasureAvgCount->GetCache(inst) : prMeasureAvgCount->GetInitValue());
      for (; !pinItr.End(); ++pinItr, ++index) {
        double const vmeasValOffset(getVmeasValOffset(vmeasRange));
        Core::Resource pinRsrc((*pinItr).GetTesterBusResourceItem());            
        int const rangeIdx(vmeasRange <= PD_VRANGE_10V ? PD::RANGEV_10V : PD::RANGEV_20V);
        int rsrcRelId(pinItr->GetTesterBusResourceItem().getInstrRelativeId());
        Cosmos::ConstArrayOfDouble const &calCoeff((calData.useDefaults[PD::PDCalData::PPMU_MV]) ? calData.ppmu.mv.getDefault() : calData.ppmu.mv.getElement()[rangeIdx][rsrcRelId].getDArray());
        int numSites((*segItr).getNumSites());
        int bound8 = rsrcRelId/8;
        unsigned int idx = (measureMinDelay == PD_MEASURE_MIN_DELAY_MIN) ? (((rsrcRelId % 4) + (bound8 * 4)) * hwsize) : (rsrcRelId * hwsize);
        SITE sitel(pinItr->GetSite());
        unsigned jdxOffset(pinItr->GetPinIndex() * numSamples);
        if (sitel != site) {
            FloatS2DRef tmpRef(value[sitel]);
            tmpRef.GetPointers(resultPtr, resultEnd);
            site = sitel;
            if (isDebug() > 1) {
                std::cout<<std::endl<<" site="<<sitel<<" tmpRef("<<tmpRef.GetSize()<<","<<tmpRef.GetSize(1)<<","<<tmpRef.GetSize(2)<<") resultPtr="<<resultPtr<<" resultEnd="<<resultEnd<< "size = " << resultEnd-resultPtr<<std::endl;
                for (int l = 0; l < resultEnd-resultPtr; l++) {
                    if (l%8== 0)
                        std::cout << std::endl;
                    std::cout << "resultPtr[" << l <<"] = " << resultPtr[l];
                }
            }
        }
        unsigned int jdx(jdxOffset);
        if ((measureMinDelay == PD_MEASURE_MIN_DELAY_MIN) && !pdPinMode160Rsrcs.hasIntersect(pinRsrc)) {
            UTL_ReportError (UTL_ERR_INVALID_PIN,
                "Invalid pin setup for measure min delay ",
                *pinItr,
                "Value", 			FloatS(measureMinDelay),
                __FILE__, __LINE__);    
            return;
        } else {
            if ( (type == VI_MEASURE_V_SEQUENTIAL_CONTINUITY) || (type == VI_MEASURE_V_SEQUENTIAL_LEAKAGE) )  {
                idx += index * numSamples;
                //std::cout<<"  rsrcRelIx="<<rsrcRelId<<": idx="<<idx<<" jdxOffset="<<jdxOffset<<" avgCnt = "<< avgCnt << "   "<<std::endl;
                for (unsigned int count=0; jdx < hwsize &&  count < numSamples; ++count, ++jdx, ++idx) {
                    resultPtr[jdx] = applyCalCoeffs(convertInt2Double(rawData[idx], PD_MEASURE_SAMPLE_LSB) / avgCnt + vmeasValOffset, calCoeff);
                   // std::cout<<" "<<jdx<<", "<<resultPtr[jdx];
                }
            } else {
                    //std::cout<<"  rsrcRelIx="<<rsrcRelId<<": idx="<<idx<<" jdxOffset="<<jdxOffset<<"   ";
                for (; jdx < (jdxOffset + hwsize); ++jdx, ++idx) {
                    resultPtr[jdx] = applyCalCoeffs(convertInt2Double(rawData[idx], PD_MEASURE_SAMPLE_LSB) / avgCnt + vmeasValOffset, calCoeff);
                    //std::cout<<" "<<jdx<<", "<<resultPtr[jdx];
                }
            }
        }
        //if (hwsize < arrLimit)
        //    std::cout<<" pad";
        double const measInvalid(prMeasureInvalid->GetCache(pinItr->GetInstance()));
        for (; jdx < (jdxOffset + numSamples); ++jdx) {
          resultPtr[jdx] = measInvalid;
          //std::cout<<" "<<jdx<<","<<resultPtr[jdx];
        }
        //std::cout<<std::endl;
      }
    }
  }
//  LTXC::Core::TesterBusIf().disableLog();
}

void PD_PR_READ_MEASURE_COUNT::Read(utl_IPinML const &pins, UnsignedM1D &value)
{
  typedef std::map<int, unsigned> RegValueBySegIdMap;
  RegValueBySegIdMap samples, avgCnt, trigCnt;
 
  Core::DmaAccessBuffer dmabuff(Core::HWContext::getCurrentThreadHWContext().getRegister(), pins.GetNumSRecs());
  for (Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
    dmabuff.setResource(segItr.getFirstResourceItem());
    dmabuff.postRead(MEASURE_CNT, samples[segItr.getRegisterBus().getUid()]);
    dmabuff.postRead(AVG_CNT, avgCnt[segItr.getRegisterBus().getUid()]) ;
    dmabuff.postRead(TRIG_CNT, trigCnt[segItr.getRegisterBus().getUid()]);
    dmabuff.doDma();
    dmabuff.clear();
  }
  utl_IPinMLIter pinItr;
  utl_IRWUnsignedM1DIter cntItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem()); // calling Resource::getFirstResourceItem() which is not in ResourceItem
    int const segId(rsrc.getFirstResourceItem().getRegisterBus().getUid());
    unsigned int cnt = (samples[segId] & MEASURE_CNT_VAL) >> MEASURE_CNT_VAL_OFFSET;
    // multiply with average count if trigger step
    *cntItr = ( (((trigCnt[segId] & TRIG_CNT_VAL) >> TRIG_CNT_VAL_OFFSET) > 1) ? cnt : (cnt * ((avgCnt[segId] & AVG_CNT_VAL) >> AVG_CNT_VAL_OFFSET)));
  }
}

void PD_PR_WAIT::Read(utl_IPinML const &pins, BoolM1D &value)
{
  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  Phoenix::CpiStatusPooler status(Core::HWContext::getCurrentThreadHWContext(), "MEAS_BUSY", TerminateMeasure());
  Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, prTimeout->GetCache() * 1e6)); // segRsrcTimedOut has same lifetime as status

  // value assumed to be cleared
  utl_IPinMLIter pinItr;
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    if (segRsrcTimedOut.hasIntersect(segItr.getRsrcId())) { // timed out
      utl_IRWBoolM1DIter itr(value, pinItr);
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      for (pinItr = segPins.Begin(); !pinItr.End(); ++pinItr)
        *itr = true;
    }
  }
}

void PD_PR_ALARM_STATUS::Read(utl_IPinML const &pins,  UTL_GENERIC_STRUCT& value)
{
  // nothing to do. Only support init value VI_ALARM_NONE
}

void PD_PR_READ_OUTPUT_RESISTANCE::Read(utl_IPinML const &pins, FloatM1D &value)
{
  utl_IPinMLIter pinItr;
  for (Core::SlotRsrcIter slotItr(pins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
    utl_IPinML slotPins(pins);
    slotPins.FilterToTesterBusRsrc(*slotItr);
    PD::PDCalData &calData(PD::PDCalData::reference(slotItr.getInstrInfo()));

    utl_IRWFloatM1DIter itr(value, pinItr);
    for (pinItr = slotPins.Begin(); !pinItr.End(); ++pinItr) {
      Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
      int sourceTypeIdx((prSourceType->GetCache(pinItr->GetInstance()) == VI_SOURCE_LOAD_CONTINUITY) ? PD::LOAD_CONTINUITY : PD::LOAD_LEAKAGE);
      Core::InstrCal::Double &resistor(calData.ppmu.resistor);
      if (calData.useDefaults[PD::PDCalData::PPMU_RESISTOR]) {
        resistor.selectDefault(sourceTypeIdx);
        *itr = resistor.getDefault();
      }
      else
        *itr = resistor.getElement()[sourceTypeIdx][rsrcItem.getInstrRelativeId()].getD();
    }
  }
}

