/*************************************************************************\
* (c) Copyright 2012-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver (Config properties)                            *
* 2013-11-28 ADo                                                          *
\*************************************************************************/

#include "include/dev/UTLLevelsDriverSupport.h"
#include "vis72_vi_support.h"   // for support functions
#include "vi/support/pmvi/idriver/vis72_vi_support.h"
#include "vis72_vi_clamp.h"
#include "vis72_vi_force.h"
#include "vis72_vi_config.h"
#include "vis72_vi_measure.h"
#include "vis72_vi_misc.h"

using namespace VIS72_VI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace VIS72::VI::AD5560;

extern UTL_PROPERTY_MANAGER* propMgr;
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Configuration Structured properties

VIS72_VI_CONFIG_SETUP::VIS72_VI_CONFIG_SETUP( VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin )
    : UTL_PROPERTY_STRUCT_PINML((int)propertyId, usageFlags ),
        m_Criteria(false), // turn off redundancy check
        m_CriteriaIndep(false), // turn off redundancy check
        m_pAdmin(pAdmin),        //pointer to admin
        PrConnectPath(nullptr),
        PrGateState(nullptr),
        PrForceMode(nullptr),
        PrForceType(nullptr),
        PrNumSlaves(nullptr),
        PrConfigV(nullptr),
        PrConfigI(nullptr),
        PrCompensationVCLoad(nullptr),
        PrCompensationVType(nullptr),
        PrVis72TmuMeasureMode(nullptr),
        PrIClampMin(nullptr),
        PrIClampMax(nullptr),
        PrMeasureIRange(nullptr),
        PrIForceRange(nullptr),
        PrIForce(nullptr),
        PrVForce(nullptr),
        PrVForceRange(nullptr),
        PrVIAccuracy(nullptr),
        PrMeasureVRange(nullptr),
        PrMeasureVRangeADC(nullptr),
        PrMeasureVRangePVM(nullptr)
{
}

void VIS72_VI_CONFIG_SETUP::setProperties(UTL_PROPERTY* prConnectPath,
                                          UTL_PROPERTY* prGateState,
                                          VIS72_VI_PR_FORCE_MODE* prForceMode,
                                          VIS72_VI_FORCE_TYPE* prForceType,
                                          UTL_PROPERTY* prNumSlaves,
                                          VIS72_VI_CONFIG_V* prConfigV,
                                          VIS72_VI_CONFIG_I* prConfigI,
                                          UTL_PROPERTY* prCompensationVCLoad,
                                          UTL_PROPERTY* prCompensationVType,
                                          VIS72_VI_ICLAMP_MIN* prIClampMin,
                                          VIS72_VI_ICLAMP_MAX* prIClampMax,
                                          VIS72_VI_MEASURE_IRANGE* prMeasureIRange,
                                          VIS72_VI_IFORCE_RANGE* prIForceRange,
                                          VIS72_VI_IFORCE* prIForce,
                                          VIS72_VI_VFORCE* prVForce,
                                          VIS72_VI_VFORCE_RANGE* prVForceRange,
                                          VIS72_VI_ACCURACY* prVIAccuracy,
                                          VIS72_VI_MEASURE_VRANGE* prMeasureVRange,
                                          VIS72_VI_MEASURE_VRANGE_ADC* prMeasureVRangeADC,
                                          VIS72_VI_MEASURE_VRANGE_PVM* prMeasureVRangePVM)
{
    PrConnectPath = prConnectPath;
    PrGateState = prGateState;
    PrForceMode = prForceMode;
    PrForceType = prForceType;
    PrNumSlaves = prNumSlaves;
    PrConfigV = prConfigV;
    PrConfigI = prConfigI;
    PrCompensationVCLoad = prCompensationVCLoad;
    PrCompensationVType = prCompensationVType;
    PrIClampMin = prIClampMin;
    PrIClampMax = prIClampMax;
    PrMeasureIRange = prMeasureIRange;
    PrIForceRange = prIForceRange;
    PrIForce = prIForce;
    PrVForce = prVForce;
    PrVForceRange = prVForceRange;
    PrVIAccuracy = prVIAccuracy;
    PrMeasureVRange = prMeasureVRange;
    PrMeasureVRangeADC = prMeasureVRangeADC;
    PrMeasureVRangePVM = prMeasureVRangePVM;
}

/*
 * This property uses a property of the TMU driver in the serializer
 * This means that the serializer criteria cannot be initialized until all properties have been created.
 * Called at process event UTL_DRIVER_EVENT_POST_INITIALIZE
 */
void VIS72_VI_CONFIG_SETUP::initCriteria()
{
    m_Criteria.AddInt    ((int)CRITERIA_ID_CONFIG_SETUP_CONNECT_PATH,   UTL_CRITERION_SCALAR, PrConnectPath);
    m_Criteria.AddInt    ((int)CRITERIA_ID_CONFIG_SETUP_GATE_STATE,     UTL_CRITERION_SCALAR, PrGateState);
    m_Criteria.AddInt    ((int)CRITERIA_ID_CONFIG_SETUP_FORCE_MODE,     UTL_CRITERION_SCALAR, PrForceMode);
    m_Criteria.AddInt    ((int)CRITERIA_ID_CONFIG_SETUP_FORCE_MODE_CACHE, UTL_CRITERION_SCALAR, PrForceMode);
    m_Criteria.AddInt    ((int)CRITERIA_ID_CONFIG_SETUP_NUM_SLAVES,     UTL_CRITERION_SCALAR, PrNumSlaves);
    m_Criteria.AddInt    ((int)CRITERIA_ID_CONFIG_SETUP_NUM_SLAVES_CACHE, UTL_CRITERION_SCALAR, PrNumSlaves);
    m_Criteria.AddDouble ((int)CRITERIA_ID_CONFIG_SETUP_CONFIG_V,       UTL_CRITERION_SCALAR, PrConfigV);
    m_Criteria.AddDouble ((int)CRITERIA_ID_CONFIG_SETUP_CONFIG_I,       UTL_CRITERION_SCALAR, PrConfigI);
    m_Criteria.AddDouble ((int)CRITERIA_ID_CONFIG_SETUP_COMP_CLOAD,     UTL_CRITERION_SCALAR, PrCompensationVCLoad);
    m_Criteria.AddInt    ((int)CRITERIA_ID_CONFIG_SETUP_COMP_TYPE,      UTL_CRITERION_SCALAR, PrCompensationVType );
    m_Criteria.AddInt    ((int)CRITERIA_ID_CONFIG_SETUP_TMU_MMODE,      UTL_CRITERION_SCALAR, PrVis72TmuMeasureMode );

    m_CriteriaIndep.AddInt    ((int)CRITERIA_ID_CONFIG_SETUP_NUM_SLAVES,     UTL_CRITERION_SCALAR, PrNumSlaves);
    m_CriteriaIndep.AddInt    ((int)CRITERIA_ID_CONFIG_SETUP_NUM_SLAVES_CACHE, UTL_CRITERION_SCALAR, PrNumSlaves);
    m_CriteriaIndep.AddInt    ((int)CRITERIA_ID_CONFIG_SETUP_CONNECT_PATH,   UTL_CRITERION_SCALAR, PrConnectPath);
    m_CriteriaIndep.AddInt    ((int)CRITERIA_ID_CONFIG_SETUP_GATE_STATE,     UTL_CRITERION_SCALAR, PrGateState);
    m_CriteriaIndep.AddInt    ((int)CRITERIA_ID_CONFIG_SETUP_FORCE_MODE,     UTL_CRITERION_SCALAR, PrForceMode);
    m_CriteriaIndep.AddInt    ((int)CRITERIA_ID_CONFIG_SETUP_FORCE_MODE_CACHE, UTL_CRITERION_SCALAR, PrForceMode);
    m_CriteriaIndep.AddDouble ((int)CRITERIA_ID_CONFIG_SETUP_COMP_CLOAD,     UTL_CRITERION_SCALAR, PrCompensationVCLoad);
    m_CriteriaIndep.AddInt    ((int)CRITERIA_ID_CONFIG_SETUP_COMP_TYPE,      UTL_CRITERION_SCALAR, PrCompensationVType );
    m_CriteriaIndep.AddDouble ((int)CRITERIA_ID_CONFIG_SETUP_CONFIG_V,       UTL_CRITERION_SCALAR, PrConfigV);
    m_CriteriaIndep.AddDouble ((int)CRITERIA_ID_CONFIG_SETUP_CONFIG_I,       UTL_CRITERION_SCALAR, PrConfigI);
}

void VIS72_VI_CONFIG_SETUP::setPropertiesAndCriteria(UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE>* prVis72TmuMeasureMode)
{
    PrVis72TmuMeasureMode = prVis72TmuMeasureMode;

    initCriteria();
}

VIS72_VI_ADMIN* VIS72_VI_CONFIG_SETUP::GetAdmin()
{
    return m_pAdmin;
}

bool VIS72_VI_CONFIG_SETUP::Validate( const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value ) const
{
    const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&)value;

    switch (st.Task)
    {
        case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
            // nothing is passed in so there is nothing to validate?
            break;
        case UTL_VI_SET_CONFIG_NO_MODE_TASK:
        case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
        {
            // Standard property check
            if (!propMgr->ValidateProperty((int)VI_PR_CONFIG_V, pins, FloatM1D(pins.GetNumPins(), st.MaxV)) ||
                !propMgr->ValidateProperty((int)VI_PR_CONFIG_I, pins, FloatM1D(pins.GetNumPins(), st.MaxI)))
            {
                return false;
            }
            // Check if MaxV and MaxI are matching
            for (SiteIter site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter)
            {
                VIS72_VI_SUPPORT::CHANNEL_CONFIG_STRUCT channelConfig;
                if (!VIS72_VI_SUPPORT::DetermineChannelConfiguration(st.MaxV[*site_iter], st.MaxI[*site_iter], channelConfig))
                {
                    std::stringstream s;
                    s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Invalid parameters: Not a valid combination of MaxV and MaxI.";
                    UTL_ReportError(
                        UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        s.str().c_str(),
                        *propMgr->GetCurrentPins(),
                        *site_iter,
                        FloatS(st.MaxV[*site_iter]),
                        __FILE__,
                        __LINE__);
                    return false;
                }
            }
            break;
        }
        default:
            // unreachable: no access from vi.cpp  
            return false;
    }
    return true;
}

void VIS72_VI_CONFIG_SETUP::Write ( const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&)value;

    switch (st.Task)
    {
        case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
            WriteIndependent(pins);
            break;
        case UTL_VI_SET_CONFIG_NO_MODE_TASK:
        case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
            WriteConfig(pins, st);
            break;
        default:
            // unreachable: no access from vi.cpp
            return;
    }
}

void VIS72_VI_CONFIG_SETUP::WriteIndependent ( const utl_IPinML& pins)
{
    if (!GetAdmin()->Gang()->CheckSlaves(pins))
    {
        return;
    }

    // Create the serializer object by giving it a reference to the criteria
    UTL_SERIALIZER serializer(pins, m_CriteriaIndep);

    // Result of unganging is same mode but not in ganged mode
    // Slave channels will have same settings as master
    IntM1D NumSlavesM1D = IntM1D(pins.GetNumPins(), 0);
    serializer.SetInt(CRITERIA_ID_CONFIG_SETUP_NUM_SLAVES, NumSlavesM1D);

    UTL_SERIALIZER_PHX_ITER iter(serializer);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        int gateState       = iter.GetOldIntValue(CRITERIA_ID_CONFIG_SETUP_GATE_STATE);
        int connectPath     = iter.GetOldIntValue(CRITERIA_ID_CONFIG_SETUP_CONNECT_PATH);
        int NumSlavesOld    = iter.GetOldIntValue(CRITERIA_ID_CONFIG_SETUP_NUM_SLAVES_CACHE);
        int NumSlavesNew    = iter.GetNewIntValue(CRITERIA_ID_CONFIG_SETUP_NUM_SLAVES);
        VIS72_VI_FORCE_MODE ForceModeOld    = (VIS72_VI_FORCE_MODE)iter.GetOldIntValue(CRITERIA_ID_CONFIG_SETUP_FORCE_MODE_CACHE);
        int compensationTypeOld  = iter.GetOldIntValue(CRITERIA_ID_CONFIG_SETUP_COMP_TYPE);
        double compensationCLoadOld = iter.GetOldDoubleValue(CRITERIA_ID_CONFIG_SETUP_COMP_CLOAD);
        unsigned int ganging = 1;

        // change config not allowed if gate state is ON
        if (VI_GATE_ON == gateState)
        {
            std::stringstream s;
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": It is not allowed to config when gate is ON.";
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                s.str().c_str(),
                *propMgr->GetCurrentPins(),
                NO_SITES,
                VIGateStateS(gateState),
                __FILE__,
                __LINE__);
            return;
        }
        // change config not allowed if not disconnected
        if (VI_DISCONNECTED != connectPath)
        {
            std::stringstream s;
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": It is not allowed to config when not disconnected.";
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                s.str().c_str(),
                *propMgr->GetCurrentPins(),
                NO_SITES,
                VIConnectPathS(connectPath),
                __FILE__,
                __LINE__);
            return;
        }

        if (ForceModeOld < VIS72_VI_FI0)
        {
            //FV
            ganging = NumSlavesOld+1;
        }
        else
        {
            //FI
            ganging = VIS72_VI_SUPPORT::GetPclGangMultiplier(NumSlavesOld+1);
        }
        // select masters and slaves
        LTXC::Core::Register& HWregister    = iter.GetRegister();  // Get a Register with the HWContext and Resource factored in
        if (NumSlavesOld > 0)
        {
            HWregister.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));  // Selects bus of primary and slave.
        }
        
        GetAdmin()->Gang()->UnregisterGang(iter.GetResource(), iter.GetIPinML(), ganging, ForceModeOld < VIS72_VI_FI0);

        if (NumSlavesOld > 0)
        {
            for(LTXC::Core::RsrcItemIter rsrciter(iter.GetResource()); !rsrciter.atEnd(); ++rsrciter)
            {
                int instance = VIS72_VI_SUPPORT::GetInstanceFromRsrcIter(rsrciter);
                double ConfigINew = PrConfigI->GetCache(instance) / ganging;
                double iClampMinNew = PrIClampMin->GetCache(instance) / ganging;
                double iClampMaxNew = PrIClampMax->GetCache(instance) / ganging;
                double measureIRangeNew = PrMeasureIRange->GetCache(instance) / ganging;
                //next property always related on the PCL ganging.
                double iForceRangeNew = PrIForceRange->GetCache(instance) / VIS72_VI_SUPPORT::GetPclGangMultiplier(NumSlavesOld+1);
                double iForceNew = PrIForce->GetCache(instance) / VIS72_VI_SUPPORT::GetPclGangMultiplier(NumSlavesOld+1);
    
                PrConfigI->SetCache(instance, ConfigINew);
                PrIClampMin->SetCache(instance, iClampMinNew);
                PrIClampMax->SetCache(instance, iClampMaxNew);
                PrIForceRange->SetCache(instance, iForceRangeNew);
                PrIForce->SetCache(instance, iForceNew);
                PrMeasureIRange->SetCache(instance, measureIRangeNew);
            }

            // For slave channels the clamps needs to be disabled. This is not done by using CLEN
            // But done by setting the clamp levels maximal.
            unsigned int regAD5560_CLL_DAC_X1 = 0;
            unsigned int regAD5560_CLH_DAC_X1 = 0;
            switch (PrForceMode->GetCache(iter.GetPinSRec().GetInstance()))
            {
                case VIS72_VI_FV0:
                    regAD5560_CLL_DAC_X1 = VIS72_VI_SUPPORT::ICLAMP2HEX(VIS72::VI::MIN_I_FV, VIS72::VI::RSENSE[AD5560_DPS_REG1_I_1A>>11]);
                    regAD5560_CLH_DAC_X1 = VIS72_VI_SUPPORT::ICLAMP2HEX(VIS72::VI::MAX_I_FV0, VIS72::VI::RSENSE[AD5560_DPS_REG1_I_1A>>11]);
                    break;
                case VIS72_VI_FV1:
                    regAD5560_CLL_DAC_X1 = VIS72_VI_SUPPORT::ICLAMP2HEX(VIS72::VI::MIN_I_FV, VIS72::VI::RSENSE[AD5560_DPS_REG1_I_500MA>>11]);
                    regAD5560_CLH_DAC_X1 = VIS72_VI_SUPPORT::ICLAMP2HEX(VIS72::VI::MAX_I_FV1, VIS72::VI::RSENSE[AD5560_DPS_REG1_I_500MA>>11]);
                    break;
                case VIS72_VI_FV2:
                case VIS72_VI_FI0: // FI ranges don't use Iclamp so use value of default FV range
                case VIS72_VI_FI1:
                case VIS72_VI_FI2:
                    regAD5560_CLL_DAC_X1 =  VIS72_VI_SUPPORT::ICLAMP2HEX(VIS72::VI::MIN_I_FV2, VIS72::VI::RSENSE[AD5560_DPS_REG1_I_25MA>>11]);
                    regAD5560_CLH_DAC_X1 =  VIS72_VI_SUPPORT::ICLAMP2HEX(VIS72::VI::MAX_I_FV2, VIS72::VI::RSENSE[AD5560_DPS_REG1_I_25MA>>11]);
                    break;
                default:
                    break;
            }

            VIS72_VI_SUPPORT::COMP_REG_CONTENT_STRUCT regs;
            VIS72_VI_SUPPORT::DetermineCompRegisterSettings (ForceModeOld, NumSlavesOld, compensationTypeOld, compensationCLoadOld, regs);

            HWregister.write (AD5560_CLL_DAC_X1, regAD5560_CLL_DAC_X1);
            HWregister.write (AD5560_CLH_DAC_X1, regAD5560_CLH_DAC_X1);
            HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_CLEN_WE);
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

        // update Hardware Constraint CURRENT
        double max_cs = VIS72::VI::MAX_I_FV;
        double min_cs = VIS72::VI::MIN_I_FI;
        utl_IPinML ipins(iter.GetIPinML());
        for (utl_IPinMLIter pinIter(ipins.Begin()); !pinIter.End(); ++pinIter) // update usage map
        {
            int      hwType    = (*pinIter).GetHardwareType();
            unsigned pinTypeID = (*pinIter).GetPinTypeID();
            UTLPinTypeStruct ptStruct(pinTypeID);
            UTLPinType       pinType(ptStruct.PinTypeObjID);
            pinType.UpdateHWConstraint(hwType, PINTYPE_CURRENT, min_cs, max_cs); // update my constraint values
            pinType.UpdateHWConstraint(hwType, PINTYPE_VOLTAGE, VIS72::VI::MIN_V_FV, VIS72::VI::MAX_V_FV); // update my constraint values
        }
    }
    //Check power overload
    VIS72_VI_SUPPORT::CheckPowerOverload(pins, "SetConfigIndependent");
}

void VIS72_VI_CONFIG_SETUP::WriteConfig ( const utl_IPinML& pins, const UTL_VI_CONFIG_SETUP_STRUCT& st)
{
    //Preparations for the serializer
    IntM1D forceModeM1D = IntM1D(pins.GetNumPins());
    IntM1D numSlavesM1D = IntM1D(pins.GetNumPins());
    FloatM1D configVM1D = FloatM1D(pins.GetNumPins());
    FloatM1D configIM1D = FloatM1D(pins.GetNumPins());

    // Create the serializer object by giving it a reference to the criteria
    UTL_SERIALIZER serializer(pins, m_Criteria);

    if ((st.MaxV.GetDataConfig() == SV_SCALAR_S) && (st.MaxI.GetDataConfig() == SV_SCALAR_S))
    {
        VIS72_VI_SUPPORT::CHANNEL_CONFIG_STRUCT channelConfig;
        if (!VIS72_VI_SUPPORT::DetermineChannelConfiguration(st.MaxV.GetScalarValue(), st.MaxI.GetScalarValue(), channelConfig))
        {
            // unreachable: block by VIS72_VI_CONFIG_SETUP::Validate
            std::stringstream s;
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Invalid parameters: Not a valid combination of MaxV and MaxI.";
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                s.str().c_str(),
                *propMgr->GetCurrentPins(),
                NO_SITES,
                FloatS(st.MaxV.GetScalarValue()),
                __FILE__,
                __LINE__);
            return;
        }
        VIS72_VI_SUPPORT::PROP_STRUCT propReg;
        
        VIS72_VI_SUPPORT::DetermineMainProperties(channelConfig, propReg);

        //Preparations for the serializer
        forceModeM1D = propReg.propForceMode;
        numSlavesM1D = propReg.propNumSlaves;
        configVM1D   = propReg.propConfigV;
        configIM1D   = propReg.propConfigI;
    }
    else
    {
        for (SiteIter site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter)
        {
            VIS72_VI_SUPPORT::CHANNEL_CONFIG_STRUCT channelConfig;
            if (!VIS72_VI_SUPPORT::DetermineChannelConfiguration(st.MaxV[*site_iter], st.MaxI[*site_iter], channelConfig))
            {
                // unreachable: block by VIS72_VI_CONFIG_SETUP::Validate
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Invalid parameters: Not a valid combination of MaxV and MaxI.";
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    FloatS(st.MaxV[*site_iter]),
                    __FILE__,
                    __LINE__);
                return;
            }
            VIS72_VI_SUPPORT::PROP_STRUCT propReg;
            VIS72_VI_SUPPORT::DetermineMainProperties(channelConfig, propReg);

            //Preparations for the serializer
            forceModeM1D[*site_iter] = propReg.propForceMode;
            numSlavesM1D[*site_iter] = propReg.propNumSlaves;
            configVM1D[*site_iter]   = propReg.propConfigV;
            configIM1D[*site_iter]   = propReg.propConfigI;
        }
    }
    
    //Preparations for the serializer
    serializer.SetInt(CRITERIA_ID_CONFIG_SETUP_FORCE_MODE, forceModeM1D);
    serializer.SetInt(CRITERIA_ID_CONFIG_SETUP_NUM_SLAVES, numSlavesM1D);
    serializer.SetDouble(CRITERIA_ID_CONFIG_SETUP_CONFIG_V, configVM1D);
    serializer.SetDouble(CRITERIA_ID_CONFIG_SETUP_CONFIG_I, configIM1D);
    UTL_SERIALIZER_PHX_ITER iter(serializer);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        int gateState       = iter.GetOldIntValue(CRITERIA_ID_CONFIG_SETUP_GATE_STATE);
        int connectPath     = iter.GetOldIntValue(CRITERIA_ID_CONFIG_SETUP_CONNECT_PATH);
        int numSlavesOld    = iter.GetOldIntValue(CRITERIA_ID_CONFIG_SETUP_NUM_SLAVES_CACHE);
        int numSlavesNew    = iter.GetNewIntValue(CRITERIA_ID_CONFIG_SETUP_NUM_SLAVES);
        VIS72_VI_FORCE_MODE forceModeOld    = (VIS72_VI_FORCE_MODE)iter.GetOldIntValue(CRITERIA_ID_CONFIG_SETUP_FORCE_MODE_CACHE);
        VIS72_VI_FORCE_MODE forceModeNew    = (VIS72_VI_FORCE_MODE)iter.GetNewIntValue(CRITERIA_ID_CONFIG_SETUP_FORCE_MODE);
        int compensationTypeOld  = iter.GetOldIntValue(CRITERIA_ID_CONFIG_SETUP_COMP_TYPE);
        double compensationCLoadOld = iter.GetOldDoubleValue(CRITERIA_ID_CONFIG_SETUP_COMP_CLOAD);
        int     tmu_mmode           = iter.GetOldIntValue(CRITERIA_ID_CONFIG_SETUP_TMU_MMODE);

        // change config not allowed if gate state is ON
        if (VI_GATE_ON == gateState)
        {
            std::stringstream s;
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": It is not allowed to config when gate is ON.";
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                s.str().c_str(),
                *propMgr->GetCurrentPins(),
                NO_SITES,
                VIGateStateS(gateState),
                __FILE__,
                __LINE__);
            return;
        }
        // change config not allowed if not disconnected
        if (VI_DISCONNECTED != connectPath)
        {
            std::stringstream s;
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": It is not allowed to config when not disconnected.";
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                s.str().c_str(),
                *propMgr->GetCurrentPins(),
                NO_SITES,
                VIConnectPathS(connectPath),
                __FILE__,
                __LINE__);
            return;
        }

        // change config not allowed if currently ganged
        if (0 != numSlavesOld)
        {
            std::stringstream s;
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": It is not allowed to config if currently ganged.";
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                s.str().c_str(),
                *propMgr->GetCurrentPins(),
                NO_SITES,
                IntS(numSlavesOld+1), //from numSlaves to ganged
                __FILE__,
                __LINE__);
            return;
        }
        
        VIS72_VI_SUPPORT::PROP_REG_CONTENT_STRUCT propReg;
        VIS72_VI_SUPPORT::DeterminePropertyAndRegisterSettings(forceModeNew, numSlavesNew, propReg);

        unsigned int ganging;
        if (forceModeNew < VIS72_VI_FI0)
        {
            //FV
            ganging = numSlavesNew+1;
        }
        else
        {
            //FI
            ganging = VIS72_VI_SUPPORT::GetPclGangMultiplier(numSlavesNew+1);
        }

        bool result = GetAdmin()->Gang()->CheckGang(iter.GetResource(), iter.GetIPinML(), ganging, forceModeNew < VIS72_VI_FI0);

        if (result)
        {
            // CheckGang was OK, so register the gang
            GetAdmin()->Gang()->RegisterGang(iter.GetResource(), iter.GetIPinML(), ganging, forceModeNew < VIS72_VI_FI0);
        }
        else
        {
            // CheckGang was not OK, so leave the serializer without updating
            return;
        }

        for(LTXC::Core::RsrcItemIter rsrciter(iter.GetResource()); !rsrciter.atEnd(); ++rsrciter)
        {
            int instance = VIS72_VI_SUPPORT::GetInstanceFromRsrcIter(rsrciter);
            PrForceType->SetCache(instance, propReg.propForceType);
            PrVForce->SetCache(instance, propReg.propVForce);
            PrIClampMin->SetCache(instance, propReg.propIClampMin);
            PrIClampMax->SetCache(instance, propReg.propIClampMax);
            PrVForceRange->SetCache(instance, propReg.propVForceRange);
            PrIForceRange->SetCache(instance, propReg.propIForceRange);
            PrIForce->SetCache(instance, propReg.propIForce);
            if(VI_ACCURACY_HIGH == PrVIAccuracy->GetCache(instance))
            {
                PrMeasureVRange->SetCache(instance, propReg.propMeasureVRangePVM);
            }
            else
            {   
                PrMeasureVRange->SetCache(instance, propReg.propMeasureVRangeADC);
            }
            PrMeasureVRangeADC->SetCache(instance, propReg.propMeasureVRangeADC);
            PrMeasureVRangePVM->SetCache(instance, propReg.propMeasureVRangePVM);
            PrMeasureIRange->SetCache(instance, propReg.propMeasureIRange);
        }

        LTXC::Core::Register& HWregister    = iter.GetRegister();  // Get a Register with the HWContext and Resource factored in
        if (numSlavesNew> 0)
        {
            // select masters and slaves
            HWregister.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));  // Selects bus of primary and slave.
        }
        HWregister.write (PCL_CONNECT, propReg.regPCL_CONNECT);
        HWregister.write (PCL_SET_CURRENT, propReg.regPCL_SET_CURRENT);
        HWregister.write (AD5560_SYS_CTRL, propReg.regAD5560_SYS_CTRL);
        // Force the TMU comparator to current to ensure a clean range change
        HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_CMP_I | AD5560_DPS_REG1_CMP_WE );
        HWregister.write (AD5560_DPS_REG1, propReg.regAD5560_DPS_REG1_slave);
        if(TMU_MEASURE_VOLTAGE == tmu_mmode)
        {   // TODO possible issue if a slave pin is defined separate as a TMU pin
            // restore the TMU measure mode if needed
            HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_CMP_V | AD5560_DPS_REG1_CMP_WE );
        }
        HWregister.write (AD5560_DPS_REG2, propReg.regAD5560_DPS_REG2);
        HWregister.write (AD5560_FIN_DAC_X1, propReg.regAD5560_FIN_DAC_X1);
        HWregister.write (AD5560_CLL_DAC_X1, AD5560_CLL_DAC_X1_MIN);
        HWregister.write (AD5560_CLH_DAC_X1, AD5560_CLH_DAC_X1_MAX);
        HWregister.write (AD5560_COMP_REG1, AD5560_COMP_REG1_SAFEMODE | AD5560_COMP_REG1_SAFEMODE_WE);
        HWregister.write (AD5560_COMP_REG2, AD5560_COMP_REG2_MC_WE | AD5560_COMP_REG2_MC |
                                            AD5560_COMP_REG2_RZ_WE | 
                                            AD5560_COMP_REG2_RP_WE |
                                            AD5560_COMP_REG2_GM_WE | 
                                            AD5560_COMP_REG2_CF_WE | 
                                            AD5560_COMP_REG2_CC3_WE |
                                            AD5560_COMP_REG2_CC2_WE |
                                            AD5560_COMP_REG2_CC1_WE);

        // Switching from FV to FI, disable DPS output
        if((forceModeOld < VIS72_VI_FI0) && (forceModeNew >= VIS72_VI_FI0))
        {
            HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);  //AD5560_SW_INH:0
        }

        // select only masters
        HWregister.setResource(iter.GetResource());
        // Force the TMU comparator to current to ensure a clean range change
        HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_CMP_I | AD5560_DPS_REG1_CMP_WE );
        HWregister.write (AD5560_DPS_REG1, propReg.regAD5560_DPS_REG1_master);
        if(TMU_MEASURE_VOLTAGE == tmu_mmode)
        {   // restore the TMU measure mode if needed
            HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_CMP_V | AD5560_DPS_REG1_CMP_WE );
        }
        HWregister.write (AD5560_CLL_DAC_X1, propReg.regAD5560_CLL_DAC_X1);
        HWregister.write (AD5560_CLH_DAC_X1, propReg.regAD5560_CLH_DAC_X1);

        // write compensation settings from table to masters only
        VIS72_VI_SUPPORT::COMP_REG_CONTENT_STRUCT regs;
        VIS72_VI_SUPPORT::DetermineCompRegisterSettings (forceModeNew, numSlavesNew, compensationTypeOld, compensationCLoadOld, regs);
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

        // update Hardware Constraint CURRENT
        double max_cs = VIS72::VI::MAX_I_FV * ganging;
        double min_cs = VIS72::VI::MIN_I_FI * ganging;
        utl_IPinML ipins(iter.GetIPinML());
        for (utl_IPinMLIter pinIter(ipins.Begin()); !pinIter.End(); ++pinIter) // update usage map
        {
            int      hwType    = (*pinIter).GetHardwareType();
            unsigned pinTypeID = (*pinIter).GetPinTypeID();
            UTLPinTypeStruct ptStruct(pinTypeID);
            UTLPinType       pinType(ptStruct.PinTypeObjID);
            pinType.UpdateHWConstraint(hwType, PINTYPE_CURRENT, min_cs, max_cs); // update my constraint values
            
            std::vector<int> slaveInstances = GetAdmin()->Gang()->GetInstancesOfSlaves(*pinIter);
            for (std::vector<int>::iterator it = slaveInstances.begin() ; it != slaveInstances.end(); ++it)
            {
                PrConfigI->SetCache(*it, iter.GetNewDoubleValue(CRITERIA_ID_CONFIG_SETUP_CONFIG_I)/ganging);
                PrConfigV->SetCache(*it, iter.GetNewDoubleValue(CRITERIA_ID_CONFIG_SETUP_CONFIG_V));
                PrForceType->SetCache(*it, propReg.propForceType);
                PrVForce->SetCache(*it, propReg.propVForce);
                PrIClampMin->SetCache(*it, propReg.propIClampMin/ganging);
                PrIClampMax->SetCache(*it, propReg.propIClampMax/ganging);
                PrVForceRange->SetCache(*it, propReg.propVForceRange);
                //This is a property for the FI(PCL) so take the PCL ganging);
                PrIForceRange->SetCache(*it, propReg.propIForceRange/VIS72_VI_SUPPORT::GetPclGangMultiplier(numSlavesNew+1));
                PrIForce->SetCache(*it, propReg.propIForce/VIS72_VI_SUPPORT::GetPclGangMultiplier(numSlavesNew+1));
                if(VI_ACCURACY_HIGH == PrVIAccuracy->GetCache(*it))
                {
                    PrMeasureVRange->SetCache(*it, propReg.propMeasureVRangePVM);
                }
                else
                {
                    PrMeasureVRange->SetCache(*it, propReg.propMeasureVRangeADC);
                }
                PrMeasureVRangeADC->SetCache(*it, propReg.propMeasureVRangeADC);
                PrMeasureVRangePVM->SetCache(*it, propReg.propMeasureVRangePVM);
                PrMeasureIRange->SetCache(*it, propReg.propMeasureIRange/ganging);
            }
        }
    }
    //Check power overload
    VIS72_VI_SUPPORT::CheckPowerOverload(pins, "SetConfig");
}

VIS72_VI_CONFIG_V::VIS72_VI_CONFIG_V (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D ((int)propertyId , usageFlags, maxChannels,  VIS72::VI::MAX_V_FV2)
{
}

void VIS72_VI_CONFIG_V::GetConstraints (double& _min, double& _max) const
{
    _min = VIS72::VI::MIN_V_FV;
    _max = VIS72::VI::MAX_V_FV;
}

VIS72_VI_CONFIG_I::VIS72_VI_CONFIG_I (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D ((int)propertyId, usageFlags, maxChannels, VIS72::VI::MAX_I_FV2)
{
}

void VIS72_VI_CONFIG_I::GetConstraints (double& _min, double& _max) const
{
    _min = VIS72::VI::MIN_I_FI * VIS72::VI::MAX_GANGED_CHANNELS_PCL;
    _max = VIS72::VI::MAX_I_FV * VIS72::VI::MAX_GANGED_CHANNELS_DPS;
}

VIS72_VI_CONFIG_MODE::VIS72_VI_CONFIG_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
: UTL_PROPERTY_ENUM_PM1D<VI_CONFIG_MODE> ((int)propertyId, usageFlags, maxChannels, VI_CONFIG_CONTINUOUS )
{
    AddConstraint( VI_CONFIG_CONTINUOUS);
}

VIS72_VI_PR_FORCE_MODE::VIS72_VI_PR_FORCE_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
: UTL_PROPERTY_ENUM_PM1D<VIS72_VI::VIS72_VI_FORCE_MODE> ((int)propertyId, usageFlags, maxChannels, VIS72_VI::VIS72_VI_FV2 )
{
    AddConstraint( VIS72_VI_FV0);
    AddConstraint( VIS72_VI_FV1);
    AddConstraint( VIS72_VI_FV2);
    AddConstraint( VIS72_VI_FI0);
    AddConstraint( VIS72_VI_FI1);
    AddConstraint( VIS72_VI_FI2);
//    Driver = <your VIS72 driver pointer>;
}

VIS72_VI_PR_NUM_SLAVES::VIS72_VI_PR_NUM_SLAVES (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
: UTL_PROPERTY_INT_PM1D ((int)propertyId, usageFlags, maxChannels, 0 )
{
}

