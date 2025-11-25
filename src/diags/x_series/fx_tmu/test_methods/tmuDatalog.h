////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2007 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
///////////////////////////////////////////////////////////////////////
//
// Module:  tmuDatalog.h
//
// Purpose: Common datalog functions used by multiple Tmu checker methods
//
// Functions in this file can be called from all other .cxx files
// which are in the same ".evso" (i.e. listed in the same .tmk file).
//
// This avoids duplicate copies of the functions in every .cxx file.
// This is intended to reduce maintenance and avoid errors, caused by
// changing one copy of the function and forgetting another.
//
// History:
//
///////////////////////////////////////////////////////////////////////
#ifndef   INCLUDED_TMUDATALOG_H
#define   INCLUDED_TMUDATALOG_H

#include "tmuChecker.h"

//---------------------------------------------------------------------
// DATALOG FUNCTIONS in tmuDatalog.cxx
//---------------------------------------------------------------------
extern bool EVc_DataLog_Freq     (float Actual_Freq      , float Freq_standar);
extern bool EVc_DataLog_Freq2    (float Actual_Freq      , float Freq_standar, const unsigned int num_events, const char *comment);
extern bool EVc_DataLog_Period   (float Actual_Period    , float Period_standar);
extern bool EVc_DataLog_Pulse    (float Actual_Pulse     , float Pulse_standar);
extern bool EVc_DataLog_RiseTime (float Actual_RiseTime  , float RiseTime_standar);
extern bool EVc_DataLog_FallTime (float Actual_FallTime  , float FallTime_standar);

//---------------------------------------------------------------------
// GLOBAL ARRAYS AND VARIABLES in tmuDatalog.cxx
//---------------------------------------------------------------------
extern const char *tmuck_Arm_name[];       // enum MSD_TMU_ARM
extern const char *Tmbd_edge_name[];       // enum MSD_TMU_EDGE
extern const char *Tmbd_filter_names[];    // enum MSD_TMU_FILTER 
extern const char *tmuck_path_name[];      // enum MSD_TMU_PATH 

///////////////////////////////////////////////////////////
// Container Structure for test parameters and Limits

typedef struct {
  const char*  freqName;
  double minLimit;
  double target;
  double maxLimit;
  int    selfTestPeriod;
  int    selfTestPulse;
} t_testParameters;

//---------------------------------------------------------------------
// GLOBAL LIMITS
// --------------------------------------------------------------------

// t_testParameters[] for the Connectivity (aka Function) test
// SPR 116694 Removed averaging (was 10000) with tight limits,
// changed to single measurement with loose limits for SN 11380033
#define CONNECTIVITY_TEST_PARAMETERS \
  /* name          minLimit    target       maxLimit   period   pulse */ \
  { "",           83266.667,  83333.333,   83400.000, (12000/30)-1, ( 6000/30)-1 },\
  { "",           83000.000,  83333.333,   83666.666, (12000/30)-1, ( 6000/30)-1 },\
  { "",           83200.000,  83333.333,   83466.666, (12000/30)-1, ( 6000/30)-1 },\
  { "",           83266.667,  83333.333,   83400.000, (12000/30)-1, ( 6000/30)-1 }

// t_testParameters[] for the Frequency test
// SPR 116994 Loose limits for single measurement (non-averaged).
#define FREQUENCY_TEST_PARAMETERS \
  /* name       minLimit      target        maxLimit      period   pulse */ \
  { "16.66MHz", 16000000.000, 16666666.667, 17333333.333, (  60/30)-1, (  30/30)-1 }, \
  { "100KHz",      98100.101,   100100.101,   102100.101, (9990/30)-1, (5010/30)-1 }, \
  { "1MHz",       990101.010,  1010101.010,  1030101.010, ( 990/30)-1, ( 510/30)-1 }, \
  { "8.33MHz",   8000000.000,  8333333.333,  8666666.666, ( 120/30)-1, (  60/30)-1 }

// t_testParameters[] for the Period test (limits approx +-2.5%)
#define PERIOD_TEST_PARAMETERS \
  /* name          minLimit    target       maxLimit   period   pulse */ \
  { "60ns",         58.5E-9,    60.0E-9,     61.5E-9,      1,       0 }, \
  { "10us",       9740.0E-9,  9990.0E-9,  10240.0E-9,    332,     166 }, \
  { "1us",         965.0E-9,   990.0E-9,   1015.0E-9,     32,      16 }, \
  { "120ns",       117.0E-9,   120.0E-9,    123.0E-9,      3,       1 }

// t_testParameters[] for the Auto-retrigger test (limits approx +-2.5%)
#define AUTO_RETRIGGER_PASS_PARAMETERS \
  /* name       minLimit    target       maxLimit period  pulse */ \
  { "60ns",      58.5E-9,    60.0E-9,     61.5E-9,    1,      0    }, \
  { "60ns",      58.5E-9,    60.0E-9,     61.5E-9,    1,      0    }, \
  { "60ns",      58.5E-9,    60.0E-9,     61.5E-9,    1,      0    }, \
  { "60ns",      58.5E-9,    60.0E-9,     61.5E-9,    1,      0    }
     // The last 3 parameter sets (above) are used only for indirect path
     // filter selection.  In other words, effectively not used in this test.

// t_testParameters[] for the Auto-retrigger test
#define AUTO_RETRIGGER_FAIL_PARAMETERS \
  /* name       minLimit    target       maxLimit period  pulse */ \
  { "timeout",       0.0,       0.0,       0.0,       1,      0    }, \
  { "timeout",       0.0,       0.0,       0.0,       1,      0    }, \
  { "timeout",       0.0,       0.0,       0.0,       1,      0    }, \
  { "timeout",       0.0,       0.0,       0.0,       1,      0    }, \
     // The last 3 parameter sets (above) are used only for indirect path
     // filter selection.  In other words, effectively not used in this test.

// t_testParameters[] for the Hysteresis test
#define HYSTERESIS_PASS_PARAMETERS \
  /* name       minLimit    target       maxLimit period  pulse */ \
  { "hyst",       0.090,     0.100,      0.110,    1,      0    }, \
  { "hyst",       0.090,     0.100,      0.110,    1,      0    }, \
  { "hyst",       0.090,     0.100,      0.110,    1,      0    }, \
  { "hyst",       0.090,     0.100,      0.110,    1,      0    }
     // The last 3 parameter sets (above) are used only for indirect path
     // filter selection.  In other words, effectively not used in this test.


// t_testParameters[] for the event skip test
#define EVENT_SKIP_PASS_PARAMETERS \
  /* name      minLimit    target     maxLimit period  pulse */ \
  { "150ns",   140.0E-9,   150.0E-9,   160.0E-9,    9,      4    }, \
  { "150ns",   140.0E-9,   150.0E-9,   160.0E-9,    9,      4    }, \
  { "150ns",   140.0E-9,   150.0E-9,   160.0E-9,    9,      4    }, \
  { "150ns",   140.0E-9,   150.0E-9,   160.0E-9,    9,      4    }
     // The last 3 parameter sets (above) are used only for indirect path
     // filter selection.  In other words, effectively not used in this test.

// t_testParameters[] for the event skip test
#define EVENT_SKIP_FAIL_PARAMETERS \
  /* name       minLimit    target       maxLimit period  pulse */ \
  { "timeout",       0.0,       0.0,       0.0,       9,      4    }, \
  { "timeout",       0.0,       0.0,       0.0,       9,      4    }, \
  { "timeout",       0.0,       0.0,       0.0,       9,      4    }, \
  { "timeout",       0.0,       0.0,       0.0,       9,      4    }, \
     // The last 3 parameter sets (above) are used only for indirect path
     // filter selection.  In other words, effectively not used in this test.

// t_testParameters[] for the DutyCycle test
#if 0
	// Original limit values.
#define PULSEWIDTH_RISINGEDGE_TEST_PARAMETERS                            \
  /* name          minLimit    target       maxLimit   period   pulse*/  \
  { "30ns",        24.0E-9,    30.0E-9,     36.0E-9, (   90/30)-1, (   30/30)-1 },\
  { "3.66us",    2928.0E-9,  3660.0E-9,   4392.0E-9, (10980/30)-1, ( 3660/30)-1 },\
  { "360ns",      288.0E-9,   360.0E-9,    432.0E-9, ( 1080/30)-1, (  360/30)-1 },\
  { "60ns",        54.0E-9,    60.0E-9,     66.0E-9, (  180/30)-1, (   60/30)-1 }
#else
	// SPR 123976 wider limits.  Put these back to original when we figure out
	// what is causing the variations in indirect path PW measurements.
#define PULSEWIDTH_RISINGEDGE_TEST_PARAMETERS                            \
  /* name          minLimit    target       maxLimit   period   pulse*/  \
  { "30ns",        24.0E-9,    30.0E-9,     36.0E-9, (   90/30)-1, (   30/30)-1 },\
  { "3.66us",    2900.0E-9,  3660.0E-9,   4400.0E-9, (10980/30)-1, ( 3660/30)-1 },\
  { "360ns",      280.0E-9,   360.0E-9,    440.0E-9, ( 1080/30)-1, (  360/30)-1 },\
  { "60ns",        50.0E-9,    60.0E-9,     70.0E-9, (  180/30)-1, (   60/30)-1 }
#endif

#if 0
#define PULSEWIDTH_FALLINGEDGE_TEST_PARAMETERS                           \
	// Original limit values.
  /*    Falling Edge    */                                               \
  /* name          minLimit    target       maxLimit   period   pulse*/  \
  { "60ns",        54.0E-9,    60.0E-9,     66.0E-9, (   90/30)-1, (   30/30)-1 },\
  { "7.63us",    6588.0E-9,  7320.0E-9,   8052.0E-9, (10980/30)-1, ( 3660/30)-1 },\
  { "720ns",      648.0E-9,   720.0E-9,    792.0E-9, ( 1080/30)-1, (  360/30)-1 },\
  { "120ns",      114.0E-9,   120.0E-9,    126.0E-9, (  180/30)-1, (   60/30)-1 }
#else
	// SPR 123976 wider limits.  Put these back to original when we figure out
	// what is causing the variations in indirect path PW measurements. 
#define PULSEWIDTH_FALLINGEDGE_TEST_PARAMETERS                           \
  /*    Falling Edge    */                                               \
  /* name          minLimit    target       maxLimit   period   pulse*/  \
  { "60ns",        54.0E-9,    60.0E-9,     66.0E-9, (   90/30)-1, (   30/30)-1 },\
  { "7.63us",    6500.0E-9,  7320.0E-9,   8100.0E-9, (10980/30)-1, ( 3660/30)-1 },\
  { "720ns",      640.0E-9,   720.0E-9,    800.0E-9, ( 1080/30)-1, (  360/30)-1 },\
  { "120ns",      110.0E-9,   120.0E-9,    130.0E-9, (  180/30)-1, (   60/30)-1 }
#endif

extern unsigned int Tmbd_Period_RiseFall_select[4];
extern unsigned int Tmbd_Pulse_RiseFall_select [4];


// t_testParameters[] for the RiseTime and FallTime tests
// SPR 116694 tightened direct limits for diag escape: SN 11380036
#define FALLTIME_TEST_PARAMETERS RISETIME_TEST_PARAMETERS 
#define RISETIME_TEST_PARAMETERS \
  /* name          minLimit    target       maxLimit   period   pulse */ \
  { "",              0.8E-9,     2.05E-9,     3.6E-9,      1,       0 }, \
  { "",           1200.0E-9,  1600.0E-9,   2000.0E-9,  0x14C,    0xA6 }, \
  { "",            100.0E-9,   150.0E-9,    200.0E-9,   0x20,    0x10 }, \
  { "",             10.0E-9,    17.5E-9,     25.0E-9,      3,       1 }

//---------------------------------------------------------------------
// Functions and classes in TmuDatalog.cxx, used by multiple modules
//---------------------------------------------------------------------

///////////////////////////////////////////////////////////
// tmuckConnectPath() is a wrapper for the driver functions
// which require calling different functions for
// the direct/indirect v.s. the 25V/100V paths
//
// tmuckConnectPath() is in tmuDatalog.cxx

MSD_STATUS tmuckConnectPath(
  const EV_Pgid& pin,
  MSD_TMU_PATH tmuPath,
  MSD_TMU_FILTER tmuFilter
);

///////////////////////////////////////////////////////////
// tmuckSetCalpot() is a wrapper for the driver function
//   EVm_SetTMUCalpot(pin, MSD_TMU_WIPER_B, calpotValue);
//
// This function selects which calpot based on tmu path,
// It loads the default value if the calpotValue is -1.
// It waits a constant delay time after changing the calpot.
//
// tmuckSetCalpot() is in tmuDatalog.cxx
MSD_STATUS tmuckSetCalpot(const EV_Pgid& pin, MSD_TMU_PATH tmuPath, int calpotValue);


// These functions are used to determine if a given TMU pin is a start, stop,
// or trigger input.  Start and stop are sometimes referred to as the "A" and
// "B" inputs, respectively.
///////////////////////////////////////////////////////////
// This is a parent class for a generic test which
// which tests one pin at a time, using an evPinIterator
//
// Since this class contains at least one pure virtual function() = 0
// this class can't be instantiated directly,
// it can only be inherited as a base class.




// 
// The following functions and definitions are shared by tmu cal/verify and
// the tmu checker's hysteresis test.
//

enum {
   Comp_Start,
   COMP_VOL = Comp_Start,
   Comp_Stop,
   COMP_VOH = Comp_Stop,
   Comp_Count
};

// Direct Path, Indirect Path, 25V range, 100v range
const int Range_Count = 4;
enum e_Ranges {
   RANGE_DIRECT_2_8V,
   RANGE_INDIRECT_2_8V,
   RANGE_25V,
   RANGE_100V
};

extern void connectOviToTmu(const EV_Pgid& pin);
extern void disconnectOviFromTmu(const EV_Pgid& pin);


extern const char *tmu_input_names[] ;
extern const char *tmu_comparator_names[] ;
extern EV_Pgid pgidSignalMap[];
extern EV_Pgid pgidTriggerMap[];

extern void initSignalMap(void);
extern void initSignalMap(EV_Pgid AllPins, EV_Pgid APins, EV_Pgid TriggerPins);

extern void 
setupOVISequence(int slot, const char *name, int range, double level, int
    rising, int pulse_count = 1);

extern bool
level_search(const EV_Pgid& pgid, int comparator,
    int range, int invert, double ref_level, bool useSelfTest, double
    high_limit, double low_limit, double &midpoint, const char *seqName,
    unsigned int averaging, int wait_count = 10);




class TmbdPinIteratorTest
{
  public:
    char            m_testDesc[256];
    char            m_pinDesc[512];
    MSD_TMU_PATH    m_path;
    MSD_TMU_FILTER  m_filter;
    int             m_calpot;
    double          m_minLimit;
    double          m_maxLimit;

    DCV::DiagCriteriaFlt m_Logger;
    char            m_units;
    int             m_slot;
    int             m_chan;
    EV_Pgid         m_pin;
    bool            m_pinPassed;
    bool            m_testIDbyChannel;

  public:

    ////////////////////////////////////
    // Constructor
    
    TmbdPinIteratorTest(
      const char           *desc,
      char            units,
      MSD_TMU_PATH    tmuPath,
      MSD_TMU_FILTER  tmuFilter,
      int             tmuCalpot,
      double          minLimit,
      double          maxLimit,
	  bool			  testIDbyChannel = false
    ) :
      // the order of initializers here should match the order they're
      // declared in the class, to reduce compiler warnings.
        m_path(tmuPath)
      , m_filter(tmuFilter)
      , m_calpot(tmuCalpot)
      , m_minLimit(minLimit)
      , m_maxLimit(maxLimit)
      , m_units(units)
      , m_testIDbyChannel(testIDbyChannel)
    {
      strncpy(m_testDesc, desc, 255);
      m_testDesc[255] = '\0';
      m_pinDesc[0] = '\0';
      m_Logger.setDisplayType(SlotChanDisplay);
      m_Logger.setChansPerSlot(TMUCK_DLOG_CHANS_PER_SLOT);
      m_Logger.setTestIDIncrement(0);
      m_Logger.setErrorPresent();
      m_Logger.set(EngNotFormat);
      m_Logger.setAttributeColumnWidth(0);

    }; // end Constructor


    // TmbdPinIteratorTest::ConnectBoard() is in tmuDatalog.cxx
    virtual bool ConnectBoard   (const EV_Pgid& pinList);
    virtual bool DisconnectBoard(const EV_Pgid& pinList);

    // TmbdPinIteratorTest::ConnectPin() is in tmuDatalog.cxx
    virtual bool ConnectPin(const EV_Pgid& pin);
    virtual bool DisconnectPin(const EV_Pgid& pin);

    // Pin loop:
    // TmbdPinIteratorTest::TestPinGroup() is in tmuDatalog.cxx
    virtual bool TestPinGroup(const EV_Pgid& pinGroup);

    // Measure, test, and datalog one pin:
    // TmbdPinIteratorTest::TestPin() is not implemented
    // see the derived class, e.g. TmbdOviForceIMeasureV::TestPin()
    // and TmbdOviFVMI::TestPin()
    virtual bool TestPin() = 0;

    virtual void LogResult(int status, double measVal);
    virtual void LogVariance(double v, double min, double max);
    virtual void LogDualResult(unsigned int testID, int status, double measVal);
    virtual void SetTestID(int offset);
    virtual void SetPinDescription(char *modifier = NULL);

    // virtual dtor to take care of compiler warnings.
    virtual ~TmbdPinIteratorTest()  { };

}; // end class TmbdPinIteratorTest


///////////////////////////////////////////////////////////
// This is the class used for the Connectivity test, and
// the parent class for most of the other functional tests,
// starting with the TmbdTrigFunctionTest.
//
// Derived classes include
//   Connectivity, Frequency, Period, etc.

class TmbdFunctionTest
  : public TmbdPinIteratorTest
{
  public:

    // SelfTest values, limits, and selfTest settings.
    // These are selected based on the [filter]
    t_testParameters          m_testParams[4];
    int m_numParams; // Number of elements used in m_testParams

    MSD_TMU_ARM               m_ArmType;
    MSD_TMU_CAL_AC_TEST_RANGE m_selfTestRange;
    int                       m_selfTestPeriod;
    int                       m_selfTestPulse;
    bool                      m_muxMode;
    int                       m_prescaler; // 0 to 4
    MSD_TMU_EDGE              m_startEdge;
    double                    m_Vol;
    double                    m_VolHyst;
    double                    m_Voh;
    double                    m_VohHyst;
    double                    m_Vtrig;
    double                    m_VtrigHyst;

    int                       m_CAPTURED_EVENTS;
    unsigned int              m_skipEvents;
    double                    m_testDelay;
    int                       m_numDatalogs;

  ////////////////////////////
  // Constructor

  TmbdFunctionTest(
      const char*                     desc,
      char                      units,
      MSD_TMU_PATH              tmuPath,
      MSD_TMU_CAL_AC_TEST_RANGE selfTestRange,
      bool                      muxMode,
      t_testParameters          testParams[4],
      MSD_TMU_EDGE              startEdge,
      double                    vol,
      double                    volHyst,
      double                    voh,
      double                    vohHyst,
      double                    vtrig,
      double                    vtrigHyst,
	  bool						testIDbyChannel = false
    ) : TmbdPinIteratorTest(
        /* desc      */ desc,
        /* units     */ units,
        /* tmuPath   */ tmuPath,
        /* filter    */ MSD_TMU_FILTER_100KHZ,
        /* tmuCalpot */ TMUCK_CALPOT_USE_DEFAULT,
        /* minLimit  */ 0.0,
        /* maxLimit  */ 0.0,
		/*           */ testIDbyChannel
      )
      // the order of initializers here should match the order they're
      // declared in the class, to reduce compiler warnings.
      , m_ArmType(MSD_TMU_ARM_ON_STOP)
      , m_selfTestRange(selfTestRange)
      , m_selfTestPeriod(0)
      , m_selfTestPulse(0)
      , m_muxMode(muxMode)
      , m_prescaler(0)
      , m_startEdge(startEdge)
      , m_Vol    (vol)
      , m_VolHyst(vohHyst)
      , m_Voh    (voh)
      , m_VohHyst(vohHyst)
      , m_Vtrig  (vtrig)
      , m_VtrigHyst(vtrigHyst)
      , m_CAPTURED_EVENTS(1)
      , m_skipEvents(0)
      , m_testDelay(0.001)
      , m_numDatalogs(1)
  {
    m_numParams = 4;
    for (int i = 0; i < 4; i++)
      m_testParams[i] = testParams[i];
  };

  virtual bool TestPinGroup(const EV_Pgid& pinGroup);
  virtual bool TestPin();

  virtual bool ConnectPin(const EV_Pgid& pin);
  virtual bool DisconnectPin(const EV_Pgid& pin);

  virtual bool ConnectBoard   (const EV_Pgid&) { return false; };
  virtual bool DisconnectBoard(const EV_Pgid&) { return false; };

  virtual void SetTestID(int offset);
  virtual void SetPinDescription(char *modifier = NULL);

}; // end class TmbdFunctionTest


///////////////////////////////////////////////////////////
// This is the class used for the Trig Connectivity test.

class TmbdTrigFunctionTest
  : public TmbdFunctionTest
{
  public:

  ////////////////////////////
  // Constructor

    TmbdTrigFunctionTest(
      const char*               desc,
      char                      units,
      MSD_TMU_PATH              tmuPath,
      MSD_TMU_CAL_AC_TEST_RANGE selfTestRange,
      bool                      muxMode,
      t_testParameters          testParams[4],
      MSD_TMU_EDGE              startEdge,
      double                    vol,
      double                    volHyst,
      double                    voh,
      double                    vohHyst,
      double                    vtrig,
      double                    vtrigHyst
    ) : TmbdFunctionTest(
        /* desc       */ desc,
        /* units      */ units,
        /* tmuPath    */ tmuPath,
        /* testRange  */ selfTestRange,
        /* muxMode    */ muxMode,
        /* testParams */ testParams,
        /* startEdge  */ startEdge,
        /* vol        */ vol,
        /* volHyst    */ volHyst,
        /* voh        */ voh,
        /* vohHyst    */ vohHyst,
        /* vtrig      */ vtrig,
        /* vtrigHyst  */ vtrigHyst) 
    {
      m_ArmType = MSD_TMU_ARM_ON_DIRECT_TRIGGER;
    };

  virtual bool ConnectPin(const EV_Pgid& pin);
  virtual bool DisconnectPin(const EV_Pgid& pin);

}; // end class TmbdTrigFunctionTest


///////////////////////////////////////////////////////////
// class TmbdOviTest
//
// This is a parent class for generic tests which
// do OVI force and measure, one pin at a time.
//
// Since this class does not implement method TestPin(),
// this class can't be instantiated directly,
// it must be inherited as a base class.
//
// Classes derived from this should implement TestPin(),
// and will typically be instantiated multiple times,
// once for each path (Direct, Indirect, 25V, 100V).
//
// Examples derived classes are:
//   class TmbdImpedanceTest,
//   class TmbdOviForceIMeasureV
//   class TmbdOviFVMI

class TmbdOviTest
  : public TmbdPinIteratorTest
{
  protected:
    double m_oviForce;
    double m_oviClamp;
    double m_measOffset;

  public:

    ///////////////////////////////////////////////////////////
    // Constructor
    //
    TmbdOviTest(
      const char*          desc,
      char           units,
      MSD_TMU_PATH   tmuPath,
      MSD_TMU_FILTER tmuFilter,
      int            tmuCalpot,
      double         minLimit,
      double         maxLimit,
      double         force,
      double         clamp,
      double         measurementOffset
    ) : TmbdPinIteratorTest(desc,
        units,
        tmuPath, tmuFilter, tmuCalpot, minLimit, maxLimit)
      , m_oviForce(force)
      , m_oviClamp(clamp)
      , m_measOffset(measurementOffset)
    {    
      /* Nothing to do but initialize member variables */
    };

    // TmbdOviTest::DisconnectPin() is in tmuDatalog.cxx
    virtual bool DisconnectPin(const EV_Pgid& pin);

}; // end class TmbdOviTest


///////////////////////////////////////////////////////////
// class TmbdOviForceIMeasureV
// This is a variation of the TmbdOviTest class.
// This test does a simple force Current, measure Voltage
//
// Since this class implements method TestPin(),
// this class can be instantiated directly,
// e.g. OpenCircuitTests
//
// Code for TmbdOviForceIMeasureV::TestPin() is in tmuDatalog.cxx

class TmbdOviForceIMeasureV
  : public TmbdOviTest
{
  public:

    TmbdOviForceIMeasureV(
      const char*    desc,
      MSD_TMU_PATH   tmuPath,
      MSD_TMU_FILTER tmuFilter,
      int            tmuCalpot,
      double         minLimit,
      double         maxLimit,
      double         force,
      double         clamp
    ) : TmbdOviTest(
     /* char*          desc,             */ desc,
     /* char           units,            */ 'V',
     /* MSD_TMU_PATH   tmuPath,          */ tmuPath,
     /* MSD_TMU_FILTER tmuFilter,        */ tmuFilter,
     /* int            tmuCalpot,        */ tmuCalpot,
     /* double         minLimit,         */ minLimit,
     /* double         maxLimit,         */ maxLimit,
     /* double         force,            */ force,
     /* double         clamp,            */ clamp,
     /* double         measurementOffset */ 0.0)
    {
    };

    // TmbdOviForceIMeasureV::TestPin() is in tmuDatalog.cxx
    virtual bool TestPin();
    // TmbdOviForceIMeasureV::SetTestID() is in tmuDatalog.cxx
    virtual void SetTestID(int offset);

}; // end class TmbdOviForceIMeasureV


///////////////////////////////////////////////////////////
// class TmbdOviFVMI
// This is a variation of the TmbdOviTest class.
// This test does a simple force Voltage, measure Current
//
// Since this class implements method TestPin(),
// this class can be instantiated directly,
// e.g. OpenCircuitTests
//
// Code for TmbdOviFVMI::TestPin() is in tmuDatalog.cxx

class TmbdOviFVMI
  : public TmbdOviTest
{
  public:

    // Class implementation is in tmuDatalog.cxx

    TmbdOviFVMI(
      const char*    desc,
      MSD_TMU_PATH   tmuPath,
      MSD_TMU_FILTER tmuFilter,
      int            tmuCalpot,
      double         minLimit,
      double         maxLimit,
      double         force,
      double         clamp
    );

    virtual bool TestPin();
    virtual void SetTestID(int offset);

}; // end class TmbdOviFVMI

#endif /* INCLUDED_TMUDATALOG_H */
