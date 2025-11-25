/*************************************************************************\
* (c) Copyright 2012-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver (Force properties)                             *
* 2013-11-28 ADo                                                          *
\*************************************************************************/

#include "vis72_vi_support.h"   // for support functions
#include "vis72_vi_force.h"
#include "vis72_vi_clamp.h"
#include "vis72_vi_config.h"
#include "vis72_vi_measure.h"
#include <values.h>             // include more standard C++ values like MAX_DOUBLE
#include <math.h>

using namespace VIS72_VI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace VIS72::VI;
using namespace VIS72::VI::AD5560;

extern UTL_DELAY_MANAGER* delayMgr;
extern UTL_PROPERTY_MANAGER* propMgr;
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Force Structured properties

VIS72_VI_FORCEV_SETUP::VIS72_VI_FORCEV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin )
    : UTL_PROPERTY_STRUCT_PINML((int)propertyId, usageFlags),
        CriteriaForceV(true),
        CriteriaIClamp(true),
        m_pAdmin(pAdmin),        //pointer to admin
        PrForceType(nullptr),
        PrVForce(nullptr),
        PrVForceRange(nullptr),
        PrIClampMin(nullptr),
        PrIClampMax(nullptr),
        PrGateState(nullptr),
        PrConnectPath(nullptr),
        PrHSConnectMode(nullptr),
        PrForceMode(nullptr),
        PrNumSlaves(nullptr),
        PrCompensationVCLoad(nullptr),
        PrCompensationVType(nullptr),
        PrVis72TmuMeasureMode(nullptr),
        PrMeasureIRange(nullptr)
{
}

void VIS72_VI_FORCEV_SETUP::setProperties(UTL_PROPERTY* prForceType,
                                          VIS72_VI_VFORCE* prVForce,
                                          VIS72_VI_VFORCE_RANGE* prVForceRange,
                                          VIS72_VI_ICLAMP_MIN* prIClampMin,
                                          VIS72_VI_ICLAMP_MAX* prIClampMax,
                                          UTL_PROPERTY* prGateState,
                                          UTL_PROPERTY* prConnectPath,
                                          UTL_PROPERTY* prHSConnectMode,
                                          VIS72_VI_PR_FORCE_MODE* prForceMode,
                                          VIS72_VI_PR_NUM_SLAVES* prNumSlaves,
                                          UTL_PROPERTY* prCompensationVCLoad,
                                          UTL_PROPERTY* prCompensationVType,
                                          VIS72_VI_MEASURE_IRANGE* prMeasureIRange)
{
    PrForceType = prForceType;
    PrVForce = prVForce;
    PrVForceRange = prVForceRange;
    PrIClampMin = prIClampMin;
    PrIClampMax = prIClampMax;
    PrGateState = prGateState;
    PrConnectPath = prConnectPath;
    PrHSConnectMode = prHSConnectMode;
    PrForceMode = prForceMode;
    PrNumSlaves = prNumSlaves;
    PrCompensationVCLoad = prCompensationVCLoad;
    PrCompensationVType = prCompensationVType;
    PrMeasureIRange = prMeasureIRange;
}

/*
 * This property uses a property of the TMU driver in the serializer
 * This means that the serializer criteria cannot be initialized until all properties have been created.
 * Called at process event UTL_DRIVER_EVENT_POST_INITIALIZE
 */
void VIS72_VI_FORCEV_SETUP::initCriteria()
{
    // Criteria definition in the force voltage setup property constructor.
    // ID, type, driver property pointer or NULL, match/constant value (optional).
    CriteriaForceV.AddInt    ((int)CRITERIA_ID_FORCE_TYPE,          UTL_CRITERION_CONSTANT, PrForceType, (int)VI_FORCE_V);
    CriteriaForceV.AddInt    ((int)CRITERIA_ID_FORCE_TYPE_CACHE,    UTL_CRITERION_CONSTANT, PrForceType, (int)VI_FORCE_V);
    CriteriaForceV.AddDouble ((int)CRITERIA_ID_FORCE_VALUE,         UTL_CRITERION_SCALAR,   PrVForce);
    CriteriaForceV.AddDouble ((int)CRITERIA_ID_FORCE_VALUE_CACHE,   UTL_CRITERION_SCALAR,   PrVForce);
    CriteriaForceV.AddDouble ((int)CRITERIA_ID_FORCE_RANGE,         UTL_CRITERION_SCALAR,   PrVForceRange);
    CriteriaForceV.AddDouble ((int)CRITERIA_ID_FORCE_RANGE_CACHE,   UTL_CRITERION_SCALAR,   PrVForceRange);
    CriteriaForceV.AddDouble ((int)CRITERIA_ID_CLAMP_MIN,           UTL_CRITERION_SCALAR,   PrIClampMin);
    CriteriaForceV.AddDouble ((int)CRITERIA_ID_CLAMP_MIN_CACHE,     UTL_CRITERION_SCALAR,   PrIClampMin);
    CriteriaForceV.AddDouble ((int)CRITERIA_ID_CLAMP_MAX,           UTL_CRITERION_SCALAR,   PrIClampMax);
    CriteriaForceV.AddDouble ((int)CRITERIA_ID_CLAMP_MAX_CACHE,     UTL_CRITERION_SCALAR,   PrIClampMax);
    CriteriaForceV.AddInt    ((int)CRITERIA_ID_GATE_STATE,          UTL_CRITERION_SCALAR,   PrGateState);
    CriteriaForceV.AddInt    ((int)CRITERIA_ID_GATE_STATE_CACHE,    UTL_CRITERION_SCALAR,   PrGateState);
    CriteriaForceV.AddInt    ((int)CRITERIA_ID_CONNECT_PATH,        UTL_CRITERION_SCALAR,   PrConnectPath);
    CriteriaForceV.AddInt    ((int)CRITERIA_ID_CONNECT_PATH_CACHE,  UTL_CRITERION_SCALAR,   PrConnectPath);
    CriteriaForceV.AddInt    ((int)CRITERIA_ID_HS_CONNECT_MODE,     UTL_CRITERION_SCALAR,   PrHSConnectMode);
    CriteriaForceV.AddInt    ((int)CRITERIA_ID_HS_CONNECT_MODE_CACHE, UTL_CRITERION_SCALAR,   PrHSConnectMode);
    CriteriaForceV.AddInt    ((int)CRITERIA_ID_FORCE_MODE,          UTL_CRITERION_SCALAR,   PrForceMode);
    CriteriaForceV.AddInt    ((int)CRITERIA_ID_FORCE_MODE_CACHE,    UTL_CRITERION_SCALAR,   PrForceMode);
    CriteriaForceV.AddInt    ((int)CRITERIA_ID_NUM_SLAVES,          UTL_CRITERION_SCALAR,   PrNumSlaves);
    CriteriaForceV.AddInt    ((int)CRITERIA_ID_NUM_SLAVES_CACHE,    UTL_CRITERION_SCALAR,   PrNumSlaves);
    CriteriaForceV.AddDouble ((int)CRITERIA_ID_COMPENSATION_CLOAD,  UTL_CRITERION_SCALAR,   PrCompensationVCLoad);
    CriteriaForceV.AddDouble ((int)CRITERIA_ID_COMPENSATION_CLOAD_CACHE,  UTL_CRITERION_SCALAR,   PrCompensationVCLoad);
    CriteriaForceV.AddInt    ((int)CRITERIA_ID_COMPENSATION_TYPE,   UTL_CRITERION_SCALAR,   PrCompensationVType );
    CriteriaForceV.AddInt    ((int)CRITERIA_ID_COMPENSATION_TYPE_CACHE,   UTL_CRITERION_SCALAR,   PrCompensationVType );
    CriteriaForceV.AddInt    ((int)CRITERIA_ID_TMU_MMODE,           UTL_CRITERION_SCALAR,   PrVis72TmuMeasureMode );
    CriteriaForceV.AddInt    ((int)CRITERIA_ID_TMU_MMODE_CACHE,     UTL_CRITERION_SCALAR,   PrVis72TmuMeasureMode );
    CriteriaForceV.AddDouble ((int)CRITERIA_ID_MEASURE_IRANGE,      UTL_CRITERION_SCALAR,   PrMeasureIRange);
    CriteriaForceV.AddDouble ((int)CRITERIA_ID_MEASURE_IRANGE_CACHE, UTL_CRITERION_SCALAR,   PrMeasureIRange);
    // SPR168482 add the following criteria for serializer against cache
    // list of criteria determined by their use as new runtime  value (RTV set by SetXxx) and use of old value (GetXxxOldValue)
    // Do not set RTV for these criteria to force serializer to check redundancy against cache

    CriteriaIClamp.AddDouble ((int)CRITERIA_ID_CLAMP_MIN,           UTL_CRITERION_SCALAR,   PrIClampMin);
    CriteriaIClamp.AddDouble ((int)CRITERIA_ID_CLAMP_MAX,           UTL_CRITERION_SCALAR,   PrIClampMax);
    CriteriaIClamp.AddInt    ((int)CRITERIA_ID_FORCE_MODE,          UTL_CRITERION_SCALAR,   PrForceMode);
    CriteriaIClamp.AddInt    ((int)CRITERIA_ID_NUM_SLAVES,          UTL_CRITERION_SCALAR,   PrNumSlaves);
    CriteriaIClamp.AddInt    ((int)CRITERIA_ID_NUM_SLAVES_CACHE,    UTL_CRITERION_SCALAR,   PrNumSlaves);
    CriteriaIClamp.AddDouble ((int)CRITERIA_ID_MEASURE_IRANGE,      UTL_CRITERION_SCALAR,   PrMeasureIRange);
}

void VIS72_VI_FORCEV_SETUP::setPropertiesAndCriteria(UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE>* prVis72TmuMeasureMode)
{
    PrVis72TmuMeasureMode = prVis72TmuMeasureMode;
    
    initCriteria();
}

VIS72_VI_ADMIN* VIS72_VI_FORCEV_SETUP::GetAdmin()
{
    return m_pAdmin;
}

bool VIS72_VI_FORCEV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;

    switch ( st.Task )
    {
        case UTL_VI_FORCEV_TASK:
	//tmankuly
            //if (!propMgr->ValidateProperty((int)VI_PR_VFORCE, pins, st.Vforce))
            //{
            //    return false;
            //}
	    
   	// Call this to check against the pin type constraints:
	   if (!PrVForce->Validate(pins, st.Vforce))
            	return false;

            break;
        case UTL_VI_FORCEV_WITH_RANGE_TASK:
	//tmankuly
            //if (!propMgr->ValidateProperty((int)VI_PR_VFORCE, pins, st.Vforce) ||
            //    !propMgr->ValidateProperty((int)VI_PR_VFORCE_RANGE, pins, st.Vrange))
            //{
            //    return false;
            //}
	    
            if ( (!PrVForce->Validate(pins, st.Vforce)) || (!PrVForceRange->Validate(pins, st.Vrange)) ) 
	    	return false;
	    
            if (!ValidateVForceAgainstVRange(pins, st))
            {
                return false;
            }
            break;
        case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
	//tmankuly
            //if (!propMgr->ValidateProperty((int)VI_PR_VFORCE, pins, st.Vforce) ||
            //    !propMgr->ValidateProperty((int)VI_PR_VFORCE_RANGE, pins, st.Vrange))
            //{
            //    return false;
            //}
	    
            if ( (!PrVForce->Validate(pins, st.Vforce)) || (!PrVForceRange->Validate(pins, st.Vrange)) ) 
            {
	    	return false;
            }

	    
            if (!ValidateVForceAgainstVRange(pins, st))
            {
                return false;
            }
	    
	    //tmankuly	    
            //if (!propMgr->ValidateProperty((int)VI_PR_ICLAMP_MAX, pins, st.Iclampmax) ||
            //    !propMgr->ValidateProperty((int)VI_PR_ICLAMP_MIN, pins, st.Iclampmin))
            //{
            //    return false;
            //}

            if ( (!PrIClampMax->Validate(pins, st.Iclampmax)) || (!PrIClampMin->Validate(pins, st.Iclampmin)) )
            {
                return false;
            }
	    
            if (!ValidateIClamps(pins, st))
            {
                return false;
            }
            break;
        case UTL_VI_SET_ICLAMPS_TASK:
	//tmankuly
            //if (!propMgr->ValidateProperty((int)VI_PR_ICLAMP_MAX, pins, st.Iclampmax) ||
            //    !propMgr->ValidateProperty((int)VI_PR_ICLAMP_MIN, pins, st.Iclampmin))
            //{
            //    return false;
            //}
	
            if ( (!PrIClampMax->Validate(pins, st.Iclampmax)) || (!PrIClampMin->Validate(pins, st.Iclampmin)) )
            {
                return false;
            }

            if (!ValidateIClamps(pins, st))
            {
                return false;
            }
            break;
        case UTL_VI_FORCEV_NUM:
        default:
            // unreachable: no other tasks would be 
            std::stringstream s;
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported API (PMVI_VI/FORCEV_SETUP)";
            UTL_ReportError(
              UTL_ERR_INVALID_PARAMETER,
              s.str().c_str(),
              *propMgr->GetCurrentPins(),
              NO_SITES,
              UTL_VOID,
              __FILE__,
              __LINE__);
            return false;
    }
    return true;
}

void VIS72_VI_FORCEV_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;
    if (!GetAdmin()->Gang()->CheckSlaves(pins))
    {
        return;
    }
    
    switch ( st.Task )
    {
        case UTL_VI_FORCEV_TASK:
        case UTL_VI_FORCEV_WITH_RANGE_TASK:
        case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
            SetForceVWithRange(pins, st);
            break;
        case UTL_VI_SET_ICLAMPS_TASK:
            SetIClamps(pins, st);
            break;
        case UTL_VI_FORCEV_NUM:
        default:
            // unreachable: no other tasks would be 
            break;
    }
}

bool VIS72_VI_FORCEV_SETUP::ValidateVForceAgainstVRange(const utl_IPinML& pins, double vForce, double vRange, const FloatM1D& vForceM1D, const FloatM1D& vRangeM1D) const
{
    double actualRangeMax(vRange);
    double actualRangeMin(vRange);
    VIS72_VI_SUPPORT::PromoteForceRange(VI_FORCE_V, vRange, actualRangeMax, actualRangeMin); // Cannot fail for VI_FORCE_V

    bool svErr = true;
    if ((vForce > actualRangeMax) || (vForce < actualRangeMin))
    { // the range is not symmetrical

        if (vForceM1D == UTL_VOID)
        {
            std::stringstream s;
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Force voltage value out of range";
            UTL_ReportError(
                            UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            s.str().c_str(),
                            *propMgr->GetCurrentPins(), NO_SITES,
                            propMgr->GetPropertyName(VI_PR_VFORCE),  FloatS(vForce),
                            propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(vRange),
                            "Min constraint", FloatS(actualRangeMin),
                            "Max constraint", FloatS(actualRangeMax),
                            __FILE__, __LINE__);
        }
        else
        {
            std::stringstream s;
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Force voltage value out of range";
            UTL_ReportError(
                            UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            s.str().c_str(),
                            *propMgr->GetCurrentPins(), NO_SITES,
                            propMgr->GetPropertyName(VI_PR_VFORCE), vForceM1D, 
                            propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), vRangeM1D,
                            "Min constraint", FloatS(actualRangeMin),
                            "Max constraint", FloatS(actualRangeMax),
                            __FILE__, __LINE__);
        }
        return false;
    }
    
    // validate force against user constrained range
    double vRangeAbs = fabs(vRange);
    if (fabs(vForce) - vRangeAbs > PMVIX_FORCEV_LSB) 
    {
        
        if (vForceM1D == UTL_VOID)
        {
            std::stringstream s;
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Force voltage value out of constrained range";
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            s.str().c_str(),
                            *propMgr->GetCurrentPins(), NO_SITES,
                            propMgr->GetPropertyName(VI_PR_VFORCE), FloatS(vForce), 
                            propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(vRange),
                            "Min constraint", FloatS(-vRangeAbs),
                            "Max constraint", FloatS(vRangeAbs),
                            __FILE__, __LINE__);
        }
        else
        {
            std::stringstream s;
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Force voltage value out of constrained range";
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            s.str().c_str(),
                            *propMgr->GetCurrentPins(), NO_SITES,
                            propMgr->GetPropertyName(VI_PR_VFORCE), vForceM1D, 
                            propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), vRangeM1D,
                            "Min constraint", FloatS(-vRangeAbs),
                            "Max constraint", FloatS(vRangeAbs),
                            __FILE__, __LINE__);
        }
        return false;
    }
    return true;
}

bool VIS72_VI_FORCEV_SETUP::ValidateVForceAgainstVRange(
    const utl_IPinML& pins,
    const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
    if (st.Vrange.GetDataConfig() == SV_SCALAR_S &&
        st.Vforce.GetDataConfig() == SV_SCALAR_S)
    {
        double vRange(st.Vrange.GetScalarValue());
        double const vForce(st.Vforce.GetScalarValue());
        if (!ValidateVForceAgainstVRange(pins, vForce, vRange))
            return false;
    }
    else
    {
        // The range/force values are not single valued, we have to iterate:
        utl_IPinMLIter pinItr;
        utl_IRFloatM1DIter vfiter(st.Vforce, pinItr), vriter(st.Vrange, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        {
            double vRange(*vriter);
            double const vForce(*vfiter);
            if (!ValidateVForceAgainstVRange(pins, vForce, vRange, st.Vforce, st.Vrange))
                return false;
        }
    }
    return true;
}//validateVForceAgainstVRange(const utl_IPinML& pins, ...


bool  VIS72_VI_FORCEV_SETUP::ValidateIClamps(const utl_IPinML& pins, const double iClampMin, double iClampMax) const
{
    if ((iClampMax - iClampMin) < VIS72::VI::MIN_ICLAMP_DIFF)
    {
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range.";
        UTL_ReportError(
                        UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        s.str().c_str(),
                        *propMgr->GetCurrentPins(),
                        NO_SITES, // no sites
                        propMgr->GetPropertyName((int)VI_PR_ICLAMP_MIN),
                        FloatS(iClampMin),
                        propMgr->GetPropertyName((int)VI_PR_ICLAMP_MAX),
                        FloatS(iClampMax),
                        "Min constraint",
                        FloatS(VIS72::VI::MIN_ICLAMP_DIFF),
                        __FILE__,
                        __LINE__);
        return false;
    }
    return true;
}

bool VIS72_VI_FORCEV_SETUP::ValidateIClamps(
  const utl_IPinML& pins,
  const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
    // Let's say we have interdependent clamps. First check if they are single-valued for improved performance:
    if (st.Iclampmin.GetDataConfig() == SV_SCALAR_S &&
        st.Iclampmax.GetDataConfig() == SV_SCALAR_S)
    {
        double iClampMax(st.Iclampmax.GetScalarValue());
        double iClampMin(st.Iclampmin.GetScalarValue());
        if (!ValidateIClamps(pins, iClampMin,iClampMax)) {
            return false;
        }// !ValidateIClamps(iClampMin,iClampMax)
    }//if (st->Iclampmin.GetDataConfig()
    else
    {   // The clamps are not single valued, we have to iterate:
        utl_IPinMLIter pinItr;
        utl_IRFloatM1DIter maxiter(st.Iclampmax, pinItr), miniter (st.Iclampmin, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        {
            double iClampMax(*maxiter);
            double iClampMin(*miniter);
            if (!ValidateIClamps(pins, iClampMin,iClampMax)) {
                return false; 
            } // !ValidateIClamps(iClampMin,iClampMax)
        }//for (pinItr
    }//else

    return true;
}//validateIClamps(const utl_IPinML& pins, ...

bool VIS72_VI_FORCEV_SETUP::CheckValues(
        int instance, 
        double vforce,
        double user_vrange,
        int& fmode, 
        double& vrange, 
        double& irange)
{
    int curr_fmode = PrForceMode->GetCache(instance);
    double curr_measIRange = PrMeasureIRange->GetCache(instance);
    double curr_vforce = PrVForce->GetCache(instance);
    int curr_numSlaves = PrNumSlaves->GetCache(instance);
    double minRange;
    
    VIS72_VI_SUPPORT::PromoteForceRange(VI_FORCE_V, user_vrange, vrange, minRange, 1);
    fmode = VIS72_VI_SUPPORT::GetForceMode(vrange);

    if((VIS72_VI_FV2 <= curr_fmode) && (VIS72_VI_FI0 > curr_fmode) && (VIS72_VI_FV2 == fmode))
    {
        // if the new mode is FV2 and the old mode is FV2 or higher FVmode, do not change the mode
        // if new mode is FV the measure mode determines the current setting
        fmode = curr_fmode;
        irange = curr_measIRange;
    }
    else
    {
        switch (fmode)
        {
            case VIS72_VI_FV0:
                irange = VIS72::VI::MAX_I_FV0 * (1+curr_numSlaves);
                break;
            case VIS72_VI_FV1:
                irange = VIS72::VI::MAX_I_FV1 * (1+curr_numSlaves);
                break;
            case VIS72_VI_FV2:
                irange = VIS72::VI::MAX_I_FV2 * (1+curr_numSlaves);
                break;
            case VIS72_VI_FV3:
                // unreachable: GetForceMode would never return VIS72_VI_FV3
                irange = VIS72::VI::MAX_I_FV3;
                break;
            case VIS72_VI_FV4:
                // unreachable: GetForceMode would never return VIS72_VI_FV4
                irange = VIS72::VI::MAX_I_FV4;
                break;
            case VIS72_VI_FV5:
                // unreachable: GetForceMode would never return VIS72_VI_FV5
                irange = VIS72::VI::MAX_I_FV5;
                break;
            case VIS72_VI_FV6:
                // unreachable: GetForceMode would never return VIS72_VI_FV6
                irange = VIS72::VI::MAX_I_FV6;
                break;
            default:
                // unreachable: GetForceMode would never return other modes 
                irange = VIS72::VI::MAX_I_FV2 * (1+curr_numSlaves);
                break;
        }
    }
    
    return true;
}


bool VIS72_VI_FORCEV_SETUP::SetForceVWithRangeInternal(UTL_SERIALIZER_PHX_ITER& iter, bool newClampValuesValid, bool isSeqRecording , double& settlingTime)
{
    const bool isSim(VIS72_VI_SUPPORT::IsSim());

    // Get values from the serializer iterator. The New values are the input
    // parameters and the Old values are the previous settings from the
    // property cache.
    double  vForceNew           = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE);
    double  vForceOld           = iter.GetOldDoubleValue(CRITERIA_ID_FORCE_VALUE_CACHE);
    double  vRangeNew           = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_RANGE);
    double  vRangeOld           = iter.GetOldDoubleValue(CRITERIA_ID_FORCE_RANGE_CACHE);
    int     forceModeNew        = iter.GetNewIntValue(CRITERIA_ID_FORCE_MODE);
    int     forceModeOld        = iter.GetOldIntValue(CRITERIA_ID_FORCE_MODE_CACHE);
    int     forceTypeNew        = iter.GetNewIntValue(CRITERIA_ID_FORCE_TYPE);
    int     forceTypeOld        = iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE_CACHE);
    int     connectModeOld      = iter.GetOldIntValue(CRITERIA_ID_HS_CONNECT_MODE_CACHE);
    int     connectPathOld      = iter.GetOldIntValue(CRITERIA_ID_CONNECT_PATH_CACHE);
    int     gateStateOld        = iter.GetOldIntValue(CRITERIA_ID_GATE_STATE_CACHE);
    double  iClampMinOld        = iter.GetOldDoubleValue(CRITERIA_ID_CLAMP_MIN_CACHE);
    double  iClampMaxOld        = iter.GetOldDoubleValue(CRITERIA_ID_CLAMP_MAX_CACHE);
    double  iClampMinNew        = iClampMinOld;
    double  iClampMaxNew        = iClampMaxOld;
    if (newClampValuesValid)
    {
        // Only if they are input for the serializer
        iClampMinNew            = iter.GetNewDoubleValue(CRITERIA_ID_CLAMP_MIN);
        iClampMaxNew            = iter.GetNewDoubleValue(CRITERIA_ID_CLAMP_MAX);
    }
    int     numSlavesOld        = iter.GetOldIntValue(CRITERIA_ID_NUM_SLAVES_CACHE);
    int     compensationTypeOld = iter.GetOldIntValue(CRITERIA_ID_COMPENSATION_TYPE_CACHE);
    double  compensationCLoadOld= iter.GetOldDoubleValue(CRITERIA_ID_COMPENSATION_CLOAD_CACHE);
    int     tmu_mmode           = iter.GetOldIntValue(CRITERIA_ID_TMU_MMODE_CACHE);
    double  measureIRangeNew    = iter.GetNewDoubleValue(CRITERIA_ID_MEASURE_IRANGE);
    double  measureIRangeOld    = iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_IRANGE_CACHE);

#ifdef PMVI_DEBUG
std::cout<<" iter.GetResource()="<<iter.GetResource()<<std::endl;
if (forceModeNew != forceModeOld) std::cout<<"  "<<CRITERIA_ID_FORCE_MODE<<" forceMode New="<<forceModeNew<<"  Old="<<forceModeOld<<std::endl;
int forceModeCacheNew = iter.GetNewIntValue(CRITERIA_ID_FORCE_MODE_CACHE);
int forceModeCacheOld = iter.GetOldIntValue(CRITERIA_ID_FORCE_MODE_CACHE);
if (forceModeCacheNew != forceModeCacheOld) std::cout<<"  "<<CRITERIA_ID_FORCE_MODE_CACHE<<" forceModeCache New="<<forceModeCacheNew<<"  Old="<<forceModeCacheOld<<std::endl;
int numSlavesNew = iter.GetNewIntValue(CRITERIA_ID_NUM_SLAVES);
if (numSlavesNew != numSlavesOld) std::cout<<"  "<<CRITERIA_ID_NUM_SLAVES<<" numSlaves New="<<numSlavesNew<<"  Old="<<numSlavesOld<<std::endl;
if (iClampMinNew != iClampMinOld) std::cout<<"  "<<CRITERIA_ID_CLAMP_MIN<<" iClampMin New="<<iClampMinNew<<"  Old="<<iClampMinOld<<std::endl;
if (iClampMaxNew != iClampMaxOld) std::cout<<"  "<<CRITERIA_ID_CLAMP_MAX<<" iClampMax New="<<iClampMaxNew<<"  Old="<<iClampMaxOld<<std::endl;
if (measureIRangeNew != measureIRangeOld) std::cout<<"  "<<CRITERIA_ID_MEASURE_IRANGE<<" measureIRange New="<<(measureIRangeNew*1e3)<<"mA  Old="<<(measureIRangeOld*1e3)<<"mA"<<std::endl;
if (vForceNew != vForceOld) std::cout<<"  "<<CRITERIA_ID_FORCE_VALUE<<" vForce New="<<vForceNew<<"  Old="<<vForceOld<<std::endl;
if (vRangeNew != vRangeOld) std::cout<<"  "<<CRITERIA_ID_FORCE_RANGE<<" vRange New="<<vRangeNew<<"  Old="<<vRangeOld<<std::endl;
int gateStateNew = iter.GetNewIntValue(CRITERIA_ID_GATE_STATE);
if (gateStateNew != gateStateOld) std::cout<<"  "<<CRITERIA_ID_GATE_STATE<<" gateState New="<<gateStateNew<<"  Old="<<gateStateOld<<std::endl;
int connectPathNew = iter.GetNewIntValue(CRITERIA_ID_CONNECT_PATH);
if (connectPathNew != connectPathOld) std::cout<<"  "<<CRITERIA_ID_CONNECT_PATH<<" connectPath New="<<connectPathNew<<"  Old="<<connectPathOld<<std::endl;
int connectModeNew = iter.GetNewIntValue(CRITERIA_ID_HS_CONNECT_MODE);
if (connectModeNew != connectModeOld) std::cout<<"  "<<CRITERIA_ID_HS_CONNECT_MODE<<" connectMode New="<<connectModeNew<<"  Old="<<connectModeOld<<std::endl;
if (forceTypeNew != forceTypeOld) std::cout<<"  "<<CRITERIA_ID_FORCE_TYPE<<" forceType New="<<forceTypeNew<<"  Old="<<forceTypeOld<<std::endl;
double compCLoadNew= iter.GetNewDoubleValue(CRITERIA_ID_COMPENSATION_CLOAD);
if (compCLoadNew != compensationCLoadOld) std::cout<<"  "<<CRITERIA_ID_COMPENSATION_CLOAD<<" compCLoad New="<<compCLoadNew<<"  Old="<<compensationCLoadOld<<std::endl;
int compTypeNew = iter.GetNewIntValue(CRITERIA_ID_COMPENSATION_TYPE);
if (compTypeNew != compensationTypeOld) std::cout<<"  "<<CRITERIA_ID_COMPENSATION_TYPE<<" compType New="<<compTypeNew<<"  Old="<<compensationTypeOld<<std::endl;
int tmu_mmodeNew= iter.GetNewIntValue(CRITERIA_ID_TMU_MMODE);
if (tmu_mmodeNew != tmu_mmode) std::cout<<"  "<<CRITERIA_ID_TMU_MMODE<<" tmu_mmode New="<<tmu_mmodeNew<<"  Old="<<tmu_mmode<<std::endl;
#endif

    bool         useGangNew((measureIRangeNew>MAX_I_FV2) && (numSlavesOld>0));
    bool         useGangOld((measureIRangeOld>MAX_I_FV2) && (numSlavesOld>0));
    unsigned int numSlavesClamp(useGangNew ? numSlavesOld : 0);

    LTXC::Core::Register& HWregister    = iter.GetRegister();  // Get a Register with the HWContext and Resource factored in

    if((connectModeOld == VI_MODE_VM) && (vForceNew != 0.0))
    {
        std::stringstream s;
        const utl_IPinML pin(iter.GetIPinML());
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pin) << ": Cannot force non-zero voltage if connect mode is in measured voltage (PMVI_VI/FORCEV_SETUP)";
        UTL_ReportError(
                        UTL_ERR_INVALID_CONTEXT,
                        s.str().c_str(),
                        *propMgr->GetCurrentPins(),
                        NO_SITES,
                        VIConnectModeS((VI_CONNECT_MODE)connectModeOld),
                        __FILE__,
                        __LINE__);
        return false;
    }

    if((connectPathOld != VI_DISCONNECTED) && (forceTypeOld != VI_FORCE_V))
    {
        // This means currently connected and ForceI(PCL), so not allowed to switch to forceV(DPS)
        std::stringstream s;
        const utl_IPinML pin(iter.GetIPinML());
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pin) << ": Cannot switch from ForceI to ForceV while connected (PMVI_VI/FORCEV_SETUP). If using VI.Force(with ForceControl of VI_FORCE_APPLY) to switch ForceType to VI_FORCE_V, it should be preceded by an explicit call of VI.Force() API with ForceControl of UTL_VOID with new ForceType while in Gate Off/Disconnect state.";
        UTL_ReportError(
                        UTL_ERR_INVALID_CONTEXT,
                        s.str().c_str(),
                        *propMgr->GetCurrentPins(),
                        NO_SITES,
                        VIConnectPathS((VI_CONNECT_PATH)connectPathOld),
                        __FILE__,
                        __LINE__);
        return false;
    }

    if((!useGangOld)&&(useGangNew))
    {
        if (((gateStateOld == VI_GATE_ON) || (gateStateOld == VI_GATE_OFF_LOZ)) &&
            (connectPathOld == VI_TO_DUT) &&
            ((connectModeOld == VI_MODE_LOCAL) || (connectModeOld == VI_MODE_REMOTE)))
        {
            HWregister.write(AD5560_DPS_REG2, AD5560_DPS_REG2_SLAVE_MASTER_MI | AD5560_DPS_REG2_SLAVE_WE);
            std::map<int, LTXC::Core::Resource> rsrcMap;
            for(LTXC::Core::RsrcItemIter rsrciter(iter.GetResource()); !rsrciter.atEnd(); ++rsrciter)
            {
                int resourceNum = rsrciter.getRsrcId().getMask().first();
                for (int i=0; i<numSlavesOld+1; i++)
                {
                    rsrcMap[i] |= LTXC::Core::Resource(LTXC::Core::ResourceManager::Reference().getResourceId(resourceNum + i));
                }
            }
            //enable slaves again
            for (int i=1; i<(numSlavesOld+1); i++)
            {
                HWregister.setResource(rsrcMap[i]);
                HWregister.write(AD5560_DPS_REG2, AD5560_DPS_REG2_SLAVE_WE | AD5560_DPS_REG2_SLAVE_SLAVE_FI);
                HWregister.write(AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);  //AD5560_SW_INH:1)
                VIS72_VI_SUPPORT::WaitForReady(iter.GetIPinML());
            }
            HWregister.setResource(rsrcMap[0]);//select masters again
        }
    }

    VIS72_VI_SUPPORT::getFvSettlingTime(vForceOld, vForceNew, (VIS72_VI_FORCE_MODE)forceModeNew, compensationCLoadOld, (VI_COMPENSATION_TYPE)compensationTypeOld, settlingTime);

    //When switching from FORCEI to FORCEV disable PCL
    if (forceTypeNew != forceTypeOld)
    {
        // In case of forceType change write new range also to slave modules
        if (numSlavesOld > 0)
        {
            HWregister.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));  // Selects bus of primary and slave.
        }
        
        unsigned int regPclConnect(VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_DISABLE);
        HWregister.write (PCL_CONNECT, PCL_CONNECT_PCL_MODE_WE | regPclConnect);
        
        //restore to only masters
        if (numSlavesOld > 0)
        {
            HWregister.setResource(iter.GetResource());
        }
    }
    
    //When changing the forceMode set compensation again (to masters only))
    if ((forceModeNew != forceModeOld) || ((!useGangOld) && (useGangNew)))
    {
        VIS72_VI_SUPPORT::COMP_REG_CONTENT_STRUCT regs;
        VIS72_VI_SUPPORT::DetermineCompRegisterSettings (forceModeNew, numSlavesOld, compensationTypeOld, compensationCLoadOld, regs);
        if(0 != regs.regAD5560_COMP_REG1)
        {
            HWregister.write (AD5560_COMP_REG1, regs.regAD5560_COMP_REG1);
        }
        if(0 != regs.regAD5560_COMP_REG2)
        {
            HWregister.write (AD5560_COMP_REG2, regs.regAD5560_COMP_REG2);
        }
        if(0 != regs.regAD5560_DPS_REG2)
        {
            HWregister.write (AD5560_DPS_REG2, regs.regAD5560_DPS_REG2);
        }
    }
    
    if ((vRangeNew != vRangeOld) ||
        (iClampMinNew != iClampMinOld) ||
        (iClampMaxNew != iClampMaxOld) ||
        (forceModeNew != forceModeOld))
    {
        unsigned int iClampMinRegVal, iClampMaxRegVal, regValDpsReg1;
        VIS72_VI_SUPPORT::CalculateClamps(iClampMinNew, iClampMaxNew, numSlavesClamp, forceModeNew, iClampMinRegVal, iClampMaxRegVal);

        switch(forceModeNew)
        {
        case VIS72_VI_FV0:
            regValDpsReg1 = AD5560_DPS_REG1_I_1A;
            break;
        case VIS72_VI_FV1:
            regValDpsReg1 = AD5560_DPS_REG1_I_500MA;
            break;
        case VIS72_VI_FV2:
            regValDpsReg1 = AD5560_DPS_REG1_I_25MA;
            break;
        case VIS72_VI_FV3:
            regValDpsReg1 = AD5560_DPS_REG1_I_2_5MA;
            break;
        case VIS72_VI_FV4:
            regValDpsReg1 = AD5560_DPS_REG1_I_250UA;
            break;
        case VIS72_VI_FV5:
            regValDpsReg1 = AD5560_DPS_REG1_I_25UA;
            break;
        case VIS72_VI_FV6:
            regValDpsReg1 = AD5560_DPS_REG1_I_5UA;
            break;
        default:
            // unreachable: no other forcemodes would be
            // most safe setting for all other cases
            regValDpsReg1 = AD5560_DPS_REG1_I_25MA;
        }

        /* Special order to prevent unnecessary power overloads
         * If Voltage range increase
         *   Write IRange to Master+Slaves
         *   Write IClamp to Master
         *   Write IRange to Master+Slaves
         * If Voltage range decrease
         *   Write IClamp to Master
         *   Write IRange to Master+Slaves
         * IRange should be written latest to update power consumption for slave blocks
         */
        if (vRangeNew > vRangeOld)
        {
            // In case of Range change write new range also to slave modules
            if (numSlavesOld > 0)
            {
                HWregister.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));  // Selects bus of primary and slave.
            }
            // Force the TMU comparator to current to ensure a clean range change
            HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_CMP_I | AD5560_DPS_REG1_CMP_WE );
            HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | regValDpsReg1);
            if(TMU_MEASURE_VOLTAGE == tmu_mmode)
            {   // restore the TMU measure mode if needed
                HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_CMP_V | AD5560_DPS_REG1_CMP_WE );
            }
        }

        //restore to only masters
        HWregister.setResource(iter.GetResource());

        HWregister.write (AD5560_CLL_DAC_X1, iClampMinRegVal);
        HWregister.write (AD5560_CLH_DAC_X1, iClampMaxRegVal);
        
        // Write I range again.
        if (numSlavesOld > 0)
        {
            HWregister.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));  // Selects bus of primary and slave.
        }
        // Force the TMU comparator to current to ensure a clean range change
        HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_CMP_I | AD5560_DPS_REG1_CMP_WE );
        HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | regValDpsReg1);
        if(TMU_MEASURE_VOLTAGE == tmu_mmode)
        {   // restore the TMU measure mode if needed
            HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_CMP_V | AD5560_DPS_REG1_CMP_WE );
        }
        
        //restore to only masters
        HWregister.setResource(iter.GetResource());
    }
    else
    {
        // to avoid power overload alarms caused by sites that haven't had their values updated yet, always write the iclamp value!
        unsigned int iClampMinRegVal, iClampMaxRegVal;
        VIS72_VI_SUPPORT::CalculateClamps(iClampMinNew, iClampMaxNew, numSlavesClamp, forceModeNew, iClampMinRegVal, iClampMaxRegVal);
        HWregister.write (AD5560_CLL_DAC_X1, iClampMinRegVal);
        HWregister.write (AD5560_CLH_DAC_X1, iClampMaxRegVal);            
    }

    // write the actual FV DAC value
    unsigned int dacValue(VIS72_VI_SUPPORT::FORCEV2HEX(vForceNew));
    HWregister.write (AD5560_FIN_DAC_X1, dacValue);
    
    if(!isSeqRecording && !isSim && (settlingTime > 0.0))
    {
        LTXC::Core::HWContext::getCurrentThreadHWContext().usDelay() |= HWregister.getTag((int)(settlingTime *1e6)).get();
    }
    return true;
}



void VIS72_VI_FORCEV_SETUP::SetForceVWithRange(
    const utl_IPinML& pins,
    const UTL_VI_FORCEV_SETUP_STRUCT& st)
{
    bool isRedundant(true);
    
    const bool isSeqRecording(UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording());
    const bool isSim(VIS72_VI_SUPPORT::IsSim());
    double settlingTime(0.0);
    
    /* The new clamp values in the serializer are only valid if they are input for the serializer
     * So administrate if these may be used.
     */
    const bool newClampValuesValid(st.Task == UTL_VI_FORCEV_WITH_CLAMPS_TASK); 

    // Convert the user range to an actual one, because that's what's in the cache:
    // Need to ensure the result is a scalar SV when the values are the same.
    // get the range of the first pin and use it as the initial value for the SVs (test time and PTE improvement)
    utl_IPinMLIter piter = pins.Begin();
    if(piter.End()) 
    { 
        // No valid pins? Nothing to do
        return; 
    }
    
    // vars needed to check the first pin
    utl_IRFloatM1DIter  user_range_iter(st.Vrange, piter);
    utl_IRFloatM1DIter  vforce_iter(st.Vforce, piter);
    double  first_range, first_measureIRange;
    int     first_fmode;
    
    // check the first pin
    if(!CheckValues(
            piter->GetInstance(), 
            *vforce_iter, 
            *user_range_iter, 
            first_fmode, 
            first_range, 
            first_measureIRange))
    {
        // unreachable: CheckValues always return true
        return;
    }
    
    // create SV's initialized to the values of the first pin
    FloatM1D instr_rangeM1D(pins.GetNumPins(), first_range);
    VIS72_VIForceModeM1D force_modeM1D(pins.GetNumPins(), static_cast<VIS72_VI_FORCE_MODE>(first_fmode));
    FloatM1D measureIRangeM1D(pins.GetNumPins(), first_measureIRange);
    
    utl_IRWFloatM1DIter instr_range_iter    (instr_rangeM1D, piter);
    utl_IRWEnumM1DIter  force_mode_iter     (force_modeM1D, piter);
    utl_IRWFloatM1DIter meas_irange_iter    (measureIRangeM1D, piter);
  
    //need to serialize though all the pins
    //in order to figure out the proper force modes
    // We already seen the first pin, so start at the second pin
    for (++piter; !piter.End(); ++piter)
    {
        double  vrange, irange;
        int     fmode;
        
        if(!CheckValues(
                piter->GetInstance(), 
                *vforce_iter, 
                *user_range_iter, 
                fmode, 
                vrange, 
                irange))
        {
            // unreachable: CheckValues always return true
            return;
        }
        
        // only update the SVs when we are different from the initial value
        if(first_range != vrange)
        {
            *instr_range_iter = vrange;
        }
        if(first_fmode != fmode)
        {
            *force_mode_iter = static_cast<VIS72_VI_FORCE_MODE>(fmode);
        }
        if(first_measureIRange != irange)
        {
            *meas_irange_iter = irange;
        }
    }

    // this section could be skipped if we could check redundancy in the above loop
    // need instance based cache dirty check to do that
    {
        // Create the serializer object by giving it a reference to the criteria
        // and hand it the user M1D values:
        UTL_SERIALIZER serializer (pins, CriteriaForceV);

        serializer.SetDouble(CRITERIA_ID_FORCE_VALUE, st.Vforce);
        serializer.SetDouble(CRITERIA_ID_FORCE_RANGE, instr_rangeM1D);
        serializer.SetInt(CRITERIA_ID_FORCE_MODE, force_modeM1D);
        serializer.SetDouble(CRITERIA_ID_MEASURE_IRANGE, measureIRangeM1D);

        if (newClampValuesValid) 
        {
            serializer.SetDouble(CRITERIA_ID_CLAMP_MIN, st.Iclampmin);
            serializer.SetDouble(CRITERIA_ID_CLAMP_MAX, st.Iclampmax);
        }

        UTL_SERIALIZER_PHX_ITER iter(serializer);
        for (iter.Begin(); !iter.End(); ++iter)
        {
            // properties not redundant
            isRedundant = false;

            if (!VIS72_VI_FORCEV_SETUP::SetForceVWithRangeInternal(iter, newClampValuesValid, isSeqRecording, settlingTime))
                return;
        }

        if(!isRedundant)
        {
            //Check power overload
            VIS72_VI_SUPPORT::CheckPowerOverload(pins, "SetForceV");

            // Set settle delay in the delay manager only if we are recording
            if(isSeqRecording && (settlingTime > 0.0))
            {
                delayMgr->QueueSystemDelay(settlingTime);
            }
        }
    }
}

void VIS72_VI_FORCEV_SETUP::SetIClamps(
    const utl_IPinML& pins,
    const UTL_VI_FORCEV_SETUP_STRUCT& st)
{
    bool isRedundant(true);
    
    UTL_SERIALIZER serializer (pins, CriteriaIClamp);
    serializer.SetDouble(CRITERIA_ID_CLAMP_MIN, st.Iclampmin);
    serializer.SetDouble(CRITERIA_ID_CLAMP_MAX, st.Iclampmax);

    UTL_SERIALIZER_PHX_ITER iter(serializer);
    for (iter.Begin(); !iter.End(); ++iter)
    {
        // Get values from the serializer iterator. The New values are the input
        // parameters and the Old values are the previous settings from the
        // property cache.
        int     forceModeOld        = iter.GetOldIntValue(CRITERIA_ID_FORCE_MODE);
        double  iClampMinNew        = iter.GetNewDoubleValue(CRITERIA_ID_CLAMP_MIN);
        double  iClampMaxNew        = iter.GetNewDoubleValue(CRITERIA_ID_CLAMP_MAX);
        int     numSlavesOld        = iter.GetOldIntValue(CRITERIA_ID_NUM_SLAVES_CACHE);
        double  measureIRangeOld    = iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_IRANGE);
        
        isRedundant = false;

        bool         useGang((measureIRangeOld>MAX_I_FV2) && (numSlavesOld>0));
        unsigned int numSlavesClamp(useGang ? numSlavesOld : 0);

        LTXC::Core::Register& HWregister    = iter.GetRegister();  // Get a Register with the HWContext and Resource factored in

        unsigned int iClampMinRegVal, iClampMaxRegVal;
        VIS72_VI_SUPPORT::CalculateClamps(iClampMinNew, iClampMaxNew, numSlavesClamp, forceModeOld, iClampMinRegVal, iClampMaxRegVal);

        HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_CLEN_WE | AD5560_DPS_REG1_CLEN);
        HWregister.write (AD5560_CLL_DAC_X1, iClampMinRegVal);
        HWregister.write (AD5560_CLH_DAC_X1, iClampMaxRegVal);
    }

    if(!isRedundant)
    {
        // From the AD5560 data sheet, settling Delay for Current Clamps is 20us (typical) or 100us (max).
        if (!UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) {
            // If not in sequencer recording, need to wait for a minimum delay (20us) and
            // post the rest delay (80us) in case user disable the posted delay.
            LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
            // wait typical delay (20us) that cannot be disable by user
            hwc.usDelay().wait(hwc.getRegister().getTag(20).get());
            // post the rest delay (80us) that may be disable by user
            hwc.usDelay() |= (hwc.getRegister().getTag(80).get());
        } else {
            // Post queue delay (100us) if in the sequencer recording
            delayMgr->QueueSystemDelay(100e-6);
        }

        //Check power overload
        VIS72_VI_SUPPORT::CheckPowerOverload(pins, "SetIClamps");


    }
}

VIS72_VI_FORCEI_SETUP::VIS72_VI_FORCEI_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin )
    : UTL_PROPERTY_STRUCT_PINML((int)propertyId, usageFlags),
        CriteriaForceI(true),
        m_pAdmin(pAdmin),        //pointer to admin
        PrForceType(nullptr),
        PrGateState(nullptr),
        PrConnectPath(nullptr),
        PrHSConnectMode(nullptr),
        PrForceMode(nullptr),
        PrNumSlaves(nullptr),
        PrMeasureIRange(nullptr),
        PrIForce(nullptr),
        PrIForceRange(nullptr)
{}

void VIS72_VI_FORCEI_SETUP::setPropertiesAndCriteria(UTL_PROPERTY* prForceType,
                                                     UTL_PROPERTY* prGateState,
                                                     UTL_PROPERTY* prConnectPath,
                                                     UTL_PROPERTY* prHSConnectMode,
                                                     VIS72_VI_PR_FORCE_MODE* prForceMode,
                                                     VIS72_VI_PR_NUM_SLAVES* prNumSlaves,
                                                     VIS72_VI_MEASURE_IRANGE* prMeasureIRange,
                                                     VIS72_VI_IFORCE* prIForce,
                                                     VIS72_VI_IFORCE_RANGE* prIForceRange)
{
    PrForceType = prForceType;
    PrGateState = prGateState;
    PrConnectPath = prConnectPath;
    PrHSConnectMode = prHSConnectMode;
    PrForceMode = prForceMode;
    PrNumSlaves = prNumSlaves;
    PrMeasureIRange = prMeasureIRange;
    PrIForce = prIForce;
    PrIForceRange = prIForceRange;

    initCriteria();
}

void VIS72_VI_FORCEI_SETUP::initCriteria()
{
    CriteriaForceI.AddInt    ((int)CRITERIA_ID_FORCE_TYPE,          UTL_CRITERION_CONSTANT, PrForceType, (int)VI_FORCE_I);
    CriteriaForceI.AddDouble ((int)CRITERIA_ID_FORCE_VALUE,         UTL_CRITERION_SCALAR,   PrIForce);
    CriteriaForceI.AddDouble ((int)CRITERIA_ID_FORCE_RANGE,         UTL_CRITERION_SCALAR,   PrIForceRange);
    CriteriaForceI.AddDouble ((int)CRITERIA_ID_FORCE_RANGE_CACHE,   UTL_CRITERION_SCALAR,   PrIForceRange);
    CriteriaForceI.AddInt    ((int)CRITERIA_ID_GATE_STATE,          UTL_CRITERION_SCALAR,   PrGateState);
    CriteriaForceI.AddInt    ((int)CRITERIA_ID_CONNECT_PATH,        UTL_CRITERION_SCALAR,   PrConnectPath);
    CriteriaForceI.AddInt    ((int)CRITERIA_ID_HS_CONNECT_MODE,     UTL_CRITERION_SCALAR,   PrHSConnectMode);
    CriteriaForceI.AddInt    ((int)CRITERIA_ID_FORCE_MODE,          UTL_CRITERION_SCALAR,   PrForceMode);
    CriteriaForceI.AddInt    ((int)CRITERIA_ID_FORCE_MODE_CACHE,    UTL_CRITERION_SCALAR,   PrForceMode);
    CriteriaForceI.AddInt    ((int)CRITERIA_ID_NUM_SLAVES,          UTL_CRITERION_SCALAR,   PrNumSlaves);
}

VIS72_VI_ADMIN* VIS72_VI_FORCEI_SETUP::GetAdmin()
{
    return m_pAdmin;
}

bool VIS72_VI_FORCEI_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;

    switch ( st.Task )
    {
        case UTL_VI_FORCEI_TASK:
	//tmankuly
            //if (!propMgr->ValidateProperty((int)VI_PR_IFORCE, pins, st.Iforce))
            //{
            //    return false;
            //}
	   
	if (!PrIForce->Validate(pins, st.Iforce))
		return false;
		
	if (!PrIForceRange->Validate(pins, st.Irange))
    {
        // unreachable: caught by PrIForce->Validate, st.Irange is equal to st.Iforce
		return false;
    }
		
            break;
	    
        case UTL_VI_FORCEI_WITH_RANGE_TASK:
        case UTL_VI_FORCEV_WITH_CLAMPS_TASK: /* Silent support VClamp so tread as without vlamps */
	//tmankuly
            //if (!propMgr->ValidateProperty((int)VI_PR_IFORCE, pins, st.Iforce) ||
            //    !propMgr->ValidateProperty((int)VI_PR_IFORCE_RANGE, pins, st.Irange))
            //{
            //    return false;
            //}

            if ( (!PrIForce->Validate(pins, st.Iforce)) || (!PrIForceRange->Validate(pins, st.Irange)) )
            {
                return false;
            }
	    
            if (!ValidateIForceAgainstIRange(pins, st))
            {
                return false;
            }
            break;
        case UTL_VI_SET_VCLAMPS_TASK:
            /* silent support VClamps so do not check*/
            break;
        case UTL_VI_FORCEI_NUM:
        default:
            // unreachable: no other tasks would be
            std::stringstream s;
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported API (PMVI_VI/FORCEI_SETUP)";
            UTL_ReportError(
              UTL_ERR_INVALID_PARAMETER,
              s.str().c_str(),
              *propMgr->GetCurrentPins(),
              NO_SITES,
              UTL_VOID,
              __FILE__,
              __LINE__);
            return false;
    }
    return true;
}

void VIS72_VI_FORCEI_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;
    if (!GetAdmin()->Gang()->CheckSlaves(pins))
    {
        return;
    }

    switch ( st.Task )
    {
        case UTL_VI_FORCEI_TASK:
        case UTL_VI_FORCEI_WITH_RANGE_TASK:
        case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
            SetForceIWithRange(pins, st );
            break;
        case UTL_VI_SET_VCLAMPS_TASK:
        case UTL_VI_FORCEI_NUM:
        default:
            break;
    }
}

bool VIS72_VI_FORCEI_SETUP::ValidateIForceAgainstIRange(const utl_PinSRec& pin, double iForce, double iRange, const FloatM1D& iForceM1D, const FloatM1D& iRangeM1D) const
{
    double actualRangeMax(iRange);
    double actualRangeMin(iRange);
    int numSlaves = PrNumSlaves->GetCache(pin.GetInstance());
    
    if (!VIS72_VI_SUPPORT::PromoteForceRange(VI_FORCE_I, iRange, actualRangeMax, actualRangeMin, numSlaves+1))
        return false; // method issues error message for invalid current range
    
    if ((iForce > actualRangeMax) || (iForce < actualRangeMin))
    {
        if (iForceM1D == UTL_VOID)
        {
            std::stringstream s;
            const utl_HWAttr hwAttr(pin.GetHardwareType());
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": Force current value out of range";
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            s.str().c_str(),
                            pin,
                            propMgr->GetPropertyName(VI_PR_IFORCE), FloatS(iForce),
                            propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(iRange),
                            "Min constraint", FloatS(actualRangeMin),
                            "Max constraint", FloatS(actualRangeMax),
                            __FILE__,
                            __LINE__);
        }
        else
        {
            std::stringstream s;
            const utl_HWAttr hwAttr(pin.GetHardwareType());
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": Force current value out of range";
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            s.str().c_str(),
                            pin,
                            propMgr->GetPropertyName(VI_PR_IFORCE), iForceM1D,
                            propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), iRangeM1D,
                            "Min constraint", FloatS(actualRangeMin),
                            "Max constraint", FloatS(actualRangeMax),
                            __FILE__,
                            __LINE__);
        }
        return false;
    }
    
    // validate force against user constrained range
    double iRangeAbs = fabs(iRange);
    if (fabs(iForce) - iRangeAbs > PMVIX_FORCEI_LSB) 
    { 
        if (iForceM1D == UTL_VOID)
        {
            std::stringstream s;
            const utl_HWAttr hwAttr(pin.GetHardwareType());
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": Force current value out of constrained range";
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            s.str().c_str(),
                            pin,
                            propMgr->GetPropertyName(VI_PR_IFORCE), FloatS(iForce),
                            propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(iRange),
                            "Min constraint", FloatS(-iRangeAbs),
                            "Max constraint", FloatS(iRangeAbs),
                            __FILE__,
                            __LINE__);
        }
        else
        {
            std::stringstream s;
            const utl_HWAttr hwAttr(pin.GetHardwareType());
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": Force current value out of constrained range";
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            s.str().c_str(),
                            pin,
                            propMgr->GetPropertyName(VI_PR_IFORCE), iForceM1D,
                            propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), iRangeM1D,
                            "Min constraint", FloatS(-iRangeAbs),
                            "Max constraint", FloatS(iRangeAbs),
                            __FILE__,
                            __LINE__);
        }
        return false;
    }
    return true;
}

bool VIS72_VI_FORCEI_SETUP::ValidateIForceAgainstIRange(
    const utl_IPinML& pins,
    const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
    /* Because the number of gang need to be verified per pin is does not make
     * sense to check if Irange and Iforce are scalar or not
     */

    // The number of slaves is  not single valued, we have to iterate:
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter ifiter(st.Iforce, pinItr), iriter(st.Irange, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
    {
        double iRange(*iriter);
        double const iForce(*ifiter);
        if (!ValidateIForceAgainstIRange(*pinItr, iForce, iRange, st.Iforce, st.Irange))
            return false;
    }
    return true;
}//validateIForceAgainstIRange(const utl_IPinML& pins, ...

bool VIS72_VI_FORCEI_SETUP::CheckValues(const utl_IPinMLIter& pinItr, double iforce, double user_irange, double& new_irange, int& new_forcemode)
{
    int instance = pinItr->GetInstance();
    int numSlaves = PrNumSlaves->GetCache(instance);
    int gangMultiplierPCL = VIS72_VI_SUPPORT::GetPclGangMultiplier(numSlaves + 1);

    double minRange;
    double maxRange;

    if (!VIS72_VI_SUPPORT::PromoteForceRange(VI_FORCE_I, user_irange, maxRange, minRange, numSlaves+1))
    {
        // No error expected here! iRange should be checked in validate.
        std::stringstream s;
        utl_HWAttr hwAttr(pinItr->GetHardwareType());
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": Current range outside allowed range.";
        UTL_ReportError(
            UTL_ERR_PARAMETER_OUT_OF_RANGE,
            s.str().c_str(),
            *propMgr->GetCurrentPins(),
            NO_SITES,
            FloatS(user_irange),
            __FILE__,
            __LINE__);
        return false;
    }
    if (maxRange > 0.0)
    {
        // Q2
        new_forcemode = VIS72_VI_SUPPORT::GetForceMode(maxRange/gangMultiplierPCL);
        new_irange = maxRange;
    }
    else
    {
        // Q4
        new_forcemode = VIS72_VI_SUPPORT::GetForceMode(minRange/gangMultiplierPCL);
        new_irange = minRange;
    }
    
    return true;
}

bool VIS72_VI_FORCEI_SETUP::SetForceIWithRangeInternal(UTL_SERIALIZER_PHX_ITER &iter)
{
    // Get values from the serializer iterator. The New values are the input
    // parameters and the Old values are the previous settings from the
    // property cache.
    double  iForceNew           = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE);
    double  iRangeNew           = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_RANGE);
    double  iRangeOld           = iter.GetOldDoubleValue(CRITERIA_ID_FORCE_RANGE_CACHE);
    int     forceModeNew        = iter.GetNewIntValue(CRITERIA_ID_FORCE_MODE);
    int     forceModeOld        = iter.GetOldIntValue(CRITERIA_ID_FORCE_MODE_CACHE);
    int     forceTypeOld        = iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE);
    int     connectModeOld      = iter.GetOldIntValue(CRITERIA_ID_HS_CONNECT_MODE);
    int     connectPathOld      = iter.GetOldIntValue(CRITERIA_ID_CONNECT_PATH);
    int     gateStateOld        = iter.GetOldIntValue(CRITERIA_ID_GATE_STATE);
    int     numSlavesOld        = iter.GetOldIntValue(CRITERIA_ID_NUM_SLAVES);

    bool            forced_rangechange  = false;
    unsigned int    regPclConnect       = 0;
    unsigned int    dacValue            = 0;
    unsigned int    dacValue_pcllev     = 0;
            
    int gangMultiplierPCL = VIS72_VI_SUPPORT::GetPclGangMultiplier(numSlavesOld + 1);

    LTXC::Core::Register& HWregister    = iter.GetRegister();  // Get a Register with the HWContext and Resource factored in
    if (numSlavesOld > 0)
    {
        HWregister.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));  // Selects bus of primary and slave.
    }

    if((connectModeOld == VI_MODE_VM) && (iForceNew != 0.0))
    {
        std::stringstream s;
        const utl_IPinML pin(iter.GetIPinML());
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pin) << ": Cannot force non-zero current if connect mode is in measured current (PMVI_VI/FORCEI_SETUP)";
        UTL_ReportError(
                        UTL_ERR_INVALID_CONTEXT,
                        s.str().c_str(),
                        *propMgr->GetCurrentPins(),
                        NO_SITES,
                        VIConnectModeS((VI_CONNECT_MODE)connectModeOld),
                        __FILE__,
                        __LINE__);
        return false;
    }

    if(connectPathOld != VI_DISCONNECTED)
    {
        if (forceTypeOld != VI_FORCE_I)
        {
            // already covered at U1909 branch (SPR 185736)
            // This means currently connected and ForceV(DPS), so not allowed to switch to forceI(PCL)
            std::stringstream s;
            const utl_IPinML pin(iter.GetIPinML());
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pin) << ": Cannot switch from ForceV to ForceI while connected (PMVI_VI/FORCEI_SETUP). If using VI.Force(with ForceControl of VI_FORCE_APPLY) to switch ForceType to VI_FORCE_I, it should be preceded by an explicit call of VI.Force() API with ForceControl of UTL_VOID with new ForceType while in Gate Off/Disconnect state.";
            UTL_ReportError(
                            UTL_ERR_INVALID_CONTEXT,
                            s.str().c_str(),
                            *propMgr->GetCurrentPins(),
                            NO_SITES,
                            VIConnectPathS((VI_CONNECT_PATH)connectPathOld),
                            __FILE__,
                            __LINE__);
            return false;
        }

        if (iRangeNew != iRangeOld)
        {
            // program min Fi value
            switch(forceModeNew)
            {
            case VIS72_VI_FI0:  // 2.5V -1000mA
                HWregister.write (PCL_SET_CURRENT, VIS72_VI_SUPPORT::FORCEI2HEX(MAX_I_FI0));
                break;
            case VIS72_VI_FI1:  // 8V -200mA
                HWregister.write (PCL_SET_CURRENT, VIS72_VI_SUPPORT::FORCEI2HEX(MAX_I_FI1));
                break;
            case VIS72_VI_FI2:  // -2V 200mA
                HWregister.write (PCL_SET_CURRENT, VIS72_VI_SUPPORT::FORCEI2HEX(MIN_I_FI2));
                break;
            default:
                // unreachable: no other forcemodes would be
                break;
            }
            forced_rangechange = true;
        }
    }

    switch(forceModeNew)
    {
    case VIS72_VI_FI0:  // 2.5V -1000mA
        regPclConnect = VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE;
        dacValue = VIS72_VI_SUPPORT::FORCEI2HEX(-iForceNew/gangMultiplierPCL);
        dacValue_pcllev = VIS72_VI_SUPPORT::PCLLEV2HEX(-VIS72::VI::PCL_SET_LEVEL_DFLT);
        break;
    case VIS72_VI_FI1:  // 8V -200mA
        regPclConnect = VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE;
        dacValue = VIS72_VI_SUPPORT::FORCEI2HEX(-iForceNew/gangMultiplierPCL);
        dacValue_pcllev = VIS72_VI_SUPPORT::PCLLEV2HEX(-VIS72::VI::PCL_SET_LEVEL_DFLT);
        break;
    case VIS72_VI_FI2:  // -2V 200mA
        regPclConnect = VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q2_ENABLE;
        dacValue = VIS72_VI_SUPPORT::FORCEI2HEX(iForceNew/gangMultiplierPCL);
        dacValue_pcllev = VIS72_VI_SUPPORT::PCLLEV2HEX(+VIS72::VI::PCL_SET_LEVEL_DFLT);
        break;
    default:
        // unreachable: no other forcemodes would be
        // most safe settings.
        dacValue = VIS72_VI_SUPPORT::FORCEI2HEX(0.0);
        dacValue_pcllev = VIS72_VI_SUPPORT::PCLLEV2HEX(-VIS72::VI::PCL_SET_LEVEL_DFLT);
        regPclConnect = VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_DISABLE;
    }

    // make sure the DPS is disconnected
    if((VI_FORCE_I != forceTypeOld) && (VI_GATE_OFF_HIZ != gateStateOld))
    { 
        //This is the default state for an unused DPS channel
        HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);  //AD5560_SW_INH:0
        HWregister.write (AD5560_SYS_CTRL, AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_FINGND_WE);  // FINGND:1 (SW1 on A)
    }

    if(forced_rangechange)
    {
        // ungate PCL
        HWregister.write (PCL_CONNECT, PCL_CONNECT_CONNECT_WE); //Connect (Fet):0
        HWregister.write (PCL_CONNECT, PCL_CONNECT_ENABLE_WE);  //ENABLE:0
        HWregister.write (PCL_CONNECT, PCL_CONNECT_CON_SNS_WE); //CON_SNS:0
        // disconnect PCL
        HWregister.write (PCL_CONNECT, PCL_CONNECT_CON_FRC_WE);
    }

    if (forceModeNew != forceModeOld)
    {
        HWregister.write (PCL_CONNECT, PCL_CONNECT_PCL_MODE_WE | regPclConnect);
        HWregister.write (PCL_SET_LEVEL, dacValue_pcllev);
    }

    if(forced_rangechange)
    {
        // connect PCL
        switch (connectModeOld)
        {
        case VI_MODE_LOCAL:         /* FALL THROUGH */
        case VI_MODE_REMOTE:        /* FALL THROUGH */
        case VI_MODE_VM:
            HWregister.write (PCL_CONNECT, PCL_CONNECT_CON_FRC | PCL_CONNECT_CON_FRC_WE);
            break;
        case VI_MODE_THROUGH:       /* FALL THROUGH */
        case VI_MODE_REMOTE_HIZ:    /* FALL THROUGH */
        default:
            // unreachable: no other connectmodes would be
            break;
        }

        // gate on PCL
        if(VI_GATE_ON == gateStateOld)
        {
            HWregister.write (PCL_CONNECT, PCL_CONNECT_CONNECT | PCL_CONNECT_CONNECT_WE);
            HWregister.write (PCL_CONNECT, PCL_CONNECT_ENABLE | PCL_CONNECT_ENABLE_WE);
            HWregister.write (PCL_CONNECT, PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_SNS_WE);
        }
    }

    // Set the programmed FI value
    HWregister.write (PCL_SET_CURRENT, dacValue);
    HWregister.waitForTag(HWregister.getTag(0)); // flush the register write
    return true;
}

void VIS72_VI_FORCEI_SETUP::SetForceIWithRange(
    const utl_IPinML& pins,
    const UTL_VI_FORCEI_SETUP_STRUCT& st)
{
    double first_new_irange;
    int first_new_forcemode;
    bool isRedundant(true);

    utl_IPinMLIter piter = pins.Begin();
    if (piter.End()) {
        return; // if no valid pins, return/skip creating data iterators using it
    }

    utl_IRFloatM1DIter user_range_iter(st.Irange, piter);
    utl_IRFloatM1DIter user_iforce_iter(st.Iforce, piter);
    
    if(!CheckValues(    
            piter,
            *user_iforce_iter,
            *user_range_iter,
            first_new_irange,
            first_new_forcemode))
    {
        return;
    }
   
    FloatM1D instr_rangeM1D(pins.GetNumPins(), first_new_irange);
    VIS72_VIForceModeM1D force_modeM1D(pins.GetNumPins(), static_cast<VIS72_VI_FORCE_MODE>(first_new_forcemode));
    utl_IRWFloatM1DIter instr_range_iter    (instr_rangeM1D, piter);
    utl_IRWEnumM1DIter  force_mode_iter     (force_modeM1D, piter);

    for (++piter; !piter.End(); ++piter)
    {
        double new_irange;
        int new_forcemode;
    
        if(!CheckValues(    
            piter,
            *user_iforce_iter,
            *user_range_iter,
            new_irange,
            new_forcemode))
        {
            // unreachable: caught by range Validate 
            return;
        }
        
        if (first_new_irange != new_irange)
        {
            *instr_range_iter = new_irange;
        }
        if (first_new_forcemode != new_forcemode)
        {
            *force_mode_iter = new_forcemode;
        }
    }

    // this section could be skipped if we could check redundancy in the above loop
    // need instance based cache dirty check to do that
    {
        // Create the serializer object by giving it a reference to the criteria
        // and hand it the user M1D values:
        UTL_SERIALIZER serializer (pins, CriteriaForceI);
        serializer.SetDouble(CRITERIA_ID_FORCE_VALUE, st.Iforce);
        serializer.SetDouble(CRITERIA_ID_FORCE_RANGE, instr_rangeM1D);
        serializer.SetInt(CRITERIA_ID_FORCE_MODE, force_modeM1D);

        UTL_SERIALIZER_PHX_ITER iter(serializer);

        for (iter.Begin(); !iter.End(); ++iter)
        {
            // properties not redundant
            isRedundant = false;
            if(!SetForceIWithRangeInternal(iter))
                return;
        }

        // make sure the mi range cache for all pins are updated
        for (piter = pins.Begin(); !piter.End(); ++piter)
        {
            PrMeasureIRange->SetCache(piter->GetInstance(), *instr_range_iter);
        }

        if(!isRedundant)
        {
            //Check power overload
            VIS72_VI_SUPPORT::CheckPowerOverload(pins, "SetForceI");
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Force Individual properties

VIS72_VI_VFORCE::VIS72_VI_VFORCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D((int)propertyId, usageFlags, maxChannels, 0.0)
{
}

void VIS72_VI_VFORCE::GetConstraints (double& min, double& max) const
{
    min = VIS72::VI::MIN_V_FV;
    max = VIS72::VI::MAX_V_FV;
}

VIS72_VI_VFORCE_RANGE::VIS72_VI_VFORCE_RANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D ((int)propertyId , usageFlags , maxChannels, VIS72::VI::MAX_V_FV2)
{
}

void VIS72_VI_VFORCE_RANGE::GetConstraints (double& min, double& max) const
{
    min = VIS72::VI::MIN_V_FV;
    max = VIS72::VI::MAX_V_FV;
}

VIS72_VI_IFORCE::VIS72_VI_IFORCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D ((int)propertyId , usageFlags , maxChannels,  VIS72::VI::MIN_I_FI2),
        PrNumSlaves(nullptr)
{
}

void VIS72_VI_IFORCE::setProperties(VIS72_VI_PR_NUM_SLAVES* prNumSlaves)
{
    PrNumSlaves = prNumSlaves;
}

void VIS72_VI_IFORCE::GetConstraints(const utl_IPinML& pins, FloatM1D& _min, FloatM1D& _max) const
{
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter minItr(_min, pinItr);
    utl_IRWFloatM1DIter maxItr(_max, pinItr);
    for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr)
    {
        GetConstraints(*pinItr, *minItr, *maxItr);
    }
}

void VIS72_VI_IFORCE::GetConstraints(const utl_PinSRec& pin, double& _min, double& _max) const
{
    // need to adjust max/min to support ganged mode
    unsigned int const gangMultiplier(VIS72_VI_SUPPORT::GetPclGangMultiplier((unsigned int)(PrNumSlaves->GetCache(pin.GetInstance()))+1));
    _min = VIS72::VI::MIN_I_FI * gangMultiplier;
    _max = VIS72::VI::MAX_I_FI * gangMultiplier;
}

VIS72_VI_IFORCE_RANGE::VIS72_VI_IFORCE_RANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D ((int)propertyId , usageFlags , maxChannels, VIS72::VI::MAX_I_FI2),
        PrNumSlaves(nullptr)
{
}

void VIS72_VI_IFORCE_RANGE::setProperties(VIS72_VI_PR_NUM_SLAVES* prNumSlaves)
{
    PrNumSlaves = prNumSlaves;
}

void VIS72_VI_IFORCE_RANGE::GetConstraints(const utl_IPinML& pins, FloatM1D& _min, FloatM1D& _max) const
{
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter minItr(_min, pinItr);
    utl_IRWFloatM1DIter maxItr(_max, pinItr);
    for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr)
    {
        GetConstraints(*pinItr, *minItr, *maxItr);
    }
}

void VIS72_VI_IFORCE_RANGE::GetConstraints(const utl_PinSRec& pin, double& _min, double& _max) const
{
    // need to adjust max/min to support ganged mode
    unsigned int const gangMultiplier(VIS72_VI_SUPPORT::GetPclGangMultiplier((unsigned int)(PrNumSlaves->GetCache(pin.GetInstance()))+1));
    _min = VIS72::VI::MIN_I_FI * gangMultiplier;
    _max = VIS72::VI::MAX_I_FI * gangMultiplier;
}

VIS72_VI_FORCE_TYPE::VIS72_VI_FORCE_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE> ((int)propertyId, usageFlags, maxChannels, VI_FORCE_V )
{
    AddConstraint( VI_FORCE_V );
    AddConstraint( VI_FORCE_I );
    // VI_FORCE_R not supported
}

VIS72_VI_MODEL_FORCE_TYPE::VIS72_VI_MODEL_FORCE_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE> ((int)propertyId, usageFlags, maxChannels, VI_FORCE_V )
{
    AddConstraint( VI_FORCE_V );
    AddConstraint( VI_FORCE_I );
    // VI_FORCE_R not supported
}

VIS72_VI_MODEL_MEASI_RANGE::VIS72_VI_MODEL_MEASI_RANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D ((int)propertyId , usageFlags , maxChannels, VIS72::VI::MAX_I_FV2)
{
}
