/*************************************************************************\
* (c) Copyright 2012-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver (Measure properties)                           *
* 2013-11-28 ADo                                                          *
\*************************************************************************/

#include "vis72_vi_measure.h"
#include "vis72_vi_support.h"   // support functions
#include "vis72_vi_force.h"
#include "vis72_vi_config.h"
#include "vis72_vi_connect.h"
#include "vis72_vi_misc.h"

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "cosmlib/numeric/EngValue.h" 
#include <sstream>
#include <math.h>

using namespace VIS72_VI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace VIS72::VI;
using namespace VIS72::VI::AD5560;

extern UTL_PROPERTY_MANAGER* propMgr; 
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Measure Structured properties

VIS72_VI_MEASURE_SETUP::VIS72_VI_MEASURE_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin )
    : UTL_PROPERTY_STRUCT_PINML((int)propertyId, usageFlags),
        m_Criteria_MIRange(),
        m_Criteria_MVRange(),
        m_Criteria_StartMeas(false),  // turn off redundancy check
        m_Criteria_MeasureSamples(),
        m_pAdmin(pAdmin),            //pointer to admin
        PrForceType             (nullptr),
        PrForceMode             (nullptr),
        PrMeasureIRange         (nullptr),
        PrNumSlaves             (nullptr),
        PrVIAccuracy            (nullptr),
        PrIForceRange           (nullptr),
        PrVForceRange           (nullptr),
        PrMeasureSamples        (nullptr),
        PrMeasureDelay          (nullptr),
        PrMeasureAvgCount       (nullptr),
        PrMeasureTrigStatusStart(nullptr),
        PrMeasureTrigStatusStep (nullptr),
        PrMeasureVRange         (nullptr),
        PrMeasureConfig         (nullptr),
        PrMeasureMode           (nullptr),
        PrMeasureVRangePVM      (nullptr),
        PrMeasureVRangeADC      (nullptr),
        PrMeasureType           (nullptr),
        PrMeasureCount          (nullptr),
        PrVForce                (nullptr),
        PrMeasureIBool          (nullptr),
        PrIClampMin             (nullptr),
        PrIClampMax             (nullptr),
        PrCompensationVCLoad    (nullptr),
        PrCompensationVType     (nullptr),
        PrGateState             (nullptr),
        PrConnectPath           (nullptr),
        PrHSConnectMode         (nullptr),
        PrVis72TmuMeasureMode   (nullptr)
{
}

void VIS72_VI_MEASURE_SETUP::setProperties(VIS72_VI_FORCE_TYPE*               prForceType,
                                           VIS72_VI_PR_FORCE_MODE*            prForceMode,
                                           VIS72_VI_MEASURE_IRANGE*           prMeasureIRange,
                                           VIS72_VI_PR_NUM_SLAVES*            prNumSlaves,
                                           VIS72_VI_ACCURACY*                 prVIAccuracy,
                                           VIS72_VI_IFORCE_RANGE*             prIForceRange,
                                           VIS72_VI_VFORCE_RANGE*             prVForceRange,
                                           VIS72_VI_MEASURE_SAMPLES*          prMeasureSamples,
                                           VIS72_VI_MEASURE_DELAY*            prMeasureDelay,
                                           VIS72_VI_MEASURE_SAMPLES_AVGCOUNT* prMeasureAvgCount,
                                           VIS72_VI_TRIGGER_STATUS*           prMeasureTrigStatusStart,
                                           VIS72_VI_TRIGGER_STATUS*           prMeasureTrigStatusStep,
                                           VIS72_VI_MEASURE_VRANGE*           prMeasureVRange,
                                           VIS72_VI_MEASURE_CONFIG*           prMeasureConfig,
                                           VIS72_VI_MEASURE_MODE*             prMeasureMode,
                                           VIS72_VI_MEASURE_VRANGE_PVM*       prMeasureVRangePVM,
                                           VIS72_VI_MEASURE_VRANGE_ADC*       prMeasureVRangeADC,
                                           VIS72_VI_MEASURE_TYPE*             prMeasureType,
                                           VIS72_VI_READ_MEASURE_COUNT*       prMeasureCount,
                                           VIS72_VI_VFORCE*                   prVForce,
                                           VIS72_VI_MEASURE_I_BOOL*           prMeasureIBool,
                                           UTL_PROPERTY*                      prIClampMin,
                                           UTL_PROPERTY*                      prIClampMax,
                                           UTL_PROPERTY*                      prCompensationVCLoad,
                                           UTL_PROPERTY*                      prCompensationVType,
                                           UTL_PROPERTY*                      prGateState,
                                           UTL_PROPERTY*                      prConnectPath,
                                           UTL_PROPERTY*                      prHSConnectMode)
{
    PrForceType              = prForceType;   
    PrForceMode              = prForceMode;   
    PrMeasureIRange          = prMeasureIRange;       
    PrNumSlaves              = prNumSlaves;   
    PrVIAccuracy             = prVIAccuracy;   
    PrIForceRange            = prIForceRange;       
    PrVForceRange            = prVForceRange;       
    PrMeasureSamples         = prMeasureSamples;       
    PrMeasureDelay           = prMeasureDelay;       
    PrMeasureAvgCount        = prMeasureAvgCount;           
    PrMeasureTrigStatusStart = prMeasureTrigStatusStart;               
    PrMeasureTrigStatusStep  = prMeasureTrigStatusStep;               
    PrMeasureVRange          = prMeasureVRange;       
    PrMeasureConfig          = prMeasureConfig;       
    PrMeasureMode            = prMeasureMode;       
    PrMeasureVRangePVM       = prMeasureVRangePVM;           
    PrMeasureVRangeADC       = prMeasureVRangeADC;           
    PrMeasureType            = prMeasureType;       
    PrMeasureCount           = prMeasureCount;       
    PrVForce                 = prVForce;
    PrMeasureIBool           = prMeasureIBool;
    PrIClampMin              = prIClampMin;   
    PrIClampMax              = prIClampMax;   
    PrCompensationVCLoad     = prCompensationVCLoad;           
    PrCompensationVType      = prCompensationVType;              
    PrGateState              = prGateState;   
    PrConnectPath            = prConnectPath;       
    PrHSConnectMode          = prHSConnectMode;            
};

/*
 * This property uses a property of the TMU driver in the serializer
 * This means that the serializer criteria cannot be initialized until all properties have been created.
 * Called at process event UTL_DRIVER_EVENT_POST_INITIALIZE
 */
void VIS72_VI_MEASURE_SETUP::setPropertiesAndCriteria(UTL_PROPERTY* prVis72TmuMeasureMode)
{
    PrVis72TmuMeasureMode = prVis72TmuMeasureMode; 
    
    initCriteria();       
}

void VIS72_VI_MEASURE_SETUP::initCriteria()
{
    assert(nullptr != PrForceType);
    assert(nullptr != PrForceMode);
    assert(nullptr != PrMeasureIRange);
    assert(nullptr != PrVIAccuracy);
    assert(nullptr != PrMeasureAvgCount);
    assert(nullptr != PrMeasureConfig);
    assert(nullptr != PrNumSlaves);
    assert(nullptr != PrCompensationVCLoad);
    assert(nullptr != PrCompensationVType);
    assert(nullptr != PrMeasureTrigStatusStart);
    assert(nullptr != PrMeasureTrigStatusStep);
    assert(nullptr != PrMeasureMode);
    assert(nullptr != PrMeasureDelay);
    assert(nullptr != PrMeasureSamples);
    assert(nullptr != PrVis72TmuMeasureMode);
    assert(nullptr != PrGateState);
    assert(nullptr != PrConnectPath);
    assert(nullptr != PrHSConnectMode);
    assert(nullptr != PrIClampMin);
    assert(nullptr != PrIClampMax);
    assert(nullptr != PrMeasureVRange);

    m_Criteria_MIRange.AddInt   ((int)CRITERIA_ID_MI_FORCE_TYPE,        UTL_CRITERION_SCALAR,   PrForceType);
    m_Criteria_MIRange.AddInt   ((int)CRITERIA_ID_MI_FORCE_MODE,        UTL_CRITERION_SCALAR,   PrForceMode);
    m_Criteria_MIRange.AddDouble((int)CRITERIA_ID_MI_MEASURE_IRANGE,    UTL_CRITERION_SCALAR,   PrMeasureIRange);
    m_Criteria_MIRange.AddDouble((int)CRITERIA_ID_MI_MEASURE_IRANGE_CACHE,    UTL_CRITERION_SCALAR,   PrMeasureIRange);
    m_Criteria_MIRange.AddInt   ((int)CRITERIA_ID_MI_NUM_SLAVES,        UTL_CRITERION_SCALAR,   PrNumSlaves);
    m_Criteria_MIRange.AddDouble((int)CRITERIA_ID_MI_CLAMP_MIN,         UTL_CRITERION_SCALAR,   PrIClampMin);
    m_Criteria_MIRange.AddDouble((int)CRITERIA_ID_MI_CLAMP_MAX,         UTL_CRITERION_SCALAR,   PrIClampMax);
    m_Criteria_MIRange.AddDouble((int)CRITERIA_ID_MI_COMP_CLOAD,        UTL_CRITERION_SCALAR,   PrCompensationVCLoad);
    m_Criteria_MIRange.AddInt   ((int)CRITERIA_ID_MI_COMP_TYPE,         UTL_CRITERION_SCALAR,   PrCompensationVType);
    m_Criteria_MIRange.AddInt   ((int)CRITERIA_ID_MI_TMU_MMODE,         UTL_CRITERION_SCALAR,   PrVis72TmuMeasureMode);
    m_Criteria_MIRange.AddInt   ((int)CRITERIA_ID_MI_GATE_STATE,        UTL_CRITERION_SCALAR,   PrGateState);
    m_Criteria_MIRange.AddInt   ((int)CRITERIA_ID_MI_CONNECT_PATH,      UTL_CRITERION_SCALAR,   PrConnectPath);
    m_Criteria_MIRange.AddInt   ((int)CRITERIA_ID_MI_CONNECT_MODE,      UTL_CRITERION_SCALAR,   PrHSConnectMode);

    m_Criteria_MVRange.AddInt   ((int)CRITERIA_ID_MV_ACCURACY,          UTL_CRITERION_SCALAR,   PrVIAccuracy);
    m_Criteria_MVRange.AddDouble((int)CRITERIA_ID_MV_MEASURE_VRANGE,    UTL_CRITERION_SCALAR,   PrMeasureVRange);
    m_Criteria_MVRange.AddInt   ((int)CRITERIA_ID_MV_NUM_SLAVES,        UTL_CRITERION_SCALAR,   PrNumSlaves);
    
    m_Criteria_StartMeas.AddInt      ((int)CRITERIA_ID_STARTM_CONFIG,     UTL_CRITERION_SCALAR, PrMeasureConfig);
    m_Criteria_StartMeas.AddInt      ((int)CRITERIA_ID_STARTM_MODE,       UTL_CRITERION_SCALAR, PrMeasureMode);
    m_Criteria_StartMeas.AddUnsigned ((int)CRITERIA_ID_STARTM_SAMPLES,    UTL_CRITERION_SCALAR, PrMeasureSamples);
    m_Criteria_StartMeas.AddDouble   ((int)CRITERIA_ID_STARTM_DELAY,      UTL_CRITERION_SCALAR, PrMeasureDelay);
    m_Criteria_StartMeas.AddUnsigned ((int)CRITERIA_ID_STARTM_AVGCOUNT,   UTL_CRITERION_SCALAR, PrMeasureAvgCount);
    m_Criteria_StartMeas.AddInt      ((int)CRITERIA_ID_STARTM_NUM_SLAVES, UTL_CRITERION_SCALAR, PrNumSlaves);
    m_Criteria_StartMeas.AddInt      ((int)CRITERIA_ID_STARTM_TRIG_START, UTL_CRITERION_SCALAR, PrMeasureTrigStatusStart);
    m_Criteria_StartMeas.AddInt      ((int)CRITERIA_ID_STARTM_TRIG_STEP,  UTL_CRITERION_SCALAR, PrMeasureTrigStatusStep);
    
    m_Criteria_MeasureSamples.AddUnsigned ((int)CRITERIA_ID_MEASURE_SAMPLES_SAMPLES, UTL_CRITERION_SCALAR, PrMeasureSamples);
    m_Criteria_MeasureSamples.AddInt      ((int)CRITERIA_ID_MEASURE_SAMPLES_NUM_SLAVES, UTL_CRITERION_SCALAR, PrNumSlaves);
}

VIS72_VI_ADMIN* VIS72_VI_MEASURE_SETUP::GetAdmin()
{
    assert (NULL !=m_pAdmin);
    return m_pAdmin;
}

bool VIS72_VI_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
    std::stringstream s;
    switch (st.Task) 
    {
        case UTL_VI_MEASURE_START_TASK:
        {
            // here we need to check the pin and make sure they are from the same board.
            VIMeasureTypeM1D measType( pins.GetNumPins(), VIMeasureTypeM(st.MeasType));
            if (!propMgr->ValidateProperty(VI_PR_MEASURE_TYPE, pins, measType))
            {
                return false;
            }
            if (!propMgr->ValidateProperty(VI_PR_MEASURE_MODE, pins, st.MeasMode))
            {
                return false;
            }
            if (st.MeasType == VI_MEASURE_I) 
            {
                //no validate for IRange in case of check multiple properties needs 
                //to be checked
            } 
            else 
            {
                if((st.Range != UTL_VOID) && (!propMgr->ValidateProperty(VI_PR_MEASURE_VRANGE, pins, st.Range)))
                {
                      return false;
                }
            }
            if((st.Samples != UTL_VOID) && (!propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, st.Samples)))
            {
                return false;
            }
            if((st.SamplesAverageCount != UTL_VOID) && (!propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, pins, st.SamplesAverageCount)))
            {
                return false;
            }
            if((st.Delay != UTL_VOID) && (!propMgr->ValidateProperty(VI_PR_MEASURE_DELAY, pins, st.Delay)))
            {
                return false;
            }

            break;
        }
        case UTL_VI_ATOMIC_MEASURE_START_TASK:
        {
            VIMeasureTypeM1D measType( pins.GetNumPins(), VIMeasureTypeM(st.MeasType));
            if (!propMgr->ValidateProperty(VI_PR_MEASURE_TYPE, pins, measType))
            {
                // unreachable: measType passed either VI_MEASURE_V or VI_MEASURE_I
                return false;
            }
            if (!propMgr->ValidateProperty(VI_PR_MEASURE_MODE, pins, st.MeasMode))
            {
                return false;
            }
            break;
        }
        case UTL_VI_MEASURE_VRANGE_TASK:
        {
            //just the v range is passed in isn't this validated by the add constraints?
            if (!propMgr->ValidateProperty(VI_PR_MEASURE_VRANGE, pins, st.Range))
            {
                return false;
            }
            break;
        }
        case UTL_VI_MEASURE_IRANGE_TASK:
        {
            //no validate for IRange in case of check multiple properties needs 
            //to be checked
            break;
        }
        case UTL_VI_MEASURE_SAMPLES_TASK:
        {
            if (!propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, st.Samples))
            {
                return false;
            }
            break;
        }
        case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
        {
            if (!propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, pins, st.SamplesAverageCount))
            {
                return false;
            }
            break;
        }
        case UTL_VI_MEASURE_DELAY_TASK:
        {
            if (!propMgr->ValidateProperty(VI_PR_MEASURE_DELAY, pins, st.Delay))
            {
                return false;
            }
            break;
        }
        case UTL_VI_MEASURE_FILTER_TASK:
        case UTL_VI_MEASURE_VAVERAGE_TASK:
        case UTL_VI_MEASURE_VSAMPLES_TASK:
        case UTL_VI_MEASURE_IAVERAGE_TASK:
        case UTL_VI_MEASURE_ISAMPLES_TASK:
            break;
        case UTL_VI_MEASURE_START_DIFF_TASK: 
        case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK: 
        case UTL_VI_MEASURE_VDIFF_AVERAGE_TASK:
        case UTL_VI_MEASURE_VDIFF_SAMPLES_TASK:
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Measure Differential is not supported on the PMVI.";
            UTL_ReportError(
                UTL_ERR_INVALID_SETUP,
                s.str().c_str(),
                *propMgr->GetCurrentPins(),
                NO_SITES,
                UTL_VOID,
                __FILE__,
                __LINE__);
            return false;
        default:
            // unreachable: no other tasks would be
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported API (PMVI_VI_MEASURE_SETUP)";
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

void VIS72_VI_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    utl_IPinMLIter pinItr = pins.Begin();
    if (pinItr.End()) {
        return; // if no valid pins, return/skip creating data iterators using it
    }

    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
    std::stringstream s;
    switch ( st.Task )
    {
        case UTL_VI_MEASURE_START_TASK:
            if (VI_MEASURE_I == st.MeasType)
            {
                VIForceTypeM1D forceTypeM1D (pins.GetNumPins());
                bool forceTypeIsScalar = PrForceType->GetScalar(pins, forceTypeM1D);
                if (forceTypeIsScalar)
                {
                     // ForceType is scalar
                    VI_FORCE_TYPE forceType = static_cast<VI_FORCE_TYPE>(forceTypeM1D.GetScalarValue());

                    if (VI_FORCE_V == forceType)
                    {
                        //The force mode for all channels is ForceV so able to set Measure Irange
                        SetMeasureIRange(pins, st);
                    }
                    else
                    {
                        // Force Range and or measure range are not scalar
                        utl_IPinMLIter piter;
                        utl_IRFloatM1DIter  rangeIter (st.Range, piter);
                        for (piter = pins.Begin(); !piter.End(); ++piter)
                        {
                            double fi_range = PrIForceRange->GetCache(piter->GetInstance());
                            if (((0 < *rangeIter) && (*rangeIter > fi_range)) ||
                                ((0 > *rangeIter) && (*rangeIter < fi_range)) )
                            {
                                // Measure range doesn't match with force range
                                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Measure current range outside force current range.";
                                UTL_ReportError(
                                    UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    s.str().c_str(),
                                    *propMgr->GetCurrentPins(),
                                    NO_SITES,
                                    FloatS(*rangeIter),
                                    __FILE__,
                                    __LINE__);
                                return;
                            }
                        }

                    }
                }
                else
                {
                    // Force type is not scalar
                    s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Not possible to start measure on both ForceI and ForceV pins.";
                    UTL_ReportError(
                        UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        s.str().c_str(),
                        *propMgr->GetCurrentPins(),
                        NO_SITES,
                        FloatS(0.0),
                        __FILE__,
                        __LINE__);
                    return;
                }
                PrMeasureIBool->SetCache(true);
            }
            StartMeasure(pins, st);
            break;
        case UTL_VI_ATOMIC_MEASURE_START_TASK:
            StartAtomicMeasure(pins, st, false);
            break;
        case UTL_VI_MEASURE_START_DIFF_TASK:        /* FALL THROUGH */
        case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK: /* FALL THROUGH */
        case UTL_VI_MEASURE_VDIFF_AVERAGE_TASK:     /* FALL THROUGH */
        case UTL_VI_MEASURE_VDIFF_SAMPLES_TASK:
            // unreachable: caught by Validate 
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Measure Differential is not supported on the PMVI.";
            UTL_ReportError(
                UTL_ERR_INVALID_SETUP,
                s.str().c_str(),
                *propMgr->GetCurrentPins(),
                NO_SITES,
                UTL_VOID,
                __FILE__,
                __LINE__);
            break;
        case UTL_VI_MEASURE_VRANGE_TASK:
            SetMeasureVRange(pins, st);
            break;
        case UTL_VI_MEASURE_IRANGE_TASK:
            SetMeasureIRange(pins, st);
            break;
        case UTL_VI_MEASURE_SAMPLES_TASK:
            SetMeasureSamples(pins, st);
            break;
        case UTL_VI_MEASURE_DELAY_TASK:
            SetMeasureDelay(pins, st);
            break;
        case UTL_VI_MEASURE_VAVERAGE_TASK:
            if (UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) 
            {
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Measure VAverage not supported in bus sequences.";
                UTL_ReportError(
                    UTL_ERR_GENERIC_CRITICAL,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    UTL_VOID,
                    __FILE__,
                    __LINE__);
                break;
            }
            // clear samples is already done in calling driver
            // wait for busy is already called in the read function
            StartAtomicMeasure(pins, st, true);
            break;
        case UTL_VI_MEASURE_VSAMPLES_TASK:
            if (UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) 
            {
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Measure VSamples not supported in bus sequences.";
                UTL_ReportError(
                    UTL_ERR_GENERIC_CRITICAL ,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    UTL_VOID,
                    __FILE__,
                    __LINE__);
                break;
            }
            // clear samples is already done in calling driver
            // wait for busy is already called in the read function
            StartAtomicMeasure(pins, st, true);
            break;
        case UTL_VI_MEASURE_IAVERAGE_TASK:
            if (UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) 
            {
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Measure IAverage not supported in bus sequences.";
                UTL_ReportError(
                    UTL_ERR_GENERIC_CRITICAL ,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    UTL_VOID,
                    __FILE__,
                    __LINE__);
                break;
            }
            // clear samples is already done in calling driver
            // wait for busy is already called in the read function
            StartAtomicMeasure(pins, st, true);
            PrMeasureIBool->SetCache(true);
            break;
        case UTL_VI_MEASURE_ISAMPLES_TASK:
            if (UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) 
            {
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Measure VSamples not supported in bus sequences.";
                UTL_ReportError(
                    UTL_ERR_GENERIC_CRITICAL ,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    UTL_VOID,
                    __FILE__,
                    __LINE__);
                break;
            }
            // clear samples is already done in calling driver
            // wait for busy is already called in the read function
            StartAtomicMeasure(pins, st, true);
            PrMeasureIBool->SetCache(true);
            break;
        case UTL_VI_MEASURE_FILTER_TASK:
            break;
        case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
            SetSamplesAverageCount(pins, st);
            break;
        case UTL_VI_MEASURE_NUM:
            // unreachable: nobody calls this task 
            break;
        default:
            break;
    }
}


void VIS72_VI_MEASURE_SETUP::SetMeasureVRangeInternal(UTL_SERIALIZER_PHX_ITER& iter, bool valuesFromCache)
{
    double mvrange = iter.GetNewDoubleValue(CRITERIA_ID_MV_MEASURE_VRANGE);
    UTL::VI_ACCURACY_MODE acc_mode;
    acc_mode = (valuesFromCache) ? static_cast<UTL::VI_ACCURACY_MODE>(iter.GetOldIntValue(CRITERIA_ID_MV_ACCURACY)) : static_cast<UTL::VI_ACCURACY_MODE>(iter.GetNewIntValue(CRITERIA_ID_MV_ACCURACY));
    int numSlaves = iter.GetOldIntValue(CRITERIA_ID_MV_NUM_SLAVES);
    //LTXC::Core::HWContext::getCurrentThreadHWContext().getCOut() << iter.GetResource() << " [ " << iter.GetResource().getNumResourceItems() << " ]" << std::endl;

    LTXC::Core::Register& HWregister = iter.GetRegister();
    if (numSlaves > 0)
    {
        HWregister.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));  // Selects bus of primary and slave.
    }

    unsigned int regval = 0;
    
    if(VI_ACCURACY_HIGH == acc_mode)
    {
        if(VIS72::VI::MAX_V_PVMMV0 < mvrange)
        { // Not the 6V range
            regval = PVM_SETTLING_DELAY_RANGE;
        }
        regval |= PVM_SETTLING_DELAY_RANGE_WE;
        HWregister.write(PVM_SETTLING_DELAY, regval);
    }
    else
    {
        if(VIS72::VI::MAX_V_MV0 < mvrange) //20V range
        {
            // set MEASOUT in x0.2/x20
            HWregister.write(AD5560_SYS_CTRL,
                             AD5560::AD5560_SYS_CTRL_GAIN_2 |
                             AD5560_SYS_CTRL_GAIN_WE);
        }
        else // 10V range
        {
            //set MEASOUT in x1/x20
            HWregister.write(AD5560_SYS_CTRL,
                             AD5560::AD5560_SYS_CTRL_GAIN_0 |
                             AD5560_SYS_CTRL_GAIN_WE);
        }
        
        // always set the DPS ADC in the 10V range
        // it is by default set
        regval = DPS_SETTLING_DELAY_RANGE | DPS_SETTLING_DELAY_RANGE_WE;
        HWregister.write(DPS_SETTLING_DELAY, regval);
    }
}

void VIS72_VI_MEASURE_SETUP::SetMeasureVRange(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
    FloatM1D newval_vrange(pins.GetNumPins());

    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter new_vrange_iter(newval_vrange, pinItr);
    utl_IRFloatM1DIter val_iter(st.Range, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
    {
        UTL::VI_ACCURACY_MODE acc_mode = PrVIAccuracy->GetCache((*pinItr).GetInstance());

        if(!VIS72_VI_SUPPORT::PromoteMeasureVoltageRange(
                (VI_ACCURACY_HIGH == acc_mode),
                *val_iter,
                *new_vrange_iter))
        {
            // unreachable: caught by Validate 
            std::stringstream s;
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Measure voltage range outside allowed range.";
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                s.str().c_str(),
                *propMgr->GetCurrentPins(),
                NO_SITES,
                FloatS(st.Range.GetScalarValue()),
                __FILE__,
                __LINE__);
            return;
        }
    }

    UTL_SERIALIZER serializer (pins, m_Criteria_MVRange);
    serializer.SetDouble(CRITERIA_ID_MV_MEASURE_VRANGE, newval_vrange);
    UTL_SERIALIZER_PHX_ITER iter(serializer);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        // true -> read the accuracy from the cache
        SetMeasureVRangeInternal(iter, true);
    }
    /* CheckPowerOverload is not necessary. We will change register 
     * AD5560_SYS_CTRL.GAIN. But we will change between GAIN_0 and GAIN_2
     * for both settings the MI gain is 20, so there is no parameter changed
     * which influenced the power overload. We will not check because this will 
     * cause a wait for ready.
     */
}

bool VIS72_VI_MEASURE_SETUP::CheckValues_SetMeasureIRange(const utl_IPinMLIter& pinItr, bool IsCalledFromMclExecutive, double user_irange, double& new_irange, int& new_forcemode)
{
    
    int   instance                          = pinItr->GetInstance();
    const VI_FORCE_TYPE forcetype           = PrForceType->GetCache(instance);
    const VIS72_VI_FORCE_MODE old_forcemode = PrForceMode->GetCache(instance);
    const double vforce_value               = PrVForce->GetCache(instance);
    const int numSlaves                     = PrNumSlaves->GetCache(instance);
    const double old_irange                 = PrMeasureIRange->GetCache(instance);

    // double check on force type
    if((VI_FORCE_V != forcetype) && (VI_FORCE_I != forcetype))
    {
        // unreachable: no other forcetypes would be
        std::stringstream s;
        utl_HWAttr hwAttr(pinItr->GetHardwareType());
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": Unexpected Force Type, ForceI type in ForceV mode";
        UTL_ReportError(
            UTL_ERR_INTERNAL,
            s.str().c_str(),
            *propMgr->GetCurrentPins(),
            NO_SITES,
            EnumS<VI_FORCE_TYPE>(forcetype),
            __FILE__,
            __LINE__);
        return false;
    }

    if(!VIS72_VI_SUPPORT::PromoteMeasureCurrentRange(
            forcetype,
            user_irange,
            new_irange,
            1 + numSlaves))
    {
        std::stringstream s;
        utl_HWAttr hwAttr(pinItr->GetHardwareType());
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": Measure current range outside allowed range.";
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

    bool ungangSlaves((numSlaves>0) && (new_irange <= VIS72::VI::MAX_I_FV2));

    new_forcemode = VIS72_VI_SUPPORT::GetForceModeByIRange(
            forcetype,
            new_irange,
            ungangSlaves ? 1 : (1 + numSlaves)); // if ungang slaves don't use slaves

    // make sure we are not trying to switch between force modes
    if(((VI_FORCE_V == forcetype) && (VIS72_VI_FI0 <= new_forcemode)) ||
            ((VI_FORCE_I == forcetype) && (VIS72_VI_FI0 > new_forcemode)))
    {
        // unreachable: switch would not happened in this time
        std::stringstream s;
        utl_HWAttr hwAttr(pinItr->GetHardwareType());
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": Unexpected new Force Mode (FV/SI measure range mix up)";
        UTL_ReportError(
                UTL_ERR_INTERNAL,
                s.str().c_str(),
                *propMgr->GetCurrentPins(),
                NO_SITES,
                EnumS<VIS72_VI_FORCE_MODE>(new_forcemode),
                __FILE__,
                __LINE__);
        return false;
    }

    switch(old_forcemode)
    {
        case VIS72_VI_FV0:  // (-2.5V/-0.1A ... +2.5V / 1A)
            // allowed to switch up
            break;
        case VIS72_VI_FV1:  // (-2.5V/-0.1A ... +6V / 0.5A)
        {
            // if we are switching down, make sure the voltage stays within the new range
            if((VIS72_VI_FV0 == new_forcemode) && (VIS72::VI::MAX_V_FV0 < vforce_value))
            {
                if(IsCalledFromMclExecutive)
                {
                    // override the user settings
                    new_irange = VIS72::VI::MAX_I_FV1;
                    new_forcemode = VIS72_VI_FV1;
                }
                else
                {
                    std::stringstream s;
                    utl_HWAttr hwAttr(pinItr->GetHardwareType());
                    s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": While setting the new IMeasure range of 1A, the VForce range is automatically adjusted. This causes the programmed VForce value to be outside the new VForce range";
                    UTL_ReportError(
                            UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                            s.str().c_str(),
                            *propMgr->GetCurrentPins(),
                            UTL::NO_SITES, 
                            "Property", this->GetName(), 
                            "Programmed VForce value", FloatS(vforce_value), 
                            "New VForce range min", FloatS(VIS72::VI::MIN_V_FV), 
                            "New VForce range max", FloatS(VIS72::VI::MAX_V_FV0), 
                            __FILE__, 
                            __LINE__);
                    return false;
                }
            }
            break;
        }
        case VIS72_VI_FV2:  // (-2.5V/-25mA ... +20V / 25mA)
            /* FALL THROUGH */
        case VIS72_VI_FV3:  // (-2.5V/-2.5mA ... +20V / 2.5mA)
            /* FALL THROUGH */
        case VIS72_VI_FV4:  // (-2.5V/-250uA ... +20V / 250uA)
            /* FALL THROUGH */
        case VIS72_VI_FV5:  // (-2.5V/-25uA ... +20V / 25uA)
            /* FALL THROUGH */
        case VIS72_VI_FV6:  // (-2.5V/-5uA ... +20V / 5uA)
        {
            // if we are switching down, make sure the voltage stays within the new range
            if((VIS72_VI_FV0 == new_forcemode) && (VIS72::VI::MAX_V_FV0 < vforce_value))
            {
                if(IsCalledFromMclExecutive)
                {
                    // override the user settings
                    new_irange = VIS72::VI::MAX_I_FV2;
                    new_forcemode = VIS72_VI_FV2;
                }
                else
                {
                    std::stringstream s;
                    utl_HWAttr hwAttr(pinItr->GetHardwareType());
                    s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": While setting the new IMeasure range of 1A, the VForce range is automatically adjusted. This causes the programmed VForce value to be outside the new VForce range";
                    UTL_ReportError(
                            UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                            s.str().c_str(),
                            *propMgr->GetCurrentPins(),
                            UTL::NO_SITES, 
                            "Property", this->GetName(), 
                            "Programmed VForce value", FloatS(vforce_value), 
                            "New VForce range min", FloatS(VIS72::VI::MIN_V_FV), 
                            "New VForce range max", FloatS(VIS72::VI::MAX_V_FV0), 
                            __FILE__, 
                            __LINE__);
                    return false;
                }
            }
            if((VIS72_VI_FV1 == new_forcemode) && (VIS72::VI::MAX_V_FV1 < vforce_value))
            {
                if(IsCalledFromMclExecutive)
                {
                    // override the user settings
                    new_irange = VIS72::VI::MAX_I_FV2;
                    new_forcemode = VIS72_VI_FV2;
                }
                else
                {
                    std::stringstream s;
                    utl_HWAttr hwAttr(pinItr->GetHardwareType());
                    s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": While setting the new IMeasure range of 500mA, the VForce range is automatically adjusted. This causes the programmed VForce value to be outside the new VForce range";
                    UTL_ReportError(
                            UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                            s.str().c_str(),
                            *propMgr->GetCurrentPins(),
                            UTL::NO_SITES, 
                            "Property", this->GetName(), 
                           "Programmed VForce value", FloatS(vforce_value), 
                            "New VForce range min", FloatS(VIS72::VI::MIN_V_FV), 
                            "New VForce range max", FloatS(VIS72::VI::MAX_V_FV1), 
                            __FILE__, 
                            __LINE__);
                    return false;
                }
            }
            break;
        }
        case VIS72_VI_FI0:  // 2.5V -1000mA
            /* FALL THROUGH */
        case VIS72_VI_FI1:  // 8V -200mA
            /* FALL THROUGH */
        case VIS72_VI_FI2:  // -2V 200mA
        {
            // cannot switch measure ranges while in SIMI mode
            // if not called from MclEx then generate an error if changed
            if(old_forcemode != new_forcemode)
            {
                if(IsCalledFromMclExecutive)
                {
                    // override the user settings
                    if(VIS72_VI_FI2 == old_forcemode)
                    {
                        new_irange = VIS72::VI::MAX_I_FI;
                    }
                    else if (VIS72_VI_FI1 == old_forcemode)
                    {
                        new_irange = VIS72::VI::MIN_I_FI1;
                    }
                    else
                    {
                        new_irange = VIS72::VI::MIN_I_FI0;
                    }
                    new_forcemode = old_forcemode;
                }
                else
                {
                    std::stringstream s;
                    utl_HWAttr hwAttr(pinItr->GetHardwareType());
                    s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": Measure current range can not be changed while in ForceI mode, change the ForceI range instead.";
                    UTL_ReportError(
                        UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        s.str().c_str(),
                        *propMgr->GetCurrentPins(),
                        NO_SITES,
                        FloatS(new_irange),
                        __FILE__,
                        __LINE__);
                    return false;
                }
            }
            break;
        }
        default:
        {
            std::stringstream s;
            utl_HWAttr hwAttr(pinItr->GetHardwareType());
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": Unexpected Force Mode";
            UTL_ReportError(
                UTL_ERR_INTERNAL,
                s.str().c_str(),
                *propMgr->GetCurrentPins(),
                NO_SITES,
                EnumS<VIS72_VI_FORCE_MODE>(old_forcemode),
                __FILE__,
                __LINE__);
            return false;
        }
    }

    // all exceptions checked, update the ForceV range value
    if(old_forcemode != new_forcemode)
    {
        switch(new_forcemode)
        {
            case VIS72_VI_FV0:  // (-2.5V/-0.1A ... +2.5V / 1A)
            {
                PrVForceRange->SetCache(instance, VIS72::VI::MAX_V_FV0);
                break;
            }
            case VIS72_VI_FV1:  // (-2.5V/-0.1A ... +6V / 0.5A)
            {
                PrVForceRange->SetCache(instance, VIS72::VI::MAX_V_FV1);
                break;
            }
            case VIS72_VI_FV2:  // (-2.5V/-25mA ... +20V / 25mA)
                /* FALL THROUGH */
            case VIS72_VI_FV3:  // (-2.5V/-2.5mA ... +20V / 2.5mA)
                /* FALL THROUGH */
            case VIS72_VI_FV4:  // (-2.5V/-250uA ... +20V / 250uA)
                /* FALL THROUGH */
            case VIS72_VI_FV5:  // (-2.5V/-25uA ... +20V / 25uA)
                /* FALL THROUGH */
            case VIS72_VI_FV6:  // (-2.5V/-5uA ... +20V / 5uA)
            {
                PrVForceRange->SetCache(instance, VIS72::VI::MAX_V_FV2);
                break;
            }
            case VIS72_VI_FI0:  // 2.5V -1000mA
            case VIS72_VI_FI1:  // 8V -200mA
            case VIS72_VI_FI2:  // -2V 200mA
                /* FALL THROUGH. SIMI-MI range will never get updated here */
            default:
                // nothing to update
                break;
        }
    }
    
    return true;
}

void VIS72_VI_MEASURE_SETUP::SetMeasureIRangeInternal(UTL_SERIALIZER_PHX_ITER& iter)
{
    int forceType       = iter.GetOldIntValue(CRITERIA_ID_MI_FORCE_TYPE);
    int forceMode       = iter.GetNewIntValue(CRITERIA_ID_MI_FORCE_MODE);
    int numSlaves       = iter.GetOldIntValue(CRITERIA_ID_MI_NUM_SLAVES);
    double iClampMinOld = iter.GetOldDoubleValue(CRITERIA_ID_MI_CLAMP_MIN);
    double iClampMaxOld = iter.GetOldDoubleValue(CRITERIA_ID_MI_CLAMP_MAX);
    int compensationTypeOld = iter.GetOldIntValue(CRITERIA_ID_MI_COMP_TYPE);
    double compensationCLoadOld = iter.GetOldDoubleValue(CRITERIA_ID_MI_COMP_CLOAD);
    int     tmu_mmode           = iter.GetOldIntValue(CRITERIA_ID_MI_TMU_MMODE);
    double measureIRangeNew = iter.GetNewDoubleValue(CRITERIA_ID_MI_MEASURE_IRANGE);
    double measureIRangeOld = iter.GetOldDoubleValue(CRITERIA_ID_MI_MEASURE_IRANGE_CACHE);
    bool useGangNew((measureIRangeNew>MAX_I_FV2) && (numSlaves>0));
    bool useGangOld((measureIRangeOld>MAX_I_FV2) && (numSlaves>0));
    LTXC::Core::Register& HWregister = iter.GetRegister();
    
    //gang again
    if ((!useGangOld)&&(useGangNew))
    {
        int gateState = iter.GetOldIntValue(CRITERIA_ID_MI_GATE_STATE);
        int connectPath = iter.GetOldIntValue(CRITERIA_ID_MI_CONNECT_PATH);
        int connectMode = iter.GetOldIntValue(CRITERIA_ID_MI_CONNECT_MODE);
        if (((gateState == VI_GATE_ON) || (gateState == VI_GATE_OFF_LOZ)) &&
            (connectPath == VI_TO_DUT) &&
            ((connectMode == VI_MODE_LOCAL) || (connectMode == VI_MODE_REMOTE)))
        {

            HWregister.write(AD5560_DPS_REG2, AD5560_DPS_REG2_SLAVE_MASTER_MI | AD5560_DPS_REG2_SLAVE_WE);
            std::map<int, LTXC::Core::Resource> rsrcMap;
            for(LTXC::Core::RsrcItemIter rsrciter(iter.GetResource()); !rsrciter.atEnd(); ++rsrciter)
            {
                int resourceNum = rsrciter.getRsrcId().getMask().first();
                for (int i=0; i<numSlaves+1; i++)
                {
                    rsrcMap[i] |= LTXC::Core::Resource(LTXC::Core::ResourceManager::Reference().getResourceId(resourceNum + i));
                }
            }
            //enable slaves again
            for (int i=1; i<(numSlaves+1); i++)
            {
                HWregister.setResource(rsrcMap[i]);
                HWregister.write(AD5560_DPS_REG2, AD5560_DPS_REG2_SLAVE_WE | AD5560_DPS_REG2_SLAVE_SLAVE_FI);
                HWregister.write(AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);  //AD5560_SW_INH:1)
                VIS72_VI_SUPPORT::WaitForReady(iter.GetIPinML());
            }
            HWregister.setResource(rsrcMap[0]);//select masters again
        }
    }

    // Set new compensation settings to master channels only
    VIS72_VI_SUPPORT::COMP_REG_CONTENT_STRUCT regs;
    VIS72_VI_SUPPORT::DetermineCompRegisterSettings (forceMode, useGangNew ? numSlaves : 0, compensationTypeOld, compensationCLoadOld, regs);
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

    unsigned int iClampMinRegVal, iClampMaxRegVal;
    unsigned int numSlavesClamp(useGangNew ? numSlaves : 0);
    VIS72_VI_SUPPORT::CalculateClamps(iClampMinOld, iClampMaxOld, numSlavesClamp, forceMode, iClampMinRegVal, iClampMaxRegVal);

    if (measureIRangeNew > measureIRangeOld)
    {
        HWregister.write (AD5560_CLL_DAC_X1, iClampMinRegVal);
        HWregister.write (AD5560_CLH_DAC_X1, iClampMaxRegVal);
    }

    if (numSlaves > 0)
    {
        HWregister.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));  // Selects bus of primary and slave.
    }

    int reg_val = AD5560::AD5560_DPS_REG1_I_25MA;
    
    if(VI_FORCE_V == forceType) // DPS MI
    {
        switch(forceMode)
        {
        case VIS72_VI_FV0:  // (-2.5V/-0.1A ... +2.5V / 1A)
            reg_val = AD5560::AD5560_DPS_REG1_I_1A;       break;
        case VIS72_VI_FV1:  // (-2.5V/-0.1A ... +6V / 0.5A)
            reg_val = AD5560::AD5560_DPS_REG1_I_500MA;    break;
        case VIS72_VI_FV2:  // (-2.5V/-25mA ... +20V / 25mA)
            reg_val = AD5560::AD5560_DPS_REG1_I_25MA;     break;
        case VIS72_VI_FV3:  // (-2.5V/-2.5mA ... +20V / 2.5mA)
            reg_val = AD5560::AD5560_DPS_REG1_I_2_5MA;    break;
        case VIS72_VI_FV4:  // (-2.5V/-250uA ... +20V / 250uA)
            reg_val = AD5560::AD5560_DPS_REG1_I_250UA;    break;
        case VIS72_VI_FV5:  // (-2.5V/-25uA ... +20V / 25uA)
            reg_val = AD5560::AD5560_DPS_REG1_I_25UA;     break;
        case VIS72_VI_FV6:  // (-2.5V/-5uA ... +20V / 5uA)
            reg_val = AD5560::AD5560_DPS_REG1_I_5UA;      break;
            break;
        case VIS72_VI_FI0:  // 2.5V -1000mA
            /* FALL THROUGH */
        case VIS72_VI_FI1:  // 8V -200mA
            /* FALL THROUGH */
        case VIS72_VI_FI2:  // -2V 200mA
            /* FALL THROUGH */
        default:
            // error already caught, just break
            // if we still get here the DPS 25mA range will be selected
            break;
        }
        HWregister.write (AD5560_DPS_REG1, AD5560::AD5560_DPS_REG1_CMP_I | AD5560_DPS_REG1_CMP_WE );
        HWregister.write(AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | reg_val);
        if(TMU_MEASURE_VOLTAGE == tmu_mmode)
        {   // restore the TMU measure mode if needed
            HWregister.write (AD5560_DPS_REG1, AD5560::AD5560_DPS_REG1_CMP_V | AD5560_DPS_REG1_CMP_WE );
        }

        //temp ungang
        if ((useGangOld)&&(!useGangNew))
        {
            std::map<int, LTXC::Core::Resource> rsrcMap;
            for(LTXC::Core::RsrcItemIter rsrciter(iter.GetResource()); !rsrciter.atEnd(); ++rsrciter)
            {
                int resourceNum = rsrciter.getRsrcId().getMask().first();
                for (int i=0; i<numSlaves+1; ++i)
                {
                    rsrcMap[i] |= LTXC::Core::Resource(LTXC::Core::ResourceManager::Reference().getResourceId(resourceNum + i));
                }
            }
            //disable slaves
            for (int i=numSlaves; i>0; --i)
            {
                HWregister.setResource(rsrcMap[i]);
                HWregister.write(AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);  //AD5560_SW_INH:0
                HWregister.write(AD5560_DPS_REG2, AD5560_DPS_REG2_SLAVE_WE | AD5560_DPS_REG2_SLAVE_MASTER_EXT);
                VIS72_VI_SUPPORT::WaitForReady(iter.GetIPinML());
            }
            // Turn ganging off on master
            HWregister.setResource(rsrcMap[0]);
            HWregister.write(AD5560_DPS_REG2, AD5560_DPS_REG2_SLAVE_WE | AD5560_DPS_REG2_SLAVE_MASTER_EXT);
        }

        //New Clamps should be written to masters only
        HWregister.setResource(iter.GetResource());  // Selects bus of masters.
        if (measureIRangeNew <= measureIRangeOld)
        {
            HWregister.write (AD5560_CLL_DAC_X1, iClampMinRegVal);
            HWregister.write (AD5560_CLH_DAC_X1, iClampMaxRegVal);
        }
    }

    // no point in writing the PCL range, this should be covered by setting the FI
    // the measure current range can not be different from the force current range
}

void VIS72_VI_MEASURE_SETUP::SetMeasureIRange(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
    bool isRedundant(true);
    
    utl_IPinMLIter pinItr = pins.Begin();
    utl_IRFloatM1DIter val_iter(st.Range, pinItr);
    
    double first_new_irange;
    int first_new_forcemode;
    
    if(!CheckValues_SetMeasureIRange(
            pinItr,
            st.IsCalledFromMclExecutive,
            *val_iter,
            first_new_irange,
            first_new_forcemode))
    {
        return;
    }
    
    FloatM1D new_irange(pins.GetNumPins(), first_new_irange);
    EnumM1D<VIS72_VI_FORCE_MODE> new_forcemode(pins.GetNumPins(), static_cast<VIS72_VI_FORCE_MODE>(first_new_forcemode));
    
    utl_IRWFloatM1DIter new_irange_iter(new_irange, pinItr);
    utl_IRWEnumM1DIter new_forcemode_iter(new_forcemode, pinItr);

    for (++pinItr; !pinItr.End(); ++pinItr)
    {
        double new_irange;
        int new_forcemode;
        
        if(!CheckValues_SetMeasureIRange(
            pinItr,
            st.IsCalledFromMclExecutive,
            *val_iter,
            new_irange,
            new_forcemode))
        {
            return;
        }
        
        if(first_new_irange != new_irange)
        {
            *new_irange_iter = new_irange;
        }
        
        if(first_new_forcemode != new_forcemode)
        {
            *new_forcemode_iter = static_cast<VIS72_VI_FORCE_MODE>(new_forcemode);
        }
    }
    
    // this section could be skipped if we could check redundancy in the above loop
    // need instance based cache dirty check to do that
    {
        UTL_SERIALIZER serializer (pins, m_Criteria_MIRange);
        serializer.SetDouble(CRITERIA_ID_MI_MEASURE_IRANGE, new_irange);
        serializer.SetInt(CRITERIA_ID_MI_FORCE_MODE, new_forcemode);
        UTL_SERIALIZER_PHX_ITER iter(serializer);

        for (iter.Begin(); !iter.End(); ++iter)
        {
            // properties not redundant
            isRedundant = false;
            SetMeasureIRangeInternal(iter);
        }

        if(!isRedundant)
        {
            //Check power overload
            VIS72_VI_SUPPORT::CheckPowerOverload(pins, "SetMeasureIRange");
        }
    }
}

bool VIS72_VI_MEASURE_SETUP::Checkvalues_StartAtomicMeasure(const utl_IPinMLIter& pinItr, int meas_type, int& new_meas_conf, double& maxMeasureDelay, int& sample_goal, double &minMeasureDelayReq)
{
    int instance = pinItr->GetInstance();
    unsigned int avgCount = PrMeasureAvgCount->GetCache(instance);
    unsigned int samples = PrMeasureSamples->GetCache(instance);
    double measureDelayPropVal = PrMeasureDelay->GetCache(instance);
    int trigStep = PrMeasureTrigStatusStep->GetCache(instance);
    int trigStart = PrMeasureTrigStatusStart->GetCache(instance);
    double measureDelayMinimalReq = 0.0;
    
    if((CONNECT_ON == trigStep) || (CONNECT_ON == trigStart))
    {
        sample_goal = GOAL_TRIGGER;
    }
    else
    {
        if((1 < samples) && (1 == avgCount))
        {
            sample_goal = GOAL_XMORF_SAMPLE;
        }
        else if(1 < samples)
        {
            sample_goal = GOAL_MULTI_SAMPLE;
        }
        else
        {
            sample_goal = GOAL_SINGLE_SAMPLE;
        }
    }
        
    if (VI_MEASURE_I == meas_type)
    {
        if(VI_FORCE_I == PrForceType->GetCache(instance))
        {
            new_meas_conf = VIS72_VI_MEASURE_CONF_PCL_MI;
            measureDelayMinimalReq = VIS72_VI_SUPPORT::MEAS_DELAY_PCL(avgCount);
        }
        else
        {
            new_meas_conf = VIS72_VI_MEASURE_CONF_DPS_MI;
            measureDelayMinimalReq = VIS72_VI_SUPPORT::MEAS_DELAY_DPS(avgCount);
        }
        double measureDelay = (measureDelayMinimalReq>measureDelayPropVal) ? measureDelayMinimalReq : measureDelayPropVal;
        // store the highest value for the measure delay
        if (measureDelay > maxMeasureDelay)
        {
            maxMeasureDelay = measureDelay;
        }
    }
    else // VI_MEASURE_V
    {
        if(VI_ACCURACY_HIGH == PrVIAccuracy->GetCache(instance))
        {
            if(MAX_V_PVMMV0 < PrMeasureVRangePVM->GetCache(instance))
            {
                new_meas_conf = VIS72_VI_MEASURE_CONF_PVM_MV_20V;
            }
            else
            {
                new_meas_conf = VIS72_VI_MEASURE_CONF_PVM_MV_6V;
            }
            measureDelayMinimalReq = VIS72_VI_SUPPORT::MEAS_DELAY_PVM(avgCount);
        }
        else
        {
            if(MAX_V_MV0 < PrMeasureVRangeADC->GetCache(instance))
            {
                new_meas_conf = VIS72_VI_MEASURE_CONF_DPS_MV_20V;
            }
            else
            {
                new_meas_conf = VIS72_VI_MEASURE_CONF_DPS_MV_10V;
            }
            measureDelayMinimalReq = VIS72_VI_SUPPORT::MEAS_DELAY_DPS(avgCount);
        }
        double measureDelay = (measureDelayMinimalReq>measureDelayPropVal) ? measureDelayMinimalReq : measureDelayPropVal;
        // store the highest value for the measure delay
        if (measureDelay > maxMeasureDelay)
        {
            maxMeasureDelay = measureDelay;
        }
    }
    minMeasureDelayReq = measureDelayMinimalReq;
    return true;
}

void VIS72_VI_MEASURE_SETUP::StartAtomicMeasureInternal(UTL_SERIALIZER_PHX_ITER& iter, bool valuesFromCache, bool ignore_triggers, bool multisample, unsigned int eventTimerValue, double minMeasureDelayReq, bool needExtraDelay)
{
    VI_MEASURE_MODE modeNew = static_cast<VI_MEASURE_MODE>(iter.GetNewIntValue(CRITERIA_ID_STARTM_MODE));
    unsigned int samplesOld = iter.GetOldUnsignedValue(CRITERIA_ID_STARTM_SAMPLES);

    // when we get here, the pins are not configured for the mode that we want them in
    // update the settings for this mode
    // new measure config
    VIS72_VI_MEASURE_CONF config_new =
        static_cast<VIS72_VI_MEASURE_CONF>
        (iter.GetNewIntValue(CRITERIA_ID_STARTM_CONFIG));
    // average count
    int avg_count = (valuesFromCache) ? iter.GetOldIntValue(CRITERIA_ID_STARTM_AVGCOUNT) : iter.GetNewIntValue(CRITERIA_ID_STARTM_AVGCOUNT);
    // number of slaves
    int numSlaves = iter.GetOldIntValue(CRITERIA_ID_STARTM_NUM_SLAVES);
    CONNECT_STATE triggerStart;
    CONNECT_STATE triggerStep;

    if(ignore_triggers)
    {
        triggerStart = CONNECT_OFF;
        triggerStep = CONNECT_OFF;
    }
    else
    {
        triggerStart =
            static_cast<CONNECT_STATE>
            (iter.GetOldIntValue(CRITERIA_ID_STARTM_TRIG_START));
        triggerStep =
            static_cast<CONNECT_STATE>
            (iter.GetOldIntValue(CRITERIA_ID_STARTM_TRIG_STEP));
    }

    LTXC::Core::Register& reg(iter.GetRegister());
    if(numSlaves > 0)
    {
        reg.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));  // Selects bus of primary and slave.
    }

    // in case avgcount =1 and type is average use firmware average. Not valid when using triggers
    if(!multisample && (VI_MEASURE_AVERAGE == modeNew) && (MIN_MEASURE_SAMPLES_AVERAGE_COUNT == avg_count) && (CONNECT_OFF == triggerStep) && (CONNECT_OFF == triggerStart))
    {
        avg_count = samplesOld; // use average count instead of samples
        samplesOld = 1;         // only take 1 sample
    }

    // write the event timer in case more than one sample should be taken.
    if((1 < samplesOld) || (CONNECT_ON == triggerStart))
    {
        reg.write(EVENT_TIMER, (unsigned int)(eventTimerValue));
    }

    int reg_val = GetRegValueAvgCount(avg_count);

    switch(config_new)
    {
    case VIS72_VI_MEASURE_CONF_DPS_MV_10V:
        {
            // 10V range
            //set MEASOUT in x1/x20
            reg.write(AD5560_SYS_CTRL,
                      AD5560::AD5560_SYS_CTRL_GAIN_0 |
                      AD5560_SYS_CTRL_GAIN_WE);
            
            // Set AD5560 in MV mode
            reg.write(AD5560_DPS_REG1,
                      AD5560::AD5560_DPS_REG1_ME_ENABLE |  // enable MEASOUT
                      AD5560::AD5560_DPS_REG1_ME_V_SENSE | // using VSense
                      AD5560_DPS_REG1_ME_WE);
            
            reg_val <<= DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET;
            reg_val |= DPS_MEASURE_CONFIG_AVG_COUNT_WE;
            reg.write (DPS_MEASURE_CONFIG, reg_val);
            
            // start the measurement
            StartOrEnableMeasurement(START_DPS, samplesOld, triggerStart, triggerStep, reg, minMeasureDelayReq, needExtraDelay);
            break;                
        }
    case VIS72_VI_MEASURE_CONF_DPS_MV_20V:
        {
            //20V range
            //set MEASOUT in x0.2/x20
            reg.write(AD5560_SYS_CTRL,
                      AD5560::AD5560_SYS_CTRL_GAIN_2 |
                      AD5560_SYS_CTRL_GAIN_WE);
            
            // Set AD5560 in MV mode
            reg.write(AD5560_DPS_REG1,
                      AD5560::AD5560_DPS_REG1_ME_ENABLE |  // enable MEASOUT
                      AD5560::AD5560_DPS_REG1_ME_V_SENSE | // using VSense
                      AD5560_DPS_REG1_ME_WE);
            
            reg_val <<= DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET;
            reg_val |= DPS_MEASURE_CONFIG_AVG_COUNT_WE;
            reg.write (DPS_MEASURE_CONFIG, reg_val);
            
            // start the measurement
            StartOrEnableMeasurement(START_DPS, samplesOld, triggerStart, triggerStep, reg, minMeasureDelayReq, needExtraDelay);
            break;                
        }
    case VIS72_VI_MEASURE_CONF_PVM_MV_6V:
        {
            reg_val <<= PVM_MEASURE_CONFIG_AVG_COUNT_OFFSET;
            reg_val |= PVM_MEASURE_CONFIG_AVG_COUNT_WE;
            reg.write (PVM_MEASURE_CONFIG, reg_val);
            
            // 6V range
            reg.write(PVM_SETTLING_DELAY,
                      PVM_SETTLING_DELAY_RANGE_WE);
            
            // start the measurement
            StartOrEnableMeasurement(START_PVM, samplesOld, triggerStart, triggerStep, reg, minMeasureDelayReq, needExtraDelay);
            break;
        }
    case VIS72_VI_MEASURE_CONF_PVM_MV_20V:
        {
            reg_val <<= PVM_MEASURE_CONFIG_AVG_COUNT_OFFSET;
            reg_val |= PVM_MEASURE_CONFIG_AVG_COUNT_WE;
            reg.write (PVM_MEASURE_CONFIG, reg_val);
            
            //20V range
            reg.write(PVM_SETTLING_DELAY,
                      PVM_SETTLING_DELAY_RANGE |
                      PVM_SETTLING_DELAY_RANGE_WE);
            
            // start the measurement
            StartOrEnableMeasurement(START_PVM, samplesOld, triggerStart, triggerStep, reg, minMeasureDelayReq, needExtraDelay);
            break;
        }
    case VIS72_VI_MEASURE_CONF_DPS_MI:
        {
            // if the old config is DPS MV, we need to update the AD5560 settings as well
            // set MEASOUT in x0.2/x20
            reg.write(AD5560_SYS_CTRL,
                      AD5560::AD5560_SYS_CTRL_GAIN_2 |
                      AD5560_SYS_CTRL_GAIN_WE);
            
            // Set AD5560 in MI mode
            reg.write(AD5560_DPS_REG1,
                      AD5560::AD5560_DPS_REG1_ME_ENABLE |  // enable MEASOUT
                      AD5560::AD5560_DPS_REG1_ME_I_SENSE | // using ISense
                      AD5560_DPS_REG1_ME_WE);
            
            reg_val <<= DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET;
            reg_val |= DPS_MEASURE_CONFIG_AVG_COUNT_WE;
            reg.write (DPS_MEASURE_CONFIG, reg_val);
            
            // start the measurement
            StartOrEnableMeasurement(START_DPS, samplesOld, triggerStart, triggerStep, reg, minMeasureDelayReq, needExtraDelay);
            break;
        }
    case VIS72_VI_MEASURE_CONF_PCL_MI:
        {
            reg_val <<= PCL_MEASURE_CONFIG_AVG_COUNT_OFFSET;
            reg_val |= PCL_MEASURE_CONFIG_AVG_COUNT_WE;
            reg.write (PCL_MEASURE_CONFIG, reg_val);
            
            // start the measurement
            StartOrEnableMeasurement(START_PCL, samplesOld, triggerStart, triggerStep, reg, minMeasureDelayReq, needExtraDelay);
            break;
        }
    default:
        break;
        
    }
}

void VIS72_VI_MEASURE_SETUP::StartAtomicMeasure(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st, bool ignore_triggers)
{
    std::map<int,int> meas_goal;
    std::map<int,int>::iterator meas_goal_it;
            
    // Measure Voltage
    utl_IPinMLIter pinItr = pins.Begin();
    int first_new_meas_conf; 
    double maxMeasureDelay(0.0);
    double minMeasureDelayReq(0.0);
    int sample_goal;
    bool multisample(false);
    bool needExtraDelay(false);
        
    // other measure types are already checked in the validate so default to voltage and set when current is selected
    VI_MEASURE_TYPE meas_type(VI_MEASURE_V);
    if (((UTL_VI_ATOMIC_MEASURE_START_TASK == st.Task) && (VI_MEASURE_I == st.MeasType)) ||
            (UTL_VI_MEASURE_IAVERAGE_TASK == st.Task) ||
            (UTL_VI_MEASURE_ISAMPLES_TASK == st.Task))
    {
        PrMeasureIBool->SetCache(true);
        meas_type = VI_MEASURE_I;
    }
    
    if(!Checkvalues_StartAtomicMeasure(
                pinItr,
                meas_type,
                first_new_meas_conf, 
                maxMeasureDelay,
                sample_goal, minMeasureDelayReq))
    {

        // unreachable: Checkvalues_StartAtomicMeasure() always return true
        return;
    }
    VI_MEASURE_TYPE prev_meas_type(PrMeasureType->GetCache(pinItr->GetInstance()));
    if (prev_meas_type != meas_type)
        needExtraDelay = true;        
    
    int meas_goal_key = (pinItr->GetBoardSlot() * 10) + (pinItr->GetBoardChannel() % 8);
    
    meas_goal.insert(std::pair<int,int>(meas_goal_key, sample_goal));
    
    if( GOAL_MULTI_SAMPLE == sample_goal )
    {
        multisample = true;
    }
    
    EnumM1D<VIS72::VI::VIS72_VI_MEASURE_CONF> newval_meas_conf(pins.GetNumPins(), static_cast<VIS72::VI::VIS72_VI_MEASURE_CONF>(first_new_meas_conf));
    utl_IRWEnumM1DIter newval_meas_conf_iter(newval_meas_conf, pinItr);

    for (++pinItr ; !pinItr.End(); ++pinItr)
    {
        int new_meas_conf;
        if(!Checkvalues_StartAtomicMeasure(
                pinItr,
                meas_type,
                new_meas_conf, 
                maxMeasureDelay,
                sample_goal, minMeasureDelayReq))
        {
            // unreachable: Checkvalues_StartAtomicMeasure() always return true
            return;
        }
        if (!needExtraDelay) {
            VI_MEASURE_TYPE prev_meas_type(PrMeasureType->GetCache(pinItr->GetInstance()));
            if (prev_meas_type != meas_type)
                needExtraDelay = true;        
        }
        if(first_new_meas_conf != new_meas_conf)
        {
            *newval_meas_conf_iter = new_meas_conf;
        }
        
        meas_goal_key = (pinItr->GetBoardSlot() * 10) + (pinItr->GetBoardChannel() % 8);
        meas_goal_it = meas_goal.find(meas_goal_key);

        if(meas_goal.end() == meas_goal_it)
        {
            meas_goal.insert(std::pair<int,int>(meas_goal_key, sample_goal));
            if( GOAL_MULTI_SAMPLE == sample_goal )
            {
                multisample = true;
            }
        }
        else
        {
            // check if goals match
            int tmp_goal = meas_goal_it->second;
            bool goal_error = false;
            switch(tmp_goal)
            {
                case GOAL_SINGLE_SAMPLE:
                    if(GOAL_SINGLE_SAMPLE != sample_goal)   
                    {   
                        goal_error = true;  
                    }
                    break;
                case GOAL_XMORF_SAMPLE: 
                    // defined as multi sample with avg of 1
                    // but if there are no conflict can be a single sample with matching avg
                    switch(sample_goal)
                    {
                        case GOAL_SINGLE_SAMPLE:    /* FALL THROUGH */ 
                        case GOAL_XMORF_SAMPLE:     
                            // as long as we are single or xmorf setup we assume single
                            // when the user mixes single, xmorf and multiple an error will occur anyway
                            break;
                        case GOAL_MULTI_SAMPLE:     
                            // when we are mixing with multi sample pins, force multi sample, but not an error
                            multisample = true;     
                            meas_goal_it->second = GOAL_MULTI_SAMPLE;
                            break;
                        default:                    /* FALL THROUGH */
                        case GOAL_TRIGGER:
                            // conflict
                            goal_error = true;      break;
                    }
                    break;
                case GOAL_MULTI_SAMPLE:
                    // force multi sample
                    if(GOAL_XMORF_SAMPLE == sample_goal)   
                    {   
                        multisample = true;
                    }
                    // conflict with single and trigger
                    else if(meas_goal_it->second != sample_goal) 
                    {   
                        goal_error = true;  
                    }   
                    break;
                case GOAL_TRIGGER:
                    // conflict with all other modes
                    if(meas_goal_it->second != sample_goal) 
                    {   
                        goal_error = true;  
                    }   
                    break;
                default:                                        
                    goal_error = true;      
                    break;
            }

            if(goal_error)
            {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Measure setup error, cannot mix single sample, multi sample or triggered sampling on the same ADC.";
                UTL_ReportError(
                    UTL_ERR_GENERIC_CRITICAL,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    UTL_VOID,
                    __FILE__,
                    __LINE__);
            }
        }
    }
    
    // Extended validation: warning user if the programed measure delay is less than minimum required delay.
    if (UTL_DRIVER_MANAGER::IsExtendedValidation())
    {
        const double MIN_DELAY_PMVIx = VIS72_VI_SUPPORT::MEAS_DELAY_DPS(1);
        const double EPSILON = std::numeric_limits<double>::epsilon();

        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        {
            int instance = pinItr->GetInstance();
            double measureDelayPropVal = PrMeasureDelay->GetCache(instance);
            unsigned int avgCount = PrMeasureAvgCount->GetCache(instance);

            if ((measureDelayPropVal >= (MIN_DELAY_PMVIx - EPSILON) && measureDelayPropVal <= (MIN_DELAY_PMVIx + EPSILON)))
            {
                // The warning should be prevent if user selects the minimum period by passing UTL_VOID.
                continue;
            }

            if (maxMeasureDelay > measureDelayPropVal)
            {
                std::string targetAdc;
                if (meas_type == VI_MEASURE_I)
                {
                    if (VI_FORCE_I == PrForceType->GetCache(instance))
                    {
                        targetAdc = "PCL";
                    }
                    else
                    {
                        targetAdc = "DPS";
                    }
                }
                else
                {
                    if (VI_ACCURACY_HIGH == PrVIAccuracy->GetCache(instance))
                    {
                        targetAdc = "PVM";
                    }
                    else
                    {
                        targetAdc = "DPS";
                    }
                }
                
                std::ostringstream msg;
                msg << "PMVIx:" << " Warning: The user defined inter-sample measure delay for " 
                    << *propMgr->GetCurrentPins() << " is insufficient for " << targetAdc << " ADC measurement with sample average count of " << avgCount << ", "
                    << "as compared to one required by hardware.\n"
                    << "The minimum required inter-sample measure delay required by hardware is based on (a) measurement ADC usage (selected by accuracy mode) and (b) average count per sample. "
                    << "Refer to PMVIx Unison help section “Measurement Samples” for the calculation details.\n"
                    << "The hardware required minimum inter-sample measure delay is used.\n"
                    << "Pin: " << (*pinItr).GetPinName() << "\n"
                    << "User defined inter-sample measure delay for one or more pins(s): " << LTXC::Cosmos::SecondsValue(measureDelayPropVal) << "\n"
                    << "Hardware required minimum inter-sample measure delay: " << LTXC::Cosmos::SecondsValue(maxMeasureDelay);
                UTL_ReportExtValidationWarning(msg.str().c_str());
                return;
            }
        }
    }

    unsigned int eventTimerValue(maxMeasureDelay / EVENT_TIMER_LSB);

    // iterate over high and low accuracy
    // need them to be split up so we can configure the pins that need to be reconfigured
    UTL_SERIALIZER serializer (pins, m_Criteria_StartMeas);
    serializer.SetInt(CRITERIA_ID_STARTM_CONFIG, newval_meas_conf);

    VIMeasureModeM1D MeasModeM1D(pins.GetNumPins());
    if (UTL_VI_ATOMIC_MEASURE_START_TASK == st.Task)
    {
        serializer.SetInt(CRITERIA_ID_STARTM_MODE, st.MeasMode);
    }
    else
    {
        if((UTL_VI_MEASURE_VAVERAGE_TASK == st.Task) || (UTL_VI_MEASURE_IAVERAGE_TASK == st.Task))
        {
            MeasModeM1D = VI_MEASURE_AVERAGE;
        }
        else  // UTL_VI_MEASURE_VSAMPLES_TASK or UTL_VI_MEASURE_ISAMPLES_TASK
        {
            MeasModeM1D = VI_MEASURE_SAMPLES;
        }
        serializer.SetInt(CRITERIA_ID_STARTM_MODE, MeasModeM1D);
    }

    int icnt = 0;
    UTL_SERIALIZER_PHX_ITER iter(serializer);
    for (iter.Begin(); !iter.End(); ++iter)
    {
        // true -> read the average count from the cache
        StartAtomicMeasureInternal(iter, true, ignore_triggers, multisample, eventTimerValue, minMeasureDelayReq, needExtraDelay);
    }

    // Update the measure type cache to the measure type
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
    {
        PrMeasureType->SetCache(pinItr->GetInstance(), meas_type);
    }
    
    // update the cache if in offline mode
    if(VIS72_VI_SUPPORT::IsSim())
    {
        for(utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
        {
            int instance = piter->GetInstance();
            int samples = PrMeasureSamples->GetCache(instance);
            int count = PrMeasureCount->GetCache(instance);
            int avgcount = PrMeasureAvgCount->GetCache(instance);
            int mode = PrMeasureMode->GetCache(instance);
            CONNECT_STATE triggerStep = PrMeasureTrigStatusStep->GetCache(instance);
            CONNECT_STATE triggerStart = PrMeasureTrigStatusStart->GetCache(instance);
            if((VI_MEASURE_AVERAGE == mode) && (1 == avgcount) && (CONNECT_OFF == triggerStep) && (CONNECT_OFF == triggerStart))
            {
                PrMeasureCount->SetCache(instance, count + 1);
            }
            else
            {
                PrMeasureCount->SetCache(instance, count + samples);
            }
        }
    }
    /* CheckPowerOverload is not necessary. We will change register 
     * AD5560_SYS_CTRL.GAIN. But we will change between GAIN_0 and GAIN_2
     * for both settings the MI gain is 20, so there is no parameter changed
     * which influenced the power overload. We will not check because this will 
     * cause a wait for ready.
     */
}

bool VIS72_VI_MEASURE_SETUP::Checkvalues_StartMeasure(
        const utl_IPinMLIter& pinItr,
        int meas_type, 
        double user_range,
        int samples,
        int user_avg_count,
        double user_delay,
        int& new_meas_conf,
        int& new_avg_count,
        double& new_range,
        double& maxMeasureDelay,
        int& sample_goal,
        double &minMeasureDelayReq)
{
    int instance = pinItr->GetInstance();
    // for now force the invalid config which is a value that will never happen when set by the user
    PrMeasureConfig->SetCache(instance, VIS72_VI_MEASURE_CONF_INVALID);
    
    int trigStep = PrMeasureTrigStatusStep->GetCache(instance);
    int trigStart = PrMeasureTrigStatusStart->GetCache(instance);
    if(0 > samples)
    {
        samples = PrMeasureSamples->GetCache(instance);
    }
    double measureDelayMinimalReq(0.0);
    
    if (0 < user_avg_count)
    {
        int avgCount;
        for(int reg_val = 0; reg_val < 16; ++reg_val)
        {
            avgCount = (1 << reg_val);
            if(avgCount >= user_avg_count)
            {
                break;
            }
        }
        new_avg_count = avgCount;
    }
    else
    {
        new_avg_count = PrMeasureAvgCount->GetCache(instance);
    }
    
    if((CONNECT_ON == trigStep) || (CONNECT_ON == trigStart))
    {
        sample_goal = GOAL_TRIGGER;
    }
    else
    {
        if((1 < samples) && (1 == new_avg_count))
        {
            sample_goal = GOAL_XMORF_SAMPLE;
        }
        else if(1 < samples)
        {
            sample_goal = GOAL_MULTI_SAMPLE;
        }
        else
        {
            sample_goal = GOAL_SINGLE_SAMPLE;
        }
    }
    
    if(VI_MEASURE_I == meas_type)
    {
        if(VI_FORCE_I == PrForceType->GetCache(instance))
        {
            new_meas_conf = VIS72_VI_MEASURE_CONF_PCL_MI;
            measureDelayMinimalReq = VIS72_VI_SUPPORT::MEAS_DELAY_PCL(new_avg_count);
        }
        else
        {
            new_meas_conf = VIS72_VI_MEASURE_CONF_DPS_MI;
            measureDelayMinimalReq = VIS72_VI_SUPPORT::MEAS_DELAY_DPS(new_avg_count);
        }
        double measureDelay = (measureDelayMinimalReq>user_delay) ? measureDelayMinimalReq : user_delay;
        // store the highest value for the measure delay
        if (measureDelay > maxMeasureDelay)
        {
            maxMeasureDelay = measureDelay;
        }        
    }
    else // VI_MEASURE_V
    {
        VI_ACCURACY_MODE acc = PrVIAccuracy->GetCache(instance);
        
        if(!VIS72_VI_SUPPORT::PromoteMeasureVoltageRange(
                (VI_ACCURACY_HIGH == acc),
                user_range,
                new_range))
        {
            // unreachable: caught by Validate
            std::stringstream s;
            utl_HWAttr hwAttr(pinItr->GetHardwareType());
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": Measure voltage range outside allowed range.";
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                s.str().c_str(),
                *propMgr->GetCurrentPins(),
                NO_SITES,
                FloatS(user_range),
                __FILE__,
                __LINE__);
            return false;
        }
        
        if(VI_ACCURACY_HIGH == acc)
        {
            if(MAX_V_PVMMV0 < new_range)
            {
                new_meas_conf = VIS72_VI_MEASURE_CONF_PVM_MV_20V;
            }
            else
            {
                new_meas_conf = VIS72_VI_MEASURE_CONF_PVM_MV_6V;
            }
            measureDelayMinimalReq = VIS72_VI_SUPPORT::MEAS_DELAY_PVM(new_avg_count);
        }
        else
        {
            if(MAX_V_MV0 < new_range)
            {
                new_meas_conf = VIS72_VI_MEASURE_CONF_DPS_MV_20V;
            }
            else
            {
                new_meas_conf = VIS72_VI_MEASURE_CONF_DPS_MV_10V;
            }
            measureDelayMinimalReq = VIS72_VI_SUPPORT::MEAS_DELAY_DPS(new_avg_count);
        }
        double measureDelay = (measureDelayMinimalReq>user_delay) ? measureDelayMinimalReq : user_delay;
        // store the highest value for the measure delay
        if (measureDelay > maxMeasureDelay)
        {
            maxMeasureDelay = measureDelay;
        }
    }
    minMeasureDelayReq = measureDelayMinimalReq;
    return true;
}


void VIS72_VI_MEASURE_SETUP::StartMeasureInternal(UTL_SERIALIZER_PHX_ITER& iter, int eventTimerValue, bool set_samples_from_struct, bool set_avg_count_from_struct, double minMeasureDelayReq, bool needExtraDelay)
{
    VI_MEASURE_MODE modeNew = static_cast<VI_MEASURE_MODE>(iter.GetNewIntValue(CRITERIA_ID_STARTM_MODE));
    unsigned int samples;
    int avg_count;
    // Samples
    if(set_samples_from_struct)     {   samples = iter.GetNewUnsignedValue(CRITERIA_ID_STARTM_SAMPLES); }
    else                            {   samples = iter.GetOldUnsignedValue(CRITERIA_ID_STARTM_SAMPLES); }
    // Average Count
    if(set_avg_count_from_struct)   {   avg_count = iter.GetNewIntValue(CRITERIA_ID_STARTM_AVGCOUNT);   }
    else                            {   avg_count = iter.GetOldIntValue(CRITERIA_ID_STARTM_AVGCOUNT);   }
    // Number of slaves
    int numSlaves = iter.GetOldIntValue(CRITERIA_ID_STARTM_NUM_SLAVES);

    // new measure config
    VIS72_VI_MEASURE_CONF config_new =
        static_cast<VIS72_VI_MEASURE_CONF>
        (iter.GetNewIntValue(CRITERIA_ID_STARTM_CONFIG));
    // Trigger Start
    CONNECT_STATE triggerStart =
        static_cast<CONNECT_STATE>
        (iter.GetOldIntValue(CRITERIA_ID_STARTM_TRIG_START));
    // Trigger Step
    CONNECT_STATE triggerStep =
        static_cast<CONNECT_STATE>
        (iter.GetOldIntValue(CRITERIA_ID_STARTM_TRIG_STEP));
    
    LTXC::Core::Register& reg(iter.GetRegister());
    LTXC::Core::Resource curr_rcrs;
    if(numSlaves > 0)
    {
        reg.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));  // Selects bus of primary and slave.
    }

    // in case avgcount =1 and type is average use firmware average. Not valid when using triggers
    if((VI_MEASURE_AVERAGE == modeNew) && (MIN_MEASURE_SAMPLES_AVERAGE_COUNT == avg_count) && (CONNECT_OFF == triggerStep) && (CONNECT_OFF == triggerStart))
    {
        avg_count = samples; // use average count instead of samples
        samples = 1;         // only take 1 sample
    }
    // write the event timer in case more than one sample should be taken.
    if((1 < samples) || (CONNECT_ON == triggerStart))
    {
        reg.write(EVENT_TIMER, (unsigned int)(eventTimerValue));
    }
    
    int reg_val = GetRegValueAvgCount(avg_count);
    
    switch(config_new)
    {
    case VIS72_VI_MEASURE_CONF_DPS_MV_10V:
        {
            //10V range
            //set MEASOUT in x1/x20
            reg.write(AD5560_SYS_CTRL,
                      AD5560::AD5560_SYS_CTRL_GAIN_0 |
                      AD5560_SYS_CTRL_GAIN_WE);
            
            // Set AD5560 in MV mode
            reg.write(AD5560_DPS_REG1,
                      AD5560::AD5560_DPS_REG1_ME_ENABLE |  // enable MEASOUT
                      AD5560::AD5560_DPS_REG1_ME_V_SENSE | // using VSense
                      AD5560_DPS_REG1_ME_WE);
            
            reg_val <<= DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET;
            reg_val |= DPS_MEASURE_CONFIG_AVG_COUNT_WE;
            reg.write (DPS_MEASURE_CONFIG, reg_val);
            
            // start the measurement
            StartOrEnableMeasurement(START_DPS, samples, triggerStart, triggerStep, reg, minMeasureDelayReq, needExtraDelay);
            break;
        }
    case VIS72_VI_MEASURE_CONF_DPS_MV_20V:
        {
            //20V range
            //set MEASOUT in x0.2/x20
            reg.write(AD5560_SYS_CTRL,
                      AD5560::AD5560_SYS_CTRL_GAIN_2 |
                      AD5560_SYS_CTRL_GAIN_WE);
            
            // Set AD5560 in MV mode
            reg.write(AD5560_DPS_REG1,
                      AD5560::AD5560_DPS_REG1_ME_ENABLE |  // enable MEASOUT
                      AD5560::AD5560_DPS_REG1_ME_V_SENSE | // using VSense
                      AD5560_DPS_REG1_ME_WE);
            
            reg_val <<= DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET;
            reg_val |= DPS_MEASURE_CONFIG_AVG_COUNT_WE;
            reg.write (DPS_MEASURE_CONFIG, reg_val);
            
            // start the measurement
            StartOrEnableMeasurement(START_DPS, samples, triggerStart, triggerStep, reg, minMeasureDelayReq, needExtraDelay);
            break;
        }
    case VIS72_VI_MEASURE_CONF_PVM_MV_6V:
        {
            reg_val <<= PVM_MEASURE_CONFIG_AVG_COUNT_OFFSET;
            reg_val |= PVM_MEASURE_CONFIG_AVG_COUNT_WE;
            reg.write (PVM_MEASURE_CONFIG, reg_val);
            
            // 6V range
            reg.write(PVM_SETTLING_DELAY,
                      PVM_SETTLING_DELAY_RANGE_WE);
            
            // start the measurement
            StartOrEnableMeasurement(START_PVM, samples, triggerStart, triggerStep, reg, minMeasureDelayReq, needExtraDelay);
            break;
        }
    case VIS72_VI_MEASURE_CONF_PVM_MV_20V:
        {
            reg_val <<= PVM_MEASURE_CONFIG_AVG_COUNT_OFFSET;
            reg_val |= PVM_MEASURE_CONFIG_AVG_COUNT_WE;
            reg.write (PVM_MEASURE_CONFIG, reg_val);
            
            //20V range
            reg.write(PVM_SETTLING_DELAY,
                      PVM_SETTLING_DELAY_RANGE |
                      PVM_SETTLING_DELAY_RANGE_WE);
            
            // start the measurement
            StartOrEnableMeasurement(START_PVM, samples, triggerStart, triggerStep, reg, minMeasureDelayReq, needExtraDelay);
            break;
        }
    case VIS72_VI_MEASURE_CONF_DPS_MI:
        {
            // set MEASOUT in x0.2/x20
            reg.write(AD5560_SYS_CTRL,
                      AD5560::AD5560_SYS_CTRL_GAIN_2 |
                      AD5560_SYS_CTRL_GAIN_WE);
            
            // Set AD5560 in MI mode
            reg.write(AD5560_DPS_REG1,
                      AD5560::AD5560_DPS_REG1_ME_ENABLE |  // enable MEASOUT
                      AD5560::AD5560_DPS_REG1_ME_I_SENSE | // using ISense
                      AD5560_DPS_REG1_ME_WE);
            
            reg_val <<= DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET;
            reg_val |= DPS_MEASURE_CONFIG_AVG_COUNT_WE;
            reg.write (DPS_MEASURE_CONFIG, reg_val);
            
            // start the measurement
            StartOrEnableMeasurement(START_DPS, samples, triggerStart, triggerStep, reg, minMeasureDelayReq, needExtraDelay);
            break;
        }
    case VIS72_VI_MEASURE_CONF_PCL_MI:
        {
            reg_val <<= PCL_MEASURE_CONFIG_AVG_COUNT_OFFSET;
            reg_val |= PCL_MEASURE_CONFIG_AVG_COUNT_WE;
            reg.write (PCL_MEASURE_CONFIG, reg_val);
            
            // start the measurement
            StartOrEnableMeasurement(START_PCL, samples, triggerStart, triggerStep, reg, minMeasureDelayReq, needExtraDelay);
            break;
        }
    default:
        break;
    }
}

void VIS72_VI_MEASURE_SETUP::StartMeasure(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
    bool set_avg_count_from_struct = (st.SamplesAverageCount != UTL_VOID);
    bool set_samples_from_struct = (st.Samples != UTL_VOID);
    bool set_delay_from_struct = (st.Delay != UTL_VOID);
    
    std::map<int,int> meas_goal;
    std::map<int,int>::iterator meas_goal_it;

    utl_IPinMLIter pinItr = pins.Begin();
    utl_IRFloatM1DIter val_iter(st.Range, pinItr);
    utl_IRFloatM1DIter delay_iter(st.Delay, pinItr);
    utl_IRUnsignedM1DIter avgCount_iter;
    utl_IRUnsignedM1DIter samples_iter;
    if (set_avg_count_from_struct)
    {
        avgCount_iter = st.SamplesAverageCount;
        avgCount_iter = pinItr;
    }
    if (set_samples_from_struct)
    {
        samples_iter = st.Samples;
        samples_iter = pinItr;
    }
    
    int first_new_meas_conf;
    int first_new_avg_count;
    double first_new_range;
    double maxMeasureDelay(0.0);
    double minMeasureDelayReq(0.0);
    int sample_goal;
    bool multisample(false);
    bool needExtraDelay(false);

    if(!Checkvalues_StartMeasure(
            pinItr,
            st.MeasType,
            *val_iter,
            set_samples_from_struct ? *samples_iter : -1,
            set_avg_count_from_struct ? *avgCount_iter : -1,
            *delay_iter,
            first_new_meas_conf,
            first_new_avg_count,
            first_new_range,
            maxMeasureDelay,
            sample_goal,
            minMeasureDelayReq))
    {
        // unreachable: Checkvalues_StartMeasure would not return false
        return;
    }
    VI_MEASURE_TYPE prev_meas_type(PrMeasureType->GetCache(pinItr->GetInstance()));
    if (prev_meas_type != st.MeasType)
        needExtraDelay = true;        
    
    int meas_goal_key = (pinItr->GetBoardSlot() * 10) + (pinItr->GetBoardChannel() % 8);
    
    meas_goal.insert(std::pair<int,int>(meas_goal_key, sample_goal));
    
    if( GOAL_MULTI_SAMPLE == sample_goal )
    {
        multisample = true;
    }

    IntM1D newval_meas_conf(pins.GetNumPins(), first_new_meas_conf);
    FloatM1D newval_vrange(pins.GetNumPins(), first_new_range);
    UnsignedM1D newAvgCount(pins.GetNumPins(), first_new_avg_count);

    utl_IRWIntM1DIter newval_meas_conf_iter(newval_meas_conf, pinItr);
    utl_IRWFloatM1DIter new_vrange_iter(newval_vrange, pinItr);
    utl_IRWUnsignedM1DIter new_avgCount_iter(newAvgCount, pinItr);

    for (++pinItr; !pinItr.End(); ++pinItr)
    {
        int new_meas_conf;
        int new_avg_count;
        double new_range;

        if(!Checkvalues_StartMeasure(
                pinItr,
                st.MeasType,
                *val_iter,
                set_samples_from_struct ? *samples_iter : -1,
                set_avg_count_from_struct ? *avgCount_iter : -1,
                *delay_iter,
                new_meas_conf,
                new_avg_count,
                new_range,
                maxMeasureDelay,
                sample_goal,
                minMeasureDelayReq))
        {
            // unreachable: Checkvalues_StartMeasure would not return false
            return;
        }

        if(first_new_meas_conf != new_meas_conf)
        {
            *newval_meas_conf_iter = new_meas_conf;
        }
        if(first_new_avg_count != new_avg_count)
        {
            *new_avgCount_iter = new_avg_count;
        }
        if((VI_MEASURE_V == st.MeasType) && (first_new_range != new_range))
        {
            *new_vrange_iter = new_range;
        }
        if (!needExtraDelay) {
            VI_MEASURE_TYPE prev_meas_type(PrMeasureType->GetCache(pinItr->GetInstance()));
            if (prev_meas_type !=  st.MeasType)
                needExtraDelay = true;        
        }
        
        meas_goal_key = (pinItr->GetBoardSlot() * 10) + (pinItr->GetBoardChannel() % 8);
        meas_goal_it = meas_goal.find(meas_goal_key);
        if(meas_goal.end() == meas_goal_it)
        {
            meas_goal.insert(std::pair<int,int>(meas_goal_key, sample_goal));
            if( GOAL_MULTI_SAMPLE == sample_goal )
            {
                multisample = true;
            }
        }
        else
        {
            // check if goals match
            int tmp_goal = meas_goal_it->second;
            bool goal_error = false;
            switch(tmp_goal)
            {
                case GOAL_SINGLE_SAMPLE:
                    if(GOAL_SINGLE_SAMPLE != sample_goal)   
                    {   
                        goal_error = true;  
                    }
                    break;
                case GOAL_XMORF_SAMPLE: 
                    // defined as multi sample with avg of 1
                    // but if there are no conflict can be a single sample with matching avg
                    switch(sample_goal)
                    {
                        case GOAL_SINGLE_SAMPLE:    /* FALL THROUGH */ 
                        case GOAL_XMORF_SAMPLE:     
                            // as long as we are single or xmorf setup we assume single
                            // when the user mixes single, xmorf and multiple an error will occur anyway
                            break;
                        case GOAL_MULTI_SAMPLE:     
                            // when we are mixing with multi sample pins, force multi sample, but not an error
                            multisample = true;     
                            meas_goal_it->second = GOAL_MULTI_SAMPLE;
                            break;
                        default:                    /* FALL THROUGH */
                        case GOAL_TRIGGER:
                            // conflict
                            goal_error = true;      break;
                    }
                    break;
                case GOAL_MULTI_SAMPLE:
                    // force multi sample
                    if(GOAL_XMORF_SAMPLE == sample_goal)   
                    {   
                        multisample = true;
                    }
                    // conflict with single and trigger
                    else if(meas_goal_it->second != sample_goal) 
                    {   
                        goal_error = true;  
                    }   
                    break;
                case GOAL_TRIGGER:
                    // conflict with all other modes
                    if(meas_goal_it->second != sample_goal) 
                    {   
                        goal_error = true;  
                    }   
                    break;
                default:                                        
                    goal_error = true;      
                    break;
            }

            if(goal_error)
            {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Measure setup error, cannot mix single sample, multi sample or triggered sampling on the same ADC.";
                UTL_ReportError(
                    UTL_ERR_GENERIC_CRITICAL,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    UTL_VOID,
                    __FILE__,
                    __LINE__);
            }
        }
    }
    
    // Extended validation: warning user if the programed measure delay is less than minimum required delay.
    if (UTL_DRIVER_MANAGER::IsExtendedValidation() && set_delay_from_struct)
    {
        const double MIN_DELAY_PMVIx = VIS72_VI_SUPPORT::MEAS_DELAY_DPS(1);
        const double EPSILON = std::numeric_limits<double>::epsilon();

        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        {
            int instance = pinItr->GetInstance();
            
            double measureDelayPropVal = *delay_iter;
            unsigned int avgCount;
            
            if (set_avg_count_from_struct)
            {
                avgCount = *avgCount_iter;
            }
            else
            {
                avgCount = PrMeasureAvgCount->GetCache(instance);
            }

            if ((measureDelayPropVal >= (MIN_DELAY_PMVIx - EPSILON) && measureDelayPropVal <= (MIN_DELAY_PMVIx + EPSILON)))
            {
                // The warning should be prevent if user selects the minimum period by passing UTL_VOID.
                continue;
            }

            if (maxMeasureDelay > measureDelayPropVal)
            {
                std::string targetAdc;
                if (st.MeasType == VI_MEASURE_I)
                {
                    if (VI_FORCE_I == PrForceType->GetCache(instance))
                    {
                        targetAdc = "PCL";
                    }
                    else
                    {
                        targetAdc = "DPS";
                    }
                }
                else
                {
                    if (VI_ACCURACY_HIGH == PrVIAccuracy->GetCache(instance))
                    {
                        targetAdc = "PVM";
                    }
                    else
                    {
                        targetAdc = "DPS";
                    }
                }
                
                std::ostringstream msg;
                msg << "PMVIx:" << " Warning: The user defined inter-sample measure delay for " 
                    << *propMgr->GetCurrentPins() << " is insufficient for " << targetAdc << " ADC measurement with sample average count of " << avgCount << ", "
                    << "as compared to one required by hardware.\n"
                    << "The minimum required inter-sample measure delay required by hardware is based on (a) measurement ADC usage (selected by accuracy mode) and (b) average count per sample. "
                    << "Refer to PMVIx Unison help section “Measurement Samples” for the calculation details.\n"
                    << "The hardware required minimum inter-sample measure delay is used.\n"
                    << "Pin: " << (*pinItr).GetPinName() << "\n"
                    << "User defined inter-sample measure delay for one or more pins(s): " << LTXC::Cosmos::SecondsValue(measureDelayPropVal) << "\n"
                    << "Hardware required minimum inter-sample measure delay: " << LTXC::Cosmos::SecondsValue(maxMeasureDelay);
                UTL_ReportExtValidationWarning(msg.str().c_str());
                break;
            }
        }
    }

    unsigned int eventTimerValue(maxMeasureDelay / EVENT_TIMER_LSB);

    // iterate over high and low accuracy
    // need them to be split up so we can configure the pins that need to be reconfigured
    UTL_SERIALIZER serializer (pins, m_Criteria_StartMeas);
    serializer.SetInt(CRITERIA_ID_STARTM_CONFIG, newval_meas_conf);
    serializer.SetInt(CRITERIA_ID_STARTM_MODE, st.MeasMode);

    if(set_samples_from_struct)
    {
        serializer.SetUnsigned(CRITERIA_ID_STARTM_SAMPLES, st.Samples);
    }
    if(set_delay_from_struct)
    {
        serializer.SetDouble(CRITERIA_ID_STARTM_DELAY, st.Delay);
    }
    if (set_avg_count_from_struct)
    {
        serializer.SetUnsigned (CRITERIA_ID_STARTM_AVGCOUNT, newAvgCount);
    }

    // Force inner serializer to update always. So start always.
    UTL_SERIALIZER_PHX_ITER iter(serializer);
    for (iter.Begin(); !iter.End(); ++iter)
    {
        StartMeasureInternal(iter, eventTimerValue, set_samples_from_struct, set_avg_count_from_struct, minMeasureDelayReq, needExtraDelay);
    }
    
    // Update the measure type cache to set value
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
    {
        int instance = pinItr->GetInstance();
        PrMeasureType->SetCache(instance, st.MeasType);
        
        if(VI_MEASURE_V == st.MeasType)
        {
            PrMeasureVRange->SetCache(instance, *new_vrange_iter);
        }
    }

    // update the cache if in offline mode
    if(VIS72_VI_SUPPORT::IsSim())
    {
        for(utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
        {
            int samples = PrMeasureSamples->GetCache((*piter).GetInstance());
            int count = PrMeasureCount->GetCache((*piter).GetInstance());
            PrMeasureCount->SetCache((*piter).GetInstance(), count + samples);
        }
    }

    /* CheckPowerOverload is not necessary. We will change register 
     * AD5560_SYS_CTRL.GAIN. But we will change between GAIN_0 and GAIN_2
     * for both settings the MI gain is 20, so there is no parameter changed
     * which influenced the power overload. We will not check because this will 
     * cause a wait for ready.
     */
}


void VIS72_VI_MEASURE_SETUP::SetMeasureSamplesInternal(UTL_SERIALIZER_PHX_ITER& iter)
{
    unsigned int samplesNew = iter.GetNewUnsignedValue(CRITERIA_ID_MEASURE_SAMPLES_SAMPLES);
    int numSlaves = iter.GetOldIntValue(CRITERIA_ID_MEASURE_SAMPLES_NUM_SLAVES);
    LTXC::Core::Register& reg(iter.GetRegister());
    if (numSlaves > 0)
    {
        reg.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));  // Selects bus of primary and slave.
    }
    reg.write(GATE_EVENT_CONFIG, ((samplesNew << GATE_EVENT_CONFIG_M_CNT_OFFSET)| GATE_EVENT_CONFIG_M_CNT_WE) );
}

void VIS72_VI_MEASURE_SETUP::SetMeasureSamples(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
    UTL_SERIALIZER serializer (pins, m_Criteria_MeasureSamples);

    serializer.SetUnsigned(CRITERIA_ID_MEASURE_SAMPLES_SAMPLES, st.Samples);
    UTL_SERIALIZER_PHX_ITER iter(serializer);
    for (iter.Begin(); !iter.End(); ++iter)
    {
        SetMeasureSamplesInternal(iter);
    }
}

void VIS72_VI_MEASURE_SETUP::SetMeasureDelay(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
    // This should only update the cache the startMeasure will apply the 
    // settings to hardware, because all channels of a segment share same timer
    PrMeasureDelay->SetCache(pins, st.Delay);
}

void VIS72_VI_MEASURE_SETUP::SetSamplesAverageCount(unsigned int userCount, unsigned int& avgCount)
{
    for(unsigned int reg_val = 0; reg_val < 16; ++reg_val)
    {
        avgCount = (1 << reg_val);
        if(avgCount >= userCount)
        {
            break;
        }
    }
}

void VIS72_VI_MEASURE_SETUP::SetSamplesAverageCount(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
    // This should only update the cache the startMeasure will apply the 
    // settings to hardware, because at this moment we don't no if it is DPS, 
    // PCL or PVM
    UnsignedM1D newval(pins.GetNumPins());

    if(st.SamplesAverageCount.GetDataConfig() == SV_SCALAR_S)
    {
        unsigned int const user_val(st.SamplesAverageCount.GetScalarValue());
        unsigned int avg_count;
        SetSamplesAverageCount(user_val, avg_count);
        newval = avg_count;
    }
    else
    {
        utl_IPinMLIter pinItr;
        utl_IRWUnsignedM1DIter new_iter(newval, pinItr);
        utl_IRUnsignedM1DIter val_iter(st.SamplesAverageCount, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        {
            unsigned int const user_val(*val_iter);
            unsigned int avg_count;
            SetSamplesAverageCount(user_val, avg_count);
            *new_iter = avg_count;
        }
    }

    PrMeasureAvgCount->SetCache(pins, newval);
}

void VIS72_VI_MEASURE_SETUP::StartOrEnableMeasurement(START_MEAS_TYPE type, unsigned int samples, CONNECT_STATE triggerStart, CONNECT_STATE triggerStep, LTXC::Core::Register& reg, double minMeasureDelayReq, bool needExtraDelay)
{
    reg.write(GATE_EVENT_CONFIG, (samples << GATE_EVENT_CONFIG_M_CNT_OFFSET) | GATE_EVENT_CONFIG_M_CNT_WE); 

    if ((CONNECT_OFF == triggerStart) && (CONNECT_OFF == triggerStep))
    {
        if (1 >= samples)
        {
            // std::cout << "measureDelayMinimalReq = " << minMeasureDelayReq << std::endl;
            // min delay to wait for gate event to be done: for DPS it need at least 88us, for PMV it needs 200us
            if (minMeasureDelayReq > 0.0 && needExtraDelay) LTXC::Cosmos::MicroSecDelay::wait(minMeasureDelayReq*1e6);
            switch (type)
            {
                case START_DPS:
                    reg.write(START_MEASUREMENT,
                        START_MEASUREMENT_DPS | START_MEASUREMENT_DPS_WE); 
                    break;
                case START_PCL:
                    reg.write(START_MEASUREMENT,
                        START_MEASUREMENT_PCL | START_MEASUREMENT_PCL_WE);
                    break;
                case START_PVM:
                    reg.write(START_MEASUREMENT,
                        START_MEASUREMENT_PVM | START_MEASUREMENT_PVM_WE);
                    break;
                default:
                    break;
            }
        } 
        else
        {
            // More samples needed so use gate event
            switch (type)
            {
                case START_DPS:
                    reg.write(MEASURE_EVENTS_CONFIG,
                        MEASURE_EVENTS_CONFIG_DPS_INTERNAL_TIMER | MEASURE_EVENTS_CONFIG_DPS_WE |
                        MEASURE_EVENTS_CONFIG_DPS_ENABLE | MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE |
                        MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE |
                        MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE
                    ); 
                    break;
                case START_PCL:
                    reg.write(MEASURE_EVENTS_CONFIG,
                        MEASURE_EVENTS_CONFIG_PCL_INTERNAL_TIMER | MEASURE_EVENTS_CONFIG_PCL_WE |
                        MEASURE_EVENTS_CONFIG_PCL_ENABLE | MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE |
                        MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE |
                        MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE
                    ); 
                    break;
                case START_PVM:
                    reg.write(MEASURE_EVENTS_CONFIG,
                        MEASURE_EVENTS_CONFIG_PVM_INTERNAL_TIMER | MEASURE_EVENTS_CONFIG_PVM_WE |
                        MEASURE_EVENTS_CONFIG_PVM_ENABLE | MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE | 
                        MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE |
                        MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE
                    ); 
                    break;
                default:
                    break;
            }
            reg.write(START_MEASUREMENT,
                START_MEASUREMENT_GATE_EN | START_MEASUREMENT_GATE_EN_WE);
        }
    }
    else
    {
        if (CONNECT_ON == triggerStep)
        {
            reg.write(START_MEASUREMENT, START_MEASUREMENT_GATE_EN_WE | START_MEASUREMENT_GATE_EN);
            switch (type)
            {
                case START_DPS:
                    reg.write(MEASURE_EVENTS_CONFIG, 
                        MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE | MEASURE_EVENTS_CONFIG_DPS_ENABLE);
                    break;
                case START_PCL:
                    reg.write(MEASURE_EVENTS_CONFIG, 
                        MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE | MEASURE_EVENTS_CONFIG_PCL_ENABLE);
                    break;
                case START_PVM:
                    reg.write(MEASURE_EVENTS_CONFIG, 
                        MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE | MEASURE_EVENTS_CONFIG_PVM_ENABLE);
                    break;
                default:
                    break;
            }
        }
        if (CONNECT_ON == triggerStart)
        {
            reg.write(GATE_EVENT_CONFIG, GATE_EVENT_CONFIG_EVNT_EN_WE | GATE_EVENT_CONFIG_EVNT_EN);
            switch (type)
            {
                case START_DPS:
                    reg.write(MEASURE_EVENTS_CONFIG,
                        MEASURE_EVENTS_CONFIG_DPS_INTERNAL_TIMER | MEASURE_EVENTS_CONFIG_DPS_WE |
                        MEASURE_EVENTS_CONFIG_DPS_ENABLE | MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE |
                        MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE |
                        MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE
                    ); 
                    break;
                case START_PCL:
                    reg.write(MEASURE_EVENTS_CONFIG,
                        MEASURE_EVENTS_CONFIG_PCL_INTERNAL_TIMER | MEASURE_EVENTS_CONFIG_PCL_WE |
                        MEASURE_EVENTS_CONFIG_PCL_ENABLE | MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE |
                        MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE |
                        MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE
                    ); 
                    break;
                case START_PVM:
                    reg.write(MEASURE_EVENTS_CONFIG,
                        MEASURE_EVENTS_CONFIG_PVM_INTERNAL_TIMER | MEASURE_EVENTS_CONFIG_PVM_WE |
                        MEASURE_EVENTS_CONFIG_PVM_ENABLE | MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE | 
                        MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE |
                        MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE
                    ); 
                    break;
                default:
                    break;
            }
        }
    }
}

/* Calculate the register value for the average count. 
 * Power of 2 should be written in register.
 */
int VIS72_VI_MEASURE_SETUP::GetRegValueAvgCount(int avg_count)
{
    int reg_val = 0;

    for(reg_val = 0; reg_val < 15; ++reg_val)
    {
        if(avg_count <= (1 << reg_val))
        {
            break;
        }
    }

    return reg_val;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Measure Individual properties

VIS72_VI_MEASURE_INITIALIZE::VIS72_VI_MEASURE_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin )
    : UTL_PROPERTY_INT_PINML((int)propertyId, usageFlags ),
        m_pAdmin(pAdmin),        //pointer to admin
        PrForceMode          (nullptr),
        PrNumSlaves          (nullptr),
        PrForceType          (nullptr),
        PrMeasureIRange      (nullptr),
        PrInvalidMeasureValue(nullptr),
        PrMeasureSamples     (nullptr),
        PrMeasureAvgCount    (nullptr),
        PrMeasureDelay       (nullptr),
        PrMeasureVRange      (nullptr),
        PrMeasureVRangePVM   (nullptr),
        PrMeasureVRangeADC   (nullptr),
        PrMeasureIBool       (nullptr),
        PrCompensationVType  (nullptr),
        PrCompensationVCLoad (nullptr),
        PrVis72TmuMeasureMode(nullptr)
{
}

void VIS72_VI_MEASURE_INITIALIZE::setProperties(VIS72_VI_PR_FORCE_MODE*            prForceMode,
                                                VIS72_VI_PR_NUM_SLAVES*            prNumSlaves,
                                                VIS72_VI_FORCE_TYPE*               prForceType,
                                                VIS72_VI_MEASURE_IRANGE*           prMeasureIRange,
                                                VIS72_VI_INVALID_MEASURE_VALUE*    prInvalidMeasureValue,
                                                VIS72_VI_MEASURE_SAMPLES*          prMeasureSamples,
                                                VIS72_VI_MEASURE_SAMPLES_AVGCOUNT* prMeasureAvgCount,
                                                VIS72_VI_MEASURE_DELAY*            prMeasureDelay,
                                                VIS72_VI_MEASURE_VRANGE*           prMeasureVRange,
                                                VIS72_VI_MEASURE_VRANGE_PVM*       prMeasureVRangePVM,
                                                VIS72_VI_MEASURE_VRANGE_ADC*       prMeasureVRangeADC,
                                                VIS72_VI_MEASURE_I_BOOL*           prMeasureIBool,
                                                UTL_PROPERTY*                      prCompensationVType,
                                                UTL_PROPERTY*                      prCompensationVCLoad)
{
    PrForceMode           = prForceMode;  
    PrNumSlaves           = prNumSlaves;  
    PrForceType           = prForceType;  
    PrMeasureIRange       = prMeasureIRange;      
    PrInvalidMeasureValue = prInvalidMeasureValue;          
    PrMeasureSamples      = prMeasureSamples;      
    PrMeasureAvgCount     = prMeasureAvgCount;      
    PrMeasureDelay        = prMeasureDelay;  
    PrMeasureVRange       = prMeasureVRange;      
    PrMeasureVRangePVM    = prMeasureVRangePVM;      
    PrMeasureVRangeADC    = prMeasureVRangeADC; 
    PrMeasureIBool        = prMeasureIBool;
    PrCompensationVType   = prCompensationVType;          
    PrCompensationVCLoad  = prCompensationVCLoad;          
};

/*
 * This property uses a property of the TMU driver in the serializer
 * This means that the serializer criteria cannot be initialized until all properties have been created.
 * Called at process event UTL_DRIVER_EVENT_POST_INITIALIZE
 */
void VIS72_VI_MEASURE_INITIALIZE::initCriteria()
{
    assert(nullptr != PrForceType);
    assert(nullptr != PrNumSlaves);
    assert(nullptr != PrForceMode);
    assert(nullptr != PrCompensationVType);
    assert(nullptr != PrCompensationVCLoad);
    assert(nullptr != PrVis72TmuMeasureMode);

    m_Criteria.AddInt       ((int)CRITERIA_ID_FORCE_MODE,      UTL_CRITERION_SCALAR,   PrForceMode);
    m_Criteria.AddInt       ((int)CRITERIA_ID_NUM_SLAVES,      UTL_CRITERION_SCALAR,   PrNumSlaves);
    m_Criteria.AddInt       ((int)CRITERIA_ID_COMPTYPE,        UTL_CRITERION_SCALAR,   PrCompensationVType);
    m_Criteria.AddDouble    ((int)CRITERIA_ID_CLOAD,           UTL_CRITERION_SCALAR,   PrCompensationVCLoad);
    m_Criteria.AddInt       ((int)CRITERIA_ID_FORCE_TYPE,      UTL_CRITERION_SCALAR,   PrForceType);
    m_Criteria.AddInt       ((int)CRITERIA_ID_TMU_MMODE,       UTL_CRITERION_SCALAR,   PrVis72TmuMeasureMode);
}

void VIS72_VI_MEASURE_INITIALIZE::setPropertiesAndCriteria(UTL_PROPERTY* prVis72TmuMeasureMode)
{          
    PrVis72TmuMeasureMode = prVis72TmuMeasureMode;

    initCriteria(); 
}

VIS72_VI_ADMIN* VIS72_VI_MEASURE_INITIALIZE::GetAdmin()
{
    assert (NULL !=m_pAdmin);
    return m_pAdmin;
}

void VIS72_VI_MEASURE_INITIALIZE::Write (const utl_IPinML& pins, const int& value)
{
    LTXC::Core::Resource rsrcWithSlaves = GetAdmin()->Gang()->GetResourceGang(pins);
    
    // set samples to 1
    VIS72_VI_SUPPORT::RegWrite(
            rsrcWithSlaves, 
            GATE_EVENT_CONFIG,
            (MIN_SAMPLES << GATE_EVENT_CONFIG_M_CNT_OFFSET) | GATE_EVENT_CONFIG_M_CNT_WE |
            GATE_EVENT_CONFIG_EVNT_EN_WE);

    // Clear events
    VIS72_VI_SUPPORT::RegWrite(
            rsrcWithSlaves, 
            MEASURE_EVENTS_CONFIG,
            MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE | MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE | MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE);

    // Clear samples
    VIS72_VI_SUPPORT::RegWrite(
            rsrcWithSlaves, 
            MEAS_BUF_POINTER, 
            MEASURE_BUFFER_CLEAR);
    PrMeasureIBool->SetCache(false);            
    
    // Clear pending gated measurement
    VIS72_VI_SUPPORT::RegWrite(
            rsrcWithSlaves, 
            START_MEASUREMENT, 
            START_MEASUREMENT_GATE_EN_WE);
    
    IntM1D new_fmode(pins.GetNumPins());
    utl_IPinMLIter it_ipins;
    utl_IRWIntM1DIter it_fmode(new_fmode, it_ipins);
    for(it_ipins = pins.Begin(); !it_ipins.End(); ++it_ipins)
    {
        int instance = (*it_ipins).GetInstance();
        int forceMode = PrForceMode->GetCache(instance);
        int forceType = PrForceType->GetCache(instance);
        int numSlaves = PrNumSlaves->GetCache(instance);
        
        // set irange max open
        switch (forceMode)
        {
            case VIS72_VI_FV0:
                PrMeasureIRange->SetCache(instance, MAX_I_FV0 * (numSlaves + 1));
                (*it_fmode) = VIS72_VI_FV0;
                break;
            case VIS72_VI_FV1:
                PrMeasureIRange->SetCache(instance, MAX_I_FV1 * (numSlaves + 1));
                (*it_fmode) = VIS72_VI_FV1;
                break;
            case VIS72_VI_FV3: /* FALL THROUGH */
            case VIS72_VI_FV4: /* FALL THROUGH */
            case VIS72_VI_FV5: /* FALL THROUGH */
            case VIS72_VI_FV6: /* FALL THROUGH */
            case VIS72_VI_FV2:
                PrMeasureIRange->SetCache(instance, MAX_I_FV2 * (numSlaves + 1));
                (*it_fmode) = VIS72_VI_FV2;
                break;
            default:
                (*it_fmode) = forceMode;
                break;
        }
        
        // set default invalid value
        PrInvalidMeasureValue->SetCache(instance, UTL_FAIL_VALUE);
        
        // set samples to 1
        PrMeasureSamples->SetCache(instance, MIN_SAMPLES);
        
        // set averages per sample to 1
        PrMeasureAvgCount->SetCache(instance, DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT);
        
        // set default delay
        PrMeasureDelay->SetCache(instance, VIS72_VI_SUPPORT::MEAS_DELAY_DPS(1));
        
        // open up the mv range
        PrMeasureVRange->SetCacheLocal(instance, MAX_V_MV);
        // open up the mv pvm range
        PrMeasureVRangePVM->SetCache(instance, MAX_V_PVMMV1);
        // open up the mv dps adc range
        PrMeasureVRangeADC->SetCache(instance, MAX_V_MV1);
    }
    
    UTL_SERIALIZER serializer (pins, m_Criteria);
    serializer.SetInt(CRITERIA_ID_FORCE_MODE, new_fmode);
    UTL_SERIALIZER_PHX_ITER iter(serializer);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        int numSlaves       = iter.GetOldUnsignedValue(CRITERIA_ID_NUM_SLAVES);
        int fmode           = iter.GetNewIntValue(CRITERIA_ID_FORCE_MODE);
        int comptype        = iter.GetOldIntValue(CRITERIA_ID_COMPTYPE);
        double cload        = iter.GetOldDoubleValue(CRITERIA_ID_CLOAD);
        int tmu_mmode       = iter.GetOldIntValue(CRITERIA_ID_TMU_MMODE);
        
        unsigned int regValDpsReg1 = 0x0;
        
        LTXC::Core::Register& HWregister = iter.GetRegister();
        if (numSlaves > 0)
        {
            HWregister.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));  // Selects bus of primary and slave.
        }
        
        switch(fmode)
        {
        case VIS72_VI_FV0:
            regValDpsReg1 = AD5560::AD5560_DPS_REG1_I_1A | AD5560_DPS_REG1_I_WE;
            break;
        case VIS72_VI_FV1:
            regValDpsReg1 = AD5560::AD5560_DPS_REG1_I_500MA | AD5560_DPS_REG1_I_WE;
            break;
        case VIS72_VI_FV2:
            regValDpsReg1 = AD5560::AD5560_DPS_REG1_I_25MA | AD5560_DPS_REG1_I_WE;
            break;
        default:
            // no need to update anything else, continue on
            continue;
        }
        
        // write the new irange to the hardware
        HWregister.write (AD5560_DPS_REG1, AD5560::AD5560_DPS_REG1_CMP_I | AD5560_DPS_REG1_CMP_WE );
        HWregister.write (AD5560_DPS_REG1, regValDpsReg1);
        if(TMU_MEASURE_VOLTAGE == tmu_mmode)
        {   // restore the TMU measure mode if needed
            HWregister.write (AD5560_DPS_REG1, AD5560::AD5560_DPS_REG1_CMP_V | AD5560_DPS_REG1_CMP_WE );
        }
        
        // make sure the compensation settings are also matching the new irange
        VIS72_VI_SUPPORT::COMP_REG_CONTENT_STRUCT regs;
        VIS72_VI_SUPPORT::DetermineCompRegisterSettings (fmode, numSlaves, comptype, cload, regs);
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
    
}

VIS72_VI_MEASURE_CLEAR::VIS72_VI_MEASURE_CLEAR (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin)
    : UTL_PROPERTY_INT_PINML((int)propertyId, usageFlags ),
        m_pAdmin(pAdmin),        //pointer to admin
        PrMeasureCount(nullptr),
        PrNumSlaves   (nullptr),
        PrMeasureIBool(nullptr)
{
}

void VIS72_VI_MEASURE_CLEAR::setProperties(VIS72_VI_READ_MEASURE_COUNT* prMeasureCount,
                                           VIS72_VI_PR_NUM_SLAVES*      prNumSlaves,
                                           VIS72_VI_MEASURE_I_BOOL*     prMeasureIBool)
{
    PrMeasureCount = prMeasureCount;
    PrNumSlaves    = prNumSlaves;
    PrMeasureIBool = prMeasureIBool;
};

VIS72_VI_ADMIN* VIS72_VI_MEASURE_CLEAR::GetAdmin()
{
    assert (NULL !=m_pAdmin);
    return m_pAdmin;
}

void VIS72_VI_MEASURE_CLEAR::Write (const utl_IPinML& pins, const int& value)
{
    if(VIS72_VI_SUPPORT::IsSim())
    {
        UnsignedM1D val(pins.GetNumPins());
        val = MEASURE_BUFFER_CLEAR;
        PrMeasureCount->SetCache(pins, val);
    }
    else
    {
        // set the capture pointer to free up the buffer (ClearMeasurements)
        utl_IPinMLIter pinItr;
        LTXC::Core::Resource resource;

        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        {
            if(0 < PrNumSlaves->GetCache(pinItr->GetInstance()))
            {
                resource |= GetAdmin()->Gang()->GetResourceGang(pinItr->GetTesterBusResourceItem(), pins);   
            }
            else
            {
                resource |= pinItr->GetTesterBusResourceItem();
            }
        }
        VIS72_VI_SUPPORT::RegWrite(resource, MEAS_BUF_POINTER, MEASURE_BUFFER_CLEAR);
    }
    PrMeasureIBool->SetCache(false);
}

VIS72_VI_INVALID_MEASURE_VALUE::VIS72_VI_INVALID_MEASURE_VALUE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D((int)propertyId, usageFlags, maxChannels, UTL_FAIL_VALUE )
{
}

void VIS72_VI_INVALID_MEASURE_VALUE::GetConstraints (double& _min, double& _max) const
{
    _min = -UTL_FAIL_VALUE;
    _max = UTL_FAIL_VALUE;
}

VIS72_VI_MEASURE_TYPE::VIS72_VI_MEASURE_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE> ((int)propertyId , usageFlags, maxChannels, VI_MEASURE_I)
{
    AddConstraint(VI_MEASURE_V);
    AddConstraint(VI_MEASURE_I);
}

VIS72_VI_MEASURE_VRANGE::VIS72_VI_MEASURE_VRANGE( VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels )
        : UTL_PROPERTY_FLOAT_PM1D((int)propertyId, usageFlags, maxChannels, MAX_V_MV1 ),
        PrMeasureVRangeADC(nullptr),
        PrMeasureVRangePVM(nullptr),
        PrVIAccuracy      (nullptr)
{
}

void VIS72_VI_MEASURE_VRANGE::setProperties(VIS72_VI_MEASURE_VRANGE_ADC* prMeasureVRangeADC,
                                            VIS72_VI_MEASURE_VRANGE_PVM* prMeasureVRangePVM,
                                            VIS72_VI_ACCURACY*           prVIAccuracy)
{
    PrMeasureVRangeADC = prMeasureVRangeADC;
    PrMeasureVRangePVM = prMeasureVRangePVM;
    PrVIAccuracy       = prVIAccuracy;
};

void VIS72_VI_MEASURE_VRANGE::GetConstraints(const utl_IPinML& pins, FloatM1D& _min, FloatM1D& _max) const
{
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter minItr(_min, pinItr);
    utl_IRWFloatM1DIter maxItr(_max, pinItr);
    double adcMin, adcMax;
    double pvmMin, pvmMax;

    PrMeasureVRangeADC->GetConstraints(adcMin, adcMax);
    PrMeasureVRangePVM->GetConstraints(pvmMin, pvmMax);

    for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
    {
        GetConstraints(*pinItr, adcMin, adcMax, pvmMin, pvmMax, *minItr, *maxItr);
    }
}

void VIS72_VI_MEASURE_VRANGE::GetConstraints(const utl_PinSRec& pin, double adcMin, double adcMax, double pvmMin, double pvmMax, double& _min, double& _max) const
{
    if(VI_ACCURACY_HIGH == PrVIAccuracy->GetCache(pin.GetInstance()))
    {
        _min = pvmMin;
        _max = pvmMax;
    }
    else
    {
        _min = adcMin;
        _max = adcMax;
    }
}

double VIS72_VI_MEASURE_VRANGE::GetCache(int instance)
{
    // unreachable: no override, GetProperty VI_PR_VFORCE_RANGE will get from UTL_PROPERTY_FLOAT_PM1D directly
    if(VI_ACCURACY_HIGH == PrVIAccuracy->GetCache(instance))
    {
        return PrMeasureVRangePVM->GetCache(instance);
    }
    else
    {
        return PrMeasureVRangeADC->GetCache(instance);
    }
}

void VIS72_VI_MEASURE_VRANGE::SetCache(const int instance, const double value)
{
    if(VI_ACCURACY_HIGH == PrVIAccuracy->GetCache(instance))
    {
        PrMeasureVRangePVM->SetCache(instance, value);
    }
    else
    {
        PrMeasureVRangeADC->SetCache(instance, value);
    }
    SetCacheLocal(instance, value);
}

void VIS72_VI_MEASURE_VRANGE::SetCacheLocal(const int instance, const double value)
{
    UTL_PROPERTY_FLOAT_PM1D::SetCache(instance, value);
}

void VIS72_VI_MEASURE_VRANGE::SetCache(const utl_IPinML& pins, const FloatM1D& values)
{
    // create an SV for the original and save the new value
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter ivalue(values, pinItr);

    for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
    {
        int instance = (*pinItr).GetInstance();
        if(VI_ACCURACY_HIGH == PrVIAccuracy->GetCache(instance))
        {
            PrMeasureVRangePVM->SetCache(instance, *ivalue);
        }
        else
        {
            PrMeasureVRangeADC->SetCache(instance, *ivalue);
        }
        SetCacheLocal(instance, *ivalue);
    }
}

void VIS72_VI_MEASURE_VRANGE::Read(const utl_IPinML& pins, FloatM1D& values)
{
    // unreachable: no one calls this API 
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter valueItr(values, pinItr);

    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
    {
        int instance = (*pinItr).GetInstance();
        *valueItr = (VI_ACCURACY_HIGH == PrVIAccuracy->GetCache(instance)) ?
                        PrMeasureVRangePVM->GetCache(instance):
                            PrMeasureVRangeADC->GetCache(instance);
    }
}

VIS72_VI_MEASURE_VRANGE_ADC::VIS72_VI_MEASURE_VRANGE_ADC( VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels )
        : UTL_PROPERTY_FLOAT_PM1D((int)propertyId, usageFlags, maxChannels, MAX_V_MV1 )
{
}

void VIS72_VI_MEASURE_VRANGE_ADC::GetConstraints (double& _min, double& _max) const
{
    _min = MIN_V_MV;
    _max = MAX_V_MV;
}

VIS72_VI_MEASURE_VRANGE_PVM::VIS72_VI_MEASURE_VRANGE_PVM( VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels )
        : UTL_PROPERTY_FLOAT_PM1D((int)propertyId, usageFlags, maxChannels, MAX_V_PVMMV1 )
{
}

void VIS72_VI_MEASURE_VRANGE_PVM::GetConstraints (double& _min, double& _max) const
{
    _min = MIN_V_PVMMV;
    _max = MAX_V_PVMMV1;
}

VIS72_VI_MEASURE_IRANGE::VIS72_VI_MEASURE_IRANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D((int)propertyId, usageFlags, maxChannels, MAX_I_MI4),
    PrForceType(nullptr),
    PrNumSlaves(nullptr)
{
}

void VIS72_VI_MEASURE_IRANGE::setProperties(VIS72_VI_FORCE_TYPE*    prForceType,
                                            VIS72_VI_PR_NUM_SLAVES* prNumSlaves)
{
    PrForceType = prForceType;
    PrNumSlaves = prNumSlaves;
}

//GCOV: no coverage but function still needed on HW
void VIS72_VI_MEASURE_IRANGE::GetConstraints (int /*hwtype*/, double& _min, double& _max) const
{
    _min = MIN_I_FI0; // MIN I is -1A in FI mode
    _max = MAX_I_MI; // MAX I is +1A in FV mode
}

void VIS72_VI_MEASURE_IRANGE::GetConstraints(const utl_IPinML& pins, FloatM1D& _min, FloatM1D& _max) const
{
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter minItr(_min, pinItr);
    utl_IRWFloatM1DIter maxItr(_max, pinItr);
    for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr)
    {
        int ftype = PrForceType->GetCache((*pinItr).GetInstance());
        GetConstraints(*pinItr, ftype, *minItr, *maxItr);    
    }
}

void VIS72_VI_MEASURE_IRANGE::GetConstraints(const utl_PinSRec& pin, const int ftype, double& _min, double& _max) const
{
    if(VI_FORCE_I == ftype)
    {
        // need to adjust max/min to support ganged mode
        unsigned int const gangMultiplier(VIS72_VI_SUPPORT::GetPclGangMultiplier((unsigned int)(PrNumSlaves->GetCache(pin.GetInstance()))+1));
        _min = VIS72::VI::MIN_I_FI * gangMultiplier;
        _max = VIS72::VI::MAX_I_FI * gangMultiplier;
    }
    else
    {
        // need to adjust max/min to support ganged mode
        unsigned int const gangMultiplier((unsigned int)(PrNumSlaves->GetCache(pin.GetInstance()))+1);
        _min = VIS72::VI::MIN_I_MI * gangMultiplier;
        _max = VIS72::VI::MAX_I_MI * gangMultiplier;
    }
}

VIS72_VI_MEASURE_MODE::VIS72_VI_MEASURE_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_MODE> ((int)propertyId , usageFlags , maxChannels, VI_MEASURE_AVERAGE)
{
    AddConstraint(VI_MEASURE_AVERAGE);
    AddConstraint(VI_MEASURE_SAMPLES);
}

VIS72_VI_MEASURE_CONFIG::VIS72_VI_MEASURE_CONFIG (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<VIS72_VI_MEASURE_CONF> ((int)propertyId , usageFlags , maxChannels, VIS72_VI_MEASURE_CONF_DPS_MI)
{
}

VIS72_VI_MEASURE_SAMPLES::VIS72_VI_MEASURE_SAMPLES (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_UNSIGNED_PM1D ((int)propertyId , usageFlags , maxChannels, MIN_SAMPLES)
{
}

void VIS72_VI_MEASURE_SAMPLES::GetConstraints (unsigned int & _min, unsigned int& _max) const
{
    _min = MIN_SAMPLES;
    _max = MAX_SAMPLES;
}

//VIS72_VI_MEASURE_SAMPLES_AVERAGE_COUNT
VIS72_VI_MEASURE_SAMPLES_AVGCOUNT::VIS72_VI_MEASURE_SAMPLES_AVGCOUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_UNSIGNED_PM1D((int)propertyId, usageFlags, maxChannels, DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT)
{
}

void VIS72_VI_MEASURE_SAMPLES_AVGCOUNT::GetConstraints(unsigned int & _min, unsigned int& _max) const
{
    _min = MIN_MEASURE_SAMPLES_AVERAGE_COUNT;
    _max = MAX_MEASURE_SAMPLES_AVERAGE_COUNT;
}

VIS72_VI_MEASURE_FILTER_TYPE::VIS72_VI_MEASURE_FILTER_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE> ((int)propertyId , usageFlags, maxChannels, VI_FILTER_LOW_PASS)
{
    AddConstraint( VI_FILTER_LOW_PASS );
}

VIS72_VI_MEASURE_FILTER_FREQUENCY::VIS72_VI_MEASURE_FILTER_FREQUENCY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D ((int)propertyId , usageFlags , maxChannels,   MEASURE_FILTER_FREQUENCY)
{
}

VIS72_VI_MEASURE_METHOD::VIS72_VI_MEASURE_METHOD (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_S<MEASURE_METHOD> ((int)propertyId , usageFlags , MEASURE_PARALLEL)
{
    AddConstraint(MEASURE_SERIAL);
    AddConstraint(MEASURE_PARALLEL);
}

VIS72_VI_READ_MEASURE_AVERAGE::VIS72_VI_READ_MEASURE_AVERAGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin, bool enableDMAImprovement)
    : UTL_PROPERTY_FLOAT_PM1D ((int)propertyId , usageFlags, maxChannels, 0.0 ),
        m_pAdmin(pAdmin),        //pointer to admin
        m_EnableDMAImprovement(enableDMAImprovement)
{
    m_Criteria.AddInt    ((int)CRITERIA_ID_ALLWAYS, UTL_CRITERION_CONSTANT, NULL);
}

VIS72_VI_ADMIN* VIS72_VI_READ_MEASURE_AVERAGE::GetAdmin()
{
    assert (NULL !=m_pAdmin);
    return m_pAdmin;
}

void VIS72_VI_READ_MEASURE_AVERAGE::Read (const utl_IPinML& pins,   FloatM1D& retValue  )
{
    utl_IPinMLIter piter;
    LTXC::Core::Resource rsrcWithSlaves;
    int max_meas_count = 0;
    
    //wait for the hardware to finish measuring
    VIS72_VI_SUPPORT::WaitForReady(pins);

    // Update the measure count
    std::map<int,unsigned int> results_count;
    VIS72_VI_SUPPORT::ReadDMA(pins, MEAS_BUF_POINTER, results_count);
    
    for(piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        unsigned int count = results_count[(*piter).GetTesterBusResourceItem().getRsrcNum()];
        
        // Update the cache for the measure count
        if(!VIS72_VI_SUPPORT::IsSim())
        {
            PrMeasureCount->SetCache(instance, count);
        }
        else
        {
            count = PrMeasureCount->GetCache(instance);
        }
        
        // get the maximum measure count
        if(count > max_meas_count)
        {
            max_meas_count = count;
        }
        
        // extend the selection to include the slaves
        if(0 < PrNumSlaves->GetCache(instance))
        {
            rsrcWithSlaves |= GetAdmin()->Gang()->GetResourceGang(piter->GetTesterBusResourceItem(), pins);   
        }
        else
        {
            rsrcWithSlaves |= piter->GetTesterBusResourceItem();
        }
    }

    // Get the hardware context:
    LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
    
    // Need to do one segment at a time in case MT is disabled:
    for(LTXC::Core::SegmentRsrcIter segiter(rsrcWithSlaves); !segiter.atEnd(); ++segiter)
    {
        LTXC::Core::Register &reg(hwc.getRegister()); 
        reg.setResource(*segiter); // Assure HWC references our instrument. 
        
        // Make sure this selection will no longer receive events to avoid an event overflow alarm
        reg.write(START_MEASUREMENT,        0x0 | START_MEASUREMENT_GATE_EN_WE);
        reg.write(GATE_EVENT_CONFIG,        0x0 | GATE_EVENT_CONFIG_EVNT_EN_WE);
        reg.write(MEASURE_EVENTS_CONFIG,    MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE | 
                                            MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE | 
                                            MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE);
        // set the capture pointer to the start for reading
        reg.write(DDR_CAPTURE_POINTER,      0x0);
    }

    // make sure the number of pins and results fit in the result array
    if(pins.GetNumPins() > retValue.GetSize(0))
    {
        // unreachable: caught by Validate
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Results array is not large enough to hold all the results from the pin selection(VI.ReadMeasureAverage).";
        UTL_ReportError(
            UTL_ERR_GENERIC_CRITICAL,
            s.str().c_str(),
            *propMgr->GetCurrentPins(),
            NO_SITES,
            IntS(retValue.GetSize(0)),
            __FILE__,
            __LINE__);
        return;
    }

    // only read back by DMA hydrant if we actually have more than 1 sample    
    if(1 < max_meas_count || !m_EnableDMAImprovement)
    {    
        // Space where to DMA the raw results from the HW:
        std::map<int,LTXC::Cosmos::ArrayOfInt> resultmap;
        // This checker is used for PMVIx when there is no measurement in memory.
        if (0 < max_meas_count)
        {
            VIS72_VI_SUPPORT::ReadDMA_Hydrant(
                    rsrcWithSlaves, CAPTURE_MEMORY_DATA, max_meas_count, resultmap); //read slaves too!
        }
        
        // Process the results
        utl_IRWFloatM1DIter viter(retValue, piter);
        for(piter = pins.Begin(); !piter.End(); ++piter)
        {
            double resultSum = 0;
            //check ganging
            int numSlaves = PrNumSlaves->GetCache((*piter).GetInstance());
            int forceMode = PrForceMode->GetCache((*piter).GetInstance());
            double measureIRange = PrMeasureIRange->GetCache((*piter).GetInstance());
            int maxGang = numSlaves+1;
            
            if (measureIRange <= MAX_I_FV2)
            {
                //for low current ranges don't add the slaves
                maxGang = 1;
            }
            if (forceMode > VIS72_VI_FV6)
            {
                //in case of PCL take PCL ganging
                maxGang = VIS72_VI_SUPPORT::GetPclGangMultiplier(numSlaves+1);
            }
            
            for (int iGang = 0; iGang < maxGang; ++iGang)
            {
                double result = 0.0;
                int iGangOffset = iGang;
                if ((forceMode > VIS72_VI_FV6) && (iGang>1))
                {
                    //In case of PCL ganging the
                    iGangOffset += 6;
                }
                if(VIS72_VI_SUPPORT::IsSim())
                {
                    // modify the used values from the resultmap
                    unsigned int configMode(PrMeasureConfig->GetCache(piter->GetInstance()));
                    for (int i=0; i < resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum() + iGangOffset].size(); ++i)
                    {
                        if ((VIS72_VI_MEASURE_CONF_DPS_MV_10V == configMode) || (VIS72_VI_MEASURE_CONF_DPS_MV_20V == configMode))
                        {
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum() + iGangOffset][i] = 0;
                        }
                        else if ((VIS72_VI_MEASURE_CONF_PVM_MV_6V == configMode) || (VIS72_VI_MEASURE_CONF_PVM_MV_20V == configMode))
                        {
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum() + iGangOffset][i] = 3 << MEASURED_VALUE_M_MODE_OFFSET;
                        }
                        else if (VIS72_VI_MEASURE_CONF_DPS_MI == configMode)
                        {
                            // DPS_MI: Measured hex value need to be filled
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum() + iGangOffset][i] = (1 << MEASURED_VALUE_M_MODE_OFFSET) | (int)((VIS72::VI::AD5560_MI_MID /10)*0x800000);
                        }
                        else if (VIS72_VI_MEASURE_CONF_PCL_MI == configMode)
                        {
                            // PCL_MI: Range should not be '0'
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum() + iGangOffset][i] = (2 << MEASURED_VALUE_M_MODE_OFFSET) | (1 << MEASURED_VALUE_RANGE_OFFSET);
                        }  
                    }
                }
                VIS72_VI_SUPPORT::MeasHexArrayToResults(
                                    (*piter).GetBoardSlot(),
                                    (*piter).GetBoardChannel() + iGangOffset,
                                    resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum() + iGangOffset],
                                    max_meas_count,
                                    PrMeasureCount->GetCache((*piter).GetInstance()),
                                    PrInvalidMeasureValue->GetCache((*piter).GetInstance()),
                                    result,
                                    NULL,
                                    iGang>0);//for slave add value to previous result
                
                resultSum += result;
            }
                
            *viter = resultSum;
        }
    }
    // Using read DMA for only one sample.
    else
    {
        // Space where to DMA the raw results from the HW:
        std::map<int, unsigned int> resultMap;
        
        if (1 == max_meas_count)
        {
            VIS72_VI_SUPPORT::ReadDMA(rsrcWithSlaves, CAPTURE_MEMORY_DATA, resultMap);
        }
        
        // Process the results
        utl_IRWFloatM1DIter viter(retValue, piter);
        for(piter = pins.Begin(); !piter.End(); ++piter)
        {
            double resultSum = 0;
            //check ganging
            int numSlaves = PrNumSlaves->GetCache((*piter).GetInstance());
            int forceMode = PrForceMode->GetCache((*piter).GetInstance());
            double measureIRange = PrMeasureIRange->GetCache((*piter).GetInstance());
            int maxGang = numSlaves+1;
            
            if (measureIRange <= MAX_I_FV2)
            {
                //for low current ranges don't add the slaves
                maxGang = 1;
            }
            if (forceMode > VIS72_VI_FV6)
            {
                //in case of PCL take PCL ganging
                maxGang = VIS72_VI_SUPPORT::GetPclGangMultiplier(numSlaves+1);
            }
            
            for (int iGang = 0; iGang < maxGang; ++iGang)
            {
                double result = 0.0;
                int iGangOffset = iGang;
                if ((forceMode > VIS72_VI_FV6) && (iGang>1))
                {
                    //In case of PCL ganging the
                    iGangOffset += 6;
                }
                
                if(VIS72_VI_SUPPORT::IsSim())
                {
                    // modify the used values from the resultmap
                    unsigned int configMode(PrMeasureConfig->GetCache(piter->GetInstance()));
                    if ((VIS72_VI_MEASURE_CONF_DPS_MV_10V == configMode) || (VIS72_VI_MEASURE_CONF_DPS_MV_20V == configMode))
                    {
                        resultMap[(*piter).GetTesterBusResourceItem().getRsrcNum() + iGangOffset] = 0;
                    }
                    else if ((VIS72_VI_MEASURE_CONF_PVM_MV_6V == configMode) || (VIS72_VI_MEASURE_CONF_PVM_MV_20V == configMode))
                    {
                        resultMap[(*piter).GetTesterBusResourceItem().getRsrcNum() + iGangOffset] = 3 << MEASURED_VALUE_M_MODE_OFFSET;
                    }
                    else if (VIS72_VI_MEASURE_CONF_DPS_MI == configMode)
                    {
                        // DPS_MI: Measured hex value need to be filled
                        resultMap[(*piter).GetTesterBusResourceItem().getRsrcNum() + iGangOffset] = (1 << MEASURED_VALUE_M_MODE_OFFSET) | (int)((VIS72::VI::AD5560_MI_MID /10)*0x800000);
                    }
                    else if (VIS72_VI_MEASURE_CONF_PCL_MI == configMode)
                    {
                        // PCL_MI: Range should not be '0'
                        resultMap[(*piter).GetTesterBusResourceItem().getRsrcNum() + iGangOffset] = (2 << MEASURED_VALUE_M_MODE_OFFSET) | (1 << MEASURED_VALUE_RANGE_OFFSET);
                    }  
                }
                VIS72_VI_SUPPORT::MeasHexToResult(
                                    (*piter).GetBoardSlot(),
                                    (*piter).GetBoardChannel() + iGangOffset,
                                    resultMap[(*piter).GetTesterBusResourceItem().getRsrcNum() + iGangOffset],
                                    PrInvalidMeasureValue->GetCache((*piter).GetInstance()),
                                    result,
                                    iGang>0);//for slave add value to previous result
                
                resultSum += result;
            }
                
            *viter = resultSum;
        }
    }
}

VIS72_VI_READ_MEASURE_SAMPLES::VIS72_VI_READ_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin)
    : UTL_PROPERTY_FLOAT_PM2D((int)propertyId, usageFlags),
        m_pAdmin(pAdmin)        //pointer to admin
{
    m_Criteria.AddInt    ((int)CRITERIA_ID_ALLWAYS, UTL_CRITERION_CONSTANT, NULL);
}

VIS72_VI_ADMIN* VIS72_VI_READ_MEASURE_SAMPLES::GetAdmin()
{
    assert (NULL !=m_pAdmin);
    return m_pAdmin;
}

void VIS72_VI_READ_MEASURE_SAMPLES::Read(const utl_IPinML& pins, FloatM2D& retValue)
{
    utl_IPinMLIter piter;
    LTXC::Core::Resource rsrcWithSlaves;
    LTXC::Core::Resource rsrcToRead;
    int max_meas_count = 0;
    int max_samples = 0;
    int results_dim;
    
    //wait for the hardware to finish measuring
    VIS72_VI_SUPPORT::WaitForReady(pins);
    
    UnsignedM1D meas_count(pins.GetNumPins());
    PrMeasureCount->Read(pins, meas_count);
    bool hasMeasureI = PrMeasureIBool->GetCache();
    
	// Update the measure count
    std::map<int,unsigned int> results_count;
    VIS72_VI_SUPPORT::ReadDMA(pins, MEAS_BUF_POINTER, results_count);
    for(piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        unsigned int count = results_count[piter->GetTesterBusResourceItem().getRsrcNum()];
        int samples = PrMeasureSamples->GetCache(instance);
        
        // Update the cache for the measure count
        if(!VIS72_VI_SUPPORT::IsSim())
        {
            PrMeasureCount->SetCache(instance, count);
        }
        else
        {
            count = PrMeasureCount->GetCache(instance);
        }
        
        // get the maximum sample count
        if(samples > max_samples)
        {
            max_samples = samples;
        }
        
        // get the maximum measure count
        if(count > max_meas_count)
        {
            max_meas_count = count;
        }
        
        // extend the selection to include the slaves
        if(0 < PrNumSlaves->GetCache(instance))
        {
            if (hasMeasureI)
            {
                rsrcWithSlaves |= GetAdmin()->Gang()->GetResourceGang(piter->GetTesterBusResourceItem(), pins);
                rsrcToRead |= GetAdmin()->Gang()->GetResourceGang(piter->GetTesterBusResourceItem(), pins);    
            }
            else
            {
                rsrcWithSlaves |= GetAdmin()->Gang()->GetResourceGang(piter->GetTesterBusResourceItem(), pins);
                rsrcToRead |= piter->GetTesterBusResourceItem();    
            }

        } 
        else
        {
            rsrcWithSlaves |= piter->GetTesterBusResourceItem();
            rsrcToRead |= piter->GetTesterBusResourceItem();
        }
    }

    // Get the hardware context:
    LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
    
    // Need to do one segment at a time in case MT is disabled:
    for(LTXC::Core::SegmentRsrcIter segiter(rsrcWithSlaves); !segiter.atEnd(); ++segiter)
    {
        LTXC::Core::Register &reg(hwc.getRegister()); 
        reg.setResource(*segiter); // Assure HWC references our instrument. 
        
        // Make sure this selection will no longer receive events to avoid an event overflow alarm
        reg.write(START_MEASUREMENT,        0x0 | START_MEASUREMENT_GATE_EN_WE);
        reg.write(GATE_EVENT_CONFIG,        0x0 | GATE_EVENT_CONFIG_EVNT_EN_WE);
        reg.write(MEASURE_EVENTS_CONFIG,    MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE | 
                                            MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE | 
                                            MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE);
        // set the capture pointer to the start for reading
        reg.write(DDR_CAPTURE_POINTER,      0x0);
    }
    
    // Space where to DMA the raw results from the HW:
    std::map<int,LTXC::Cosmos::ArrayOfInt> resultmap;

    // if no measurements are available, use the user samples
    if(1 > max_meas_count)
    {
    }
    else
    {   // but only read back if we actually had hardware samples to avoid a dma error
        VIS72_VI_SUPPORT::ReadDMA_Hydrant(
            rsrcToRead, CAPTURE_MEMORY_DATA, max_meas_count, resultmap);
    }
    
    // make sure the number of pins and results fit in the result array
    if((pins.GetNumPins() > retValue.GetSize(0)) || (max_meas_count > retValue.GetSize(1)))
    {
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Results array is not large enough to hold all the results from the pin selection (VI.ReadMeasureSamples).";
        UTL_ReportError(
            UTL_ERR_GENERIC_CRITICAL,
            s.str().c_str(),
            *propMgr->GetCurrentPins(),
            NO_SITES,
            IntS(retValue.GetSize(0)),
            __FILE__,
            __LINE__);
        return;
    }

    results_dim = retValue.GetSize(1);
    
    // put results into the user variable:
    for(SiteIter site = ActiveSites.Begin(); !site.End(); ++site)
    {
        FloatS2DRef res_persite = retValue[*site];
        double *start, *stop;
        double avg_value;
        res_persite.GetPointers(start, stop);

        for(utl_IPinMLIter piter = pins.Begin(*site); !piter.End(); ++piter)
        {
            //check ganging
            int numSlaves = PrNumSlaves->GetCache((*piter).GetInstance());
            int forceMode = PrForceMode->GetCache((*piter).GetInstance());
            double measureIRange = PrMeasureIRange->GetCache((*piter).GetInstance());
            int maxGang = numSlaves+1;
            
            if (measureIRange <= MAX_I_FV2)
            {
                //for low current ranges don't add the slaves
                maxGang = 1;
            }
            if (forceMode > VIS72_VI_FV6)
            {
                //in case of PCL take PCL ganging
                maxGang = VIS72_VI_SUPPORT::GetPclGangMultiplier(numSlaves+1);
            }
            if (numSlaves > 0 && !hasMeasureI )  //or is ganged and just measure v
            {
                maxGang = 1;
            }

            for (int iGang = 0; iGang < maxGang; ++iGang)
            {
                double* p_res;
                // if summarize take index based on master channel
                p_res = start + (results_dim * (*piter).GetPinIndex());

                int iGangOffset = iGang;
                if ((forceMode > VIS72_VI_FV6) && (iGang>1))
                {
                    //In case of PCL ganging the
                    iGangOffset += 6;
                }
                
                // create fake results when running in simulation
                if(VIS72_VI_SUPPORT::IsSim())
                {
                    // modify the used values from the resultmap
                    unsigned int configMode(PrMeasureConfig->GetCache(piter->GetInstance()));
                    for (int i=0; i < resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum() + iGangOffset].size(); ++i)
                    {
                        if ((VIS72_VI_MEASURE_CONF_DPS_MV_10V == configMode) || (VIS72_VI_MEASURE_CONF_DPS_MV_20V == configMode))
                        {
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum() + iGangOffset][i] = 0;
                        }
                        else if ((VIS72_VI_MEASURE_CONF_PVM_MV_6V == configMode) || (VIS72_VI_MEASURE_CONF_PVM_MV_20V == configMode))
                        {
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum() + iGangOffset][i] = 3 << MEASURED_VALUE_M_MODE_OFFSET;
                        }
                        else if (VIS72_VI_MEASURE_CONF_DPS_MI == configMode)
                        {
                            // DPS_MI: Measured hex value need to be filled
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum() + iGangOffset][i] = (1 << MEASURED_VALUE_M_MODE_OFFSET) | (int)((VIS72::VI::AD5560_MI_MID /10)*0x800000);
                        }
                        else if (VIS72_VI_MEASURE_CONF_PCL_MI == configMode)
                        {
                            // PCL_MI: Range should not be '0'
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum() + iGangOffset][i] = (2 << MEASURED_VALUE_M_MODE_OFFSET) | (1 << MEASURED_VALUE_RANGE_OFFSET);
                        }  
                    }
                }

                VIS72_VI_SUPPORT::MeasHexArrayToResults(
                        (*piter).GetBoardSlot(),
                        (*piter).GetBoardChannel() + iGangOffset,
                        resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum() + iGangOffset] ,
                        std::max(PrMeasureSamples->GetCache((*piter).GetInstance()), (unsigned int)max_meas_count),
                        PrMeasureCount->GetCache((*piter).GetInstance()),
                        PrInvalidMeasureValue->GetCache((*piter).GetInstance()),
                        avg_value,
                        p_res,
                        iGang>0);//for slave add value to previous result
            }
        }
    }
}

VIS72_VI_READ_MEASURE_COUNT::VIS72_VI_READ_MEASURE_COUNT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_UNSIGNED_PM1D ((int)propertyId , usageFlags, maxChannels, 0 )
{
}

void VIS72_VI_READ_MEASURE_COUNT::Read (const utl_IPinML& pins,  UnsignedM1D& value)
{
    utl_IPinMLIter piter;
    utl_IRWUnsignedM1DIter viter(value, piter);
    
    if (UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) 
    {
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Read Measure Count not supported in bus sequences.";
        UTL_ReportError(
            UTL_ERR_GENERIC_CRITICAL,
            s.str().c_str(),
            *propMgr->GetCurrentPins(),
            NO_SITES,
            UTL_VOID,
            __FILE__,
            __LINE__);
        return;
    }

    if(VIS72_VI_SUPPORT::IsSim())
    {
        for(piter = pins.Begin(); !piter.End(); ++piter)
        {
            *viter = GetCache((*piter).GetInstance());
        }
    }
    else
    {
        std::map<int,unsigned int> results;
        
        VIS72_VI_SUPPORT::ReadDMA(pins, MEAS_BUF_POINTER, results);

        for(piter = pins.Begin(); !piter.End(); ++piter)
        {
            *viter = results[(*piter).GetTesterBusResourceItem().getRsrcNum()];
            SetCache((*piter).GetInstance(), *viter);
        }
    }
}

