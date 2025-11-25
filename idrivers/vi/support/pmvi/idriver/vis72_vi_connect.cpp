/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver (Connect properties)                           *
* 2013-11-28 ADo                                                          *
\*************************************************************************/

#include "vis72_vi_comp.h"
#include "vis72_vi_force.h"
#include "vis72_vi_config.h"
#include "vis72_vi_connect.h"
#include "vis72_vi_support.h"   // for support functions
#include "UTLConnectionManager.h" // headerfile Analog/calibration bus connection
#include "vi/support/pmvi/idriver/vis72_vi_support.h"


using namespace VIS72_VI;
using namespace VIS72::VI;
using namespace VIS72::VI::AD5560;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

extern UTL_DELAY_MANAGER* delayMgr;
extern UTL_PROPERTY_MANAGER* propMgr;
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Connect Structured properties

VIS72_VI_CONNECT_SETUP::VIS72_VI_CONNECT_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin )
    : UTL_PROPERTY_STRUCT_PINML((int)propertyId, usageFlags),
        m_pAdmin(pAdmin),        //pointer to admin
        PrConnectPath(nullptr),
        PrHSConnectMode(nullptr),
        PrLSConnectMode(nullptr),
        PrGateState(nullptr),
        PrForceMode(nullptr),
        PrGateBackup(nullptr),
        PrNumSlaves(nullptr),
        PrCompensationVCLoad(nullptr),
        PrCompensationVType(nullptr),
        PrMeasureIRange(nullptr),
        PrVForce(nullptr)
{
}

void VIS72_VI_CONNECT_SETUP::setPropertiesAndCriteria(VIS72_VI_CONNECT_PATH* prConnectPath,
                                                      VIS72_VI_HS_CONNECT_MODE* prHSConnectMode,
                                                      UTL_PROPERTY* prLSConnectMode,
                                                      VIS72_VI_GATE_STATE* prGateState,
                                                      VIS72_VI_PR_FORCE_MODE* prForceMode,
                                                      VIS72_VI_GATE_BACKUP* prGateBackup,
                                                      UTL_PROPERTY* prNumSlaves,
                                                      VIS72_VI_COMPENSATIONV_CLOAD* prCompensationVCLoad,
                                                      VIS72_VI_COMPENSATIONV_TYPE* prCompensationVType,
                                                      VIS72_VI_MEASURE_IRANGE* prMeasureIRange,
                                                      VIS72_VI_VFORCE* prVForce)
{

    PrConnectPath = prConnectPath;
    PrHSConnectMode = prHSConnectMode;
    PrLSConnectMode = prLSConnectMode;
    PrGateState = prGateState;
    PrForceMode = prForceMode;
    PrGateBackup = prGateBackup;
    PrNumSlaves = prNumSlaves;
    PrCompensationVCLoad = prCompensationVCLoad;
    PrCompensationVType = prCompensationVType;
    PrMeasureIRange = prMeasureIRange;
    PrVForce = prVForce;

    initCriteria();
}

void VIS72_VI_CONNECT_SETUP::initCriteria()
{
    // Criteria definition for connect setup property.
    // ID, type, driver property pointer or NULL, match/constant value (optional).
    CriteriaDisconnect.AddInt    ((int)CRITERIA_ID_DISCONNECT_CONNECT_PATH,    UTL_CRITERION_SCALAR, PrConnectPath);
    CriteriaDisconnect.AddInt    ((int)CRITERIA_ID_DISCONNECT_HS_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHSConnectMode);
    CriteriaDisconnect.AddInt    ((int)CRITERIA_ID_DISCONNECT_HS_CONNECT_MODE_CACHE, UTL_CRITERION_SCALAR, PrHSConnectMode);
    CriteriaDisconnect.AddInt    ((int)CRITERIA_ID_DISCONNECT_LS_CONNECT_MODE, UTL_CRITERION_SCALAR, PrLSConnectMode);
    CriteriaDisconnect.AddInt    ((int)CRITERIA_ID_DISCONNECT_FORCE_MODE,      UTL_CRITERION_SCALAR, PrForceMode);
    CriteriaDisconnect.AddInt    ((int)CRITERIA_ID_DISCONNECT_NUM_SLAVES,      UTL_CRITERION_SCALAR, PrNumSlaves);
    CriteriaDisconnect.AddInt    ((int)CRITERIA_ID_DISCONNECT_GATE_STATE,      UTL_CRITERION_SCALAR, PrGateState);
    CriteriaDisconnect.AddInt    ((int)CRITERIA_ID_DISCONNECT_GATE_STATE_CACHE,      UTL_CRITERION_SCALAR, PrGateState);

    CriteriaConnect.AddInt    ((int)CRITERIA_ID_CONNECT_CONNECT_PATH,    UTL_CRITERION_SCALAR, PrConnectPath);
    CriteriaConnect.AddInt    ((int)CRITERIA_ID_CONNECT_HS_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHSConnectMode);
    CriteriaConnect.AddInt    ((int)CRITERIA_ID_CONNECT_HS_CONNECT_MODE_CACHE, UTL_CRITERION_SCALAR, PrHSConnectMode);
    CriteriaConnect.AddInt    ((int)CRITERIA_ID_CONNECT_GATE_STATE,      UTL_CRITERION_SCALAR, PrGateState);
    CriteriaConnect.AddInt    ((int)CRITERIA_ID_CONNECT_GATE_STATE_CACHE,      UTL_CRITERION_SCALAR, PrGateState);
    CriteriaConnect.AddInt    ((int)CRITERIA_ID_CONNECT_GATE_BACKUP,     UTL_CRITERION_SCALAR, PrGateBackup);
    CriteriaConnect.AddInt    ((int)CRITERIA_ID_CONNECT_FORCE_MODE,      UTL_CRITERION_SCALAR, PrForceMode);
    CriteriaConnect.AddInt    ((int)CRITERIA_ID_CONNECT_NUM_SLAVES,      UTL_CRITERION_SCALAR, PrNumSlaves);
    
    CriteriaConnectDZ.AddInt  ((int)CRITERIA_ID_CONNECT_DZ_LS_CONNECT_MODE, UTL_CRITERION_SCALAR, PrLSConnectMode);
    CriteriaConnectDZ.AddInt  ((int)CRITERIA_ID_CONNECT_DZ_NUM_SLAVES,      UTL_CRITERION_SCALAR, PrNumSlaves);
}

VIS72_VI_ADMIN* VIS72_VI_CONNECT_SETUP::GetAdmin()
{
    return m_pAdmin;
}

bool VIS72_VI_CONNECT_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;

    switch (st.Task) {
    case UTL_VI_DISCONNECT_TASK:
        // nothing is passed in so there is nothing to validate?
        break;
    case UTL_VI_CONNECT_TASK:
        if (!propMgr->ValidateProperty((int)VI_PR_CONNECT_PATH, pins, st.Path) ||
            !propMgr->ValidateProperty((int)VI_PR_HS_CONNECT_MODE, pins, st.HSMode))
        {
            return false;
        }
        if (st.Path.GetDataConfig() == SV_SCALAR_S)
        {
            int vPath(st.Path.GetScalarValue());
            if ((VI_TO_ABUS == vPath) || (VI_DISCONNECTED == vPath))
            {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Invalid parameter: Only VI_TO_DUT is valid.";
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    VIConnectPathS(vPath),
                    __FILE__,
                    __LINE__);
                return false;
            }
        }
        else
        {
            // The range/force values are not single valued, we have to iterate:
            utl_IPinMLIter pinItr;
            utl_IREnumM1DIter vpiter(st.Path, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
            {
                int vPath(*vpiter);
                if ((VI_TO_ABUS == vPath) || (VI_DISCONNECTED == vPath))
                {
                    std::stringstream s;
                    s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Invalid parameter: Only VI_TO_DUT is valid.";
                    UTL_ReportError(
                        UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        s.str().c_str(),
                        *propMgr->GetCurrentPins(),
                        NO_SITES,
                        VIConnectPathS(vPath),
                        __FILE__,
                        __LINE__);
                    return false;
                }
            }
        }
        break;
    case UTL_VI_CONNECT_DZ_TASK:
        if (!propMgr->ValidateProperty((int)VI_PR_LS_CONNECT_MODE, pins, st.LSMode))
        {
            return false;
        }
        break;
    case UTL_VI_CONNECT_NUM:
    default:
        // unreachable: no access from vi.cpp
        return false;
    }
    return true;
}

void VIS72_VI_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    if (!GetAdmin()->Gang()->CheckSlaves(pins))
    {
        return;
    }

    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;
    switch ( st.Task )
    {
        case UTL_VI_DISCONNECT_TASK:
            Disconnect(pins, st);
            break;
        case UTL_VI_CONNECT_TASK:
            Connect(pins, st);
            break;
        case UTL_VI_CONNECT_DZ_TASK:
            ConnectDZ(pins, st);
            break;
        case UTL_VI_CONNECT_NUM:
        default:    
            // unreachable: no access from vi.cpp
            break;
    }
}

bool VIS72_VI_CONNECT_SETUP::CheckValues_Disconnect(int instance, int& gate_state, bool& gate_changed)
{
    int curr_connect_mode = PrHSConnectMode->GetCache(instance);
    int curr_connect_path = PrConnectPath->GetCache(instance);
    if (VI_MODE_THROUGH == curr_connect_mode)
    {
        gate_state = PrGateBackup->GetCache(instance); // restore the backup to the new
        gate_changed = true;
    }
    else if (VI_GATE_ON == PrGateState->GetCache(instance))
    {
        gate_state = VI_GATE_OFF_LOZ;
        gate_changed = true;
    }
    
    return true;
}

void VIS72_VI_CONNECT_SETUP::Disconnect (const utl_IPinML& pins, const UTL_VI_CONNECT_STRUCT /*st*/)
{
    utl_IPinMLIter piter = pins.Begin();
    if (piter.End()) {
        return; // if no valid pins, return/skip creating data iterators using it
    }

    int first_gate_state(VI_GATE_OFF_LOZ);
    bool gateStateChanged(false);

    CheckValues_Disconnect(
                        piter->GetInstance(), 
                        first_gate_state, 
                        gateStateChanged);
    
    //request state of the gate
    VIGateStateM1D gateM1D(pins.GetNumPins(), static_cast<VI_GATE_STATE>(first_gate_state));

    //if gate is ON then turn gate off automatically in this function
    for (++piter; !piter.End(); ++piter)
    {
        int gate_state(VI_GATE_OFF_LOZ);
        CheckValues_Disconnect(
                        piter->GetInstance(), 
                        gate_state, 
                        gateStateChanged);
    }
    
    // this section could be skipped if we could check redundancy in the above loop
    // need instance based cache dirty check to do that
    {
        // Create the serializer object by giving it a reference to the criteria
        // and hand it the disconnect values:
        UTL_SERIALIZER serializer(pins, CriteriaDisconnect);

        VIConnectPathM1D pathM1D(pins.GetNumPins(), VI_DISCONNECTED);
        VIConnectModeM1D hsPathM1D(pins.GetNumPins(), VI_MODE_LOCAL);

        serializer.SetInt(CRITERIA_ID_DISCONNECT_CONNECT_PATH, pathM1D);
        serializer.SetInt(CRITERIA_ID_DISCONNECT_HS_CONNECT_MODE, hsPathM1D);
        if (gateStateChanged)
        {
            serializer.SetInt(CRITERIA_ID_DISCONNECT_GATE_STATE, gateM1D);
        }

        UTL_SERIALIZER_PHX_ITER iter(serializer);

        for (iter.Begin(); !iter.End(); ++iter)
        {
            DisconnectInternal(iter);
        }
    }
}

bool VIS72_VI_CONNECT_SETUP::CheckValues_Connect(const utl_IPinMLIter& pinItr, int connectMode, int connectPath, int& gate_state, int& gate_backup_state, bool& gate_changed, bool& gate_backup_changed)
{
    int instance = pinItr->GetInstance();
    int oldConnectMode = PrHSConnectMode->GetCache(instance);
    
    if (((VI_MODE_VM == connectMode) && (VI_MODE_THROUGH == oldConnectMode)) ||
            ((VI_MODE_THROUGH == connectMode) && (VI_MODE_VM == oldConnectMode)))
    {
        gate_state = PrGateState->GetCache(instance);
        gate_backup_state = PrGateBackup->GetCache(instance);
    }
    else if ((VI_MODE_THROUGH == connectMode) && (VI_MODE_THROUGH != oldConnectMode))
    {
        gate_backup_state = PrGateState->GetCache(instance);
        gate_state = VI_GATE_OFF_HIZ;
        gate_changed = true;
        gate_backup_changed = true;
    }
    else if ((VI_MODE_THROUGH != connectMode) && (VI_MODE_THROUGH == oldConnectMode))
    {
        gate_state = PrGateBackup->GetCache(instance); // restore the backup to the new
        gate_backup_state = gate_state;
        gate_changed = true;
    }
    else
    {
        gate_state = PrGateState->GetCache(instance);
        gate_backup_state = gate_state;
    }

    int connectPathOld = PrConnectPath->GetCache(instance);

    // change connect state not allowed if gate state is ON
    if((connectPathOld != connectPath) && (VI_GATE_ON == gate_state))
    {
        std::stringstream s;
        utl_HWAttr hwAttr(pinItr->GetHardwareType());
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": It is not allowed to connect when gate is ON.";
        UTL_ReportError(
            UTL_ERR_PARAMETER_OUT_OF_RANGE,
            s.str().c_str(),
            *propMgr->GetCurrentPins(),
            NO_SITES,
            VIConnectPathS(connectPath),
            __FILE__,
            __LINE__);
        return false;
    }

    // Cannot connect to VI_MODE_VM what gate is not in HIZ state
    if((VI_GATE_OFF_HIZ != gate_state) && (VI_MODE_VM == connectMode))
    {
        std::stringstream s;
        utl_HWAttr hwAttr(pinItr->GetHardwareType());
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": Connect in VI_MODE_VM only allowed when gate is VI_GATE_OFF_HIZ.";
        UTL_ReportError(
            UTL_ERR_PARAMETER_OUT_OF_RANGE,
            s.str().c_str(),
            *propMgr->GetCurrentPins(),
            NO_SITES,
            VIConnectModeS(connectMode),
            __FILE__,
            __LINE__);
        return false;
    }
    
    return true;
}

void VIS72_VI_CONNECT_SETUP::Connect (const utl_IPinML& pins, const UTL_VI_CONNECT_STRUCT st)
{
    utl_IPinMLIter piter = pins.Begin();
    if (piter.End()) {
        return; // if no valid pins, return/skip creating data iterators using it
    }

    utl_IREnumM1DIter new_connect_mode_iter (st.HSMode, piter);
    utl_IREnumM1DIter new_connect_path_iter (st.Path, piter);
   
    int first_gateState;
    int first_backup_gateState;
    bool gateStateChanged(false);
    bool gateBackupStateChanged(false);
    bool isRedundant(true);
    
    if(!CheckValues_Connect(    
                    piter, 
                    *new_connect_mode_iter, 
                    *new_connect_path_iter,
                    first_gateState,
                    first_backup_gateState,
                    gateStateChanged,
                    gateBackupStateChanged))
    {
        return;
    }

    VIGateStateM1D gateStateNewM1D(pins.GetNumPins(), static_cast<VI_GATE_STATE>(first_gateState));
    VIGateStateM1D gateStateBackupM1D(pins.GetNumPins(), static_cast<VI_GATE_STATE>(first_backup_gateState));
    
    for (++piter; !piter.End(); ++piter)
    {
        int gateState;
        int backup_gateState;
        
        if(!CheckValues_Connect(    
                        piter, 
                        *new_connect_mode_iter, 
                        *new_connect_path_iter,
                        gateState,
                        backup_gateState,
                        gateStateChanged,
                        gateBackupStateChanged))
        {
            return;
        }
    }
    
    // this section could be skipped if we could check redundancy in the above loop
    // need instance based cache dirty check to do that
    {
        UTL_SERIALIZER serializer(pins, CriteriaConnect);
        serializer.SetInt(CRITERIA_ID_CONNECT_CONNECT_PATH, st.Path);
        serializer.SetInt(CRITERIA_ID_CONNECT_HS_CONNECT_MODE, st.HSMode);

        if(gateStateChanged)
        {
            serializer.SetInt(CRITERIA_ID_CONNECT_GATE_STATE, gateStateNewM1D);
        }

        if(gateBackupStateChanged)
        {
            serializer.SetInt(CRITERIA_ID_CONNECT_GATE_BACKUP, gateStateBackupM1D);
        }

        UTL_SERIALIZER_PHX_ITER iter(serializer);
        for (iter.Begin(); !iter.End(); ++iter)
        {
            // properties not redundant
            isRedundant = false;
            ConnectInternal(iter);
        }

        if(!isRedundant)
        {
            //Check power overload
            VIS72_VI_SUPPORT::CheckPowerOverload(pins, "Connect");
        }
    }
}

void VIS72_VI_CONNECT_SETUP::ConnectDZ (const utl_IPinML& pins, const UTL_VI_CONNECT_STRUCT st)
{
    // Create the serializer object by giving it a reference to the criteria
    // and hand it the disconnect values:
    UTL_SERIALIZER serializer(pins, CriteriaConnectDZ);
    unsigned int hexval_DPS_REG2 = 0;

    serializer.SetInt(CRITERIA_ID_CONNECT_DZ_LS_CONNECT_MODE, st.LSMode);

    UTL_SERIALIZER_PHX_ITER iter(serializer);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        LTXC::Core::Register& HWregister    = iter.GetRegister();  // Get a Register with the HWContext and Resource factored in
        int numSlaves                       = iter.GetOldIntValue(CRITERIA_ID_CONNECT_DZ_NUM_SLAVES);

        if (numSlaves > 0)
        {
            // Selects bus of primary and slave.
            HWregister.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));
        }
        
        int connectLsMode       = iter.GetNewIntValue(CRITERIA_ID_CONNECT_DZ_LS_CONNECT_MODE);
        
        switch(connectLsMode)
        {
            case VI_MODE_LOCAL:
                hexval_DPS_REG2 = AD5560_DPS_REG2_GPO | AD5560_DPS_REG2_GPO_WE;
                break;
            case VI_MODE_REMOTE:
                hexval_DPS_REG2 = 0x0 | AD5560_DPS_REG2_GPO_WE;
                break;
            default:
              // unreachable: block by VIS72_VI_CONNECT_SETUP::Validate  
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": ConnectDZ only allows VI_MODE_LOCAL or VI_MODE_REMOTE";
                UTL_ReportError(
                    UTL_ERR_INVALID_PARAMETER,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    VIConfigModeS(connectLsMode),
                    __FILE__,
                    __LINE__);
                break;
        }
        
        if(0 != hexval_DPS_REG2)
        {
            HWregister.write (AD5560_DPS_REG2, hexval_DPS_REG2);
        }
    }
}

void VIS72_VI_CONNECT_SETUP::ConnectDps (UTL_SERIALIZER_PHX_ITER& iter, int numSlaves)
{
    unsigned int hexval_DPS_REG2 = 0;
    unsigned int hexval_SWITCH_CONTROL = 0;

    LTXC::Core::Register& HWregister    = iter.GetRegister();  // Get a Register with the HWContext and Resource factored in

    if (numSlaves > 0)
    {
        // Selects bus of primary and slave.
        HWregister.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));
    }

    int     connectHsModeNew    = iter.GetNewIntValue(CRITERIA_ID_CONNECT_HS_CONNECT_MODE);
    int     connectHsModeOld    = iter.GetOldIntValue(CRITERIA_ID_CONNECT_HS_CONNECT_MODE_CACHE);

    switch (connectHsModeNew)
    {
        case VI_MODE_LOCAL:
            hexval_DPS_REG2 |= AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_INT10K_WE | AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_GUARD_WE;  //AD5560_SW11:1
            hexval_SWITCH_CONTROL |= SWITCH_CONTROL_BYPASS_WE;
            break;
        case VI_MODE_REMOTE:
            hexval_DPS_REG2 |= AD5560_DPS_REG2_INT10K_WE | AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_GUARD_WE;  //AD5560_SW11:0
            hexval_SWITCH_CONTROL |= SWITCH_CONTROL_BYPASS_WE;
            break;
        case VI_MODE_VM:
            hexval_DPS_REG2 |= AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_INT10K_WE | AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_GUARD_WE;  //AD5560_SW11:0
            hexval_SWITCH_CONTROL |= SWITCH_CONTROL_BYPASS_WE;
            break;
        case VI_MODE_THROUGH:
            hexval_DPS_REG2 |= AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_INT10K_WE | AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_GUARD_WE;  //AD5560_SW11:0
            hexval_SWITCH_CONTROL |= SWITCH_CONTROL_BYPASS_WE | SWITCH_CONTROL_BYPASS;
            break;
        case VI_MODE_REMOTE_HIZ:
        default:
            // unreachable: block by VIS72_VI_CONNECT_SETUP::Validate
            hexval_DPS_REG2 |= AD5560_DPS_REG2_INT10K_WE | AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_GUARD_WE;  //AD5560_SW11:0
            hexval_SWITCH_CONTROL |= SWITCH_CONTROL_BYPASS_WE;
            break;
    }

    if(0 != hexval_DPS_REG2)
    {
        HWregister.write (AD5560_DPS_REG2, hexval_DPS_REG2);
    }
    if(0 != hexval_SWITCH_CONTROL)
    {
        HWregister.write (SWITCH_CONTROL, hexval_SWITCH_CONTROL);
    }
    
    //In case of connected and LOZ the master should be LOZ, slaves should be HIZ
    unsigned int hexval_DPS_REG1 = 0;
    unsigned int hexval_AD5560_SYS_CTRL = 0;
    unsigned int hexval_DPS_REG1_master = 0;
    unsigned int hexval_AD5560_SYS_CTRL_master = 0;
    if (connectHsModeNew != VI_MODE_THROUGH)
    {
        int gateState;
        // Gate criteria in serializer only set if previous mode was VI_MODE_THROUGH
        if (VI_MODE_THROUGH == connectHsModeOld)
        {
            gateState = iter.GetNewIntValue(CRITERIA_ID_CONNECT_GATE_STATE);
        }
        else
        {
            gateState = iter.GetOldIntValue(CRITERIA_ID_CONNECT_GATE_STATE_CACHE);
        }
        
        switch (gateState)
        {
            case VI_GATE_ON:
                //This situation will not occur because it is not possible to connect if gate is VI_GATE_ON
                //so no settle delay.
                hexval_DPS_REG1 = AD5560_DPS_REG1_SW_INH | AD5560_DPS_REG1_SW_INH_WE;
                hexval_AD5560_SYS_CTRL = AD5560_SYS_CTRL_FINGND_WE;
                break;
            case VI_GATE_OFF_LOZ:
                //This goes from HIZ to LOZ both cases 0V, so no settle delay
                hexval_DPS_REG1_master = AD5560_DPS_REG1_SW_INH | AD5560_DPS_REG1_SW_INH_WE;
                hexval_AD5560_SYS_CTRL_master = AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_FINGND_WE;
                /* FALL THROUGH */
            case VI_GATE_OFF_HIZ:
            default:
                //This goes from LOZ to HIZ both cases 0V, so no settle delay
                hexval_DPS_REG1 = AD5560_DPS_REG1_SW_INH_WE;
                hexval_AD5560_SYS_CTRL = AD5560_SYS_CTRL_FINGND_WE;
                break;
        }
    }
    else
    {
        // VI_MODE_THROUGH so set AD5560 internally on HIZ
        // Bypass is fast, so no settle delay
        hexval_DPS_REG1_master = AD5560_DPS_REG1_SW_INH_WE;
        hexval_AD5560_SYS_CTRL_master = AD5560_SYS_CTRL_FINGND_WE;
    }
    
    if(0 != hexval_AD5560_SYS_CTRL)
    {
        HWregister.write (AD5560_SYS_CTRL, hexval_AD5560_SYS_CTRL);
    }
    if(0 != hexval_DPS_REG1)
    {
        HWregister.write (AD5560_DPS_REG1, hexval_DPS_REG1);
    }
    //switch to masters only
    HWregister.setResource(iter.GetResource());
    if(0 != hexval_AD5560_SYS_CTRL_master)
    {
        HWregister.write (AD5560_SYS_CTRL, hexval_AD5560_SYS_CTRL_master);
    }
    if(0 != hexval_DPS_REG1_master)
    {
        HWregister.write (AD5560_DPS_REG1, hexval_DPS_REG1_master);
    }
    // Overload check done in calling function.
}

void VIS72_VI_CONNECT_SETUP::ConnectPcl (UTL_SERIALIZER_PHX_ITER& iter, int numSlaves)
{
    LTXC::Core::Register& HWregister = iter.GetRegister(); // Get a Register with the HWContext and Resource factored in

    if (numSlaves > 0)
    {
        // Selects bus of primary and slave.
        HWregister.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));
    }

    // This is not the most efficient way of doing this.
    // However, the settling time of the PCL is large enough (>1ms) that this code has minimal impact on test time or PTE
    std::set<int> currentInstances;
    utl_IPinML ipins(iter.GetIPinML());
    for (utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr) // update usage map
    {
        int resourceNum = (*pinItr).GetTesterBusResourceItem().getRsrcNum();
        LTXC::Core::Resource singleResource(LTXC::Core::ResourceManager::Reference().getResourceId(resourceNum));
        if(iter.GetResource().isInclusive(singleResource))
        {
            LTXC::Core::RsrcItemIter rsrciter(singleResource);
            bool pclInUse = false;
            int instance = VIS72_VI_SUPPORT::GetInstanceFromRsrcIter(rsrciter);
            int numberInGroup8 = instance % 8;
            int indexPclSelf(numberInGroup8/2);
            int firstInstanceOfGroup = instance - numberInGroup8;
            int shared = 0;

            for (int i = 0; i < 4; i++)
            {
                if (i != indexPclSelf)
                {
                    int search = firstInstanceOfGroup + (i * 2) + (numberInGroup8 % 2);
                    if (currentInstances.find(search) != currentInstances.end())
                    {
                        pclInUse = true;
                        shared = search;
                    }
                }
            }
            currentInstances.insert(instance);
            if (pclInUse)
            {
                std::stringstream s;
                utl_HWAttr hwAttr(pinItr->GetHardwareType());
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": Connect same PCL to multiple channels.";
                UTL_ReportError(
                    UTL_ERR_INVALID_SETUP,
                    s.str().c_str(),
                    *pinItr,
                    IntS(shared),
                    __FILE__,
                    __LINE__);
                return;
            }

            pclInUse = CheckPclShare(instance);
            if (pclInUse)
            {
                std::stringstream s;
                utl_HWAttr hwAttr(pinItr->GetHardwareType());
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": PCL is already connected to other sharing channel.";
                UTL_ReportError(
                    UTL_ERR_INVALID_SETUP,
                    s.str().c_str(),
                    *pinItr,
                    VIConnectPathS(iter.GetNewIntValue(CRITERIA_ID_CONNECT_CONNECT_PATH)),
                    __FILE__,
                    __LINE__);
                return;
            }
            if (numSlaves > 0)
            {
                std::vector<int> slaveInstances = GetAdmin()->Gang()->GetInstancesOfSlaves(*pinItr);

                for (std::vector<int>::iterator it = slaveInstances.begin() ; it != slaveInstances.end(); ++it)
                {
                    bool pclInUse = CheckPclShare(*it);
                    if (pclInUse)
                    {
                        // unreachable: due to CheckPclShare is always true for master pin 
                        std::stringstream s;
                        utl_HWAttr hwAttr(pinItr->GetHardwareType());
                        s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": PCL slave is already connected to other sharing channel.";
                        UTL_ReportError(
                            UTL_ERR_INVALID_SETUP,
                            s.str().c_str(),
                            *pinItr,
                            VIConnectPathS(iter.GetNewIntValue(CRITERIA_ID_CONNECT_CONNECT_PATH)),
                            __FILE__,
                            __LINE__);
                        return;
                    }
                }
            }
        }
    }

    int     forceMode           = iter.GetOldIntValue(CRITERIA_ID_CONNECT_FORCE_MODE);
    unsigned int regPclConnect = 0;
    unsigned int dacValue_pcllev = 0;
    switch(forceMode)
    {
        case VIS72_VI_FI0:  // 2.5V -1000mA
            regPclConnect = VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE;
            dacValue_pcllev = VIS72_VI_SUPPORT::PCLLEV2HEX(-VIS72::VI::PCL_SET_LEVEL_DFLT);
            break;
        case VIS72_VI_FI1:  // 8V -200mA
            regPclConnect = VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE;
            dacValue_pcllev = VIS72_VI_SUPPORT::PCLLEV2HEX(-VIS72::VI::PCL_SET_LEVEL_DFLT);
            break;
        case VIS72_VI_FI2:  // -2V 200mA
            regPclConnect = VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_Q2_ENABLE;
            dacValue_pcllev = VIS72_VI_SUPPORT::PCLLEV2HEX(+VIS72::VI::PCL_SET_LEVEL_DFLT);
            break;
        default:
            // This will not occur, next settings are most safe.
            // unreachable: forceMode always belongs to VIS72_VI_FI0/VIS72_VI_FI1/VIS72_VI_FI2 when entering ConnectPcl
            dacValue_pcllev = VIS72_VI_SUPPORT::PCLLEV2HEX(-VIS72::VI::PCL_SET_LEVEL_DFLT);
            regPclConnect = VIS72::VI::PCL::PCL_CONNECT_PCL_MODE_DISABLE;
    }
    
    HWregister.write (PCL_CONNECT, PCL_CONNECT_PCL_MODE_WE | regPclConnect);
    HWregister.write (PCL_SET_LEVEL, dacValue_pcllev);
    
    int     connectHsModeNew    = iter.GetNewIntValue(CRITERIA_ID_CONNECT_HS_CONNECT_MODE);

    switch (connectHsModeNew)
    {
        case VI_MODE_LOCAL:
            HWregister.write (SWITCH_CONTROL, SWITCH_CONTROL_BYPASS_WE);
            HWregister.write (AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_INT10K_WE);
            HWregister.write (PCL_CONNECT, PCL_CONNECT_CON_FRC | PCL_CONNECT_CON_FRC_WE);//PCL_CONNECT_CON_FRC:1
            break;
        case VI_MODE_REMOTE:
            HWregister.write (SWITCH_CONTROL, SWITCH_CONTROL_BYPASS_WE);
            HWregister.write (AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE);
            HWregister.write (PCL_CONNECT, PCL_CONNECT_CON_FRC | PCL_CONNECT_CON_FRC_WE);//PCL_CONNECT_CON_FRC:1
            break;
        case VI_MODE_VM:
            HWregister.write (SWITCH_CONTROL, SWITCH_CONTROL_BYPASS_WE);
            HWregister.write (AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_INT10K_WE);
            HWregister.write (PCL_CONNECT, PCL_CONNECT_CON_FRC | PCL_CONNECT_CON_FRC_WE);//PCL_CONNECT_CON_FRC:1
            break;
        case VI_MODE_THROUGH:
            HWregister.write (SWITCH_CONTROL, SWITCH_CONTROL_BYPASS_WE | SWITCH_CONTROL_BYPASS);
            HWregister.write (AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_INT10K_WE);
            HWregister.write (PCL_CONNECT, PCL_CONNECT_CON_FRC_WE);//PCL_CONNECT_CON_FRC:0
            break;
        case VI_MODE_REMOTE_HIZ:    // fall through
        default:
            // unreachable: block by VIS72_VI_CONNECT_SETUP::Validate
            HWregister.write (SWITCH_CONTROL, SWITCH_CONTROL_BYPASS_WE);
            HWregister.write (AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE);
            HWregister.write (PCL_CONNECT, PCL_CONNECT_CON_FRC_WE);//PCL_CONNECT_CON_FRC:0
            break;
    }
    // Overload check done in calling function.
}

bool VIS72_VI_CONNECT_SETUP::CheckPclShare (int instance)
{
    int numberInGroup8 = instance % 8;
    int numberWithinPCL = numberInGroup8 / 2;
    bool pclInUse = false;

    for (int i=0; i<4; ++i)
    {
        if (i != numberWithinPCL)
        {
            int sharedInstance = instance + (i -numberWithinPCL) * 2;
            VI_CONNECT_PATH connectPath = PrConnectPath->GetCache(sharedInstance);
            VIS72_VI_FORCE_MODE forceMode = PrForceMode->GetCache(sharedInstance);
            if ((connectPath != VI_DISCONNECTED) && (forceMode > VIS72_VI_FV6))
            {
                pclInUse = true;
            }
        }
    }
    return pclInUse;
}

void VIS72_VI_CONNECT_SETUP::ConnectInternal(UTL_SERIALIZER_PHX_ITER &iter)
{
    int forceMode    = iter.GetOldIntValue(CRITERIA_ID_CONNECT_FORCE_MODE);
    int numSlavesOld = iter.GetOldIntValue(CRITERIA_ID_CONNECT_NUM_SLAVES);
            
    if (forceMode < VIS72_VI_FI0)
    {
        ConnectDps(iter, numSlavesOld);
    }
    else
    {
        ConnectPcl(iter, numSlavesOld);
    }
}

void VIS72_VI_CONNECT_SETUP::DisconnectInternal (UTL_SERIALIZER_PHX_ITER &iter)
{
    // Get values from the serializer iterator. The New values are the input
    // parameters and the Old values are the previous settings from the
    // property cache.
    int forceMode       = iter.GetOldIntValue(CRITERIA_ID_DISCONNECT_FORCE_MODE);
    int numSlavesOld    = iter.GetOldIntValue(CRITERIA_ID_DISCONNECT_NUM_SLAVES);
    int gateStateOld    = iter.GetOldIntValue(CRITERIA_ID_DISCONNECT_GATE_STATE_CACHE);
    int connectModeOld  = iter.GetOldIntValue(CRITERIA_ID_DISCONNECT_HS_CONNECT_MODE_CACHE);
            
    LTXC::Core::Register& HWregister    = iter.GetRegister();  // Get a Register with the HWContext and Resource factored in

    if ((numSlavesOld > 0) && (VIS72_VI_FI0 > forceMode))
    {
        if (VI_GATE_ON == gateStateOld)
        {
            //Ungang the slave channels in the right way
            std::map<int, LTXC::Core::Resource> rsrcMap;

            // create resource map for each number of slaves
            for(LTXC::Core::RsrcItemIter rsrciter(iter.GetResource()); !rsrciter.atEnd(); ++rsrciter)
            {
                int resourceNum = rsrciter.getRsrcId().getMask().first();
                for (int i=0; i<numSlavesOld+1; i++)
                {
                    rsrcMap[i] |= LTXC::Core::Resource(LTXC::Core::ResourceManager::Reference().getResourceId(resourceNum + i));
                }
            }

            //set master on 0 Volt
            LTXC::Core::Register& HWregister = iter.GetRegister();
            HWregister.write(AD5560_FIN_DAC_X1, VIS72_VI_SUPPORT::FORCEV2HEX(0.0));

            //disconnect slaves
            for (int i=numSlavesOld; i>0; --i)
            {
                HWregister.setResource(rsrcMap[i]);
                HWregister.write(AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);  //AD5560_SW_INH:0)
                HWregister.write(AD5560_SYS_CTRL, AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_FINGND_WE);  //AD5560_FINGND:1)
                HWregister.write(AD5560_DPS_REG2, AD5560_DPS_REG2_SLAVE_WE | AD5560_DPS_REG2_SLAVE_MASTER_EXT);  //Select as single)
            }

            // disable master
            HWregister.setResource(rsrcMap[0]);
            HWregister.write(AD5560_SYS_CTRL, AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_FINGND_WE);  //AD5560_FINGND:1)
            HWregister.write(AD5560_DPS_REG2, AD5560_DPS_REG2_SLAVE_WE | AD5560_DPS_REG2_SLAVE_MASTER_EXT);  //Select as single master
        }
    }

    if (numSlavesOld > 0)
    {
        LTXC::Core::Resource gangedRsrc;  // Auto create on first usage.

        gangedRsrc = GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML());
        HWregister.setResource(gangedRsrc);  // Selects bus of primary and slave.
    }

    if (VI_MODE_THROUGH==connectModeOld)
    {
        //Mode was VI_MODE_THROUGH so restore gate
        //ungate and disconnect DPS channel
        HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);
        HWregister.write (AD5560_SYS_CTRL, AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_FINGND_WE);
    }
    else
    {
        if (VIS72_VI_FI0 > forceMode)
        {
            //ungate and disconnect DPS channel
            HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);
            HWregister.write (AD5560_SYS_CTRL, AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_FINGND_WE);
        }
        else
        {
            //ungate PCL channel
            HWregister.write (PCL_CONNECT, PCL_CONNECT_CONNECT_WE); //Connect (Fet):0
            HWregister.write (PCL_CONNECT, PCL_CONNECT_ENABLE_WE); //ENABLE:0
            HWregister.write (PCL_CONNECT, PCL_CONNECT_CON_SNS_WE); //CON_SNS:0
            HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);
            HWregister.write (AD5560_SYS_CTRL, AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_FINGND_WE);
        }
    }

    // disconnect unganged channels
    // disconnect both DPS and PCL regardless the selected mode
    unsigned int hexval_DPS_REG2 = 0;
    unsigned int hexval_SWITCH_CONTROL = 0;
    unsigned int hexval_PCL_CONNECT_1 = 0;
    unsigned int hexval_PCL_CONNECT_2 = 0;

    hexval_DPS_REG2 |= AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_INT10K_WE;   //AD5560_SW11:1
    hexval_DPS_REG2 |= AD5560_DPS_REG2_SF0_WE;      //AD5560_SW9:0 AD5560_SW8:0

    hexval_SWITCH_CONTROL |= SWITCH_CONTROL_CAL_MOS_WE | SWITCH_CONTROL_BYPASS_WE;  //CAL_MOS:0 BYPASS:0

    if (VIS72_VI_FI0 <= forceMode)
    {
        hexval_PCL_CONNECT_1 |= PCL_CONNECT_CONNECT_WE; //PCL_CONNECT_CONNECT:0
        hexval_PCL_CONNECT_2 |= PCL_CONNECT_CON_FRC_WE; //PCL_CONNECT_CON_FRC:0
    }

    if(0 != hexval_SWITCH_CONTROL)
    {
        HWregister.write (SWITCH_CONTROL, hexval_SWITCH_CONTROL);
    }
    if(0 != hexval_DPS_REG2)
    {
        HWregister.write (AD5560_DPS_REG2, hexval_DPS_REG2);
    }
    if(0 != hexval_PCL_CONNECT_1)
    {
        HWregister.write (PCL_CONNECT, hexval_PCL_CONNECT_1);
    }
    if(0 != hexval_PCL_CONNECT_2)
    {
        HWregister.write (PCL_CONNECT, hexval_PCL_CONNECT_2);
    }
}

VIS72_VI_TRIGGER_CONNECT::VIS72_VI_TRIGGER_CONNECT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin )
    : UTL_PROPERTY_STRUCT_PINML((int)propertyId, usageFlags),
        m_pAdmin(pAdmin),        //pointer to admin
        PrSourceTrigStatusStart(nullptr),
        PrSourceTrigStatusStep(nullptr),
        PrMeasureTrigStatusStart(nullptr),
        PrMeasureTrigStatusStep(nullptr),
        PrNumSlaves(nullptr),
        PrMeasureTrigSyncRefStart(nullptr),
        PrMeasureTrigSyncRefStep(nullptr),
        PrSourceTrigSyncRefStart(nullptr),
        PrSourceTrigSyncRefStep(nullptr)
{
}

void VIS72_VI_TRIGGER_CONNECT::setPropertiesAndCriteria(UTL_PROPERTY* prSourceTrigStatusStart,
                                                        UTL_PROPERTY* prSourceTrigStatusStep,
                                                        UTL_PROPERTY* prMeasureTrigStatusStart,
                                                        UTL_PROPERTY* prMeasureTrigStatusStep,
                                                        UTL_PROPERTY* prNumSlaves,
                                                        VIS72_VI_TRIGGER_SYNCREF* prMeasureTrigSyncRefStart,
                                                        VIS72_VI_TRIGGER_SYNCREF* prMeasureTrigSyncRefStep,
                                                        VIS72_VI_TRIGGER_SYNCREF* prSourceTrigSyncRefStart,
                                                        VIS72_VI_TRIGGER_SYNCREF* prSourceTrigSyncRefStep)
{
    PrSourceTrigStatusStart = prSourceTrigStatusStart;
    PrSourceTrigStatusStep = prSourceTrigStatusStep;
    PrMeasureTrigStatusStart = prMeasureTrigStatusStart;
    PrMeasureTrigStatusStep = prMeasureTrigStatusStep;
    PrNumSlaves = prNumSlaves;
    PrMeasureTrigSyncRefStart = prMeasureTrigSyncRefStart;
    PrMeasureTrigSyncRefStep = prMeasureTrigSyncRefStep;
    PrSourceTrigSyncRefStart = prSourceTrigSyncRefStart;
    PrSourceTrigSyncRefStep = prSourceTrigSyncRefStep;

    initCriteria();
}

void VIS72_VI_TRIGGER_CONNECT::initCriteria()
{
    m_CriteriaTriggerConnectSource.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_START,  UTL_CRITERION_SCALAR, PrSourceTrigStatusStart);
    m_CriteriaTriggerConnectSource.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_START_CACHE,  UTL_CRITERION_SCALAR, PrSourceTrigStatusStart);
    m_CriteriaTriggerConnectSource.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_STEP,   UTL_CRITERION_SCALAR, PrSourceTrigStatusStep);
    m_CriteriaTriggerConnectSource.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_STEP_CACHE,   UTL_CRITERION_SCALAR, PrSourceTrigStatusStep);
    m_CriteriaTriggerConnectSource.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_SOURCE_EVENT_NO,      UTL_CRITERION_SCALAR, NULL  );

    m_CriteriaTriggerDisconnectSource.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_START,  UTL_CRITERION_SCALAR, PrSourceTrigStatusStart );
    m_CriteriaTriggerDisconnectSource.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_STEP,   UTL_CRITERION_SCALAR, PrSourceTrigStatusStep  );
    m_CriteriaTriggerDisconnectSource.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_START_CACHE,  UTL_CRITERION_SCALAR, PrSourceTrigStatusStart );
    m_CriteriaTriggerDisconnectSource.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_STEP_CACHE,   UTL_CRITERION_SCALAR, PrSourceTrigStatusStep  );

    m_CriteriaTriggerConnectMeasure.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_START,  UTL_CRITERION_SCALAR, PrMeasureTrigStatusStart );
    m_CriteriaTriggerConnectMeasure.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_START_CACHE,  UTL_CRITERION_SCALAR, PrMeasureTrigStatusStart );
    m_CriteriaTriggerConnectMeasure.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_STEP,   UTL_CRITERION_SCALAR, PrMeasureTrigStatusStep  );
    m_CriteriaTriggerConnectMeasure.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_STEP_CACHE,   UTL_CRITERION_SCALAR, PrMeasureTrigStatusStep  );
    m_CriteriaTriggerConnectMeasure.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_MEASURE_NUM_SLAVES,    UTL_CRITERION_SCALAR, PrNumSlaves );
    m_CriteriaTriggerConnectMeasure.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_MEASURE_EVENT_NO,      UTL_CRITERION_SCALAR, NULL  );
    
    m_CriteriaTriggerDisconnectMeasure.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_START,  UTL_CRITERION_SCALAR, PrMeasureTrigStatusStart );
    m_CriteriaTriggerDisconnectMeasure.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_START_CACHE,  UTL_CRITERION_SCALAR, PrMeasureTrigStatusStart );
    m_CriteriaTriggerDisconnectMeasure.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_STEP,   UTL_CRITERION_SCALAR, PrMeasureTrigStatusStep  );
    m_CriteriaTriggerDisconnectMeasure.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_STEP_CACHE,   UTL_CRITERION_SCALAR, PrMeasureTrigStatusStep  );
    m_CriteriaTriggerDisconnectMeasure.AddInt ((int)CRITERIA_ID_TRIGGER_CONNECT_MEASURE_NUM_SLAVES,    UTL_CRITERION_SCALAR, PrNumSlaves );
}

VIS72_VI_ADMIN* VIS72_VI_TRIGGER_CONNECT::GetAdmin()
{
    return m_pAdmin;
}

bool VIS72_VI_TRIGGER_CONNECT::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
    const VI_TRIGGER_TYPE type((VI_TRIGGER_TYPE) st.Type); // only scalar value
    const StringM syncRefM(st.SyncRef);
    const StringM1D syncRefM1D(pins.GetNumPins(), syncRefM); // only scalar value
  
    switch (st.Task) 
    {
        case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
            if (type != VI_TRIGGER_START && type != VI_TRIGGER_STEP) 
            {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported Trigger Type (PMVI/TRIGGER_CONNECT)";
                UTL_ReportError(
                    UTL_ERR_INVALID_PARAMETER,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    VITriggerTypeS(type),
                    __FILE__,
                    __LINE__);
                return false;
            }
            if (type == VI_TRIGGER_START) 
            {
                if (!propMgr->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_START, pins, syncRefM1D))
                {
                    // unreachable: UTL_PROPERTY_WITHOUT_VALIDATE
                    std::cout << "leave here VI_TRIGGER_START" << std::endl;
                    return false;
                }
            } 
            else 
            {
                if (!propMgr->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_STEP, pins, syncRefM1D))
                {
                    // unreachable: UTL_PROPERTY_WITHOUT_VALIDATE
                    std::cout << "leave here VI_TRIGGER_STEP" << std::endl;
                    return false;
                }
          }
          break;
        case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
            if (type != VI_TRIGGER_START && type != VI_TRIGGER_STEP) 
            {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported Trigger Type (PMVI/TRIGGER_CONNECT)";
                UTL_ReportError(
                    UTL_ERR_INVALID_PARAMETER,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    VITriggerTypeS(type),
                    __FILE__,
                    __LINE__);
                return false;
            }
            break;
        case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
            if (type != VI_TRIGGER_START && type != VI_TRIGGER_STEP) 
            {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported Trigger Type (PMVI/TRIGGER_CONNECT)";
                UTL_ReportError(
                    UTL_ERR_INVALID_PARAMETER,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    VITriggerTypeS(type),
                    __FILE__,
                    __LINE__);
                return false;
            }
            if (type == VI_TRIGGER_START) 
            {
                if (!propMgr->ValidateProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_START, pins, syncRefM1D) /*||
                    !propMgr->ValidateProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_START, pins, st.SyncRefLine)*/)
                {
                    // unreachable: UTL_PROPERTY_WITHOUT_VALIDATE
                    std::cout << "leave here VI_TRIGGER_START" << std::endl;
                    return false;
                }
            } 
            else 
            {
                if (!propMgr->ValidateProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_STEP, pins, syncRefM1D) /*||
                    !propMgr->ValidateProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_STEP, pins, st.SyncRefLine)*/)
                {
                    // unreachable: UTL_PROPERTY_WITHOUT_VALIDATE
                    std::cout << "leave here VI_TRIGGER_STEP" << std::endl;
                    return false;
                }
            }
            break;
        case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
            if (type != VI_TRIGGER_START && type != VI_TRIGGER_STEP) 
            {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported Trigger Type (PMVI/TRIGGER_CONNECT)";
                UTL_ReportError(
                    UTL_ERR_INVALID_PARAMETER,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    VITriggerTypeS(type),
                    __FILE__,
                    __LINE__);
                return false;
            }
            break;
        default:
            // unreachable: no access from vi.cpp
            return false;
        }
    return true;
}

void VIS72_VI_TRIGGER_CONNECT::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    if (!GetAdmin()->Gang()->CheckSlaves(pins))
    {
        return;
    }

    const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
    const VI_TRIGGER_TYPE type((VI_TRIGGER_TYPE) st.Type); // only scalar value from the structure
    const StringS& syncRef(st.SyncRef); // only scalar value from the structure
    const StringS emptyStr; // empty string
    utl_IPinMLIter pinItr;
  
    switch (st.Task) 
    {
        case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
        {
            UTL_SERIALIZER serializer(pins, m_CriteriaTriggerConnectMeasure);

            ConnectStateM1D connectStateOnM1D(pins.GetNumPins(), CONNECT_ON);
            ConnectStateM1D connectStateOffM1D(pins.GetNumPins(), CONNECT_OFF);
            StringM1D syncRefM1D(pins.GetNumPins(), st.SyncRef);
            StringM1D emptyM1D(pins.GetNumPins(), "");

            if (type == VI_TRIGGER_START) 
            {
                serializer.SetInt(CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_START, connectStateOnM1D);
                serializer.SetInt(CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_STEP, connectStateOffM1D);
                PrMeasureTrigSyncRefStart->SetCache(pins, syncRefM1D);
                PrMeasureTrigSyncRefStep->SetCache(pins, emptyM1D);
            }
            else if (type == VI_TRIGGER_STEP)
            {
                serializer.SetInt(CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_START, connectStateOffM1D);
                serializer.SetInt(CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_STEP, connectStateOnM1D);
                PrMeasureTrigSyncRefStart->SetCache(pins, emptyM1D);
                PrMeasureTrigSyncRefStep->SetCache(pins, syncRefM1D);
            }

            // Use the event line number passed in to the function as input for the serializer
            serializer.SetInt(CRITERIA_ID_TRIGGER_CONNECT_MEASURE_EVENT_NO, st.SyncRefLine);

            UTL_SERIALIZER_PHX_ITER iter(serializer);
            for (iter.Begin(); !iter.End(); ++iter)
            {
                int eventNo(iter.GetNewIntValue(CRITERIA_ID_TRIGGER_CONNECT_MEASURE_EVENT_NO));
                int numSlaves(iter.GetOldIntValue(CRITERIA_ID_TRIGGER_CONNECT_MEASURE_NUM_SLAVES));
                
                LTXC::Core::Register& HWregister = iter.GetRegister();
                if (numSlaves > 0)
                {
                    HWregister.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));  // Selects bus of primary and slave.
                }

                if (type == VI_TRIGGER_START)
                {
                    HWregister.write(GATE_EVENT_CONFIG, 
                            eventNo | GATE_EVENT_CONFIG_EVNT_NO_WE |
                            GATE_EVENT_CONFIG_EVNT_EN_WE );           // Disable gate event
                    HWregister.write(MEASURE_EVENTS_CONFIG, 
                            MEASURE_EVENTS_CONFIG_DPS_INTERNAL_TIMER | MEASURE_EVENTS_CONFIG_DPS_WE |
                            MEASURE_EVENTS_CONFIG_PCL_INTERNAL_TIMER | MEASURE_EVENTS_CONFIG_PCL_WE |
                            MEASURE_EVENTS_CONFIG_PVM_INTERNAL_TIMER | MEASURE_EVENTS_CONFIG_PVM_WE |
                            MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE |       // Disable step event DPS
                            MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE |       // Disable step event PCL
                            MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE );      // Disable step event PVM
                }
                else if (type == VI_TRIGGER_STEP)
                {
                    HWregister.write(GATE_EVENT_CONFIG, 
                            GATE_EVENT_CONFIG_EVNT_NO_WE |
                            GATE_EVENT_CONFIG_EVNT_EN_WE );           // Disable gate event
                    HWregister.write(MEASURE_EVENTS_CONFIG, 
                            (eventNo << MEASURE_EVENTS_CONFIG_DPS_OFFSET) | MEASURE_EVENTS_CONFIG_DPS_WE |
                            (eventNo << MEASURE_EVENTS_CONFIG_PCL_OFFSET) | MEASURE_EVENTS_CONFIG_PCL_WE |
                            (eventNo << MEASURE_EVENTS_CONFIG_PVM_OFFSET) | MEASURE_EVENTS_CONFIG_PVM_WE |
                            MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE |       // Disable step event DPS
                            MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE |       // Disable step event PCL
                            MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE );      // Disable step event PVM
                }
            }          
        break;
        }
        case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
        {
            if (type == VI_TRIGGER_START || type == VI_TRIGGER_STEP) 
            {
                UTL_SERIALIZER serializer(pins, m_CriteriaTriggerDisconnectMeasure);

                ConnectStateM1D connectStateOffM1D(pins.GetNumPins(), CONNECT_OFF);
                StringM1D emptyM1D(pins.GetNumPins(), "");

                if (type == VI_TRIGGER_START) 
                {
                    serializer.SetInt(CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_START, connectStateOffM1D);
                    PrMeasureTrigSyncRefStart->SetCache(pins, emptyM1D);
                }
                else // type == VI_TRIGGER_STEP
                {
                    serializer.SetInt(CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_STEP, connectStateOffM1D);
                    PrMeasureTrigSyncRefStep->SetCache(pins, emptyM1D);
                }

                UTL_SERIALIZER_PHX_ITER iter(serializer);
                for (iter.Begin(); !iter.End(); ++iter)
                {
                    int numSlaves(iter.GetOldIntValue(CRITERIA_ID_TRIGGER_CONNECT_MEASURE_NUM_SLAVES));
                    int connectStatusStartOld(iter.GetOldIntValue(CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_START_CACHE));
                    int connectStatusStartNew(iter.GetNewIntValue(CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_START));
                    int connectStatusStepOld(iter.GetOldIntValue(CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_STEP_CACHE));
                    int connectStatusStepNew(iter.GetNewIntValue(CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_STEP));

                    LTXC::Core::Register& HWregister = iter.GetRegister();
                    if (numSlaves > 0)
                    {
                        HWregister.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));  // Selects bus of primary and slave.
                    }

                    // Disconnect only if previously connected, do don't disturb other connected trigger
                    if (type == VI_TRIGGER_START) 
                    {
                    if ((connectStatusStartOld == CONNECT_ON) && (connectStatusStartNew == CONNECT_OFF))
                    {
                        HWregister.write(GATE_EVENT_CONFIG, 
                                GATE_EVENT_CONFIG_EVNT_NO_WE | GATE_EVENT_CONFIG_EVNT_EN_WE);
                        HWregister.write(MEASURE_EVENTS_CONFIG, 
                                MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE | MEASURE_EVENTS_CONFIG_DPS_WE |
                                MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE | MEASURE_EVENTS_CONFIG_PCL_WE |
                                MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE | MEASURE_EVENTS_CONFIG_PVM_WE);
                    }
                    }
                    else // type == VI_TRIGGER_STEP
                    {
                        if ((connectStatusStepOld == CONNECT_ON) && (connectStatusStepNew == CONNECT_OFF))
                        {
                        HWregister.write(GATE_EVENT_CONFIG, 
                                GATE_EVENT_CONFIG_EVNT_NO_WE | GATE_EVENT_CONFIG_EVNT_EN_WE);
                        HWregister.write(MEASURE_EVENTS_CONFIG, 
                                MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE | MEASURE_EVENTS_CONFIG_DPS_WE |
                                MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE | MEASURE_EVENTS_CONFIG_PCL_WE |
                                MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE | MEASURE_EVENTS_CONFIG_PVM_WE);
                    }
                }          
            }
            }
            break;
        }
        case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
        {
            UTL_SERIALIZER serializer(pins, m_CriteriaTriggerConnectSource);

            ConnectStateM1D connectStateOnM1D(pins.GetNumPins(), CONNECT_ON);
            ConnectStateM1D connectStateOffM1D(pins.GetNumPins(), CONNECT_OFF);
            StringM1D syncRefM1D(pins.GetNumPins(), st.SyncRef);
            StringM1D emptyM1D(pins.GetNumPins(), "");

            if (type == VI_TRIGGER_START) 
            {
                serializer.SetInt(CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_START, connectStateOnM1D);
                serializer.SetInt(CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_STEP, connectStateOffM1D);
                PrSourceTrigSyncRefStart->SetCache(pins, syncRefM1D);
                PrSourceTrigSyncRefStep->SetCache(pins, emptyM1D);
            }
            else if (type == VI_TRIGGER_STEP)
            {       
                serializer.SetInt(CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_START, connectStateOffM1D);
                serializer.SetInt(CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_STEP, connectStateOnM1D);
                PrSourceTrigSyncRefStart->SetCache(pins, emptyM1D);
                PrSourceTrigSyncRefStep->SetCache(pins, syncRefM1D);
            }

            //request the event line number for all pins and use this as input for the serializer
            PinML const pin(UTL_GetPinMLFromPgid(pins.GetPgid()));
            IntM1D eventNoM1D(pins.GetNumPins());
            if (UTL_GetSyncRefDestinationLine(st.SyncRef, pin, eventNoM1D))
            {
                serializer.SetInt(CRITERIA_ID_TRIGGER_CONNECT_SOURCE_EVENT_NO, eventNoM1D);
            }

            UTL_SERIALIZER_PHX_ITER iter(serializer);
            for (iter.Begin(); !iter.End(); ++iter)
            {
                int eventNo(iter.GetNewIntValue(CRITERIA_ID_TRIGGER_CONNECT_SOURCE_EVENT_NO));

                LTXC::Core::Register& HWregister = iter.GetRegister();

                if (type == VI_TRIGGER_START)
                {
                    HWregister.write(FORCE_EVENTS_CONFIG, 
                            (eventNo << FORCE_EVENTS_CONFIG_EVNT1_NO_OFFSET) | FORCE_EVENTS_CONFIG_EVNT1_NO_WE |    // Clear gate event number 
                            FORCE_EVENTS_CONFIG_INTERNAL_TIMER | FORCE_EVENTS_CONFIG_EVNT_NO_WE |                   // Set step event number
                            FORCE_EVENTS_CONFIG_EVNT1_EN_WE |           // Disable gate event
                            FORCE_EVENTS_CONFIG_EVNT_EN_WE );           // Disable step event
                }
                else if (type == VI_TRIGGER_STEP)
                {
                    HWregister.write(FORCE_EVENTS_CONFIG, 
                            FORCE_EVENTS_CONFIG_EVNT1_NO_WE |           // Clear gate event number
                            eventNo | FORCE_EVENTS_CONFIG_EVNT_NO_WE |  // Set step event number
                            FORCE_EVENTS_CONFIG_EVNT1_EN_WE |           // Disable gate event
                            FORCE_EVENTS_CONFIG_EVNT_EN_WE );           // Disable step event
                }
            }  
            break;
        }
        case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
            if (type == VI_TRIGGER_START || type == VI_TRIGGER_STEP) 
            {
                UTL_SERIALIZER serializer(pins, m_CriteriaTriggerDisconnectSource);

                ConnectStateM1D connectStateOffM1D(pins.GetNumPins(), CONNECT_OFF);
                StringM1D emptyM1D(pins.GetNumPins(), "");

                if (type == VI_TRIGGER_START) 
                {
                    serializer.SetInt(CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_START, connectStateOffM1D);
                    PrSourceTrigSyncRefStart->SetCache(pins, emptyM1D);
                }
                else // type == VI_TRIGGER_STEP
                {
                    serializer.SetInt(CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_STEP, connectStateOffM1D);
                    PrSourceTrigSyncRefStep->SetCache(pins, emptyM1D);
                }

                UTL_SERIALIZER_PHX_ITER iter(serializer);
                for (iter.Begin(); !iter.End(); ++iter)
                {
                    int connectStatusStartOld(iter.GetOldIntValue(CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_START_CACHE));
                    int connectStatusStartNew(iter.GetNewIntValue(CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_START));
                    int connectStatusStepOld(iter.GetOldIntValue(CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_STEP_CACHE));
                    int connectStatusStepNew(iter.GetNewIntValue(CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_STEP));

                    LTXC::Core::Register& HWregister = iter.GetRegister();

                    // Disconnect only if previously connected, do don't disturb other connected trigger
                    if (type == VI_TRIGGER_START) 
                    {
                    if ((connectStatusStartOld == CONNECT_ON) && (connectStatusStartNew == CONNECT_OFF))
                    {
                        HWregister.write(FORCE_EVENTS_CONFIG, 
                                FORCE_EVENTS_CONFIG_EVNT1_NO_WE | FORCE_EVENTS_CONFIG_EVNT1_EN_WE |
                                FORCE_EVENTS_CONFIG_EVNT_NO_WE | FORCE_EVENTS_CONFIG_EVNT_EN_WE);
                    }
                    }
                    else // type == VI_TRIGGER_STEP
                    {
                        if ((connectStatusStepOld == CONNECT_ON) && (connectStatusStepNew == CONNECT_OFF))
                    {
                        HWregister.write(FORCE_EVENTS_CONFIG, 
                                FORCE_EVENTS_CONFIG_EVNT_NO_WE | FORCE_EVENTS_CONFIG_EVNT_EN_WE);
                        }
                    }
                }          
            }
            break;
        default: // this should not happen
            // unreachable: no access from vi.cpp
            break;
    }
}

VIS72_VI_ABUS_CONNECT_QUERY::VIS72_VI_ABUS_CONNECT_QUERY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_STRUCT_PINML((int)propertyId, usageFlags)
{
}

enum VIS72_ABUS_CONNECTION_ID
{
    VIS72_ABUS_CONNECTION_CALBUS_INVALID,
    VIS72_ABUS_CONNECTION_CALBUS_LOCAL,
    VIS72_ABUS_CONNECTION_CALBUS_REMOTE,
    VIS72_ABUS_CONNECTION_CALBUS_VM
};

void VIS72_VI_ABUS_CONNECT_QUERY::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    // Cast the structure:
    UTL_ABUS_CONNECT_QUERY_STRUCT& query = (UTL_ABUS_CONNECT_QUERY_STRUCT&)value;

    // Validate the path. We will do the validation here since this is a
    // Read property and the Validate method is not called.
    if (query.Path != SYS_PATH_INSTRUMENT)
    {
        // This instrument supports only the instrument-ABUS path, i.e.
        // the DUT-ABUS path is not supported.
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Invalid connect path specified";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                s.str().c_str(),
                *(propMgr->GetCurrentPins()), NO_SITES,
                "Path", query.Path, __FILE__, __LINE__);
        return;
    }

    // Report the supported connections:
    utl_IPinMLIter piter;
    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = (*piter).GetInstance();
        int slot = (*piter).GetBoardSlot();
        int channel = (*piter).GetBoardChannel();
        int pin_index = (*piter).GetPinIndex();
        SITE site = (*piter).GetSite();
        // Since an ABUS-ABUS connection is preferred, the ABUS connections
        // are listed first.
        switch (query.Mode)
        {
            case SYS_VI_MODE_LOCAL:
                // Number of possible choices:
                query.ConnectionNum[site][pin_index] = 1;
                query.ConnectionPoints[site][pin_index][0] =
                        UTL_ANY_CALBUS - UTL_CALBUS_I;
                query.ConnectionID[site][pin_index][0] =
                        VIS72_ABUS_CONNECTION_CALBUS_LOCAL;
                break;
            case SYS_VI_MODE_REMOTE:
                query.ConnectionNum[site][pin_index] = 1;
                query.ConnectionPoints[site][pin_index][0] =
                        UTL_ANY_CALBUS - UTL_CALBUS_I;
                query.ConnectionID[site][pin_index][0] =
                        VIS72_ABUS_CONNECTION_CALBUS_REMOTE;
                break;
            // SPR182825: Comment out support for SYS_VI_MODE_VM, as its not integrated yet
            // case SYS_VI_MODE_VM:
            //     query.ConnectionNum[site][pin_index] = 1;
            //     query.ConnectionPoints[site][pin_index][0] =
            //             UTL_CALBUS_HS | UTL_CALBUS_LS | UTL_CALBUS_GUARD;
            //     query.ConnectionID[site][pin_index][0] =
            //             VIS72_ABUS_CONNECTION_CALBUS_VM;
            //     break;
            default:
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Invalid connect mode specified";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        s.str().c_str(),
                        *(propMgr->GetCurrentPins()), NO_SITES,
                        "Mode", query.Mode, __FILE__, __LINE__);
        }
    }
}

VIS72_VI_ABUS_CONNECT_SETUP::VIS72_VI_ABUS_CONNECT_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin)
    : UTL_PROPERTY_STRUCT_PINML((int)propertyId, usageFlags),
        m_pAdmin(pAdmin),        //pointer to admin
        PrForceMode(nullptr),
        PrGateState(nullptr),
        PrHSConnectMode(nullptr),
        PrConnectPath(nullptr)
{
}

void VIS72_VI_ABUS_CONNECT_SETUP::setProperties(VIS72_VI_PR_FORCE_MODE* prForceMode,
                                                VIS72_VI_GATE_STATE* prGateState,
                                                VIS72_VI_HS_CONNECT_MODE* prHSConnectMode,
                                                VIS72_VI_CONNECT_PATH* prConnectPath)
{
    PrForceMode = prForceMode;
    PrGateState = prGateState;
    PrHSConnectMode = prHSConnectMode;
    PrConnectPath = prConnectPath;
}

VIS72_VI_ADMIN* VIS72_VI_ABUS_CONNECT_SETUP::GetAdmin()
{
    return m_pAdmin;
}

void VIS72_VI_ABUS_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    // Cast the structure:
    UTL_ABUS_CONNECT_SETUP_STRUCT& setup =
            (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

    double settling_time = 0;
    int num_pins = pins.GetNumPins();

    switch (setup.Task)
    {
        case UTL_ABUS_CONNECT_TASK:
        {
            utl_IPinMLIter piter;
            utl_IRUnsignedM1DIter iditer (setup.ConnectionID, piter);
            for (piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = (*piter).GetInstance();
                int slot = (*piter).GetBoardSlot();
                int channel = (*piter).GetBoardChannel();
                bool writeCommonConnections = false;
                unsigned int hexval_DPS_REG2 = 0;
                unsigned int hexval_SWITCH_CONTROL = 0;
                unsigned int hexval_PCL_CONNECT_1 = 0;
                unsigned int hexval_PCL_CONNECT_2 = 0;
                VIS72_VI_FORCE_MODE forceMode= PrForceMode->GetCache((*piter).GetInstance ());
                VI_GATE_STATE gateState= PrGateState->GetCache((*piter).GetInstance ());
                if (VI_GATE_ON == gateState)
                {
                    std::stringstream s;
                    s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": It is not allowed to do SYS.Connect when gate is ON.";
                    UTL_ReportError(
                        UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        s.str().c_str(),
                        *propMgr->GetCurrentPins(),
                        NO_SITES,
                        IntS(*iditer), //return connection id
                        __FILE__,
                        __LINE__);
                    return;
                }
                switch (*iditer)
                {
                    case VIS72_ABUS_CONNECTION_CALBUS_LOCAL:
                        // Connect the hardware:
                        writeCommonConnections = true;
                        if (forceMode < VIS72_VI_FI0)
                        {
                            // DPS mode
                            hexval_DPS_REG2 |= AD5560_DPS_REG2_INT10K | AD5560_DPS_REG2_INT10K_WE;  //AD5560_SW11:1
                        }
                        else
                        {
                            // PCL mode
                            hexval_DPS_REG2 |= AD5560_DPS_REG2_INT10K_WE;  //AD5560_SW11:0
                        }
                        hexval_PCL_CONNECT_1 = PCL_CONNECT_CONNECT_WE; //PCL_CONNECT_CONNECT:0
                        hexval_PCL_CONNECT_2 = PCL_CONNECT_CON_FRC_WE; //PCL_CONNECT_CON_FRC:0

                        // Update the cache:
                        PrHSConnectMode->SetCache (instance,
                                VI_MODE_LOCAL);
                        break;
                    case VIS72_ABUS_CONNECTION_CALBUS_REMOTE:
                        // Connect the hardware:
                        writeCommonConnections = true;
                        hexval_DPS_REG2 |= AD5560_DPS_REG2_INT10K_WE;  //AD5560_SW11:0
                        if (forceMode < VIS72_VI_FI0)
                        {
                            // DPS mode
                            hexval_PCL_CONNECT_2 = PCL_CONNECT_CON_FRC_WE; //PCL_CONNECT_CON_FRC:0
                        }
                        else
                        {
                            // PCL mode
                            hexval_PCL_CONNECT_1 = PCL_CONNECT_CON_FRC |PCL_CONNECT_CON_FRC_WE; //PCL_CONNECT_CON_FRC:1
                        }

                        // Update the cache:
                        PrHSConnectMode->SetCache (instance,
                                VI_MODE_REMOTE);
                        break;
                    // SPR182825: Comment out support for SYS_VI_MODE_VM, as its not integrated yet
                    // case VIS72_ABUS_CONNECTION_CALBUS_VM:
                    // {
                    //     // Connect the hardware:
                    //     writeCommonConnections = true;
                    //     hexval_DPS_REG2 |= AD5560_DPS_REG2_INT10K_WE;  //AD5560_SW11:0
                    //     if (forceMode < VIS72_VI_FI0)
                    //     {
                    //         // DPS mode
                    //         hexval_PCL_CONNECT_2 = PCL_CONNECT_CON_FRC_WE; //PCL_CONNECT_CON_FRC:0
                    //     }
                    //     else
                    //     {
                    //         // PCL mode
                    //         hexval_PCL_CONNECT_1 = PCL_CONNECT_CON_FRC |PCL_CONNECT_CON_FRC_WE; //PCL_CONNECT_CON_FRC:1
                    //     }

                    //     // Update the cache:
                    //     PrHSConnectMode->SetCache (instance,
                    //             VI_MODE_VM);
                    //     break;
                    // }
                    case VIS72_ABUS_CONNECTION_CALBUS_INVALID:
                    default:
                        std::stringstream s;
                        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Invalid connect mode specified";
                        UTL_ReportError(
                            UTL_ERR_INVALID_PARAMETER,
                            s.str().c_str(),
                            *propMgr->GetCurrentPins(),
                            NO_SITES,
                            IntS(*iditer), //return connection id
                            __FILE__,
                            __LINE__);
                        break;
                }

                if (writeCommonConnections)
                {
                    // Update more cache:
                    PrConnectPath->SetCache (instance, VI_TO_ABUS);
                    hexval_DPS_REG2 |= AD5560_DPS_REG2_SF0 | AD5560_DPS_REG2_SF0_WE;  //AD5560_SW9:1 AD5560_SW8:1
                    hexval_DPS_REG2 |= AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_GUARD_WE;  //AD5560_SW18:1
                    if (forceMode < VIS72_VI_FI0)
                    {
                        // DPS mode
                        hexval_SWITCH_CONTROL |= SWITCH_CONTROL_CAL_MOS | SWITCH_CONTROL_CAL_MOS_WE;  //CAL_MOS:1
                    }
                    else
                    {
                        // PCL mode
                        hexval_SWITCH_CONTROL |= SWITCH_CONTROL_CAL_MOS_WE;  //CAL_MOS:0
                    }

                    unsigned int hexval_CAL_RELAYS = 0;
                    if((0 != (setup.ConnectionPoints & UTL_CALBUS_GUARD)))
                    {
                        hexval_CAL_RELAYS |= VIS72::VI::REL_CON_BHG_SHG;
                    }
                    if((0 != (setup.ConnectionPoints & UTL_CALBUS_LS)))
                    {
                        hexval_CAL_RELAYS |= VIS72::VI::REL_CON_BLS_SLS;
                    }
                    if((0 != (setup.ConnectionPoints & UTL_CALBUS_LF)))
                    {
                        hexval_CAL_RELAYS |= VIS72::VI::REL_CON_BLF_SLF;
                    }
                    if((0 != (setup.ConnectionPoints & UTL_CALBUS_HS)))
                    {
                        hexval_CAL_RELAYS |= VIS72::VI::REL_CON_BHS_SHS;
                    }
                    if((0 != (setup.ConnectionPoints & UTL_CALBUS_HF)))
                    {
                        hexval_CAL_RELAYS |= VIS72::VI::REL_CON_BHF_SHF;
                    }

                    //Not necessary to use serializer because its only allowed to connect one pin.
                    if(0 != hexval_SWITCH_CONTROL)
                    {
                        VIS72_VI_SUPPORT::RegWrite((*piter).GetTesterBusResourceItem(), SWITCH_CONTROL, hexval_SWITCH_CONTROL);
                    }
                    if(0 != hexval_DPS_REG2)
                    {
                        VIS72_VI_SUPPORT::RegWrite((*piter).GetTesterBusResourceItem(), AD5560_DPS_REG2, hexval_DPS_REG2);
                    }
                    if(0 != hexval_PCL_CONNECT_1)
                    {
                        VIS72_VI_SUPPORT::RegWrite((*piter).GetTesterBusResourceItem(), PCL_CONNECT, hexval_PCL_CONNECT_1);
                    }
                    if(0 != hexval_PCL_CONNECT_2)
                    {
                        VIS72_VI_SUPPORT::RegWrite((*piter).GetTesterBusResourceItem(), PCL_CONNECT, hexval_PCL_CONNECT_2);
                    }
                    int boardChannel = (*piter).GetBoardChannel();

                    hexval_CAL_RELAYS |= VIS72::VI::REL_CON_CAL_FRC | VIS72::VI::REL_CON_CAL_SNS;
                    switch ((boardChannel%24)/8) // group within calsegment
                    {
                        case 0:
                            hexval_CAL_RELAYS |= VIS72::VI::REL_CON_GRP1_SNS;
                            break;
                        case 1:
                            hexval_CAL_RELAYS |= VIS72::VI::REL_CON_GRP2_SNS;
                            break;
                        case 2:
                            hexval_CAL_RELAYS |= VIS72::VI::REL_CON_GRP3_SNS;
                            break;
                        default:
                            // unreachable
                            break;
                    }
                    VIS72_VI_SUPPORT::setCalRelay(UTL_GetInternalPinML(UTL_GetPinMLFromPgid((*piter).GetPgid())), (VIS72::VI::VIS72_CALIBRATION_RELAYS)hexval_CAL_RELAYS, true);
                }
            }
                break;
        }
        case UTL_ABUS_DISCONNECT_TASK:
        {
            utl_IPinMLIter piter;
            utl_IRUnsignedM1DIter iditer (setup.ConnectionID, piter);
            for (piter = pins.Begin(); !piter.End(); ++piter)
            {
                int slot = (*piter).GetBoardSlot();
                int channel = (*piter).GetBoardChannel();
                VI_GATE_STATE gateState= PrGateState->GetCache((*piter).GetInstance ());
                if (VI_GATE_ON == gateState)
                {
                    std::stringstream s;
                    s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": It is not allowed to do SYS.Disconnect when gate is ON.";
                    UTL_ReportError(
                        UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        s.str().c_str(),
                        *propMgr->GetCurrentPins(),
                        NO_SITES,
                        IntS(*iditer), //return connection id
                        __FILE__,
                        __LINE__);
                    return;
                }

                unsigned int hexval_CAL_RELAYS = VIS72::VI::REL_CON_CAL_FRC | VIS72::VI::REL_CON_CAL_SNS;
                switch ((((*piter).GetBoardChannel())%24)/8)
                {
                    case 0:
                        hexval_CAL_RELAYS |= VIS72::VI::REL_CON_GRP1_SNS;
                        break;
                    case 1:
                        hexval_CAL_RELAYS |= VIS72::VI::REL_CON_GRP2_SNS;
                        break;
                    case 2:
                        hexval_CAL_RELAYS |= VIS72::VI::REL_CON_GRP3_SNS;
                        break;
                    default:
                        // unreachable                   
                        break;
                }
                // Disconnect all Calbus board relays
                hexval_CAL_RELAYS |= VIS72::VI::REL_CON_BHF_SHF;
                hexval_CAL_RELAYS |= VIS72::VI::REL_CON_BHS_SHS;
                hexval_CAL_RELAYS |= VIS72::VI::REL_CON_BLF_SLF;
                hexval_CAL_RELAYS |= VIS72::VI::REL_CON_BLS_SLS;
                hexval_CAL_RELAYS |= VIS72::VI::REL_CON_BHG_SHG;

                VIS72_VI_SUPPORT::setCalRelay(UTL_GetInternalPinML(UTL_GetPinMLFromPgid((*piter).GetPgid())), (VIS72::VI::VIS72_CALIBRATION_RELAYS)hexval_CAL_RELAYS, false);
            }

            // Call the disconnect property:
            VIConnectPathM1D pathM1D (num_pins, UTL::VI_DISCONNECTED);
            VIConnectModeM1D modeM1D (num_pins, VI_MODE_LOCAL);
            propMgr->WriteProperty(VI_PR_CONNECT_SETUP, pins,
                    UTL_VI_CONNECT_STRUCT (UTL_VI_DISCONNECT_TASK,
                    pathM1D, modeM1D, UTL_VOID));
            break;
        }
        default:
            // unreachable: no access from system_phx.cpp     
            std::stringstream s;
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported ABUS connect task";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    s.str().c_str(),
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    //Check power overload
    VIS72_VI_SUPPORT::CheckPowerOverload(pins, "ABUSConnect");
};

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Connect Individual properties

VIS72_VI_CONNECT_PATH::VIS72_VI_CONNECT_PATH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH> ((int)propertyId , usageFlags , maxChannels, VI_DISCONNECTED)
{
    AddConstraint(VI_TO_DUT);
    AddConstraint(VI_TO_ABUS);
    AddConstraint(VI_DISCONNECTED);
    // VI_LOOPBACK not allowed
}


// High Sense Connect Mode
VIS72_VI_HS_CONNECT_MODE::VIS72_VI_HS_CONNECT_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE> ((int)propertyId , usageFlags , maxChannels, VI_MODE_LOCAL)
{
    AddConstraint( VI_MODE_LOCAL );
    AddConstraint( VI_MODE_REMOTE );
    AddConstraint( VI_MODE_VM );
    AddConstraint( VI_MODE_THROUGH );
    // VI_MODE_REMOTE_HIZ not allowed
}

// Low Sense Connect Mode
VIS72_VI_LS_CONNECT_MODE::VIS72_VI_LS_CONNECT_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE> ((int)propertyId , usageFlags , maxChannels, VI_MODE_REMOTE)
{
    AddConstraint( VI_MODE_LOCAL );
    AddConstraint( VI_MODE_REMOTE );
    // VI_MODE_REMOTE_HIZ, VI_MODE_VM and VI_MODE_THROUGH not allowed
}

VIS72_VI_SWITCH_MODE::VIS72_VI_SWITCH_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<VI_SWITCH_MODE> ((int)propertyId , usageFlags , maxChannels, VI_SWITCH_HOT)
{
    AddConstraint(VI_SWITCH_AUTO);
    AddConstraint(VI_SWITCH_HOT);
}

void VIS72_VI_SWITCH_MODE::SetCache(const int /*instance*/, const VI_SWITCH_MODE /*value*/)
{
    // ignore the input, just leave it at de default value
}

void VIS72_VI_SWITCH_MODE::SetCache(const utl_IPinML& /*pins*/, const EnumM1D<VI_SWITCH_MODE>& /*values*/)
{
    // ignore the input, just leave it at de default value    
}

VIS72_VI_GATE_STATE::VIS72_VI_GATE_STATE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin )
    : UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE> ((int)propertyId , usageFlags , maxChannels, UTL::VI_GATE_OFF_LOZ),
        m_pAdmin(pAdmin),        //pointer to admin
        PrForceMode(nullptr),
        PrNumSlaves(nullptr),
        PrVForce(nullptr),
        PrHSConnectMode(nullptr),
        PrConnectPath(nullptr),
        PrMeasureIRange(nullptr),
        PrCompensationVCLoad(nullptr),
        PrCompensationVType(nullptr)
{
    AddConstraint(VI_GATE_ON);
    AddConstraint(VI_GATE_OFF_LOZ); // remove any which the instrument does not support
    AddConstraint(VI_GATE_OFF_HIZ);
}

void VIS72_VI_GATE_STATE::setPropertiesAndCriteria(VIS72_VI_PR_FORCE_MODE* prForceMode,
                                                   UTL_PROPERTY* prNumSlaves,
                                                   UTL_PROPERTY* prVForce,
                                                   UTL_PROPERTY* prHSConnectMode,
                                                   UTL_PROPERTY* prConnectPath,
                                                   UTL_PROPERTY* prMeasureIRange,
                                                   VIS72_VI_COMPENSATIONV_CLOAD* prCompensationVCLoad,
                                                   VIS72_VI_COMPENSATIONV_TYPE* prCompensationVType)
{
    PrForceMode = prForceMode;
    PrNumSlaves = prNumSlaves;
    PrVForce = prVForce;
    PrHSConnectMode = prHSConnectMode;
    PrConnectPath = prConnectPath;
    PrMeasureIRange = prMeasureIRange;
    PrCompensationVCLoad = prCompensationVCLoad;
    PrCompensationVType = prCompensationVType;

    initCriteria();
}

void VIS72_VI_GATE_STATE::initCriteria()
{
    // Criteria definition for connect setup property.
    // ID, type, driver property pointer or NULL, match/constant value (optional).
    CriteriaGate.AddInt    ((int)CRITERIA_ID_GATE_GATE_STATE, UTL_CRITERION_SCALAR, this);
    CriteriaGate.AddInt    ((int)CRITERIA_ID_GATE_GATE_STATE_CACHE, UTL_CRITERION_SCALAR, this);
    CriteriaGate.AddInt    ((int)CRITERIA_ID_GATE_FORCE_MODE, UTL_CRITERION_SCALAR, PrForceMode);
    CriteriaGate.AddInt    ((int)CRITERIA_ID_GATE_NUM_SLAVES, UTL_CRITERION_SCALAR, PrNumSlaves);
    CriteriaGate.AddDouble ((int)CRITERIA_ID_GATE_FORCE_VALUE, UTL_CRITERION_SCALAR, PrVForce);
    CriteriaGate.AddInt    ((int)CRITERIA_ID_GATE_HS_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHSConnectMode);
    CriteriaGate.AddInt    ((int)CRITERIA_ID_GATE_CONNECT_PATH, UTL_CRITERION_SCALAR, PrConnectPath);
    CriteriaGate.AddDouble ((int)CRITERIA_ID_GATE_MEASURE_IRANGE, UTL_CRITERION_SCALAR, PrMeasureIRange);
}

VIS72_VI_ADMIN* VIS72_VI_GATE_STATE::GetAdmin()
{
    return m_pAdmin;
}

void VIS72_VI_GATE_STATE::Write( const utl_IPinML &pins, const VIGateStateM1D &gateState )
{
    double settlingTime(0.0);
    const bool isSeqRecording(UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording());
    const bool isSim(VIS72_VI_SUPPORT::IsSim());
    bool isRedundant(true);

    // Create the serializer object by giving it a reference to the criteria
    // and hand it the disconnect values:
    UTL_SERIALIZER serializer(pins, CriteriaGate);

    serializer.SetInt(CRITERIA_ID_GATE_GATE_STATE, gateState);

    UTL_SERIALIZER_PHX_ITER iter(serializer);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        isRedundant = false;
        if(!WriteGateStateInternal(iter, isSeqRecording, isSim, settlingTime))
            return;
    }
    
    if(!isRedundant)
    {
        //Check power overload
        VIS72_VI_SUPPORT::CheckPowerOverload(pins, "SetGate");

        if(isSeqRecording && (settlingTime > 0.0))
        {
            delayMgr->QueueSystemDelay(settlingTime); 
        }
    }
}

void VIS72_VI_GATE_STATE::GateOnDpsGanged (UTL_SERIALIZER_PHX_ITER& iter, int   numSlaves)
{
    utl_IPinMLIter pinItr;
    std::map<int, LTXC::Core::Resource> rsrcMap;

    double measureIRange = iter.GetOldDoubleValue(CRITERIA_ID_GATE_MEASURE_IRANGE);
    bool enableSlaves((measureIRange>MAX_I_FV2) && (numSlaves>0)); // For low current ranges slaves should not be enabled

    // create resource map for each number of slaves
    for(LTXC::Core::RsrcItemIter rsrciter(iter.GetResource()); !rsrciter.atEnd(); ++rsrciter)
    {
        int resourceNum = rsrciter.getRsrcId().getMask().first();
        for (int i=0; i<numSlaves+1; i++)
        {
            rsrcMap[i] |= LTXC::Core::Resource(LTXC::Core::ResourceManager::Reference().getResourceId(resourceNum + i));
        }
    }

    //prepare master
    LTXC::Core::Register& HWregister = iter.GetRegister();
    HWregister.write(AD5560_FIN_DAC_X1, VIS72_VI_SUPPORT::FORCEV2HEX(0.0));
    HWregister.write(AD5560_DPS_REG2, AD5560_DPS_REG2_SLAVE_WE | (enableSlaves ? AD5560_DPS_REG2_SLAVE_MASTER_MI : AD5560_DPS_REG2_SLAVE_MASTER_EXT));  //Select as master)
    HWregister.write(AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);  //AD5560_SW_INH:1)
    HWregister.write(AD5560_SYS_CTRL, AD5560_SYS_CTRL_FINGND_WE);  // FINGND:0 (SW1 from A)
    if (UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) 
    {
        delayMgr->QueueSystemDelay("PMVIOVLDDelay", PWR_OVLD_CALC_TIME); 
        delayMgr->WaitForSystem("PMVIOVLDDelay"); 
    }
    else
    {
        VIS72_VI_SUPPORT::WaitForReady(iter.GetIPinML());
    }

    //prepare slaves
    for (int i=1; i<(numSlaves+1); i++)
    {
        HWregister.setResource(rsrcMap[i]);
        HWregister.write(AD5560_DPS_REG2, AD5560_DPS_REG2_SLAVE_WE | (enableSlaves ? AD5560_DPS_REG2_SLAVE_SLAVE_FI : AD5560_DPS_REG2_SLAVE_MASTER_EXT));  //Select as slave
        HWregister.write(AD5560_SYS_CTRL, AD5560_SYS_CTRL_FINGND_WE);  // FINGND:0 (SW1 from A)
        HWregister.write(AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | (enableSlaves ? AD5560_DPS_REG1_SW_INH : 0) );  //AD5560_SW_INH:1)
        if (UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) 
        {
            delayMgr->QueueSystemDelay("PMVIOVLDDelay", PWR_OVLD_CALC_TIME); 
            delayMgr->WaitForSystem("PMVIOVLDDelay"); 
        }
        else
        {
            VIS72_VI_SUPPORT::WaitForReady(iter.GetIPinML());
        }
    }

    //Force voltage to master
    HWregister.setResource(rsrcMap[0]);
    double forceValue = iter.GetOldDoubleValue(CRITERIA_ID_GATE_FORCE_VALUE);
    HWregister.write(AD5560_FIN_DAC_X1, VIS72_VI_SUPPORT::FORCEV2HEX(forceValue));
    
    // Not necessary to check overload, this is done in calling function.
}

void VIS72_VI_GATE_STATE::GateOffDpsGanged (UTL_SERIALIZER_PHX_ITER& iter, int  numSlaves, int gateState)
{
    utl_IPinMLIter pinItr;
    std::map<int, LTXC::Core::Resource> rsrcMap;

    // create resource map for each number of slaves
    for(LTXC::Core::RsrcItemIter rsrciter(iter.GetResource()); !rsrciter.atEnd(); ++rsrciter)
    {
        int resourceNum = rsrciter.getRsrcId().getMask().first();
        for (int i=0; i<numSlaves+1; i++)
        {
            rsrcMap[i] |= LTXC::Core::Resource(LTXC::Core::ResourceManager::Reference().getResourceId(resourceNum + i));
        }
    }

    //set master on 0 Volt
    LTXC::Core::Register& HWregister = iter.GetRegister();
    HWregister.write(AD5560_FIN_DAC_X1, VIS72_VI_SUPPORT::FORCEV2HEX(0.0));

    //disconnect slaves
    for (int i=numSlaves; i>0; --i)
    {
        HWregister.setResource(rsrcMap[i]);
        HWregister.write(AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);  //AD5560_SW_INH:0)
        HWregister.write(AD5560_DPS_REG2, AD5560_DPS_REG2_SLAVE_WE | AD5560_DPS_REG2_SLAVE_MASTER_EXT);  //Select as single)
    }

    // disable master
    HWregister.setResource(rsrcMap[0]);
    if (VI_GATE_OFF_HIZ == gateState)
    {
        // AD5560_SYS_CTRL_FINGND was already 0
        HWregister.write(AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);  //AD5560_SW_INH:0)
    }
    else
    {
        //VI_GATE_OFF_LOZ
        // AD5560_SW_INH was already 1
        HWregister.write(AD5560_SYS_CTRL, AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_FINGND_WE);  //AD5560_FINGND:1)
    }
    HWregister.write(AD5560_DPS_REG2, AD5560_DPS_REG2_SLAVE_WE | AD5560_DPS_REG2_SLAVE_MASTER_EXT);  //Select as master)

    // Not necessary to check overload, this is done in calling function.
}

bool VIS72_VI_GATE_STATE::WriteGateStateInternal(UTL_SERIALIZER_PHX_ITER &iter, bool isSeqRecording, bool isSim, double &settlingTime)
{
    // Get values from the serializer iterator. The New values are the input
    // parameters and the Old values are the previous settings from the
    // property cache.
    int     gateStateNew    = iter.GetNewIntValue(CRITERIA_ID_GATE_GATE_STATE);
    int     gateStateOld    = iter.GetOldIntValue(CRITERIA_ID_GATE_GATE_STATE_CACHE);
    int     forceMode       = iter.GetOldIntValue(CRITERIA_ID_GATE_FORCE_MODE);
    int     numSlaves       = iter.GetOldIntValue(CRITERIA_ID_GATE_NUM_SLAVES);
    int     connectMode     = iter.GetOldIntValue(CRITERIA_ID_GATE_HS_CONNECT_MODE);
    double  vForce          = iter.GetOldDoubleValue(CRITERIA_ID_GATE_FORCE_VALUE);
    int     connectPath     = iter.GetOldIntValue(CRITERIA_ID_GATE_CONNECT_PATH);
    if (((VI_MODE_THROUGH == connectMode) || (VI_MODE_VM == connectMode)) &&
        (VI_GATE_OFF_HIZ != gateStateNew))
    {
        std::stringstream s;
        const utl_IPinML pin(iter.GetIPinML());
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pin) << ": Not allowed to gate connect as VI_MODE_THROUGH or VI_MODE_VM.";
        UTL_ReportError(
            UTL_ERR_PARAMETER_OUT_OF_RANGE,
            s.str().c_str(),
            *propMgr->GetCurrentPins(),
            NO_SITES,
            VIConnectModeS(connectMode),
            __FILE__,
            __LINE__);
        return false;
    }

    if ((VI_DISCONNECTED == connectPath) &&
        (VI_GATE_ON == gateStateNew))
    {
        std::stringstream s;
        const utl_IPinML pin(iter.GetIPinML());
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pin) << ": Not allowed to gate while VI_DISCONNECTED.";
        UTL_ReportError(
            UTL_ERR_PARAMETER_OUT_OF_RANGE,
            s.str().c_str(),
            *propMgr->GetCurrentPins(),
            NO_SITES,
            VIGateStateS(gateStateNew),
            __FILE__,
            __LINE__);
        return false;
    }

    // find out if we need to update the settle time
    bool needSettlingTime(false);
    if( (gateStateNew == VI_GATE_ON) &&
        (forceMode < VIS72_VI_FI0) &&
        (gateStateOld != VI_GATE_ON) &&
        (vForce != 0.0))
    {
        needSettlingTime = true;
    }

    if( (gateStateNew == VI_GATE_OFF_LOZ) &&
        (vForce != 0.0))
    {
        needSettlingTime = true;
    }

    if (needSettlingTime) 
    {
        if(UTL_SERIALIZER_ITER::PARALLEL_GROUPS == iter.GetCurrentMode())
        {
            utl_IPinML ipins(iter.GetIPinML());
            for (utl_IPinMLIter piter(ipins.Begin()); !piter.End(); piter++)
            {
                int inst = (*piter).GetInstance();
                double compLoad                 = PrCompensationVCLoad->GetCache(inst);
                VI_COMPENSATION_TYPE compType   = PrCompensationVType->GetCache(inst);

                VIS72_VI_SUPPORT::getFvSettlingTime(
                    (gateStateNew == VI_GATE_ON ? 0.0 : vForce),
                    (gateStateNew == VI_GATE_ON ? vForce : 0.0),
                    (VIS72_VI_FORCE_MODE)forceMode,
                    compLoad,
                    compType,
                    settlingTime);
            }
        }
        else
        {
            int const inst(iter.GetPinSRec().GetInstance());
            double compLoad                 = PrCompensationVCLoad->GetCache(inst);
            VI_COMPENSATION_TYPE compType   = PrCompensationVType->GetCache(inst);

            VIS72_VI_SUPPORT::getFvSettlingTime(
                (gateStateNew == VI_GATE_ON ? 0.0 : vForce),
                (gateStateNew == VI_GATE_ON ? vForce : 0.0),
                (VIS72_VI_FORCE_MODE)forceMode,
                compLoad,
                compType,
                settlingTime);
        }
    }

    LTXC::Core::Register& HWregister = iter.GetRegister();
    if ((numSlaves > 0) && (forceMode < VIS72_VI_FI0))
    {
        // DPS gang and ungang
        if ((VI_GATE_ON == gateStateNew) && (VI_GATE_ON != gateStateOld))
        {
            //Setup gang masters and slaves
            GateOnDpsGanged(iter, numSlaves);
        }
        else if ((VI_GATE_ON != gateStateNew) && (VI_GATE_ON == gateStateOld))
        {
            //Setup gang masters and slaves
            GateOffDpsGanged(iter, numSlaves, gateStateNew);
        }
        else
        {
            if (VI_TO_DUT == connectPath || VI_TO_ABUS == connectPath)
            {
                if (VI_GATE_OFF_HIZ == gateStateNew)
                {
                    HWregister.write (AD5560_SYS_CTRL, AD5560_SYS_CTRL_FINGND_WE);
                    HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);
                }
                else if (VI_GATE_OFF_LOZ == gateStateNew)
                {
                    //VI_GATE_OFF_LOZ
                    HWregister.write (AD5560_SYS_CTRL, AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_FINGND_WE);
                    HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH | AD5560_DPS_REG1_SW_INH_WE);
                }
            }
        }
    }
    else if (forceMode < VIS72_VI_FI0)
    {
        unsigned int hexval_DPS_REG1 = 0;
        unsigned int hexval_SYS_CTRL = 0;
        switch (gateStateNew)
        {
            case VI_GATE_ON: /* Gate on */
            {
                if (VI_TO_DUT == connectPath || VI_TO_ABUS == connectPath)
                {
                    hexval_DPS_REG1 |= AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH;  //AD5560_SW_INH:1
                    hexval_SYS_CTRL |= AD5560_SYS_CTRL_FINGND_WE; // FINGND:0 (SW1 not on A)
                }
                else
                {
                    hexval_DPS_REG1 |= AD5560_DPS_REG1_SW_INH_WE;  //AD5560_SW_INH:0
                    hexval_SYS_CTRL |= AD5560_SYS_CTRL_FINGND_WE | AD5560_SYS_CTRL_FINGND; // FINGND:1 (SW1 on A)
                }
                break;
            }
            case VI_GATE_OFF_LOZ: /* Gate off, low-impedance mode */
            {
                hexval_SYS_CTRL |= AD5560_SYS_CTRL_FINGND_WE | AD5560_SYS_CTRL_FINGND; // FINGND:1 (SW1 on A)
                if (VI_TO_DUT == connectPath || VI_TO_ABUS == connectPath)
                {
                    hexval_DPS_REG1 |= AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH;  //AD5560_SW_INH:1
                }
                else
                {
                    hexval_DPS_REG1 |= AD5560_DPS_REG1_SW_INH_WE;  //AD5560_SW_INH:0
                }
                break;
            }
            case VI_GATE_OFF_HIZ: /* Gate off, high-impedance mode */
            default: /* incorrect mode select save situation*/
            {
                hexval_DPS_REG1 |= AD5560_DPS_REG1_SW_INH_WE;  //AD5560_SW_INH:0
                if (VI_TO_DUT == connectPath || VI_TO_ABUS == connectPath)
                {
                    hexval_SYS_CTRL |= AD5560_SYS_CTRL_FINGND_WE; // FINGND:0 (SW1 not on A)
                }
                else
                {
                    hexval_SYS_CTRL |= AD5560_SYS_CTRL_FINGND_WE | AD5560_SYS_CTRL_FINGND; // FINGND:1 (SW1 on A)
                }
                break;
            }
        }
        if(0 != hexval_DPS_REG1)
        {
            HWregister.write (AD5560_DPS_REG1, hexval_DPS_REG1);
        }
        if(0 != hexval_SYS_CTRL)
        {
            HWregister.write (AD5560_SYS_CTRL, hexval_SYS_CTRL);
        }
    } // end DPS mode
    else
    {
        if (numSlaves > 0)
        {
            HWregister.setResource(GetAdmin()->Gang()->GetResourceGang(iter.GetResource(),iter.GetIPinML()));  // Selects bus of primary and slave.
        }

        unsigned int hexval_PCL_CONNECT_1 = 0;
        unsigned int hexval_PCL_CONNECT_2 = 0;
        unsigned int hexval_PCL_CONNECT_3 = 0;
        switch (gateStateNew)
        {
            case VI_GATE_ON: /* Gate on */
            {
                hexval_PCL_CONNECT_1 |= PCL_CONNECT_CONNECT | PCL_CONNECT_CONNECT_WE; //Connect (Fet):1
                hexval_PCL_CONNECT_2 |= PCL_CONNECT_ENABLE | PCL_CONNECT_ENABLE_WE; //ENABLE:1
                hexval_PCL_CONNECT_3 |= PCL_CONNECT_CON_SNS | PCL_CONNECT_CON_SNS_WE; //CON_SNS:1
                break;
            }
            case VI_GATE_OFF_LOZ: /* Gate off, low-impedance mode */
            case VI_GATE_OFF_HIZ: /* Gate off, high-impedance mode */
            default: /* incorrect mode select save situation*/
            {
                hexval_PCL_CONNECT_1 |= PCL_CONNECT_CONNECT_WE; //Connect (Fet):0
                hexval_PCL_CONNECT_2 |= PCL_CONNECT_ENABLE_WE; //ENABLE:0
                hexval_PCL_CONNECT_3 |= PCL_CONNECT_CON_SNS_WE; //CON_SNS:0
                break;
            }
        }
        if(0 != hexval_PCL_CONNECT_1)
        {
            HWregister.write (PCL_CONNECT, hexval_PCL_CONNECT_1);
        }
        if(0 != hexval_PCL_CONNECT_2)
        {
            HWregister.write (PCL_CONNECT, hexval_PCL_CONNECT_2);
        }
        if(0 != hexval_PCL_CONNECT_3)
        {
            HWregister.write (PCL_CONNECT, hexval_PCL_CONNECT_3);
        }
    } // end PCL mode
        
    if(!isSeqRecording && !isSim && (settlingTime > 0.0))
    {
        //unreachable for EUT
        LTXC::Core::HWContext::getCurrentThreadHWContext().usDelay() |= HWregister.getTag((int)(settlingTime *1e6)).get();
    }
    return true;
}

VIS72_VI_TRIGGER_STATUS::VIS72_VI_TRIGGER_STATUS (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> ((int)propertyId , usageFlags , maxChannels, UTL::CONNECT_OFF)
{
    AddConstraint(CONNECT_OFF);
    AddConstraint(CONNECT_ON); // remove any which the instrument does not support
}

// write (empty version needed to prevent saving to cache)
void VIS72_VI_TRIGGER_STATUS::Write( const utl_IPinML &pins, const ConnectStateM1D &connectState )
{
}

VIS72_VI_TRIGGER_SYNCREF::VIS72_VI_TRIGGER_SYNCREF (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_STRING_PM1D ((int)propertyId , usageFlags , maxChannels, "")
{
}

typedef utl_IRDataM1DIter<UTL::SV_STRING> utl_IRStringM1DIter;

VIS72_VI_GATE_BACKUP::VIS72_VI_GATE_BACKUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
: UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE> ((int)propertyId, usageFlags, maxChannels, VI_GATE_OFF_LOZ )
{
    AddConstraint( VI_GATE_OFF_LOZ);
    AddConstraint( VI_GATE_OFF_HIZ);
}
