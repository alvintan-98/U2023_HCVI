/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver (Miscellaneous properties)                     *
* 2013-11-28 ADo                                                          *
\*************************************************************************/

#include "vis72_vi_support.h"           // headerfile of the driver
#include "support_lib/include/vis72/vis72_lang.h"
#include "vis72_vi_force.h"
#include "vis72_vi_connect.h"
#include "vis72_vi_config.h"
#include "vis72_vi_comp.h"
#include "vis72_vi_measure.h"
#include "vis72_vi_clamp.h"
#include "vis72_vi_misc.h"
#include "dev/UTL_ModelSupport.h"
#include "cosmlib/autolog/AutoLog.h"

using namespace LTXC;
using namespace VIS72_VI;
using namespace VIS72::VI;
using namespace VIS72::VI::AD5560;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

extern UTL_PROPERTY_MANAGER* propMgr;
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Misc Structured properties

VIS72_VI_RAILSV_SETUP::VIS72_VI_RAILSV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
        : UTL_PROPERTY_STRUCT_PINML((int)propertyId, usageFlags)
{
}

bool VIS72_VI_RAILSV_SETUP::Validate ( const utl_IPinML& /*pins*/, const UTL_GENERIC_STRUCT& /*value*/ ) const
{
        return true;
}

void VIS72_VI_RAILSV_SETUP::Write   ( const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value )
{
    // ignore the input
    UTL_VI_RAILS_SETUP_STRUCT const &val = static_cast<UTL_VI_RAILS_SETUP_STRUCT const &>(value);
    if (val.Task == UTL_AUTO_RAILS_TASK) 
    {
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": EnableAutoRails is not supported for PMVI.";
        UTL_ReportError(
            UTL_ERR_PARAMETER_OUT_OF_RANGE,
            s.str().c_str(),
            *propMgr->GetCurrentPins(),
            NO_SITES,
            UTL_VOID,
            __FILE__,
            __LINE__);
        return;
    }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Misc Individual properties

VIS72_VI_TIMEOUT::VIS72_VI_TIMEOUT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
    : UTL_PROPERTY_FLOAT_S ((int)propertyId, usageFlags, VIS72::VI::MAX_TIMEOUT) 
{
}

void VIS72_VI_TIMEOUT::GetConstraints (double& _min, double& _max) const
{
    _min = 0.0;
    _max = 120.0;
}

VIS72_VI_WAIT::VIS72_VI_WAIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
    : UTL_PROPERTY_BOOL_PM1D((int)propertyId, usageFlags, maxChannels, false ) {}

void VIS72_VI_WAIT::Read (const utl_IPinML& pins, BoolM1D& value) 
{
    //TODO next check and error can be removed when SPR156934 is fixed.
    if (UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) 
    {
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Wait not supported in bus sequences.";
        UTL_ReportError(
            UTL_ERR_GENERIC_CRITICAL ,
            s.str().c_str(),
            *propMgr->GetCurrentPins(),
            NO_SITES,
            UTL_VOID,
            __FILE__,
            __LINE__);
    }
    else
    {
	double const timeout(PrTimeout->GetCache());

	// using the timeout value from the timeout property and convert to uSec
	bool retValue = VIS72_VI_SUPPORT::WaitForReady(pins, VIS72::VI::FLAG_BUSY, timeout * 1.0e6);

	utl_IPinMLIter piter;
	utl_IRWBoolM1DIter viter (value, piter);
	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		*viter = retValue;
	}
}
}

VIS72_VI_WAIT_FOR_CHARGE::VIS72_VI_WAIT_FOR_CHARGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
    : UTL_PROPERTY_BOOL_PM1D((int)propertyId, usageFlags, maxChannels, false ) 
{
}

void VIS72_VI_WAIT_FOR_CHARGE::Read (const utl_IPinML& pins, BoolM1D& value) 
{
    //TODO next check and error can be removed when SPR156934 is fixed.
    if (UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) 
    {
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": WaitForCharge not supported in bus sequences.";
        UTL_ReportError(
            UTL_ERR_GENERIC_CRITICAL ,
            s.str().c_str(),
            *propMgr->GetCurrentPins(),
            NO_SITES,
            UTL_VOID,
            __FILE__,
            __LINE__);
    }
    else
    {
	utl_IPinMLIter piter;
	utl_IRWBoolM1DIter viter (value, piter);
	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		*viter = false;
	}
}
}

VIS72_VI_ALARM_STATUS::VIS72_VI_ALARM_STATUS (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, VIS72_VI_ADMIN* pAdmin) 
    : UTL_PROPERTY_STRUCT_PINML((int)propertyId, usageFlags ),
        m_pAdmin(pAdmin),        //pointer to admin
        PrForceType  (nullptr),
        PrConnectPath(nullptr),
        PrGateState  (nullptr)
{
}

void VIS72_VI_ALARM_STATUS::setProperties(VIS72_VI_FORCE_TYPE* prForceType, 
                                          VIS72_VI_CONNECT_PATH* prConnectPath, 
                                          VIS72_VI_GATE_STATE* prGateState)
{
    PrForceType   = prForceType;
    PrConnectPath = prConnectPath;
    PrGateState   = prGateState;
}

VIS72_VI_ADMIN* VIS72_VI_ALARM_STATUS::GetAdmin()
{
    assert (NULL !=m_pAdmin);
    return m_pAdmin;
}

void VIS72_VI_ALARM_STATUS::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    if (!GetAdmin()->Gang()->CheckSlaves(pins))
    {
        return;
    }

    UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;
    int alarmToClear = st.AlarmsToClear;
    utl_IPinMLIter piter;

    bool dps_alarm = false;
    bool pcl_alarm = false;

    utl_IRWIntM1DIter viter (st.Alarms, piter);
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        *viter = static_cast<int>(VI_ALARM_NONE);
    }
    
    LTXC::Core::Resource rsrc(pins.GetFilteredTesterBusResource()); 
    LTXC::Core::HWContext hwc;
    
    for (LTXC::Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
        // Push resource into the context for access. 
        LTXC::Core::HWContext::ResourcePusher pushit(hwc, *segItr); 
        LTXC::Core::Register &reg(hwc.getRegister()); 
        reg.setResource(*segItr); // Assure HWC references our instrument. 
        LTXC::Core::RegisterBus &regBus((*segItr).getRegisterBus()); 

        // a work around a bug in simulator, check for simMode
        if (!hwc.isSimMode())
        {
            LTXC::Core::HwStatus::ItemPtr dps_alarm_ptr(regBus.getStatusItem("HAWK_DPS_ALARM").get()); 
            dps_alarm |= dps_alarm_ptr->isSet();
            
            LTXC::Core::HwStatus::ItemPtr pcl_alarm_ptr(regBus.getStatusItem("HAWK_PCL_ALARM").get()); 
            pcl_alarm |= pcl_alarm_ptr->isSet();
        }
    }

    LTXC::Core::Resource dpsResources;
    LTXC::Core::Resource pclResources;
    
    VIForceTypeM1D forceTypeM1D(pins.GetNumPins());
    PrForceType->Get(pins, forceTypeM1D);
    utl_IREnumM1DIter forceTypeIter(forceTypeM1D, piter);
    for(piter = pins.Begin(); !piter.End(); ++piter)
    {
        if (VI_FORCE_V  == *forceTypeIter)
        {
            dpsResources |= (*piter).GetTesterBusResourceItem();
        }
        else
        {
            pclResources |= (*piter).GetTesterBusResourceItem();
        }
    }
    
    if((dps_alarm) && (dpsResources.getNumResourceItems()>0) )
    {
        std::map<int,unsigned int> alarms;
        
        // read and clear alarms 
        VIS72_VI_SUPPORT::RegWrite(dpsResources, READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS_CLEAR); // read from register instead of shadow
        VIS72_VI_SUPPORT::ReadDMA(dpsResources, AD5560_ALARM_STATUS_CLEAR, alarms);

        for (piter = pins.Begin(); !piter.End(); ++piter) // update usage map
        {
            int resourceNum = (*piter).GetTesterBusResourceItem().getRsrcNum();
            LTXC::Core::Resource singleResource(LTXC::Core::ResourceManager::Reference().getResourceId(resourceNum));
            if(dpsResources.isInclusive(singleResource))
            {
                unsigned int pin_status = alarms[resourceNum];

                // Current clamp alarm, dont know the side
                if(0x0 == (pin_status & AD5560_ALARM_STATUS_CLEAR_LCLALM))
                {
                    st.Alarms[(*piter).GetSite()][(*piter).GetPinIndex()] |= static_cast<int>(VI_ALARM_CLAMP);
                }

                // Temperature alarm, will case GateOff
                if(0x0 == (pin_status & AD5560_ALARM_STATUS_CLEAR_LTMPALM))
                {
                    st.Alarms[(*piter).GetSite()][(*piter).GetPinIndex()] |= static_cast<int>(VI_ALARM_TEMP);
                    st.Alarms[(*piter).GetSite()][(*piter).GetPinIndex()] |= static_cast<int>(VI_ALARM_GATE);
                }
            }
        }
    }
    
    if((pcl_alarm) && (pclResources.getNumResourceItems()>0) )
    {
        std::map<int,unsigned int> alarms;
        
        VIS72_VI_SUPPORT::ReadDMA(pclResources, PCL_STATUS, alarms);
        
        for (piter = pins.Begin(); !piter.End(); ++piter) // update usage map
        {
            int resourceNum = (*piter).GetTesterBusResourceItem().getRsrcNum();
            LTXC::Core::Resource singleResource(LTXC::Core::ResourceManager::Reference().getResourceId(resourceNum));
            if(pclResources.isInclusive(singleResource))
            {
                unsigned int pin_status = alarms[resourceNum];

                // Voltage protection or Temperature alarm, will cause GateOff
                if(PCL_STATUS_ALM == (pin_status & PCL_STATUS_ALM))
                {
                    st.Alarms[(*piter).GetSite()][(*piter).GetPinIndex()] |= static_cast<int>(VI_ALARM_GATE);
                    PrConnectPath->SetCache(piter->GetInstance(), VI_DISCONNECTED);
                    PrGateState->SetCache(piter->GetInstance(), VI_GATE_OFF_HIZ);         
                }

                // Temperature alarms
                if((PCL_STATUS_TSD_HI_LEV == (pin_status & PCL_STATUS_TSD_HI_LEV)) || (PCL_STATUS_TSD_LO_LEV == (pin_status & PCL_STATUS_TSD_LO_LEV)))
                {
                    st.Alarms[(*piter).GetSite()][(*piter).GetPinIndex()] |= static_cast<int>(VI_ALARM_TEMP);
                }

                // Overvoltage protection
                if(PCL_STATUS_PCL_OVLD == (pin_status & PCL_STATUS_PCL_OVLD))
                {
                    st.Alarms[(*piter).GetSite()][(*piter).GetPinIndex()] |= static_cast<int>(VI_ALARM_CLAMP);
                }
            }

            // write to clear bits (extend to its slaves too)
            LTXC::Core::Resource rsrcWithSlaves = GetAdmin()->Gang()->GetResourceGang(pclResources, pins);
            VIS72_VI_SUPPORT::RegWrite(rsrcWithSlaves, PCL_STATUS, 
                    PCL_STATUS_ALM      | PCL_STATUS_ALM_WE     |
                    PCL_STATUS_PCL_OVLD   | PCL_STATUS_PCL_OVLD_WE  |
                    PCL_STATUS_TSD_HI   | PCL_STATUS_TSD_HI_WE  |
                    PCL_STATUS_TSD_LO   | PCL_STATUS_TSD_LO_WE);
        }
    }
}

VIS72_VI_VRAIL_MAX::VIS72_VI_VRAIL_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
    : UTL_PROPERTY_FLOAT_PM1D ((int)propertyId, usageFlags, maxChannels, VIS72::VI::MAX_V_FV) 
{
}

VIS72_VI_VRAIL_MIN::VIS72_VI_VRAIL_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
    : UTL_PROPERTY_FLOAT_PM1D ((int)propertyId, usageFlags, maxChannels, VIS72::VI::MIN_V_FV) 
{
}

VIS72_VI_INITIALIZE::VIS72_VI_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin ) 
    : UTL_PROPERTY_INT_PINML((int)propertyId, usageFlags ),
        m_pAdmin(pAdmin),        //pointer to admin
        VIS72_VIDriver       (nullptr),
        PrNumSlaves          (nullptr),
        PrForceMode          (nullptr),
        PrConnectSetup       (nullptr),
        PrGateState          (nullptr),
        PrTriggerConnect     (nullptr),
        PrModelForceType     (nullptr),
        PrModelMeasureIRange (nullptr),
        PrLSConnectMode      (nullptr),
        PrConfigMode         (nullptr),
        PrRailMax            (nullptr),
        PrRailMin            (nullptr),
        PrSwitchMode         (nullptr),
        PrCompensationVType  (nullptr),
        PrCompensationVCLoad (nullptr),
        PrMeasureFilterType  (nullptr),
        PrInvalidMeasureValue(nullptr),
        PrVForce             (nullptr),
        PrVForceRange        (nullptr),
        PrForceType          (nullptr),
        PrMeasureIRange      (nullptr),
        PrIForce             (nullptr),
        PrIForceRange        (nullptr),
        PrMeasureConfig      (nullptr),
        PrIClampMin          (nullptr),
        PrIClampMax          (nullptr),
        PrMeasureSamples     (nullptr),
        PrMeasureAvgCount    (nullptr),
        PrMeasureDelay       (nullptr),
        PrVIAccuracy         (nullptr),
        PrMeasureType        (nullptr),
        PrMeasureVRange      (nullptr),
        PrMeasureVRangePVM   (nullptr),
        PrMeasureVRangeADC   (nullptr),
        PrVis72TmuMeasureMode(nullptr)
{
}

void VIS72_VI_INITIALIZE::setProperties(UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE>* prVis72TmuMeasureMode)
{
    PrVis72TmuMeasureMode = prVis72TmuMeasureMode;
}

void VIS72_VI_INITIALIZE::setProperties(UTL_DRIVER*                         vis72_VIDriver,
                                        VIS72_VI_PR_NUM_SLAVES*             prNumSlaves,
                                        VIS72_VI_PR_FORCE_MODE*             prForceMode,
                                        VIS72_VI_CONNECT_SETUP*             prConnectSetup,
                                        VIS72_VI_GATE_STATE*                prGateState,
                                        VIS72_VI_TRIGGER_CONNECT*           prTriggerConnect,
                                        VIS72_VI_MODEL_FORCE_TYPE*          prModelForceType,
                                        VIS72_VI_MODEL_MEASI_RANGE*         prModelMeasureIRange,
                                        VIS72_VI_LS_CONNECT_MODE*           prLSConnectMode,
                                        VIS72_VI_CONFIG_MODE*               prConfigMode,
                                        VIS72_VI_VRAIL_MAX*                 prRailMax,
                                        VIS72_VI_VRAIL_MIN*                 prRailMin,
                                        VIS72_VI_SWITCH_MODE*               prSwitchMode,
                                        VIS72_VI_COMPENSATIONV_TYPE*        prCompensationVType,
                                        VIS72_VI_COMPENSATIONV_CLOAD*       prCompensationVCLoad,
                                        VIS72_VI_MEASURE_FILTER_TYPE*       prMeasureFilterType,
                                        VIS72_VI_INVALID_MEASURE_VALUE*     prInvalidMeasureValue,
                                        VIS72_VI_VFORCE*                    prVForce,
                                        VIS72_VI_VFORCE_RANGE*              prVForceRange,
                                        VIS72_VI_FORCE_TYPE*                prForceType,
                                        VIS72_VI_MEASURE_IRANGE*            prMeasureIRange,
                                        VIS72_VI_IFORCE*                    prIForce,
                                        VIS72_VI_IFORCE_RANGE*              prIForceRange,
                                        VIS72_VI_MEASURE_CONFIG*            prMeasureConfig,
                                        VIS72_VI_ICLAMP_MIN*                prIClampMin,
                                        VIS72_VI_ICLAMP_MAX*                prIClampMax,
                                        VIS72_VI_MEASURE_SAMPLES*           prMeasureSamples,
                                        VIS72_VI_MEASURE_SAMPLES_AVGCOUNT*  prMeasureAvgCount,
                                        VIS72_VI_MEASURE_DELAY*             prMeasureDelay,
                                        VIS72_VI_ACCURACY*                  prVIAccuracy,
                                        VIS72_VI_MEASURE_TYPE*              prMeasureType,
                                        VIS72_VI_MEASURE_VRANGE*            prMeasureVRange,
                                        VIS72_VI_MEASURE_VRANGE_PVM*        prMeasureVRangePVM,
                                        VIS72_VI_MEASURE_VRANGE_ADC*        prMeasureVRangeADC)
{
    VIS72_VIDriver        = vis72_VIDriver;
    PrNumSlaves           = prNumSlaves;
    PrForceMode           = prForceMode;
    PrConnectSetup        = prConnectSetup;    
    PrGateState           = prGateState;
    PrTriggerConnect      = prTriggerConnect;        
    PrModelForceType      = prModelForceType;    
    PrModelMeasureIRange  = prModelMeasureIRange;            
    PrLSConnectMode       = prLSConnectMode;    
    PrConfigMode          = prConfigMode;    
    PrRailMax             = prRailMax;
    PrRailMin             = prRailMin;
    PrSwitchMode          = prSwitchMode;
    PrCompensationVType   = prCompensationVType;       
    PrCompensationVCLoad  = prCompensationVCLoad;            
    PrMeasureFilterType   = prMeasureFilterType;      
    PrInvalidMeasureValue = prInvalidMeasureValue;            
    PrVForce              = prVForce;
    PrVForceRange         = prVForceRange;    
    PrForceType           = prForceType;
    PrMeasureIRange       = prMeasureIRange;    
    PrIForce              = prIForce;
    PrIForceRange         = prIForceRange;  
    PrMeasureConfig       = prMeasureConfig;    
    PrIClampMin           = prIClampMin;
    PrIClampMax           = prIClampMax;
    PrMeasureSamples      = prMeasureSamples;       
    PrMeasureAvgCount     = prMeasureAvgCount;        
    PrMeasureDelay        = prMeasureDelay;    
    PrVIAccuracy          = prVIAccuracy;   
    PrMeasureType         = prMeasureType;  
    PrMeasureVRange       = prMeasureVRange; 
    PrMeasureVRangePVM    = prMeasureVRangePVM;        
    PrMeasureVRangeADC    = prMeasureVRangeADC;     
}

VIS72_VI_ADMIN* VIS72_VI_INITIALIZE::GetAdmin()
{
    assert (NULL !=m_pAdmin);
    return m_pAdmin;
}

void VIS72_VI_INITIALIZE::Write (const utl_IPinML& pins, const int& value)
{
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("VIS72_VI_INITIALIZE::Write"));
    if (value == -10) {
        for (int i = 0; i < VIS72_VIDriver->GetPropertiesNum(); ++i)
        {
            if (VIS72_VIDriver->GetProperty(i))
            {
                VIS72_VIDriver->GetProperty(i)->InitializeCache();
            }
        }
        //Init all driver timeouts
        propMgr->WriteProperty(VI_PR_TIMEOUT, FloatS(1));

        //Reset internal properties
        PrNumSlaves->InitializeCache();
        PrForceMode->InitializeCache();
        
        // init the hardware based on the property cache init values
        //Initialize Hardware
	LTXC::Core::Resource rsrc = VIS72_VI_SUPPORT::GetAllResources();
        VIS72_VI_SUPPORT::HwInitialize(rsrc);
        return;
    }

    if (!GetAdmin()->Gang()->CheckSlaves(pins))
    {
        return;
    }
    // Cache only updates
    // Gate will be set in LOZ mode, automatically done by disconnect property (if gate was VI_GATE_ON).
    VIConnectPathM1D pathM1D   (pins.GetNumPins(), VI_DISCONNECTED);
    VIConnectModeM1D modeM1D (pins.GetNumPins(), VI_MODE_LOCAL);
    PrConnectSetup->Write(pins, UTL_VI_CONNECT_STRUCT (UTL_VI_DISCONNECT_TASK, pathM1D, modeM1D, UTL_VOID));
    // To be sure: set gate to LOZ
    VIGateStateM1D gateStateM1D(pins.GetNumPins(), VI_GATE_OFF_LOZ);
    PrGateState->Write(pins, gateStateM1D);

    PrTriggerConnect->Write(pins, UTL_VI_TRIGGER_CONNECT_STRUCT (UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK, VI_TRIGGER_START));
    PrTriggerConnect->Write(pins, UTL_VI_TRIGGER_CONNECT_STRUCT (UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK, VI_TRIGGER_STEP));
    PrTriggerConnect->Write(pins, UTL_VI_TRIGGER_CONNECT_STRUCT (UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK, VI_TRIGGER_START));
    PrTriggerConnect->Write(pins, UTL_VI_TRIGGER_CONNECT_STRUCT (UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK, VI_TRIGGER_STEP));
    
    // Set config independent
    // This is disabled since we agreed to leave it in continuous mode
    // when this is enabled, make sure the EUT and HUT get updated as well.
    // PrConfigSetup->WriteIndependent(pins);

    for(utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance        = (*piter).GetInstance();
        int numSlaves       = PrNumSlaves->GetCache(instance);
        int numPclSlaves    = VIS72_VI_SUPPORT::GetPclGangMultiplier(numSlaves+1);
        int modelFType      = PrModelForceType->GetCache(instance);
        double modelIRange  = PrModelMeasureIRange->GetCache(instance);
        
        PrLSConnectMode->SetCache(instance, PrLSConnectMode->GetInitValue());   // ConnectDZ
        
        PrConfigMode->SetCache(instance, PrConfigMode->GetInitValue());         // ConfigMode
        PrRailMax->SetCache(instance, PrRailMax->GetInitValue());               // RailVmax
        PrRailMin->SetCache(instance, PrRailMin->GetInitValue());               // RailVmin
        PrSwitchMode->SetCache(instance, PrSwitchMode->GetInitValue());         // SwitchMode
        
        PrCompensationVType->SetCache(instance, PrCompensationVType->GetInitValue());       // CompensationVType
        PrCompensationVCLoad->SetCache(instance, PrCompensationVCLoad->GetInitValue());     // CompensationVCload
        
        PrMeasureFilterType->SetCache(instance, PrMeasureFilterType->GetInitValue());       // MeasureFilterType
        PrInvalidMeasureValue->SetCache(instance, PrInvalidMeasureValue->GetInitValue());   // InvalidMeasureValue

        PrVForce->SetCache(instance, PrVForce->GetInitValue());                 // VForce value 0V
        PrVForceRange->SetCache(instance, PrVForceRange->GetInitValue());       // VForce range 20V

        PrForceType->SetCache(instance, modelFType);                            // restore model force type
        
        if(VI_FORCE_V == modelFType)
        {
            PrForceMode->SetCache(instance, PrForceMode->GetInitValue());       // Force mode FV2 (20V/25mA)
            PrMeasureIRange->SetCache(instance, 
                (numSlaves+1) * PrMeasureIRange->GetInitValue());               // MI range N*25mA
            //numPclSlaves includes the master!
            PrIForce->SetCache(instance, 
                (numPclSlaves) * PrIForce->GetInitValue());                     // PCL FI N*10mA
            PrIForceRange->SetCache(instance, 
                (numPclSlaves) * PrIForceRange->GetInitValue());                // PCL FI range N*200mA
            PrMeasureConfig->SetCache(instance, PrMeasureConfig->GetInitValue());   // MeasureType DPS MI
        }
        else
        {
            if( 0.0 > modelIRange )
            {
                //numPclSlaves includes the master!
                PrForceMode->SetCache(instance, VIS72_VI_FI1);                  // FI1 -200mA
                PrMeasureIRange->SetCache(instance, 
                    (numPclSlaves) * MIN_I_FI1);                                // MI range * N
                PrIForce->SetCache(instance, 
                        (numPclSlaves) * MAX_I_FI1);                            // PCL FI N*-10mA
                PrIForceRange->SetCache(instance, 
                        (numPclSlaves) * MIN_I_FI1);                            // PCL FI range N*-200mA
            }
            else
            {
                //numPclSlaves includes the master!
                PrForceMode->SetCache(instance, VIS72_VI_FI2);                  // FI2 +200mA
                PrMeasureIRange->SetCache(instance, 
                    (numPclSlaves) * MAX_I_FI2);                                // MI range * N
                PrIForce->SetCache(instance, 
                        (numPclSlaves) * PrIForce->GetInitValue());             // PCL FI N*10mA
                PrIForceRange->SetCache(instance, 
                        (numPclSlaves) * PrIForceRange->GetInitValue());        // PCL FI range N*200mA
            }
            PrMeasureConfig->SetCache(instance, VIS72_VI_MEASURE_CONF_PCL_MI);  // MeasureType PCL MI
        }
        PrIClampMin->SetCache(instance, 
                (numSlaves+1) * PrIClampMin->GetInitValue());                   // IClamp min N*-25mA
        PrIClampMax->SetCache(instance, 
                (numSlaves+1) * PrIClampMax->GetInitValue());                   // IClamp max N*+25mA
        
        PrMeasureSamples->SetCache(instance, PrMeasureSamples->GetInitValue()); // MeasureSamples 1
        PrMeasureAvgCount->SetCache(instance, PrMeasureAvgCount->GetInitValue()); // MeasureAvgCount min
        PrMeasureDelay->SetCache(instance, PrMeasureDelay->GetInitValue());     // MeasureDelay min
        PrVIAccuracy->SetCache(instance, PrVIAccuracy->GetInitValue());         // Accuracy High
        
        PrMeasureConfig->SetCache(instance, PrMeasureConfig->GetInitValue());   // MeasureType DPS MI
        PrMeasureType->SetCache(instance, PrMeasureType->GetInitValue());       // MeasureType MI
        
        PrMeasureVRange->SetCacheLocal(instance, PrMeasureVRange->GetInitValue());   // DPS MV range 20V
        // open up the mv pvm range
        PrMeasureVRangePVM->SetCache(instance, PrMeasureVRange->GetInitValue());
        // open up the mv dps adc range
        PrMeasureVRangeADC->SetCache(instance, PrMeasureVRange->GetInitValue());
    }
    
    // resources to write including slaves
    LTXC::Core::Resource resources_with_slaves(GetAdmin()->Gang()->GetResourceGang(pins.GetFilteredTesterBusResource(), pins));
    // resources with masters only
    LTXC::Core::Resource resources(pins.GetFilteredTesterBusResource()); 
    
    // Get the hardware context:
    LTXC::Core::HWContext hwc;
    
    // write registers to masters and slaves
    for(LTXC::Core::SegmentRsrcIter segItr(resources_with_slaves); !segItr.atEnd(); ++segItr)
    {
        // Push resource into the context for access. 
        LTXC::Core::HWContext::ResourcePusher pushit(hwc, *segItr); 
        LTXC::Core::Register &HWregister(hwc.getRegister()); 
        HWregister.setResource(*segItr); // Assure HWC references our instrument. 
        
        unsigned int regValDpsReg1= AD5560_DPS_REG1_I_25MA;

        // Force the TMU comparator to current to ensure a clean range change
        HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_CMP_I | AD5560_DPS_REG1_CMP_WE );
        // Set the 20V/25mA range
        HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | regValDpsReg1);
        
        // set MEASOUT in x0.2/x20 for measure MI
        HWregister.write(AD5560_SYS_CTRL,
                                AD5560::AD5560_SYS_CTRL_GAIN_2 | 
                                AD5560_SYS_CTRL_GAIN_WE);

        // Set AD5560 in MI mode
        HWregister.write(AD5560_DPS_REG1,
                                AD5560::AD5560_DPS_REG1_ME_ENABLE |  // enable MEASOUT
                                AD5560::AD5560_DPS_REG1_ME_I_SENSE | // using ISense
                                AD5560_DPS_REG1_ME_WE);

        // Set AD5560 single channel not connected
        HWregister.write(AD5560_DPS_REG2,
                                AD5560_DPS_REG2_GPO_WE |
                                AD5560::AD5560_DPS_REG2_SLAVE_MASTER_EXT | 
                                AD5560_DPS_REG2_SLAVE_WE | 
                                AD5560_DPS_REG2_INT10K |
                                AD5560_DPS_REG2_INT10K_WE );
    }

    // write registers to masters only
    for(LTXC::Core::SegmentRsrcIter segItr(resources); !segItr.atEnd(); ++segItr)
    {
        // Push resource into the context for access. 
        LTXC::Core::HWContext::ResourcePusher pushit(hwc, *segItr); 
        LTXC::Core::Register &HWregister(hwc.getRegister()); 
        HWregister.setResource(*segItr); // Assure HWC references our instrument. 
        
        unsigned int dacValue_dps = VIS72_VI_SUPPORT::FORCEV2HEX(0.0);          // 0V
        unsigned int iClampMinRegVal;
        unsigned int iClampMaxRegVal;
        
        // calculate clamp for the master only +/-25mA
        VIS72_VI_SUPPORT::CalculateClamps(MIN_I_FV2, MAX_I_FV2, 0, VIS72_VI_FV2, iClampMinRegVal, iClampMaxRegVal);
            
        // Set IClamp Neg
        HWregister.write (AD5560_CLL_DAC_X1, iClampMinRegVal);
        // Set IClamp Pos
        HWregister.write (AD5560_CLH_DAC_X1, iClampMaxRegVal);
        // Set ForceV 0V
        HWregister.write (AD5560_FIN_DAC_X1, dacValue_dps);
        
        // reset GATE_EVENT_CONFIG 
        HWregister.write(GATE_EVENT_CONFIG, 1 << GATE_EVENT_CONFIG_M_CNT_OFFSET | GATE_EVENT_CONFIG_M_CNT_WE | GATE_EVENT_CONFIG_EVNT_EN_WE);
        // reset gate timer
        HWregister.write(START_MEASUREMENT, START_MEASUREMENT_GATE_EN_WE);
        
        // Set PVM in 20V range
        HWregister.write(PVM_SETTLING_DELAY, PVM_SETTLING_DELAY_RANGE | PVM_SETTLING_DELAY_RANGE_WE);
    }
    
    //Update the compensation settings as well so they match the 20V/25mA
    //Because this can differ per pin/resource, do a resource loop
    for(LTXC::Core::RsrcItemIter resItr(resources); !resItr.atEnd(); ++resItr)
    {
        VIS72_VI_SUPPORT::COMP_REG_CONTENT_STRUCT regs;
        int instance = VIS72_VI_SUPPORT::GetInstanceFromRsrcIter(resItr);
        int numSlaves       = PrNumSlaves->GetCache(instance);
        int tmu_mmode       = PrVis72TmuMeasureMode->GetCache(instance);
        
        VIS72_VI_SUPPORT::DetermineCompRegisterSettings (VIS72_VI_FV2, numSlaves, VI_COMP_MIN_OVERSHOOT, DEFAULT_CLOAD, regs);
        
        // Push resource into the context for access. 
        LTXC::Core::HWContext::ResourcePusher pushit(hwc, *resItr); 
        LTXC::Core::Register &HWregister(hwc.getRegister()); 
        HWregister.setResource(*resItr); // Assure HWC references our instrument. 
        
        if(TMU_MEASURE_VOLTAGE == tmu_mmode)
        {   // restore the TMU measure mode if needed
            HWregister.write (AD5560_DPS_REG1, AD5560_DPS_REG1_CMP_V | AD5560_DPS_REG1_CMP_WE );
        }
        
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
        
        if(PrIForceRange->GetCache(instance) >= 0.0)
        {
            // Set the pcl FV open voltage level
            HWregister.write (PCL_SET_LEVEL, VIS72_VI_SUPPORT::PCLLEV2HEX(+VIS72::VI::PCL_SET_LEVEL_DFLT));
            // Set the pcl FI level
            HWregister.write (PCL_SET_CURRENT, VIS72_VI_SUPPORT::FORCEI2HEX(MIN_I_FI2));
        }
        else
        {
            // Set the pcl FV open voltage level
            HWregister.write (PCL_SET_LEVEL, VIS72_VI_SUPPORT::PCLLEV2HEX(-VIS72::VI::PCL_SET_LEVEL_DFLT));
            // Set the pcl FI level
            HWregister.write (PCL_SET_CURRENT, VIS72_VI_SUPPORT::FORCEI2HEX(MAX_I_FI1));
        }
    }
}

VIS72_VI_DUTY_CYCLE_CREDIT::VIS72_VI_DUTY_CYCLE_CREDIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
    : UTL_PROPERTY_FLOAT_PM1D((int)propertyId, usageFlags, maxChannels, 1.0 ) 
{
}

void VIS72_VI_DUTY_CYCLE_CREDIT::Read (const utl_IPinML& pins, FloatM1D& value) 
{
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        *viter = 1.0;
    }
}

// If the instrument supports two accuracy modes this property is used to switch between them.
VIS72_VI_ACCURACY::VIS72_VI_ACCURACY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
    : UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>((int)propertyId, usageFlags, maxChannels, VI_ACCURACY_HIGH) 
{
    AddConstraint( VI_ACCURACY_HIGH );  // High accuracy Mode (pvm)
    AddConstraint( VI_ACCURACY_LOW );   // Low accuracy Mode (dps)
} 

void VIS72_VI_ACCURACY::SetCache(const utl_IPinML& pins, const EnumM1D<UTL::VI_ACCURACY_MODE>& value)
{
    // make sure our own cache is updated properly
    UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>::SetCache(pins, value);
    
    // check is we need to update the MV range
    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter valItr(value, pinItr);
    for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
    {
        int instance = pinItr->GetInstance();
        if(VI_ACCURACY_HIGH == *valItr)
        {
            PrMeasureVRange->SetCacheLocal(
                    instance, 
                    PrMeasureVRangePVM->GetCache(instance));
        }
        else
        {
            PrMeasureVRange->SetCacheLocal(
                    instance, 
                    PrMeasureVRangeADC->GetCache(instance));            
        }
    }
}

void VIS72_VI_ACCURACY::SetCache(int instance, const UTL::VI_ACCURACY_MODE value)
{
    // make sure our own cache is updated properly
    UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>::SetCache(instance, value);
    
    // Update the Voltage range accordingly
    if(VI_ACCURACY_HIGH == value)
    {
        PrMeasureVRange->SetCacheLocal(
                instance, 
                PrMeasureVRangePVM->GetCache(instance));
    }
    else
    {
        PrMeasureVRange->SetCacheLocal(
                instance, 
                PrMeasureVRangeADC->GetCache(instance));            
    }
}

VIS72_VI_TMU_MEASURE_MODE::VIS72_VI_TMU_MEASURE_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_INT_PM1D (propertyId , usageFlags, maxChannels, (int)VIS72::TMU_LB::MEASURE_MODE_DFLT)
{
}

