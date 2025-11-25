#pragma once
/****************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
/*! @file
 *
 * Provide a port resource iterator and a singleton for accessing the port 
 * resource group map.
 *
 */

#include <cmath>
#include "dev/UnisonDriver.h"
#include "boost/tokenizer.hpp"
#include "config/phx_pd1/PD1CalData.h"
#include "testerbus/resource/SitelessHwResource.h"

namespace LTXC {

  UTL_PROPERTY_MANAGER *propMgr(0);

  int const RESOURCE_CHANNEL_OFFSET(1);
  unsigned int const usTimeoutMaxDacSwitch(5000); // FORCEV_SETTLING = 50us*100MHz
  double const contDacSettingDelayRate(100e-9); // continuity DAC (1KOhm): 100ns per 1V or 10V/usec
  double const leakDacSettingDelayRate(200e-6); // leakage DAC (500KOhm):  200us per 1V or 5V/usec
  double const connectSettingDelay(500e-6); // constanst setting delay (500us) for the connect switches

  // Pin/Cache indexer for the DiamondX PD instrument.
  // The default UTL_Resource has 320 instances per board
  // but some cache are really per board or 2 per board (i.e. VFORCE 1 per load)
  // This object handles this mapping. 
  class PDPinIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
  public:
    PDPinIndexer(Core::InstrumentTypeInfo const &tInfo, int itemsPerInstr = 1): typeInfo(tInfo), itemsPerInstr(itemsPerInstr) {}
    ~PDPinIndexer() {}

    virtual int GetPinInstance(utl_PinSRec const &pinSRec) const {
//      std::cout<<"PDPinIndexer"<<itemsPerInstr<<"::GetPinInstance "<<(pinSRec.GetTesterBusResourceItem().getInstrInfo().getInstanceIndex() * itemsPerInstr)<< " vs "<<UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer().GetPinInstance(pinSRec)<<std::endl;
      return pinSRec.GetTesterBusResourceItem().getInstrInfo().getInstanceIndex() * itemsPerInstr;
    }

    int GetNumInstances(int numInstances) const {
//      std::cout<<"PDPinIndexer"<<itemsPerInstr<<"::GetNumInstances "<<(typeInfo.getInstrumentList().size() * itemsPerInstr)<< " vs "<<UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer().GetNumInstances(numInstances)<<std::endl;
      return typeInfo.getInstrumentList().size() * itemsPerInstr; // Num Cache items is NumBoards * itemsPerInstr.
    }

  private:
    Core::InstrumentTypeInfo const &typeInfo;
    int itemsPerInstr;

    PDPinIndexer(PDPinIndexer const &) = delete;
    PDPinIndexer &operator=(PDPinIndexer const &) = delete;
  };

  double applyCalCoeffs(double value, Cosmos::ConstArrayOfDouble const &calCoeff) {
    double fact(value);
    double val(calCoeff[Core::InstrCal::COEFF_C0] + calCoeff[Core::InstrCal::COEFF_C1] * fact);
    fact *= value;
    if (calCoeff[Core::InstrCal::COEFF_C2])
      val += calCoeff[Core::InstrCal::COEFF_C2] * fact;
    fact *= value;
    if (calCoeff[Core::InstrCal::COEFF_C3])
      val += calCoeff[Core::InstrCal::COEFF_C3] * fact;
#if 0
    std::cout << "applyCalCoeffs: value=" << value
      << ", val=" << val
      << ", fact=" << fact
      << ", C0=" << calCoeff[Core::InstrCal::COEFF_C0]
      << ", C1=" << calCoeff[Core::InstrCal::COEFF_C1]
      << ", C2=" << calCoeff[Core::InstrCal::COEFF_C2]
      << ", C3=" << calCoeff[Core::InstrCal::COEFF_C3]
      << std::endl;
#endif
    return val;
  }

  unsigned int convertDouble2Int(double fval, double rangeLsb) {
    return static_cast<unsigned int>(static_cast<int>(fval / rangeLsb + 0.5));
  }

  double convertInt2Double(int ival, double rangeLsb) {
    return (ival * rangeLsb);
  }

  // ********** Idriver Property helpers **********
  template<typename TBase, typename TValue>
  class PD_PR_NUM_PM1D : public TBase
  {
    typedef typename TBase::TFund TFund;
  public:
    PD_PR_NUM_PM1D(int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, TFund mini, TFund maxi, TFund init, UTL_PROPERTY_PINBASE_INDEXER const &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer()) :
      TBase(propertyId, usageFlags, maxRsrcPerBucket, init, idxer),
      _min(mini), _max(maxi) {
    }

    void GetConstraints(TFund &mini, TFund &maxi) const {
      mini = _min; maxi = _max;
    }
    virtual void Write(utl_IPinML const &pins, TValue const &value) {
      TBase::Write(pins, value);
    }

  private:
    TFund _min, _max;
  };

  typedef PD_PR_NUM_PM1D<UTL_PROPERTY_FLOAT_PM1D, FloatM1D> PD_PR_FLOAT_PM1D;
  typedef PD_PR_NUM_PM1D<UTL_PROPERTY_INT_PM1D, IntM1D> PD_PR_INT_PM1D;
  typedef PD_PR_NUM_PM1D<UTL_PROPERTY_UNSIGNED_PM1D, UnsignedM1D> PD_PR_UNSIGNED_PM1D;
  typedef UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> PD_PR_TRIGGER_STATE;
  typedef UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE> PD_PR_MEASURE_TYPE;
  typedef UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_MODE> PD_PR_MEASURE_MODE;
  typedef UTL_PROPERTY_ENUM_PM1D<VI_SOURCE_TYPE> PD_PR_SOURCE_TYPE;

  // forward declaration
  class PD_PR_CONNECT_SETUP;
  class PD_PR_TRIGGER_SYNCREF;
  class PD_PR_MEASURE_TRIGGER_DELAY;
  class PD_PR_MEASURE_INITIALIZE;
  class PD_PR_TIMEOUT;
  //class PD_PR_FLOAT_PM1D;

  // Initialization
  class PD_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
  {
  public:
    PD_PR_INITIALIZE(int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
    {
      prConnectSetup = 0;
      prVForce = 0;
      prMeasInit = 0;
      prMeasTrigStateStart = 0;
      prMeasTrigStateStep = 0;
      prMeasTrigSyncRefStart = 0;
      prMeasTrigSyncRefStep = 0;
      prMeasTrigSyncLineStart = 0;
      prMeasTrigSyncLineStep = 0;
      prTimeout = 0;
      prSourceType = 0;
      indexerBoard = 0;
    }

    virtual void Write(utl_IPinML const &pins, int const &value);
    virtual void initForce(Core::HWContext &hwc, bool isForce = false) {}

    void setPrConnectSetup(PD_PR_CONNECT_SETUP * PrConnectSetup)
    {
      prConnectSetup = PrConnectSetup;
    }
    void setPrVForce(PD_PR_FLOAT_PM1D *PrVForce)
    {
      prVForce = PrVForce;
    }
    void setPrMeasInit(PD_PR_MEASURE_INITIALIZE *PrMeasInit)
    {
      prMeasInit = PrMeasInit;
    }
    void setPrMeasTrigStateStart(PD_PR_TRIGGER_STATE *PrMeasTrigStateStart)
    {
      prMeasTrigStateStart = PrMeasTrigStateStart;
    }
    void setPrMeasTrigStateStep(PD_PR_TRIGGER_STATE *PrMeasTrigStateStep)
    {
      prMeasTrigStateStep = PrMeasTrigStateStep;
    }
    void setPrMeasTrigSyncRefStart(PD_PR_TRIGGER_SYNCREF *PrMeasTrigSyncRefStart)
    {
      prMeasTrigSyncRefStart = PrMeasTrigSyncRefStart;
    }
    void setPrMeasTrigSyncRefStep(PD_PR_TRIGGER_SYNCREF *PrMeasTrigSyncRefStep)
    {
      prMeasTrigSyncRefStep = PrMeasTrigSyncRefStep;
    }
    void setPrMeasTrigSyncLineStart(PD_PR_INT_PM1D *PrMeasTrigSyncLineStart)
    {
      prMeasTrigSyncLineStart = PrMeasTrigSyncLineStart;
    }
    void setPrMeasTrigSyncLineStep(PD_PR_INT_PM1D *PrMeasTrigSyncLineStep)
    {
      prMeasTrigSyncLineStep = PrMeasTrigSyncLineStep;
    }
    void setPrTimeout(PD_PR_TIMEOUT *PrTimeout)
    {
      prTimeout = PrTimeout;
    }
    void setPrSourceType(PD_PR_SOURCE_TYPE *PrSourceType)
    {
      prSourceType = PrSourceType;
    }
    void setIndexerBoard(UTL_PROPERTY_PINBASE_INDEXER const *IndexerBoard)
    {
      indexerBoard = IndexerBoard;
    }

  protected:
    PD_PR_FLOAT_PM1D *prVForce;
    PD_PR_CONNECT_SETUP *prConnectSetup;
    PD_PR_MEASURE_INITIALIZE *prMeasInit;
    PD_PR_TRIGGER_STATE *prMeasTrigStateStart;
    PD_PR_TRIGGER_STATE *prMeasTrigStateStep;
    PD_PR_TRIGGER_SYNCREF *prMeasTrigSyncRefStart;
    PD_PR_TRIGGER_SYNCREF *prMeasTrigSyncRefStep;
    PD_PR_INT_PM1D *prMeasTrigSyncLineStart;
    PD_PR_INT_PM1D *prMeasTrigSyncLineStep;
    PD_PR_TIMEOUT *prTimeout;
    PD_PR_SOURCE_TYPE *prSourceType;
    UTL_PROPERTY_PINBASE_INDEXER const *indexerBoard;
  };

  // Configuration
  class PD_PR_CONFIG_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    PD_PR_CONFIG_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {
    }

    bool Validate(utl_IPinML const &, UTL_GENERIC_STRUCT const &) const {
      return true;
    }
    void Write(utl_IPinML const &, UTL_GENERIC_STRUCT const &) {
      // nothing to do
    }
  };

  // Connect
  class PD_PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    PD_PR_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    virtual bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    virtual void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) {};

    Core::SitelessHwResource rsrcContLocal;
    Core::SitelessHwResource rsrcContThrough;
    Core::SitelessHwResource rsrcLeakLocal;
    Core::SitelessHwResource rsrcLeakThrough;
    Core::SitelessHwResource rsrcContHvLocal;
    Core::SitelessHwResource rsrcContHvThrough;
    Core::SitelessHwResource rsrcLeakHvLocal;
    Core::SitelessHwResource rsrcLeakHvThrough;
    Core::SitelessHwResource unusedPd1Resource;  // just used for PD1
    Core::SitelessHwResource rsrcHvCont;
    Core::SitelessHwResource rsrcHvLeak;
  };

  double const PD_CONNECT_DELAY_SETTLING = 1.0e-3;

  // Triggers
  class PD_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    PD_PR_TRIGGER_CONNECT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    virtual bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    virtual void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
    void setPrMeasTrigStateStart(PD_PR_TRIGGER_STATE *PrMeasTrigStateStart)
    {
      prMeasTrigStateStart = PrMeasTrigStateStart;
    }
    void setPrMeasTrigStateStep(PD_PR_TRIGGER_STATE *PrMeasTrigStateStep)
    {
      prMeasTrigStateStep = PrMeasTrigStateStep;
    }
    void setPrMeasTrigSyncRefStart(PD_PR_TRIGGER_SYNCREF *PrMeasTrigSyncRefStart)
    {
      prMeasTrigSyncRefStart = PrMeasTrigSyncRefStart;
    }
    void setPrMeasTrigSyncRefStep(PD_PR_TRIGGER_SYNCREF *PrMeasTrigSyncRefStep)
    {
      prMeasTrigSyncRefStep = PrMeasTrigSyncRefStep;
    }
    void setPrMeasTrigSyncLineStart(PD_PR_INT_PM1D *PrMeasTrigSyncLineStart)
    {
      prMeasTrigSyncLineStart = PrMeasTrigSyncLineStart;
    }
    void setPrMeasTrigSyncLineStep(PD_PR_INT_PM1D *PrMeasTrigSyncLineStep)
    {
      prMeasTrigSyncLineStep = PrMeasTrigSyncLineStep;
    }
    void setIndexerBoard(UTL_PROPERTY_PINBASE_INDEXER const *IndexerBoard)
    {
      indexerBoard = IndexerBoard;
    }
  protected:
    PD_PR_TRIGGER_STATE *prMeasTrigStateStart;
    PD_PR_TRIGGER_STATE *prMeasTrigStateStep;
    PD_PR_TRIGGER_SYNCREF *prMeasTrigSyncRefStart;
    PD_PR_TRIGGER_SYNCREF *prMeasTrigSyncRefStep;
    PD_PR_INT_PM1D *prMeasTrigSyncLineStart;
    PD_PR_INT_PM1D *prMeasTrigSyncLineStep;
    UTL_PROPERTY_PINBASE_INDEXER const *indexerBoard;
  };

  class PD_PR_TRIGGER_SYNCREF : public UTL_PROPERTY_STRING_PM1D
  {
  public:
    PD_PR_TRIGGER_SYNCREF(int property_id, UTL_PROPERTY_DESCRIPTION description, int maxRsrcPerBucket, StringS init, UTL_PROPERTY_PINBASE_INDEXER const &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer()) :
      UTL_PROPERTY_STRING_PM1D(property_id, description, maxRsrcPerBucket, init, idxer) {
    }
  };
  class PD_PR_MEASURE_TRIGGER_DELAY : public PD_PR_FLOAT_PM1D
  {
  public:
    PD_PR_MEASURE_TRIGGER_DELAY(int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, double mini, double maxi, double init, UTL_PROPERTY_PINBASE_INDEXER const &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());

    void Write(utl_IPinML const &pins, FloatM1D const &value);
  };

  int const PD_SYNCLINE_INVALID = -1;
  int const PD_SYNCLINE_MIN = PD_SYNCLINE_INVALID;
  int const PD_SYNCLINE_MAX = 9;
  int const PD_SYNCLINE_DEF = PD_SYNCLINE_INVALID;
  double const PD_MEASURE_TRIGGER_DELAY_MIN = 0.0;
  double const PD_MEASURE_TRIGGER_DELAY_MAX = 81.91e-6;
  double const PD_MEASURE_TRIGGER_DELAY_DEF = PD_MEASURE_TRIGGER_DELAY_MIN;
  double const PD_MEASURE_TRIGGER_DELAY_LSB = 10.0e-9;

  // Force
  class PD_PR_FORCEV_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    PD_PR_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    virtual bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) { return true; }
    virtual void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) {}

    void setPrConnectSetup(PD_PR_CONNECT_SETUP * PrConnectSetup)
    {
      prConnectSetup = PrConnectSetup;
    }

  protected:
    PD_PR_CONNECT_SETUP *prConnectSetup;
  };
  typedef UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE> PD_PR_FORCE_TYPE;

  // Measure
  class PD_PR_MEASURE_INITIALIZE : public UTL_PROPERTY_INT_PINML
  {
  public:
    PD_PR_MEASURE_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    void Write(utl_IPinML const &pins, int const &value);
    void setPrMeasTrigDelay(PD_PR_MEASURE_TRIGGER_DELAY *PrMeasTrigDelay)
    {
      prMeasTrigDelay = PrMeasTrigDelay;
    }
    void setPrMeasureInvalid(UTL_PROPERTY_FLOAT_PM1D *PrMeasureInvalid)
    {
      prMeasureInvalid = PrMeasureInvalid;
    }
    void setPrMeasureMode(PD_PR_MEASURE_MODE *PrMeasureMode)
    {
      prMeasureMode = PrMeasureMode;
    }
    void setPrMeasureType(PD_PR_MEASURE_TYPE *PrMeasureType)
    {
      prMeasureType = PrMeasureType;
    }
    void setPrMeasureAvgCount(PD_PR_UNSIGNED_PM1D *PrMeasureAvgCount)
    {
      prMeasureAvgCount = PrMeasureAvgCount;
    }
    void setPrMeasureSamples(PD_PR_UNSIGNED_PM1D *PrMeasureSamples)
    {
      prMeasureSamples = PrMeasureSamples;
    }
    void setPrMeasureSamplePeriod(PD_PR_FLOAT_PM1D *PrMeasureSamplePeriod)
    {
      prMeasureSamplePeriod = PrMeasureSamplePeriod;
    }
    void setPrMeasureMinDelay(PD_PR_FLOAT_PM1D *PrMeasureMinDelay)
    {
      prMeasureMinDelay = PrMeasureMinDelay;
    }

    void setIndexerBoard(UTL_PROPERTY_PINBASE_INDEXER const *IndexerBoard)
    {
      indexerBoard = IndexerBoard;
    }

  protected:
    PD_PR_MEASURE_TRIGGER_DELAY *prMeasTrigDelay;
    UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid;
    PD_PR_CONNECT_SETUP *prConnectSetup;
    PD_PR_MEASURE_MODE *prMeasureMode;
    PD_PR_MEASURE_TYPE *prMeasureType;
    PD_PR_UNSIGNED_PM1D *prMeasureAvgCount;
    PD_PR_UNSIGNED_PM1D *prMeasureSamples;
    PD_PR_FLOAT_PM1D *prMeasureSamplePeriod;
    PD_PR_FLOAT_PM1D *prMeasureMinDelay;
    UTL_PROPERTY_PINBASE_INDEXER const *indexerBoard;
  };

  class PD_PR_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    PD_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
    void setPrConnectSetup(PD_PR_CONNECT_SETUP * PrConnectSetup)
    {
      prConnectSetup = PrConnectSetup;
    }
    void setPrMeasTrigStateStart(PD_PR_TRIGGER_STATE *PrMeasTrigStateStart)
    {
      prMeasTrigStateStart = PrMeasTrigStateStart;
    }
    void setPrMeasTrigStateStep(PD_PR_TRIGGER_STATE *PrMeasTrigStateStep)
    {
      prMeasTrigStateStep = PrMeasTrigStateStep;
    }
    void setPrMeasureMode(PD_PR_MEASURE_MODE *PrMeasureMode)
    {
      prMeasureMode = PrMeasureMode;
    }
    void setPrMeasureType(PD_PR_MEASURE_TYPE *PrMeasureType)
    {
      prMeasureType = PrMeasureType;
    }
    void setPrMeasureAvgCount(PD_PR_UNSIGNED_PM1D *PrMeasureAvgCount)
    {
      prMeasureAvgCount = PrMeasureAvgCount;
    }
    void setPrMeasureSamples(PD_PR_UNSIGNED_PM1D *PrMeasureSamples)
    {
      prMeasureSamples = PrMeasureSamples;
    }
    void setPrMeasureMinDelay(PD_PR_FLOAT_PM1D *PrMeasureMinDelay)
    {
      prMeasureMinDelay = PrMeasureMinDelay;
    }
    void setPrMeasureSamplePeriod(PD_PR_FLOAT_PM1D *PrMeasureSamplePeriod)
    {
      prMeasureSamplePeriod = PrMeasureSamplePeriod;
    }
    void setPrTimeout(PD_PR_TIMEOUT *PrTimeout)
    {
      prTimeout = PrTimeout;
    }
    void setIndexerBoard(UTL_PROPERTY_PINBASE_INDEXER const *IndexerBoard)
    {
      indexerBoard = IndexerBoard;
    }

  protected:
    void measureVSequential(Core::SegmentRsrcIter &segItr, utl_IPinML &segPins, unsigned const samples, VI_MEASURE_MODE measMode, double const measureMinDelay, Core::Resource &rsrcStatusSwitch, const bool isLeakage);
    void writeSamples(utl_IPinML const &pins, UnsignedM1D const &samples);
    void writePeriod(utl_IPinML const &pins, FloatM1D const &delay, FloatM1D const &minDelay);
    void writeSamplesAverageCount(utl_IPinML const &pins, UnsignedM1D const &samplesAverageCount);
    virtual void writeMeasVRange(utl_IPinML const &pins, FloatM1D const &vrange) {}

    PD_PR_CONNECT_SETUP *prConnectSetup;
    PD_PR_TRIGGER_STATE *prMeasTrigStateStart;
    PD_PR_TRIGGER_STATE *prMeasTrigStateStep;
    PD_PR_MEASURE_MODE *prMeasureMode;
    PD_PR_MEASURE_TYPE *prMeasureType;
    PD_PR_UNSIGNED_PM1D *prMeasureAvgCount;
    PD_PR_UNSIGNED_PM1D *prMeasureSamples;
    PD_PR_FLOAT_PM1D *prMeasureSamplePeriod;
    PD_PR_FLOAT_PM1D *prMeasureMinDelay;
    PD_PR_TIMEOUT *prTimeout;
    UTL_PROPERTY_PINBASE_INDEXER const *indexerBoard;
  };

  class PD_PR_MEASURE_CLEAR : public UTL_PROPERTY_INT_PINML
  {
  public:
    PD_PR_MEASURE_CLEAR(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {
    }

    void Write(utl_IPinML const &pins, int const &value);
  };

  class PD_PR_READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    PD_PR_READ_MEASURE_AVERAGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket) :
      UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxRsrcPerBucket, 0.0)
    {
      prMeasTrigStateStep = 0;
      prMeasureType = 0;
      prMeasureInvalid = 0;
      prMeasureAvgCount = 0;
      prMeasureSamples = 0;
      prTimeout = 0;
      indexerBoard = 0;
      prVMeasureRange = 0;
    }

    void Read(utl_IPinML const &pins, FloatM1D &value);

    void setPrMeasTrigStateStep(PD_PR_TRIGGER_STATE *PrMeasTrigStateStep)
    {
      prMeasTrigStateStep = PrMeasTrigStateStep;
    }
    void setPrMeasureInvalid(UTL_PROPERTY_FLOAT_PM1D *PrMeasureInvalid)
    {
      prMeasureInvalid = PrMeasureInvalid;
    }
    void setPrMeasureAvgCount(PD_PR_UNSIGNED_PM1D *PrMeasureAvgCount)
    {
      prMeasureAvgCount = PrMeasureAvgCount;
    }
    void setPrMeasureSamples(PD_PR_UNSIGNED_PM1D *PrMeasureSamples)
    {
      prMeasureSamples = PrMeasureSamples;
    }
    void setPrMeasureType(PD_PR_MEASURE_TYPE *PrMeasureType)
    {
      prMeasureType = PrMeasureType;
    }
    void setPrMeasureMinDelay(PD_PR_FLOAT_PM1D *PrMeasureMinDelay)
    {
      prMeasureMinDelay = PrMeasureMinDelay;
    }
    void setPrTimeout(PD_PR_TIMEOUT *PrTimeout)
    {
      prTimeout = PrTimeout;
    }
    void setIndexerBoard(UTL_PROPERTY_PINBASE_INDEXER const *IndexerBoard)
    {
      indexerBoard = IndexerBoard;
    }
    void setPrVMeasureRange(UTL_PROPERTY_FLOAT_PM1D *PrVMeasureRange)
    {
      prVMeasureRange = PrVMeasureRange;
    }

  protected:
    virtual double getVmeasValOffset(double vmeasRange) { return 0.0; }

    PD_PR_TRIGGER_STATE *prMeasTrigStateStep;
    UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid;
    PD_PR_UNSIGNED_PM1D *prMeasureAvgCount;
    PD_PR_UNSIGNED_PM1D *prMeasureSamples;
    PD_PR_MEASURE_TYPE *prMeasureType;
    PD_PR_FLOAT_PM1D *prMeasureMinDelay;
    PD_PR_TIMEOUT *prTimeout;

    UTL_PROPERTY_PINBASE_INDEXER const *indexerBoard;
    UTL_PROPERTY_FLOAT_PM1D *prVMeasureRange;
  };

  double const PD_VRANGE_10V = 10.0;
  double const PD_VRANGE_20V = 20.0;

  class PD_PR_READ_MEASURE_SAMPLES: public UTL_PROPERTY_FLOAT_PM2D
  {
  public:
    PD_PR_READ_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_FLOAT_PM2D(propertyId, usageFlags)
    {
      prMeasTrigStateStep = 0;
      prMeasureType = 0;
      prMeasureInvalid = 0;
      prMeasureAvgCount = 0;
      prMeasureSamples = 0;
      prTimeout = 0;
      indexerBoard = 0;
      prVMeasureRange = 0;
    }

    void Read(utl_IPinML const &pins, FloatM2D &value);

    void setPrMeasTrigStateStep(PD_PR_TRIGGER_STATE *PrMeasTrigStateStep)
    {
      prMeasTrigStateStep = PrMeasTrigStateStep;
    }

    void setPrMeasureInvalid(UTL_PROPERTY_FLOAT_PM1D *PrMeasureInvalid)
    {
      prMeasureInvalid = PrMeasureInvalid;
    }
    void setPrMeasureAvgCount(PD_PR_UNSIGNED_PM1D *PrMeasureAvgCount)
    {
      prMeasureAvgCount = PrMeasureAvgCount;
    }
    void setPrMeasureSamples(PD_PR_UNSIGNED_PM1D *PrMeasureSamples)
    {
      prMeasureSamples = PrMeasureSamples;
    }
    void setPrMeasureType(PD_PR_MEASURE_TYPE *PrMeasureType)
    {
      prMeasureType = PrMeasureType;
    }
    void setPrTimeout(PD_PR_TIMEOUT *PrTimeout)
    {
      prTimeout = PrTimeout;
    }
    void setIndexerBoard(UTL_PROPERTY_PINBASE_INDEXER const *IndexerBoard)
    {
      indexerBoard = IndexerBoard;
    }
    void setPrVMeasureRange(UTL_PROPERTY_FLOAT_PM1D * PrVMeasureRange)
    {
      prVMeasureRange = PrVMeasureRange;
    }
    void setPrMeasureMinDelay(PD_PR_FLOAT_PM1D *PrMeasureMinDelay)
    {
      prMeasureMinDelay = PrMeasureMinDelay;
    }
  protected:
    virtual double getVmeasValOffset(double vmeasRange) { return 0.0; }

    PD_PR_TRIGGER_STATE *prMeasTrigStateStep;
    UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid;
    PD_PR_UNSIGNED_PM1D *prMeasureAvgCount;
    PD_PR_UNSIGNED_PM1D *prMeasureSamples;
    PD_PR_MEASURE_TYPE *prMeasureType;
    PD_PR_FLOAT_PM1D *prMeasureMinDelay;
    PD_PR_TIMEOUT *prTimeout;
    UTL_PROPERTY_PINBASE_INDEXER const *indexerBoard;
    UTL_PROPERTY_FLOAT_PM1D *prVMeasureRange;
  };

  class PD_PR_READ_MEASURE_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
  {
  public:
    PD_PR_READ_MEASURE_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket) :
      UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxRsrcPerBucket, 0) {
    }

    void Read(utl_IPinML const &pins, UnsignedM1D &value);
  };

  double const PD_MEASURE_INVALID_DEF = UTL_FAIL_VALUE;
  unsigned int const PD_MEASURE_SAMPLES_AVGCOUNT_MIN = 1;
  unsigned int const PD_MEASURE_SAMPLES_AVGCOUNT_MAX = 128;
  unsigned int const PD_MEASURE_SAMPLES_AVGCOUNT_DEF = PD_MEASURE_SAMPLES_AVGCOUNT_MIN;
  unsigned int const PD_MEASURE_SAMPLES_MIN = 1;
  unsigned int const PD_MEASURE_SAMPLES_MAX = 131072; // 1024; // external memory increase to 128K
  unsigned int const PD_MEASURE_SAMPLES_DEF = PD_MEASURE_SAMPLES_MIN;
  unsigned int const SAMPLE_INT_VAL_DEF(819); // NOTE That for 160 channel mode it will be 412
                                              // and 320 channel mode, it will be 819 = 8.19us instead of 8.16us 
                                              // , not the same as hw default SAMPLE_INT_VAL_RESET of 10us
  unsigned int const SAMPLE_INT_VAL_DEF_160CHANNEL_MODE(412);
  double const PD_MEASURE_SAMPLE_PERIOD_LSB = 10.0e-9;
  double const PD_MEASURE_SAMPLE_PERIOD_MIN = convertInt2Double(SAMPLE_INT_VAL_DEF_160CHANNEL_MODE, PD_MEASURE_SAMPLE_PERIOD_LSB);
  double const PD_MEASURE_SAMPLE_PERIOD_320_CHANNELS_MIN = convertInt2Double(SAMPLE_INT_VAL_DEF, PD_MEASURE_SAMPLE_PERIOD_LSB);
  double const PD_MEASURE_SAMPLE_PERIOD_MAX = 128.0e-6;
  double const PD_MEASURE_SAMPLE_PERIOD_DEF = PD_MEASURE_SAMPLE_PERIOD_320_CHANNELS_MIN;
  double const PD_MEASURE_SAMPLE_LSB = 10.24 / 32768.0; // 10V range
  double const PD_MEASURE_MIN_DELAY_MIN = 4.12e-6;
  double const PD_MEASURE_MIN_DELAY_MAX = 8.19e-6;
  double const PD_MEASURE_MIN_DELAY_DEF = PD_MEASURE_MIN_DELAY_MAX;

  class PD_PR_MEASURE_DELAY: public PD_PR_FLOAT_PM1D
  {
  public:

      PD_PR_MEASURE_DELAY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, double mini, double maxi, double init, UTL_PROPERTY_PINBASE_INDEXER const &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
      void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
      void setPrMeasureMinDelay(PD_PR_FLOAT_PM1D *PrMeasureMinDelay)
      {
        prMeasureMinDelay = PrMeasureMinDelay;
      }
  protected:
      PD_PR_FLOAT_PM1D *prMeasureMinDelay;
  };


  // Miscellaneous Instructions
  class PD_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
  {
  public:
    PD_PR_TIMEOUT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, double mini, double maxi, double init) :
      UTL_PROPERTY_FLOAT_S(propertyId, usageFlags, init),
      _min(mini), _max(maxi) {
    }
    void GetConstraints(double &mini, double &maxi) const {
      mini = _min; maxi = _max; }

  private:
    double _min, _max;
  };

  class PD_PR_WAIT: public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    PD_PR_WAIT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket) :
      UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxRsrcPerBucket, false)
    {
      prTimeout = 0;
    }

    void Read(utl_IPinML const &pins, BoolM1D &value);
    void setPrTimeout(PD_PR_TIMEOUT *PrTimeout)
    {
      prTimeout = PrTimeout;
    }

  protected:
    PD_PR_TIMEOUT *prTimeout;
  };

  class PD_PR_ALARM_STATUS: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    PD_PR_ALARM_STATUS(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {
    }

    void Read(utl_IPinML const &pins,  UTL_GENERIC_STRUCT& value);
  };

  class PD_PR_READ_OUTPUT_RESISTANCE: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    PD_PR_READ_OUTPUT_RESISTANCE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket) :
      UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxRsrcPerBucket, 0.0)
    {
      prSourceType = 0;
    }

    void Read(utl_IPinML const &pins, FloatM1D &value);
    void setPrSourceType(PD_PR_SOURCE_TYPE *PrSourceType)
    {
      prSourceType = PrSourceType;
    }

  protected:
    PD_PR_SOURCE_TYPE *prSourceType;
  };

  // PDPinIndexer depends on load/SourceType of the pin
  class PDLoadIndexer : public PDPinIndexer {
  public:
    PDLoadIndexer(Core::InstrumentTypeInfo const &tInfo, PD_PR_SOURCE_TYPE const &prLoad): PDPinIndexer(tInfo, PD::LOAD_MAX), prLoad(prLoad) {}
    ~PDLoadIndexer() {}

    int GetPinInstance(utl_PinSRec const &pinSRec) const {
      VI_SOURCE_TYPE const sourceType(prLoad.GetCache(prLoad.GetIndexer().GetPinInstance(pinSRec)));
      int inst(PDPinIndexer::GetPinInstance(pinSRec) + (sourceType - VI_SOURCE_LOAD_CONTINUITY));
      //std::cout<<"PDLoadIndexer::GetPinInstance sourceType["<<loadIdxer.GetPinInstance(pinSRec)<<"]="<<((sourceType==VI_SOURCE_LOAD_CONTINUITY)? "CONT " :"LEAK ")<< inst<<std::endl;
      return inst;
    }

  private:
    PD_PR_SOURCE_TYPE const &prLoad;

    PDLoadIndexer(PDLoadIndexer const &) = delete;
    PDLoadIndexer &operator=(PDLoadIndexer const &) = delete;
  };

  double const PD_TIMEOUT_MIN = 0.0;
  double const PD_TIMEOUT_MAX = 120.0; // no max, comply with all other idrivers
  double const PD_TIMEOUT_DEF = 1.0; // default 1s in UTL
  unsigned const HALF_VI_CHANNELS_PER_BOARD_PD1 = 160;
  unsigned const ADC_320_CHANNEL_MODE = 0;  
  unsigned const ADC_240_CHANNEL_MODE = 1;
  unsigned const ADC_160_CHANNEL_MODE = 2;
  unsigned const ADC_80_CHANNEL_MODE  = 3;
  unsigned const ADC_CFG_HIGH_SAMPLE_RATE_VAL = 0x140000;
  unsigned const ADC_CFG_LOW_SAMPLE_RATE_VAL  = 0x1C0000;
  unsigned const DEFAULT_SAMPLE_INT_VAL       = 0x1000;
} // namespace

