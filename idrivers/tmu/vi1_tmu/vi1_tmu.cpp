///////////////////////////////////////////////////////
// TMU driver for VI1 on Diamondx (Based on VIS16 TMU driver)
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include <cmath>
#include <algorithm>
#include <math.h>
#include <sys/time.h>
#include "UTLDMDHelpers.h" // #include <UnisonDriver.h>
#include "Tester.h"
#include "vi1_tmu.h"
#include "VIS16.h"
//#include "XDB/Phoenix/derived/registers/PHX_VI1.h"
#include "config/phx_vi1/VI1Globals.h"
#include "config/phx_vi1/VI1_MatrixDefines.h"
#include "target_name.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;

#define CYCLE_SLEEP    1.0e-7
#define DEBUG_FLAG false

#if DEBUG_FLAG
#include "utl_PinML.h"
#endif

//#define VI1TMU_DEBUG_IDXER
#ifdef VI1TMU_DEBUG_IDXER
#include <iomanip>
#endif

//#define RANGE( value ) ( value ) * 0.87
//#define MAX_LEVEL( range ) ( range ) * 1.149
#define MIN_GATE_TIME  40e-9
#define MAX_GATE_TIME  42
#define MIN_EXPECTED_FREQ  0.0238
#define MAX_EXPECTED_FREQ  25e+6
#define MIN_RESOLUTION  100e-9

namespace {
  char const IU_NAME[] = "vi1_tmu";
  UTL_PROPERTY_MANAGER *propMgr = NULL;
  UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  csc::teInstrumentType const DMD_TYPE = csc::keInstrumentType_VIS16;

  int const VI1_SYNCLINE_MIN(0);
  int const VI1_SYNCLINE_MAX(7);
  int const VI1_SYNCLINE_DEF(VI1_SYNCLINE_MIN);

  const double TIME_DELAY_DFLT( 0.0 );
  const double VOH_DFLT( 0.0 );
  const double VOL_DFLT( 0.0 );
  const double VRANGE_20V_LIMIT( VIS16_VFORCE_RANGE_20V - VIS16_DATA_TOLERANCE );
  const double IRANGE_100mA_LIMIT( VIS16_IRANGE_100MA - VIS16_DATA_TOLERANCE );
  const double IOH_DFLT( 313.0e-6 );
  const double IOL_DFLT( 313.0e-6 );
  
  bool g_isBusSeqSupported(true);
  bool g_bAtomic(false);    // Flag for determining nature of Read measure method
  FloatM1D  g_aResults;     // Measurement results

  enum LEVEL_STATE
  {
    SL_VOH = 1,
    SL_VOL = 2,
    SL_IOH = 4,
    SL_IOL = 8,
    SL_VOH_CLEAR = ~SL_VOH,
    SL_VOL_CLEAR = ~SL_VOL,
    SL_IOH_CLEAR = ~SL_IOH,
    SL_IOL_CLEAR = ~SL_IOL
  };

  double getGangMultiplier(utl_PinSRec const &psrec) {
    return (psrec.GetBoardChannel() >= Phoenix::VI1_MatrixDefines::ChanSize) ? 2 : 1; // (vis16::GangCount[psrec.GetBoardChannel()])
  }

  // support ganging: thus register as UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS
  class VI1_TMU_PR_I : public UTL_PROPERTY_FLOAT_MUX_PM1D {
  public:
    VI1_TMU_PR_I(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, double init, unsigned muxPathsNum) :
      UTL_PROPERTY_FLOAT_MUX_PM1D(propertyId, usageFlags, maxResourcesPerBucket, init, muxPathsNum) {
    }

    void GetConstraints(utl_IPinML const &pins, UTL::FloatM1D &mini, UTL::FloatM1D &maxi) const {
      utl_IPinMLIter pinItr;
      utl_IRWFloatM1DIter minItr(mini, pinItr);
      utl_IRWFloatM1DIter maxItr(maxi, pinItr);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        double const maxI(VIS16_IRANGE_300MA * getGangMultiplier(*pinItr));
        *minItr = -maxI;
        *maxItr = maxI;
      }
    }
    // TODO how to implement? for now non gang
    void GetConstraints(int hwType, double &mini, double &maxi) const { mini = -VIS16_IRANGE_300MA; maxi = VIS16_IRANGE_300MA; }
  };
  // set isGang to true to return the ganged constraints and store and initialize ganged values (constraints and values are adjusted by the property)
  // isGang true is valid only with UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS
  // warning: caller is responsible to adjust value with gang when calling SetCache(int instance, ...)
  template<typename TBase, typename TValue>
  class VI1_PR_NUM_MUX_PM1D : public TBase
  {
  protected:
    static const UTL::SV_TYPE ITER_SVTYPE = TValue::TYPE;
    typedef typename TBase::TFund TFund;

  public:
    VI1_PR_NUM_MUX_PM1D(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, TFund mini, TFund maxi, TFund init, unsigned muxPathsNum, bool isGang = false) :
      TBase(propertyId, usageFlags, maxRsrcPerBucket, init, muxPathsNum),
      _min(mini), _max(maxi), isGang(isGang) {
      if (isGang && !(usageFlags & UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS))
        COSMOS_THROW(Cosmos::RuntimeError, static_cast<char const *>(this->GetName()), "isGang true is valid only with usageFlags containing UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS");
    }
    virtual ~VI1_PR_NUM_MUX_PM1D() {}

    // cannot be called with isGang true
    void GetConstraints(TFund &mini, TFund &maxi) const {
      mini = _min; maxi = _max;
    }

    virtual void GetConstraints(utl_IPinML const &pins, TValue &mini, TValue &maxi) const {
      if (!isGang) {
        mini = _min;
        maxi = _max;
      }
      else {
        utl_IPinMLIter pinItr;
        utl_IRWDataM1DIter<ITER_SVTYPE> minItr(mini, pinItr);
        utl_IRWDataM1DIter<ITER_SVTYPE> maxItr(maxi, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
          TFund const gangMultiplier(getGangMultiplier(*pinItr));
          *minItr = _min * gangMultiplier;
          *maxItr = _max * gangMultiplier;
        }
      }
    }

    virtual void GetConstraints(int hwType, TFund &mini, TFund &maxi) const {
      // TODO how to implement?
      TFund const gangMultiplier((isGang) ? 2 /*max gang rsrc*/ : 1);
      mini = _min * gangMultiplier;
      maxi = _max * gangMultiplier;
    }

    virtual void InitializeCache(int const instance = -1) {
      TBase::InitializeCache(instance); // init to init value
      if (this->HasCache()) {
        if (isGang) { // adjust with gang multiplier
          TFund const init(this->GetInitValue());
          if (instance == -1) { // if entire cache
            // TODO
          }
          else // if single instance (1-based)
            COSMOS_THROW(Cosmos::RuntimeError, static_cast<char const *>(this->GetName()), "InitializeCache(instance != -1) is not supported");
        }
      }
    }

    // warning: caller is responsible to adjust value with gang when calling SetCache(int instance, ...)
    using TBase::SetCache;

    // overwrite SetCache(utl_IPinML, ...) to adjust with gang multiplier
    virtual void SetCache(utl_IPinML const &pins, TValue const &value) {
      if (this->HasCache()) {
        utl_IPinMLIter pinItr;
        utl_IRDataM1DIter<ITER_SVTYPE> valItr(const_cast<TValue &>(value), pinItr);
        for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
          TFund const gangMultiplier(getGangMultiplier(*pinItr));
          SetCache((*pinItr).GetInstance(), (*valItr) * gangMultiplier);
        }
      }
    }

  protected:
    bool const isGang;

  private:
    TFund _min, _max;
  };
  typedef VI1_PR_NUM_MUX_PM1D<UTL_PROPERTY_FLOAT_MUX_PM1D, FloatM1D> VI1_PR_FLOAT_MUX_PM1D;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Connect
//
class VI1_TMU_PR_RANGE_VMAX : public UTL_PROPERTY_FLOAT_MUX_PM1D {
public:
  VI1_TMU_PR_RANGE_VMAX (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxResourcesPerBucket, VIS16_VFORCE_RANGE_2V, muxPathsNum) {}
  void GetConstraints (double& min, double& max) const { min = VIS16_VFORCE_MIN; max = VIS16_VFORCE_MAX; }
};

class VI1_TMU_PR_RANGE_VMIN : public UTL_PROPERTY_FLOAT_MUX_PM1D {
public:
  VI1_TMU_PR_RANGE_VMIN (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxResourcesPerBucket, -VIS16_VFORCE_RANGE_2V, muxPathsNum) {}
  void GetConstraints (double& min, double& max) const { min = VIS16_VFORCE_MIN; max = VIS16_VFORCE_MAX; }
};

class VI1_TMU_PR_LEVEL_STATE : public UTL_PROPERTY_INT_MUX_PM1D {
public:
  VI1_TMU_PR_LEVEL_STATE (int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_INT_MUX_PM1D (propertyId, usageFlags, maxResourcesPerBucket, 0, muxPathsNum) {}
};

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Levels
//
class VI1_TMU_PR_VOH : public UTL_PROPERTY_FLOAT_MUX_PM1D {
public:
  VI1_TMU_PR_VOH (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxResourcesPerBucket, VOH_DFLT, muxPathsNum) {}
  void GetConstraints (double& min, double& max) const { min = VIS16_VFORCE_MIN; max = VIS16_VFORCE_MAX; }
};

class VI1_TMU_PR_VOL : public UTL_PROPERTY_FLOAT_MUX_PM1D {
public:
  VI1_TMU_PR_VOL (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxResourcesPerBucket, VOL_DFLT, muxPathsNum) {}
  void GetConstraints (double& min, double& max) const { min = VIS16_VFORCE_MIN; max = VIS16_VFORCE_MAX; }
};

// support ganging: thus register as UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS
class VI1_TMU_PR_IO : public UTL_PROPERTY_FLOAT_MUX_PM1D {
public:
  VI1_TMU_PR_IO (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, double init, unsigned muxPathsNum)
    : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxResourcesPerBucket, init, muxPathsNum) {}

  void GetConstraints(utl_IPinML const &pins, UTL::FloatM1D &mini, UTL::FloatM1D &maxi) const {
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter minItr(mini, pinItr);
    utl_IRWFloatM1DIter maxItr(maxi, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      double const maxI(VIS16_IRANGE_300MA * getGangMultiplier(*pinItr));
      *minItr = -maxI;
      *maxItr = maxI;
    }
  }
  // TODO how to implement? for now non gang
  void GetConstraints(int hwType, double& min, double& max) const { min = - VIS16_IRANGE_300MA; max = VIS16_IRANGE_300MA; }
};

class VI1_TMU_PR_TEST_STATE : public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TM_RESULT> {
public:
  VI1_TMU_PR_TEST_STATE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TM_RESULT> (propertyId, usageFlags, maxResourcesPerBucket, UTL::TM_PASS, muxPathsNum)
  {
    AddConstraint( UTL::TM_PASS );
    AddConstraint( UTL::TM_FAIL );
  }
};

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Triggers
//

class VI1_TMU_PR_TRIGGER_TYPE : public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_TRIGGER_TYPE> {
public:
  VI1_TMU_PR_TRIGGER_TYPE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_TRIGGER_TYPE> (propertyId, usageFlags, maxResourcesPerBucket, UTL::TMU_TRIGGER_IMMEDIATE, muxPathsNum)
  {
    AddConstraint( UTL::TMU_TRIGGER_IMMEDIATE );
    AddConstraint( UTL::TMU_TRIGGER_ON_SYNCREF );
  }
};

class VI1_TMU_PR_TRIGGER_EDGE : public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_EDGE_TYPE> {
public:
  VI1_TMU_PR_TRIGGER_EDGE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_EDGE_TYPE> (propertyId, usageFlags, maxResourcesPerBucket, UTL::TMU_RISING_EDGE, muxPathsNum)
  {
    AddConstraint( UTL::TMU_RISING_EDGE );
    AddConstraint( UTL::TMU_FALLING_EDGE );
  }
};

class VI1_TMU_PR_TRIGGER_SYNC : public UTL_PROPERTY_STRING_MUX_PM1D {
public:
  VI1_TMU_PR_TRIGGER_SYNC (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum) 
    : UTL_PROPERTY_STRING_MUX_PM1D (propertyId, usageFlags, maxResourcesPerBucket, "", muxPathsNum) {}   
};

class VI1_TMU_PR_TRIGGER_SYNC_LINE : public UTL_PROPERTY_INT_MUX_PM1D {
public:
  VI1_TMU_PR_TRIGGER_SYNC_LINE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_INT_MUX_PM1D (propertyId, usageFlags, maxResourcesPerBucket, VI1_SYNCLINE_DEF, muxPathsNum) {}
  void GetConstraints (int& min, int& max) const { min = VI1_SYNCLINE_MIN; max = VI1_SYNCLINE_MAX; }
};

class VI1_TMU_PR_TRIGGER_TIME_DELAY : public UTL_PROPERTY_FLOAT_MUX_PM1D {
public:
  VI1_TMU_PR_TRIGGER_TIME_DELAY (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxResourcesPerBucket, TIME_DELAY_DFLT, muxPathsNum) {}
  void GetConstraints (double& min, double& max) const { min = 0.0; max = 120.0; }
};

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Measure
//

//--------------------------            Invalid Measure Value                    --------------------

class VI1_TMU_PR_INVALID_MEASURE_VALUE : public UTL_PROPERTY_FLOAT_MUX_PM1D {
public:
  VI1_TMU_PR_INVALID_MEASURE_VALUE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_FLOAT_MUX_PM1D(propertyId, usageFlags, maxResourcesPerBucket, UTL_FAIL_VALUE, muxPathsNum) {}
  void GetConstraints (double& min, double& max) const { min = -DBL_MAX; max = DBL_MAX; }
};

//-------------------------------            Measure Type                  --------------------------

class VI1_TMU_PR_MEASURE_TYPE : public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_MEASURE_TYPE> {
public:
  VI1_TMU_PR_MEASURE_TYPE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_MEASURE_TYPE> (propertyId, usageFlags, maxResourcesPerBucket, UTL::TMU_MEASURE_RISE_TIME, muxPathsNum)
  {
    AddConstraint( UTL::TMU_MEASURE_FREQUENCY );
    AddConstraint( UTL::TMU_MEASURE_PERIOD );
    AddConstraint( UTL::TMU_MEASURE_RISE_TIME );
    AddConstraint( UTL::TMU_MEASURE_FALL_TIME );
    AddConstraint( UTL::TMU_MEASURE_PULSE_WIDTH );
    AddConstraint( UTL::TMU_MEASURE_FREQUENCY_COUNTER );
  }
};

//-------------------------------            Measure Mode                  --------------------------

class VI1_TMU_PR_MEASURE_MODE : public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_MEASURE_MODE> {
public:
  VI1_TMU_PR_MEASURE_MODE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_MEASURE_MODE> (propertyId, usageFlags, maxResourcesPerBucket, UTL::TMU_MEASURE_VOLTAGE, muxPathsNum)
  {
    AddConstraint(UTL::TMU_MEASURE_VOLTAGE);
    AddConstraint(UTL::TMU_MEASURE_CURRENT);
  }
};

//-------------------------            Start / Stop Comparator                  ---------------------

class VI1_TMU_PR_START_COMPARATOR : public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_COMPARATOR> {
public:
  VI1_TMU_PR_START_COMPARATOR (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_COMPARATOR> (propertyId, usageFlags, maxResourcesPerBucket, UTL::TMU_CMP_LOW, muxPathsNum)
  {
    AddConstraint(UTL::TMU_CMP_LOW);
    AddConstraint(UTL::TMU_CMP_HIGH);
  }
};

class VI1_TMU_PR_STOP_COMPARATOR : public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_COMPARATOR> {
public:
  VI1_TMU_PR_STOP_COMPARATOR (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_COMPARATOR> (propertyId, usageFlags, maxResourcesPerBucket, UTL::TMU_CMP_HIGH, muxPathsNum)
  {
    AddConstraint(UTL::TMU_CMP_LOW);
    AddConstraint(UTL::TMU_CMP_HIGH);
  }
};

//----------------------------            Start / Stop Edge                  -----------------------

class VI1_TMU_PR_START_EDGE : public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_EDGE_TYPE> {
public:
  VI1_TMU_PR_START_EDGE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_EDGE_TYPE> (propertyId, usageFlags, maxResourcesPerBucket, UTL::TMU_RISING_EDGE, muxPathsNum)
  {
    AddConstraint(UTL::TMU_RISING_EDGE);
    AddConstraint(UTL::TMU_FALLING_EDGE);
  }
};

class VI1_TMU_PR_STOP_EDGE : public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_EDGE_TYPE> {
public:
  VI1_TMU_PR_STOP_EDGE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_EDGE_TYPE> (propertyId, usageFlags, maxResourcesPerBucket, UTL::TMU_RISING_EDGE, muxPathsNum)
  {
    AddConstraint(UTL::TMU_RISING_EDGE);
    AddConstraint(UTL::TMU_FALLING_EDGE);
  }
};

//----------------------------            Trigger Mode                   -----------------------

class VI1_TMU_PR_MEASURE_TRIGGER_MODE : public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_TRIGGER_MODE> {
public:
  VI1_TMU_PR_MEASURE_TRIGGER_MODE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_TRIGGER_MODE> (propertyId, usageFlags, maxResourcesPerBucket, UTL::TMU_TRIGGER_NOW, muxPathsNum)
  {
    AddConstraint(UTL::TMU_TRIGGER_NOW);
    //AddConstraint(UTL::TMU_TRIGGER_START);
  }
};

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Frequency measurement by count
//
class VI1_TMU_PR_DIGITAL_FREQ_COUNT : public UTL_PROPERTY_UNSIGNED_MUX_PM1D {
public:
  VI1_TMU_PR_DIGITAL_FREQ_COUNT (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_UNSIGNED_MUX_PM1D (propertyId, usageFlags, maxResourcesPerBucket, 1000, muxPathsNum) {}
  void GetConstraints (unsigned int & min, unsigned int & max) const { min = 0; max = 420000000; }

  void Read (const utl_IPinML& pins, UnsignedM1D& invalue)
  {
    utl_IPinMLIter piter;
    utl_IRWUnsignedM1DIter viter (invalue, piter);
    CSCInstrumentType *instrument = TMU_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
      return;
    }

    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites

    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      for (piter = pins.Begin( site ); !piter.End(); piter++) {
        csc::SignalID sigrefID( UTL_DMDGetSignalID( *piter ) );
        double frequency = instrument->tmsFcGetMeasData(sigrefID);
        double gateTime = instrument->tmsFcGetMeasPeriod(sigrefID);
        *viter = (int)(frequency * gateTime);
      }
    }
  }
};

class VI1_TMU_PR_READ_GATE_TIME : public UTL_PROPERTY_FLOAT_MUX_PM1D {
public:
  VI1_TMU_PR_READ_GATE_TIME (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxResourcesPerBucket, MIN_GATE_TIME, muxPathsNum) {}
  void GetConstraints (double& min, double& max) const { min = MIN_GATE_TIME; max = MAX_GATE_TIME; }

  void Read (const utl_IPinML& pins, FloatM1D& invalue)
  {
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (invalue, piter);
    CSCInstrumentType *instrument = TMU_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
      return;
    }

    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites

    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      for (piter = pins.Begin( site ); !piter.End(); piter++) {
        csc::SignalID sigrefID( UTL_DMDGetSignalID( *piter ) );
        *viter = instrument->tmsFcGetMeasPeriod(sigrefID);
      }
    }
  }
};

class VI1_TMU_PR_READ_RESOLUTION : public UTL_PROPERTY_FLOAT_MUX_PM1D {
public:
  VI1_TMU_PR_READ_RESOLUTION (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxResourcesPerBucket, 0.024, muxPathsNum) {}  // 1/6.7
  void GetConstraints (double& min, double& max) const { min = 0.024; max = 1.0e+7; }

  void Read (const utl_IPinML& pins, FloatM1D& invalue)
  {
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (invalue, piter);
    CSCInstrumentType *instrument = TMU_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
      return;
    }

    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites

    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      for (piter = pins.Begin( site ); !piter.End(); piter++) {
        csc::SignalID sigrefID( UTL_DMDGetSignalID( *piter ) );
        double gateTime = instrument->tmsFcGetMeasPeriod(sigrefID);
        *viter = 1 / gateTime;
      }
    }
  }
};

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Miscellaneous
//

//---------------------------                   Timeout                    ----------------------------

class VI1_TMU_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S {
public:
  VI1_TMU_PR_TIMEOUT (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_FLOAT_S (propertyId, usageFlags, 1.0) {}
  void GetConstraints (double& min, double& max) const { min = 0.0; max = 120.0; }
};

/////////////////////////////////////////////////////////////////////////////////////////////////////

// Connect
static VI1_TMU_PR_RANGE_VMAX*  Vi1TmuRangeVMax  = NULL;
static VI1_TMU_PR_RANGE_VMIN*  Vi1TmuRangeVMin  = NULL;
static VI1_TMU_PR_I*  Vi1TmuRangeIMax  = NULL;
static VI1_TMU_PR_I*  Vi1TmuRangeIMin  = NULL;
static VI1_TMU_PR_LEVEL_STATE* Vi1TmuLevelState = NULL;

// Levels
static VI1_TMU_PR_VOH* Vi1TmuVoh = NULL;
static VI1_TMU_PR_VOL* Vi1TmuVol = NULL;

static VI1_TMU_PR_I* Vi1TmuIoh = NULL;
static VI1_TMU_PR_I* Vi1TmuIol = NULL;

static VI1_TMU_PR_TEST_STATE* Vi1TmuTestState = NULL;

// Triggers
static VI1_TMU_PR_TRIGGER_TYPE*       Vi1TmuTriggerType  = NULL;
static VI1_TMU_PR_TRIGGER_EDGE*       Vi1TmuTriggerEdge  = NULL;
static VI1_TMU_PR_TRIGGER_SYNC*       Vi1TmuTriggerSync  = NULL;
static VI1_TMU_PR_TRIGGER_SYNC_LINE*  Vi1TmuTriggerSyncLine   = NULL;
static VI1_TMU_PR_TRIGGER_TIME_DELAY* Vi1TmuTriggerTimeDelay  = NULL;

//  Measure
static VI1_TMU_PR_INVALID_MEASURE_VALUE* Vi1TmuMeasureInvalid  = NULL;
static VI1_TMU_PR_MEASURE_TYPE*          Vi1TmuMeasureType     = NULL;
static VI1_TMU_PR_MEASURE_MODE*          Vi1TmuMeasureMode     = NULL;
static VI1_TMU_PR_START_COMPARATOR*      Vi1TmuStartComparator = NULL;
static VI1_TMU_PR_STOP_COMPARATOR*       Vi1TmuStopComparator  = NULL;
static VI1_TMU_PR_START_EDGE*            Vi1TmuStartEdge       = NULL;
static VI1_TMU_PR_STOP_EDGE*             Vi1TmuStopEdge        = NULL;
static VI1_TMU_PR_MEASURE_TRIGGER_MODE*  Vi1TmuMeasureTriggerMode = NULL;

static VI1_TMU_PR_DIGITAL_FREQ_COUNT* Vi1TmuPulseCount = NULL;
static VI1_TMU_PR_READ_GATE_TIME*     Vi1TmuGateTime   = NULL;
static VI1_TMU_PR_READ_RESOLUTION*    Vi1TmuResolution = NULL;

//  Miscellaneous
static VI1_TMU_PR_TIMEOUT* Vi1TmuTimeout = NULL;

int TMU_VI1_DRIVER::hwType = 0;

CSCInstrumentType * TMU_VI1_DRIVER::m_instrument = 0;

//-----------------------------------------------------------------------------------------------------
//-----------------------------                  Connect                  -----------------------------
//-----------------------------------------------------------------------------------------------------

class VI1_TMU_PR_RANGE_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  VI1_TMU_PR_RANGE_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

private:
  void getVRangeMinMax( double &fMax, double &fMin );
  void getIRangeMinMax( double &fMax, double &fMin );
};

void VI1_TMU_PR_RANGE_SETUP::getVRangeMinMax( double &fMax, double &fMin )
{
  if ( fMin >= (- VIS16_VFORCE_RANGE_2V) && fMax <= VIS16_VFORCE_RANGE_2V ) {
    fMin = - VIS16_VFORCE_RANGE_2V;
    fMax = VIS16_VFORCE_RANGE_2V;
  } else if ( fMin >= (- VIS16_VFORCE_RANGE_6V) && fMax <= VIS16_VFORCE_RANGE_6V ) {
    fMin = - VIS16_VFORCE_RANGE_6V;
    fMax = VIS16_VFORCE_RANGE_6V;
  } else if ( fMin >= (- VIS16_VFORCE_RANGE_20V) && fMax <= VIS16_VFORCE_RANGE_20V ) {
    fMin = - VIS16_VFORCE_RANGE_20V;
    fMax = VIS16_VFORCE_RANGE_20V;
  } else if ( fMin >= (- VIS16_VFORCE_RANGE_60V) && fMax <= VIS16_VFORCE_RANGE_60V ) {
    fMin = - VIS16_VFORCE_RANGE_60V;
    fMax = VIS16_VFORCE_RANGE_60V;
  }
}

void VI1_TMU_PR_RANGE_SETUP::getIRangeMinMax( double &fMax, double &fMin )
{
  if ( fMin >= (- VIS16_IRANGE_300NA) && fMax <= VIS16_IRANGE_300NA ) {
    fMin = - VIS16_IRANGE_300NA;
    fMax = VIS16_IRANGE_300NA;
  } else if ( fMin >= (- VIS16_IRANGE_3UA) && fMax <= VIS16_IRANGE_3UA ) {
    fMin = - VIS16_IRANGE_3UA;
    fMax = VIS16_IRANGE_3UA;
  } else if ( fMin >= (- VIS16_IRANGE_300UA) && fMax <= VIS16_IRANGE_300UA ) {
    fMin = - VIS16_IRANGE_300UA;
    fMax = VIS16_IRANGE_300UA;
  } else if ( fMin >= (- VIS16_IRANGE_3MA) && fMax <= VIS16_IRANGE_3MA ) {
    fMin = - VIS16_IRANGE_3MA;
    fMax = VIS16_IRANGE_3MA;
  } else if ( fMin >= (- VIS16_IRANGE_30MA) && fMax <= VIS16_IRANGE_30MA ) {
    fMin = - VIS16_IRANGE_30MA;
    fMax = VIS16_IRANGE_30MA;
  } else if ( fMin >= (- VIS16_IRANGE_100MA) && fMax <= VIS16_IRANGE_100MA ) {
    fMin = - VIS16_IRANGE_100MA;
    fMax = VIS16_IRANGE_100MA;
  } else if ( fMin >= (- VIS16_IRANGE_300MA) && fMax <= VIS16_IRANGE_300MA ) {
    fMin = - VIS16_IRANGE_300MA;
    fMax = VIS16_IRANGE_300MA;
  }
}

bool VI1_TMU_PR_RANGE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_TMU_RANGE_STRUCT& st = (const UTL_TMU_RANGE_STRUCT&) value;
  bool isPass(true);

  // Call the validate methods of the atomic properties.
  // Note that this should be done through the Property Manager so that it can save the values
  // into the property cache in the event of data entry when the Write method will not be called.
  // TODO - Is the above still true? In what scenario does this happen?
  switch ( st.Mode ) {
  case TMU_MEASURE_VOLTAGE:
    isPass &= Vi1TmuRangeVMax->Validate( pins, st.Max );
    isPass &= Vi1TmuRangeVMin->Validate( pins, st.Min );
    break;
  case TMU_MEASURE_CURRENT:
    isPass &= Vi1TmuRangeIMax->Validate( pins, st.Max );
    isPass &= Vi1TmuRangeIMin->Validate( pins, st.Min );
    break;
  default:
    {
      isPass = false;
      std::ostringstream msg;
      msg << "Unsupported Mode = " << st.Mode << " (VI1_TMU_PR_RANGE_SETUP::Validate)";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
    }
  } //switch stmt
  return isPass;
}

void VI1_TMU_PR_RANGE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_TMU_RANGE_STRUCT& st = (const UTL_TMU_RANGE_STRUCT&)value;

  utl_IPinMLIter piter;
  double fMax, fMin;
  int instance;

  utl_IRFloatM1DIter  maxIter( st.Max,  piter );
  utl_IRFloatM1DIter  minIter( st.Min,  piter );

  switch ( st.Mode ) {
  case UTL::TMU_MEASURE_VOLTAGE:
    // Don't need scalar checking because operate only with cache
    for (piter = pins.Begin() ; !piter.End() ; piter++) {
      instance    = (*piter).GetInstance();
      fMax = ( *maxIter );
      fMin = ( *minIter );
      getVRangeMinMax( fMax, fMin );
      if ( !Vi1TmuRangeVMax->IsRedundant( instance, fMax) || !Vi1TmuRangeVMin->IsRedundant( instance, fMin) ) {
        Vi1TmuLevelState->SetCache( instance, Vi1TmuLevelState->GetCache( instance ) | SL_VOH | SL_VOL );
        Vi1TmuRangeVMax->SetCache( instance, fMax );
        Vi1TmuRangeVMin->SetCache( instance, fMin );
      }
    } // for (piter = pins.Begin(); !piter.End(); piter++)
    break;
  case UTL::TMU_MEASURE_CURRENT:
    for (piter = pins.Begin() ; !piter.End() ; piter++) {
      instance    = (*piter).GetInstance();
      double const gangMultiplier(getGangMultiplier(*piter));
      fMax = (*maxIter) / gangMultiplier;
      fMin = (*minIter) / gangMultiplier;
      getIRangeMinMax( fMax, fMin );
      fMax *= gangMultiplier;
      fMin *= gangMultiplier;
      if ( !Vi1TmuRangeIMax->IsRedundant( instance, fMax) || !Vi1TmuRangeIMin->IsRedundant( instance, fMin) ) {
        Vi1TmuLevelState->SetCache( instance, Vi1TmuLevelState->GetCache( instance ) | SL_IOH | SL_IOL );
        Vi1TmuRangeIMax->SetCache( instance, fMax );
        Vi1TmuRangeIMin->SetCache( instance, fMin );
      }
    } // for (piter = pins.Begin(); !piter.End(); piter++)
    break;
  default:
    break;
  }  
}

class VI1_TMU_PR_CMP_VSTATE : public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_CMP_STATE> {
public:
  VI1_TMU_PR_CMP_VSTATE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_CMP_STATE> (propertyId, usageFlags, maxResourcesPerBucket, UTL::TMU_CMP_STATE_LOW, muxPathsNum) {}

  void Read (const utl_IPinML& pins, TMUCMPStateM1D& invalue)
  {
    utl_IPinMLIter      piter;
    utl_IRWEnumM1DIter  viter( invalue, piter);
    CSCInstrumentType *instrument = TMU_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
      return;
    }

    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    CSC::DMD::CSCCompareState cmpState;

    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      for (piter = pins.Begin( site ); !piter.End(); piter++) {
        csc::SignalID sigrefID( UTL_DMDGetSignalID( *piter ) );
        cmpState = instrument->getVComp( sigrefID, UTL_DMDSites::getDMDSite(site));
        switch ( cmpState ) {
        case CMPSTATE_L:  ( *viter ) = UTL::TMU_CMP_STATE_LOW;
          break;
        case CMPSTATE_H:  ( *viter ) = UTL::TMU_CMP_STATE_HIGH;
          break;
        case CMPSTATE_Z:  ( *viter ) = UTL::TMU_CMP_STATE_FLOAT;
          break;
        }
      } // for (piter = pins.Begin(); !piter.End(); piter++)
  }
};

class VI1_TMU_PR_CMP_ISTATE : public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_CMP_STATE> {
public:
  VI1_TMU_PR_CMP_ISTATE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_CMP_STATE> (propertyId, usageFlags, maxResourcesPerBucket, UTL::TMU_CMP_STATE_LOW, muxPathsNum) {}

  void Read (const utl_IPinML& pins, TMUCMPStateM1D& invalue)
  {
    utl_IPinMLIter      piter;
    utl_IRWEnumM1DIter  viter( invalue, piter);
    CSCInstrumentType *instrument = TMU_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
      return;
    }
 
    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    CSC::DMD::CSCCompareState cmpState;
 
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      for (piter = pins.Begin( site ); !piter.End(); piter++) {
        csc::SignalID sigrefID( UTL_DMDGetSignalID( *piter ) );
        cmpState = instrument->getIComp( sigrefID, UTL_DMDSites::getDMDSite(site) );
        switch ( cmpState ) {
        case CMPSTATE_L:  ( *viter ) = UTL::TMU_CMP_STATE_LOW;
          break;
        case CMPSTATE_H:  ( *viter ) = UTL::TMU_CMP_STATE_HIGH;
          break;
        case CMPSTATE_Z:  ( *viter ) = UTL::TMU_CMP_STATE_FLOAT;
          break;
        }
      } // for (piter = pins.Begin(); !piter.End(); piter++)
  }
};

class VI1_TMU_PR_TEST_CMP_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  VI1_TMU_PR_TEST_CMP_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

void VI1_TMU_PR_TEST_CMP_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_TMU_TEST_CMP_STRUCT& st =(const UTL_TMU_TEST_CMP_STRUCT&) value;

  utl_IPinMLIter     piter;
  CSC::DMD::CSCCompareState   cmpState;
  TMUCMPStateS        tmuState;
  int instance;
  
  CSCInstrumentType *instrument = TMU_VI1_DRIVER::GetInstrumentPtr();
  if (!instrument) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
    return;
  }

  switch ( st.Type ) {
  case UTL::TMU_CMP_VOLTAGE: {
    // loop through active sites and set DMD HW sites
    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      for (piter = pins.Begin( site ); !piter.End(); piter++) {
        csc::SignalID sigrefID( UTL_DMDGetSignalID( *piter ) );
        cmpState = instrument->getVComp( sigrefID, UTL_DMDSites::getDMDSite(site));
        switch ( cmpState ) {
        case CMPSTATE_L:  tmuState = UTL::TMU_CMP_STATE_LOW;
          break;
        case CMPSTATE_H:  tmuState = UTL::TMU_CMP_STATE_HIGH;
          break;
        case CMPSTATE_Z:  tmuState = UTL::TMU_CMP_STATE_FLOAT;
          break;
        }
        instance    = (*piter).GetInstance();
        Vi1TmuTestState->SetCache( instance, tmuState == st.State ? UTL::TM_PASS : UTL::TM_FAIL );
      } // for (piter = pins.Begin(); !piter.End(); piter++)
    }
    break;
  case UTL::TMU_CMP_CURRENT: {
    // loop through active sites and set DMD HW sites
    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      for (piter = pins.Begin( site ); !piter.End(); piter++) {
        csc::SignalID sigrefID( UTL_DMDGetSignalID( *piter ) );
        cmpState = instrument->getIComp( sigrefID, UTL_DMDSites::getDMDSite(site) );
        switch ( cmpState ) {
        case CMPSTATE_L:  tmuState = UTL::TMU_CMP_STATE_LOW;
          break;
        case CMPSTATE_H:  tmuState = UTL::TMU_CMP_STATE_HIGH;
          break;
        case CMPSTATE_Z:  tmuState = UTL::TMU_CMP_STATE_FLOAT;
          break;
        }
        instance    = (*piter).GetInstance();
        Vi1TmuTestState->SetCache( instance, tmuState == st.State ? UTL::TM_PASS : UTL::TM_FAIL );
      } // for (piter = pins.Begin(); !piter.End(); piter++)
    }
    break;
  default:
    {
      std::ostringstream msg;
      msg << "Unsupported Type = " << st.Type << " (VI1_TMU_PR_TEST_CMP_SETUP::Write)";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
    }
  }  // switch( st.Type )
}

//-----------------------------------------------------------------------------------------------------
//-----------------------------                  Levels V                  ----------------------------
//-----------------------------------------------------------------------------------------------------

class VI1_TMU_PR_VLEVELS_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  VI1_TMU_PR_VLEVELS_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

private:
  bool ValidateVLevel( bool high, const utl_IPinML& pins, const FloatM1D& VLevel ) const;
  bool ValidateVLevel( const utl_IPinML& pins, const FloatM1D& VHigh, const FloatM1D& VLow ) const;
};

bool VI1_TMU_PR_VLEVELS_SETUP::ValidateVLevel( bool high, const utl_IPinML& pins, const FloatM1D& VLevel ) const
{
  bool isPass(true);
  if ( high )
    isPass &= Vi1TmuVoh->Validate( pins, VLevel );
  else
    isPass &= Vi1TmuVol->Validate( pins, VLevel );

  if ( isPass ) {
    utl_IPinMLIter     piter;
    utl_IRFloatM1DIter levelIter( VLevel,  piter );
    int instance;

    for (piter = pins.Begin() ; !piter.End() ; piter++) {
      if ( VRANGE_20V_LIMIT < fabs(*levelIter) ) {
        instance = (*piter).GetInstance();
        double const ioh(Vi1TmuIoh->GetCache(instance));
        double const iol(Vi1TmuIol->GetCache(instance));
        double const limitI(IRANGE_100mA_LIMIT * getGangMultiplier(*piter));
        if ( (limitI < fabs(ioh)) || (limitI < fabs(iol)) ) {
          isPass = false;
          if ( high )
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
              "VOH value invalid with IOH/IOL",
              *piter,
              propMgr->GetPropertyName(TMU_PR_IOH), FloatS(ioh),
              propMgr->GetPropertyName(TMU_PR_IOL), FloatS(iol),
              propMgr->GetPropertyName(TMU_PR_VOH), FloatS(*levelIter),
              "Max constraint", FloatS(VRANGE_20V_LIMIT),
              __FILE__, __LINE__);
          else
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
              "VOL value invalid with IOH/IOL",
              *piter,
              propMgr->GetPropertyName(TMU_PR_IOH), FloatS(ioh),
              propMgr->GetPropertyName(TMU_PR_IOL), FloatS(iol),
              propMgr->GetPropertyName(TMU_PR_VOL), FloatS(*levelIter),
              "Max constraint", FloatS(VRANGE_20V_LIMIT),
              __FILE__, __LINE__);
        }
      }
    }
  }
  return isPass;
}

bool VI1_TMU_PR_VLEVELS_SETUP::ValidateVLevel( const utl_IPinML& pins, const FloatM1D& VHigh, const FloatM1D& VLow ) const
{
  bool isPass(true);
  isPass &= Vi1TmuVoh->Validate( pins, VHigh );
  isPass &= Vi1TmuVol->Validate( pins, VLow );

  if ( isPass ) {
    utl_IPinMLIter     piter;
    utl_IRFloatM1DIter highIter( VHigh, piter );
    utl_IRFloatM1DIter lowIter(  VLow,  piter );
    int instance;

    for (piter = pins.Begin() ; !piter.End() ; piter++) {
      instance = (*piter).GetInstance();
      double const ioh(Vi1TmuIoh->GetCache(instance));
      double const iol(Vi1TmuIol->GetCache(instance));
      double const limitI(IRANGE_100mA_LIMIT * getGangMultiplier(*piter));
      if ( (limitI < fabs(ioh)) || (limitI < fabs(iol)) ) {
        if ( VRANGE_20V_LIMIT < fabs(*highIter) ) {
          isPass = false;
          UTL_ReportError(UTL_ERR_INVALID_SETUP,
              "VOH value invalid with IOH/IOL",
              *piter,
              propMgr->GetPropertyName(TMU_PR_IOH), FloatS(ioh),
              propMgr->GetPropertyName(TMU_PR_IOL), FloatS(iol),
              propMgr->GetPropertyName(TMU_PR_VOH), FloatS(*highIter),
              "Max constraint", FloatS(VRANGE_20V_LIMIT),
              __FILE__, __LINE__);
        }
        if ( VRANGE_20V_LIMIT < fabs(*lowIter) ) {
          isPass = false;
          UTL_ReportError(UTL_ERR_INVALID_SETUP,
              "VOL value invalid with IOH/IOL",
              *piter,
              propMgr->GetPropertyName(TMU_PR_IOH), FloatS(ioh),
              propMgr->GetPropertyName(TMU_PR_IOL), FloatS(iol),
              propMgr->GetPropertyName(TMU_PR_VOL), FloatS(*lowIter),
              "Max constraint", FloatS(VRANGE_20V_LIMIT),
              __FILE__, __LINE__);
        }
      }
    }
  }
  return isPass;
}

bool VI1_TMU_PR_VLEVELS_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_TMU_VLEVELS_STRUCT& st =(const UTL_TMU_VLEVELS_STRUCT&) value;
  bool isPass(true);

  if ( (st.VohHysteresis != UTL_VOID) || (st.VolHysteresis != UTL_VOID) ) {
    isPass = false;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "VI1 TMU does not support hysteresis (VI1_TMU_PR_VLEVELS_SETUP)",
        NO_SITES, UTL_VOID, __FILE__, __LINE__);
  }

  // Call the validate methods of the atomic properties.
  // Note that this should be done through the Property Manager so that it can save the values
  // into the property cache in the event of data entry when the Write method will not be called.
  // TODO - Is the above still true? In what scenario does this happen?
  switch ( st.Task ) {
  case UTL_TMU_VOH_TASK:
    isPass &= ValidateVLevel( true, pins, st.VohLevel );
    break;
  case UTL_TMU_VOL_TASK:
    isPass &= ValidateVLevel( false, pins, st.VolLevel );
    break;
  case UTL_TMU_VOHVOL_TASK:
    isPass &= ValidateVLevel( pins, st.VohLevel, st.VolLevel );
    break;
  default:
    {
      isPass = false;
      std::ostringstream msg;
      msg << "Unsupported Task = " << st.Task << " (VI1_TMU_PR_VLEVELS_SETUP::Validate)";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
    }
  } //switch stmt
  return isPass;
}

void VI1_TMU_PR_VLEVELS_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_TMU_VLEVELS_STRUCT& st = (const UTL_TMU_VLEVELS_STRUCT&)value;

  utl_IPinMLIter piter;
  int instance;

  switch ( st.Task ) {
  case UTL_TMU_VOH_TASK: {
      utl_IRFloatM1DIter  VOHIter( st.VohLevel,  piter );
      double voh;

      for (piter = pins.Begin() ; !piter.End() ; piter++) {
        instance = (*piter).GetInstance();
        voh = (*VOHIter);
        if ( !Vi1TmuVoh->IsRedundant( instance, voh) ) {
          Vi1TmuLevelState->SetCache( instance, Vi1TmuLevelState->GetCache( instance ) | SL_VOH );
          Vi1TmuVoh->SetCache( instance, voh );
        }
      } // for (piter = pins.Begin(); !piter.End(); piter++)
    }
    break;
  case UTL_TMU_VOL_TASK: {
      utl_IRFloatM1DIter  VOLIter( st.VolLevel,  piter );
      double vol;

      for (piter = pins.Begin() ; !piter.End() ; piter++) {
        instance = (*piter).GetInstance();
        vol = (*VOLIter);
        if ( !Vi1TmuVol->IsRedundant( instance, vol ) ) {
          Vi1TmuLevelState->SetCache( instance, Vi1TmuLevelState->GetCache( instance ) | SL_VOL );
          Vi1TmuVol->SetCache( instance, vol );
        }
      } // for (piter = pins.Begin(); !piter.End(); piter++)
    }
    break;
  case UTL_TMU_VOHVOL_TASK: {
      utl_IRFloatM1DIter  VOHIter( st.VohLevel,  piter );
      utl_IRFloatM1DIter  VOLIter( st.VolLevel,  piter );
      double voh, vol;
  
      for (piter = pins.Begin() ; !piter.End() ; piter++) {
        instance = (*piter).GetInstance();
        voh = (*VOHIter);
        if ( !Vi1TmuVoh->IsRedundant( instance, voh ) ) {
          Vi1TmuLevelState->SetCache( instance, Vi1TmuLevelState->GetCache( instance ) | SL_VOH );
          Vi1TmuVoh->SetCache( instance, voh );
        }
        vol = (*VOLIter);
        if ( !Vi1TmuVol->IsRedundant( instance, vol ) ) {
          Vi1TmuLevelState->SetCache( instance, Vi1TmuLevelState->GetCache( instance ) | SL_VOL );
          Vi1TmuVol->SetCache( instance, vol );
        }
      } // for (piter = pins.Begin(); !piter.End(); piter++)
    }
    break;
  default:
    break;
  }
}

//-----------------------------------------------------------------------------------------------------
//-----------------------------                  Levels I                  ----------------------------
//-----------------------------------------------------------------------------------------------------

class VI1_TMU_PR_ILEVELS_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  VI1_TMU_PR_ILEVELS_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

private:
  bool ValidateILevel( bool high, const utl_IPinML& pins, const FloatM1D& ILevel ) const;
  bool ValidateILevel( const utl_IPinML& pins, const FloatM1D& IHigh, const FloatM1D& ILow ) const;
};

bool VI1_TMU_PR_ILEVELS_SETUP::ValidateILevel( bool high, const utl_IPinML& pins, const FloatM1D& ILevel ) const
{
  bool isPass(true);
  if ( high )
    isPass &= Vi1TmuIoh->Validate( pins, ILevel );
  else
    isPass &= Vi1TmuIol->Validate( pins, ILevel );

  if ( isPass ) {
    utl_IPinMLIter     piter;
    utl_IRFloatM1DIter levelIter( ILevel,  piter );
    int instance;

    for (piter = pins.Begin() ; !piter.End() ; ++piter) {
      double const limitI(IRANGE_100mA_LIMIT * getGangMultiplier(*piter));
      if ( limitI < fabs(*levelIter) ) {
        instance = (*piter).GetInstance();
        double const voh(Vi1TmuVoh->GetCache(instance));
        double const vol(Vi1TmuVol->GetCache(instance));
        if ( (VRANGE_20V_LIMIT < fabs(voh)) || (VRANGE_20V_LIMIT < fabs(vol)) ) {
          isPass = false;
          if ( high )
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
              "IOH value invalid with VOH/VOL",
              *piter,
              propMgr->GetPropertyName(TMU_PR_VOH), FloatS(voh),
              propMgr->GetPropertyName(TMU_PR_VOL), FloatS(vol),
              propMgr->GetPropertyName(TMU_PR_IOH), FloatS(*levelIter),
              "Max constraint", FloatS(limitI),
              __FILE__, __LINE__);
          else
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
              "IOL value invalid with VOH/VOL",
              *piter,
              propMgr->GetPropertyName(TMU_PR_VOH), FloatS(voh),
              propMgr->GetPropertyName(TMU_PR_VOL), FloatS(vol),
              propMgr->GetPropertyName(TMU_PR_IOL), FloatS(*levelIter),
              "Max constraint", FloatS(limitI),
              __FILE__, __LINE__);
        }
      }
    }
  }
  return isPass;
}

bool VI1_TMU_PR_ILEVELS_SETUP::ValidateILevel( const utl_IPinML& pins, const FloatM1D& IHigh, const FloatM1D& ILow ) const
{
  bool isPass(true);
  isPass &= Vi1TmuIoh->Validate( pins, IHigh );
  isPass &= Vi1TmuIol->Validate( pins, ILow );

  if ( isPass ) {
    utl_IPinMLIter     piter;
    utl_IRFloatM1DIter highIter( IHigh,  piter );
    utl_IRFloatM1DIter lowIter( ILow,  piter );
    int instance;

    for (piter = pins.Begin() ; !piter.End() ; piter++) {
      instance = (*piter).GetInstance();
      double const voh(Vi1TmuVoh->GetCache(instance));
      double const vol(Vi1TmuVol->GetCache(instance));
      if ( (VRANGE_20V_LIMIT < fabs(voh)) || (VRANGE_20V_LIMIT < fabs(vol)) ) {
        double const limitI(IRANGE_100mA_LIMIT * getGangMultiplier(*piter));
        if ( limitI < fabs(*highIter) ) {
          isPass = false;
          UTL_ReportError(UTL_ERR_INVALID_SETUP,
              "IOH value invalid with VOH/VOL",
              *piter,
              propMgr->GetPropertyName(TMU_PR_VOH), FloatS(voh),
              propMgr->GetPropertyName(TMU_PR_VOL), FloatS(vol),
              propMgr->GetPropertyName(TMU_PR_IOH), FloatS(*highIter),
              "Max constraint", FloatS(limitI),
              __FILE__, __LINE__);
        }
        if ( limitI < fabs(*lowIter) ) {
          isPass = false;
          UTL_ReportError(UTL_ERR_INVALID_SETUP,
              "IOL value invalid with VOH/VOL",
              *piter,
              propMgr->GetPropertyName(TMU_PR_VOH), FloatS(voh),
              propMgr->GetPropertyName(TMU_PR_VOL), FloatS(vol),
              propMgr->GetPropertyName(TMU_PR_IOL), FloatS(*lowIter),
              "Max constraint", FloatS(limitI),
              __FILE__, __LINE__);
        }
      }
    }
  }
  return isPass;
}

bool VI1_TMU_PR_ILEVELS_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_TMU_ILEVELS_STRUCT& st =(const UTL_TMU_ILEVELS_STRUCT&) value;
  bool isPass(true);

  if ( (st.IohHysteresis != UTL_VOID) || (st.IolHysteresis != UTL_VOID) ) {
    isPass = false;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "VI1 TMU does not support hysteresis (VI1_TMU_PR_ILEVELS_SETUP)",
        NO_SITES, UTL_VOID, __FILE__, __LINE__);
  }

  // Call the validate methods of the atomic properties.
  // Note that this should be done through the Property Manager so that it can save the values
  // into the property cache in the event of data entry when the Write method will not be called.
  // TODO - Is the above still true? In what scenario does this happen?
  switch ( st.Task ) {
  case UTL_TMU_IOH_TASK:
    isPass &= ValidateILevel( true, pins, st.IohLevel );
    break;
  case UTL_TMU_IOL_TASK:
    isPass &= ValidateILevel( false, pins, st.IolLevel );
    break;
  case UTL_TMU_IOHIOL_TASK:
    isPass &= ValidateILevel( pins, st.IohLevel, st.IolLevel );
    break;
  default:
    {
      isPass = false;
      std::ostringstream msg;
      msg << "Unsupported Task = " << st.Task << " (VI1_TMU_PR_ILEVELS_SETUP::Validate)";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
    }
  } //switch stmt
  return isPass;
}

void VI1_TMU_PR_ILEVELS_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_TMU_ILEVELS_STRUCT& st = (const UTL_TMU_ILEVELS_STRUCT&)value;

  utl_IPinMLIter piter;
  int instance;

  switch ( st.Task ) {
  case UTL_TMU_IOH_TASK: {
      utl_IRFloatM1DIter  IOHIter( st.IohLevel,  piter );
      double ioh;

      for (piter = pins.Begin() ; !piter.End() ; piter++) {
        instance = (*piter).GetInstance();
        ioh = (*IOHIter);
        if ( !Vi1TmuIoh->IsRedundant( instance, ioh) ) {
          Vi1TmuLevelState->SetCache( instance, Vi1TmuLevelState->GetCache( instance ) | SL_IOH );
          Vi1TmuIoh->SetCache( instance, ioh );
        }
      } // for (piter = pins.Begin(); !piter.End(); piter++)
    }
    break;
  case UTL_TMU_IOL_TASK: {
      utl_IRFloatM1DIter  IOLIter( st.IolLevel,  piter );
      double iol;

      for (piter = pins.Begin() ; !piter.End() ; piter++) {
        instance = (*piter).GetInstance();
        iol = (*IOLIter);
        if ( !Vi1TmuIol->IsRedundant( instance, iol ) ) {
          Vi1TmuLevelState->SetCache( instance, Vi1TmuLevelState->GetCache( instance ) | SL_IOL );
          Vi1TmuIol->SetCache( instance, iol );
        }
      } // for (piter = pins.Begin(); !piter.End(); piter++)
    }
    break;
  case UTL_TMU_IOHIOL_TASK: {
      utl_IRFloatM1DIter  IOHIter( st.IohLevel,  piter );
      utl_IRFloatM1DIter  IOLIter( st.IolLevel,  piter );
      double ioh, iol;

      for (piter = pins.Begin() ; !piter.End() ; piter++) {
        instance = (*piter).GetInstance();
        ioh = (*IOHIter);
        if ( !Vi1TmuIoh->IsRedundant( instance, ioh ) ) {
          Vi1TmuLevelState->SetCache( instance, Vi1TmuLevelState->GetCache( instance ) | SL_IOH );
          Vi1TmuIoh->SetCache( instance, ioh );
        }
        iol = (*IOLIter);
        if ( !Vi1TmuIol->IsRedundant( instance, iol ) ) {
          Vi1TmuLevelState->SetCache( instance, Vi1TmuLevelState->GetCache( instance ) | SL_IOL );
          Vi1TmuIol->SetCache( instance, iol );
        }
      } // for (piter = pins.Begin(); !piter.End(); piter++)
    }
    break;
  default:
    break;
  } // switch (st.Task)
}

//-----------------------------------------------------------------------------------------------------
//----------------------------                   Triggers                  ----------------------------
//-----------------------------------------------------------------------------------------------------

class VI1_TMU_PR_TRIGGER_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  VI1_TMU_PR_TRIGGER_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
  
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool VI1_TMU_PR_TRIGGER_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_TMU_TRIGGER_STRUCT& st = (const UTL_TMU_TRIGGER_STRUCT&)value;
  bool isPass(true);

  switch ( st.Task ) {
  case UTL_TMU_TRIGGER_ON_SYNC_TASK:
    if ( g_isBusSeqSupported && UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording() ) {
      isPass = false;
      std::ostringstream msg;
      msg << "On this system type, VI1 TMU SetTrigger on SyncRef is not supported in bus sequences.";
      UTL_ErrorValueList errors;
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), *propMgr->GetCurrentPins(), NO_SITES, errors, __FILE__, __LINE__);
      break;
    }

  case UTL_TMU_TRIGGER_TASK:
    isPass &= Vi1TmuTriggerType->Validate( pins, TMUTriggerTypeM1D( pins.GetNumPins(), st.Type.GetScalarValue() ) );
    break;
  default:
    {
      isPass = false;
      std::ostringstream msg;
      msg << "Unsupported Task = " << st.Task << " (VI1_TMU_PR_TRIGGER_SETUP::Validate)";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
    }
  } // switch(st.Task)
  return( isPass );
}

void VI1_TMU_PR_TRIGGER_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  CSCInstrumentType *instrument = TMU_VI1_DRIVER::GetInstrumentPtr();
  if (!instrument) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
    return;
  }

  const UTL_TMU_TRIGGER_STRUCT& st = (const UTL_TMU_TRIGGER_STRUCT&)value;
  TMU_TRIGGER_TYPE trigType = st.Type.GetScalarValue();

  switch ( trigType ) {
  case TMU_TRIGGER_IMMEDIATE: {
    utl_IPinMLIter piter;
    int instance;

    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      for (piter = pins.Begin( site ); !piter.End(); piter++) {
        instance = (*piter).GetInstance();
        csc::SignalID sigrefID( UTL_DMDGetSignalID( *piter ) );
        instrument->tmsIcSetArmTimer( sigrefID, Vi1TmuTriggerTimeDelay->GetCache( instance ),
            Vi1TmuTimeout->GetCache(), vis16::T_Soft );
        instrument->tmsIcSetArm(sigrefID, vis16::Timer);
      }

    Vi1TmuTriggerType->SetCache( pins, TMUTriggerTypeM1D( pins.GetNumPins(), TMU_TRIGGER_IMMEDIATE ) );
    break;
  }
  case TMU_TRIGGER_ON_SYNCREF: {
    vis16::CSCVIS16TriggerSource edge = ( st.Edge == UTL::TMU_FALLING_EDGE ? vis16::T_Falling : vis16::T_Line );
    
    utl_IPinMLIter    piter;
    utl_IRIntM1DIter  liter( st.SyncRefLine,  piter );
    int instance;

    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      int const dmdSite = UTL_DMDSites::getDMDSite(site);
      for (piter = pins.Begin( site ); !piter.End(); piter++) {
        instance = (*piter).GetInstance();
        csc::SignalID sigrefID( UTL_DMDGetSignalID( *piter ) );

        int syncRefLine = *liter;
        instrument->connectSyncEvent(
              sigrefID,
              dmdSite,
              CSC::DMD::EVTTYPE_VIS16_TMU_ARM,
              syncRefLine);
//        instrument->tmsIcSetArmTrigger( sigrefID, vis16::CSCVIS16TriggerLine( syncRefLine ) );
//        instrument->tmsIcSetArmTimer( sigrefID, Vi1TmuTriggerTimeDelay->GetCache( instance ),
//            Vi1TmuTimeout->GetCache(), vis16::T_Line );
//        instrument->tmsIcSetArm(sigrefID, vis16::Timer);
        
        Vi1TmuTriggerType->SetCache( instance, TMU_TRIGGER_ON_SYNCREF );
        Vi1TmuTriggerEdge->SetCache( instance, edge );
        Vi1TmuTriggerSync->SetCache( instance, st.SyncRef );
        Vi1TmuTriggerSyncLine->SetCache( instance, syncRefLine );
      }
    }
    break;
  }
  default:
    {
      std::ostringstream msg;
      msg << "Unsupported TMU Trigger Type = " << trigType << " (VI1_TMU_PR_TRIGGER_SETUP::Write)";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
    }
    return;
  } // switch( trigType )
}

class VI1_TMU_PR_TRIGGER_DELAY_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  VI1_TMU_PR_TRIGGER_DELAY_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
  
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool VI1_TMU_PR_TRIGGER_DELAY_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_TMU_TRIGGER_DELAY_STRUCT& st = (const UTL_TMU_TRIGGER_DELAY_STRUCT&)value;
  bool isPass(true);

  switch ( st.Task ) {
  case UTL_TMU_TIME_DELAY_TASK:
    isPass &= Vi1TmuTriggerTimeDelay->Validate( pins, st.TimeDelay );
    break;
  default:
    {
      isPass = false;
      std::ostringstream msg;
      msg << "Unsupported Task = " << st.Task << " (VI1_TMU_PR_TRIGGER_DELAY_SETUP::Validate)";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
    }
  } // switch(st.Task)
  return isPass;
}

void VI1_TMU_PR_TRIGGER_DELAY_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_TMU_TRIGGER_DELAY_STRUCT& st = (const UTL_TMU_TRIGGER_DELAY_STRUCT&)value;
  utl_IPinMLIter piter;

  switch ( st.Task ) {
  case UTL_TMU_TIME_DELAY_TASK: {
      utl_IRFloatM1DIter parameter(st.TimeDelay, piter);
      for (piter = pins.Begin() ; !piter.End() ; piter++)
        Vi1TmuTriggerTimeDelay->SetCache ( (*piter).GetInstance(), *parameter );
    }
    break;
  default:
    break;
  } // switch( st.Task )
}

//-----------------------------------------------------------------------------------------------------
//----------------------------                    Measure                  ----------------------------
//-----------------------------------------------------------------------------------------------------

void getICMeasureDataAtomic( CSCInstrumentType *instrument, csc::SignalID sigrefID, int instance, double &result )
{
  try {
    double fTimeOut = Vi1TmuTimeout->GetCache();
    struct timeval value;
    double savedTime = 0.0;
    if (gettimeofday(&value, NULL) == 0) {
      savedTime = (double) value.tv_sec + ((double) value.tv_usec * 1e-6);
    }
    double fElapsed = 0.0;
    CSC::DMD::CSCTMSStatus tmsStatus = (CSC::DMD::CSCTMSStatus) instrument->tmsIcGetStatus( sigrefID );
    while ( (tmsStatus & CSC::DMD::TMS_BUSY) && UTL_DRIVER_MANAGER::NotInReset() && (fElapsed < fTimeOut) ) {
      if (gettimeofday(&value, NULL) == 0) {
        fElapsed = (double) value.tv_sec + ((double) value.tv_usec * 1e-6) - savedTime;
      }
      tmsStatus = (CSC::DMD::CSCTMSStatus) instrument->tmsIcGetStatus( sigrefID );
    }
    if ( (tmsStatus & CSC::DMD::TMS_OVERFLOW) || (fElapsed >= fTimeOut) || (UTL_DRIVER_MANAGER::NotInReset() == false)) // timeout
      result = Vi1TmuMeasureInvalid->GetCache( instance );
    else
      result = instrument->tmsIcGetMeasData( sigrefID );
  }
  UTL_DMD_HANDLE_EXCEPTIONS( instance, FloatS( 0.0 ) )
}

void getMeasureData(const utl_IPinML& pins, FloatM1D& result)
{
  CSCInstrumentType *instrument = TMU_VI1_DRIVER::GetInstrumentPtr();
  if (!instrument) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
    return;
  }

  utl_IPinMLIter piter;
  utl_IRWFloatM1DIter riter ( result, piter );
  int instance;
  UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites

  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
    for (piter = pins.Begin( site ); !piter.End(); piter++) {
      instance = (*piter).GetInstance();
      csc::SignalID sigrefID( UTL_DMDGetSignalID( *piter ) );
      if ( Vi1TmuMeasureType->GetCache( instance ) == UTL::TMU_MEASURE_FREQUENCY ) {
        double dResult;
        getICMeasureDataAtomic( instrument, sigrefID, instance, dResult );
        *riter = 1 / dResult;
      } else
        getICMeasureDataAtomic( instrument, sigrefID, instance, *riter );
    } // for (piter = pins.Begin( site ); !piter.End(); piter++)
}

double getCorrectPeriod( const unsigned int & pulseCnt, const double & expectedFreq, int& nInstance )
{
  unsigned int pulseCount = pulseCnt;
  if ( pulseCount == 0 )
    pulseCount = 1000;
  if ( pulseCount / expectedFreq < MIN_GATE_TIME )
    pulseCount = ( unsigned int ) ceil( MIN_GATE_TIME * expectedFreq );
  else if ( pulseCount / expectedFreq > MAX_GATE_TIME )
    pulseCount = ( unsigned int ) ceil( MAX_GATE_TIME * expectedFreq );

  Vi1TmuPulseCount->SetCache( nInstance, pulseCount );
  return ( pulseCount * 1.1 / expectedFreq ); // 10% tolerance
}

class VI1_TMU_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  VI1_TMU_PR_MEASURE_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
  
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

private:
  bool setLevel(LEVEL_STATE level, utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID, int instance);
  bool setFrequencyMeasure(utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID,
        int instance, const TMUEdgeTypeS& Edge, double expectedFreq);
  bool setPeriodMeasure(utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID,
        int instance, const TMUEdgeTypeS& Edge, double expectedFreq);
//  bool setDelayMeasure(utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID, csc::SignalID &sigrefRefID,
//                int instance, int instanceRef, const UTL_TMU_MEASURE_STRUCT& st);
  bool setRiseTimeMeasure(utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID, int instance);
  bool setFallTimeMeasure(utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID, int instance);
  bool setPulseWidthMeasure(utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID, int instance,
                const UTL_TMU_MEASURE_STRUCT& st);
};

bool VI1_TMU_PR_MEASURE_SETUP::setLevel(LEVEL_STATE level, utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID, int instance)
{
  double levelCache, rangeCache;
  int nState = Vi1TmuLevelState->GetCache( instance );
  switch ( level ) {
  case SL_VOH:
    if ( ( nState & SL_VOH ) > 0 ) {
      levelCache = Vi1TmuVoh->GetCache( instance );
      rangeCache = Vi1TmuRangeVMax->GetCache( instance );
      if ( rangeCache < fabs( levelCache ) ) {
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
              "VOH value exceeds range",
              *piter,
              propMgr->GetPropertyName(TMU_PR_VOH), FloatS(levelCache),
              propMgr->GetPropertyName(TMU_PR_RANGE_VMAX), FloatS(rangeCache),
              __FILE__, __LINE__);
        return false;
      }
      instrument->setVLimitHi( sigrefID, levelCache, rangeCache );
      Vi1TmuLevelState->SetCache( instance, nState & SL_VOH_CLEAR );
    }
    break;
  case SL_VOL:
    if ( ( nState & SL_VOL ) > 0 ) {
      levelCache = Vi1TmuVol->GetCache( instance );
      rangeCache = Vi1TmuRangeVMax->GetCache( instance );
      if ( rangeCache < fabs( levelCache ) ) {
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
              "VOL value exceeds range",
              *piter,
              propMgr->GetPropertyName(TMU_PR_VOL), FloatS(levelCache),
              propMgr->GetPropertyName(TMU_PR_RANGE_VMAX), FloatS(rangeCache),
              __FILE__, __LINE__);
        return false;
      }
      instrument->setVLimitLo( sigrefID, levelCache, rangeCache );
      Vi1TmuLevelState->SetCache( instance, nState & SL_VOL_CLEAR );
    }
    break;
  case SL_IOH:
    if ( ( nState & SL_IOH ) > 0 ) {
      levelCache = Vi1TmuIoh->GetCache( instance );
      rangeCache = Vi1TmuRangeIMax->GetCache( instance );
      if ( rangeCache < fabs( levelCache ) ) {
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
              "IOH value exceeds range",
              *piter,
              propMgr->GetPropertyName(TMU_PR_IOH), FloatS(levelCache),
              propMgr->GetPropertyName(TMU_PR_RANGE_IMAX), FloatS(rangeCache),
              __FILE__, __LINE__);
        return false;
      }
      instrument->setILimitHi( sigrefID, levelCache, rangeCache );
      Vi1TmuLevelState->SetCache( instance, nState & SL_IOH_CLEAR );
    }
    break;
  case SL_IOL:
    if ( ( nState & SL_IOL ) > 0 ) {
      levelCache = Vi1TmuIol->GetCache( instance );
      rangeCache = Vi1TmuRangeIMax->GetCache( instance );
      if ( rangeCache < fabs( levelCache ) ) {
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
              "IOL value exceeds range",
              *piter,
              propMgr->GetPropertyName(TMU_PR_IOL), FloatS(levelCache),
              propMgr->GetPropertyName(TMU_PR_RANGE_IMAX), FloatS(rangeCache),
              __FILE__, __LINE__);
        return false;
      }
      instrument->setILimitLo( sigrefID, levelCache, rangeCache );
      Vi1TmuLevelState->SetCache( instance, nState & SL_IOL_CLEAR );
    }
    break;
  default:
    return false;
  }
  return true;
}

bool VI1_TMU_PR_MEASURE_SETUP::setFrequencyMeasure(utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID,
                  int instance, const TMUEdgeTypeS& Edge, double period)
{
  if ( Vi1TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_VOLTAGE ) {
    if ( !setLevel( SL_VOL, piter, instrument, sigrefID, instance )
        || !setLevel( SL_VOH, piter, instrument, sigrefID, instance ) )
      return false;

    instrument->tmsSetStartLine( sigrefID, vis16::CompHysVTrg );
    instrument->tmsSetStopLine( sigrefID, vis16::CompHysVTrg );
  } else { // if( Vi1TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_CURRENT )
    if ( !setLevel( SL_IOL, piter, instrument, sigrefID, instance )
        || !setLevel( SL_IOH, piter, instrument, sigrefID, instance ) )
      return false;

    instrument->tmsSetStartLine( sigrefID, vis16::CompHysITrg );
    instrument->tmsSetStopLine( sigrefID, vis16::CompHysITrg );
  }

  if ( Edge == UTL::TMU_FALLING_EDGE ) {
    instrument->tmsIcSetStartSlope( sigrefID, CSC::DMD::NEGATIVE );
    instrument->tmsIcSetStopSlope( sigrefID, CSC::DMD::NEGATIVE );
  } else {
    instrument->tmsIcSetStartSlope( sigrefID, CSC::DMD::POSITIVE );
    instrument->tmsIcSetStopSlope( sigrefID, CSC::DMD::POSITIVE );
  }
  Vi1TmuStartEdge->SetCache( instance, Edge );
  Vi1TmuStopEdge->SetCache( instance, Edge );

  Vi1TmuTimeout->SetCache( period * 2 );
  Vi1TmuMeasureType->SetCache( instance, UTL::TMU_MEASURE_FREQUENCY );

  return true;
}

bool VI1_TMU_PR_MEASURE_SETUP::setPeriodMeasure(utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID,
                  int instance, const TMUEdgeTypeS& Edge, double period)
{
  if ( Vi1TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_VOLTAGE ) {
    if ( !setLevel( SL_VOL, piter, instrument, sigrefID, instance )
        || !setLevel( SL_VOH, piter, instrument, sigrefID, instance ) )
      return false;

    instrument->tmsSetStartLine( sigrefID, vis16::CompHysVTrg );
    instrument->tmsSetStopLine( sigrefID, vis16::CompHysVTrg );
  } else { // if( Vi1TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_CURRENT )
    if ( !setLevel( SL_IOL, piter, instrument, sigrefID, instance )
        || !setLevel( SL_IOH, piter, instrument, sigrefID, instance ) )
      return false;

    instrument->tmsSetStartLine( sigrefID, vis16::CompHysITrg );
    instrument->tmsSetStopLine( sigrefID, vis16::CompHysITrg );
  }

  if ( Edge == UTL::TMU_FALLING_EDGE ) {
    instrument->tmsIcSetStartSlope( sigrefID, CSC::DMD::NEGATIVE );
    instrument->tmsIcSetStopSlope( sigrefID, CSC::DMD::NEGATIVE );
  } else {
    instrument->tmsIcSetStartSlope( sigrefID, CSC::DMD::POSITIVE );
    instrument->tmsIcSetStopSlope( sigrefID, CSC::DMD::POSITIVE );
  }
  Vi1TmuStartEdge->SetCache( instance, Edge );
  Vi1TmuStopEdge->SetCache( instance, Edge );

  Vi1TmuTimeout->SetCache( period * 2);
  Vi1TmuMeasureType->SetCache( instance, UTL::TMU_MEASURE_PERIOD );

  return true;
}

bool VI1_TMU_PR_MEASURE_SETUP::setRiseTimeMeasure(utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID, int instance)
{
  if ( Vi1TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_VOLTAGE ) {
    if ( !setLevel( SL_VOL, piter, instrument, sigrefID, instance )
        || !setLevel( SL_VOH, piter, instrument, sigrefID, instance ) )
      return false;
    instrument->tmsSetStartLine( sigrefID, vis16::CompV2Trg );
    instrument->tmsSetStopLine( sigrefID,vis16::CompV1Trg );
  } else { // if( Vi1TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_CURRENT )
    if ( !setLevel( SL_IOL, piter, instrument, sigrefID, instance )
        || !setLevel( SL_IOH, piter, instrument, sigrefID, instance ) )
      return false;
    instrument->tmsSetStartLine( sigrefID, vis16::CompI2Trg );
    instrument->tmsSetStopLine( sigrefID, vis16::CompI1Trg );
  }
  instrument->tmsIcSetStartSlope( sigrefID, CSC::DMD::POSITIVE );
  instrument->tmsIcSetStopSlope( sigrefID, CSC::DMD::POSITIVE );

  Vi1TmuMeasureType->SetCache( instance, UTL::TMU_MEASURE_RISE_TIME );
  Vi1TmuStartComparator->SetCache( instance, UTL::TMU_CMP_LOW );
  Vi1TmuStopComparator->SetCache( instance, UTL::TMU_CMP_HIGH );
  Vi1TmuStartEdge->SetCache( instance, UTL::TMU_RISING_EDGE );
  Vi1TmuStopEdge->SetCache( instance, UTL::TMU_RISING_EDGE );

  return true;
}

bool VI1_TMU_PR_MEASURE_SETUP::setFallTimeMeasure(utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID, int instance)
{
  if ( Vi1TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_VOLTAGE ) {
    if ( !setLevel( SL_VOL, piter, instrument, sigrefID, instance )
        || !setLevel( SL_VOH, piter, instrument, sigrefID, instance ) )
      return false;
    instrument->tmsSetStartLine( sigrefID, vis16::CompV1Trg );
    instrument->tmsSetStopLine( sigrefID, vis16::CompV2Trg );
  } else { // if( Vi1TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_CURRENT )
    if ( !setLevel( SL_IOL, piter, instrument, sigrefID, instance )
        || !setLevel( SL_IOH, piter, instrument, sigrefID, instance ) )
      return false;
    instrument->tmsSetStartLine( sigrefID, vis16::CompI1Trg );
    instrument->tmsSetStopLine( sigrefID, vis16::CompI2Trg );
  }
  instrument->tmsIcSetStartSlope( sigrefID, CSC::DMD::NEGATIVE );
  instrument->tmsIcSetStopSlope( sigrefID, CSC::DMD::NEGATIVE );
  
  Vi1TmuMeasureType->SetCache( instance, UTL::TMU_MEASURE_FALL_TIME );
  Vi1TmuStartComparator->SetCache( instance, UTL::TMU_CMP_HIGH );
  Vi1TmuStopComparator->SetCache( instance, UTL::TMU_CMP_LOW );
  Vi1TmuStartEdge->SetCache( instance, UTL::TMU_FALLING_EDGE );
  Vi1TmuStopEdge->SetCache( instance, UTL::TMU_FALLING_EDGE );

  return true;
}

bool VI1_TMU_PR_MEASURE_SETUP::setPulseWidthMeasure(utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID, int instance,
              const UTL_TMU_MEASURE_STRUCT& st)
{
  if ( st.StartEdge == UTL::TMU_RISING_EDGE ) {
    if ( Vi1TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_VOLTAGE ) {
      if ( !setLevel( SL_VOL, piter, instrument, sigrefID, instance )
          || !setLevel( SL_VOH, piter, instrument, sigrefID, instance ) )
        return false;

      if (st.StartComparator == UTL::TMU_CMP_HIGH) {
        if (st.StopComparator == UTL::TMU_CMP_HIGH) {
          instrument->tmsSetStartLine( sigrefID, vis16::CompV1Trg);
          instrument->tmsSetStopLine ( sigrefID, vis16::CompV1Trg);
        } else {
          instrument->tmsSetStartLine( sigrefID, vis16::CompHysVTrg);
          instrument->tmsSetStopLine ( sigrefID, vis16::CompHysVTrg);
        }
      } else {
        if (st.StopComparator == UTL::TMU_CMP_HIGH) {
          instrument->tmsSetStartLine( sigrefID, vis16::CompV2Trg);
          instrument->tmsSetStopLine ( sigrefID, vis16::CompV1Trg);
        } else {
          instrument->tmsSetStartLine( sigrefID, vis16::CompV2Trg);
          instrument->tmsSetStopLine ( sigrefID, vis16::CompV2Trg);
        }
      }
    } else {
      if ( !setLevel( SL_IOL, piter, instrument, sigrefID, instance )
          || !setLevel( SL_IOH, piter, instrument, sigrefID, instance ) )
        return false;

      if (st.StartComparator == UTL::TMU_CMP_HIGH) {
        if (st.StopComparator == UTL::TMU_CMP_HIGH) {
          instrument->tmsSetStartLine( sigrefID, vis16::CompI1Trg);
          instrument->tmsSetStopLine ( sigrefID, vis16::CompI1Trg);
        } else {
          instrument->tmsSetStartLine( sigrefID, vis16::CompHysITrg);
          instrument->tmsSetStopLine ( sigrefID, vis16::CompHysITrg);
        }
      } else {
        if (st.StopComparator == UTL::TMU_CMP_HIGH) {
          instrument->tmsSetStartLine( sigrefID, vis16::CompI2Trg);
          instrument->tmsSetStopLine ( sigrefID, vis16::CompI1Trg);
        } else {
          instrument->tmsSetStartLine( sigrefID, vis16::CompI2Trg);
          instrument->tmsSetStopLine ( sigrefID, vis16::CompI2Trg);
        }
      }
    }
    instrument->tmsIcSetStartSlope( sigrefID, CSC::DMD::POSITIVE );
    instrument->tmsIcSetStopSlope( sigrefID, CSC::DMD::NEGATIVE );
    Vi1TmuStartEdge->SetCache( instance, UTL::TMU_RISING_EDGE );
    Vi1TmuStopEdge->SetCache( instance, UTL::TMU_FALLING_EDGE );
  } else { // st.StartEdge == UTL::TMU_FALLING_EDGE
    if ( Vi1TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_VOLTAGE ) {
      if ( !setLevel( SL_VOL, piter, instrument, sigrefID, instance )
          || !setLevel( SL_VOH, piter, instrument, sigrefID, instance ) )
        return false;

      if (st.StartComparator == UTL::TMU_CMP_HIGH) {
        if (st.StopComparator == UTL::TMU_CMP_HIGH) {
          instrument->tmsSetStartLine( sigrefID, vis16::CompV1Trg);
          instrument->tmsSetStopLine ( sigrefID, vis16::CompV1Trg);
        } else {
          instrument->tmsSetStartLine( sigrefID, vis16::CompV1Trg);
          instrument->tmsSetStopLine ( sigrefID, vis16::CompV2Trg);
        }
      } else {
        if (st.StopComparator == UTL::TMU_CMP_HIGH) {
          instrument->tmsSetStartLine( sigrefID, vis16::CompHysVTrg);
          instrument->tmsSetStopLine ( sigrefID, vis16::CompHysVTrg);
        } else {
          instrument->tmsSetStartLine( sigrefID, vis16::CompV2Trg);
          instrument->tmsSetStopLine ( sigrefID, vis16::CompV2Trg);
        }
      }
    } else {
      if ( !setLevel( SL_IOL, piter, instrument, sigrefID, instance )
          || !setLevel( SL_IOH, piter, instrument, sigrefID, instance ) )
        return false;

      if (st.StartComparator == UTL::TMU_CMP_HIGH) {
        if (st.StopComparator == UTL::TMU_CMP_HIGH) {
          instrument->tmsSetStartLine( sigrefID, vis16::CompI1Trg);
          instrument->tmsSetStopLine ( sigrefID, vis16::CompI1Trg);
        } else {
          instrument->tmsSetStartLine( sigrefID, vis16::CompI1Trg);
          instrument->tmsSetStopLine ( sigrefID, vis16::CompI2Trg);
        }
      } else {
        if (st.StopComparator == UTL::TMU_CMP_HIGH) {
          instrument->tmsSetStartLine( sigrefID, vis16::CompHysITrg);
          instrument->tmsSetStopLine ( sigrefID, vis16::CompHysITrg);
        } else {
          instrument->tmsSetStartLine( sigrefID, vis16::CompI2Trg);
          instrument->tmsSetStopLine ( sigrefID, vis16::CompI2Trg);
        }
      }
    }
    instrument->tmsIcSetStartSlope( sigrefID, CSC::DMD::NEGATIVE );
    instrument->tmsIcSetStopSlope( sigrefID, CSC::DMD::POSITIVE );
    Vi1TmuStartEdge->SetCache( instance, UTL::TMU_FALLING_EDGE );
    Vi1TmuStopEdge->SetCache( instance, UTL::TMU_RISING_EDGE );
  }

  Vi1TmuMeasureType->SetCache( instance, UTL::TMU_MEASURE_PULSE_WIDTH );
  Vi1TmuStartComparator->SetCache( instance, st.StartComparator );
  Vi1TmuStopComparator->SetCache( instance, st.StopComparator );
  return true;
}

bool VI1_TMU_PR_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_TMU_MEASURE_STRUCT& st = (const UTL_TMU_MEASURE_STRUCT&)value;
  bool isPass(true);

  if ( st.Samples != UTL_VOID ) {
    isPass = false;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "VI1 TMU does not support Samples Measurements (VI1_TMU_PR_MEASURE_SETUP)",
        NO_SITES, UTL_VOID, __FILE__, __LINE__);
  }

  switch ( st.Task ) {
  case UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK:
  case UTL_TMU_MEASURE_FREQUENCY_TASK:
  case UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK:
  case UTL_TMU_MEASURE_PERIOD_TASK:
    {
      utl_IPinMLIter       piter;
      utl_IRFloatM1DIter   expIter( st.ExpectedFreq,  piter );
      for (piter = pins.Begin(); !piter.End(); piter++)
        if ( (*expIter) < MIN_EXPECTED_FREQ || (*expIter) > MAX_EXPECTED_FREQ ) {
          isPass = false;
          std::ostringstream msg;
          UTL_ErrorValueList errors;
          msg << "Invalid Expect Frequency = " << (*expIter) << " (VI1_TMU_PR_MEASURE_SETUP::Validate)";
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), *piter, errors, __FILE__, __LINE__);
        }
      if ( st.StartEdge != UTL_VOID )
        isPass &= Vi1TmuStartEdge->Validate( pins, EnumM1D<UTL::TMU_EDGE_TYPE>( pins.GetNumPins(), EnumM<UTL::TMU_EDGE_TYPE>( st.StartEdge ) ) );
    }
    break;
  case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK:
  case UTL_TMU_MEASURE_RISETIME_TASK:
  case UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK:
  case UTL_TMU_MEASURE_FALLTIME_TASK:
    break;
  case UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK:
  case UTL_TMU_MEASURE_PULSEWIDTH_TASK:
    isPass &= Vi1TmuStartEdge->Validate( pins, EnumM1D<UTL::TMU_EDGE_TYPE>( pins.GetNumPins(), EnumM<UTL::TMU_EDGE_TYPE>(st.StartEdge) ) );
    isPass &= Vi1TmuStartComparator->Validate( pins, EnumM1D<UTL::TMU_COMPARATOR>( pins.GetNumPins(), EnumM<UTL::TMU_COMPARATOR>(st.StartComparator) ) );
    isPass &= Vi1TmuStopComparator->Validate( pins, EnumM1D<UTL::TMU_COMPARATOR>( pins.GetNumPins(), EnumM<UTL::TMU_COMPARATOR>(st.StopComparator) ) );
    break;
  default:
    {
      isPass = false;
      std::ostringstream msg;
      msg << "Unsupported Task = " << st.Task << " (VI1_TMU_PR_MEASURE_SETUP::Validate)";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
  } // switch(st.Task)
  return isPass;
}

void VI1_TMU_PR_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  CSCInstrumentType *instrument = TMU_VI1_DRIVER::GetInstrumentPtr();
  if (!instrument) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
    return;
  }

  const UTL_TMU_MEASURE_STRUCT& st = (const UTL_TMU_MEASURE_STRUCT&)value;
  utl_IPinMLIter piter;
  int instance;

  switch ( st.Task ) {
  case UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK:
  case UTL_TMU_MEASURE_FREQUENCY_TASK:
    {
      g_bAtomic = true;
      utl_IRFloatM1DIter expIter( st.ExpectedFreq,  piter );
      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
        for (piter = pins.Begin( site ); !piter.End(); piter++) {
          int instance = (*piter).GetInstance();
          double expPeriod = getCorrectPeriod( 1, (*expIter), instance );
          csc::SignalID sigrefID( UTL_DMDGetSignalID( *piter ) );
          try {
            setFrequencyMeasure( piter, instrument, sigrefID, instance, st.StartEdge, expPeriod );
          }
          UTL_DMD_HANDLE_EXCEPTIONS( *piter, FloatS( 0.0 ) )
        } // for (piter = pins.Begin( site ); !piter.End(); piter++)
    }
    break;

  case UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK:
  case UTL_TMU_MEASURE_PERIOD_TASK:
    {
      g_bAtomic = true;
      utl_IRFloatM1DIter expIter( st.ExpectedFreq,  piter );
      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
        for (piter = pins.Begin( site ); !piter.End(); piter++) {
          int instance = (*piter).GetInstance();
          double expPeriod = getCorrectPeriod( 1, (*expIter), instance );
          csc::SignalID sigrefID( UTL_DMDGetSignalID( *piter ) );
          try {
            setPeriodMeasure( piter, instrument, sigrefID, instance, st.StartEdge, expPeriod );
          }
          UTL_DMD_HANDLE_EXCEPTIONS( *piter, FloatS( 0.0 ) )
        } // for (piter = pins.Begin( site ); !piter.End(); piter++)
    }
    break;

  case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK:
  case UTL_TMU_MEASURE_RISETIME_TASK:
    {
      g_bAtomic = true;
      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
        for (piter = pins.Begin( site ); !piter.End(); piter++) {
          instance = (*piter).GetInstance();
          csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
          try {
            setRiseTimeMeasure( piter, instrument, sigrefID, instance );
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
            propMgr->GetPropertyName( UTL::TMU_PR_MEASURE_SETUP ) )
        } // for (piter = pins.Begin(); !piter.End(); piter++)
    }
    break;

  case UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK:
  case UTL_TMU_MEASURE_FALLTIME_TASK:
    {
      g_bAtomic = true;
      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
        for (piter = pins.Begin( site ); !piter.End(); piter++) {
          instance = (*piter).GetInstance();
          csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
          try {
            setFallTimeMeasure( piter, instrument, sigrefID, instance );
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
            propMgr->GetPropertyName( UTL::TMU_PR_MEASURE_SETUP ) )
        } // for (piter = pins.Begin(); !piter.End(); piter++)
    }
    break;

  case UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK:
  case UTL_TMU_MEASURE_PULSEWIDTH_TASK:
    {
      g_bAtomic = true;
      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
        for (piter = pins.Begin( site ); !piter.End(); piter++) {
          instance = (*piter).GetInstance();
          csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
          try {
            setPulseWidthMeasure( piter, instrument, sigrefID, instance, st );
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
            propMgr->GetPropertyName( UTL::TMU_PR_MEASURE_SETUP ) )
        } // for (piter = pins.Begin(); !piter.End(); piter++)
    }
    break;

  default:
    break;
  } // switch(st.Task)
}

//-----------------------------------------------------------------------------------------------------
//-----------------------                   VIS16_TMU Start
//-----------------------------------------------------------------------------------------------------

class VI1_TMU_PR_START : public UTL_PROPERTY_INT_PINML {
public:
  VI1_TMU_PR_START (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

  void Write (const utl_IPinML& pins, const int& value)
  {
    CSCInstrumentType *instrument = TMU_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
      return;
    }

    TMUMeasureTypeM1D measType;
    TMUTriggerTypeM1D trigType;
    FloatM1D timeDelayM1D;
    utl_IPinMLIter piter;
    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    std::vector<int> anBrdIndex;
    int nBoard;

    csc::SignalID sigrefID(UTL_DMDGetSignalID( pins, TMU_VI1_DRIVER::GetHardwareType()));

    if ( Vi1TmuMeasureType->GetScalar( pins, measType )
        && Vi1TmuTriggerType->GetScalar( pins, trigType )
        && Vi1TmuTriggerTimeDelay->GetScalar(pins, timeDelayM1D) ) {
      switch ( measType.GetScalarValue() ) {
//      case TMU_MEASURE_FREQUENCY:
//        for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
//          for (piter = pins.Begin( site ); !piter.End(); piter++)
//          {
//            nBoard = (*piter).GetBoardSlot();
//            if( std::find( anBrdIndex.begin(), anBrdIndex.end(), nBoard ) == anBrdIndex.end() )
//            {
//              csc::SignalID sigrefID( UTL_DMDGetSignalID( *piter ) );
//              instrument->tmsFcTrigger( sigrefID );
//              anBrdIndex.push_back( nBoard );
//            }
//          }
//        break;
      case TMU_MEASURE_FREQUENCY:
      case TMU_MEASURE_PERIOD:
//      case TMU_MEASURE_DELAY:
      case TMU_MEASURE_RISE_TIME:
      case TMU_MEASURE_FALL_TIME:
      case TMU_MEASURE_PULSE_WIDTH:
        for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
          for (piter = pins.Begin( site ); !piter.End(); piter++) {
//            nBoard = (*piter).GetBoardSlot();
//            if( std::find( anBrdIndex.begin(), anBrdIndex.end(), nBoard ) == anBrdIndex.end() ) {
              csc::SignalID sigrefID( UTL_DMDGetSignalID( *piter ) );
              if ( trigType.GetScalarValue() == UTL::TMU_TRIGGER_IMMEDIATE )
                instrument->tmsIcTrigger( sigrefID );
              else {
                double timeDelay = timeDelayM1D.GetScalarValue();
//        instrument->tmsIcSetArmTrigger( sigrefID, vis16::CSCVIS16TriggerLine( syncRefLine ) );
                instrument->tmsIcSetArmTimer( sigrefID, timeDelay, Vi1TmuTimeout->GetCache(), vis16::T_Line );
                instrument->tmsIcSetArm( sigrefID, vis16::Timer );
              }
//              anBrdIndex.push_back( nBoard );
//            }
          }
        break;
      default:
        {
          std::ostringstream msg;
          msg << "Unsupported TMU Measurement Type = " << measType.GetScalarValue() << " (VI1_TMU_PR_START::Write)";
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
          break;
        }
      }
    } else {
      int instance;
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
        for (piter = pins.Begin( site ); !piter.End(); piter++) {
          instance    = (*piter).GetInstance();
          nBoard = (*piter).GetBoardSlot();
          if ( std::find( anBrdIndex.begin(), anBrdIndex.end(), nBoard ) == anBrdIndex.end() ) {
            csc::SignalID sigrefID( UTL_DMDGetSignalID( *piter ) );
            switch ( Vi1TmuMeasureType->GetCache( instance ) ) {
//            case TMU_MEASURE_FREQUENCY:
//              instrument->tmsFcTrigger( sigrefID );
//              break;
            case TMU_MEASURE_FREQUENCY:
            case TMU_MEASURE_PERIOD:
//            case TMU_MEASURE_DELAY:
            case TMU_MEASURE_RISE_TIME:
            case TMU_MEASURE_FALL_TIME:
            case TMU_MEASURE_PULSE_WIDTH:
              if ( Vi1TmuTriggerType->GetCache( instance ) == UTL::TMU_TRIGGER_IMMEDIATE )
                instrument->tmsIcTrigger( sigrefID );
              else {
                instrument->tmsIcSetArmTimer( sigrefID, Vi1TmuTriggerTimeDelay->GetCache( instance ),
                    Vi1TmuTimeout->GetCache(), vis16::T_Line );
                instrument->tmsIcSetArm( sigrefID, vis16::Timer );
              }
              break;
            default:
              {
                std::ostringstream msg;
                msg << "Unsupported TMU Measurement Type = " << Vi1TmuMeasureType->GetCache(instance) << " (VI1_TMU_PR_START::Write)";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                break;
              }
            }
            anBrdIndex.push_back( nBoard );
          }
        } // for (piter = pins.Begin( site ); !piter.End(); piter++)
    }
    instrument->getAlarmStatus(sigrefID); // flush the register writes
  }
};

//-----------------------------------------------------------------------------------------------------
//-----------------------                   Measure Read                    ---------------------------
//-----------------------------------------------------------------------------------------------------

class VI1_TMU_PR_READ_MEASURE_AVERAGE : public UTL_PROPERTY_FLOAT_MUX_PM1D {
public:
  VI1_TMU_PR_READ_MEASURE_AVERAGE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxResourcesPerBucket, 0.0, muxPathsNum)  {}

  void Read (const utl_IPinML& pins, FloatM1D& invalue)
  {
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (invalue, piter);
    if ( g_bAtomic ) {
      invalue.Resize( pins.GetNumPins() );
      getMeasureData( pins, invalue );
    } else {
      utl_IRWFloatM1DIter giter ( g_aResults, piter);
      for (piter = pins.Begin() ; !piter.End() ; piter++)
        (*viter) = (*giter);
    }
  }
};

//-----------------------------------------------------------------------------------------------------
//--------------------------------            Pin Status                    ---------------------------
//-----------------------------------------------------------------------------------------------------

class VI1_TMU_PR_READ_STATUS : public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_STATUS> {
public:
  VI1_TMU_PR_READ_STATUS (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum)
    : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_STATUS> (propertyId, usageFlags, maxResourcesPerBucket, UTL::TMU_STATUS_MEASURING, muxPathsNum)
  {
    AddConstraint(UTL::TMU_STATUS_BUSY);
    AddConstraint(UTL::TMU_STATUS_MEASURING);
    AddConstraint(UTL::TMU_STATUS_OVERFLOW );
    AddConstraint(UTL::TMU_STATUS_IDLE );
  }

  void Read (const utl_IPinML& pins, TMUStatusM1D& invalue)
  {
    CSCInstrumentType *instrument = TMU_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
      return;
    }
    utl_IPinMLIter piter;
    utl_IRWEnumM1DIter viter (invalue, piter);
    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    int instance;
    CSC::DMD::CSCTMSStatus tmsStatus;

    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      for (piter = pins.Begin( site ); !piter.End(); piter++) {
        instance = ( *piter ).GetInstance();
        csc::SignalID sigrefID( UTL_DMDGetSignalID( *piter ) );
        if ( Vi1TmuMeasureType->GetCache( instance ) == UTL::TMU_MEASURE_FREQUENCY )
          tmsStatus = (CSC::DMD::CSCTMSStatus) instrument->tmsFcGetStatus( sigrefID );
        else
          tmsStatus = (CSC::DMD::CSCTMSStatus) instrument->tmsIcGetStatus( sigrefID );
        // It is possible that not only one state bit set in the same time
        // Therefore I replaced "switch...case" statement with "if..else..if" statement
        // SPR_134625
        if ( tmsStatus & CSC::DMD::TMS_MEASURING )
          (*viter) = UTL::TMU_STATUS_MEASURING;
        else if ( tmsStatus & CSC::DMD::TMS_BUSY )
          (*viter) = UTL::TMU_STATUS_BUSY;
        else if ( tmsStatus & CSC::DMD::TMS_OVERFLOW )
          (*viter) = UTL::TMU_STATUS_OVERFLOW;
        else
          (*viter) = UTL::TMU_STATUS_IDLE;
      }
  }
};

//-----------------------------------------------------------------------------------------------------
//---------------------------                     WAIT                   ------------------------------
//-----------------------------------------------------------------------------------------------------

class VI1_TMU_PR_TIMEOUT_BOOL : public UTL_PROPERTY_BOOL_MUX_PM1D {
public:   
  VI1_TMU_PR_TIMEOUT_BOOL (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, unsigned muxPathsNum) 
    : UTL_PROPERTY_BOOL_MUX_PM1D(propertyId, usageFlags, maxResourcesPerBucket, false, muxPathsNum) {}

  void Read (const utl_IPinML& pins, BoolM1D& value) 
  {
    utl_IPinMLIter piter;
    utl_IRWBoolM1DIter viter (value, piter);
    for (piter = pins.Begin(); !piter.End(); piter++)
        *viter = false;
  }
};

//-----------------------------------------------------------------------------------------------------
//------------------                    Measure Frequency By Count                  -------------------
//-----------------------------------------------------------------------------------------------------

class VI1_TMU_PR_MEASURE_COUNT_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  VI1_TMU_PR_MEASURE_COUNT_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool VI1_TMU_PR_MEASURE_COUNT_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_TMU_MEASURE_COUNT_STRUCT& st = (const UTL_TMU_MEASURE_COUNT_STRUCT&)value;
  bool isPass(true);

  switch ( st.Task ) {
  case UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK:
    isPass &= Vi1TmuPulseCount->Validate( pins, st.PulseCount );
    isPass &= Vi1TmuResolution->Validate( pins, st.Expected );
    break;
  case UTL_TMU_SYNC_MEASURE_FREQUENCY_BY_COUNT_TASK:
    isPass = false;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Synchronous measurements are not supported (VI1_TMU_PR_MEASURE_COUNT_SETUP)", NO_SITES, UTL_VOID, __FILE__, __LINE__);
    break;
  default:
    {
      isPass = false;
      std::ostringstream msg;
      msg << "Unsupported Task = " << st.Task << " (VI1_TMU_PR_MEASURE_COUNT_SETUP::Validate)";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
  } // switch(st.Task)
  return isPass;
}

void VI1_TMU_PR_MEASURE_COUNT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_TMU_MEASURE_COUNT_STRUCT& st = (const UTL_TMU_MEASURE_COUNT_STRUCT&)value;

  switch ( st.Task ) {
  case UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK: {
      CSCInstrumentType *instrument = TMU_VI1_DRIVER::GetInstrumentPtr();
      if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
      }

      g_bAtomic = false;
      g_aResults.Resize( pins.GetNumPins() );
      utl_IPinMLIter        piter;
      utl_IRFloatM1DIter    expIter( st.Expected,  piter );
      utl_IRUnsignedM1DIter pulseIter( st.PulseCount,  piter );
      utl_IRWFloatM1DIter   riter( g_aResults, piter );

      int instance;
      double period, fDelay = 0.0;

      {
        UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
        for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
          for (piter = pins.Begin( site ); !piter.End(); piter++) {
            instance = (*piter).GetInstance();
            csc::SignalID sigrefID( UTL_DMDGetSignalID( *piter ) );
            int nState = Vi1TmuLevelState->GetCache( instance );
            double levelCacheHi, levelCacheLo, rangeCache;
            if ( ( nState & SL_VOH ) > 0 ) {
              levelCacheHi = Vi1TmuVoh->GetCache( instance );
              rangeCache = Vi1TmuRangeVMax->GetCache( instance );
              if ( fabs( levelCacheHi ) > rangeCache ) {
                UTL_ReportError(UTL_ERR_INVALID_SETUP,
                    "VOH level value is out of range",
                    *propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(TMU_PR_VOH), FloatS(levelCacheHi),
                    propMgr->GetPropertyName(TMU_PR_RANGE_VMAX), FloatS(rangeCache),
                    __FILE__, __LINE__);
                return;
              }
            }
            if ( ( nState & SL_VOL ) > 0 ) {
              levelCacheLo = Vi1TmuVol->GetCache( instance );
              rangeCache = Vi1TmuRangeVMax->GetCache( instance );
              if ( fabs( levelCacheLo ) > rangeCache ) {
                UTL_ReportError(UTL_ERR_INVALID_SETUP,
                    "VOL level value is out of range",
                    *propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(TMU_PR_VOL), FloatS(levelCacheLo),
                    propMgr->GetPropertyName(TMU_PR_RANGE_VMAX), FloatS(rangeCache),
                    __FILE__, __LINE__);
                return;
              }
            }
            try {
              period = getCorrectPeriod( (*pulseIter), (*expIter), instance);
              if ( period > fDelay )
                fDelay = period;
              if ( ( nState & SL_VOH ) > 0 ) {
                instrument->setVLimitHi( sigrefID, levelCacheHi, rangeCache );
                Vi1TmuLevelState->SetCache( instance, nState & SL_VOH_CLEAR );
              }
              if ( ( nState & SL_VOL ) > 0 ) {
                instrument->setVLimitLo( sigrefID, levelCacheLo, rangeCache );
                Vi1TmuLevelState->SetCache( instance, nState & SL_VOL_CLEAR );
              }
              instrument->tmsSetStartLine( sigrefID, vis16::CompHysVTrg );
              instrument->tmsFcSetMeasPeriod( sigrefID, period );
              instrument->tmsFcTrigger( sigrefID );
            }
            UTL_DMD_HANDLE_EXCEPTIONS( *piter, FloatS( 0.0 ) )

            Vi1TmuGateTime->SetCache( instance, period );
            Vi1TmuResolution->SetCache( instance, *expIter );
            Vi1TmuMeasureType->SetCache( instance, UTL::TMU_MEASURE_FREQUENCY_COUNTER );
            Vi1TmuTimeout->SetCache( period * 2 );
          } // for (piter = pins.Begin( site ); !piter.End(); piter++)
        }
      }

      {
        bool doRetry(true);
        UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
        for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
          for (piter = pins.Begin( site ); !piter.End(); piter++) {
            instance = (*piter).GetInstance();
            csc::SignalID sigrefID( UTL_DMDGetSignalID( *piter ) );
            try {
              double fTimeOut = Vi1TmuTimeout->GetCache();
              struct timeval value;
              double savedTime = 0.0;
              if (gettimeofday(&value, NULL) == 0) {
                savedTime = (double) value.tv_sec + ((double) value.tv_usec * 1e-6);
              }
              double fElapsed = 0.0;
              CSC::DMD::CSCTMSStatus tmsStatus = (CSC::DMD::CSCTMSStatus) instrument->tmsFcGetStatus( sigrefID );
              // Need to protect against a false "not BUSY"
              if (doRetry) {
                  doRetry = false; // just do this one time
                  if(tmsStatus == 0) { // we might have queried before it was armed
                      usleep(50);
                      tmsStatus = (CSC::DMD::CSCTMSStatus) instrument->tmsFcGetStatus( sigrefID );
                  }
              }
              int counter(0);
              while ( (tmsStatus & CSC::DMD::TMS_BUSY) && UTL_DRIVER_MANAGER::NotInReset() && (fElapsed < fTimeOut) ) {
                if (gettimeofday(&value, NULL) == 0) {
                  fElapsed = (double) value.tv_sec + ((double) value.tv_usec * 1e-6) - savedTime;
                }
                ++counter;
                tmsStatus = (CSC::DMD::CSCTMSStatus) instrument->tmsFcGetStatus( sigrefID );
              }
#if 0
              std::cout << "VI1_TMU_PR_MEASURE_COUNT_SETUP::Write site " << site << " instance " << instance << " sigrefID 0x" << std::hex << sigrefID << std::dec
                        << " tmsStatus " << tmsStatus << " fElapsed " << fElapsed << " counter " << counter << std::endl;
#endif
              if ( (tmsStatus & CSC::DMD::TMS_OVERFLOW) || (fElapsed >= fTimeOut) || (UTL_DRIVER_MANAGER::NotInReset() == false) ) // timeout
                *riter = Vi1TmuMeasureInvalid->GetCache( instance );
              else
                *riter = instrument->tmsFcGetMeasData( sigrefID );
            }
            UTL_DMD_HANDLE_EXCEPTIONS( *piter, FloatS( 0.0 ) )
          } // for (piter = pins.Begin( site ); !piter.End(); piter++)
        }
      }
    }
    break;
  default:
    break;
  } // switch(st.Task)
}

//-----------------------------------------------------------------------------------------------------
//-----------------------                   VI1_TMU Init                      -------------------------
//-----------------------------------------------------------------------------------------------------

class VI1_TMU_PR_INITIALIZE : public UTL_PROPERTY_INT_PINML {
public:
  VI1_TMU_PR_INITIALIZE ( TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

  void Write (const utl_IPinML& pins, const int& value)
  {
    CSCInstrumentType *instrument = TMU_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
      return;
    }

    utl_IPinMLIter piter;
    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites

    Vi1TmuTimeout->SetCache(1.0);

    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      for (piter = pins.Begin( site ); !piter.End(); piter++) {
        try {
          csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
          int instance = (*piter).GetInstance();
          double const gangMultiplier(getGangMultiplier(*piter));
#if DEBUG_FLAG
          utl_PinM pin(utl_PinM::GetInternal(UTL_GetPinMFromPgid((*piter).GetPgid())));
          std::cout << "VI1_TMU_PR_INITIALIZE[" << pin.GetChannelName(piter->GetSite())
                    << "]: Pin[" << (*piter).GetPinName() << "] Site[" << (*piter).GetSite()
                    << "] Instance[" << instance << "]"
                    << std::endl;
#endif

      //--------Connect
          instrument->setVLimitHi( sigrefID, VOH_DFLT, VIS16_VFORCE_RANGE_2V );
          instrument->setVLimitLo( sigrefID, VOL_DFLT, VIS16_VFORCE_RANGE_2V );
          instrument->setILimitHi( sigrefID, IOH_DFLT, VIS16_IRANGE_100MA );
          instrument->setILimitLo( sigrefID, IOL_DFLT, VIS16_IRANGE_100MA );
      
          Vi1TmuRangeVMax->SetCache( instance, VIS16_VFORCE_RANGE_2V );
          Vi1TmuRangeVMin->SetCache( instance, -VIS16_VFORCE_RANGE_2V );
          Vi1TmuRangeIMax->SetCache( instance, VIS16_IRANGE_100MA * gangMultiplier );
          Vi1TmuRangeIMin->SetCache( instance, -VIS16_IRANGE_100MA * gangMultiplier );
          Vi1TmuLevelState->SetCache( instance, 0 );
      
      //--------Levels
          Vi1TmuVoh->SetCache( instance, VOH_DFLT );
          Vi1TmuVol->SetCache( instance, VOL_DFLT );
      
          Vi1TmuIoh->SetCache( instance, IOH_DFLT * gangMultiplier );
          Vi1TmuIol->SetCache( instance, IOL_DFLT * gangMultiplier );
      
      //---------Trigger
          StringS const &syncRefName ( Vi1TmuTriggerSync->GetCache( instance ) );
          if ( syncRefName != "" ) {
            int const dmdSite = UTL_DMDSites::getDMDSite(site);
            int syncRefLine(Vi1TmuTriggerSyncLine->GetCache( instance ));
            instrument->disconnectSyncEvent( sigrefID, dmdSite, CSC::DMD::EVTTYPE_VIS16_TMU_ARM, syncRefLine );
            Vi1TmuTriggerSync->SetCache( instance, "" );
          }
      
          // Set the pin to Trigger Immediate mode
          instrument->tmsIcSetArmTimer( sigrefID, TIME_DELAY_DFLT, Vi1TmuTimeout->GetCache(), vis16::T_Soft );
          instrument->tmsIcSetArm( sigrefID, vis16::Timer );
      
          Vi1TmuTriggerEdge->SetCache( instance, UTL::TMU_RISING_EDGE );
          Vi1TmuTriggerTimeDelay->SetCache( instance, TIME_DELAY_DFLT );
          Vi1TmuTriggerType->SetCache( instance, UTL::TMU_TRIGGER_IMMEDIATE );
          Vi1TmuMeasureTriggerMode->SetCache( instance, UTL::TMU_TRIGGER_NOW );
      
      //---------Measure
          instrument->tmsSetStartLine( sigrefID, vis16::CompI2Trg );
          instrument->tmsSetStopLine( sigrefID,vis16::CompI1Trg );
          instrument->tmsIcSetStartSlope( sigrefID, CSC::DMD::POSITIVE );
          instrument->tmsIcSetStopSlope( sigrefID, CSC::DMD::POSITIVE );
          
          Vi1TmuMeasureInvalid->SetCache ( instance, UTL_FAIL_VALUE );
          Vi1TmuMeasureType->SetCache( instance, UTL::TMU_MEASURE_RISE_TIME );
          Vi1TmuMeasureMode->SetCache( instance, UTL::TMU_MEASURE_VOLTAGE );
          Vi1TmuStartComparator->SetCache( instance, UTL::TMU_CMP_LOW );
          Vi1TmuStopComparator->SetCache( instance, UTL::TMU_CMP_HIGH );
          Vi1TmuStartEdge->SetCache( instance, UTL::TMU_RISING_EDGE );
          Vi1TmuStopEdge->SetCache( instance, UTL::TMU_RISING_EDGE );
        }  // try
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
          propMgr->GetPropertyName( UTL::TMU_PR_INITIALIZE ) )
      } // for (piter = pins.Begin(); !piter.End(); piter++)
  }
};

////////////////////////////////////////////////////////////////////////
//
//    GDT Class
//
// Define the GDT class to be used by this physical driver
//

class VI1_TMU_GDT_Instrument : public UTL_TMU_GDT_Instrument {
public:
  VI1_TMU_GDT_Instrument( int hw_type ) : UTL_TMU_GDT_Instrument( hw_type )
  {
    if ( DEBUG_FLAG ) std::cout << "\n *****     Created VI1_TMU_GDT_Instrument : hardware type " << hw_type << std::endl;
  }

  ~VI1_TMU_GDT_Instrument()
  { }

  virtual void InitializeSpecific( void );
};

void VI1_TMU_GDT_Instrument::InitializeSpecific( void )
{
  //  register the GDT panel for the hardware types

  RegisterPanel( IU_NAME, TMU_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_VI1_TMU_Link", "VI1_TMU.xml", "VI1_TMU", GetHardwareType() ) );

  //  register the all possible enum values for this physical GDT instrument
 
  //  Measure type enums
  LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  0,  "TMU_MEASURE_FREQUENCY",        TMU_MEASURE_FREQUENCY );
  LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  1,  "TMU_MEASURE_PERIOD",           TMU_MEASURE_PERIOD );
  LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  2,  "TMU_MEASURE_RISE_TIME",        TMU_MEASURE_RISE_TIME );
  LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  3,  "TMU_MEASURE_FALL_TIME",        TMU_MEASURE_FALL_TIME );
  LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  4,  "TMU_MEASURE_PULSE_WIDTH",      TMU_MEASURE_PULSE_WIDTH );
  LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  5,  "TMU_MEASURE_FREQUENCY_COUNTER",TMU_MEASURE_FREQUENCY_COUNTER );

  //  Measure mode enums
  LoadEnum( TMU_GDT_PR_MEASURE_MODE,   0,  "TMU_MEASURE_VOLTAGE",  TMU_MEASURE_VOLTAGE );  
  LoadEnum( TMU_GDT_PR_MEASURE_MODE,   1,  "TMU_MEASURE_CURRENT",  TMU_MEASURE_CURRENT );  

  //  trigger type enums
  LoadEnum( TMU_GDT_PR_TRIGGER_TYPE,   0,  "TMU_TRIGGER_IMMEDIATE",  TMU_TRIGGER_IMMEDIATE );  
  LoadEnum( TMU_GDT_PR_TRIGGER_TYPE,   1,  "TMU_TRIGGER_ON_SYNCREF", TMU_TRIGGER_ON_SYNCREF );

  //  trigger mode enums
  LoadEnum( TMU_GDT_PR_TRIGGER_MODE,   0,  "TMU_TRIGGER_NOW",  TMU_TRIGGER_NOW );  
  //LoadEnum( TMU_GDT_PR_TRIGGER_MODE,   1,  "TMU_TRIGGER_START",TMU_TRIGGER_START );

  //start edge enums
  LoadEnum( TMU_GDT_PR_START_EDGE,   0,  "TMU_RISING_EDGE",  TMU_RISING_EDGE );  
  LoadEnum( TMU_GDT_PR_START_EDGE,   1,  "TMU_FALLING_EDGE", TMU_FALLING_EDGE);

  //start digital comparator enums
  LoadEnum( TMU_GDT_PR_START_DIGITAL_COMPARATOR,   0,  "TMU_CMP_HIGH",  TMU_CMP_HIGH );  
  LoadEnum( TMU_GDT_PR_START_DIGITAL_COMPARATOR,   1,  "TMU_CMP_LOW",   TMU_CMP_LOW  );

  //start direct comparator enums
  LoadEnum( TMU_GDT_PR_START_DIRECT_COMPARATOR,   0,  "TMU_CMP_HIGH",  TMU_CMP_HIGH );  
  LoadEnum( TMU_GDT_PR_START_DIRECT_COMPARATOR,   1,  "TMU_CMP_LOW",   TMU_CMP_LOW  );

  //stop edge enums
  LoadEnum( TMU_GDT_PR_STOP_EDGE,   0,  "TMU_RISING_EDGE",  TMU_RISING_EDGE );  
  LoadEnum( TMU_GDT_PR_STOP_EDGE,   1,  "TMU_FALLING_EDGE", TMU_FALLING_EDGE);

  //stop digital comparator enums
  LoadEnum( TMU_GDT_PR_STOP_DIGITAL_COMPARATOR,   0,  "TMU_CMP_HIGH",  TMU_CMP_HIGH );  
  LoadEnum( TMU_GDT_PR_STOP_DIGITAL_COMPARATOR,   1,  "TMU_CMP_LOW",   TMU_CMP_LOW  );

  //stop direct comparator enums
  LoadEnum( TMU_GDT_PR_STOP_DIRECT_COMPARATOR,   0,  "TMU_CMP_HIGH",  TMU_CMP_HIGH );  
  LoadEnum( TMU_GDT_PR_STOP_DIRECT_COMPARATOR,   1,  "TMU_CMP_LOW",   TMU_CMP_LOW  );
}

// TMU_VI1_DRIVER class
// driver name is the unique driver directory name
TMU_VI1_DRIVER::TMU_VI1_DRIVER() :
  UTL_DRIVER(IU_NAME, "tmu", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register all supported hardware types
  // Register same HWtype as in idrivers/vi/vi1
  hwType = RegisterHardwareType(UTL_DMD_HWTYPE_VI1);
}

void TMU_VI1_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || testerType.compare("PHX"))
    return; // no tester type found (when no user_config) or unsupported tester type

  // resources already registered in idrivers/vi/vi1

  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage() * Phoenix::VI1_MatrixDefines::ChanSize);

  // Register properties here.
  // Properties that perform a read need the attribute UTL_PROPERTY_WITHOUT_GLOBAL_SS until the method can be re-implemented to avoid
  // performing the read so that bus sequences will not be precluded from using the property with VI1 resources. Methods that depend
  // on Status Poller reads are allowed to be used in bus sequences.

  // criteria for a property to be UTL_PROPERTY_THREAD_SAFE:
  //  - default is not thread safe
  //  - thread safe only for properties that modify hardware with (potentially) at least 2 register accesses
  // Thus not thread safe for noop props, sw only props (cache only...), one reg access props

#if 0
// UTL_PROPERTY_THREAD_SAFE can not be used for properties that use indexerBoard until SPR 155663 is fixed.
// UTL_PROPERTY_THREAD_SAFE can not be used for properties that use UTL_SERIALIZER until the root cause of SPR 166884 is fixed.
// UTL_PROPERTY_THREAD_SAFE can not be used for properties that use the Diamond Service Layer since it is not thread safe.
#define USE_THREAD_SAFE  UTL_PROPERTY_THREAD_SAFE
#else
#define USE_THREAD_SAFE  UTL_PROPERTY_NORMAL
#endif

  RegisterProperty ( new VI1_TMU_PR_RANGE_SETUP          ( TMU_PR_RANGE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty ( new VI1_TMU_PR_VLEVELS_SETUP        ( TMU_PR_VLEVELS_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty ( new VI1_TMU_PR_ILEVELS_SETUP        ( TMU_PR_ILEVELS_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty ( new VI1_TMU_PR_TEST_CMP_SETUP       ( TMU_PR_TEST_CMP_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty ( new VI1_TMU_PR_TRIGGER_SETUP        ( TMU_PR_TRIGGER_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty ( new VI1_TMU_PR_TRIGGER_DELAY_SETUP  ( TMU_PR_TRIGGER_DELAY_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty ( new VI1_TMU_PR_MEASURE_SETUP        ( TMU_PR_MEASURE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty ( new VI1_TMU_PR_MEASURE_COUNT_SETUP  ( TMU_PR_MEASURE_COUNT_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
 
//------------Connect
  RegisterProperty ( Vi1TmuRangeVMax  = new VI1_TMU_PR_RANGE_VMAX ( TMU_PR_RANGE_VMAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( Vi1TmuRangeVMin  = new VI1_TMU_PR_RANGE_VMIN ( TMU_PR_RANGE_VMIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( Vi1TmuRangeIMax  = new VI1_TMU_PR_I          ( TMU_PR_RANGE_IMAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
                     maxResourcesPerBucket, VIS16_IRANGE_100MA, Phoenix::VI1_MatrixDefines::PortSize));
  RegisterProperty ( Vi1TmuRangeIMin  = new VI1_TMU_PR_I          ( TMU_PR_RANGE_IMIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
                     maxResourcesPerBucket, -VIS16_IRANGE_100MA, Phoenix::VI1_MatrixDefines::PortSize));
    
//------------Levels
  RegisterProperty ( Vi1TmuVoh  = new VI1_TMU_PR_VOH    ( TMU_PR_VOH, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( Vi1TmuVol  = new VI1_TMU_PR_VOL    ( TMU_PR_VOL, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), 
                    maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));

  RegisterProperty ( Vi1TmuIoh  = new VI1_TMU_PR_I      ( TMU_PR_IOH, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
                     maxResourcesPerBucket, IOH_DFLT, Phoenix::VI1_MatrixDefines::PortSize));
  RegisterProperty ( Vi1TmuIol  = new VI1_TMU_PR_I      ( TMU_PR_IOL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
                     maxResourcesPerBucket, IOL_DFLT, Phoenix::VI1_MatrixDefines::PortSize));

                    Vi1TmuLevelState  = new VI1_TMU_PR_LEVEL_STATE ( NUM_TMU_PROPS + 1, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize );
  RegisterProperty ( Vi1TmuTestState  = new VI1_TMU_PR_TEST_STATE  ( TMU_PR_TEST_STATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty (                    new VI1_TMU_PR_CMP_VSTATE  ( TMU_PR_CMP_VSTATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty (                    new VI1_TMU_PR_CMP_ISTATE  ( TMU_PR_CMP_ISTATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));

//------------Triggers
  RegisterProperty ( Vi1TmuTriggerType  = new VI1_TMU_PR_TRIGGER_TYPE  (TMU_PR_TRIGGER_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( Vi1TmuTriggerEdge  = new VI1_TMU_PR_TRIGGER_EDGE  (TMU_PR_TRIGGER_EDGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( Vi1TmuTriggerSync  = new VI1_TMU_PR_TRIGGER_SYNC  (TMU_PR_TRIGGER_SYNC, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( Vi1TmuTriggerSyncLine  = new VI1_TMU_PR_TRIGGER_SYNC_LINE ( TMU_PR_TRIGGER_SYNC_LINE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( Vi1TmuTriggerTimeDelay = new VI1_TMU_PR_TRIGGER_TIME_DELAY  (TMU_PR_TRIGGER_TIME_DELAY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));

//------------Measure
  RegisterProperty ( Vi1TmuMeasureInvalid     = new VI1_TMU_PR_INVALID_MEASURE_VALUE (TMU_PR_INVALID_MEASURE_VALUE,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( Vi1TmuMeasureType        = new VI1_TMU_PR_MEASURE_TYPE          (TMU_PR_MEASURE_TYPE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( Vi1TmuMeasureMode        = new VI1_TMU_PR_MEASURE_MODE          (TMU_PR_MEASURE_MODE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( Vi1TmuStartComparator    = new VI1_TMU_PR_START_COMPARATOR      (TMU_PR_START_COMPARATOR,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( Vi1TmuStopComparator     = new VI1_TMU_PR_STOP_COMPARATOR       (TMU_PR_STOP_COMPARATOR,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( Vi1TmuStartEdge          = new VI1_TMU_PR_START_EDGE            (TMU_PR_START_EDGE,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( Vi1TmuStopEdge           = new VI1_TMU_PR_STOP_EDGE             (TMU_PR_STOP_EDGE,         (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( Vi1TmuMeasureTriggerMode = new VI1_TMU_PR_MEASURE_TRIGGER_MODE  (TMU_PR_MEASURE_TRIGGER_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( Vi1TmuPulseCount         = new VI1_TMU_PR_DIGITAL_FREQ_COUNT    (TMU_PR_DIGITAL_FREQ_COUNT,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( Vi1TmuGateTime           = new VI1_TMU_PR_READ_GATE_TIME        (TMU_READ_GATE_TIME,          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( Vi1TmuResolution         = new VI1_TMU_PR_READ_RESOLUTION       (TMU_PR_READ_RESOLUTION,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( new VI1_TMU_PR_READ_STATUS          (TMU_PR_READ_STATUS,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( new VI1_TMU_PR_READ_MEASURE_AVERAGE (TMU_PR_READ_AVERAGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( new VI1_TMU_PR_TIMEOUT_BOOL         (TMU_PR_TIMEOUT_BOOL, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                     maxResourcesPerBucket, Phoenix::VI1_MatrixDefines::PortSize ));
  RegisterProperty ( new VI1_TMU_PR_START                (TMU_PR_START,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));

//------------Misc
  RegisterProperty ( Vi1TmuTimeout = new VI1_TMU_PR_TIMEOUT ( TMU_PR_TIMEOUT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty ( new VI1_TMU_PR_INITIALIZE ( TMU_PR_INITIALIZE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_CACHE +  UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_GLOBAL_SS)));

  //
  //  register the GDT instrument for the hardware type
  //
  RegisterGDTInstrument( new VI1_TMU_GDT_Instrument( hwType ) );
}

void TMU_VI1_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || testerType.compare("PHX")) {
    return; // no tester type found (when no user_config)
  }
// TODO = Determine if following is needed      OkayToUnload = false;
  // BoardIDs is defined in the driver base class
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_VI1);
}

CSCInstrumentType *TMU_VI1_DRIVER::GetInstrumentPtr()
{
    if ( !m_instrument ) {
        m_instrument = UTL_DMDGetInstrumentType(DMD_TYPE);    
    }
    return m_instrument; 
}

void TMU_VI1_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
  // Note that we are not using m_instrument here, because after the
  // UTL_DRIVER_EVENT_PROGRAM_PINMAP event the instrument pointers will change
  // and that will cause a crash if we save and use a pointer to invalid space.
  CSCInstrumentType * instrument = UTL_DMDGetInstrumentType(DMD_TYPE);

#if DEBUG_FLAG
  std::cout << "@ TMU_VI1_DRIVER::ProcessEvent(" << driver_event << "), instrument = " << instrument << std::endl;
#endif

  if (!instrument)
    return; // resources not used (not created): nothing to do
  
  switch (driver_event) {
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
    // initialize all property cache to match the hardware
    for (int idx = GetPropertiesNum(); --idx >= 0;)
      if (GetProperty(idx))
        GetProperty(idx)->InitializeCache();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
      m_instrument = NULL;
      break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
    // initialize property cache to match the hardware
    //--------Connect
      Vi1TmuRangeVMax->InitializeCache();
      Vi1TmuRangeVMin->InitializeCache();
      Vi1TmuRangeIMax->InitializeCache();
      Vi1TmuRangeIMin->InitializeCache();
      Vi1TmuLevelState->InitializeCache();
    
    //--------Levels
      Vi1TmuVoh->InitializeCache();
      Vi1TmuVol->InitializeCache();
  
      Vi1TmuIoh->InitializeCache();
      Vi1TmuIol->InitializeCache();
    
    //---------Measure
      Vi1TmuMeasureInvalid->InitializeCache();
      Vi1TmuMeasureType->InitializeCache();
      Vi1TmuMeasureMode->InitializeCache();
      Vi1TmuStartComparator->InitializeCache();
      Vi1TmuStopComparator->InitializeCache();
      Vi1TmuStartEdge->InitializeCache();
      Vi1TmuStopEdge->InitializeCache();
      Vi1TmuTriggerEdge->InitializeCache();
      Vi1TmuMeasureTriggerMode->InitializeCache();

    //--------Miscellaneous
      GetProperty(TMU_PR_TIMEOUT)->InitializeCache();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: // handled by dmd_system
  // hardReset() is called to write reset register on board
  // should be same state as after UTL_DRIVER_EVENT_PROGRAM_POST_LOAD
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
  case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
  default:
    break;
  }
}

int TMU_VI1_DRIVER::GetHardwareType() { return hwType; }

//**************************************************************************************************
namespace {
  // TMU_VI1 is a plugin idriver. It is loaded by our instrument ConfigDriver.
  // This eliminates the "extern C get_<>_driver_instance() method.
  class TMU_VI1Factory : public UTL_DRIVER_MANAGER::PluginFactory<TMU_VI1_DRIVER> {
  public:
    TMU_VI1Factory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<TMU_VI1_DRIVER>(IU_NAME) {
      propMgr = getPropertyManager();
    }
    ~TMU_VI1Factory() {}
  };
  TMU_VI1Factory myFac;  // Our load-time instantiator. Replaces the extern C get_driver interface.
}
//**************************************************************************************************
