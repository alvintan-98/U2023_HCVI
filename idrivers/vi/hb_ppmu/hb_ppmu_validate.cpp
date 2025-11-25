//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hb_ppmu_validate.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-03-13 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hb ppmu
#include "hb_ppmu_properties.h"

// c++
#include <math.h>


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern UTL_PROPERTY_MANAGER* VIPM;

namespace {
  double const HB_FORCEV_LSB(0.0); // TODO what is the LSB?
  double const HB_FORCEI_LSB(0.0); // TODO what is the LSB?

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool promoteForceRange(VI_FORCE_TYPE forceType, double const& range, double& actualRange)
{
	if (forceType == VI_FORCE_I)
	{
		double const rng(fabs(range));
		if (rng <= IRANGE_2uA)        actualRange = IRANGE_2uA;
		else if (rng <= IRANGE_20uA)  actualRange = IRANGE_20uA;
		else if (rng <= IRANGE_200uA) actualRange = IRANGE_200uA;
		else if (rng <= IRANGE_2mA) 	actualRange = IRANGE_2mA;
		else if (rng <= IRANGE_25mA)	actualRange = IRANGE_25mA;
		else
		{
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,"This force current range is supported on the MWPPMU.",NO_SITES,FloatS(range),__FILE__,__LINE__);
			return false;
		}
	}
	else
	{
		if (range <= VRANGE_15V_MAX && range >= VRANGE_15V_MIN)
			actualRange = VRANGE_15V;
		else
		{
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,"This force voltage range is not supported on the MWPPMU.",NO_SITES,FloatS(range),__FILE__,__LINE__);
			return false;
		}
	}
	return true;
}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VALIDATE METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_CONFIG_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_HB_PPMU_PR_CONFIG_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&)value;
	switch (st.Task)
	{
	case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
		break;
	case UTL_VI_SET_CONFIG_NO_MODE_TASK:
		{
			FloatM1D maxV(pins.GetNumPins(), st.MaxV);
			FloatM1D maxI(pins.GetNumPins(), st.MaxI);

			if (!VIPM->ValidateProperty(VI_PR_CONFIG_V, pins, maxV) || !VIPM->ValidateProperty(VI_PR_CONFIG_I, pins, maxI))
				return false;
			break;
		}
	case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
		{
			FloatM1D maxV(pins.GetNumPins(), st.MaxV);
			FloatM1D maxI(pins.GetNumPins(), st.MaxI);
			VIConfigModeM1D config(pins.GetNumPins(), st.Config);

			if (!VIPM->ValidateProperty(VI_PR_CONFIG_MODE, pins, config) || !VIPM->ValidateProperty(VI_PR_CONFIG_V, pins, maxV) || !VIPM->ValidateProperty(VI_PR_CONFIG_I, pins, maxI))
				return false;
			break;
		}
	default:
		return false;
	}
	return true;
}

bool UTL_HB_PPMU_PR_CONFIG_SETUP::Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&)value;
	switch (st.Task)
	{
	case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
		// TBD: need to implement this
		break;
	case UTL_VI_SET_CONFIG_NO_MODE_TASK:
		// TBD: need to implement this
		break;
	case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
		// TBD: need to implement this
		break;
    default:
        return false;
	}
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_CONNECT_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_HB_PPMU_PR_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;

	switch (st.Task)
	{
	case UTL_VI_DISCONNECT_TASK:
		// nothing is passed in so there is nothing to validate?
		break;
	case UTL_VI_CONNECT_TASK:
		if (!VIPM->ValidateProperty(VI_PR_CONNECT_PATH, pins, (st.Path)) ||
				!VIPM->ValidateProperty(VI_PR_HS_CONNECT_MODE, pins, st.HSMode))
			return false;
		break;
	case UTL_VI_CONNECT_DZ_TASK:
		if (!VIPM->ValidateProperty(VI_PR_LS_CONNECT_MODE, pins, st.LSMode))
			return false;
		break;
	default:
		return false;
	}
	return true;
}

bool UTL_HB_PPMU_PR_CONNECT_SETUP::Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;
	switch (st.Task)
	{
	case UTL_VI_DISCONNECT_TASK:
		//nothing is passed in so there is nothing to validate
		break;
	case UTL_VI_CONNECT_TASK:
		if (!HBPPMUConnectPath->Validate(hwType, st.Path[pinIndex]) ||
				!HBPPMUHsConnectMode->Validate(hwType, st.HSMode[pinIndex]))
			return false;
		break;
	case UTL_VI_CONNECT_DZ_TASK:
		if (!HBPPMULsConnectMode->Validate(hwType, st.LSMode[pinIndex]))
			return false;
		break;
	default:
		return false;
	}
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_FORCEV_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_HB_PPMU_PR_FORCEV_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;

	// Call the validate methods of the atomic properties.
	// Note that this should be done through the Property Manager so that it
	// can save the values into the property cache in the  event of data entry
	// when the Write method will not be called.
	switch (st.Task)
	{
	case UTL_VI_FORCEV_TASK:
		if (!HBPPMUVForceRange->Validate(pins, st.Vrange))
			return false;
		if (!HBPPMUVForce->Validate(pins, st.Vforce))
			return false;
		break;

	case UTL_VI_FORCEV_WITH_RANGE_TASK:
		if (!validateVForceAndVRange(pins, st))
			return false;
		if (!validateVForceAgainstVRange(pins, st))
			return false;
		break;
	case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
		// set clamps uses forceV setup so this needs to be done
		// inside the switch since set clamps doesn't have a range or voltage
		if (!validateVForceAndVRange(pins, st))
			return false;
		if (!validateVForceAgainstVRange(pins, st))
			return false;
		if (!HBPPMUIClampMin->Validate(pins, st.Iclampmin) || !HBPPMUIClampMax->Validate(pins, st.Iclampmax))
			return false;
		break;
	case UTL_VI_SET_ICLAMPS_TASK:
		if (!HBPPMUIClampMin->Validate(pins, st.Iclampmin) || !HBPPMUIClampMax->Validate(pins, st.Iclampmax))
			return false;
		break;
	default:
		UTL_ReportError(
			 UTL_ERR_INVALID_PARAMETER,
			 "Unsupported API (MWPPMU/FORCEV_SETUP)",
			 NO_SITES,
			 UTL_VOID,
			 __FILE__,
			 __LINE__);
		return false;
	} //switch (st.Task)

	return true;
}

bool UTL_HB_PPMU_PR_FORCEV_SETUP::Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;

	switch (st.Task)
	{
	case UTL_VI_FORCEV_TASK:
		if (!HBPPMUVForce->Validate(hwType, st.Vforce[pinIndex]))
			return false;
		break;
	case UTL_VI_FORCEV_WITH_RANGE_TASK:
		if (!HBPPMUVForce->Validate(hwType, st.Vforce[pinIndex]))
			return false;
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			double const vRange(st.Vrange[*siter][pinIndex]);
			if (vRange < HB_PPMU_MIN_VRANGE || vRange > HB_PPMU_MAX_VRANGE)
			{
				UTL_ReportError(
					 UTL_ERR_PARAMETER_OUT_OF_RANGE,
					 "Force voltage range value out of limit.",
					 UTL_VOID, // no pin
					 NO_SITES, // no sites
					 "Value",
					 FloatS(vRange),
					 "Min constraint",
					 FloatS(HB_PPMU_MIN_VRANGE),
					 "Max constraint",
					 FloatS(HB_PPMU_MAX_VRANGE),
					 __FILE__,
					 __LINE__);
				return false;
			}
		}
		if (!validateVForceAgainstVRange(hwType, pinIndex, st))
			return false;
		break;
	case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
		if (!HBPPMUVForce->Validate(hwType, st.Vforce[pinIndex]))
			return false;
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			double const vRange(st.Vrange[*siter][pinIndex]);
			if (vRange < HB_PPMU_MIN_VRANGE || vRange > HB_PPMU_MAX_VRANGE)
			{
				UTL_ReportError(
					 UTL_ERR_PARAMETER_OUT_OF_RANGE,
					 "Force voltage range value out of limit.",
					 UTL_VOID, // no pin
					 NO_SITES, // no sites
					 "Value",
					 FloatS(vRange),
					 "Min constraint",
					 FloatS(HB_PPMU_MIN_VRANGE),
					 "Max constraint",
					 FloatS(HB_PPMU_MAX_VRANGE),
					 __FILE__,
					 __LINE__);
				return false;
			}
		}
		if (!validateVForceAgainstVRange(hwType, pinIndex, st))
			return false;
		break;
	case UTL_VI_SET_ICLAMPS_TASK:
		// no-op: not supported but no fault
		break;
	default:
		UTL_ReportError(
			 UTL_ERR_INVALID_PARAMETER,
			 "Unsupported API (MWPPMU/FORCEV_SETUP)",
			 NO_SITES,
			 UTL_VOID,
			 __FILE__,
			 __LINE__);
		return false;
	} //switch (st.Task)

	return true;
}

bool UTL_HB_PPMU_PR_FORCEV_SETUP::validateVForceAndVRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
	if (!HBPPMUVForce->Validate( pins, st.Vforce))
		return false;

	if (st.Vrange.GetDataConfig() == SV_SCALAR_S)
	{
		double const& vRange(st.Vrange.GetScalarValue());
		if (vRange < HB_PPMU_MIN_VRANGE || vRange > HB_PPMU_MAX_VRANGE)
		{
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage range value out of limit.", UTL_VOID, NO_SITES, "Value", FloatS(vRange), "Min constraint", FloatS(HB_PPMU_MIN_VRANGE),
											"Max constraint", FloatS(HB_PPMU_MAX_VRANGE), __FILE__, __LINE__);
			return false;
		}
	}
	else
	{
		utl_IPinMLIter pinItr;
		utl_IRFloatM1DIter vRangeItr(st.Vrange, pinItr);
		for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
		{
			double const& vRange(*vRangeItr);
			if (vRange < HB_PPMU_MIN_VRANGE || vRange > HB_PPMU_MAX_VRANGE)
			{
				UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage range value out of limit.", UTL_VOID, NO_SITES, "Value", FloatS(vRange), "Min constraint", FloatS(HB_PPMU_MIN_VRANGE), 
												"Max constraint", FloatS(HB_PPMU_MAX_VRANGE), __FILE__,
					 __LINE__);
				return false;
			}
		}
	}

	return true;
}

bool UTL_HB_PPMU_PR_FORCEV_SETUP::validateVForceAgainstVRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
	if (st.Vrange.GetDataConfig() == SV_SCALAR_S &&
			st.Vforce.GetDataConfig() == SV_SCALAR_S)
	{
		double vRange(st.Vrange.GetScalarValue());
		double const& vForce(st.Vforce.GetScalarValue());
		double actualForceRange;
		if (!promoteForceRange(VI_FORCE_V, vRange, actualForceRange))
			return false;
		// this is not symmetrical
		if ((actualForceRange == VRANGE_15V && (vForce > HB_PPMU_MAX_VRANGE || vForce < HB_PPMU_MIN_VRANGE)) ||
				(actualForceRange == VRANGE_7p5V && (vForce > VRANGE_7p5V_MAX || vForce < VRANGE_7p5V_MIN)))
		{
			double const vRangeMin(actualForceRange == VRANGE_15V ? HB_PPMU_MIN_VRANGE : VRANGE_7p5V_MIN);
			double const vRangeMax(actualForceRange == VRANGE_15V ? HB_PPMU_MAX_VRANGE : VRANGE_7p5V_MAX);
			UTL_ReportError(
				UTL_ERR_PARAMETER_OUT_OF_RANGE,
				"Force voltage value out of range",
				*VIPM->GetCurrentPins(), NO_SITES,
				VIPM->GetPropertyName(VI_PR_VFORCE), st.Vforce,
				VIPM->GetPropertyName(VI_PR_VFORCE_RANGE), st.Vrange,
				"Min constraint", FloatS(vRangeMin),
				"Max constraint", FloatS(vRangeMax),
				__FILE__, __LINE__);
			return false;
		}
		// validate force within user constrained range
    vRange = fabs(vRange);
		if (fabs(vForce) - vRange > HB_FORCEV_LSB) { // range is symmetrical
			UTL_ReportError(
				UTL_ERR_PARAMETER_OUT_OF_RANGE,
				"Force voltage value out of constrained range",
				*VIPM->GetCurrentPins(), NO_SITES,
				VIPM->GetPropertyName(VI_PR_VFORCE), st.Vforce,
				VIPM->GetPropertyName(VI_PR_VFORCE_RANGE), st.Vrange,
				"Min constraint", FloatS(-vRange),
				"Max constraint", FloatS(vRange),
				__FILE__, __LINE__);
			return false;
		}
	}
	else
	{
		// The range/force values are not single valued, we have to iterate:
		utl_IPinMLIter pinItr;
		utl_IRFloatM1DIter vfiter(st.Vforce, pinItr), vriter(st.Vrange, pinItr);
		for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
		{
			double vRange(*vriter);
			double const& vForce(*vfiter);
			double actualForceRange;
			if (!promoteForceRange(VI_FORCE_V, vRange, actualForceRange))
				return false;
			if ((actualForceRange == VRANGE_15V && (vForce > HB_PPMU_MAX_VRANGE || vForce < HB_PPMU_MIN_VRANGE)) ||
					(actualForceRange == VRANGE_7p5V && (vForce > VRANGE_7p5V_MAX || vForce < VRANGE_7p5V_MIN)))
			{
				double const vRangeMin(actualForceRange == VRANGE_15V ? HB_PPMU_MIN_VRANGE : VRANGE_7p5V_MIN);
				double const vRangeMax(actualForceRange == VRANGE_15V ? HB_PPMU_MAX_VRANGE : VRANGE_7p5V_MAX);
				UTL_ReportError(
					UTL_ERR_PARAMETER_OUT_OF_RANGE,
					"Force voltage value out of range",
					*pinItr, // pin/site info
					VIPM->GetPropertyName(VI_PR_VFORCE), FloatS(vForce),
					VIPM->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(*vriter),
					"Min constraint", FloatS(vRangeMin),
					"Max constraint", FloatS(vRangeMax),
					__FILE__, __LINE__);
				return false;
			}
			// validate force within user constrained range
			vRange = fabs(vRange);
			if (fabs(vForce) - vRange > HB_FORCEV_LSB) { // range is symmetrical
				UTL_ReportError(
					UTL_ERR_PARAMETER_OUT_OF_RANGE,
					"Force current value out of constrained range",
					*pinItr, // pin/site info
					VIPM->GetPropertyName(VI_PR_VFORCE), FloatS(vForce),
					VIPM->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(*vriter),
					"Min constraint", FloatS(-vRange),
					"Max constraint", FloatS(vRange),
					__FILE__, __LINE__);
				return false;
			}
		}
	}

	return true;
}

bool UTL_HB_PPMU_PR_FORCEV_SETUP::validateVForceAgainstVRange(int hwType,int pinIndex,const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	{
		double vRange(st.Vrange[*siter][pinIndex]);
		double const& vForce(st.Vforce[*siter][pinIndex]);
		double actualForceRange;
		if (!promoteForceRange(VI_FORCE_V, vRange, actualForceRange))
			return false;
		// this is not symmetrical
		if ((actualForceRange == VRANGE_15V && (vForce > HB_PPMU_MAX_VRANGE || vForce < HB_PPMU_MIN_VRANGE)) ||
				(actualForceRange == VRANGE_7p5V && (vForce > VRANGE_7p5V_MAX || vForce < VRANGE_7p5V_MIN)))
		{
			double const vRangeMin(actualForceRange == VRANGE_15V ? HB_PPMU_MIN_VRANGE : VRANGE_7p5V_MIN);
			double const vRangeMax(actualForceRange == VRANGE_15V ? HB_PPMU_MAX_VRANGE : VRANGE_7p5V_MAX);
			UTL_ReportError(
				UTL_ERR_PARAMETER_OUT_OF_RANGE,
				"Force voltage value out of range",
				hwType, // hardware type
				VIPM->GetPropertyName(VI_PR_VFORCE), FloatS(vForce),
				VIPM->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(st.Vrange[*siter][pinIndex]),
				"Min constraint", FloatS(vRangeMin),
				"Max constraint", FloatS(vRangeMax),
				__FILE__, __LINE__);
			return false;
		}
		// validate force within user constrained range
		vRange = fabs(vRange);
		if (fabs(vForce) - vRange > HB_FORCEV_LSB) { // range is symmetrical
			UTL_ReportError(
				UTL_ERR_PARAMETER_OUT_OF_RANGE,
				"Force current value out of constrained range",
				hwType, // hardware type
				VIPM->GetPropertyName(VI_PR_VFORCE), FloatS(vForce),
				VIPM->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(st.Vrange[*siter][pinIndex]),
				"Min constraint", FloatS(-vRange),
				"Max constraint", FloatS(vRange),
				__FILE__, __LINE__);
			return false;
		}
	}
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_FORCEI_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_HB_PPMU_PR_FORCEI_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;

	// Call the validate methods of the atomic properties. Note that this should be done
	// through the Property Manager so that it can save the values into the property
	// cache in the  event of data entry when the Write method will not be called.
	switch (st.Task)
	{
	case UTL_VI_FORCEI_TASK:
		if (!HBPPMUIForceRange->Validate( pins, st.Irange))
					return false;
		if (!HBPPMUIForce->Validate( pins, st.Iforce))
			return false;
		break;
	case UTL_VI_FORCEI_WITH_RANGE_TASK:
		if (!HBPPMUIForce->Validate( pins, st.Iforce) ||
				!HBPPMUIForceRange->Validate( pins, st.Irange))
			return false;
		if (!validateIForceAgainstIRange(pins, st))
			return false;
		break;
	case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
		// set clamps uses forceV setup so this
		// needs to be done inside the switch since set clamps doesnt have a range or voltage
		if (!HBPPMUIForce->Validate(pins, st.Iforce) ||
				!HBPPMUIForceRange->Validate( pins, st.Irange))
			return false;
		if (!validateIForceAgainstIRange(pins, st))
			return false;
		if (!HBPPMUVClampMin->Validate(pins, st.Vclampmin) ||
				!HBPPMUVClampMax->Validate(pins, st.Vclampmax))
			return false;
		if (!validateVClamps(pins, st))
			return false;
		break;
	case UTL_VI_SET_VCLAMPS_TASK:
		if (!HBPPMUVClampMin->Validate(pins, st.Vclampmin) ||
				!HBPPMUVClampMax->Validate(pins, st.Vclampmax))
			return false;
		if (!validateVClamps(pins, st))
			return false;
		break;
	default:
		UTL_ReportError(
			 UTL_ERR_INVALID_PARAMETER,
			 "Unsupported API (MWPPMU/FORCEI_SETUP)",
			 NO_SITES,
			 UTL_VOID,
			 __FILE__,
			 __LINE__);
		return false;
	} //switch (st.Task)

	return true;
}

bool UTL_HB_PPMU_PR_FORCEI_SETUP::Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;

	// Call the validate methods of the atomic properties, for which
	// there have to be global references:

	switch (st.Task)
	{
	case UTL_VI_FORCEI_TASK:
		if (!HBPPMUIForce->Validate(hwType, st.Iforce[pinIndex]))
			return false;
		break;
	case UTL_VI_FORCEI_WITH_RANGE_TASK:
		if (!HBPPMUIForce->Validate(hwType, st.Iforce[pinIndex]) ||
				!HBPPMUIForceRange->Validate(hwType, st.Irange[pinIndex]))
			return false;
		if (!validateIForceAgainstIRange(hwType, pinIndex, st))
			return false;
		break;
	case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
		if (!HBPPMUIForce->Validate(hwType, st.Iforce[pinIndex]) ||
				!HBPPMUIForceRange->Validate(hwType, st.Irange[pinIndex]))
			return false;
		if (!validateIForceAgainstIRange(hwType, pinIndex, st))
			return false;
		if (!HBPPMUVClampMin->Validate(hwType, st.Vclampmin[pinIndex]) ||
				!HBPPMUVClampMax->Validate(hwType, st.Vclampmax[pinIndex]))
			return false;

		// Let's say we have interdependent clamps. Don't bother to do the single-valued
		// approach since the HW type validation is not mission-critical.
		if (!validateVClamps(hwType, pinIndex, st))
			return false;
		break;
	case UTL_VI_SET_VCLAMPS_TASK:
		if (!HBPPMUVClampMin->Validate(hwType, st.Vclampmin[pinIndex]) ||
				!HBPPMUVClampMax->Validate(hwType, st.Vclampmax[pinIndex]))
			return false;

		// Let's say we have interdependent clamps. Don't bother to do the single-valued
		// approach since the HW type validation is not mission-critical.
		if (!validateVClamps(hwType, pinIndex, st))
			return false;
		break;
	default:
		UTL_ReportError(
			 UTL_ERR_INVALID_PARAMETER,
			 "Unsupported API (MWPPMU/FORCEI_SETUP)",
			 NO_SITES,
			 UTL_VOID,
			 __FILE__,
			 __LINE__);
		return false;
	} //switch(st.Task)

	return true;
}

bool UTL_HB_PPMU_PR_FORCEI_SETUP::validateVClamps(const utl_IPinML& pins,const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
	// Let's say we have interdependent clamps. First check if they are single-valued for improved performance:
	if (st.Vclampmin.GetDataConfig() == SV_SCALAR_S &&
			st.Vclampmax.GetDataConfig() == SV_SCALAR_S)
	{
		double const& vClampMax(st.Vclampmax.GetScalarValue());
		double const& vClampMin(st.Vclampmin.GetScalarValue());
		if ((vClampMax - vClampMin) < HB_PPMU_MIN_INIT)
		{
			UTL_ReportError(
				 UTL_ERR_PARAMETER_OUT_OF_RANGE,
				 "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
				 UTL_VOID,                       // no pin
				 NO_SITES,                       // no sites
				 VIPM->GetPropertyName(VI_PR_VCLAMP_MIN),
				 st.Vclampmin,
				 VIPM->GetPropertyName(VI_PR_VCLAMP_MAX),
				 st.Vclampmax,
				 "Min constraint",
				 FloatS(HB_PPMU_MIN_INIT),
				 __FILE__,
				 __LINE__);
			return false;
		} //if (st->Vclampmax.GetScalarVal
	} //if (st->Vclampmin.GetDataConfig()
	else
	{
		// The clamps are not single valued, we have to iterate:
		utl_IPinMLIter      pinItr;
		utl_IRFloatM1DIter  maxiter(st.Vclampmax, pinItr), miniter(st.Vclampmin, pinItr);
		for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
		{
			if (*maxiter - *miniter < HB_PPMU_MIN_INIT)
			{
				UTL_ReportError(
					 UTL_ERR_PARAMETER_OUT_OF_RANGE,
					 "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
					 *pinItr,                      // pin/site info
					 VIPM->GetPropertyName(VI_PR_VCLAMP_MIN),
					 st.Vclampmin,
					 VIPM->GetPropertyName(VI_PR_VCLAMP_MAX),
					 st.Vclampmax,
					 "Min constraint",
					 FloatS(HB_PPMU_MIN_INIT),
					 __FILE__,
					 __LINE__);
				return false;
			} //if *maxiter - *miniter
		} // for (pinItr = pins.Begin()
	} //else

	return true;
}

bool UTL_HB_PPMU_PR_FORCEI_SETUP::validateVClamps(int hwType,int pinIndex,const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	{
		double const& vClampMax(st.Vclampmax[*siter][pinIndex]);
		double const& vClampMin(st.Vclampmin[*siter][pinIndex]);
		if ((vClampMax - vClampMin) < HB_PPMU_MIN_INIT)
		{
			UTL_ReportError(
				 UTL_ERR_PARAMETER_OUT_OF_RANGE,
				 "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
				 hwType, // harddware type
				 VIPM->GetPropertyName(VI_PR_VCLAMP_MIN),
				 FloatS(vClampMin),
				 VIPM->GetPropertyName(VI_PR_VCLAMP_MAX),
				 FloatS(vClampMax),
				 "Min constraint",
				 FloatS(HB_PPMU_MIN_INIT),
				 __FILE__,
				 __LINE__);
			return false;
		}
	}

	return true;
}

bool UTL_HB_PPMU_PR_FORCEI_SETUP::validateIForceAgainstIRange(const utl_IPinML& pins,const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
	if (st.Irange.GetDataConfig() == SV_SCALAR_S &&
			st.Iforce.GetDataConfig() == SV_SCALAR_S)
	{
		double iRange(st.Irange.GetScalarValue());
		double const& iForce(st.Iforce.GetScalarValue());
		double actualForceRange;
		if (!promoteForceRange(VI_FORCE_I, iRange, actualForceRange))
			return false;
		iRange = fabs(iRange);
		if (fabs(iForce) > actualForceRange) // range is symmetrical
		{
			UTL_ReportError(
				UTL_ERR_PARAMETER_OUT_OF_RANGE,
				"Force current value out of range",
				*VIPM->GetCurrentPins(), NO_SITES,
				VIPM->GetPropertyName(VI_PR_IFORCE), st.Iforce,
				VIPM->GetPropertyName(VI_PR_IFORCE_RANGE), st.Irange,
				"Min constraint", FloatS(-iRange),
				"Max constraint", FloatS(iRange),
				__FILE__, __LINE__);
			return false;
		}
		// validate force within user constrained range
		if (fabs(iForce) - iRange > HB_FORCEI_LSB) { // range is symmetrical
			UTL_ReportError(
				UTL_ERR_PARAMETER_OUT_OF_RANGE,
				"Force current value out of constrained range",
				*VIPM->GetCurrentPins(), NO_SITES,
				VIPM->GetPropertyName(VI_PR_IFORCE), st.Iforce,
				VIPM->GetPropertyName(VI_PR_IFORCE_RANGE), st.Irange,
				"Min constraint", FloatS(-iRange),
				"Max constraint", FloatS(iRange),
				__FILE__, __LINE__);
			return false;
		}
	}
	else
	{
		// The range/force values are not single valued, we have to iterate:
		utl_IPinMLIter pinItr;
		utl_IRFloatM1DIter iForceItr(st.Iforce, pinItr), iRangeItr(st.Irange, pinItr);
		for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
		{
			double iRange(*iRangeItr);
			double const& iForce(*iForceItr);
			double actualForceRange;
			if (!promoteForceRange(VI_FORCE_I, iRange, actualForceRange))
				return false;
			iRange = fabs(iRange);
			if (fabs(iForce) > actualForceRange) // range is symmetrical
			{
				UTL_ReportError(
					UTL_ERR_PARAMETER_OUT_OF_RANGE,
					"Force current value out of range",
					*pinItr, // pin/site info
					VIPM->GetPropertyName(VI_PR_IFORCE), FloatS(iForce),
					VIPM->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(*iRangeItr),
					"Min constraint", FloatS(-iRange),
					"Max constraint", FloatS(iRange),
					__FILE__, __LINE__);
				return false;
			}
			// validate force within user constrained range
			if (fabs(iForce) - iRange > HB_FORCEI_LSB) { // range is symmetrical
				UTL_ReportError(
					UTL_ERR_PARAMETER_OUT_OF_RANGE,
					"Force current value out of constrained range",
					*pinItr, // pin/site info
					VIPM->GetPropertyName(VI_PR_IFORCE), FloatS(iForce),
					VIPM->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(*iRangeItr),
					"Min constraint", FloatS(-iRange),
					"Max constraint", FloatS(iRange),
					__FILE__, __LINE__);
				return false;
			}
		}
	}
	return true;
}

bool UTL_HB_PPMU_PR_FORCEI_SETUP::validateIForceAgainstIRange(int hwType,int pinIndex,const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	{
		double const& iRange(st.Irange[*siter][pinIndex]);
		double const& iForce(st.Iforce[*siter][pinIndex]);
		// do not promote user constrained range to actual hwrange
		// to validate against user constraints
		if (fabs(iForce) > fabs(iRange)) // range is symmetrical
		{
			UTL_ReportError(
				 UTL_ERR_PARAMETER_OUT_OF_RANGE,
				 "Force current value out of range.",
				 hwType, // hardware type
				 "Value",
				 FloatS(iForce),
				 "Min constraint",
				 FloatS(-iRange),
				 "Max constraint",
				 FloatS(iRange),
				 __FILE__,
				 __LINE__);
			return false;
		}
	}
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_HB_PPMU_PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
	switch (st.Task)
	{
	case UTL_VI_MEASURE_START_TASK:
		{
			// here we need to check the pin and make sure they are from the same board.
			VIMeasureTypeM1D measType(pins.GetNumPins(), VIMeasureTypeM(st.MeasType));
			if (!VIPM->ValidateProperty(VI_PR_MEASURE_TYPE, pins, measType))
				return false;
			if (!VIPM->ValidateProperty(VI_PR_MEASURE_MODE, pins, st.MeasMode))
				return false;
			if (st.MeasType == VI_MEASURE_I)
			{
				// TBD: need to support ganged mode for current range?
				if (!VIPM->ValidateProperty(VI_PR_MEASURE_IRANGE, pins, st.Range))
					return false;
			}
			else
			{
				if (!VIPM->ValidateProperty(VI_PR_MEASURE_VRANGE, pins, st.Range))
					return false;
			}
			// TBD: need to make sure if we can support measure samples or not?
			if (!VIPM->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, st.Samples))
				return false;

			break;
		}
	case UTL_VI_ATOMIC_MEASURE_START_TASK:
		{
			VIMeasureTypeM1D measType(pins.GetNumPins(), VIMeasureTypeM(st.MeasType));
			if (!VIPM->ValidateProperty(VI_PR_MEASURE_TYPE, pins, measType))
				return false;
			if (!VIPM->ValidateProperty(VI_PR_MEASURE_MODE, pins, st.MeasMode))
				return false;
			break;
		}
	case UTL_VI_MEASURE_VRANGE_TASK:
		//just the v range is passed in isnt this validated by the add constraints?
		if (!VIPM->ValidateProperty(VI_PR_MEASURE_VRANGE, pins, st.Range))
			return false;
		break;
	case UTL_VI_MEASURE_IRANGE_TASK:
		if (!VIPM->ValidateProperty(VI_PR_MEASURE_IRANGE, pins, st.Range))
			return false;
		break;
	case UTL_VI_MEASURE_SAMPLES_TASK:
		if (!VIPM->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, st.Samples))
			return false;
		break;
	case UTL_VI_MEASURE_DELAY_TASK:
	case UTL_VI_MEASURE_VAVERAGE_TASK:
	case UTL_VI_MEASURE_VSAMPLES_TASK:
	case UTL_VI_MEASURE_IAVERAGE_TASK:
	case UTL_VI_MEASURE_ISAMPLES_TASK:
	case UTL_VI_MEASURE_FILTER_TASK:
	case UTL_VI_MEASURE_START_DIFF_TASK:
		break; // no supported but no fault
	default:
		UTL_ReportError(
			 UTL_ERR_INVALID_PARAMETER,
			 "Unsupported API (UTL_HB_PPMU_PR_MEASURE_SETUP)",
			 NO_SITES,
			 UTL_VOID,
			 __FILE__,
			 __LINE__);
		return false;
	}
	return true;
}

bool UTL_HB_PPMU_PR_MEASURE_SETUP::Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
	switch (st.Task)
	{
	case UTL_VI_MEASURE_START_TASK:
		if (!HBPPMUMeasureType->Validate(hwType, VIMeasureTypeM(st.MeasType)))
			return false;
		if (!HBPPMUMeasureMode->Validate(hwType, st.MeasMode[pinIndex]))
			return false;
		if (st.MeasType == VI_MEASURE_I)
		{
			if (!HBPPMUMeasureIRange->Validate(hwType, st.Range[pinIndex]))
				return false;
		}
		else
		{
			if (!HBPPMUMeasureVRange->Validate(hwType, st.Range[pinIndex]))
				return false;
		}
		// TBD: need to make sure if we can support measure samples or not?
		if (!HBPPMUMeasureSamples->Validate(hwType, st.Samples[pinIndex]))
			return false;
		break;
	case UTL_VI_ATOMIC_MEASURE_START_TASK:
		if (!HBPPMUMeasureType->Validate(hwType, VIMeasureTypeM(st.MeasType)))
			return false;
		if (!HBPPMUMeasureMode->Validate(hwType, st.MeasMode[pinIndex]))
			return false;
		break;
	case UTL_VI_MEASURE_VRANGE_TASK:
		if (!HBPPMUMeasureVRange->Validate(hwType, st.Range[pinIndex]))
			return false;
		break;
	case UTL_VI_MEASURE_IRANGE_TASK:
		if (!HBPPMUMeasureIRange->Validate(hwType, st.Range[pinIndex]))
			return false;
		break;
	case UTL_VI_MEASURE_SAMPLES_TASK:
		if (!HBPPMUMeasureSamples->Validate(hwType, st.Samples[pinIndex]))
			return false;
		break;
	case UTL_VI_MEASURE_DELAY_TASK:
	case UTL_VI_MEASURE_VAVERAGE_TASK:
	case UTL_VI_MEASURE_VSAMPLES_TASK:
	case UTL_VI_MEASURE_IAVERAGE_TASK:
	case UTL_VI_MEASURE_ISAMPLES_TASK:
	case UTL_VI_MEASURE_FILTER_TASK:
	case UTL_VI_MEASURE_START_DIFF_TASK:
		break; // no supported but no fault
	default:
		UTL_ReportError(
			 UTL_ERR_INVALID_PARAMETER,
			 "Unsupported API (OVI_PR_MEASURE_SETUP)",
			 NO_SITES,
			 UTL_VOID,
			 __FILE__,
			 __LINE__);
		return false;
	} //switch
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_RAILSV_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_HB_PPMU_PR_RAILSV_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	UTL_VI_RAILS_SETUP_STRUCT const& val = static_cast<UTL_VI_RAILS_SETUP_STRUCT const&>(value);
	if (val.Task == UTL_AUTO_RAILS_TASK)
	{
		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "EnableAutoRails is not supported for MWPPMU.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
	}
	return true;
}

bool UTL_HB_PPMU_PR_RAILSV_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	UTL_VI_RAILS_SETUP_STRUCT const& val = static_cast<UTL_VI_RAILS_SETUP_STRUCT const&>(value);
	if (val.Task == UTL_AUTO_RAILS_TASK)
	{
		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "EnableAutoRails is not supported for MWPPMU.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
	}
	return true;
}

