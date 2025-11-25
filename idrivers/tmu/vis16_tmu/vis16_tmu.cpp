///////////////////////////////////////////////////////
// TMU driver for VIS16 on Diamond
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include <cmath>
#include <algorithm>
#include <math.h>
#include <sys/time.h>
#include "UTLDMDHelpers.h" // #include <UnisonDriver.h>
#include "Tester.h"
#include "vis16_tmu.h"
#include "VIS16.h"
#include "target_name.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;

#define CYCLE_SLEEP    1.0e-7
#define DEBUG_FLAG false

#if DEBUG_FLAG
#include "utl_PinML.h"
#endif

//#define RANGE( value ) ( value ) * 0.87
//#define MAX_LEVEL( range ) ( range ) * 1.149
#define MIN_GATE_TIME  40e-9
#define MAX_GATE_TIME  42
#define MIN_EXPECTED_FREQ  0.0238
#define MAX_EXPECTED_FREQ  25e+6
#define MIN_RESOLUTION  100e-9

namespace {
  char const IU_NAME[] = "vis16_tmu";
  UTL_PROPERTY_MANAGER *propMgr = NULL;
  UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  csc::teInstrumentType const DMD_TYPE = csc::keInstrumentType_VIS16;

  int const VIS16_SYNCLINE_MIN(0);
  int const VIS16_SYNCLINE_MAX(7);
  int const VIS16_SYNCLINE_DEF(VIS16_SYNCLINE_MIN);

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
    return (psrec.GetBoardChannel() >= MAX_CHANNELS_PER_BOARD_VIS16) ? 2 : 1; // (vis16::GangCount[psrec.GetBoardChannel()])
  }

  // support ganging: thus register as UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS
  class VIS16_TMU_PR_I : public UTL_PROPERTY_FLOAT_PM1D {
  public:
    VIS16_TMU_PR_I(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, double init) :
      UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, init) {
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
}
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Connect
//
class VIS16_TMU_PR_RANGE_VMAX : public UTL_PROPERTY_FLOAT_PM1D {
public:
  VIS16_TMU_PR_RANGE_VMAX (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, VIS16_VFORCE_RANGE_2V) {}
  void GetConstraints (double& min, double& max) const { min = VIS16_VFORCE_MIN; max = VIS16_VFORCE_MAX; }
};

class VIS16_TMU_PR_RANGE_VMIN : public UTL_PROPERTY_FLOAT_PM1D {
public:
  VIS16_TMU_PR_RANGE_VMIN (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, -VIS16_VFORCE_RANGE_2V) {}
  void GetConstraints (double& min, double& max) const { min = VIS16_VFORCE_MIN; max = VIS16_VFORCE_MAX; }
};

class VIS16_TMU_PR_LEVEL_STATE : public UTL_PROPERTY_INT_PM1D {
public:
  VIS16_TMU_PR_LEVEL_STATE ( int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_INT_PM1D (propertyId, usageFlags, maxChannels, 0) {}
};

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Levels
//
class VIS16_TMU_PR_VOH : public UTL_PROPERTY_FLOAT_PM1D {
public:
  VIS16_TMU_PR_VOH (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, VOH_DFLT) {}
  void GetConstraints (double& min, double& max) const { min = VIS16_VFORCE_MIN; max = VIS16_VFORCE_MAX; }
};

class VIS16_TMU_PR_VOL : public UTL_PROPERTY_FLOAT_PM1D {
public:
  VIS16_TMU_PR_VOL (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, VOL_DFLT) {}
  void GetConstraints (double& min, double& max) const { min = VIS16_VFORCE_MIN; max = VIS16_VFORCE_MAX; }
};

// support ganging: thus register as UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS
class VIS16_TMU_PR_IO : public UTL_PROPERTY_FLOAT_PM1D {
public:
  VIS16_TMU_PR_IO (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double init)
    : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, init) {}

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

class VIS16_TMU_PR_TEST_STATE : public UTL_PROPERTY_ENUM_PM1D<UTL::TM_RESULT> {
public:
  VIS16_TMU_PR_TEST_STATE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::TM_RESULT> (propertyId, usageFlags, maxChannels, UTL::TM_PASS)
  {
    AddConstraint( UTL::TM_PASS );
    AddConstraint( UTL::TM_FAIL );
  }
};

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Triggers
//

class VIS16_TMU_PR_TRIGGER_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_TRIGGER_TYPE> {
public:
  VIS16_TMU_PR_TRIGGER_TYPE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_TRIGGER_TYPE> (propertyId, usageFlags, maxChannels, UTL::TMU_TRIGGER_IMMEDIATE)
  {
    AddConstraint( UTL::TMU_TRIGGER_IMMEDIATE );
    AddConstraint( UTL::TMU_TRIGGER_ON_SYNCREF );
  }
};

class VIS16_TMU_PR_TRIGGER_EDGE : public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE> {
public:
  VIS16_TMU_PR_TRIGGER_EDGE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE> (propertyId, usageFlags, maxChannels, UTL::TMU_RISING_EDGE)
  {
    AddConstraint( UTL::TMU_RISING_EDGE );
    AddConstraint( UTL::TMU_FALLING_EDGE );
  }
};

class VIS16_TMU_PR_TRIGGER_SYNC : public UTL_PROPERTY_STRING_PM1D {
public:
  VIS16_TMU_PR_TRIGGER_SYNC (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
    : UTL_PROPERTY_STRING_PM1D (propertyId, usageFlags, maxChannels, "") {}   
};

class VIS16_TMU_PR_TRIGGER_SYNC_LINE : public UTL_PROPERTY_INT_PM1D {
public:
  VIS16_TMU_PR_TRIGGER_SYNC_LINE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
    : UTL_PROPERTY_INT_PM1D (propertyId, usageFlags, maxChannels, VIS16_SYNCLINE_DEF) {}   
  void GetConstraints (int& min, int& max) const { min = VIS16_SYNCLINE_MIN; max = VIS16_SYNCLINE_MAX; }
};

class VIS16_TMU_PR_TRIGGER_TIME_DELAY : public UTL_PROPERTY_FLOAT_PM1D {
public:
  VIS16_TMU_PR_TRIGGER_TIME_DELAY (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, TIME_DELAY_DFLT) {}
  void GetConstraints (double& min, double& max) const { min = 0.0; max = 120.0; }
};

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Measure
//

//--------------------------            Invalid Measure Value                    --------------------

class VIS16_TMU_PR_INVALID_MEASURE_VALUE : public UTL_PROPERTY_FLOAT_PM1D {
public:
  VIS16_TMU_PR_INVALID_MEASURE_VALUE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, UTL_FAIL_VALUE) {}
  void GetConstraints (double& min, double& max) const { min = -DBL_MAX; max = DBL_MAX; }
};

//-------------------------------            Measure Type                  --------------------------

class VIS16_TMU_PR_MEASURE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_TYPE> {
public:
  VIS16_TMU_PR_MEASURE_TYPE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_TYPE> (propertyId, usageFlags, maxChannels, UTL::TMU_MEASURE_RISE_TIME)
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

class VIS16_TMU_PR_MEASURE_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE> {
public:
  VIS16_TMU_PR_MEASURE_MODE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE> (propertyId, usageFlags, maxChannels, UTL::TMU_MEASURE_VOLTAGE)
  {
    AddConstraint(UTL::TMU_MEASURE_VOLTAGE);
    AddConstraint(UTL::TMU_MEASURE_CURRENT);
  }
};

//-------------------------            Start / Stop Comparator                  ---------------------

class VIS16_TMU_PR_START_COMPARATOR : public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_COMPARATOR> {
public:
  VIS16_TMU_PR_START_COMPARATOR (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_COMPARATOR> (propertyId, usageFlags, maxChannels, UTL::TMU_CMP_LOW)
  {
    AddConstraint(UTL::TMU_CMP_LOW);
    AddConstraint(UTL::TMU_CMP_HIGH);
  }
};

class VIS16_TMU_PR_STOP_COMPARATOR : public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_COMPARATOR> {
public:
  VIS16_TMU_PR_STOP_COMPARATOR (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_COMPARATOR> (propertyId, usageFlags, maxChannels, UTL::TMU_CMP_HIGH)
  {
    AddConstraint(UTL::TMU_CMP_LOW);
    AddConstraint(UTL::TMU_CMP_HIGH);
  }
};

//----------------------------            Start / Stop Edge                  -----------------------

class VIS16_TMU_PR_START_EDGE : public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE> {
public:
  VIS16_TMU_PR_START_EDGE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE> (propertyId, usageFlags, maxChannels, UTL::TMU_RISING_EDGE)
  {
    AddConstraint(UTL::TMU_RISING_EDGE);
    AddConstraint(UTL::TMU_FALLING_EDGE);
  }
};

class VIS16_TMU_PR_STOP_EDGE : public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE> {
public:
  VIS16_TMU_PR_STOP_EDGE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE> (propertyId, usageFlags, maxChannels, UTL::TMU_RISING_EDGE)
  {
    AddConstraint(UTL::TMU_RISING_EDGE);
    AddConstraint(UTL::TMU_FALLING_EDGE);
  }
};

//----------------------------            Trigger Mode                   -----------------------

class VIS16_TMU_PR_MEASURE_TRIGGER_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_TRIGGER_MODE> {
public:
  VIS16_TMU_PR_MEASURE_TRIGGER_MODE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_TRIGGER_MODE> (propertyId, usageFlags, maxChannels, UTL::TMU_TRIGGER_NOW)
  {
    AddConstraint(UTL::TMU_TRIGGER_NOW);
    //AddConstraint(UTL::TMU_TRIGGER_START);
  }
};

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Frequency measurement by count
//
class VIS16_TMU_PR_DIGITAL_FREQ_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D {
public:
  VIS16_TMU_PR_DIGITAL_FREQ_COUNT (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_UNSIGNED_PM1D (propertyId, usageFlags, maxChannels, 1000) {}
  void GetConstraints (unsigned int & min, unsigned int & max) const { min = 0; max = 420000000; }

  void Read (const utl_IPinML& pins, UnsignedM1D& invalue)
  {
    utl_IPinMLIter piter;
    utl_IRWUnsignedM1DIter viter (invalue, piter);
    CSCInstrumentType *instrument = TMU_VIS16_DRIVER::GetInstrumentPtr();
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

class VIS16_TMU_PR_READ_GATE_TIME : public UTL_PROPERTY_FLOAT_PM1D {
public:
  VIS16_TMU_PR_READ_GATE_TIME (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, MIN_GATE_TIME) {}
  void GetConstraints (double& min, double& max) const { min = MIN_GATE_TIME; max = MAX_GATE_TIME; }

  void Read (const utl_IPinML& pins, FloatM1D& invalue)
  {
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (invalue, piter);
    CSCInstrumentType *instrument = TMU_VIS16_DRIVER::GetInstrumentPtr();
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

class VIS16_TMU_PR_READ_RESOLUTION : public UTL_PROPERTY_FLOAT_PM1D {
public:
  VIS16_TMU_PR_READ_RESOLUTION (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, 0.024) {}  // 1/6.7
  void GetConstraints (double& min, double& max) const { min = 0.024; max = 1.0e+7; }

  void Read (const utl_IPinML& pins, FloatM1D& invalue)
  {
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (invalue, piter);
    CSCInstrumentType *instrument = TMU_VIS16_DRIVER::GetInstrumentPtr();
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

class VIS16_TMU_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S {
public:
  VIS16_TMU_PR_TIMEOUT (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_FLOAT_S (propertyId, usageFlags, 1.0) {}
  void GetConstraints (double& min, double& max) const { min = 0.0; max = 120.0; }
};

/////////////////////////////////////////////////////////////////////////////////////////////////////

// Connect
static VIS16_TMU_PR_RANGE_VMAX*  Vis16TmuRangeVMax  = NULL;
static VIS16_TMU_PR_RANGE_VMIN*  Vis16TmuRangeVMin  = NULL;
static VIS16_TMU_PR_I*  Vis16TmuRangeIMax  = NULL;
static VIS16_TMU_PR_I*  Vis16TmuRangeIMin  = NULL;
static VIS16_TMU_PR_LEVEL_STATE* Vis16TmuLevelState = NULL;

// Levels
static VIS16_TMU_PR_VOH* Vis16TmuVoh = NULL;
static VIS16_TMU_PR_VOL* Vis16TmuVol = NULL;

static VIS16_TMU_PR_I* Vis16TmuIoh = NULL;
static VIS16_TMU_PR_I* Vis16TmuIol = NULL;

static VIS16_TMU_PR_TEST_STATE* Vis16TmuTestState = NULL;

// Triggers
static VIS16_TMU_PR_TRIGGER_TYPE*       Vis16TmuTriggerType  = NULL;
static VIS16_TMU_PR_TRIGGER_EDGE*       Vis16TmuTriggerEdge  = NULL;
static VIS16_TMU_PR_TRIGGER_SYNC*       Vis16TmuTriggerSync  = NULL;
static VIS16_TMU_PR_TRIGGER_SYNC_LINE*  Vis16TmuTriggerSyncLine   = NULL;
static VIS16_TMU_PR_TRIGGER_TIME_DELAY* Vis16TmuTriggerTimeDelay  = NULL;

//  Measure
static VIS16_TMU_PR_INVALID_MEASURE_VALUE* Vis16TmuMeasureInvalid  = NULL;
static VIS16_TMU_PR_MEASURE_TYPE*          Vis16TmuMeasureType     = NULL;
static VIS16_TMU_PR_MEASURE_MODE*          Vis16TmuMeasureMode     = NULL;
static VIS16_TMU_PR_START_COMPARATOR*      Vis16TmuStartComparator = NULL;
static VIS16_TMU_PR_STOP_COMPARATOR*       Vis16TmuStopComparator  = NULL;
static VIS16_TMU_PR_START_EDGE*            Vis16TmuStartEdge       = NULL;
static VIS16_TMU_PR_STOP_EDGE*             Vis16TmuStopEdge        = NULL;
static VIS16_TMU_PR_MEASURE_TRIGGER_MODE*  Vis16TmuMeasureTriggerMode = NULL;

static VIS16_TMU_PR_DIGITAL_FREQ_COUNT* Vis16TmuPulseCount = NULL;
static VIS16_TMU_PR_READ_GATE_TIME*     Vis16TmuGateTime   = NULL;
static VIS16_TMU_PR_READ_RESOLUTION*    Vis16TmuResolution = NULL;

//  Miscellaneous
static VIS16_TMU_PR_TIMEOUT* Vis16TmuTimeout = NULL;

int TMU_VIS16_DRIVER::hwType = 0;

CSCInstrumentType * TMU_VIS16_DRIVER::m_instrument = 0;

//-----------------------------------------------------------------------------------------------------
//-----------------------------                  Connect                  -----------------------------
//-----------------------------------------------------------------------------------------------------

class VIS16_TMU_PR_RANGE_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  VIS16_TMU_PR_RANGE_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

private:
  void getVRangeMinMax( double &fMax, double &fMin );
  void getIRangeMinMax( double &fMax, double &fMin );
};

void VIS16_TMU_PR_RANGE_SETUP::getVRangeMinMax( double &fMax, double &fMin )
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

void VIS16_TMU_PR_RANGE_SETUP::getIRangeMinMax( double &fMax, double &fMin )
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

bool VIS16_TMU_PR_RANGE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_TMU_RANGE_STRUCT& st = (const UTL_TMU_RANGE_STRUCT&) value;
  bool isPass(true);

  // Call the validate methods of the atomic properties.
  // Note that this should be done through the Property Manager so that it can save the values
  // into the property cache in the event of data entry when the Write method will not be called.
  // TODO - Is the above still true? In what scenario does this happen?
  switch ( st.Mode ) {
  case TMU_MEASURE_VOLTAGE:
    isPass &= Vis16TmuRangeVMax->Validate( pins, st.Max );
    isPass &= Vis16TmuRangeVMin->Validate( pins, st.Min );
    break;
  case TMU_MEASURE_CURRENT:
    isPass &= Vis16TmuRangeIMax->Validate( pins, st.Max );
    isPass &= Vis16TmuRangeIMin->Validate( pins, st.Min );
    break;
  default:
    {
      isPass = false;
      std::ostringstream msg;
      msg << "Unsupported Mode = " << st.Mode << " (VIS16_TMU_PR_RANGE_SETUP::Validate)";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
    }
  } //switch stmt
  return isPass;
}

void VIS16_TMU_PR_RANGE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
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
      if ( !Vis16TmuRangeVMax->IsRedundant( instance, fMax) || !Vis16TmuRangeVMin->IsRedundant( instance, fMin) ) {
        Vis16TmuLevelState->SetCache( instance, Vis16TmuLevelState->GetCache( instance ) | SL_VOH | SL_VOL );
        Vis16TmuRangeVMax->SetCache( instance, fMax );
        Vis16TmuRangeVMin->SetCache( instance, fMin );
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
      if ( !Vis16TmuRangeIMax->IsRedundant( instance, fMax) || !Vis16TmuRangeIMin->IsRedundant( instance, fMin) ) {
        Vis16TmuLevelState->SetCache( instance, Vis16TmuLevelState->GetCache( instance ) | SL_IOH | SL_IOL );
        Vis16TmuRangeIMax->SetCache( instance, fMax );
        Vis16TmuRangeIMin->SetCache( instance, fMin );
      }
    } // for (piter = pins.Begin(); !piter.End(); piter++)
    break;
  default:
    break;
  }  
}

class VIS16_TMU_PR_CMP_VSTATE : public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CMP_STATE> {
public:
  VIS16_TMU_PR_CMP_VSTATE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CMP_STATE> (propertyId, usageFlags, maxChannels, UTL::TMU_CMP_STATE_LOW) {}

  void Read (const utl_IPinML& pins, TMUCMPStateM1D& invalue)
  {
    utl_IPinMLIter     piter;
    utl_IRWEnumM1DIter viter( invalue, piter);
    CSCInstrumentType *instrument = TMU_VIS16_DRIVER::GetInstrumentPtr();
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

class VIS16_TMU_PR_CMP_ISTATE : public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CMP_STATE> {
public:
  VIS16_TMU_PR_CMP_ISTATE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CMP_STATE> (propertyId, usageFlags, maxChannels, UTL::TMU_CMP_STATE_LOW)  {}

  void Read (const utl_IPinML& pins, TMUCMPStateM1D& invalue)
  {
    utl_IPinMLIter     piter;
    utl_IRWEnumM1DIter viter( invalue, piter);
    CSCInstrumentType *instrument = TMU_VIS16_DRIVER::GetInstrumentPtr();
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

class VIS16_TMU_PR_TEST_CMP_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  VIS16_TMU_PR_TEST_CMP_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

void VIS16_TMU_PR_TEST_CMP_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_TMU_TEST_CMP_STRUCT& st =(const UTL_TMU_TEST_CMP_STRUCT&) value;

  utl_IPinMLIter     piter;
  CSC::DMD::CSCCompareState   cmpState;
  TMUCMPStateS        tmuState;
  int instance;
  
  CSCInstrumentType *instrument = TMU_VIS16_DRIVER::GetInstrumentPtr();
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
        Vis16TmuTestState->SetCache( instance, tmuState == st.State ? UTL::TM_PASS : UTL::TM_FAIL );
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
        Vis16TmuTestState->SetCache( instance, tmuState == st.State ? UTL::TM_PASS : UTL::TM_FAIL );
      } // for (piter = pins.Begin(); !piter.End(); piter++)
    }
    break;
  default:
    {
      std::ostringstream msg;
      msg << "Unsupported Type = " << st.Type << " (VIS16_TMU_PR_TEST_CMP_SETUP::Write)";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
    }
  }  // switch( st.Type )
}

//-----------------------------------------------------------------------------------------------------
//-----------------------------                  Levels V                  ----------------------------
//-----------------------------------------------------------------------------------------------------

class VIS16_TMU_PR_VLEVELS_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  VIS16_TMU_PR_VLEVELS_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

private:
  bool ValidateVLevel( bool high, const utl_IPinML& pins, const FloatM1D& VLevel ) const;
  bool ValidateVLevel( const utl_IPinML& pins, const FloatM1D& VHigh, const FloatM1D& VLow ) const;
};

bool VIS16_TMU_PR_VLEVELS_SETUP::ValidateVLevel( bool high, const utl_IPinML& pins, const FloatM1D& VLevel ) const
{
  bool isPass(true);
  if ( high )
    isPass &= Vis16TmuVoh->Validate( pins, VLevel );
  else
    isPass &= Vis16TmuVol->Validate( pins, VLevel );

  if ( isPass ) {
    utl_IPinMLIter     piter;
    utl_IRFloatM1DIter levelIter( VLevel,  piter );
    int instance;

    for (piter = pins.Begin() ; !piter.End() ; piter++) {
      if ( VRANGE_20V_LIMIT < fabs(*levelIter) ) {
        instance = (*piter).GetInstance();
        double const ioh(Vis16TmuIoh->GetCache(instance));
        double const iol(Vis16TmuIol->GetCache(instance));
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

bool VIS16_TMU_PR_VLEVELS_SETUP::ValidateVLevel( const utl_IPinML& pins, const FloatM1D& VHigh, const FloatM1D& VLow ) const
{
  bool isPass(true);
  isPass &= Vis16TmuVoh->Validate( pins, VHigh );
  isPass &= Vis16TmuVol->Validate( pins, VLow );

  if ( isPass ) {
    utl_IPinMLIter     piter;
    utl_IRFloatM1DIter highIter( VHigh, piter );
    utl_IRFloatM1DIter lowIter(  VLow,  piter );
    int instance;

    for (piter = pins.Begin() ; !piter.End() ; piter++) {
      instance = (*piter).GetInstance();
      double const ioh(Vis16TmuIoh->GetCache(instance));
      double const iol(Vis16TmuIol->GetCache(instance));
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

bool VIS16_TMU_PR_VLEVELS_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_TMU_VLEVELS_STRUCT& st =(const UTL_TMU_VLEVELS_STRUCT&) value;
  bool isPass(true);

  if ( (st.VohHysteresis != UTL_VOID) || (st.VolHysteresis != UTL_VOID) ) {
    isPass = false;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Vis16_tmu does not support hysteresis (VIS16_TMU_PR_VLEVELS_SETUP)",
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
      msg << "Unsupported Task = " << st.Task << " (VIS16_TMU_PR_VLEVELS_SETUP::Validate)";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
    }
  } //switch stmt
  return isPass;
}

void VIS16_TMU_PR_VLEVELS_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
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
        if ( !Vis16TmuVoh->IsRedundant( instance, voh) ) {
          Vis16TmuLevelState->SetCache( instance, Vis16TmuLevelState->GetCache( instance ) | SL_VOH );
          Vis16TmuVoh->SetCache( instance, voh );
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
        if ( !Vis16TmuVol->IsRedundant( instance, vol ) ) {
          Vis16TmuLevelState->SetCache( instance, Vis16TmuLevelState->GetCache( instance ) | SL_VOL );
          Vis16TmuVol->SetCache( instance, vol );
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
        if ( !Vis16TmuVoh->IsRedundant( instance, voh ) ) {
          Vis16TmuLevelState->SetCache( instance, Vis16TmuLevelState->GetCache( instance ) | SL_VOH );
          Vis16TmuVoh->SetCache( instance, voh );
        }
        vol = (*VOLIter);
        if ( !Vis16TmuVol->IsRedundant( instance, vol ) ) {
          Vis16TmuLevelState->SetCache( instance, Vis16TmuLevelState->GetCache( instance ) | SL_VOL );
          Vis16TmuVol->SetCache( instance, vol );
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

class VIS16_TMU_PR_ILEVELS_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  VIS16_TMU_PR_ILEVELS_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

private:
  bool ValidateILevel( bool high, const utl_IPinML& pins, const FloatM1D& ILevel ) const;
  bool ValidateILevel( const utl_IPinML& pins, const FloatM1D& IHigh, const FloatM1D& ILow ) const;
};

bool VIS16_TMU_PR_ILEVELS_SETUP::ValidateILevel( bool high, const utl_IPinML& pins, const FloatM1D& ILevel ) const
{
  bool isPass(true);
  if ( high )
    isPass &= Vis16TmuIoh->Validate( pins, ILevel );
  else
    isPass &= Vis16TmuIol->Validate( pins, ILevel );

  if ( isPass ) {
    utl_IPinMLIter     piter;
    utl_IRFloatM1DIter levelIter( ILevel,  piter );
    int instance;

    for (piter = pins.Begin() ; !piter.End() ; ++piter) {
      double const limitI(IRANGE_100mA_LIMIT * getGangMultiplier(*piter));
      if ( limitI < fabs(*levelIter) ) {
        instance = (*piter).GetInstance();
        double const voh(Vis16TmuVoh->GetCache(instance));
        double const vol(Vis16TmuVol->GetCache(instance));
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

bool VIS16_TMU_PR_ILEVELS_SETUP::ValidateILevel( const utl_IPinML& pins, const FloatM1D& IHigh, const FloatM1D& ILow ) const
{
  bool isPass(true);
  isPass &= Vis16TmuIoh->Validate( pins, IHigh );
  isPass &= Vis16TmuIol->Validate( pins, ILow );

  if ( isPass ) {
    utl_IPinMLIter     piter;
    utl_IRFloatM1DIter highIter( IHigh,  piter );
    utl_IRFloatM1DIter lowIter( ILow,  piter );
    int instance;

    for (piter = pins.Begin() ; !piter.End() ; piter++) {
      instance = (*piter).GetInstance();
      double const voh(Vis16TmuVoh->GetCache(instance));
      double const vol(Vis16TmuVol->GetCache(instance));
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

bool VIS16_TMU_PR_ILEVELS_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_TMU_ILEVELS_STRUCT& st =(const UTL_TMU_ILEVELS_STRUCT&) value;
  bool isPass(true);

  if ( (st.IohHysteresis != UTL_VOID) || (st.IolHysteresis != UTL_VOID) ) {
    isPass = false;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Vis16_tmu does not support hysteresis (VIS16_TMU_PR_ILEVELS_SETUP)",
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
      msg << "Unsupported Task = " << st.Task << " (VIS16_TMU_PR_ILEVELS_SETUP::Validate)";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
    }
  } //switch stmt
  return isPass;
}

void VIS16_TMU_PR_ILEVELS_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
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
        if ( !Vis16TmuIoh->IsRedundant( instance, ioh) ) {
          Vis16TmuLevelState->SetCache( instance, Vis16TmuLevelState->GetCache( instance ) | SL_IOH );
          Vis16TmuIoh->SetCache( instance, ioh );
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
        if ( !Vis16TmuIol->IsRedundant( instance, iol ) ) {
          Vis16TmuLevelState->SetCache( instance, Vis16TmuLevelState->GetCache( instance ) | SL_IOL );
          Vis16TmuIol->SetCache( instance, iol );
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
        if ( !Vis16TmuIoh->IsRedundant( instance, ioh ) ) {
          Vis16TmuLevelState->SetCache( instance, Vis16TmuLevelState->GetCache( instance ) | SL_IOH );
          Vis16TmuIoh->SetCache( instance, ioh );
        }
        iol = (*IOLIter);
        if ( !Vis16TmuIol->IsRedundant( instance, iol ) ) {
          Vis16TmuLevelState->SetCache( instance, Vis16TmuLevelState->GetCache( instance ) | SL_IOL );
          Vis16TmuIol->SetCache( instance, iol );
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

class VIS16_TMU_PR_TRIGGER_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  VIS16_TMU_PR_TRIGGER_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
  
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool VIS16_TMU_PR_TRIGGER_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_TMU_TRIGGER_STRUCT& st = (const UTL_TMU_TRIGGER_STRUCT&)value;
  bool isPass(true);

  switch ( st.Task ) {
  case UTL_TMU_TRIGGER_ON_SYNC_TASK:
    if ( g_isBusSeqSupported && UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording() ) {
      isPass = false;
      std::ostringstream msg;
      msg << "On this system type, VIS16 TMU SetTrigger on SyncRef is not supported in bus sequences.";
      UTL_ErrorValueList errors;
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), *propMgr->GetCurrentPins(), NO_SITES, errors, __FILE__, __LINE__);
      break;
    }

  case UTL_TMU_TRIGGER_TASK:
    isPass &= Vis16TmuTriggerType->Validate( pins, TMUTriggerTypeM1D( pins.GetNumPins(), st.Type.GetScalarValue() ) );
    break;
  default:
    {
      isPass = false;
      std::ostringstream msg;
      msg << "Unsupported Task = " << st.Task << " (VIS16_TMU_PR_TRIGGER_SETUP::Validate)";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
    }
  } // switch(st.Task)
  return( isPass );
}

void VIS16_TMU_PR_TRIGGER_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  CSCInstrumentType *instrument = TMU_VIS16_DRIVER::GetInstrumentPtr();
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
        instrument->tmsIcSetArmTimer( sigrefID, Vis16TmuTriggerTimeDelay->GetCache( instance ),
            Vis16TmuTimeout->GetCache(), vis16::T_Soft );
        instrument->tmsIcSetArm(sigrefID, vis16::Timer);
      }

    Vis16TmuTriggerType->SetCache( pins, TMUTriggerTypeM1D( pins.GetNumPins(), TMU_TRIGGER_IMMEDIATE ) );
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
//        instrument->tmsIcSetArmTimer( sigrefID, Vis16TmuTriggerTimeDelay->GetCache( instance ),
//            Vis16TmuTimeout->GetCache(), vis16::T_Line );
//        instrument->tmsIcSetArm(sigrefID, vis16::Timer);
        
        Vis16TmuTriggerType->SetCache( instance, TMU_TRIGGER_ON_SYNCREF );
        Vis16TmuTriggerEdge->SetCache( instance, edge );
        Vis16TmuTriggerSync->SetCache( instance, st.SyncRef );
        Vis16TmuTriggerSyncLine->SetCache( instance, syncRefLine );
      }
    }
    break;
  }
  default:
    {
      std::ostringstream msg;
      msg << "Unsupported TMU Trigger Type = " << trigType << " (VIS16_TMU_PR_TRIGGER_SETUP::Write)";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
    }
    return;
  } // switch( trigType )
}

class VIS16_TMU_PR_TRIGGER_DELAY_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  VIS16_TMU_PR_TRIGGER_DELAY_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
  
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool VIS16_TMU_PR_TRIGGER_DELAY_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_TMU_TRIGGER_DELAY_STRUCT& st = (const UTL_TMU_TRIGGER_DELAY_STRUCT&)value;
  bool isPass(true);

  switch ( st.Task ) {
  case UTL_TMU_TIME_DELAY_TASK:
    isPass &= Vis16TmuTriggerTimeDelay->Validate( pins, st.TimeDelay );
    break;
  default:
    {
      isPass = false;
      std::ostringstream msg;
      msg << "Unsupported Task = " << st.Task << " (VIS16_TMU_PR_TRIGGER_DELAY_SETUP::Validate)";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
    }
  } // switch(st.Task)
  return isPass;
}

void VIS16_TMU_PR_TRIGGER_DELAY_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_TMU_TRIGGER_DELAY_STRUCT& st = (const UTL_TMU_TRIGGER_DELAY_STRUCT&)value;
  utl_IPinMLIter piter;

  switch ( st.Task ) {
  case UTL_TMU_TIME_DELAY_TASK: {
      utl_IRFloatM1DIter parameter(st.TimeDelay, piter);
      for (piter = pins.Begin() ; !piter.End() ; piter++)
        Vis16TmuTriggerTimeDelay->SetCache ( (*piter).GetInstance(), *parameter );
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
    double fTimeOut = Vis16TmuTimeout->GetCache();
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
      result = Vis16TmuMeasureInvalid->GetCache( instance );
    else
      result = instrument->tmsIcGetMeasData( sigrefID );
  }
  UTL_DMD_HANDLE_EXCEPTIONS( instance, FloatS( 0.0 ) )
}

void getMeasureData(const utl_IPinML& pins, FloatM1D& result)
{
  CSCInstrumentType *instrument = TMU_VIS16_DRIVER::GetInstrumentPtr();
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
      if ( Vis16TmuMeasureType->GetCache( instance ) == UTL::TMU_MEASURE_FREQUENCY ) {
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

  Vis16TmuPulseCount->SetCache( nInstance, pulseCount );
  return ( pulseCount * 1.1 / expectedFreq ); // 10% tolerance
}

class VIS16_TMU_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  VIS16_TMU_PR_MEASURE_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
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

bool VIS16_TMU_PR_MEASURE_SETUP::setLevel( LEVEL_STATE level, utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID, int instance)
{
  double levelCache, rangeCache;
  int nState = Vis16TmuLevelState->GetCache( instance );
  switch ( level ) {
  case SL_VOH:
    if ( ( nState & SL_VOH ) > 0 ) {
      levelCache = Vis16TmuVoh->GetCache( instance );
      rangeCache = Vis16TmuRangeVMax->GetCache( instance );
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
      Vis16TmuLevelState->SetCache( instance, nState & SL_VOH_CLEAR );
    }
    break;
  case SL_VOL:
    if ( ( nState & SL_VOL ) > 0 ) {
      levelCache = Vis16TmuVol->GetCache( instance );
      rangeCache = Vis16TmuRangeVMax->GetCache( instance );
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
      Vis16TmuLevelState->SetCache( instance, nState & SL_VOL_CLEAR );
    }
    break;
  case SL_IOH:
    if ( ( nState & SL_IOH ) > 0 ) {
      levelCache = Vis16TmuIoh->GetCache( instance );
      rangeCache = Vis16TmuRangeIMax->GetCache( instance );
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
      Vis16TmuLevelState->SetCache( instance, nState & SL_IOH_CLEAR );
    }
    break;
  case SL_IOL:
    if ( ( nState & SL_IOL ) > 0 ) {
      levelCache = Vis16TmuIol->GetCache( instance );
      rangeCache = Vis16TmuRangeIMax->GetCache( instance );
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
      Vis16TmuLevelState->SetCache( instance, nState & SL_IOL_CLEAR );
    }
    break;
  default:
    return false;
  }
  return true;
}

bool VIS16_TMU_PR_MEASURE_SETUP::setFrequencyMeasure(utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID,
                  int instance, const TMUEdgeTypeS& Edge, double period)
{
  if ( Vis16TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_VOLTAGE ) {
    if ( !setLevel( SL_VOL, piter, instrument, sigrefID, instance )
        || !setLevel( SL_VOH, piter, instrument, sigrefID, instance ) )
      return false;

    instrument->tmsSetStartLine( sigrefID, vis16::CompHysVTrg );
    instrument->tmsSetStopLine( sigrefID, vis16::CompHysVTrg );
  } else { // if( Vis16TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_CURRENT )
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
  Vis16TmuStartEdge->SetCache( instance, Edge );
  Vis16TmuStopEdge->SetCache( instance, Edge );

  Vis16TmuTimeout->SetCache( period * 2 );
  Vis16TmuMeasureType->SetCache( instance, UTL::TMU_MEASURE_FREQUENCY );

  return true;
}

bool VIS16_TMU_PR_MEASURE_SETUP::setPeriodMeasure(utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID,
                  int instance, const TMUEdgeTypeS& Edge, double period)
{
  if ( Vis16TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_VOLTAGE ) {
    if ( !setLevel( SL_VOL, piter, instrument, sigrefID, instance )
        || !setLevel( SL_VOH, piter, instrument, sigrefID, instance ) )
      return false;

    instrument->tmsSetStartLine( sigrefID, vis16::CompHysVTrg );
    instrument->tmsSetStopLine( sigrefID, vis16::CompHysVTrg );
  } else { // if( Vis16TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_CURRENT )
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
  Vis16TmuStartEdge->SetCache( instance, Edge );
  Vis16TmuStopEdge->SetCache( instance, Edge );

  Vis16TmuTimeout->SetCache( period * 2);
  Vis16TmuMeasureType->SetCache( instance, UTL::TMU_MEASURE_PERIOD );

  return true;
}

bool VIS16_TMU_PR_MEASURE_SETUP::setRiseTimeMeasure(utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID, int instance )
{
  if ( Vis16TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_VOLTAGE ) {
    if ( !setLevel( SL_VOL, piter, instrument, sigrefID, instance )
        || !setLevel( SL_VOH, piter, instrument, sigrefID, instance ) )
      return false;
    instrument->tmsSetStartLine( sigrefID, vis16::CompV2Trg );
    instrument->tmsSetStopLine( sigrefID,vis16::CompV1Trg );
  } else { // if( Vis16TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_CURRENT )
    if( !setLevel( SL_IOL, piter, instrument, sigrefID, instance )
        || !setLevel( SL_IOH, piter, instrument, sigrefID, instance ) )
      return false;
    instrument->tmsSetStartLine( sigrefID, vis16::CompI2Trg );
    instrument->tmsSetStopLine( sigrefID, vis16::CompI1Trg );
  }
  instrument->tmsIcSetStartSlope( sigrefID, CSC::DMD::POSITIVE );
  instrument->tmsIcSetStopSlope( sigrefID, CSC::DMD::POSITIVE );

  Vis16TmuMeasureType->SetCache( instance, UTL::TMU_MEASURE_RISE_TIME );
  Vis16TmuStartComparator->SetCache( instance, UTL::TMU_CMP_LOW );
  Vis16TmuStopComparator->SetCache( instance, UTL::TMU_CMP_HIGH );
  Vis16TmuStartEdge->SetCache( instance, UTL::TMU_RISING_EDGE );
  Vis16TmuStopEdge->SetCache( instance, UTL::TMU_RISING_EDGE );

  return true;
}

bool VIS16_TMU_PR_MEASURE_SETUP::setFallTimeMeasure(utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID, int instance )
{
  if ( Vis16TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_VOLTAGE ) {
    if ( !setLevel( SL_VOL, piter, instrument, sigrefID, instance )
        || !setLevel( SL_VOH, piter, instrument, sigrefID, instance ) )
      return false;
    instrument->tmsSetStartLine( sigrefID, vis16::CompV1Trg );
    instrument->tmsSetStopLine( sigrefID, vis16::CompV2Trg );
  } else { // if( Vis16TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_CURRENT )
    if ( !setLevel( SL_IOL, piter, instrument, sigrefID, instance )
        || !setLevel( SL_IOH, piter, instrument, sigrefID, instance ) )
      return false;
    instrument->tmsSetStartLine( sigrefID, vis16::CompI1Trg );
    instrument->tmsSetStopLine( sigrefID, vis16::CompI2Trg );
  }
  instrument->tmsIcSetStartSlope( sigrefID, CSC::DMD::NEGATIVE );
  instrument->tmsIcSetStopSlope( sigrefID, CSC::DMD::NEGATIVE );
  
  Vis16TmuMeasureType->SetCache( instance, UTL::TMU_MEASURE_FALL_TIME );
  Vis16TmuStartComparator->SetCache( instance, UTL::TMU_CMP_HIGH );
  Vis16TmuStopComparator->SetCache( instance, UTL::TMU_CMP_LOW );
  Vis16TmuStartEdge->SetCache( instance, UTL::TMU_FALLING_EDGE );
  Vis16TmuStopEdge->SetCache( instance, UTL::TMU_FALLING_EDGE );

  return true;
}

bool VIS16_TMU_PR_MEASURE_SETUP::setPulseWidthMeasure(utl_IPinMLIter const &piter, CSCInstrumentType *instrument, csc::SignalID &sigrefID, int instance,
              const UTL_TMU_MEASURE_STRUCT& st)
{
  if ( st.StartEdge == UTL::TMU_RISING_EDGE ) {
    if ( Vis16TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_VOLTAGE ) {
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
    Vis16TmuStartEdge->SetCache( instance, UTL::TMU_RISING_EDGE );
    Vis16TmuStopEdge->SetCache( instance, UTL::TMU_FALLING_EDGE );
  } else { // st.StartEdge == UTL::TMU_FALLING_EDGE
    if ( Vis16TmuMeasureMode->GetCache( instance ) == UTL::TMU_MEASURE_VOLTAGE ) {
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
    Vis16TmuStartEdge->SetCache( instance, UTL::TMU_FALLING_EDGE );
    Vis16TmuStopEdge->SetCache( instance, UTL::TMU_RISING_EDGE );
  }

  Vis16TmuMeasureType->SetCache( instance, UTL::TMU_MEASURE_PULSE_WIDTH );
  Vis16TmuStartComparator->SetCache( instance, st.StartComparator );
  Vis16TmuStopComparator->SetCache( instance, st.StopComparator );
  return true;
}

bool VIS16_TMU_PR_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_TMU_MEASURE_STRUCT& st = (const UTL_TMU_MEASURE_STRUCT&)value;
  bool isPass(true);

  if ( st.Samples != UTL_VOID ) {
    isPass = false;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Vis16_tmu does not support Samples Measurements (VIS16_TMU_PR_MEASURE_SETUP)",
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
          msg << "Invalid Expect Frequency = " << (*expIter) << " (VIS16_TMU_PR_MEASURE_SETUP::Validate)";
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), *piter, errors, __FILE__, __LINE__);
        }
      if ( st.StartEdge != UTL_VOID )
        isPass &= Vis16TmuStartEdge->Validate( pins, EnumM1D<UTL::TMU_EDGE_TYPE>( pins.GetNumPins(), EnumM<UTL::TMU_EDGE_TYPE>( st.StartEdge ) ) );
    }
    break;
  case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK:
  case UTL_TMU_MEASURE_RISETIME_TASK:
  case UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK:
  case UTL_TMU_MEASURE_FALLTIME_TASK:
    break;
  case UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK:
  case UTL_TMU_MEASURE_PULSEWIDTH_TASK:
    isPass &= Vis16TmuStartEdge->Validate( pins, EnumM1D<UTL::TMU_EDGE_TYPE>( pins.GetNumPins(), EnumM<UTL::TMU_EDGE_TYPE>(st.StartEdge) ) );
    isPass &= Vis16TmuStartComparator->Validate( pins, EnumM1D<UTL::TMU_COMPARATOR>( pins.GetNumPins(), EnumM<UTL::TMU_COMPARATOR>(st.StartComparator) ) );
    isPass &= Vis16TmuStopComparator->Validate( pins, EnumM1D<UTL::TMU_COMPARATOR>( pins.GetNumPins(), EnumM<UTL::TMU_COMPARATOR>(st.StopComparator) ) );
    break;
  default:
    {
      isPass = false;
      std::ostringstream msg;
      msg << "Unsupported Task = " << st.Task << " (VIS16_TMU_PR_MEASURE_SETUP::Validate)";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
  } // switch(st.Task)
  return isPass;
}

void VIS16_TMU_PR_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  CSCInstrumentType *instrument = TMU_VIS16_DRIVER::GetInstrumentPtr();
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

class VIS16_TMU_PR_START : public UTL_PROPERTY_INT_PINML {
public:
  VIS16_TMU_PR_START ( TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
     : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

  void Write (const utl_IPinML& pins, const int& value)
  {
    CSCInstrumentType *instrument = TMU_VIS16_DRIVER::GetInstrumentPtr();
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

    csc::SignalID sigrefID(UTL_DMDGetSignalID( pins, TMU_VIS16_DRIVER::GetHardwareType()));

    if ( Vis16TmuMeasureType->GetScalar( pins, measType )
        && Vis16TmuTriggerType->GetScalar( pins, trigType )
        && Vis16TmuTriggerTimeDelay->GetScalar(pins, timeDelayM1D) ) {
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
                instrument->tmsIcSetArmTimer( sigrefID, timeDelay, Vis16TmuTimeout->GetCache(), vis16::T_Line );
                instrument->tmsIcSetArm( sigrefID, vis16::Timer );
              }
//              anBrdIndex.push_back( nBoard );
//            }
          }
        break;
      default:
        {
          std::ostringstream msg;
          msg << "Unsupported TMU Measurement Type = " << measType.GetScalarValue() << " (VIS16_TMU_PR_START::Write)";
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
            switch ( Vis16TmuMeasureType->GetCache( instance ) ) {
//            case TMU_MEASURE_FREQUENCY:
//              instrument->tmsFcTrigger( sigrefID );
//              break;
            case TMU_MEASURE_FREQUENCY:
            case TMU_MEASURE_PERIOD:
//            case TMU_MEASURE_DELAY:
            case TMU_MEASURE_RISE_TIME:
            case TMU_MEASURE_FALL_TIME:
            case TMU_MEASURE_PULSE_WIDTH:
              if ( Vis16TmuTriggerType->GetCache( instance ) == UTL::TMU_TRIGGER_IMMEDIATE )
                instrument->tmsIcTrigger( sigrefID );
              else {
                instrument->tmsIcSetArmTimer( sigrefID, Vis16TmuTriggerTimeDelay->GetCache( instance ),
                    Vis16TmuTimeout->GetCache(), vis16::T_Line );
                instrument->tmsIcSetArm( sigrefID, vis16::Timer );
              }
              break;
            default:
              {
                std::ostringstream msg;
                msg << "Unsupported TMU Measurement Type = " << Vis16TmuMeasureType->GetCache(instance) << " (VIS16_TMU_PR_START::Write)";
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

class VIS16_TMU_PR_READ_MEASURE_AVERAGE : public UTL_PROPERTY_FLOAT_PM1D {
public:
  VIS16_TMU_PR_READ_MEASURE_AVERAGE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, 0.0)  {}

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

class VIS16_TMU_PR_READ_STATUS : public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_STATUS> {
public:
  VIS16_TMU_PR_READ_STATUS (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_STATUS> (propertyId, usageFlags, maxChannels, UTL::TMU_STATUS_MEASURING)
  {
    AddConstraint(UTL::TMU_STATUS_BUSY);
    AddConstraint(UTL::TMU_STATUS_MEASURING);
    AddConstraint(UTL::TMU_STATUS_OVERFLOW );
    AddConstraint(UTL::TMU_STATUS_IDLE );
  }

  void Read (const utl_IPinML& pins, TMUStatusM1D& invalue)
  {
    CSCInstrumentType *instrument = TMU_VIS16_DRIVER::GetInstrumentPtr();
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
        if ( Vis16TmuMeasureType->GetCache( instance ) == UTL::TMU_MEASURE_FREQUENCY )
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

class VIS16_TMU_PR_TIMEOUT_BOOL : public UTL_PROPERTY_BOOL_PM1D {
public:   
  VIS16_TMU_PR_TIMEOUT_BOOL (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
    : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxChannels, false) {}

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

class VIS16_TMU_PR_MEASURE_COUNT_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  VIS16_TMU_PR_MEASURE_COUNT_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool VIS16_TMU_PR_MEASURE_COUNT_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_TMU_MEASURE_COUNT_STRUCT& st = (const UTL_TMU_MEASURE_COUNT_STRUCT&)value;
  bool isPass(true);

  switch ( st.Task ) {
  case UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK:
    isPass &= Vis16TmuPulseCount->Validate( pins, st.PulseCount );
    isPass &= Vis16TmuResolution->Validate( pins, st.Expected );
    break;
  case UTL_TMU_SYNC_MEASURE_FREQUENCY_BY_COUNT_TASK:
    isPass = false;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Synchronous measurements are not supported (VIS16_TMU_PR_MEASURE_COUNT_SETUP)", NO_SITES, UTL_VOID, __FILE__, __LINE__);
    break;
  default:
    {
      isPass = false;
      std::ostringstream msg;
      msg << "Unsupported Task = " << st.Task << " (VIS16_TMU_PR_MEASURE_COUNT_SETUP::Validate)";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
  } // switch(st.Task)
  return isPass;
}

void VIS16_TMU_PR_MEASURE_COUNT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_TMU_MEASURE_COUNT_STRUCT& st = (const UTL_TMU_MEASURE_COUNT_STRUCT&)value;

  switch ( st.Task ) {
  case UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK: {
      CSCInstrumentType *instrument = TMU_VIS16_DRIVER::GetInstrumentPtr();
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
            int nState = Vis16TmuLevelState->GetCache( instance );
            double levelCacheHi, levelCacheLo, rangeCache;
            if ( ( nState & SL_VOH ) > 0 ) {
              levelCacheHi = Vis16TmuVoh->GetCache( instance );
              rangeCache = Vis16TmuRangeVMax->GetCache( instance );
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
              levelCacheLo = Vis16TmuVol->GetCache( instance );
              rangeCache = Vis16TmuRangeVMax->GetCache( instance );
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
                Vis16TmuLevelState->SetCache( instance, nState & SL_VOH_CLEAR );
              }
              if ( ( nState & SL_VOL ) > 0 ) {
                instrument->setVLimitLo( sigrefID, levelCacheLo, rangeCache );
                Vis16TmuLevelState->SetCache( instance, nState & SL_VOL_CLEAR );
              }
              instrument->tmsSetStartLine( sigrefID, vis16::CompHysVTrg );
              instrument->tmsFcSetMeasPeriod( sigrefID, period );
              instrument->tmsFcTrigger( sigrefID );
            }
            UTL_DMD_HANDLE_EXCEPTIONS( *piter, FloatS( 0.0 ) )

            Vis16TmuGateTime->SetCache( instance, period );
            Vis16TmuResolution->SetCache( instance, *expIter );
            Vis16TmuMeasureType->SetCache( instance, UTL::TMU_MEASURE_FREQUENCY_COUNTER );
            Vis16TmuTimeout->SetCache( period * 2 );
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
              double fTimeOut = Vis16TmuTimeout->GetCache();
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
              std::cout << "VIS16_TMU_PR_MEASURE_COUNT_SETUP::Write site " << site << " instance " << instance << " sigrefID 0x" << std::hex << sigrefID << std::dec
                        << " tmsStatus " << tmsStatus << " fElapsed " << fElapsed << " counter " << counter << std::endl;
#endif
              if ( (tmsStatus & CSC::DMD::TMS_OVERFLOW) || (fElapsed >= fTimeOut) || (UTL_DRIVER_MANAGER::NotInReset() == false) ) // timeout
                *riter = Vis16TmuMeasureInvalid->GetCache( instance );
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
//-----------------------                   VIS16_TMU Init                    -------------------------
//-----------------------------------------------------------------------------------------------------

class VIS16_TMU_PR_INITIALIZE : public UTL_PROPERTY_INT_PINML {
public:
  VIS16_TMU_PR_INITIALIZE ( TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

  void Write (const utl_IPinML& pins, const int& value)
  {
    CSCInstrumentType *instrument = TMU_VIS16_DRIVER::GetInstrumentPtr();
    if (!instrument) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
      return;
    }

    utl_IPinMLIter piter;
    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites

    Vis16TmuTimeout->SetCache(1.0);

    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      for (piter = pins.Begin( site ); !piter.End(); piter++) {
        try {
          csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
          int instance = (*piter).GetInstance();
          double const gangMultiplier(getGangMultiplier(*piter));
#if DEBUG_FLAG
          utl_PinM pin(utl_PinM::GetInternal(UTL_GetPinMFromPgid((*piter).GetPgid())));
          std::cout << "VIS16_TMU_PR_INITIALIZE[" << pin.GetChannelName(piter->GetSite())
                    << "]: Pin[" << (*piter).GetPinName() << "] Site[" << (*piter).GetSite()
                    << "] Instance[" << instance << "]"
                    << std::endl;
#endif

      //--------Connect
          instrument->setVLimitHi( sigrefID, VOH_DFLT, VIS16_VFORCE_RANGE_2V );
          instrument->setVLimitLo( sigrefID, VOL_DFLT, VIS16_VFORCE_RANGE_2V );
          instrument->setILimitHi( sigrefID, IOH_DFLT, VIS16_IRANGE_100MA );
          instrument->setILimitLo( sigrefID, IOL_DFLT, VIS16_IRANGE_100MA );
      
          Vis16TmuRangeVMax->SetCache( instance, VIS16_VFORCE_RANGE_2V );
          Vis16TmuRangeVMin->SetCache( instance, -VIS16_VFORCE_RANGE_2V );
          Vis16TmuRangeIMax->SetCache( instance, VIS16_IRANGE_100MA * gangMultiplier );
          Vis16TmuRangeIMin->SetCache( instance, -VIS16_IRANGE_100MA * gangMultiplier );
          Vis16TmuLevelState->SetCache( instance, 0 );
      
      //--------Levels
          Vis16TmuVoh->SetCache( instance, VOH_DFLT );
          Vis16TmuVol->SetCache( instance, VOL_DFLT );
      
          Vis16TmuIoh->SetCache( instance, IOH_DFLT * gangMultiplier );
          Vis16TmuIol->SetCache( instance, IOL_DFLT * gangMultiplier );
      
      //---------Trigger
          StringS const &syncRefName ( Vis16TmuTriggerSync->GetCache( instance ) );
          if ( syncRefName != "" ) {
            int const dmdSite = UTL_DMDSites::getDMDSite(site);
            int syncRefLine(Vis16TmuTriggerSyncLine->GetCache( instance ));
            instrument->disconnectSyncEvent( sigrefID, dmdSite, CSC::DMD::EVTTYPE_VIS16_TMU_ARM, syncRefLine );
            Vis16TmuTriggerSync->SetCache( instance, "" );
          }
      
          // Set the pin to Trigger Immediate mode
          instrument->tmsIcSetArmTimer( sigrefID, TIME_DELAY_DFLT, Vis16TmuTimeout->GetCache(), vis16::T_Soft );
          instrument->tmsIcSetArm( sigrefID, vis16::Timer );
      
          Vis16TmuTriggerEdge->SetCache( instance, UTL::TMU_RISING_EDGE );
          Vis16TmuTriggerTimeDelay->SetCache( instance, TIME_DELAY_DFLT );
          Vis16TmuTriggerType->SetCache( instance, UTL::TMU_TRIGGER_IMMEDIATE );
          Vis16TmuMeasureTriggerMode->SetCache( instance, UTL::TMU_TRIGGER_NOW );
      
      //---------Measure
          instrument->tmsSetStartLine( sigrefID, vis16::CompI2Trg );
          instrument->tmsSetStopLine( sigrefID,vis16::CompI1Trg );
          instrument->tmsIcSetStartSlope( sigrefID, CSC::DMD::POSITIVE );
          instrument->tmsIcSetStopSlope( sigrefID, CSC::DMD::POSITIVE );
          
          Vis16TmuMeasureInvalid->SetCache ( instance, UTL_FAIL_VALUE );
          Vis16TmuMeasureType->SetCache( instance, UTL::TMU_MEASURE_RISE_TIME );
          Vis16TmuMeasureMode->SetCache( instance, UTL::TMU_MEASURE_VOLTAGE );
          Vis16TmuStartComparator->SetCache( instance, UTL::TMU_CMP_LOW );
          Vis16TmuStopComparator->SetCache( instance, UTL::TMU_CMP_HIGH );
          Vis16TmuStartEdge->SetCache( instance, UTL::TMU_RISING_EDGE );
          Vis16TmuStopEdge->SetCache( instance, UTL::TMU_RISING_EDGE );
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

class VIS16_TMU_GDT_Instrument : public UTL_TMU_GDT_Instrument {
public:
  VIS16_TMU_GDT_Instrument( int hw_type ) : UTL_TMU_GDT_Instrument( hw_type )
  {
    if ( DEBUG_FLAG ) std::cout << "\n *****     Created VIS16_TMU_GDT_Instrument : hardware type " << hw_type << std::endl;
  }

  ~VIS16_TMU_GDT_Instrument()
  { }

  virtual void InitializeSpecific( void );
};

void VIS16_TMU_GDT_Instrument::InitializeSpecific( void )
{
  //  register the GDT panel for the hardware types

  RegisterPanel( IU_NAME, TMU_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_VIS16_TMU_Link", "VIS16_TMU.xml", "VIS16_TMU", GetHardwareType() ) );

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

// TMU_VIS16_DRIVER class
// driver name is the unique driver directory name
TMU_VIS16_DRIVER::TMU_VIS16_DRIVER() :
  UTL_DRIVER(IU_NAME, "tmu", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register all supported hardware types
  // Register same HWtype as in idrivers/vi/vis16
  hwType = RegisterHardwareType(UTL_DMD_HWTYPE_VIS16);
}

void TMU_VIS16_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || (testerType.compare("PHX") && testerType.compare("DMD")))
    return; // no tester type found (when no user_config) or unsupported tester type

  // resources already registered in idrivers/vi/vis16

  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int maxChannels(translator.getMaxPhysicalSlotsPerCage() * MAX_CHANNELS_PER_BOARD_VIS16);

  // Register properties here.
  // Diamond (D10/DMD) systems do not support Data Sequencer (SEQ Recordings). Diamondx (PHoeniX/DMDx) systems do support Data Sequencer.
  // Properties that perform a read need the attribute UTL_PROPERTY_WITHOUT_GLOBAL_SS until the method can be re-implemented to avoid
  // performing the read so that bus sequences will not be precluded from using the property with VIS16 resources. Methods that depend
  // on Status Poller reads are allowed to be used in bus sequences.
  g_isBusSeqSupported = (0 != testerType.compare("DMD"));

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

  RegisterProperty ( new VIS16_TMU_PR_RANGE_SETUP          ( TMU_PR_RANGE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty ( new VIS16_TMU_PR_VLEVELS_SETUP        ( TMU_PR_VLEVELS_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty ( new VIS16_TMU_PR_ILEVELS_SETUP        ( TMU_PR_ILEVELS_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty ( new VIS16_TMU_PR_TEST_CMP_SETUP       ( TMU_PR_TEST_CMP_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty ( new VIS16_TMU_PR_TRIGGER_SETUP        ( TMU_PR_TRIGGER_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty ( new VIS16_TMU_PR_TRIGGER_DELAY_SETUP  ( TMU_PR_TRIGGER_DELAY_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty ( new VIS16_TMU_PR_MEASURE_SETUP        ( TMU_PR_MEASURE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty ( new VIS16_TMU_PR_MEASURE_COUNT_SETUP  ( TMU_PR_MEASURE_COUNT_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
 
//------------Connect
  RegisterProperty ( Vis16TmuRangeVMax  = new VIS16_TMU_PR_RANGE_VMAX  ( TMU_PR_RANGE_VMAX,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty ( Vis16TmuRangeVMin  = new VIS16_TMU_PR_RANGE_VMIN  ( TMU_PR_RANGE_VMIN,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty ( Vis16TmuRangeIMax  = new VIS16_TMU_PR_I           ( TMU_PR_RANGE_IMAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxChannels, VIS16_IRANGE_100MA));
  RegisterProperty ( Vis16TmuRangeIMin  = new VIS16_TMU_PR_I           ( TMU_PR_RANGE_IMIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxChannels, -VIS16_IRANGE_100MA));
    
//------------Levels
  RegisterProperty ( Vis16TmuVoh  = new VIS16_TMU_PR_VOH    ( TMU_PR_VOH,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty ( Vis16TmuVol  = new VIS16_TMU_PR_VOL    ( TMU_PR_VOL,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));

  RegisterProperty ( Vis16TmuIoh  = new VIS16_TMU_PR_I      ( TMU_PR_IOH, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxChannels, IOH_DFLT));
  RegisterProperty ( Vis16TmuIol  = new VIS16_TMU_PR_I      ( TMU_PR_IOL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxChannels, IOL_DFLT));

                    Vis16TmuLevelState  = new VIS16_TMU_PR_LEVEL_STATE ( NUM_TMU_PROPS + 1, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels);
  RegisterProperty ( Vis16TmuTestState  = new VIS16_TMU_PR_TEST_STATE  ( TMU_PR_TEST_STATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty (                      new VIS16_TMU_PR_CMP_VSTATE  ( TMU_PR_CMP_VSTATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxChannels));
  RegisterProperty (                      new VIS16_TMU_PR_CMP_ISTATE  ( TMU_PR_CMP_ISTATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxChannels));

//------------Triggers
  RegisterProperty ( Vis16TmuTriggerType  = new VIS16_TMU_PR_TRIGGER_TYPE  (TMU_PR_TRIGGER_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty ( Vis16TmuTriggerEdge  = new VIS16_TMU_PR_TRIGGER_EDGE  (TMU_PR_TRIGGER_EDGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty ( Vis16TmuTriggerSync  = new VIS16_TMU_PR_TRIGGER_SYNC  (TMU_PR_TRIGGER_SYNC, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty ( Vis16TmuTriggerSyncLine  = new VIS16_TMU_PR_TRIGGER_SYNC_LINE  (TMU_PR_TRIGGER_SYNC_LINE,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty ( Vis16TmuTriggerTimeDelay = new VIS16_TMU_PR_TRIGGER_TIME_DELAY (TMU_PR_TRIGGER_TIME_DELAY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));

//------------Measure
  RegisterProperty ( Vis16TmuMeasureInvalid      = new VIS16_TMU_PR_INVALID_MEASURE_VALUE (TMU_PR_INVALID_MEASURE_VALUE,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels));
  RegisterProperty ( Vis16TmuMeasureType         = new VIS16_TMU_PR_MEASURE_TYPE          (TMU_PR_MEASURE_TYPE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty ( Vis16TmuMeasureMode         = new VIS16_TMU_PR_MEASURE_MODE          (TMU_PR_MEASURE_MODE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty ( Vis16TmuStartComparator     = new VIS16_TMU_PR_START_COMPARATOR      (TMU_PR_START_COMPARATOR,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty ( Vis16TmuStopComparator      = new VIS16_TMU_PR_STOP_COMPARATOR       (TMU_PR_STOP_COMPARATOR,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty ( Vis16TmuStartEdge           = new VIS16_TMU_PR_START_EDGE            (TMU_PR_START_EDGE,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty ( Vis16TmuStopEdge            = new VIS16_TMU_PR_STOP_EDGE             (TMU_PR_STOP_EDGE,         (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty ( Vis16TmuMeasureTriggerMode  = new VIS16_TMU_PR_MEASURE_TRIGGER_MODE  (TMU_PR_MEASURE_TRIGGER_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty ( Vis16TmuPulseCount          = new VIS16_TMU_PR_DIGITAL_FREQ_COUNT    (TMU_PR_DIGITAL_FREQ_COUNT,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxChannels));
  RegisterProperty ( Vis16TmuGateTime            = new VIS16_TMU_PR_READ_GATE_TIME        (TMU_READ_GATE_TIME,          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxChannels));
  RegisterProperty ( Vis16TmuResolution          = new VIS16_TMU_PR_READ_RESOLUTION       (TMU_PR_READ_RESOLUTION,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxChannels));
  RegisterProperty ( new VIS16_TMU_PR_READ_STATUS          (TMU_PR_READ_STATUS,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxChannels));
  RegisterProperty ( new VIS16_TMU_PR_READ_MEASURE_AVERAGE (TMU_PR_READ_AVERAGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxChannels));
  RegisterProperty ( new VIS16_TMU_PR_TIMEOUT_BOOL         (TMU_PR_TIMEOUT_BOOL, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxChannels));
  RegisterProperty ( new VIS16_TMU_PR_START                (TMU_PR_START,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));

//------------Misc
  RegisterProperty ( Vis16TmuTimeout = new VIS16_TMU_PR_TIMEOUT ( TMU_PR_TIMEOUT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty ( new VIS16_TMU_PR_INITIALIZE ( TMU_PR_INITIALIZE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_CACHE +  UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_GLOBAL_SS)));

  //
  //  register the GDT instrument for the hardware type
  //
  RegisterGDTInstrument( new VIS16_TMU_GDT_Instrument( hwType ) );
}

void TMU_VIS16_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  std::string boardName(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (boardName.empty())
  //return; // no tester type found (when no user_config)
    boardName = "DMD"; // TODO getSystemConfiguratorName() does not work with all unit tests
  boardName += '_';
  boardName += UTL_DMD_HWTYPE_VIS16;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName.c_str());
}

CSCInstrumentType *TMU_VIS16_DRIVER::GetInstrumentPtr() 
{
    if ( !m_instrument ) {
        m_instrument = UTL_DMDGetInstrumentType(DMD_TYPE);    
    }
    return m_instrument; 
}

void TMU_VIS16_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
  // Note that we are not using m_instrument here, because after the
  // UTL_DRIVER_EVENT_PROGRAM_PINMAP event the instrument pointers will change
  // and that will cause a crash if we save and use a pointer to invalid space.
  CSCInstrumentType * instrument = UTL_DMDGetInstrumentType(DMD_TYPE);

#if DEBUG_FLAG
  std::cout << "@ TMU_VIS16_DRIVER::ProcessEvent(" << driver_event << "), instrument = " << instrument << std::endl;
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
      Vis16TmuRangeVMax->InitializeCache();
      Vis16TmuRangeVMin->InitializeCache();
      Vis16TmuRangeIMax->InitializeCache();
      Vis16TmuRangeIMin->InitializeCache();
      Vis16TmuLevelState->InitializeCache();
    
    //--------Levels
      Vis16TmuVoh->InitializeCache();
      Vis16TmuVol->InitializeCache();
  
      Vis16TmuIoh->InitializeCache();
      Vis16TmuIol->InitializeCache();
    
    //---------Measure
      Vis16TmuMeasureInvalid->InitializeCache();
      Vis16TmuMeasureType->InitializeCache();
      Vis16TmuMeasureMode->InitializeCache();
      Vis16TmuStartComparator->InitializeCache();
      Vis16TmuStopComparator->InitializeCache();
      Vis16TmuStartEdge->InitializeCache();
      Vis16TmuStopEdge->InitializeCache();
      Vis16TmuTriggerEdge->InitializeCache();
      Vis16TmuMeasureTriggerMode->InitializeCache();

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

int TMU_VIS16_DRIVER::GetHardwareType() { return hwType; }

//**************************************************************************************************
namespace {
  // TMU_VIS16 is a plugin idriver. It is loaded by our instrument ConfigDriver.
  // This eliminates the "extern C get_<>_driver_instance() method.
  class TMU_VIS16Factory : public UTL_DRIVER_MANAGER::PluginFactory<TMU_VIS16_DRIVER> {
  public:
    TMU_VIS16Factory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<TMU_VIS16_DRIVER>(IU_NAME) {
      propMgr = getPropertyManager();
    }
    ~TMU_VIS16Factory() {}
  };
  TMU_VIS16Factory myFac;  // Our load-time instantiator. Replaces the extern C get_driver interface.
}
//**************************************************************************************************
