
#include <limits.h>

#include <ev_TM_vi.hxx>
#include "mtplib/evx_typedefs.hxx"
#include "rtts_macros.h"
#include "evPin.hxx"
#include "ViBoardEnums.h"

VI_POWER_SEQ ev_VI_TM::HcoviSeq[MAX_HCOVI_CHAN];
void ev_VISettings::Init()
{
        
        ForceMode     = (ev_VIMode)TR_NO_INT;    
        MeasMode      = (ev_VIMode)TR_NO_INT;    
        ForceValue    = TR_NO_FLOAT;   
        ForceRange    = TR_NO_FLOAT;   
        ClampMin      = TR_NO_FLOAT;     
        ClampMax      = TR_NO_FLOAT;     
        ClampRange    = TR_NO_FLOAT;   
        MeasRange     = TR_NO_FLOAT;    
        MeasAverage   = TR_NO_INT;  
        MeasDelay     = TR_NO_FLOAT;    
        Gate          = (ev_VIGate)TR_NO_INT;
        ConnectMode   = (ev_VIConnectMode)TR_NO_INT;
        AbusMode      = (ev_VIAbusMode)TR_NO_INT; 
        SwitchMode    = (ev_VISwitchMode)TR_NO_INT;
        Bandwidth     = (ev_VIBandwidth)TR_NO_INT;
}
ev_VI_TM::ev_VI_TM(): Flags(0)
{
    InitSWSequence();
}

void ev_VI_TM::InitSWSequence()
{
    //HCOVI
    for (int i = 0; i < MAX_HCOVI_CHAN; i++)
    {
        HcoviSeq[i].valid       = 0;
        HcoviSeq[i].pin         = -1; 
        HcoviSeq[i].target.slot = 0;
        HcoviSeq[i].target.chan = 0;
        HcoviSeq[i].target.val  = TR_NO_FLOAT;
        HcoviSeq[i].target.step_size   = TR_NO_FLOAT;
        HcoviSeq[i].target.step_delay  = 0.0;
    }
    //More instruments that support power sequencing
    //initialize them here
}

void ev_VI_TM::ForceSeqVoltage(evTestCh ev_chan, float ForceValue,int32 instance)
{
    
    if(ev_VI_TM::ValidHCOVI(ev_chan))
    {
        if(Flags & ev_HCOVI_SeqExecAbort)
            return;

        unsigned short chan = ev_VI_TM::GetHCOVIChan(ev_chan);
        if((HcoviSeq[chan].valid & SEQ_TARGET_V_VALID) && (HcoviSeq[chan].pin != instance))
        {
            fprintf(stderr, "Power Ramp: Duplicate Channel - %d.\n", chan);
            InitSWSequence();
            SetFlag(ev_HCOVI_SeqExecAbort);
            return;
        }
        /* set pin */
        if(HcoviSeq[chan].pin == -1)
           HcoviSeq[chan].pin = instance;
        /* set the target valid and save the value */
        HcoviSeq[chan].valid |= SEQ_TARGET_V_VALID;
        HcoviSeq[chan].target.val = ForceValue;
        SetFlag(ev_HCOVI_Seq);
    }
    else
        fprintf(stdout, "***ERROR**** Power Sequencing: Only HCOVI is supported at this time\n");
}

void ev_VI_TM::SeqStepSize (evTestCh ev_chan,float StepValue,int32 instance)
{
    if(ev_VI_TM::ValidHCOVI(ev_chan))
    {
        if(Flags & ev_HCOVI_SeqExecAbort)
            return;
        unsigned short chan = ev_VI_TM::GetHCOVIChan(ev_chan);
        if((HcoviSeq[chan].valid & SEQ_TARGET_STEP_SIZE_VALID) && (HcoviSeq[chan].pin != instance))
        {
            fprintf(stdout, "Power Ramp: Duplicate Channel - %d.\n", chan);
            InitSWSequence();
            SetFlag(ev_HCOVI_SeqExecAbort);
            return;
        }
        /*
         * don't let bad step size value get to the driver.
         */
        if (StepValue <= 0.0) 
        {
            fprintf(stdout, "Power Ramp: Invalid StepSize: %f\n", StepValue );
            fprintf(stdout, "Power Ramp: Duplicate Channel - %d.\n", chan);
            InitSWSequence();
            SetFlag(ev_HCOVI_SeqExecAbort);
            return;
        }

        if(HcoviSeq[chan].pin == -1)
           HcoviSeq[chan].pin = instance;
        HcoviSeq[chan].valid |= SEQ_TARGET_STEP_SIZE_VALID;
        HcoviSeq[chan].target.step_size = StepValue;
        SetFlag(ev_HCOVI_Seq);
    }
    else
        fprintf(stdout, "***ERROR**** Power Sequencing: Only HCOVI is supported at this time\n");

}

void ev_VI_TM::SeqStepDelay (evTestCh ev_chan,float DelayValue,int32 instance)
{
    if(ev_VI_TM::ValidHCOVI(ev_chan))
    {
        if(Flags & ev_HCOVI_SeqExecAbort)
            return;
        unsigned short chan = ev_VI_TM::GetHCOVIChan(ev_chan);
        if((HcoviSeq[chan].valid & SEQ_TARGET_STEP_DELAY_VALID) && (HcoviSeq[chan].pin != instance))
        {
            fprintf(stdout, "Power Ramp: Duplicate Channel - %d.\n", chan);
            InitSWSequence();
            SetFlag(ev_HCOVI_SeqExecAbort);
            return;
        }

        if(HcoviSeq[chan].pin == -1)
           HcoviSeq[chan].pin = instance;
        HcoviSeq[chan].valid |= SEQ_TARGET_STEP_DELAY_VALID;
        HcoviSeq[chan].target.step_delay = DelayValue;
        SetFlag(ev_HCOVI_Seq);
    }
    else
        fprintf(stdout, "***ERROR**** Power Sequencing: Only HCOVI is supported at this time\n");

}

void ev_VI_TM::SeqTrigger () 
{
    if(Flags & ev_HCOVI_Seq)
    {
        if(Flags & ev_HCOVI_SeqExecAbort)
            return;

        VI_POWER_TARGET *HcoviSeqArr[MAX_HCOVI_CHAN];
        unsigned short chan_num = 0;

        for (int chan = 1; chan <= MAX_HCOVI_CHAN; chan++ ) //channel starts from 1
            if(((HcoviSeq[chan].valid & SEQ_SETUP_VALID) == SEQ_SETUP_VALID) &&
               (HcoviSeq[chan].target.chan != 0) && (HcoviSeq[chan].target.slot != 0))
            {
                HcoviSeqArr[chan - 1] = &HcoviSeq[chan].target;
                chan_num++;
                TR_DEBUG4(EV_VI_ACTION_EXECUTE, BIT_0, 0, "HCOVI power sequencing: \n\tchan: %d\n\ttarget: %fV\n\tstep_size: %fV\n\tdelay: %fS\n",
                          chan, HcoviSeq[chan].target.val, HcoviSeq[chan].target.step_size, HcoviSeq[chan].target.step_delay);
            }
    }
    else
        fprintf(stdout, "***INTERNAL ERROR*** ev_VI_TM::SeqTrigger () - No instruments were selected for power sequencing\n");
}


/*
int ev_vi_action_execute(evTestCh *chanList, unsigned short chanNum, ev_VIAction action, 
                                ev_VISettings *vis, float *res, boolean wait )
{
	debug_vi_action_execute(VI_EVTC, chanList, chanNum, action, vis, res, wait );
}
*/
void vi_action_execute_dump(VI_WHERE where, int *chan_list, unsigned short chan_num, ev_VIAction action, 
                                ev_VISettings *vis, float *measurements, boolean wait)
{
    
    if(vis != NULL && chan_list != NULL)
    {
        if(where == VI_TPA) 
            fprintf(stderr, "\n\n*********************** TPA : ev_vi_action_execute ***********************\n\n");
        else            
            fprintf(stderr, "\n\n*********************** EVTC: ev_vi_action_execute ***********************\n\n");
        fprintf(stderr, "\t\tAction            : %s\n", get_action_string(action));
        if(action == VI_SET_AND_MEASURE || action == VI_MULTI_SET_AND_MEASURE)
            fprintf(stderr, "\t\tMeas address      : 0x%x\n", measurements);
        if(wait)
            fprintf(stderr, "\t\tWait              : TRUE\n");
        else
            fprintf(stderr, "\t\tWait              : FALSE\n");
        if(action == VI_MULTI_SET || action == VI_MULTI_SET_AND_MEASURE)
        {
            for(int i = 0; i < chan_num; i++)
            {
                fprintf(stderr, "\t\tChannel           : %s\n",get_vi_chan_string(chan_list[i]));     
                print_ev_VISettings(&vis[i]);
            }           
        }
        else
        {
            fprintf(stderr, "\t\tChannel(s)        : ");
            for(int i = 0; i < chan_num; i++)
                fprintf(stderr, "%s ", get_vi_chan_string(chan_list[i]));
            fprintf(stderr, "\n");
            if(action == VI_GET_SETTINGS)
                fprintf(stderr, "\t\tev_VISettings addr: 0x%x\n", vis);
            else
                print_ev_VISettings(vis);
        }
    }
}

void print_ev_VISettings(ev_VISettings *vis)
{
    if(vis == NULL)
    {
        fprintf(stderr, "\n\nError printing ev_VISettings: Invalid ev_VISettings!!!\n\n");
        return;
    }
    fprintf(stderr, "\t\tev_VISettings DATA:\n");
    if(I_SPECIFIED(vis->ForceMode))
        fprintf(stderr, "\t\t\tForce mode       : %s\n", get_mode_string(vis->ForceMode));
    if(I_SPECIFIED(vis->MeasMode))
        fprintf(stderr, "\t\t\tMeasure mode     : %s\n", get_mode_string(vis->MeasMode));    
    if(F_SPECIFIED(vis->ForceValue))
        fprintf(stderr, "\t\t\tForce value      : %f\n", vis->ForceValue);
    if(F_SPECIFIED(vis->ForceRange))
    {
        if(vis->ForceRange == TR_AUTO_RANGE)
            fprintf(stderr, "\t\t\tForce range      : Auto Range\n");
        else
            fprintf(stderr, "\t\t\tForce range      : %f\n", vis->ForceRange);
    }
    if(F_SPECIFIED(vis->ClampMax))
        fprintf(stderr, "\t\t\tClamp max        : %f\n", vis->ClampMax);
    if(F_SPECIFIED(vis->ClampMin))
        fprintf(stderr, "\t\t\tClamp min        : %f\n", vis->ClampMin);
    if(F_SPECIFIED(vis->ClampRange))
        fprintf(stderr, "\t\t\tClamp range      : %f\n", vis->ClampRange);
    if(F_SPECIFIED(vis->MeasRange))
    {
        if(vis->MeasRange == TR_AUTO_RANGE)
            fprintf(stderr, "\t\t\tMeasure range    : Auto Range\n");
        else
            fprintf(stderr, "\t\t\tMeasure range    : %f\n", vis->MeasRange);
    }
    if(I_SPECIFIED(vis->MeasAverage))
        fprintf(stderr, "\t\t\tMeasure average  : %d\n", vis->MeasAverage);
    if(F_SPECIFIED(vis->MeasDelay))
        fprintf(stderr, "\t\t\tMeasure delay    : %f\n", vis->MeasDelay);   
    if(I_SPECIFIED(vis->Gate))
        fprintf(stderr, "\t\t\tGate             : %s\n", get_gate_string(vis->Gate));  
    if(I_SPECIFIED(vis->ConnectMode))
        fprintf(stderr, "\t\t\tConnect mode     : %s\n", get_connect_string(vis->ConnectMode));
    if(I_SPECIFIED(vis->AbusMode))
        fprintf(stderr, "\t\t\tAnalog bus mode  : %s\n", get_abus_string(vis->AbusMode));    
    if(I_SPECIFIED(vis->SwitchMode))
        fprintf(stderr, "\t\t\tGate switch      : %s\n", get_switch_mode_string(vis->SwitchMode));
    if(I_SPECIFIED(vis->Bandwidth))
        fprintf(stderr, "\t\t\tBandwidth        : %s\n", get_bandwidth_string(vis->Bandwidth));


}
const char *get_action_string(ev_VIAction action)
{
    switch(action)
    {
    case VI_SET:
       return "VI_SET";
    case VI_SET_AND_MEASURE:
        return "VI_SET_AND_MEASURE";
    case VI_MULTI_SET:
        return "VI_MULTI_SET";
    case VI_MULTI_SET_AND_MEASURE:
        return "VI_MULTI_SET_AND_MEASURE";
    case VI_GET_SETTINGS:
        return "VI_GET_SETTINGS";
    default:
        return "INVALID ACTION";
    }
}
const char *get_mode_string(ev_VISettings::ev_VIMode mode)
{
    if(mode == ev_VISettings::VOLTAGE)
        return "VOLTAGE";
    else if(mode == ev_VISettings::CURRENT)
        return "CURRENT";
    else
        return "INVALID MODE";
}


const char *get_gate_string(ev_VISettings::ev_VIGate gate)
{
    if(gate == ev_VISettings::GATE_ON)
        return "GATE_ON";
    else if(gate == ev_VISettings::GATE_OFF)
        return "GATE_OFF";
    else
        return "INVALID GATE";
}

const char *get_connect_string(ev_VISettings::ev_VIConnectMode con)
{
    switch(con)
    {
    case ev_VISettings::LOCAL:
        return "LOCAL";
    case ev_VISettings::REMOTE:
        return "REMOTE";
    case ev_VISettings::VOLTMETER:
        return "VOLTMETER";
    case ev_VISettings::REMOTE_HIZ:
        return "REMOTE_HIZ";
    case ev_VISettings::DISCONNECTED:
        return  "DISCONNECTED";
    default:
        return "INVALID CONNECTION MODE";
    }
}

const char *get_abus_string(ev_VISettings::ev_VIAbusMode abm)
{
    if(abm == ev_VISettings::ABUS_OFF)
        return "ABUS_OFF";
    else if(abm == ev_VISettings::ABUS_ON)
        return "ABUS_ON";
    else
        return "INVALID ANALOG BUS MODE";
}
const char *get_switch_mode_string(ev_VISettings::ev_VISwitchMode sm)
{
    if(sm == ev_VISettings::GATE_SWITCH)
        return "GATE_SWITCH";
    else if(sm == ev_VISettings::HOT_SWITCH)
        return "HOT_SWITCH";
    else 
        return "INVALID SWITCH MODE";
}

const char *get_bandwidth_string(ev_VISettings::ev_VIBandwidth bw)
{
    if(bw == ev_VISettings::LOW_BANDWIDTH)
        return "LOW_BANDWIDTH";
    else if(bw == ev_VISettings::HIGH_BANDWIDTH)
        return "HIGH_BANDWIDTH";
    else
        return "INVALID BANDWIDTH";
}

#if !defined(TPA)

char *get_vi_chan_string(int ev_chan)
{
    int chan = -1;
    static char buff[30];
    if(ev_VI_TM::ValidOVI(ev_chan))
    {
        chan = ev_VI_TM::GetOVIChan(ev_chan);
        sprintf(buff, "OVI%d ", chan);
    }
    else if(ev_VI_TM::ValidVI16(ev_chan))
    {
        chan = ev_VI_TM::GetVI16Chan(ev_chan);
        sprintf(buff, "VI16_%d ", chan);
    }
    else if(ev_VI_TM::ValidHCOVI(ev_chan))
    {
        chan = ev_VI_TM::GetHCOVIChan(ev_chan);
        sprintf(buff, "HCOVI%d ", chan);
    }   
    else
        sprintf(buff, "INVALID VI CHANNEL");
    return buff;
}
#else
char *get_vi_chan_string(int ev_chan)
{
	ev_chan;
    static char buff[30];
    sprintf(buff, "UNKNOWN VI CHANNEL");
    return buff;
}
#endif

const char *get_ovi_range_string(VI_RANGES range)
{
    switch(range)
    {
    case VI_RANGE_16V:
        return "VI_RANGE_16V";
    case VI_RANGE_8V:
        return "VI_RANGE_8V";
    case VI_RANGE_4V:
        return "VI_RANGE_4V";
    case VI_RANGE_2V:
        return "VI_RANGE_2V";
    case VI_RANGE_0V:
        return "VI_RANGE_0V";
    case VI_RANGE_1A:
        return "VI_RANGE_1A";
    case VI_RANGE_100MA:
        return "VI_RANGE_100MA";
    case VI_RANGE_50MA:
        return "VI_RANGE_50MA";
    case VI_RANGE_5MA:
        return "VI_RANGE_5MA";
    case VI_RANGE_500UA:
        return "VI_RANGE_500UA";
    case VI_RANGE_50UA:
        return "VI_RANGE_50UA";
    case VI_RANGE_5UA:
        return "VI_RANGE_5UA";
    case VI_RANGE_AUTO:
        return "VI_RANGE_AUTO";
    default:
        return "INVALID RANGE";
    }
}

const char *get_hcovi_range_string(HCOVI_RANGES range)
{
    switch(range)
    {
    case HCOVI_RANGE_8V:
        return "HCOVI_RANGE_8V";
    case HCOVI_RANGE_4V:
        return "HCOVI_RANGE_4V";
    case HCOVI_RANGE_2V:
        return "HCOVI_RANGE_2V";
    case HCOVI_RANGE_1V:
        return "HCOVI_RANGE_1V";    
    case HCOVI_RANGE_SPAREV:
        return "HCOVI_RANGE_SPAREV";
    case HCOVI_RANGE_SPAREA:
        return "HCOVI_RANGE_SPAREA";
    case HCOVI_RANGE_1A:
        return "HCOVI_RANGE_1A";
    case HCOVI_RANGE_50MA:
        return "HCOVI_RANGE_50MA";
    case HCOVI_RANGE_5MA:
        return "HCOVI_RANGE_5MA";
    case HCOVI_RANGE_500UA:
        return "HCOVI_RANGE_500UA";
    case HCOVI_RANGE_50UA:
        return "HCOVI_RANGE_50UA";
    case HCOVI_RANGE_5UA:
        return "HCOVI_RANGE_5UA";
    case HCOVI_RANGE_AUTO:
        return "VI_RANGE_AUTO";
    case HCOVI_RANGE_NO_CHANGE:
        return "HCOVI_RANGE_NO_CHANGE";    
    default:
        return "INVALID RANGE";
    }
}

boolean vi_debug()
{
    if(TR_DEBUG(EV_VI_ACTION_EXECUTE, BIT_0, 0))
        return TRUE;
    else 
        return FALSE;
}


#include <limits.h>

#include "EVm_TM_vi.h"
#include "IDrivers.h"
#include "Ovi/ViBoard.h"
#include "Hcovi/HcoviBoard.h"
#include "InitTester.h"
#include "mtplib/evx_typedefs.hxx"
#include "rtts_macros.h"

int ev_vi_action_execute(int *chanList, unsigned short chanNum, ev_VIAction action, 
                         ev_VISettings *settings, float *measurement, boolean wait)
{
    int sts = 0;

    if (vi_debug())
    {
        vi_action_execute_dump(VI_EVTC, chanList, chanNum, action, settings, measurement, wait);
        fflush(stderr);
    }
    
    if(action == VI_SET)
    {
       if((chanList != NULL) && (settings !=NULL))
        {
            int ev_chan; 

            for(int i = 0; i < chanNum; i++)
            {
                ev_chan = chanList[i];
                if(F_SPECIFIED(settings->ForceValue) || F_SPECIFIED(settings->MeasRange))
                    ev_vi_set_force(ev_chan, settings);
                if(I_SPECIFIED(settings->ConnectMode))
                    ev_vi_connect(ev_chan,  settings->ConnectMode, settings->SwitchMode);
                if(I_SPECIFIED(settings->AbusMode))
                    ev_vi_connect_analog_bus(ev_chan, settings->AbusMode, settings->SwitchMode);
                if(I_SPECIFIED(settings->Gate))
                    ev_vi_gate(ev_chan, settings->Gate);
            }
       }
    }
    else if(action == VI_MULTI_SET)
    {
        
        if((chanList != NULL) && (settings !=NULL))
         {
             for(int i = 0; i < chanNum; i++)
             {
                 if(F_SPECIFIED(settings[i].ForceValue) || F_SPECIFIED(settings[i].MeasRange))
                     ev_vi_set_force(chanList[i], &settings[i]);
                 if(I_SPECIFIED(settings[i].ConnectMode))
                     ev_vi_connect(chanList[i],  settings[i].ConnectMode, settings[i].SwitchMode);
                 if(I_SPECIFIED(settings[i].AbusMode))
                     ev_vi_connect_analog_bus(chanList[i], settings[i].AbusMode, settings[i].SwitchMode);
                 if(I_SPECIFIED(settings[i].Gate))
                     ev_vi_gate(chanList[i], settings[i].Gate);                
             }
        }
    }
    else if(action == VI_SET_AND_MEASURE)
    {        
        if((chanList != NULL) && (settings !=NULL) && (measurement != NULL))
        {
            
            for(int i = 0; i < chanNum; i++)
            {
                int ev_chan = chanList[i];
                if(F_SPECIFIED(settings->ForceValue) || F_SPECIFIED(settings->MeasRange))
                    ev_vi_set_force(ev_chan, settings);
                if(I_SPECIFIED(settings->Gate))
                    ev_vi_gate(ev_chan, settings->Gate);
                if(I_SPECIFIED(settings->ConnectMode))
                    ev_vi_connect(ev_chan,  settings->ConnectMode, settings->SwitchMode);
                if(I_SPECIFIED(settings->AbusMode))
                    ev_vi_connect_analog_bus(ev_chan, settings->AbusMode, settings->SwitchMode);
                sts = ev_vi_measure(ev_chan, settings->MeasMode, &measurement[i], settings->MeasAverage,settings->MeasDelay );
                if(sts != 0) //not OK
                    break;
                
            }
        }
    }
    else if(action == VI_MULTI_SET_AND_MEASURE)
    {    
        if((chanList != NULL) && (settings !=NULL) && (measurement != NULL))
        {
            for(int i = 0; i < chanNum; i++)
            {
                if(F_SPECIFIED(settings[i].ForceValue) || F_SPECIFIED(settings[i].MeasRange))
                    ev_vi_set_force(chanList[i], &settings[i]);
                if(I_SPECIFIED(settings[i].Gate))
                    ev_vi_gate(chanList[i], settings[i].Gate);
                if(I_SPECIFIED(settings[i].ConnectMode))
                    ev_vi_connect(chanList[i],  settings[i].ConnectMode, settings[i].SwitchMode);
                if(I_SPECIFIED(settings[i].AbusMode))
                    ev_vi_connect_analog_bus(chanList[i], settings[i].AbusMode, settings[i].SwitchMode);
                sts = ev_vi_measure(chanList[i], settings[i].MeasMode, &measurement[i], settings[i].MeasAverage,settings[i].MeasDelay );
                if(sts != 0) //not OK
                    break;
                
            }
        }
    }
    else if(action == VI_GET_SETTINGS)
    {
        if((chanList != NULL) && (settings !=NULL))
            for(int i = 0; i < chanNum; i++)
            {
                sts = ev_vi_get_settings(chanList[i], &settings[i]);
                if(sts != 0) //not OK
                    break;
            }
    }
                      
    return sts;
}

int ev_vi_get_settings(int ev_chan, ev_VISettings *vis)
{
    ev_ChanMap        viCM;
    int               sts = -1;

    if(vis == NULL)
        return sts;

    ev_vi_get_chan_slot(ev_chan, &viCM); //convert enVision chan to instrument slot and chan
    if(!viCM.valid_chan_slot)
    {
        printf("***ERROR*** - ev_vi_get_settings(): cannot get VI slot/chan for %s\n",get_vi_chan_string(ev_chan));
        return sts;
    }
    if(viCM.slotType == TH_SLOT_OVI || viCM.slotType == TH_SLOT_VI16)
    {
        StiVi* ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);  
        if (!ovi)
        {
            printf("***ERROR*** - ev_vi_get_settings(...) cannot get ovi driver pointer\n"); 
            return sts;
        }
        StiViBoard *OviBoard = ovi->GetBoard(viCM.slot);
        if (OviBoard)
        {
            ViHardwareStatus *OviHs = OviBoard->GetHs();
            if(OviHs)
            {
                vis->ForceValue = (float)OviHs->channelStatus[viCM.chan-1].m_forceDac;
                vis->ForceMode  = (ev_VISettings::ev_VIMode)OviHs->channelStatus[viCM.chan-1].m_mode;
                vis->MeasMode   = (ev_VISettings::ev_VIMode)OviHs->channelStatus[viCM.chan-1].m_measureMode;
                vis->ForceRange = ovi->RangeMaximum(OviHs->channelStatus[viCM.chan-1].m_range);
                if(OviHs->channelStatus[viCM.chan-1].m_measureMode == VI_MODE_VOLTAGE)
                    vis->MeasRange  = ovi->MVRangeMaximum(OviHs->channelStatus[viCM.chan-1].m_measureRange);
                else
                    vis->MeasRange = ovi->RangeMaximum(OviHs->channelStatus[viCM.chan-1].m_clampRange);
                vis->ClampMax   = (float)OviHs->channelStatus[viCM.chan-1].m_clampADac;
                vis->ClampMin   = (float)OviHs->channelStatus[viCM.chan-1].m_clampBDac;
                vis->ClampRange = ovi->RangeMaximum(OviHs->channelStatus[viCM.chan-1].m_clampRange);
                vis->MeasAverage = OviHs->channelStatus[viCM.chan-1].m_measureSamples;
                if(OviHs->channelStatus[viCM.chan-1].m_gated)
                    vis->Gate = ev_VISettings::GATE_OFF;
                else 
                    vis->Gate = ev_VISettings::GATE_ON;
                vis->ConnectMode = (ev_VISettings::ev_VIConnectMode)OviHs->channelStatus[viCM.chan-1].m_connection;
                if(OviHs->channelStatus[viCM.chan-1].m_analogConnection == VI_LOCAL)
                    vis->AbusMode = ev_VISettings::ABUS_ON;
                else
                    vis->AbusMode = ev_VISettings::ABUS_OFF;
                vis->SwitchMode = (ev_VISettings::ev_VISwitchMode)OviHs->channelStatus[viCM.chan-1].m_switchMode;
                vis->Bandwidth = (ev_VISettings::ev_VIBandwidth)OviHs->channelStatus[viCM.chan-1].m_bandWidth;
                
                if(vi_debug())
                {
                    printf("\n");
                    printf("\t\tChannel           : %s(Slot: %d, Chan: %d)\n",get_vi_chan_string(ev_chan),viCM.slot, viCM.chan );
                    print_ev_VISettings(vis);
                    fflush(stderr);
                }
                sts = 0; //sts is OK
            }
            else
                printf("***ERROR*** - ev_vi_get_settings(...) cannot get ovi hardware status\n"); 
        }
        else
            printf("***ERROR*** - ev_vi_get_settings(...) cannot get ovi board data\n"); 
    }
    else if(viCM.slotType == TH_SLOT_HCOVI)
    {
        StiHcovi *hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
        if(!hcovi)
        {
            printf("***ERROR*** - ev_vi_get_settings(...) cannot get hcovi driver pointer\n"); 
            return sts;
        }
        StiHcoviBoard *HcoviBoard = hcovi->GetBoard(viCM.slot);
        if(HcoviBoard)
        {
            HcoviHardwareStatus *HcoviHs = HcoviBoard->GetHs();   
            if(HcoviHs)
            {
                vis->ForceValue = (float)HcoviHs->channelStatus[viCM.chan-1].forceDac;
                vis->ForceMode  = (ev_VISettings::ev_VIMode)HcoviHs->channelStatus[viCM.chan-1].mode;
                vis->MeasMode   = (ev_VISettings::ev_VIMode)HcoviHs->channelStatus[viCM.chan-1].measureMode;
                vis->ForceRange = hcovi->RangeMaximum(HcoviHs->channelStatus[viCM.chan].range);
                if(HcoviHs->channelStatus[viCM.chan-1].measureMode == HCOVI_MODE_VOLTAGE)
                    vis->MeasRange  = hcovi->MVRangeMaximum(HcoviHs->channelStatus[viCM.chan-1].measureRange);
                else
                    vis->MeasRange = hcovi->RangeMaximum(HcoviHs->channelStatus[viCM.chan-1].clampRange);
                vis->ClampMax   = (float)HcoviHs->channelStatus[viCM.chan-1].clampHiDac;
                vis->ClampMin   = (float)HcoviHs->channelStatus[viCM.chan-1].clampLoDac;
                vis->ClampRange = hcovi->RangeMaximum(HcoviHs->channelStatus[viCM.chan-1].clampRange);
                vis->MeasAverage = HcoviHs->channelStatus[viCM.chan-1].measureSamples;
                if(HcoviHs->channelStatus[viCM.chan-1].gated)
                    vis->Gate = ev_VISettings::GATE_OFF;
                else 
                    vis->Gate = ev_VISettings::GATE_ON;
                vis->ConnectMode = (ev_VISettings::ev_VIConnectMode)HcoviHs->channelStatus[viCM.chan-1].connection;
                if(HcoviHs->channelStatus[viCM.chan-1].analogConnection == HCOVI_LOCAL)
                    vis->AbusMode = ev_VISettings::ABUS_ON;
                else
                    vis->AbusMode = ev_VISettings::ABUS_OFF;
                vis->SwitchMode = (ev_VISettings::ev_VISwitchMode)HcoviHs->channelStatus[viCM.chan-1].switchMode;
                
                if(vi_debug())
                {
                    printf("\n");
                    printf("\t\tChannel           : %s(Slot: %d, Chan: %d)\n",get_vi_chan_string(ev_chan),viCM.slot, viCM.chan );
                    print_ev_VISettings(vis);
                    fflush(stderr);
                }
                sts = 0; //sts is OK
            }
            else
                printf("***ERROR*** - ev_vi_get_settings(...) cannot get HCOVI hardware status\n"); 
        }
        else
            printf("***ERROR*** - ev_vi_get_settings(...) cannot get HCOVI board data\n"); 
    }
     
     return sts;
}
void ev_vi_gate(int ev_chan, ev_VISettings::ev_VIGate gate)
{
    ev_ChanMap viCM;

    ev_vi_get_chan_slot(ev_chan, &viCM); //convert enVision chan to instrument slot and chan
    if(!viCM.valid_chan_slot)
    {
        printf("***ERROR*** - ev_vi_gate(...): cannot get VI slot/chan for %s\n",get_vi_chan_string(ev_chan));
        return;
    }
    if(viCM.slotType == TH_SLOT_OVI || viCM.slotType == TH_SLOT_VI16)
    {
        StiVi* ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);
        if (!ovi)
        {
            printf("***ERROR*** - ev_vi_gate(...) cannot get ovi driver pointer\n"); 
            return; 
        }
        if(gate == ev_VISettings::GATE_ON)
            ovi->GateOn(viCM.slot, viCM.chan);
        else
            ovi->GateOff(viCM.slot, viCM.chan);
    }
    else if(viCM.slotType == TH_SLOT_HCOVI)
    {
        StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
        if (!hcovi)
        {
            printf("***ERROR*** - ev_vi_gate(...) cannot get HCOVI driver pointer\n"); 
            return; 
        }
        if(gate == ev_VISettings::GATE_ON)
            hcovi->GateOn(viCM.slot, viCM.chan);
        else
            hcovi->GateOff(viCM.slot, viCM.chan);
    }
}

void ev_vi_connect(int ev_chan, ev_VISettings::ev_VIConnectMode cm, ev_VISettings::ev_VISwitchMode sm)
{
    
    ev_ChanMap viCM;
    ev_vi_get_chan_slot(ev_chan, &viCM); //convert enVision chan to instrument slot and chan
    if(!viCM.valid_chan_slot)
    {
        printf("***ERROR*** - ev_vi_connect(...): cannot get VI slot/chan for %s\n",get_vi_chan_string(ev_chan));
        return;
    }
    if(viCM.slotType == TH_SLOT_OVI || viCM.slotType == TH_SLOT_VI16)
    {
        StiVi* ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);
        if (!ovi)
        {
            printf("***ERROR*** - ev_vi_connect(...) cannot get ovi driver pointer\n"); 
            return; 
        }
        VI_SWITCH_MODE  smode = VI_GATE_SWITCH;
    
        if(I_SPECIFIED(sm))
            if(sm == ev_VISettings::HOT_SWITCH)
                smode = VI_HOT_SWITCH;
        switch(cm)
        {
            case ev_VISettings::LOCAL:
                {
                ovi->Connect(viCM.slot, viCM.chan, VI_LOCAL, smode);
                break;
            }
            case ev_VISettings::REMOTE:
            {
                ovi->Connect(viCM.slot, viCM.chan, VI_REMOTE, smode);
                break;
            }
            case ev_VISettings::VOLTMETER:
            {
                ovi->Connect(viCM.slot, viCM.chan, VI_VM, smode);
                break;
            }
            case ev_VISettings::REMOTE_HIZ:
            {
                ovi->Connect(viCM.slot, viCM.chan, VI_REMOTE_HIZ, smode);
                break;
            }
            case ev_VISettings::DISCONNECTED:
            {
                ovi->Disconnect(viCM.slot, viCM.chan); 
                break;
            }
            default:
                break;
        }
    }
    else if(viCM.slotType == TH_SLOT_HCOVI)
    {
        StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
        if (!hcovi)
        {
            printf("***ERROR*** - ev_vi_connect(...) cannot get HCOVI driver pointer\n"); 
            return; 
        }
        HCOVI_SWITCH_MODE  hcovi_smode = HCOVI_GATE_SWITCH;
    
        if(I_SPECIFIED(sm))
            if(sm == ev_VISettings::HOT_SWITCH)
                hcovi_smode = HCOVI_HOT_SWITCH;
        switch(cm)
        {
            case ev_VISettings::LOCAL:
                {
                hcovi->Connect(viCM.slot, viCM.chan, HCOVI_LOCAL, hcovi_smode);
                break;
            }
            case ev_VISettings::REMOTE:
            {
                hcovi->Connect(viCM.slot, viCM.chan, HCOVI_REMOTE, hcovi_smode);
                break;
            }
            case ev_VISettings::VOLTMETER:
            {
                hcovi->Connect(viCM.slot, viCM.chan, HCOVI_VM, hcovi_smode);
                break;
            }
            case ev_VISettings::REMOTE_HIZ:
            {
                hcovi->Connect(viCM.slot, viCM.chan, HCOVI_REMOTE_HIZ, hcovi_smode);
                break;
            }
            case ev_VISettings::DISCONNECTED:
            {
                hcovi->Disconnect(viCM.slot, viCM.chan); 
                break;
            }
            default:
                break;
        }    
        
    }
}   
void ev_vi_connect_analog_bus(int ev_chan, ev_VISettings::ev_VIAbusMode abm, ev_VISettings::ev_VISwitchMode sm)
{
    ev_ChanMap        viCM;
    ev_vi_get_chan_slot(ev_chan, &viCM); //convert enVision chan to instrument slot and chan
    if(!viCM.valid_chan_slot)
    {
        printf("***ERROR*** - ev_vi_connect_analog_bus(...): cannot get VI slot/chan for %s\n",get_vi_chan_string(ev_chan));
        return;
    }
    if(viCM.chan > 2)
    {
        printf("***ERROR*** - ev_vi_connect_analog_bus(...): Analog bus can be used only for channels 1 and 2\n");
        return;
    }
    if(viCM.slotType == TH_SLOT_OVI || viCM.slotType == TH_SLOT_VI16)
    {
        StiVi* ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);
        if (!ovi)
        {
            printf("***ERROR*** - ev_vi_connect_analog_bus(...): cannot get ovi driver pointer\n"); 
            return; 
        }
        if(abm == ev_VISettings::ABUS_ON)
        {
            if(I_SPECIFIED(sm) && sm == ev_VISettings::HOT_SWITCH)
            {
                VI_SWITCH_MODE ovi_smode = VI_HOT_SWITCH;
                ovi->ConnectAnalog(viCM.slot, viCM.chan, VI_LOCAL, ovi_smode);
            }
            else
                ovi->ConnectAnalog(viCM.slot, viCM.chan, VI_LOCAL);
        }
        else if(abm == ev_VISettings::ABUS_OFF)
               ovi->Disconnect(viCM.slot, viCM.chan);
    }
    else if(viCM.slotType == TH_SLOT_HCOVI)
    {
        StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
        if (!hcovi)
        {
            printf("***ERROR*** - ev_vi_connect_analog_bus(...): cannot get hcovi driver pointer\n"); 
            return; 
        }
        if(abm == ev_VISettings::ABUS_ON)
        {
            if(I_SPECIFIED(sm) && sm == ev_VISettings::HOT_SWITCH)
            {
                HCOVI_SWITCH_MODE hcovi_smode = HCOVI_HOT_SWITCH; 
                hcovi->ConnectAnalog(viCM.slot, viCM.chan, HCOVI_LOCAL, hcovi_smode);
            }
            else
                hcovi->ConnectAnalog(viCM.slot, viCM.chan, HCOVI_LOCAL);

        }
        else if(abm == ev_VISettings::ABUS_OFF)
            hcovi->Disconnect(viCM.slot, viCM.chan);
    }
    
}

//This function will program either voltage or current depending on the channel mode
void ev_vi_set_force(int ev_chan, ev_VISettings *vis)
{
    ev_ChanMap        viCM;
    double            clampMax, clampMin;
    boolean           shouldSend = TRUE;

    if(vis == NULL)
    {
        printf("***ERROR*** - ev_vi_set_force(...): invalid ev_VISettings input\n");
        return;
    }
    ev_vi_get_chan_slot(ev_chan, &viCM); //convert enVision chan to instrument slot and chan
    if(!viCM.valid_chan_slot)
    {
        printf("***ERROR*** - ev_vi_set_force(...): cannot get VI slot/chan for %s\n",get_vi_chan_string(ev_chan));
        return;
    }
    if(viCM.slotType == TH_SLOT_OVI || viCM.slotType == TH_SLOT_VI16)
    {
        VI_RANGES  FRange, VRange, Clamp_Range;

        StiVi* ovi = (StiVi *)GetIDriverPointer(viCM.slotType);
        if (!ovi)
        {
            printf("***ERROR*** - ev_vi_set_force(...) cannot get ovi driver pointer\n"); 
            return; 
        }
        if(F_SPECIFIED(vis->ForceValue) || F_SPECIFIED(vis->ClampMax) || F_SPECIFIED(vis->ClampMin))
        {
            if(F_SPECIFIED(vis->ForceValue))
            {
                // force range
                if(vis->ForceMode == ev_VISettings::VOLTAGE)
                {
                    if(viCM.slotType == TH_SLOT_OVI)
                        FRange = VI_RANGE_16V;
                    else //VI16
                    {
                        if(F_SPECIFIED(vis->ForceRange))
                            FRange = ovi->GetVoltageRange ( viCM.slot, (double)vis->ForceRange);
                        else
                            shouldSend = ev_ovi_get_frange(&viCM, VI_MODE_VOLTAGE, &FRange);
                    }
                }
                else //current mode
                {
                    if(F_SPECIFIED(vis->ForceRange))
                        FRange = ovi->GetCurrentRange ( viCM.slot, (double)vis->ForceRange);
                    else
                        shouldSend = ev_ovi_get_frange(&viCM, VI_MODE_CURRENT, &FRange);
                }
            }
            else //force val is not specified - just clamps to be programmed
            {
                double fval;
                if(vis->ForceMode == ev_VISettings::VOLTAGE)
                {
                    if(viCM.slotType == TH_SLOT_OVI)
                        FRange = VI_RANGE_16V;
                    else if(!ev_ovi_get_frange(&viCM, VI_MODE_VOLTAGE, &FRange)) //VI16
                        shouldSend = FALSE;
                    if(!ev_ovi_get_fval(&viCM, VI_MODE_VOLTAGE, &fval))
                        shouldSend = FALSE;
                }
                else //current mode
                {
                    if(!ev_ovi_get_frange(&viCM, VI_MODE_CURRENT, &FRange))
                        shouldSend = FALSE;
                    if(!ev_ovi_get_fval(&viCM, VI_MODE_CURRENT, &fval))
                        shouldSend = FALSE;
                }
                vis->ForceValue = fval;
            }
            //clamps 
            if(F_SPECIFIED(vis->ClampMax) && F_SPECIFIED(vis->ClampMin))
            {
                clampMax = vis->ClampMax;
                clampMin = vis->ClampMin;   
                if(F_SPECIFIED(vis->MeasRange))
                {
                    if(vis->ForceMode == ev_VISettings::VOLTAGE)
                        Clamp_Range = vis->MeasRange > clampMax ? ovi->GetCurrentRange(viCM.slot,vis->MeasRange):
                                                                  ovi->GetCurrentRange(viCM.slot,clampMax);
                    else //ForceMode == CURRENT
                        Clamp_Range = VI_RANGE_16V;
                }
                else
                    Clamp_Range = VI_RANGE_AUTO;
            }
            //if specified either one of the clamps, set the other to the specified value but
            //opposite sign
            else if(F_SPECIFIED(vis->ClampMax) || F_SPECIFIED(vis->ClampMin))
            {
                if(F_SPECIFIED(vis->ClampMax))
                {
                    clampMax = FLOAT_ABSOLUTE(vis->ClampMax);
                    clampMin = -clampMax;
                }
                else
                {
                    clampMin = -FLOAT_ABSOLUTE(vis->ClampMin);
                    clampMax = -clampMin;
                }
                if(F_SPECIFIED(vis->MeasRange))
                {
                    if(vis->ForceMode == ev_VISettings::VOLTAGE)
                        Clamp_Range = vis->MeasRange > clampMax ? ovi->GetCurrentRange(viCM.slot,vis->MeasRange):
                                                                  ovi->GetCurrentRange(viCM.slot,clampMax);
                    else //ForceMode == CURRENT
                        Clamp_Range = VI_RANGE_16V;
                }
                else
                    Clamp_Range = VI_RANGE_AUTO;
            }
            else //not specifed any clamps, read all 3 back from the shadow ram
            {
                if(vis->ForceMode == ev_VISettings::VOLTAGE)
                {
                    if(!ev_ovi_get_clamps(&viCM,VI_MODE_VOLTAGE, &clampMin, &clampMax, &Clamp_Range))
                        shouldSend = FALSE;
                    //support cadence syntax set ps <pin> to fv measure i max <float>
                    if(F_SPECIFIED(vis->MeasRange))
                        Clamp_Range = vis->MeasRange > clampMax ? ovi->GetCurrentRange(viCM.slot,vis->MeasRange):
                                                                  ovi->GetCurrentRange(viCM.slot,clampMax);
                }
                else 
                    if(!ev_ovi_get_clamps(&viCM,VI_MODE_CURRENT, &clampMin, &clampMax, &Clamp_Range))
                        shouldSend = FALSE; 
                
            }
            if(vis->ForceMode == ev_VISettings::VOLTAGE)
                VRange = FRange;
            else //current
            {
                if(F_SPECIFIED(vis->MeasRange))
                    VRange = ovi->GetMeasureVoltageRange ( viCM.slot,vis->MeasRange);
                else if(!ev_ovi_get_meas_vrange(&viCM, &VRange))
                    shouldSend = FALSE;
            }
            if(shouldSend) //no error - let's program the instrument
            {
                if(vi_debug())
                {
                    printf("\novi->SetForce: \n\tSlot: %d\n\tChan: %d\n\tForce mode: %s"
                           "\n\tForce value: %f\n\tClamp max: %f\n\tClamp min: %f\n\tClamp range: %s\n\tForce range: %s\n\tBandwidth: VI_LOBAND",
                           viCM.slot, viCM.chan, get_mode_string(vis->ForceMode), vis->ForceValue, clampMax, clampMin, get_ovi_range_string(Clamp_Range),
                           get_ovi_range_string(FRange));
                    fflush(stderr);
                }
                if(vis->ForceMode == ev_VISettings::VOLTAGE)
                    ovi->SetVoltage(viCM.slot,viCM.chan, vis->ForceValue, clampMax, clampMin, Clamp_Range, VRange, VI_LOBAND); //VRange is force voltage range
                else if(vis->ForceMode == ev_VISettings::CURRENT)
                    ovi->SetCurrent(viCM.slot, viCM.chan, vis->ForceValue, clampMax, clampMin, FRange, VRange, VI_LOBAND); //VRange is measure voltage range
                 //This is a hack - Ken Spargo will revisit this issue for OVI/VI16
                if(F_SPECIFIED(vis->MeasRange)) 
                {
                    if(vis->MeasMode == ev_VISettings::VOLTAGE)
                        ev_ovi_set_meas_mode(&viCM, VI_MODE_VOLTAGE, ovi->GetMeasureVoltageRange ( viCM.slot,vis->MeasRange));
                    else
                        ev_ovi_set_meas_mode(&viCM, VI_MODE_CURRENT, Clamp_Range);   
                }
            }

        }//if(F_SPECIFIED(vis->ForceValue))
        else if(F_SPECIFIED(vis->MeasRange)) 
        {   
            VI_RANGES IRange;
            VI_RANGES MeasureRange;
            VI_CHANNEL_MODE fmode;
            double fval;

            if(viCM.slotType == TH_SLOT_OVI && vis->MeasMode == ev_VISettings::VOLTAGE)
                MeasureRange = VI_RANGE_16V;

            if(vis->MeasMode == ev_VISettings::CURRENT)
            {
                if(!ev_ovi_get_force_mode(&viCM, &fmode))
                    return;
                if(fmode == VI_MODE_VOLTAGE)
                {
                    if(!ev_ovi_get_clamps(&viCM,VI_MODE_VOLTAGE, &clampMin, &clampMax, &Clamp_Range))
                        return;
                    if(!ev_ovi_get_fval(&viCM,VI_MODE_VOLTAGE, &fval))
                        return;
                    if(!ev_ovi_get_frange(&viCM,VI_MODE_VOLTAGE, &VRange)) //VRange is FRange - force range
                        return;    
                }
                else
                    if(!ev_ovi_get_meas_vrange(&viCM, &VRange))
                        return;
            }
            else //measure mode is VOLTAGE
                if(!ev_ovi_get_meas_vrange(&viCM, &VRange))
                    return;
            if(vis->MeasRange == TR_AUTO_RANGE)
            {
                if(vis->MeasMode == ev_VISettings::VOLTAGE)
                {
                   MeasureRange = ovi->GetMeasureVoltageRange ( viCM.slot, EVr_AUTO_START_RANGE);
                   ovi->SetMeasure(viCM.slot, viCM.chan, VI_MODE_VOLTAGE, MeasureRange);
                   double v_range;
                   ev_vi_measure(ev_chan, ev_VISettings::VOLTAGE, (float*)&v_range);
                   v_range = (v_range < 0.0) ? v_range * -1.05 : v_range * 1.05;
                   MeasureRange = ovi->GetMeasureVoltageRange ( viCM.slot, v_range);
                         
                }
                else //MeasMode == CURRENT
                {
                    double i_range = EVr_AUTO_START_RANGE;
                    IRange = ovi->GetCurrentRange ( viCM.slot, i_range);
                    
                    for(int ii = 0; ii < 3; ii++)
                    {
                        if(fmode == VI_MODE_VOLTAGE)
                            ovi->SetVoltage(viCM.slot,viCM.chan, fval, clampMax, clampMin, IRange, VRange, VI_LOBAND);
                        else
                            ovi->SetCurrentRange(viCM.slot, viCM.chan, IRange, VRange); //VRange is measure voltage range      

                        float five_percent = i_range * 0.05;
                        //should there be a delay here????
                        ev_vi_measure(ev_chan, ev_VISettings::CURRENT, (float *)&i_range);
                        i_range = (i_range < 0.0) ? i_range * -1.05 : i_range * 1.05;
                                     
                        if(i_range > five_percent)
                        {
                            MeasureRange = ovi->GetCurrentRange ( viCM.slot, i_range);
                            break;
                        }
                        i_range = five_percent;
                        IRange = MeasureRange = ovi->GetCurrentRange ( viCM.slot, i_range);
                    }
                }
            }
            else
            {
                if(vis->MeasMode == ev_VISettings::VOLTAGE)
                    MeasureRange = ovi->GetVoltageRange ( viCM.slot, (double)vis->MeasRange);
                else
                    MeasureRange = ovi->GetCurrentRange ( viCM.slot, (double)vis->MeasRange);
            }
            
            if(vis->MeasMode == ev_VISettings::VOLTAGE)
            {
                
                if(vi_debug())
                {
                    printf("\novi->SetMeasure: \n\tSlot: %d\n\tChan: %d\n\tMeas mode: VOLTAGE\n\tMeasure range: %s\n\t",
                           viCM.slot, viCM.chan, get_ovi_range_string(MeasureRange));
                    fflush(stderr);
                }
                ovi->SetMeasure(viCM.slot, viCM.chan, VI_MODE_VOLTAGE, MeasureRange);
            }
            else
            {
                
                if(fmode == VI_MODE_VOLTAGE)
                {
                    if(clampMax > ovi->RangeMaximum(MeasureRange))
                        MeasureRange = ovi->GetCurrentRange ( viCM.slot, (double)clampMax);
                    if(vi_debug())
                    {
                        printf("\novi->SetVoltage(SetCurrentMeasureRange): \n\tSlot: %d\n\tChan: %d\n\tForce mode: %s"
                               "\n\tForce value: %f\n\tClamp max: %f\n\tClamp min: %f\n\tClamp range(measure range): %s\n\tForce range: %s\n\tBandwidth: VI_LOBAND",
                               viCM.slot, viCM.chan, get_mode_string((ev_VISettings::ev_VIMode)fmode), fval, clampMax, clampMin, get_ovi_range_string(MeasureRange),
                               get_ovi_range_string(VRange));
                        fflush(stderr);
                    }
                    ovi->SetVoltage(viCM.slot,viCM.chan, fval, clampMax, clampMin, MeasureRange, VRange, VI_LOBAND);
                }
                else
                {
                    if(vi_debug())
                    {
                        printf("\novi->SetCurrentRange: \n\tSlot: %d\n\tChan: %d\n\tMeas mode: CURRENT\n\tMeasure Current range: %s\n\tMeasure Voltage Range: %s\n",
                               viCM.slot, viCM.chan, get_ovi_range_string(MeasureRange), get_ovi_range_string(VRange));
                        fflush(stderr);
                    }
                    ovi->SetCurrentRange(viCM.slot, viCM.chan, MeasureRange, VRange);
                }
                //This is a hack - Ken Spargo will revisit this issue for OVI/VI16
                ev_ovi_set_meas_mode(&viCM, VI_MODE_CURRENT, MeasureRange);
            }
        }//else if(F_SPECIFIED(vis->MeasRange))
         
    }//valid ovi || vi16
    else if(viCM.slotType == TH_SLOT_HCOVI)
    {
        HCOVI_RANGES  FRange, Clamp_Range;
        StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
        if (!hcovi)
        {
            printf("***ERROR*** - ev_vi_set_force(...) cannot get hcovi driver pointer\n"); 
            return; 
        }
        if(F_SPECIFIED(vis->ForceValue))
        {
            HCOVI_RANGES hcoviFRange;
            // force range
            if(F_SPECIFIED(vis->ForceRange))
            {
                if(vis->ForceMode == ev_VISettings::VOLTAGE)
                        hcoviFRange = hcovi->GetVoltageRange((double)vis->ForceRange);
                else //Current mode
                        hcoviFRange = hcovi->GetCurrentRange((double)vis->ForceRange);;
                
            }
            else 
                hcoviFRange = HCOVI_RANGE_NO_CHANGE;
            
            //clamps 
            if(F_SPECIFIED(vis->ClampMax) && F_SPECIFIED(vis->ClampMin))
            {
                clampMax = vis->ClampMax;
                clampMin = vis->ClampMin; 
                if(F_SPECIFIED(vis->MeasRange))
                {
                    if(vis->ForceMode == ev_VISettings::VOLTAGE)
                        Clamp_Range = hcovi->GetCurrentRange(vis->MeasRange);
                    else //ForceMode == CURRENT
                        Clamp_Range = HCOVI_RANGE_8V;
                }
                else
                    Clamp_Range = HCOVI_RANGE_NO_CHANGE;
            }
            //if specified either one of the clamps, set the other to the specified value but
            //opposite sign
            else if(F_SPECIFIED(vis->ClampMax) || F_SPECIFIED(vis->ClampMin))
            {
                if(F_SPECIFIED(vis->ClampMax))
                {
                    clampMax = FLOAT_ABSOLUTE(vis->ClampMax);
                    clampMin = -clampMax;
                }
                else
                {
                    clampMin = -FLOAT_ABSOLUTE(vis->ClampMin);
                    clampMax = -clampMin;
                }
                if(F_SPECIFIED(vis->MeasRange))
                {
                    if(vis->ForceMode == ev_VISettings::VOLTAGE)
                        Clamp_Range = hcovi->GetCurrentRange(vis->MeasRange);
                    else //ForceMode == CURRENT
                        Clamp_Range = HCOVI_RANGE_8V;
                }
                else
                    Clamp_Range = HCOVI_RANGE_NO_CHANGE;
            }
            else //not specifed any clamps, read all 3 back from the shadow ram
            {
                if(vis->ForceMode == ev_VISettings::VOLTAGE)
                {
                    shouldSend = ev_hcovi_get_clamps(&viCM,HCOVI_MODE_VOLTAGE, &clampMin, &clampMax, &Clamp_Range);
                    //support cadence syntax set ps <pin> to fv measure i max <float>
                    if(F_SPECIFIED(vis->MeasRange))
                        Clamp_Range = hcovi->GetCurrentRange(vis->MeasRange);
                }
                else 
                    shouldSend = ev_hcovi_get_clamps(&viCM,HCOVI_MODE_CURRENT, &clampMin, &clampMax, &Clamp_Range); 
                    
            }
            if(!shouldSend)
                return;
            
            //program the instrument
            //all required parameters are expected to be set by now
            if(vi_debug())
            {
                printf("\nhcovi->SetForce: \n\tSlot: %d\n\tChan: %d\n\tForce mode: %s"
                       "\n\tForce value: %f\n\tClamp max: %f\n\tClamp min: %f\n\tClamp range: %s\n\tForce range: %s\n\tBandwidth: VI_LOBAND",
                       viCM.slot, viCM.chan, get_mode_string(vis->ForceMode), vis->ForceValue, clampMax, clampMin, get_hcovi_range_string(Clamp_Range),
                       get_hcovi_range_string(FRange));
                fflush(stderr);
            }
            if(vis->ForceMode == ev_VISettings::VOLTAGE)
                hcovi->SetVoltage(viCM.slot,viCM.chan, vis->ForceValue, clampMax, clampMin, Clamp_Range, FRange); 
            else if(vis->ForceMode == ev_VISettings::CURRENT)
                hcovi->SetCurrent(viCM.slot, viCM.chan, vis->ForceValue, clampMax, clampMin, FRange);
            //This is a hack - Ken Spargo will revisit this issue for OVI/VI16
            if(F_SPECIFIED(vis->MeasRange)) 
            {
                if(vis->MeasMode == ev_VISettings::VOLTAGE)
                    ev_hcovi_set_meas_mode(&viCM, HCOVI_MODE_VOLTAGE, hcovi->GetMeasureVoltageRange (vis->MeasRange));
                else
                    ev_hcovi_set_meas_mode(&viCM, HCOVI_MODE_CURRENT, Clamp_Range);   
            }
        }
        else if(F_SPECIFIED(vis->MeasRange)) 
        {   
            HCOVI_RANGES IRange;
            HCOVI_RANGES MeasureRange;
            HCOVI_CHANNEL_MODE fmode;
            double fval;

            if(vis->MeasMode == ev_VISettings::CURRENT)
            {
                if(!ev_hcovi_get_force_mode(&viCM, &fmode))
                    return;
                if(fmode == HCOVI_MODE_VOLTAGE)
                {
                    if(!ev_hcovi_get_clamps(&viCM,HCOVI_MODE_VOLTAGE, &clampMin, &clampMax, &Clamp_Range))
                        return;
                    if(!ev_hcovi_get_fval(&viCM,HCOVI_MODE_VOLTAGE, &fval))
                        return;
                }
            }
            if(vis->MeasRange == TR_AUTO_RANGE)
            {
                if(vis->MeasMode == ev_VISettings::VOLTAGE)
                {
                   MeasureRange = hcovi->GetMeasureVoltageRange (EVr_AUTO_START_RANGE);
                   hcovi->SetMeasure(viCM.slot, viCM.chan, HCOVI_MODE_VOLTAGE, MeasureRange);
                   double v_range;
                   ev_vi_measure(ev_chan, ev_VISettings::VOLTAGE, (float*)&v_range);
                   v_range = (v_range < 0.0) ? v_range * -1.05 : v_range * 1.05;
                   MeasureRange = hcovi->GetMeasureVoltageRange (v_range);
                         
                }
                else //MeasMode == CURRENT
                {
                    double i_range = EVr_AUTO_START_RANGE;
                    IRange = hcovi->GetCurrentRange (i_range);
                    
                    for(int ii = 0; ii < 3; ii++)
                    {
                        if(fmode == HCOVI_MODE_VOLTAGE)
                            hcovi->SetVoltage(viCM.slot,viCM.chan, fval, clampMax, clampMin, IRange, HCOVI_RANGE_NO_CHANGE);
                        else
//                            hcovi->SetCurrentRange(viCM.slot, viCM.chan, IRange);     NEED_REPLACE 

                        float five_percent = i_range * 0.05;
                        //should there be a delay here????
                        ev_vi_measure(ev_chan, ev_VISettings::CURRENT, (float *)&i_range);
                        i_range = (i_range < 0.0) ? i_range * -1.05 : i_range * 1.05;
                                     
                        if(i_range > five_percent)
                        {
                            MeasureRange = hcovi->GetCurrentRange (i_range);
                            break;
                        }
                        i_range = five_percent;
                        IRange = MeasureRange = hcovi->GetCurrentRange (i_range);
                    }
                }
            }
            else
            {
                if(vis->MeasMode == ev_VISettings::VOLTAGE)
                    MeasureRange = hcovi->GetVoltageRange ((double)vis->MeasRange);
                else
                    MeasureRange = hcovi->GetCurrentRange ((double)vis->MeasRange);
            }
            
            if(vis->MeasMode == ev_VISettings::VOLTAGE)
            {
                
                if(vi_debug())
                {
                    printf("\novi->SetMeasure: \n\tSlot: %d\n\tChan: %d\n\tMeas mode: VOLTAGE\n\tMeasure range: %s\n\t",
                           viCM.slot, viCM.chan, get_hcovi_range_string(MeasureRange));
                    fflush(stderr);
                }
                hcovi->SetMeasure(viCM.slot, viCM.chan, HCOVI_MODE_VOLTAGE, MeasureRange);
            }
            else //current measure mode
            {
                
                if(fmode == HCOVI_MODE_VOLTAGE)
                {
                    if(vi_debug())
                    {
                        printf("\novi->SetVoltage(SetCurrentMeasureRange): \n\tSlot: %d\n\tChan: %d\n\tForce mode: %s"
                               "\n\tForce value: %f\n\tClamp max: %f\n\tClamp min: %f\n\tClamp range(measure range): %s\n",
                               viCM.slot, viCM.chan, get_mode_string((ev_VISettings::ev_VIMode)fmode), fval, clampMax, clampMin, get_hcovi_range_string(MeasureRange));
                        fflush(stderr);
                    }
                    hcovi->SetVoltage(viCM.slot,viCM.chan, fval, clampMax, clampMin, MeasureRange);
                }
                else
                {
                    if(vi_debug())
                    {
                        printf("\novi->SetCurrentRange: \n\tSlot: %d\n\tChan: %d\n\tMeas mode: CURRENT\n\tMeasure Current range: %s\n",
                               viCM.slot, viCM.chan, get_hcovi_range_string(MeasureRange));
                        fflush(stderr);
                    }
//                    hcovi->SetCurrentRange(viCM.slot, viCM.chan, MeasureRange);  NEED_REPLACE
                }
                //This is a hack - Ken Spargo will revisit this issue for OVI/VI16
                ev_hcovi_set_meas_mode(&viCM, HCOVI_MODE_CURRENT, MeasureRange);
            }
        }//else if(F_SPECIFIED(vis->MeasRange))
         
    }
}
void ev_vi_get_chan_slot(int ev_chan, ev_ChanMap *chMap)
{
    
    unsigned short vi_chan;
    
    if(chMap != NULL)
    {
        if(ev_VI_TM::ValidOVI(ev_chan) || ev_VI_TM::ValidVI16(ev_chan))
        {
            StiVi* ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);
            if (!ovi)
            {
                printf("***ERROR*** - ev_vi_get_chan_slot(...) cannot get ovi driver pointer\n"); 
                return;
            }
            if(ev_VI_TM::ValidOVI(ev_chan))
            {
                vi_chan     = ev_VI_TM::GetOVIChan(ev_chan);
                chMap->slot = ovi->GetSlotFromPin(vi_chan,TH_SLOT_OVI);
                chMap->chan = ovi->GetChanFromPin(vi_chan,TH_SLOT_OVI);  
                chMap->slotType = TH_SLOT_OVI;
            }
            else if(ev_VI_TM::ValidVI16(ev_chan))
            {
                vi_chan = ev_VI_TM::GetVI16Chan(ev_chan);
                chMap->slot = ovi->GetSlotFromPin(vi_chan,TH_SLOT_VI16);
                chMap->chan = ovi->GetChanFromPin(vi_chan,TH_SLOT_VI16);
                chMap->slotType = TH_SLOT_VI16;
            }

            if(chMap->slot < 0 || chMap->chan < 0)
            {
                chMap->valid_chan_slot = FALSE;
                return;
            }
            chMap->valid_chan_slot = TRUE;          
        }
        else if(ev_VI_TM::ValidHCOVI(ev_chan))
        {
            StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
            if (!hcovi)
            {
                printf("***ERROR*** - ev_vi_get_chan_slot(...) cannot get hcovi driver pointer\n"); 
                return;
            }
            vi_chan     = ev_VI_TM::GetHCOVIChan(ev_chan);
            chMap->slot = hcovi->GetSlotFromPin(vi_chan,TH_SLOT_HCOVI);
            chMap->chan = hcovi->GetChanFromPin(vi_chan,TH_SLOT_HCOVI);  
            chMap->slotType = TH_SLOT_HCOVI;
            if(chMap->slot < 0 || chMap->chan < 0)
            {
                chMap->valid_chan_slot = FALSE;
                return;
            }
            chMap->valid_chan_slot = TRUE;          
        }
    }
    else
        printf("***ERROR*** - ev_vi_get_chan_slot(...): invalid channel map\n");
}

boolean ev_ovi_get_frange(ev_ChanMap *viCM, VI_CHANNEL_MODE fmode, VI_RANGES *fRange)
{
    boolean flag = FALSE;
    ViHardwareStatus *hs = NULL;
    StiViBoard       *board = NULL; 

    if(fRange == NULL || viCM == NULL)
        return FALSE;

    if(!viCM->valid_chan_slot)
    {
        printf("***ERROR*** - ev_ovi_get_frange(): cannot get VI slot/chan\n");
        return FALSE;
    }

    StiVi* ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);
    if (!ovi)
    {
        printf("***ERROR*** - ev_vi_get_frange(...) cannot get ovi driver pointer\n"); 
        return flag;
    }
    board = ovi->GetBoard(viCM->slot);
    if (board)
    {
        hs = board->GetHs();
        if(hs)
        {
            if(fmode == hs->channelStatus[viCM->chan-1].m_mode)
            {
                *fRange = hs->channelStatus[viCM->chan-1].m_range;
                flag = TRUE;
            }
        }
        else
            printf("***ERROR*** - ev_vi_get_frange(...) cannot get hardware status\n"); 
    }
    else
        printf("***ERROR*** - ev_vi_get_frange(...) cannot get board data\n"); 
    return flag;
}

boolean ev_ovi_get_fval(ev_ChanMap *viCM, VI_CHANNEL_MODE fmode,  double *fval)
{
    boolean flag = FALSE;
    ViHardwareStatus *hs = NULL;
    StiViBoard       *board = NULL; 

    if(fval == NULL || viCM == NULL)
        return FALSE;
    
    if(!viCM->valid_chan_slot)
    {
        printf("***ERROR*** - ev_ovi_get_fval(): cannot get VI slot/chan\n");
        return flag;
    }
    
    StiVi* ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);
    if (!ovi)
    {
        printf("***ERROR*** - ev_vi_get_frange(...) cannot get ovi driver pointer\n"); 
        return flag;
    }
    board = ovi->GetBoard(viCM->slot);
    if (board)
    {
        hs = board->GetHs();
        if(hs)
        {
            if(fmode == hs->channelStatus[viCM->chan-1].m_mode)
            {
                *fval = hs->channelStatus[viCM->chan-1].m_forceDac;
                flag = TRUE;
            }
            else
                printf("***ERROR*** - ev_vi_get_fval(...) force mode mismatch: expected: %s, actual: %s\n", 
                       get_mode_string((ev_VISettings::ev_VIMode)fmode),
                       get_mode_string((ev_VISettings::ev_VIMode)hs->channelStatus[viCM->chan-1].m_mode)) ;
        }
        else
            printf("***ERROR*** - ev_vi_get_fval(...) cannot get hardware status\n"); 
    }
    else
        printf("***ERROR*** - ev_vi_get_fval(...) cannot get board data\n"); 
    return flag;
}


boolean ev_hcovi_get_fval(ev_ChanMap *viCM, HCOVI_CHANNEL_MODE fmode,  double *fval)
{
    boolean flag = FALSE;
    HcoviHardwareStatus *hs = NULL;
    StiHcoviBoard       *board = NULL; 

    if(fval == NULL || viCM == NULL)
        return FALSE;

    if(!viCM->valid_chan_slot)
    {
        printf("***ERROR*** - ev_hcovi_get_fval(): cannot get VI slot/chan\n");
        return FALSE;
    }

    
    StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
    if (!hcovi)
    {
        printf("***ERROR*** - ev_hcovi_get_frange(...) cannot get hcovi driver pointer\n"); 
        return flag;
    }
    board = hcovi->GetBoard(viCM->slot);
    if (board)
    {
        hs = board->GetHs();
        if(hs)
        {
            if(fmode == hs->channelStatus[viCM->chan-1].mode)
            {
                *fval = hs->channelStatus[viCM->chan-1].forceDac;
                flag = TRUE;
            }
            else
                printf("***ERROR*** - ev_hcovi_get_fval(...) force mode mismatch: expected: %s, actual: %s\n", 
                       get_mode_string((ev_VISettings::ev_VIMode)fmode),
                       get_mode_string((ev_VISettings::ev_VIMode)hs->channelStatus[viCM->chan-1].mode)) ;
        }
        else
            printf("***ERROR*** - ev_hcovi_get_fval(...) cannot get hardware status\n"); 
    }
    else
        printf("***ERROR*** - ev_hcovi_get_fval(...) cannot get board data\n"); 
    return flag;
}


boolean ev_ovi_get_meas_vrange(ev_ChanMap *viCM, VI_RANGES *vRange)
{
    boolean flag = FALSE;
    
    if(vRange == NULL || viCM == NULL)
        return FALSE;

    if(!viCM->valid_chan_slot)
    {
        printf("***ERROR*** - ev_ovi_get_meas_vrange(): cannot get VI slot/chan\n");
        return FALSE;
    }

    
    StiVi* ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);
    if (!ovi)
    {
        printf("***ERROR*** - ev_vi_get_meas_vrange(...) cannot get ovi driver pointer\n"); 
        return flag;
    }
    StiViBoard *board = ovi->GetBoard(viCM->slot);
    if (board)
    {
        ViHardwareStatus *hs = board->GetHs();
        if(hs)
        {
            *vRange = hs->channelStatus[viCM->chan-1].m_measureRange;
            flag = TRUE;
            
        }
        else
            printf("***ERROR*** - ev_vi_get_meas_vrange(...) cannot get ovi hardware status\n"); 
    }
    else
        printf("***ERROR*** - ev_vi_get_meas_vrange(...) cannot get ovi board data\n"); 

    return flag;
}
/*
boolean ev_hcovi_get_meas_vrange(ev_ChanMap *viCM, HCOVI_RANGES *vRange)
{
    boolean flag = FALSE;

    StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
    if (!hcovi)
    {
        printf("***ERROR*** - ev_vi_get_meas_vrange(...) cannot get hcovi driver pointer\n"); 
        return flag;
    }
    StiHcoviBoard *board = hcovi->GetBoard(viCM->slot);
    if (board)
    {
        HcoviHardwareStatus *hs = board->GetHs();
        if(hs)
        {
            *vRange = hs->channelStatus[viCM->chan-1].measureRange;
            flag = TRUE;
            
        }
        else
            printf("***ERROR*** - ev_vi_get_meas_vrange(...) cannot get hcovi hardware status\n"); 
    }
    else
        printf("***ERROR*** - ev_vi_get_meas_vrange(...) cannot get hcovi board data\n"); 

    return flag;
}
*/
boolean ev_ovi_get_force_mode(ev_ChanMap *viCM, VI_CHANNEL_MODE *fmode)
{
    boolean flag = FALSE;
    ViHardwareStatus *hs = NULL;
    StiViBoard       *board = NULL; 

    if(fmode == NULL || viCM == NULL)
        return FALSE;
    
    StiVi* ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);
    
    if(!viCM->valid_chan_slot)
    {
        printf("***ERROR*** - ev_vi_get_settings(): cannot get VI slot/chan\n");
        return FALSE;
    }

    
    if (!ovi)
    {
        printf("***ERROR*** - ev_ovi_get_force_mode(...) cannot get ovi driver pointer\n"); 
        return flag;
    }
    board = ovi->GetBoard(viCM->slot);
    if (board)
    {
        hs = board->GetHs();
        if(hs)
        {
            *fmode = hs->channelStatus[viCM->chan-1].m_mode;
            flag = TRUE;
        }
        else
            printf("***ERROR*** - ev_ovi_get_force_mode(...) cannot get hardware status\n"); 
    }
    else
        printf("***ERROR*** - ev_ovi_get_force_mode(...) cannot get board data\n"); 
    return flag;
}

boolean ev_hcovi_get_force_mode(ev_ChanMap *viCM, HCOVI_CHANNEL_MODE *fmode)
{
    boolean flag = FALSE;
    HcoviHardwareStatus *hs = NULL;
    StiHcoviBoard       *board = NULL; 

    if(fmode == NULL || viCM == NULL)
        return FALSE;

    if(!viCM->valid_chan_slot)
    {
        printf("***ERROR*** - ev_vi_get_settings(): cannot get VI slot/chan\n");
        return FALSE;
    }

    
    StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
    if (!hcovi)
    {
        printf("***ERROR*** - ev_hcovi_get_force_mode(...) cannot get ovi driver pointer\n"); 
        return flag;
    }
    board = hcovi->GetBoard(viCM->slot);
    if (board)
    {
        hs = board->GetHs();
        if(hs)
        {
            *fmode = hs->channelStatus[viCM->chan-1].mode;
            flag = TRUE;
        }
        else
            printf("***ERROR*** - ev_hcovi_get_force_mode(...) cannot get hardware status\n"); 
    }
    else
        printf("***ERROR*** - ev_hcovi_get_force_mode(...) cannot get board data\n"); 
    return flag;
}
boolean ev_ovi_get_clamps(ev_ChanMap *viCM, VI_CHANNEL_MODE fmode, double *clamp_lo, double *clamp_hi, VI_RANGES *clamp_range)
{
    boolean flag = FALSE;
    ViHardwareStatus *hs = NULL;
    StiViBoard       *board = NULL; 
    
    if(clamp_lo == NULL || clamp_hi == NULL || clamp_range == NULL || viCM == NULL)
        return FALSE;

    if(!viCM->valid_chan_slot)
    {
        printf("***ERROR*** - ev_ovi_get_clamps(): cannot get VI slot/chan\n");
        return FALSE;
    }  
    
    StiVi* ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);
    if (!ovi)
    {
        printf("***ERROR*** - ev_vi_get_clamps(...) cannot get ovi driver pointer\n"); 
        return flag;
    }
    board = ovi->GetBoard(viCM->slot);
    if (board)
    {
        hs = board->GetHs();
        if(hs)
        {
            if(fmode == hs->channelStatus[viCM->chan-1].m_mode)
            {
                *clamp_hi = hs->channelStatus[viCM->chan-1].m_clampADac;
                *clamp_lo = hs->channelStatus[viCM->chan-1].m_clampBDac;
                *clamp_range = hs->channelStatus[viCM->chan-1].m_clampRange;     
                flag = TRUE;
            }
        }
        else
            printf("***ERROR*** - ev_vi_get_clamps(...) cannot get hardware status\n"); 
    }
    else
        printf("***ERROR*** - ev_vi_get_clamps(...) cannot get board data\n"); 

    return flag;
}

boolean ev_hcovi_get_clamps(ev_ChanMap *viCM, HCOVI_CHANNEL_MODE fmode, double *clamp_lo, double *clamp_hi, HCOVI_RANGES *clamp_range)
{
    boolean flag = FALSE;
    HcoviHardwareStatus *hs = NULL;
    StiHcoviBoard       *board = NULL; 
    
    if(clamp_lo == NULL || clamp_hi == NULL || clamp_range == NULL || viCM == NULL)
        return FALSE;

    if(!viCM->valid_chan_slot)
    {
        printf("***ERROR*** - ev_hcovi_get_clamps(): cannot get VI slot/chan\n");
        return FALSE;
    }  

    
    StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
    if (!hcovi)
    {
        printf("***ERROR*** - ev_vi_get_clamps(...) cannot get ovi driver pointer\n"); 
        return flag;
    }
    board = hcovi->GetBoard(viCM->slot);
    if (board)
    {
        hs = board->GetHs();
        if(hs)
        {
            if(fmode == hs->channelStatus[viCM->chan-1].mode)
            {
                *clamp_hi = hs->channelStatus[viCM->chan-1].clampHiDac;
                *clamp_lo = hs->channelStatus[viCM->chan-1].clampLoDac;
                *clamp_range = hs->channelStatus[viCM->chan-1].clampRange; 
                flag = TRUE;
            }
        }
        else
            printf("***ERROR*** - ev_vi_get_clamps(...) cannot get hardware status\n"); 
    }
    else
        printf("***ERROR*** - ev_vi_get_clamps(...) cannot get board data\n"); 

    return flag;
}

int ev_vi_measure(int ev_chan, ev_VISettings::ev_VIMode meas_mode,float *res, int samples, double period)
{
    int sts = -1;
    double tmp;

    if(res == NULL)
        return sts;
    
    ev_ChanMap viCM;
    ev_vi_get_chan_slot(ev_chan, &viCM); //convert enVision chan to instrument slot and chan 

    if(!viCM.valid_chan_slot)
    {
        printf("***ERROR*** - ev_vi_measure(): cannot get VI slot/chan\n");
        return sts;
    }  

    if(viCM.slotType == TH_SLOT_OVI || viCM.slotType == TH_SLOT_VI16)
    {

        StiVi* ovi = (StiVi *)GetIDriverPointer(viCM.slotType);
        if (!ovi)
        {
            printf("***ERROR*** - ev_vi_measure(...) cannot get ovi driver pointer\n"); 
            return sts;
        }
        if(meas_mode == ev_VISettings::VOLTAGE)
        {
            if(I_SPECIFIED(samples))
            {
                if(F_SPECIFIED(period))
                    tmp = ovi->MeasureAverageVoltage(viCM.slot, viCM.chan, samples, period);
                else
                    tmp = ovi->MeasureAverageVoltage(viCM.slot, viCM.chan, samples);
                sts = 0;
            }
            else
                sts = (int)ovi->MeasureVoltage(viCM.slot, viCM.chan, &tmp);
        }
        else if(meas_mode == ev_VISettings::CURRENT)
        {
           if(I_SPECIFIED(samples))
           {
               if(F_SPECIFIED(period))
                   tmp = ovi->MeasureAverageCurrent(viCM.slot, viCM.chan, samples, period);
               else
                   tmp = ovi->MeasureAverageCurrent(viCM.slot, viCM.chan, samples);
               sts = 0;
           }
           else
                sts = (int)ovi->MeasureCurrent(viCM.slot, viCM.chan, &tmp); 
        }
    }
    else if(viCM.slotType == TH_SLOT_HCOVI)
    {

        StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
        if (!hcovi)
        {
            printf("***ERROR*** - ev_vi_measure(...) cannot get hcovi driver pointer\n"); 
            return sts;
        }

        if(meas_mode == ev_VISettings::VOLTAGE)
        {
            if(F_SPECIFIED(samples))
            {
                if(F_SPECIFIED(period))
                    tmp = hcovi->MeasureAverageVoltage(viCM.slot, viCM.chan, HCOVI_RANGE_NO_CHANGE, samples, period);
                else
                    tmp = hcovi->MeasureAverageVoltage(viCM.slot, viCM.chan, HCOVI_RANGE_NO_CHANGE, samples);
            }
            else
                tmp = (int)hcovi->MeasureVoltage(viCM.slot, viCM.chan, HCOVI_RANGE_NO_CHANGE);
            sts = 0;
        }
        else if(meas_mode == ev_VISettings::CURRENT)
        {
           if(F_SPECIFIED(samples))
           {
               if(F_SPECIFIED(period))
                   tmp = hcovi->MeasureAverageCurrent(viCM.slot, viCM.chan, samples, period);
               else
                   tmp = hcovi->MeasureAverageCurrent(viCM.slot, viCM.chan, samples);
           }
           else
                tmp = (int)hcovi->MeasureCurrent(viCM.slot, viCM.chan); 
           sts = 0;
        }
    }

    if(vi_debug())
        printf("\n\t\tMeasured data     : %f\n",tmp);        
    *res = (float)tmp;
     
    return sts; 
}

/* This function is a hack to OVI/VI hardware status */
boolean ev_ovi_set_meas_mode(ev_ChanMap *viCM, VI_CHANNEL_MODE mode, VI_RANGES range)
{
    boolean flag = FALSE;
    ViHardwareStatus *hs = NULL;
    StiViBoard       *board = NULL; 

    if(viCM == NULL)
        return FALSE;

    if(!viCM->valid_chan_slot)
    {
        printf("***ERROR*** - ev_ovi_set_meas_mode(): cannot get VI slot/chan\n");
        return FALSE;
    }  
    
    StiVi* ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);
    if (!ovi)
    {
        printf("***ERROR*** - set_vi_meas_mode(...) cannot get ovi driver pointer\n"); 
        return flag;
    }
    board = ovi->GetBoard(viCM->slot);
    if (board)
        board->ShadowSetMeasure(viCM->chan - 1, mode, range); //chan needs to minus 1 to access the internal chan array
    else
        printf("***ERROR*** - set_vi_meas_mode(...) cannot get board data\n"); 
    return flag;
}

/* This function is a hack to OVI/VI hardware status */
boolean ev_hcovi_set_meas_mode(ev_ChanMap *viCM, HCOVI_CHANNEL_MODE mode, HCOVI_RANGES range)
{
    boolean flag = FALSE;
    HcoviHardwareStatus *hs = NULL;
    StiHcoviBoard       *board = NULL; 

    if(viCM == NULL)
        return FALSE;
    
    StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);

    if(!viCM->valid_chan_slot)
    {
        printf("***ERROR*** - ev_hcovi_set_meas_mode(): cannot get VI slot/chan\n");
        return FALSE;
    }  

    if (!hcovi)
    {
        printf("***ERROR*** - set_vi_meas_mode(...) cannot get ovi driver pointer\n"); 
        return flag;
    }
    board = hcovi->GetBoard(viCM->slot);
    if (board)
        board->ShadowSetMeasure(viCM->chan - 1, mode, range); //chan needs to minus 1 to access the internal chan array
    else
        printf("***ERROR*** - set_vi_meas_mode(...) cannot get board data\n"); 
    return flag;
}



















