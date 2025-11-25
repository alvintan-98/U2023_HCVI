/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

#include "vis72_tmu_lb_pr_misc.h"
#include "vis72_tmu_lb_pr_levels.h"
#include "PHX_VIS72.h"

namespace VIS72_TMU_LB
{
    extern UTL_PROPERTY_MANAGER* ThePropertyManager;
}

using namespace VIS72_TMU_LB;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

namespace
{
    struct STRUCT_HW_I_SETUP
    {
        double i_min;
        double i_max;
        double rsense;
        unsigned int reg_iol;
        unsigned int reg_ioh;
    };
    
    STRUCT_HW_I_SETUP hw_i_setup[7] =
    {
        {VIS72::VI::MIN_I_MI0, VIS72::VI::MAX_I_MI0, VIS72::VI::RSENSE_FV6, AD5560_CPL_DAC_X1_5UA,     AD5560_CPH_DAC_X1_5UA},
        {VIS72::VI::MIN_I_MI1, VIS72::VI::MAX_I_MI1, VIS72::VI::RSENSE_FV5, AD5560_CPL_DAC_X1_25UA,    AD5560_CPH_DAC_X1_25UA},
        {VIS72::VI::MIN_I_MI2, VIS72::VI::MAX_I_MI2, VIS72::VI::RSENSE_FV4, AD5560_CPL_DAC_X1_250UA,   AD5560_CPH_DAC_X1_250UA},
        {VIS72::VI::MIN_I_MI3, VIS72::VI::MAX_I_MI3, VIS72::VI::RSENSE_FV3, AD5560_CPL_DAC_X1_2_5MA,   AD5560_CPH_DAC_X1_2_5MA},
        {VIS72::VI::MIN_I_MI4, VIS72::VI::MAX_I_MI4, VIS72::VI::RSENSE_FV2, AD5560_CPL_DAC_X1_25MA,    AD5560_CPH_DAC_X1_25MA},
        {VIS72::VI::MIN_I_MI5, VIS72::VI::MAX_I_MI5, VIS72::VI::RSENSE_FV1, AD5560_CPL_DAC_X1_EXT_R2,  AD5560_CPH_DAC_X1_EXT_R2},
        {VIS72::VI::MIN_I_MI6, VIS72::VI::MAX_I_MI6, VIS72::VI::RSENSE_FV0, AD5560_CPL_DAC_X1_EXT_R1,  AD5560_CPH_DAC_X1_EXT_R1},
    };
}

//-----------------------------------------------------------------------------------------
// VIS72_TMU_PR_VLEVELS_SETUP
//-----------------------------------------------------------------------------------------
VIS72_TMU_PR_VLEVELS_SETUP::VIS72_TMU_PR_VLEVELS_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), PrVis72TmuVoh(nullptr), PrVis72TmuVol(nullptr)
{
}

void VIS72_TMU_PR_VLEVELS_SETUP::SetupCriteria()
{
    assert(NULL != PrVis72TmuVoh);
    assert(NULL != PrVis72TmuVol);

    m_CriteriaVLevels_VOH.AddDouble   ((int)CRITERIA_ID_VOH_VOH,    UTL_CRITERION_SCALAR,   PrVis72TmuVoh);
    m_CriteriaVLevels_VOL.AddDouble   ((int)CRITERIA_ID_VOL_VOL,    UTL_CRITERION_SCALAR,   PrVis72TmuVol);
    m_CriteriaVLevels_VOLVOH.AddDouble((int)CRITERIA_ID_VOLVOH_VOL, UTL_CRITERION_SCALAR,   PrVis72TmuVol);
    m_CriteriaVLevels_VOLVOH.AddDouble((int)CRITERIA_ID_VOLVOH_VOH, UTL_CRITERION_SCALAR,   PrVis72TmuVoh);
}

void VIS72_TMU_PR_VLEVELS_SETUP::setPropertiesAndCriteria(VIS72_TMU_PR_VOH* prVis72TmuVoh, VIS72_TMU_PR_VOL* prVis72TmuVol)
{
    PrVis72TmuVoh = prVis72TmuVoh;
    PrVis72TmuVol = prVis72TmuVol;
    SetupCriteria();
}

bool VIS72_TMU_PR_VLEVELS_SETUP::CheckHysteresis(const utl_IPinML& pins, const UTL_TMU_VLEVELS_STRUCT& value)
{
    if( value.VohHysteresis == UTL_VOID && value.VolHysteresis == UTL_VOID)
    {
        return true;
    }

    std::stringstream s;
    s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Setting of hysteresis is not supported (PMVI TMU VLEVELS SETUP)";
    UTL_ReportError(
        UTL_ERR_INVALID_PARAMETER,
        s.str().c_str(),
        NO_SITES, UTL_VOID, __FILE__, __LINE__);

    return false;
}

bool VIS72_TMU_PR_VLEVELS_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_TMU_VLEVELS_STRUCT& st = static_cast<const UTL_TMU_VLEVELS_STRUCT&>(value);

    if (!CheckHysteresis(pins, st))
    {
        return false;
    }

    // Call the validate methods of the atomic properties.
    // Note that this should be done through the Property Manager so that it can save the values
    // into the property cache in the event of data entry when the Write method will not be called.
    bool success = false;
    switch(st.Task)
    {
    case UTL_TMU_VOH_TASK:
        success = ThePropertyManager->ValidateProperty(TMU_PR_VOH, pins, st.VohLevel );
        break;

    case UTL_TMU_VOL_TASK:
        success  = ThePropertyManager->ValidateProperty(TMU_PR_VOL, pins, st.VolLevel );
        break;

    case UTL_TMU_VOHVOL_TASK:
        success =
                ThePropertyManager->ValidateProperty(TMU_PR_VOH, pins, st.VohLevel ) &&
                ThePropertyManager->ValidateProperty(TMU_PR_VOL, pins, st.VolLevel );
        break;

    default:

        std::stringstream s;
        s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported API (PMVI TMU VLEVELS SETUP Validate)";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        s.str().c_str(),
                        NO_SITES,
                        IntS(st.Task),
                        __FILE__, __LINE__);
        success = false;
        break;
    }

    return success;
}

void VIS72_TMU_PR_VLEVELS_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_VLEVELS_STRUCT& st = static_cast<const UTL_TMU_VLEVELS_STRUCT&>(value);

    switch (st.Task)
    {
        case UTL_TMU_VOH_TASK:
            WriteVoh(pins, st.VohLevel);
            break;
        case UTL_TMU_VOL_TASK:
            WriteVol(pins, st.VolLevel);
            break;
        case UTL_TMU_VOHVOL_TASK:
            WriteVohVol(pins, st.VohLevel, st.VolLevel);
            break;
        default:
            break;
    }
}

unsigned int VIS72_TMU_PR_VLEVELS_SETUP::LevelToReg(double level)
{
    return static_cast<unsigned int>(static_cast<int>((((level + 2.5)/(22.5)) * 0xFFFF) + 0.5));
}

void VIS72_TMU_PR_VLEVELS_SETUP::WriteVoh(const utl_IPinML& pins, const FloatM1D& vohLevel)
{
    UTL_SERIALIZER serializer (pins, m_CriteriaVLevels_VOH);
    serializer.SetDouble(CRITERIA_ID_VOH_VOH, vohLevel);
    UTL_SERIALIZER_PHX_ITER iter(serializer);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        double level = iter.GetNewDoubleValue(CRITERIA_ID_VOH_VOH);
        LTXC::Core::Register& HWregister = iter.GetRegister();
        HWregister.write(AD5560_CPH_DAC_X1, LevelToReg(level));
    }
}

void VIS72_TMU_PR_VLEVELS_SETUP::WriteVol(const utl_IPinML& pins, const FloatM1D& volLevel)
{
    UTL_SERIALIZER serializer (pins, m_CriteriaVLevels_VOL);
    serializer.SetDouble(CRITERIA_ID_VOL_VOL, volLevel);
    UTL_SERIALIZER_PHX_ITER iter(serializer);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        double level = iter.GetNewDoubleValue(CRITERIA_ID_VOL_VOL);
        LTXC::Core::Register& HWregister = iter.GetRegister();
        HWregister.write(AD5560_CPL_DAC_X1, LevelToReg(level));
    }
}

void VIS72_TMU_PR_VLEVELS_SETUP::WriteVohVol(const utl_IPinML& pins, const FloatM1D& vohLevel, const FloatM1D& volLevel)
{
    UTL_SERIALIZER serializer (pins, m_CriteriaVLevels_VOLVOH);
    serializer.SetDouble(CRITERIA_ID_VOLVOH_VOL, volLevel);
    serializer.SetDouble(CRITERIA_ID_VOLVOH_VOH, vohLevel);
    UTL_SERIALIZER_PHX_ITER iter(serializer);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        double level_vol = iter.GetNewDoubleValue(CRITERIA_ID_VOLVOH_VOL);
        double level_voh = iter.GetNewDoubleValue(CRITERIA_ID_VOLVOH_VOH);
        LTXC::Core::Register& HWregister = iter.GetRegister();

        HWregister.write(AD5560_CPL_DAC_X1, LevelToReg(level_vol));
        HWregister.write(AD5560_CPH_DAC_X1, LevelToReg(level_voh));
    }
}

//-----------------------------------------------------------------------------------------
// VIS72_TMU_PR_ILEVELS_SETUP
//-----------------------------------------------------------------------------------------
VIS72_TMU_PR_ILEVELS_SETUP::VIS72_TMU_PR_ILEVELS_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
            m_CriteriaVLevels_IOH(false),
            m_CriteriaVLevels_IOL(false),
            m_CriteriaVLevels_IOLIOH(false),
            PrVis72TmuIoh(nullptr),
            PrVis72TmuIol(nullptr),
            PrVis72ViMeasureIRange(nullptr)
{
}

void VIS72_TMU_PR_ILEVELS_SETUP::SetupCriteria()
{
    assert(NULL != PrVis72TmuIoh);
    assert(NULL != PrVis72TmuIol);

    m_CriteriaVLevels_IOH.AddDouble   ((int)CRITERIA_ID_IOH_IOH,        UTL_CRITERION_SCALAR,   PrVis72TmuIoh);
    m_CriteriaVLevels_IOL.AddDouble   ((int)CRITERIA_ID_IOL_IOL,        UTL_CRITERION_SCALAR,   PrVis72TmuIol);
    m_CriteriaVLevels_IOLIOH.AddDouble((int)CRITERIA_ID_IOLIOH_IOL,     UTL_CRITERION_SCALAR,   PrVis72TmuIol);
    m_CriteriaVLevels_IOLIOH.AddDouble((int)CRITERIA_ID_IOLIOH_IOH,     UTL_CRITERION_SCALAR,   PrVis72TmuIoh);
}

void VIS72_TMU_PR_ILEVELS_SETUP::setPropertiesAndCriteria(VIS72_TMU_PR_IOH* prVis72TmuIoh, VIS72_TMU_PR_IOL* prVis72TmuIol)
{
    PrVis72TmuIoh = prVis72TmuIoh;
    PrVis72TmuIol = prVis72TmuIol;
    SetupCriteria();
}

void VIS72_TMU_PR_ILEVELS_SETUP::setProperties(UTL_PROPERTY_FLOAT_PM1D* prVis72ViMeasureIRange)
{
    PrVis72ViMeasureIRange = prVis72ViMeasureIRange;
}

bool VIS72_TMU_PR_ILEVELS_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_TMU_ILEVELS_STRUCT& st = static_cast<const UTL_TMU_ILEVELS_STRUCT&>(value);

    if((st.IohHysteresis != UTL_VOID) || (st.IolHysteresis != UTL_VOID))
    {
        std::stringstream s;
        s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Setting of hysteresis is not supported (PMVI TMU ILEVELS SETUP)";
        UTL_ReportError(
            UTL_ERR_INVALID_PARAMETER,
            s.str().c_str(),
            NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    switch(st.Task)
    {
    case UTL_TMU_IOH_TASK:
        return ThePropertyManager->ValidateProperty( TMU_PR_IOH , pins, st.IohLevel);

    case UTL_TMU_IOL_TASK:
        return ThePropertyManager->ValidateProperty( TMU_PR_IOL, pins, st.IolLevel );

    case UTL_TMU_IOHIOL_TASK:
        return
                ThePropertyManager->ValidateProperty( TMU_PR_IOH, pins, st.IohLevel ) &&
                ThePropertyManager->ValidateProperty( TMU_PR_IOL, pins, st.IolLevel );

    default:
        std::stringstream s;
        s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported API (PMVI TMU ILEVELS SETUP Validate)";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        s.str().c_str(),
                        NO_SITES,
                        IntS(st.Task),
                        __FILE__, __LINE__);
        return false;;
    }
}

void VIS72_TMU_PR_ILEVELS_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_ILEVELS_STRUCT& st = static_cast<const UTL_TMU_ILEVELS_STRUCT&>(value);

    switch (st.Task)
    {
        case UTL_TMU_IOH_TASK:
            WriteIoh(pins, st.IohLevel);
            break;
        case UTL_TMU_IOL_TASK:
            WriteIol(pins, st.IolLevel);
            break;        
        case UTL_TMU_IOHIOL_TASK:
            WriteIohIol(pins, st.IohLevel, st.IolLevel);
            break;
        default:
            break;
    }
}

unsigned int VIS72_TMU_PR_ILEVELS_SETUP::LevelToReg(double level, int rangeindex)
{
    return (static_cast<unsigned int>(static_cast<int>((((level * hw_i_setup[rangeindex].rsense * VIS72::VI::AD5560::MI_AMP_GAIN * 0xFFFF)/(22.5)) + 0x8000)+0.5)));
}

void VIS72_TMU_PR_ILEVELS_SETUP::WriteIoh(const utl_IPinML& pins, const FloatM1D& iohLevel)
{
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter viter(iohLevel, piter);
    for (piter = pins.Begin() ; !piter.End() ; ++piter)
    {
        double irange_max = PrVis72ViMeasureIRange->GetCache(piter->GetInstance());
        double irange_min;

        if(irange_max > VIS72::VI::MAX_I_FV2)
        {
            irange_min = VIS72::VI::MIN_I_FV;
        }
        else
        {
            irange_min = -irange_max;
        }

        if(((*viter) > irange_max) || ((*viter) < irange_min))
        {
            std::stringstream s;
            s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": IOH value outside of current VI MIrange (" << irange_max << "A)";
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                s.str().c_str(),
                *ThePropertyManager->GetCurrentPins(),
                NO_SITES,
                iohLevel,
                __FILE__,
                __LINE__);
        }
    }

    UTL_SERIALIZER serializer (pins, m_CriteriaVLevels_IOH);
    serializer.SetDouble(CRITERIA_ID_IOH_IOH, iohLevel);
    UTL_SERIALIZER_PHX_ITER iter(serializer);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        double level = iter.GetNewDoubleValue(CRITERIA_ID_IOH_IOH);

        LTXC::Core::Register& HWregister = iter.GetRegister();

        for(int index = 0; index < 7; ++index)
        {
            double range_level = level;
            if      (range_level < hw_i_setup[index].i_min) { range_level = hw_i_setup[index].i_min; }
            else if (range_level > hw_i_setup[index].i_max) { range_level = hw_i_setup[index].i_max; }

            HWregister.write(hw_i_setup[index].reg_ioh, LevelToReg(range_level, index));
        }
    }    
}

void VIS72_TMU_PR_ILEVELS_SETUP::WriteIol(const utl_IPinML& pins, const FloatM1D& iolLevel)
{
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter viter(iolLevel, piter);
    for (piter = pins.Begin() ; !piter.End() ; ++piter)
    {
        double irange_max = PrVis72ViMeasureIRange->GetCache(piter->GetInstance());
        double irange_min;

        if(irange_max > VIS72::VI::MAX_I_FV2)
        {
            irange_min = VIS72::VI::MIN_I_FV;
        }
        else
        {
            irange_min = -irange_max;
        }

        if(((*viter) > irange_max) || ((*viter) < irange_min))
        {
            std::stringstream s;
            s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": IOL value outside of current VI MIrange (" << irange_max << "A)";
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                s.str().c_str(),
                *ThePropertyManager->GetCurrentPins(),
                NO_SITES,
                iolLevel,
                __FILE__,
                __LINE__);
        }
    }

    UTL_SERIALIZER serializer (pins, m_CriteriaVLevels_IOL);
    serializer.SetDouble(CRITERIA_ID_IOL_IOL, iolLevel);
    UTL_SERIALIZER_PHX_ITER iter(serializer);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        double level = iter.GetNewDoubleValue(CRITERIA_ID_IOL_IOL);

        LTXC::Core::Register& HWregister = iter.GetRegister();

        for(int index = 0; index < 7; ++index)
        {
            double range_level = level;
            if      (range_level < hw_i_setup[index].i_min) { range_level = hw_i_setup[index].i_min; }
            else if (range_level > hw_i_setup[index].i_max) { range_level = hw_i_setup[index].i_max; }

            HWregister.write(hw_i_setup[index].reg_iol, LevelToReg(range_level, index));
        }
    }
    
}

void VIS72_TMU_PR_ILEVELS_SETUP::WriteIohIol(const utl_IPinML& pins, const FloatM1D& iohLevel, const FloatM1D& iolLevel)
{
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter viter_iol(iolLevel, piter);
    utl_IRFloatM1DIter viter_ioh(iohLevel, piter);
    for (piter = pins.Begin() ; !piter.End() ; ++piter)
    {
        double irange_max = PrVis72ViMeasureIRange->GetCache(piter->GetInstance());
        double irange_min;

        if(irange_max > VIS72::VI::MAX_I_FV2)
        {
            irange_min = VIS72::VI::MIN_I_FV;
        }
        else
        {
            irange_min = -irange_max;
        }

        if(((*viter_iol) > irange_max) || ((*viter_iol) < irange_min))
        {
            std::stringstream s;
            s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": IOL value outside of current VI MIrange (" << irange_max << "A)";
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                s.str().c_str(),
                *ThePropertyManager->GetCurrentPins(),
                NO_SITES,
                iolLevel,
                __FILE__,
                __LINE__);
        }

        if(((*viter_ioh) > irange_max) || ((*viter_ioh) < irange_min))
        {
            std::stringstream s;
            s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": IOH value outside of current VI MIrange (" << irange_max << "A)";
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                s.str().c_str(),
                *ThePropertyManager->GetCurrentPins(),
                NO_SITES,
                iohLevel,
                __FILE__,
                __LINE__);
        }
    }

    UTL_SERIALIZER serializer (pins, m_CriteriaVLevels_IOLIOH);
    serializer.SetDouble(CRITERIA_ID_IOLIOH_IOH, iohLevel);
    serializer.SetDouble(CRITERIA_ID_IOLIOH_IOL, iolLevel);
    UTL_SERIALIZER_PHX_ITER iter(serializer);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        double iol_level = iter.GetNewDoubleValue(CRITERIA_ID_IOLIOH_IOL);
        double ioh_level = iter.GetNewDoubleValue(CRITERIA_ID_IOLIOH_IOH);

        LTXC::Core::Register& HWregister = iter.GetRegister();

        for(int index = 0; index < 7; ++index)
        {
            double range_level_iol = iol_level;
            if      (range_level_iol < hw_i_setup[index].i_min) { range_level_iol = hw_i_setup[index].i_min; }
            else if (range_level_iol > hw_i_setup[index].i_max) { range_level_iol = hw_i_setup[index].i_max; }

            double range_level_ioh = ioh_level;
            if      (range_level_ioh < hw_i_setup[index].i_min) { range_level_ioh = hw_i_setup[index].i_min; }
            else if (range_level_ioh > hw_i_setup[index].i_max) { range_level_ioh = hw_i_setup[index].i_max; }

            HWregister.write(hw_i_setup[index].reg_iol, LevelToReg(range_level_iol, index));
            HWregister.write(hw_i_setup[index].reg_ioh, LevelToReg(range_level_ioh, index));
        }
    }    
}
