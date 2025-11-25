//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dctm_properties.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2012-07-09 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include <UnisonDriverDiag.h>

// dctm
#include "dctm_pincheck.h"
#include "config/phx_dctm/DCTM_MatrixDefines.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// maximum number of DCTM resources (4 resource/channel x 4 channels/board x 16 boards/crate x 4 crates)
#define UTL_DCTM_MAX_CHANNELS 1024


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// pointer to property manager object
extern UTL_PROPERTY_MANAGER* DCTMPM;

// debug
extern bool DCTMDBG;

#if 0
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INLINES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
inline bool DCTM_AC(int instance) { return DCTMFunction->GetCache(instance) == DSP_FUNCTION_AC; }
inline bool DCTM_AC(const utl_IPinML& pins) { return DCTMAC = (DCTMFunction->Validate(pins) == DSP_FUNCTION_AC); }

// resource macros
inline bool DCTM_SRC(int instance) { return (((instance - 1) / 2) % 2) == 0; }
inline bool DCTM_MSR(int instance) { return (((instance - 1) / 2) % 2) == 1; }
inline bool DCTM_AC_SRC(int instance) { return DCTMAC && DCTM_SRC(instance); }
inline bool DCTM_AC_MSR(int instance) { return DCTMAC && DCTM_MSR(instance); }
inline bool DCTM_DC_SRC(int instance) { return !DCTMAC && DCTM_SRC(instance); }
inline bool DCTM_DC_MSR(int instance) { return !DCTMAC && DCTM_MSR(instance); }
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DCTMxPinIndexer class
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace {
	// Pin/Cache indexer for the OSPREY/DiamondX DCTMx instrument.
	//  This has multiple dut connections for every instrument channel.
   	class DCTMxPinIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
		const LTXC::Core::InstrumentTypeInfo &_typeInfo;
	public:
		DCTMxPinIndexer(const LTXC::Core::InstrumentTypeInfo &tInfo): _typeInfo(tInfo) {}
		~DCTMxPinIndexer() {}

		static int ItemsPerInstr() {
			return LTXC::Phoenix::DCTM_MatrixDefines::ChanSize;
		}

		int GetPinInstance(const utl_PinSRec &ps) const {

			int instance 		= ps.GetInstance();
			int hwType	 		= ps.GetHardwareType();
			int instanceCheck 	= CONVERT_INSTANCE(ps);
			return instanceCheck;
			//*/
		}

		int GetNumInstances(int numInstances) const {
			int num(_typeInfo.getInstrumentList().size() * LTXC::Phoenix::DCTM_MatrixDefines::PortDiv);
			return num;  // Num Cache items is NumBoards * ItemsPerInstrument.
		}

	private: // Disallow copies of any kind;
		DCTMxPinIndexer(const DCTMxPinIndexer&);
		DCTMxPinIndexer &operator=(const DCTMxPinIndexer&);
	};
}

extern const UTL_PROPERTY_PINBASE_INDEXER *dctmIndexer;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_FUNCTION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the current function: AC or DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_FUNCTION : public UTL_PROPERTY_ENUM_PM1D<DSP_FUNCTION>
{
	public:
	
		// constructor
		UTL_DCTM_PR_FUNCTION(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
				UTL_PROPERTY_ENUM_PM1D<DSP_FUNCTION>(property_id, description, maxResources, DSP_FUNCTION_DC, *dctmIndexer), isAC(false)
		{
			AddConstraint(DSP_FUNCTION_AC);
			AddConstraint(DSP_FUNCTION_DC);
		}

		// Is??? methods
		bool IsAC() 
		{ 
			return isAC; 
		}
		bool IsAC(int instance) 
		{ 
			bool result = (this->GetCache(instance) == DSP_FUNCTION_AC);
			if (DCTMDRV->IsPHX())
			{
				result = isAC;
			}
			return result;
		}
		bool IsMsr(int instance) 
		{ 
			bool result = ((instance / 2) % 2) == 1; 
			return result;
		}
		bool IsACSrc(int instance) 
		{ 
			bool result =  IsAC(instance) && (IsMsr(instance) == false); 
			return result;
		}
		bool IsACMsr(int instance) 
		{ 
			bool result =  IsAC(instance) &&  IsMsr(instance); 
			return result;
		}
		bool IsDCSrc(int instance) 
		{ 
			bool result = (IsAC(instance) == false) && (IsMsr(instance) == false); 
			return result;
		}
		bool IsDCMsr(int instance) 
		{ 
			bool result = (IsAC(instance) == false) &&  IsMsr(instance); 
			return result;
		}

		bool IsAC(const utl_IPinML& pins)
		{
			if (DCTMDRV->NoTester())
				return false;

			if (DCTMDRV->IsPHX())
			{
				bool 	first 	= true;
				bool	acType 	= false;
				StringS	firstResource( NULL );
				StringS	firstPin	 ( NULL );
				bool	firstPinIsAC( false );
				for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++)
				{
					int 	instance = CONVERT_INSTANCE(*ipin);
					int 	hwType	 = (*ipin).GetHardwareType();
							acType	 = (DCTMDRV->HWTypeDCTMACMTX == hwType) ? true : false;

					if (first)
					{
						first = false;
						firstResource = (*ipin).GetResourceName();
						firstPin      = (*ipin).GetPinName();
						firstPinIsAC  = acType;
						SetAC( acType );
						continue;
					}
					if ( firstPinIsAC != acType )
					{
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Mixture of AC and DC pins is not allowed", UTL_VOID, NO_SITES, 
								"First Pin", (*ipin).GetPinName(), "Resource", firstResource, "Current Pin", firstPin, "Resource", (*ipin).GetResourceName(), __FILE__, __LINE__);
						return false;
					}
				}
			}
			else
			{
				DSPFunctionM1D function;
				if (!GetScalar(pins, function))
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid mixed AC and DC pins", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
				isAC = (function.GetScalarValue() == DSP_FUNCTION_AC);
			}
			return isAC;
		}

		// get 
		void Get (const utl_IPinML& pins, DSPFunctionM1D& value)
		{
			if (DCTMDRV->IsPHX())
			{
				for (utl_IPinMLIter ipin = pins.Begin() ; !ipin.End() ; ++ipin)
				{
					int  instance = CONVERT_INSTANCE(*ipin);
					int hwType	  = (*ipin).GetHardwareType();
					if ( DCTMDRV->HWTypeDCTMACMTX == hwType )
					{
						value[(*ipin).GetSite()][(*ipin).GetPinIndex()] = DSP_FUNCTION_AC;
					}
					else
					{
						value[(*ipin).GetSite()][(*ipin).GetPinIndex()] = DSP_FUNCTION_DC;
					}
				}
			}
			else
			{
				UTL_PROPERTY_ENUM_PM1D<DSP_FUNCTION>::Get(pins, value);
			}
		}

		// validate
		bool Validate (const utl_IPinML& pins, const DSPFunctionM1D& value) const;

	private:

		void	SetAC( int acVal ) { isAC = acVal; }
		bool 	isAC;
};

extern UTL_DCTM_PR_FUNCTION*                  DCTMFunction;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_INVALID_MEASURE_VALUE_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the invalid measure value for AC measure
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_INVALID_MEASURE_VALUE_AC : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_INVALID_MEASURE_VALUE_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, UTL_DCTM_MAX_CHANNELS, UTL_FAIL_VALUE, *dctmIndexer)
    {
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_INVALID_MEASURE_VALUE_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the invalid measure value for DC measure
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_INVALID_MEASURE_VALUE_DC : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_INVALID_MEASURE_VALUE_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, UTL_DCTM_MAX_CHANNELS, UTL_FAIL_VALUE, *dctmIndexer)
    {
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_OVERRANGE_MODE_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_OVERRANGE_MODE_AC : public UTL_PROPERTY_ENUM_PM1D<DSP_OVERRANGE>
{
  public:

    // constructor
    UTL_DCTM_PR_OVERRANGE_MODE_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_ENUM_PM1D<DSP_OVERRANGE> (property_id, description, maxResources, DSP_OVERRANGE_DEFAULT, *dctmIndexer)
    {
		AddConstraint(DSP_OVERRANGE_DEFAULT);
		AddConstraint(DSP_OVERRANGE_HI_POS);
		AddConstraint(DSP_OVERRANGE_HI_NEG);
		AddConstraint(DSP_OVERRANGE_LO_POS);
		AddConstraint(DSP_OVERRANGE_LO_NEG);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_OVERRANGE_MODE_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_OVERRANGE_MODE_DC : public UTL_PROPERTY_ENUM_PM1D<DSP_OVERRANGE>
{
  public:

    // constructor
    UTL_DCTM_PR_OVERRANGE_MODE_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_ENUM_PM1D<DSP_OVERRANGE> (property_id, description, maxResources, DSP_OVERRANGE_DEFAULT, *dctmIndexer)
    {
		AddConstraint(DSP_OVERRANGE_DEFAULT);
		AddConstraint(DSP_OVERRANGE_HI_POS);
		AddConstraint(DSP_OVERRANGE_HI_NEG);
		AddConstraint(DSP_OVERRANGE_LO_POS);
		AddConstraint(DSP_OVERRANGE_LO_NEG);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// only used for validation
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE_AC : public UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_REF>
{
  public:

    // constructor
    UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_REF> (property_id, description, maxResources, DSP_CLOCK_REF_AUTO, *dctmIndexer)
    {
      AddConstraint(DSP_CLOCK_REF_AUTO);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// only used for validation
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE_DC : public UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_REF>
{
  public:

    // constructor
    UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_REF> (property_id, description, maxResources, DSP_CLOCK_REF_AUTO, *dctmIndexer)
    {
      AddConstraint(DSP_CLOCK_REF_AUTO);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_TRIGGER_DELAY_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_TRIGGER_DELAY_AC : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_TRIGGER_DELAY_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0, *dctmIndexer)
    {
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_TRIGGER_DELAY_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_TRIGGER_DELAY_DC : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_TRIGGER_DELAY_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0, *dctmIndexer)
    {
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_DZ_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_DZ_AC : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_DZ_MODE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_DZ_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_DZ_MODE> (property_id, description, maxResources, DSP_DZ_LOCAL, *dctmIndexer)
		{
			AddConstraint(DSP_DZ_REMOTE);
			AddConstraint(DSP_DZ_LOCAL);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_DZ_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_DZ_DC : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_DZ_MODE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_DZ_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_DZ_MODE> (property_id, description, maxResources, DSP_DZ_LOCAL, *dctmIndexer)
		{
			AddConstraint(DSP_DZ_REMOTE);
			AddConstraint(DSP_DZ_LOCAL);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SAMPLE_RATE_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_SAMPLE_RATE_AC : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_SAMPLE_RATE_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0, *dctmIndexer)
    {
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SAMPLE_RATE_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_SAMPLE_RATE_DC : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_SAMPLE_RATE_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0, *dctmIndexer)
    {
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_DUT_IMPEDANCE_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_DUT_IMPEDANCE_AC : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
	
		// constructor
		UTL_DCTM_PR_DUT_IMPEDANCE_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0, *dctmIndexer)
		{
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_DUT_IMPEDANCE_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_DUT_IMPEDANCE_DC : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
	
		// constructor
		UTL_DCTM_PR_DUT_IMPEDANCE_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0, *dctmIndexer)
		{
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_TRIGGER_STATUS_START_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_TRIGGER_STATUS_START_AC : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_TRIGGER_STATUS_START_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *dctmIndexer)
		{
			AddConstraint(CONNECT_ON);
			AddConstraint(CONNECT_OFF);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_TRIGGER_STATUS_START_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_TRIGGER_STATUS_START_DC : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_TRIGGER_STATUS_START_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *dctmIndexer)
		{
			AddConstraint(CONNECT_ON);
			AddConstraint(CONNECT_OFF);
		}
};

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_TRIGGER_SYNCLINE_START_AC
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_DCTM_PR_TRIGGER_SYNCLINE_START_AC : public UTL_PROPERTY_INT_PM1D
{
	public:

		UTL_DCTM_PR_TRIGGER_SYNCLINE_START_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
			UTL_PROPERTY_INT_PM1D (property_id, description, maxResources, -1, *dctmIndexer)
		{
		}
};

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_TRIGGER_SYNCLINE_START_DC
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_DCTM_PR_TRIGGER_SYNCLINE_START_DC : public UTL_PROPERTY_INT_PM1D
{
	public:

		UTL_DCTM_PR_TRIGGER_SYNCLINE_START_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
			UTL_PROPERTY_INT_PM1D (property_id, description, maxResources, -1, *dctmIndexer)
		{
		}
};

extern UTL_DCTM_PR_INVALID_MEASURE_VALUE_AC*  DCTMInvalidMeasureValueAC;
extern UTL_DCTM_PR_INVALID_MEASURE_VALUE_DC*  DCTMInvalidMeasureValueDC;
extern UTL_DCTM_PR_OVERRANGE_MODE_AC*         DCTMOverrangeModeAC;
extern UTL_DCTM_PR_OVERRANGE_MODE_DC*         DCTMOverrangeModeDC;
extern UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE_AC* DCTMSampleClockReferenceAC;
extern UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE_DC* DCTMSampleClockReferenceDC;
extern UTL_DCTM_PR_TRIGGER_DELAY_AC*          DCTMTriggerDelayAC;
extern UTL_DCTM_PR_TRIGGER_DELAY_DC*          DCTMTriggerDelayDC;
extern UTL_DCTM_PR_CONNECT_DZ_AC*             DCTMConnectDzAC;
extern UTL_DCTM_PR_CONNECT_DZ_DC*             DCTMConnectDzDC;
extern UTL_DCTM_PR_SAMPLE_RATE_AC*            DCTMSampleRateAC;
extern UTL_DCTM_PR_SAMPLE_RATE_DC*            DCTMSampleRateDC;

extern UTL_DCTM_PR_DUT_IMPEDANCE_AC*          DCTMPrDutImpedenceAC;
extern UTL_DCTM_PR_DUT_IMPEDANCE_DC*          DCTMPrDutImpedenceDC;
extern UTL_DCTM_PR_TRIGGER_STATUS_START_AC*   DCTMTriggerStatusStartAC;
extern UTL_DCTM_PR_TRIGGER_STATUS_START_DC*   DCTMTriggerStatusStartDC;
extern UTL_DCTM_PR_TRIGGER_SYNCLINE_START_AC* DCTMTriggerSyncLineStartAC;
extern UTL_DCTM_PR_TRIGGER_SYNCLINE_START_DC* DCTMTriggerSyncLineStartDC;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Separates the cache to AC and DC.
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
template <typename TpropertyAC, typename TpropertyDC, typename Tvalue, typename Ttype>
class CACHE_PROCESSOR
{
	protected:
		static const UTL::SV_TYPE ITER_SVTYPE = Tvalue::TYPE;
	public:
		CACHE_PROCESSOR(TpropertyAC &propAC, TpropertyDC &propDC)
		: _propAC(propAC)
		, _propDC(propDC)
		{}

	protected:
		void SetInCache(const utl_IPinML &pins, const Tvalue &val)
		{
			utl_IPinMLIter ipin;
			utl_IRWDataM1DIter<ITER_SVTYPE> ivalue((Tvalue&)val, ipin);
			for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
			{
				int instance = dctmIndexer->GetPinInstance( *ipin );
				if(DCTMFunction->IsAC(CONVERT_INSTANCE(*ipin)))
				{
					_propAC.SetCache(instance, *ivalue);
				}
				else
				{
					_propDC.SetCache(instance, *ivalue);
				}
			}
		}

		void GetFromCache(const utl_IPinML &pins, Tvalue &val)
		{
			utl_IPinMLIter ipin;
			utl_IRWDataM1DIter<ITER_SVTYPE> ivalue((Tvalue&)val, ipin);
			for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
			{
				int instance = dctmIndexer->GetPinInstance( *ipin );
				if(DCTMFunction->IsAC(CONVERT_INSTANCE(*ipin)))
				{
					*ivalue = _propAC.GetCache(instance);
				}
				else
				{
					*ivalue = _propDC.GetCache(instance);
				}
			}
		}

	protected:
		TpropertyAC &_propAC;
		TpropertyDC &_propDC;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY CLASSES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

/*
Below the base classes needed to overwrite the virtual methods which works with cache,
because the appropriate properties not only for internal use and can be called from DSP API.
*/

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Base class for cache properties which works with double.
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
template<typename TpropertyAC, typename TpropertyDC>
class UTL_PROPERTY_CACHE_FLOAT_PM1D : public UTL_PROPERTY_FLOAT_PM1D,
	public CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::FloatM1D, double>
{
	public:

		// constructor
		UTL_PROPERTY_CACHE_FLOAT_PM1D(TpropertyAC &propAC, TpropertyDC &propDC, UTL_DSP_PR property_id,
					      UTL_PROPERTY_DESCRIPTION description, int maxResources, double init) : 
		UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, init, *dctmIndexer),
		CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::FloatM1D, double>(propAC, propDC)
		{
		}

		virtual void SetCache(const utl_IPinML& pins, const UTL::FloatM1D& value)
		{			
			if (DCTMDRV->IsPHX()) // PHX tester
			{
				CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::FloatM1D, double>::SetInCache(pins, value);
			}
			else
			{
				UTL_PROPERTY_FLOAT_PM1D::SetCache(pins, value);
			}
		}

		virtual void SetCache(int instance, const double value)
		{
			UTL_PROPERTY_FLOAT_PM1D::SetCache(instance, value);
		}

		virtual void Get(const utl_IPinML& pins, UTL::FloatM1D& value)
		{
			if (DCTMDRV->IsPHX()) // PHX tester
			{
				CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::FloatM1D, double>::GetFromCache(pins, value);
			}
			else
			{
				UTL_PROPERTY_FLOAT_PM1D::Get(pins, value);
			}
		}

		virtual double GetCache(int instance)
		{
			return UTL_PROPERTY_FLOAT_PM1D::GetCache(instance);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Base class for cache properties which works with int.
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
template<typename TpropertyAC, typename TpropertyDC>
class UTL_PROPERTY_CACHE_INT_PM1D : public UTL_PROPERTY_INT_PM1D,
	public CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::IntM1D, int>
{
	public:

		UTL_PROPERTY_CACHE_INT_PM1D(TpropertyAC &propAC, TpropertyDC &propDC, UTL_DSP_PR property_id,
					    UTL_PROPERTY_DESCRIPTION description, int maxResources, int init) : 
			UTL_PROPERTY_INT_PM1D (property_id, description, maxResources, init, *dctmIndexer),
			CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::IntM1D, int>(propAC, propDC)
		{
		}

		virtual void SetCache(const utl_IPinML& pins, const UTL::IntM1D& value)
		{
			if (DCTMDRV->IsPHX()) // PHX tester
			{
				CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::IntM1D, int>::SetInCache(pins, value);
			}
			else
			{
				UTL_PROPERTY_INT_PM1D::SetCache(pins, value);
			}
		}

		virtual void SetCache(int instance, const int value)
		{
			UTL_PROPERTY_INT_PM1D::SetCache(instance, value);
		}

		virtual void Get(const utl_IPinML& pins, UTL::IntM1D& value)
		{
			if (DCTMDRV->IsPHX()) // PHX tester
			{
				CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::IntM1D, int>::GetFromCache(pins, value);
			}
			else
			{
				UTL_PROPERTY_INT_PM1D::Get(pins, value);
			}
		}

		virtual int GetCache(int instance)
		{
			return UTL_PROPERTY_INT_PM1D::GetCache(instance);
		}
};

/*
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Base class for cache properties which works with unsigned int.
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
template<typename TpropertyAC, typename TpropertyDC>
class UTL_PROPERTY_CACHE_UNSIGNED_PM1D : public UTL_PROPERTY_UNSIGNED_PM1D,
	public CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::UnsignedM1D, unsigned int>
{
	public:

		UTL_PROPERTY_CACHE_UNSIGNED_PM1D(TpropertyAC &propAC, TpropertyDC &propDC, UTL_DSP_PR property_id,
						 UTL_PROPERTY_DESCRIPTION description, int maxResources, unsigned int init) : 
			UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxResources, init),
			CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::UnsignedM1D, unsigned int>(propAC, propDC)
		{
		}


		virtual void SetCache(const utl_IPinML& pins, const UTL::UnsignedM1D& value)
		{
			if (DCTMSysType == NoSys) return; // no tester type found (when no user_config)

			if (DCTMSysType == IsPhx) // PHX tester
			{
				CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::UnsignedM1D, unsigned int>::SetInCache(pins, value);
			}
			else
			{
				UTL_PROPERTY_UNSIGNED_PM1D::SetCache(pins, value);
			}
		}

		virtual void SetCache(int instance, const unsigned int value)
		{
			UTL_PROPERTY_UNSIGNED_PM1D::SetCache(instance, value);
		}

		virtual void Get(const utl_IPinML& pins, UTL::UnsignedM1D& value)
		{
			if (DCTMSysType == NoSys) return; // no tester type found (when no user_config)

			if (DCTMSysType == IsPhx) // PHX tester
			{
				CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::UnsignedM1D, unsigned int>::GetFromCache(pins, value);
			}
			else
			{
				UTL_PROPERTY_UNSIGNED_PM1D::Get(pins, value);
			}
		}

		virtual unsigned int GetCache(int instance)
		{
			return UTL_PROPERTY_UNSIGNED_PM1D::GetCache(instance);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Base class for cache properties which works with string.
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
template<typename TpropertyAC, typename TpropertyDC>
class UTL_PROPERTY_CACHE_STRING_PM1D : public UTL_PROPERTY_STRING_PM1D,
	public CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::StringM1D, UTL::StringS>
{
	public:

		// constructor
		UTL_PROPERTY_CACHE_STRING_PM1D(TpropertyAC &propAC, TpropertyDC &propDC, UTL_DSP_PR property_id,
					       UTL_PROPERTY_DESCRIPTION description, int maxResources, UTL::StringS init) : 
		UTL_PROPERTY_STRING_PM1D (property_id, description, maxResources, init),
		CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::StringM1D, UTL::StringS>(propAC, propDC)
		{
		}

		virtual void SetCache(const utl_IPinML& pins, const UTL::StringM1D& value)
		{
			if (DCTMSysType == NoSys) return; // no tester type found (when no user_config)

			if (DCTMSysType == IsPhx) // PHX tester
			{
				CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::StringM1D, UTL::StringS>::SetInCache(pins, value);
			}
			else
			{
				UTL_PROPERTY_STRING_PM1D::SetCache(pins, value);
			}
		}

		virtual void SetCache(int instance, const UTL::StringS value)
		{
			UTL_PROPERTY_STRING_PM1D::SetCache(instance, value);
		}

		virtual void Get(const utl_IPinML& pins, UTL::StringM1D& value)
		{
			if (DCTMSysType == NoSys) return; // no tester type found (when no user_config)

			if (DCTMSysType == IsPhx) // PHX tester
			{
				CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::StringM1D, UTL::StringS>::GetFromCache(pins, value);
			}
			else
			{
				UTL_PROPERTY_STRING_PM1D::Get(pins, value);
			}
		}

		virtual UTL::StringS GetCache(int instance)
		{
			return UTL_PROPERTY_STRING_PM1D::GetCache(instance);
		}
};
*/

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Base class for cache properties which works with enum.
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
template<typename TpropertyAC, typename TpropertyDC, typename Tenum>
class UTL_PROPERTY_CACHE_ENUM_PM1D : public UTL_PROPERTY_ENUM_PM1D<Tenum>,
	public CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::EnumM1D<Tenum>, Tenum>
{
	public:

		UTL_PROPERTY_CACHE_ENUM_PM1D(TpropertyAC &propAC, TpropertyDC &propDC, UTL_DSP_PR property_id,
					     UTL_PROPERTY_DESCRIPTION description, int maxResources, Tenum init) : 
			UTL_PROPERTY_ENUM_PM1D<Tenum>(property_id, description, maxResources, init, *dctmIndexer),
			CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::EnumM1D<Tenum>, Tenum>(propAC, propDC)
		{
		}

		virtual void SetCache(const utl_IPinML& pins, const UTL::EnumM1D<Tenum>& value)
		{
			if (DCTMDRV->IsPHX()) // PHX tester
			{
				CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::EnumM1D<Tenum>, Tenum>::SetInCache(pins, value);
			}
			else
			{
				UTL_PROPERTY_ENUM_PM1D<Tenum>::SetCache(pins, value);
			}
		}

		virtual void SetCache(int instance, const int value)
		{
			UTL_PROPERTY_ENUM_PM1D<Tenum>::SetCache(instance, value);
		}

		virtual void Get(const utl_IPinML& pins, UTL::EnumM1D<Tenum>& value)
		{
			if (DCTMDRV->IsPHX()) // PHX tester
			{
				CACHE_PROCESSOR<TpropertyAC, TpropertyDC, UTL::EnumM1D<Tenum>, Tenum>::GetFromCache(pins, value);
			}
			else
			{
				UTL_PROPERTY_ENUM_PM1D<Tenum>::Get(pins, value);
			}
		}

		virtual Tenum GetCache(int instance)
		{
			return UTL_PROPERTY_ENUM_PM1D<Tenum>::GetCache(instance);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_DUT_IMPEDANCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_DUT_IMPEDANCE :
	public UTL_PROPERTY_CACHE_FLOAT_PM1D<UTL_DCTM_PR_DUT_IMPEDANCE_AC, UTL_DCTM_PR_DUT_IMPEDANCE_DC>
{
	public:

		// constructor
		UTL_DCTM_PR_DUT_IMPEDANCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_CACHE_FLOAT_PM1D<UTL_DCTM_PR_DUT_IMPEDANCE_AC, UTL_DCTM_PR_DUT_IMPEDANCE_DC>
		(*DCTMPrDutImpedenceAC, *DCTMPrDutImpedenceDC, property_id, description, maxResources, 0.0)
		{
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_TRIGGER_STATUS_START
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_TRIGGER_STATUS_START :
	public UTL_PROPERTY_CACHE_ENUM_PM1D<UTL_DCTM_PR_TRIGGER_STATUS_START_AC, UTL_DCTM_PR_TRIGGER_STATUS_START_DC, CONNECT_STATE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_TRIGGER_STATUS_START(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_CACHE_ENUM_PM1D<UTL_DCTM_PR_TRIGGER_STATUS_START_AC, UTL_DCTM_PR_TRIGGER_STATUS_START_DC, CONNECT_STATE>
		(*DCTMTriggerStatusStartAC, *DCTMTriggerStatusStartDC, property_id, description, maxResources, CONNECT_OFF)
		{
			AddConstraint(CONNECT_ON);
			AddConstraint(CONNECT_OFF);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_TRIGGER_STATUS_STEP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_TRIGGER_STATUS_STEP :
	public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_TRIGGER_STATUS_STEP(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
			UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *dctmIndexer)
		{
			AddConstraint(CONNECT_ON);
			AddConstraint(CONNECT_OFF);
		}
};

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_TRIGGER_SYNCLINE_START
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_DCTM_PR_TRIGGER_SYNCLINE_START :
	public UTL_PROPERTY_CACHE_INT_PM1D<UTL_DCTM_PR_TRIGGER_SYNCLINE_START_AC, UTL_DCTM_PR_TRIGGER_SYNCLINE_START_DC>
{
	public:

		UTL_DCTM_PR_TRIGGER_SYNCLINE_START(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
			UTL_PROPERTY_CACHE_INT_PM1D<UTL_DCTM_PR_TRIGGER_SYNCLINE_START_AC, UTL_DCTM_PR_TRIGGER_SYNCLINE_START_DC>
			(*DCTMTriggerSyncLineStartAC, *DCTMTriggerSyncLineStartDC, property_id, description, maxResources, -1)
		{
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_ABUS_CONNECT_QUERY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_ABUS_CONNECT_QUERY: public UTL_PROPERTY_STRUCT_PINML
{
	public:    
	
		// constructor
		UTL_DCTM_PR_ABUS_CONNECT_QUERY (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
		UTL_PROPERTY_STRUCT_PINML(property_id, description)
		{
			m_connection_id = 0;
		}
	
		void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value); 

	private:

		unsigned short m_connection_id;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_ABUS_CONNECT_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
	public:    
		UTL_DCTM_PR_ABUS_CONNECT_SETUP (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
		UTL_PROPERTY_STRUCT_PINML (property_id, description)
		{
		}

		// validate
		bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

		// validate hw type
		bool Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

		// write
		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
		void WriteConnect (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
		void WriteDisconnect (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_AMPLITUDE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// just used for validation and to return constraints for the AC source (actual amplitude setting is part of the waveforms)
// constraints : -11V to +11V
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_AMPLITUDE : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
	
		// constructor
		UTL_DCTM_PR_AMPLITUDE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0, *dctmIndexer)
		{
		}
	
		// get constraints
		void GetConstraints(double& mini, double& maxi) const;
		void GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CLOCK_PHASE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the AC source clock phase
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CLOCK_PHASE : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_CLOCK_PHASE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0, *dctmIndexer)
    {
    }

    // read
    void Read(const utl_IPinML& pins, FloatM1D& phase);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONFIGURATION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// supports function based properties UTL_DCTM_PR_CONFIGURATION_AC and UTL_DCTM_PR_CONFIGURATION_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONFIGURATION : public UTL_PROPERTY_ENUM_PM1D<DSP_CONFIG>
{
  public:

		// constructor
		UTL_DCTM_PR_CONFIGURATION(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<DSP_CONFIG> (property_id, description, maxResources, DSP_CONFIG_DIRECT, *dctmIndexer)
		{
		}
	
		// read
		void Read(const utl_IPinML& pins, DSPConfigM1D& config);
	
		// validate
		bool Validate(const utl_IPinML& pins, const DSPConfigM1D& config) const;

		// write
		void Write(const utl_IPinML& pins, const DSPConfigM1D& config);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONFIGURATION_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the configuration for the AC measure
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONFIGURATION_AC : public UTL_PROPERTY_ENUM_PM1D<DSP_CONFIG>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONFIGURATION_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<DSP_CONFIG> (property_id, description, maxResources, DSP_CONFIG_DIRECT, *dctmIndexer)
		{
			AddConstraint(DSP_CONFIG_DIRECT);
			AddConstraint(DSP_CONFIG_NULL);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONFIGURATION_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the configuration for the DC measure
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONFIGURATION_DC : public UTL_PROPERTY_ENUM_PM1D<DSP_CONFIG>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONFIGURATION_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<DSP_CONFIG> (property_id, description, maxResources, DSP_CONFIG_DIRECT, *dctmIndexer)
		{
			AddConstraint(DSP_CONFIG_DIRECT);
			AddConstraint(DSP_CONFIG_NULL);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT : public UTL_PROPERTY_STRUCT_PINML
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
			UTL_PROPERTY_STRUCT_PINML(property_id, description) 
		{
		}
	
		// validate path and mode
		bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
	
		// validate path and mode
		bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

		// make connection
		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
	
		// UTL_DSP_CONNECT_TASK
		void WriteConnect(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	
		// UTL_DSP_DISCONNECT_TASK
		void WriteDisconnect(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_DZ 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets and stores the DZ line mode (DC only)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_DZ : public UTL_PROPERTY_CACHE_ENUM_PM1D<UTL_DCTM_PR_CONNECT_DZ_AC, UTL_DCTM_PR_CONNECT_DZ_DC, DSP_CONNECT_DZ_MODE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_DZ(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
				UTL_PROPERTY_CACHE_ENUM_PM1D<UTL_DCTM_PR_CONNECT_DZ_AC, UTL_DCTM_PR_CONNECT_DZ_DC, DSP_CONNECT_DZ_MODE>
					(*DCTMConnectDzAC, *DCTMConnectDzDC, property_id, description, maxResources, DSP_DZ_LOCAL)
		{
			AddConstraint(DSP_DZ_REMOTE);
			AddConstraint(DSP_DZ_LOCAL);
		}

		// write
		void Write(const utl_IPinML& pins, const DSPConnectDZModeM1D& dz);

#if 0
		// read
		void Read(const utl_IPinML& pins, DSPConnectDZModeM1D& mode);
#endif
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_MODE_ABUS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_MODE_ABUS : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_MODE_ABUS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE, *dctmIndexer)
		{
		}
	
		// read
		void Read(const utl_IPinML& pins, DSPConnectModeM1D& mode);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_MODE_ABUS_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_MODE_ABUS_AC : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_MODE_ABUS_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE, *dctmIndexer)
		{
			AddConstraint(DSP_MODE_SE);
			AddConstraint(DSP_MODE_DIFF);
			AddConstraint(DSP_MODE_SE_SHORTED);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_MODE_ABUS_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_MODE_ABUS_DC : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_MODE_ABUS_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE, *dctmIndexer)
		{
			AddConstraint(DSP_MODE_SE);
			AddConstraint(DSP_MODE_DIFF);
			AddConstraint(DSP_MODE_SE_SHORTED);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_MODE_DUT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_MODE_DUT : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_MODE_DUT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE_REMOTE, *dctmIndexer)
		{
		}
	
		// read
		void Read(const utl_IPinML& pins, DSPConnectModeM1D& mode);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_MODE_DUT_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_MODE_DUT_AC : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_MODE_DUT_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE_REMOTE, *dctmIndexer)
		{
      AddConstraint(DSP_MODE_SE_REMOTE);
      AddConstraint(DSP_MODE_DIFF_REMOTE);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_MODE_DUT_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_MODE_DUT_DC : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_MODE_DUT_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE_REMOTE, *dctmIndexer)
		{
      AddConstraint(DSP_MODE_SE_REMOTE);
      AddConstraint(DSP_MODE_DIFF_REMOTE);
			AddConstraint(DSP_MODE_PSEUDO_DIFF);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_MODE_DUT_ABUS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_MODE_DUT_ABUS : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_MODE_DUT_ABUS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE, *dctmIndexer)
		{
		}
	
		// read
		void Read(const utl_IPinML& pins, DSPConnectModeM1D& mode);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_MODE_DUT_ABUS_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_MODE_DUT_ABUS_AC : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_MODE_DUT_ABUS_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE, *dctmIndexer)
		{
			AddConstraint(DSP_MODE_SE);
			AddConstraint(DSP_MODE_DIFF);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_MODE_DUT_ABUS_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_MODE_DUT_ABUS_DC : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_MODE_DUT_ABUS_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE, *dctmIndexer)
		{
			AddConstraint(DSP_MODE_SE);
			AddConstraint(DSP_MODE_DIFF);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_MODE_LOOPBACK
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_MODE_LOOPBACK : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_MODE_LOOPBACK(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE, *dctmIndexer)
		{
		}
	
		// read
		void Read(const utl_IPinML& pins, DSPConnectModeM1D& mode);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_MODE_LOOPBACK_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_MODE_LOOPBACK_AC : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_MODE_LOOPBACK_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE, *dctmIndexer)
		{
      AddConstraint(DSP_MODE_SE);
      AddConstraint(DSP_MODE_DIFF);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_MODE_LOOPBACK_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_MODE_LOOPBACK_DC : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_MODE_LOOPBACK_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResources, DSP_MODE_SE, *dctmIndexer)
		{
      AddConstraint(DSP_MODE_SE);
      AddConstraint(DSP_MODE_DIFF);
			AddConstraint(DSP_MODE_PSEUDO_DIFF);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_STATE_ABUS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_STATE_ABUS : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_STATE_ABUS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *dctmIndexer)
		{
		}
	
		// read
		void Read(const utl_IPinML& pins, ConnectStateM1D& mode);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_STATE_ABUS_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_STATE_ABUS_AC : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_STATE_ABUS_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *dctmIndexer)
		{
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_STATE_ABUS_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_STATE_ABUS_DC : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_STATE_ABUS_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *dctmIndexer)
		{
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_STATE_DUT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_STATE_DUT : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_DCTM_PR_CONNECT_STATE_DUT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *dctmIndexer)
    {
    }

    // read
    void Read(const utl_IPinML& pins, ConnectStateM1D& mode);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_STATE_DUT_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_STATE_DUT_AC : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_DCTM_PR_CONNECT_STATE_DUT_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *dctmIndexer)
    {
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_STATE_DUT_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_STATE_DUT_DC : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_STATE_DUT_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *dctmIndexer)
		{
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_STATE_DUT_ABUS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_STATE_DUT_ABUS : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_STATE_DUT_ABUS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *dctmIndexer)
		{
		}
	
		// read
		void Read(const utl_IPinML& pins, ConnectStateM1D& mode);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_STATE_DUT_ABUS_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_STATE_DUT_ABUS_AC : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_STATE_DUT_ABUS_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *dctmIndexer)
		{
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_STATE_DUT_ABUS_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_STATE_DUT_ABUS_DC : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_STATE_DUT_ABUS_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *dctmIndexer)
		{
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_STATE_LOOPBACK
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_STATE_LOOPBACK : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_STATE_LOOPBACK(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *dctmIndexer)
		{
		}
	
		// read
		void Read(const utl_IPinML& pins, ConnectStateM1D& mode);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_STATE_LOOPBACK_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_STATE_LOOPBACK_AC : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_STATE_LOOPBACK_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *dctmIndexer)
		{
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_STATE_LOOPBACK_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_CONNECT_STATE_LOOPBACK_DC : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_CONNECT_STATE_LOOPBACK_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF, *dctmIndexer)
		{
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_DC_OFFSET
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// just used for validation and to return constraints (actual dc offset setiing is part of the waveforms)
// constraints : -11V to +11V
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_DC_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
	
		// constructor
		UTL_DCTM_PR_DC_OFFSET(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0, *dctmIndexer)
		{
		}
	
		// get constraints
		void GetConstraints(double& mini, double& maxi) const;
		void GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_EXECUTE_DC_SRC_CAL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_EXECUTE_DC_SRC_CAL : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_EXECUTE_DC_SRC_CAL(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_BOOL_PM1D (property_id, description, UTL_DCTM_MAX_CHANNELS, false, *dctmIndexer)
    {
    }

    // read
    void Read(const utl_IPinML& pins, BoolM1D& result);
  private:
	bool Execute(unsigned int slot, unsigned int channel, bool calibration);
	void MeterConfig(const PinM& Dmm_Pin, double voltage, bool doReset, double nplc, int displayDigits);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_FILTER_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the filter selection for the AC measure
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_FILTER_AC : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_FILTER_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE> (property_id, description, maxResources, DSP_FILTER_BYPASS, *dctmIndexer)
		{
			AddConstraint(DSP_FILTER_BYPASS);
			AddConstraint(DSP_FILTER_LOW_PASS);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_FILTER_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the filter selection for the DC measure
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_FILTER_DC : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_FILTER_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE> (property_id, description, maxResources, DSP_FILTER_BYPASS, *dctmIndexer)
		{
			AddConstraint(DSP_FILTER_BYPASS);
			AddConstraint(DSP_FILTER_LOW_PASS);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_FREQUENCY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// just used for validation and to return constraints for the AC source (actual frequency setting is part of the waveforms)
// constraints : 0Hz to 50kHz
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
	
		// constructor
		UTL_DCTM_PR_FREQUENCY(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0, *dctmIndexer)
		{
		}
	
		// get constraints
		void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_GENERATE_TRIGGERS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_GENERATE_TRIGGERS : public UTL_PROPERTY_INT_PINML
{
  public:   

    // constructor
    UTL_DCTM_PR_GENERATE_TRIGGERS (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_INT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const int& value) const;

    // write
    void Write (const utl_IPinML& pins, const int& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// initializes the AC or DC stages
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
  public:   

    // constructor
    UTL_DCTM_PR_INITIALIZE (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_INT_PINML(property_id, description) 
    {
    }

    // write
    void Write (const utl_IPinML& pins, const int& value); 
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_INVALID_MEASURE_VALUE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the invalid measure value for both AC and DC measure
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_INVALID_MEASURE_VALUE :
	public UTL_PROPERTY_CACHE_FLOAT_PM1D<UTL_DCTM_PR_INVALID_MEASURE_VALUE_AC, UTL_DCTM_PR_INVALID_MEASURE_VALUE_DC>
{
  public:

    // constructor
    UTL_DCTM_PR_INVALID_MEASURE_VALUE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_CACHE_FLOAT_PM1D<UTL_DCTM_PR_INVALID_MEASURE_VALUE_AC, UTL_DCTM_PR_INVALID_MEASURE_VALUE_DC>
    (*DCTMInvalidMeasureValueAC, *DCTMInvalidMeasureValueDC, property_id, description, UTL_DCTM_MAX_CHANNELS, UTL_FAIL_VALUE)
    {
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_MEASURE_INVERT_FLAG_VALUE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_MEASURE_INVERT_FLAG_VALUE : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_MEASURE_INVERT_FLAG_VALUE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_BOOL_PM1D (property_id, description, maxResources, false, *dctmIndexer)
    {
    }

    // read
    void Read(const utl_IPinML& pins, BoolM1D& invert);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_MEASURE_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_MEASURE_MODE : public UTL_PROPERTY_ENUM_PM1D<DSP_MEASURE_MODE>
{
	public:
	
		// constructor
		UTL_DCTM_PR_MEASURE_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
		UTL_PROPERTY_ENUM_PM1D<DSP_MEASURE_MODE> (property_id, description, maxResources, DSP_MEASURE_AVERAGE, *dctmIndexer)
		{
      AddConstraint(DSP_MEASURE_AVERAGE);
      AddConstraint(DSP_MEASURE_SAMPLES);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_OFFSET
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// just used for validation and to return constraints
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_OFFSET(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0, *dctmIndexer)
    {
    }

    // validate
    bool Validate(const utl_IPinML& pins, const FloatM1D& mode) const;

    // write
    void Write(const utl_IPinML& pins, const FloatM1D& offset);

    // read
    void Read(const utl_IPinML& pins, FloatM1D& offset);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_OFFSET_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets and stores the AC source common mnode offset
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_OFFSET_AC : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_OFFSET_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0, *dctmIndexer)
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const;
		void GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_OFFSET_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets and stores the DC source common mode offset
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_OFFSET_DC : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_OFFSET_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0, *dctmIndexer)
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const;
		void GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_OFFSET_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// supports function based properties UTL_DCTM_PR_OFFSET_MODE_AC and UTL_DCTM_PR_OFFSET_MODE_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_OFFSET_MODE : public UTL_PROPERTY_ENUM_PM1D<DSP_OFFSET_MODE>
{
  public:

    // constructor
    UTL_DCTM_PR_OFFSET_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_OFFSET_MODE> (property_id, description, maxResources, DSP_OFFSET_INTERNAL, *dctmIndexer)
    {
    }

    // validate
    bool Validate(const utl_IPinML& pins, const DSPOffsetModeM1D& mode) const;

    // write
    void Write(const utl_IPinML& pins, const DSPOffsetModeM1D& mode);

    // read
    void Read(const utl_IPinML& pins, DSPOffsetModeM1D& mode);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_OFFSET_MODE_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the offset mode for the AC source and it's used for validation
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_OFFSET_MODE_AC : public UTL_PROPERTY_ENUM_PM1D<DSP_OFFSET_MODE>
{
  public:

    // constructor
    UTL_DCTM_PR_OFFSET_MODE_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_OFFSET_MODE> (property_id, description, maxResources, DSP_OFFSET_GROUND, *dctmIndexer)
    {
      AddConstraint(DSP_OFFSET_GROUND);
      AddConstraint(DSP_OFFSET_INTERNAL);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_OFFSET_MODE_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the offset mode for the DC source and it's used for validation
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_OFFSET_MODE_DC : public UTL_PROPERTY_ENUM_PM1D<DSP_OFFSET_MODE>
{
  public:

    // constructor
    UTL_DCTM_PR_OFFSET_MODE_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_OFFSET_MODE> (property_id, description, maxResources, DSP_OFFSET_GROUND, *dctmIndexer)
    {
      AddConstraint(DSP_OFFSET_GROUND);
      AddConstraint(DSP_OFFSET_INTERNAL);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_OVERRANGE_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_OVERRANGE_MODE :
	public UTL_PROPERTY_CACHE_ENUM_PM1D<UTL_DCTM_PR_OVERRANGE_MODE_AC, UTL_DCTM_PR_OVERRANGE_MODE_DC, DSP_OVERRANGE>
{
  public:

    // constructor
    UTL_DCTM_PR_OVERRANGE_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
    UTL_PROPERTY_CACHE_ENUM_PM1D<UTL_DCTM_PR_OVERRANGE_MODE_AC, UTL_DCTM_PR_OVERRANGE_MODE_DC, DSP_OVERRANGE>
    (*DCTMOverrangeModeAC, *DCTMOverrangeModeDC, property_id, description, maxResources, DSP_OVERRANGE_DEFAULT)
    {
		AddConstraint(DSP_OVERRANGE_DEFAULT);
		AddConstraint(DSP_OVERRANGE_HI_POS);
		AddConstraint(DSP_OVERRANGE_HI_NEG);
		AddConstraint(DSP_OVERRANGE_LO_POS);
		AddConstraint(DSP_OVERRANGE_LO_NEG);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_OVERRANGE_FLAG
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_OVERRANGE_FLAG : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_OVERRANGE_FLAG(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_BOOL_PM1D (property_id, description, maxResources, false, *dctmIndexer)
    {
    }

    // read
    void Read(const utl_IPinML& pins, BoolM1D& overrange);


};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_POINTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// just used for validation and to return constraints (actual number of points setting is part of the waveforms)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_POINTS : public UTL_PROPERTY_UNSIGNED_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_POINTS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxResources, 1, *dctmIndexer)
    {
    }

		// get constraints
		void GetConstraints(const utl_IPinML& pins, UnsignedM1D& mini, UnsignedM1D& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_PREPARE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_PREPARE: public UTL_PROPERTY_INT_PINML
{
  public:   

    // constructor
    UTL_DCTM_PR_PREPARE (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_INT_PINML(property_id, description) 
    {
    }

		// validate
		bool Validate (const utl_IPinML& pins, const int& value) const;

		// validate (hardware type)
		bool Validate (int hw_type, int pin_index, const int& value) const;

    // validate ac source
    bool ValidateACSource (utl_IPinML& pins, UTL_DSP_WAVEFORM* waveform) const;

    // validate ac measure
    bool ValidateACMeasure (utl_IPinML& pins, UTL_DSP_WAVEFORM* waveform) const;

    // validate dc source
    bool ValidateDCSource (utl_IPinML& pins, UTL_DSP_WAVEFORM* waveform) const;

    // validate dc measure
    bool ValidateDCMeasure (utl_IPinML& pins, UTL_DSP_WAVEFORM* waveform) const;

		// write
		void Write (const utl_IPinML& pins, const int& value); 

    // write ac source
    void WriteACSource(utl_IPinML& pins, UTL_DSP_WAVEFORM* waveform);

    // write ac measure
    void WriteACMeasure(utl_IPinML& pins, UTL_DSP_WAVEFORM* waveform);

    // write dc source
    void WriteDCSource(utl_IPinML& pins, UTL_DSP_WAVEFORM* waveform);

    // write dc measure
    void WriteDCMeasure(utl_IPinML& pins, UTL_DSP_WAVEFORM* waveform);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_RANGE_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// validates and stores the range in volts for the AC source and measure
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_RANGE_AC : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_RANGE_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 16.0, *dctmIndexer)
    {
    }

    // get constraints
    void GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_RANGE_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// validates and stores the range in volts for the DC source and measure
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_RANGE_DC : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_RANGE_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 11.0, *dctmIndexer)
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const;
		void GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_RELAY_STATUS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns status of a single relay
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*class UTL_DCTM_PR_RELAY_STATUS : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_DCTM_PR_RELAY_STATUS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT_PINML (property_id, description) 
    {
    }

		// read
		void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};*/

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SAMPLE_CLOCK 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_SAMPLE_CLOCK : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_DCTM_PR_SAMPLE_CLOCK(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

    // validate (hardware type)
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// only used for validation
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE :
	public UTL_PROPERTY_CACHE_ENUM_PM1D<UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE_AC, UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE_DC, DSP_CLOCK_REF>
{
  public:

    // constructor
    UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_CACHE_ENUM_PM1D<UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE_AC, UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE_DC, DSP_CLOCK_REF>
    (*DCTMSampleClockReferenceAC, *DCTMSampleClockReferenceDC, property_id, description, maxResources, DSP_CLOCK_REF_AUTO)
    {
      AddConstraint(DSP_CLOCK_REF_AUTO);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// supports function based properties UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE_AC and UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE : public UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_SOURCE>
{
  public:

    // constructor
    UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_SOURCE> (property_id, description, maxResources, DSP_CLOCK_INTERNAL, *dctmIndexer)
    {
    }

    // read
    void Read(const utl_IPinML& pins, DSPClockSourceM1D& mode);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the sample clock source for the AC source and measure
// used for validation
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE_AC : public UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_SOURCE>
{
  public:

    // constructor
    UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_SOURCE> (property_id, description, maxResources, DSP_CLOCK_INTERNAL, *dctmIndexer)
    {
			AddConstraint(DSP_CLOCK_INTERNAL);
			AddConstraint(DSP_CLOCK_AWG);
			AddConstraint(DSP_CLOCK_AWG_ALIGNED);
    }

    // validate
    bool Validate(const utl_IPinML& pins, const DSPClockSourceM1D& source) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the clock source for the DC source and measure
// used for validation
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE_DC : public UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_SOURCE>
{
  public:

    // constructor
    UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_SOURCE> (property_id, description, maxResources, DSP_CLOCK_INTERNAL, *dctmIndexer)
    {
      AddConstraint(DSP_CLOCK_INTERNAL);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SAMPLE_RATE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores sample rate in Hz for the AC measure
// used for validation and to return constraints
// constraints AC SRC : 192kHz
// constraints AC MSR : 500kHz to 1MHz or 192kHz
// constraints DC SRC : 980kHz
// constraints DC MSR : 1MHz
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_SAMPLE_RATE : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_SAMPLE_RATE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0, *dctmIndexer)
    {
    }

    // get constraints
    void GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const;

    // read
    void Read(const utl_IPinML& pins, FloatM1D& sample_rate);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SAMPLES_PER_POINT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// just used for validation and to return constraints (actual number of samples per points setting is part of the waveforms)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_SAMPLES_PER_POINT : public UTL_PROPERTY_UNSIGNED_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_SAMPLES_PER_POINT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxResources, 1, *dctmIndexer)
    {
    }

    // get constraints
    void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SELECTED_PATTERN_NAME
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the selected waveform name
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_SELECTED_PATTERN_NAME : public UTL_PROPERTY_STRING_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_SELECTED_PATTERN_NAME(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_STRING_PM1D (property_id, description, maxResources, "", *dctmIndexer)
    {
    }

    // read
    void Read(const utl_IPinML& pins, StringM1D& name);

		// write
		void Write (const utl_IPinML& pins, const StringM1D& name); 
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SELECTED_PATTERN_NAME_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the selected waveform name
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_SELECTED_PATTERN_NAME_AC : public UTL_PROPERTY_STRING_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_SELECTED_PATTERN_NAME_AC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_STRING_PM1D (property_id, description, maxResources, "", *dctmIndexer)
    {
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SELECTED_PATTERN_NAME_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the selected waveform name
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_SELECTED_PATTERN_NAME_DC : public UTL_PROPERTY_STRING_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_SELECTED_PATTERN_NAME_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_STRING_PM1D (property_id, description, maxResources, "", *dctmIndexer)
    {
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_START
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_START: public UTL_PROPERTY_INT_PINML
{
  public:   

    // constructor
    UTL_DCTM_PR_START (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_INT_PINML(property_id, description) 
    {
    }

    // write
    void Write (const utl_IPinML& pins, const int& value); 
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_STATIC_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets and stores the static DC value in volts for the DC source
// used for validation and to return constraints
// constraints : -11V to +11V
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_STATIC_DC : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_STATIC_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0, *dctmIndexer)
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const;
		void GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const;

    // validate
    bool Validate(const utl_IPinML& pins, const FloatM1D& static_dc) const;

    // write
    void Write(const utl_IPinML& pins, const FloatM1D& static_dc);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_STEPS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// just used for validation and to return constraints for the DC source (actual number of steps setting is part of the waveforms)
// constraints : 1 to 2M
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_STEPS : public UTL_PROPERTY_UNSIGNED_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_STEPS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxResources, 1, *dctmIndexer)
    {
    }

    // get constraints
    void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_STOP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stops the AC or DC source or measure
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_STOP: public UTL_PROPERTY_STRUCT_PINML
{
  public:   

    // constructor
    UTL_DCTM_PR_STOP (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_TIMEOUT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the timeout value for captures
// constraints : 0s to 100s
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
  public:

    // constructor
    UTL_DCTM_PR_TIMEOUT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_FLOAT_S (property_id, description, 1.0) 
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_TRIGGER_CONNECT 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_TRIGGER_CONNECT : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_DCTM_PR_TRIGGER_CONNECT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
		bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_TRIGGER_COUNT_STEP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_TRIGGER_COUNT_STEP : public UTL_PROPERTY_UNSIGNED_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_TRIGGER_COUNT_STEP(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxResources, 0, *dctmIndexer)
    {
    }

    // get constraints
    void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_TRIGGER_DELAY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_TRIGGER_DELAY :
	public UTL_PROPERTY_CACHE_FLOAT_PM1D<UTL_DCTM_PR_TRIGGER_DELAY_AC, UTL_DCTM_PR_TRIGGER_DELAY_DC>
{
  public:

    // constructor
    UTL_DCTM_PR_TRIGGER_DELAY(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_CACHE_FLOAT_PM1D<UTL_DCTM_PR_TRIGGER_DELAY_AC, UTL_DCTM_PR_TRIGGER_DELAY_DC>
    (*DCTMTriggerDelayAC, *DCTMTriggerDelayDC, property_id, description, maxResources, 0.0)
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_TRIGGER_PERIOD_STEP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_TRIGGER_PERIOD_STEP : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_TRIGGER_PERIOD_STEP(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResources, 0.0, *dctmIndexer)
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_TRIGGER_SOURCE_STEP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_TRIGGER_SOURCE_STEP : public UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_SOURCE>
{
  public:

    // constructor
    UTL_DCTM_PR_TRIGGER_SOURCE_STEP(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_SOURCE> (property_id, description, maxResources, DSP_TRIGGER_SYNCBUS, *dctmIndexer)
    {
      AddConstraint(DSP_TRIGGER_SYNCBUS);
      AddConstraint(DSP_TRIGGER_INTERNAL);
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_UTP_AVERAGES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_UTP_AVERAGES : public UTL_PROPERTY_UNSIGNED_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_UTP_AVERAGES(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxResources, 1, *dctmIndexer)
    {
    }

    // get constraints
    void GetConstraints(unsigned int& mini, unsigned int& maxi) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_WAIT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_DCTM_PR_WAIT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_BOOL_PM1D (property_id, description, maxResources, false, *dctmIndexer)
    {
    }

    // read
    void Read(const utl_IPinML& pins, BoolM1D& wait);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_WAVEFORM_DATA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_WAVEFORM_DATA : public UTL_PROPERTY_FLOAT_PM2D
{
  public:

    // constructor
    UTL_DCTM_PR_WAVEFORM_DATA(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_FLOAT_PM2D (property_id, description) 
    {
    }

    // read
    void ReadACMeasure(const utl_IPinML& pins, FloatM2D& data);

    // read
    void ReadDCMeasure(const utl_IPinML& pins, FloatM2D& data);

    // read
    void Read(const utl_IPinML& pins, FloatM2D& data);

		// flag for data read
		bool m_read;

		// storage for data
		FloatM2D m_data[3];
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_WAVEFORM_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_WAVEFORM_READ : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_DCTM_PR_WAVEFORM_READ(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
        m_read = NULL;
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 

    // storage for read structure
    UTL_DSP_WAVEFORM_READ_STRUCT* m_read;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_WAVEFORM_SETUP_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DCTM_PR_WAVEFORM_SETUP_READ : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_DCTM_PR_WAVEFORM_SETUP_READ(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // read
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value); 
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY POINTERS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern UTL_DCTM_PR_AMPLITUDE*                 DCTMAmplitude;
extern UTL_DCTM_PR_CONFIGURATION_AC*          DCTMConfigurationAC;
extern UTL_DCTM_PR_CONFIGURATION_DC*          DCTMConfigurationDC;
extern UTL_DCTM_PR_CONNECT_DZ*                DCTMConnectDz;
extern UTL_DCTM_PR_CONNECT_MODE_ABUS_AC*      DCTMConnectModeABUSAC;
extern UTL_DCTM_PR_CONNECT_MODE_ABUS_DC*      DCTMConnectModeABUSDC;
extern UTL_DCTM_PR_CONNECT_MODE_DUT_ABUS_AC*  DCTMConnectModeDUTABUSAC;
extern UTL_DCTM_PR_CONNECT_MODE_DUT_ABUS_DC*  DCTMConnectModeDUTABUSDC;
extern UTL_DCTM_PR_CONNECT_MODE_DUT_AC*       DCTMConnectModeDUTAC;
extern UTL_DCTM_PR_CONNECT_MODE_DUT_DC*       DCTMConnectModeDUTDC;
extern UTL_DCTM_PR_CONNECT_MODE_LOOPBACK_AC*  DCTMConnectModeLoopbackAC;
extern UTL_DCTM_PR_CONNECT_MODE_LOOPBACK_DC*  DCTMConnectModeLoopbackDC;
extern UTL_DCTM_PR_CONNECT_STATE_ABUS_AC*     DCTMConnectStateABUSAC;
extern UTL_DCTM_PR_CONNECT_STATE_ABUS_DC*     DCTMConnectStateABUSDC;
extern UTL_DCTM_PR_CONNECT_STATE_DUT_ABUS_AC* DCTMConnectStateDUTABUSAC;
extern UTL_DCTM_PR_CONNECT_STATE_DUT_ABUS_DC* DCTMConnectStateDUTABUSDC;
extern UTL_DCTM_PR_CONNECT_STATE_DUT_AC*      DCTMConnectStateDUTAC;
extern UTL_DCTM_PR_CONNECT_STATE_DUT_DC*      DCTMConnectStateDUTDC;
extern UTL_DCTM_PR_CONNECT_STATE_LOOPBACK_AC* DCTMConnectStateLoopbackAC;
extern UTL_DCTM_PR_CONNECT_STATE_LOOPBACK_DC* DCTMConnectStateLoopbackDC;
extern UTL_DCTM_PR_DC_OFFSET*                 DCTMDCOffset;
extern UTL_DCTM_PR_FILTER_AC*                 DCTMFilterAC;
extern UTL_DCTM_PR_FILTER_DC*                 DCTMFilterDC;
extern UTL_DCTM_PR_FREQUENCY*                 DCTMFrequency;
extern UTL_DCTM_PR_INVALID_MEASURE_VALUE*     DCTMInvalidMeasureValue;
extern UTL_DCTM_PR_MEASURE_MODE*              DCTMMeasureMode;
extern UTL_DCTM_PR_OFFSET_AC*                 DCTMOffsetAC;
extern UTL_DCTM_PR_OFFSET_DC*                 DCTMOffsetDC;
extern UTL_DCTM_PR_OFFSET*                    DCTMOffset;
extern UTL_DCTM_PR_OFFSET_MODE_AC*            DCTMOffsetModeAC;
extern UTL_DCTM_PR_OFFSET_MODE_DC*            DCTMOffsetModeDC;
extern UTL_DCTM_PR_OVERRANGE_MODE*            DCTMOverrangeMode;
extern UTL_DCTM_PR_OFFSET_MODE*               DCTMOffsetMode;
extern UTL_DCTM_PR_POINTS*                    DCTMPoints;
extern UTL_DCTM_PR_RANGE_AC*                  DCTMRangeAC;
extern UTL_DCTM_PR_RANGE_DC*                  DCTMRangeDC;
extern UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE*    DCTMSampleClockReference;
extern UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE_AC*    DCTMSampleClockSourceAC;
extern UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE_DC*    DCTMSampleClockSourceDC;
extern UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE*       DCTMSampleClockSource;
extern UTL_DCTM_PR_SAMPLE_RATE*               DCTMSampleRate;
extern UTL_DCTM_PR_SAMPLES_PER_POINT*         DCTMSamplesPerPoint;
extern UTL_DCTM_PR_SELECTED_PATTERN_NAME_AC*  DCTMSelectedPatternNameAC;
extern UTL_DCTM_PR_SELECTED_PATTERN_NAME_DC*  DCTMSelectedPatternNameDC;
extern UTL_DCTM_PR_STATIC_DC*                 DCTMStaticDC;
extern UTL_DCTM_PR_STEPS*                     DCTMSteps;
extern UTL_DCTM_PR_TIMEOUT*                   DCTMTimeout;
extern UTL_DCTM_PR_TRIGGER_DELAY*             DCTMTriggerDelay;
extern UTL_DCTM_PR_TRIGGER_COUNT_STEP*        DCTMTriggerCountStep;
extern UTL_DCTM_PR_TRIGGER_PERIOD_STEP*       DCTMTriggerPeriodStep;
extern UTL_DCTM_PR_TRIGGER_SOURCE_STEP*       DCTMTriggerSourceStep;
extern UTL_DCTM_PR_DUT_IMPEDANCE*             DCTMPrDutImpedence;
extern UTL_DCTM_PR_TRIGGER_STATUS_START*      DCTMTriggerStatusStart;
extern UTL_DCTM_PR_TRIGGER_STATUS_STEP* 	  DCTMTriggerStatusStep;
extern UTL_PROPERTY_STRING_PM1D*              DCTMTriggerSyncRefStart;
extern UTL_PROPERTY_STRING_PM1D*              DCTMTriggerSyncRefStep;
extern UTL_DCTM_PR_TRIGGER_SYNCLINE_START*    DCTMTriggerSyncLineStart;
extern UTL_PROPERTY_INT_PM1D*                 DCTMTriggerSyncLineStep;
extern UTL_DCTM_PR_UTP_AVERAGES*              DCTMUTPAverages;
extern UTL_DCTM_PR_WAIT*                      DCTMWait;
extern UTL_DCTM_PR_WAVEFORM_DATA*             DCTMWaveformData;
extern UTL_DCTM_PR_WAVEFORM_READ*             DCTMWaveformRead;

