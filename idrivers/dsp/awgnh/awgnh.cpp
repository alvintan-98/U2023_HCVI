/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
//-------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------
// Unison Header Files
#include "awgnh.h"
#include "target_name.h"
#include "dev/UTL_LevelsSupport.h"
#include "awgnh_hardware.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;

struct  BoardPartInfo
{
  unsigned      short   pfx;
  unsigned      short   id;
  unsigned      short   var;
  unsigned      short   rev;
  unsigned int    serNum;
};//From rf32_hardware.h

static bool debugLog=false;
bool AWGNHIsDiag=false;
bool AWGNHRFUsingUpconverter[2]={false,false};//Indexed by brick-1



#define AWGNH_BRICK_1                           1
#define AWGNH_BRICK_2                           2
// Define to enable AWGHSB tracing, 
//#define TRACE_AWGNH                                        1      

#define SET_CACHE(Property, Instance, Value)                 \
(                                                            \
    {                                                        \
		Property->SetCache( Instance, Value);     			 \
    }                                                        \
)
#define SET_CACHE_4(Property, Instance, Value)                                       \
(                                                                                    \
    {                                                                                \
		int firstInstance = ( Instance & 0xfffffffC );								 \
        for (int ii= 0; ii<4; ii++) Property->SetCache(firstInstance + ii, Value);   \
    }                                                                                \
)
#define SET_CACHE_2(Property, Instance, Value)                                       \
(                                                                                    \
    {                                                                                \
		int firstInstance = ( Instance & 0xfffffffE );								 \
        Property->SetCache(firstInstance, Value);                                    \
        Property->SetCache(firstInstance + 1, Value);                                  \
    }                                                                                \
)

extern bool LtxSoftwareUnitTest;
  AWGNH_HARDWARE * AWGNHHardware=NULL;

namespace {
  UTL_PROPERTY_MANAGER *AWGNHPropertyManager = NULL;
  DSP_MARKER AWGHSBMarker = UTL::DSP_MARKER_ALL; // current marker requested
  AWGNH_DRIVER        *AWGNHDriver = NULL; // Ptr to Unison Driver
  //UTL_WAVEFORM_MANAGER *WaveformMgr = NULL; // Ptr to DSP instance of UTL_WAVEFORM_MANAGER
  UTL_DELAY_MANAGER    *DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_PROPERTY_MANAGER*    RfPropertyManager = NULL;	// Ptr to RF property manager

  unsigned abusConnectionID = 0; // used for abus connection management

  /**************************************************************************
   *************************************************************************
   * Local properties
   *************************************************************************
   ************************************************************************/
  enum LOCAL_PROPERTIES{
    RF_NCO_SAMPLE_CLOCK_RATE = 10000,  //Need a number to get us past last global property ID
    RF_NCO_FREQ,
    RF_NCO_ENABLED,
    AWG_RUNNING
  };
  /***************************************************
   * PR_AWGNH_RF_NCO_SAMPLE_RATE used to store Sample clock rate used when setting up the NCO in PR_RF_SETUP
   **************************************************/
  class PR_AWGNH_RF_NCO_SAMPLE_CLOCK_RATE: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    PR_AWGNH_RF_NCO_SAMPLE_CLOCK_RATE():UTL_PROPERTY_FLOAT_PM1D(RF_NCO_SAMPLE_CLOCK_RATE, UTL_PROPERTY_NORMAL, 8, 0)
    {Driver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("awgnh");}
  };
  static PR_AWGNH_RF_NCO_SAMPLE_CLOCK_RATE * AWGNHRfNCOSampleClockRate = NULL;


  /***************************************************
   * PR_AWGNH_RF_NCO_FREQ used to store NCO frequency in PR_RF_SETUP
   **************************************************/
  class PR_AWGNH_RF_NCO_FREQ: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    PR_AWGNH_RF_NCO_FREQ():UTL_PROPERTY_FLOAT_PM1D(RF_NCO_FREQ, UTL_PROPERTY_NORMAL, 8, 0)
    {Driver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("awgnh");}
  };
  static PR_AWGNH_RF_NCO_FREQ * AWGNHRfNCOFreq = NULL;;

  /***************************************************
   * PR_AWGNH_RF_NCO_ENABLED used to store if NCO is enabled in PR_RF_SETUP
   **************************************************/
  class PR_AWGNH_RF_NCO_ENABLED: public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    PR_AWGNH_RF_NCO_ENABLED():UTL_PROPERTY_BOOL_PM1D(RF_NCO_ENABLED, UTL_PROPERTY_NORMAL, 8, 0)
    {Driver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("awgnh");}
  };
  static PR_AWGNH_RF_NCO_ENABLED * AWGNHRfNCOEnabled = NULL;

  /***************************************************
   * PR_AWGNH_AWG_RUNNING used to keep track of running AWG bricks
   **************************************************/
  class PR_AWGNH_AWG_RUNNING: public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    PR_AWGNH_AWG_RUNNING():UTL_PROPERTY_BOOL_PM1D(AWG_RUNNING, UTL_PROPERTY_NORMAL, 8, 0)
    {Driver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("awgnh");}
  };
  static PR_AWGNH_AWG_RUNNING * AWGNHRunning = NULL;

  //  AWGNH_HARDWARE * AWGNHHardware=NULL;

  /********************************************************
   ******************************************************
   *
   *  Following properties are not used in awgnh but are required by on-line
   *  documentation. They are cache only and return values as defined in on-line documentation
   *
   *********************************************************
   *******************************************************/
  // UTL_AWGNH_PR_CONFIGURATION
  typedef UTL_PROPERTY_ENUM_PM1D<DSP_CONFIG> UTL_AWGNH_PR_CONFIGURATION;
  UTL_AWGNH_PR_CONFIGURATION* AWGNHConfiguration = NULL;

  // UTL_AWGN H_PR_FUNCTION
  typedef UTL_PROPERTY_ENUM_PM1D<DSP_FUNCTION> UTL_AWGNH_PR_FUNCTION;
  static UTL_AWGNH_PR_FUNCTION* AWGNHFunction = NULL;

  // UTL_AWGNH_PR_SAMPLE_CLOCK_REFERENCE
  typedef UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_REF> UTL_AWGNH_PR_SAMPLE_CLOCK_REFERENCE;
  static UTL_AWGNH_PR_SAMPLE_CLOCK_REFERENCE* AWGNHSampleClockRef = NULL;

  /********************************************************
   ******************************************************
   *
   *  End unused propertioes
   *
   *********************************************************
   *******************************************************/
//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_NCO_FREQ
//-------------------------------------------------------------------------------
//
class UTL_AWGNH_PR_NCO_FREQ : public UTL_PROPERTY_FLOAT_PM1D
{
    public:
    
    // constructor
    UTL_AWGNH_PR_NCO_FREQ(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 1.0)
    {
    }
};
static UTL_AWGNH_PR_NCO_FREQ * AWGNHNCOFreq = NULL;

/*****************************************
 * UTL_AWGNH_PR_LOOP_COUNT 
 *****************************************/
class UTL_AWGNH_PR_LOOP_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
{ 
public: 
 
    // Constructor 
    UTL_AWGNH_PR_LOOP_COUNT(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
        UTL_PROPERTY_UNSIGNED_PM1D (id, description, maxResources, 1)  
    { 
    } 
}; 
 
static UTL_AWGNH_PR_LOOP_COUNT* AWGNHLoopCount = NULL; 


/**************************************************
 * UTL_AWGNH_PR_STATIC_DC
 ***********************************************/
class UTL_AWGNH_PR_STATIC_DC : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_AWGNH_PR_STATIC_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) 
   : UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0) 
  {
  }
  
  void GetConstraints (int instance,  int pin_type_id, 
  					   double& min,   double& max, 
                       double& ptmin, double& ptmax,
                       bool& diff_mode) const;
  
  // get constraints
  void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const 
  {
      utl_IPinMLIter      piter;
      utl_IRWFloatM1DIter mniter (min, piter);          
      utl_IRWFloatM1DIter mxiter (max, piter);          
      bool				  diff_mode;
      double			  ptmin, ptmax;
      for (piter = pins.Begin(); !piter.End(); piter++)
          GetConstraints ((*piter).GetInstance(), (*piter).GetPinTypeID(),
          	*mniter, *mxiter, ptmin, ptmax, diff_mode);
  }

  void GetConstraints (int hw_type, double& min, double& max) const 
  {
      min = -AWGNH_MAX_OUTPUT_VOLTAGE; 
      max = AWGNH_MAX_OUTPUT_VOLTAGE;
  }

  // validate	
  bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;

  // write
  void Write (const utl_IPinML& pins, const FloatM1D &value);

};

static UTL_AWGNH_PR_STATIC_DC* AWGNHStaticDC = NULL;

//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_CONNECT_MODE_DUT
//-------------------------------------------------------------------------------
class UTL_AWGNH_PR_CONNECT_MODE_DUT : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
  
public:

  // constructor
  UTL_AWGNH_PR_CONNECT_MODE_DUT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE)
  {
    // add valid connection modes: differential and single ended
    AddConstraint(DSP_MODE_SE);
  }


};

static UTL_AWGNH_PR_CONNECT_MODE_DUT* AWGNHConnectModeDUT = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_CONNECT_MODE_COAX2 - Sys Coax
//-------------------------------------------------------------------------------
class UTL_AWGNH_PR_CONNECT_MODE_COAX2 : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
  public:

    // constructor
    UTL_AWGNH_PR_CONNECT_MODE_COAX2(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE)
    {
      // add valid connection modes: differential and single ended
      AddConstraint(DSP_MODE_SE);
    }
};

static UTL_AWGNH_PR_CONNECT_MODE_COAX2* AWGNHConnectModeRfIQ = NULL;




//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_CONNECT_STATE_DUT
//-------------------------------------------------------------------------------
class UTL_AWGNH_PR_CONNECT_STATE_DUT : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGNH_PR_CONNECT_STATE_DUT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF)
    {
      // add valid connection paths: DUT, analog bus and auxiliary
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

static UTL_AWGNH_PR_CONNECT_STATE_DUT* AWGNHConnectStateDUT = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_CONNECT_STATE_COAX2
//-------------------------------------------------------------------------------
class UTL_AWGNH_PR_CONNECT_STATE_COAX2 : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGNH_PR_CONNECT_STATE_COAX2(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF)
    {
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

static UTL_AWGNH_PR_CONNECT_STATE_COAX2* AWGNHConnectStateRfIQ = NULL;




//-------------------------------------------------------------------------------
//  UTL_AWGNH_PR_SELECTED_PATTERN_NAME
//-------------------------------------------------------------------------------
typedef UTL_PROPERTY_STRING_PM1D UTL_AWGNH_PR_SELECTED_PATTERN_NAME;
static UTL_AWGNH_PR_SELECTED_PATTERN_NAME* AWGNHSelectedPatternName = NULL;




/********************************************************
 *  UTL_AWGNH_PR_DUT_IMPEDANCE
 *******************************************************/
typedef UTL_PROPERTY_FLOAT_PM1D UTL_AWGNH_PR_DUT_IMPEDANCE;
static UTL_AWGNH_PR_DUT_IMPEDANCE* AWGNHDUTImpedance = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_INTERPOLATION_RATIO
// ATOMIC PROPERTY 
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// Value is just cached without any validation.
// Actual validation and application of the value is done in the 
// UTL_AWGHSB_PR_INTERPOLATION_MODE property.
//  
// DEVELOPMENT_STATUS : COMPLETE 
//-------------------------------------------------------------------------------
//
class UTL_AWGNH_PR_INTERPOLATION_RATIO : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

  // constructor
  //
  UTL_AWGNH_PR_INTERPOLATION_RATIO(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_UNSIGNED_PM1D( property_id, description, maxResources, 1)
  { 
  }

};
static UTL_AWGNH_PR_INTERPOLATION_RATIO *AWGNHInterpolationRatio  = NULL;

//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_INTERPOLATION_MODE
// ATOMIC PROPERTY 
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_READ
//  
//
// DEVELOPMENT_STATUS : COMPLETE 
//-------------------------------------------------------------------------------
//

class UTL_AWGNH_PR_INTERPOLATION_MODE : public UTL_PROPERTY_BOOL_PM1D
{
public:

  // constructor
  //
  UTL_AWGNH_PR_INTERPOLATION_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_BOOL_PM1D( property_id, description, maxResources, false)
  { }

  bool Validate (const utl_IPinML& pins, const BoolM1D& value) const;
  void Write    (const utl_IPinML& pins, const BoolM1D& value);
};

bool UTL_AWGNH_PR_INTERPOLATION_MODE::Validate(const utl_IPinML& pins, const BoolM1D& value) const
{

    return true;
}

void UTL_AWGNH_PR_INTERPOLATION_MODE::Write (const utl_IPinML& pins, const BoolM1D& value)
{
  logStatus("IN: UTL_AWGNH_PR_INTERPOLATION_MODE::Write");

    unsigned int     interpolationRatio = 1;
    //unsigned int     slot;
    //unsigned int     channel;
    unsigned int     instance;
    unsigned int     pinIndex;
    SITE     siteIndex;

    utl_IPinMLIter ipin;
    for (ipin = pins.Begin(); !ipin.End(); ipin++)
    {
        //slot               = (*ipin).GetBoardSlot();
        //channel            = (*ipin).GetBoardChannel();
        siteIndex          = (*ipin).GetSite();
        pinIndex           = (*ipin).GetPinIndex();
        instance           = (*ipin).GetInstance();

		//this->SetCache(instance, value[siteIndex][pinIndex]);
		SET_CACHE_4(this,instance, value[siteIndex][pinIndex]);
    }


}
static UTL_AWGNH_PR_INTERPOLATION_MODE *AWGNHInterpolationMode  = NULL;

} //<---------BOB NEED TO FIGURE OUT WHAT THIS IS ALL ABOUT it completes namespace{

/**********************************************
 * UTL_AWGNH_PR_FILTER
 ***********************************************/
class UTL_AWGNH_PR_FILTER : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE>
{
public:

  // constructor
  UTL_AWGNH_PR_FILTER(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE> (property_id, description, maxResources, DSP_FILTER_BYPASS)
  {
    // add valid filters: _BYPASS and _LOW_PASS for AWGHSB
    AddConstraint(DSP_FILTER_BYPASS);
    AddConstraint(DSP_FILTER_LOW_PASS);
  }
};


static UTL_AWGNH_PR_FILTER* AWGNHFilterType = NULL;


/*****************************************************************
 * UTL_AWGNH_PR_FILTER_FREQUENCY   
 ****************************************************************/
class UTL_AWGNH_PR_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  UTL_AWGNH_PR_FILTER_FREQUENCY(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0)
  {}

#ifdef NO_NEED
  // any value is valid; anything greater than 100MHz will default to BYPASS
  // get constraints
  void GetConstraints(double& mini, double& maxi) const {
    // set constraints: 0Hz to Bypass (any frequency bigger than 100MHz will default to Bypass
    mini = 0.0;
    maxi = 1e100;
  }
#endif
};

static UTL_AWGNH_PR_FILTER_FREQUENCY* AWGNHFilterFrequency = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_LOW_SAMPLING_MODE
//-------------------------------------------------------------------------------
typedef UTL_PROPERTY_BOOL_PM1D UTL_AWGNH_PR_LOW_SAMPLING_MODE;
static UTL_AWGNH_PR_LOW_SAMPLING_MODE* AWGNHLowSamplingMode = NULL;

/*****************************************************************
 * UTL_AWGNH_PR_CARRIER
 ****************************************************************/
class UTL_AWGNH_PR_CARRIER : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  UTL_AWGNH_PR_CARRIER(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0)
  {}
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const {
    // set constraints:  not useful at more than half the sample rate
    mini = 1;
    maxi = 125.0e6;
  }
};

static UTL_AWGNH_PR_CARRIER* AWGNHCarrierFrequency = NULL;


/********************************************************
  * UTL_AWGNH_PR_OFFSET_MODE
 ****************************************************************/
class UTL_AWGNH_PR_OFFSET_MODE : public UTL_PROPERTY_ENUM_PM1D<DSP_OFFSET_MODE>
{
  public:
    UTL_AWGNH_PR_OFFSET_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<DSP_OFFSET_MODE> (property_id, description, maxResources, DSP_OFFSET_GROUND) {
      // add valid offset modes: ground and internal
      AddConstraint(DSP_OFFSET_INTERNAL);
    }
};
static UTL_AWGNH_PR_OFFSET_MODE* AWGNHOffsetMode = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_OFFSET
//-------------------------------------------------------------------------------
class UTL_AWGNH_PR_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  UTL_AWGNH_PR_OFFSET(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0)
  {}
  
  void GetConstraints(const utl_IPinML &pins, FloatM1D &min, FloatM1D &max) const;

  void GetConstraints (int hw_type, double& min, double& max) const 
  {
      min = -AWGNH_MAX_COMMON_MODE_OFFSET;
      max = AWGNH_MAX_COMMON_MODE_OFFSET;
  }

  void Write    (const utl_IPinML& pins, const FloatM1D& value)
  {
    AWG_IO::DebugMessage("======AWGNH_PR_OFFSET::Write");
      utl_IPinMLIter      ipin;
      utl_IRFloatM1DIter offsetIter(value, ipin);
      for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
	  unsigned int slot     = (*ipin).GetBoardSlot();
	  unsigned int channel  = (*ipin).GetBoardChannel();
	  unsigned int instance = (*ipin).GetInstance();
	  SITE site     = (*ipin).GetSite();
	  unsigned int pinIndex = (*ipin).GetPinIndex();
	  
	  WriteOffsetDac(slot, channel, instance, *offsetIter);
      }
  }

  void WriteOffsetDac (unsigned int slot, unsigned int channel, unsigned int instance, float offset)
  {
    
    // figure out a scale factor to account for the dut impedance 
    double dut_impedance = AWGNHDUTImpedance->GetCache(instance);
    double scale_factor;
    if(dut_impedance > 0)
      scale_factor = dut_impedance/(AWGNH_INTERNAL_IMPEDANCE + dut_impedance);
    else
      scale_factor = 1.0;
    AWG_IO::SetOffsetVoltage(slot,channel,offset/scale_factor);
    this->SetCache(instance,offset);
    this->SetCacheDirty(instance);

  }
};
static UTL_AWGNH_PR_OFFSET* AWGNHOffset = NULL;


void UTL_AWGNH_PR_OFFSET::GetConstraints(const utl_IPinML &pins, FloatM1D &min, FloatM1D &max) const 
{
      utl_IPinMLIter      piter;
      utl_IRWFloatM1DIter mniter (min, piter);          
      utl_IRWFloatM1DIter mxiter (max, piter);          
      for (piter = pins.Begin(); !piter.End(); piter++)
      {
          int    instance      = (*piter).GetInstance();
      	  double dut_impedance = AWGNHDUTImpedance->GetCache(instance);
          if (dut_impedance > 0)
          {
	    //BOB Need to check this
              double max_offset = AWGNH_MAX_COMMON_MODE_OFFSET * dut_impedance /
              					(AWGNH_INTERNAL_IMPEDANCE + dut_impedance);

              *mniter = -max_offset;
              *mxiter = max_offset;
          }
          else
          {
              *mniter = -AWGNH_MAX_COMMON_MODE_OFFSET;
              *mxiter = AWGNH_MAX_COMMON_MODE_OFFSET;
          }

	      // The infrastructure doesn't apply the pin type constraints for this
          // instrument and we have to do it here.
          int pt_id = (*piter).GetPinTypeID();
          if (pt_id == utl_PinSRec::MaxPinTypeID)
          	  continue;
              
          UTLPinType 	pt(pt_id);
          static FloatS csmin, csmax;
          if (pt.Valid() && pt.GetUserConstraints(PINTYPE_VOLTAGE, csmin, csmax))
          {
          	  if (csmin != UTL_VOID && *mniter < csmin) *mniter = csmin;
          	  if (csmax != UTL_VOID && *mxiter > csmax) *mxiter = csmax;
          }  
      }    
}


//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_POINTS  
//-------------------------------------------------------------------------------
//
class UTL_AWGNH_PR_POINTS : public UTL_PROPERTY_UNSIGNED_PM1D
{
  unsigned int minPoints;
  unsigned int maxPoints;

public:

  // constructor
  UTL_AWGNH_PR_POINTS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxResources, 1)
  {
  }
  
  // get constraints
  //
  void GetConstraints(unsigned int& mini, unsigned int& maxi) const
  {
    mini = 1;
    maxi = MAX_FPGA_SAMPLES;
  }
};

static UTL_AWGNH_PR_POINTS* AWGNHPoints = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_Q_INVERSION
//-------------------------------------------------------------------------------
class UTL_AWGNH_PR_Q_INVERSION : public UTL_PROPERTY_ENUM_PM1D<DSP_Q_INVERSION>
{
  public:

    // constructor
    UTL_AWGNH_PR_Q_INVERSION(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<DSP_Q_INVERSION> (property_id, description, maxResources, DSP_Q_NORMAL)
    {
      // add valid offset modes: ground and internal
      AddConstraint(DSP_Q_NORMAL);
      AddConstraint(DSP_Q_INVERTED);
      AddConstraint(DSP_POS_UPPER_SIDEBAND);
      AddConstraint(DSP_POS_LOWER_SIDEBAND);
      AddConstraint(DSP_NEG_UPPER_SIDEBAND);
      AddConstraint(DSP_NEG_LOWER_SIDEBAND);
    }
};

static UTL_AWGNH_PR_Q_INVERSION* AWGNHQInversion = NULL;


/********************************************************
 *  UTL_AWGNH_PR_RANGE 
 *******************************************************/
class UTL_AWGNH_PR_RANGE : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_AWGNH_PR_RANGE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 1.0)
    {
    }

  void GetConstraints (int instance,  int pin_type_id, 
  					   double& min,   double& max, 
                       double& ptmin, double& ptmax,
                       bool& diff_mode) const;
  
  void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const 
  {
      utl_IPinMLIter      piter;
      utl_IRWFloatM1DIter mniter (min, piter);          
      utl_IRWFloatM1DIter mxiter (max, piter);          
      bool				  diff_mode;
      double			  ptmin, ptmax;
      for (piter = pins.Begin(); !piter.End(); piter++)
          GetConstraints ((*piter).GetInstance(), (*piter).GetPinTypeID(),
          	*mniter, *mxiter, ptmin, ptmax, diff_mode);
  }

  void GetConstraints (int hw_type, double& min, double& max) const 
  {
      min = AWGNH_MIN_OUTPUT_VOLTAGE; 
      max = AWGNH_MAX_OUTPUT_VOLTAGE; 
  }

  bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;
  bool Validate (int hw_type, const FloatM& value) const
  {return UTL_PROPERTY_FLOAT_PM1D::Validate (hw_type, value);}
};

static UTL_AWGNH_PR_RANGE* AWGNHRange = NULL;

//-------------------------------------------------------------------------------
// Range constraints and validation
void UTL_AWGNH_PR_RANGE::GetConstraints (int instance,  int pin_type_id, 
  									      double& min,   double& max, 
                            			  double& ptmin, double& ptmax,
                            			  bool& diff_mode) const
  // Returns the overall constraints (min, max), the pin type constraints 
  // (ptmin, ptmax), and a flag to indicate if the instance is in differential mode.
  // The overall constraints in diff mode are 2x those of single-ended mode.
  // +/-FLT_MAX is returned for the pin type constraints if they are not valid. 
  // Note that the pin type constraints are ground-referenced.                             
  {      
      // Find out the max output voltage based on the dut impedance:
      double dut_impedance = AWGNHDUTImpedance->GetCache(instance);
      double scale_factor = (dut_impedance > 0) ? dut_impedance /
            	(AWGNH_INTERNAL_IMPEDANCE + dut_impedance): 1;

      max = AWGNH_MAX_OUTPUT_VOLTAGE * scale_factor;
      min = AWGNH_MIN_OUTPUT_VOLTAGE * scale_factor;

	  // Limit it by the user constraints, which are ground-referenced:
      ptmin = -FLT_MAX;
      ptmax =  FLT_MAX;
      if (!LtxSoftwareUnitTest && pin_type_id != utl_PinSRec::MaxPinTypeID)
 	  {             
        UTLPinType    pt(pin_type_id);
        static FloatS csmin, csmax;
        if (pt.Valid() && pt.GetUserConstraints(PINTYPE_VOLTAGE, csmin, csmax))
        {
          if (csmin != UTL_VOID)
          {
             ptmin = csmin;
             if (min < ptmin) min = ptmin;
          }   
             
          if (csmax != UTL_VOID)
          {
             ptmax = csmax;
             if (max > ptmax) max = ptmax;
          }
        }  
      }
      
       diff_mode = false;
	  logStatus("IN: UTL_AWGNH_PR_RANGE::GetConstraints_1 dut_impedance=%f scale_factor=%f min=%f max=%f ",dut_impedance,scale_factor,min,max);
  }

bool UTL_AWGNH_PR_RANGE::Validate (const utl_IPinML& pins, const FloatM1D& value) const
  {
      utl_IPinMLIter      piter;
      utl_IRFloatM1DIter  viter (value, piter);          
      for (piter = pins.Begin(); !piter.End(); piter++)
      {
      	  int    instance = (*piter).GetInstance();
          double vout     = *viter;
	  logStatus("IN: UTL_AWG_PR_RANGE::Validate vout=%f",vout);
		  // Test againts the constraints:
      	  double ptmin, ptmax;
          double min, max;
          bool	 diff_mode;
          GetConstraints (instance, (*piter).GetPinTypeID(), min, max, 
          	ptmin, ptmax, diff_mode);
          if (vout < min || vout > max)
          {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range",
              *(AWGNHPropertyManager->GetCurrentPins()), UTL::NO_SITES, 
              "Property", this->GetName(), "Value", value, 
              "Min", FloatS(min), "Max", FloatS(max), __FILE__, __LINE__);
            return false;
          }

		  // Check if the Vout plus the offset fits the user constraints.
          // This is a ground-referenced check and we need to look at half of the
          // passed value in differential mode:
          if (diff_mode)
          {
          	vout /= 2;
            min  /= 2;
            max  /= 2;
          }  
          double offset = AWGNHOffset->GetCache (instance);  
          vout += offset;
            
          if (ptmin != -FLT_MAX && vout < ptmin)
          {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of pin type constraints range",
              *(AWGNHPropertyManager->GetCurrentPins()), UTL::NO_SITES, 
              "Property", this->GetName(), "Value", value, 
              "Min", FloatS(ptmin), "Offset", FloatS(offset), __FILE__, __LINE__);
            return false;
          }

          if (ptmax != FLT_MAX && vout > ptmax)
          {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of pin type constraints range",
              *(AWGNHPropertyManager->GetCurrentPins()), UTL::NO_SITES, 
              "Property", this->GetName(), "Value", value, 
              "Max", FloatS(ptmax), "Offset", FloatS(offset), __FILE__, __LINE__);
            return false;
          }

		  // Check if Vout plus the offset fits the HW constraints:	
          if (vout < min || vout > max)
          {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid sum of common-mode offset and single-ended range",
              *(AWGNHPropertyManager->GetCurrentPins()), UTL::NO_SITES, 
              "Offset", FloatS(offset), 
              "Range", FloatS(vout - offset), 
              "Min", FloatS(min), "Max", FloatS(max), __FILE__, __LINE__);
            return false;
          }

      }
      return true;
  }



//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_RESOLUTION
//-------------------------------------------------------------------------------
typedef UTL_PROPERTY_ENUM_PM1D<DSP_RESOLUTION> UTL_AWGNH_PR_RESOLUTION;
static UTL_AWGNH_PR_RESOLUTION* AWGNHResolution = NULL;

//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_SAMPLE_RATE changed for nh
//-------------------------------------------------------------------------------
class UTL_AWGNH_PR_SAMPLE_RATE : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_AWGNH_PR_SAMPLE_RATE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 100.0e6)
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const
    {
      // Range:100Mz to 200MHz
      mini = 100e6/131072;
      maxi = 200e6;
    }
};

static UTL_AWGNH_PR_SAMPLE_RATE* AWGNHSampleRate = NULL;

//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_CLOCK_FREQUENCY
//-------------------------------------------------------------------------------
typedef UTL_PROPERTY_FLOAT_PM1D UTL_AWGNH_PR_CLOCK_FREQUENCY;
static UTL_AWGNH_PR_CLOCK_FREQUENCY* AWGNHClockFrequency = NULL;







/***********************************************************
 * UTL_AWGNH_PR_STOP_LEVEL
 **************************************************************/
class UTL_AWGNH_PR_STOP_LEVEL : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_AWGNH_PR_STOP_LEVEL(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0)
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const
    {
      // set constraints:
      // Range:-1.0 to 1.0V representing full range
      mini = -1.0;
      maxi = 1.0;
    }

    void Write (const utl_IPinML& pins, const FloatM1D &value)
    {
        // loop pins
        utl_IPinMLIter ipin;
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
        {
            utl_IRFloatM1DIter iLevelOnStop(value, ipin);
            if ( false == this->IsRedundant( (*ipin).GetInstance(), *iLevelOnStop ) )
            {
	      AWG_IO::SetStaticDCOnStop( (*ipin).GetBoardSlot(),(*ipin).GetBoardChannel(), *iLevelOnStop );
	      this->SetCache( (*ipin).GetInstance(), *iLevelOnStop );
	    }
        }
    }
};

static UTL_AWGNH_PR_STOP_LEVEL* AWGNHStopLevel = NULL;

/*************************************************
 * UTL_AWGNH_PR_TIMEOUT
****************************************************/
class UTL_AWGNH_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
public:

  // constructor
  UTL_AWGNH_PR_TIMEOUT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
    : UTL_PROPERTY_FLOAT_S (property_id, description, 1.0) 
    {
    }

  // get constraints
  void GetConstraints(double& mini, double& maxi) const
  {
    // set constraints: 0s to 100s
    mini = 0.0;
    maxi = 100.0;
  }
};

static UTL_AWGNH_PR_TIMEOUT* AWGNHTimeout = NULL;






//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_UPCONVERSION_STATUS
//-------------------------------------------------------------------------------
typedef UTL_PROPERTY_BOOL_PM1D UTL_AWGNH_PR_UPCONVERSION_STATUS;
static UTL_AWGNH_PR_UPCONVERSION_STATUS* AWGNHUpConversionStatus = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGNH_PR_WAIT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_AWGNH_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
{
public:

  // constructor
  UTL_AWGNH_PR_WAIT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_BOOL_PM1D (property_id, description, maxResources, false)
  {
  }
  
  // read
  void Read(const utl_IPinML& pins, BoolM1D& wait)
  {
    // loop pins
    utl_IPinMLIter ipin;
    for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
      wait[(*ipin).GetSite()][(*ipin).GetPinIndex()] = AWG_IO::Wait((*ipin).GetBoardSlot(),AWGNHTimeout->GetCache());
  }
  
};

static UTL_AWGNH_PR_WAIT* AWGNHWait = NULL;



//-------------------------------------------------------------------------------
// Support function for applying the IQ skew
//-------------------------------------------------------------------------------
//
void SkewIQ(const FloatM1D& i_ary, FloatM1D& q_ary, const FloatM& sample_rate, const FloatM& skew_seconds)
{
  UnsignedS array_size = i_ary.GetSize();
  FloatM slope = skew_seconds * (sample_rate/FloatM((unsigned)array_size))*2.0*MATH.Rad(FloatM(180.0));
  FloatM offset = 0.0 ; //slope;
  FloatM1D phase_ramp(array_size/2);

  phase_ramp = UTL_MATH::GenerateRamp(array_size/2,offset,slope*array_size/2 + offset);

  //VP.Ramp(offset, slope, phase_ramp, 1, array_size);

  FloatM1D cos_ary = UTL_MATH::Cos(phase_ramp);
  FloatM1D sin_ary = UTL_MATH::Sin(phase_ramp);
  FloatM1D cplx_ary(array_size);

  UTL_VP::Pick(cos_ary, 0, 1, cplx_ary, 0, 2, array_size/2);
  UTL_VP::Pick(sin_ary, 0, 1, cplx_ary, 1, 2, array_size/2);

  q_ary = UTL_MATH::FFT(q_ary);
  FloatM1D dc_nyq(2);
  dc_nyq.Slice(0,1) = FloatM1D(q_ary.Slice(0, 1));

  q_ary = UTL_MATH::ComplexMultiply(q_ary, cplx_ary);
  q_ary.Slice(0,1) = dc_nyq;
  q_ary = UTL_MATH::InverseFFT(q_ary);
} 

//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_WAVEFORM_LOAD
//-------------------------------------------------------------------------------
//
class UTL_AWGNH_PR_WAVEFORM_LOAD : public UTL_PROPERTY_STRUCT_PINML
{
public:

    // constructor
    UTL_AWGNH_PR_WAVEFORM_LOAD(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
      : UTL_PROPERTY_STRUCT_PINML (property_id, description) 
    {
    }

    // TODO: Add validation for following 08/31/2010 kjin
    // const UTL_DSP_ARBITRARY_WAVEFORM *arbWaveform(dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM *>(st.Waveform));
    // if (arbWaveform != NULL && arbWaveform->IsComplex())
    // {
    //     must be swghsb
    //     sampleRate cannot be > 125.0e6
    // }
        
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
      logStatus("IN: UTL_AWGNH_PR_WAVEFORM_LOAD::Validate");
        // get reference to struct
        const UTL_DSP_WAVEFORM_LOAD_STRUCT& st = (const UTL_DSP_WAVEFORM_LOAD_STRUCT&) value;
	bool  status = true;

	// validate st.Task
	if ( (st.Task != UTL_DSP_WAVEFORM_LOAD_WITH_DATA_TASK)
	     && (st.Task != UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK) &&
	     (st.Task != UTL_DSP_WAVEFORM_LOAD_PINS_WITH_DATA_TASK) &&
	     (st.Task != UTL_DSP_WAVEFORM_LOAD_PINS_NORMALIZED_TASK) )
	{
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Waveform Load Task", 
			    UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), 
			    __FILE__, __LINE__);
	    status = false;
	}

	// make sure the data point is within range and the waveform size
        // doesn't exceed the data size
	utl_IPinMLIter ipin;
	for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
	{
            // get pin info
            SITE site   = (*ipin).GetSite();
            int  pin    = (*ipin).GetPinIndex();
            int  hwType = (*ipin).GetHardwareType();

            const UTL_DSP_ARBITRARY_WAVEFORM *arbWaveform(dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM *>(st.Waveform));
            if (arbWaveform != NULL && arbWaveform->IsComplex())
	      {		    
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
				"AWGNH does not support complex waveform", 
				hwType, IntS(hwType), __FILE__, __LINE__);
		status = false;
	      }
		  
	    if ( st.Task == UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK )
	    {
	      if(st.Data == UTL_VOID){
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Waveform Load Task: Data array not specified", 
				UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), 
				__FILE__, __LINE__);
		status = false;
	      }
	        FloatS1D data   = st.Data[site];
		FloatS   maxVal = MATH.Max(data);
		FloatS   minVal = MATH.Min(data);

		FloatS QmaxValue=0.0;
		FloatS QminValue=0.0;
		if(st.DataQ != UTL_VOID){
		  FloatS1D Qdata=st.DataQ[site];
		  QmaxValue = MATH.Max(Qdata);
		  QminValue=MATH.Min(Qdata);
		}
		if ( (maxVal > FloatS(1.0)) || (QmaxValue >  FloatS(1.0)))
		{
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "Attempting to load waveform with invalid point - out of range.", 
                                     *ipin,          
                                     "InvalidValue",    FloatS(maxVal),
                                     "Min constraint",  FloatS(-1.0),
                                     "Max constraint",  FloatS(1.0),
                                     __FILE__, __LINE__);
		    status = false;
		}
		if ( (minVal < FloatS(-1.0)) || (QminValue <  FloatS(-1.0)))
		{
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "Attempting to load waveform with invalid point - out of range.", 
                                     *ipin,          
                                     "InvalidValue",    FloatS(minVal),
                                     "Min constraint",  FloatS(-1.0),
                                     "Max constraint",  FloatS(1.0),
                                     __FILE__, __LINE__);
		    status = false;
		}
		int dsize = st.Data.GetSize();
		int wsize = (st.Waveform)->GetPoints()[site];
		if (wsize > dsize)
		  {
		    StringS wname((st.Waveform)->GetName());
		    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
				     "Waveform number of points exceeds data size.", 
				     *ipin,          
				     "Waveform", wname,
				     "Data size",    IntS(dsize),
				     "Number of points",  IntS(wsize),
				     __FILE__, __LINE__);
		    status = false;
		  }
	    } else if ( st.Task == UTL_DSP_WAVEFORM_LOAD_PINS_NORMALIZED_TASK ){
	      if(st.PinData == UTL_VOID){
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Waveform Load Task: Data array not specified", 
				UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), 
				__FILE__, __LINE__);
		status = false;
	      }
	        FloatS1D data   = st.PinData[site][pin];
		FloatS   maxVal = MATH.Max(data);
		FloatS   minVal = MATH.Min(data);

		FloatS QmaxValue=0.0;
		FloatS QminValue=0.0;

		if (maxVal > FloatS(1.0))
		{
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "Attempting to load waveform with invalid point - out of range.", 
                                     *ipin,          
                                     "InvalidValue",    FloatS(maxVal),
                                     "Min constraint",  FloatS(-1.0),
                                     "Max constraint",  FloatS(1.0),
                                     __FILE__, __LINE__);
		    status = false;
		}
		if (minVal < FloatS(-1.0))
		{
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "Attempting to load waveform with invalid point - out of range.", 
                                     *ipin,          
                                     "InvalidValue",    FloatS(minVal),
                                     "Min constraint",  FloatS(-1.0),
                                     "Max constraint",  FloatS(1.0),
                                     __FILE__, __LINE__);
		    status = false;
		}
		int dsize = st.PinData.GetSize();
		int wsize = (st.Waveform)->GetPoints()[site];
		if (wsize > dsize)
		  {
		    StringS wname((st.Waveform)->GetName());
		    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
				     "Waveform number of points exceeds data size.", 
				     *ipin,          
				     "Waveform", wname,
				     "Data size",    IntS(dsize),
				     "Number of points",  IntS(wsize),
				     __FILE__, __LINE__);
		    status = false;
		  }
	    }

	}
	return status;
    }

    bool Validate (int hw_type, const int pinIndex, const UTL_GENERIC_STRUCT& value ) const
    {
      logStatus("IN: UTL_AWGNH_PR_WAVEFORM_LOAD::Validate#2");
      // get reference to struct
      const UTL_DSP_WAVEFORM_LOAD_STRUCT& st = (const UTL_DSP_WAVEFORM_LOAD_STRUCT&) value;
      if (hw_type == AWGNHDriver->HWTypeAWGNH)
	{
        const UTL_DSP_ARBITRARY_WAVEFORM *arbWaveform(dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM *>(st.Waveform));
        if (arbWaveform != NULL && arbWaveform->IsComplex())
	    {
	      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
			      "AWGNH does not support complex waveform", 
			      hw_type, IntS(hw_type), __FILE__, __LINE__);
	      return false;
	    }
	}
      return true;
    }

    // read
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
  {
    AWG_IO::DebugMessage("======AWGNH_PR_WAVEFORM_LOAD::Write");
    logStatus("   IN: UTL_AWGNH_PR_WAVEFORM_LOAD::Write");

    // get reference to struct
    const UTL_DSP_WAVEFORM_LOAD_STRUCT& st = (const UTL_DSP_WAVEFORM_LOAD_STRUCT&) value;

    // save waveform pointer
    const UTL_DSP_WAVEFORM* AWGNHWaveform = st.Waveform;

    // waveform data to be stored here
    FloatM1D Data = UTL_VOID;

    // get sample rate for the waveform
    FloatM sampleRate = AWGNHWaveform->GetSampleRate();

    utl_IPinMLIter ipin;
    FloatM1D skewedDataQ = st.DataQ;

    // If the waveform is coming from the RF and IQ skew is true we need to apply before looping
    if ( st.ApplyIQSkew != UTL_VOID && st.DataQ != UTL_VOID && st.Data != UTL_VOID)
    if(st.ApplyIQSkew) 
      {
      
      FloatM skew_seconds;

      // we need to strip off the __I or __Q from the waveform name
      std::string waveName = (st.Waveform)->GetName();
      unsigned len=strlen(waveName.c_str());
      //RF_MODULATION_MODE mode = RF_MODULATION_I;
      if( (strstr(waveName.c_str(),"__I"))) {
        //mode = RF_MODULATION_I;
        len -=3; //Remove __I or __Q from end of waveform name
      }

      if((strstr(waveName.c_str(),"__Q"))) {
        //mode = RF_MODULATION_Q;
        len -=3; //Remove __I or __Q from end of waveform name
      }

      std::string name(waveName.c_str(),len); 

      FloatM filterFrequency = AWGNHWaveform->GetFilterFrequency();
      FloatM IQSkewFactor;
      utl_IRWFloatMIter skewItr (IQSkewFactor, ipin);
      // loop through the pins incase the skew is different.
      for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
      {
        // populate skew_seconds with the calfactor. first we need the filter frequency
        // AWGNHFilterFrequency->GetCache((*ipin).GetInstance());
        int  slot     = (*ipin).GetBoardSlot();
 

        if ( filterFrequency <= 50e6 )
          // get the calfactor for AWG_IO::IQ_FILTER_50MHZ
          *skewItr = AWG_IO::GetIQSkew(slot, AWG_IO::IQ_FILTER_50MHZ);
        else
            // get the calfactor for AWG_IO::IQ_FILTER_BYPASS      
          *skewItr = AWG_IO::GetIQSkew(slot, AWG_IO::IQ_FILTER_BYPASS);   
      }

      // SkewIQ(const FloatM1D& i_ary, FloatM1D& q_ary, const FloatM& sample_rate, const FloatM& skew_seconds)
      // double ModulationCalTable::GetAvgIqSkew(const bool &filterBypass); 
      SkewIQ(st.Data, skewedDataQ , sampleRate, IQSkewFactor /*const FloatM& skew_seconds*/);


    }


#ifdef BOB
    bool instance_1_loaded=false;
    bool instance_2_loaded=false;
    bool instance_5_loaded=false;
    bool instance_6_loaded=false;
#endif
   // iterate pins
    for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
      {
	// get pin info
	SITE site   = (*ipin).GetSite();
	int  pin    = (*ipin).GetPinIndex();
	int  hwType = (*ipin).GetHardwareType();
	int ch=(*ipin).GetBoardChannel();
	unsigned instance = (*ipin).GetInstance();
	// get internal data pointers and check them
	const double *data_ptr = NULL, *data_ptr_end = NULL;
	const char * n=(*ipin).GetPinName();

	if(hwType != AWGNHDriver->HWTypeAWGNH)
	  continue;

	//Number of points must be modulo 4 for NIGHTHAWK
	unsigned numPoints = (st.Waveform)->GetPoints()[site];
	if(numPoints & 0x3){  

	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Number of Points. Must be modulo 4", 
			  UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
	  return;
	}

  
	if (UTL_DSP_WAVEFORM_LOAD_WITH_DATA_TASK == st.Task)
	  {
	    logStatus("UTL_DSP_WAVEFORM_LOAD_WITH_DATA_TASK");
	    if(st.Data == UTL_VOID){
	      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Waveform Load Task: Data array not specified", 
			      UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), 
			      __FILE__, __LINE__);
	      return;
	    }
	    FloatS1D data   = st.Data[site];

	    FloatS   maxVal = MATH.Max( MATH.Abs(MATH.Max(data)), MATH.Abs(MATH.Min(data)));
	    if(maxVal > AWGNH_MAX_OUTPUT_VOLTAGE){
	      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Waveform Load Task: Waveform exceeds maximum AWG output level", 
			      UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), 
			      __FILE__, __LINE__);
	      return;
	    }
  
	    if(  ((st.Waveform)->GetRange() != UTL_VOID) && ((st.Waveform)->GetRange()[site] != maxVal) ) {
	      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Waveform Load Task: Waveform range does not equal Data array max value", 
			      UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), 
			      __FILE__, __LINE__);
	      return;
	    }
	    

	    data.GetPointers(data_ptr, data_ptr_end);
	    if (data_ptr != NULL)
	      {
		if (data_ptr)
		  {
		    const UTL_DSP_ARBITRARY_WAVEFORM *arbWaveform(dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM *>(st.Waveform));
		    bool isComplex(arbWaveform != NULL && arbWaveform->IsComplex());

		    // load waveform
		    if(NH_STS_ERROR == AWGNHHardware->LoadWaveName((*ipin).GetBoardSlot(),          
								   instance,                                
								   (char*)((st.Waveform)->GetName()),                        // Waveform name
								   (st.Waveform)->GetPoints()[site],                         // Number of Points
								   isComplex,                                                // Complex wave?
								   (double*)data_ptr,                                        // data
								   data, //FloatS1D data
								   true, //Need to Normalize wf and set range
								   AWGNHDUTImpedance->GetCache(instance),
								   sampleRate[site],                                         // Sample Rate
								   st.Scaling[site])){                                         // Scaling
		      UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Critical Error loading AWGNH waveform",  
				      NO_SITES,  UTL_VOID, 
				      __FILE__, __LINE__); 
		    }
		  }
	      }
	  }
	else if (UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK == st.Task)
	  {
	    logStatus("      UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK");
	    if(st.Data == UTL_VOID){
	      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Waveform Load Task: Data array not specified", 
			      UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), 
			      __FILE__, __LINE__);
	      return;
	    }
	    FloatS1D data = st.Data[site];
	    //data.GetPointers(data_ptr, data_ptr_end);
	    if(ch==1 || ch == 3 || ch==5 || ch ==7){
	      if(st.Data !=UTL_VOID)
		st.Data[site].GetPointers(data_ptr, data_ptr_end);
	    }else {
	      if( st.DataQ != UTL_VOID){//It's IQ waveform
		if(st.ApplyIQSkew){
		  data = skewedDataQ[site];
		  data.GetPointers(data_ptr, data_ptr_end);
		}else
		  st.DataQ[site].GetPointers(data_ptr, data_ptr_end);
	      }else if(st.Data !=UTL_VOID) //It's dsp data
		st.Data[site].GetPointers(data_ptr, data_ptr_end);
	    }
	    if (data_ptr)
	      {
		const UTL_DSP_ARBITRARY_WAVEFORM *arbWaveform(dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM *>(st.Waveform));
		bool isComplex(arbWaveform != NULL && arbWaveform->IsComplex());

		// load waveform
		if(NH_STS_ERROR == AWGNHHardware->LoadWaveName((*ipin).GetBoardSlot(),                 // Slot
							       instance,                                // Pin
							       (char*)((st.Waveform)->GetName()),                        // Waveform name
							       (st.Waveform)->GetPoints()[site],                         // Number of Points
							       isComplex,                                                // Complex wave?
							       (double*)data_ptr,                                        // data
							       data, //FloatS1D data
							       false, //No need to normalize wf
							       AWGNHDUTImpedance->GetCache(instance),
							       sampleRate[site],                                         // Sample Rate
							       st.Scaling[site])){                                        // Scaling   
		  UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Critical Error loading AWGNH waveform",  
				  NO_SITES,  UTL_VOID, 
				  __FILE__, __LINE__); 
		}
	      }
	  } else if (UTL_DSP_WAVEFORM_LOAD_PINS_WITH_DATA_TASK == st.Task){
	    if(st.PinData == UTL_VOID){
	      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Waveform Load Task: Data array not specified", 
			      UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), 
			      __FILE__, __LINE__);
	      return;
	    }
	    FloatS1D data   = st.PinData[site][pin];
	    if(data.GetSize()==0){
	      continue;
	    }
	    FloatS   maxVal;
#ifdef BOB	    
	    if ( (st.Waveform)->GetRange() == UTL_VOID )
	      maxVal = MATH.Max(data);
	    else
	      maxVal = (st.Waveform)->GetRange()[site];
	    
	    data /= maxVal;
#endif	    
	    const UTL_DSP_ARBITRARY_WAVEFORM *arbWaveform(dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM *>(st.Waveform));
	    bool isComplex(arbWaveform != NULL && arbWaveform->IsComplex());

	    if(NH_STS_ERROR == AWGNHHardware->LoadWaveName((*ipin).GetBoardSlot(),           // Slot
							   instance,                                // Pin
							   (char*)((st.Waveform)->GetName()),                        // Waveform name
							   (st.Waveform)->GetPoints()[site],                         // Number of Points
							   isComplex,                                                // Complex wave?
							   (double*)data_ptr,                                        // data
							   data, //FloatS1D data
							   true, //Need to normalize wf and set range
							   AWGNHDUTImpedance->GetCache(instance),
							   sampleRate[site],                                         // Sample Rate
							   st.Scaling[site])){                                         // Scaling
	      UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Critical Error loading AWGNH waveform",  
			      NO_SITES,  UTL_VOID, 
			      __FILE__, __LINE__); 
	    }
	  }else if (UTL_DSP_WAVEFORM_LOAD_PINS_NORMALIZED_TASK == st.Task){
	    if(st.PinData == UTL_VOID){
	      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Waveform Load Task: Data array not specified", 
			      UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), 
			      __FILE__, __LINE__);
	      return;
	    }
	    const UTL_DSP_ARBITRARY_WAVEFORM *arbWaveform(dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM *>(st.Waveform));
	    bool isComplex(arbWaveform != NULL && arbWaveform->IsComplex());
	    FloatS1D data = st.PinData[site][pin];
	    if(NH_STS_ERROR == AWGNHHardware->LoadWaveName((*ipin).GetBoardSlot(),                 // Slot
							   instance,                                // Pin
							   (char*)((st.Waveform)->GetName()),                        // Waveform name
							   (st.Waveform)->GetPoints()[site],                         // Number of Points
							   isComplex,                                                // Complex wave?
							   (double*)data_ptr,                                        // data
							   data, //FloatS1D data
							   false, //No need normalize wf
							    AWGNHDUTImpedance->GetCache(instance),
							   sampleRate[site],                                         // Sample Rate
							   st.Scaling[site])){                                        // Scaling   
	      UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Critical Error loading AWGNH waveform",  
			      NO_SITES,  UTL_VOID, 
			      __FILE__, __LINE__); 
	    }
	  }
      }//ipin
  }
};

static UTL_AWGNH_PR_WAVEFORM_LOAD* AWGNHWaveformLoad = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_ANALOG_GAIN
//-------------------------------------------------------------------------------
//
class UTL_AWGNH_PR_ANALOG_GAIN : public UTL_PROPERTY_FLOAT_PM1D
{
    public:
    
    // constructor
  UTL_AWGNH_PR_ANALOG_GAIN(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 1.0)
  {
  }
    
  void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const 
  {
    utl_IPinMLIter      piter;
    utl_IRWFloatM1DIter mniter (min, piter);          
    utl_IRWFloatM1DIter mxiter (max, piter);          
    bool				  diff_mode;
    double			  ptmin, ptmax;
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
    	unsigned int   instance = (*piter).GetInstance();
	    double range = AWGNHRange->GetCache(instance);
	    // Not sure if the range can ever be 0, but just in case...
        range = (range !=0) ? range : AWGNH_MAX_OUTPUT_VOLTAGE;
        
	    // adjust for DUT Impedance
		double dut_impedance = AWGNHDUTImpedance->GetCache(instance);
		double scale_factor = (dut_impedance > 0) ? dut_impedance /
	   	      (AWGNH_INTERNAL_IMPEDANCE + dut_impedance): 1; // set default scale factor to 1
		range /= scale_factor;
        
	    *mniter = AWGNH_MIN_OUTPUT_VOLTAGE/range;
	    *mxiter = 1;
    }    
  }
#ifdef BOB  
    void GetConstraints (int hw_type, double& min, double& max) const 
    {
	  logStatus("IN: UTL_AWGNH_PR_ANALOG_GAIN::GetConstraints_2");
      	min = AWGNH_MIN_OUTPUT_VOLTAGE;
      	max = 1;
    }
#endif
};

static UTL_AWGNH_PR_ANALOG_GAIN *AWGNHAnalogGain = NULL;

//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_DIGITAL_GAIN
//-------------------------------------------------------------------------------
//
class UTL_AWGNH_PR_DIGITAL_GAIN : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_AWGNH_PR_DIGITAL_GAIN(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 1.0)
  {
  }

  // get constraints
  //
  void GetConstraints(double& mini, double& maxi) const
  {
    // set constraints: -1 to 1 (representing -100% to 100%
    //
    mini = -1.0;
    maxi = 1.0;
  }
};

static UTL_AWGNH_PR_DIGITAL_GAIN *AWGNHDigitalGain = NULL;

//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_AUTO_GAIN
//-------------------------------------------------------------------------------
//
class UTL_AWGNH_PR_AUTO_GAIN : public UTL_PROPERTY_FLOAT_PM1D
{
    public:
    
    // constructor
  UTL_AWGNH_PR_AUTO_GAIN(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 1.0)
  {
  }
    
  void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const 
  {
    utl_IPinMLIter      piter;
    utl_IRWFloatM1DIter mniter (min, piter);          
    utl_IRWFloatM1DIter mxiter (max, piter);          
    bool				  diff_mode;
    double			  ptmin, ptmax;
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
	    *mniter = -1.0;
	    *mxiter =  1.0;
    }    
  }
};

static UTL_AWGNH_PR_AUTO_GAIN *AWGNHAutoGain = NULL;

/*********************************************************
 * UTL_AWGNH_PR_MARKER_STATE
 *********************************************************/
class UTL_AWGNH_PR_MARKER_STATE : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_AWGNH_PR_MARKER_STATE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources ) :
		  UTL_PROPERTY_BOOL_PM1D (property_id, description, maxResources, false)
    {
    }

    // read
    void Read(const utl_IPinML& pins, BoolM1D& Enabled )
    {
        // loop pins
        utl_IPinMLIter ipin;
        utl_IRWBoolM1DIter  enabled (Enabled, ipin);
        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
        {
			int		instance  = (*ipin).GetInstance();
			SITE	site      = (*ipin).GetSite();

            *enabled = this->GetCache(instance);               // marker state
        }
    }

};

static UTL_AWGNH_PR_MARKER_STATE *AWGNHMarkerState = NULL;

/******************************************
 * UTL_AWGNH_PR_MARKER1_STATE
 *****************************************/

class UTL_AWGNH_PR_MARKER1_STATE : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_AWGNH_PR_MARKER1_STATE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : 
			UTL_PROPERTY_BOOL_PM1D( property_id, description, maxChannels, false ) 
    {
    }
};

static UTL_AWGNH_PR_MARKER1_STATE *AWGNHMarker1State = NULL;

/******************************************
 * UTL_AWGNH_PR_MARKER2_STATE
 *****************************************/

class UTL_AWGNH_PR_MARKER2_STATE : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_AWGNH_PR_MARKER2_STATE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : 
			UTL_PROPERTY_BOOL_PM1D( property_id, description, maxChannels, false ) 
    {
    }
};

static UTL_AWGNH_PR_MARKER2_STATE *AWGNHMarker2State = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_INITIALIZE
//-------------------------------------------------------------------------------
//
class UTL_AWGNH_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:   

    // constructor
    UTL_AWGNH_PR_INITIALIZE (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
        : UTL_PROPERTY_INT_PINML(property_id, description) 
    {
    }

  void InitializeBrick(unsigned slot, unsigned instance){

    unsigned chan = ((instance > 3)  ? (instance - 4): instance) + 1;

    //Folowing have no hardware settings
    SET_CACHE_4(AWGNHCarrierFrequency,instance,0.0);
    SET_CACHE_4(AWGNHLoopCount,instance,0);      //Loop forever is default
    SET_CACHE_4(AWGNHRange,instance, AWGNH_MAX_OUTPUT_VOLTAGE);
    SET_CACHE_4(AWGNHDUTImpedance ,instance,50.0 );
    SET_CACHE_4(AWGNHSelectedPatternName ,instance, "");
    SET_CACHE_4(AWGNHNCOFreq ,instance, AWG_IO::GetInitialNCOFreq() );
    SET_CACHE_4(AWGNHPoints ,instance, 0);
    SET_CACHE_4(AWGNHQInversion ,instance,DSP_Q_NORMAL );

    AWG_IO::SetDigitalGain(slot,chan,0);
    SET_CACHE_4(AWGNHDigitalGain ,instance,0 );

    SET_CACHE_4(AWGNHAnalogGain,instance,1);

    SET_CACHE_4(AWGNHAutoGain,instance,1);

    //Disconnect AWG
    AWG_IO::Connect(slot,AWG_IO::AWGNH_DISCONNECTED);
    
    SET_CACHE_4(AWGNHConnectStateDUT,instance, CONNECT_OFF);
    SET_CACHE_4(AWGNHConnectStateRfIQ,instance, CONNECT_OFF);
    
    SET_CACHE_4(AWGNHConnectModeDUT,instance, DSP_MODE_SE);
    SET_CACHE_4(AWGNHConnectModeRfIQ,instance, DSP_MODE_SE);

    //Set sample rate
    AWG_IO::SetSampleRate(slot,AWG_IO::GetInitialSampleRate());
    SET_CACHE_4(AWGNHSampleRate,instance,AWG_IO::GetInitialSampleRate());
    SET_CACHE_4(AWGNHClockFrequency ,instance,AWG_IO::GetInitialSampleRate() );

    //  AWG_IO::SetupDac(slot,AWG_IO::IQ_DAC0,AWG_IO::DAC_NORMAL);
    //AWG_IO::SetupDac(slot,AWG_IO::CORR_DAC1,AWG_IO::DAC_NORMAL);

    //Set AnalogGain/Offset/DCMode etc..
    AWG_IO::SetModulation(slot,AWG_IO::IQ_DAC0,true); //NORMAL MODE
    AWG_IO::SetModulation(slot,AWG_IO::CORR_DAC1,true);

    //Set upconverter freq to 0 and disable upconversion
    AWG_IO::SetNCOFreq(slot, AWG_IO::IQ_DAC0, AWG_IO::GetInitialNCOFreq(),AWG_IO::GetInitialSampleRate());
    AWG_IO::SetNCOFreq(slot, AWG_IO::CORR_DAC1, AWG_IO::GetInitialNCOFreq(),AWG_IO::GetInitialSampleRate());
    AWG_IO::DisableUpconverter(slot,AWG_IO::IQ_DAC0);
    AWG_IO::DisableUpconverter(slot,AWG_IO::CORR_DAC1);
    SET_CACHE_4(AWGNHRfNCOEnabled,instance, false);

    //Set dc offset 
    //Set this first because offset is used in SetStaticOutput
    AWG_IO::SetOffsetVoltage(slot,AWG_IO::DAC_I,0.0);
    AWG_IO::SetOffsetVoltage(slot,AWG_IO::DAC_Q,0.0);
    AWG_IO::SetOffsetVoltage(slot,AWG_IO::DAC_I_CORR,0.0);
    AWG_IO::SetOffsetVoltage(slot,AWG_IO::DAC_Q_CORR,0.0);
    SET_CACHE_4(AWGNHOffset,instance,0.0);
    SET_CACHE_4(AWGNHOffsetMode,instance,DSP_OFFSET_INTERNAL);

    //Set dc output
    AWG_IO::SetStaticOutput(slot,AWG_IO::DAC_I,0.0);
    AWG_IO::SetStaticOutput(slot,AWG_IO::DAC_Q,0.0);
    AWG_IO::SetStaticOutput(slot,AWG_IO::DAC_I_CORR,0.0);
    AWG_IO::SetStaticOutput(slot,AWG_IO::DAC_Q_CORR,0.0);


    //Set output voltage
    AWG_IO::SetPeakOutputVoltage(slot, AWG_IO:: DAC_I,0.0 );
    AWG_IO::SetPeakOutputVoltage(slot, AWG_IO::DAC_Q,0.0 );
    AWG_IO::SetPeakOutputVoltage(slot, AWG_IO::DAC_I_CORR, 0.0);
    AWG_IO::SetPeakOutputVoltage(slot, AWG_IO::DAC_Q_CORR, 0.0);


    //Turn off Phase correction control
    AWG_IO::DisableQuadraturePhaseCorrection(slot);

    //Stops any waveforms being played out
    AWG_IO::StopWaveform(slot);
    SET_CACHE_4(AWGNHRunning,instance,false);

    //BOB For now, force cpu trigger untill trigger stuff updated.
    WriteFPGARegister(slot,FPGA_AWG_TRIG_SEL,0);//Temp Select CPU trigger
    WriteFPGARegister(slot,FPGA_AWG_TRIG_CPU_ENABLE,1);//Enable it

    //Turn off Interpolation
    AWG_IO::SetInterpolation(slot, 0,false/*zeroHold*/ );
    SET_CACHE_4(AWGNHInterpolationMode,instance, false);
    SET_CACHE_4(AWGNHInterpolationRatio,instance,1);

    //Set Src IQ modulation filter
    AWG_IO::SetIQFilter(slot,AWG_IO::IQ_FILTER_50MHZ);
    SET_CACHE_4(AWGNHFilterType ,instance,DSP_FILTER_LOW_PASS );
    SET_CACHE_4(AWGNHFilterFrequency ,instance,0.0 );


    AWG_IO::ClearMarker(slot, AWG_IO::MARKER_ALL);
    AWG_IO::EnableMarker(slot, AWG_IO::MARKER_ALL,false);
    AWGNHMarker1State->SetCache(instance, false);     
    AWGNHMarker2State->SetCache(instance, false);     

    AWG_IO::SetStaticDCOnStop(slot,chan,0.0);
    AWGNHStopLevel->SetCache(instance, 0.0);

    //BOB Yet to be implemented
    //AWGHSBStaticDC
    //AWGNHUpConversionStatus
  }
  
    void Write (const utl_IPinML& pins, const int& value) 
    {
      AWG_IO::DebugMessage("======AWGNH_PR_INITIALIZE::Write");
      logStatus("IN: UTL_AWGNH_PR_INITIALIZE::Write");
        // loop all pins and initialize
        utl_IPinMLIter ipin;

	bool brick1Initialized=false;
	bool brick2Initialized=false;
        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
        {
            int  slot     = (*ipin).GetBoardSlot();
            int  instance = (*ipin).GetInstance();

	    unsigned brick = SLOT_TO_BRICK(slot);

	    if(brick == 1 && brick1Initialized)
	      continue;
	    else if (brick == 2 && brick2Initialized)
	      continue;
	    AWG_IO::Initialize(slot,"awgnh",false);
	    InitializeBrick(slot, instance );
	    if(brick ==1)
	      brick1Initialized = true;
	    else
	      brick2Initialized = true;
        }
    }
};

static UTL_AWGNH_PR_INITIALIZE* AWGNHInitialize = NULL;




/*****************************************************
 * UTL_AWGNH_PR_CONNECT 
 *
 *  We only support DSP_TO_DUT & DSP_TO_COAX2
 *  RF.ConnectAWG API specifies DSP_TO_COAX2 (carry over from RF32)
 ******************************************************/
class UTL_AWGNH_PR_CONNECT : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_AWGNH_PR_CONNECT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxBoards) :
      UTL_PROPERTY_STRUCT_PINML(property_id, description), maxBoards(maxBoards)
    {
    }

    // validate path and mode
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
      // get reference to struct
      const UTL_DSP_CONNECT_STRUCT& st = (const UTL_DSP_CONNECT_STRUCT&) value;
  
      for ( utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ipin++)
      {

	SITE site   = (*ipin).GetSite();
	unsigned int pinIdx = (*ipin).GetPinIndex();

	DSPConnectPathS  pathS = st.Path[site][pinIdx];
	
	// check connect task
	if (st.Task == UTL_DSP_CONNECT_TASK)
	  {
	    // validate path
	    if (pathS != DSPConnectPathS(DSP_TO_DUT) 
		&& pathS != DSPConnectPathS(DSP_TO_COAX2)) //Connection to RFNH Source Module
	      {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Connect Path", 
				UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	      }

	    // validate connection Mode
	    DSPConnectModeM1D  modeM1D (pins.GetNumPins(), DSPConnectModeM(st.Mode));
	    if (pathS == DSPConnectPathS(DSP_TO_DUT)
		&& !(AWGNHPropertyManager->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_DUT, pins, modeM1D)))
	      return false;
	    else if (pathS == DSPConnectPathS(DSP_TO_COAX2)
		     && !(AWGNHPropertyManager->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_COAX2, pins, modeM1D)))
	      return false;
        }
      
      // check disconnect task
      else if (st.Task == UTL_DSP_DISCONNECT_TASK)
        {
          // validate path
	    if (pathS != DSPConnectPathS(DSP_TO_DUT)
		&& pathS != DSPConnectPathS(DSP_TO_COAX2))
            {
              UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Connect Path", 
                              UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
              return false;
            }
        }
      else
        { // report invalid task and return not valid
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Connect Task", 
                          UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), 
                          __FILE__, __LINE__);
          return false;
        }
      }

      // made it here; everything is valid
      return true;
    }

    // validate path and mode (hardware type)
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
      // get reference to struct
      const UTL_DSP_CONNECT_STRUCT& st = (const UTL_DSP_CONNECT_STRUCT&) value;

        SiteIter siter = ActiveSites.Begin();
	
        DSPConnectPathS  pathS = st.Path[(*siter)][pin_index];

	// check connect task
	if (st.Task == UTL_DSP_CONNECT_TASK)
	  {
	    // validate path
	    if (pathS != DSPConnectPathS(DSP_TO_DUT)
		&& pathS != DSPConnectPathS(DSP_TO_COAX2))
	      {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Connect Path", 
				UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), 
				__FILE__, __LINE__);
		return false;
	      }

	    if (pathS == DSPConnectPathS(DSP_TO_DUT)
            && !(AWGNHConnectModeDUT->Validate(hw_type, DSPConnectModeM(st.Mode))))
          return false;
	    else if (pathS == DSPConnectPathS(DSP_TO_COAX2)
                 && !(AWGNHConnectModeRfIQ->Validate(hw_type, DSPConnectModeM(st.Mode))))
          return false;
      }

      // check disconnect task
      else if (st.Task == UTL_DSP_DISCONNECT_TASK)
      {
        // validate path
	    if (pathS != DSPConnectPathS(DSP_TO_DUT)
		&& pathS != DSPConnectPathS(DSP_TO_COAX2))
        {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Connect Path", 
                          UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), 
                          __FILE__, __LINE__);
          return false;
        }
      }
      else
        {
          // report invalid task and return not valid
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Connect Task", 
                          UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
          return false;
        }

      // made it here; everything is valid
      return true;
    }

    // UTL_DSP_CONNECT_TASK
    void WriteConnect (const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& st)
    {
      logStatus("IN: WriteConnect");
      utl_IPinMLIter ipin;
      bool brick1Connected=false;
      bool brick2Connected=false;
      // loop pins
      for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
	SITE  site   = (*ipin).GetSite();
	unsigned int  pinIdx = (*ipin).GetPinIndex();
        int instance = (*ipin).GetInstance();
	unsigned int ch=(*ipin).GetBoardChannel();
	unsigned slot = (*ipin).GetBoardSlot();
	DSPConnectPathS pathS = st.Path[site][pinIdx];
	DSPConnectModeS modeS = st.Mode;
	unsigned brick = SLOT_TO_BRICK(slot);

	if( (brick == 1) && (brick1Connected))
	  continue;
	else if( (brick == 2) && (brick2Connected))
	  continue;
	else if(brick ==0) //Code for "slot not valid"
	  continue;//Should never get here
  
        if (( pathS == DSP_TO_DUT)
            && AWGNHConnectStateDUT->IsRedundant (instance, CONNECT_ON) 
            && AWGNHConnectModeDUT->IsRedundant (instance, modeS))
          continue;
        else if ((pathS == DSP_TO_COAX2) 
                 && AWGNHConnectStateRfIQ->IsRedundant (instance, CONNECT_ON) 
                 && AWGNHConnectModeRfIQ->IsRedundant (instance, modeS))
          continue;
	else if( pathS != DSP_TO_DUT && pathS != DSP_TO_COAX2){
	  UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to Connect in awgnh driver failed because of illegal connection",  
			  *((const utl_PinSRec*)ipin), UTL_VOID, 
			  __FILE__, __LINE__); 
	  continue;
	}


        if (pathS == DSP_TO_DUT){
	  AWG_IO::Connect(slot,AWG_IO::AWGNH_CONNECTION_DUT ); 
	  SET_CACHE_4(AWGNHConnectStateDUT,instance, CONNECT_ON);
	  SET_CACHE_4(AWGNHConnectModeDUT,instance,modeS);
 
 	}else if(pathS == DSP_TO_COAX2) {
	  AWG_IO::Connect(slot,AWG_IO::AWGNH_CONNECTION_SRC ); 
	  SET_CACHE_4(AWGNHConnectStateRfIQ,instance,CONNECT_ON);
	  SET_CACHE_4(AWGNHConnectModeRfIQ,instance,modeS);
	}
	if(brick==1)
	  brick1Connected=true;
	else
	  brick2Connected=true;
	DelayManager->QueueSystemDelay(  1.0e-3);

      }
    }

    // UTL_DSP_DISCONNECT_TASK
    void WriteDisconnect (const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& st)
    {
      logStatus("IN: WriteDisconnect");
      bool brick1Disconnected=false;
      bool brick2Disconnected=false;
      utl_IPinMLIter ipin;
      // loop pins
      for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
        int instance = (*ipin).GetInstance();
	SITE site   = (*ipin).GetSite();
	unsigned int pinIdx = (*ipin).GetPinIndex();
	unsigned int ch=(*ipin).GetBoardChannel();
	unsigned slot = (*ipin).GetBoardSlot();
	unsigned brick = SLOT_TO_BRICK(slot);
	DSPConnectPathS pathS = st.Path[site][pinIdx];
	
	if( (brick == 1) && (brick1Disconnected))
	  continue;
	else if( (brick == 2) && (brick2Disconnected))
	  continue;
	else if(brick ==0) //Code for "slot not valid"
	  continue;//Should never get here


        // check for redundancy
        if (pathS == DSPConnectPathS(DSP_TO_DUT)
            && AWGNHConnectStateDUT->IsRedundant (instance, CONNECT_OFF))
          continue;
        else if (pathS == DSPConnectPathS(DSP_TO_COAX2)
                 && AWGNHConnectStateRfIQ->IsRedundant (instance, CONNECT_OFF))
          continue;
	else if( pathS != DSP_TO_DUT && pathS != DSP_TO_COAX2){
	  UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to Disconnect in awgnh driver failed because of illegal connection",  
			  *((const utl_PinSRec*)ipin), UTL_VOID, 
			  __FILE__, __LINE__); 
	  continue;
	}

        // disconnect path
	AWG_IO::Connect(slot,AWG_IO::AWGNH_DISCONNECTED);

        SET_CACHE_4(AWGNHConnectStateDUT,instance, CONNECT_OFF);
        SET_CACHE_4(AWGNHConnectStateRfIQ,instance, CONNECT_OFF);

        SET_CACHE_4(AWGNHConnectModeDUT,instance, DSP_MODE_SE);
        SET_CACHE_4(AWGNHConnectModeRfIQ,instance, DSP_MODE_SE);


      }

    }

    // make connection
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {

      // get reference to struct
      const UTL_DSP_CONNECT_STRUCT& st =(const UTL_DSP_CONNECT_STRUCT&) value;

      // check task
      switch (st.Task)
      {
        case UTL_DSP_CONNECT_TASK:
          WriteConnect (pins, st);
          break;

        case UTL_DSP_DISCONNECT_TASK:
          WriteDisconnect (pins, st); 
          break;
      }
    }

private:
  int const maxBoards;
};

//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_GAIN
//-------------------------------------------------------------------------------
//
class UTL_AWGNH_PR_GAIN : public UTL_PROPERTY_STRUCT_PINML
{
public:

    // constructor
    UTL_AWGNH_PR_GAIN(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
        : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }
 
    // validate
    //
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {

        bool status = false;

        // get reference to struct
        //
        const UTL_DSP_GAIN_STRUCT& st =(const UTL_DSP_GAIN_STRUCT&) value;
        
        if ( UTL_DSP_GAIN_DIGITAL_TASK == st.Task ||
        	 UTL_DSP_GAIN_NO_TYPE_TASK == st.Task)
        {
            if ( !AWGNHPropertyManager->ValidateProperty(UTL_DSP_PR_DIGITAL_GAIN, pins, st.Gain) )
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Digital Gain Value",
                            UTL_VOID, NO_SITES, 
                            "property", this->GetName(),
                            __FILE__, __LINE__);              
                return false;
            }
        }
        else if ( UTL_DSP_GAIN_ANALOG_TASK == st.Task )
        {
	        if ( !AWGNHPropertyManager->ValidateProperty(UTL_DSP_PR_ANALOG_GAIN, pins, st.Gain) )
	        //if(st.Gain<0 || st.Gain>.7)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Analog Gain Value",
                            UTL_VOID, NO_SITES, 
                            "property", this->GetName(),
                            __FILE__, __LINE__);              
                return false;
            }
        }
        else if ( UTL_DSP_GAIN_AUTO_TASK == st.Task )
        {
	        if ( !AWGNHPropertyManager->ValidateProperty(UTL_DSP_PR_AUTO_GAIN, pins, st.Gain) )
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Auto Gain Value",
                            UTL_VOID, NO_SITES, 
                            "property", this->GetName(),
                            __FILE__, __LINE__);              
                return false;
            }
        }
        else
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Gain Task",
                            UTL_VOID, NO_SITES, 
                            "property", this->GetName(),
                            __FILE__, __LINE__);
            return false;
        }

        return true;
    }

    // write
    //
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
  {
    AWG_IO::DebugMessage("======AWGNH_PR_GAIN::Write");
    logStatus("IN: UTL_AWGNH_PR_GAIN::Write");
    // get reference to struct
    //
    const UTL_DSP_GAIN_STRUCT& st =(const UTL_DSP_GAIN_STRUCT&) value;
    utl_IPinMLIter ipin;
    
    
    for (ipin = pins.Begin(); !ipin.End(); ipin++)
    {
	SITE  siteIndex = (*ipin).GetSite();
	unsigned int  instance  = (*ipin).GetInstance();
	unsigned int  pinIndex  = (*ipin).GetPinIndex();
	unsigned int  slot      = (*ipin).GetBoardSlot();
	unsigned int  channel   = (*ipin).GetBoardChannel();
	
	float gain      = st.Gain[siteIndex][pinIndex];
	
	if ( UTL_DSP_GAIN_DIGITAL_TASK == st.Task ||
	     UTL_DSP_GAIN_NO_TYPE_TASK == st.Task)
	  {
        // for digital gain, gain is specified as a signed ratio from -1 to 1
	    AWG_IO::SetDigitalGain(slot, channel,  gain);
	    AWGNHDigitalGain->SetCache( instance, gain );
	  }
	else if ( UTL_DSP_GAIN_ANALOG_TASK == st.Task )
	  {
        // for analog gain, gain is specified as a positive float from 0 to 1
	    //  obtain cached range
	    float cachedRange = AWGNHRange->GetCache(instance);
	    if (AWGNH_RANGE_NONE == cachedRange) 
	    {
    		// if range is not yet cached, just defaulted to 1.0V
    		cachedRange =AWGNH_MAX_OUTPUT_VOLTAGE ;
	    }
	    
	    // adjust for analog gain
	    float adjRange = cachedRange * gain;

	    // adjust for DUT Impedance
		double dut_impedance = AWGNHDUTImpedance->GetCache(instance);
		double scale_factor = (dut_impedance > 0) ? dut_impedance /
	   	      (AWGNH_INTERNAL_IMPEDANCE + dut_impedance): 1/2;  // set default scale factor to 1/2 based on assumed DUT impedance of 50 ohms == NH internal impedance
		adjRange /= scale_factor;
	    
	    // set range
	    logStatus("IN: UTL_AWGNH_PR_GAIN::Write channel=%d",channel);
	    AWG_IO::SetPeakOutputVoltage(slot,  channel,  adjRange);
	    AWGNHAnalogGain->SetCache(instance, gain);
	  }
    else if (UTL_DSP_GAIN_AUTO_TASK == st.Task)
      {
        //  For auto gain, gain is specified as a signed float from -1 to 1
        //  Attempt to achieve requested gain using analog gain first.
      
        // cache auto gain setting
 	    AWGNHAutoGain->SetCache( instance, gain );

        float sign = 1;
        float digitalGain = 1;
        float analogGain ;
        
        if(gain < 0)
        {
            sign = -1;
            gain = -1*gain;
        }
        
        analogGain = gain;
        
        double adjRange = AWGNHRange->GetCache(instance);
        float minGain;
	    // Not sure if the range can ever be 0, but just in case...
        adjRange = (adjRange !=0) ? adjRange : AWGNH_MAX_OUTPUT_VOLTAGE;
        
	    // adjust for DUT Impedance
		double dut_impedance = AWGNHDUTImpedance->GetCache(instance);
		double scale_factor = (dut_impedance > 0) ? dut_impedance /
	   	      (AWGNH_INTERNAL_IMPEDANCE + dut_impedance): 1; // set default scale factor to 1

		adjRange /= scale_factor;
        
        minGain = AWGNH_MIN_OUTPUT_VOLTAGE/adjRange;

        if (analogGain < minGain)
        {
	        analogGain =  minGain;
            digitalGain = gain/analogGain;
        }

       //Address inversion using digital gain
        digitalGain *= sign;
        
	    // set range
	    AWG_IO::SetPeakOutputVoltage(slot,  channel,  adjRange);

         // cache analog gain setting
	    AWGNHAnalogGain->SetCache(instance, analogGain);

        // set digital gain
	    AWG_IO::SetDigitalGain(slot, channel,  digitalGain);
	    AWGNHDigitalGain->SetCache( instance, digitalGain );
        
       
      } // end if
    } // end for
  } //end Write()
};

//=========================================================================================================================// 
// UNISON GDT CLASS 
//=========================================================================================================================// 
 #ifdef BOB
//------------------------------------------------------------------------------------------------- 
// Class used to create the AWGHSB GDT panels and enumerations. 
//------------------------------------------------------------------------------------------------- 
class AWGHSB_GDT_Instrument: public DSP_GDT_Instrument 
{ 
private:
    enum AWGHSB_GDT_PANEL
    {
        AWGHSB_GDT_PANEL_MAIN,
        AWGHSB_GDT_PANEL_AWGHSB,
        AWGHSB_GDT_PANEL_AWGHSB_2,
        AWGHSB_GDT_PANEL_AWGHSB_3,
        AWGHSB_GDT_PANEL_SWGHSB
    };
  
public: 
    AWGHSB_GDT_Instrument(int hw_type) : DSP_GDT_Instrument(hw_type) 
    {
        #ifdef TRACE_AWGNH
            printf("TRACE[AWGHSB] =====> Created AWGHSB_GDT_INSTRUMENT : hardware type %d\n", hw_type);
        #endif 
    } 

    ~AWGHSB_GDT_Instrument() 
    {
    } 
        
    virtual void InitializeSpecific()    
    { 
        bool isSwghsb = false;
        bool isAwghsb = false;
        bool isAwghsbBaseline2 = false;
        bool isAwghsbBaseline3 = false;

        #ifdef TRACE_AWGNH
            printf("TRACE_AWGNH => Entering AWGHSB_GDT_Instrument::InitializeSpecific ()\n"); 
        #endif 
 
        //Register GDT panel for awghsb
        if ( GetHardwareType() == AWGNHDriver->HWTypeSWGHSB )
        {
            //Register GDT panel for swghsb
            RegisterPanel("awghsb",                
                          AWGHSB_GDT_PANEL_MAIN,
                          new UTL_GDT_PANEL("GDT_SWGHSB_Link", "SwgHsb.xml", "swghsb", AWGNHDriver->HWTypeSWGHSB));

            isSwghsb = true;

            #ifdef TRACE_AWGNH
                printf("TRACE_AWGNH ==> AWGHSB_GDT_Instrument::InitializeSpecific () -- Registered GDT Panel for SWGHSB\n"); 
            #endif 
        }
        else if ( GetHardwareType() == AWGNHDriver->HWTypeAWGHSB_BL2 )
        {
            RegisterPanel("awghsb",
                          AWGHSB_GDT_PANEL_MAIN,
                          new UTL_GDT_PANEL("GDT_AWGHSB_Link", "AwgHsb_BL2.xml", "awghsb_bl2", AWGNHDriver->HWTypeAWGHSB_BL2)); 

            isAwghsbBaseline2 = true;

            #ifdef TRACE_AWGNH
                printf("TRACE_AWGNH ==> AWGHSB_GDT_Instrument::InitializeSpecific () -- Registered GDT Panel for AWGHSB BASELINE 2\n"); 
            #endif 
        }
        else if ( GetHardwareType() == AWGNHDriver->HWTypeAWGHSB_BL3 )
        {
            RegisterPanel("awghsb",
                          AWGHSB_GDT_PANEL_MAIN,
                          new UTL_GDT_PANEL("GDT_AWGHSB_Link", "AwgHsb_BL3.xml", "awghsb_bl3", AWGNHDriver->HWTypeAWGHSB_BL3)); 

            isAwghsbBaseline3 = true;

            #ifdef TRACE_AWGNH
                printf("TRACE_AWGNH ==> AWGHSB_GDT_Instrument::InitializeSpecific () -- Registered GDT Panel for AWGHSB BASELINE 3\n"); 
            #endif 
        }
        else // defaults to baseline 2; assumption: no board lower than baseline 2 is in use
        {
            RegisterPanel("awghsb",
                          AWGHSB_GDT_PANEL_MAIN,
                          new UTL_GDT_PANEL("GDT_AWGHSB_Link", "AwgHsb_BL2.xml", "awghsb_BL2", AWGNHDriver->HWTypeAWGNH)); 

            isAwghsb = true;

            #ifdef TRACE_AWGNH
                printf("TRACE_AWGNH ==> AWGHSB_GDT_Instrument::InitializeSpecific () -- Registered GDT Panel for AWGHSB\n"); 
            #endif 
        }

        // load the valid AWGHSB enumeration for Q Inversion Mode
        LoadEnum(DSP_GDT_PR_UPCONVERSION_Q, 0, "Q_NORMAL", DSP_Q_NORMAL);
        LoadEnum(DSP_GDT_PR_UPCONVERSION_Q, 1, "Q_INVERTED", DSP_Q_INVERTED);
        
        // Load the valid AWGHSB enumerations for start trigger. 
        LoadEnum(DSP_GDT_PR_TRIGGER_START_STATE, 0, "CONNECT_ON", CONNECT_ON); 
        LoadEnum(DSP_GDT_PR_TRIGGER_START_STATE, 1, "CONNECT_OFF", CONNECT_OFF); 
        
        // Load the valid AWGHSB enumerations for step trigger. 
        LoadEnum(DSP_GDT_PR_TRIGGER_STEP_STATE, 0, "CONNECT_ON", CONNECT_ON); 
        LoadEnum(DSP_GDT_PR_TRIGGER_STEP_STATE, 1, "CONNECT_OFF", CONNECT_OFF); 
        
        // Load the valid AWGHSB enumerations for next trigger. 
        LoadEnum(DSP_GDT_PR_TRIGGER_NEXT_STATE, 0, "CONNECT_ON", CONNECT_ON); 
        LoadEnum(DSP_GDT_PR_TRIGGER_NEXT_STATE, 1, "CONNECT_OFF", CONNECT_OFF); 
        
        // Load the valid AWGHSB enumerations for stop trigger. 
        LoadEnum(DSP_GDT_PR_TRIGGER_STOP_STATE, 0, "CONNECT_ON", CONNECT_ON); 
        LoadEnum(DSP_GDT_PR_TRIGGER_STOP_STATE, 1, "CONNECT_OFF", CONNECT_OFF); 
        
        // Load the valid AWGHSB enumerations for connect mode. 
        LoadEnum(DSP_GDT_PR_CONNECT_MODE_DUT, 0, "DSP_MODE_SE",    DSP_MODE_SE); 
        LoadEnum(DSP_GDT_PR_CONNECT_MODE_DUT, 1, "DSP_MODE_DIFF",  DSP_MODE_DIFF); 
        
        // Load the valid AWGHSB enumerations for offset mode. 
        LoadEnum(DSP_GDT_PR_OFFSET_MODE, 0, "DSP_OFFSET_GROUND",   DSP_OFFSET_GROUND); 
        LoadEnum(DSP_GDT_PR_OFFSET_MODE, 1, "DSP_OFFSET_DUT",      DSP_OFFSET_DUT); 
        LoadEnum(DSP_GDT_PR_OFFSET_MODE, 2, "DSP_OFFSET_INTERNAL", DSP_OFFSET_INTERNAL); 

        // Load the valid AWGHSB enumerations for clock source. 
        LoadEnum(DSP_GDT_PR_CLOCK_SOURCE, 0, "DSP_CLOCK_INTERNAL", DSP_CLOCK_INTERNAL); 
        LoadEnum(DSP_GDT_PR_CLOCK_SOURCE, 1, "DSP_CLOCK_DUT",      DSP_CLOCK_DUT); 
        
       // Load the valid AWGHSB enumerations for filter. 
        LoadEnum(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, 0, "BYPASS",   DSP_FILTER_BYPASS); 
        LoadEnum(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, 1, "LOW_PASS", DSP_FILTER_LOW_PASS); 
        

#ifdef TRACE_AWGNH
    printf("TRACE_AWGNH => Leaving AWGHSB_GDT_Instrument::InitializeSpecific\n"); 
#endif 
    
  } 
}; 

#endif




//-------------------------------------------------------------------------------
// AWGNH_DRIVER::AWGNH_DRIVER()
//-------------------------------------------------------------------------------
AWGNH_DRIVER::AWGNH_DRIVER() : UTL_DRIVER("awgnh", "dsp", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  setLogFileName("awgnh");
  logStatus("IN: AWGNH_DRIVER constructor");		
    // register all supported hardware types
  HWTypeAWGNH     = RegisterHardwareType(UTL_NH_HWTYPE_AWGNH);
  logStatus("TRACE[AWGNH] => Registered supported hardware type 'AWGNH'     %d\n", HWTypeAWGNH);
}

//-------------------------------------------------------------------------------
// AWGNH_DRIVER::~AWGNH_DRIVER()
//-------------------------------------------------------------------------------
AWGNH_DRIVER::~AWGNH_DRIVER()
{
  if(AWGNHHardware != NULL)
    delete AWGNHHardware;
  AWGNHHardware = NULL;
}

//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_MARKER 
//-------------------------------------------------------------------------------
class UTL_AWGNH_PR_MARKER : public UTL_PROPERTY_STRUCT_PINML
{

private:

    void WriteLoadMarker    (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st, AWG_IO::MARKER_SEL);
    void WriteClearMarker   (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st, AWG_IO::MARKER_SEL);
    void WriteEnableMarker  (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st, AWG_IO::MARKER_SEL);
    void WriteDisableMarker (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st, AWG_IO::MARKER_SEL);

public:

    // constructor
    UTL_AWGNH_PR_MARKER(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
      : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    { }
  
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;

    void Write    (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};


// validate
bool UTL_AWGNH_PR_MARKER::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value ) const
{
  
  // get reference to struct
  const UTL_DSP_MARKER_STRUCT& st =(const UTL_DSP_MARKER_STRUCT&) value;
  
  // validate tasks
  if ( UTL_DSP_MARKER_READ_TASK      == st.Task )
    {
      // invalid tasks for AWGNH
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      return false;
    }
  
  if( UTL_DSP_MARKER_GET_STATE_TASK == st.Task )
    {
		switch( st.Marker )
		{
			case	UTL::DSP_MARKER_1	:
			case	UTL::DSP_MARKER_2	:
			case	UTL::DSP_MARKER_ALL	:
			{
				break;
			}
			default :
			{
			  // invalid tasks for AWGNH
			  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			  return false;
			}
		}
    }

  return true;
}

// validate (hardware type)
bool UTL_AWGNH_PR_MARKER::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{

  // get reference to struct
  const UTL_DSP_MARKER_STRUCT& st =(const UTL_DSP_MARKER_STRUCT&) value;

  // validate tasks
  if ( UTL_DSP_MARKER_READ_TASK      == st.Task )
    {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Marker Task", 
                      UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
      return false;
    }
  
  if( UTL_DSP_MARKER_GET_STATE_TASK == st.Task )
    {
		switch( st.Marker )
		{
			case	UTL::DSP_MARKER_1	:
			case	UTL::DSP_MARKER_2	:
			case	UTL::DSP_MARKER_ALL	:
			{
				break;
			}
			default :
			{
			  // invalid tasks for AWGNH
			  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			  return false;
			}
		}
    }

  return true;
}


// UTL_DSP_MARKER_LOAD_TASK
/***************************************************************************
 * NOTE:
 *   The RFSetupManager assumes that for MODULATION_I_Q, two pins exist (one for I and 1 for Q)
 *   So it creates two pins: nn_AWG_I_1
 *                           nn_AWG_Q_1
 *   Where nn is the RFNH pin name and the _1 is for TONE_1. Will be 2 for TONE_2
 *
 *   But the user will pass down a Data array that only has pin info for 1 pin
 *      Pinml SrcPins ="p1";
 *      UnsignedM2D markers(SrcPins.GetNumPins(),4); //4 is the number of markers for each pin
 *
 *    The "for loop" below (from pins.Begin to Pins.End) would try to get info for two pins
 *    resulting in trying to index beyond the Data array resulting in an Error.
 *
 *    So we need to keep track of which bricks we've already loaded the markers on 
 *    to prevent indexing beyond Data
 *
 *****************************************************************************/
void UTL_AWGNH_PR_MARKER::WriteLoadMarker (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st, AWG_IO::MARKER_SEL whichMarker)
{
    // get waveform
    const UTL_DSP_WAVEFORM* waveform = st.Waveform;
    if(!waveform)
      return;
    char * waveName = (char *)st.Waveform->GetName();
    if(AWGNHHardware->GetWaveform(waveName) ==false){
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not defined", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
      return ;
    }
  
    // get trigger struct
    const UTL_DSP_MARKER_STRUCT& markerStruct = (const UTL_DSP_MARKER_STRUCT&)(st);

    // loop pins
    utl_IPinMLIter ipin;
    bool slotProcessed[2]={false,false};
    for (ipin = pins.Begin(); !ipin.End(); ipin++)
    {
      int  instance = (*ipin).GetInstance();

      if( (whichMarker ==  AWG_IO::MARKER_1) || (whichMarker ==  AWG_IO::MARKER_ALL))
	AWGNHMarker1State->SetCache(instance, true);
      if( (whichMarker ==  AWG_IO::MARKER_2) || (whichMarker ==  AWG_IO::MARKER_ALL))
	AWGNHMarker2State->SetCache(instance, true);

      unsigned numMarkers=markerStruct.Data.GetSize(1);//Contains number of elements in Marker array
      if(numMarkers > MAX_AWGNH_MARKERS)
	numMarkers=MAX_AWGNH_MARKERS;
      unsigned Markers[4];//Max markers
      for(unsigned i=0; i<numMarkers; i++)
	Markers[i]=markerStruct.Data[(*ipin).GetSite()][(*ipin).GetPinIndex()][i];

      bool  singleShot     = markerStruct.SingleShot;
      AWGNHHardware->LoadMarkers((*ipin).GetBoardSlot(),whichMarker, Markers, numMarkers, singleShot, waveName);
    }
}


// UTL_DSP_MARKER_CLEAR_TASK
void UTL_AWGNH_PR_MARKER::WriteClearMarker (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st, AWG_IO::MARKER_SEL whichMarker)
{
    // get waveform
    const UTL_DSP_WAVEFORM* waveform = st.Waveform;
    if(!waveform)
      return;
    char * waveName = (char *)st.Waveform->GetName();
    if(AWGNHHardware->GetWaveform(waveName) ==false){
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not defined", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
      return ;
    }

    // loop pins
    utl_IPinMLIter ipin;
    bool slotProcessed[2]={false,false};
    for (ipin = pins.Begin(); !ipin.End(); ipin++)
    {
      unsigned slot=(*ipin).GetBoardSlot();
      if(slot==GetNHBrickSlot(1)){
	if(slotProcessed[0])
	  continue;
	else
	  slotProcessed[0]=true;
      }else if(slot==GetNHBrickSlot(2)){
	if(slotProcessed[1])
	  continue;
	else
	  slotProcessed[0]=true;
      }
      
      AWGNHHardware->ClearMarkers(slot, whichMarker, waveName);
    }
}

// UTL_DSP_MARKER_ENABLE_TASK
void UTL_AWGNH_PR_MARKER::WriteEnableMarker (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st, AWG_IO::MARKER_SEL whichMarker)
{
    // loop pins
    utl_IPinMLIter ipin;
    bool slotProcessed[2]={false,false};
    for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
	unsigned slot=(*ipin).GetBoardSlot();
        int  instance = (*ipin).GetInstance();

	if( (whichMarker ==  AWG_IO::MARKER_1) || (whichMarker ==  AWG_IO::MARKER_ALL))
	  AWGNHMarker1State->SetCache(instance, true);
	if( (whichMarker ==  AWG_IO::MARKER_2) || (whichMarker ==  AWG_IO::MARKER_ALL))
	  AWGNHMarker2State->SetCache(instance, true);

	if(slot==GetNHBrickSlot(1)){
	  if(slotProcessed[0])
	    continue;
	  else
	    slotProcessed[0]=true;
	}else if(slot==GetNHBrickSlot(2)){
	  if(slotProcessed[1])
	    continue;
	  else
	    slotProcessed[0]=true;
	}

	AWG_IO::EnableMarker ((*ipin).GetBoardSlot(), whichMarker,true); 
    }
}

// UTL_DSP_MARKER_DISABLE_TASK
void UTL_AWGNH_PR_MARKER::WriteDisableMarker (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st,AWG_IO::MARKER_SEL whichMarker )
{
    // loop pins
    utl_IPinMLIter ipin;
    bool slotProcessed[2]={false,false};
    for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
	unsigned slot=(*ipin).GetBoardSlot();
	int  instance = (*ipin).GetInstance();

	if( (whichMarker ==  AWG_IO::MARKER_1) || (whichMarker ==  AWG_IO::MARKER_ALL))
	  AWGNHMarker1State->SetCache(instance, false);
	if( (whichMarker ==  AWG_IO::MARKER_2) || (whichMarker ==  AWG_IO::MARKER_ALL))
	  AWGNHMarker2State->SetCache(instance, false);
	
	if(slot==GetNHBrickSlot(1)){
	  if(slotProcessed[0])
	    continue;
	  else
	    slotProcessed[0]=true;
	}else if(slot==GetNHBrickSlot(2)){
	  if(slotProcessed[1])
	    continue;
	  else
	    slotProcessed[0]=true;
	}

	AWG_IO::EnableMarker ((*ipin).GetBoardSlot(), whichMarker,false); //Only need to do this once per slot
      }
}

// UTL_DSP_MARKER_GET_STATE_TASK
void WriteGetState (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st, AWG_IO::MARKER_SEL AMarker)
{
  utl_IPinMLIter ipin;
  for (ipin = pins.Begin(); !ipin.End(); ipin++)
    {
      // save to cache (copy from _1 or _2 properties to base one)
      //
      int instance = (*ipin).GetInstance();
      if ( st.Marker == UTL::DSP_MARKER_1 )
	{
	  AWGNHMarkerState->SetCache(instance, AWGNHMarker1State->GetCache(instance) );
	}
      else
	{
	  AWGNHMarkerState->SetCache(instance, AWGNHMarker2State->GetCache(instance) );
	}
    }
}

// write
void UTL_AWGNH_PR_MARKER::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
 
  // get reference to struct
  const UTL_DSP_MARKER_STRUCT& st = (const UTL_DSP_MARKER_STRUCT&) value;
  
  AWG_IO::MARKER_SEL AMarker;
  switch(st.Marker)
    {
    case UTL::DSP_MARKER_1:
      AMarker=AWG_IO::MARKER_1;
      break;
    case UTL::DSP_MARKER_2:
      AMarker=AWG_IO::MARKER_2;
      break;
    case UTL::DSP_MARKER_ALL:
      AMarker=AWG_IO::MARKER_ALL;
      break;
    default://Validate catches illegals
      break;
    }
  
  if ( UTL_DSP_MARKER_LOAD_TASK == st.Task )
    {
      WriteLoadMarker (pins, st,AMarker );            
    }
  else if ( UTL_DSP_MARKER_CLEAR_TASK == st.Task )
    {
      WriteClearMarker (pins, st,AMarker );
    }
  else if ( UTL_DSP_MARKER_ENABLE_TASK == st.Task )
    {
      WriteEnableMarker(pins, st, AMarker);
    }
  else if ( UTL_DSP_MARKER_DISABLE_TASK  == st.Task )
    {
      WriteDisableMarker(pins, st,AMarker );
    }
  else if ( UTL_DSP_MARKER_GET_STATE_TASK  == st.Task )
    {
      WriteGetState(pins, st, AMarker);
    }
}


//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_PREPARE
//-------------------------------------------------------------------------------
class UTL_AWGNH_PR_PREPARE: public UTL_PROPERTY_INT_PINML
{

private:
  int const maxBoards;

    void PrepareFilter            (unsigned int slot, unsigned int channel, unsigned int instance, int hwType, UTL::DSP_FILTER_TYPE filterType, float filterFrequency);
    void PrepareRange             (unsigned int slot, unsigned int channel, unsigned int instance, float range);
    void PrepareUpconversion      (unsigned int slot, unsigned int channel, unsigned int instance, bool isRFModulation);
    void PrepareWaveform          (const utl_IPinML& pins, bool isRFPrepare);

public:   

    // constructor
    UTL_AWGNH_PR_PREPARE (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxBoards) 
      : UTL_PROPERTY_INT_PINML(property_id, description), maxBoards(maxBoards)
    { }
  
    bool Validate (const utl_IPinML& pins, const int& value) const;
    bool Validate (int hw_type, int pin_index, const int& value) const;

    void Write (const utl_IPinML& pins, const int& value) ;

};


bool UTL_AWGNH_PR_PREPARE::Validate (const utl_IPinML& pins, const int& value) const
{
  logStatus("IN: UTL_AWGNH_PR_PREPARE::Validate");
  
  // get waveform manager instance
  UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
  if (!waveform_manager)
    return false;
  {
    // see if any wavform is selected
    UTL_CONST_WAVEFORM_ITERATOR iwave;
    const UTL_DSP_WAVEFORM* waveform = dynamic_cast<const UTL_DSP_WAVEFORM*>(waveform_manager->GetFirstSelectedWaveform(iwave));
    
    while (waveform)
      {
	utl_IPinML awgPins = UTL_GetInternalPinML(waveform->GetSelectedPins());
	utl_HWAttr attr = awgPins.GetHWTypes();
	//Only validate awg waveforms
	if (attr.Contains(AWGNHDriver->HWTypeAWGNH))
	  { 
	    // check range (convert from M to M1D)
	    if(waveform->GetIsRFModulation() == false){ //In RFModulation, range, gain, and offset are set by rfnh driver via UTLAWGNH_PR_RF_SETUP property
	      FloatM1D range(pins.GetNumPins(), waveform->GetRange());
	      //#ifdef BOB_causes_Error
	      //if (!AWGNHPropertyManager->ValidateProperty(UTL_DSP_PR_RANGE, awgPins, range))
	      if (!AWGNHRange->Validate(pins, range))
		{
		  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		  return false;
		}
	      //#endif
	    }  
	    FloatM1D sampleRate(pins.GetNumPins(), waveform->GetSampleRate());
	    if (!AWGNHPropertyManager->ValidateProperty(UTL_DSP_PR_SAMPLE_RATE, pins, sampleRate))
	      {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Sample Rate", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	      }
	    
	    // check points (convert from M to M1D)
	    UnsignedM1D points(pins.GetNumPins(), waveform->GetPoints());
	    if (!AWGNHPropertyManager->ValidateProperty(UTL_DSP_PR_POINTS, pins, points))
	      {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Points", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	      }
	  }
	// get next waveform
	waveform = dynamic_cast<const UTL_DSP_WAVEFORM*>(waveform_manager->GetNextSelectedWaveform(iwave));
      };
  }
  
  // if all ok return valid
  return true;
}

// validate (hardware type)
bool UTL_AWGNH_PR_PREPARE::Validate (int hw_type, int pin_index, const int& value) const
{
  logStatus("IN: UTL_AWGNH_PR_PREPARE::Validate2");
  // get waveform manager instance
  UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
  if (!waveform_manager)
    return false;
    
  // get pin
  PinM& pin = (PinM&)((AWGNHPropertyManager->GetCurrentPins())[pin_index]);
      
  // get first selected waveform
  UTL_CONST_WAVEFORM_ITERATOR iwave;
  const UTL_DSP_WAVEFORM* waveform = dynamic_cast<const UTL_DSP_WAVEFORM*>(waveform_manager->GetFirstSelectedWaveform(iwave));
      
  // loop all waveforms
  while(waveform)
    {
      // check range
      if(waveform->GetIsRFModulation() == false){//In RFModulation, range, gain, and offset are set by rfnh driver via UTLAWGNH_PR_RF_SETUP property
	if (!AWGNHRange->Validate(hw_type, waveform->GetRange()))
	  {
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
	    return false;
	  }
      }
      if (!AWGNHSampleRate->Validate(hw_type, waveform->GetSampleRate()))
	{
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid SampleRate", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
	  return false;
	}
      // check points
      if (!AWGNHPoints->Validate(hw_type, waveform->GetPoints()))
	{
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Points", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
	  return false;
	}
      
      // get next waveform
      waveform = dynamic_cast<const UTL_DSP_WAVEFORM*>(waveform_manager->GetNextSelectedWaveform(iwave));
    }
  
  // if all ok return valid
  return true;
}

void UTL_AWGNH_PR_PREPARE::PrepareUpconversion(unsigned int slot, unsigned int channel, unsigned int instance, bool isRFModulation)
{

  AWG_IO::DebugMessage("======AWGNH_PR_PREPARE::PrepareUpconversion");
  double clkRate  = AWGNHClockFrequency->GetCache(instance);
  bool waveformUsesUpconverter = false;
  AWG_IO::DAC_SELECT dac = channel <3 ? AWG_IO::IQ_DAC0 : AWG_IO::CORR_DAC1;

  //If upconversion was previously enabled, need to set it up again since the AWG clock rate may be new
  //as a result of prepare
  if(AWGNHUpConversionStatus->GetCache(instance) ==true){

    double carrier  = AWGNHCarrierFrequency->GetCache(instance);
    DSP_Q_INVERSION dspMode = AWGNHQInversion->GetCache(instance);
    
    AWG_IO::UPCONVERTER_MODE mode;
    
    switch(dspMode)
      {
      case DSP_Q_NORMAL:
      case DSP_POS_UPPER_SIDEBAND:
	mode = AWG_IO::POS_USB;
	break;
      case DSP_Q_INVERTED:
      case DSP_POS_LOWER_SIDEBAND:
	mode = AWG_IO::POS_LSB;
	break;
      case DSP_NEG_UPPER_SIDEBAND:
	mode = AWG_IO::NEG_USB;
	break;
      case DSP_NEG_LOWER_SIDEBAND:
	mode = AWG_IO::NEG_LSB;
	break;
      };
  
    AWG_IO::SetUpconverter(slot,dac,carrier,clkRate, mode);
    waveformUsesUpconverter = true;
  }
  //The upconverter may get set as a result of RF.SetSource API (see UTL_AWGNH_PR_RF_SETUP). 
  //     If upconversion is specified with this RF Modulation waveform, we simply overwrite the NCO as set above (carrier)
  //     If upconversion is not enabled, the NCO may have been set to the wrong clock rate
  //         This may occur if the SetSource API was executed before the waveform Prepare. 
  //         In this case, we need to re-setup the NCO with the freq specified in SetupRfNCO using the AWG clock rate in this waveform
  if(isRFModulation == true)
    if(waveformUsesUpconverter == false)
      if(AWGNHRfNCOEnabled->GetCache(instance) == true)
	if(AWGNHRfNCOSampleClockRate->GetCache(instance) != clkRate){
	  AWG_IO::SetUpconverter(slot, dac,AWGNHRfNCOFreq->GetCache(instance),clkRate,AWG_IO::POS_USB);
	  AWGNHRfNCOSampleClockRate->SetCache(instance,clkRate);
	}
  //If this is not an RF modulation waveform, and we are not using upconversion, we need to turn off the NCO if was being used 
  //in RF modulation
  if(isRFModulation == false){
    if(waveformUsesUpconverter == false)
      if( AWGNHRfNCOEnabled->GetCache(instance) == true)
	AWG_IO::SetUpconverter(slot,dac,0.0,clkRate, AWG_IO::POS_USB);
    AWGNHRfNCOEnabled->SetCache(instance, false);
  }

}

void UTL_AWGNH_PR_PREPARE::PrepareRange(unsigned int slot, unsigned int channel, unsigned int instance, float range)
{
    // range

    if (!AWGNHRange->IsRedundant (instance, range)) 
    {
        // adjust for analog gain
        float adjRange = range * AWGNHAnalogGain->GetCache(instance);
    	double dut_impedance = AWGNHDUTImpedance->GetCache(instance);
	    double scale_factor = (dut_impedance > 0) ? dut_impedance /
	   	            (AWGNH_INTERNAL_IMPEDANCE + dut_impedance): 1/2;
    
        // adjust for DUT Impedance
	    adjRange /= scale_factor;
 
	    AWG_IO::SetPeakOutputVoltage(slot,  channel,  adjRange);
	    AWGNHRange->SetCache(instance, range);                 

    }
}

void UTL_AWGNH_PR_PREPARE::PrepareFilter(unsigned int slot, unsigned int channel, unsigned int instance, int hwType, UTL::DSP_FILTER_TYPE filterType, float filterFrequency)
{
 
  if ( DSP_FILTER_BYPASS == filterType ){
    AWG_IO::SetIQFilter(slot, AWG_IO::IQ_FILTER_BYPASS );
    AWGNHFilterType->SetCache(instance, DSP_FILTER_BYPASS);
  }else{
    AWGNHFilterType->SetCache(instance, DSP_FILTER_LOW_PASS);
    if ( filterFrequency <= 50e6 )
      AWG_IO::SetIQFilter(slot, AWG_IO::IQ_FILTER_50MHZ );
    else
      AWG_IO::SetIQFilter(slot, AWG_IO::IQ_FILTER_BYPASS );
  }
  AWGNHFilterFrequency->SetCache(instance, filterFrequency);
}


void UTL_AWGNH_PR_PREPARE::PrepareWaveform (const utl_IPinML& pins, bool isRFPrepare)
{
  logStatus("IN: UTL_AWGNH_PR_PREPARE::PrepareWaveform");
  //    StiAwgHsbBoard*  board;
  //  StiAwgHsbShadow* shadow;
  
  // get waveform manager instance
  UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
  if (!waveform_manager)
    return;
  
  // loop all pins and prepare waveform
  bool brick1WaveformPrepared = false;
  bool brick2WaveformPrepared = false;
  for (utl_IPinMLIter ipin = pins.Begin() ; !ipin.End() ; ipin++)
    {
      int  hwType  = (*ipin).GetHardwareType();
      if(hwType != AWGNHDriver->HWTypeAWGNH)
	continue;
      // get pin info
      int instance = (*ipin).GetInstance();
      SITE site    = (*ipin).GetSite();
      unsigned int slot    = (*ipin).GetBoardSlot();
      unsigned int channel = (*ipin).GetBoardChannel();
      
      NH_IO_STATUS status;
            
      // waveform iterator
      UTL_CONST_WAVEFORM_ITERATOR iwave;
      
      // get first selected waveform
      UTL_DSP_WAVEFORM* waveform  = NULL;
      DSPFilterTypeS wave_filter;
      
      UTL_DSP_WAVEFORM* wfm  = dynamic_cast<UTL_DSP_WAVEFORM*>(waveform_manager->GetFirstSelectedWaveform(iwave));
      
      // loop all waveforms
      // and find the waform for this slot
      while( wfm )
	{
	  // selected waveform found on specified pin/slot/channel
	  bool found = false;
	  utl_IPinML wavePins = UTL_GetInternalPinML(wfm->GetSelectedPins());
	  utl_HWAttr attr = wavePins.GetHWTypes();
	  //Only consider awg waveforms
	  if (attr.Contains(AWGNHDriver->HWTypeAWGNH))
	    {
	      
	      // iterate thru all slected waveforms
	      for (utl_IPinMLIter waveIpin = wavePins.Begin(); !waveIpin.End(); waveIpin++)
		{
		  int waveSlot = (*waveIpin).GetBoardSlot();
		  int wavePin  = (*waveIpin).GetBoardChannel();
		  int waveInstance = (*waveIpin).GetInstance();
		  SITE    site     = (*waveIpin).GetSite();
		  
		  //printf("%s is loaded to instance:%d slot:%d pin:%d\n", (const char*)wfm->GetName(), waveInstance, waveSlot, wavePin);
		  
		  if ( (*waveIpin).GetBoardSlot() == slot ){
		    waveform = wfm;
		    //BOBAWGNHLoopCount->SetCache(instance < 4?0:4,wfm->GetLoopCount()[site]);
		    SET_CACHE_4(AWGNHLoopCount,instance,wfm->GetLoopCount()[site]);
		  }
		}
	    }
	  
	  wfm = dynamic_cast<UTL_DSP_WAVEFORM*>(waveform_manager->GetNextSelectedWaveform(iwave));
	}//while(wfm)
      
      if (waveform)
	{
	  wave_filter = waveform->GetFilter();
	  PrepareFilter (slot, channel, instance, hwType, wave_filter, waveform->GetFilterFrequency()[site]);
	  if(waveform->GetIsRFModulation() == false){//In RFModulation, range, gain, and offset are set by rfnh driver via UTLAWGNH_PR_RF_SETUP property
	    if(false == AWGNHHardware->NeedNormalize(slot,channel,(char*)(waveform->GetName())))
	      PrepareRange  (slot, channel, instance, waveform->GetRange()[site]);
	    else
	      AWGNHRange->SetCache(instance,waveform->GetRange()[site]);//Load waveform will set range
	  }
	  waveform ->SetStatus((*ipin).GetPgid(), site, UTL_WAVEFORM_STATUS_PREPARED);
	  
	  SET_CACHE_4(AWGNHSampleRate,instance, waveform->GetSampleRate()[site]);

	  double currentClockRate = AWGNHClockFrequency->GetCache(instance);;
	  double clockRate;
	  unsigned interpolationRatio = 0;//Needs to be zero for CalculateInterpolation
	  std::string errMsg;
	  if(NH_STS_ERROR  == AWG_IO::CalculateInterpolation(AWGNHSampleRate->GetCache(instance), clockRate, interpolationRatio,
							     AWGNHLowSamplingMode->GetCache(instance),errMsg))
	  {
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Error calculating Interpolation ratio and AWGNH Sample Clock Frequency", 
			    UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
	    return;
	  }
	  if(clockRate < MIN_AWG_CLOCK_RATE || clockRate > MAX_AWG_CLOCK_RATE){
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "InterpolationRatio * Sample rate is not within clock limits of AWGNH",
			    UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
	    return;
	  }

	  AWGNHInterpolationRatio->SetCache(instance, interpolationRatio);
	  AWGNHClockFrequency->SetCache(instance, clockRate);

	  if(clockRate != currentClockRate)
	    AWG_IO::SetSampleRate(slot,clockRate);
	  AWG_IO::SetInterpolation(slot, interpolationRatio, AWGNHLowSamplingMode->GetCache(instance));

	  PrepareUpconversion(slot, channel, instance, waveform->GetIsRFModulation());

	  if ( NH_STS_OK != AWGNHHardware->Prepare(slot,
						 channel, 
						 (char*)(waveform->GetName()),
						 waveform->GetSelectionStartOffset()[site],
						 waveform->GetSelectionCount()[site],
						 waveform->GetLoopCount()[site],  
						 interpolationRatio,
						 AWGNHLowSamplingMode->GetCache(instance),
						 waveform->GetIsRFModulation()))
	  {
	    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to Prepare in awgnh driver failed",  
			    *((const utl_PinSRec*)ipin), UTL_VOID, 
			    __FILE__, __LINE__); 
	  }
	}//if waveform
    }//for (pins)
}

void UTL_AWGNH_PR_PREPARE::Write (const utl_IPinML& pins, const int& value) 
{
  AWG_IO::DebugMessage("======AWGNH_PR_PREPARE::Write");
  logStatus("IN: UTL_AWGNH_PR_PREPARE::Write");
    // get waveform manager instance
    UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
    if (!waveform_manager)
        return;

    //Prepare fro RF driver value=2. Prepare from DSP driver value=1
    bool RFPrepare = value==2;
    PrepareWaveform(pins, RFPrepare);

  
}


static UTL_AWGNH_PR_PREPARE* AWGNHPrepare = NULL;

//-------------------------------------------------------------------------------
// Static DC output Write
void UTL_AWGNH_PR_STATIC_DC::Write (const utl_IPinML& pins, const FloatM1D &value) 
  {
    
    // loop pins
    //
    utl_IPinMLIter ipin;
    for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
	int instance = (*ipin).GetInstance();
	
	utl_IRFloatM1DIter iStaticDC(value, ipin);
	
	// figure out a scale factor to account for the dut impedance and the fact that the 
	// legacy driver always does *2 assuming it's a 50 Ohm load.
	//BOB Check this
	double dut_impedance = AWGNHDUTImpedance->GetCache(instance);
	/*double scale_factor;
	if(dut_impedance ==AWGNH_INTERNAL_IMPEDANCE ||dut_impedance ==0) 
	  scale_factor=2;
	else
	  scale_factor=(AWGNH_INTERNAL_IMPEDANCE/dut_impedance + 1);*/
	unsigned slot = (*ipin).GetBoardSlot();
	unsigned chan = (*ipin).GetBoardChannel();
	AWG_IO::SetPeakOutputVoltage(slot,chan,AWGNH_MAX_OUTPUT_VOLTAGE);
	//	AWG_IO::SetStaticOutput(slot,chan,(*iStaticDC) * scale_factor);
	
	AWG_IO::SetStaticOutput(slot,chan,(*iStaticDC)/AWGNH_MAX_OUTPUT_VOLTAGE);
	this->SetCache( instance, *iStaticDC );
      }
  }

void UTL_AWGNH_PR_STATIC_DC::GetConstraints (int instance,  int pin_type_id, 
  											  double& min,   double& max, 
                            				  double& ptmin, double& ptmax,
                            				  bool& diff_mode) const
  // Returns the overall constraints (min, max), the pin type constraints 
  // (ptmin, ptmax), and a flag to indicate if the instance is in differential mode.
  // The overall constraints in diff mode are 2x those of single-ended mode.
  // +/-FLT_MAX is returned for the pin type constraints if they are not valid. 
  // Note that the pin type constraints are ground-referenced.                             
  {      
      // Find out the max output voltage based on the dut impedance:
      double dut_impedance = AWGNHDUTImpedance->GetCache(instance);
      double max_output = (dut_impedance > 0) ? 
        AWGNH_MAX_OUTPUT_VOLTAGE * dut_impedance /
            (AWGNH_INTERNAL_IMPEDANCE + dut_impedance):
        AWGNH_MAX_OUTPUT_VOLTAGE;

      min = -max_output;
      max =  max_output;

	  // Limit it by the user constraints, which are ground-referenced:
      ptmin = -FLT_MAX;
      ptmax =  FLT_MAX;
      if (!LtxSoftwareUnitTest && pin_type_id != utl_PinSRec::MaxPinTypeID)
 	  {             
        UTLPinType    pt(pin_type_id);
        static FloatS csmin, csmax;
        if (pt.Valid() && pt.GetUserConstraints(PINTYPE_VOLTAGE, csmin, csmax))
        {
          if (csmin != UTL_VOID)
          {
             ptmin = csmin;
             if (min < ptmin) min = ptmin;
          }   
             
          if (csmax != UTL_VOID)
          {
             ptmax = csmax;
             if (max > ptmax) max = ptmax;
          }
        }  
      }
      
	  // Correct for diff mode: 
	  if ((AWGNHConnectStateDUT->GetCache(instance) == CONNECT_ON &&
	       AWGNHConnectModeDUT->GetCache(instance) == DSP_MODE_DIFF) )
      {     
        min *= 2;
        max *= 2;
        diff_mode = true;
	  }
      else                 
        diff_mode = false;
  }

bool UTL_AWGNH_PR_STATIC_DC::Validate (const utl_IPinML& pins, const FloatM1D& value) const
  {
      utl_IPinMLIter      piter;
      utl_IRFloatM1DIter  viter (value, piter);          
      for (piter = pins.Begin(); !piter.End(); piter++)
      {
      	  int    instance = (*piter).GetInstance();
          double vout     = *viter;

		  // Test againts the constraints:
      	  double ptmin, ptmax;
          double min, max;
          bool	 diff_mode;
          GetConstraints (instance, (*piter).GetPinTypeID(), min, max, 
          	ptmin, ptmax, diff_mode);
          if (vout < min || vout > max)
          {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range",
              *(AWGNHPropertyManager->GetCurrentPins()), UTL::NO_SITES, 
              "Property", this->GetName(), "Value", value, 
              "Min", FloatS(min), "Max", FloatS(max), __FILE__, __LINE__);
            return false;
          }

		  // Check if the Vout plus the offset fits the user constraints.
          // This is a ground-referenced check and we need to look at half of the
          // passed value in differential mode:
          if (diff_mode)
          	vout /= 2;
          double offset = AWGNHOffset->GetCache (instance);  
          vout += offset;
            
          if (ptmin != -FLT_MAX && vout < ptmin)
          {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of pin type constraints range",
              *(AWGNHPropertyManager->GetCurrentPins()), UTL::NO_SITES, 
              "Property", this->GetName(), "Value", value, 
              "Min", FloatS(ptmin), "Offset", FloatS(offset), __FILE__, __LINE__);
            return false;
          }

          if (ptmax != FLT_MAX && vout > ptmax)
          {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of pin type constraints range",
              *(AWGNHPropertyManager->GetCurrentPins()), UTL::NO_SITES, 
              "Property", this->GetName(), "Value", value, 
              "Max", FloatS(ptmax), "Offset", FloatS(offset), __FILE__, __LINE__);
            return false;
          }
      }
      return true;
  }








//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_WAVEFORM
//-------------------------------------------------------------------------------
class UTL_AWGNH_PR_WAVEFORM : public UTL_PROPERTY_STRUCT
{
private:
    void WriteDelete(const UTL_DSP_WAVEFORM_STRUCT& st);
    void WriteDeleteAll();

public:
    // constructor
    UTL_AWGNH_PR_WAVEFORM(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT(property_id, description) 
    { }

    void Write (const UTL_GENERIC_STRUCT& value) ;

};


void UTL_AWGNH_PR_WAVEFORM::WriteDelete(const UTL_DSP_WAVEFORM_STRUCT& st)
{
  logStatus("IN:  UTL_AWGNH_PR_WAVEFORM::WriteDelete");
  // get selected pins, convert to internal and filter by hardware type
  utl_IPinML wavePins = UTL_GetInternalPinML( st.Waveform->GetPins() );
  wavePins.SetFilter( utl_HWAttr( AWGNHDriver->HWTypeAWGNH ) );

	
  // loop all pins 
  utl_IPinMLIter ipin;
  for( ipin = wavePins.Begin() ;  ! ipin.End() ; ipin++ )
    {
      if (AWGNHHardware->GetWaveform((char *)(st.Waveform->GetName())))
	{
	  if ( NH_STS_ERROR == AWGNHHardware->UnloadWaveName((char *)(st.Waveform->GetName()) ) )
	    {
	      UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to UnloadWaveName in awgnh driver failed",  
			      *((const utl_PinSRec*)ipin), UTL_VOID, 
			      __FILE__, __LINE__); 
	    } 
        }
    }
}

void UTL_AWGNH_PR_WAVEFORM::WriteDeleteAll()
{
  logStatus("IN: UTL_AWGNH_PR_WAVEFORM::WriteDeleteAll");
    // get waveform manager instance
    UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
    if ( ! waveform_manager)
    {
        return;
    }

    // get first selected waveform
    UTL_CONST_WAVEFORM_MAP_ITERATOR iwave;
    const UTL_DSP_WAVEFORM* waveform = dynamic_cast<const UTL_DSP_WAVEFORM* >(waveform_manager->GetFirstWaveform(iwave));

    // loop all waveforms
    while( waveform )
    {
      if (AWGNHHardware->GetWaveform((char *)(waveform->GetName()))){
	if ( NH_STS_ERROR == AWGNHHardware->UnloadWaveName((char *)(waveform->GetName()) ) ){
            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to UnloadWaveName in awgnh driver failed",
                            UTL_VOID, NO_SITES, 
                            "property", this->GetName(),
                            __FILE__, __LINE__);
	}
      } 
        // get next waveform
        waveform = dynamic_cast<const UTL_DSP_WAVEFORM*>(waveform_manager->GetNextWaveform(iwave));
    }

}

void UTL_AWGNH_PR_WAVEFORM::Write (const UTL_GENERIC_STRUCT& value) 
{
  logStatus("IN: UTL_AWGNH_PR_WAVEFORM::Write");
    // get reference to struct
    const UTL_DSP_WAVEFORM_STRUCT& st = (const UTL_DSP_WAVEFORM_STRUCT&) value;

    // check task
    if ( UTL_DSP_WAVEFORM_DELETE_TASK == st.Task )
    {
        WriteDelete(st);
    }
    else if ( UTL_DSP_WAVEFORM_DELETE_ALL_TASK == st.Task )
    {
        WriteDeleteAll();
    }
    else
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", 
                        UTL_VOID, NO_SITES, 
                        "Property", this->GetName(), 
                        "Task", IntS(st.Task), 
                        __FILE__, __LINE__);
    }

    return;
}



//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_START
//-------------------------------------------------------------------------------
class UTL_AWGNH_PR_START: public UTL_PROPERTY_INT_PINML
{
public:   

    // constructor
    UTL_AWGNH_PR_START (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxBoards) :
      UTL_PROPERTY_INT_PINML(property_id, description), maxBoards(maxBoards)
    {
    }

    // write
    void Write (const utl_IPinML& pins, const int& value) 
    {
        logStatus("IN: UTL_AWGNH_PR_START::Write");
        //  wait for hw to settle after prepare
        DelayManager->WaitForSystem();

        // loop all pins
	    bool brick1_started=false;
	    bool brick2_started=false;
        utl_IPinMLIter ipin;
        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
	    {
            // get pin info
            int   instance = (*ipin).GetInstance();
            unsigned int  slot     = (*ipin).GetBoardSlot();
	        int   hwType   = (*ipin).GetHardwareType();

	        if(instance < 4)
            {
	            if(brick1_started)
		            continue;
	            else
		            brick1_started=true;
	        }else{
	            if(brick2_started)
		            continue;
	            else
		            brick2_started=true;
	        }
            
            bool  triggered  =false;//BOB (CONNECT_ON == AWGHSBTriggerStatusStart->GetCache(instance)) ? true : false;
	        AWGNHHardware->Start(slot,  triggered,AWGNHUpConversionStatus->GetCache(instance) );
	        SET_CACHE_4(AWGNHRunning, instance, true);
	
	        // Make the static ouput level dirty, otherwise the next attempt 
	        // to set it may be skipped for redundancy reasons.
	        AWGNHStaticDC->SetCacheDirty(instance);
	    }
	    logStatus("          DONE");
    }

private:
  int const maxBoards;
};


/**********************************************************
 * UTL_AWGNH_PR_STOP
 *
 *  Ch 1 & 2 are run together as are channels 5 & 6. 
 *  Once you stop one channel, it stops both channels
 *  So we only need to call AWGNHHardware->Stop once and
 *  it stops both channels
 **********************************************************/

class UTL_AWGNH_PR_STOP: public UTL_PROPERTY_STRUCT_PINML
{
public:   

  // constructor
  UTL_AWGNH_PR_STOP (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
    : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
  {
  }

  // write
  void Write (const utl_IPinML& pins,const UTL_GENERIC_STRUCT& value) 
  {
    logStatus("IN: UTL_AWGNH_PR_STOP::Write");

    const UTL_DSP_STOP_STRUCT& st = (const UTL_DSP_STOP_STRUCT &)value;
    //BOB AWGHSB uses this...st.HoldLastValue.......I don't think we do
    bool brick_1_stopped=false;
    bool brick_2_stopped=false;
    unsigned  ch;
    unsigned slot;
    unsigned instance;

    // iterate pins and stop channel
    utl_IPinMLIter ipin;
    for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
    {
      int   hwType   = (*ipin).GetHardwareType();
      
      // filter out the non-awghsb pins
      if (hwType != AWGNHDriver->HWTypeAWGNH)
	continue;
      
      ch=(*ipin).GetBoardChannel();
      slot=(*ipin).GetBoardSlot();
      instance = (*ipin).GetInstance();
    
      if(SLOT_TO_BRICK(slot)==1){
	if(brick_1_stopped)
	  continue;
	else
	  brick_1_stopped=true;
      }else if(SLOT_TO_BRICK(slot)==2){
	if(brick_2_stopped)
	  continue;
	else
	  brick_2_stopped=true;
      }else{
	continue;//Should never get here
      }
      
      AWGNHHardware->Stop(slot, ch, false, false);
      SET_CACHE_4(AWGNHRunning,instance,false);
    }
  }
};



//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_UPCONVERSION
//-------------------------------------------------------------------------------
class UTL_AWGNH_PR_UPCONVERSION : public UTL_PROPERTY_STRUCT_PINML
{
private:
  void WriteEnable  (const utl_IPinML& pins, const UTL_DSP_UPCONVERSION_STRUCT& st);
  void WriteDisable (const utl_IPinML& pins, const UTL_DSP_UPCONVERSION_STRUCT& st);

public:

  // constructor
  UTL_AWGNH_PR_UPCONVERSION(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
    : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
    
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
  void Write    (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) ;
};


bool UTL_AWGNH_PR_UPCONVERSION::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    #ifdef TRACE_AWGNH
        printf("TRACE[AWGHSB] => UTL_AWGHSB_PR_UPCONVERSION::Validate ()\n");
    #endif

    const UTL_DSP_UPCONVERSION_STRUCT& st = (const UTL_DSP_UPCONVERSION_STRUCT&) value;

    if (UTL_DSP_UPCONVERSION_ENABLE_TASK == st.Task) 
    {
        if ((!AWGNHPropertyManager->ValidateProperty(UTL_DSP_PR_Q_INVERSION, pins, st.QInversion))
            || (!AWGNHPropertyManager->ValidateProperty(UTL_DSP_PR_CARRIER, pins, st.Carrier)))
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameters for Upconversion 'enable/disable' statement",
                            UTL_VOID, NO_SITES, 
                            "property", this->GetName(),
                            __FILE__, __LINE__);
            return false;
        }
    }

    return true;
}

bool UTL_AWGNH_PR_UPCONVERSION::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
    #ifdef TRACE_AWGNH
        printf("TRACE[AWGNH] => UTL_AWGNH_PR_UPCONVERSION::Validate (hwType=%d, pinIndex=%d)\n", hwType, pinIndex);
        printf("TRACE[AWGNH] ====> REQUIRED HW TYPE %d\n", AWGNHDriver->HWTypeAWGNH);
    #endif

    const UTL_DSP_UPCONVERSION_STRUCT& st = (const UTL_DSP_UPCONVERSION_STRUCT&) value;


    if (UTL_DSP_UPCONVERSION_ENABLE_TASK == st.Task) 
    {
        if ((!AWGNHQInversion->Validate(hwType, st.QInversion[pinIndex]))
            || (!AWGNHCarrierFrequency->Validate(hwType, st.Carrier[pinIndex])))
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                            "Invalid parameters for Upconversion 'enable/disable' statement",
                            UTL_VOID, NO_SITES, 
                            "property", this->GetName(),
                            __FILE__, __LINE__);
            return false;
        }
    }
    
    return true;
}

void UTL_AWGNH_PR_UPCONVERSION::WriteEnable (const utl_IPinML& pins, const UTL_DSP_UPCONVERSION_STRUCT& st) 
{
  logStatus("      IN: UTL_AWGNH_PR_UPCONVERSION::WriteEnable");
  // loop pins
  utl_IPinMLIter ipin;
  utl_IRFloatM1DIter iCarrier(st.Carrier, ipin);
  for (ipin = pins.Begin(); !ipin.End(); ipin++)
    {
      unsigned int slot      = (*ipin).GetBoardSlot();
      unsigned int channel   = (*ipin).GetBoardChannel();
      unsigned int instance  = (*ipin).GetInstance();
      SITE siteIndex = (*ipin).GetSite();
      unsigned int pinIndex  = (*ipin).GetPinIndex();

      unsigned brick =SLOT_TO_BRICK(slot);
 #if 0 //SPR 149012 - Driver should not throw error if Upconversion is in use by RF.
      if(AWGNHRFUsingUpconverter[brick-1]==true){
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Upconversion in use by RF Source", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	    return;
      }
 #endif 

      double clkRate  = AWGNHClockFrequency->GetCache(instance);
          AWGNHCarrierFrequency->SetCache(instance, *iCarrier);

      AWG_IO::UPCONVERTER_MODE mode;

      switch(st.QInversion[siteIndex][pinIndex])
	{
	case DSP_Q_NORMAL:
	case DSP_POS_UPPER_SIDEBAND:
	  mode = AWG_IO::POS_USB;
	  break;
	case DSP_Q_INVERTED:
	case DSP_POS_LOWER_SIDEBAND:
	  mode = AWG_IO::POS_LSB;
	  break;
	case DSP_NEG_UPPER_SIDEBAND:
	  mode = AWG_IO::NEG_USB;
	  break;
	case DSP_NEG_LOWER_SIDEBAND:
	  mode = AWG_IO::NEG_LSB;
	  break;
	};

      AWG_IO::SetUpconverter(slot,channel < 3 ? AWG_IO::IQ_DAC0 : AWG_IO::CORR_DAC1,st.Carrier[siteIndex][pinIndex],clkRate, mode);
      AWGNHUpConversionStatus->SetCache(instance,true);
      AWGNHQInversion->SetCache(instance,st.QInversion[siteIndex][pinIndex]);
    }


}

void UTL_AWGNH_PR_UPCONVERSION::WriteDisable (const utl_IPinML& pins, const UTL_DSP_UPCONVERSION_STRUCT& st) 
{
  logStatus("      IN: UTL_AWGNH_PR_UPCONVERSION::WriteDisable");
  // loop pins
  utl_IPinMLIter ipin;
  for (ipin = pins.Begin(); !ipin.End(); ipin++)
    {
      unsigned int slot    = (*ipin).GetBoardSlot();
      unsigned int channel = (*ipin).GetBoardChannel();
      unsigned int instance= (*ipin).GetInstance();

      unsigned brick =SLOT_TO_BRICK(slot);
#if 0 //SPR 149012 - Driver should not throw error if Upconversion is in use by RF.
      if(AWGNHRFUsingUpconverter[brick-1]==true){
    	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Upconversion in use by RF Source", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
    	return;
      }
#endif
      if(AWGNHRfNCOEnabled->GetCache(instance) == false){
	//      if(AWGNHRFUsingUpconverter[brick-1]!=true){
	AWG_IO::SetAwgMode(slot,AWG_IO::DAC_NORMAL,channel < 3 ? AWG_IO::IQ_DAC0 : AWG_IO::CORR_DAC1);
          AWGNHUpConversionStatus->SetCache(instance, false);
      }
    } //for
}

// write
void UTL_AWGNH_PR_UPCONVERSION::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  logStatus("IN: UTL_AWGNH_PR_UPCONVERSION::Write");
  // get reference to struct
  const UTL_DSP_UPCONVERSION_STRUCT& st = (const UTL_DSP_UPCONVERSION_STRUCT&) value;
  
  // task UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK
  if (UTL_DSP_UPCONVERSION_ENABLE_TASK == st.Task) 
    {
      WriteEnable (pins, st);
    }
  else if (UTL_DSP_UPCONVERSION_DISABLE_TASK == st.Task) 
    {
      WriteDisable(pins, st);          
    }
  else
    {
      // invalid task
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "Invalid task", 
                      UTL_VOID, 
                      NO_SITES, 
                      "Property", 
                      this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
    }
}



//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_WAVEFORM_SETUP_READ
//-------------------------------------------------------------------------------
class UTL_AWGNH_PR_WAVEFORM_SETUP_READ : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_AWGNH_PR_WAVEFORM_SETUP_READ(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // read
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) 
    {
      // get reference to struct
      UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& st = (UTL_DSP_WAVEFORM_SETUP_READ_STRUCT&) value;

      // create pin iterator
      utl_IPinMLIter ipin;

      // task UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK
      if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK)
      {
        utl_IRWFloatM1DIter isample_rate(st.SampleRate, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
          *isample_rate = AWGNHSampleRate->GetCache((*ipin).GetInstance());
      }

      // task UTL_DSP_WAVEFORM_SETUP_READ_FILTER_TASK
      else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_FILTER_TASK)
      {
        utl_IRWEnumM1DIter ifilter(st.Filter, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
          *ifilter = AWGNHFilterType->GetCache((*ipin).GetInstance());
      }

      // task UTL_DSP_WAVEFORM_SETUP_READ_FILTER_FREQUENCY_TASK
      else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_FILTER_FREQUENCY_TASK)
      {
        utl_IRWFloatM1DIter ifrequency(st.FilterFrequency, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
          *ifrequency = AWGNHFilterFrequency->GetCache((*ipin).GetInstance());
      }

      // task UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK
      else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK)
      {
        utl_IRWFloatM1DIter irange(st.Range, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
	  *irange = AWGNHRange->GetCache((*ipin).GetInstance());
      }

      // invalid task
      else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                        "Invalid task", 
                        UTL_VOID, 
                        NO_SITES, 
                        "Property", 
                        this->GetName(), 
                        "Task", 
                        IntS(st.Task), 
                        __FILE__, 
                        __LINE__);
    }
};
void SetupRfNCO(unsigned slot,unsigned instance,AWG_IO::DAC_SELECT dac,double awgClockFreq, double NCOFreq){

  char buf[1000];
  sprintf(buf,"=====......AWGNH SetupRfNCO awgClk=%f NCOFreq=%f",awgClockFreq,NCOFreq);
    AWG_IO::DebugMessage(buf);
  //Setup NCO
  //If NCOFreq = 0, need to insure NCO is set to 0 in case it was set to some other value
  //If NCOFreq > 0, need to set it to that frequency
  
  AWG_IO::SetSampleRate(slot,awgClockFreq);
  SET_CACHE_4(AWGNHClockFrequency ,instance,awgClockFreq);
  
  AWG_IO::SetUpconverter(slot,dac,NCOFreq,awgClockFreq , AWG_IO::POS_USB );
  
  AWGNHRfNCOFreq->SetCache(instance,NCOFreq); //For I channel
  AWGNHRfNCOFreq->SetCache(instance+1,NCOFreq);  //For Q channel
  
  AWGNHRfNCOSampleClockRate->SetCache(instance, awgClockFreq);
  AWGNHRfNCOSampleClockRate->SetCache(instance+2, awgClockFreq);

  if(NCOFreq ==0){
    AWGNHRfNCOEnabled->SetCache(instance,false);
    AWGNHRfNCOEnabled->SetCache(instance+1,false);
  }else{
    AWGNHRfNCOEnabled->SetCache(instance,true);
    AWGNHRfNCOEnabled->SetCache(instance+1,true);
  }
}
/**********************************************************
 * UTL_AWGNH_PR_RF_SETUP
 ********************************************************/
class UTL_AWGNH_PR_RF_SETUP : public UTL_PROPERTY_STRUCT
{

public:
  // constructor
  UTL_AWGNH_PR_RF_SETUP(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT(property_id, description) 
  { }
  
  void Write (const UTL_GENERIC_STRUCT& value) {
    AWG_IO::DebugMessage("=====......AWGNH_PR_RF_SETUP::Write");
    const UTL_DSP_RF_SETUP_STRUCT& st = (const UTL_DSP_RF_SETUP_STRUCT&) value;
    logStatus("IN: UTL_AWGNH_PR_RF_SETUP::Write  task=%d",st.Task);
    unsigned brick = st.Brick;
    if(brick==0){
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid brick",UTL_VOID, NO_SITES, 
                            "property", this->GetName(),__FILE__, __LINE__);
      return;
    }
    unsigned instance = brick == 1 ? 0 : 4;
    unsigned slot=GetNHBrickSlot(st.Brick);
    if(slot == -1){
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid brick",UTL_VOID, NO_SITES, 
                            "property", this->GetName(),__FILE__, __LINE__);
      return;
    }
    AWG_IO::DAC_SELECT dac;
    AWG_IO::DAC_CHANNEL Ichan, Qchan;
    if(st.Task == UTL_DSP_RF_SETUP_AWG_IQ_TASK){
      dac=AWG_IO::IQ_DAC0;
      Ichan=AWG_IO::DAC_I;
      Qchan=AWG_IO::DAC_Q;
    }else if(st.Task == UTL_DSP_RF_SETUP_AWG_CORR_TASK){
      dac=AWG_IO::CORR_DAC1;
      Ichan=AWG_IO::DAC_I_CORR;
      Qchan=AWG_IO::DAC_Q_CORR;
    }else if(st.Task == UTL_DSP_RF_SETUP_MODULATION_TASK){
      //BOB Need to figure out what to do with correction dac at some point
      AWG_IO::SetModulation(slot,AWG_IO::IQ_DAC0,st.ModulationEnabled);
      return;
    }else{
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Task",UTL_VOID, NO_SITES, 
                            "property", this->GetName(),__FILE__, __LINE__);
      return;
    }
    AWG_IO::SetPath(slot,AWG_IO::SRC_MOD_OUTPUT);
    SET_CACHE_4(AWGNHConnectStateDUT,instance, CONNECT_OFF);
    SET_CACHE_4(AWGNHConnectStateRfIQ,instance, CONNECT_OFF);
    AWG_IO::SetOffsetVoltage(slot, Ichan, st.I_OffsetVoltage);
    AWG_IO::SetOffsetVoltage(slot, Qchan, st.Q_OffsetVoltage);  
    SET_CACHE_4(AWGNHOffset,instance,0.0);
    SET_CACHE_4(AWGNHOffsetMode,instance,DSP_OFFSET_INTERNAL);
    //you have to set the offset voltage first because the Peak call uses cache  
    AWG_IO::SetPeakOutputVoltage(slot, Ichan, st.I_PeakVoltage);
    AWG_IO::SetPeakOutputVoltage(slot, Qchan, st.Q_PeakVoltage);
    SET_CACHE_4(AWGNHAnalogGain,instance,0.0);
    AWGNHRange->SetCache(instance,st.I_PeakVoltage);
    AWGNHRange->SetCache(instance+1,st.Q_PeakVoltage);

    AWG_IO::SetGainImbalanceCorrection(slot,st.GainImbalance);
    AWG_IO::SetQuadraturePhaseCorrection(slot, st.QuadPhaseError);

    if(!st.ModulationEnabled){
      AWG_IO::SetStaticOutput(slot, Ichan, st.I_DCOutput);
      AWG_IO::SetStaticOutput(slot, Qchan, st.Q_DCOutput);
      AWG_IO::SetModulation(slot,dac,false);
    }else
      AWG_IO::SetModulation(slot,dac,true);

    if(dac == AWG_IO::IQ_DAC0){
      if(st.ModulationEnabled){
	double awgClockFreq;
	unsigned interpolationRatio=0;

	AWG_IO::SetModulation(slot,dac,true);
	
	if(AWGNHUpConversionStatus->GetCache(instance)== false){
	  std::string errMsg;
	  if(NH_STS_ERROR  == AWG_IO::CalculateInterpolation(AWGNHSampleRate->GetCache(instance), awgClockFreq, interpolationRatio, false/*lowSampling*/,errMsg))
	    {
	      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Error calculating Interpolation ratio and AWGNH Sample Clock Frequency",
			      UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
	      return;
	    }
	  SetupRfNCO(slot, instance,AWG_IO::IQ_DAC0,awgClockFreq, st.OffsetFreq);
	}
     }else{
	AWG_IO::SetModulation(slot,dac,false);
	AWG_IO::SetStaticOutput(slot, Ichan, st.I_DCOutput);
	AWG_IO::SetStaticOutput(slot, Qchan, st.Q_DCOutput);
	
	SetupRfNCO(slot, instance,AWG_IO::IQ_DAC0,AWG_IO::GetInitialSampleRate(), st.OffsetFreq);
#ifdef BOB //OBSOLETE CODE
	
	if(st.OffsetFreq == 0.0){
	  AWGNHRFUsingUpconverter[brick-1]=false;
	  SET_CACHE_4(AWGNHRfNCOEnabled,instance,false);
	}else{
	  AWGNHRFUsingUpconverter[brick-1]=true;
	  SET_CACHE_4(AWGNHRfNCOEnabled,instance,true);
	}
	SET_CACHE_4(AWGNHRfNCOFreq, instance, st.OffsetFreq);
	
	if(st.ModulationEnabled || AWGNHRfNCOEnabled->GetCache(instance)==true){
	  AWG_IO::SetSampleRate(slot, clockRate);
	  SET_CACHE_4(AWGNHClockFrequency, st.Brick==1 ? 0 : 4, clockRate);
	}

	if(AWGNHRfNCOEnabled->GetCache(instance)==true){
	AWG_IO::SetUpconverter(slot,dac,st.OffsetFreq, clockRate, AWG_IO::POS_USB );
	SET_CACHE_4(AWGNHRfNCOSampleClockRate,instance, clockRate);
	}
#endif
      }
    }
  }
};



//-------------------------------------------------------------------------------
// UTL_AWGNH_PR_TRIGGER_CONNECT 
//-------------------------------------------------------------------------------
class UTL_AWGNH_PR_TRIGGER_CONNECT : public UTL_PROPERTY_STRUCT_PINML
{

private:

    void WriteConnect    (const utl_IPinML& pins, const UTL_DSP_TRIGGER_CONNECT_STRUCT& st);
    void WriteDisconnect (const utl_IPinML& pins, const UTL_DSP_TRIGGER_CONNECT_STRUCT& st);

public:

    // constructor
    UTL_AWGNH_PR_TRIGGER_CONNECT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
      : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    { }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hwType, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    void Write    (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) ;
};

static UTL_AWGNH_PR_TRIGGER_CONNECT * AWGNHTrigConnect = NULL; 

bool UTL_AWGNH_PR_TRIGGER_CONNECT::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    // get reference to struct
    const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;
  
    // validate task
    if ( (st.Task != UTL_DSP_TRIGGER_CONNECT_DUT_TASK)
	 && (st.Task != UTL_DSP_TRIGGER_DISCONNECT_TASK) )
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
			"Invalid task", UTL_VOID, NO_SITES, 
			"Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	return false;
    }
  

    // validate trigger
    if ( st.Type != DSP_TRIGGER_START )
    {
        // invalid trigger type
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
			"Invalid trigger type", UTL_VOID, NO_SITES, 
			"Property", this->GetName(), "Type", st.Type, __FILE__, __LINE__);
	return false;
    }
    
    // validate event if this is a trigger connect task
    if ( (st.Task == UTL_DSP_TRIGGER_CONNECT_DUT_TASK)
         && (st.Event != DSP_TRIGGER_RISING)
         && (st.Event != DSP_TRIGGER_FALLING))
    {
        // invalid event type
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
			"Invalid event type", UTL_VOID, NO_SITES, 
			"Property", this->GetName(), "Event", st.Event, __FILE__, __LINE__);
	return false;
    
    }

    // validate hardware
    utl_IPinMLIter iter;
    for (iter = pins.Begin(); !iter.End(); iter++)
    {
	int hwType    = (*iter).GetHardwareType();

	if (hwType != AWGNHDriver->HWTypeAWGNH)
	{
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
	                    "Requires HWTypeAWGNH to support triggers", 
			     hwType, IntS(hwType), __FILE__, __LINE__);
	    return false;			
	}
    }

  return true; 
 
}


// validate (hardware type)
bool UTL_AWGNH_PR_TRIGGER_CONNECT::Validate (int hwType, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    // get reference to struct
    const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;

    // validate task
    if ( (st.Task != UTL_DSP_TRIGGER_CONNECT_DUT_TASK)
	 && (st.Task != UTL_DSP_TRIGGER_DISCONNECT_TASK) )
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
			"Invalid task", UTL_VOID, NO_SITES, 
			"Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	return false;
    }
  

    // validate trigger
    if ( st.Type != DSP_TRIGGER_START )
    {
        // invalid trigger type
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
			"Invalid trigger type", UTL_VOID, NO_SITES, 
			"Property", this->GetName(), "Type", st.Type, __FILE__, __LINE__);
	return false;
    }
    
    // validate event if this is a trigger connect task
    if ( (st.Task == UTL_DSP_TRIGGER_CONNECT_DUT_TASK)
         && (st.Event != DSP_TRIGGER_RISING)
         && (st.Event != DSP_TRIGGER_FALLING))
    {
        // invalid event type
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
			"Invalid event type", UTL_VOID, NO_SITES, 
			"Property", this->GetName(), "Event", st.Event, __FILE__, __LINE__);
	return false;
    
    }
  
    // validate hw type
    if (hwType != AWGNHDriver->HWTypeAWGNH)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
	                "Requires HWTypeAWGNH to support triggers", 
		         hwType, IntS(hwType), __FILE__, __LINE__);
	return false;			
    }


    return true;

}

void UTL_AWGNH_PR_TRIGGER_CONNECT::WriteConnect(const utl_IPinML& pins, const UTL_DSP_TRIGGER_CONNECT_STRUCT& st)
{
    // loop pins
    utl_IPinMLIter ipin;
    for (ipin = pins.Begin(); !ipin.End(); ipin++)
    {
	if ( DSP_TRIGGER_START != st.Type ) return;    // DSP_TRIGGER_START is only valid type for awgnh
 
	AWG_IO::ConnectAWGDUTTrigger((*ipin).GetBoardSlot(), st.Event);

    }
}


void UTL_AWGNH_PR_TRIGGER_CONNECT::WriteDisconnect(const utl_IPinML& pins, const UTL_DSP_TRIGGER_CONNECT_STRUCT& st)
{
    // loop pins
    utl_IPinMLIter ipin;
    for (ipin = pins.Begin(); !ipin.End(); ipin++)
    {
	if ( DSP_TRIGGER_START != st.Type ) return;    // DSP_TRIGGER_START is only valid type for awgnh
 
        AWG_IO::DisconnectAWGDUTTrigger( (*ipin).GetBoardSlot());
    }
}


// write
void UTL_AWGNH_PR_TRIGGER_CONNECT::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
    // get reference to struct
    const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;
  
    if (st.Task == UTL_DSP_TRIGGER_CONNECT_DUT_TASK) 
    {
        WriteConnect(pins, st);
    }
    else if (st.Task == UTL_DSP_TRIGGER_DISCONNECT_TASK)
    {
        WriteDisconnect(pins, st);
    }
    else
    {
        // invalid task
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", 
                        UTL_VOID,  NO_SITES, 
                        "Property", this->GetName(), 
                        "Task", IntS(st.Task), 
                        __FILE__, __LINE__);
    }
}




/*********************************************
 * UTL_AWGNH_PR_DRIVER
 ************************************************/
class UTL_AWGNH_PR_DRIVER : public UTL_PROPERTY_STRUCT
{
public:

  UTL_AWGNH_PR_DRIVER(UTL_DSP_PR  id, UTL_PROPERTY_DESCRIPTION description):
    UTL_PROPERTY_STRUCT(id, description) 
  { }

private:
  void writeHelp(void){
    std::cout<<"AWGNH: Valid commands are:"<<std::endl;
    std::cout<<"    HELP              :  displays this message"<<std::endl;
    std::cout<<"                      :* indicates default driver state"<<std::endl;
    std::cout<<"    LOG_ON            :* Enables All Log files "<<std::endl;
    std::cout<<"    LOG_OFF           :  Disables All Log files"<<std::endl<<std::endl;
    std::cout<<"    IO_LOG_ON         :  Enables IO Log files "<<std::endl;
    std::cout<<"    IO_LOG_OFF        :* Disables IO Log files"<<std::endl<<std::endl;
    std::cout<<"    DATAVIEWER_ON     :  Enables printf messages to dataviewer"<<std::endl;
    std::cout<<"    DATAVIEWER_OFF    :* Disables printf messages to dataviewer (DEFAULT)"<<std::endl<<std::endl;
    //    std::cout<<"    WAVEFORM_DUMP_ON  :  Enables write of read wavewforms to /tmp/digDataFloat or /tmp/digDataDouble"<<std::endl;
    //std::cout<<"    WAVEFORM_DUMP_OFF :* Disables write of read wavewforms to /tmp/digDataFloat or /tmp/digDataDouble (DEFAULT)"<<std::endl<<std::endl;
    std::cout<<"    DUMP_STATUS       :  Dump Digitizer status to dataviewer"<<std::endl;
    std::cout<<"    IO_DELAY_ON       :  Enables delay after each IO Read/Write "<<std::endl;
    std::cout<<"    IO_DELAY_OFF      :  DISABLES delay after each IO Read/Write "<<std::endl;
    std::cout<<"    IO_DELAY_1USEC    :  Sets IO Delay value "<<std::endl;
    std::cout<<"    IO_DELAY_10USEC   :  Sets IO Delay value "<<std::endl;
    std::cout<<"    IO_DELAY_100USEC  :  Sets IO Delay value "<<std::endl;
    std::cout<<"    AWG_DEBUG_ON      :  Enables certain AWGNH Debug messages in dataviewer"<<std::endl;
    std::cout<<"    AWG_DEBUG_OFF     :  Disables AWGNH Debug messages"<<std::endl;
    std::cout<<"    DUMP_IQ_DAC       :  Dump contents of AWG IQ DAC Registers"<<std::endl;
    std::cout<<"    DUMP_CORR_DAC     :  Dump contents of AWG CORR DAC Registers"<<std::endl;
    std::cout<<std::endl;
  }
public:
  void Write(const UTL_GENERIC_STRUCT& value) {
    bool validCommand=true;
    const UTL_DSP_DRIVER_STRUCT& st = (const UTL_DSP_DRIVER_STRUCT&) value;
    if(st.Task == UTL_DSP_DRIVER_EX_COMMAND){
      if(st.Command == "HELP")
	writeHelp();
      else if(st.Command == "LOG_ON")
	turnLogOn();
      else if(st.Command == "LOG_OFF")
	turnLogOff();
      else if(st.Command == "IO_LOG_ON")
	turnIOLogOn();
      else if(st.Command == "IO_LOG_OFF")
	turnIOLogOff();
      else if(st.Command == "DATAVIEWER_ON")
	turnDataviewerOn();
      else if(st.Command == "DATAVIEWER_OFF")
	turnDataviewerOff();
      //else if(st.Command == "WAVEFORM_DUMP_ON")
      //DIG_IO::setDumpWaveform(true);
      //else if(st.Command == "WAVEFORM_DUMP_OFF")
      //DIG_IO::setDumpWaveform(false);
      else if(st.Command == "DUMP_STATUS"){
	unsigned slot=GetNHBrickSlot(1);
	if(slot == -1)
	  return;
	AWG_IO::DumpStatus(slot);
	printf("Sample Rate=%9.4fMhz  ClockFrequency=%9.4fMhz\n",AWGNHSampleRate->GetCache(1)/1000000,AWGNHClockFrequency->GetCache(1)/1000000);
	slot=GetNHBrickSlot(2);
	if(slot == -1)
	  return;
	AWG_IO::DumpStatus(slot);
	printf("Sample Rate=%9.4fMhz  ClockFrequency=%9.4fMhz\n",AWGNHSampleRate->GetCache(5)/1000000,AWGNHClockFrequency->GetCache(5)/1000000);
      }
      else if(st.Command == "IO_DELAY_ON")
	NHIODelay(true);
      else if(st.Command == "IO_DELAY_OFF")
	NHIODelay(false);
      else if(st.Command == "IO_DELAY_1USEC")
	NHIODelayTime(1);
       else if(st.Command == "IO_DELAY_10USEC")
	NHIODelayTime(10);
      else if(st.Command == "IO_DELAY_100USEC")
	NHIODelayTime(100);
      else if(st.Command == "AWG_DEBUG_ON"){
	debugLog=true;
	AWG_IO::EnableLog(true);
      }else if(st.Command == "AWG_DEBUG_OFF"){
	debugLog=false;
	AWG_IO::EnableLog(false);
      }else if(st.Command == "DUMP_IQ_DAC"){
	AWG_IO::DumpDacRegisters(GetNHBrickSlot(1), AWG_IO::IQ_DAC0);
	if(GetNHBrickSlot(2) != -1)
	  AWG_IO::DumpDacRegisters(GetNHBrickSlot(2), AWG_IO::IQ_DAC0);
      }else if(st.Command == "DUMP_CORR_DAC"){
	AWG_IO::DumpDacRegisters(GetNHBrickSlot(1), AWG_IO::CORR_DAC1);
	if(GetNHBrickSlot(2) != -1)
	  AWG_IO::DumpDacRegisters(GetNHBrickSlot(2),AWG_IO::CORR_DAC1 );
    }else
      validCommand=false;
    if(validCommand)
      std::cout<<std::endl<<"AWGNH: GOT DRIVER COMMAND: "<<st.Command<<std::endl;
  }
  }
};
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------




//-------------------------------------------------------------------------------
// AWGNH_DRIVER::Initialize()
//-------------------------------------------------------------------------------
void AWGNH_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
  logStatus("IN: AWGNH_DRIVER::Initialize driver_mode =%d HW type=%d", driver_mode, HWTypeAWGNH);

  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty()){
    logStatus("    no tester Type");
    return; // no tester type found (when no user_config)
  }

  if (UTL_DRIVER_MODE_RUNTIME == driver_mode) {
    logStatus("     tester type=%s",testerType.c_str());
    // Register the resource descriptor:
    UTL_RESOURCE_DESCRIPTOR *rsrc(new UTL_RESOURCE_DESCRIPTOR(UTL_NH_HWTYPE_AWGNH, MAX_NH_RESOURCES_PER_BRICK, 1, 1, EVc_AnalogPin, PINTYPE_DSP_PIN ));
    UTL_RESOURCE_BOARD_INFO	boardInfo;
    boardInfo.HardwareType = HWTypeAWGNH;
    boardInfo.BoardName = BOARD_NAME_NIGHTHAWK;
    boardInfo.PartNumber = "979-1455"; //specifying Nighthawk PN so inventory manager will find this 'board'
    boardInfo.Revision = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 0xff;
    rsrc->SetPrefix("AWG");
    rsrc->AddHardwareType(HWTypeAWGNH, boardInfo);
    RegisterResource(rsrc);
    logStatus("    resc: name=%s num=%d",rsrc->GetResourceTypeName(),rsrc->GetResourceNum());
  }

  // Get pointer to DSP waveform manager instance 
  // that will be used by other entities in file scope
  //WaveformMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();

  // register atomic properties
  int maxResourcesPerBucket(MAX_NH_RESOURCES_PER_BRICK * MAX_NH_BRICK_PER_BUCKET);
  int maxBoards(MAX_NH_BRICK_PER_BUCKET * GetResourceManager()->GetCagesPerTester());
  // maxResourcesPerBucket will internally be multiplied
  UTL_PROPERTY_DESCRIPTION CacheOnlyWOValidate= (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY| UTL_PROPERTY_WITHOUT_VALIDATE);
  UTL_PROPERTY_DESCRIPTION CacheOnly=(UTL_PROPERTY_DESCRIPTION)UTL_PROPERTY_CACHE_ONLY;
  UTL_PROPERTY_DESCRIPTION WOCache=(UTL_PROPERTY_DESCRIPTION)UTL_PROPERTY_WITHOUT_CACHE;
  UTL_PROPERTY_DESCRIPTION WOWrite=(UTL_PROPERTY_DESCRIPTION)UTL_PROPERTY_WITHOUT_WRITE;
  UTL_PROPERTY_DESCRIPTION WOValidate=(UTL_PROPERTY_DESCRIPTION)UTL_PROPERTY_WITHOUT_VALIDATE;
  UTL_PROPERTY_DESCRIPTION WORead=(UTL_PROPERTY_DESCRIPTION)UTL_PROPERTY_WITHOUT_READ;
  UTL_PROPERTY_DESCRIPTION WOConstraints=(UTL_PROPERTY_DESCRIPTION)UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
  UTL_PROPERTY_DESCRIPTION WriteOnly=(UTL_PROPERTY_DESCRIPTION)UTL_PROPERTY_WRITE_ONLY;
  UTL_PROPERTY_DESCRIPTION ReadOnly=(UTL_PROPERTY_DESCRIPTION)UTL_PROPERTY_READ_ONLY;
  UTL_PROPERTY_DESCRIPTION NOCacheWriteReadValidate=(UTL_PROPERTY_DESCRIPTION)(WOCache|WOWrite|WORead|WOValidate);
  UTL_PROPERTY_DESCRIPTION CacheOnlyWOConstraints=(UTL_PROPERTY_DESCRIPTION)(CacheOnly|WOConstraints);
  UTL_PROPERTY_DESCRIPTION NOCacheWriteValidate=(UTL_PROPERTY_DESCRIPTION)(WOCache|WOWrite|WOValidate);
  UTL_PROPERTY_DESCRIPTION NOCacheReadValidate=(UTL_PROPERTY_DESCRIPTION)(WOCache|WORead|WOValidate);
  UTL_PROPERTY_DESCRIPTION WriteOnlyWOConstraints=(UTL_PROPERTY_DESCRIPTION)(WriteOnly|WOConstraints);

  /****************************
   * Following properties not used by awgnh but need to be supported
   *****************************/
  RegisterProperty (AWGNHConfiguration         = new UTL_AWGNH_PR_CONFIGURATION    (UTL_DSP_PR_CONFIGURATION, (NOCacheWriteReadValidate), maxResourcesPerBucket, DSP_CONFIG_DIRECT));
  RegisterProperty (AWGNHFunction              = new UTL_AWGNH_PR_FUNCTION         (UTL_DSP_PR_FUNCTION, (NOCacheWriteReadValidate), maxResourcesPerBucket, DSP_FUNCTION_AC));
  RegisterProperty (AWGNHSampleClockRef        = new UTL_AWGNH_PR_SAMPLE_CLOCK_REFERENCE  (UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE,(NOCacheWriteReadValidate), maxResourcesPerBucket, DSP_CLOCK_REF_AUTO));

  /***********************
   *  END Unused properties
   ***********************/


  RegisterProperty (AWGNHCarrierFrequency      = new UTL_AWGNH_PR_CARRIER                    (UTL_DSP_PR_CARRIER, CacheOnlyWOValidate, maxResourcesPerBucket));

  RegisterProperty (AWGNHConnectModeDUT        = new UTL_AWGNH_PR_CONNECT_MODE_DUT         (UTL_DSP_PR_CONNECT_MODE_DUT,      CacheOnly, maxResourcesPerBucket));
  RegisterProperty (AWGNHLoopCount             = new UTL_AWGNH_PR_LOOP_COUNT               (UTL_DSP_PR_LOOP_COUNT,            CacheOnly, maxResourcesPerBucket));

  RegisterProperty (AWGNHConnectModeRfIQ    = new UTL_AWGNH_PR_CONNECT_MODE_COAX2       (UTL_DSP_PR_CONNECT_MODE_COAX2,    CacheOnlyWOValidate, maxResourcesPerBucket));

  RegisterProperty (AWGNHConnectStateDUT       = new UTL_AWGNH_PR_CONNECT_STATE_DUT        (UTL_DSP_PR_CONNECT_STATE_DUT,     CacheOnly, maxResourcesPerBucket));
  RegisterProperty (AWGNHConnectStateRfIQ   = new UTL_AWGNH_PR_CONNECT_STATE_COAX2      (UTL_DSP_PR_CONNECT_STATE_COAX2,   CacheOnly, maxResourcesPerBucket));
  RegisterProperty (AWGNHAnalogGain            = new UTL_AWGNH_PR_ANALOG_GAIN              (UTL_DSP_PR_ANALOG_GAIN,           CacheOnlyWOConstraints, maxResourcesPerBucket));
  RegisterProperty (AWGNHDigitalGain           = new UTL_AWGNH_PR_DIGITAL_GAIN             (UTL_DSP_PR_DIGITAL_GAIN,          CacheOnly, maxResourcesPerBucket));
  RegisterProperty (AWGNHAutoGain              = new UTL_AWGNH_PR_AUTO_GAIN                (UTL_DSP_PR_AUTO_GAIN,             CacheOnlyWOConstraints, maxResourcesPerBucket));
  RegisterProperty (AWGNHDUTImpedance          = new UTL_AWGNH_PR_DUT_IMPEDANCE            (UTL_DSP_PR_DUT_IMPEDANCE,         CacheOnlyWOValidate, maxResourcesPerBucket, 50.0));
  RegisterProperty (AWGNHInitialize            = new UTL_AWGNH_PR_INITIALIZE               (UTL_DSP_PR_INITIALIZE,            NOCacheReadValidate));
  RegisterProperty (AWGNHInterpolationMode     = new UTL_AWGNH_PR_INTERPOLATION_MODE       (UTL_DSP_PR_INTERPOLATION_MODE,    WORead, maxResourcesPerBucket));
  RegisterProperty (AWGNHInterpolationRatio    = new UTL_AWGNH_PR_INTERPOLATION_RATIO      (UTL_DSP_PR_INTERPOLATION_RATIO,   CacheOnly, maxResourcesPerBucket));
  RegisterProperty (AWGNHFilterType            = new UTL_AWGNH_PR_FILTER                   (UTL_DSP_PR_FILTER,                CacheOnly, maxResourcesPerBucket));
  RegisterProperty (AWGNHFilterFrequency       = new UTL_AWGNH_PR_FILTER_FREQUENCY         (UTL_DSP_PR_FILTER_FREQUENCY,      CacheOnly, maxResourcesPerBucket));
  RegisterProperty (AWGNHLowSamplingMode       = new UTL_AWGNH_PR_LOW_SAMPLING_MODE        (UTL_DSP_PR_LOW_SAMPLING_MODE,     CacheOnlyWOValidate, maxResourcesPerBucket, false));
  RegisterProperty (AWGNHOffset                = new UTL_AWGNH_PR_OFFSET                   (UTL_DSP_PR_OFFSET,               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY+UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
  //  WriteOnlyWOConstraints, maxResourcesPerBucket));
  RegisterProperty (AWGNHOffsetMode            = new UTL_AWGNH_PR_OFFSET_MODE              (UTL_DSP_PR_OFFSET_MODE,           CacheOnly, maxResourcesPerBucket));
  RegisterProperty (AWGNHClockFrequency        = new UTL_AWGNH_PR_CLOCK_FREQUENCY          (UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY,CacheOnly, maxResourcesPerBucket, 100.0e6));
  RegisterProperty (AWGNHPoints                = new UTL_AWGNH_PR_POINTS                   (UTL_DSP_PR_POINTS,                (UTL_PROPERTY_DESCRIPTION)(WORead|WOWrite|WOCache), maxResourcesPerBucket));
  RegisterProperty (AWGNHQInversion            = new UTL_AWGNH_PR_Q_INVERSION              (UTL_DSP_PR_Q_INVERSION,           CacheOnlyWOValidate, maxResourcesPerBucket));
  RegisterProperty (AWGNHRange                 = new UTL_AWGNH_PR_RANGE                    (UTL_DSP_PR_RANGE,                 CacheOnlyWOConstraints, maxResourcesPerBucket));
  RegisterProperty (AWGNHResolution            = new UTL_AWGNH_PR_RESOLUTION          (UTL_DSP_PR_RESOLUTION, (NOCacheWriteReadValidate), maxResourcesPerBucket, DSP_RESOLUTION_HS));
  RegisterProperty (AWGNHSampleRate            = new UTL_AWGNH_PR_SAMPLE_RATE              (UTL_DSP_PR_SAMPLE_RATE,           CacheOnly, maxResourcesPerBucket));
  RegisterProperty (AWGNHStaticDC              = new UTL_AWGNH_PR_STATIC_DC                (UTL_DSP_PR_STATIC_DC,             (UTL_PROPERTY_DESCRIPTION)(WORead+WOConstraints), maxResourcesPerBucket));
  RegisterProperty (AWGNHStopLevel             = new UTL_AWGNH_PR_STOP_LEVEL               (UTL_DSP_PR_STOP_LEVEL,            WORead, maxResourcesPerBucket));
  RegisterProperty (AWGNHUpConversionStatus    = new UTL_AWGNH_PR_UPCONVERSION_STATUS      (UTL_DSP_PR_UPCONVERSION_STATUS,   CacheOnlyWOValidate, maxResourcesPerBucket, false));
  RegisterProperty (AWGNHMarkerState           = new UTL_AWGNH_PR_MARKER_STATE             (UTL_DSP_PR_MARKER_STATE,          CacheOnlyWOValidate, maxResourcesPerBucket));
  RegisterProperty (AWGNHMarker1State          = new UTL_AWGNH_PR_MARKER1_STATE            (UTL_DSP_PR_MARKER_STATE_1,        CacheOnly,maxResourcesPerBucket ));
  RegisterProperty (AWGNHMarker2State          = new UTL_AWGNH_PR_MARKER2_STATE            (UTL_DSP_PR_MARKER_STATE_2,        CacheOnly,maxResourcesPerBucket ));
  RegisterProperty (AWGNHWaveformLoad          = new UTL_AWGNH_PR_WAVEFORM_LOAD            (UTL_DSP_PR_WAVEFORM_LOAD,         (UTL_PROPERTY_DESCRIPTION)(WORead|WOCache)));

  RegisterProperty (AWGNHTimeout               = new UTL_AWGNH_PR_TIMEOUT                  (UTL_DSP_PR_TIMEOUT,               CacheOnly));

  RegisterProperty (AWGNHSelectedPatternName   = new UTL_AWGNH_PR_SELECTED_PATTERN_NAME    (UTL_DSP_PR_SELECTED_PATTERN_NAME, CacheOnlyWOValidate, maxResourcesPerBucket, ""));
  RegisterProperty (AWGNHNCOFreq                = new UTL_AWGNH_PR_NCO_FREQ                   (UTL_DSP_PR_NCO_FREQ,           CacheOnly, maxResourcesPerBucket));
  
  RegisterProperty (AWGNHTrigConnect = new UTL_AWGNH_PR_TRIGGER_CONNECT       (UTL_DSP_PR_TRIGGER_CONNECT,       (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)));
  
  // register struct pinml, int pinml or read only properties
  RegisterProperty (new UTL_AWGNH_PR_CONNECT               (UTL_DSP_PR_CONNECT,               (UTL_PROPERTY_DESCRIPTION)(WOCache|WORead), maxBoards));
  RegisterProperty (new UTL_AWGNH_PR_GAIN                  (UTL_DSP_PR_GAIN,                  (UTL_PROPERTY_DESCRIPTION)(WOCache|WORead)));
  RegisterProperty (new UTL_AWGNH_PR_MARKER                (UTL_DSP_PR_MARKER,                (UTL_PROPERTY_DESCRIPTION)(WOCache|WORead)));
  RegisterProperty (AWGNHPrepare = new UTL_AWGNH_PR_PREPARE(UTL_DSP_PR_PREPARE,               (UTL_PROPERTY_DESCRIPTION)(WOCache|WORead), maxBoards));
  RegisterProperty (new UTL_AWGNH_PR_START                 (UTL_DSP_PR_START,                 (UTL_PROPERTY_DESCRIPTION)(WOCache|WORead|WOValidate), maxBoards));
  RegisterProperty (new UTL_AWGNH_PR_STOP                  (UTL_DSP_PR_STOP,                  (UTL_PROPERTY_DESCRIPTION)(WOCache|WORead|WOValidate)));
  RegisterProperty (new UTL_AWGNH_PR_UPCONVERSION          (UTL_DSP_PR_UPCONVERSION,          (UTL_PROPERTY_DESCRIPTION)(WOCache|WORead)));
  RegisterProperty (new UTL_AWGNH_PR_WAVEFORM              (UTL_DSP_PR_WAVEFORM,              (UTL_PROPERTY_DESCRIPTION)(WOCache|WOValidate|WORead)));
  RegisterProperty (new UTL_AWGNH_PR_WAVEFORM_SETUP_READ  (UTL_DSP_PR_WAVEFORM_SETUP_READ,   (UTL_PROPERTY_DESCRIPTION)(WOCache|WOWrite|WOValidate)));
  RegisterProperty (new UTL_AWGNH_PR_RF_SETUP              (UTL_DSP_PR_RF_SETUP,              (UTL_PROPERTY_DESCRIPTION)(WOCache|WORead|WOValidate)));
  RegisterProperty (new UTL_AWGNH_PR_DRIVER                (UTL_DSP_PR_DRIVER,                (UTL_PROPERTY_DESCRIPTION)(WOCache|WORead|WOValidate))); 
  RegisterProperty (new UTL_AWGNH_PR_WAIT                  (UTL_DSP_PR_WAIT,                  (UTL_PROPERTY_DESCRIPTION)(WOCache|WOWrite|WOValidate),maxResourcesPerBucket)); 

  //  RegisterProperty (new UTL_AWGHSB_PR_ABUS_CONNECT_QUERY    (UTL_DSP_PR_ABUS_CONNECT_QUERY,    ReadOnly ));
  //RegisterProperty (new UTL_AWGHSB_PR_ABUS_CONNECT_SETUP    (UTL_DSP_PR_ABUS_CONNECT_SETUP,    WriteOnly));

  //Create local properties
  AWGNHRfNCOSampleClockRate = new PR_AWGNH_RF_NCO_SAMPLE_CLOCK_RATE();
  AWGNHRfNCOFreq            = new PR_AWGNH_RF_NCO_FREQ();
  AWGNHRfNCOEnabled         = new PR_AWGNH_RF_NCO_ENABLED();
  AWGNHRunning              = new PR_AWGNH_AWG_RUNNING();
  //BOB NEED_TO_DO  RegisterGDTInstrument(new AWGHSB_GDT_Instrument(HWTypeAWGNH)); 

  // Get instance of property manager
  AWGNHPropertyManager = ::AWGNHDriver->GetPropertyManager();

  RfPropertyManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("rf");

  AWGNHIsDiag=UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG;


  if(AWGNHHardware==NULL)
    AWGNHHardware = new AWGNH_HARDWARE();


}



//-------------------------------------------------------------------------------
// AWGNH_DRIVER::InitializeEntirePropertyCache()
//-------------------------------------------------------------------------------
void AWGNH_DRIVER::InitializeEntirePropertyCache()
{
    for (int idx = 0; idx < GetPropertiesNum(); idx++)
    {
        if (GetProperty(idx))
        {
            GetProperty(idx)->InitializeCache();
        }
    }
}


//-------------------------------------------------------------------------------
// AWGNH_DRIVER::InitializeAllBoards()
//-------------------------------------------------------------------------------
void AWGNH_DRIVER::InitializeAllBoards()
{
  int slot;
  unsigned instance;
  int brick;

  if(AWGNHIsDiag)
    return;
  for( brick = 1, instance = 0; brick < 3; brick++,instance += 4){
    slot=GetNHBrickSlot(brick);
    if(slot != -1)
      AWGNHInitialize->InitializeBrick(slot,instance);
  }
}


//-------------------------------------------------------------------------------
// AWGNH_DRIVER::SetBoardIDs()
//-------------------------------------------------------------------------------
// This is called by the driver manager to set OkayToUnload to false
// in the case of AWGHSB boards; the input value for OkayToUnload is true

void AWGNH_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST& crate_board_info, bool& OkayToUnload)
{
  OkayToUnload = true;
  bool RFNH_DEBUG_PWRUP = false;
  if (getenv("RFNH_DEBUG_PWRUP")) RFNH_DEBUG_PWRUP = true;

  std::string const &systemType(Core::TesterBusIf().getSystemConfiguratorName());
  if (RFNH_DEBUG_PWRUP) logStatus("IN: SetBoardIDS. systemType=%s", systemType.c_str());

  if (systemType.empty())
  {
    logStatus("    Tester type empty"); 
    return; // no tester type found
  }

  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME_NIGHTHAWK);

  Core::TesterBusIf testerBusIf;
  Core::TesterBus::InstrumentTable& instTable = Core::TesterBus::InstrumentTable::getInstrumentTable();
  Core::TesterBus::InstrumentTable::InstrBaseList const& instruments(instTable.getInstruments());
  Cosmos::BitMask const &nhSlots(instTable.getLabeledSlots(BOARD_NAME_NIGHTHAWK)); // available only after testerBusIf.initBus()
  for (Core::TesterBus::InstrumentTable::InstrBaseList::const_iterator itrInstr(instruments.begin()), iEnd(instruments.end()); itrInstr != iEnd; ++itrInstr)
  {
    Core::InstrumentBase *const instBase(*itrInstr);
    Core::InstrumentId const& instID(instBase->getId());
    if (RFNH_DEBUG_PWRUP) logStatus("     in for loop boardName=%s", instID.getName().c_str());

    std::string const &boardName(instID.getName());
    if (!boardName.compare(BOARD_NAME_NIGHTHAWK))
    {
      int	slot(instBase->getSlotId());
      unsigned short const	PNvariation(atoi(instID.variationId().c_str()));
      unsigned int			serial(atol(instID.serialNum().c_str()));

      std::string const& revision(instID.revisionId());
      char revNum[3] = {'\0', '\0', '\0' };
      strncpy(revNum, revision.c_str(), 2);
      unsigned short const	PNrevision(((revNum[0] << 8) & 0xFF00) + (revNum[1] & 0x00FF));

      if (RFNH_DEBUG_PWRUP) logStatus("     Slot # %3d  : board name %-20s : P/N %-14s : var %3d : rev %-3s / %4X : S/N %8d\n",
                                      slot, boardName.c_str(), instID.partNum().c_str(), PNvariation, revision.c_str(), PNrevision, serial);

      if (nhSlots[slot])
      {
        if (AWGNHHardware == NULL) AWGNHHardware = new AWGNH_HARDWARE();
        AWGNHHardware->AddHardware(slot);
      }
    }
  }
}

/*******************************************************
 * LoadCalfactors
 *    Checks to see if they need to be loaded and calls RFNH Property to get them
 ********************************************************/
void LoadCalfactors(void){

  static bool CalfactorsNeedLoading=true;

  if(CalfactorsNeedLoading == false)
    return;

  //Get cal factors for brick 1
  bool Valid=false;
  unsigned numElements=4;

  double  AWGAdcSlope;
  double  AWGAdcIntercept;
  double  AWGmDacOffsetSlope[4];
  double  AWGmDacOffsetIntercept[4];
  double  AWGmDacAmpSlope[4];
  double  AWGmDacAmpIntercept[4];
  double  AWGoDacSlopez[4];
  double  AWGoDacInterceptz[4];
  double AWGIQSkew[2];
  unsigned CalFileVersion;
  std::vector<double> AWGCoefficientsI_DAC;
  std::vector<double> AWGCoefficientsQ_DAC;
  std::vector<double> AWGCoefficientsI_DAC_CORR;
  std::vector<double> AWGCoefficientsQ_DAC_CORR;

  RfPropertyManager->WriteProperty(UTL_RF_PR_DSP_CALFACTOR_DATA, UTL_RF_DSP_CALFACTOR_DATA_STRUCT (UTL_RF_DSP_CALFACTOR_DATA_GET_AWG_CAL_TASK, 
												   AWGNH_BRICK_1, Valid, numElements,
												   &AWGAdcSlope, &AWGAdcIntercept,
												   AWGmDacOffsetSlope,AWGmDacOffsetIntercept,
												   AWGmDacAmpSlope,AWGmDacAmpIntercept,
												   AWGoDacSlopez,AWGoDacInterceptz, AWGIQSkew,&CalFileVersion,
												   AWGCoefficientsI_DAC,AWGCoefficientsQ_DAC,
												   AWGCoefficientsI_DAC_CORR,AWGCoefficientsQ_DAC_CORR ));
  if(!Valid){
    if(using_sim || AWGNHIsDiag){ //Driver initializes cal factors to nominal
      CalfactorsNeedLoading=false;
      return;
    }else{
      UTL_ReportFatalError("Unable to load AWGNH cal factors for Brick 1");
      return;
    }
  }
  
  if(NH_STS_ERROR == AWG_IO::StoreAwgCalFactors(AWGNH_BRICK_1,  numElements,  CalFileVersion, AWGAdcSlope,  AWGAdcIntercept,
					       AWGmDacOffsetSlope,  AWGmDacOffsetIntercept, AWGmDacAmpSlope, AWGmDacAmpIntercept, 
					       AWGoDacSlopez,  AWGoDacInterceptz, AWGIQSkew ))
    {
      UTL_ReportFatalError("Error storing AWGNH cal factors for Brick 1");
      return;
    }
  AWG_IO::StoreCurrentDacCoefficients(AWGNH_BRICK_1,AWG_IO::DAC_I,AWGCoefficientsI_DAC);
  AWG_IO::StoreCurrentDacCoefficients(AWGNH_BRICK_1,AWG_IO::DAC_Q,AWGCoefficientsQ_DAC);
  AWG_IO::StoreCurrentDacCoefficients(AWGNH_BRICK_1,AWG_IO::DAC_I_CORR,AWGCoefficientsI_DAC_CORR);
  AWG_IO::StoreCurrentDacCoefficients(AWGNH_BRICK_1,AWG_IO::DAC_Q_CORR,AWGCoefficientsQ_DAC_CORR);

  CalfactorsNeedLoading=false;
  
  
  if(GetNHBrickSlot(AWGNH_BRICK_2) == -1){
    return;                        //No brick 2
  }
  
  RfPropertyManager->WriteProperty(UTL_RF_PR_DSP_CALFACTOR_DATA, UTL_RF_DSP_CALFACTOR_DATA_STRUCT (UTL_RF_DSP_CALFACTOR_DATA_GET_AWG_CAL_TASK, 
												   AWGNH_BRICK_2, Valid, numElements,
												   &AWGAdcSlope, &AWGAdcIntercept,
												   AWGmDacOffsetSlope,AWGmDacOffsetIntercept,
												   AWGmDacAmpSlope,AWGmDacAmpIntercept,
												   AWGoDacSlopez,AWGoDacInterceptz, AWGIQSkew, &CalFileVersion,
												   AWGCoefficientsI_DAC,AWGCoefficientsQ_DAC,
												   AWGCoefficientsI_DAC_CORR,AWGCoefficientsQ_DAC_CORR ));
  if(!Valid){
    if(using_sim || AWGNHIsDiag){ //Driver initializes cal factors to nominal
      CalfactorsNeedLoading=false;
      return;
    }else{
      UTL_ReportFatalError("Unable to load AWGNH cal factors for Brick 2");
      return;
    }
  }
  
  if(NH_STS_ERROR == AWG_IO::StoreAwgCalFactors(AWGNH_BRICK_2,  numElements,  CalFileVersion, AWGAdcSlope,  AWGAdcIntercept,
					       AWGmDacOffsetSlope,  AWGmDacOffsetIntercept, AWGmDacAmpSlope, AWGmDacAmpIntercept, 
					       AWGoDacSlopez,  AWGoDacInterceptz, AWGIQSkew ))
    {
      UTL_ReportFatalError("Error storing AWGNH cal factors for Brick 2");
      return;
    }
  AWG_IO::StoreCurrentDacCoefficients(AWGNH_BRICK_2,AWG_IO::DAC_I,AWGCoefficientsI_DAC);
  AWG_IO::StoreCurrentDacCoefficients(AWGNH_BRICK_2,AWG_IO::DAC_Q,AWGCoefficientsQ_DAC);
  AWG_IO::StoreCurrentDacCoefficients(AWGNH_BRICK_2,AWG_IO::DAC_I_CORR,AWGCoefficientsI_DAC_CORR);
  AWG_IO::StoreCurrentDacCoefficients(AWGNH_BRICK_2,AWG_IO::DAC_Q_CORR,AWGCoefficientsQ_DAC_CORR);

}
//-------------------------------------------------------------------------------
// AWGNH_DRIVER::ProcessEvent()
//-------------------------------------------------------------------------------
void AWGNH_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
    switch (driver_event)
    {
    case UTL_DRIVER_EVENT_PROGRAM_START:  
      incLogTestCount(); 
      AWG_IO::OnProgramStart();
        break;
    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:       
      LoadCalfactors();                                         
    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:                                        
    case UTL_DRIVER_EVENT_POWER_CYCLED:     
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD: //OnUnload flow finished & Program unloaded 
      
      InitializeEntirePropertyCache();
      InitializeAllBoards();
      if(driver_event == UTL_DRIVER_EVENT_PROGRAM_POST_LOAD){
	SET_CACHE_4(AWGNHClockFrequency, 1, AWG_IO::GetInitialNCOFreq()); //For Brick 1
	SET_CACHE_4(AWGNHSampleRate,1, AWG_IO::GetInitialSampleRate());
	SET_CACHE_4(AWGNHClockFrequency, 5, AWG_IO::GetInitialNCOFreq()); //For Brick 2
	SET_CACHE_4(AWGNHSampleRate,5, AWG_IO::GetInitialSampleRate());
      }
      break; 

    case UTL_DRIVER_EVENT_END_OF_TEST: 
      AWG_IO::OnEndTest();
      break;           
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD: 
    case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:                                     
    case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:                                   
    case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:                                     
        break;

    case UTL_DRIVER_EVENT_POST_INITIALIZE:
      /// All drivers have been initialized,
      // i.e. the Initialize method of each driver has been called.
      InitializeEntirePropertyCache(); 
      InitializeAllBoards();                                   
      logStatus("IN::ProcessEvent UTL_DRIVER_EVENT_POST_INITIALIZE");
      break;
    default:                                                                        
        break;
    }
}


//-------------------------------------------------------------------------------
// get_awgnh_driver_instance()
//-------------------------------------------------------------------------------
extern "C" UTL_DRIVER* get_awgnh_driver_instance()
{
    if (!AWGNHDriver)
    {
        AWGNHDriver = new AWGNH_DRIVER();
    }
    return AWGNHDriver;

}

