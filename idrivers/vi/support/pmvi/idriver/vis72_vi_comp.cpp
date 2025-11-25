/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver (Compensation properties)                      *
* 2013-11-28 ADo                                                          *
\*************************************************************************/

#include "vis72_vi_comp.h"
#include "vis72_vi_support.h"   // for support functions

using namespace VIS72_VI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

extern UTL_PROPERTY_MANAGER* propMgr;
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Compensation Structured properties

VIS72_VI_BANDWIDTHV_SETUP::VIS72_VI_BANDWIDTHV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin)
    : UTL_PROPERTY_STRUCT_PINML((int)propertyId, usageFlags),
        m_pAdmin(pAdmin),       //pointer to admin
        PrForceMode(nullptr),
        PrNumSlaves(nullptr),
        PrCompensationVType(nullptr),
        PrCompensationVCLoad(nullptr)
{
}

void VIS72_VI_BANDWIDTHV_SETUP::setPropertiesAndCriteria(UTL_PROPERTY* prForceMode,
                                                         UTL_PROPERTY* prNumSlaves,
                                                         UTL_PROPERTY* prCompensationVType,
                                                         UTL_PROPERTY* prCompensationVCLoad)
{
    PrForceMode = prForceMode;
    PrNumSlaves = prNumSlaves;
    PrCompensationVType = prCompensationVType;
    PrCompensationVCLoad = prCompensationVCLoad;

    initCriteria();
}

void VIS72_VI_BANDWIDTHV_SETUP::initCriteria()
{
    // Criteria definition for connect setup property.
    // ID, type, driver property pointer or NULL, match/constant value (optional).
    assert (nullptr != PrCompensationVCLoad);
    assert (nullptr != PrCompensationVType);
    assert (nullptr != PrForceMode);
    assert (nullptr != PrNumSlaves);

    m_Criteria.AddDouble ((int)CRITERIA_ID_COMPENSATION_CLOAD,      UTL_CRITERION_SCALAR, PrCompensationVCLoad);
    m_Criteria.AddInt    ((int)CRITERIA_ID_COMPENSATION_TYPE,       UTL_CRITERION_SCALAR, PrCompensationVType );
    m_Criteria.AddInt    ((int)CRITERIA_ID_COMPENSATION_FORCE_MODE, UTL_CRITERION_SCALAR, PrForceMode );
    m_Criteria.AddInt    ((int)CRITERIA_ID_COMPENSATION_NUM_SLAVES, UTL_CRITERION_SCALAR, PrNumSlaves );
}

VIS72_VI_ADMIN* VIS72_VI_BANDWIDTHV_SETUP::GetAdmin()
{
    assert (NULL !=m_pAdmin);
    return m_pAdmin;
}

bool VIS72_VI_BANDWIDTHV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;

    switch (st.Task) 
    {
        case UTL_VI_BANDWIDTHV_TASK:
            if (!propMgr->ValidateProperty((int)VI_PR_COMPENSATIONV_TYPE, pins, st.CompensationType) ||
                !propMgr->ValidateProperty((int)VI_PR_COMPENSATIONV_CLOAD, pins, st.Load))
            {
                return false;
            }
            break;
        case UTL_VI_BANDWIDTH_FACTORS_TASK:
            // unreachable: only UTL_VI_BANDWIDTHV_TASK would be passed
            // nothing is passed in so there is nothing to validate?
            break;
        case UTL_VI_BANDWIDTH_NUM:
            // unreachable: only UTL_VI_BANDWIDTHV_TASK would be passed
            // nothing is passed in so there is nothing to validate?
            break;
        default:
            return false;
    }
    return true;
}

void VIS72_VI_BANDWIDTHV_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    if (!GetAdmin()->Gang()->CheckSlaves(pins))
    {
        return;
    }
    const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;
    switch ( st.Task )
    {
        case UTL_VI_BANDWIDTHV_TASK:
        {
            // Create the serializer object by giving it a reference to the criteria
            // and hand it the disconnect values:
            UTL_SERIALIZER serializer(pins, m_Criteria);

            serializer.SetDouble(CRITERIA_ID_COMPENSATION_CLOAD, st.Load);
            serializer.SetInt(CRITERIA_ID_COMPENSATION_TYPE, st.CompensationType);

            UTL_SERIALIZER_PHX_ITER iter(serializer);

            for (iter.Begin(); !iter.End(); ++iter)
            {
                // Get values from the serializer iterator. The New values are the input
                // parameters and the Old values are the previous settings from the
                // property cache.
                int compensationTypeNew  = iter.GetNewIntValue(CRITERIA_ID_COMPENSATION_TYPE);
                double compensationCLoadNew = iter.GetNewDoubleValue(CRITERIA_ID_COMPENSATION_CLOAD);
                int forceModeOld  = iter.GetOldIntValue(CRITERIA_ID_COMPENSATION_FORCE_MODE);
                int numSlavesOld  = iter.GetOldIntValue(CRITERIA_ID_COMPENSATION_NUM_SLAVES);
                
                VIS72_VI_SUPPORT::COMP_REG_CONTENT_STRUCT regs;
                VIS72_VI_SUPPORT::DetermineCompRegisterSettings (forceModeOld, numSlavesOld, compensationTypeNew, compensationCLoadNew, regs);
                
                LTXC::Core::Register& HWregister = iter.GetRegister();  // Get a Register with the HWContext and Resource factored in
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
            break;
        }
        case UTL_VI_BANDWIDTH_FACTORS_TASK:
        case UTL_VI_BANDWIDTH_NUM:
        default:
            break;
    }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Compensation Individual properties

VIS72_VI_DEFAULT_BANDWIDTH::VIS72_VI_DEFAULT_BANDWIDTH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin)
    : UTL_PROPERTY_INT_PINML((int)propertyId, usageFlags),
        m_pAdmin(pAdmin),        //pointer to admin
        PrForceMode(nullptr),
        PrNumSlaves(nullptr),
        PrCompensationVType(nullptr),
        PrCompensationVCLoad(nullptr)
{
}

void VIS72_VI_DEFAULT_BANDWIDTH::setPropertiesAndCriteria(UTL_PROPERTY* prForceMode,
                                                          UTL_PROPERTY* prNumSlaves,
                                                          UTL_PROPERTY* prCompensationVType,
                                                          UTL_PROPERTY* prCompensationVCLoad)
{
    PrForceMode = prForceMode;
    PrNumSlaves = prNumSlaves;
    PrCompensationVType = prCompensationVType;
    PrCompensationVCLoad = prCompensationVCLoad;

    initCriteria();
}
void VIS72_VI_DEFAULT_BANDWIDTH::initCriteria()
{
    // Criteria definition for connect setup property.
    // ID, type, driver property pointer or NULL, match/constant value (optional).
    assert (nullptr != PrCompensationVCLoad);
    assert (nullptr != PrCompensationVType);
    assert (nullptr != PrForceMode);
    assert (nullptr != PrNumSlaves);

    m_Criteria.AddDouble ((int)CRITERIA_ID_COMPENSATION_CLOAD,   UTL_CRITERION_SCALAR, PrCompensationVCLoad);
    m_Criteria.AddInt    ((int)CRITERIA_ID_COMPENSATION_TYPE,    UTL_CRITERION_SCALAR, PrCompensationVType );
    m_Criteria.AddInt    ((int)CRITERIA_ID_COMPENSATION_FORCE_MODE, UTL_CRITERION_SCALAR, PrForceMode );
    m_Criteria.AddInt    ((int)CRITERIA_ID_COMPENSATION_NUM_SLAVES, UTL_CRITERION_SCALAR, PrNumSlaves );
}

VIS72_VI_ADMIN* VIS72_VI_DEFAULT_BANDWIDTH::GetAdmin()
{
    assert (NULL !=m_pAdmin);
    return m_pAdmin;
}

void VIS72_VI_DEFAULT_BANDWIDTH::Write (const utl_IPinML& pins, const int& value)
{
    if (!GetAdmin()->Gang()->CheckSlaves(pins))
    {
        return;
    }
    UTL_SERIALIZER serializer(pins, m_Criteria);

    FloatM1D compensationLoadM1D(pins.GetNumPins(), VIS72::VI::DEFAULT_CLOAD);
    serializer.SetDouble(CRITERIA_ID_COMPENSATION_CLOAD, compensationLoadM1D);
    VICompensationTypeM1D compensationTypeM1D(pins.GetNumPins(), VI_COMP_MIN_OVERSHOOT);
    serializer.SetInt(CRITERIA_ID_COMPENSATION_TYPE, compensationTypeM1D);

    UTL_SERIALIZER_PHX_ITER iter(serializer);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        // Get values from the serializer iterator. The New values are the input
        // parameters and the Old values are the previous settings from the
        // property cache.
        int compensationTypeNew  = iter.GetNewIntValue(CRITERIA_ID_COMPENSATION_TYPE);
        double compensationCLoadNew = iter.GetNewDoubleValue(CRITERIA_ID_COMPENSATION_CLOAD);
        int forceModeOld  = iter.GetOldIntValue(CRITERIA_ID_COMPENSATION_FORCE_MODE);
        int numSlavesOld  = iter.GetOldIntValue(CRITERIA_ID_COMPENSATION_NUM_SLAVES);
        VIS72_VI_SUPPORT::COMP_REG_CONTENT_STRUCT regs;
        VIS72_VI_SUPPORT::DetermineCompRegisterSettings (forceModeOld, numSlavesOld, compensationTypeNew, compensationCLoadNew, regs);

        LTXC::Core::Register& HWregister = iter.GetRegister();  // Get a Register with the HWContext and Resource factored in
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

VIS72_VI_COMPENSATIONV_CLOAD::VIS72_VI_COMPENSATIONV_CLOAD (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D ((int)propertyId , usageFlags , maxChannels,   VIS72::VI::DEFAULT_CLOAD)
{
}

void VIS72_VI_COMPENSATIONV_CLOAD::GetConstraints (double& _min, double& _max) const
{
    _min = 0;
    _max = DBL_MAX;
}

VIS72_VI_COMPENSATIONV_TYPE::VIS72_VI_COMPENSATIONV_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_ENUM_PM1D <UTL::VI_COMPENSATION_TYPE> ((int)propertyId , usageFlags, maxChannels,  VI_COMP_MIN_OVERSHOOT)
{
    AddConstraint(VI_COMP_MIN_RISE_TIME);
    AddConstraint(VI_COMP_MIN_SETTLING_TIME);
    AddConstraint(VI_COMP_MIN_OVERSHOOT);
}

