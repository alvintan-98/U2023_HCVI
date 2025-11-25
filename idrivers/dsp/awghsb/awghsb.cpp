//	
// ------------------------------------------------------------------------------
// awghsb.cpp - Implementation file for the AWGHSB Unison physical driver.
//  Converted to config loaded plugin driver.  SetBoardID no longer used.
// ------------------------------------------------------------------------------
// 2009-11-23 kjin
// ------------------------------------------------------------------------------
//
// There can be at most 24 AWGHSB boards in the system (6 slots * 4 cages). Each of these boards
// has two distinct physical channels, channel 1 and channel 2, thus at most 48 AWGHSB channels.
// Therefore, system wide, there are at most 96 physical AWGHSB channels each of which
// are considered AWGHSB resources.  For each AWGHSB resource, both the 
// input (A/B) and terminal (P/N) must be defined.  These are indicated by 
// the resource name that matches the naming convention shown below.
//
// Parse the resource name to determine the instance "handle" number
// Format is "Slotxxx.AWG_C_IT"
//	C is the physical channel number 1,2
//	I is the input (A or B)
//	T is the terminal (P or N for positive or negative)
//
// channel_offset = 1 (zero or one based, for DSP instruments, it's always 1 based)
// resource_type_name = AWGHSB;
//
// ------------------------------------------------------------------------------


//-------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------
#include <cmath>
#include <vector>

// Unison Header Files
#include "UnisonDriver.h"
#include "dev/UTLConnectionManager.h"
#include "awghsb.h"
#include "target_name.h"
#include "dev/UTL_LevelsSupport.h"

// StepTech Legacy IDrivers
#include "AwgHsb/AwgHsb.h"
#include "InitTester.h"

#include "cosmlib/numeric/EngValue.h"
#include "xseries_awghsb/AWGHSBGlobals.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"
#define AWGHSB_MAX_COMMON_MODE_OFFSET     5 		// assume no load
#define AWGHSB_MAX_OUTPUT_VOLTAGE         5 		// assume no load
#define AWGHSB_MIN_OUTPUT_RANGE           0.3125 	// assume no load
#define AWGHBS_ANALOG_GAIN_SETTLING_TIME  10e-6

// Macro for SetCache - sets cache for all shared hw resources
#define SET_CACHE_4(Property, Instance, Value)                                       \
(                                                                                    \
    {                                                                                \
        int firstInstance = ( Instance & 0xfffffffC );                     \
        for (int ii= 0; ii<4; ii++) Property->SetCache( firstInstance+ii, Value);    \
    }                                                                                \
) 

#define SET_CACHE_8(Property, Instance, Value)                                       \
(                                                                                    \
    {                                                                                \
        int firstInstance = ( Instance & 0xfffffff8 );                     \
        for (int ii= 0; ii<8; ii++) Property->SetCache( firstInstance+ii, Value);    \
    }                                                                                \
) 

#define SET_CACHE_2(Property, Instance, Value)                                       \
(                                                                                    \
    {                                                                                \
        int firstInstance = ( Instance & 0xfffffffE );                     \
        for (int ii= 0; ii<2; ii++) Property->SetCache( firstInstance+ii, Value);    \
    }                                                                                \
) 

// Macro for SetCacheDirty - sets cache for all shared hw resources
#define SET_CACHE_DIRTY_4(Property, Instance)                                        \
(                                                                                    \
    {                                                                                \
        int firstInstance = ( Instance & 0xfffffffC );                     \
        for (int ii= 0; ii<4; ii++) Property->SetCacheDirty( firstInstance+ii);      \
    }                                                                                \
) 

#define SET_CACHE_DIRTY_8(Property, Instance)                                        \
(                                                                                    \
    {                                                                                \
        int firstInstance = ( Instance & 0xfffffff8 );                     \
        for (int ii= 0; ii<8; ii++) Property->SetCacheDirty( firstInstance+ii);      \
    }                                                                                \
) 

// Define to enable AWGHSB tracing, 
//	#define TRACE_AWGHSB                                        1             

extern bool LtxSoftwareUnitTest;

namespace {
     LTXC::Core::Resource rfRsrcs;
}

namespace {
	UTL_PROPERTY_MANAGER *AWGHSBPropertyManager = NULL;
	StiAwgHsb            *LegacyDriver 			= NULL; 				// Ptr to legacy driver
	AWGHSB_DRIVER        *AWGHSBDriver 			= NULL; 				// Ptr to Unison Driver
//	UTL_WAVEFORM_MANAGER *WaveformMgr 			= NULL; 				// Ptr to DSP instance of UTL_WAVEFORM_MANAGER
	DSP_MARKER 			AWGHSBMarker 			= UTL::DSP_MARKER_ALL;	// current marker requested
	UTL_DELAY_MANAGER    *DelayManager 			= UTL_DELAY_MANAGER::GetDelayManager();
 	UTL_RESOURCE_MANAGER *ResourceManager 		= UTL_RESOURCE_MANAGER::instance();

	UTL_RESOURCE_DESCRIPTOR *rsrcAWG = NULL;
	int		AwgHsbResourceType	= -1;
	int		firstAwgHSBResource = -1;
	int		lastAwgHSBResource 	= -1;
	int		numAwgHSBResources 	= 0;

	UTL_RESOURCE_DESCRIPTOR *rsrcSWG = NULL;
	int		SwgHsbResourceType	= -1;
	int		firstSwgHSBResource = -1;
	int		lastSwgHSBResource 	= -1;
	int		numSwgHSBResources 	= 0;

	unsigned abusConnectionID = 0; // used for abus connection management
	double const AWGHSB_INTERNAL_IMPEDANCE(50.0);

	inline	int	GetAwgInstance( const int instance, const int resource )
	{
		if ( (AwgHsbResourceType < 0) || (SwgHsbResourceType < 0) )
		{
#if 0
		printf ( "\t ##### (1) GetAwgInstance( %5d, %6d ) <%d / %d> ==>> %7d\n", 
				instance, resource, firstAwgHSBResource, firstSwgHSBResource, instance );
#endif
			return	instance;								//	only one type so no conflict possible
		}
		if ( firstSwgHSBResource > firstAwgHSBResource )	//	AwgHsb registered ahead of SwgHSB
		{
			if ( resource >= firstSwgHSBResource )
			{
#if 0
				printf ( "\t ##### (2) GetAwgInstance( %5d, %6d ) <%d / %d> ==>> %7d\n", 
						instance, resource, firstAwgHSBResource, firstSwgHSBResource, instance + numAwgHSBResources );
#endif
				return	instance + numAwgHSBResources;		//	need to offset
			}
		}
		else
		{
			if ( resource >= firstAwgHSBResource )			//	SwgHsb registered ahead of AwgHSB
			{
#if 0
				printf ( "\t ##### (3) GetAwgInstance( %5d, %6d ) <%d / %d> ==>> %7d\n", 
						instance, resource, firstAwgHSBResource, firstSwgHSBResource, instance + numSwgHSBResources );
#endif
				return	instance + numSwgHSBResources;		//	need to offset
			}
		}
#if 0
		printf ( "\t ##### (4) GetAwgInstance( %5d, %6d ) <%d / %d> ==>> %7d\n", 
				instance, resource, firstAwgHSBResource, firstSwgHSBResource, instance );
#endif
		return	instance;
	}

  // Pin/Cache indexer for the AWGHSB and SWGHSB instruments.
  // The default UTL_Resource has instances for only one instrument type
  // but the property caches should handle both AWGHSB and SWGHSB instrument types
  // This object handles this mapping.
  // warning: SERIALIZER still crashing with indexer other than default indexer so don't use SERIALIZER with this indexer
  class AwgHSBPinIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
  public:
    AwgHSBPinIndexer()
	{}
    ~AwgHSBPinIndexer() {}

    virtual int GetPinInstance(utl_PinSRec const &ps) const 
	{
		return	GetAwgInstance( ps.GetInstance(), ps.GetResource() );
    }

    int GetNumInstances(int numInstances) const {
      return (numAwgHSBResources + numSwgHSBResources);
    }

  private:
    AwgHSBPinIndexer(AwgHSBPinIndexer const &) = delete;
    AwgHSBPinIndexer &operator=(AwgHSBPinIndexer const &) = delete;
  };
  UTL_PROPERTY_PINBASE_INDEXER const *indexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
  UTL_PROPERTY_PINBASE_INDEXER const *indexerBoard(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());

  // ********** Idriver Property helpers **********
  // similar to UTL_PROPERTY_NUM_PM1D
  // but skips validations and writes of pin's value set to skipVoidValue if UTLRuntimeSupport::GetCompatibilityLevel() > 1
  template<typename TBase, typename TValue, typename TValid>
  class AWGHSB_PR_NUM_SKIP_VOID_PM1D : public TBase
  {
  protected:
    typedef typename TBase::TFund TFund;
    static SV_TYPE const ITER_SVTYPE = TValue::TYPE;

  public:
    AWGHSB_PR_NUM_SKIP_VOID_PM1D(int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, TFund mini, TFund maxi, TFund init, UTL_PROPERTY_PINBASE_INDEXER const &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer(), TFund skipVoidValue = UTL_VOID_VALUE) :
      TBase(propertyId, usageFlags, maxRsrcPerBucket, init, idxer),
      _min(mini), _max(maxi), skipVoidValue(skipVoidValue) {
    }

      // Validates the value using a GetConstraints method for the given pins. Returns true on success.
      /* For properties that have been registered in the generic driver with a pin 
         type constraint type, the user constraints are superimposed onto the hardware
         constraints obtaind with a GetConstraints method.
         skips validation of pin's value set to UTL_VOID_VALUE if UTLRuntimeSupport::GetCompatibilityLevel() > 1 */
      bool Validate(utl_IPinML const &pins, TValue const &value) const {
          bool const isCompatible(UTLRuntimeSupport::GetCompatibilityLevel() > 1);
          // Test against pin type constraints if available:
          if (!LtxSoftwareUnitTest && this->GetValueType() == UTL_PROPERTY_VALUE_FLOAT_PM1D) {
              UTL_PROPERTY_MANAGER *propman = this->GetDriver()->GetPropertyManager();
              UTL::PINTYPE_CONSTRAINT_TYPE cs_type = propman->GetPropertyConstraintType(this->GetID());
              if (cs_type >= 0) { // i.e. if a constraint type has been registered
                  UTL::FloatM cs_min, cs_max;
                  if (propman->GetCurrentPins()->GetConstraints(cs_type, cs_min, cs_max)) {
                      // Test for scalar value:
                      if (value.GetDataConfig() == UTL::SV_SCALAR_S) {
                          double single_value = value.GetScalarValue();
                          // Test for scalar constraints:
                          if (cs_min.GetDataConfig() == UTL::SV_SCALAR_S &&
                              cs_max.GetDataConfig() == UTL::SV_SCALAR_S) {
                              if ((!isCompatible || (isCompatible && single_value != skipVoidValue)) &&
                                  (single_value < cs_min.GetScalarValue() || single_value > cs_max.GetScalarValue())) {
                                  this->SetUnitsIfUndefined((TValue&)value, this->GetUnits());
                                  UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of pin type constraints range", *(propman->GetCurrentPins()), UTL::NO_SITES,
                                                  "Property", this->GetName(), "Value", value, "Min", cs_min, "Max", cs_max,
                                                  __FILE__, __LINE__);
                                  return false;
                              }
                          }
                          else if ((!isCompatible || (isCompatible && single_value != skipVoidValue)) &&
                                   (cs_min > single_value || cs_max < single_value)) { // constraints not scalar
                              this->SetUnitsIfUndefined((TValue&)value, this->GetUnits());
                              UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of pin type constraints range", *(propman->GetCurrentPins()), UTL::NO_SITES,
                                              "Property", this->GetName(), "Value", value, "Min", cs_min, "Max", cs_max,
                                              __FILE__, __LINE__);
                              return false;
                          }
                      }
                      else { // If not scalars
                          TValid pvalue(UTL_VOID);
                          int pindex = 0;
                          for (PinMLIter piter = propman->GetCurrentPins()->Begin(); !piter.End(); ++piter, ++pindex)
                              if ((*piter).GetConstraints(cs_type, cs_min, cs_max)) {
                                  pvalue = value[pindex];
                                  if ((!isCompatible || (isCompatible && pvalue != skipVoidValue)) &&
                                      (pvalue < cs_min || pvalue > cs_max)) {
                                      this->SetUnitsIfUndefined((TValue&)value, this->GetUnits());
                                      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of pin type constraints range", (*piter), UTL::NO_SITES,
                                                      "Property", this->GetName(), "Value", value, "Min", cs_min, "Max", cs_max,
                                                      __FILE__, __LINE__);
                                      return false;
                                  }
                              }
                      }
                      // Testing against the pin type constraints is sufficient if the property doesn't have mode-dependent constraints:
                      if (this->HasConstantConstraints())
                          return true;
                  }
              }
          }

          if (this->HasConstantConstraints()) { // if has constant constraints
              // get constraints as fundamental variables
              TFund mini, maxi;
              GetConstraints(mini, maxi);

              if (value.GetDataConfig() == UTL::SV_SCALAR_S) { // if single value
                  TFund single_value = value.GetScalarValue();

                  // check value against constraints and return false if not valid
                  if ((!isCompatible || (isCompatible && single_value != skipVoidValue)) &&
                      (single_value < mini || single_value > maxi)) {
                      this->SetUnitsIfUndefined((TValue&)value, this->GetUnits());
                      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range",
                                      *(UTL_PROPERTY::GetDriver()->GetPropertyManager()->GetCurrentPins()),
                                      UTL::NO_SITES, "Property", this->GetName(), "Value", value,
                                      "Min", (TValid)mini, "Max", (TValid)maxi, __FILE__, __LINE__);
                      return false;
                  }
              }
              else { // if not single value
                  // check value against constraints and return false if not valid
                  utl_IPinMLIter ipin;
                  utl_IRDataM1DIter<ITER_SVTYPE> ivalue((TValue&)value, ipin);
                  for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
                      if ((!isCompatible || (isCompatible && *ivalue != skipVoidValue)) &&
                          (*ivalue < mini || *ivalue > maxi)) {
                          this->SetUnitsIfUndefined((TValue&)value, this->GetUnits());
                          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range",
                                          (*ipin), "Property", this->GetName(), "Value", value, "Min", (TValid)mini, "Max", (TValid)maxi,
                                          __FILE__, __LINE__);
                          return false;
                      }
              }
          }
          else { // if has variable constraints
              // get constraints
              TValue mini(value.GetSize()), maxi(value.GetSize());
              GetConstraints(pins, mini, maxi);

              utl_IPinMLIter ipin;
              utl_IRDataM1DIter<ITER_SVTYPE> min_iter((TValue&)mini, ipin);
              utl_IRDataM1DIter<ITER_SVTYPE> max_iter((TValue&)maxi, ipin);
              // check value against constraints and return false if not valid
              // if single value
              if (value.GetDataConfig() == UTL::SV_SCALAR_S) {
                  // get single value
                  TFund single_value = value.GetScalarValue();
                  for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
                      if ((!isCompatible || (isCompatible && single_value != skipVoidValue)) &&
                          (single_value < *min_iter || single_value > *max_iter)) {
                          this->SetUnitsIfUndefined((TValue&)value, this->GetUnits());
                          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range",
                                          (*ipin), "Property", this->GetName(), "Value", value, "Min", mini, "Max", maxi,
                                          __FILE__, __LINE__);
                          return false;
                      }
              }
              else {
                  utl_IRDataM1DIter<ITER_SVTYPE> ivalue((TValue&)value, ipin);
                  for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
                      if ((!isCompatible || (isCompatible && *ivalue != skipVoidValue)) &&
                          (*ivalue < *min_iter || *ivalue > *max_iter)) {
                          this->SetUnitsIfUndefined((TValue&)value, this->GetUnits());
                          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range",
                                          (*ipin), "Property", this->GetName(), "Value", value, "Min", mini, "Max", maxi,
                                          __FILE__, __LINE__);
                          return false;
                      }
              }    
          }
          return true; // good value
      }

    /// Returns min and max constraint values for the given pins. 
    /** Needs to be implemented in case the constraints are not constant, i.e.
        they are dependent on the mode the instrument is in. */
    virtual void GetConstraints(const utl_IPinML& pins, TValue& mini, TValue& maxi) const {
      this->NeedImplementation("GetConstraints"); 
    }

    void GetConstraints(TFund &mini, TFund &maxi) const {
      mini = _min; maxi = _max;
    }

    virtual void Write(utl_IPinML const &pins, TValue const &value) {
      TBase::Write(pins, value);
    }

    TFund GetSkipVoidValue() const { return skipVoidValue; }

  protected:
    TFund const _min, _max;
    TFund const skipVoidValue;
  };

  typedef AWGHSB_PR_NUM_SKIP_VOID_PM1D<UTL_PROPERTY_FLOAT_PM1D, FloatM1D, FloatM> AWGHSB_PR_FLOAT_SKIP_VOID_PM1D;

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_CONFIGURATION
//-------------------------------------------------------------------------------
  typedef UTL_PROPERTY_ENUM_PM1D<DSP_CONFIG> UTL_AWGHSB_PR_CONFIGURATION;
  UTL_AWGHSB_PR_CONFIGURATION* AWGHSBConfiguration = NULL;




//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_STATIC_DC
// ATOMIC PROPERTY 
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_READ
//  
// Provides specified volatage to output connection.
// 
// DEVELOPMENT_STATUS : COMPLETE 
// TESTED             : HUT
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_STATIC_DC : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_AWGHSB_PR_STATIC_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) 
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
	  {
		  int instance   = GetAwgInstance( (*piter).GetInstance(), (*piter).GetResource() );
          GetConstraints (instance, (*piter).GetPinTypeID(),
          	*mniter, *mxiter, ptmin, ptmax, diff_mode);
	  }
  }

  void GetConstraints (int hw_type, double& min, double& max) const 
  {
      min = -AWGHSB_MAX_OUTPUT_VOLTAGE*2; // *2 accounts for diff mode
      max = AWGHSB_MAX_OUTPUT_VOLTAGE*2;
  }

  // validate	
  bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;

  // write
  void Write (const utl_IPinML& pins, const FloatM1D &value);

};

static UTL_AWGHSB_PR_STATIC_DC* AWGHSBStaticDC = NULL;

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_CONNECT_MODE_DUT
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_CONNECT_MODE_DUT : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
  
public:

  // constructor
  UTL_AWGHSB_PR_CONNECT_MODE_DUT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE, *indexer)
  {
    // add valid connection modes: differential and single ended
    AddConstraint(DSP_MODE_SE);
    AddConstraint(DSP_MODE_DIFF);
  }


};

static UTL_AWGHSB_PR_CONNECT_MODE_DUT* AWGHSBConnectModeDUT = NULL;

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_CONNECT_MODE_DUT_ABUS
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_CONNECT_MODE_DUT_ABUS : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_CONNECT_MODE_DUT_ABUS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE, *indexer) 
    {
      // add valid connection modes: differential and single ended
      AddConstraint(DSP_MODE_SE);
      AddConstraint(DSP_MODE_DIFF);
      AddConstraint(DSP_MODE_SE_SHORTED);
      AddConstraint(DSP_MODE_DIFF_SHORTED);
    }
};

static UTL_AWGHSB_PR_CONNECT_MODE_DUT_ABUS* AWGHSBConnectModeDUTABUS = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_CONNECT_MODE_ABUS
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_CONNECT_MODE_ABUS : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_CONNECT_MODE_ABUS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE, *indexer)
    {
      // add valid connection modes: differential and single ended
      AddConstraint(DSP_MODE_SE);
      AddConstraint(DSP_MODE_DIFF);
      AddConstraint(DSP_MODE_SE_SHORTED);
      AddConstraint(DSP_MODE_DIFF_SHORTED);
    }
};

static UTL_AWGHSB_PR_CONNECT_MODE_ABUS* AWGHSBConnectModeABUS = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_CONNECT_MODE_COAX1 - User Coax
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_CONNECT_MODE_COAX1 : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_CONNECT_MODE_COAX1(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE, *indexer)
    {
      // add valid connection modes: differential and single ended
      AddConstraint(DSP_MODE_SE);
      AddConstraint(DSP_MODE_DIFF);
    }
};

static UTL_AWGHSB_PR_CONNECT_MODE_COAX1* AWGHSBConnectModeUsrCoax = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_CONNECT_MODE_COAX2 - Sys Coax
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_CONNECT_MODE_COAX2 : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_CONNECT_MODE_COAX2(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE, *indexer)
    {
      // add valid connection modes: differential and single ended
      AddConstraint(DSP_MODE_SE);
      AddConstraint(DSP_MODE_DIFF);
    }
};

static UTL_AWGHSB_PR_CONNECT_MODE_COAX2* AWGHSBConnectModeSysCoax = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_CONNECT_MODE_COAX3 - Cal Coax
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_CONNECT_MODE_COAX3 : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_CONNECT_MODE_COAX3(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE, *indexer)
    {
      // add valid connection modes: differential and single ended
      AddConstraint(DSP_MODE_SE);
      AddConstraint(DSP_MODE_DIFF);
    }
};

static UTL_AWGHSB_PR_CONNECT_MODE_COAX3* AWGHSBConnectModeCalCoax = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_CONNECT_STATE_DUT
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_CONNECT_STATE_DUT : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_CONNECT_STATE_DUT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *indexer)
    {
      // add valid connection paths: DUT, analog bus and auxiliary
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

static UTL_AWGHSB_PR_CONNECT_STATE_DUT* AWGHSBConnectStateDUT = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_CONNECT_STATE_DUT_ABUS
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_CONNECT_STATE_DUT_ABUS : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_CONNECT_STATE_DUT_ABUS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *indexer) 
    {
      // add valid connection paths: ABUS, analog bus and auxiliary
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }

};

static UTL_AWGHSB_PR_CONNECT_STATE_DUT_ABUS* AWGHSBConnectStateDUTABUS = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_CONNECT_STATE_ABUS
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_CONNECT_STATE_ABUS : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_CONNECT_STATE_ABUS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *indexer)
    {
      // add valid connection paths: ABUS, analog bus and auxiliary
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }

};

static UTL_AWGHSB_PR_CONNECT_STATE_ABUS* AWGHSBConnectStateABUS = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_CONNECT_STATE_COAX1
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_CONNECT_STATE_COAX1 : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_CONNECT_STATE_COAX1(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *indexer)
    {
      // add valid connection paths: COAX1, analog bus and auxiliary
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }

};

static UTL_AWGHSB_PR_CONNECT_STATE_COAX1* AWGHSBConnectStateUsrCoax = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_CONNECT_STATE_COAX2
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_CONNECT_STATE_COAX2 : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_CONNECT_STATE_COAX2(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *indexer)
    {
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

static UTL_AWGHSB_PR_CONNECT_STATE_COAX2* AWGHSBConnectStateSysCoax = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_CONNECT_STATE_COAX3
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_CONNECT_STATE_COAX3 : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_CONNECT_STATE_COAX3(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *indexer)
    {
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }

};

static UTL_AWGHSB_PR_CONNECT_STATE_COAX3* AWGHSBConnectStateCalCoax = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_CONNECT_DZ
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_CONNECT_DZ : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_DZ_MODE>
{
  
public:

  // constructor
  UTL_AWGHSB_PR_CONNECT_DZ(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) 
    : UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_DZ_MODE> (property_id, description, maxResources, DSP_DZ_LOCAL, *indexer) 
  {
    // add valid connection modes: differential and single ended
    AddConstraint(DSP_DZ_LOCAL);
    AddConstraint(DSP_DZ_REMOTE);
  }

  void Write (const utl_IPinML& pins, const DSPConnectDZModeM1D& value)
  {
      // intentionally left blank;  this property is N/A for awghsb
  }

};

static UTL_AWGHSB_PR_CONNECT_DZ* AWGHSBConnectDZ = NULL;

//-------------------------------------------------------------------------------
//  UTL_AWGHSB_PR_ABUS_CONNECT_QUERY
//-------------------------------------------------------------------------------

class UTL_AWGHSB_PR_ABUS_CONNECT_QUERY: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    UTL_AWGHSB_PR_ABUS_CONNECT_QUERY (UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
            UTL_PROPERTY_STRUCT_PINML(propertyId, description)
        {}

    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value); 
};

    // Create lookup table at end of Initialize() to match UTL awgInstance (computed from UTL_RESOURCE_DESCRIPTOR) to unique testerbus ResourceItem::rsrcNum.
    // ok not mutex locked because there is only 1 awghsb physical idriver and awgInstanceByRsrcNums is filled in (modified) once only at Initialize()
    typedef std::map<int, int> AwgInstanceByRsrcNumMap; // [tb rsrcNum] -> UTL awgInstance
    AwgInstanceByRsrcNumMap awgInstanceByRsrcNums;
}

void UTL_AWGHSB_PR_ABUS_CONNECT_QUERY::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    utl_IPinMLIter   piter;

    UTL_ABUS_CONNECT_QUERY_STRUCT& query = (UTL_ABUS_CONNECT_QUERY_STRUCT&)value;

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance   = GetAwgInstance( (*piter).GetInstance(), (*piter).GetResource() );
        UINT channel   = (*piter).GetBoardChannel();
        UINT slot      = (*piter).GetBoardSlot();
        SITE site      = (*piter).GetSite();
        int  pin_index = (*piter).GetPinIndex();

        if (SYS_PATH_INSTRUMENT == query.Path)
        {
            if ( SYS_DSP_MODE_SE == query.Mode )
            {
                query.ConnectionNum[site][pin_index] = 2;
                query.ConnectionPoints[site][pin_index][0] = ((instance % 2) == 0) ? UTL_ABUS_1 : UTL_ABUS_3;
                query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
                query.ConnectionPoints[site][pin_index][1] = UTL_CALBUS_HF | UTL_CALBUS_LF;
                query.ConnectionID[site][pin_index][1] = ++abusConnectionID;
            }
            else if ( SYS_DSP_MODE_DIFF == query.Mode )
            {
                query.ConnectionNum[site][pin_index] = 2;
                query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_1 | UTL_ABUS_3;
                query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
                query.ConnectionPoints[site][pin_index][1] = UTL_CALBUS_HF | UTL_CALBUS_LF;
                query.ConnectionID[site][pin_index][1] = ++abusConnectionID;
            }
            else if ( SYS_DSP_MODE_SE_SHORTED == query.Mode )
            {
                query.ConnectionNum[site][pin_index] = 1;
                query.ConnectionPoints[site][pin_index][0] = ((instance % 2) == 0) ? (UTL_ABUS_1 | UTL_ABUS_2) : (UTL_ABUS_3 | UTL_ABUS_4);
                query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
            }
            else if ( SYS_DSP_MODE_DIFF_SHORTED == query.Mode )
            {
                query.ConnectionNum[site][pin_index] = 1;
                query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_1 | UTL_ABUS_2 | UTL_ABUS_3 | UTL_ABUS_4;
                query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
            }
    		else
            {
        		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid ABUS Connect Mode Specified",  
                        NO_SITES, UTL_VOID, __FILE__, __LINE__); 
        		return;
    		}
        }
        else if (SYS_PATH_DUT == query.Path)
        {
            if ( SYS_DSP_MODE_SE == query.Mode )
            {
                query.ConnectionNum[site][pin_index] = 2;
                query.ConnectionPoints[site][pin_index][0] = ((instance % 2) == 0) ? UTL_ABUS_1 : UTL_ABUS_3;
                query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
                query.ConnectionPoints[site][pin_index][1] = UTL_CALBUS_HF | UTL_CALBUS_LF;
                query.ConnectionID[site][pin_index][1] = ++abusConnectionID;
            }
            else if ( SYS_DSP_MODE_DIFF == query.Mode )
            {
                query.ConnectionNum[site][pin_index] = 2;
                query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_1 | UTL_ABUS_3;
                query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
                query.ConnectionPoints[site][pin_index][1] = UTL_CALBUS_HF | UTL_CALBUS_LF;
                query.ConnectionID[site][pin_index][1] = ++abusConnectionID;
            }
            else if ( SYS_DSP_MODE_SE_SHORTED == query.Mode )
            {
                query.ConnectionNum[site][pin_index] = 1;
                query.ConnectionPoints[site][pin_index][0] = ((instance % 2) == 0) ? (UTL_ABUS_1 | UTL_ABUS_2) : (UTL_ABUS_3 | UTL_ABUS_4);
                query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
            }
            else if (SYS_DSP_MODE_DIFF_SHORTED == query.Mode )
            {
                query.ConnectionNum[site][pin_index] = 1;
                query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_1 | UTL_ABUS_2 | UTL_ABUS_3 | UTL_ABUS_4;
                query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
            }
    		else
            {
        		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid ABUS Connect Mode Specified",  
                        NO_SITES, UTL_VOID, __FILE__, __LINE__); 
        		return;
    		}
        }
        else
    	{
        	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid ABUS Connect Path Specified",  
                        NO_SITES, UTL_VOID, __FILE__, __LINE__); 
	        return;
    	}
    }

    return;
}



////////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_SETUP
////////////////////////////////////////////////////////////////////////////////

class UTL_AWGHSB_PR_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    UTL_AWGHSB_PR_ABUS_CONNECT_SETUP (UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
            UTL_PROPERTY_STRUCT_PINML (propertyId, description)
        {}
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};

bool UTL_AWGHSB_PR_ABUS_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

    if ( (SYS_DSP_MODE_SE == setup.Mode)
         || (SYS_DSP_MODE_SE_SHORTED == setup.Mode)
         || (SYS_DSP_MODE_DIFF == setup.Mode)
         || (SYS_DSP_MODE_DIFF_SHORTED == setup.Mode) )
    {
      // valid mode for awghsb
      return true;
    }
    
    return false;
}

bool UTL_AWGHSB_PR_ABUS_CONNECT_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

    if ( (SYS_DSP_MODE_SE == setup.Mode)
         || (SYS_DSP_MODE_SE_SHORTED == setup.Mode)
         || (SYS_DSP_MODE_DIFF == setup.Mode)
         || (SYS_DSP_MODE_DIFF_SHORTED == setup.Mode) )
    {
      // valid mode for awghsb
      return true;
    }
    
    return false;
}

void UTL_AWGHSB_PR_ABUS_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    int              num_pins = pins.GetNumPins();
    utl_IPinMLIter   piter;

    SITE             site;
    int              instance  = 0;
    int              pin_index = 0;
    UINT             channel   = 0;
    UINT             slot      = 0;
    UINT             points    = 0;

    AWGHSB_CONN_TYPE connectionType = AWGHSB_CONN_NONE;
    DSP_CONNECT_MODE dspConnectMode = DSP_MODE_DIFF;

#ifdef TRACE_AWGHSB
    const char *     ctype;    // used for debug messages
#endif

    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

#ifdef TRACE_AWGHSB
    printf( "TRACE[AWGHSB] => _PR_ABUS_CONNECT_SETUP::Write");
    printf ("  %s %d pins  ", (setup.Task == UTL_ABUS_CONNECT_TASK) ? "Connect" : "Disconnect", num_pins);
    printf (" Path: 0x%x, Mode: 0x%x\n", (int)setup.Path, (int)setup.Mode);
    
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        instance = GetAwgInstance( (*piter).GetInstance(), (*piter).GetResource() );
        channel = (*piter).GetBoardChannel();
        slot = (*piter).GetBoardSlot();
        pin_index = (*piter).GetPinIndex();
        site = (*piter).GetSite();
        printf ("TRACE[AWGHSB] => ConnectionID[Site %d][%d] = %d  instance = %d, channel = %d, slot = %d\n",site, pin_index,
                setup.ConnectionID[site][pin_index], instance, channel, slot);
    }
#endif

    if ( SYS_PATH_INSTRUMENT == setup.Path )
    {
        if (setup.Task == UTL_ABUS_CONNECT_TASK)
        {
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
				instance  = GetAwgInstance( (*piter).GetInstance(), (*piter).GetResource() );
                site      = (*piter).GetSite();
                pin_index = (*piter).GetPinIndex();
                channel   = (*piter).GetBoardChannel();
                slot      = (*piter).GetBoardSlot();
                points    = setup.ConnectionPoints[site][pin_index];
                
                switch (setup.Mode)
                {
                    case SYS_DSP_MODE_SE:
                
                        if ( (instance % 2) == 0 )
                        {
                            #ifdef TRACE_AWGHSB
                            ctype          = "AWGHSB_CONN_ABUS_SE_P";
                            #endif

                            connectionType =  AWGHSB_CONN_ABUS_SE_P;
                        }
                        else 
                        {
                            #ifdef TRACE_AWGHSB
                            ctype          = "AWGHSB_CONN_ABUS_SE_N";
                            #endif

                            connectionType =  AWGHSB_CONN_ABUS_SE_N;
                        }
                        dspConnectMode = DSP_MODE_SE;
                        break;
                
                    case SYS_DSP_MODE_DIFF:

                        #ifdef TRACE_AWGHSB
                        ctype          = "AWGHSB_CONN_ABUS_DIFF";
                        #endif

                        connectionType =  AWGHSB_CONN_ABUS_DIFF;
                        dspConnectMode =  DSP_MODE_DIFF;
                        break;
                
                    case SYS_DSP_MODE_SE_SHORTED:

                        if ( (instance % 2) == 0 )
                        {
                            #ifdef TRACE_AWGHSB
                            ctype          = "AWGHSB_CONN_ABUS_SE_P_KELVIN";
                            #endif
          
                            connectionType =  AWGHSB_CONN_ABUS_SE_P_KELVIN;
                        }
                        else 
                        {
                            #ifdef TRACE_AWGHSB
                            ctype          = "AWGHSB_CONN_ABUS_SE_N_KELVIN";
                            #endif
         
                            connectionType =  AWGHSB_CONN_ABUS_SE_N_KELVIN;
                        }

                        dspConnectMode =  DSP_MODE_SE;
                        break;
                
                    case SYS_DSP_MODE_DIFF_SHORTED:

                        #ifdef TRACE_AWGHSB
                        ctype          = "AWGHSB_CONN_ABUS_DIFF_KELVIN";
                        #endif

                        connectionType =  AWGHSB_CONN_ABUS_DIFF_KELVIN;
                        dspConnectMode =  DSP_MODE_DIFF;
                        break;
                
                    default:
                        #ifdef TRACE_AWGHSB
                        ctype = " Huh???";   // if validate properly, should never happen
                        #endif
                        break;
                }

                // check if calbus is to be used
                if (points == (UTL_CALBUS_HF | UTL_CALBUS_LF))
                {
                    #ifdef TRACE_AWGHSB
                    ctype          = "AWGHSB_CONN_CAL_DIFF";
                    #endif

                    connectionType =  AWGHSB_CONN_CAL_DIFF;
                    dspConnectMode =  DSP_MODE_DIFF;
                }

                // call Connect() in legacy driver
                bool usr_coax = (CONNECT_ON == AWGHSBConnectStateUsrCoax->GetCache(instance)) ? true : false;
                bool sys_coax = (CONNECT_ON == AWGHSBConnectStateSysCoax->GetCache(instance)) ? true : false;
                bool cal_coax = (CONNECT_ON == AWGHSBConnectStateCalCoax->GetCache(instance)) ? true : false;

                if ( STISTATUS_OK == LegacyDriver->Connect(slot, channel, connectionType,
                                                           AWGHSB_RANGE_NO_CHANGE, AWGHSB_FILTER_NO_CHANGE,
                                                           false, usr_coax, sys_coax, cal_coax) )
                {

                    #ifdef TRACE_AWGHSB
                    printf("TRACE[AWGHSB] => Calling LegacyDriver->Connect(slot=%d, channel=%d, connType=%s, points=%d, RANGE_NO_CHANGE, FILTER_NO_CHANGE, user=%s, sys=%s, cal=%s)\n",
                           slot, channel, ctype, points,
                           usr_coax ? "true" : "false",
                           sys_coax ? "true" : "false",
                           cal_coax ? "true" : "false");
                    #endif
                }
                else
                {
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to Connect in legacy driver failed",  
                                    *((const utl_PinSRec*)piter), UTL_VOID, 
                                    __FILE__, __LINE__); 
                }
                
                // save to appropriate cache
                SET_CACHE_4(AWGHSBConnectStateABUS, instance, CONNECT_ON);
                SET_CACHE_4(AWGHSBConnectModeABUS,  instance, dspConnectMode);
            }
        }
        else  //UTL_ABUS_DISCONNECT_TASK
        {
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
				instance  = GetAwgInstance( (*piter).GetInstance(), (*piter).GetResource() );
                site      = (*piter).GetSite();
                pin_index = (*piter).GetPinIndex();
                channel   = (*piter).GetBoardChannel();
                slot      = (*piter).GetBoardSlot();
                points    = setup.ConnectionPoints[site][pin_index];

                LegacyDriver->Disconnect(slot, channel);

                #ifdef TRACE_AWGHSB
                printf("TRACE[AWGHSB] => Calling LegacyDriver->Disconnect(slot=%d, channel=%d)\n", slot, channel);
                #endif

                SET_CACHE_4(AWGHSBConnectStateABUS, instance, CONNECT_OFF);
				SET_CACHE_4(AWGHSBConnectModeABUS,  instance, DSP_MODE_DIFF_SHORTED);

				// The legacy disconnect messes with the static output level
                // and we need to mark it dirty, otherwise the redundancy check
                // may skip the next attempt to set it.
                SET_CACHE_DIRTY_4(AWGHSBStaticDC, instance);
            }
        }
    }
    else  // setup.Path == SYS_PATH_DUT
    {
        if (setup.Task == UTL_ABUS_CONNECT_TASK)
        {
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
				instance  = GetAwgInstance( (*piter).GetInstance(), (*piter).GetResource() );
                site      = (*piter).GetSite();
                pin_index = (*piter).GetPinIndex();
                channel   = (*piter).GetBoardChannel();
                slot      = (*piter).GetBoardSlot();
                points    = setup.ConnectionPoints[site][pin_index];

                int resourcePath = instance % 4;  // 0=AP, 1=AN, 2=BP, 3=BN

                switch (setup.Mode)
                {
                    case SYS_DSP_MODE_SE:
                
                        if ( 0 == resourcePath ) 
                        {
                            #ifdef TRACE_AWGHSB
                            ctype          = "AWGHSB_CONN_DUT_SE_P_A_ABUS_1";
                            #endif

                            connectionType =  AWGHSB_CONN_DUT_SE_P_A_ABUS_1;
                        }
                        else if ( 1 == resourcePath )
                        {
                            #ifdef TRACE_AWGHSB
                            ctype          = "AWGHSB_CONN_DUT_SE_N_A_ABUS_3";
                            #endif

                            connectionType =  AWGHSB_CONN_DUT_SE_N_A_ABUS_3;
                        }
                        else if ( 2 == resourcePath )
                        {
                            #ifdef TRACE_AWGHSB
                            ctype          = "AWGHSB_CONN_DUT_SE_P_B_ABUS_1";
                            #endif

                            connectionType =  AWGHSB_CONN_DUT_SE_P_B_ABUS_1;
                        }
                        else if ( 3 == resourcePath )
                        {
                            #ifdef TRACE_AWGHSB
                            ctype          = "AWGHSB_CONN_DUT_SE_N_B_ABUS_3";
                            #endif

                            connectionType =  AWGHSB_CONN_DUT_SE_N_B_ABUS_3;
                        }

                        dspConnectMode =  DSP_MODE_SE;
                        break;
                
                    case SYS_DSP_MODE_DIFF:

                        if ( (0 == resourcePath) || (1 == resourcePath) )
                        {
                            #ifdef TRACE_AWGHSB
                            ctype          = "AWGHSB_CONN_DUT_DIFF_A_ABUS_1_3";
                            #endif
            
                            connectionType =  AWGHSB_CONN_DUT_DIFF_A_ABUS_1_3;
                        }
                        if ( (2 == resourcePath) || (3 == resourcePath) )
                        {
                            #ifdef TRACE_AWGHSB
                            ctype          = "AWGHSB_CONN_DUT_DIFF_B_ABUS_1_3";
                            #endif
            
                            connectionType =  AWGHSB_CONN_DUT_DIFF_B_ABUS_1_3;
                        }
        
                        dspConnectMode =  DSP_MODE_DIFF;
                        break;
                
                    case SYS_DSP_MODE_SE_SHORTED:
                    
                        if ( 0 == resourcePath ) 
                        {
                            #ifdef TRACE_AWGHSB
                            ctype          = "AWGHSB_CONN_DUT_SE_P_A_ABUS_1_KELVIN";
                            #endif
            
                            connectionType =  AWGHSB_CONN_DUT_SE_P_A_ABUS_1_KELVIN;
                        }
                        else if ( 1 == resourcePath )
                        {
                            #ifdef TRACE_AWGHSB
                            ctype          = "AWGHSB_CONN_DUT_SE_N_A_ABUS_3_KELVIN";
                            #endif
            
                            connectionType =  AWGHSB_CONN_DUT_SE_N_A_ABUS_3_KELVIN;
                        }
                        else if ( 2 == resourcePath )
                        {
                            #ifdef TRACE_AWGHSB
                            ctype          = "AWGHSB_CONN_DUT_SE_P_B_ABUS_1_KELVIN";
                            #endif
            
                            connectionType =  AWGHSB_CONN_DUT_SE_P_B_ABUS_1_KELVIN;
                        }
                        else if ( 3 == resourcePath )
                        {
                            #ifdef TRACE_AWGHSB
                            ctype          = "AWGHSB_CONN_DUT_SE_N_B_ABUS_3_KELVIN";
                            #endif
            
                            connectionType =  AWGHSB_CONN_DUT_SE_N_B_ABUS_3_KELVIN;
                        }
        
                        dspConnectMode =  DSP_MODE_SE_SHORTED;
                    break;
                
                case SYS_DSP_MODE_DIFF_SHORTED:

                    if ( (0 == resourcePath) || (1 == resourcePath) )
                    {
                        #ifdef TRACE_AWGHSB
                        ctype          = "AWGHSB_CONN_DUT_DIFF_A_ABUS_1_3_KELVIN";
                        #endif
        
                        connectionType =  AWGHSB_CONN_DUT_DIFF_A_ABUS_1_3_KELVIN;
                    }
                    if ( (2 == resourcePath) || (3 == resourcePath) )
                    {
                        #ifdef TRACE_AWGHSB
                        ctype          = "AWGHSB_CONN_DUT_DIFF_B_ABUS_1_3_KELVIN";
                        #endif
        
                        connectionType =  AWGHSB_CONN_DUT_DIFF_B_ABUS_1_3_KELVIN;
                    }

                    dspConnectMode =  DSP_MODE_DIFF_SHORTED;
                    break;
                
                default:
                    #ifdef TRACE_AWGHSB
                    ctype = " Huh???";   // if validated properly, should never happen
                    #endif
                    break;
                }


                // check if calbus is to be used
                if (points == (UTL_CALBUS_HF | UTL_CALBUS_LF))
                {
                    #ifdef TRACE_AWGHSB
                    ctype          = "AWGHSB_CONN_CAL_DIFF";
                    #endif

                    connectionType =  AWGHSB_CONN_CAL_DIFF;
                    dspConnectMode =  DSP_MODE_DIFF;
                }

                bool usr_coax = (CONNECT_ON == AWGHSBConnectStateUsrCoax->GetCache(instance)) ? true : false;
                bool sys_coax = (CONNECT_ON == AWGHSBConnectStateSysCoax->GetCache(instance)) ? true : false;
                bool cal_coax = (CONNECT_ON == AWGHSBConnectStateCalCoax->GetCache(instance)) ? true : false;

                if ( STISTATUS_OK == LegacyDriver->Connect(slot, channel, connectionType,
                                                           AWGHSB_RANGE_NO_CHANGE, AWGHSB_FILTER_NO_CHANGE,
                                                           false, usr_coax, sys_coax, cal_coax) )
                {

                    #ifdef TRACE_AWGHSB
                    printf("TRACE[AWGHSB] => Calling LegacyDriver->Connect(slot=%d, channel=%d, connType=%s, points=%d ...)\n",
                           slot, channel, ctype, points);
                    #endif

                    // save to appropriate cache
					if (dspConnectMode ==  DSP_MODE_DIFF ||
                    	dspConnectMode ==  DSP_MODE_DIFF_SHORTED)
                	{
                    	SET_CACHE_2(AWGHSBConnectStateABUS, instance, CONNECT_ON);
                    	SET_CACHE_2(AWGHSBConnectModeABUS,  instance, dspConnectMode);
	                }
    	            else
        	        {
	                    AWGHSBConnectStateABUS->SetCache(instance, CONNECT_ON);
	                    AWGHSBConnectModeABUS ->SetCache(instance, dspConnectMode);
                    }
                }
                else
                {
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to Connect in legacy driver failed",  
                                    *((const utl_PinSRec*)piter), UTL_VOID, 
                                    __FILE__, __LINE__); 
                }
            }
        }
        else  //UTL_ABUS_DISCONNECT_TASK
        {
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
				instance  = GetAwgInstance( (*piter).GetInstance(), (*piter).GetResource() );
                site      = (*piter).GetSite();
                pin_index = (*piter).GetPinIndex();
                channel   = (*piter).GetBoardChannel();
                slot      = (*piter).GetBoardSlot();
                points    = setup.ConnectionPoints[site][pin_index];

                LegacyDriver->Disconnect(slot, channel);

                // save to appropriate cache
                SET_CACHE_4(AWGHSBConnectStateABUS, instance, CONNECT_OFF);

				// The legacy disconnect messes with the static output level
                // and we need to mark it dirty, otherwise the redundancy check
                // may skip the next attempt to set it.
                SET_CACHE_DIRTY_4(AWGHSBStaticDC, instance);
                #ifdef TRACE_AWGHSB
                printf("TRACE[AWGHSB] => Calling LegacyDriver->Disconnect(slot=%d, channel=%d)\n", slot, channel);
                #endif
            }
        }
    }

    DelayManager->QueueSystemDelay (1e-3);
    return;
}


//-------------------------------------------------------------------------------
//  UTL_PROPERTY_INDEXED_STRING_PM1D
//-------------------------------------------------------------------------------
class UTL_PROPERTY_INDEXED_STRING_PM1D : public UTL_PROPERTY_STRING_PM1D
{
public:  

  // constructor
  UTL_PROPERTY_INDEXED_STRING_PM1D(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_STRING_PM1D (property_id, description, maxResources, "", *indexer) {}
};

//-------------------------------------------------------------------------------
//  UTL_PROPERTY_INDEXED_BOOL_PM1D
//-------------------------------------------------------------------------------
class UTL_PROPERTY_INDEXED_BOOL_PM1D : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_PROPERTY_INDEXED_BOOL_PM1D(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources ) :
		  UTL_PROPERTY_BOOL_PM1D (property_id, description, maxResources, false, *indexer)
    {
    }
};

//-------------------------------------------------------------------------------
//  UTL_PROPERTY_INDEXED_INT_PM1D
//-------------------------------------------------------------------------------
class UTL_PROPERTY_INDEXED_INT_PM1D : public UTL_PROPERTY_INT_PM1D
{
  public:

    // constructor
    UTL_PROPERTY_INDEXED_INT_PM1D(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources ) :
		  UTL_PROPERTY_INT_PM1D (property_id, description, maxResources, -1, *indexer)
    {
    }
};

//-------------------------------------------------------------------------------
//  UTL_AWGHSB_PR_SELECTED_PATTERN_NAME
//-------------------------------------------------------------------------------
typedef UTL_PROPERTY_INDEXED_STRING_PM1D UTL_AWGHSB_PR_SELECTED_PATTERN_NAME;
static UTL_AWGHSB_PR_SELECTED_PATTERN_NAME* AWGHSBSelectedPatternName = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_DUT_IMPEDANCE
// ATOMIC PROPERTY 
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE 
//  
// DEVELOPMENT_STATUS : COMPLETE 
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_DUT_IMPEDANCE : public UTL_PROPERTY_FLOAT_PM1D
{
public:

	// constructor
	UTL_AWGHSB_PR_DUT_IMPEDANCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) 
		: UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 50.0, *indexer) 
	{
	}

	void Write (const utl_IPinML& pins, const FloatM1D &value)
	{
		utl_IPinMLIter       iter;
		utl_IRFloatM1DIter  valueIter(value, iter);
		for (iter = pins.Begin(); !iter.End(); iter++)
		{
			int instance   = GetAwgInstance( (*iter).GetInstance(), (*iter).GetResource() );
			this->SetCache(instance, *valueIter);
		}
	}

};
static UTL_AWGHSB_PR_DUT_IMPEDANCE* AWGHSBDUTImpedance = NULL;

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_INTERPOLATION_RATIO
// ATOMIC PROPERTY 
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE
//
//  
// DEVELOPMENT_STATUS : COMPLETE 
//-------------------------------------------------------------------------------
//
class UTL_AWGHSB_PR_INTERPOLATION_RATIO_SW : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
	UTL_AWGHSB_PR_INTERPOLATION_RATIO_SW(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
		 UTL_PROPERTY_UNSIGNED_PM1D(property_id, description, maxResources, 1, *indexer)
	{
	}
};
static UTL_AWGHSB_PR_INTERPOLATION_RATIO_SW* AWGHSBInterpolationRatioSW = NULL;

class UTL_AWGHSB_PR_INTERPOLATION_RATIO : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

  // constructor
  //
  UTL_AWGHSB_PR_INTERPOLATION_RATIO(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_UNSIGNED_PM1D( property_id, description, maxResources, 1, *indexer)
  { 
  }

    // Reads interpolation ratio directly from the instrument into the cache for property
    void Read(const utl_IPinML& pins, UnsignedM1D& ratio)
    {
        #ifdef TRACE_AWGHSB
            printf("TRACE[AWGHSB]=> Entering UTL_AWGHSB_PR_INTERPOLATION_RATIO::Read\n");
        #endif

        utl_IPinMLIter          iter;
        utl_IRWUnsignedM1DIter  valueIter(ratio, iter);
    
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT                slot    = (*iter).GetBoardSlot();
            UINT                channel = (*iter).GetBoardChannel();
            StiAwgHsbBoard*     board = LegacyDriver->GetBoard(slot);
            StiAwgHsbShadow*    shadow = board->GetShadowPtr();

            (*valueIter) = shadow->GetInterpolationRatio(channel) 
		? ( shadow->GetInterpolationRatio(channel) * shadow->GetDivVal(channel) ) 
		: shadow->GetDivVal(channel);

//	    printf("[%02d][%02d] InterpolationRatio: %u    HWDividerValue: %u\n", 
//		   slot, channel, shadow->GetInterpolationRatio(channel), shadow->GetDivVal(channel));
        }

        #ifdef TRACE_AWGHSB
            printf("TRACE[AWGHSB]=> Leaving UTL_AWGHSB_PR_INTERPOLATION_RATIO::Read\n");
        #endif
    }

};

static UTL_AWGHSB_PR_INTERPOLATION_RATIO *AWGHSBInterpolationRatio  = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_LOW_SAMPLING_MODE
// ATOMIC PROPERTY 
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_READ
//  
// Only valid in SWGHSB or AWGHSB baseline 3 or greater hardware.
//
// DEVELOPMENT_STATUS : COMPLETE 
//-------------------------------------------------------------------------------
//
class UTL_AWGHSB_PR_LOW_SAMPLING_MODE : public UTL_PROPERTY_BOOL_PM1D
{
public:

  // constructor
  //
  UTL_AWGHSB_PR_LOW_SAMPLING_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_BOOL_PM1D( property_id, description, maxResources, false, *indexer)
  { }

  bool Validate (const utl_IPinML& pins, const BoolM1D& value) const;

  void PrepareLowSampleClockMode(UINT slot, UINT channel, UINT instance, BOOL mode);
  void Write    (const utl_IPinML& pins, const BoolM1D& value);
};

static UTL_AWGHSB_PR_LOW_SAMPLING_MODE *AWGHSBLowSamplingMode  = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_INTERPOLATION_MODE
// ATOMIC PROPERTY 
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_READ
//  
// Only valid in SWGHSB or AWGHSB baseline 3 or greater hardware.
// 
//
// DEVELOPMENT_STATUS : COMPLETE 
//-------------------------------------------------------------------------------
//
class UTL_AWGHSB_PR_INTERPOLATION_MODE : public UTL_PROPERTY_BOOL_PM1D
{
public:

  // constructor
  //
  UTL_AWGHSB_PR_INTERPOLATION_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_BOOL_PM1D( property_id, description, maxResources, false, *indexer)
  { }

  bool Validate (const utl_IPinML& pins, const BoolM1D& value) const;

  void PrepareInterpolationMode( UINT slot, UINT channel, UINT instance, BOOL mode);
  void Write    (const utl_IPinML& pins, const BoolM1D& value);
};

static UTL_AWGHSB_PR_INTERPOLATION_MODE *AWGHSBInterpolationMode  = NULL;

bool UTL_AWGHSB_PR_INTERPOLATION_MODE::Validate(const utl_IPinML& pins, const BoolM1D& value) const
{
    #ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => Entering UTL_AWGHSB_PR_INTERPOLATION_MODE::Validate()\n");
    #endif

    return true;
}


void UTL_AWGHSB_PR_INTERPOLATION_MODE::PrepareInterpolationMode (UINT slot, UINT channel, UINT instance, BOOL mode)
{
    // set extended clock mode
    if (mode)
    {
        LegacyDriver->EnableExtendedMode(slot, channel);

	// Disable LowSamplingMode; 
	SET_CACHE_4(AWGHSBLowSamplingMode, instance, false);

        #ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => calling LegacyDriver->EnableExtendedMode(slot=%d, channel=%d)\n",  slot, channel);
        #endif
    }
    else
    {
        LegacyDriver->DisableExtendedMode(slot, channel);

        #ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => calling LegacyDriver->DisableExtendedMode(slot=%d, channel=%d)\n",  slot, channel);
        #endif
    }

    // set cache for Interpolation Mode
    SET_CACHE_4(AWGHSBInterpolationMode, instance,  mode);
}

void UTL_AWGHSB_PR_INTERPOLATION_MODE::Write (const utl_IPinML& pins, const BoolM1D& value)
{
    #ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => Entering UTL_AWGHSB_PR_INTERPOLATION_MODE::Write()\n"); 
    #endif

    utl_IPinMLIter ipin; // Only program each instance once: pins.Begin(Remove) == Remove redundant instances
    utl_IRBoolM1DIter valIter(value, ipin);
    for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++) {
		UINT instance   		= GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
		UINT slot               = (*ipin).GetBoardSlot();
		UINT channel            = (*ipin).GetBoardChannel();

		// prepare hardware
		PrepareInterpolationMode(slot, channel, instance, *valIter);

        #ifdef TRACE_AWGHSB
            printf("TRACE[AWGHSB] ==> Setting slot[%u] channel[%u] InterpolationMode %s\n", 
                   slot, channel, this->GetCache(instance) ? "ON" : "OFF"); 
        #endif
    }

    #ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => Leaving UTL_AWGHSB_PR_INTERPOLATION_MODE::Write()\n"); 
    #endif

}

//-------------------------------------------------------------------------------------------------------------------------- 
// UTL_AWGHSB_PR_DIVIDER_VALUE 
// ATOMIC PROPERTY 
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE 
//  
// Divider value is only used in GDT Panel for display purpose only
// 
// DEVELOPMENT_STATUS : COMPLETE 
//-------------------------------------------------------------------------------------------------------------------------- 
class UTL_AWGHSB_PR_DIVIDER_VALUE : public UTL_PROPERTY_UNSIGNED_PM1D 
{ 
public: 
 
    // Constructor 
    UTL_AWGHSB_PR_DIVIDER_VALUE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_UNSIGNED_PM1D (id, description, maxResources, 1, *indexer)
    { 
    } 
 
    // Reads divider value directly from the instrument into the cache for property 
    void Read(const utl_IPinML& pins, UnsignedM1D& dividerValue) 
    { 
        #ifdef TRACE_AWGHSB
            printf("TRACE[AWGHSB] => Entering UTL_AWGHSB_PR_DIVIDER_VALUE::Read\n"); 
        #endif 
 
        utl_IPinMLIter          iter; 
        utl_IRWUnsignedM1DIter  valueIter(dividerValue, iter); 
     
        for (iter = pins.Begin(); !iter.End(); iter++) 
        { 
            UINT                slot    = (*iter).GetBoardSlot(); 
            UINT                channel = (*iter).GetBoardChannel(); 
            StiAwgHsbBoard*     board = LegacyDriver->GetBoard(slot); 
            StiAwgHsbShadow*    shadow = board->GetShadowPtr(); 
 
            (*valueIter) = shadow->GetDivVal(channel); 
        } 
 
        #ifdef TRACE_AWGHSB
            printf("TRACE[AWGHSB] => Leaving UTL_AWGHSB_PR_DIVIDER_VALUE::Read\n"); 
        #endif 
    } 
}; 
 
static UTL_AWGHSB_PR_DIVIDER_VALUE* AWGHSBDividerValue = NULL; 


//--------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHSB_PR_VCO_DIVIDER_VALUE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Divider value is only used for determining necessary settling time; no user API
// This property updated in Prepare()
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_AWGHSB_PR_VCO_DIVIDER_VALUE : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

    // Constructor
    UTL_AWGHSB_PR_VCO_DIVIDER_VALUE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_UNSIGNED_PM1D (id, description, maxResources, 0, *indexer)
    {
    }
};

static UTL_AWGHSB_PR_VCO_DIVIDER_VALUE* AWGHSBVcoDividerValue = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_FILTER
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_FILTER : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE>
{
public:

  // constructor
  UTL_AWGHSB_PR_FILTER(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE> (property_id, description, maxResources, DSP_FILTER_BYPASS, *indexer)
  {
    // add valid filters: _BYPASS and _LOW_PASS for AWGHSB
    AddConstraint(DSP_FILTER_BYPASS);
    AddConstraint(DSP_FILTER_LOW_PASS);
  }
};


static UTL_AWGHSB_PR_FILTER* AWGHSBFilterType = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_FILTER_FREQUENCY   
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  UTL_AWGHSB_PR_FILTER_FREQUENCY(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0, *indexer)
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

static UTL_AWGHSB_PR_FILTER_FREQUENCY* AWGHSBFilterFrequency = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_FUNCTION
//-------------------------------------------------------------------------------
typedef UTL_PROPERTY_ENUM_PM1D<DSP_FUNCTION> UTL_AWGHSB_PR_FUNCTION;
static UTL_AWGHSB_PR_FUNCTION* AWGHSBFunction = NULL;




bool UTL_AWGHSB_PR_LOW_SAMPLING_MODE::Validate(const utl_IPinML& pins, const BoolM1D& value) const
{
    #ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => Entering UTL_AWGHSB_PR_LOW_SAMPLING_MODE::Validate()\n");
    #endif

    #ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => Leaving ng UTL_AWGHSB_PR_LOW_SAMPLING_MODE::Validate()\n"); 
    #endif

    return true;
}

void UTL_AWGHSB_PR_LOW_SAMPLING_MODE::PrepareLowSampleClockMode (UINT slot, UINT channel, UINT instance, BOOL mode)
{
    // set sample clock mode
    if ( mode )
    {
        LegacyDriver->EnablePointClockDivider(slot, channel);

		// Disable Interpolation mode (extended mode)
		SET_CACHE_4(AWGHSBInterpolationMode, instance, false);
	    
        #ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => calling LegacyDriver->EnablePointclockDivider(slot=%d, channel=%d)\n",  slot, channel);
        #endif
        
    }
    else
    {
        LegacyDriver->DisablePointClockDivider(slot, channel);

        #ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => calling LegacyDriver->DisablePointclockDivider(slot=%d, channel=%d)\n",  slot, channel);
        #endif
    }

    SET_CACHE_4(AWGHSBLowSamplingMode, instance,  mode);
}

void UTL_AWGHSB_PR_LOW_SAMPLING_MODE::Write (const utl_IPinML& pins, const BoolM1D& value)
{
    #ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => Entering UTL_AWGHSB_PR_LOW_SAMPLING_MODE::Write()\n"); 
    #endif

    utl_IPinMLIter ipin; // Only program each instance once: pins.Begin(Remove) == Remove redundant instances
    utl_IRBoolM1DIter valIter(value, ipin);
    for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++) {
		UINT instance   		= GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
		UINT slot               = (*ipin).GetBoardSlot();
		UINT channel            = (*ipin).GetBoardChannel();

		PrepareLowSampleClockMode ( slot, channel, instance, *valIter);

        #ifdef TRACE_AWGHSB
            printf("TRACE[AWGHSB] ==> Setting slot[%u] channel[%u] LowSamplingMode %s\n", 
                   slot, channel, this->GetCache(instance) ? "ON" : "OFF"); 
        #endif
    }

    #ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => Leaving UTL_AWGHSB_PR_LOW_SAMPLING_MODE::Write()\n"); 
    #endif

}



//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_CARRIER
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_CARRIER : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  UTL_AWGHSB_PR_CARRIER(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0, *indexer)
  {}
  
  // get constraints
  void GetConstraints(double& mini, double& maxi) const {
    // set constraints:  not useful at more than half the sample rate
    mini = 1;
    maxi = 125.0e6;
  }
};

static UTL_AWGHSB_PR_CARRIER* AWGHSBCarrierFrequency = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_OFFSET_MODE
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_OFFSET_MODE : public UTL_PROPERTY_ENUM_PM1D<DSP_OFFSET_MODE>
{
  public:
    UTL_AWGHSB_PR_OFFSET_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<DSP_OFFSET_MODE> (property_id, description, maxResources, DSP_OFFSET_GROUND, *indexer) {
      // add valid offset modes: ground and internal
      AddConstraint(DSP_OFFSET_GROUND);
      AddConstraint(DSP_OFFSET_DUT);
      AddConstraint(DSP_OFFSET_INTERNAL);
    }
};
static UTL_AWGHSB_PR_OFFSET_MODE* AWGHSBOffsetMode = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_OFFSET
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_OFFSET : public AWGHSB_PR_FLOAT_SKIP_VOID_PM1D
{
public:
  UTL_AWGHSB_PR_OFFSET(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    AWGHSB_PR_FLOAT_SKIP_VOID_PM1D(property_id, description, maxResources, -AWGHSB_MAX_COMMON_MODE_OFFSET, AWGHSB_MAX_COMMON_MODE_OFFSET, 0.0, *indexer) {
  }
  
  void GetConstraints(const utl_IPinML &pins, FloatM1D &min, FloatM1D &max) const;

  void Write    (const utl_IPinML& pins, const FloatM1D& value)
  {
      bool const isCompatible(UTLRuntimeSupport::GetCompatibilityLevel() > 1);
      LTXC::Cosmos::BitMask processedInstances;
      utl_IPinMLIter      ipin;
      utl_IRFloatM1DIter offsetIter(value, ipin);
      for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
          float const offset(*offsetIter);
          if (isCompatible && offset == skipVoidValue)
              continue; // skip unset offset (due to not selected waveform modulation and tone)
		  UINT slot     = (*ipin).GetBoardSlot();
		  UINT channel  = (*ipin).GetBoardChannel();
		  UINT instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
     		  if (processedInstances[instance]) continue;
#ifdef TRACE_AWGHSB
std::cout<<" "<<__FILE__<<":"<<__LINE__<<":instance,"<<instance<<", slot,"<<slot<<", channel,"<<channel<<", name,"<<UTL_GetPinName(*ipin)<<", offset,"<<offset<<std::endl;
#endif
     		  
          processedInstances += instance;
		  
		  SITE site     = (*ipin).GetSite();
		  UINT pinIndex = (*ipin).GetPinIndex();
		  WriteOffsetDac(slot, channel, instance, AWGHSBOffsetMode->GetCache(instance), offset);
      }
  }

  void WriteOffsetDac (UINT slot, UINT channel, UINT instance, UTL::DSP_OFFSET_MODE offsetMode, float offset)
  {
    AWGHSB_OFFSET_TYPE offsetType = AWGHSB_OFFSET_NONE;

    switch (offsetMode)
    {
        case DSP_OFFSET_GROUND:
            offsetType = AWGHSB_OFFSET_GND;

            #ifdef TRACE_AWGHSB
            printf("TRACE[AWGHSB] => Calling LegacyDriver->SetOffsetReference(slot=%d, channel=%d, OFFSET_GND, offset=%f)\n",
                   slot, channel, offset);
            #endif

            break;

        case DSP_OFFSET_INTERNAL:
            offsetType = AWGHSB_OFFSET_DAC;

            #ifdef TRACE_AWGHSB
            printf("TRACE[AWGHSB] => Calling LegacyDriver->SetOffsetReference(slot=%d, channel=%d, OFFSET_DAC, offset=%f)\n",
                   slot, channel, offset);
            #endif

            break;

        case DSP_OFFSET_DUT:
            if ( (0 == (instance % 4)) || (1 == (instance % 4)) ) 
            {
                offsetType = AWGHSB_OFFSET_DUT_A;

                #ifdef TRACE_AWGHSB
                printf("TRACE[AWGHSB] => Calling LegacyDriver->SetOffsetReference(slot=%d, channel=%d, OFFSET_DUT_A, offset=%f)\n",
                       slot, channel, offset);
                #endif
            }
            else
            {
                offsetType = AWGHSB_OFFSET_DUT_B;

                #ifdef TRACE_AWGHSB
                printf("TRACE[AWGHSB] => Calling LegacyDriver->SetOffsetReference(slot=%d, channel=%d, OFFSET_DUT_B, offset=%f)\n",
                       slot, channel, offset);
                #endif
            }
            break;
    }
              
	// figure out a scale factor to account for the dut impedance and the fact that the 
    // legacy driver always does *2 assuming it's a 50 Ohm load.
    double dut_impedance = AWGHSBDUTImpedance->GetCache(instance);
    double scale_factor = (dut_impedance > 0) ? 
      	(AWGHSB_INTERNAL_IMPEDANCE/dut_impedance + 1) / 2: 0.5;
    
    // set offset reference
    if ( STISTATUS_OK == LegacyDriver->SetOffsetReference (slot, 
                                                           channel, 
                                                           offsetType,   //ground, dut, internal dac
                                                           offset * scale_factor) )    // offset value
    {
        SET_CACHE_4(AWGHSBOffsetMode, instance, offsetMode);
        SET_CACHE_4(this,             instance, offset);
    }
    else
    {
        UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetOffsetReference in legacy driver failed",  
                        NO_SITES,  UTL_VOID, 
                        __FILE__, __LINE__); 
    }
  }
};
static UTL_AWGHSB_PR_OFFSET* AWGHSBOffset = NULL;

//-------------------------------------------------------------------------------
//  UTL_AWGHSB_PR_STATUS
//-------------------------------------------------------------------------------

class UTL_AWGHSB_PR_STATUS : public UTL_PROPERTY_STRING_PM1D
{
public:    

    // Constructor
    UTL_AWGHSB_PR_STATUS(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_STRING_PM1D(id, description, maxResources, "Idle") 
    {
    }

    // Reads channel status for passed pins
    void Read(const utl_IPinML& pins, StringM1D& statusVal)
    {
        utl_IPinMLIter      iter;
        for (iter = pins.Begin() ; !iter.End() ; iter++)
        {
			int     pinIndex = (*iter).GetPinIndex();
			SITE    site 	 = (*iter).GetSite();
			UINT 	slot 	 = (*iter).GetBoardSlot();
			UINT 	channel  = (*iter).GetBoardChannel();

			StiAwgHsbBoard*  board  = LegacyDriver->GetBoard (slot);
			StiAwgHsbShadow* shadow = board->GetShadowPtr();

			int	status = shadow->GetChannel( channel ).state;
			switch( status )
			{
				case 0 :
					statusVal[ site ][ pinIndex ]  = "  IDLE";
					break;
				case 1 :
					statusVal[ site ][ pinIndex ]  = "  INIT";
					break;
				case 2 :
					statusVal[ site ][ pinIndex ]  = "  LOAD";
					break;
				case 3 :
					statusVal[ site ][ pinIndex ]  = "  FETCH";
					break;
				case 4 :
					statusVal[ site ][ pinIndex ]  = "  WAIT";
					break;
				case 5 :
					statusVal[ site ][ pinIndex ]  = "  ARMED";
					break;
				case 6 :
					statusVal[ site ][ pinIndex ]  = "  RUNNING";
					break;
				case 7 :
					statusVal[ site ][ pinIndex ]  = "  UNKNOWN";
					break;
				default:
					statusVal[ site ][ pinIndex ]  = "  ** ERROR";
					break;
			}
        }
    }
};

static UTL_AWGHSB_PR_STATUS* AWGHSBStatus = NULL;

class UTL_AWGHSB_PR_INT_STATUS : public UTL_PROPERTY_INT_PM1D
{
public:

    // Constructor
        UTL_AWGHSB_PR_INT_STATUS(UTL_PROPERTY_DESCRIPTION description, int maxResources) :
        UTL_PROPERTY_INT_PM1D(0, description, maxResources, 0)
    {
    }

};

static UTL_AWGHSB_PR_INT_STATUS*  AWGHSBintStatus = NULL;

void UTL_AWGHSB_PR_OFFSET::GetConstraints(const utl_IPinML &pins, FloatM1D &minM1D, FloatM1D &maxM1D) const
{
      utl_IPinMLIter      piter;
      utl_IRWFloatM1DIter mniter (minM1D, piter);
      utl_IRWFloatM1DIter mxiter (maxM1D, piter);
      for (piter = pins.Begin(); !piter.End(); piter++)
      {
		  int instance   = GetAwgInstance( (*piter).GetInstance(), (*piter).GetResource() );
      	  double dut_impedance = AWGHSBDUTImpedance->GetCache(instance);
          if (dut_impedance > 0)
          {
              double max_offset = AWGHSB_MAX_COMMON_MODE_OFFSET * dut_impedance /
              					(AWGHSB_INTERNAL_IMPEDANCE + dut_impedance);

              *mniter = -max_offset;
              *mxiter = max_offset;
          }
          else
          {
              *mniter = _min;
              *mxiter = _max;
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
// UTL_AWGHSB_PR_POINTS
//-------------------------------------------------------------------------------
//
class UTL_AWGHSB_PR_POINTS : public UTL_PROPERTY_UNSIGNED_PM1D
{
  unsigned int minPoints;
  unsigned int maxPoints;

public:

  // constructor
  UTL_AWGHSB_PR_POINTS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxResources, 1)
  {
  }
  
  // get constraints
  //
  void GetConstraints(unsigned int& mini, unsigned int& maxi) const
  {
    // set constraints: 1 to max   kjin: max will depends on other settings .....
    //
    mini = 1;
    maxi = 16777216;
  }
};

static UTL_AWGHSB_PR_POINTS* AWGHSBPoints = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_Q_INVERSION
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_Q_INVERSION : public UTL_PROPERTY_ENUM_PM1D<DSP_Q_INVERSION>
{
  public:

    // constructor
    UTL_AWGHSB_PR_Q_INVERSION(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<DSP_Q_INVERSION> (property_id, description, maxResources, DSP_Q_NORMAL, *indexer)
    {
      // add valid offset modes: ground and internal
      AddConstraint(DSP_Q_NORMAL);
      AddConstraint(DSP_Q_INVERTED);
    }
};

static UTL_AWGHSB_PR_Q_INVERSION* AWGHSBQInversion = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_RANGE
//-------------------------------------------------------------------------------
//
class UTL_AWGHSB_PR_RANGE : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_AWGHSB_PR_RANGE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 1.0, *indexer)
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
	  {
#if 0
          GetConstraints ((*piter).GetInstance(), (*piter).GetPinTypeID(),
          	*mniter, *mxiter, ptmin, ptmax, diff_mode);
#else
		  int instance   = GetAwgInstance( (*piter).GetInstance(), (*piter).GetResource() );
          GetConstraints (instance, (*piter).GetPinTypeID(),
          	*mniter, *mxiter, ptmin, ptmax, diff_mode);
#endif
	  }
  }

  void GetConstraints (int hw_type, double& min, double& max) const 
  {
      min = 0; 
      max = AWGHSB_MAX_OUTPUT_VOLTAGE*2; // to account for diff mode
  }

  bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;
  bool Validate (int hw_type, const FloatM& value) const
  {return UTL_PROPERTY_FLOAT_PM1D::Validate (hw_type, value);}
};

static UTL_AWGHSB_PR_RANGE* AWGHSBRange = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_ADJUSTED_RANGE
//-------------------------------------------------------------------------------
//
class UTL_AWGHSB_PR_ADJUSTED_RANGE : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_AWGHSB_PR_ADJUSTED_RANGE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 1.0)
    {
    }
  
  void GetConstraints (int hw_type, double& min, double& max) const 
  {
      min = 0; 
      max = AWGHSB_MAX_OUTPUT_VOLTAGE*2; // to account for diff mode
  }

  bool Validate (int hw_type, const FloatM& value) const
  {return UTL_PROPERTY_FLOAT_PM1D::Validate (hw_type, value);}
};

static UTL_AWGHSB_PR_ADJUSTED_RANGE* AWGHSBAdjustedRange = NULL;
//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_RESOLUTION
//-------------------------------------------------------------------------------
typedef UTL_PROPERTY_ENUM_PM1D<DSP_RESOLUTION> UTL_AWGHSB_PR_RESOLUTION;
static UTL_AWGHSB_PR_RESOLUTION* AWGHSBResolution = NULL;

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_UPCONVERSION_STATUS
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_UPCONVERSION_STATUS : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_AWGHSB_PR_UPCONVERSION_STATUS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources ) :
		  UTL_PROPERTY_BOOL_PM1D (property_id, description, maxResources, false, *indexer)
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
			int 	instance  = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
			SITE	site      = (*ipin).GetSite();

            *enabled = this->GetCache(instance);               // marker state
        }
    }

};
static UTL_AWGHSB_PR_UPCONVERSION_STATUS* AWGHSBUpConversionStatus = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_CLOCK_FREQUENCY
//-------------------------------------------------------------------------------
class  UTL_AWGHSB_PR_CLOCK_FREQUENCY;
static UTL_AWGHSB_PR_CLOCK_FREQUENCY* AWGHSBClockFrequency = NULL;

class UTL_AWGHSB_PR_CLOCK_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_AWGHSB_PR_CLOCK_FREQUENCY(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 100.0e6, *indexer)
    {
    }
};

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_SAMPLE_RATE
//-------------------------------------------------------------------------------
class  UTL_AWGHSB_PR_SAMPLE_RATE;
static UTL_AWGHSB_PR_SAMPLE_RATE* AWGHSBSampleRate = NULL;

class UTL_AWGHSB_PR_SAMPLE_RATE : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_AWGHSB_PR_SAMPLE_RATE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 100.0e6, *indexer)
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const
    {
      // set constraints:
      // kjin - should be cut to half if complex waveform is chosen 
      //      - probably considered in 'prepare', but just make sure
      // Range:1144.41Hz to 250MHz
      mini = 1144.41;
      maxi = 250e6;
    }

    void PrepareSampleRate(UINT slot, UINT instance, double sampleRate, bool isComplex)
    {
	// determine clock source
	AWGHSB_CLKSEL clockSelect = AWGHSB_CLKSEL_DDS;
	
#ifdef TRACE_AWGHSB
	printf("TRACE[AWGHSB] => calling LegacyDriver->SetSampleRate(slot=%d, sampleRate=%f, isComplex=%s)\n",
	       slot, sampleRate, isComplex?"true":"false");
#endif
	if ( STISTATUS_OK == LegacyDriver->SetSampleRate(slot, 
							 clockSelect, 
							 sampleRate, 
							 isComplex) )
	{
	    SET_CACHE_8(AWGHSBSampleRate,         instance, sampleRate);
	    SET_CACHE_4(AWGHSBUpConversionStatus, instance, isComplex);
	}
    }

    void Write (const utl_IPinML& pins, const FloatM1D &value)
    {
      utl_IPinMLIter ipin; // Only program each instance once: pins.Begin(Remove) == Remove redundant instances
      utl_IRFloatM1DIter iSampleRate(value, ipin);
      for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++) {

	    int hwType = (*ipin).GetHardwareType();

	    // set sample rate iff awghsb/swghsb
	    if ( (hwType == AWGHSBDriver->HWTypeAWGHSB)
		 || (hwType == AWGHSBDriver->HWTypeAWGHSB_BL2)
		 || (hwType == AWGHSBDriver->HWTypeAWGHSB_BL3)
		 || (hwType == AWGHSBDriver->HWTypeSWGHSB) )
	    {
		UINT  slot     = (*ipin).GetBoardSlot();
		UINT instance  = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );

		// get the complex mode from cache
		BoolM complexModeM = AWGHSBUpConversionStatus->GetCache(instance);
		utl_IRBoolMIter iComplexMode(complexModeM, ipin);

		if ( !AWGHSBSampleRate->IsRedundant( instance, *iSampleRate ) )
		{
		    PrepareSampleRate(slot, instance, *iSampleRate, *iComplexMode);

		    // update other sample related cache
		    StiAwgHsbBoard*  board  = LegacyDriver->GetBoard (slot);
		    StiAwgHsbShadow* shadow = board->GetShadowPtr();

		    double clkRate  = shadow->GetClockFreq();
		    SET_CACHE_4(AWGHSBClockFrequency, instance, clkRate);

		    //  post delay for PLL VcoDivider to settle
		    unsigned int vcoDivider = shadow->GetVcoDivider();
		    if ( !AWGHSBVcoDividerValue->IsRedundant(instance, vcoDivider) )
		    {
                double delay = VcoDividerDelay(vcoDivider, AWGHSBVcoDividerValue->GetCache(instance));
                DelayManager->QueueSystemDelay(delay);
                SET_CACHE_8(AWGHSBVcoDividerValue, instance, vcoDivider);
		    }
		    else
		    {
                DelayManager->QueueSystemDelay   (1.0e-3);
		    }
		}         
		 
		 
	    }
	}
    }
    
  private:
    double VcoDividerDelay(unsigned int vcoDivider, unsigned int previousVcoDivider)
    {   // call this routine only if VCO divider needs to change 
        if (previousVcoDivider==0) 
            return 20.0e-3; // first time run through after onload
        else if ((vcoDivider==4) || (previousVcoDivider==4))  
            return 8.0e-3; // longest settling of ~6.5ms going to/from vco div 4 (92MHz Fs)  
        else
            return 4.0e-3; 
           
    }
};


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_SEQUENCER_FLAG_[1..8]_VALUE
//-------------------------------------------------------------------------------
typedef UTL_PROPERTY_INDEXED_BOOL_PM1D UTL_AWGHSB_PR_SEQUENCER_FLAG_X_VALUE;

static UTL_AWGHSB_PR_SEQUENCER_FLAG_X_VALUE* AWGHSBSequencerFlag1 = NULL;
static UTL_AWGHSB_PR_SEQUENCER_FLAG_X_VALUE* AWGHSBSequencerFlag2 = NULL;
static UTL_AWGHSB_PR_SEQUENCER_FLAG_X_VALUE* AWGHSBSequencerFlag3 = NULL;
static UTL_AWGHSB_PR_SEQUENCER_FLAG_X_VALUE* AWGHSBSequencerFlag4 = NULL;
static UTL_AWGHSB_PR_SEQUENCER_FLAG_X_VALUE* AWGHSBSequencerFlag5 = NULL;
static UTL_AWGHSB_PR_SEQUENCER_FLAG_X_VALUE* AWGHSBSequencerFlag6 = NULL;
static UTL_AWGHSB_PR_SEQUENCER_FLAG_X_VALUE* AWGHSBSequencerFlag7 = NULL;
static UTL_AWGHSB_PR_SEQUENCER_FLAG_X_VALUE* AWGHSBSequencerFlag8 = NULL;

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_SEQUENCER_FLAG_VALUE
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_SEQUENCER_FLAG_VALUE: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    UTL_AWGHSB_PR_SEQUENCER_FLAG_VALUE (UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
        UTL_PROPERTY_STRUCT_PINML(propertyId, description)
        {}
    
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value); 
};

void UTL_AWGHSB_PR_SEQUENCER_FLAG_VALUE::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
    {
    // get reference to struct
    const UTL_DSP_READ_SEQ_FLAG_STRUCT& st = (const UTL_DSP_READ_SEQ_FLAG_STRUCT&) value;
    
    // loop pins
    utl_IPinMLIter ipin;
    for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
        {
        SITE    site     = (*ipin).GetSite();
        UINT    pin      = (*ipin).GetPinIndex();
		UINT 	instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
        USHORT  flagData;
        
        if (st.Task == UTL_DSP_READ_FLAG_TASK)
            {
            if (STISTATUS_OK == LegacyDriver->ReadSequencerFlag((*ipin).GetBoardSlot(), 
                                                                (*ipin).GetBoardChannel(),
                                                                &flagData))
                {  
                USHORT mask = 1 << ((st.Flags)[site][pin]);
                BOOL   flag = (mask & flagData) ? true : false;
                
                (st.ReturnValue)[site][pin] = flag;
                }
            
            // set cache with returned data
            for (int idx=0; idx<8; idx++)
                {
                USHORT mask = 1 << idx;
                BOOL   flag = (mask & flagData) ? true : false;
                
                switch (idx)
                    {
                    case 0: SET_CACHE_4(AWGHSBSequencerFlag1, instance, flag); break;
                    case 1: SET_CACHE_4(AWGHSBSequencerFlag2, instance, flag); break;
                    case 2: SET_CACHE_4(AWGHSBSequencerFlag3, instance, flag); break;
                    case 3: SET_CACHE_4(AWGHSBSequencerFlag4, instance, flag); break;
                    case 4: SET_CACHE_4(AWGHSBSequencerFlag5, instance, flag); break;
                    case 5: SET_CACHE_4(AWGHSBSequencerFlag6, instance, flag); break;
                    case 6: SET_CACHE_4(AWGHSBSequencerFlag7, instance, flag); break;
                    case 7: SET_CACHE_4(AWGHSBSequencerFlag8, instance, flag); break;
                    }
                }
            }
        else if (st.Task == UTL_DSP_READ_TIMEOUT_TASK)
            {
            DSPSequencerFlagS flag_s = st.Flag;
            switch (flag_s)
                {
                case DSP_SEQUENCER_FLAG_1:
                    (st.ReturnValue)[site][pin] = AWGHSBSequencerFlag1->GetCache(instance);
                    break;
                case DSP_SEQUENCER_FLAG_2:
                    (st.ReturnValue)[site][pin] = AWGHSBSequencerFlag2->GetCache(instance);
                    break;
                case DSP_SEQUENCER_FLAG_3:
                    (st.ReturnValue)[site][pin] = AWGHSBSequencerFlag3->GetCache(instance);
                    break;
                case DSP_SEQUENCER_FLAG_4:
                    (st.ReturnValue)[site][pin] = AWGHSBSequencerFlag4->GetCache(instance);
                    break;
                case DSP_SEQUENCER_FLAG_5:
                    (st.ReturnValue)[site][pin] = AWGHSBSequencerFlag5->GetCache(instance);
                    break;
                case DSP_SEQUENCER_FLAG_6:
                    (st.ReturnValue)[site][pin] = AWGHSBSequencerFlag6->GetCache(instance);
                    break;
                case DSP_SEQUENCER_FLAG_7:
                    (st.ReturnValue)[site][pin] = AWGHSBSequencerFlag7->GetCache(instance);
                    break;
                case DSP_SEQUENCER_FLAG_8:
                    (st.ReturnValue)[site][pin] = AWGHSBSequencerFlag8->GetCache(instance);
                    break;
                }
            }

        else  
            {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Read Sequencer Task", 
			    UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), 
			    __FILE__, __LINE__);
            }
        }
    }


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_SEQUENCER_FLAGS_VALUE
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_SEQUENCER_FLAGS_VALUE : public UTL_PROPERTY_UNSIGNED_PM1D
{
  public:

    // constructor
    UTL_AWGHSB_PR_SEQUENCER_FLAGS_VALUE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxResources, 0)
    {
    }

    // Read
    void Read(const utl_IPinML& pins, UnsignedM1D& returnValue)
    {
        // loop pins
        utl_IPinMLIter ipin;
        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
        {
            SITE    site     = (*ipin).GetSite();
            UINT    pin      = (*ipin).GetPinIndex();
			UINT 	instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
            USHORT  flagData;

            if (STISTATUS_OK == LegacyDriver->ReadSequencerFlag((*ipin).GetBoardSlot(), 
                                                                (*ipin).GetBoardChannel(),
                                                                &flagData))
            {  
                returnValue[site][pin] = flagData;
            }

            // set cache with returned data
            for (int idx=0; idx<8; idx++)
            {
                USHORT mask = 1 << idx;
                BOOL   flag = (mask & flagData) ? true : false;
                switch (idx)
                {
                    case 0: SET_CACHE_4(AWGHSBSequencerFlag1, instance, flag); break;
                    case 1: SET_CACHE_4(AWGHSBSequencerFlag2, instance, flag); break;
                    case 2: SET_CACHE_4(AWGHSBSequencerFlag3, instance, flag); break;
                    case 3: SET_CACHE_4(AWGHSBSequencerFlag4, instance, flag); break;
                    case 4: SET_CACHE_4(AWGHSBSequencerFlag5, instance, flag); break;
                    case 5: SET_CACHE_4(AWGHSBSequencerFlag6, instance, flag); break;
                    case 6: SET_CACHE_4(AWGHSBSequencerFlag7, instance, flag); break;
                    case 7: SET_CACHE_4(AWGHSBSequencerFlag8, instance, flag); break;
                }
            }
        }
    }
};



//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_SEQUENCER_JUMP
//-------------------------------------------------------------------------------

class UTL_AWGHSB_PR_SEQUENCER_JUMP : public UTL_PROPERTY_STRING_PM1D
{
public:  

  // constructor
  UTL_AWGHSB_PR_SEQUENCER_JUMP(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_STRING_PM1D (property_id, description, maxResources, "") {}

  bool Validate (const utl_IPinML& pins, const StringM1D& value) const;

  bool Validate (int hw_type, const int pinIndex, StringM1D& value ) const;

  void Write    (const utl_IPinML& pins, const StringM1D& value);
};

bool UTL_AWGHSB_PR_SEQUENCER_JUMP::Validate (const utl_IPinML& pins, const StringM1D& value) const
{
  bool isValid = false;
    
  // get waveform manager instance
  UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
  if (!waveform_manager)
    return false;
  
#ifdef TRACE_AWGHSB
  printf("TRACE[AWGHSB] => PR_SEQUENCER_JUMP::Validate(pins)\n");
#endif

  utl_IPinMLIter ipin;
  for (ipin = pins.Begin(); !ipin.End(); ipin++)
    {
      // get pin info
      SITE site     = (*ipin).GetSite();
      UINT pin      = (*ipin).GetPinIndex();
      
      // get first selected sequence, if any
      UTL_CONST_SEQUENCE_ITERATOR iSeq;
      UTL_DSP_SEQUENCE* sequence = dynamic_cast<UTL_DSP_SEQUENCE*>(waveform_manager->GetFirstSelectedSequence(iSeq));
      if  ( sequence ) 
        {
          // get the total number of wavelets in the sequence
          int              waveletCount = sequence->GetWaveletCount();
          
          // loop thru wavelets and add'em
          for (int idx = 0; idx < waveletCount; idx++)
            {
              UTL_DSP_WAVELET*  waveletPtr  = dynamic_cast<UTL_DSP_WAVELET*> (sequence->GetWavelet(idx));
              DSPSequenceSetupStruct waveletSetup = waveletPtr->GetSettings();
              
              if (strcmp((const char*)waveletSetup.WaveletName[site], (const char *)value[site][pin]) == 0)
                {
                  isValid = true;
                  break;
                }
            }
          
          if ( !isValid )
            {
              UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                              "Jump Label does not exist",
                              *AWGHSBPropertyManager->GetCurrentPins(), site,
                              "Property", this->GetName(),
                              "Jump Label", StringS(value[site][pin]),
                              __FILE__, __LINE__);
            }
        }
      else
        {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                          "A sequence must be prepared prior to setting the jump label",
                          site, StringS(value[site][pin]),
                          __FILE__, __LINE__);
        }
    }
  return isValid;
}

void UTL_AWGHSB_PR_SEQUENCER_JUMP::Write (const utl_IPinML& pins, const StringM1D& value)
{
  // loop pins
  //
  utl_IPinMLIter ipin;
  for (ipin = pins.Begin(); !ipin.End(); ipin++)
    {
      UINT slot    = (*ipin).GetBoardSlot();
      UINT channel = (*ipin).GetBoardChannel();
      SITE site    = (*ipin).GetSite();
      UINT pin     = (*ipin).GetPinIndex();
      
      if ( STISTATUS_OK == LegacyDriver->SetSequencerJumpAddress(slot, 
                                                                 channel, 
                                                                 value[site][pin]) )
        {
          // set cache
        }
    }
}

static UTL_AWGHSB_PR_SEQUENCER_JUMP* AWGHSBSequencerJump = NULL;

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_SAMPLE_CLOCK_REFERENCE
//-------------------------------------------------------------------------------
typedef UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_REF> UTL_AWGHSB_PR_SAMPLE_CLOCK_REFERENCE;
static UTL_AWGHSB_PR_SAMPLE_CLOCK_REFERENCE* AWGHSBSampleClockRef = NULL;

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_SAMPLE_CLOCK_SOURCE
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_SAMPLE_CLOCK_SOURCE : public UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_SOURCE>
{
public:

    // constructor
    UTL_AWGHSB_PR_SAMPLE_CLOCK_SOURCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_SOURCE> (property_id, description, maxResources, DSP_CLOCK_INTERNAL, *indexer)
    {
        // add valid clock sources : internal and syncbus
        AddConstraint(DSP_CLOCK_INTERNAL);
        //        AddConstraint(DSP_CLOCK_DUT);
        //        AddConstraint(DSP_CLOCK_EXTERNAL);
        //        AddConstraint(DSP_CLOCK_SYNCBUS);
    }
};

static UTL_AWGHSB_PR_SAMPLE_CLOCK_SOURCE* AWGHSBSampleClockSource = NULL;




//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_STOP_LEVEL
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_STOP_LEVEL : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_AWGHSB_PR_STOP_LEVEL(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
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
        utl_IPinMLIter ipin; // Only program each instance once: pins.Begin(Remove) == Remove redundant instances
        utl_IRFloatM1DIter iLevelOnStop(value, ipin);
        for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++) {
			int instance   = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
            if ( FALSE == this->IsRedundant( instance, *iLevelOnStop ) )
            {
                if (STISTATUS_OK == LegacyDriver->SetStaticDcOnStop( (*ipin).GetBoardSlot(), 
                                                                     (*ipin).GetBoardChannel(), 
                                                                     *iLevelOnStop ) )
                {
					SET_CACHE_4(this, instance, *iLevelOnStop );

#ifdef TRACE_AWGHSB
                    printf("TRACE[AWGHSB] => SetStaticDcOnStop slot:%d  chan:%d  voltage:%f\n",
                           (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), *iLevelOnStop);
#endif      
                }

            }
        }
    }
};

static UTL_AWGHSB_PR_STOP_LEVEL* AWGHSBStopLevel = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHSB_PR_TRIGGER_EVENT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHSB_PR_TRIGGER_EVENT : public UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_EVENT>
{
public:

    // constructor
    //
    UTL_AWGHSB_PR_TRIGGER_EVENT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_EVENT> (property_id, description, maxResources, DSP_TRIGGER_RISING)
    {
        AddConstraint(DSP_TRIGGER_HIGH);
	AddConstraint(DSP_TRIGGER_LOW);
	AddConstraint(DSP_TRIGGER_RISING);
	AddConstraint(DSP_TRIGGER_FALLING);
	AddConstraint(DSP_TRIGGER_ANY_EDGE);
    }
};

static UTL_AWGHSB_PR_TRIGGER_EVENT	*AWGHSBTriggerEventStart = NULL;
static UTL_AWGHSB_PR_TRIGGER_EVENT	*AWGHSBTriggerEventStop = NULL;
static UTL_AWGHSB_PR_TRIGGER_EVENT	*AWGHSBTriggerEventStep = NULL;
static UTL_AWGHSB_PR_TRIGGER_EVENT	*AWGHSBTriggerEventNext = NULL;
static UTL_AWGHSB_PR_TRIGGER_EVENT	*AWGHSBTriggerEventGate = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHSB_PR_TIMEOUT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_AWGHSB_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
public:

  // constructor
  UTL_AWGHSB_PR_TIMEOUT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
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

static UTL_AWGHSB_PR_TIMEOUT* AWGHSBTimeout = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_TRIGGER_STATUS_START
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_TRIGGER_STATUS_START : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_TRIGGER_STATUS_START(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *indexer)
    {
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

static UTL_AWGHSB_PR_TRIGGER_STATUS_START* AWGHSBTriggerStatusStart = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_TRIGGER_STATUS_STEP
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_TRIGGER_STATUS_STEP : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_TRIGGER_STATUS_STEP(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *indexer)
    {
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

static UTL_AWGHSB_PR_TRIGGER_STATUS_STEP* AWGHSBTriggerStatusStep = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_TRIGGER_STATUS_STOP
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_TRIGGER_STATUS_STOP : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_TRIGGER_STATUS_STOP(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *indexer)
    {
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

static UTL_AWGHSB_PR_TRIGGER_STATUS_STOP* AWGHSBTriggerStatusStop = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_TRIGGER_STATUS_NEXT
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_TRIGGER_STATUS_NEXT : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_TRIGGER_STATUS_NEXT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *indexer)
    {
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

static UTL_AWGHSB_PR_TRIGGER_STATUS_NEXT* AWGHSBTriggerStatusNext = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_TRIGGER_STATUS_MARKER
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_TRIGGER_STATUS_MARKER_1 : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_TRIGGER_STATUS_MARKER_1(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *indexer)
    {
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

static UTL_AWGHSB_PR_TRIGGER_STATUS_MARKER_1* AWGHSBTriggerStatusMarker1 = NULL;


class UTL_AWGHSB_PR_TRIGGER_STATUS_MARKER_2 : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_TRIGGER_STATUS_MARKER_2(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *indexer) 
    {
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

static UTL_AWGHSB_PR_TRIGGER_STATUS_MARKER_2* AWGHSBTriggerStatusMarker2 = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_TRIGGER_SOURCE_START
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_TRIGGER_SOURCE_START : public UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_SOURCE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_TRIGGER_SOURCE_START(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_SOURCE> (property_id, description, maxResources, DSP_TRIGGER_SYNCBUS, *indexer)
    {
      AddConstraint(DSP_TRIGGER_SYNCBUS);
      AddConstraint(DSP_TRIGGER_DUT);
      AddConstraint(DSP_TRIGGER_INTERNAL);
    }
};

static UTL_AWGHSB_PR_TRIGGER_SOURCE_START* AWGHSBTriggerSourceStart = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_TRIGGER_SOURCE_STEP
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_TRIGGER_SOURCE_STEP : public UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_SOURCE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_TRIGGER_SOURCE_STEP(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_SOURCE> (property_id, description, maxResources, DSP_TRIGGER_SYNCBUS, *indexer)
    {
      AddConstraint(DSP_TRIGGER_SYNCBUS);
      AddConstraint(DSP_TRIGGER_DUT);
      AddConstraint(DSP_TRIGGER_INTERNAL);
    }
};

static UTL_AWGHSB_PR_TRIGGER_SOURCE_STEP* AWGHSBTriggerSourceStep = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_TRIGGER_STATUS_STOP
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_TRIGGER_SOURCE_STOP : public UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_SOURCE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_TRIGGER_SOURCE_STOP(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_SOURCE> (property_id, description, maxResources, DSP_TRIGGER_SYNCBUS, *indexer)
    {
      AddConstraint(DSP_TRIGGER_SYNCBUS);
      AddConstraint(DSP_TRIGGER_DUT);
      AddConstraint(DSP_TRIGGER_INTERNAL);
    }
};

static UTL_AWGHSB_PR_TRIGGER_SOURCE_STOP* AWGHSBTriggerSourceStop = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_TRIGGER_SOURCE_NEXT
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_TRIGGER_SOURCE_NEXT : public UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_SOURCE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_TRIGGER_SOURCE_NEXT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_SOURCE> (property_id, description, maxResources, DSP_TRIGGER_SYNCBUS, *indexer)
    {
      AddConstraint(DSP_TRIGGER_SYNCBUS);
      AddConstraint(DSP_TRIGGER_DUT);
      AddConstraint(DSP_TRIGGER_INTERNAL);
    }
};

static UTL_AWGHSB_PR_TRIGGER_SOURCE_NEXT* AWGHSBTriggerSourceNext = NULL;



//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_TRIGGER_SOURCE_MARKER
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_TRIGGER_SOURCE_MARKER : public UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_SOURCE>
{
  public:

    // constructor
    UTL_AWGHSB_PR_TRIGGER_SOURCE_MARKER(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_SOURCE> (property_id, description, maxResources, DSP_TRIGGER_SYNCBUS, *indexer)
    {
      AddConstraint(DSP_TRIGGER_SYNCBUS);
      AddConstraint(DSP_TRIGGER_DUT);
      AddConstraint(DSP_TRIGGER_INTERNAL);
    }
};

static UTL_AWGHSB_PR_TRIGGER_SOURCE_MARKER* AWGHSBTriggerSourceMarker = NULL;

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_TRIGGER_SYNCLINE_START
//-------------------------------------------------------------------------------
typedef UTL_PROPERTY_INDEXED_INT_PM1D UTL_AWGHSB_PR_TRIGGER_SYNCLINE;
static UTL_AWGHSB_PR_TRIGGER_SYNCLINE *AWGHSBTriggerSyncLineStart = NULL;
static UTL_AWGHSB_PR_TRIGGER_SYNCLINE *AWGHSBTriggerSyncLineStep = NULL;
static UTL_AWGHSB_PR_TRIGGER_SYNCLINE *AWGHSBTriggerSyncLineStop = NULL;
static UTL_AWGHSB_PR_TRIGGER_SYNCLINE *AWGHSBTriggerSyncLineNext = NULL;
static UTL_AWGHSB_PR_TRIGGER_SYNCLINE *AWGHSBTriggerSyncLineMarker = NULL;

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_TRIGGER_SYNCREF_START
//-------------------------------------------------------------------------------
typedef UTL_PROPERTY_INDEXED_STRING_PM1D UTL_AWGHSB_PR_TRIGGER_SYNCREF;
static UTL_AWGHSB_PR_TRIGGER_SYNCREF *AWGHSBTriggerSyncRefStart = NULL;
static UTL_AWGHSB_PR_TRIGGER_SYNCREF *AWGHSBTriggerSyncRefStep = NULL;
static UTL_AWGHSB_PR_TRIGGER_SYNCREF *AWGHSBTriggerSyncRefStop = NULL;
static UTL_AWGHSB_PR_TRIGGER_SYNCREF *AWGHSBTriggerSyncRefNext = NULL;

typedef UTL_PROPERTY_INDEXED_STRING_PM1D UTL_AWGHSB_PR_TRIGGER_SYNCREF_MARKER_1;
static UTL_AWGHSB_PR_TRIGGER_SYNCREF_MARKER_1 *AWGHSBTriggerSyncRefMarker1 = NULL;

typedef UTL_PROPERTY_INDEXED_STRING_PM1D UTL_AWGHSB_PR_TRIGGER_SYNCREF_MARKER_2;
static UTL_AWGHSB_PR_TRIGGER_SYNCREF_MARKER_2 *AWGHSBTriggerSyncRefMarker2 = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHSB_PR_WAIT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_AWGHSB_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_AWGHSB_PR_WAIT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_BOOL_PM1D (property_id, description, maxResources, false)
    {
    }

    // read
    void Read(const utl_IPinML& pins, BoolM1D& wait)
    {
        // loop pins
        utl_IPinMLIter ipin;
        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
        {
            // wait
            STISTATUS status = LegacyDriver->Wait((*ipin).GetBoardSlot(), 
                                                  (*ipin).GetBoardChannel(), 
                                                  AWGHSBTimeout->GetCache());

            wait[(*ipin).GetSite()][(*ipin).GetPinIndex()] = (STISTATUS_OK == status) ? true : false;
        }
    }

};

static UTL_AWGHSB_PR_WAIT* AWGHSBWait = NULL;




//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_WAVEFORM_LOAD
//-------------------------------------------------------------------------------
//
class UTL_AWGHSB_PR_WAVEFORM_LOAD : public UTL_PROPERTY_STRUCT_PINML{
public:

    // constructor
    UTL_AWGHSB_PR_WAVEFORM_LOAD(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
      : UTL_PROPERTY_STRUCT_PINML (property_id, description) 
    {
    }

    // TODO: Add validation for following 08/31/2010 kjin
    // const UTL_DSP_ARBITRARY_WAVEFORM *arbWaveform(dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM *>(st.Waveform));
    // if (arbWaveform != NULL && arbWaveform->IsComplex() ) 
    // {
    //     must be swghsb
    //     sampleRate cannot be > 125.0e6
    // }
        
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
        // get reference to struct
        const UTL_DSP_WAVEFORM_LOAD_STRUCT& st = (const UTL_DSP_WAVEFORM_LOAD_STRUCT&) value;
		bool  status = true;

		// validate st.Task
		if ( (st.Task != UTL_DSP_WAVEFORM_LOAD_TASK)
			 && (st.Task != UTL_DSP_WAVEFORM_LOAD_WITH_DATA_TASK)
			 && (st.Task != UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK) )
		{
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Waveform Load Task", 
			    UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), 
			    __FILE__, __LINE__);
			status = false;
		}

		UTL_DSP_WAVEFORM	*waveform = st.Waveform;

        // doesn't exceed the data size
		utl_IPinMLIter ipin;
		for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
		{
            // get pin info
            SITE site   = (*ipin).GetSite();
            int  pin    = (*ipin).GetPinIndex();
            int  hwType = (*ipin).GetHardwareType();

			if ( st.Task == UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK )
			{
				ProfilerContext pci( "NoTest" );

				FloatS1D data   = st.Data[site];
				FloatS   maxVal = MATH.Max(data);
				FloatS   minVal = MATH.Min(data);
				if (maxVal > FloatS(1.0))
				{
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "Attempting to load waveform with invalid point - out of range.", *ipin,          
                                     "InvalidValue",    FloatS(maxVal),
                                     "Min constraint",  FloatS(-1.0),
                                     "Max constraint",  FloatS(1.0),
                                     __FILE__, __LINE__);
					status = false;
				}
				if (minVal < FloatS(-1.0))
				{
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "Attempting to load waveform with invalid point - out of range.", *ipin,          
                                     "InvalidValue",    FloatS(minVal),
                                     "Min constraint",  FloatS(-1.0),
                                     "Max constraint",  FloatS(1.0),
                                     __FILE__, __LINE__);
					status = false;
				}
				if ( st.WaveformQ != NULL )			//	in case both I and Q waveforms were passed in
				{
					data   = st.DataQ[site];
					maxVal = MATH.Max(data);
					minVal = MATH.Min(data);
					if (maxVal > FloatS(1.0))
					{
						UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "Attempting to load waveform with invalid point - out of range.", *ipin,          
                                     "InvalidValue",    FloatS(maxVal),
                                     "Min constraint",  FloatS(-1.0),
                                     "Max constraint",  FloatS(1.0),
                                     __FILE__, __LINE__);
						status = false;
					}
					if (minVal < FloatS(-1.0))
					{
						UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "Attempting to load waveform with invalid point - out of range.", *ipin,          
                                     "InvalidValue",    FloatS(minVal),
                                     "Min constraint",  FloatS(-1.0),
                                     "Max constraint",  FloatS(1.0),
                                     __FILE__, __LINE__);
						status = false;
					}
				}
			}	    
            const UTL_DSP_ARBITRARY_WAVEFORM *arbWaveform(dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM *>(st.Waveform));
			if (arbWaveform != NULL && arbWaveform->IsComplex() )
			{
				if  ( ( hwType != AWGHSBDriver->HWTypeSWGHSB ) 
				  && ( hwType != AWGHSBDriver->HWTypeAWGHSB_BL3 ) )
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
						"Requires SWGHSB or AWGHSB baseline 3 or greater to support complex waveform", 
						UTL_VOID, NO_SITES, "Hardware Type",
						StringS(ResourceManager->GetHardwareTypeName(hwType)), __FILE__, __LINE__);
					status = false;
				}
			}
            if (st.Task != UTL_DSP_WAVEFORM_LOAD_TASK)  // If the data was included.
            {
                int dsize = st.Data.GetSize();
                int wsize = (st.Waveform)->GetPoints()[site];
                if (wsize > dsize)
                {
                    StringS wname((st.Waveform)->GetName());
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "Waveform number of points exceeds data size.", *ipin,          
                                     "Waveform", wname,
                                     "Data size",    IntS(dsize),
                                     "Number of points",  IntS(wsize),
                                     __FILE__, __LINE__);
					status = false;
				}
				if ( st.WaveformQ != NULL )			//	in case both I and Q waveforms were passed in
				{
					dsize = st.DataQ.GetSize();
					wsize = (st.WaveformQ)->GetPoints()[site];
					if (wsize > dsize)
					{
						StringS wname((st.WaveformQ)->GetName());
						UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "Waveform number of points exceeds data size.", *ipin,          
                                     "Waveform", wname,
                                     "Data size",    IntS(dsize),
                                     "Number of points",  IntS(wsize),
                                     __FILE__, __LINE__);
						status = false;
					}
                }
			}

		}
		return status;
    }

    bool Validate (int hw_type, const int pinIndex, const UTL_GENERIC_STRUCT& value ) const
    {
        // get reference to struct
        const UTL_DSP_WAVEFORM_LOAD_STRUCT& st = (const UTL_DSP_WAVEFORM_LOAD_STRUCT&) value;

		UTL_DSP_WAVEFORM	*waveform = st.Waveform;

		if ( (hw_type != AWGHSBDriver->HWTypeAWGHSB_BL3)
			 && (hw_type != AWGHSBDriver->HWTypeSWGHSB) )
		{
            const UTL_DSP_ARBITRARY_WAVEFORM *arbWaveform(dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM *>(st.Waveform));
			if (arbWaveform != NULL && arbWaveform->IsComplex() ) 
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
					"Requires SWGHSB or AWGHSB baseline 3 or greater to support complex waveform", 
					UTL_VOID, NO_SITES, "hw_type", IntS(hw_type), __FILE__, __LINE__);
				return false;
			}
		}

		return true;
    }

    // read
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
        // get reference to struct
        const UTL_DSP_WAVEFORM_LOAD_STRUCT& st = (const UTL_DSP_WAVEFORM_LOAD_STRUCT&) value;

		bool	isComplex = false;
		UTL_DSP_WAVEFORM	*waveform 	 = st.Waveform;
        const UTL_DSP_ARBITRARY_WAVEFORM *arbWaveform(dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM *>(st.Waveform));
        if (arbWaveform != NULL && arbWaveform->IsComplex() )
		{
			isComplex = true;
		}

		if ( st.WaveformQ == NULL )		//	old style case - one waveform at a time
		{
			// save waveform pointer
			UTL_DSP_WAVEFORM	*AWGHSBWaveform = (UTL_DSP_WAVEFORM *)(st.Waveform);

			// waveform data to be stored here
			FloatM1D Data = UTL_VOID;

			// get sample rate for the waveform
			FloatM sampleRate = AWGHSBWaveform->GetSampleRate();

			const PinML stPins = st.Waveform->GetPins(); // SPR_164899

			BoolM1D low_sampling_mode = UTL::DSP.GetLowSamplingMode(stPins); // SPR_164899

			// iterate pins
			utl_IPinMLIter ipin;
			for (ipin = pins.Begin(utl_IPinML::Remove) ; !ipin.End() ; ipin++)
			{
				// get pin info
				SITE site   = (*ipin).GetSite();
				int  pin    = (*ipin).GetPinIndex();
				int  hwType = (*ipin).GetHardwareType();

				BoolS zero_order_hold = low_sampling_mode[site][pin]; // SPR_164899

				// get internal data pointers and check them
				const double *data_ptr = NULL, *data_ptr_end = NULL;
				if (UTL_DSP_WAVEFORM_LOAD_TASK == st.Task)
				{
#if 1 //def SINE_GEN
					// no need to generate and load sine waveform if hardware swghsb/awghsb_baseline2
					if ( (AWGHSBWaveform->GetType() == UTL_WAVEFORM_TYPE_SINE)
						 && ((hwType == AWGHSBDriver->HWTypeSWGHSB) ))                                 //  upconversion only in swghsb
		                                                                                   //  || (hwType == AWGHSBDriver->HWTypeAWGHSB_BL3)) )
					{
						// NOTE: WE JUST CONTINUE TO NEXT PIN WITHOUT LOADING WAVEFORM DATA
						continue;
					}
					else
#endif
					{
						// only generate once per waveform
						if ( Data == UTL_VOID )
							Data = AWGHSBWaveform->GenerateData();
					}

					FloatS1D data   = Data[site];
					FloatS   maxVal;
					if ( (st.Waveform)->GetRange() == UTL_VOID )
					{
						maxVal = MATH.Max(data);
					}
					else
					{
						maxVal = (st.Waveform)->GetRange()[site];
					}

					data /= maxVal;
					data.GetPointers(data_ptr, data_ptr_end);
					if (data_ptr != NULL)
					{
						if (data_ptr)
						{
							// load waveform
							STISTATUS status = LegacyDriver->LoadWaveName((*ipin).GetBoardSlot(),                                   // Slot
                                                 (*ipin).GetBoardChannel(),                                // Pin
                                                 (char*)((st.Waveform)->GetName()),                        // Waveform name
                                                 (st.Waveform)->GetPoints()[site],                         // Number of Points
                                                 isComplex,												   // Complex wave?
                                                 (double*)data_ptr,                                        // data
                                                 NULL,                                                     // 2nd set of data
                                                 sampleRate[site],                                         // Sample Rate
                                                 /*st.ZeroOrderHold SPR_164899 */ zero_order_hold ? false : (bool)st.Scaling[site],        // Scaling
                                                 st.MinInterpolation ? 1 : 0, 
                                                 /*st.ZeroOrderHold SPR_164899 */ zero_order_hold ? 1 : 0);
							if ( STISTATUS_ERROR == status )
							{
								UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to LoadWaveName in legacy driver failed",  
                                        *((const utl_PinSRec*)ipin), UTL_VOID, 
                                        __FILE__, __LINE__); 
							}
						}
					}
				}
				else if (UTL_DSP_WAVEFORM_LOAD_WITH_DATA_TASK == st.Task)
				{
					FloatS1D data   = st.Data[site];
					FloatS   maxVal;
					if ( (st.Waveform)->GetRange() == UTL_VOID )
					{
						maxVal = MATH.Max(data);
					}
					else
					{
						maxVal = (st.Waveform)->GetRange()[site];
					}

					data /= maxVal;
					data.GetPointers(data_ptr, data_ptr_end);
					if (data_ptr != NULL)
					{
						if (data_ptr)
						{
							// load waveform
							STISTATUS status = LegacyDriver->LoadWaveName((*ipin).GetBoardSlot(),                                   // Slot
                                                   (*ipin).GetBoardChannel(),                                // Pin
                                                   (char*)((st.Waveform)->GetName()),                        // Waveform name
                                                   (st.Waveform)->GetPoints()[site],                         // Number of Points
                                                   isComplex,												 // Complex wave?
                                                   (double*)data_ptr,                                        // data
                                                   NULL,                                                     // 2nd set of data
                                                   sampleRate[site],                                               // Sample Rate
                                                   /*st.ZeroOrderHold SPR_164899 */ zero_order_hold ? false : (bool)st.Scaling[site],        // Scaling
                                                   st.MinInterpolation ? 1 : 0, 
                                                   /*st.ZeroOrderHold SPR_164899 */ zero_order_hold ? 1 : 0);
							if ( STISTATUS_ERROR == status )
							{
								UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to LoadWaveName in legacy driver failed",  
                                        *((const utl_PinSRec*)ipin), UTL_VOID, 
                                        __FILE__, __LINE__); 
							}
						}
					}
				}
            else if (UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK == st.Task)
            {
                st.Data[site].GetPointers(data_ptr, data_ptr_end);
                if (data_ptr != NULL)
                {
                    if (data_ptr)
                    {
                        // load waveform
                        STISTATUS status = LegacyDriver->LoadWaveName((*ipin).GetBoardSlot(),                                   // Slot
                                                   (*ipin).GetBoardChannel(),                                // Pin
                                                   (char*)((st.Waveform)->GetName()),                        // Waveform name
                                                   (st.Waveform)->GetPoints()[site],                         // Number of Points
                                                   isComplex,												 // Complex wave?
                                                   (double*)data_ptr,                                        // data
                                                   NULL,                                                     // 2nd set of data
                                                   sampleRate[site],                                               // Sample Rate
                                                   /*st.ZeroOrderHold SPR_164899 */ zero_order_hold ? false : (bool)st.Scaling[site],        // Scaling
                                                   st.MinInterpolation ? 1 : 0, 
                                                   /*st.ZeroOrderHold SPR_164899 */ zero_order_hold ? 1 : 0);
                        if ( STISTATUS_ERROR == status )
                        {
                        UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to LoadWaveName in legacy driver failed",  
                                        *((const utl_PinSRec*)ipin), UTL_VOID, 
                                        __FILE__, __LINE__); 
                        }
                    }
                }
            }

            if (!data_ptr)
              return;

            //kjin  we also have to call LoadWaveNameBinary
			}
		}
		else
		{
			// save waveform pointers
			//
			UTL_DSP_WAVEFORM	*AWGHSBWaveformI = (UTL_DSP_WAVEFORM *)(st.Waveform);
			UTL_DSP_WAVEFORM	*AWGHSBWaveformQ = (UTL_DSP_WAVEFORM *)(st.WaveformQ);

			// waveform data to be stored here
			//
			FloatM1D DataI		= st.Data;
			FloatM1D DataQ		= st.DataQ;

			// get scaling
			//
			BoolM	Scaling		= st.Scaling;

			// get sample rate for the waveforms
			//
			FloatM	sampleRateI	= AWGHSBWaveformI->GetSampleRate();
			FloatM	sampleRateQ	= AWGHSBWaveformQ->GetSampleRate();

			PinML 		IPins	 = AWGHSBWaveformI->GetPins();
			utl_IPinML 	intIpins = UTL_GetInternalPinML( IPins );

			PinML		QPins	 = AWGHSBWaveformQ->GetPins();
			utl_IPinML 	intQpins = UTL_GetInternalPinML( QPins );

			// iterate pins for I modulation waveform
			//
			utl_IPinMLIter iterIpin;
			utl_IPinMLIter iterQpin;
			for (iterIpin = intIpins.Begin(), iterQpin = intQpins.Begin(); !iterIpin.End() ; iterIpin++, iterQpin++ )
			{
				// get pin info
				//
				SITE	Isite   = (*iterIpin).GetSite();
				int		Ipin    = (*iterIpin).GetPinIndex();
				int		Islot	= (*iterIpin).GetBoardSlot();
				int		Ichan	= (*iterIpin).GetBoardChannel();
				int		IhwType = (*iterIpin).GetHardwareType();

				SITE	Qsite   = (*iterQpin).GetSite();
				int		Qpin    = (*iterQpin).GetPinIndex();
				int		Qslot	= (*iterQpin).GetBoardSlot();
				int		Qchan	= (*iterQpin).GetBoardChannel();
				int		QhwType = (*iterQpin).GetHardwareType();

				const	double	*Idata_ptr		= NULL;
				const	double	*Idata_ptr_end	= NULL;
				const	double	*Qdata_ptr		= NULL;
				const	double	*Qdata_ptr_end	= NULL;
				FloatS	maxVal;

				switch ( st.Task )
				{
					case	UTL_DSP_WAVEFORM_LOAD_TASK :
					{

#if 1 //def SINE_GEN
						bool	continuedI = false;
						bool	continuedQ = false;

						// no need to generate and load sine waveform if hardware swghsb
						//
						if ( (AWGHSBWaveformI->GetType() == UTL_WAVEFORM_TYPE_SINE) && (IhwType == AWGHSBDriver->HWTypeSWGHSB) ) //  upconversion only in swghsb
						{
							// NOTE: WE JUST CONTINUE TO NEXT PIN WITHOUT LOADING WAVEFORM DATA
							//	continue;
							continuedI = true;
						}
						if ( (AWGHSBWaveformQ->GetType() == UTL_WAVEFORM_TYPE_SINE) && (QhwType == AWGHSBDriver->HWTypeSWGHSB) ) //  upconversion only in swghsb
						{
							// NOTE: WE JUST CONTINUE TO NEXT PIN WITHOUT LOADING WAVEFORM DATA
							//	continue;
							continuedQ = true;
						}
						if ( continuedI && continuedQ )
						{
							continue;
						}
#endif
						if ( false == continuedI )
						{
							if ( AWGHSBWaveformI->GetType() == UTL_WAVEFORM_TYPE_SINE )
							{
								// only generate once per waveform
								//
								if ( DataI == UTL_VOID )
								{
									DataI = AWGHSBWaveformI->GenerateData();
								}
							}
							if ( AWGHSBWaveformI->GetRange() == UTL_VOID )
							{
								maxVal = MATH.Max( DataI[ Isite ] );
							}
							else
							{
								maxVal = AWGHSBWaveformI->GetRange()[ Isite ];
							}
							DataI[ Isite ]  *= maxVal;
						}

						if ( false == continuedQ )
						{
							if ( AWGHSBWaveformQ->GetType() == UTL_WAVEFORM_TYPE_SINE )
							{
								// only generate once per waveform
								//
								if ( DataQ == UTL_VOID )
								{
									DataQ = AWGHSBWaveformQ->GenerateData();
								}
							}
							if ( AWGHSBWaveformQ->GetRange() == UTL_VOID )
							{
								maxVal = MATH.Max( DataQ[ Qsite ] );
							}
							else
							{
								maxVal = AWGHSBWaveformQ->GetRange()[ Qsite ];
							}
							DataQ[ Qsite ]  *= maxVal;
						}

						//
						//	fall through is deliberate here - do not "FIX" it or you will break it
						//
					}
					case	UTL_DSP_WAVEFORM_LOAD_WITH_DATA_TASK	:		//	case doesn't get used yet
					case	UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK	:
					{
						unsigned int	dataSizeI;
						unsigned int	swIntpRatioI;
						unsigned int	hwIntpRatioI;
						double			dacRateI;
						double			scaleFctrI = 1.0;
						double			*ptrWaveI = 0;

						unsigned int	dataSizeQ;
						unsigned int	swIntpRatioQ;
						unsigned int	hwIntpRatioQ;
						double			dacRateQ;
						double			scaleFctrQ = 1.0;
						void			*ptrWaveQ;
						Idata_ptr = NULL;
						if (DataI != UTL_VOID) DataI[ Isite ].GetPointers(Idata_ptr, Idata_ptr_end);
						if ( Idata_ptr != NULL )
						{
//	#define	DEBUGGING
#ifdef	DEBUGGING
							for ( int ival = 0; ival < DataI.GetSize(); ival++ )
							{
								printf( "\t ####  I / Q init   :  %10.7f  %10.7f\n", (double)(DataI[ Isite ][ ival ]),  (double)(DataQ[ Qsite ][ ival ]) );
							}
#endif
							if (Idata_ptr)
							{
								// scale waveform
								//
								LegacyDriver->GetWaveformScaled(
												Islot,                            								//	Slot
                                                Ichan,                             								//	Pin
                                                AWGHSBWaveformI->GetName(),                        				//	Waveform name
                                                AWGHSBWaveformI->GetPoints()[ Isite ],                      	//	Number of Points
                                                isComplex,														//  Complex wave?
                                                (double *)Idata_ptr,                                       		//	data
                                                sampleRateI[ Isite ],                                       	//	Sample Rate
												(void **)&ptrWaveI,												//	Returned data
												dataSizeI,														//	DataSize
												swIntpRatioI,													//	SwIntpRatio
												hwIntpRatioI,													//	HwIntpRatio
												dacRateI,														//	dacRate
												scaleFctrI,  													//	scaleFactor
												st.ZeroOrderHold ? false : Scaling[Isite],
												st.MinInterpolation ? 1 : 0, 
												st.ZeroOrderHold ? 1 : 0);
							}
						}
						Qdata_ptr = NULL;
						if (DataQ != UTL_VOID) DataQ[ Qsite ].GetPointers(Qdata_ptr, Qdata_ptr_end);
						if ( Qdata_ptr != NULL )
						{
							if (Qdata_ptr)
							{
								// scale waveform
								//
								LegacyDriver->GetWaveformScaled(
												Qslot,                            								//	Slot
                                                Qchan,                             								//	Pin
                                                AWGHSBWaveformQ->GetName(),                        				//	Waveform name
                                                AWGHSBWaveformQ->GetPoints()[ Qsite ],                        	//	Number of Points
                                                isComplex,														//  Complex wave?
                                                (double *)Qdata_ptr,                                       		//	data
                                                sampleRateQ[ Qsite ],                                       	//	Sample Rate
												&ptrWaveQ,														//	Returned data
												dataSizeQ,														//	DataSize
												swIntpRatioQ,													//	SwIntpRatio
												hwIntpRatioQ,													//	HwIntpRatio
												dacRateQ,														//	dacRate
												scaleFctrQ,  													//	scaleFactor
												st.ZeroOrderHold ? false : Scaling[Qsite],
												st.MinInterpolation ? 1 : 0, 
												st.ZeroOrderHold ? 1 : 0);
							}
						}

						if (Scaling[Isite] && Scaling[Qsite] && (Idata_ptr != NULL) && (Qdata_ptr != NULL) )
						{
#ifdef	DEBUGGING
							for ( int ival = 0; ival < dataSizeI; ival++ )
							{
								printf( "\t ####  I / Q before :  %10.7f  %10.7f  %10.7f  %10.7f\n", 
										ptrWaveI[ ival ], ((double *)ptrWaveQ)[ ival ],
										ptrWaveI[ ival ] * scaleFctrI, ((double *)ptrWaveQ)[ ival ] * scaleFctrQ );
							}
							printf( "\t scale factor I = %.8f  scale factor Q = %.8f\n", scaleFctrI, scaleFctrQ );
#endif
#undef	DEBUGGING
							if ( scaleFctrI > scaleFctrQ )
							{
								double	deltaFactor = scaleFctrQ / scaleFctrI;
//	#define	DEBUGGING
#ifdef	DEBUGGING
								printf( "\t scale factor I = %.8f  scale factor Q = %.8f :: delta %.8f applied to Q\n", scaleFctrI, scaleFctrQ, deltaFactor );
#endif
								for ( int idx = 0; idx < dataSizeQ; idx++ )
								{
									((double *)ptrWaveQ)[ idx ] *= deltaFactor;		//	multiply rather than divide
								}
								scaleFctrQ = scaleFctrI;
							}
							else if ( scaleFctrQ > scaleFctrI )
							{
								double	deltaFactor = scaleFctrI / scaleFctrQ;
#ifdef	DEBUGGING
								printf( "\t scale factor Q = %.8f  scale factor I = %.8f :: delta %.8f applied to I\n", scaleFctrQ, scaleFctrI, deltaFactor );
#endif
#undef	DEBUGGING
								for ( int idx = 0; idx < dataSizeI; idx++ )
								{
									ptrWaveI[ idx ] *= deltaFactor;		//	multiply rather than divide
								}
								scaleFctrI = scaleFctrQ;
							}

//	#define	DEBUGGING
#ifdef	DEBUGGING
							for ( int ival = 0; ival < dataSizeI; ival++ )
							{
								printf( "\t ####  I / Q after  :  %10.7f  %10.7f  %10.7f  %10.7f\n", 
										ptrWaveI[ ival ], ((double *)ptrWaveQ)[ ival ],
										ptrWaveI[ ival ] * scaleFctrI, ((double *)ptrWaveQ)[ ival ] * scaleFctrQ );
							}
#endif
#undef	DEBUGGING

						}
						// load I waveform if available
						//
						if ( Idata_ptr != NULL )
						{
							LegacyDriver->LoadScaledWaveform(
									Islot,                            								//	Slot
									Ichan,                             								//	Pin
									AWGHSBWaveformI->GetName(),                        				//	Waveform name
									isComplex,														//  Complex wave?
									ptrWaveI,														//	Returned data
									dataSizeI,														//	DataSize
									swIntpRatioI,													//	SwIntpRatio
									hwIntpRatioI,													//	HwIntpRatio
									dacRateI,														//	dacRate
									scaleFctrI );													//	scaleFactor
						}
						// load Q waveform if available
						//
						if ( Qdata_ptr != NULL )
						{
							LegacyDriver->LoadScaledWaveform(
									Qslot,                            								//	Slot
									Qchan,                             								//	Pin
									AWGHSBWaveformQ->GetName(),                        				//	Waveform name
									isComplex,														//  Complex wave?
									(double *)ptrWaveQ,												//	Returned data
									dataSizeQ,														//	DataSize
									swIntpRatioQ,													//	SwIntpRatio
									hwIntpRatioQ,													//	HwIntpRatio
									dacRateQ,														//	dacRate
									scaleFctrQ );													//	scaleFactor
						}

//	#define	DEBUGGING
#ifdef	DEBUGGING
				printf( "\t Waveform I %-20s sample rate %.5f MHz :: pin %3d site %d slot %2d channel %3d hwType %2d Wtype %d  numPts %5d  scaleFactor %.8f\n", 
					AWGHSBWaveformI->GetName(), (double)(sampleRateI[ Isite ]) / 1e6, Ipin, Isite, Islot, Ichan, IhwType, AWGHSBWaveformI->GetType(), 
					(int)(AWGHSBWaveformI->GetPoints())[ Isite ], scaleFctrI );
				printf( "\t Waveform Q %-20s sample rate %.5f MHz :: pin %3d site %d slot %2d channel %3d hwType %2d Wtype %d  numPts %5d  scaleFactor %.8f\n", 
					AWGHSBWaveformQ->GetName(), (double)(sampleRateQ[ Qsite ]) / 1e6, Qpin, Qsite, Qslot, Qchan, QhwType, AWGHSBWaveformQ->GetType(), 
					(int)(AWGHSBWaveformQ->GetPoints())[ Qsite ], scaleFctrQ );
				cout << endl;
#endif
#undef	DEBUGGING
						if (ptrWaveI && ptrWaveI != (double *)Idata_ptr)
							delete [] ptrWaveI;
						if (ptrWaveQ && ptrWaveQ != (double *)Qdata_ptr)
							delete [] (double *)ptrWaveQ;
						break;
					}
				}

				//kjin  we also have to call LoadWaveNameBinary
			}
		}
	}
};

static UTL_AWGHSB_PR_WAVEFORM_LOAD* AWGHSBWaveformLoad = NULL;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_RELAY (DIAG)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_AWGHSB_PR_RELAY : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		UTL_AWGHSB_PR_RELAY(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_STRUCT_PINML(property, flags) {}
		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
		{
            const UTL_DSP_RELAY_STRUCT& st = (const UTL_DSP_RELAY_STRUCT&) value;
            if (st.Task == UTL_DSP_RELAY_LOAD_SWITCH_COUNT_TASK)
                LegacyDriver->LoadSwitchCount();
            else
            		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "API Used not supported with SWGHSB", 
				UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", EnumS<UTL_DSP_RELAY_TASK_ENUM>(st.Task), __FILE__, __LINE__);
		}
};

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_ANALOG_GAIN
//-------------------------------------------------------------------------------
//
class UTL_AWGHSB_PR_ANALOG_GAIN : public AWGHSB_PR_FLOAT_SKIP_VOID_PM1D
{
    public:
    
    // constructor
    // The min range value of .3125V is when the output is at 5V.
    // This is the minimum minimum value. The actual minimum value can be
    // higher and for that we have the non constant GetConstraints method.
    UTL_AWGHSB_PR_ANALOG_GAIN(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      AWGHSB_PR_FLOAT_SKIP_VOID_PM1D(property_id, description, maxResources, AWGHSB_MIN_OUTPUT_RANGE / 5.0, 1.0, 1.0, *indexer) {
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
			UINT instance   = GetAwgInstance( (*piter).GetInstance(), (*piter).GetResource() );
            
            // Find the minimum range:
	      	double dut_impedance = AWGHSBDUTImpedance->GetCache(instance);
      		double scale_factor = (dut_impedance > 0) ? dut_impedance /
            	(AWGHSB_INTERNAL_IMPEDANCE + dut_impedance): 1;
		    double min_range = AWGHSB_MIN_OUTPUT_RANGE * scale_factor;
	  
      		// Correct for diff mode: 
	  		if ((AWGHSBConnectStateDUT->GetCache(instance) == CONNECT_ON &&
           		AWGHSBConnectModeDUT->GetCache(instance) == DSP_MODE_DIFF) ||
          		(AWGHSBConnectStateABUS->GetCache(instance) == CONNECT_ON &&
           		AWGHSBConnectModeABUS->GetCache(instance) == DSP_MODE_DIFF))
        		min_range *= 2;
            
	      	double range = AWGHSBRange->GetCache(instance);
            // Not sure if the range can ever be 0, but just in case...
			*mniter = (range != 0) ? min_range/range : _min;
          	*mxiter = _max;
        }    
  	}

    void GetConstraints (int hw_type, double& min, double& max) const 
    {
      	min = _min;
      	max = _max;
    }
};

static UTL_AWGHSB_PR_ANALOG_GAIN *AWGHSBAnalogGain = NULL;

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_AUTO_GAIN
//-------------------------------------------------------------------------------
//
class UTL_AWGHSB_PR_AUTO_GAIN : public UTL_PROPERTY_FLOAT_PM1D
{
    public:
    
    // constructor
    UTL_AWGHSB_PR_AUTO_GAIN(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 1.0, *indexer)
    {
    }
    
  	void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const 
  	{
      	utl_IPinMLIter      piter;
      	utl_IRWFloatM1DIter mniter (min, piter);          
      	utl_IRWFloatM1DIter mxiter (max, piter);          
      	for (piter = pins.Begin(); !piter.End(); piter++)
        {
			*mniter = -1.0;
          	*mxiter =  1.0;
        }    
  	}

    void GetConstraints (int hw_type, double& min, double& max) const 
    {
      	min = -1.0;
      	max =  1.0;
    }
};

static UTL_AWGHSB_PR_AUTO_GAIN *AWGHSBAutoGain = NULL;

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_DIGITAL_GAIN
//-------------------------------------------------------------------------------
//
class UTL_AWGHSB_PR_DIGITAL_GAIN : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // constructor
  UTL_AWGHSB_PR_DIGITAL_GAIN(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 1.0, *indexer)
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

static UTL_AWGHSB_PR_DIGITAL_GAIN *AWGHSBDigitalGain = NULL;

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_MARKER_STATE
//-------------------------------------------------------------------------------
//
class UTL_AWGHSB_PR_MARKER_STATE : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_AWGHSB_PR_MARKER_STATE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources ) :
		  UTL_PROPERTY_BOOL_PM1D (property_id, description, maxResources, false, *indexer)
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
			int 	instance  = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
			SITE	site      = (*ipin).GetSite();

            *enabled = this->GetCache(instance);               // marker state
        }
    }

};

static UTL_AWGHSB_PR_MARKER_STATE *AWGHSBMarkerState = NULL;


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_INITIALIZE
//-------------------------------------------------------------------------------
//
class UTL_AWGHSB_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:   

    // constructor
    UTL_AWGHSB_PR_INITIALIZE (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
        : UTL_PROPERTY_INT_PINML(property_id, description) 
    {
    }

    // write
    void Write (const utl_IPinML& pins, const int& value) 
    {
        // loop all pins and initialize
        utl_IPinMLIter ipin;

        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
        {
            int  slot     = (*ipin).GetBoardSlot();
			int  instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );

            if (STISTATUS_ERROR == LegacyDriver->BoardInit(slot, FALSE, FALSE))  
            {
                UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, 
                                "Call to BoardInit in legacy driver failed",
                                UTL_VOID, 
                                NO_SITES, 
                                "Board #", 
                                IntS(slot), 
                                __FILE__, 
                                __LINE__);
            }
  
            // initialize the cache to match the BoardInit()

            SET_CACHE_8(AWGHSBLowSamplingMode       , instance, FALSE);               // disable low sampling mode
            SET_CACHE_8(AWGHSBSampleClockSource     , instance, DSP_CLOCK_INTERNAL);  // 75MHz at BoardInit
            SET_CACHE_8(AWGHSBSampleRate            , instance, 75e6);                // 75MHz at BoardInit
            SET_CACHE_8(AWGHSBTriggerStatusStart    , instance, CONNECT_OFF);         // Disconnect Trigger start
            SET_CACHE_8(AWGHSBTriggerStatusStep     , instance, CONNECT_OFF);         // Disconnect trigger step
            SET_CACHE_8(AWGHSBTriggerStatusStop     , instance, CONNECT_OFF);         // Disconnect trigger stop
            SET_CACHE_8(AWGHSBTriggerStatusNext     , instance, CONNECT_OFF);         // Disconnect trigger next
            SET_CACHE_8(AWGHSBTriggerStatusMarker1  , instance, CONNECT_OFF);         // Disconnect trigger marker
            SET_CACHE_8(AWGHSBTriggerStatusMarker2  , instance, CONNECT_OFF);         // Disconnect trigger marker
            SET_CACHE_8(AWGHSBTriggerSyncRefMarker1 , instance, "");                  // Clear SyncRef buffer
            SET_CACHE_8(AWGHSBTriggerSyncRefMarker2 , instance, "");                  // Clear SyncRef buffer
            SET_CACHE_8(AWGHSBUpConversionStatus    , instance, FALSE);               // disable up conversion
            SET_CACHE_8(AWGHSBQInversion            , instance, DSP_Q_NORMAL);               // q inversion
            SET_CACHE_8(AWGHSBInterpolationMode     , instance, FALSE);               // Interpolation Mode 
            SET_CACHE_8(AWGHSBInterpolationRatio    , instance, 1);                   // Interpolation Ratio 1
						SET_CACHE_8(AWGHSBInterpolationRatioSW  , instance, 1);                   // Interpolation Ratio 1
            SET_CACHE_8(AWGHSBSequencerFlag1        , instance, FALSE);               // set seq flag 1 to false
            SET_CACHE_8(AWGHSBSequencerFlag2        , instance, FALSE);               // set seq flag 2 to false
            SET_CACHE_8(AWGHSBSequencerFlag3        , instance, FALSE);               // set seq flag 3 to false
            SET_CACHE_8(AWGHSBSequencerFlag4        , instance, FALSE);               // set seq flag 4 to false
	    SET_CACHE_8(AWGHSBSequencerFlag5        , instance, FALSE);               // set seq flag 5 to false
	    SET_CACHE_8(AWGHSBSequencerFlag6        , instance, FALSE);               // set seq flag 6 to false
            SET_CACHE_8(AWGHSBSequencerFlag7        , instance, FALSE);               // set seq flag 7 to false
            SET_CACHE_8(AWGHSBSequencerFlag8        , instance, FALSE);               // set seq flag 8 to false
            SET_CACHE_8(AWGHSBFilterType            , instance, DSP_FILTER_BYPASS);   // set filtertype bypass
            SET_CACHE_8(AWGHSBFilterFrequency       , instance, 0.0);                 // set filter freq 0.0
            SET_CACHE_8(AWGHSBRange                 , instance, 312.5e-3);            // set to 0.3125
			SET_CACHE_8(AWGHSBAdjustedRange         , instance, 312.5e-3);            // set to 0.3125
            SET_CACHE_8(AWGHSBOffsetMode            , instance, DSP_OFFSET_GROUND);   // set to offset ground
            SET_CACHE_8(AWGHSBOffset                , instance, 0.0);                 // set offset to 0.0
            SET_CACHE_8(AWGHSBDigitalGain           , instance, 1.0);                 // set pattern gain to 1.0
            SET_CACHE_8(AWGHSBAnalogGain            , instance, 1.0);                 // set analog gain to 1.0
            SET_CACHE_8(AWGHSBAutoGain              , instance, 1.0);                 // set auto gain to 1.0
            SET_CACHE_8(AWGHSBMarkerState           , instance, CONNECT_OFF);         // disconnect marker
            SET_CACHE_8(AWGHSBConnectStateDUT       , instance, CONNECT_OFF);         // disconnect from dut  
            SET_CACHE_8(AWGHSBConnectStateABUS      , instance, CONNECT_OFF);         // disconnect from abus
            SET_CACHE_8(AWGHSBConnectStateUsrCoax   , instance, CONNECT_OFF);         // disconnect from sys coax
            SET_CACHE_8(AWGHSBConnectStateSysCoax   , instance, CONNECT_OFF);         // disconnect from user coax    
            SET_CACHE_8(AWGHSBConnectStateCalCoax   , instance, CONNECT_OFF);         // disconnect from cal coax
            SET_CACHE_8(AWGHSBConnectModeUsrCoax    , instance, DSP_MODE_SE);         // disconnect from sys coax
            SET_CACHE_8(AWGHSBConnectModeSysCoax    , instance, DSP_MODE_SE);         // disconnect from user coax    
            SET_CACHE_8(AWGHSBConnectModeCalCoax    , instance, DSP_MODE_SE);         // disconnect from cal coax
            SET_CACHE_8(AWGHSBDUTImpedance          , instance, 50.0);                // set initial DUT Impedance to 50 Ohms
	    SET_CACHE_8(AWGHSBSelectedPatternName   , instance, "");
            SET_CACHE_DIRTY_8(AWGHSBRange, instance);
			SET_CACHE_DIRTY_8(AWGHSBAdjustedRange, instance);
						SET_CACHE_8(AWGHSBStopLevel							, instance, 0.0);									// set stop level to 0V
        }
    }
};

static UTL_AWGHSB_PR_INITIALIZE* AWGHSBInitialize = NULL;




//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_CONNECT 
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_CONNECT : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_AWGHSB_PR_CONNECT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxBoards) :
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
	UINT pinIdx = (*ipin).GetPinIndex();

	DSPConnectPathS  pathS = st.Path[site][pinIdx];
	
	// check connect task
	if (st.Task == UTL_DSP_CONNECT_TASK)
	  {
	    // validate path
	    if (pathS != DSPConnectPathS(DSP_TO_DUT) 
		&& pathS != DSPConnectPathS(DSP_ABUS_TO_DUT) 
		&& pathS != DSPConnectPathS(DSP_TO_COAX1)
		&& pathS != DSPConnectPathS(DSP_TO_COAX2)
		&& pathS != DSPConnectPathS(DSP_TO_COAX3))
	      {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Connect Path", 
				UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	      }

	    // validate connection Mode
	    DSPConnectModeM1D  modeM1D (pins.GetNumPins(), DSPConnectModeM(st.Mode));
	    if (pathS == DSPConnectPathS(DSP_TO_DUT)
		&& !(AWGHSBPropertyManager->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_DUT, pins, modeM1D)))
	      return false;
	    else if (pathS == DSPConnectPathS(DSP_ABUS_TO_DUT)
		     && !(AWGHSBPropertyManager->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_DUT_ABUS,  pins, modeM1D)))
	      return false;
	    else if (pathS == DSPConnectPathS(DSP_TO_COAX1)
		     && !(AWGHSBPropertyManager->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_COAX1, pins, modeM1D)))
	      return false;
	    else if (pathS == DSPConnectPathS(DSP_TO_COAX2)
		     && !(AWGHSBPropertyManager->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_COAX2, pins, modeM1D)))
	      return false;
	    else if (pathS == DSPConnectPathS(DSP_TO_COAX3)
		     && !(AWGHSBPropertyManager->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_COAX3, pins, modeM1D)))
            return false;
        }
      
      // check disconnect task
      else if (st.Task == UTL_DSP_DISCONNECT_TASK)
        {
          // validate path
	    if (pathS != DSPConnectPathS(DSP_TO_DUT)
		&& pathS != DSPConnectPathS(DSP_ABUS_TO_DUT)
		&& pathS != DSPConnectPathS(DSP_TO_COAX1)
		&& pathS != DSPConnectPathS(DSP_TO_COAX2)
		&& pathS != DSPConnectPathS(DSP_TO_COAX3))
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
		&& pathS != DSPConnectPathS(DSP_ABUS_TO_DUT)
		&& pathS != DSPConnectPathS(DSP_TO_COAX1)
		&& pathS != DSPConnectPathS(DSP_TO_COAX2)
		&& pathS != DSPConnectPathS(DSP_TO_COAX3))
	      {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Connect Path", 
				UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), 
				__FILE__, __LINE__);
		return false;
	      }

	    if (pathS == DSPConnectPathS(DSP_TO_DUT)
            && !(AWGHSBConnectModeDUT->Validate(hw_type, DSPConnectModeM(st.Mode))))
          return false;
	    else if (pathS == DSPConnectPathS(DSP_ABUS_TO_DUT)
                 && !(AWGHSBConnectModeDUTABUS->Validate(hw_type, DSPConnectModeM(st.Mode))))
          return false;
	    else if (pathS == DSPConnectPathS(DSP_TO_COAX1)
                 && !(AWGHSBConnectModeUsrCoax->Validate(hw_type, DSPConnectModeM(st.Mode))))
          return false;
	    else if (pathS == DSPConnectPathS(DSP_TO_COAX2)
                 && !(AWGHSBConnectModeSysCoax->Validate(hw_type, DSPConnectModeM(st.Mode))))
          return false;
	    else if (pathS == DSPConnectPathS(DSP_TO_COAX3)
                 && !(AWGHSBConnectModeCalCoax->Validate(hw_type, DSPConnectModeM(st.Mode))))
          return false;
      }

      // check disconnect task
      else if (st.Task == UTL_DSP_DISCONNECT_TASK)
      {
        // validate path
	    if (pathS != DSPConnectPathS(DSP_TO_DUT)
		&& pathS != DSPConnectPathS(DSP_ABUS_TO_DUT)
		&& pathS != DSPConnectPathS(DSP_TO_COAX1)
		&& pathS != DSPConnectPathS(DSP_TO_COAX2)
		&& pathS != DSPConnectPathS(DSP_TO_COAX3))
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
      // loop pins
      bool redundant = true;
      utl_IPinMLIter ipin;
      for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
	SITE  site   	= (*ipin).GetSite();
	UINT  pinIdx 	= (*ipin).GetPinIndex();
	UINT  instance 	= GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );

	DSPConnectPathS pathS = st.Path[site][pinIdx];
	DSPConnectModeS modeS = st.Mode;

        // check for redundancy
        if (( pathS == DSP_TO_DUT)
            && AWGHSBConnectStateDUT->IsRedundant (instance, CONNECT_ON) 
            && AWGHSBConnectModeDUT->IsRedundant (instance, modeS))
          continue;
        else if ((pathS == DSP_ABUS_TO_DUT)   
                  && AWGHSBConnectStateDUTABUS->IsRedundant (instance, CONNECT_ON) 
                  && AWGHSBConnectModeDUTABUS->IsRedundant (instance, st.Mode))
          continue;
        else if ((pathS == DSP_TO_COAX1) 
                 && AWGHSBConnectStateUsrCoax->IsRedundant (instance, CONNECT_ON) 
                 && AWGHSBConnectModeUsrCoax->IsRedundant (instance, modeS))
          continue;
        else if ((pathS == DSP_TO_COAX2) 
                 && AWGHSBConnectStateSysCoax->IsRedundant (instance, CONNECT_ON) 
                 && AWGHSBConnectModeSysCoax->IsRedundant (instance, modeS))
          continue;
        else if ((pathS == DSP_TO_COAX3) 
                 && AWGHSBConnectStateCalCoax->IsRedundant (instance, CONNECT_ON) 
                 && AWGHSBConnectModeCalCoax->IsRedundant (instance, modeS))
          continue;

        /////////////////////////////////////////////////////////
        // initialize all parameter to LegacyDriver->Connect()
        // with cached values
        //////////////  BELOW  ///////////////////////////////////
        bool             external_offset = false; // kjin
        bool             usr_coax = (CONNECT_ON == AWGHSBConnectStateUsrCoax->GetCache(instance)) ? true : false;
        bool             sys_coax = (CONNECT_ON == AWGHSBConnectStateSysCoax->GetCache(instance)) ? true : false;
        bool             cal_coax = (CONNECT_ON == AWGHSBConnectStateCalCoax->GetCache(instance)) ? true : false;

        AWGHSB_CONN_TYPE conn = AWGHSB_CONN_MAX;

	if (usr_coax)
	  {
	    conn =  AWGHSB_CONN_COAX_USER;
	  }
	else if (sys_coax)
	  {
	    conn =  AWGHSB_CONN_COAX_SYS;
	  }
	else if (cal_coax)
	  {
	    conn =  AWGHSB_CONN_COAX_CAL;
	  }

	else if (DSP_MODE_SE == AWGHSBConnectModeDUT->GetCache(instance))
        {
          switch (instance % 4)
          {
            case 0: conn = AWGHSB_CONN_DUT_SE_P_A; break;
            case 1: conn = AWGHSB_CONN_DUT_SE_N_A; break;
            case 2: conn = AWGHSB_CONN_DUT_SE_P_B; break;
            case 3: conn = AWGHSB_CONN_DUT_SE_N_B; break;
          }
        }
        else if (DSP_MODE_DIFF == AWGHSBConnectModeDUT->GetCache(instance))
        {
          switch (instance % 4)
          {
            case 0:
            case 1: conn = AWGHSB_CONN_DUT_DIFF_A; break;
            case 2:
            case 3: conn = AWGHSB_CONN_DUT_DIFF_B; break;
          }
        }
        ///////////    ABOVE  /////////////////////////////////////
        // initialize all parameter to LegacyDrier->Connect() 
        // with cached values
        //////////////////////////////////////////////////////////


        //  only the modified params are changed before calling
        //  LegacyDriver->Connect()
	if (DSP_TO_DUT == pathS)
        {
          if (DSP_MODE_SE == modeS)
          {
            switch (instance % 4)
            {
              case 0: conn = AWGHSB_CONN_DUT_SE_P_A; break;
              case 1: conn = AWGHSB_CONN_DUT_SE_N_A; break;
              case 2: conn = AWGHSB_CONN_DUT_SE_P_B; break;
              case 3: conn = AWGHSB_CONN_DUT_SE_N_B; break;
            }
          }
          else if (DSP_MODE_DIFF == modeS)
          {
            switch (instance % 4)
            {
              case 0:
              case 1: conn = AWGHSB_CONN_DUT_DIFF_A; break;
              case 2:
              case 3: conn = AWGHSB_CONN_DUT_DIFF_B; break;
            }
          }
        } 
	else if ( DSP_ABUS_TO_DUT == st.Mode)
	{
          if (DSP_MODE_SE == st.Mode)
          {
            switch (instance % 4)
            {
              case 0: conn = AWGHSB_CONN_DUT_SE_P_A_ABUS_1; break;
              case 1: conn = AWGHSB_CONN_DUT_SE_N_A_ABUS_3; break;
              case 2: conn = AWGHSB_CONN_DUT_SE_P_B_ABUS_1; break;
              case 3: conn = AWGHSB_CONN_DUT_SE_N_B_ABUS_3; break;
            }
          }
          else if (DSP_MODE_DIFF == st.Mode)
          {
            switch (instance % 4)
            {
              case 0:
              case 1: conn = AWGHSB_CONN_DUT_DIFF_A_ABUS_1_3; break;
              case 2:
              case 3: conn = AWGHSB_CONN_DUT_DIFF_B_ABUS_1_3; break;
            }
          }
	}
        else if (DSP_TO_COAX1 == pathS)
        {
	    conn =  AWGHSB_CONN_COAX_USER;
          usr_coax = true;
        }
        else if (DSP_TO_COAX2 == pathS)
        {
	  conn =  AWGHSB_CONN_COAX_SYS;
          sys_coax = true;
        }
        else if (DSP_TO_COAX3 == pathS)
        {
	  conn =  AWGHSB_CONN_COAX_CAL;
          cal_coax = true;
        }
        
        //kjin there also is path to external offset  conn = 'external offset'-revisit
        if ( STISTATUS_OK == LegacyDriver->Connect((*ipin).GetBoardSlot(),   
                                                   (*ipin).GetBoardChannel(),
                                                   conn, 
                                                   AWGHSB_RANGE_NO_CHANGE, 
                                                   AWGHSB_FILTER_NO_CHANGE, 
                                                   external_offset,
                                                   usr_coax,
                                                   sys_coax,
                                                   cal_coax) )
        {
          
            #ifdef TRACE_AWGHSB
            printf("TRACE[AWGHSB] => Calling LegacyDriver->Connect(slot=%d, channel=%d, connType=%d, RANGE_NO_CHANGE, FILTER_NO_CHANGE, user=%s, sys=%s, cal=%s)\n",
                   (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), conn,
                   usr_coax ? "true" : "false",
                   sys_coax ? "true" : "false",
                   cal_coax ? "true" : "false");
            #endif

#if 0
	    // post delay appropriately
	    if ( usr_coax || sys_coax || cal_coax )
	    {
	      DelayManager->QueueSystemDelay(100.0e-3);
	    }
	    else
#endif
	    {
	      DelayManager->QueueSystemDelay(  1.0e-3);
	    }
                            
            // cache path and mode
            if (pathS == DSP_TO_DUT)
            {
				if (DSP_MODE_DIFF == modeS)
                {
              		SET_CACHE_2(AWGHSBConnectStateDUT, instance, CONNECT_ON);
              		SET_CACHE_2(AWGHSBConnectModeDUT,  instance, modeS);
                }
                else
                {
	              	AWGHSBConnectStateDUT->SetCache(instance, CONNECT_ON);
	              	AWGHSBConnectModeDUT->SetCache(instance, modeS);
                }    
            }
            else if (pathS == DSP_ABUS_TO_DUT)
            {
              SET_CACHE_4(AWGHSBConnectStateDUTABUS, instance, CONNECT_ON);
              SET_CACHE_4(AWGHSBConnectModeDUTABUS,  instance, st.Mode);
            }
            else if (pathS == DSP_TO_COAX1)
            {
              SET_CACHE_4(AWGHSBConnectStateUsrCoax, instance, CONNECT_ON);
              SET_CACHE_4(AWGHSBConnectModeUsrCoax,  instance, modeS);
            }
            else if (pathS == DSP_TO_COAX2)
            {
              SET_CACHE_4(AWGHSBConnectStateSysCoax, instance, CONNECT_ON);
              SET_CACHE_4(AWGHSBConnectModeSysCoax,  instance, modeS);
            }
            else if (pathS == DSP_TO_COAX3)
            {
              SET_CACHE_4(AWGHSBConnectStateCalCoax, instance, CONNECT_ON);
              SET_CACHE_4(AWGHSBConnectModeCalCoax,  instance, modeS);
            }
        }
        else
        {
            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to Connect in legacy driver failed",  
                            *((const utl_PinSRec*)ipin), UTL_VOID, 
                            __FILE__, __LINE__); 
        }

		// Lower the range, because if the user calls DSP.SetGain for the analog 
        // gain after changing the connect mode from DIFF to SE, they may get
        // an error from the legacy driver. They are not supposed to do that,
        // but it may happen.
        SET_CACHE_4(AWGHSBRange, instance, 1);
        SET_CACHE_DIRTY_4(AWGHSBRange, instance);
      }

    }

    // UTL_DSP_DISCONNECT_TASK
    void WriteDisconnect (const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& st)
    {
      // loop pins
      bool redundant = true;
      utl_IPinMLIter ipin;
      for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
        // get instance
		int instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
	SITE site   = (*ipin).GetSite();
	UINT pinIdx = (*ipin).GetPinIndex();
	
	DSPConnectPathS pathS = st.Path[site][pinIdx];

        // check for redundancy
        if (pathS == DSPConnectPathS(DSP_TO_DUT)
            && AWGHSBConnectStateDUT->IsRedundant (instance, CONNECT_OFF))
          continue;
        else if (pathS == DSPConnectPathS(DSP_ABUS_TO_DUT)
                 && AWGHSBConnectStateDUTABUS->IsRedundant (instance, CONNECT_OFF))
          continue;
        else if (pathS == DSPConnectPathS(DSP_TO_COAX1)
                 && AWGHSBConnectStateUsrCoax->IsRedundant (instance, CONNECT_OFF))
          continue;
        else if (pathS == DSPConnectPathS(DSP_TO_COAX2)
                 && AWGHSBConnectStateSysCoax->IsRedundant (instance, CONNECT_OFF))
          continue;
        else if (pathS == DSPConnectPathS(DSP_TO_COAX3)
                 && AWGHSBConnectStateCalCoax->IsRedundant (instance, CONNECT_OFF))
          continue;

        // disconnect path
        LegacyDriver->Disconnect((*ipin).GetBoardSlot(), (*ipin).GetBoardChannel());

        SET_CACHE_4(AWGHSBConnectStateDUT    , instance, CONNECT_OFF);
        SET_CACHE_4(AWGHSBConnectStateABUS   , instance, CONNECT_OFF);
        SET_CACHE_4(AWGHSBConnectStateDUTABUS, instance, CONNECT_OFF);
        SET_CACHE_4(AWGHSBConnectStateUsrCoax, instance, CONNECT_OFF);
        SET_CACHE_4(AWGHSBConnectStateSysCoax, instance, CONNECT_OFF);
        SET_CACHE_4(AWGHSBConnectStateCalCoax, instance, CONNECT_OFF);

        SET_CACHE_4(AWGHSBConnectModeDUT    , instance, DSP_MODE_SE);
        SET_CACHE_4(AWGHSBConnectModeABUS   , instance, DSP_MODE_SE);
        SET_CACHE_4(AWGHSBConnectModeUsrCoax, instance, DSP_MODE_SE);
        SET_CACHE_4(AWGHSBConnectModeSysCoax, instance, DSP_MODE_SE);
        SET_CACHE_4(AWGHSBConnectModeCalCoax, instance, DSP_MODE_SE);

	// The legacy disconnect messes with the static output level
        // and we need to mark it dirty, otherwise the redundancy check
        // may skip the next attempt to set it.
        SET_CACHE_DIRTY_4(AWGHSBStaticDC, instance);

		// Lower the range, because if the user calls DSP.SetGain for the analog 
        // gain after changing the connect mode from DIFF to SE, they may get
        // an error from the legacy driver. They are not supposed to do that,
        // but it may happen.
        SET_CACHE_4(AWGHSBRange, instance, 1);
        SET_CACHE_DIRTY_4(AWGHSBRange, instance);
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
// UTL_AWGHSB_PR_GAIN
//-------------------------------------------------------------------------------
//
class UTL_AWGHSB_PR_GAIN : public UTL_PROPERTY_STRUCT_PINML
{
public:

    // constructor
    UTL_AWGHSB_PR_GAIN(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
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
            if ( !AWGHSBPropertyManager->ValidateProperty(UTL_DSP_PR_DIGITAL_GAIN, pins, st.Gain) )
            {
                return false;
            }
        }
        else if ( UTL_DSP_GAIN_ANALOG_TASK == st.Task )
        {
            if ( !AWGHSBPropertyManager->ValidateProperty(UTL_DSP_PR_ANALOG_GAIN, pins, st.Gain) )
            {
                return false;
            }
        }
        else if( UTL_DSP_GAIN_AUTO_TASK == st.Task )
        {
            if ( !AWGHSBPropertyManager->ValidateProperty(UTL_DSP_PR_AUTO_GAIN, pins, st.Gain) )
            {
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
        // get reference to struct
        //
        const UTL_DSP_GAIN_STRUCT& st =(const UTL_DSP_GAIN_STRUCT&) value;

        // Notes: may not need to improve UTL_DSP_GAIN_DIGITAL_TASK (called by RFStartMeasure (Swept 1 or 2 Ports) and RF.SetAWGGain) because LegacyDriver->SetPatternGain() is not one of the biggest time consumer at this time unless it helps SweptS TTR (SPR180569)
        // Notes: improve UTL_DSP_GAIN_ANALOG_TASK (called by RF.Prepare and RF.SetAWGGain) to improve RF.Prepare TTR
        // Notes: no need to improve UTL_DSP_GAIN_AUTO_TASK (RF.SetAWGGain) because it's not internally used by other RF properties
        static bool isUDSProgram(UTL_DRIVER_MANAGER::IsUDSProgram()); // SMC+
        if (!isUDSProgram && UTLRuntimeSupport::GetCompatibilityLevel() > 1 && // no need to worry about compatibility
            UTL_DSP_GAIN_ANALOG_TASK == st.Task) {
            double const gainAnalogSkipVoidValue(AWGHSBAnalogGain->GetSkipVoidValue());
            UtlRangeInfoList utlRangeInfos; // stores utl info
            RangeInfoPtrList rangeInfoPtrs; // stores info to pass down to legacy testscape
            int len(pins.GetNumSRecs()); // must be properly size to avoid reallocation (when utlRangeInfos.size() >= utlRangeInfos.capacity()) otherwise rangeInfoPtrs will contain dangling pointers
            utlRangeInfos.reserve(len);
            rangeInfoPtrs.reserve(len);

            LTXC::Cosmos::BitMask processedInstances;
            utl_IPinMLIter pinItr(pins.Begin());
            utl_IRFloatM1DIter gainItr(st.Gain, pinItr);
            for (; !pinItr.End(); ++pinItr) {
                int const instance(GetAwgInstance(pinItr->GetInstance(), pinItr->GetResource()));
                if (processedInstances[instance]) continue;
#ifdef TRACE_AWGHSB
std::cout<<" "<<__FILE__<<":"<<__LINE__<<":pgid,"<<pinItr->GetPgid()<<", site,"<<pinItr->GetSite()<<", instance,"<<instance<<", name,"<<UTL_GetPinName(*pinItr)<<", gain,"<<(*gainItr)<<std::endl;
#endif
                
                float const gain(*gainItr);
                if (gain == gainAnalogSkipVoidValue)
                    continue; // skip unset gain (this pins is not part of a selected waveform modulation and tone)

                float cachedRange(AWGHSBRange->GetCache(instance)); // obtain cached range
                if (AWGHSB_RANGE_NONE == cachedRange) 
                    cachedRange = 1.0; // if range is not yet cached, just defaulted to 1.0V
                float adjRange(cachedRange * gain); // adjust for analog gain

                // adjust for DUT Impedance
                if (AWGHSBDUTImpedance->GetCache(instance) > 0.0)
                    adjRange *= (1+(AWGHSB_INTERNAL_IMPEDANCE/AWGHSBDUTImpedance->GetCache(instance))) / 2.0;
                else
                    adjRange /= 2.0; 

                if (adjRange != AWGHSBAdjustedRange->GetCache(instance) || gain != AWGHSBAnalogGain->GetCache(instance)) {
                    processedInstances += instance;
                    utlRangeInfos.emplace_back(pinItr->GetBoardSlot(), pinItr->GetBoardChannel(), instance, gain, adjRange, cachedRange);
                    rangeInfoPtrs.push_back(&utlRangeInfos.back().rangeInfo);
                }
            }
#ifdef TRACE_AWGHSB
std::cout<<"utlRangeInfos "<<utlRangeInfos.size()<<"{\n";
for (UtlRangeInfo const &utlRangeInfo : utlRangeInfos)
  std::cout<<"  instance,"<<utlRangeInfo.instance<<", rangeInfo,"<<(&utlRangeInfo.rangeInfo)<<"{slot,"<<utlRangeInfo.rangeInfo.slot<<", pin,"<<utlRangeInfo.rangeInfo.pin<<", range,"<<utlRangeInfo.rangeInfo.range<<"}, gain,"<<utlRangeInfo.gain<<", cachedRange,"<<utlRangeInfo.cachedRange<<std::endl;
std::cout<<"}"<<std::endl;
std::cout<<"rangeInfoPtrs "<<rangeInfoPtrs.size()<<"{";
for (auto rangeInfoPtr : rangeInfoPtrs)
  std::cout<<", "<<rangeInfoPtr;
std::cout<<"}"<<std::endl;
#endif
            if (!rangeInfoPtrs.empty()) {
                // error reporting is global thus global STISTATUS is sufficient
                if (STISTATUS_OK != LegacyDriver->SetRangeParallel(rangeInfoPtrs)) {
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetRangeParallel in legacy driver failed", *AWGHSBPropertyManager->GetCurrentPins(), NO_SITES, "Property", GetName(), "Gain", st.Gain, __FILE__, __LINE__);
                    return;
                }
                DelayManager->QueueSystemDelay(AWGHBS_ANALOG_GAIN_SETTLING_TIME); // Need to account for AWG analog gain settling time // TODO needed?
            }
            // update caches for all pins/sites when there are no errors on any pins/sites
            for (UtlRangeInfo const &utlRangeInfo : utlRangeInfos) {
                // TODO could improve by using PR_PM1D_MUX
                SET_CACHE_4(AWGHSBAnalogGain   , utlRangeInfo.instance, utlRangeInfo.gain);
                SET_CACHE_4(AWGHSBAdjustedRange, utlRangeInfo.instance, utlRangeInfo.rangeInfo.range);
                SET_CACHE_4(AWGHSBRange        , utlRangeInfo.instance, utlRangeInfo.cachedRange);
            }
            return;
        }

        utl_IPinMLIter ipin;
        for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++)
        {
            SITE  siteIndex = (*ipin).GetSite();
			UINT  instance  = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
            UINT  pinIndex  = (*ipin).GetPinIndex();
            UINT  slot      = (*ipin).GetBoardSlot();
            UINT  channel   = (*ipin).GetBoardChannel();
            
            float gain      = st.Gain[siteIndex][pinIndex];

            if ( UTL_DSP_GAIN_DIGITAL_TASK == st.Task ||
	        	 UTL_DSP_GAIN_NO_TYPE_TASK == st.Task)
            {
                if ( STISTATUS_OK == LegacyDriver->SetPatternGain(slot, channel,  gain) )
                {
		            SET_CACHE_4(AWGHSBDigitalGain, instance, gain );

                    #ifdef TRACE_AWGHSB
                    printf("TRACE[AWGHSB] => Calling LegacyDriver->SetPatternGain(slot=%d, channel=%d, gain=%f)\n", slot, channel, gain);
                    #endif
                }
                else
                {
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetPatternGain in legacy driver failed",  
                                    *((const utl_PinSRec*)ipin),  UTL_VOID, 
                                    __FILE__, __LINE__); 
                }
            }
	        else if ( UTL_DSP_GAIN_ANALOG_TASK == st.Task )
            {
                //  obtain cached range
                float cachedRange = AWGHSBRange->GetCache(instance);

				#ifdef TRACE_AWGHSB
				printf("TRACE[AWGHSB] => SetAnalogGain(%f): Cached range %f, Cached AGain: %f\n", gain, cachedRange, AWGHSBAnalogGain->GetCache(instance));
				#endif

                if (AWGHSB_RANGE_NONE == cachedRange) 
                {
                    // if range is not yet cached, just defaulted to 1.0V
                    cachedRange = 1.0;

					#ifdef TRACE_AWGHSB
					printf("TRACE[AWGHSB] => SetAnalogGain() Cached Range dirty\n");
					#endif
                }

                // adjust for analog gain
                float adjRange = cachedRange * gain;
                
                // adjust for DUT Impedance
                if (AWGHSBDUTImpedance->GetCache(instance) > 0.0)
                {
                    adjRange *= (1+(AWGHSB_INTERNAL_IMPEDANCE/AWGHSBDUTImpedance->GetCache(instance))) / 2;
                }
                else
                	adjRange /=2; 

				if (adjRange != AWGHSBAdjustedRange->GetCache(instance) || gain != AWGHSBAnalogGain->GetCache(instance))
				{
					// set range
					if ( STISTATUS_OK == LegacyDriver->SetRange(slot, channel, adjRange) )
					{
						SET_CACHE_4(AWGHSBAnalogGain, instance, gain);
						SET_CACHE_4(AWGHSBAdjustedRange, instance, adjRange);
						SET_CACHE_4(AWGHSBRange, instance, cachedRange);                 
							  
						#ifdef TRACE_AWGHSB
						printf("TRACE[AWGHSB] => SetAnalogGain Adjusting range: range=%f  analogGain=%f  dutImp=%f  adjRange=%f\n",
							   AWGHSBRange->GetCache(instance), AWGHSBAnalogGain->GetCache(instance), AWGHSBDUTImpedance->GetCache(instance), adjRange);
						printf("TRACE[AWGHSB] => SetAnalogGain Calling LegacyDriver->SetRange(slot=%d, channel=%d, range=%f)\n", slot, channel, adjRange);
						#endif

						// Need to account for AWG analog gain settling time
						DelayManager->QueueSystemDelay(AWGHBS_ANALOG_GAIN_SETTLING_TIME);
					}
					else
					{
						UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetRange in legacy driver failed",  
										*((const utl_PinSRec*)ipin),  UTL_VOID, 
										__FILE__, __LINE__); 
					}       
				}
            }
            else if ( UTL_DSP_GAIN_AUTO_TASK == st.Task )
            {
                //  For auto gain, gain is specified as a signed float from -1 to 1
                //  Attempt to achieve requested gain using analog gain first.

                // cache auto gain setting
 	            AWGHSBAutoGain->SetCache( instance, gain );
                
                #ifdef TRACE_AWGHSB
                printf("TRACE[AWGHSB] => Processing DSP AUTO_GAIN of %f\n", gain);
                #endif
      
                float sign = 1;
                float digitalGain = 1;
                float analogGain ;
                float minGain;

                if(gain < 0)
                {
                    sign = -1;
                    gain = -1*gain;
                }

                analogGain = gain;

                //  obtain cached range
                float cachedRange = AWGHSBRange->GetCache(instance);
                if (AWGHSB_RANGE_NONE == cachedRange) 
                {
                    // if range is not yet cached, just default to 1.0V
                    cachedRange = 1.0;
                }

                // adjust for analog gain
                float adjRange = cachedRange * gain;
                
	      	    double dut_impedance = AWGHSBDUTImpedance->GetCache(instance);
      		    double scale_factor = (dut_impedance > 0) ? 
            	                        dut_impedance/(AWGHSB_INTERNAL_IMPEDANCE + dut_impedance): 1;

                // adjust for DUT Impedance
                if (dut_impedance > 0.0)
                {
                    adjRange *= (1+(AWGHSB_INTERNAL_IMPEDANCE/dut_impedance)) / 2;
                }
                else
                	adjRange /=2; 

                // Find the minimum range:
		        double min_range = AWGHSB_MIN_OUTPUT_RANGE * scale_factor;

      		    // Correct for diff mode: 
	  		    if ((AWGHSBConnectStateDUT->GetCache(instance) == CONNECT_ON &&
           		    AWGHSBConnectModeDUT->GetCache(instance) == DSP_MODE_DIFF) ||
          		    (AWGHSBConnectStateABUS->GetCache(instance) == CONNECT_ON &&
           		    AWGHSBConnectModeABUS->GetCache(instance) == DSP_MODE_DIFF))
        		    min_range *= 2;

	      	    //double range = AWGHSBRange->GetCache(instance);
                // Not sure if the range can ever be 0, but just in case...
			    minGain = (cachedRange != 0) ? min_range/cachedRange : AWGHSB_MIN_OUTPUT_RANGE /5;
                
                if (analogGain < minGain)
                {
	                analogGain =  minGain;
                    digitalGain = gain/analogGain;
                }
                
               //Address inversion using digital gain
                digitalGain *= sign;
                
                #ifdef TRACE_AWGHSB
                printf("TRACE[AWGHSB] => Computed analog gain: %f, digital gain: %f, adjRange: %f, min gain %f\n", analogGain, digitalGain, adjRange, minGain);
                #endif

				// set range
				if (analogGain != AWGHSBAnalogGain->GetCache(instance) || adjRange != AWGHSBAdjustedRange->GetCache(instance))
				{
					if ( STISTATUS_OK == LegacyDriver->SetRange(slot, channel, adjRange) )
					{
						SET_CACHE_4(AWGHSBAnalogGain, instance, analogGain);                 
						SET_CACHE_4(AWGHSBAdjustedRange, instance, adjRange);                 
						SET_CACHE_4(AWGHSBRange, instance, cachedRange);                 
							  
						#ifdef TRACE_AWGHSB
						printf("TRACE[AWGHSB] => Set Auto_Gain adjusting range: range=%f  analogGain=%f  dutImp=%f  adjRange=%f\n",
							   AWGHSBRange->GetCache(instance), AWGHSBAnalogGain->GetCache(instance), AWGHSBDUTImpedance->GetCache(instance), adjRange);
						printf("TRACE[AWGHSB] => Set Auto_Gain Calling LegacyDriver->SetRange(slot=%d, channel=%d, range=%f)\n", slot, channel, adjRange);
						#endif
							  
						// Need to account for AWG analog gain settling time
						DelayManager->QueueSystemDelay(AWGHBS_ANALOG_GAIN_SETTLING_TIME);
					}
					else
					{
						UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetRange in legacy driver failed",  
										*((const utl_PinSRec*)ipin),  UTL_VOID, 
										__FILE__, __LINE__); 
					}       
				}

                // set digital gain
                if ( STISTATUS_OK == LegacyDriver->SetPatternGain(slot, channel,  digitalGain) )
                {
		            SET_CACHE_4(AWGHSBDigitalGain, instance, digitalGain );

                    #ifdef TRACE_AWGHSB
                    printf("TRACE[AWGHSB] => Auto_Gain calling LegacyDriver->SetPatternGain(slot=%d, channel=%d, gain=%f)\n", slot, channel, digitalGain);
                    #endif
                }
                else
                {
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetPatternGain in legacy driver failed",  
                                    *((const utl_PinSRec*)ipin),  UTL_VOID, 
                                    __FILE__, __LINE__); 
                }
            }
        }
    }

private:
    struct UtlRangeInfo {
        int const instance;
        RangeInfo rangeInfo; // input variables for testscape
        double const gain;
        double const cachedRange;

        UtlRangeInfo(int slot, int channel, int instance, double gain, double adjRange, double cachedRange) :
            instance(instance),
            rangeInfo(slot, channel, adjRange),
            gain(gain), cachedRange(cachedRange) {
        }
    };
    typedef std::vector<UtlRangeInfo> UtlRangeInfoList;
};


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_SAMPLE_CLOCK
//-------------------------------------------------------------------------------
//
class UTL_AWGHSB_PR_SAMPLE_CLOCK : public UTL_PROPERTY_STRUCT_PINML
{
public:

  // constructor
  UTL_AWGHSB_PR_SAMPLE_CLOCK(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
    : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
  {

  }

  // validate
  //
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
  {

    // get reference to struct
    //
    const UTL_DSP_SAMPLE_CLOCK_STRUCT& st =(const UTL_DSP_SAMPLE_CLOCK_STRUCT&) value;

    if ( UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK == st.Task )
    {
#if 0
      if ( !AWGHSBPropertyManager->ValidateProperty(UTL_DSP_PR_SAMPLE_CLOCK_SOURCE, pins, st.Source) )
      {
          return false;
      }
#endif
      return true;
    }
    else if ( UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK == st.Task )
    {
      return true;
    }
    else
    {
      // report invalid task and return not valid
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      return false;
    }
    
    return  true;
  }

  // validate (hardware type)
  //
  bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
  {
    bool status = false;

    // get reference to struct
    //
    const UTL_DSP_SAMPLE_CLOCK_STRUCT& st =(const UTL_DSP_SAMPLE_CLOCK_STRUCT&) value;

    if ( UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK == st.Task )
    {
      if ( AWGHSBSampleClockSource->Validate( hw_type, st.Source ) )
      {
        status = true;
      }
      else
      {
        status = false;
      }
    }
    else if ( UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK == st.Task )
    {
      status = true;
    }
    else
    {
      // report invalid task and return not valid
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      status = false;
    }
    
    return status;
  }


// write
//
void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    // get reference to struct
    //
    const UTL_DSP_SAMPLE_CLOCK_STRUCT& st =(const UTL_DSP_SAMPLE_CLOCK_STRUCT&) value;

    if ( UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK == st.Task )
    {
    
      utl_IPinMLIter ipin; // Only program each instance once: pins.Begin(Remove) == Remove redundant instances
      for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++) {
        UINT    slot     = (*ipin).GetBoardSlot();
        UINT 	instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
	    
	    if (!AWGHSBSampleClockSource->IsRedundant(instance, st.Source))
	    {
		AWGHSB_CLKSEL legacyClockSource = AWGHSB_CLKSEL_NONE;

                // Translate the clock settings to hardware enumeration
                if (st.Source == DSP_CLOCK_INTERNAL) legacyClockSource = AWGHSB_CLKSEL_DDS;
                else
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid clock source", 
				    *((const utl_PinSRec*)ipin), UTL_VOID, __FILE__, __LINE__);
                    continue;
                }
                #ifdef TRACE_AWGHSB
                    printf("TRACE[AWGHSB]=> Calling LegacyDriver->SelectClock(%d, %d)\n", slot, legacyClockSource);
                #endif

		if ( STISTATUS_OK == LegacyDriver->SelectClock(slot, legacyClockSource) )
		{
		    SET_CACHE_4(AWGHSBSampleClockSource, instance, st.Source );
		}
		else
		{
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SelectClock in legacy driver failed", 
				    *((const utl_PinSRec*)ipin), UTL_VOID, __FILE__, __LINE__);
		}
	    }
	}
    }
}

};



//=========================================================================================================================// 
// UNISON GDT CLASS 
//=========================================================================================================================// 
 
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
        #ifdef TRACE_AWGHSB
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

        #ifdef TRACE_AWGHSB
            printf("TRACE_AWGHSB => Entering AWGHSB_GDT_Instrument::InitializeSpecific ()\n"); 
        #endif 
 
        //Register GDT panel for awghsb
        if ( GetHardwareType() == AWGHSBDriver->HWTypeSWGHSB )
        {
            //Register GDT panel for swghsb
            RegisterPanel("awghsb",                
                          AWGHSB_GDT_PANEL_MAIN,
                          new UTL_GDT_PANEL("GDT_SWGHSB_Link", "SwgHsb.xml", "swghsb", AWGHSBDriver->HWTypeSWGHSB));

            isSwghsb = true;

            #ifdef TRACE_AWGHSB
                printf("TRACE_AWGHSB ==> AWGHSB_GDT_Instrument::InitializeSpecific () -- Registered GDT Panel for SWGHSB\n"); 
            #endif 
        }
        else if ( GetHardwareType() == AWGHSBDriver->HWTypeAWGHSB_BL2 )
        {
            RegisterPanel("awghsb",
                          AWGHSB_GDT_PANEL_MAIN,
                          new UTL_GDT_PANEL("GDT_AWGHSB_Link", "AwgHsb_BL2.xml", "awghsb_bl2", AWGHSBDriver->HWTypeAWGHSB_BL2)); 

            isAwghsbBaseline2 = true;

            #ifdef TRACE_AWGHSB
                printf("TRACE_AWGHSB ==> AWGHSB_GDT_Instrument::InitializeSpecific () -- Registered GDT Panel for AWGHSB BASELINE 2\n"); 
            #endif 
        }
        else if ( GetHardwareType() == AWGHSBDriver->HWTypeAWGHSB_BL3 )
        {
            RegisterPanel("awghsb",
                          AWGHSB_GDT_PANEL_MAIN,
                          new UTL_GDT_PANEL("GDT_AWGHSB_Link", "AwgHsb_BL3.xml", "awghsb_bl3", AWGHSBDriver->HWTypeAWGHSB_BL3)); 

            isAwghsbBaseline3 = true;

            #ifdef TRACE_AWGHSB
                printf("TRACE_AWGHSB ==> AWGHSB_GDT_Instrument::InitializeSpecific () -- Registered GDT Panel for AWGHSB BASELINE 3\n"); 
            #endif 
        }
        else // defaults to baseline 2; assumption: no board lower than baseline 2 is in use
        {
            RegisterPanel("awghsb",
                          AWGHSB_GDT_PANEL_MAIN,
                          new UTL_GDT_PANEL("GDT_AWGHSB_Link", "AwgHsb_BL2.xml", "awghsb_BL2", AWGHSBDriver->HWTypeAWGHSB)); 

            isAwghsb = true;

            #ifdef TRACE_AWGHSB
                printf("TRACE_AWGHSB ==> AWGHSB_GDT_Instrument::InitializeSpecific () -- Registered GDT Panel for AWGHSB\n"); 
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
        //        LoadEnum(DSP_GDT_PR_CLOCK_SOURCE, 1, "DSP_CLOCK_DUT",      DSP_CLOCK_DUT); 
        
       // Load the valid AWGHSB enumerations for filter. 
        LoadEnum(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, 0, "BYPASS",   DSP_FILTER_BYPASS); 
        LoadEnum(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, 1, "LOW_PASS", DSP_FILTER_LOW_PASS); 
        

#ifdef TRACE_AWGHSB
    printf("TRACE_AWGHSB => Leaving AWGHSB_GDT_Instrument::InitializeSpecific\n"); 
#endif 
    
  } 
}; 






//-------------------------------------------------------------------------------
// AWGHSB_DRIVER::AWGHSB_DRIVER()
//-------------------------------------------------------------------------------
AWGHSB_DRIVER::AWGHSB_DRIVER() : UTL_DRIVER("awghsb", "dsp", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
#ifdef TRACE_AWGHSB
    printf("TRACE[AWGHSB] =====> Entering AWGHSB_DRIVER::AWGHSB_DRIVER\n");
    #endif
		
    // register all supported hardware types
  HWTypeAWGHSB     = RegisterHardwareType(LTXC::UTL_HWTYPE_AWGHSB);
  HWTypeAWGHSB_BL2 = RegisterHardwareType(LTXC::UTL_HWTYPE_AWGHSB_BL2);
  HWTypeAWGHSB_BL3 = RegisterHardwareType(LTXC::UTL_HWTYPE_AWGHSB_BL3);
  HWTypeSWGHSB     = RegisterHardwareType(LTXC::UTL_HWTYPE_SWGHSB);

#ifdef TRACE_AWGHSB
    printf("TRACE[AWGHSB] => Registered supported hardware type 'AWGHSB'     %d\n", HWTypeAWGHSB);
    printf("TRACE[AWGHSB] => Registered supported hardware type 'AWGHSB_BL2' %d\n", HWTypeAWGHSB_BL2);
    printf("TRACE[AWGHSB] => Registered supported hardware type 'AWGHSB_BL3' %d\n", HWTypeAWGHSB_BL3);
    printf("TRACE[AWGHSB] => Registered supported hardware type 'SWGHSB'     %d\n", HWTypeSWGHSB);
    printf("TRACE[AWGHSB] =====> Exiting AWGHSB_DRIVER::AWGHSB_DRIVER\n");
#endif
}

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_MARKER 
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_MARKER : public UTL_PROPERTY_STRUCT_PINML
{

private:

    void WriteLoadMarker    (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st);
    void WriteClearMarker   (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st);
    void WriteEnableMarker  (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st);
    void WriteDisableMarker (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st);

public:

    // constructor
    UTL_AWGHSB_PR_MARKER(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
      : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    { }
  
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;

    void Write    (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};


// validate
bool UTL_AWGHSB_PR_MARKER::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  bool status = true;
  
  for (utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ipin++)
    {
      // only valid for awghsb_bl3 or swghsb
      int     hwType      = (*ipin).GetHardwareType();
      if ( (hwType != AWGHSBDriver->HWTypeAWGHSB_BL3)
	   && (hwType != AWGHSBDriver->HWTypeSWGHSB) )
	{
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
			  "Requires SWGHSB or AWGHSB baseline 3 or greater to support markers", 
			  UTL_VOID, NO_SITES, "Hardware Type",
			  StringS(ResourceManager->GetHardwareTypeName(hwType)), __FILE__, __LINE__);
	  return false;
	}
    }

  // get reference to struct
  const UTL_DSP_MARKER_STRUCT& st =(const UTL_DSP_MARKER_STRUCT&) value;
  
  // validate tasks
  if ( UTL_DSP_MARKER_READ_TASK      == st.Task )
    {
      // invalid tasks for AWGHSB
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
			  // invalid tasks for AWGHSB
			  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			  return false;
			}
		}
    }

  return true;
}

// validate (hardware type)
bool UTL_AWGHSB_PR_MARKER::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
  // validate hardware
  if ( (hwType != AWGHSBDriver->HWTypeAWGHSB_BL3)
       && (hwType != AWGHSBDriver->HWTypeSWGHSB) )
    {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "Requires SWGHSB or AWGHSB baseline 3 or greater to support markers", 
                      UTL_VOID, NO_SITES, "Hardware Type",
		      StringS(ResourceManager->GetHardwareTypeName(hwType)), __FILE__, __LINE__);
      return false;
    }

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
			  // invalid tasks for AWGHSB
			  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			  return false;
			}
		}
    }

  return true;
}


// UTL_DSP_MARKER_LOAD_TASK
void UTL_AWGHSB_PR_MARKER::WriteLoadMarker (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st)
{
    // get waveform
    UTL_DSP_WAVEFORM* waveform = (UTL_DSP_WAVEFORM*)(st.Waveform);
  
    // get trigger struct
    const UTL_DSP_MARKER_STRUCT& markerStruct = (const UTL_DSP_MARKER_STRUCT&)(st);
  
    // loop pins
    utl_IPinMLIter ipin; // Only program each instance once: pins.Begin(Remove) == Remove redundant instances
    for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++) {
        ULONG markerLocation = markerStruct.Data[(*ipin).GetSite()][(*ipin).GetPinIndex()][0];
        BOOL  singleShot     = markerStruct.SingleShot;      
      
        if (STISTATUS_ERROR == LegacyDriver->LoadMarker((*ipin).GetBoardSlot(), 
                                                        (*ipin).GetBoardChannel(),
                                                        (const char*)waveform->GetName(),
                                                        markerLocation,
                                                        singleShot))
        {
            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to LoadMarker in legacy driver failed",  
                            *((const utl_PinSRec*)ipin), UTL_VOID, 
                            __FILE__, __LINE__); 
        }
    }
}


// UTL_DSP_MARKER_CLEAR_TASK
void UTL_AWGHSB_PR_MARKER::WriteClearMarker (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st)
{
    // get waveform
    UTL_DSP_WAVEFORM* waveform = (UTL_DSP_WAVEFORM*)(st.Waveform);
  
    // loop pins
    utl_IPinMLIter ipin; // Only program each instance once: pins.Begin(Remove) == Remove redundant instances
    for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++) {
        if (STISTATUS_ERROR == LegacyDriver->ClearMarker ((*ipin).GetBoardSlot(),
                                                       (*ipin).GetBoardChannel(),
                                                       (const char*)waveform->GetName()) )
        {
            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ClearMarker in legacy driver failed",  
                            *((const utl_PinSRec*)ipin), UTL_VOID, 
                            __FILE__, __LINE__); 
        }
    }
}

// UTL_DSP_MARKER_ENABLE_TASK
void UTL_AWGHSB_PR_MARKER::WriteEnableMarker (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st)
{
    // loop pins
    utl_IPinMLIter ipin; // Only program each instance once: pins.Begin(Remove) == Remove redundant instances
    for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++) { 
		int  instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
        if (STISTATUS_ERROR == LegacyDriver->EnableMarker ((*ipin).GetBoardSlot(), (*ipin).GetBoardChannel()) )
        {
	    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to EnableMarker in legacy driver failed",  
                            *((const utl_PinSRec*)ipin), UTL_VOID, 
                            __FILE__, __LINE__); 
        }
	else
	{
	    SET_CACHE_4(AWGHSBMarkerState, instance, true);               // marker enabled
	}
    }
}

// UTL_DSP_MARKER_DISABLE_TASK
void UTL_AWGHSB_PR_MARKER::WriteDisableMarker (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st)
{
    // loop pins
    utl_IPinMLIter ipin; // Only program each instance once: pins.Begin(Remove) == Remove redundant instances
    for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++) {
		int  instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
        if (STISTATUS_ERROR == LegacyDriver->DisableMarker ((*ipin).GetBoardSlot(), (*ipin).GetBoardChannel()) )
        {
	    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to DisableMarker in legacy driver failed",  
                            *((const utl_PinSRec*)ipin), UTL_VOID, 
                            __FILE__, __LINE__); 
        }
	else
	{
	    SET_CACHE_4(AWGHSBMarkerState, instance, false);               // marker disabled
	}
    }
}
// UTL_DSP_MARKER_GET_STATE_TASK
//
void WriteGetState (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st)
{
	//	nothing needed here
}

// write
void UTL_AWGHSB_PR_MARKER::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  // get reference to struct
  const UTL_DSP_MARKER_STRUCT& st = (const UTL_DSP_MARKER_STRUCT&) value;
  
  if ( UTL_DSP_MARKER_LOAD_TASK == st.Task )
    {
      WriteLoadMarker (pins, st);            
    }
  else if ( UTL_DSP_MARKER_CLEAR_TASK == st.Task )
    {
      WriteClearMarker (pins, st);
    }
  else if ( UTL_DSP_MARKER_ENABLE_TASK == st.Task )
    {
      WriteEnableMarker(pins, st);
    }
  else if ( UTL_DSP_MARKER_DISABLE_TASK  == st.Task )
    {
      WriteDisableMarker(pins, st);
    }
  else if ( UTL_DSP_MARKER_GET_STATE_TASK  == st.Task )
    {
      WriteGetState(pins, st);
    }
}


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_PREPARE
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_PREPARE: public UTL_PROPERTY_INT_PINML
{

private:
    int const maxBoards;
	bool isSequence;


    void PrepareFilter            (UINT slot, UINT channel, UINT instance, int hwType, UTL::DSP_FILTER_TYPE filterType, float filterFrequency);
    void PrepareRange             (UINT slot, UINT channel, UINT instance, float range);
    void PrepareUpconversion      (UINT slot, UINT channel, UINT instance);

    void PrepareSequence (const utl_IPinML& pins);
    void PrepareWaveform (const utl_IPinML& pins);

public:   

    // constructor
    UTL_AWGHSB_PR_PREPARE (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxBoards) 
      : UTL_PROPERTY_INT_PINML(property_id, description), maxBoards(maxBoards), isSequence(false)
    { }
  
    bool Validate (const utl_IPinML& pins, const int& value) const;
    bool Validate (int hw_type, int pin_index, const int& value) const;

    void Write (const utl_IPinML& pins, const int& value) ;

	/// Sets the global "isSequence" flag (used in the Prepare for Start ). If true sequence is prepared else waveform is prepared.
	void SetIsSequence(bool status) { isSequence = status; }

	/// Returns the global prepared flag (used in Start.
	bool GetIsSequence() const { return isSequence; }
};


bool UTL_AWGHSB_PR_PREPARE::Validate (const utl_IPinML& pins, const int& value) const
{
    #ifdef TRACE_AWGHSB
    printf("TRACE[AWGHSB] => PR_PREPARE::Validate()\n");
    #endif
  
    // get waveform manager instance
    UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
    if (!waveform_manager)
      return false;
  
    // get first selected sequence, if any
    UTL_CONST_SEQUENCE_ITERATOR iSeq;
    UTL_DSP_SEQUENCE* sequence = dynamic_cast<UTL_DSP_SEQUENCE*>(waveform_manager->GetFirstSelectedSequence(iSeq));
  
    // loop thru selected sequences and validate'em    
    if ( sequence )
    {
        utl_IPinML swgPins = UTL_GetInternalPinML(sequence->GetSelectedPins());
        utl_HWAttr attr = swgPins.GetHWTypes();
        if (!(attr.Contains(AWGHSBDriver->HWTypeSWGHSB)))
            {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Sequence capability not available", 
                            UTL_VOID, NO_SITES, 
                            "Property", this->GetName(), 
                            __FILE__, __LINE__);
            return false;
            }
        

        #ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => \tValidating Sequence '%s'\n", (const char*)sequence->GetName());
        #endif

        do 
        {
            // check range
            if (!AWGHSBRange->Validate(swgPins, FloatM1D(swgPins.GetNumPins(), sequence->GetRange())))
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
                return false;
            }
            if (!AWGHSBSampleRate->Validate(swgPins, FloatM1D(swgPins.GetNumPins(), sequence->GetSampleRate())))
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid SampleRate", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
                return false;
            }

            // check for SineWaveform as wavelet
            UTL_DSP_WAVELET*  waveletPtr;
            UTL_DSP_WAVEFORM* waveformPtr;
            for (int idx = 0; idx < sequence->GetWaveletCount(); idx++)
            {                                                                 
                waveletPtr  = dynamic_cast<UTL_DSP_WAVELET*> (sequence->GetWavelet(idx));
                waveformPtr = dynamic_cast<UTL_DSP_WAVEFORM*>(waveletPtr->GetWaveform());

                if ( waveformPtr->GetType() == UTL_WAVEFORM_TYPE_SINE )
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Wavelet found in sequence", 
                                    UTL_VOID, NO_SITES, 
                                    "Invalid Wavelet", StringS(waveformPtr->GetName()),
				    "Sequence Name", StringS(sequence->GetName()),
                                    __FILE__, __LINE__);
                    return false;
                }
            }
           
          
        } while (sequence = dynamic_cast<UTL_DSP_SEQUENCE*>(waveform_manager->GetNextSelectedSequence(iSeq)));

    }
    else
    {
        // selected is not a sequence, see if any wavform is selected
        UTL_CONST_WAVEFORM_ITERATOR iwave;
        UTL_DSP_WAVEFORM* waveform = (UTL_DSP_WAVEFORM*)(waveform_manager->GetFirstSelectedWaveform(iwave));
      
        do
        {
            utl_IPinML awgPins = UTL_GetInternalPinML(waveform->GetSelectedPins());
            utl_HWAttr attr = awgPins.GetHWTypes();
            //Only validate awg waveforms
            if ((attr.Contains(AWGHSBDriver->HWTypeAWGHSB)) ||
                (attr.Contains(AWGHSBDriver->HWTypeAWGHSB_BL2)) ||
                (attr.Contains(AWGHSBDriver->HWTypeAWGHSB_BL3)) ||
                (attr.Contains(AWGHSBDriver->HWTypeSWGHSB))) 
                {
        
                #ifdef TRACE_AWGHSB
                printf("TRACE[AWGHSB] => \tValidating waveform '%s'\n", (const char*)waveform->GetName());
                #endif
          
                // check range (convert from M to M1D)
                FloatM1D range(awgPins.GetNumPins(), waveform->GetRange());
                if (!AWGHSBPropertyManager->ValidateProperty(UTL_DSP_PR_RANGE, awgPins, range))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
                    return false;
                    }
                
                FloatM1D sampleRate(awgPins.GetNumPins(), waveform->GetSampleRate());
                if (!AWGHSBPropertyManager->ValidateProperty(UTL_DSP_PR_SAMPLE_RATE, awgPins, sampleRate))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Sample Rate", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
                    return false;
                    }
                
                // check points (convert from M to M1D)
                UnsignedM1D points(awgPins.GetNumPins(), waveform->GetPoints());
                if (!AWGHSBPropertyManager->ValidateProperty(UTL_DSP_PR_POINTS, awgPins, points))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Points", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
                    return false;
                    }
                }
            // get next waveform
            waveform = (UTL_DSP_WAVEFORM*)(waveform_manager->GetNextSelectedWaveform(iwave));
        } while (waveform);
    }
  
    // if all ok return valid
    return true;
}

// validate (hardware type)
bool UTL_AWGHSB_PR_PREPARE::Validate (int hw_type, int pin_index, const int& value) const
{
  // get waveform manager instance
  UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
  if (!waveform_manager)
    return false;
  
#ifdef TRACE_AWGHSB
  printf("TRACE[AWGHSB] => PR_PREPARE::Validate(hw_type[%d])\n", hw_type);
#endif
  
  // get first selected sequence, if any
  UTL_CONST_SEQUENCE_ITERATOR iSeq;
  UTL_DSP_SEQUENCE* sequence = dynamic_cast<UTL_DSP_SEQUENCE*>(waveform_manager->GetFirstSelectedSequence(iSeq));
  
  // loop thru selected sequences and validate'em    
  if ( sequence )
    {
#ifdef TRACE_AWGHSB
      printf("TRACE[AWGHSB] => \tValidating sequence '%s'\n", (const char*)sequence->GetName());
#endif
      // if sequence, the hardware has to be swghsb
      if (hw_type != AWGHSBDriver->HWTypeSWGHSB)
        {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Sequence capability not available", 
                          UTL_VOID, NO_SITES, 
                          "Property", this->GetName(), 
                          __FILE__, __LINE__);
          return false;
        }
      
      do 
        {
          // get pin
          PinM& pin = (PinM&)((AWGHSBPropertyManager->GetCurrentPins())[pin_index]);
          
          // check range
          if (!AWGHSBRange->Validate(hw_type, sequence->GetRange()))
            {
              UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
              return false;
            }
          if (!AWGHSBSampleRate->Validate(hw_type, sequence->GetSampleRate()))
            {
              UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid SampleRate", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
              return false;
            }
          
        } while (sequence = dynamic_cast<UTL_DSP_SEQUENCE*>(waveform_manager->GetNextSelectedSequence(iSeq)));
    }
  else
    {
        
      // get pin
      PinM& pin = (PinM&)((AWGHSBPropertyManager->GetCurrentPins())[pin_index]);
      
      // get first selected waveform
      UTL_CONST_WAVEFORM_ITERATOR iwave;
      UTL_DSP_WAVEFORM* waveform = (UTL_DSP_WAVEFORM*)(waveform_manager->GetFirstSelectedWaveform(iwave));
      
      // loop all waveforms
      while(waveform)
        {
#ifdef TRACE_AWGHSB
          printf("TRACE[AWGHSB] => \tValidating_II waveform %s\n", (const char*)waveform->GetName());
#endif
          
          // check range
          if (!AWGHSBRange->Validate(hw_type, waveform->GetRange()))
            {
              UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
              return false;
            }
          if (!AWGHSBSampleRate->Validate(hw_type, waveform->GetSampleRate()))
            {
              UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid SampleRate", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
              return false;
            }
          // check points
          if (!AWGHSBPoints->Validate(hw_type, waveform->GetPoints()))
            {
              UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Points", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
              return false;
            }
          
          // get next waveform
          waveform = (UTL_DSP_WAVEFORM*)(waveform_manager->GetNextSelectedWaveform(iwave));
        }
      
    }    
  // if all ok return valid
  return true;
}




void UTL_AWGHSB_PR_PREPARE::PrepareUpconversion(UINT slot, UINT channel, UINT instance)
{
    if ( TRUE == AWGHSBUpConversionStatus->GetCache(instance) )
    {
        StiAwgHsbBoard*  board  = LegacyDriver->GetBoard (slot);
        StiAwgHsbShadow* shadow = board->GetShadowPtr();

        double clkRate  = shadow->GetClockFreq();
        double carrierFreq = AWGHSBCarrierFrequency->GetCache(instance);

        if ( STISTATUS_ERROR ==  LegacyDriver->SetLoFrequency(slot, channel, carrierFreq, clkRate) )  
        {
            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetLoFrequency in legacy driver failed",  
                        NO_SITES,  UTL_VOID, 
                        __FILE__, __LINE__); 
        }
          
        bool qInverted = (AWGHSBQInversion->GetCache(instance) == DSP_Q_INVERTED) ? true : false;
        if ( STISTATUS_ERROR == LegacyDriver->SetUpconverterQ(slot, channel, qInverted) )
        {
            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetUpconverQ in legacy driver failed",  
                        NO_SITES,  UTL_VOID, 
                        __FILE__, __LINE__); 
        }
#ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => Prepare Upconverter [slot=%d channel=%d]\n", slot, channel);
        printf("TRACE[AWGHSB] ===> Carrier Freq        : %f\n", carrierFreq);
        printf("TRACE[AWGHSB] ===> Dac Rate            : %f\n", clkRate);
        printf("TRACE[AWGHSB] ===> Inverted Q          : %s\n", qInverted ? "TRUE" : "FALSE");
#endif
    }

}

void UTL_AWGHSB_PR_PREPARE::PrepareRange(UINT slot, UINT channel, UINT instance, float range)
{

    // range
    if (!AWGHSBRange->IsRedundant (instance, range))
    {
		// adjust for analog gain
        float adjRange = range * AWGHSBAnalogGain->GetCache(instance);
        
        // adjust for DUT Impedance
        if (AWGHSBDUTImpedance->GetCache(instance) > 0.0)
        {
            adjRange *= (1+(AWGHSB_INTERNAL_IMPEDANCE/AWGHSBDUTImpedance->GetCache(instance)))/2;
        }
        else
        	adjRange /= 2;

        // set range
        if ( STISTATUS_OK == LegacyDriver->SetRange(slot, channel, adjRange) )
        {
           
			SET_CACHE_4(AWGHSBRange, instance, range);                 
			SET_CACHE_4(AWGHSBAdjustedRange, instance, adjRange);                 
                  
            #ifdef TRACE_AWGHSB
            printf("TRACE[AWGHSB] => PrepareRange Adjusting range: range=%f analogGain=%f dutImp=%f adjRange=%f\n",
                   range, AWGHSBAnalogGain->GetCache(instance), AWGHSBDUTImpedance->GetCache(instance), adjRange);
            printf("TRACE[AWGHSB] => PrepareRange Calling LegacyDriver->SetRange(slot=%d, channel=%d, range=%f)\n", slot, channel, adjRange);
            #endif
            
			// Need to account for AWG analog gain settling time
			DelayManager->QueueSystemDelay(AWGHBS_ANALOG_GAIN_SETTLING_TIME);
        }
        else
        {
            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetRange in legacy driver failed",  
                            NO_SITES,  UTL_VOID, 
                            __FILE__, __LINE__); 

        }
    }
}

void UTL_AWGHSB_PR_PREPARE::PrepareFilter(UINT slot, UINT channel, UINT instance, int hwType, UTL::DSP_FILTER_TYPE filterType, float filterFrequency)
{
#if 0
    if ( !AWGHSBFilterFrequency->IsRedundant(instance, filterFrequency ) 
         || !AWGHSBFilterType->IsRedundant(instance, filterType) )
#endif
    {
        STISTATUS     status       = STISTATUS_OK;
        AWGHSB_FILTER awghsbFilter = AWGHSB_FILTER_BYPASS;

        if ( DSP_FILTER_BYPASS == filterType )
        {
            #ifdef TRACE_AWGHSB
            printf("TRACE[AWGHSB] => Calling LegacyDriver->SetFilter(slot=%d, channel=%d, AWGHSB_FILTER_BYPASS)\n", slot, channel);
            #endif
                
            status = LegacyDriver->SetFilter(slot, channel, awghsbFilter);
        }
        else
        {
            if ( (filterFrequency <= 10e6) && (hwType == AWGHSBDriver->HWTypeSWGHSB) )
                awghsbFilter = AWGHSB_FILTER_10MHZ;
            else if ( filterFrequency <= 50e6 )
                awghsbFilter = AWGHSB_FILTER_50MHZ;
            else if ( (filterFrequency <= 70e6) && (hwType != AWGHSBDriver->HWTypeSWGHSB) )
                awghsbFilter = AWGHSB_FILTER_70MHZ;
            else if ( filterFrequency <= 100e6)
                awghsbFilter = AWGHSB_FILTER_100MHZ;
            else
                awghsbFilter = AWGHSB_FILTER_BYPASS;
        
            status = LegacyDriver->SetFilter(slot, channel, awghsbFilter);

#ifdef TRACE_AWGHSB
            if ( (filterFrequency <= 10e6) && (hwType == AWGHSBDriver->HWTypeSWGHSB) )
                printf("TRACE[AWGHSB] => Calling LegacyDriver->SetFilter(slot=%d, channel=%d, AWGHSB_FILTER_10MHZ)\n", slot, channel);
            else if (filterFrequency <= 50e6)
                printf("TRACE[AWGHSB] => Calling LegacyDriver->SetFilter(slot=%d, channel=%d, AWGHSB_FILTER_50MHZ)\n", slot, channel);
            else if ( (filterFrequency <= 70e6) && (hwType != AWGHSBDriver->HWTypeSWGHSB) )
                printf("TRACE[AWGHSB] => Calling LegacyDriver->SetFilter(slot=%d, channel=%d, AWGHSB_FILTER_70MHZ)\n", slot, channel);
            else if (filterFrequency <= 100e6)
                printf("TRACE[AWGHSB] => Calling LegacyDriver->SetFilter(slot=%d, channel=%d, AWGHSB_FILTER_100MHZ)\n", slot, channel);
            else 
                printf("TRACE[AWGHSB] => Calling LegacyDriver->SetFilter(slot=%d, channel=%d, AWGHSB_FILTER_BYPASS)\n", slot, channel);
#endif
        }
              
        if ( STISTATUS_OK == status )
        {
            if ( awghsbFilter == AWGHSB_FILTER_BYPASS ) 
            {
	        SET_CACHE_4(AWGHSBFilterType,      instance, DSP_FILTER_BYPASS);
                SET_CACHE_4(AWGHSBFilterFrequency, instance, 200e6);
            }
            else
            {
	        SET_CACHE_4(AWGHSBFilterType,      instance, DSP_FILTER_LOW_PASS);
                SET_CACHE_4(AWGHSBFilterFrequency, instance, filterFrequency);
            }
        }
        else
        {
            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetFilter in legacy driver failed",  
                            NO_SITES,  UTL_VOID, 
                            __FILE__, __LINE__); 
        }
    }
}

void UTL_AWGHSB_PR_PREPARE::PrepareSequence (const utl_IPinML& pins)
{
    StiAwgHsbBoard*  board;
    StiAwgHsbShadow* shadow;

    // get waveform manager instance
    UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
    if (!waveform_manager)
        return;

    // get first selected sequence
    UTL_CONST_SEQUENCE_ITERATOR iSeq;
    UTL_DSP_SEQUENCE* sequence = dynamic_cast<UTL_DSP_SEQUENCE*>(waveform_manager->GetFirstSelectedSequence(iSeq));
    DSPFilterTypeS seq_filter;


    // loop thru all selected sequences
    while(sequence)
    {
        utl_IPinML swgPins = UTL_GetInternalPinML(sequence->GetSelectedPins());

        // it's a sequence, filter sequence capable hardware
        swgPins.SetFilter(utl_HWAttr(AWGHSBDriver->HWTypeSWGHSB));
          
        // loop all pins and prepare waveform
        utl_IPinMLIter ipin;
        for (ipin = swgPins.Begin() ; !ipin.End() ; ipin++)
        {
            // get pin info
			int  instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
            SITE site     = (*ipin).GetSite();
            UINT slot     = (*ipin).GetBoardSlot();
            UINT channel  = (*ipin).GetBoardChannel();
            UINT pin      = (*ipin).GetPinIndex();
            int  hwType   = (*ipin).GetHardwareType();
            
            // get the total number of wavelets in the sequence
            int waveletCount = sequence->GetWaveletCount();
            
            // loop thru wavelets and add'em
						LegacyDriver->DefineSequence(slot, channel, sequence->GetName());
            for (int idx = 0; idx < waveletCount; idx++)
            {                                                                 
                UTL_DSP_WAVELET*       waveletPtr     = dynamic_cast<UTL_DSP_WAVELET*> (sequence->GetWavelet(idx));
                DSPSequenceSetupStruct waveletSetup   = waveletPtr->GetSettings();
                DSPTriggerTypeS        endTriggerType = waveletSetup.EndTriggerType[site];
                DSPJumpModeS           jumpMode       = waveletSetup.JumpMode[site];
                DSP_SEQUENCER_FLAG     sequencerFlag  = waveletSetup.Flag[site];
                unsigned               flagsValue;
#if 1
                bool                   notInPhase        = waveletSetup.NotInPhase[site];
                unsigned               repeatCount       = waveletSetup.RepeatCount[site];
                unsigned               extraSamples      = waveletSetup.ExtraSamples[site];
                unsigned               loopCount         = waveletSetup.LoopCount[site]; 
                bool                   enableMarkers     = waveletSetup.EnableMarkers[site];
                bool                   singleShotMarkers = waveletSetup.SingleShotMarkers[site];
                bool                   enableJump        = waveletSetup.EnableJump[site];
                bool                   flagValue         = waveletSetup.FlagValue[site];
                unsigned               allFlagsVal       = waveletSetup.AllFlagsValue[site];
                
#else  //this used to work, but now crashes - stick to above for now unless some performance issues arise
                  
                utl_IRBoolMIter        iFlagVal     (waveletSetup.FlagValue,         ipin);
                utl_IRUnsignedMIter    iRepeatCount (waveletSetup.RepeatCount,       ipin);
                utl_IRUnsignedMIter    iAllFlagsVal (waveletSetup.AllFlagsValue,     ipin);
                utl_IRBoolMIter        iNotInPhase  (waveletSetup.NotInPhase,        ipin);
                utl_IRUnsignedMIter    iExtraSamples(waveletSetup.ExtraSamples,      ipin);
                utl_IRUnsignedMIter    iLoopCount   (waveletSetup.LoopCount,         ipin);
                utl_IRBoolMIter        iEnableMarker(waveletSetup.EnableMarkers,     ipin);
                utl_IRBoolMIter        iSingleShot  (waveletSetup.SingleShotMarkers, ipin);
                utl_IRBoolMIter        iEnableJump  (waveletSetup.EnableJump,        ipin);
#endif      
                  
                switch (sequencerFlag)
                {
                    case DSP_SEQUENCER_FLAG_ALL:  flagsValue = allFlagsVal;                  break;
                    case DSP_SEQUENCER_FLAG_NONE: flagsValue = 0x00000000;      break;
                    case DSP_SEQUENCER_FLAG_1:    flagsValue = (flagValue ? 0x1 : 0x0);      break;
                    case DSP_SEQUENCER_FLAG_2:    flagsValue = (flagValue ? 0x1 : 0x0) << 1; break;
                    case DSP_SEQUENCER_FLAG_3:    flagsValue = (flagValue ? 0x1 : 0x0) << 2; break;
                    case DSP_SEQUENCER_FLAG_4:    flagsValue = (flagValue ? 0x1 : 0x0) << 3; break;
                    case DSP_SEQUENCER_FLAG_5:    flagsValue = (flagValue ? 0x1 : 0x0) << 4; break;
                    case DSP_SEQUENCER_FLAG_6:    flagsValue = (flagValue ? 0x1 : 0x0) << 5; break;
                    case DSP_SEQUENCER_FLAG_7:    flagsValue = (flagValue ? 0x1 : 0x0) << 6; break;
                    case DSP_SEQUENCER_FLAG_8:    flagsValue = (flagValue ? 0x1 : 0x0) << 7; break;
                }
                  
#ifdef TRACE_AWGHSB
                printf("\nTRACE[AWGHSB] =>\tslot:%d  channel:%d  site: %d  Adding pattern '%s' as wavelet '%s' to sequence '%s'\n", 
                       slot, channel, site, 
                       (const char*)waveletSetup.WaveformName, (const char*)waveletSetup.WaveletName[site], (const char*)sequence->GetName());
                  
                printf("TRACE[AWGHSB] =>\t\tload sequence '%s' with pattern '%s' start %s in phase\n", 
                       (const char*)sequence->GetName(), (const char*)waveletSetup.WaveformName, (notInPhase) ? "NOT" : "");
                
                if (strlen(waveletSetup.WaveletName[site]))
                    printf("TRACE[AWGHSB] =>\t\t\t ... as wavelet '%s'\n", (const char*)waveletSetup.WaveletName[site]);
                  
                if (repeatCount)
                    printf("TRACE[AWGHSB] =>\t\t\t ... repeat %d ", repeatCount);            
                else
                    printf("TRACE[AWGHSB] =>\t\t\t ... repeat infinite ");
                
                if (extraSamples)
                    printf("plus %d samples\n", extraSamples);            
                else
                    printf("\n");
                  
                if (strlen(waveletSetup.LoopToWavelet[site]))
                    printf("TRACE[AWGHSB] =>\t\t\t ... loop %d to %s\n", loopCount, (const char*)waveletSetup.LoopToWavelet[site]);
                  
                if (DSP_TRIGGER_NONE != endTriggerType)
                {
                    printf("TRACE[AWGHSB] =>\t\t\t ... end on trigger");
                    if ( DSP_TRIGGER_NEXT == endTriggerType )
                        printf("%s", (DSP_JUMP_IMMEDIATE == jumpMode) ? " immediate" : " seamless");
                    printf("\n");
                }
                  
                if (enableJump)
                    printf("TRACE[AWGHSB] =>\t\t\t ... sequencer jump\n");
                  
                if ( sequencerFlag == DSP_SEQUENCER_FLAG_ALL )
                    printf("TRACE[AWGHSB] =>\t\t\t ... set flags ALL to 0x%08x\n", flagsValue);
                else if ( sequencerFlag == DSP_SEQUENCER_FLAG_NONE )
                    printf("TRACE[AWGHSB] =>\t\t\t ... set flags NONE to 0x%08x\n", flagsValue);
                else
                    printf("TRACE[AWGHSB] =>\t\t\t ... set flag %d to 0x%08x\n", sequencerFlag+1, flagsValue);
                  
                if (enableMarkers)
                {
                      printf("TRACE[AWGHSB] =>\t\t\t ... enable markers %s\n", (singleShotMarkers) ? "SingleShot" : "");
                }
#endif
                  
        // SPR 145778 stipulates that the repeat count cannot be greater than 1023
		if ( repeatCount > 1023 ) 
		{
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "RepeatCount parameter for Wavelet is out of range", *ipin,          
				                     "Wavelet", waveletSetup.WaveformName,
                                     "InvalidValue",    IntS(repeatCount),
                                     "Min",  IntS(0),
                                     "Max",  IntS(1023),
                                     __FILE__, __LINE__);
		    continue;
		}

		if ( (extraSamples > 3) && (extraSamples < 4096) )  // valid extraSamples specified
		{
		    repeatCount += 1;
		}
		else if (extraSamples == 0)  
		{
		}
		else
		{
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "ExtraSamples parameter for Wavelet is out of range", *ipin,          
				                     "Wavelet", waveletSetup.WaveformName,
                                     "InvalidValue",    IntS(extraSamples),
                                     "Min",  IntS(4),
                                     "Max",  IntS(4095),
                                     __FILE__, __LINE__);
		    return;
		}

        // 0xFFFF is max for loopCount, but 1 gets added on in legacy driver
		// it will wrap around (often to zero) and looping will not work if bigger than 0xFFFE

        // SPR 145778 stipulates that the loop count cannot be greater than 1022
		if ( loopCount > 1022 ) 
		{
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "LoopCount parameter for Wavelet is out of range", *ipin,          
				     "Wavelet", waveletSetup.WaveformName,
                                     "InvalidValue",    IntS(loopCount),
                                     "Min",  IntS(0),
         //                            "Max",  IntS(65534),
                                     "Max",  IntS(1022),
                                     __FILE__, __LINE__);
		    continue;
		}
                  
                LegacyDriver->CreateSequenceWaveName(slot,                                                   //UINT slot
                                                     channel,                                                //UINT pin                        
                                                     (const char*)(waveletSetup.WaveformName),               //const char* name, 
                                                     notInPhase,                                             //BOOL addressReset,  
                                                     (USHORT)repeatCount,                                    //USHORT repeat, 
                                                     (ULONG) extraSamples,                                   //ULONG stopOffset,  
                                                     enableMarkers,                                          //BOOL enabledMarker, 
                                                     singleShotMarkers,                                      //BOOL singleShot,     
                                                     (USHORT)loopCount,                                      //USHORT loopCount, 
                                                     strlen(waveletSetup.LoopToWavelet[site]) ? (const char*)waveletSetup.LoopToWavelet[site] : (const char *)NULL,
                                                     (DSP_TRIGGER_NONE   != endTriggerType) ? true : false,  //BOOL endTriggered,      
                                                     (DSP_JUMP_IMMEDIATE == jumpMode      ) ? true : false,  //BOOL immediate,
                                                     enableJump,                                             //BOOL seqJump,    
                                                     (USHORT)flagsValue,                                     //USHORT setFlags, 
                                                     (USHORT)~flagsValue,                                    //USHORT rstFlags,             
                                                     strlen(waveletSetup.WaveletName[site]) ? (const char *)waveletSetup.WaveletName[site] : (const char *)NULL);  
            }
            LegacyDriver->EndDefineSequence(slot, channel);
              

#ifdef TRACE_AWGHSB
            printf("\nTRACE[AWGHSB] => PREPARING SEQUENCE '%s'\n", sequence->GetName());
#endif          

            AWGHSBSampleRate->PrepareSampleRate  (slot, instance, sequence->GetSampleRate()[site], false);
	    AWGHSBLowSamplingMode->PrepareLowSampleClockMode(slot, channel, instance, AWGHSBLowSamplingMode->GetCache(instance));
	    AWGHSBInterpolationMode->PrepareInterpolationMode(slot, channel, instance, AWGHSBInterpolationMode->GetCache(instance));

            seq_filter = sequence->GetFilter();
            PrepareFilter      (slot, channel, instance, hwType, seq_filter, sequence->GetFilterFrequency()[site] );
	    //PrepareOffset      (slot, channel, instance, AWGHSBOffsetMode->GetCache(instance), AWGHSBOffset->GetCache(instance)); 
            PrepareRange       (slot, channel, instance, sequence->GetRange()[site]);
            PrepareUpconversion(slot, channel, instance);

            ULONG offset     = 0;                                         // kjin
            BOOL  dual       = false;                                     // kjin
            BOOL  triggered  = (CONNECT_ON == AWGHSBTriggerStatusStart->GetCache(instance)) ? true : false;
            LegacyDriver->Prepare(slot, channel, (const char*)sequence->GetName(), offset, triggered, dual);
              

            // prepare is done, retrieve the sample clock frequency (to be used in GDT, debugging, etc...)
            board  = LegacyDriver->GetBoard (slot);
            shadow = board->GetShadowPtr();
            double clkRate  = shadow->GetClockFreq();

            SET_CACHE_4(AWGHSBClockFrequency, instance, clkRate);

#ifdef TRACE_AWGHSB
            printf("TRACE[AWGHSB] => Clock Frequency : %f\n", clkRate);
#endif          

            // set as prepared
            sequence->SetStatus((*ipin).GetPgid(), site, UTL_WAVEFORM_STATUS_PREPARED);

        }
          
        // get next waveform
        sequence = (UTL_DSP_SEQUENCE*)(waveform_manager->GetNextSelectedSequence(iSeq));
    }

    // post delay
    DelayManager->QueueSystemDelay(  1.0e-3);

}

void UTL_AWGHSB_PR_PREPARE::PrepareWaveform (const utl_IPinML& pins)
{
    // get waveform manager instance
    UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
    if (!waveform_manager)
        return;

    const utl_HWAttr awgHwTypes(std::vector<int> { AWGHSBDriver->HWTypeAWGHSB, AWGHSBDriver->HWTypeAWGHSB_BL2, AWGHSBDriver->HWTypeAWGHSB_BL3, AWGHSBDriver->HWTypeSWGHSB });

    int const maxChannels(maxBoards * LTXC::MAX_CHANNELS_PER_BOARD_AWGHSB);
    int  dualChannel[maxBoards];
    bool prepChannel[maxChannels];
    LTXC::Cosmos::BitMask processedInstances;
    for (int boardNum = 0; boardNum < maxBoards; ++boardNum) dualChannel[boardNum]  = 0;
    for (int channel = 0; channel < maxChannels; ++channel)  prepChannel[channel] = false;

    for (utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ipin++) {
        // filter out non-awghsb pins
        int     hwType      = (*ipin).GetHardwareType();
        if (!awgHwTypes.Contains(hwType))
            continue;
	
        // resolve nAP, nAN, nBP, nBN resouces to a single channel
        // i.e>  AWGHSB1AP, AWGHSB1AN, AWGHSB1AP and AWGHSB1AN to a channel #0;
        //       AWGHSB2AP, AWGHSB2AN, AWGHSB2AP and AWGHSB2AN to a channel #1;
        //       etc ....
        UINT channelNum = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() ) >> 2;
        prepChannel[channelNum] = true;
    }

    // iterate thru prepChannel
    // if 2 channels on the same board are to be started, then start DUAL_CHANNEL
    for (int channel=0; channel<maxChannels; channel+=2)
        if ( prepChannel[channel] && prepChannel[channel+1] )
            dualChannel[channel>>1] = 1;

    // Loop all pins and prepare waveform
    for (utl_IPinMLIter ipin = pins.Begin() ; !ipin.End() ; ipin++) {
		int instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
		if (processedInstances[instance]) continue;
		
		processedInstances += instance;
        SITE site    = (*ipin).GetSite();
        UINT slot    = (*ipin).GetBoardSlot();
        UINT channel = (*ipin).GetBoardChannel();
        int  hwType  = (*ipin).GetHardwareType();
#ifdef TRACE_AWGHSB
        std::cout<<" site,"<<site<<", instance,"<<instance<<", name,"<<UTL_GetPinName(*ipin)<<std::endl;
#endif

        // some waves are not associated with AWGHSB
        // only prepare if the wave is for this hwtype
        if (!awgHwTypes.Contains(hwType))
            continue; // maybe for some other hwtype, just continue to next pin

        // get first selected waveform
        UTL_DSP_WAVEFORM* waveform  = NULL;
        UTL_DSP_WAVEFORM* waveform2 = NULL;
        UTL_CONST_WAVEFORM_ITERATOR iwave; // loop all waveforms and find the waveform(s) for this slot
        for(UTL_DSP_WAVEFORM* wfm  = dynamic_cast<UTL_DSP_WAVEFORM*>(waveform_manager->GetFirstSelectedWaveform(iwave));
            wfm != 0; wfm = (UTL_DSP_WAVEFORM*)(waveform_manager->GetNextSelectedWaveform(iwave))) {
            // selected waveform found on specified pin/slot/channel
            bool found = false;
            utl_IPinML wavePins = UTL_GetInternalPinML(wfm->GetSelectedPins());
            utl_HWAttr attr = wavePins.GetHWTypes();
            if (attr.Contains(awgHwTypes)) { //Only consider awg waveforms
                for (utl_IPinMLIter waveIpin = wavePins.Begin(); !waveIpin.End(); waveIpin++) {
                    int waveSlot = (*waveIpin).GetBoardSlot();
                    int wavePin  = (*waveIpin).GetBoardChannel();
                    if ( waveSlot == slot ) {
                        if (wavePin == 1)
                            waveform = wfm;
                        else
                            waveform2 = wfm;
                    }
                }
            }
        }   
        // ensure waveform points to valid waveform;
        if (waveform == NULL)  waveform = waveform2;
        if (waveform2 == NULL) waveform2 = waveform;

        if ((channel == 1) && (waveform)) {
            DSPFilterTypeS wave_filter = waveform->GetFilter();
            PrepareFilter (slot, channel, instance, hwType, wave_filter, waveform->GetFilterFrequency()[site]);
            PrepareRange  (slot, channel, instance, waveform->GetRange()[site]);
            waveform ->SetStatus((*ipin).GetPgid(), site, UTL_WAVEFORM_STATUS_PREPARED);
        }
        else if ((channel == 2) && (waveform2)) {
            DSPFilterTypeS wave_filter = waveform2->GetFilter();
            PrepareFilter (slot, channel, instance, hwType, wave_filter, waveform2->GetFilterFrequency()[site]);
            PrepareRange  (slot, channel, instance, waveform2->GetRange()[site]);
            waveform2->SetStatus((*ipin).GetPgid(), site, UTL_WAVEFORM_STATUS_PREPARED);
        }

        int  boardNum   = (instance >> 3);
        if (dualChannel[boardNum] == 2) {
            AWGHSBSampleRate->SetCache( instance, waveform->GetSampleRate()[site] );
            continue; // already prepared for dual channel
        }
        else if (dualChannel[boardNum] == 1) {
            channel = AWGHSB_CHAN_DUAL; 
            dualChannel[boardNum] = 2;
        }

        StiAwgHsbBoard*  board  = LegacyDriver->GetBoard (slot);
        StiAwgHsbShadow* shadow = board->GetShadowPtr();
        if ( (waveform->GetType() == UTL_WAVEFORM_TYPE_SINE)
             && ((hwType == AWGHSBDriver->HWTypeSWGHSB)) )      // || (hwType == AWGHSBDriver->HWTypeAWGHSB_BL3)) )
        {
            //
            // if sine waveform and swghsb, use the internal built-in sinewaveform generation
            //

            // if loopcount is specfied at this point, report error; 
            // internal built-in sinewaveform generation does not support loopcount
            if (waveform->GetLoopCount()[site] != 0) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "LoopCount cannot be set for SineWaveforms on SWGHSB", 
                                UTL_VOID, NO_SITES, 
                                "Waveform", StringS(waveform->GetName()), 
                                "LoopCount", IntS((int)(waveform->GetLoopCount()[site])),
                                __FILE__, __LINE__);
            }
            else if (waveform2->GetLoopCount()[site] != 0) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "LoopCount cannot be set for SineWaveforms on SWGHSB", 
                                UTL_VOID, NO_SITES, 
                                "Waveform", StringS(waveform2->GetName()), 
                                "LoopCount", IntS((int)(waveform2->GetLoopCount()[site])),
                                __FILE__, __LINE__);
            }

            const UTL_DSP_SINE_WAVEFORM* sineWaveform1 = dynamic_cast<const UTL_DSP_SINE_WAVEFORM*>(waveform);
            const UTL_DSP_SINE_WAVEFORM* sineWaveform2 = dynamic_cast<const UTL_DSP_SINE_WAVEFORM*>(waveform2);

            BOOL  triggered  = (CONNECT_ON == AWGHSBTriggerStatusStart->GetCache(instance)) ? true : false;
            BOOL  singleStep = (CONNECT_ON == AWGHSBTriggerStatusStep ->GetCache(instance)) ? true : false;

            // prepare for internally generated sinewave
            if ( STISTATUS_OK == LegacyDriver->Prepare(slot, 
                                                       channel, 
                                                       (const char*) (waveform->GetName() ),
                                                       (double)(sineWaveform1 != NULL ? sineWaveform1->GetAmplitude()[site] : FloatS(-1.0)),
                                                       (double)(sineWaveform1 != NULL ? sineWaveform1->GetFrequency()[site] : FloatS(-1.0)),
                                                       (double)(sineWaveform1 != NULL ? sineWaveform1->GetPhase()[site] : FloatS(-1.0)),
                                                       (const char*) (waveform2->GetName()),
                                                       (double)(sineWaveform2 != NULL ? sineWaveform2->GetAmplitude()[site] : FloatS(-1.0)),
                                                       (double)(sineWaveform2 != NULL ? sineWaveform2->GetFrequency()[site] : FloatS(-1.0)),
                                                       (double)(sineWaveform2 != NULL ? sineWaveform2->GetPhase()[site] : FloatS(-1.0)),
                                                       (bool)triggered,
                                                       (bool)singleStep) )
                {
#ifdef TRACE_AWGHSB   
                    printf("TRACE[AWGHSB] => Calling LegacyDriver->Prepare(slot=%d, channel=%d, %s:%s, amplitude=%f:%f, frequency=%f:%f, phase=%f:%f, triggered=%s, singleStep=%s)\n",
                           slot, channel, (char*)(waveform->GetName()), (char*)(waveform2->GetName()), 
                           (double)(sineWaveform1->GetAmplitude()[site]), (double)(sineWaveform2->GetAmplitude()[site]), 
                           (double)(sineWaveform1->GetFrequency()[site]), (double)(sineWaveform2->GetFrequency()[site]), 
                           (double)(sineWaveform1->GetPhase()[site]),     (double)(sineWaveform2->GetPhase()[site]),     
                           triggered ? "true" : "false", 
                           singleStep ? "true" : "false");
#endif
                }
            else {
                UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to Prepare in legacy driver failed",  
                                *((const utl_PinSRec*)ipin), UTL_VOID, 
                                __FILE__, __LINE__); 
            }
            
            // update sample rate and clear sw int (from actual converter rate assuming hw int = 2)
            SET_CACHE_8(AWGHSBInterpolationRatioSW, instance, 1);
            //SET_CACHE_8(AWGHSBSampleRate, instance, shadow->GetClockFreq()/2);
            waveform->SetSampleRate(shadow->GetClockFreq()/2);
        }
        else {
            bool isComplex = false;

            // set sample rate
            const UTL_DSP_ARBITRARY_WAVEFORM *arbWaveform(dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM *>(waveform));
            if (arbWaveform != NULL)
                isComplex = arbWaveform->IsComplex();

            AWGHSBSampleRate->PrepareSampleRate  (slot, instance, waveform->GetSampleRate()[site], isComplex);
            AWGHSBLowSamplingMode->PrepareLowSampleClockMode(slot, channel, instance, AWGHSBLowSamplingMode->GetCache(instance));
            AWGHSBInterpolationMode->PrepareInterpolationMode (slot, channel, instance, AWGHSBInterpolationMode->GetCache(instance));

            PrepareUpconversion(slot, channel, instance);
        
            // if Interpolation Ratio is specified, use it
            UnsignedM ratio = waveform->GetInterpolationRatio();
            if ( (ratio != UTL_VOID) && (AWGHSBLowSamplingMode->GetCache(instance) == false) ) 
                LegacyDriver->SetInterpolationRatio(slot, channel, ratio[site]);

            unsigned int pointCount;
            if (waveform->GetSelectionCount()[site])
                pointCount = waveform->GetSelectionCount()[site];
            else {
                // if not explicitly specified in 'select' statment
                // pointCount is acquired from 'thisWaveform' structure in legacy driver
                pointCount = 0;
            }
                  
            BOOL  triggered  = (CONNECT_ON == AWGHSBTriggerStatusStart->GetCache(instance)) ? true : false;
            BOOL  singleStep = (CONNECT_ON == AWGHSBTriggerStatusStep ->GetCache(instance)) ? true : false;
        
            // 0xFFFF is max for loopCount, but 1 gets added on in legacy driver
            // it will wrap around (often to zero) and looping will behave unpredictably if bigger than 0xFFFE
            unsigned lc = waveform->GetLoopCount()[site];
            if ( lc > 65534 ) {
                UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                 "LoopCount parameter for Waveform is out of range", *ipin,          
                                 "Waveform", StringS(waveform->GetName()),
                                 "InvalidValue",    IntS(lc),
                                 "Min",  IntS(0),
                                 "Max",  IntS(65534),
                                 __FILE__, __LINE__);
                continue;
            }
            else {
                if ( STISTATUS_OK == LegacyDriver->Prepare(slot, 
                                                           channel, 
                                                           (char*)(waveform->GetName()),
                                                           (char*)(waveform2->GetName()),
                                                           waveform->GetSelectionStartOffset()[site],
                                                           pointCount,
                                                           lc,
                                                           triggered,
                                                           singleStep) )
                {
#ifdef TRACE_AWGHSB   
                    printf("TRACE[AWGHSB] => Calling LegacyDriver->Prepare(slot=%d, channel=%d, %s, offset=%u, numPoints=%u, loopCount=%u, triggered=%s, singleStep=%s)\n",
                           slot, channel, (char*)(waveform->GetName()), 
                           (unsigned)(waveform->GetSelectionStartOffset()[site]), (unsigned)(pointCount), (unsigned)(waveform->GetLoopCount()[site]),  
                           triggered ? "true": "false", singleStep ? "true" : "false");
#endif
                }
                else {
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to Prepare in legacy driver failed",  
                                    *((const utl_PinSRec*)ipin), UTL_VOID, 
                                    __FILE__, __LINE__); 
                }
            }

            // save sw int
            AWGHSB_WAVEFORM_TYPE* legacy_wave = board->GetWaveform((*ipin).GetBoardChannel(), (char *)(waveform->GetName()));
            if (legacy_wave)
                SET_CACHE_8(AWGHSBInterpolationRatioSW, instance, legacy_wave->swIntpRatio ? legacy_wave->swIntpRatio : 1);
        }

        double clkRate  = shadow->GetClockFreq();
        SET_CACHE_8(AWGHSBClockFrequency, instance, clkRate);

        unsigned int vcoDivider = shadow->GetVcoDivider();
        if ( !AWGHSBVcoDividerValue->IsRedundant(instance, vcoDivider) ) {
            //  post 20mS for PLL VcoDivider to settle
            DelayManager->QueueSystemDelay   (20.0e-3);
            SET_CACHE_4(AWGHSBVcoDividerValue, instance, vcoDivider);
        }
        else
            DelayManager->QueueSystemDelay   (1.0e-3);

#ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => Clock Frequency : %f\n", clkRate);
#endif          
    }
}

void UTL_AWGHSB_PR_PREPARE::Write (const utl_IPinML& pins, const int& value) 
{
    // get waveform manager instance
    UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
    if (!waveform_manager)
        return;

    // get first selected sequence
    UTL_CONST_SEQUENCE_ITERATOR iSeq;
    UTL_DSP_SEQUENCE* sequence = dynamic_cast<UTL_DSP_SEQUENCE*>(waveform_manager->GetFirstSelectedSequence(iSeq));
  
    // Is sequence selected?
    if ( sequence )
    {
        PrepareSequence(pins);
		SetIsSequence(true);
    }
    else 
    {
        PrepareWaveform(pins);
		SetIsSequence(false);
    }  
  
}


static UTL_AWGHSB_PR_PREPARE* AWGHSBPrepare = NULL;

//-------------------------------------------------------------------------------
// Static DC output Write
void UTL_AWGHSB_PR_STATIC_DC::Write (const utl_IPinML& pins, const FloatM1D &value) 
  {
#ifdef TRACE_AWGHSB
      printf("TRACE[AWGHSB] => Entering UTL_AWGHSB_PR_STATIC_DC:Write\n");
#endif

      // loop pins
      //
      utl_IPinMLIter ipin;
      for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
		  int instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
          
          utl_IRFloatM1DIter iStaticDC(value, ipin);
      
          if ( !this->IsRedundant( instance, *iStaticDC ) )
          {
			  // figure out a scale factor to account for the dut impedance and the fact that the 
    		  // legacy driver always does *2 assuming it's a 50 Ohm load.
    		  double dut_impedance = AWGHSBDUTImpedance->GetCache(instance);
    		  double scale_factor = (dut_impedance > 0) ? 
      								(AWGHSB_INTERNAL_IMPEDANCE/dut_impedance + 1) / 2: 0.5;

              if ( STISTATUS_OK == LegacyDriver->SetDcOutput( (*ipin).GetBoardSlot(),    
                                                              (*ipin).GetBoardChannel(), 
                                                              (*iStaticDC) * scale_factor))
              {
		  SET_CACHE_4(this, instance, *iStaticDC );
			SET_CACHE_4(AWGHSBStopLevel, instance, 0.0);

                  #ifdef TRACE_AWGHSB
                  printf("TRACE[AWGHSB] => calling LegacyDriver->SetDcOutput(slot=%d, channel=%d, staticLevel=%fV)\n", 
                         (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), *iStaticDC);
                  #endif
              }
          }
      }
#ifdef TRACE_AWGHSB
      printf("TRACE[AWGHSB] => Leaving UTL_AWGHSB_PR_STATIC_DC:Write\n");
#endif
  }

void UTL_AWGHSB_PR_STATIC_DC::GetConstraints (int instance,  int pin_type_id, 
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
      double dut_impedance = AWGHSBDUTImpedance->GetCache(instance);
      double max_output = (dut_impedance > 0) ? 
        AWGHSB_MAX_OUTPUT_VOLTAGE * dut_impedance /
            (AWGHSB_INTERNAL_IMPEDANCE + dut_impedance):
        AWGHSB_MAX_OUTPUT_VOLTAGE;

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
	  if ((AWGHSBConnectStateDUT->GetCache(instance) == CONNECT_ON &&
           AWGHSBConnectModeDUT->GetCache(instance) == DSP_MODE_DIFF) ||
          (AWGHSBConnectStateABUS->GetCache(instance) == CONNECT_ON &&
           AWGHSBConnectModeABUS->GetCache(instance) == DSP_MODE_DIFF))
      {     
        min *= 2;
        max *= 2;
        diff_mode = true;
	  }
      else                 
        diff_mode = false;
  }

bool UTL_AWGHSB_PR_STATIC_DC::Validate (const utl_IPinML& pins, const FloatM1D& value) const
  {
      utl_IPinMLIter      piter;
      utl_IRFloatM1DIter  viter (value, piter);          
      for (piter = pins.Begin(); !piter.End(); piter++)
      {
		  int 	 instance = GetAwgInstance( (*piter).GetInstance(), (*piter).GetResource() );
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
              *(AWGHSBPropertyManager->GetCurrentPins()), UTL::NO_SITES, 
              "Property", this->GetName(), "Value", value, 
              "Min", FloatS(min), "Max", FloatS(max), __FILE__, __LINE__);
            return false;
          }

		  // Check if the Vout plus the offset fits the user constraints.
          // This is a ground-referenced check and we need to look at half of the
          // passed value in differential mode:
          if (diff_mode)
          	vout /= 2;
          double offset = AWGHSBOffset->GetCache (instance);  
          vout += offset;
            
          if (ptmin != -FLT_MAX && vout < ptmin)
          {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of pin type constraints range",
              *(AWGHSBPropertyManager->GetCurrentPins()), UTL::NO_SITES, 
              "Property", this->GetName(), "Value", value, 
              "Min", FloatS(ptmin), "Offset", FloatS(offset), __FILE__, __LINE__);
            return false;
          }

          if (ptmax != FLT_MAX && vout > ptmax)
          {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of pin type constraints range",
              *(AWGHSBPropertyManager->GetCurrentPins()), UTL::NO_SITES, 
              "Property", this->GetName(), "Value", value, 
              "Max", FloatS(ptmax), "Offset", FloatS(offset), __FILE__, __LINE__);
            return false;
          }
      }
      return true;
  }

//-------------------------------------------------------------------------------
// Range constraints and validation
void UTL_AWGHSB_PR_RANGE::GetConstraints (int instance,  int pin_type_id, 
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
      double dut_impedance = AWGHSBDUTImpedance->GetCache(instance);
      double scale_factor = (dut_impedance > 0) ? dut_impedance /
            	(AWGHSB_INTERNAL_IMPEDANCE + dut_impedance): 1;
      max = AWGHSB_MAX_OUTPUT_VOLTAGE * scale_factor;
      min = AWGHSB_MIN_OUTPUT_RANGE * scale_factor;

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
	  if ((AWGHSBConnectStateDUT->GetCache(instance) == CONNECT_ON &&
           AWGHSBConnectModeDUT->GetCache(instance) == DSP_MODE_DIFF) ||
          (AWGHSBConnectStateABUS->GetCache(instance) == CONNECT_ON &&
           AWGHSBConnectModeABUS->GetCache(instance) == DSP_MODE_DIFF))
      {     
        min *= 2;
        max *= 2;
        diff_mode = true;
	  }
      else                 
        diff_mode = false;
  }

bool UTL_AWGHSB_PR_RANGE::Validate (const utl_IPinML& pins, const FloatM1D& value) const
  {
      utl_IPinMLIter      piter;
      utl_IRFloatM1DIter  viter (value, piter);          
      for (piter = pins.Begin(); !piter.End(); piter++)
      {
          int 	 instance = GetAwgInstance( (*piter).GetInstance(), (*piter).GetResource() );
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
              *(AWGHSBPropertyManager->GetCurrentPins()), UTL::NO_SITES, 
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
          double offset = AWGHSBOffset->GetCache (instance);  
          vout = fabs(vout) + fabs(offset);
            
          if (ptmin != -FLT_MAX && vout < ptmin)
          {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of pin type constraints range",
              *(AWGHSBPropertyManager->GetCurrentPins()), UTL::NO_SITES, 
              "Property", this->GetName(), "Value", value, 
              "Min", FloatS(ptmin), "Offset", FloatS(offset), __FILE__, __LINE__);
            return false;
          }

          if (ptmax != FLT_MAX && vout > ptmax)
          {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of pin type constraints range",
              *(AWGHSBPropertyManager->GetCurrentPins()), UTL::NO_SITES, 
              "Property", this->GetName(), "Value", value, 
              "Max", FloatS(ptmax), "Offset", FloatS(offset), __FILE__, __LINE__);
            return false;
          }

		  // Check if Vout plus the offset fits the HW constraints:	
          if (vout < min || vout > max)
          {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid sum of common-mode offset and single-ended range",
              *(AWGHSBPropertyManager->GetCurrentPins()), UTL::NO_SITES, 
              "Offset", FloatS(offset), 
              "Range", FloatS(vout - offset), 
              "Min", FloatS(min), "Max", FloatS(max), __FILE__, __LINE__);
            return false;
          }

      }
      return true;
  }

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_SEQUENCE
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_SEQUENCE : public UTL_PROPERTY_STRUCT
{

private:

    void WriteDefine    (const UTL_DSP_SEQUENCE_STRUCT& st);
    void WriteDelete    (const UTL_DSP_SEQUENCE_STRUCT& st);
    void WriteDeleteAll (const UTL_DSP_SEQUENCE_STRUCT& st);

public:

    // constructor
    UTL_AWGHSB_PR_SEQUENCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
    : UTL_PROPERTY_STRUCT(property_id, description) 
    {  }

    void Write (const UTL_GENERIC_STRUCT& value) ;
};

void UTL_AWGHSB_PR_SEQUENCE::WriteDefine(const UTL_DSP_SEQUENCE_STRUCT& st)
{
    UTL_DSP_SEQUENCE* sequence = st.Sequence;

    // get selected pins, convert to internal and filter by hardware type
    utl_IPinML seqPins = UTL_GetInternalPinML( sequence->GetPins() );
    seqPins.SetFilter( utl_HWAttr( AWGHSBDriver->HWTypeSWGHSB ) );

    // loop pins
    utl_IPinMLIter ipin;
    for (ipin = seqPins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++)
    {
        // get pin info
        UINT slot    = (*ipin).GetBoardSlot();
        UINT channel = (*ipin).GetBoardChannel();
        
        if ( STISTATUS_OK == LegacyDriver->DefineSequence(slot, channel, sequence->GetName()) )
        {
            #ifdef TRACE_AWGHSB
            printf("TRACE[AWGHSB] => calling LegacyDriver->DefineSequence(slot=%d  channel=%d  sequence='%s')\n",
                   slot, channel, sequence->GetName());
            #endif
        }
        else
        {
            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to DefineSequence in legacy driver failed",  
                            *((const utl_PinSRec*)ipin), UTL_VOID, 
                            __FILE__, __LINE__); 
        }
    }
}

void UTL_AWGHSB_PR_SEQUENCE::WriteDelete(const UTL_DSP_SEQUENCE_STRUCT& st)
{
    const char *sequenceName = st.Sequence->GetName();

    // get selected pins, convert to internal and filter by hardware type
    utl_IPinML seqPins = UTL_GetInternalPinML( st.Sequence->GetPins() );
    seqPins.SetFilter( utl_HWAttr( AWGHSBDriver->HWTypeSWGHSB ) );

    // loop all pins 
    utl_IPinMLIter ipin;
    for( ipin = seqPins.Begin(utl_IPinML::Remove) ;  ! ipin.End() ; ipin++ )
    {
        // get pin info
        UINT   slot     = (*ipin).GetBoardSlot();
        UINT   channel  = (*ipin).GetBoardChannel();

#if 1
        // calling DeleteSequence() in board object to keep this operation 'silent' in case of an error
	// (i.e. attempt to delete non-existing sequence does not produce an error message)

	StiAwgHsbBoard*  board  = LegacyDriver->GetBoard (slot);
	board->DeleteSequence(channel, sequenceName);

#else

	// UnloadSequence() is not 'silent' in case of an error
        if ( STISTATUS_OK == LegacyDriver->UnloadSequence( slot, channel, sequenceName ) )
        {
            #ifdef TRACE_AWGHSB
            printf("TRACE[AWGHSB] => calling LegacyDriver->UnloadSequence(slot=%d  channel=%d  sequence='%s')\n",
                   slot, channel, sequenceName);
            #endif
        }
        else
        {
            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to UnloadSequence in legacy driver failed",  
                            *((const utl_PinSRec*)ipin), UTL_VOID, 
                            __FILE__, __LINE__); 

        }
#endif

    }
}

void UTL_AWGHSB_PR_SEQUENCE::WriteDeleteAll(const UTL_DSP_SEQUENCE_STRUCT& st)
{
    // get waveform manager instance
    UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
    if ( ! waveform_manager)
    {
      return;
    }

    // get first selected waveform
    UTL_CONST_SEQUENCE_MAP_ITERATOR iseq;
    UTL_DSP_SEQUENCE* sequence = (UTL_DSP_SEQUENCE*)(waveform_manager->GetFirstSequence(iseq));

    // loop all waveforms
    while( sequence )
    {
        // get selected pins, convert to internal and filter by hardware type
        utl_IPinML seqPins = UTL_GetInternalPinML( sequence->GetPins() );
        seqPins.SetFilter( utl_HWAttr( AWGHSBDriver->HWTypeSWGHSB ) );

#ifdef  TRACE_AWGHSB
        printf( "\tDeleting Sequence : %s\n", sequence->GetName() );
#endif

        // loop all pins 
        utl_IPinMLIter ipin;
        for( ipin = seqPins.Begin(utl_IPinML::Remove) ;  ! ipin.End() ; ipin++ )
        {
            // get pin info
            UINT slot       = (*ipin).GetBoardSlot();
            UINT channel    = (*ipin).GetBoardChannel();
            
            if ( STISTATUS_OK == LegacyDriver->UnloadAllSequences( slot, channel ) )
            {
                #ifdef TRACE_AWGHSB
                printf("TRACE[AWGHSB] => calling LegacyDriver->UnloadAllSequence(slot=%d  channel=%d)\n",
                       slot, channel);
                #endif
            }
            else
            {
                UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to UnloadAllSequence in legacy driver failed",  
                                *((const utl_PinSRec*)ipin), UTL_VOID, 
                                __FILE__, __LINE__); 
            }
        }

        // get next sequence
        sequence = (UTL_DSP_SEQUENCE*)(waveform_manager->GetNextSequence(iseq));
    }
}


// write
void UTL_AWGHSB_PR_SEQUENCE::Write (const UTL_GENERIC_STRUCT& value) 
{
    // get reference to struct
    const UTL_DSP_SEQUENCE_STRUCT& st = (const UTL_DSP_SEQUENCE_STRUCT&) value;
      

    // check task
    switch (st.Task)
    {
        case UTL_DSP_SEQUENCE_DEFINE_TASK:
            WriteDefine(st);
            break;

        case UTL_DSP_SEQUENCE_DELETE_TASK:
            WriteDelete (st);
            break;

        case UTL_DSP_SEQUENCE_DELETE_ALL_TASK: 
            WriteDeleteAll (st);
            break;

        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
            break;
    }
    return;
}






//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_SEQUENCER
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_SEQUENCER : public UTL_PROPERTY_STRUCT_PINML
{
public:

    // constructor
    UTL_AWGHSB_PR_SEQUENCER(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
      : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }
    
    void WriteSet(const utl_IPinML& pins, const UTL_DSP_SEQUENCER_STRUCT& st)
    {
        // loop pins
        bool redundant = true;
        utl_IPinMLIter ipin;
        USHORT uflags = st.Flag + 1;
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
        {
            // get instance
			int  	instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
            boolean flagVal  = st.Value[(*ipin).GetSite()][(*ipin).GetPinIndex()];
            
#ifdef TRACE_AWGHSB
            printf("TRACE[AWGHSB] => slot %d chan %d Setting DSP_SEQUENCER_FLAG_%d %s\n",
                   (unsigned int)((*ipin).GetBoardSlot()),
                   (unsigned int)((*ipin).GetBoardChannel()),
                   uflags, flagVal?"ON":"OFF");
#endif

            if (st.Flag == DSP_SEQUENCER_FLAG_ALL)
                {
                for (int tmp_flag = 1; tmp_flag <= 8 ; tmp_flag++)
                    {
                    if (STISTATUS_OK == LegacyDriver->SetSequencerFlag((unsigned int)((*ipin).GetBoardSlot()),
                                                                   (unsigned int)((*ipin).GetBoardChannel()),
                                                                       tmp_flag, flagVal)) 
                        {
			SET_CACHE_4(AWGHSBSequencerFlag1, instance, flagVal);
                        SET_CACHE_4(AWGHSBSequencerFlag2, instance, flagVal);
                        SET_CACHE_4(AWGHSBSequencerFlag3, instance, flagVal);
                        SET_CACHE_4(AWGHSBSequencerFlag4, instance, flagVal);
                        SET_CACHE_4(AWGHSBSequencerFlag5, instance, flagVal);
                        SET_CACHE_4(AWGHSBSequencerFlag6, instance, flagVal);
                        SET_CACHE_4(AWGHSBSequencerFlag7, instance, flagVal);
                        SET_CACHE_4(AWGHSBSequencerFlag8, instance, flagVal);
                        }
                    }
                }


            else if ( STISTATUS_OK == LegacyDriver->SetSequencerFlag((unsigned int)((*ipin).GetBoardSlot()),
                                                                (unsigned int)((*ipin).GetBoardChannel()),
                                                                uflags, flagVal) )
            {
                switch ( st.Flag )
                { 
                    case DSP_SEQUENCER_FLAG_1:  SET_CACHE_4(AWGHSBSequencerFlag1, instance, flagVal);break;        
                    case DSP_SEQUENCER_FLAG_2:  SET_CACHE_4(AWGHSBSequencerFlag2, instance, flagVal);break;        
                    case DSP_SEQUENCER_FLAG_3:  SET_CACHE_4(AWGHSBSequencerFlag3, instance, flagVal);break;        
                    case DSP_SEQUENCER_FLAG_4:  SET_CACHE_4(AWGHSBSequencerFlag4, instance, flagVal);break;        
                    case DSP_SEQUENCER_FLAG_5:  SET_CACHE_4(AWGHSBSequencerFlag5, instance, flagVal);break;        
                    case DSP_SEQUENCER_FLAG_6:  SET_CACHE_4(AWGHSBSequencerFlag6, instance, flagVal);break;        
                    case DSP_SEQUENCER_FLAG_7:  SET_CACHE_4(AWGHSBSequencerFlag7, instance, flagVal);break;        
                    case DSP_SEQUENCER_FLAG_8:  SET_CACHE_4(AWGHSBSequencerFlag8, instance, flagVal);break;        
                    default:  break;
                }
            }
        }
    }


    void WriteWait(const utl_IPinML& pins, const UTL_DSP_SEQUENCER_STRUCT& st)
    {
    //STISTATUS WaitForFlag(UINT slot, UINT pin, USHORT flag, BOOL val, double timeOut, BOOL *res);
        // loop pins
        bool redundant = true;
        BOOL timedout = false;
        utl_IPinMLIter ipin;
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
        {
            // get instance
			int 	instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
            BOOL flagVal  = st.Value[(*ipin).GetSite()][(*ipin).GetPinIndex()];
            
#ifdef TRACE_AWGHSB
            printf("TRACE[AWGHSB] => slot %d chan %d Waiting for DSP_SEQUENCER_FLAG_%d %s\n",
                   (unsigned int)((*ipin).GetBoardSlot()),
                   (unsigned int)((*ipin).GetBoardChannel()),
                   (unsigned short)(st.Flag + 1), flagVal?"ON":"OFF");
#endif

            if ( STISTATUS_OK == LegacyDriver->WaitForFlag((UINT)((*ipin).GetBoardSlot()),
                                                           (UINT)((*ipin).GetBoardChannel()),
                                                           (USHORT)(st.Flag + 1),
                                                           flagVal,
                                                           AWGHSBTimeout->GetCache(),
                                                           &timedout))
                {
                switch ( st.Flag )
                    { 
                    case DSP_SEQUENCER_FLAG_1:  SET_CACHE_4(AWGHSBSequencerFlag1, instance, timedout);break;        
                    case DSP_SEQUENCER_FLAG_2:  SET_CACHE_4(AWGHSBSequencerFlag2, instance, timedout);break;        
                    case DSP_SEQUENCER_FLAG_3:  SET_CACHE_4(AWGHSBSequencerFlag3, instance, timedout);break;        
                    case DSP_SEQUENCER_FLAG_4:  SET_CACHE_4(AWGHSBSequencerFlag4, instance, timedout);break;        
                    case DSP_SEQUENCER_FLAG_5:  SET_CACHE_4(AWGHSBSequencerFlag5, instance, timedout);break;        
                    case DSP_SEQUENCER_FLAG_6:  SET_CACHE_4(AWGHSBSequencerFlag6, instance, timedout);break;        
                    case DSP_SEQUENCER_FLAG_7:  SET_CACHE_4(AWGHSBSequencerFlag7, instance, timedout);break;        
                    case DSP_SEQUENCER_FLAG_8:  SET_CACHE_4(AWGHSBSequencerFlag8, instance, timedout);break;        
                    default:  break;
                }
            }
        }
    }


    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
        // get reference to struct
        const UTL_DSP_SEQUENCER_STRUCT& st = (const UTL_DSP_SEQUENCER_STRUCT&) value;
      
        // check task
        switch (st.Task)
        {
            case UTL_DSP_SEQUENCER_SET_TASK: 
                WriteSet  (pins, st);
                break;

            case UTL_DSP_SEQUENCER_WAIT_TASK: 
                WriteWait (pins, st);
                break;

            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
        }

        return;
    }

};



//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_WAVEFORM
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_WAVEFORM : public UTL_PROPERTY_STRUCT
{
private:
    void WriteDelete(const UTL_DSP_WAVEFORM_STRUCT& st);
    void WriteDeleteAll();

public:
    // constructor
    UTL_AWGHSB_PR_WAVEFORM(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT(property_id, description) 
    { }

    void Write (const UTL_GENERIC_STRUCT& value) ;

};


void UTL_AWGHSB_PR_WAVEFORM::WriteDelete(const UTL_DSP_WAVEFORM_STRUCT& st)
{
    // get selected pins, convert to internal and filter by hardware type
    utl_IPinML wavePins = UTL_GetInternalPinML( st.Waveform->GetPins() );

    StiAwgHsbBoard*  board  = NULL;
	
    // loop all pins 
    utl_IPinMLIter ipin;
    for( ipin = wavePins.Begin() ;  ! ipin.End() ; ipin++ )
    {
        // get pin info
        UINT   slot     = (*ipin).GetBoardSlot();
        UINT   channel  = (*ipin).GetBoardChannel();
	UINT   hwType   = (*ipin).GetHardwareType();

	if ( (hwType != AWGHSBDriver->HWTypeAWGHSB)
	     && (hwType != AWGHSBDriver->HWTypeAWGHSB_BL2)
	     && (hwType != AWGHSBDriver->HWTypeAWGHSB_BL3)
	     && (hwType != AWGHSBDriver->HWTypeSWGHSB) )
	{
	    continue;
	}

        #ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => calling LegacyDriver->UnloadWaveName(slot=%d, channel=%d, '%s')\n",
               slot, channel, (char *)(st.Waveform->GetName()));
        #endif

	// check to see if specified waveforme is loaded
	board  = LegacyDriver->GetBoard (slot);
	if (board->GetWaveform(channel, (char *)(st.Waveform->GetName())))
	{
	    // if loaded, call to legacy driver to unload
        if ( STISTATUS_ERROR == LegacyDriver->UnloadWaveName( slot, channel, (char *)(st.Waveform->GetName()) ) )
        {
            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to UnloadWaveName in legacy driver failed",  
                            *((const utl_PinSRec*)ipin), UTL_VOID, 
                            __FILE__, __LINE__); 
	    }

        }
	
    }
}

void UTL_AWGHSB_PR_WAVEFORM::WriteDeleteAll()
{
    // get waveform manager instance
    UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
    if ( ! waveform_manager)
    {
        return;
    }

    // get first selected waveform
    UTL_CONST_WAVEFORM_MAP_ITERATOR iwave;
    const UTL_DSP_WAVEFORM* waveform = dynamic_cast<const UTL_DSP_WAVEFORM*>(waveform_manager->GetFirstWaveform(iwave));

    // loop all waveforms
    while( waveform )
    {
        // get selected pins, convert to internal and filter by hardware type
        utl_IPinML wavePins = UTL_GetInternalPinML( waveform->GetPins() );

        // loop all pins 
        utl_IPinMLIter ipin;
        for( ipin = wavePins.Begin() ;  ! ipin.End() ; ipin++ )
        {
            // get pin info
            UINT slot       = (*ipin).GetBoardSlot();
            UINT channel    = (*ipin).GetBoardChannel();
	    UINT hwType     = (*ipin).GetHardwareType();

	    if ( (hwType != AWGHSBDriver->HWTypeAWGHSB)
		 && (hwType != AWGHSBDriver->HWTypeAWGHSB_BL2)
		 && (hwType != AWGHSBDriver->HWTypeAWGHSB_BL3)
		 && (hwType != AWGHSBDriver->HWTypeSWGHSB) )
	    {
		continue;
	    }

            #ifdef TRACE_AWGHSB
            printf("TRACE[AWGHSB] => calling LegacyDriver->UnloadAllWaveNames(slot=%d, channel=%d) for '%s'\n",
                   slot, channel, (char *)(waveform->GetName()));
            #endif

            if ( STISTATUS_ERROR == LegacyDriver->UnloadAllWaveNames( slot, channel ) )
            {
                UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to UnloadWaveName in legacy driver failed",  
                                *((const utl_PinSRec*)ipin), UTL_VOID, 
                                __FILE__, __LINE__); 

            }
        }

        // get next waveform
        waveform = dynamic_cast<const UTL_DSP_WAVEFORM*>(waveform_manager->GetNextWaveform(iwave));
    }

}

void UTL_AWGHSB_PR_WAVEFORM::Write (const UTL_GENERIC_STRUCT& value) 
{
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
// UTL_AWGHSB_PR_START
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_START: public UTL_PROPERTY_INT_PINML
{
public:   

    // constructor
    UTL_AWGHSB_PR_START (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxBoards) :
      UTL_PROPERTY_INT_PINML(property_id, description), maxBoards(maxBoards)
    {
    }

    // write
    void Write (const utl_IPinML& pins, const int& value) 
    {
        //  wair for hw to setter after prepare
        DelayManager->WaitForSystem();

        // get waveform manager instance
        UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
        if (!waveform_manager)
            return;

        int const maxChannels(maxBoards * LTXC::MAX_CHANNELS_PER_BOARD_AWGHSB);
	int  dualChannel[maxBoards];    // 48
	bool startChannel[maxChannels]; // 2*48
	for (int boardNum = 0; boardNum < maxBoards; ++boardNum) dualChannel[boardNum]  = 0;
	for (int channel = 0; channel < maxChannels; ++channel) startChannel[channel] = false;
	for (utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ++ipin)
	{
	    // filter out non-awghsb pins
	    int     hwType      = (*ipin).GetHardwareType();
	    if ( (hwType != AWGHSBDriver->HWTypeAWGHSB)
		 && (hwType != AWGHSBDriver->HWTypeAWGHSB_BL2)
		 && (hwType != AWGHSBDriver->HWTypeAWGHSB_BL3)
		 && (hwType != AWGHSBDriver->HWTypeSWGHSB) )
	    {
		continue;
	    }
	    
            // resolve nAP, nAN, nBP, nBN resouces to a single channel
            // i.e>  AWGHSB1AP, AWGHSB1AN, AWGHSB1AP and AWGHSB1AN to a channel #0;
            //       AWGHSB2AP, AWGHSB2AN, AWGHSB2AP and AWGHSB2AN to a channel #1;
            //       etc ....
			UINT channelNum = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() ) >> 2;
	    startChannel[channelNum] = true;
	}
	
	// iterate thru channelStatus 
	// if 2 channels on the same board are to be started, then start DUAL_CHANNEL
	for (int channel=0; channel<maxChannels; channel+=2)
	{
	    if ( startChannel[channel] && startChannel[channel+1] )
	    {
	        dualChannel[channel>>1] = 1;
	    }
	}


        // loop all pins
        utl_IPinMLIter ipin;
        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
        {
            // get pin info
			int   instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
            UINT  slot     = (*ipin).GetBoardSlot();
            UINT  channel  = (*ipin).GetBoardChannel();
	    int   hwType   = (*ipin).GetHardwareType();


	    // filter out the non-awghsb pins
	    if ( (hwType != AWGHSBDriver->HWTypeAWGHSB)
		 && (hwType != AWGHSBDriver->HWTypeAWGHSB_BL2)
		 && (hwType != AWGHSBDriver->HWTypeAWGHSB_BL3)
		 && (hwType != AWGHSBDriver->HWTypeSWGHSB) )
	    {
		continue;
	    }

            int   boardNum    = (instance >> 3);
	    if (dualChannel[boardNum] == 2)
	    {
	        // preivously prepared for dual channel
	        continue;
	    }
	    else if (dualChannel[boardNum] == 1)
	    {
	        // needs to prepared for dual channel
	        channel = AWGHSB_CHAN_DUAL; 
		dualChannel[boardNum] = 2;
	    }

            // sequence iterator
            UTL_CONST_SEQUENCE_ITERATOR iSeq;
            UTL_SEQUENCE* sequence = waveform_manager->GetFirstSelectedSequence(iSeq);

            ULONG offset     = 0;                                         // kjin
            BOOL  dual       = false;  // not used for waveform           // kjin

            BOOL  triggered  = (CONNECT_ON == AWGHSBTriggerStatusStart->GetCache(instance)) ? true : false;
            BOOL  singleStep = (CONNECT_ON == AWGHSBTriggerStatusStep ->GetCache(instance)) ? true : false;

            if ( AWGHSBPrepare->GetIsSequence() )
            {
                LegacyDriver->StartSequence(slot, channel, dual, triggered);

                #ifdef TRACE_AWGHSB
                printf("TRACE[AWGHSB] => Calling LegacyDriver->Start(slot=%d, channel=%d, dual=%s)\n",
                       slot, channel, dual?"true":"false");
                #endif
            }
            else // waveform
            {
                LegacyDriver->Start(slot, channel, triggered, singleStep);

                if (channel == AWGHSB_CHAN_DUAL)   SET_CACHE_8(AWGHSBintStatus, instance, 1); // SWG is Running
                else   SET_CACHE_4(AWGHSBintStatus, instance, 1);  // SWG is Running

                #ifdef TRACE_AWGHSB
                printf("TRACE[AWGHSB] => Calling LegacyDriver->Start(slot=%d, channel=%d, triggered=%s, singleStep=%s)\n",
                       slot, channel, triggered?"true":"false", singleStep?"true":"false");
                #endif
            }

			// Make the static ouput level dirty, otherwise the next attempt 
            // to set it may be skipped for redundancy reasons.
	        SET_CACHE_DIRTY_4(AWGHSBStaticDC, instance);
        }
    }

private:
  int const maxBoards;
};


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_STOP
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_STOP: public UTL_PROPERTY_STRUCT_PINML
{
public:   

    // constructor
    UTL_AWGHSB_PR_STOP (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description)
	: UTL_PROPERTY_STRUCT_PINML (property_id, description)
    {
    }

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
	const UTL_DSP_STOP_STRUCT& st = (const UTL_DSP_STOP_STRUCT &)value;

	// iterate pins and stop channel
    utl_IPinMLIter ipin; // Only program each instance once: pins.Begin(Remove) == Remove redundant instances
    for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++) {
		int instance   = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
	    LegacyDriver->Stop((*ipin).GetBoardSlot(),                                      // slot
			       (*ipin).GetBoardChannel(),                                   // channel
			       AWGHSBTriggerStatusStop->GetCache(instance),    // triggerd stop ?
			       st.HoldLastValue[(*ipin).GetSite()][(*ipin).GetPinIndex()]); // HoldLastValue ?
	    SET_CACHE_4(AWGHSBintStatus, instance, 0); //SWG is IDLE
	}
    }
};

///////////////////////////////////////////////////////////////////////////////
// UTL_DSP_PR_CLEANUP_RF_AWGS
// The property is used for very special purposes in RF environment and instantiated only by awghsb and awgks drivers.
// Depending on selected RF setup, upon  RF.ConnectAWG() RF multiplexer connects one or another type of instrument to RF generator.
// To prolong lifetime of multiplexer both drivers must stop waveform generation on channels that correspond resources configured for
// usage in RF applications.
// Another purpose is disconnect at the same time any source marker triggers that could driven either by SWG or K/S AWG.
// Depending on selected RF setup, RF.ConnectTrigger(.., DSP_TRIGGER_MARKER) sends request to connect marker either to SWG or to K/S AWG.
// Customers often omit calling RF.DisconectTrigger(.., DSP_TRIGGER_MARKER) at the end of test. That leaves SWG/AWG instrument connected to sync line.
// Then, when a different RF setup, which toggles usage of SWG and K/S AWG, is selected, another instrument gets connected to the same sync line.
// That causes electrical conflict on the sync line (only one source is allowed to drive it), thus causing failure of other instruments being triggered from AWG markers.
// To solve this problem  both drivers, in Write method of this property must disconnect all marker sources from sync lines.
///////////////////////////////////////////////////////////////////////////////
class UTL_AWGHSB_CLEANUP_RF_AWGS : public UTL_PROPERTY_INT_S
{
public:
    UTL_AWGHSB_CLEANUP_RF_AWGS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description):
                UTL_PROPERTY_INT_S(property_id, description, 1)
    {
    }

    void Write(const IntS &value)
    {
        for (LTXC::Core::RsrcItemIter rsrcItr(rfRsrcs); !rsrcItr.atEnd(); ++rsrcItr)
        {
            const auto it = awgInstanceByRsrcNums.find(rsrcItr.getResourceItem().getRsrcNum());
            if (it != awgInstanceByRsrcNums.end())
            {
                int instance = it->second;
                if (AWGHSBConnectStateSysCoax->GetCache(instance) == CONNECT_ON and AWGHSBConnectStateDUTABUS->GetCache(instance) != CONNECT_ON and
                        AWGHSBConnectStateABUS->GetCache(instance) != CONNECT_ON and AWGHSBConnectStateDUT->GetCache(instance) != CONNECT_ON and
                        AWGHSBConnectStateUsrCoax->GetCache(instance) != CONNECT_ON and AWGHSBConnectStateCalCoax->GetCache(instance) != CONNECT_ON)
                {
                    int slot = rsrcItr.getSlotId();
                    int channel = (rsrcItr.getInstrRelativeId() >> 2) + 1;

                    if ( AWGHSBintStatus->GetCache(instance)) //SWG is Running ?
                    {
                        LegacyDriver->Stop(slot, channel, AWGHSBTriggerStatusStop->GetCache(instance), false);
                        SET_CACHE_4(AWGHSBintStatus, instance, 0); //SWG is IDLE
                    }

                    if (AWGHSBTriggerSyncLineMarker->GetCache(instance) != -1)
                    {
                        LegacyDriver->DisconnectMarker(slot, channel);
                        SET_CACHE_4(AWGHSBTriggerStatusMarker1, instance, CONNECT_OFF);
                        SET_CACHE_4(AWGHSBTriggerStatusMarker2, instance, CONNECT_OFF);
                        SET_CACHE_4(AWGHSBTriggerSyncRefMarker1, instance, "");
                        SET_CACHE_4(AWGHSBTriggerSyncRefMarker2, instance, "");
                        SET_CACHE_4(AWGHSBTriggerSyncLineMarker, instance, -1);
                    }
                }
            }
        }
    }
};

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_TRIGGER_CONNECT 
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_TRIGGER_CONNECT : public UTL_PROPERTY_STRUCT_PINML
{

private:

    void WriteConnect    (const utl_IPinML& pins, const UTL_DSP_TRIGGER_CONNECT_STRUCT& st);
    void WriteDisconnect (const utl_IPinML& pins, const UTL_DSP_TRIGGER_CONNECT_STRUCT& st);

public:

    // constructor
    UTL_AWGHSB_PR_TRIGGER_CONNECT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
      : UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    { }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hwType, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    void Write    (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) ;
};


bool UTL_AWGHSB_PR_TRIGGER_CONNECT::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    // get reference to struct
    const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;
  
    // validate task
    if ( (st.Task != UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK)
	 && (st.Task != UTL_DSP_TRIGGER_DISCONNECT_TASK) )
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
			"Invalid task", UTL_VOID, NO_SITES, 
			"Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	return false;
    }
  
    // Not valid for awghsb
    if ( DSP_TRIGGER_GATE == st.Type )
    {
        // invalid trigger type
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
			"Invalid trigger type - DSP_TRIGGER_GATE", UTL_VOID, NO_SITES, 
			"Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	return false;
    }

    // validate hardware
    utl_IPinMLIter iter;
    for (iter = pins.Begin(); !iter.End(); iter++)
    {
	UINT hwType    = (*iter).GetHardwareType();

	if ( (DSP_TRIGGER_MARKER_1 == st.Type) || (DSP_TRIGGER_MARKER_2 == st.Type) )
	{
	    // markers only avaliable on swghsb or awghsb_bl3
	    if ( (hwType != AWGHSBDriver->HWTypeSWGHSB) && (hwType != AWGHSBDriver->HWTypeAWGHSB_BL3) )
	    {
	        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
				"Requires SWGHSB or AWGHSB baseline 3 or greater to support markers", 
				UTL_VOID, NO_SITES, "Hardware Type",
				StringS(ResourceManager->GetHardwareTypeName(hwType)), __FILE__, __LINE__);
		return false;			
	    }
	}
	else if ( DSP_TRIGGER_NEXT == st.Type )
	{
	    // DSP_TRIGGER_NEXT only valid for SWGHSB
	    if (hwType != AWGHSBDriver->HWTypeSWGHSB)
	    {
	        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
				"Requires SWGHSB to support DSP_TRIGGER_TYPE:DSP_TRIGGER_NEXT", 
				UTL_VOID, NO_SITES, "Hardware Type",
				StringS(ResourceManager->GetHardwareTypeName(hwType)), __FILE__, __LINE__);
		return false;			
	    }
	}
    }

  return true; 
 
}


// validate (hardware type)
bool UTL_AWGHSB_PR_TRIGGER_CONNECT::Validate (int hwType, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    // get reference to struct
    const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;

    // Validate Trigger Types
    if ( (DSP_TRIGGER_NEXT == st.Type) && (hwType != AWGHSBDriver->HWTypeSWGHSB) )
    {
        // DSP_TRIGGER_NEXT only valid for SWGHSB
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
			"Requires SWGHSB to support DSP_TRIGGER_NEXT feature", 
			UTL_VOID, NO_SITES, "Hardware Type", StringS(ResourceManager->GetHardwareTypeName(hwType)), __FILE__, __LINE__);
	return false;				\
    }
    else if ( DSP_TRIGGER_GATE == st.Type )
    {
        // DSP_TRIGGER_GATE is not valid for awghsb
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
			"Invalid trigger type", UTL_VOID, NO_SITES, 
			"Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	return false;
    }
    else if ( (DSP_TRIGGER_MARKER_1 == st.Type) || (DSP_TRIGGER_MARKER_2 == st.Type) )
    {
        if ( (hwType != AWGHSBDriver->HWTypeSWGHSB) && (hwType != AWGHSBDriver->HWTypeAWGHSB_BL3) )
	{
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
			    "Requires SWGHSB or AWGHSB baseline 3 or greater to support markers", 
			    UTL_VOID, NO_SITES, "Hardware Type",
			    StringS(ResourceManager->GetHardwareTypeName(hwType)), __FILE__, __LINE__);
	    return false;			
	}
    }

    // validate Task
    if ( (st.Task != UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK)
	 && (st.Task != UTL_DSP_TRIGGER_DISCONNECT_TASK) )
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
			"Invalid task", UTL_VOID, NO_SITES, 
			"Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	return false;
    }
  

    return true;

}

void UTL_AWGHSB_PR_TRIGGER_CONNECT::WriteConnect(const utl_IPinML& pins, const UTL_DSP_TRIGGER_CONNECT_STRUCT& st)
{
    if (DSP_TRIGGER_GATE == st.Type)  return;   // not valid for awghsb

    AWGHSB_SYNC_CONNECT syncConnection = AWGHSB_SYNC_START;
    switch (st.Type) {
    case DSP_TRIGGER_START:    syncConnection = AWGHSB_SYNC_START;      break;
    case DSP_TRIGGER_STEP:     syncConnection = AWGHSB_SYNC_SINGLESTEP; break;
    case DSP_TRIGGER_STOP:     syncConnection = AWGHSB_SYNC_STOP;       break;
    case DSP_TRIGGER_NEXT:     syncConnection = AWGHSB_SYNC_NEXT;       break;
    }
      
    // loop pins
    LTXC::Core::Resource awgRsrcs;
    utl_IPinMLIter ipin; // Only program each instance once: pins.Begin(Remove) == Remove redundant instances
	utl_IRIntM1DIter isyncline(st.SyncLine, ipin);
    for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++) {
        if (awgRsrcs.contains(ipin->GetTesterBusResourceItem()))
            continue;
        awgRsrcs |= ipin->GetTesterBusResourceItem(); // Only program 1 time.  For RF it is common for multiple pins to share same instance.

        STISTATUS status = STISTATUS_ERROR;
        if ( (st.Type == DSP_TRIGGER_MARKER_1) || (st.Type == DSP_TRIGGER_MARKER_2) ) {
            status = LegacyDriver->ConnectMarker((*ipin).GetBoardSlot(), 	   
                                                 (*ipin).GetBoardChannel(),	   
                                                 (SYNCBUS_LINE)(*isyncline));
            if ( STISTATUS_OK == status ) {
                int instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
                SET_CACHE_4(AWGHSBTriggerStatusMarker1 , instance, CONNECT_ON);
                SET_CACHE_4(AWGHSBTriggerStatusMarker2 , instance, CONNECT_ON);
                SET_CACHE_4(AWGHSBTriggerSyncRefMarker1, instance, st.SyncRef);
                SET_CACHE_4(AWGHSBTriggerSyncRefMarker2, instance, st.SyncRef);
                SET_CACHE_4(AWGHSBTriggerSyncLineMarker, instance, (SYNCBUS_LINE)(*isyncline));
                #ifdef TRACE_AWGHSB
                printf("TRACE[AWGHSB] => Calling LegacyDriver->ConnectMarker(slot=%d, channel=%d, DSP_TRIGGER_MARKER_1, syncLine=%d)\n",
                       (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), (*isyncline));
                #endif
            }
        }
        else {
            status = LegacyDriver->ConnectSyncTrigger((*ipin).GetBoardSlot(), 	   
                                                      (*ipin).GetBoardChannel(),	   
                                                      syncConnection,		   
                                                      (SYNCBUS_LINE)(*isyncline));
            if ( STISTATUS_OK == status ) {
                // save to cache
                int instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
                if ( DSP_TRIGGER_START == st.Type ) {
                    SET_CACHE_4(AWGHSBTriggerStatusStart,   instance, CONNECT_ON);
                    SET_CACHE_4(AWGHSBTriggerSyncRefStart,  instance, st.SyncRef);
                    SET_CACHE_4(AWGHSBTriggerSyncLineStart, instance, (SYNCBUS_LINE)(*isyncline));
                    #ifdef TRACE_AWGHSB
                    printf("TRACE[AWGHSB] => Calling LegacyDriver->ConnectSyncTrigger(slot=%d, channel=%d, DSP_TRIGGER_START, syncLine=%d)\n",
                           (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), (*isyncline));
                    #endif
                }
                else if ( DSP_TRIGGER_STEP == st.Type ) {
                    SET_CACHE_4(AWGHSBTriggerStatusStep,   instance, CONNECT_ON);
                    SET_CACHE_4(AWGHSBTriggerSyncRefStep,  instance, st.SyncRef);
                    SET_CACHE_4(AWGHSBTriggerSyncLineStep, instance, (SYNCBUS_LINE)(*isyncline));
                    #ifdef TRACE_AWGHSB
                    printf("TRACE[AWGHSB] => Calling LegacyDriver->ConnectSyncTrigger(slot=%d, channel=%d, DSP_TRIGGER_STEP, syncLine=%d)\n",
                           (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), (*isyncline));
                    #endif
                }
                else if ( DSP_TRIGGER_STOP == st.Type ) 	    {
                    SET_CACHE_4(AWGHSBTriggerStatusStop,   instance, CONNECT_ON);
                    SET_CACHE_4(AWGHSBTriggerSyncRefStop,  instance, st.SyncRef);
                    SET_CACHE_4(AWGHSBTriggerSyncLineStop, instance, (SYNCBUS_LINE)(*isyncline));
                    #ifdef TRACE_AWGHSB
                    printf("TRACE[AWGHSB] => Calling LegacyDriver->ConnectSyncTrigger(slot=%d, channel=%d, DSP_TRIGGER_STOP, syncLine=%d)\n",
                           (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), (*isyncline));
                    #endif
                }
                else if ( DSP_TRIGGER_NEXT == st.Type ) {
                    SET_CACHE_4(AWGHSBTriggerStatusNext,   instance, CONNECT_ON);
                    SET_CACHE_4(AWGHSBTriggerSyncRefNext,  instance, st.SyncRef);
                    SET_CACHE_4(AWGHSBTriggerSyncLineNext, instance, (SYNCBUS_LINE)(*isyncline));
                    #ifdef TRACE_AWGHSB
                    printf("TRACE[AWGHSB] => Calling LegacyDriver->ConnectSyncTrigger(slot=%d, channel=%d, DSP_TRIGGER_NEXT, syncLine=%d)\n",
                           (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), (*isyncline));
                    #endif
                }
            }
        }
        if ( STISTATUS_OK != status ) {
            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ConnectMarker/ConnectSyncTrigger in legacy driver failed",  
                            *((const utl_PinSRec*)ipin), UTL_VOID, 
                            __FILE__, __LINE__); 
        }
    } // End of ipinML loop.
}


void UTL_AWGHSB_PR_TRIGGER_CONNECT::WriteDisconnect(const utl_IPinML& pins, const UTL_DSP_TRIGGER_CONNECT_STRUCT& st)
{
    LTXC::Core::Resource awgRsrcs;
    // loop pins
    utl_IPinMLIter ipin; // Only program each instance once: pins.Begin(Remove) == Remove redundant instances
    for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++) {
        if (awgRsrcs.contains(ipin->GetTesterBusResourceItem()))
            continue;
        awgRsrcs |= ipin->GetTesterBusResourceItem(); // Only program 1 time.  For RF it is common for multiple pins to share same instance.

        AWGHSB_SYNC_CONNECT syncConnection = AWGHSB_SYNC_START;
        switch (st.Type) {
            case DSP_TRIGGER_START:    syncConnection = AWGHSB_SYNC_START;      break;
            case DSP_TRIGGER_STEP:     syncConnection = AWGHSB_SYNC_SINGLESTEP; break;
            case DSP_TRIGGER_STOP:     syncConnection = AWGHSB_SYNC_STOP;       break;
            case DSP_TRIGGER_NEXT:     syncConnection = AWGHSB_SYNC_NEXT;       break;
        }

	if ( DSP_TRIGGER_GATE == st.Type ) return;    // not valid for awghsb
      
	STISTATUS status = STISTATUS_ERROR;

        if ( (DSP_TRIGGER_MARKER_1 == st.Type) || (DSP_TRIGGER_MARKER_2 == st.Type) )
        {
	    status = LegacyDriver->DisconnectMarker ( (*ipin).GetBoardSlot(),   
						      (*ipin).GetBoardChannel() );
	}
	else
	{
            status = LegacyDriver->DisconnectSyncTrigger( (*ipin).GetBoardSlot(),   
							  (*ipin).GetBoardChannel(),
							  syncConnection );
	}
         
	if ( STISTATUS_OK == status )
	{
	    // save to cache
		int instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
	    if ( DSP_TRIGGER_START == st.Type )
	    {
	        SET_CACHE_4(AWGHSBTriggerStatusStart,  instance, CONNECT_OFF);
		SET_CACHE_4(AWGHSBTriggerSyncRefStart, instance, "");

#ifdef TRACE_AWGHSB
		printf("TRACE[AWGHSB] => Calling LegacyDriver->DisconnectSyncTrigger(slot=%d, channel=%d, DSP_TRIGGER_START)\n",
		       (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel());
#endif
	    }
	    else if ( DSP_TRIGGER_STEP == st.Type )
	    {
	        SET_CACHE_4(AWGHSBTriggerStatusStep,  instance, CONNECT_OFF);
		SET_CACHE_4(AWGHSBTriggerSyncRefStep, instance, "");

#ifdef TRACE_AWGHSB
		printf("TRACE[AWGHSB] => Calling LegacyDriver->DisconnectSyncTrigger(slot=%d, channel=%d, DSP_TRIGGER_STEP)\n",
		       (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel());
#endif
		
	    }
	    else if ( DSP_TRIGGER_STOP == st.Type )
	    {
	        SET_CACHE_4(AWGHSBTriggerStatusStop,  instance, CONNECT_OFF);
		SET_CACHE_4(AWGHSBTriggerSyncRefStop, instance, "");

#ifdef TRACE_AWGHSB
		printf("TRACE[AWGHSB] => Calling LegacyDriver->DisconnectSyncTrigger(slot=%d, channel=%d, DSP_TRIGGER_STOP)\n",
		       (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel());
#endif
	    }
	    else if ( DSP_TRIGGER_NEXT == st.Type )
	    {
	      SET_CACHE_4(AWGHSBTriggerStatusNext,  instance, CONNECT_OFF);
	      SET_CACHE_4(AWGHSBTriggerSyncRefNext, instance, "");
		
#ifdef TRACE_AWGHSB
		printf("TRACE[AWGHSB] => Calling LegacyDriver->DisconnectSyncTrigger(slot=%d, channel=%d, DSP_TRIGGER_NEXT)\n",
		       (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel());
#endif
	    }
	    else if ( (DSP_TRIGGER_MARKER_1 == st.Type) || (DSP_TRIGGER_MARKER_2 == st.Type) )
	    {
	        SET_CACHE_4(AWGHSBTriggerStatusMarker1,  instance, CONNECT_OFF);
		SET_CACHE_4(AWGHSBTriggerStatusMarker2,  instance, CONNECT_OFF);
		SET_CACHE_4(AWGHSBTriggerSyncRefMarker1, instance, "");
		SET_CACHE_4(AWGHSBTriggerSyncRefMarker2, instance, "");
		SET_CACHE_4(AWGHSBTriggerSyncLineMarker, instance, -1);

#ifdef TRACE_AWGHSB
		printf("TRACE[AWGHSB] => Calling LegacyDriver->DisconnectSyncTrigger(slot=%d, channel=%d, DSP_TRIGGER_MARKER)\n",
		       (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel());
#endif
	    }
        }
	else
        {
	    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to DisconnectMarker/DisconnectSyncTrigger in legacy driver failed",  
			    *((const utl_PinSRec*)ipin), UTL_VOID, 
			    __FILE__, __LINE__); 
	}
    }
}


// write
void UTL_AWGHSB_PR_TRIGGER_CONNECT::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
    // get reference to struct
    const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;
    using namespace LTXC;
    if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK) 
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

//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_UPCONVERSION
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_UPCONVERSION : public UTL_PROPERTY_STRUCT_PINML
{
private:
  void WriteEnable  (const utl_IPinML& pins, const UTL_DSP_UPCONVERSION_STRUCT& st);
  void WriteDisable (const utl_IPinML& pins, const UTL_DSP_UPCONVERSION_STRUCT& st);

public:

  // constructor
  UTL_AWGHSB_PR_UPCONVERSION(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
    : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}
    
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
  void Write    (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) ;
};


bool UTL_AWGHSB_PR_UPCONVERSION::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    #ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => UTL_AWGHSB_PR_UPCONVERSION::Validate ()\n");
    #endif

    const UTL_DSP_UPCONVERSION_STRUCT& st = (const UTL_DSP_UPCONVERSION_STRUCT&) value;

    if (UTL_DSP_UPCONVERSION_ENABLE_TASK == st.Task) 
    {
        if ((!AWGHSBPropertyManager->ValidateProperty(UTL_DSP_PR_Q_INVERSION, pins, st.QInversion))
            || (!AWGHSBPropertyManager->ValidateProperty(UTL_DSP_PR_CARRIER, pins, st.Carrier)))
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

bool UTL_AWGHSB_PR_UPCONVERSION::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
    #ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => UTL_AWGHSB_PR_UPCONVERSION::Validate (hwType=%d, pinIndex=%d)\n", hwType, pinIndex);
        printf("TRACE[AWGHSB] ====> REQUIRED HW TYPES (%d or %d)\n", AWGHSBDriver->HWTypeSWGHSB, AWGHSBDriver->HWTypeAWGHSB_BL3);
    #endif

    const UTL_DSP_UPCONVERSION_STRUCT& st = (const UTL_DSP_UPCONVERSION_STRUCT&) value;

    // this feature requires baseline 3 board or SWGHSB
    if ( (hwType != AWGHSBDriver->HWTypeAWGHSB_BL3)          
         && (hwType != AWGHSBDriver->HWTypeSWGHSB) )
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                        "Requires SWGHSB or AWGHSB baseline 3 or greater to support upconversion", 
                        UTL_VOID, NO_SITES, "Hardware Type",
			StringS(ResourceManager->GetHardwareTypeName(hwType)), __FILE__, __LINE__);
        return false;
    }

    if (UTL_DSP_UPCONVERSION_ENABLE_TASK == st.Task) 
    {
        if ((!AWGHSBQInversion->Validate(hwType, st.QInversion[pinIndex]))
            || (!AWGHSBCarrierFrequency->Validate(hwType, st.Carrier[pinIndex])))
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

void UTL_AWGHSB_PR_UPCONVERSION::WriteEnable (const utl_IPinML& pins, const UTL_DSP_UPCONVERSION_STRUCT& st) 
{
  // loop pins
  utl_IPinMLIter ipin; // Only program each instance once: pins.Begin(Remove) == Remove redundant instances
  utl_IRFloatM1DIter iCarrier(st.Carrier, ipin);
  utl_IREnumM1DIter eQinvert(st.QInversion, ipin);
  for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++) {
      UINT slot      = (*ipin).GetBoardSlot();
      UINT channel   = (*ipin).GetBoardChannel();
	  UINT instance  = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );

      StiAwgHsbBoard*  board  = LegacyDriver->GetBoard (slot);
      StiAwgHsbShadow* shadow = board->GetShadowPtr();;

      if ( STISTATUS_OK == LegacyDriver->EnableDUC(slot, channel) ) {
          SET_CACHE_4(AWGHSBUpConversionStatus, instance, TRUE);
      }

      double clkRate  = shadow->GetClockFreq();
      if ( STISTATUS_OK ==  LegacyDriver->SetLoFrequency(slot, channel, *iCarrier, clkRate) ) {
          SET_CACHE_4(AWGHSBCarrierFrequency, instance, *iCarrier);
      }
      
      bool qInverted = (*eQinvert == DSP_Q_INVERTED) ? true : false;
      if ( STISTATUS_OK == LegacyDriver->SetUpconverterQ(slot, channel, qInverted) ) {
          DSP_Q_INVERSION  qInv = (*eQinvert == DSP_Q_INVERTED) ? DSP_Q_INVERTED : DSP_Q_NORMAL;
          SET_CACHE_4(AWGHSBQInversion, instance, qInv);
      }
#ifdef TRACE_AWGHSB
      printf("TRACE[AWGHSB] => Enable Upconverter [slot=%d channel=%d]\n", slot, channel);
      printf("TRACE[AWGHSB] ===> Carrier Freq        : %f\n", *iCarrier);
      printf("TRACE[AWGHSB] ===> Dac Rate            : %f\n", clkRate);
      printf("TRACE[AWGHSB] ===> Inverted Q          : %s\n", qInverted ? "TRUE" : "FALSE");
#endif
    }
}

void UTL_AWGHSB_PR_UPCONVERSION::WriteDisable (const utl_IPinML& pins, const UTL_DSP_UPCONVERSION_STRUCT& st) 
{
  // loop pins
  utl_IPinMLIter ipin; // Only program each instance once: pins.Begin(Remove) == Remove redundant instances
  for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++) {
      UINT slot    = (*ipin).GetBoardSlot();
	  UINT channel = (*ipin).GetBoardChannel();
	  UINT instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
      
      if ( STISTATUS_OK == LegacyDriver->DisableDUC(slot, channel) )
        {
          SET_CACHE_4(AWGHSBUpConversionStatus, instance, FALSE);
        }
    }
}

// write
void UTL_AWGHSB_PR_UPCONVERSION::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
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
// UTL_AWGHSB_PR_WAVEFORM_SETUP_READ
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_WAVEFORM_SETUP_READ : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_AWGHSB_PR_WAVEFORM_SETUP_READ(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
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
		{
		  int instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
          *isample_rate = AWGHSBSampleRate->GetCache(instance);
      }
      }

      // task UTL_DSP_WAVEFORM_SETUP_READ_FILTER_TASK
      else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_FILTER_TASK)
      {
        utl_IRWEnumM1DIter ifilter(st.Filter, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
		  int instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
          *ifilter = AWGHSBFilterType->GetCache(instance);
      }
      }

      // task UTL_DSP_WAVEFORM_SETUP_READ_FILTER_FREQUENCY_TASK
      else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_FILTER_FREQUENCY_TASK)
      {
        utl_IRWFloatM1DIter ifrequency(st.FilterFrequency, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
		  int instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
          *ifrequency = AWGHSBFilterFrequency->GetCache(instance);
      }
      }

      // task UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK
      else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK)
      {
        utl_IRWFloatM1DIter irange(st.Range, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
		  int instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
          *irange = AWGHSBRange->GetCache(instance);
      }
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


//-------------------------------------------------------------------------------
// UTL_AWGHSB_PR_TUNING_WORD
//-------------------------------------------------------------------------------
class UTL_AWGHSB_PR_TUNING_WORD : public UTL_PROPERTY_STRUCT_PINML
{

public:

  // constructor
  UTL_AWGHSB_PR_TUNING_WORD(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) 
    : UTL_PROPERTY_STRUCT_PINML(property_id, description) {}

  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
  void Write    (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) ;
};


bool UTL_AWGHSB_PR_TUNING_WORD::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    #ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => UTL_AWGHSB_PR_TUNING_WORD::Validate ()\n");
    #endif

    const UTL_DSP_TUNING_WORD_STRUCT& st = (const UTL_DSP_TUNING_WORD_STRUCT&) value;

    if (UTL_DSP_TUNING_WORD_WRITE_TASK == st.Task) 
    {
        if (st.TuningWord < 0)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameters for AWGHSB Tuning Word statement",
                            UTL_VOID, NO_SITES, 
                            "property", this->GetName(),
                            __FILE__, __LINE__);
            return false;
        }
    }

    return true;
}

bool UTL_AWGHSB_PR_TUNING_WORD::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
    #ifdef TRACE_AWGHSB
        printf("TRACE[AWGHSB] => UTL_AWGHSB_PR_TUNING_WORD::Validate (hwType=%d, pinIndex=%d)\n", hwType, pinIndex);
        printf("TRACE[AWGHSB] ====> REQUIRED HW TYPES (%d or %d)\n", AWGHSBDriver->HWTypeSWGHSB, AWGHSBDriver->HWTypeAWGHSB_BL3);
    #endif

    const UTL_DSP_TUNING_WORD_STRUCT& st = (const UTL_DSP_TUNING_WORD_STRUCT&) value;

    if (UTL_DSP_TUNING_WORD_WRITE_TASK == st.Task) 
    {
        if (st.TuningWord < 0)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameters for AWGHSB Tuning Word statement",
                            UTL_VOID, NO_SITES, 
                            "property", this->GetName(),
                            __FILE__, __LINE__);
            return false;
        }
    }
    
    return true;
}

// write
void UTL_AWGHSB_PR_TUNING_WORD::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  // get reference to struct
  const UTL_DSP_TUNING_WORD_STRUCT& st = (const UTL_DSP_TUNING_WORD_STRUCT&) value;
  
  // task UTL_DSP_TUNING_WORD_WRITE_TASK
  if (UTL_DSP_TUNING_WORD_WRITE_TASK == st.Task) 
    {
	    unsigned64 tuningWord = st.TuningWord;
	    #ifdef TRACE_AWGHSB
			printf("TRACE[AWGHSB] => UTL_AWGHSB_PR_TUNING_WORD::Write (value=%lu)\n", tuningWord);
		#endif

	  utl_IPinMLIter   piter;
	  for (piter = pins.Begin(); !piter.End(); piter++)
	  {
		  UINT slot      = (*piter).GetBoardSlot();
          UINT channel   = (*piter).GetBoardChannel();
          LegacyDriver->SetLoTuningWord (slot, channel, (unsigned64)tuningWord);
	  }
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

class UTL_AWGHSB_PR_LOOP_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
  {
    const int maxBoards;
    public:
    UTL_AWGHSB_PR_LOOP_COUNT(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int maxBoards, int init) :
    UTL_PROPERTY_UNSIGNED_PM1D(property, flags, maxBoards, init), maxBoards(maxBoards)
    {}

    bool Validate (const utl_IPinML& pins, const UnsignedM1D& value) const override 
    {
      utl_IPinMLIter ipin;
      utl_IRUnsignedM1DIter valIter(value, ipin);
      for (ipin = pins.Begin(); !ipin.End(); ipin++) {
       if ( *valIter > 65534 ) {
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                    "LoopCount parameter for Waveform is out of range", *ipin,          
                                    "InvalidValue",    UnsignedS(*valIter),
                                    "Min",  IntS(0),
                                    "Max",  IntS(65534),
                                    __FILE__, __LINE__);
                    return false;
        }
      }
      
       return true;
    }

    void Write(const utl_IPinML& pins, const UnsignedM1D& value) override 
    {
          // get waveform manager instance
        UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
        if (!waveform_manager)
            return;

        

        const utl_HWAttr awgHwTypes(std::vector<int> { AWGHSBDriver->HWTypeAWGHSB, AWGHSBDriver->HWTypeAWGHSB_BL2, AWGHSBDriver->HWTypeAWGHSB_BL3, AWGHSBDriver->HWTypeSWGHSB });

        int const maxChannels(maxBoards * LTXC::MAX_CHANNELS_PER_BOARD_AWGHSB);
        int  dualChannel[maxBoards];
        bool prepChannel[maxChannels];
        LTXC::Cosmos::BitMask processedInstances;
        for (int boardNum = 0; boardNum < maxBoards; ++boardNum) dualChannel[boardNum]  = 0;
        for (int channel = 0; channel < maxChannels; ++channel)  prepChannel[channel] = false;

        utl_IPinMLIter ipin;
        utl_IRUnsignedM1DIter valIter(value, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ipin++) {
          

            // filter out non-awghsb pins
            int     hwType      = (*ipin).GetHardwareType();
            if (!awgHwTypes.Contains(hwType))
                continue;

            if ( *valIter > 65534 ) {
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                    "LoopCount parameter for Waveform is out of range", *ipin,          
                                    "InvalidValue",    UnsignedS(*valIter),
                                    "Min",  IntS(0),
                                    "Max",  IntS(65534),
                                    __FILE__, __LINE__);
                    return;
            }
      
            // resolve nAP, nAN, nBP, nBN resouces to a single channel
            // i.e>  AWGHSB1AP, AWGHSB1AN, AWGHSB1AP and AWGHSB1AN to a channel #0;
            //       AWGHSB2AP, AWGHSB2AN, AWGHSB2AP and AWGHSB2AN to a channel #1;
            //       etc ....
            UINT channelNum = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() ) >> 2;
            prepChannel[channelNum] = true;
        }

        // iterate thru prepChannel
        // if 2 channels on the same board are to be started, then start DUAL_CHANNEL
        for (int channel=0; channel<maxChannels; channel+=2)
            if ( prepChannel[channel] && prepChannel[channel+1] )
                dualChannel[channel>>1] = 1;

        // Loop all pins and prepare waveform
          for (ipin = pins.Begin() ; !ipin.End() ; ipin++) {
            int instance = GetAwgInstance( (*ipin).GetInstance(), (*ipin).GetResource() );
            if (processedInstances[instance]) continue;
            
            processedInstances += instance;
                SITE site    = (*ipin).GetSite();
                UINT slot    = (*ipin).GetBoardSlot();
                UINT channel = (*ipin).GetBoardChannel();
                int  hwType  = (*ipin).GetHardwareType();
        #ifdef TRACE_AWGHSB
                std::cout<<" site,"<<site<<", instance,"<<instance<<", name,"<<UTL_GetPinName(*ipin)<<std::endl;
        #endif

                
              LegacyDriver->SetLoopCount(slot, channel, *valIter);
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

// Informs driver manager if there are any boards (if so, keeps driver loaded)
void AWGHSB_DRIVER::SetBoardIDs(std::vector<UTL_BOARD_ENTRY>& crate_board_info, bool& OkayToUnload)
{
  LTXC::Core::Resource awgRsrcs("AWGHSB");  // Awghsb is the basic type all boards support.
  OkayToUnload = awgRsrcs.empty();
}


//-------------------------------------------------------------------------------
// AWGHSB_DRIVER::Initialize()
//-------------------------------------------------------------------------------
void AWGHSB_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
#ifdef TRACE_AWGHSB
  printf("TRACE[AWGHSB] => Entering AWGHSB_DRIVER::Initialize\n");
#endif

  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || (testerType.compare("Xseries") && testerType.compare("PHX")))
      return; // non valid tester type.

  LTXC::Core::Resource awgRsrcs("AWGHSB");  // Awghsb is the basic type all boards support.
  LTXC::Core::Resource swgRsrcs("SWGHSB");
  if (awgRsrcs.empty())
      return; // no resources found.  Should never happen since we are a plugin driver only loaded when the ConfigDriver loads us.

  int maxBoards(0);

  if (UTL_DRIVER_MODE_RUNTIME == driver_mode) {
    // Register the resource descriptor:
	{
		rsrcAWG = new UTL_RESOURCE_DSP_DESCRIPTOR(LTXC::UTL_HWTYPE_AWGHSB, LTXC::MAX_CHANNELS_PER_BOARD_AWGHSB, LTXC::MAX_RESOURCES_PER_CHANNEL_AWGHSB, 1, EVc_AnalogPin );
	}
	if (swgRsrcs.any())
	{
		rsrcSWG = new UTL_RESOURCE_DSP_DESCRIPTOR(LTXC::UTL_HWTYPE_SWGHSB, LTXC::MAX_CHANNELS_PER_BOARD_AWGHSB, LTXC::MAX_RESOURCES_PER_CHANNEL_AWGHSB, 1, EVc_AnalogPin );
	}

	UTL_RESOURCE_BOARD_INFO	boardInfo;
    if (!testerType.compare("Xseries")) 
	{ // legacy tester
      maxBoards = LTXC::MAX_BOARDS_XSERIES_AWGHSB;

		{
			boardInfo.HardwareType 	= HWTypeAWGHSB;
			boardInfo.BoardName 	= "AWGHSB";
			boardInfo.PartNumber 	= "974-1005";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 0;
			boardInfo.MaxVariation  = 1;
			rsrcAWG->AddHardwareType( HWTypeAWGHSB, boardInfo );
	
			boardInfo.HardwareType 	= HWTypeAWGHSB_BL2;
			boardInfo.BoardName 	= "AWGHSB_BL2";
			boardInfo.PartNumber 	= "974-1005";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 2;
			boardInfo.MaxVariation  = 2;
			rsrcAWG->AddHardwareType( HWTypeAWGHSB_BL2, boardInfo );
	
			boardInfo.HardwareType 	= HWTypeAWGHSB_BL3;
			boardInfo.BoardName 	= "AWGHSB_BL3";
			boardInfo.PartNumber 	= "974-1005";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 3;
			boardInfo.MaxVariation  = 99;
			rsrcAWG->AddHardwareType( HWTypeAWGHSB_BL3, boardInfo );
	
			boardInfo.HardwareType 	= HWTypeSWGHSB;
			boardInfo.BoardName 	= "SWGHSB";
			boardInfo.PartNumber 	= "974-1157";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 0;
			boardInfo.MaxVariation  = 255;
			rsrcAWG->AddHardwareType( HWTypeSWGHSB, boardInfo );
		}
	
		if (swgRsrcs.any())
		{
			boardInfo.HardwareType 	= HWTypeSWGHSB;
			boardInfo.BoardName 	= "SWGHSB";
			boardInfo.PartNumber 	= "974-1157";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 0;
			boardInfo.MaxVariation  = 255;
			rsrcSWG->AddHardwareType( HWTypeSWGHSB, boardInfo );
		}
    }
    else if (!testerType.compare("PHX")) 
	{ // PHX tester
      LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
      maxBoards = translator.getMaxPhysicalSlotsPerCage();

		{
			boardInfo.HardwareType 	= HWTypeAWGHSB;
			boardInfo.BoardName 	= "AWGHSB";
			boardInfo.PartNumber 	= "982-1005";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 0;
			boardInfo.MaxVariation  = 1;
			rsrcAWG->AddHardwareType( HWTypeAWGHSB, boardInfo );
	
			boardInfo.HardwareType 	= HWTypeAWGHSB_BL2;
			boardInfo.BoardName 	= "AWGHSB_BL2";
			boardInfo.PartNumber 	= "982-1005";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 2;
			boardInfo.MaxVariation  = 2;
			rsrcAWG->AddHardwareType( HWTypeAWGHSB_BL2, boardInfo );
	
			boardInfo.HardwareType 	= HWTypeAWGHSB_BL3;
			boardInfo.BoardName 	= "AWGHSB_BL3";
			boardInfo.PartNumber 	= "982-1005";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 3;
			boardInfo.MaxVariation  = 99;
			rsrcAWG->AddHardwareType( HWTypeAWGHSB_BL3, boardInfo );
	
			boardInfo.HardwareType 	= HWTypeSWGHSB;
			boardInfo.BoardName 	= "SWGHSB";
			boardInfo.PartNumber 	= "982-1157";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 0;
			boardInfo.MaxVariation  = 255;
			rsrcAWG->AddHardwareType( HWTypeSWGHSB, boardInfo );
		}
	
		if (swgRsrcs.any())
		{
			boardInfo.HardwareType 	= HWTypeSWGHSB;
			boardInfo.BoardName 	= "SWGHSB";
			boardInfo.PartNumber 	= "982-1157";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 0;
			boardInfo.MaxVariation  = 255;
			rsrcSWG->AddHardwareType( HWTypeSWGHSB, boardInfo );
		}
    }

	std::vector< std::string >	awgPrefixes;
	awgPrefixes.push_back( "AWG" );  // AWG is generic name used by all channels.

	std::vector< std::string >	awgSuffixes;
	awgSuffixes.push_back( "AP" );
	awgSuffixes.push_back( "AN" );
	awgSuffixes.push_back( "BP" );
	awgSuffixes.push_back( "BN" );

	{
		rsrcAWG->SetPrefixes( awgPrefixes );
		rsrcAWG->SetSuffixes( awgSuffixes );
		RegisterResource(rsrcAWG);
		AwgHsbResourceType 	= rsrcAWG->GetResourceType();
		firstAwgHSBResource = rsrcAWG->GetFirstResource();
		numAwgHSBResources  = rsrcAWG->GetResourceNum();
		lastAwgHSBResource 	= firstAwgHSBResource + numAwgHSBResources - 1;

#if 0
	printf( "\t  #### AWGHSB : type %4d first %6d last %6d num %5d\n", 
			AwgHsbResourceType, firstAwgHSBResource, lastAwgHSBResource, numAwgHSBResources );
#endif
	}
    if (swgRsrcs.any())
	{
		rsrcSWG->SetPrefixes( awgPrefixes );
		rsrcSWG->SetSuffixes( awgSuffixes );
		RegisterResource(rsrcSWG);
		SwgHsbResourceType 	= rsrcSWG->GetResourceType();
		firstSwgHSBResource = rsrcSWG->GetFirstResource();
		numSwgHSBResources  = rsrcSWG->GetResourceNum();
		lastSwgHSBResource 	= firstSwgHSBResource + numSwgHSBResources - 1;

#if 0
		printf( "\t  #### SWGHSB : type %4d first %6d last %6d num %5d\n", 
				SwgHsbResourceType, firstSwgHSBResource, lastSwgHSBResource, numSwgHSBResources );
#endif
	}
  }

  // Get pointer to legacy StepTech driver as file scope pointer 
  // and it'll be referenced by many other entities in file scope
  LegacyDriver = (StiAwgHsb*)GetIDriverPointer(TH_SLOT_AWGHSB);
  if (!LegacyDriver)
      return;

  // Get pointer to DSP waveform manager instance 
  // that will be used by other entities in file scope
  //WaveformMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();

  // maxResources will internally be multiplied
  int maxResources(maxBoards * LTXC::MAX_RESOURCES_PER_BOARD_AWGHSB);
  maxBoards *= GetResourceManager()->GetCagesPerTester();

  indexer 		= new AwgHSBPinIndexer();
  indexerBoard 	= new AwgHSBPinIndexer();

  // register atomic properties
  RegisterProperty (AWGHSBCarrierFrequency          = new UTL_AWGHSB_PR_CARRIER                      (UTL_DSP_PR_CARRIER,               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBConfiguration             = new UTL_AWGHSB_PR_CONFIGURATION                (UTL_DSP_PR_CONFIGURATION,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), maxResources, DSP_CONFIG_DIRECT));
  RegisterProperty (AWGHSBConnectModeDUT            = new UTL_AWGHSB_PR_CONNECT_MODE_DUT             (UTL_DSP_PR_CONNECT_MODE_DUT,      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBConnectModeABUS           = new UTL_AWGHSB_PR_CONNECT_MODE_ABUS            (UTL_DSP_PR_CONNECT_MODE_ABUS,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBConnectModeUsrCoax        = new UTL_AWGHSB_PR_CONNECT_MODE_COAX1           (UTL_DSP_PR_CONNECT_MODE_COAX1,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBConnectModeSysCoax        = new UTL_AWGHSB_PR_CONNECT_MODE_COAX2           (UTL_DSP_PR_CONNECT_MODE_COAX2,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBConnectModeCalCoax        = new UTL_AWGHSB_PR_CONNECT_MODE_COAX3           (UTL_DSP_PR_CONNECT_MODE_COAX3,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));

  RegisterProperty (AWGHSBConnectStateDUT           = new UTL_AWGHSB_PR_CONNECT_STATE_DUT            (UTL_DSP_PR_CONNECT_STATE_DUT,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBConnectStateABUS          = new UTL_AWGHSB_PR_CONNECT_STATE_ABUS           (UTL_DSP_PR_CONNECT_STATE_ABUS,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBConnectStateUsrCoax       = new UTL_AWGHSB_PR_CONNECT_STATE_COAX1          (UTL_DSP_PR_CONNECT_STATE_COAX1,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBConnectStateSysCoax       = new UTL_AWGHSB_PR_CONNECT_STATE_COAX2          (UTL_DSP_PR_CONNECT_STATE_COAX2,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBConnectStateCalCoax       = new UTL_AWGHSB_PR_CONNECT_STATE_COAX3          (UTL_DSP_PR_CONNECT_STATE_COAX3,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBAnalogGain                = new UTL_AWGHSB_PR_ANALOG_GAIN                  (UTL_DSP_PR_ANALOG_GAIN,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY+UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResources));
  RegisterProperty (AWGHSBDigitalGain               = new UTL_AWGHSB_PR_DIGITAL_GAIN                 (UTL_DSP_PR_DIGITAL_GAIN,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBAutoGain                  = new UTL_AWGHSB_PR_AUTO_GAIN                    (UTL_DSP_PR_AUTO_GAIN,             (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY+UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResources));
  RegisterProperty (AWGHSBDividerValue              = new UTL_AWGHSB_PR_DIVIDER_VALUE                (UTL_DSP_PR_DIVIDER_VALUE,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBVcoDividerValue           = new UTL_AWGHSB_PR_VCO_DIVIDER_VALUE            (UTL_DSP_PR_VCO_DIVIDER_VALUE,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBDUTImpedance              = new UTL_AWGHSB_PR_DUT_IMPEDANCE                (UTL_DSP_PR_DUT_IMPEDANCE,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBConnectDZ                 = new UTL_AWGHSB_PR_CONNECT_DZ                   (UTL_DSP_PR_CONNECT_DZ,            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBConnectModeDUTABUS        = new UTL_AWGHSB_PR_CONNECT_MODE_DUT_ABUS        (UTL_DSP_PR_CONNECT_MODE_DUT_ABUS, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBConnectStateDUTABUS       = new UTL_AWGHSB_PR_CONNECT_STATE_DUT_ABUS       (UTL_DSP_PR_CONNECT_STATE_DUT_ABUS,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBInitialize                = new UTL_AWGHSB_PR_INITIALIZE                   (UTL_DSP_PR_INITIALIZE,            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ  | UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty (AWGHSBInterpolationMode         = new UTL_AWGHSB_PR_INTERPOLATION_MODE           (UTL_DSP_PR_INTERPOLATION_MODE,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ), maxResources));
  RegisterProperty (AWGHSBInterpolationRatio        = new UTL_AWGHSB_PR_INTERPOLATION_RATIO          (UTL_DSP_PR_INTERPOLATION_RATIO,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBInterpolationRatioSW      = new UTL_AWGHSB_PR_INTERPOLATION_RATIO_SW       (UTL_DSP_PR_INTERPOLATION_RATIO_SW,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBFilterType                = new UTL_AWGHSB_PR_FILTER                       (UTL_DSP_PR_FILTER,                (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBFilterFrequency           = new UTL_AWGHSB_PR_FILTER_FREQUENCY             (UTL_DSP_PR_FILTER_FREQUENCY,      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBFunction                  = new UTL_AWGHSB_PR_FUNCTION                     (UTL_DSP_PR_FUNCTION,              (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), maxResources, DSP_FUNCTION_AC));
  RegisterProperty (AWGHSBLowSamplingMode           = new UTL_AWGHSB_PR_LOW_SAMPLING_MODE            (UTL_DSP_PR_LOW_SAMPLING_MODE,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ), maxResources));
  RegisterProperty (AWGHSBOffset                    = new UTL_AWGHSB_PR_OFFSET                       (UTL_DSP_PR_OFFSET,                (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY+UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResources));
  RegisterProperty (AWGHSBOffsetMode                = new UTL_AWGHSB_PR_OFFSET_MODE                  (UTL_DSP_PR_OFFSET_MODE,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBStatus                    = new UTL_AWGHSB_PR_STATUS                       (UTL_DSP_PR_STATUS,                (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE), maxResources) ); 
  AWGHSBintStatus                                   = new UTL_AWGHSB_PR_INT_STATUS                       ( (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources );
  RegisterProperty (AWGHSBClockFrequency            = new UTL_AWGHSB_PR_CLOCK_FREQUENCY              (UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources ));
  RegisterProperty (AWGHSBPoints                    = new UTL_AWGHSB_PR_POINTS                       (UTL_DSP_PR_POINTS,                (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ  | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE), maxResources));
  RegisterProperty (AWGHSBQInversion                = new UTL_AWGHSB_PR_Q_INVERSION                  (UTL_DSP_PR_Q_INVERSION,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBRange                     = new UTL_AWGHSB_PR_RANGE                        (UTL_DSP_PR_RANGE,                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY+UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResources));
  RegisterProperty (AWGHSBAdjustedRange             = new UTL_AWGHSB_PR_ADJUSTED_RANGE               (UTL_DSP_PR_ADJUSTED_RANGE,        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBResolution                = new UTL_AWGHSB_PR_RESOLUTION                   (UTL_DSP_PR_RESOLUTION,            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), maxResources, DSP_RESOLUTION_HS));
  RegisterProperty (AWGHSBSampleRate                = new UTL_AWGHSB_PR_SAMPLE_RATE                  (UTL_DSP_PR_SAMPLE_RATE,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ), maxResources));
  RegisterProperty (AWGHSBSequencerFlag1            = new UTL_AWGHSB_PR_SEQUENCER_FLAG_X_VALUE       (UTL_DSP_PR_SEQUENCER_FLAG_1_VALUE,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBSequencerFlag2            = new UTL_AWGHSB_PR_SEQUENCER_FLAG_X_VALUE       (UTL_DSP_PR_SEQUENCER_FLAG_2_VALUE,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBSequencerFlag3            = new UTL_AWGHSB_PR_SEQUENCER_FLAG_X_VALUE       (UTL_DSP_PR_SEQUENCER_FLAG_3_VALUE,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBSequencerFlag4            = new UTL_AWGHSB_PR_SEQUENCER_FLAG_X_VALUE       (UTL_DSP_PR_SEQUENCER_FLAG_4_VALUE,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBSequencerFlag5            = new UTL_AWGHSB_PR_SEQUENCER_FLAG_X_VALUE       (UTL_DSP_PR_SEQUENCER_FLAG_5_VALUE,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBSequencerFlag6            = new UTL_AWGHSB_PR_SEQUENCER_FLAG_X_VALUE       (UTL_DSP_PR_SEQUENCER_FLAG_6_VALUE,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBSequencerFlag7            = new UTL_AWGHSB_PR_SEQUENCER_FLAG_X_VALUE       (UTL_DSP_PR_SEQUENCER_FLAG_7_VALUE,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBSequencerFlag8            = new UTL_AWGHSB_PR_SEQUENCER_FLAG_X_VALUE       (UTL_DSP_PR_SEQUENCER_FLAG_8_VALUE,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBSequencerJump             = new UTL_AWGHSB_PR_SEQUENCER_JUMP               (UTL_DSP_PR_SEQUENCER_JUMP,        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ), maxResources));
  RegisterProperty (AWGHSBStaticDC                  = new UTL_AWGHSB_PR_STATIC_DC                    (UTL_DSP_PR_STATIC_DC,             (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ+UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResources));
  RegisterProperty (AWGHSBStopLevel                 = new UTL_AWGHSB_PR_STOP_LEVEL                   (UTL_DSP_PR_STOP_LEVEL,            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ), maxResources));
  RegisterProperty (AWGHSBTriggerEventStart         = new UTL_AWGHSB_PR_TRIGGER_EVENT                (UTL_DSP_PR_TRIGGER_EVENT_START,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerEventStep          = new UTL_AWGHSB_PR_TRIGGER_EVENT                (UTL_DSP_PR_TRIGGER_EVENT_STEP ,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerEventStop          = new UTL_AWGHSB_PR_TRIGGER_EVENT                (UTL_DSP_PR_TRIGGER_EVENT_STOP ,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerEventNext          = new UTL_AWGHSB_PR_TRIGGER_EVENT                (UTL_DSP_PR_TRIGGER_EVENT_NEXT ,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerEventGate          = new UTL_AWGHSB_PR_TRIGGER_EVENT                (UTL_DSP_PR_TRIGGER_EVENT_GATE ,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerStatusStart        = new UTL_AWGHSB_PR_TRIGGER_STATUS_START         (UTL_DSP_PR_TRIGGER_STATUS_START,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerStatusStep         = new UTL_AWGHSB_PR_TRIGGER_STATUS_STEP          (UTL_DSP_PR_TRIGGER_STATUS_STEP,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerStatusStop         = new UTL_AWGHSB_PR_TRIGGER_STATUS_STOP          (UTL_DSP_PR_TRIGGER_STATUS_STOP,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerStatusNext         = new UTL_AWGHSB_PR_TRIGGER_STATUS_NEXT          (UTL_DSP_PR_TRIGGER_STATUS_NEXT,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerSourceStart        = new UTL_AWGHSB_PR_TRIGGER_SOURCE_START         (UTL_DSP_PR_TRIGGER_SOURCE_START,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBTriggerSourceStep         = new UTL_AWGHSB_PR_TRIGGER_SOURCE_STEP          (UTL_DSP_PR_TRIGGER_SOURCE_STEP,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBTriggerSourceStop         = new UTL_AWGHSB_PR_TRIGGER_SOURCE_STOP          (UTL_DSP_PR_TRIGGER_SOURCE_STOP,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBTriggerSourceNext         = new UTL_AWGHSB_PR_TRIGGER_SOURCE_NEXT          (UTL_DSP_PR_TRIGGER_SOURCE_NEXT,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBTriggerSourceMarker       = new UTL_AWGHSB_PR_TRIGGER_SOURCE_MARKER        (UTL_DSP_PR_TRIGGER_SOURCE_MARKER_1, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerSyncRefStart       = new UTL_AWGHSB_PR_TRIGGER_SYNCREF              (UTL_DSP_PR_TRIGGER_SYNCREF_START, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerSyncRefStep        = new UTL_AWGHSB_PR_TRIGGER_SYNCREF              (UTL_DSP_PR_TRIGGER_SYNCREF_STEP,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerSyncRefStop        = new UTL_AWGHSB_PR_TRIGGER_SYNCREF              (UTL_DSP_PR_TRIGGER_SYNCREF_STOP,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerSyncRefNext        = new UTL_AWGHSB_PR_TRIGGER_SYNCREF              (UTL_DSP_PR_TRIGGER_SYNCREF_NEXT,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerSyncLineStart      = new UTL_AWGHSB_PR_TRIGGER_SYNCLINE             (UTL_DSP_PR_TRIGGER_SYNCLINE_START, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerSyncLineStep       = new UTL_AWGHSB_PR_TRIGGER_SYNCLINE             (UTL_DSP_PR_TRIGGER_SYNCLINE_STEP,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerSyncLineStop       = new UTL_AWGHSB_PR_TRIGGER_SYNCLINE             (UTL_DSP_PR_TRIGGER_SYNCLINE_STOP,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerSyncLineNext       = new UTL_AWGHSB_PR_TRIGGER_SYNCLINE             (UTL_DSP_PR_TRIGGER_SYNCLINE_NEXT,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerSyncLineMarker     = new UTL_AWGHSB_PR_TRIGGER_SYNCLINE             (UTL_DSP_PR_TRIGGER_SYNCLINE_MARKER_1,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBUpConversionStatus        = new UTL_AWGHSB_PR_UPCONVERSION_STATUS          (UTL_DSP_PR_UPCONVERSION_STATUS,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResources ));
  RegisterProperty (AWGHSBWait                      = new UTL_AWGHSB_PR_WAIT                         (UTL_DSP_PR_WAIT,                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE|UTL_PROPERTY_WITHOUT_CACHE), maxResources));
  RegisterProperty (AWGHSBMarkerState               = new UTL_AWGHSB_PR_MARKER_STATE                 (UTL_DSP_PR_MARKER_STATE,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerStatusMarker1      = new UTL_AWGHSB_PR_TRIGGER_STATUS_MARKER_1      (UTL_DSP_PR_TRIGGER_STATUS_MARKER_1, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerStatusMarker2      = new UTL_AWGHSB_PR_TRIGGER_STATUS_MARKER_2      (UTL_DSP_PR_TRIGGER_STATUS_MARKER_2, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerSyncRefMarker1     = new UTL_AWGHSB_PR_TRIGGER_SYNCREF_MARKER_1     (UTL_DSP_PR_TRIGGER_SYNCREF_MARKER_1,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBTriggerSyncRefMarker2     = new UTL_AWGHSB_PR_TRIGGER_SYNCREF_MARKER_2     (UTL_DSP_PR_TRIGGER_SYNCREF_MARKER_2,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));
  RegisterProperty (AWGHSBWaveformLoad              = new UTL_AWGHSB_PR_WAVEFORM_LOAD                (UTL_DSP_PR_WAVEFORM_LOAD,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty (AWGHSBSampleClockRef            = new UTL_AWGHSB_PR_SAMPLE_CLOCK_REFERENCE       (UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), maxResources, DSP_CLOCK_REF_AUTO));

  RegisterProperty (AWGHSBSampleClockSource         = new UTL_AWGHSB_PR_SAMPLE_CLOCK_SOURCE          (UTL_DSP_PR_SAMPLE_CLOCK_SOURCE,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources));
  RegisterProperty (AWGHSBTimeout                   = new UTL_AWGHSB_PR_TIMEOUT                      (UTL_DSP_PR_TIMEOUT,               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));

  RegisterProperty (AWGHSBSelectedPatternName       = new UTL_AWGHSB_PR_SELECTED_PATTERN_NAME        (UTL_DSP_PR_SELECTED_PATTERN_NAME, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources));

  // register struct pinml, int pinml or read only properties
  RegisterProperty (new UTL_AWGHSB_PR_CONNECT               (UTL_DSP_PR_CONNECT,               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ), maxBoards));
  RegisterProperty (new UTL_AWGHSB_PR_GAIN                  (UTL_DSP_PR_GAIN,                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty (new UTL_AWGHSB_PR_MARKER                (UTL_DSP_PR_MARKER,                (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty(AWGHSBPrepare = new UTL_AWGHSB_PR_PREPARE(UTL_DSP_PR_PREPARE,               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ), maxBoards));
  RegisterProperty (new UTL_AWGHSB_PR_SAMPLE_CLOCK          (UTL_DSP_PR_SAMPLE_CLOCK,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty (new UTL_AWGHSB_PR_SEQUENCE              (UTL_DSP_PR_SEQUENCE,              (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_VALIDATE|UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty (new UTL_AWGHSB_PR_SEQUENCER             (UTL_DSP_PR_SEQUENCER,             (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty (new UTL_AWGHSB_PR_SEQUENCER_FLAG_VALUE  (UTL_DSP_PR_SEQUENCER_FLAG_VALUE,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_VALIDATE|UTL_PROPERTY_WITHOUT_WRITE)));
  RegisterProperty (new UTL_AWGHSB_PR_SEQUENCER_FLAGS_VALUE (UTL_DSP_PR_SEQUENCER_FLAGS_VALUE, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_VALIDATE|UTL_PROPERTY_WITHOUT_WRITE), maxResources));
  RegisterProperty (new UTL_AWGHSB_PR_START                 (UTL_DSP_PR_START,                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE), maxBoards));
  RegisterProperty (new UTL_AWGHSB_PR_STOP                  (UTL_DSP_PR_STOP,                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty (new UTL_AWGHSB_PR_TRIGGER_CONNECT       (UTL_DSP_PR_TRIGGER_CONNECT,       (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty (new UTL_AWGHSB_PR_UPCONVERSION          (UTL_DSP_PR_UPCONVERSION,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty (new UTL_AWGHSB_PR_WAVEFORM              (UTL_DSP_PR_WAVEFORM,              (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_VALIDATE|UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty (new UTL_AWGHSB_PR_WAVEFORM_SETUP_READ   (UTL_DSP_PR_WAVEFORM_SETUP_READ,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE)));

  RegisterProperty (new UTL_AWGHSB_PR_ABUS_CONNECT_QUERY    (UTL_DSP_PR_ABUS_CONNECT_QUERY,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY )));
  RegisterProperty (new UTL_AWGHSB_PR_ABUS_CONNECT_SETUP    (UTL_DSP_PR_ABUS_CONNECT_SETUP,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY)));

  RegisterProperty (new UTL_AWGHSB_PR_TUNING_WORD	        (UTL_DSP_PR_TUNING_WORD,	       (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty (new UTL_AWGHSB_CLEANUP_RF_AWGS          (UTL_DSP_PR_CLEANUP_RF_AWGS,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE)));

  RegisterProperty(new UTL_AWGHSB_PR_LOOP_COUNT              (UTL_DSP_PR_LOOP_COUNT,               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY), maxBoards, 1));

  // diag properties
  if( UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG)
  {
      RegisterProperty(new UTL_AWGHSB_PR_RELAY    			(UTL_DSP_PR_RELAY,    		(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
  }

  rfRsrcs = swgRsrcs;
  rfRsrcs &= LTXC::Core::Resource("RF_CONFIGURED"); // swgRsrcs filtered to those used for RF
  if (rfRsrcs.any()) {

    // After AWGHSB_DRIVER::Initialize(), set up lookup table.
    // swgRsrcs (Core::Resource) and rsrcSWG (UTL_RESOURCE_DESCRIPTOR) have 1-to-1 mapping, so can
    // use RsrcItemIter on the resource to match up to the UTL_RESOURCE_DESCRIPTOR used by IPinMLIter.
    // The swgRsrcs are iterated through so the instance numbers can be incremented continuously.

    int pinInstance(0);
    for (LTXC::Core::RsrcItemIter rsrcItr(swgRsrcs); (!rsrcItr.atEnd() && pinInstance < rsrcSWG->GetResourceNum()); ++rsrcItr, ++pinInstance) {
      int tbRsrcInst = rsrcItr->currInstrInfo()->getInstanceIndex() * LTXC::MAX_RESOURCES_PER_BOARD_AWGHSB + rsrcItr->getInstrRelativeId();
      int utlResource = rsrcSWG->GetResource(pinInstance);
      int awgInstance = GetAwgInstance(pinInstance, utlResource); // acounts for AWG/SWG offset and adds to instance
      awgInstanceByRsrcNums[rsrcItr.getResourceItem().getRsrcNum()] = awgInstance;
    }
  }

  // Register the GDT instrument for the hardware type 
  RegisterGDTInstrument(new AWGHSB_GDT_Instrument(HWTypeSWGHSB)); 
  RegisterGDTInstrument(new AWGHSB_GDT_Instrument(HWTypeAWGHSB_BL3)); 
  RegisterGDTInstrument(new AWGHSB_GDT_Instrument(HWTypeAWGHSB_BL2)); 
  RegisterGDTInstrument(new AWGHSB_GDT_Instrument(HWTypeAWGHSB)); 

  // Get instance of property manager
  AWGHSBPropertyManager = ::AWGHSBDriver->GetPropertyManager();

#ifdef TRACE_AWGHSB
  printf("TRACE[AWGHSB] => Leaving AWGHSB_DRIVER::Initialize\n");
#endif
}



//-------------------------------------------------------------------------------
// AWGHSB_DRIVER::InitializeEntirePropertyCache()
//-------------------------------------------------------------------------------
void AWGHSB_DRIVER::InitializeEntirePropertyCache()
{
    for (int idx = 0; idx < GetPropertiesNum(); idx++)
    {
        if (GetProperty(idx))
        {
            GetProperty(idx)->InitializeCache();
        }
    }
    AWGHSBintStatus->InitializeCache();
}


//-------------------------------------------------------------------------------
// AWGHSB_DRIVER::InitializeAllBoards()
//-------------------------------------------------------------------------------
void AWGHSB_DRIVER::InitializeAllBoards()
{
    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
    {
        if (LegacyDriver && LegacyDriver->IsThis(i))
        {
            STISTATUS status = LegacyDriver->BoardInit(i);
        	if (status != STISTATUS_OK)
			{
        UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, 
                        "Call to BoardInit in legacy driver failed",
                        UTL_VOID, 
                        NO_SITES, 
                        "Board #", 
                        IntS(i), 
                        __FILE__, 
                        __LINE__);
      }
    }
  }
}


//-------------------------------------------------------------------------------
// AWGHSB_DRIVER::ProcessEvent()
//-------------------------------------------------------------------------------
void AWGHSB_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
    switch (driver_event)
    {
    case UTL_DRIVER_EVENT_PROGRAM_START:                                            
        break;
    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:       
    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:                                        
    case UTL_DRIVER_EVENT_POWER_CYCLED:     
        InitializeEntirePropertyCache();
        InitializeAllBoards();
        break; 
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:                                       
        InitializeAllBoards();							//	make sure everything is off - SPR 154771
        break;
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:    
        InitializeEntirePropertyCache(); 
        if (LegacyDriver)
            LegacyDriver->WriteSwitchCount();
        break;
    case UTL_DRIVER_EVENT_END_OF_TEST:            
        abusConnectionID = 0;                  // used in abus connection management
        break;
    case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:                                     
        break;
    case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:                                   
        break;
    case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:                                     
        break;
    default:                                                                        
        break;
    }
}

#ifdef AWGHSB_PLUGIN
//**************************************************************************************************
namespace {
    // AWGHSB changed to a plugin idriver. It is loaded by our instrument ConfigDriver.
    // This eliminates the "extern C get_<>_driver_instance() method.
    class AWGHSBFactory : public UTL_DRIVER_MANAGER::PluginFactory<AWGHSB_DRIVER> {
    public:
        AWGHSBFactory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<AWGHSB_DRIVER>("awghsb") {
            AWGHSBDriver = static_cast<AWGHSB_DRIVER*>(getDriver());
        }
        ~AWGHSBFactory() {}
    };
    AWGHSBFactory awghsbFac;  // Our load-time instantiator. Replaces the extern C get_driver interface.
}
//**************************************************************************************************
#else
//--------------------------------------------------------------------------------------------------------------------------
// get_dighsb_driver_instance()
//--------------------------------------------------------------------------------------------------------------------------
extern "C" UTL_DRIVER* get_awghsb_driver_instance()
{
    if (!AWGHSBDriver)
    {
        AWGHSBDriver = new AWGHSB_DRIVER();
    }
    return AWGHSBDriver;
}
#endif
