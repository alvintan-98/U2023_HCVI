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

#include "PHX_VIS72.h"
#include "vis72_tmu_lb_hwreader.h"
#include "vis72_tmu_lb_pr_start.h"
#include "vis72_tmu_lb_pr_samples.h"
#include "vis72_tmu_lb_pr_measure_setup.h"
#include "vis72_tmu_lb_pr_trigger.h"
#include "vis72_tmu_lb_pr_measure.h"
#include "vis72_tmu_lb_pr_misc.h"

namespace VIS72_TMU_LB
{
    extern UTL_PROPERTY_MANAGER* ThePropertyManager;
}

using namespace VIS72_TMU_LB;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

namespace
{
    unsigned int GetHardwareEvents(TMU_MEASURE_TYPE mtype, unsigned int sampels, unsigned int eventdelay)
    {
        switch(mtype)
        {
            case TMU_MEASURE_FREQUENCY:
            case TMU_MEASURE_PERIOD:
                // Frequency and period results always need 2 events
                // Last event of the previous result is the first event of the next result
                // Time between these samples determines the Frequency/period
                // Event delay is ignored
                return (1 + sampels);

            case TMU_MEASURE_DIGITIZED:
                // Digitize
                // Event delay is ignored
                return (2 * sampels);

            case TMU_MEASURE_DUTY_CYCLE:
                // Duty cycle needs 3 events per result
                // the last event of the previous result is 
                // the first sample of the next result
                return (1 + (2 * sampels) + (2 * eventdelay));

            case TMU_MEASURE_RISE_TIME:
            case TMU_MEASURE_FALL_TIME:
            case TMU_MEASURE_PULSE_WIDTH:
                // Each of these modes need 2 samples per result
                return ((2 * sampels) + (2 * eventdelay));

            case TMU_MEASURE_DELAY:
                // delay measurements are single event based
                return (sampels + eventdelay);

            default:
                // default ignore event delay
                return sampels;
        }
    }
}

VIS72_TMU_PR_START::VIS72_TMU_PR_START ( TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_INT_PINML(propertyId, usageFlags), PrVis72TmuHardwareSamples(nullptr), PrVis72TmuHardwareTSUMode(nullptr), PrVis72TmuHardwareRecMode(nullptr), PrVis72TmuMeasureType(nullptr),
        PrVis72TmuMeasureDelayRefPgid(nullptr), PrVis72TmuSyncRefLineInternal(nullptr), PrVis72TmuTriggerType(nullptr), PrVis72TmuMeasureMode(nullptr), PrVis72TmuSamples(nullptr),
        PrVis72TmuTriggerEventDelay(nullptr), PrVis72ViForceType(nullptr), PrVis72ViConnectPath(nullptr), PrVis72ViConnectMode(nullptr), PrVis72ViGateState(nullptr)
{
}

void VIS72_TMU_PR_START::setProperties(UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>* prVis72ViForceType, UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>* prVis72ViConnectPath,
                   UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>* prVis72ViConnectMode, UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>* prVis72ViGateState)
{
    PrVis72ViForceType = prVis72ViForceType;
    PrVis72ViConnectPath = prVis72ViConnectPath;
    PrVis72ViConnectMode = prVis72ViConnectMode;
    PrVis72ViGateState = prVis72ViGateState;
}

void VIS72_TMU_PR_START::setPropertiesAndCriteria(VIS72_TMU_PR_HARDWARE_SAMPLES* prVis72TmuHardwareSamples, VIS72_TMU_PR_HARDWARE_TSU_LB_MODE* prVis72TmuHardwareTSUMode,
                                VIS72_TMU_PR_HARDWARE_REC_MODE* prVis72TmuHardwareRecMode, VIS72_TMU_PR_MEASURE_TYPE* prVis72TmuMeasureType, 
                                VIS72_TMU_PR_MEASUREDELAY_REF_PGID* prVis72TmuMeasureDelayRefPgid, VIS72_TMU_PR_SYNCREF_LINE_INTRNL* prVis72TmuSyncRefLineInternal,
                                VIS72_TMU_PR_TRIGGER_TYPE* prVis72TmuTriggerType, VIS72_TMU_PR_MEASURE_MODE* prVis72TmuMeasureMode, 
                                VIS72_TMU_PR_SAMPLES* prVis72TmuSamples, VIS72_TMU_PR_TRIGGER_EVENT_DELAY* prVis72TmuTriggerEventDelay)
{
    PrVis72TmuHardwareSamples = prVis72TmuHardwareSamples;
    PrVis72TmuHardwareTSUMode = prVis72TmuHardwareTSUMode;
    PrVis72TmuHardwareRecMode = prVis72TmuHardwareRecMode;
    PrVis72TmuMeasureType = prVis72TmuMeasureType;
    PrVis72TmuMeasureDelayRefPgid = prVis72TmuMeasureDelayRefPgid;
    PrVis72TmuSyncRefLineInternal = prVis72TmuSyncRefLineInternal;
    PrVis72TmuTriggerType = prVis72TmuTriggerType;
    PrVis72TmuMeasureMode = prVis72TmuMeasureMode;
    PrVis72TmuSamples = prVis72TmuSamples;
    PrVis72TmuTriggerEventDelay = prVis72TmuTriggerEventDelay;

    SetupCriteria();
}

void VIS72_TMU_PR_START::SetupCriteria()
{
    // criteria for writing the required hardware samples
    // do this for all measure types except the frequency counter
    m_Criteria_HWSetup.AddInt(CRITERIA_ID_HWS_MEASURE_TYPE,UTL_CRITERION_MISMATCH,PrVis72TmuMeasureType, TMU_MEASURE_FREQUENCY_COUNTER);
    m_Criteria_HWSetup.AddUnsigned(CRITERIA_ID_HWS_SAMPLES,UTL_CRITERION_SCALAR,PrVis72TmuHardwareSamples);
    m_Criteria_HWSetup.AddUnsigned(CRITERIA_ID_HWS_TSUMODE,UTL_CRITERION_SCALAR,PrVis72TmuHardwareTSUMode);
    m_Criteria_HWSetup.AddUnsigned(CRITERIA_ID_HWS_RECMODE,UTL_CRITERION_SCALAR,PrVis72TmuHardwareRecMode);
    
}

void VIS72_TMU_PR_START::Write (const utl_IPinML& in_pins, const int& /*value*/)
{
    LTXC::Core::Resource rsrc_TSU;
    LTXC::Core::Resource rsrc_TMU;
    utl_IPinMLIter piter;
    LTXC::Core::HWContext hwc;
    
    // [04..02] TSU EN
    // [10..05] TSU RSRC_NUM
    // [12..11] TSU RSRC_TYPE
    // [20..18] TMU EN
    // [26..21] TMU RSRC_NUM
    // [28..27] TMU RSRC_TYPE
    // store how the event selection is setup
    std::map<int, unsigned int> map_settings;       // need to use a map to support multiple instruments (non threaded)
    std::map<int, unsigned int>::iterator it_map_settings;
    
    PinML dmRefPins;
    for(piter = in_pins.Begin(); !piter.End(); piter++)
    {
        int instance = (*piter).GetInstance();
        if(TMU_MEASURE_DELAY == PrVis72TmuMeasureType->GetCache(instance))
        {
            int pgid = PrVis72TmuMeasureDelayRefPgid->GetCache(instance);
            utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, piter->GetSite());
            if(srec.Valid())
            {
                dmRefPins += srec.GetPinName();
            }
        }
    }
    
    for(int ilist = 0; ilist < 2; ++ilist)
    {
        utl_IPinML pins;
        switch(ilist)
        {
            case 0: // first pas of the user provide selection
                pins = in_pins;
                break;
            case 1: // second pass of for any Delay Measurement refPins
                pins = UTL_GetInternalPinML(dmRefPins);
                if(0 == pins.GetNumPins())
                {
                    continue;
                }
                break;
            default:
                continue;
        }
        
        // Stop everything that is currently running on the FPGA's we are working on (including other channels)
        // If we dont do this, then new starts are now accepted by the firmware and the memory pointer is not reset to 0
        // stop the TSU counter
        HardwareReader::RegWrite(pins, 
                TSU_LB_CSR, 
                0x0 << TSU_LB_CSR_EN        |
                TSU_LB_CSR_EN_WE            );
        // set samples to 0
        HardwareReader::RegWrite(pins, 
                TSU_LB_REQ_SMPL, 0x0);

        // stop the FSU counter
        HardwareReader::RegWrite(pins, 
                TMU_LB_FREQ_CSR, 
                0x0 << TMU_LB_FREQ_CSR_EN   |
                TMU_LB_FREQ_CSR_EN_WE       );
        // disable for capture
        HardwareReader::RegWrite(pins,
                TMU_LB_GATE_DLY, 
                0x0 << TMU_LB_GATE_DLY_EN_OFFSET    |
                TMU_LB_GATE_DLY_EN_WE               );
        
        // store the samples
        UnsignedM1D hwsamples(pins.GetNumPins());

        // check and store tsu and tmu settings per segbus
        utl_IRWUnsignedM1DIter hws_iter(hwsamples, piter);
        for(piter = pins.Begin(); !piter.End(); piter++)
        {
            int instance = (*piter).GetInstance();
            int slotnr = (*piter).GetBoardSlot();
            int segnr = (*piter).GetBoardChannel() / 40;
            int map_key = (slotnr * 10) + segnr;

            int refline = PrVis72TmuSyncRefLineInternal->GetCache(instance);
            int ttype = PrVis72TmuTriggerType->GetCache(instance);
            int mmode = PrVis72TmuMeasureMode->GetCache(instance);
            
            // get direct from vi property cache
            int vi_ftype    = PrVis72ViForceType->GetCache(instance);
            int vi_conpath  = PrVis72ViConnectPath->GetCache(instance);
            int vi_conmode  = PrVis72ViConnectMode->GetCache(instance);
            int vi_gate     = PrVis72ViGateState->GetCache(instance);
                        
            TMU_MEASURE_TYPE mtype = PrVis72TmuMeasureType->GetCache(instance);
            
            unsigned int samples = PrVis72TmuSamples->GetCache(instance);
            unsigned int eventdelay = PrVis72TmuTriggerEventDelay->GetCache(instance);

            (*hws_iter) = GetHardwareEvents(mtype, samples, eventdelay);
            
            if(TMU_MEASURE_CURRENT == mmode)
            {
                if(VI_FORCE_V == vi_ftype)
                {
                    if((VI_TO_DUT != vi_conpath) && (VI_TO_ABUS != vi_conpath))
                    {
                        // Error, cannot do TMU current measurements while not connected
                        std::stringstream s;
                        s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Cannot start a TMU Current measurement while the VI pin is not connected.";
                        UTL_ReportError(
                            UTL_ERR_INVALID_CONTEXT,
                            s.str().c_str(),
                            *ThePropertyManager->GetCurrentPins(),
                            NO_SITES,
                            VIConnectPathS(vi_conpath),
                            __FILE__,
                            __LINE__);
                    }
                    else
                    {
                        if((VI_MODE_LOCAL != vi_conmode) && (VI_MODE_REMOTE != vi_conmode))
                        {
                            // Error, cannot do TMU current measurements while not connected
                            std::stringstream s;
                            s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Cannot start a TMU Current measurement while the VI pin is not in VI_CONNECT_MODE local or remote.";
                            UTL_ReportError(
                                UTL_ERR_INVALID_CONTEXT,
                                s.str().c_str(),
                                *ThePropertyManager->GetCurrentPins(),
                                NO_SITES,
                                VIConnectModeS(vi_conmode),
                                __FILE__,
                                __LINE__);
                        }                        
                    }

                    if(VI_GATE_OFF_HIZ == vi_gate)
                    {
                        // Error, cannot do TMU current measurements while in Gate off HIZ state
                        std::stringstream s;
                        s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Cannot start a TMU Current measurement while the VI pin is in GATE_OFF_HIZ state.";
                        UTL_ReportError(
                            UTL_ERR_INVALID_CONTEXT,
                            s.str().c_str(),
                            *ThePropertyManager->GetCurrentPins(),
                            NO_SITES,
                            VIConnectModeS(vi_gate),
                            __FILE__,
                            __LINE__);
                    }
                }
                else if(VI_FORCE_I == vi_ftype)
                {
                    // Error, cannot do TMU current measurements in FI mode
                    std::stringstream s;
                    s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Cannot start a TMU Current measurement while the VI pin is in FI (PCL) mode.";
                    UTL_ReportError(
                        UTL_ERR_INVALID_CONTEXT,
                        s.str().c_str(),
                        *ThePropertyManager->GetCurrentPins(),
                        NO_SITES,
                        VIForceTypeS(vi_ftype),
                        __FILE__,
                        __LINE__);
                }
            }

            int trigger_set; 
            int start_set;
            int bit_shift;
            int new_settings;

            switch(ttype)
            {
                default: /* FALL THROUGH, assume immediate mode */
                case TMU_TRIGGER_IMMEDIATE:     
                    trigger_set = 0x3;  start_set = 0x2;    refline = 0x0;  break;  //overrule the refline since we dont care in immediate mode
                case TMU_TRIGGER_ON_PIN:        
                    trigger_set = 0x0;  start_set = 0x1;                    break;
                case TMU_TRIGGER_ON_SYNCREF:    
                    trigger_set = 0x2;  start_set = 0x1;                    break;
            }
            
            if(TMU_MEASURE_FREQUENCY_COUNTER == mtype)
            {
                bit_shift = 16;
                // add resource to TMU resource selection
                rsrc_TMU |= (*piter).GetTesterBusResourceItem();

                // calculate the new desired settings for this resource
                new_settings =  (   (start_set << TMU_LB_FREQ_CSR_EN_OFFSET )               |
                                    (trigger_set << TMU_LB_FREQ_CSR_RESOURCE_TYPE_OFFSET)   | 
                                    (refline << TMU_LB_FREQ_CSR_RESOURCE_NUMBER_OFFSET)     ) << bit_shift;
            }
            else
            {
                bit_shift = 0;
                // add resource to TSU resource selection
                rsrc_TSU |= (*piter).GetTesterBusResourceItem();

                // calculate the new desired settings for this resource
                new_settings =  (   (start_set << TSU_LB_CSR_EN_OFFSET )        |
                                    (trigger_set << TSU_LB_CSR_RSRC_TYPE_OFFSET)| 
                                    (refline << TSU_LB_CSR_RSRC_NUM_OFFSET)     ) << bit_shift;
            }

            it_map_settings = map_settings.find(map_key);

            // only store the first setting for the segment and ignore any other settings even if they are different
            if(map_settings.end() == it_map_settings)
            {
                map_settings.insert(std::make_pair(map_key, new_settings));
            }
        }

        // write the tmu/tsu settings per segbus to the hardware
        LTXC::Core::Resource rsrc(pins.GetFilteredTesterBusResource()); 
        for (LTXC::Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
        {
            // Push resource into the context for access. 
            LTXC::Core::HWContext::ResourcePusher pushit(hwc, *segItr); 
            LTXC::Core::Register &reg(hwc.getRegister()); 
            reg.setResource(*segItr); // Assure HWC references our instrument. 

            int slotnr = (*segItr).getFirstResourceItem().getSlotId();
            int segnr = (*segItr).getFirstResourceItem().getInstrRelativeId() / 40;
            int map_key = (slotnr * 10) + segnr;

            it_map_settings = map_settings.find(map_key);

            if(map_settings.end() != it_map_settings)
            {
                int tsu_settings = it_map_settings->second & 0x1FE0;
                int tmu_settings = (it_map_settings->second >> 16) & 0x1FE0;

                if(0 < tsu_settings)
                {
                    reg.write(TSU_LB_CSR, 
                                tsu_settings            |
                                TSU_LB_CSR_RSRC_NUM_WE  |
                                TSU_LB_CSR_RSRC_TYPE_WE );
                }

                if(0 < tmu_settings)
                {
                    reg.write(TMU_LB_FREQ_CSR, 
                                tmu_settings                        |
                                TMU_LB_FREQ_CSR_RESOURCE_NUMBER_WE  |
                                TMU_LB_FREQ_CSR_RESOURCE_TYPE_WE    );   
                }            
            }
        }
        
        // force an update of the hardware samples
        // we can only write the samples during start since it doubles as an enable for the TSU
        // forcing a cache update will force the serialize to do the work for us
        UnsignedM1D dummySamples(pins.GetNumPins(), 0);
        PrVis72TmuHardwareSamples->SetCache(pins, dummySamples);
        
        UTL_SERIALIZER serializer (pins, m_Criteria_HWSetup);
        serializer.SetUnsigned(CRITERIA_ID_HWS_SAMPLES, hwsamples);

        // write the required samples to the hardware (TSU only)
        UTL_SERIALIZER_PHX_ITER iter(serializer);    
        for (iter.Begin();!iter.End();iter++)
        {
            LTXC::Core::Register& reg = iter.GetRegister();
            unsigned int hw_samples = iter.GetNewUnsignedValue(CRITERIA_ID_HWS_SAMPLES);
            unsigned int hw_tsumode = iter.GetOldUnsignedValue(CRITERIA_ID_HWS_TSUMODE);
            unsigned int hw_recmode = iter.GetOldUnsignedValue(CRITERIA_ID_HWS_RECMODE);
            
            // write tsu mode to hardware
            // this tells the firmware:
            // - which transitions to store
            // - if record arming is needed and on which events
            reg.write(TSU_LB_MODE, 
                    hw_tsumode          |
                    hw_recmode          |
                    TSU_LB_MODE_CHR_WE  |
                    TSU_LB_MODE_CLR_WE  |
                    TSU_LB_MODE_CLF_WE  |
                    TSU_LB_MODE_CHF_WE  |
                    TSU_LB_MODE_REC_WE  );
            
            // write the hardware samples
            reg.write(TSU_LB_REQ_SMPL, hw_samples);
        }
    }
    
    // TSU capture
    if(0 < rsrc_TSU.getNumResourceItems())
    {
        // Start the TSU capture
        for (LTXC::Core::SegmentRsrcIter segItr(rsrc_TSU); !segItr.atEnd(); ++segItr)
        {
            // Push resource into the context for access. 
            LTXC::Core::HWContext::ResourcePusher pushit(hwc, *segItr); 
            LTXC::Core::Register &reg(hwc.getRegister()); 
            reg.setResource(*segItr); // Assure HWC references our instrument. 

            int slotnr = (*segItr).getFirstResourceItem().getSlotId();
            int segnr = (*segItr).getFirstResourceItem().getInstrRelativeId() / 40;
            int map_key = (slotnr * 10) + segnr;

            it_map_settings = map_settings.find(map_key);

            if(map_settings.end() != it_map_settings)
            {
                int start_TSU = it_map_settings->second & 0x001C;
                reg.write(TSU_LB_CSR, start_TSU | TSU_LB_CSR_EN_WE);
            }
        }
    }
    
    // TMU (freq counter) capture
    if(0 < rsrc_TMU.getNumResourceItems())
    {
        // enable and start the TMU capture
        for (LTXC::Core::SegmentRsrcIter segItr(rsrc_TMU); !segItr.atEnd(); ++segItr)
        {
            // Push resource into the context for access. 
            LTXC::Core::HWContext::ResourcePusher pushit(hwc, *segItr); 
            LTXC::Core::Register &reg(hwc.getRegister()); 
            reg.setResource(*segItr); // Assure HWC references our instrument. 
            
            int slotnr = (*segItr).getFirstResourceItem().getSlotId();
            int segnr = (*segItr).getFirstResourceItem().getInstrRelativeId() / 40;
            int map_key = (slotnr * 10) + segnr;

            it_map_settings = map_settings.find(map_key);

            if(map_settings.end() != it_map_settings)
            {
                int start_FSU = (it_map_settings->second >> 16) & 0x001C;
                reg.write(TMU_LB_GATE_DLY, 
                            TMU_LB_GATE_DLY_EN      |
                            TMU_LB_GATE_DLY_EN_WE   );

                reg.write(TMU_LB_FREQ_CSR, start_FSU | TMU_LB_FREQ_CSR_EN_WE);
            }
        }
    }
}
