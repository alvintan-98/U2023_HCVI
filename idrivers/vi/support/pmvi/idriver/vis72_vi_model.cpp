/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver (Model support properties)                     *
* 2013-11-28 ADo                                                          *
\*************************************************************************/

#include "vis72_vi_support.h"   // for support functions
#include "vis72_vi_config.h"
#include "vis72_vi_force.h"
#include "vis72_vi_measure.h"
#include "vis72_vi_clamp.h"
#include "vis72_vi_connect.h"
#include "vis72_vi_comp.h"
#include "vis72_vi_model.h"
#include "vis72_vi_misc.h"
#include <cstring>              // For memset
#include <math.h>               // fmax. fmin

using namespace VIS72_VI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace VIS72::VI;
using namespace VIS72::VI::PCL;
using namespace VIS72::VI::AD5560;

extern UTL_PROPERTY_MANAGER*    propMgr;

VIS72_VI_PT_INTR::VIS72_VI_PT_INTR(UTL_DRIVER* parent_driver, int hw_type, VIS72_VI_ADMIN* pAdmin) 
        : VI_PIN_TYPE_INTERPRETER(parent_driver, hw_type),
        m_pAdmin(pAdmin),        //pointer to admin
        PrConnectPath       (nullptr),
        PrGateState         (nullptr),
        PrForceMode         (nullptr),
        PrNumSlaves         (nullptr),
        PrCompensationVCLoad(nullptr),
        PrCompensationVType (nullptr),
        PrConfigV           (nullptr),
        PrConfigI           (nullptr),
        PrForceType         (nullptr),
        PrModelForceType    (nullptr),
        PrIClampMin         (nullptr),
        PrIClampMax         (nullptr),
        PrVForceRange       (nullptr),
        PrIForceRange       (nullptr),
        PrIForce            (nullptr),
        PrVIAccuracy        (nullptr),
        PrMeasureVRange     (nullptr),
        PrMeasureVRangeADC  (nullptr),
        PrMeasureVRangePVM  (nullptr),
        PrMeasureIRange     (nullptr),
        PrModelMeasureIRange(nullptr)
{    
}

void VIS72_VI_PT_INTR::setPropertiesAndCriteria(UTL_PROPERTY*                   prConnectPath,
                                                UTL_PROPERTY*                   prGateState,
                                                VIS72_VI_PR_FORCE_MODE*         prForceMode,
                                                UTL_PROPERTY*                   prNumSlaves,
                                                UTL_PROPERTY*                   prCompensationVCLoad,
                                                UTL_PROPERTY*                   prCompensationVType,
                                                VIS72_VI_CONFIG_V*              prConfigV,
                                                VIS72_VI_CONFIG_I*              prConfigI,
                                                VIS72_VI_FORCE_TYPE*            prForceType,
                                                VIS72_VI_MODEL_FORCE_TYPE*      prModelForceType,
                                                VIS72_VI_ICLAMP_MIN*            prIClampMin,
                                                VIS72_VI_ICLAMP_MAX*            prIClampMax,
                                                VIS72_VI_VFORCE_RANGE*          prVForceRange,
                                                VIS72_VI_IFORCE_RANGE*          prIForceRange,
                                                VIS72_VI_IFORCE*                prIForce,
                                                VIS72_VI_ACCURACY*              prVIAccuracy,
                                                VIS72_VI_MEASURE_VRANGE*        prMeasureVRange,
                                                VIS72_VI_MEASURE_VRANGE_ADC*    prMeasureVRangeADC,
                                                VIS72_VI_MEASURE_VRANGE_PVM*    prMeasureVRangePVM,
                                                VIS72_VI_MEASURE_IRANGE*        prMeasureIRange,
                                                VIS72_VI_MODEL_MEASI_RANGE*     prModelMeasureIRange)
{
    PrConnectPath        = prConnectPath;
    PrGateState          = prGateState;
    PrForceMode          = prForceMode;
    PrNumSlaves          = prNumSlaves;
    PrCompensationVCLoad = prCompensationVCLoad;
    PrCompensationVType  = prCompensationVType;
    PrConfigV            = prConfigV;
    PrConfigI            = prConfigI;
    PrForceType          = prForceType;
    PrModelForceType     = prModelForceType;
    PrIClampMin          = prIClampMin;
    PrIClampMax          = prIClampMax;
    PrVForceRange        = prVForceRange;
    PrIForceRange        = prIForceRange;
    PrIForce             = prIForce;
    PrVIAccuracy         = prVIAccuracy;
    PrMeasureVRange      = prMeasureVRange;
    PrMeasureVRangeADC   = prMeasureVRangeADC;
    PrMeasureVRangePVM   = prMeasureVRangePVM;
    PrMeasureIRange      = prMeasureIRange;
    PrModelMeasureIRange = prModelMeasureIRange;

    initCriteria();
};

void VIS72_VI_PT_INTR::initCriteria()
{
    assert (nullptr != PrConnectPath);
    assert (nullptr != PrGateState);
    assert (nullptr != PrForceMode);
    assert (nullptr != PrNumSlaves);
    assert (nullptr != PrConfigV);
    assert (nullptr != PrConfigI);
    assert (nullptr != PrCompensationVCLoad);
    assert (nullptr != PrCompensationVType);

    m_Criteria.AddInt    ((int)CRITERIA_ID_MODEL_SETUP_CONNECT_PATH,   UTL_CRITERION_SCALAR, PrConnectPath);
    m_Criteria.AddInt    ((int)CRITERIA_ID_MODEL_SETUP_GATE_STATE,     UTL_CRITERION_SCALAR, PrGateState);
    m_Criteria.AddInt    ((int)CRITERIA_ID_MODEL_SETUP_FORCE_MODE,     UTL_CRITERION_SCALAR, PrForceMode);
    m_Criteria.AddInt    ((int)CRITERIA_ID_MODEL_SETUP_NUM_SLAVES,     UTL_CRITERION_SCALAR, PrNumSlaves);
    m_Criteria.AddInt    ((int)CRITERIA_ID_MODEL_SETUP_NUM_SLAVES_CACHE,     UTL_CRITERION_SCALAR, PrNumSlaves);
    m_Criteria.AddDouble ((int)CRITERIA_ID_MODEL_SETUP_CONFIG_V,       UTL_CRITERION_SCALAR, PrConfigV);
    m_Criteria.AddDouble ((int)CRITERIA_ID_MODEL_SETUP_CONFIG_I,       UTL_CRITERION_SCALAR, PrConfigI);
    m_Criteria.AddDouble ((int)CRITERIA_ID_MODEL_SETUP_COMP_CLOAD,     UTL_CRITERION_SCALAR, PrCompensationVCLoad);
    m_Criteria.AddInt    ((int)CRITERIA_ID_MODEL_SETUP_COMP_TYPE,      UTL_CRITERION_SCALAR, PrCompensationVType );
}

VIS72_VI_ADMIN* VIS72_VI_PT_INTR::GetAdmin()
{
    assert (NULL !=m_pAdmin);
    return m_pAdmin;
}

void VIS72_VI_PT_INTR::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    VIS72_VI_SUPPORT::CHANNEL_CONFIG_STRUCT channelConfig;
    channelConfig.quadrant = Q1;
    channelConfig.output = DPS_FORCE;
    channelConfig.gang = 1;
    channelConfig.iClampMax = DBL_MAX;
    channelConfig.iClampMin = -DBL_MAX;
    bool determineChanConfResult = false;

    // The base class needs to be called first in order to initialize the
    // constraints tracking infrasructure.
    VI_PIN_TYPE_INTERPRETER::Write (pins, value);
    
    const UTLPinTypeStruct &pt_struct = (const UTLPinTypeStruct &)value;
    if (pt_struct.DoReset) 
    {
        GetAdmin()->Gang()->ClearGangMap(); // reset our usage map, new configuration coming

        return;
    }
    UTLPinType PT = pt_struct.PinTypeObjID;
    if (PT.Valid())
    {
        FloatS ICCMax = VIS72::VI::MAX_I_FV;
        bool channelConfigured=false;

        if (PT.GetBasicType() == PINTYPE_VI_PIN)
        {
            UTLVIPinType PPT = PT.GetVIPinType();
            if (PPT.Valid()) 
            {
                // Check that we don't have a mixture of instrument types across sites
                if (pins.GetAllTypes().GetNumHWTypes() > 1) {
                    
                    // Get the parent pin that knows all pins for all HWTypes for loaded sites
                    const utl_PinDriverCache *cache = pins.GetCache();
                    int numCachePins = cache->GetNumPins();
                    
                    // Find the pins that have more than one HWType across sites
                    std::set<std::pair<std::string, std::string> > pinsWithMixedHWType;
                    for (int idx(0); idx < numCachePins; ++idx) {
                        StringS pinName;
                        std::set<std::string> hwTypeNameSet;
                        for (SiteIter siteItr(LoadedSites.Begin()); !siteItr.End(); ++siteItr) {
                            utl_PinSRec const& pinSRec(cache->GetPinRec(*siteItr, idx));
                            pinName = pinSRec.GetPinName();

                            int hwTypeS = pinSRec.GetHardwareType();
                            std::string hwTypeName = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeName(hwTypeS);
                            hwTypeNameSet.insert(hwTypeName);
                        }
                        if(hwTypeNameSet.size() > 1) {
                            std::string hwTypeNames;
                            for(auto itr(hwTypeNameSet.begin()), etr(hwTypeNameSet.end()); itr != etr; ++itr) {
                                hwTypeNames.append(*itr);
                                hwTypeNames.append(" ");
                            }
                            pinsWithMixedHWType.insert(std::make_pair((const char*)pinName, hwTypeNames));
                        }
                    }
                    
                    if(pinsWithMixedHWType.size() > 0) {
                    
                        // Create error message strings
                        UTL_ErrorValueList mixedInstrumentErrors;
                        for(auto itr(pinsWithMixedHWType.begin()), etr(pinsWithMixedHWType.end()); itr != etr; ++itr) {
                            std::stringstream ss;
                            ss << "  Pin \"" << itr->first << "\"";
                            mixedInstrumentErrors.push_back(UTL_ErrorValueInfo(ss.str().c_str(), StringS((itr->second).c_str())));
                        }
                    
                        PT.SetResolveError();
                        std::stringstream s;
                        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": These pins contain an unsupported mixture of instruments:";
                        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                        s.str().c_str(),
                                        UTL_VOID, NO_SITES,
                                        mixedInstrumentErrors, __FILE__, __LINE__);
                        
                        return;
                    }
                }
    
                FloatS csVoltageMin = FloatS(UTL_VOID), csVoltageMax = FloatS(UTL_VOID), csCurrentMin = FloatS(UTL_VOID), csCurrentMax = FloatS(UTL_VOID);
                bool VoltageMinValid=false, VoltageMaxValid=false, CurrentMinValid=false, CurrentMaxValid=false;
                double dblVoltageMin = 0.0, dblVoltageMax = 0.0, dblCurrentMin = 0.0, dblCurrentMax = 0.0;
                
                if (PT.GetUserConstraints(PINTYPE_VOLTAGE, csVoltageMin, csVoltageMax))
                { 
                    // get here if the user has defined min or max constraint 
                    if (csVoltageMin != UTL_VOID) 
                    {
                        dblVoltageMin = csVoltageMin.GetScalarValue();
                        if (dblVoltageMin < 0.0)
                        {
                            VoltageMinValid = true;
                        }
                    }
                    if (csVoltageMax != UTL_VOID)
                    {
                        dblVoltageMax = csVoltageMax.GetScalarValue();
                        if (dblVoltageMax > 0.0)
                        {
                            VoltageMaxValid = true;
                        }
                    }
                }
                if (PT.GetUserConstraints(PINTYPE_CURRENT, csCurrentMin, csCurrentMax))
                {
                    // get here if the user has defined min or max constraint 
                    if (csCurrentMin != UTL_VOID) 
                    {
                        dblCurrentMin = csCurrentMin.GetScalarValue();
                        if (dblCurrentMin < 0.0)
                        {
                            CurrentMinValid = true;
                        }
                    }
                    if (csCurrentMax != UTL_VOID)
                    {
                        dblCurrentMax = csCurrentMax.GetScalarValue();
                        if (dblCurrentMax > 0.0)
                        {
                            CurrentMaxValid = true;
                        }
                    }
                }
                
                // Check Which quadrant should be used
                if ((VoltageMaxValid==true) && (CurrentMaxValid==true) && 
                    (VoltageMinValid==false) && (CurrentMinValid==false))
                {
                    // Q1
                    determineChanConfResult = 
                        VIS72_VI_SUPPORT::DetermineChannelConfiguration(dblVoltageMax, dblCurrentMax, channelConfig, true);
                    channelConfig.iClampMax = dblCurrentMax;
                    channelConfigured = true;
                }
                else if ((VoltageMaxValid==false) && (CurrentMaxValid==true) && 
                        (VoltageMinValid==true) && (CurrentMinValid==false))
                {
                    // Q2
                    determineChanConfResult = 
                        VIS72_VI_SUPPORT::DetermineChannelConfiguration(dblVoltageMin, dblCurrentMax, channelConfig, true);
                    channelConfig.iClampMax = dblCurrentMax;
                    channelConfigured = true;
                }
                else if ((VoltageMaxValid==false) && (CurrentMaxValid==false) && 
                        (VoltageMinValid==true) && (CurrentMinValid==true))
                {
                    // Q3
                    determineChanConfResult = 
                        VIS72_VI_SUPPORT::DetermineChannelConfiguration(dblVoltageMin, dblCurrentMin, channelConfig, true);
                    channelConfig.iClampMin = dblCurrentMin;
                    channelConfigured = true;
                }
                else if ((VoltageMaxValid==true) && (CurrentMaxValid==false) && 
                        (VoltageMinValid==false) && (CurrentMinValid==true))
                {
                    // Q4
                    determineChanConfResult = 
                        VIS72_VI_SUPPORT::DetermineChannelConfiguration(dblVoltageMax, dblCurrentMin, channelConfig, true);
                    channelConfig.iClampMin = dblCurrentMin;
                    channelConfigured = true;
                }
                else if ((VoltageMaxValid==true) && (CurrentMaxValid==true) && 
                        (VoltageMinValid==true) && (CurrentMinValid==true))
                {
                    unsigned int                            intGangQ3 = 1;
                    double                                  dblGang = 1.0;
                    
                    // All params set means Q1+Q3
                    determineChanConfResult = 
                        VIS72_VI_SUPPORT::DetermineChannelConfiguration(dblVoltageMax, dblCurrentMax, channelConfig/*, true*/); // Q1
                    channelConfigured = true;
                    
                    if (channelConfig.output == DPS_FORCE)
                    {
                        dblGang = dblCurrentMin / VIS72::VI::MIN_I_FV2;
                    }
                    else if ((channelConfig.output == DPS_EXTFORCE1) ||
                            (channelConfig.output == DPS_EXTFORCE2))
                    {
                        dblGang = dblCurrentMin / VIS72::VI::MIN_I_FV;
                    }
                    else
                    {
                        // Unknown output mode
                        determineChanConfResult = false;
                    }
                    
                    if ((dblGang > 0.0) && (dblGang <= 16.0))
                    {
                        if (dblGang > 8.0)
                        {
                            intGangQ3 = 16;
                        }
                        else if (dblGang > 4.0)
                        {
                            intGangQ3 = 8;
                        }
                        else if (dblGang > 2.0)
                        {
                            intGangQ3 = 4;
                        }
                        else if (dblGang > 1.0)
                        {
                            intGangQ3 = 2;
                        }
                        else 
                        {
                            intGangQ3 = 1;
                        }
                    }
                    else
                    {
                        // no ganing possible
                        determineChanConfResult = false;
                    }
                    
                    // Take the highest ganging as ganging.
                    if (intGangQ3 > channelConfig.gang)
                    {
                        channelConfig.gang = intGangQ3;
                    }
                    channelConfig.iClampMin = dblCurrentMin;
                    channelConfig.iClampMax = dblCurrentMax;
                }
                else
                {
                    if ((csVoltageMin == UTL_VOID) && (csVoltageMax == UTL_VOID) && 
                        (csCurrentMin == UTL_VOID) && (csCurrentMax == UTL_VOID))
                    {
                        // if no parameters are set, take the default config
                        channelConfig.quadrant = Q1;
                        channelConfig.output = DPS_FORCE;
                        channelConfig.gang = 1;
                        determineChanConfResult = true;
                    }
                    else
                    {
                        determineChanConfResult = false;
                    }
                }
                if (!(PPT.CheckControlFlag(UTLVIPinType::AllowGanging)) && (channelConfig.gang > 1))
                {
                    std::ostringstream messageStream;
                    messageStream << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": ";
                    messageStream << "Pintype parameters needs gang";
                    messageStream << channelConfig.gang;
                    messageStream << ", but its not allowed!";
                    
                    if (csVoltageMin != UTL_VOID)
                    {
                        messageStream << "VoltageMin= ";
                        messageStream << csVoltageMin.GetText();
                        messageStream << " ";
                    }
                    if (csVoltageMax != UTL_VOID)
                    {
                        messageStream << "VoltageMax= ";
                        messageStream << csVoltageMax.GetText();
                        messageStream << " ";
                    }
                    if (csCurrentMin != UTL_VOID)
                    {
                        messageStream << "CurrentMin= ";
                        messageStream << csCurrentMin.GetText();
                        messageStream << " ";
                    }
                    if (csCurrentMax != UTL_VOID)
                    {
                        messageStream << "CurrentMax= ";
                        messageStream << csCurrentMax.GetText();
                        messageStream << " ";
                    }

                    UTL_ReportError(
                        UTL_ERR_INVALID_PARAMETER,
                        messageStream.str().c_str(),
                        *propMgr->GetCurrentPins(),
                        NO_SITES,
                        UTL_VOID,
                        __FILE__,
                        __LINE__);
                    PT.SetResolveError();
                    return;
                }
                else if (determineChanConfResult == false) // error condition, can't supply requested current
                {               
                    bool reportError = false;
                    int gangPositive = 1;
                    int gangNegative = 1;
                    std::ostringstream messageStream;
                    messageStream << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": ";
                    messageStream << "Pintype parameters not valid: ";
                    
                    //Here we should make a escape
                    //If no parameter exceeds limits chose FV2
                    if ((csVoltageMax != UTL_VOID) && (csVoltageMax.GetScalarValue()>MAX_V_FV2))
                    {
                        messageStream << "VoltageMax= ";
                        messageStream << csVoltageMax.GetText();
                        messageStream << "  exceeds max:";
                        messageStream << MAX_V_FV2;
                        messageStream << ", ";
                        reportError = true;
                    }
                    if ((csVoltageMin != UTL_VOID) && (csVoltageMin.GetScalarValue()<MIN_V_FV))
                    {
                        messageStream << "VoltageMin= ";
                        messageStream << csVoltageMin.GetText();
                        messageStream << "  exceeds min:";
                        messageStream << MIN_V_FV;
                        messageStream << ", ";
                        reportError = true;
                    }
                    if (PPT.CheckControlFlag(UTLVIPinType::AllowGanging))
                    {
                        if ((csCurrentMax != UTL_VOID) && (csCurrentMax.GetScalarValue()>(MAX_I_FV0 * 16)))
                        {
                            messageStream << "CurrentMax= ";
                            messageStream << csCurrentMax.GetText();
                            messageStream << "  exceeds max:";
                            messageStream << MAX_I_FV0 * 16;
                            messageStream << ", ";
                            //double gang = csCurrentMax.GetScalarValue()/MAX_I_FV0;
                            gangPositive = 16; 
                            reportError = true;
                        }
                        if ((csCurrentMin != UTL_VOID) && (csCurrentMin.GetScalarValue()<(MIN_I_FI0 * 4)))
                        {
                            messageStream << "CurrentMin= ";
                            messageStream << csCurrentMin.GetText();
                            messageStream << "  exceeds min:";
                            messageStream << MIN_I_FI0 * 4;
                            messageStream << ", ";
                            //double gang = csCurrentMin.GetScalarValue()/MIN_I_FI0;
                            gangNegative = 16; // PCL gang4 is DPS gang16
                            reportError = true;
                        }
                    }
                    else
                    {
                        if ((csCurrentMax != UTL_VOID) && (csCurrentMax.GetScalarValue()>MAX_I_FV0))
                        {
                            messageStream << "CurrentMax= ";
                            messageStream << csCurrentMax.GetText();
                            messageStream << "  exceeds max:";
                            messageStream << MAX_I_FV0;
                            messageStream << ", ";
                            reportError = true;
                        }
                        if ((csCurrentMin != UTL_VOID) && (csCurrentMin.GetScalarValue()<MIN_I_FI0))
                        {
                            messageStream << "CurrentMin= ";
                            messageStream << csCurrentMin.GetText();
                            messageStream << "  exceeds min:";
                            messageStream << MIN_I_FI0;
                            messageStream << ", ";
                            reportError = true;
                        }
                    }
                    if (reportError)
                    {
                        UTL_ReportError(
                            UTL_ERR_INVALID_PARAMETER,
                            messageStream.str().c_str(),
                            *propMgr->GetCurrentPins(),
                            NO_SITES,
                            UTL_VOID,
                            __FILE__,
                            __LINE__);
                        PT.SetResolveError();
                        return;
                    }
                    else
                    {
                        //no error so we should take FV2 gang1
                        channelConfig.quadrant = Q1;
                        channelConfig.output = DPS_FORCE;
                        if (PPT.CheckControlFlag(UTLVIPinType::AllowGanging))
                        {
                            channelConfig.gang = std::max(gangPositive, gangNegative);
                        }
                        else
                        {
                            channelConfig.gang = 1;
                        }
                        determineChanConfResult = true;
                    }
                }
            }
        }

        // Create the serializer object by giving it a reference to the criteria
        UTL_SERIALIZER serializer(pins, m_Criteria);
        VIS72_VI_SUPPORT::PROP_STRUCT propReg;
        VIS72_VI_SUPPORT::DetermineMainProperties(channelConfig, propReg);
        
        //Preparations for the serializer
        IntM1D forceModeM1D = IntM1D(pins.GetNumPins(), propReg.propForceMode);
        serializer.SetInt(CRITERIA_ID_MODEL_SETUP_FORCE_MODE, forceModeM1D);
        IntM1D numSlavesM1D = IntM1D(pins.GetNumPins(), propReg.propNumSlaves);
        serializer.SetInt(CRITERIA_ID_MODEL_SETUP_NUM_SLAVES, numSlavesM1D);
        FloatM1D configVM1D = FloatM1D(pins.GetNumPins(), propReg.propConfigV);
        serializer.SetDouble(CRITERIA_ID_MODEL_SETUP_CONFIG_V, configVM1D);
        FloatM1D configIM1D = FloatM1D(pins.GetNumPins(), propReg.propConfigI);
        serializer.SetDouble(CRITERIA_ID_MODEL_SETUP_CONFIG_I, configIM1D);
        UTL_SERIALIZER_PHX_ITER iter(serializer);

        for (iter.Begin(); !iter.End(); ++iter)
        {
            int gateState       = iter.GetOldIntValue(CRITERIA_ID_MODEL_SETUP_GATE_STATE);
            int connectPath     = iter.GetOldIntValue(CRITERIA_ID_MODEL_SETUP_CONNECT_PATH);
            int numSlavesOld    = iter.GetOldIntValue(CRITERIA_ID_MODEL_SETUP_NUM_SLAVES_CACHE);
            int numSlavesNew    = iter.GetNewIntValue(CRITERIA_ID_MODEL_SETUP_NUM_SLAVES);
            VIS72_VI_FORCE_MODE forceModeNew    = (VIS72_VI_FORCE_MODE)iter.GetNewIntValue(CRITERIA_ID_MODEL_SETUP_FORCE_MODE);
            int compensationTypeOld  = iter.GetOldIntValue(CRITERIA_ID_MODEL_SETUP_COMP_TYPE);
            double compensationCLoadOld = iter.GetOldDoubleValue(CRITERIA_ID_MODEL_SETUP_COMP_CLOAD);

            // change config not allowed if gate state is ON
            if (VI_GATE_ON == gateState)
            {
                // unreachable: it's unreasonable to set as GATE_ON before loading __AdapterBoard.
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
                // unreachable: it's unreasonable to set as VI_CONNECT before loading __AdapterBoard.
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
            
            // correct values in case current constraints are restrictive
            double newClampMax = fmin(channelConfig.iClampMax, propReg.propIClampMax);
            double newClampMin = fmax(channelConfig.iClampMin, propReg.propIClampMin);
            unsigned int newRegAD5560_CLH_DAC_X1 = propReg.regAD5560_CLH_DAC_X1;
            unsigned int newRegAD5560_CLL_DAC_X1 = propReg.regAD5560_CLL_DAC_X1;
            double rSense = RSENSE_FV2;
            if (propReg.propVForceRange == MAX_V_FV0)
            {
                rSense = RSENSE_FV0;
            }
            else if (propReg.propVForceRange == MAX_V_FV1)
            {
                rSense = RSENSE_FV1;
            }
            if (newClampMax != propReg.propIClampMax)
            {
                newRegAD5560_CLH_DAC_X1 = VIS72_VI_SUPPORT::ICLAMP2HEX((newClampMax/channelConfig.gang) , rSense);
            }
            if (newClampMin != propReg.propIClampMin)
            {
                newRegAD5560_CLL_DAC_X1 = VIS72_VI_SUPPORT::ICLAMP2HEX((newClampMin/channelConfig.gang) , rSense);
            }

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
                GetAdmin()->Gang()->RegisterGang(iter.GetResource(), iter.GetIPinML(), ganging, forceModeNew < VIS72_VI_FI0, channelConfigured);
            }
            else
            {
                // CheckGang was not OK, so leave the serializer without updating
                return;
            }

            utl_IPinML ipins(iter.GetIPinML());
            for (utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr) // update usage map
            {
                int resourceNum = (*pinItr).GetTesterBusResourceItem().getRsrcNum();
                LTXC::Core::Resource singleResource(LTXC::Core::ResourceManager::Reference().getResourceId(resourceNum));
                if(iter.GetResource().isInclusive(singleResource))
                {
                    LTXC::Core::RsrcItemIter rsrciter(singleResource);
                    int instance = VIS72_VI_SUPPORT::GetInstanceFromRsrcIter(rsrciter);
                    PrForceType->SetCache(instance, propReg.propForceType);
                    PrModelForceType->SetCache(instance, propReg.propForceType);
                    PrIClampMin->SetCache(instance, newClampMin);
                    PrIClampMax->SetCache(instance, newClampMax);
                    PrVForceRange->SetCache(instance, propReg.propVForceRange);
                    PrIForceRange->SetCache(instance, propReg.propIForceRange);
                    PrIForce->SetCache(instance, propReg.propIForce);
                    if(VI_ACCURACY_HIGH == PrVIAccuracy->GetCache(instance))
                    {
                        PrMeasureVRange->SetCache(instance, propReg.propMeasureVRangePVM);
                    }
                    else
                    {
                        // unreachable: VIS72_VI_ACCURACY::VIS72_VI_ACCURACY default setting is VI_ACCURACY_HIGH
                        PrMeasureVRange->SetCache(instance, propReg.propMeasureVRangeADC);
                    }
                    PrMeasureVRangeADC->SetCache(instance, propReg.propMeasureVRangeADC);
                    PrMeasureVRangePVM->SetCache(instance, propReg.propMeasureVRangePVM);
                    PrMeasureIRange->SetCache(instance, propReg.propMeasureIRange);
                    PrModelMeasureIRange->SetCache(instance, propReg.propMeasureIRange);
                    //Write properties slaves
                    std::vector<int> slaveInstances = GetAdmin()->Gang()->GetInstancesOfSlaves(*pinItr);
                    for (std::vector<int>::iterator it = slaveInstances.begin() ; it != slaveInstances.end(); ++it)
                    {
                        PrConfigI->SetCache(*it, iter.GetNewDoubleValue(CRITERIA_ID_MODEL_SETUP_CONFIG_I)/ganging);
                        PrConfigV->SetCache(*it, iter.GetNewDoubleValue(CRITERIA_ID_MODEL_SETUP_CONFIG_V));
                        PrForceType->SetCache(*it, propReg.propForceType);
                        PrIClampMin->SetCache(*it, propReg.propIClampMin/ganging);
                        PrIClampMax->SetCache(*it, propReg.propIClampMax/ganging);
                        PrVForceRange->SetCache(*it, propReg.propVForceRange);
                        //This is a property for the FI(PCL) so take the PCL ganging);
                        PrIForceRange->SetCache(*it, propReg.propIForceRange/VIS72_VI_SUPPORT::GetPclGangMultiplier(ganging));
                        PrIForce->SetCache(*it, propReg.propIForce/VIS72_VI_SUPPORT::GetPclGangMultiplier(ganging));
                        if(VI_ACCURACY_HIGH == PrVIAccuracy->GetCache(*it))
                        {
                            PrMeasureVRange->SetCache(*it, propReg.propMeasureVRangePVM);
                        }
                        else
                        {
                            // unreachable: VIS72_VI_ACCURACY::VIS72_VI_ACCURACY default setting is VI_ACCURACY_HIGH
                            PrMeasureVRange->SetCache(*it, propReg.propMeasureVRangeADC);
                        }
                        PrMeasureVRangeADC->SetCache(*it, propReg.propMeasureVRangeADC);
                        PrMeasureVRangePVM->SetCache(*it, propReg.propMeasureVRangePVM);
                        PrMeasureIRange->SetCache(*it, propReg.propMeasureIRange/ganging);
                    }
                }
            }

            LTXC::Core::Register& HWregister    = iter.GetRegister();  // Get a Register with the HWContext and Resource factored in
            if (ganging > 1)
            {
                // select masters and slaves
                HWregister.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));  // Selects bus of primary and slave.
            }
            HWregister.write (PCL_CONNECT, propReg.regPCL_CONNECT);
            HWregister.write (AD5560_SYS_CTRL, propReg.regAD5560_SYS_CTRL);
            HWregister.write (AD5560_DPS_REG1, propReg.regAD5560_DPS_REG1_slave);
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
            HWregister.write (PCL_SET_CURRENT, propReg.regPCL_SET_CURRENT);
            
            // select only masters
            HWregister.setResource(iter.GetResource());
            HWregister.write (AD5560_DPS_REG1, propReg.regAD5560_DPS_REG1_master);
            HWregister.write (AD5560_CLL_DAC_X1, newRegAD5560_CLL_DAC_X1);
            HWregister.write (AD5560_CLH_DAC_X1, newRegAD5560_CLH_DAC_X1);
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
        }
        double max_cs = VIS72::VI::MAX_I_FV * channelConfig.gang;
        double min_cs = VIS72::VI::MIN_I_FI * channelConfig.gang;
        
        PT.UpdateHWConstraint(GetHWType(), PINTYPE_CURRENT, min_cs, max_cs); // update my constraint values
        PT.UpdateHWConstraint(GetHWType(), PINTYPE_VOLTAGE, VIS72::VI::MIN_V_FV, VIS72::VI::MAX_V_FV); // update my constraint values
        
        //Check power overload
        VIS72_VI_SUPPORT::CheckPowerOverload(pins, "setting pinType");
    }
}
