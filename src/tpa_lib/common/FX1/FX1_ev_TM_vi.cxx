#include <limits.h>
#include "IDrivers.h"
#include "Sequencer.h"
#include "InitTester.h"
#include "rtts_macros.h"
#include <ev_TM_vi.hxx>

#if defined(TPA) || defined(TPA_SIM)
#include <tpa_context.h>
// Ovi and HCOvi should not be in the same file! - Frank Fuentes
// Had to undefine some things to avoid conflicts
#include "Ovi/OviIDriver.h" // for CBITS
#undef FORCE_DAC_BASE
#undef CLAMP_DAC_BASE
#include "Hcovi/HcoviIDriver.h" // for RELAY_FORCE
#undef FORCE_DAC_BASE
#undef CLAMP_DAC_BASE

#define EVr_AUTO_DEF_VRANGE     16.0
#define EVr_AUTO_START_RANGE    200e-3      /* default starting current range for TR_AUTO_RANGE */


struct ev_ChanMap{
    int slot;
    int chan;
    TESTHEAD_SLOT_TYPE slotType;
    boolean valid_chan_slot;
    ev_ChanMap(){valid_chan_slot = FALSE;} 
};

//debug functions
const char *get_action_string(ev_VIAction action);
const char *get_mode_string(ev_VISettings::ev_VIMode mode);
const char *get_gate_string(ev_VISettings::ev_VIGate gate);
const char *get_connect_string(ev_VISettings::ev_VIConnectMode con);
const char *get_abus_string(ev_VISettings::ev_VIAbusMode abm);
const char *get_switch_mode_string(ev_VISettings::ev_VISwitchMode sm);
const char *get_bandwidth_string(ev_VISettings::ev_VIBandwidth bw);
char *get_vi_chan_string(int ev_chan);
const char *get_ovi_range_string(VI_RANGES range);
const char *get_hcovi_range_string(HCOVI_RANGES range);
void  vi_action_execute_dump(evTestCh *chanList, unsigned short chanNum, ev_VIAction action, 
                                ev_VISettings *vis, float *measurement, boolean wait = TRUE);
void print_ev_VISettings(ev_VISettings *vis);

//VI functions
void ev_vi_gate(int ev_chan, ev_VISettings::ev_VIGate gate);
void ev_vi_connect(int ev_chan, ev_VISettings::ev_VIConnectMode cm, ev_VISettings::ev_VISwitchMode sm);
void ev_vi_connect_analog_bus(int ev_chan, ev_VISettings::ev_VIAbusMode abm, ev_VISettings::ev_VISwitchMode sm);
void ev_vi_get_chan_slot(int ev_chan, ev_ChanMap *chMap=NULL);
void ev_vi_set_force(int ev_chan, ev_VISettings *vis=NULL);
boolean ev_ovi_get_frange(ev_ChanMap *viCM, VI_CHANNEL_MODE fmode, VI_RANGES *frange=NULL);
boolean ev_hcovi_get_frange(ev_ChanMap *viCM, HCOVI_CHANNEL_MODE fmode, HCOVI_RANGES *fRange);
boolean ev_ovi_get_clamps(ev_ChanMap *viCM, VI_CHANNEL_MODE fmode, double *clamp_lo=NULL, double *clamp_hi=NULL, VI_RANGES *clamp_range=NULL);
boolean ev_hcovi_get_clamps(ev_ChanMap *viCM, HCOVI_CHANNEL_MODE fmode, double *clamp_lo, double *clamp_hi, HCOVI_RANGES *clamp_range);
int ev_vi_measure(int ev_chan, ev_VISettings::ev_VIMode meas_mode, float *res=NULL, int samples=1, double period=TR_NO_FLOAT);
int ev_vi_get_settings(int ev_chan, ev_VISettings *vis);
boolean ev_ovi_get_fval(ev_ChanMap *viCM, VI_CHANNEL_MODE fmode, double *fval, bool bSuppress);
boolean ev_hcovi_get_fval(ev_ChanMap *viCM, HCOVI_CHANNEL_MODE fmode,  double *fval, bool bSuppress);
boolean ev_hcovi_get_measure_mode(ev_ChanMap *viCM, HCOVI_CHANNEL_MODE *meas_mode);
// Moved these definitions to the header file
// boolean ev_vi_cbit( int ev_chan, int command );
// int ev_vi_get_cbit( int ev_chan );
boolean ev_fpga_cbit( int reg, int data );
boolean ev_DVM_connect (evTestCh *chanList, unsigned short chanNum);
boolean ev_DVM_disconnect (evTestCh *chanList, unsigned short chanNum);
void ev_vi_set_compensation(int ev_chan, float capValue, float compIRange, float gain, float timeConst);
void ev_vi_set_parallel(int ev_masterChan, unsigned int *slaveChans, unsigned short chanNum, ev_VISettings::ev_VIParallelMode parallelMode);

VI_POWER_SEQ ev_VI_TM::ViSeq[MAX_VI];
int ev_VI_TM::chan_num;
//VI_POWER_SEQ ev_VI_TM::OviSeq[MAX_OVI_CHAN + 1];
//VI_POWER_SEQ ev_VI_TM::Vi16Seq[MAX_VI16_CHAN + 1];
//VI_POWER_SEQ ev_VI_TM::Vi16BSeq[MAX_VI16B_CHAN + 1];
EXEC_ORDER   ev_VI_TM::ViExecOrder;
//EXEC_ORDER   ev_VI_TM::OviExecOrder;
//EXEC_ORDER   ev_VI_TM::Vi16ExecOrder;
//EXEC_ORDER   ev_VI_TM::Vi16BExecOrder;

static int OVIFirst = -1;
static int OVILast = -1;
static void CheckOVIFirst()
{
    if (OVIFirst < 0) {
        UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
        int ResTypeOVI = mgr->GetResourceType("OVI");
        OVIFirst = mgr->GetFirstResource(ResTypeOVI);
        int nres = mgr->GetResourceNum(ResTypeOVI);
        OVILast = OVIFirst + nres - 1;
    }
}

static int VI16First = -1;
static int VI16Last = -1;
static void CheckVI16First()
{
    if (VI16First < 0) {
        UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
        int ResTypeVI16 = mgr->GetResourceType("VI16");
        VI16First = mgr->GetFirstResource(ResTypeVI16);
        int nres = mgr->GetResourceNum(ResTypeVI16);
        VI16Last = VI16First + nres - 1;
    }
}

static int VI16BFirst = -1;
static int VI16BLast = -1;
static void CheckVI16BFirst()
{
    if (VI16BFirst < 0) {
        UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
        int ResTypeVI16B = mgr->GetResourceType("VI16B");
        VI16BFirst = mgr->GetFirstResource(ResTypeVI16B);
        int nres = mgr->GetResourceNum(ResTypeVI16B);
        VI16BLast = VI16BFirst + nres - 1;
    }
}

static int HCOVIFirst = -1;
static int HCOVILast = -1;
static void CheckHCOVIFirst()
{
    if (HCOVIFirst < 0) {
        UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
        int ResTypeHCOVI = mgr->GetResourceType("HCOVI");
        HCOVIFirst = mgr->GetFirstResource(ResTypeHCOVI);
        int nres = mgr->GetResourceNum(ResTypeHCOVI);
        HCOVILast = HCOVIFirst + nres - 1;
    }
}

boolean ev_VI_TM::ValidOVI(int chan)
{
    if (OVIFirst < 0) CheckOVIFirst();
    return ((chan >= OVIFirst) && (chan <= OVILast)) ? TRUE : FALSE;
}

boolean ev_VI_TM::ValidVI16(int chan)
{
    if (OVIFirst < 0) CheckOVIFirst();
    return ((chan >= VI16First) && (chan <= VI16Last)) ? TRUE : FALSE;
}

boolean ev_VI_TM::ValidVI16B(int chan)
{
    if (OVIFirst < 0) CheckOVIFirst();
    return ((chan >= OVIFirst) && (chan <= OVILast)) ? TRUE : FALSE;
}

boolean ev_VI_TM::ValidHCOVI(int chan)
{
    if (OVIFirst < 0) CheckOVIFirst();
    return ((chan >= HCOVIFirst) && (chan <= HCOVILast)) ? TRUE : FALSE;
}

unsigned short ev_VI_TM::GetOVIChan(int chan)
{
    if (OVIFirst < 0) CheckOVIFirst();
     return chan - OVIFirst + 1;
}

unsigned short ev_VI_TM::GetVI16Chan(int chan)
{
    if (VI16First < 0) CheckVI16First();
     return chan - VI16First + 1;
}

unsigned short ev_VI_TM::GetVI16BChan(int chan)
{
    if (VI16BFirst < 0) CheckVI16BFirst();
     return chan - VI16BFirst + 1;
}

unsigned short ev_VI_TM::GetHCOVIChan(int chan)
{
    if (HCOVIFirst < 0) CheckHCOVIFirst();
     return chan - HCOVIFirst + 1;
}

int ev_VI_TM::GetFirstOVIChan()
{
    if (OVIFirst < 0) CheckOVIFirst();
     return OVIFirst;
}
void ev_VI_TM::SetupVIChannels(int pins)
{
    // Initially reset all the boards
    StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
    if ((EV_IsPin(pins) == 0) && (EV_IsGroup(pins) == 0))
	{
        hcovi->ParallelReset();
		hcovi->GateOff(); // This will gate off all the channels
	}
    else
    {
        evTestCh ev_chan;
        TPAChannelIterator Loop(pins, TRUE);
        ev_ChanMap viCM;
        while ((ev_chan = Loop.Next()) != TR_NULL_PIN) 
        {
            if ( ValidHCOVI(ev_chan) ) 
            {
                ev_vi_get_chan_slot(ev_chan, &viCM); //convert enVision chan to instrument slot and chan
                if(viCM.valid_chan_slot)
				{
                    hcovi->ParallelReset(viCM.slot, viCM.chan);
                    hcovi->GateOff(viCM.slot, viCM.chan);
				}
            }
        }
    }
    
    // Set the parallel configuration
    for (int kk = 0; kk < EV_DIM(cxt -> CompositePowerVI); kk++) {	
		unsigned int num_slave_channels = 0;
		evTestCh   vi_channel_list[MAX_VI];
		ev_VISettings vis1;
		unsigned int channel_num = 1;

		if (cxt -> CompositePowerVI[kk] > 1) {
            int hcovi_channel = HCOVIFirst + kk;
			vi_channel_list[0] = hcovi_channel;
			int instrument_channel = (kk % 8) + 1;
			for(int zz = 0; zz < ( cxt->CompositePowerVI[kk] - 1); zz++){ // loop for slaves channels only
				vis1.ParallelData.SlaveChans[zz] =  ++instrument_channel; 
				num_slave_channels++;
			}
	    vis1.ParallelMode = ev_VISettings::CONNECT_PARALLEL;
	    vis1.ParallelData.ChanNum = num_slave_channels;
	    ev_vi_action_execute(vi_channel_list, channel_num, VI_SET, &vis1, NULL, FALSE);
		}
    }
}

void ev_VI_TM::ResetPowerSupplies(int pins)
{
    evTestCh vi_chan;
    evTestCh vi_chan_list[MAX_VI];
    int chan_num = 0;
    
    TPAChannelIterator Loop(pins, TRUE);
    while ((vi_chan = Loop.Next()) != TR_NULL_PIN) {
        if ( ev_VI_TM::ValidVI(vi_chan) ) {
			vi_chan_list[chan_num] = vi_chan;
			chan_num++;
		}
    }
    ev_VISettings vis;
    vis.ForceMode  = ev_VISettings::VOLTAGE;
    vis.ForceValue = 0.0;
    vis.Gate       = ev_VISettings::GATE_OFF;
    vis.ConnectMode = ev_VISettings::DISCONNECTED;
    
    ev_vi_action_execute(vi_chan_list, chan_num, VI_SET, &vis, NULL, FALSE);
}

ev_VISettings::ev_VISettings()
{
    Init();
}
void ev_VISettings::Init()
{
        
        ForceMode               = (ev_VIMode)TR_NO_INT;    
        MeasMode                = (ev_VIMode)TR_NO_INT;    
        ForceValue              = TR_NO_FLOAT;   
        ForceRange              = TR_NO_FLOAT;   
        ClampMin                = TR_NO_FLOAT;     
        ClampMax                = TR_NO_FLOAT;     
        ClampRange              = TR_NO_FLOAT;   
        MeasRange               = TR_NO_FLOAT;    
        MeasAverage             = TR_NO_INT;  
        MeasDelay               = TR_NO_FLOAT;  
        MeasPeriod              = TR_NO_FLOAT;
        CapValue                = TR_NO_FLOAT;
        CompIRange              = TR_NO_FLOAT;
        Gain                    = TR_NO_FLOAT;
        TimeConst               = TR_NO_FLOAT;
        ParallelMode            = (ev_VIParallelMode)TR_NO_INT;
        ParallelData.ChanNum    = 0;
        Gate                    = (ev_VIGate)TR_NO_INT;
        ConnectMode             = (ev_VIConnectMode)TR_NO_INT;
        AbusMode                = (ev_VIAbusMode)TR_NO_INT; 
        SwitchMode              = (ev_VISwitchMode)TR_NO_INT;
        Bandwidth               = (ev_VIBandwidth)TR_NO_INT;
}
ev_VI_TM::ev_VI_TM(): Flags(0)
{
    InitSWSequence();
}

void ev_VI_TM::InitSWSequence()
{
    //HCOVI
    chan_num = 0;
    for (int i = 0; i < MAX_VI; i++)
    {
        ViSeq[i].valid               = 0;
        ViSeq[i].pin                 = -1;
        ViSeq[i].target.slot         = 0;
        ViSeq[i].target.chan         = 0;
        ViSeq[i].target.val          = TR_NO_FLOAT;
        ViSeq[i].target.step_size    = TR_NO_FLOAT;
        ViSeq[i].target.step_delay   = 0.0;
        ViSeq[i].done                = FALSE;
    }  
}

void ev_VI_TM::ForceSeqVoltage(evTestCh ev_chan, float ForceValue,int32 instance)
{
    
    if(ev_VI_TM::ValidVI(ev_chan))
    {
        if(Flags & ev_VI_SeqExecAbort)
            return;

        int idx = 0;
        while(idx < chan_num)
        {
            if(ViSeq[idx].ev_chan == ev_chan)
            {
                if(ViSeq[idx].valid & SEQ_TARGET_V_VALID)
                {
                    fprintf(stderr, "Power Ramp: Duplicate Channel - %d.\n", (int)ev_chan);
                    InitSWSequence();
                    SetFlag(ev_VI_SeqExecAbort);
                    return;
                }
                break;
            }
            idx++;
        }
        /* set pin */
        if(ViSeq[idx].pin == -1)
           ViSeq[idx].pin = instance;
        ev_ChanMap viCM;
        ev_vi_get_chan_slot(ev_chan, &viCM); //convert enVision chan to instrument slot and chan
        if(viCM.valid_chan_slot)
        {
            ViSeq[idx].ev_chan = ev_chan;
            ViSeq[idx].target.chan = viCM.chan;
            ViSeq[idx].target.slot = viCM.slot;
            /* set the target valid and save the value */
            ViSeq[idx].target.val = ForceValue;
            ViSeq[idx].valid |= SEQ_TARGET_V_VALID;
            SetFlag(ev_VI_Seq);
        }
        if(idx == chan_num) //new channel - idx is 0-based, chan_num is 1-based
            chan_num++;
    }
    else
        fprintf(stdout, "***ERROR**** Power Sequencing: Only HCOVI,OVI, VI16 and VI16B are supported at this time\n");
}

void ev_VI_TM::SeqStepSize (evTestCh ev_chan,float StepValue,int32 instance)
{
    if(ev_VI_TM::ValidVI(ev_chan))
    {
        if(Flags & ev_VI_SeqExecAbort)
            return;
        int idx = 0;
        while(idx < chan_num)
        {
            if(ViSeq[idx].ev_chan == ev_chan)
            {
                if(ViSeq[idx].valid & SEQ_TARGET_STEP_SIZE_VALID)
                {
                    fprintf(stdout, "Power Ramp: Duplicate Channel - %d.\n", (int)ev_chan);
                    InitSWSequence();
                    SetFlag(ev_VI_SeqExecAbort);
                    return;
                }
                break;
            }
            idx++;
        }
        /*
         * don't let bad step size value get to the driver.
         */
        if (StepValue <= 0.0) 
        {
            fprintf(stdout, "Power Ramp: Invalid StepSize: %f\n", StepValue );
            InitSWSequence();
            SetFlag(ev_VI_SeqExecAbort);
            return;
        }
        /* set pin */
        if(ViSeq[idx].pin == -1)
           ViSeq[idx].pin = instance;
        ev_ChanMap viCM;
        ev_vi_get_chan_slot(ev_chan, &viCM); //convert enVision chan to instrument slot and chan
        if(viCM.valid_chan_slot)
        {
            ViSeq[idx].ev_chan = ev_chan;
            ViSeq[idx].target.chan = viCM.chan;
            ViSeq[idx].target.slot = viCM.slot;
            ViSeq[idx].target.step_size = StepValue;
            ViSeq[idx].valid |= SEQ_TARGET_STEP_SIZE_VALID;
            SetFlag(ev_VI_Seq); 
        }
        if(idx == chan_num) //new channel - idx is 0-based, chan_num is 1-based
            chan_num++;
    }
    else
        fprintf(stdout, "***ERROR**** Power Sequencing: Only HCOVI, OVI, VI16 and VI16B are supported at this time\n");

}

void ev_VI_TM::SeqStepDelay (evTestCh ev_chan,float DelayValue,int32 instance)
{
    if(ev_VI_TM::ValidVI(ev_chan))
    {
        if(Flags & ev_VI_SeqExecAbort)
            return;
        int idx = 0;
        while(idx < chan_num)
        {
            if(ViSeq[idx].ev_chan == ev_chan)
            {
                if(ViSeq[idx].valid & SEQ_TARGET_STEP_DELAY_VALID)
                {
                    fprintf(stdout, "Power Ramp: Duplicate Channel - %d.\n", (int)ev_chan);
                    InitSWSequence();
                    SetFlag(ev_VI_SeqExecAbort);
                    return;
                }
                break;
            }
            idx++;
        }
        if(ViSeq[idx].pin == -1)
           ViSeq[idx].pin = instance;
        ev_ChanMap viCM;
        ev_vi_get_chan_slot(ev_chan, &viCM); //convert enVision chan to instrument slot and chan
        if(viCM.valid_chan_slot)
        {
            ViSeq[idx].ev_chan = ev_chan;
            ViSeq[idx].target.chan = viCM.chan;
            ViSeq[idx].target.slot = viCM.slot;
            ViSeq[idx].target.step_delay = DelayValue;
            ViSeq[idx].valid |= SEQ_TARGET_STEP_DELAY_VALID;
            SetFlag(ev_VI_Seq); 
        }
        if(idx == chan_num) //new channel - idx is 0-based, chan_num is 1-based
            chan_num++;
    }
    else
        fprintf(stdout, "***ERROR**** Power Sequencing: Only HCOVI,OVI,VI16 and VI16B are supported at this time\n");

}
static int ev_vi_find_longest_power_sequence (VI_POWER_SEQ* powerSequences, double* voltages, UINT chan_num)
{
    int steps = 0;
    for (int chan = 0 ; chan < chan_num ; chan++)
    {
        VI_POWER_SEQ& activeSequence = powerSequences[chan];
        double& voltage = voltages[chan];
        steps = (int)ceil(max((double)steps, fabs(activeSequence.target.val - voltage) / fabs(activeSequence.target.step_size)));
    }
    
    return steps;
}
void ev_VI_TM::SeqTrigger () 
{
   
    if(Flags & ev_VI_SeqExecAbort)
    {
        InitSWSequence();
        return;
    }    

    for (int chan = 0; chan < chan_num; chan++ ) 
        TR_DEBUG6(EV_VI_ACTION_EXECUTE, BIT_0, 0, "Power sequencing: Before delay adjusting \n\tchan: %d\n\tinstrument chan: %d\n\tslot: %d\n\ttarget: %fV\n\tstep_size: %fV\n\tdelay: %fS\n",
                  (int)(ViSeq[chan].ev_chan), ViSeq[chan].target.chan, ViSeq[chan].target.slot, ViSeq[chan].target.val, ViSeq[chan].target.step_size, ViSeq[chan].target.step_delay);
    //Zero out step delays for all channels in the same column except the last one
    for (int chan = 0; chan < chan_num - 1; chan++ )
    {
        if(ViSeq[chan].pin == ViSeq[chan+1].pin)
            ViSeq[chan].target.step_delay = 0.0;
    }
    for (int chan = 0; chan < chan_num; chan++ )
        TR_DEBUG6(EV_VI_ACTION_EXECUTE, BIT_0, 0, "Power sequencing: Ater delay adjusting \n\tchan: %d\n\tinstrument chan: %d\n\tslot: %d\n\ttarget: %fV\n\tstep_size: %fV\n\tdelay: %fS\n",
                 (int)(ViSeq[chan].ev_chan), ViSeq[chan].target.chan, ViSeq[chan].target.slot, ViSeq[chan].target.val, ViSeq[chan].target.step_size, ViSeq[chan].target.step_delay);
    
    StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
    StiVi*    ovi   = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);
    //load starting voltages
    double *vi_voltages = (double*)malloc(chan_num * sizeof(double));
    if(vi_voltages  == NULL)
    {
        perror("malloc");
        InitSWSequence();
        return;
    }
    for (int chan = 0 ; chan < chan_num ; chan++)
    {
        vi_voltages[chan] = 0.0;
        UINT slot = ViSeq[chan].target.slot;
        if(hcovi && hcovi->IsHcovi(slot))
        {
            StiHcoviBoard* testHeadBoard = hcovi->GetBoard (slot);
            if (testHeadBoard)
                vi_voltages[chan] = testHeadBoard->GetShadow().GetForce(ViSeq[chan].target.chan-1);
        }
        else if(ovi && (ovi->IsOvi(slot)||ovi->IsVi16(slot)||ovi->IsVi16B(slot)))
        {
            StiViBoard* testHeadBoard = ovi->GetBoard (slot);
            if (testHeadBoard)
                vi_voltages[chan] = testHeadBoard->GetShadow().GetForceDac(ViSeq[chan].target.chan-1);
        }
    }
    //find the sequence that has the most steps
    UINT steps = 0;
    steps =  ev_vi_find_longest_power_sequence(ViSeq, vi_voltages, chan_num);
    SeqStartRecording (NULL);
    for (int step = 0 ; step < steps ; step++)
    {
        for (int chan = 0 ; chan < chan_num ; chan++)
        {
            VI_POWER_SEQ& activeSequence = ViSeq[chan];
            if(!activeSequence.done)
            {
                double& voltage = vi_voltages[chan];
                BOOL powerUp = TRUE;
                if(activeSequence.target.val - voltage < 0)
                    powerUp = FALSE;
                if(powerUp)
                {
                    voltage += activeSequence.target.step_size;
                    if (voltage >= activeSequence.target.val)
                    {
                        voltage = activeSequence.target.val;
                        activeSequence.done = TRUE;
                    }
                }
                else
                {
                    voltage -= activeSequence.target.step_size;
                    if(voltage <= activeSequence.target.val)
                    {
                        voltage = activeSequence.target.val;
                        activeSequence.done = TRUE;
                    }
                }

                UINT slot = activeSequence.target.slot;
                if(hcovi && hcovi->IsHcovi(slot))
                {
                    StiHcoviBoard* testHeadBoard = hcovi->GetBoard(slot);  
                    double clampMax = testHeadBoard->GetShadow().GetClampHi(activeSequence.target.chan-1);
                    double clampMin = testHeadBoard->GetShadow().GetClampLo(activeSequence.target.chan-1);
                    HCOVI_RANGES vRange = testHeadBoard->GetShadow().GetRange(activeSequence.target.chan-1);
                    HCOVI_RANGES clampRange = testHeadBoard->GetShadow().GetClampRange(activeSequence.target.chan-1);
                    hcovi->SetVoltage(activeSequence.target.slot, activeSequence.target.chan, voltage, 
                                      clampMax, clampMin, clampRange, vRange);  
                }
                else if(ovi && (ovi->IsOvi(slot)||ovi->IsVi16(slot)||ovi->IsVi16B(slot)))
                {
                    StiViBoard* testHeadBoard = ovi->GetBoard(activeSequence.target.slot);  
                    double clampMax = testHeadBoard->GetShadow().GetClampADac(activeSequence.target.chan-1);
                    double clampMin = testHeadBoard->GetShadow().GetClampBDac(activeSequence.target.chan-1);
                    VI_RANGES vRange = testHeadBoard->GetShadow().GetRange(activeSequence.target.chan-1);
                    VI_RANGES clampRange = testHeadBoard->GetShadow().GetClampRange(activeSequence.target.chan-1);
                    VI_CONTROL_MODE  bandWidth = testHeadBoard->GetShadow().GetBandWidth(activeSequence.target.chan-1);
                    ovi->SetVoltage(activeSequence.target.slot, activeSequence.target.chan, voltage, 
                                    clampMax, clampMin, clampRange, vRange,bandWidth);
                }
            }
            if (activeSequence.target.step_delay)
                StiIDriver::Wait(activeSequence.target.step_delay);    
        }
    }
    SeqStartHandle(SeqEndRecording());
    SeqFastWaitFor(10.0);
    free(vi_voltages);
    InitSWSequence();
}

void vi_action_execute_dump(evTestCh *chan_list, unsigned short chan_num, ev_VIAction action, 
                                ev_VISettings *vis, float *measurements, boolean wait)
{
    
    if(vis != NULL && chan_list != NULL)
    {
        fprintf(stderr, "\t\tAction            : %s\n", get_action_string(action));
        if(action == VI_SET_AND_MEASURE || action == VI_MULTI_SET_AND_MEASURE)
            fprintf(stderr, "\t\tMeas address      : %p\n", measurements);	// 32_to_64_porting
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
                fprintf(stderr, "\t\tev_VISettings addr: %p\n", vis);	// 32_to_64_porting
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
    if(F_SPECIFIED(vis->MeasPeriod))
        fprintf(stderr, "\t\t\tMeasure period   : %f\n", vis->MeasPeriod); //SPR 161389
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
    else if(ev_VI_TM::ValidVI16B(ev_chan))
    {
        chan = ev_VI_TM::GetVI16BChan(ev_chan);
        sprintf(buff, "VI16B%d ", chan);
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

const char *get_ovi_range_string(VI_RANGES range)
{
    switch(range)
    {
    case VI_RANGE_44V:
        return "VI_RANGE_44V";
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
        return "HCOVI_RANGE_AUTO";
    case HCOVI_RANGE_NO_CHANGE:
        return "HCOVI_RANGE_NO_CHANGE";    
    default:
        return "INVALID RANGE";
    }
}

int ev_vi_action_execute(evTestCh *chanList, unsigned short chanNum, ev_VIAction action, 
                         ev_VISettings *settings, float *measurement, boolean wait)
{
    int sts = 0;

    if (TR_DEBUG(EV_VI_ACTION_EXECUTE, BIT_0, 0))
    {
        vi_action_execute_dump(chanList, chanNum, action, settings, measurement, wait);
        fflush(stderr);
    }
    
    if(action == VI_SET)
    {
       if((chanList != NULL) && (settings !=NULL))
        {
            for(int i = 0; i < chanNum; i++)
            {
		if(I_SPECIFIED(settings->ParallelMode))
                    ev_vi_set_parallel(chanList[i], settings->ParallelData.SlaveChans, settings->ParallelData.ChanNum, settings->ParallelMode);
                if(F_SPECIFIED(settings->ForceValue) || F_SPECIFIED(settings->MeasRange) || F_SPECIFIED(settings->ClampMax) || F_SPECIFIED(settings->ClampMin))
                    ev_vi_set_force(chanList[i], settings);
                if(I_SPECIFIED(settings->ConnectMode) && I_SPECIFIED(settings->Gate) && 
		    (settings->Gate == ev_VISettings::GATE_ON) && (settings->ConnectMode != ev_VISettings::DISCONNECTED)) //from Envision - power up
                {
                    ev_vi_connect(chanList[i], settings->ConnectMode, settings->SwitchMode);
                    if(I_SPECIFIED(settings->AbusMode))
                        ev_vi_connect_analog_bus(chanList[i], settings->AbusMode, settings->SwitchMode);
                    ev_vi_gate(chanList[i], ev_VISettings::GATE_ON);
                }
                else //power down or executed from cadence, one statement at a time
                {
                    if(I_SPECIFIED(settings->Gate))
                        ev_vi_gate(chanList[i], settings->Gate);
                    if(I_SPECIFIED(settings->ConnectMode))
                        ev_vi_connect(chanList[i],  settings->ConnectMode, settings->SwitchMode);
                    if(I_SPECIFIED(settings->AbusMode))
                        ev_vi_connect_analog_bus(chanList[i], settings->AbusMode, settings->SwitchMode);
                }
                if(F_SPECIFIED(settings->CapValue) && F_SPECIFIED(settings->CompIRange) && F_SPECIFIED(settings->Gain) && F_SPECIFIED(settings->TimeConst)) //Set compensation
                    ev_vi_set_compensation(chanList[i], settings->CapValue, settings->CompIRange, settings->Gain, settings->TimeConst);
            }
       }
    }
    else if(action == VI_MULTI_SET)
    {
        if((chanList != NULL) && (settings !=NULL))
        {
            for(int i = 0; i < chanNum; i++)
            {
		if(I_SPECIFIED(settings[i].ParallelMode))
                    ev_vi_set_parallel(chanList[i], settings[i].ParallelData.SlaveChans, settings[i].ParallelData.ChanNum, settings[i].ParallelMode);
                if(F_SPECIFIED(settings[i].ForceValue) || F_SPECIFIED(settings[i].MeasRange) || F_SPECIFIED(settings[i].ClampMax) || F_SPECIFIED(settings[i].ClampMin))
                    ev_vi_set_force(chanList[i], &settings[i]);
                if(
                   I_SPECIFIED(settings[i].ConnectMode) && I_SPECIFIED(settings[i].Gate) 
                   && (settings[i].Gate == ev_VISettings::GATE_ON) && (settings[i].ConnectMode != ev_VISettings::DISCONNECTED)
                   ) //from Envision - power up
                {
                    ev_vi_connect(chanList[i], settings[i].ConnectMode, settings[i].SwitchMode);
                    if(I_SPECIFIED(settings[i].AbusMode))
                        ev_vi_connect_analog_bus(chanList[i], settings[i].AbusMode, settings[i].SwitchMode);
                    ev_vi_gate(chanList[i], ev_VISettings::GATE_ON);
                }
                else //power down or executed from cadence, one statement at a time
                {
                    if(I_SPECIFIED(settings[i].Gate))
                        ev_vi_gate(chanList[i], settings[i].Gate);
                    if(I_SPECIFIED(settings[i].ConnectMode))
                        ev_vi_connect(chanList[i],  settings[i].ConnectMode, settings[i].SwitchMode);
                    if(I_SPECIFIED(settings[i].AbusMode))
                        ev_vi_connect_analog_bus(chanList[i], settings[i].AbusMode, settings[i].SwitchMode);
                }
                if(F_SPECIFIED(settings[i].CapValue) && F_SPECIFIED(settings[i].CompIRange) && F_SPECIFIED(settings[i].Gain) && F_SPECIFIED(settings[i].TimeConst)) //Set compensation
                    ev_vi_set_compensation(chanList[i], settings->CapValue, settings->CompIRange, settings->Gain, settings->TimeConst);
            }
        }
    }
    else if(action == VI_SET_AND_MEASURE)
    {        
        if((chanList != NULL) && (settings !=NULL) && (measurement != NULL))
        {
            for(int i = 0; i < chanNum; i++)
            {
		if(I_SPECIFIED(settings->ParallelMode))
                    ev_vi_set_parallel(chanList[i], settings->ParallelData.SlaveChans, settings->ParallelData.ChanNum, settings->ParallelMode);
                if(F_SPECIFIED(settings->ForceValue) || F_SPECIFIED(settings->MeasRange) || F_SPECIFIED(settings->ClampMax) || F_SPECIFIED(settings->ClampMin))
                    ev_vi_set_force(chanList[i], settings);
                if(
                   I_SPECIFIED(settings->ConnectMode) && I_SPECIFIED(settings->Gate) 
                   && (settings->Gate == ev_VISettings::GATE_ON) && (settings->ConnectMode != ev_VISettings::DISCONNECTED)
                   ) //from Envision - power up
                {
                    ev_vi_connect(chanList[i], settings->ConnectMode, settings->SwitchMode);
                    if(I_SPECIFIED(settings->AbusMode))
                        ev_vi_connect_analog_bus(chanList[i], settings->AbusMode, settings->SwitchMode);
                    ev_vi_gate(chanList[i], ev_VISettings::GATE_ON);
                }
                else
                {
                    if(I_SPECIFIED(settings->Gate))
                        ev_vi_gate(chanList[i], settings->Gate);
                    if(I_SPECIFIED(settings->ConnectMode))
                        ev_vi_connect(chanList[i],  settings->ConnectMode, settings->SwitchMode);
                    if(I_SPECIFIED(settings->AbusMode))
                        ev_vi_connect_analog_bus(chanList[i], settings->AbusMode, settings->SwitchMode);
                }
                if(F_SPECIFIED(settings->CapValue) && F_SPECIFIED(settings->CompIRange) && F_SPECIFIED(settings->Gain) && F_SPECIFIED(settings->TimeConst)) //Set compensation
                    ev_vi_set_compensation(chanList[i], settings->CapValue, settings->CompIRange, settings->Gain, settings->TimeConst);
            }
            if(chanNum)
            {
                if(F_SPECIFIED(settings->MeasDelay))
                    StiIDriver::Wait(settings->MeasDelay);
                for(int i = 0; i < chanNum; i++)
                {
                    sts = ev_vi_measure(chanList[i], settings->MeasMode, &measurement[i], settings->MeasAverage,settings->MeasPeriod);
                    if(sts != 0) //not OK
                        break;
                }
            }
        }
    }
    else if(action == VI_MULTI_SET_AND_MEASURE)
    {    
        if((chanList != NULL) && (settings !=NULL) && (measurement != NULL))
        {
            for(int i = 0; i < chanNum; i++)
            {
		if(I_SPECIFIED(settings[i].ParallelMode))
                    ev_vi_set_parallel(chanList[i], settings[i].ParallelData.SlaveChans, settings[i].ParallelData.ChanNum, settings[i].ParallelMode);
                if(F_SPECIFIED(settings[i].ForceValue) || F_SPECIFIED(settings[i].MeasRange) || F_SPECIFIED(settings[i].ClampMax) || F_SPECIFIED(settings[i].ClampMin))
                    ev_vi_set_force(chanList[i], &settings[i]);
                if(
                   I_SPECIFIED(settings[i].ConnectMode) && I_SPECIFIED(settings[i].Gate) 
                   && (settings[i].Gate == ev_VISettings::GATE_ON) && (settings[i].ConnectMode != ev_VISettings::DISCONNECTED)
                   ) //from Envision - power up
                 {
                     ev_vi_connect(chanList[i], settings[i].ConnectMode, settings[i].SwitchMode);
                     if(I_SPECIFIED(settings[i].AbusMode))
                         ev_vi_connect_analog_bus(chanList[i], settings[i].AbusMode, settings[i].SwitchMode);
                     ev_vi_gate(chanList[i], ev_VISettings::GATE_ON);
                 }
                else
                {
                    if(I_SPECIFIED(settings[i].Gate))
                        ev_vi_gate(chanList[i], settings[i].Gate);
                    if(I_SPECIFIED(settings[i].ConnectMode))
                        ev_vi_connect(chanList[i],  settings[i].ConnectMode, settings[i].SwitchMode);
                    if(I_SPECIFIED(settings[i].AbusMode))
                        ev_vi_connect_analog_bus(chanList[i], settings[i].AbusMode, settings[i].SwitchMode);
                }
                if(F_SPECIFIED(settings[i].CapValue) && F_SPECIFIED(settings[i].CompIRange) && F_SPECIFIED(settings[i].Gain) && F_SPECIFIED(settings[i].TimeConst)) //Set compensation
                    ev_vi_set_compensation(chanList[i], settings->CapValue, settings->CompIRange, settings->Gain, settings->TimeConst);
            }
            if(chanNum)
            {
                if(F_SPECIFIED(settings[0].MeasDelay)) //delay should be the same for all channels - pick one
                    StiIDriver::Wait(settings[0].MeasDelay);
                for(int i = 0; i < chanNum; i++)
                {
                    sts = ev_vi_measure(chanList[i], settings[i].MeasMode, &measurement[i], settings[i].MeasAverage,settings[i].MeasPeriod);
                    if(sts != 0) //not OK
                        break;
                }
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
    else
        printf("***ERROR*** ev_vi_action_execute() - Cannot execute ev_vi_action_execute: %s\n",get_action_string(action));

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
    if(viCM.slotType == TH_SLOT_OVI || viCM.slotType == TH_SLOT_VI16 || viCM.slotType == TH_SLOT_VI16B)
    {
        StiVi* ovi = (StiVi *)GetIDriverPointer(viCM.slotType);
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
                else if(OviHs->channelStatus[viCM.chan-1].m_measureMode == VI_MODE_CURRENT)
                    vis->MeasRange = ovi->RangeMaximum(OviHs->channelStatus[viCM.chan-1].m_measureRange);
                else
                    vis->MeasRange = TR_NO_FLOAT;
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
                
                if(TR_DEBUG(EV_VI_ACTION_EXECUTE, BIT_0, 0))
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
                    vis->MeasRange  = hcovi->MVRangeMaximum(HcoviHs->channelStatus[viCM.chan-1].voltageMeasureRange);
                else if(HcoviHs->channelStatus[viCM.chan-1].measureMode == HCOVI_MODE_CURRENT)
                    vis->MeasRange = hcovi->RangeMaximum(HcoviHs->channelStatus[viCM.chan-1].currentMeasureRange);
                else
                    vis->MeasRange = TR_NO_FLOAT;
                vis->ClampMax   = ((float)HcoviHs->channelStatus[viCM.chan-1].clampHiDac);
                vis->ClampMin   = ((float)HcoviHs->channelStatus[viCM.chan-1].clampLoDac);
                if((vis->MeasMode == ev_VISettings::CURRENT) || (vis->ForceMode == ev_VISettings::VOLTAGE))
                {
                    vis->ClampMax *= hcovi->ParallelChannels(viCM.slot, viCM.chan);
                    vis->ClampMin *= hcovi->ParallelChannels(viCM.slot, viCM.chan);
                }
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
                
                if(TR_DEBUG(EV_VI_ACTION_EXECUTE, BIT_0, 0))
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
    if(viCM.slotType == TH_SLOT_OVI || viCM.slotType == TH_SLOT_VI16 || viCM.slotType == TH_SLOT_VI16B)
    {
        StiVi* ovi = (StiVi *)GetIDriverPointer( viCM.slotType);
        if (!ovi)
        {
            printf("***ERROR*** - ev_vi_gate(...) cannot get ovi driver pointer\n"); 
            return; 
        }
        TR_DEBUG1(EV_VI_ACTION_EXECUTE, BIT_0, 0, "ovi->Gate: %s\n",get_gate_string(gate));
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
        TR_DEBUG1(EV_VI_ACTION_EXECUTE, BIT_0, 0,"hcovi->Gate: %s\n",get_gate_string(gate)); 
        if(gate == ev_VISettings::GATE_ON)
            hcovi->GateOn(viCM.slot, viCM.chan);
        else
            hcovi->GateOff(viCM.slot, viCM.chan);
    }
    else
        printf("***ERROR*** - ev_vi_gate(...) SLOT TYPE not yet supported\n");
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
    if(viCM.slotType == TH_SLOT_OVI || viCM.slotType == TH_SLOT_VI16 || viCM.slotType == TH_SLOT_VI16B)
    {
        StiVi* ovi = (StiVi *)GetIDriverPointer(viCM.slotType);
        if (!ovi)
        {
            printf("***ERROR*** - ev_vi_connect(...) cannot get ovi driver pointer\n"); 
            return; 
        }
        VI_SWITCH_MODE  smode = VI_GATE_SWITCH;
    
        if(I_SPECIFIED(sm))
            if(sm == ev_VISettings::HOT_SWITCH)
                smode = VI_HOT_SWITCH;
        TR_DEBUG2(EV_VI_ACTION_EXECUTE, BIT_0, 0,"ovi->Connect: %s %s\n", get_connect_string(cm), smode == VI_GATE_SWITCH ? "GATE_SWITCH" : "HOT_SWITCH");   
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
            
        TR_DEBUG2(EV_VI_ACTION_EXECUTE, BIT_0, 0,"hcovi->Connect: %s %s\n", get_connect_string(cm), hcovi_smode == HCOVI_GATE_SWITCH ? "GATE_SWITCH" : "HOT_SWITCH" );   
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
    else
        printf("***ERROR*** - ev_vi_connect(...) SLOT TYPE not yet supported\n");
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
    if(viCM.slotType == TH_SLOT_OVI || viCM.slotType == TH_SLOT_VI16 || viCM.slotType == TH_SLOT_VI16B)
    {
        StiVi* ovi = (StiVi *)GetIDriverPointer(viCM.slotType);
        if (!ovi)
        {
            printf("***ERROR*** - ev_vi_connect_analog_bus(...): cannot get ovi driver pointer\n"); 
            return; 
        }

        TR_DEBUG1(EV_VI_ACTION_EXECUTE, BIT_0, 0,"ovi->ConnectAnalog:  %s\n", get_abus_string(abm));   
        if(abm == ev_VISettings::ABUS_ON)
        {
	    VI_CONNECTION_MODE connect_mode;
	    if(ev_conf.IsConnectRemote()) // if test head has mixed configuration, connect remote
		connect_mode = VI_REMOTE;
	    else 
		connect_mode = VI_LOCAL;

            if(I_SPECIFIED(sm) && sm == ev_VISettings::HOT_SWITCH)
            {
                VI_SWITCH_MODE ovi_smode = VI_HOT_SWITCH;
                ovi->ConnectAnalog(viCM.slot, viCM.chan, connect_mode, ovi_smode);
            }
            else
                ovi->ConnectAnalog(viCM.slot, viCM.chan, connect_mode);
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
        TR_DEBUG1(EV_VI_ACTION_EXECUTE, BIT_0, 0,"hcovi->ConnectAnalog: %s\n", get_abus_string(abm));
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
    else
        printf("***ERROR*** - ev_vi_connect_analog_bus(...): SLOT TYPE not yet supported\n");
    
}

//This function will program either voltage or current depending on the channel mode
void ev_vi_set_force(int ev_chan, ev_VISettings *vis)
{
    ev_ChanMap        viCM;
    double            clampMax, clampMin;
    double            readBackVal = 0.0;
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
    if(viCM.slotType == TH_SLOT_OVI || viCM.slotType == TH_SLOT_VI16 || viCM.slotType == TH_SLOT_VI16B)
    {
        VI_RANGES  FRange, Clamp_Range;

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
                            if(!ev_ovi_get_frange(&viCM, VI_MODE_VOLTAGE, &FRange))
                                shouldSend = FALSE;
                    }
                }
                else if(vis->ForceMode == ev_VISettings::CURRENT)
                {
                    if(F_SPECIFIED(vis->ForceRange))
                        FRange = ovi->GetCurrentRange ( viCM.slot, (double)vis->ForceRange);
                    else
                        if(!ev_ovi_get_frange(&viCM, VI_MODE_CURRENT, &FRange))
                            shouldSend = FALSE;
                }
                else
                {
                    printf("***ERROR*** ev_vi_set_force() - Invalid force mode to read back clamps: %s\n",get_mode_string(vis->ForceMode));
                    shouldSend = FALSE;
                }
            }
            else //force val is not specified - just clamps to be programmed
            {
                if(F_SPECIFIED(vis->ForceRange))
                {
                    if(vis->ForceMode == ev_VISettings::VOLTAGE)
                    {
                        if(viCM.slotType == TH_SLOT_OVI)
                            FRange = VI_RANGE_16V;
                        else
                            FRange = ovi->GetVoltageRange ( viCM.slot, (double)vis->ForceRange);
                        //else if(!ev_ovi_get_frange(&viCM, VI_MODE_VOLTAGE, &FRange)) //VI16s
                        //    shouldSend = FALSE;
                        if(!ev_ovi_get_fval(&viCM, VI_MODE_VOLTAGE, &readBackVal, true)) {
                            /////////////////////////////
                            // change from FI to FV
                            /////////////////////////////
                            readBackVal = 0.0;
                        } 
                    }
                    else if(vis->ForceMode == ev_VISettings::CURRENT)
                    {
                        FRange = ovi->GetCurrentRange ( viCM.slot, (double)vis->ForceRange);
                        //if(!ev_ovi_get_frange(&viCM, VI_MODE_CURRENT, &FRange))
                        //    shouldSend = FALSE;
                        if(!ev_ovi_get_fval(&viCM, VI_MODE_CURRENT, &readBackVal, false))
                            shouldSend = FALSE;
                    }
                    else
                    {
                        printf("***ERROR*** ev_vi_set_force() - Invalid force mode to read back clamps: %s\n",get_mode_string(vis->ForceMode));
                        shouldSend = FALSE;
                    }
 

                }
                else
                {
                    if(vis->ForceMode == ev_VISettings::VOLTAGE)
                    {
                        if(viCM.slotType == TH_SLOT_OVI)
                            FRange = VI_RANGE_16V;
                        else if(!ev_ovi_get_frange(&viCM, VI_MODE_VOLTAGE, &FRange)) //VI16s
                            shouldSend = FALSE;
                        if(!ev_ovi_get_fval(&viCM, VI_MODE_VOLTAGE, &readBackVal, false))
                            shouldSend = FALSE;
                    }
                    else if(vis->ForceMode == ev_VISettings::CURRENT)
                    {
                        if(!ev_ovi_get_frange(&viCM, VI_MODE_CURRENT, &FRange))
                            shouldSend = FALSE;
                        if(!ev_ovi_get_fval(&viCM, VI_MODE_CURRENT, &readBackVal, false))
                            shouldSend = FALSE;
                    }
                    else
                    {
                        printf("***ERROR*** ev_vi_set_force() - Invalid force mode to read back clamps: %s\n",get_mode_string(vis->ForceMode));
                        shouldSend = FALSE;
                    }
                }                
            }
            //before continuing
            if(!shouldSend)
                return;
            //clamps 
            if(F_SPECIFIED(vis->ClampMax) && F_SPECIFIED(vis->ClampMin))
            {
                clampMax = vis->ClampMax;
                clampMin = vis->ClampMin;   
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
                Clamp_Range = VI_RANGE_AUTO;
            }
            else //not specifed any clamps, read all 3 back from the shadow ram
            {
                if(vis->ForceMode == ev_VISettings::VOLTAGE)
                {
                    if(!ev_ovi_get_clamps(&viCM,VI_MODE_VOLTAGE, &clampMin, &clampMax, &Clamp_Range))
                        shouldSend = FALSE;
                }
                else //current - already checked for error above
                    if(!ev_ovi_get_clamps(&viCM,VI_MODE_CURRENT, &clampMin, &clampMax, &Clamp_Range))
                        shouldSend = FALSE; 
            }
            
            if(shouldSend) //no error - let's program the force and/or clamps
            {
                double forceVal;
                if(F_SPECIFIED(vis->ForceValue))
                    forceVal = vis->ForceValue;
                else
                    forceVal = readBackVal;
                if(TR_DEBUG(EV_VI_ACTION_EXECUTE, BIT_0, 0))
                {
                    printf("\novi->SetForce: \n\tSlot: %d\n\tChan: %d\n\tForce mode: %s"
                           "\n\tForce value: %f\n\tClamp max: %f\n\tClamp min: %f\n\tClamp range: %s\n\tForce range: %s\n\tBandwidth: VI_LOBAND",
                           viCM.slot, viCM.chan, get_mode_string(vis->ForceMode), forceVal, clampMax, clampMin, get_ovi_range_string(Clamp_Range),
                           get_ovi_range_string(FRange));
                    fflush(stderr);
                }
                if(vis->ForceMode == ev_VISettings::VOLTAGE)
                    ovi->SetVoltage(viCM.slot,viCM.chan, forceVal, clampMax, clampMin, Clamp_Range, FRange, VI_LOBAND); //VRange is force voltage range
                else
                    ovi->SetCurrent(viCM.slot, viCM.chan, forceVal, clampMax, clampMin, FRange, VI_RANGE_16V, VI_LOBAND);
            }
        }
        if(F_SPECIFIED(vis->MeasRange)) 
        {   
            VI_RANGES MeasureRange;
        
            if(vis->MeasRange == TR_AUTO_RANGE)
            {
                if(vis->MeasMode == ev_VISettings::VOLTAGE)
                {
                    MeasureRange = ovi->GetMeasureVoltageRange ( viCM.slot, EVr_AUTO_START_RANGE);
                    ovi->SetMeasure(viCM.slot, viCM.chan, VI_MODE_VOLTAGE, MeasureRange, TRUE);
                    double v_range;
                    ev_vi_measure(ev_chan, ev_VISettings::VOLTAGE, (float*)&v_range);
                    v_range = (v_range < 0.0) ? v_range * -1.05 : v_range * 1.05;
                    MeasureRange = ovi->GetMeasureVoltageRange ( viCM.slot, v_range);
                }
                else if(vis->MeasMode == ev_VISettings::CURRENT)
                {
                    double i_range = EVr_AUTO_START_RANGE;
                    MeasureRange = ovi->GetCurrentRange ( viCM.slot, i_range);
                
                    for(int ii = 0; ii < 3; ii++)
                    {
                        ovi->SetMeasure(viCM.slot, viCM.chan, VI_MODE_CURRENT, MeasureRange, TRUE);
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
                        MeasureRange = ovi->GetCurrentRange ( viCM.slot, i_range);
                    }
                }
                else
                {
                    printf("***ERROR*** ev_vi_set_force() - Invalid measure mode %s\n",get_mode_string(vis->MeasMode));
                    shouldSend = FALSE;
                }
            }
            else
            {
                if(vis->MeasMode == ev_VISettings::VOLTAGE)
                    MeasureRange = ovi->GetVoltageRange ( viCM.slot, (double)vis->MeasRange);
                else if(vis->MeasMode == ev_VISettings::CURRENT)
                    MeasureRange = ovi->GetCurrentRange ( viCM.slot, (double)vis->MeasRange);
                else
                {
                    printf("***ERROR*** ev_vi_set_force() - Invalid measure mode %s\n",get_mode_string(vis->MeasMode));
                    shouldSend = FALSE;
                }
            }
            if(shouldSend)
            {
                if(TR_DEBUG(EV_VI_ACTION_EXECUTE, BIT_0, 0))
                {
                    printf("\novi->SetMeasure: \n\tSlot: %d\n\tChan: %d\n\tMeas mode: %s\n\tMeasure range: %s\n\t",
                           viCM.slot, viCM.chan, get_mode_string(vis->MeasMode), get_ovi_range_string(MeasureRange));
                    fflush(stderr);
                }
                if(vis->MeasMode == ev_VISettings::VOLTAGE)
                    ovi->SetMeasure(viCM.slot, viCM.chan, VI_MODE_VOLTAGE, MeasureRange, TRUE);
                else //measure mode is current - error already checked above
                    ovi->SetMeasure(viCM.slot, viCM.chan, VI_MODE_CURRENT, MeasureRange, TRUE);
            }
        }//valid ovi || vi16
    }
    else if(viCM.slotType == TH_SLOT_HCOVI)
    {
        HCOVI_RANGES  FRange, Clamp_Range;
        StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
        if (!hcovi)
        {
            printf("***ERROR*** - ev_vi_set_force(...) cannot get hcovi driver pointer\n"); 
            return; 
        }
        if(F_SPECIFIED(vis->ForceValue) || F_SPECIFIED(vis->ClampMax) || F_SPECIFIED(vis->ClampMin))
        {
            if(F_SPECIFIED(vis->ForceValue))
            {
                // force range
                if(F_SPECIFIED(vis->ForceRange))
                {
                    if(vis->ForceMode == ev_VISettings::VOLTAGE)
                        FRange = hcovi->GetVoltageRange((double)vis->ForceRange);
                    else if(vis->ForceMode == ev_VISettings::CURRENT)
                        FRange = hcovi->GetCurrentRange(viCM.slot, viCM.chan, (double)vis->ForceRange);
                    else
                    {   
                        printf("***ERROR*** ev_vi_set_force() - Invalid force mode: %s\n",get_mode_string(vis->ForceMode));
                        shouldSend = FALSE;
                    }
                }
                else 
                {
                    if(vis->ForceMode == ev_VISettings::VOLTAGE)
                    {
                        if(!ev_hcovi_get_frange(&viCM, HCOVI_MODE_VOLTAGE, &FRange))
                            shouldSend = FALSE;
                    }
                    else if(vis->ForceMode == ev_VISettings::CURRENT)
                    {
                        if(!ev_hcovi_get_frange(&viCM, HCOVI_MODE_CURRENT, &FRange))
                            shouldSend = FALSE;
                    }
                    else
                    {   
                        printf("***ERROR*** ev_vi_set_force() - Invalid force mode: %s\n",get_mode_string(vis->ForceMode));
                        shouldSend = FALSE;
                    }

                }

            }
            else //force val is not specified - just clamps to be programmed
            {
                if(F_SPECIFIED(vis->ForceRange))
                {
                    if(vis->ForceMode == ev_VISettings::VOLTAGE)
                    {
                        FRange = hcovi->GetVoltageRange((double)vis->ForceRange);
                        if(!ev_hcovi_get_fval(&viCM, HCOVI_MODE_VOLTAGE, &readBackVal, true )) {
                            /////////////////////////////
                            // change from FI to FV
                            /////////////////////////////
                            readBackVal = 0.0;
                        }
                    }
                    else if(vis->ForceMode == ev_VISettings::CURRENT)
                    {
                        FRange = hcovi->GetCurrentRange(viCM.slot, viCM.chan, (double)vis->ForceRange);
                        if(!ev_hcovi_get_fval(&viCM, HCOVI_MODE_CURRENT, &readBackVal, false ))
                            shouldSend = FALSE;
                    }
                    else
                    {   
                        printf("***ERROR*** ev_vi_set_force() - Invalid force mode: %s\n",get_mode_string(vis->ForceMode));
                        shouldSend = FALSE;
                    }
                }
                else 
                {
                    if(vis->ForceMode == ev_VISettings::VOLTAGE)
                    {
                        if(!ev_hcovi_get_fval(&viCM, HCOVI_MODE_VOLTAGE, &readBackVal, false ) || !ev_hcovi_get_frange(&viCM, HCOVI_MODE_VOLTAGE, &FRange))
                            shouldSend = FALSE;
                    }
                    else if(vis->ForceMode == ev_VISettings::CURRENT)
                    {
                        if(!ev_hcovi_get_fval(&viCM, HCOVI_MODE_CURRENT, &readBackVal, false ) || !ev_hcovi_get_frange(&viCM, HCOVI_MODE_CURRENT, &FRange))
                            shouldSend = FALSE;
                    }
                    else
                    {   
                        printf("***ERROR*** ev_vi_set_force() - Invalid force mode: %s\n",get_mode_string(vis->ForceMode));
                        shouldSend = FALSE;
                    }
                }
            }
            //before continuing
            if(!shouldSend)
                return;

            if(F_SPECIFIED(vis->ClampMax) && F_SPECIFIED(vis->ClampMin))
            {
                clampMax = vis->ClampMax;
                clampMin = vis->ClampMin; 
                Clamp_Range = HCOVI_RANGE_AUTO;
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
                Clamp_Range = HCOVI_RANGE_AUTO;
            }
            else //not specifed any clamps, read all 3 back from the shadow ram
            {
                if(vis->ForceMode == ev_VISettings::VOLTAGE)
                {
                    if(!ev_hcovi_get_clamps(&viCM,HCOVI_MODE_VOLTAGE, &clampMin, &clampMax, &Clamp_Range))
                        shouldSend = FALSE;
                    //support cadence syntax set ps <pin> to fv measure i max <float>
                    if(F_SPECIFIED(vis->MeasRange))
                        Clamp_Range = hcovi->GetCurrentRange(viCM.slot, viCM.chan, vis->MeasRange);
                }
                else if(vis->ForceMode == ev_VISettings::CURRENT)
                {
                    if(!ev_hcovi_get_clamps(&viCM,HCOVI_MODE_CURRENT, &clampMin, &clampMax, &Clamp_Range))
                        shouldSend = FALSE;
                }
                else
                {
                    printf("***ERROR*** ev_vi_set_force() - Invalid force mode to read back clamps: %s\n",get_mode_string(vis->ForceMode));
                    shouldSend = FALSE;
                }
            }
            if(shouldSend) //no error, program the instrument
            {

                double forceVal;
                if(F_SPECIFIED(vis->ForceValue))
                    forceVal = vis->ForceValue;
                else
                    forceVal = readBackVal;
                //program the instrument - force
                //all required parameters are expected to be set by now
                if(TR_DEBUG(EV_VI_ACTION_EXECUTE, BIT_0, 0))
                {
                    printf("\nhcovi->SetForce: \n\tSlot: %d\n\tChan: %d\n\tForce mode: %s"
                           "\n\tForce value: %f\n\tClamp max: %f\n\tClamp min: %f\n\tClamp range: %s\n\tForce range: %s\n",
                           viCM.slot, viCM.chan, get_mode_string(vis->ForceMode), forceVal, clampMax, clampMin, get_hcovi_range_string(Clamp_Range),
                           get_hcovi_range_string(FRange));
                    fflush(stderr);
                }
                if(vis->ForceMode == ev_VISettings::VOLTAGE)
                    hcovi->SetVoltage(viCM.slot,viCM.chan, forceVal, clampMax, clampMin, Clamp_Range, FRange); 
                else //error already checked above
                    hcovi->SetCurrent(viCM.slot, viCM.chan, forceVal, clampMax, clampMin, FRange);
            }
        }
        if(F_SPECIFIED(vis->MeasRange)) 
        {   
            HCOVI_RANGES MeasureRange;

            if(vis->MeasRange == TR_AUTO_RANGE)
            {
                if(vis->MeasMode == ev_VISettings::VOLTAGE)
                {
                   MeasureRange = hcovi->GetMeasureVoltageRange (EVr_AUTO_START_RANGE);
                   hcovi->SetMeasure(viCM.slot, viCM.chan, HCOVI_MODE_VOLTAGE, MeasureRange, TRUE);
                   double v_range;
                   ev_vi_measure(ev_chan, ev_VISettings::VOLTAGE, (float*)&v_range);
                   v_range = (v_range < 0.0) ? v_range * -1.05 : v_range * 1.05;
                   MeasureRange = hcovi->GetMeasureVoltageRange (v_range);
                         
                }
                else if(vis->MeasMode == ev_VISettings::CURRENT)
                {
                    double i_range = EVr_AUTO_START_RANGE;
                    MeasureRange = hcovi->GetCurrentRange (viCM.slot, viCM.chan, i_range);
                    
                    for(int ii = 0; ii < 3; ii++)
                    {
                        hcovi->SetMeasure(viCM.slot, viCM.chan, HCOVI_MODE_CURRENT, MeasureRange, TRUE);
                        float five_percent = i_range * 0.05;
                        //should there be a delay here????
                        ev_vi_measure(ev_chan, ev_VISettings::CURRENT, (float *)&i_range);
                        i_range = (i_range < 0.0) ? i_range * -1.05 : i_range * 1.05;
                                     
                        if(i_range > five_percent)
                        {
                            MeasureRange = hcovi->GetCurrentRange (viCM.slot, viCM.chan, i_range);
                            break;
                        }
                        i_range = five_percent;
                        MeasureRange = hcovi->GetCurrentRange (viCM.slot, viCM.chan, i_range);
                    }
                }
                else
                {
                    printf("***ERROR*** ev_vi_set_force() - Invalid measure mode %s\n",get_mode_string(vis->MeasMode));
                    shouldSend = FALSE;
                }
            }
            else
            {
                if(vis->MeasMode == ev_VISettings::VOLTAGE)
                    MeasureRange = hcovi->GetVoltageRange ((double)vis->MeasRange);
                else if(vis->MeasMode == ev_VISettings::CURRENT)
                    MeasureRange = hcovi->GetCurrentRange (viCM.slot, viCM.chan, (double)vis->MeasRange);
                else
                {
                    printf("***ERROR*** ev_vi_set_force() - Invalid measure mode %s\n",get_mode_string(vis->MeasMode));
                    shouldSend = FALSE;
                }
            }
            if(shouldSend)
            {
                if(TR_DEBUG(EV_VI_ACTION_EXECUTE, BIT_0, 0))
                {
                    printf("\nhcovi->SetMeasure: \n\tSlot: %d\n\tChan: %d\n\tMeas mode: %s\n\tMeasure range: %s\n\t",
                           viCM.slot, viCM.chan, get_mode_string(vis->MeasMode), get_hcovi_range_string(MeasureRange));
                    fflush(stderr);
                }
                if(vis->MeasMode == ev_VISettings::VOLTAGE)
                    hcovi->SetMeasure(viCM.slot, viCM.chan, HCOVI_MODE_VOLTAGE, MeasureRange, TRUE);
                else //measure mode is current - error already checked above
                    hcovi->SetMeasure(viCM.slot, viCM.chan, HCOVI_MODE_CURRENT, MeasureRange, TRUE);
            }
        }//else if(F_SPECIFIED(vis->MeasRange))     
    }//(viCM.slotType == TH_SLOT_HCOVI)
    else
        printf("***ERROR*** ev_vi_set_force() - SLOT TYPE not yet supported\n");
}
void ev_vi_get_chan_slot(int ev_chan, ev_ChanMap *chMap)
{
    if((chMap != NULL) && (ev_VI_TM::ValidOVI(ev_chan) || ev_VI_TM::ValidVI16(ev_chan) || ev_VI_TM::ValidVI16B(ev_chan) || ev_VI_TM::ValidHCOVI(ev_chan))) 
    {
        chMap->valid_chan_slot = FALSE;
        UTL_RESOURCE_MANAGER *mgr = UTL_RESOURCE_MANAGER::instance();
        int slot, chan;
        mgr->GetSlotAndChannel(ev_chan, slot, chan);
        chMap->slot = slot;
        chMap->chan = chan;
        if(ev_VI_TM::ValidOVI(ev_chan))
            chMap->slotType = TH_SLOT_OVI;
        else if(ev_VI_TM::ValidVI16(ev_chan))
            chMap->slotType = TH_SLOT_VI16;
        else if(ev_VI_TM::ValidVI16B(ev_chan))
            chMap->slotType = TH_SLOT_VI16B;
        else if(ev_VI_TM::ValidHCOVI(ev_chan))
            chMap->slotType = TH_SLOT_HCOVI;
        if(chMap->slot < 0 || chMap->chan < 0)
            return;
        chMap->valid_chan_slot = TRUE;          
    }
}

boolean ev_ovi_get_frange(ev_ChanMap *viCM, VI_CHANNEL_MODE fmode, VI_RANGES *fRange)
{
    boolean flag = FALSE;
    ViHardwareStatus *hs = NULL;
    StiViBoard       *board = NULL; 

    if(fRange == NULL || viCM == NULL)
        return FALSE;

    if(!(viCM->valid_chan_slot))
    {
        printf("***ERROR*** - ev_ovi_get_frange(): cannot get VI slot/chan\n");
        return flag;
    }

    StiVi* ovi = (StiVi *)GetIDriverPointer(viCM->slotType);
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
                *fRange = hs->channelStatus[viCM->chan-1].m_range;
            else
                *fRange = OVI_RANGE_AUTO;
            flag = TRUE;
        }
        else
            printf("***ERROR*** - ev_vi_get_frange(...) cannot get hardware status\n"); 
    }
    else
        printf("***ERROR*** - ev_vi_get_frange(...) cannot get board data\n"); 
    return flag;
}

boolean ev_hcovi_get_frange(ev_ChanMap *viCM, HCOVI_CHANNEL_MODE fmode, HCOVI_RANGES *fRange)
{
    boolean flag = FALSE;
    HcoviHardwareStatus *hs = NULL;
    StiHcoviBoard       *board = NULL; 

    if(fRange == NULL || viCM == NULL)
        return FALSE;
    StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
    if (!hcovi)
    {
        printf("***ERROR*** - ev_hcovi_get_frange(...) cannot get hcovi driver pointer\n"); 
        return flag;
    }
    if(!(viCM->valid_chan_slot))
    {
        printf("***ERROR*** - ev_hcovi_get_frange(): cannot get VI slot/chan\n");
        return flag;
    }


    board = hcovi->GetBoard(viCM->slot);
    if (board)
    {
        hs = board->GetHs();
        if(hs)
        {
            if(fmode == hs->channelStatus[viCM->chan-1].mode)
                *fRange = hs->channelStatus[viCM->chan-1].range;
            else
                *fRange = HCOVI_RANGE_AUTO;
            flag = TRUE;
        }
        else
            printf("***ERROR*** - ev_hcovi_get_frange(...) cannot get hardware status\n"); 
    }
    else
        printf("***ERROR*** - ev_hcovi_get_frange(...) cannot get board data\n"); 
    return flag;
}

boolean ev_ovi_get_fval(ev_ChanMap *viCM, VI_CHANNEL_MODE fmode,  double *fval, bool bSuppress)
{
    boolean flag = FALSE;
    ViHardwareStatus *hs = NULL;
    StiViBoard       *board = NULL; 

    if(fval == NULL || viCM == NULL)
        return FALSE;
    
    StiVi* ovi = (StiVi *)GetIDriverPointer(viCM->slotType);
    if (!ovi)
    {
        if( !bSuppress ){
            printf("***ERROR*** - ev_vi_get_frange(...) cannot get ovi driver pointer\n");
        } 
        return flag;
    }
    if(!(viCM->valid_chan_slot))
    {                
        if( !bSuppress ){
            printf("***ERROR*** - ev_ovi_get_fval(): cannot get VI slot/chan\n");
        }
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
            {
                if( !bSuppress )
                    printf("***ERROR*** - ev_vi_get_fval(...) force mode mismatch: expected: %s, actual: %s\n", 
                       get_mode_string((ev_VISettings::ev_VIMode)fmode),
                       get_mode_string((ev_VISettings::ev_VIMode)hs->channelStatus[viCM->chan-1].m_mode)) ;
            }
        }
        else
        {
            if( !bSuppress )
                printf("***ERROR*** - ev_vi_get_fval(...) cannot get hardware status\n"); 
        }
    }
    else
    {
        if( !bSuppress )
            printf("***ERROR*** - ev_vi_get_fval(...) cannot get board data\n"); 
    }
    return flag;
}


boolean ev_hcovi_get_fval(ev_ChanMap *viCM, HCOVI_CHANNEL_MODE fmode,  double *fval, bool bSuppress )
{
    boolean flag = FALSE;
    HcoviHardwareStatus *hs = NULL;
    StiHcoviBoard       *board = NULL; 

    if(fval == NULL || viCM == NULL)
        return FALSE;
    
    StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
    if (!hcovi)
    {
        if( !bSuppress )
            printf("***ERROR*** - ev_hcovi_get_frange(...) cannot get hcovi driver pointer\n"); 
        return flag;
    }
    if(!(viCM->valid_chan_slot))
    {
        if( !bSuppress )
            printf("***ERROR*** - ev_hcovi_get_fval(): cannot get VI slot/chan\n");
        return FALSE;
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
            {
                if( !bSuppress )
                    printf("***ERROR*** - ev_hcovi_get_fval(...) force mode mismatch: expected: %s, actual: %s\n", 
                       get_mode_string((ev_VISettings::ev_VIMode)fmode),
                       get_mode_string((ev_VISettings::ev_VIMode)hs->channelStatus[viCM->chan-1].mode)) ;
            }
        }
        else
        {
            if( !bSuppress ) 
                printf("***ERROR*** - ev_hcovi_get_fval(...) cannot get hardware status\n"); 
        }
    }
    else
    {
        if( !bSuppress )
            printf("***ERROR*** - ev_hcovi_get_fval(...) cannot get board data\n"); 
    }
    return flag;
}

boolean ev_ovi_get_clamps(ev_ChanMap *viCM, VI_CHANNEL_MODE fmode, double *clamp_lo, double *clamp_hi, VI_RANGES *clamp_range)
{
    boolean flag = FALSE;
    ViHardwareStatus *hs = NULL;
    StiViBoard       *board = NULL; 
    
    if(clamp_lo == NULL || clamp_hi == NULL || clamp_range == NULL || viCM == NULL)
        return FALSE;
    
    
    StiVi* ovi = (StiVi *)GetIDriverPointer(viCM->slotType);
    if (!ovi)
    {
        printf("***ERROR*** - ev_vi_get_clamps(...) cannot get ovi driver pointer\n"); 
        return flag;
    }
    if(!(viCM->valid_chan_slot))
    {
        printf("***ERROR*** - ev_ovi_get_clamps(): cannot get VI slot/chan\n");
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
            }
            else if(fmode == VI_MODE_VOLTAGE)
            {
                *clamp_hi =  0.1; //100mA per channel
                *clamp_lo = -0.1; //-100mA per channel
                *clamp_range = VI_RANGE_AUTO;
            }
            else
            {
                *clamp_hi =  1.6; //  1.6V
                *clamp_lo = -1.6; // -1.6V
                *clamp_range = VI_RANGE_AUTO;
            }
            flag = TRUE;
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
    
    StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
    if (!hcovi)
    {
        printf("***ERROR*** - ev_vi_get_clamps(...) cannot get ovi driver pointer\n"); 
        return flag;
    }
    if(!(viCM->valid_chan_slot))
    {
        printf("***ERROR*** - ev_vi_get_settings(): cannot get VI slot/chan\n");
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
                if(fmode == HCOVI_MODE_VOLTAGE)
                {
                    *clamp_hi *= hcovi->ParallelChannels(viCM->slot, viCM->chan);
                    *clamp_lo *= hcovi->ParallelChannels(viCM->slot, viCM->chan);
                }
                *clamp_range = hs->channelStatus[viCM->chan-1].clampRange;                
            }
            else if(fmode == HCOVI_MODE_VOLTAGE)
            {
                *clamp_hi =  0.1 * hcovi->ParallelChannels(viCM->slot, viCM->chan); //  100mA per channel
                *clamp_lo = -0.1 * hcovi->ParallelChannels(viCM->slot, viCM->chan); // -100mA per channel
                *clamp_range = HCOVI_RANGE_AUTO;
            }
            else
            {
                *clamp_hi =  2.0; //  2V
                *clamp_lo = -2.0; // -2V
                *clamp_range = HCOVI_RANGE_AUTO;
            }
            flag = TRUE;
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
    double tmp;

    if(res == NULL)
        return -1;
    
    ev_ChanMap viCM;
    ev_vi_get_chan_slot(ev_chan, &viCM); //convert enVision chan to instrument slot and chan 
    if(!viCM.valid_chan_slot)
    {
        printf("***ERROR*** - ev_vi_measure(): cannot get VI slot/chan for %s\n",get_vi_chan_string(ev_chan));
        return -1;
    }

    if(viCM.slotType == TH_SLOT_OVI || viCM.slotType == TH_SLOT_VI16 || viCM.slotType == TH_SLOT_VI16B)
    {

        StiVi* ovi = (StiVi *)GetIDriverPointer(viCM.slotType);
        if (!ovi)
        {
            printf("***ERROR*** - ev_vi_measure(...) cannot get ovi driver pointer\n"); 
            return -1;
        }
        if(meas_mode == ev_VISettings::VOLTAGE)
        {
            if(I_SPECIFIED(samples))
            {
                if(!F_SPECIFIED(period))
                    period = SAMPLE_PERIOD_MINIMUM;
                tmp = ovi->MeasureAverageVoltage(viCM.slot, viCM.chan, samples, period);
            }
            else
                ovi->MeasureVoltage(viCM.slot, viCM.chan, &tmp);
        }
        else if(meas_mode == ev_VISettings::CURRENT)
        {
           if(I_SPECIFIED(samples))
           {
               if(!F_SPECIFIED(period))
                   period = SAMPLE_PERIOD_MINIMUM;
               tmp = ovi->MeasureAverageCurrent(viCM.slot, viCM.chan, samples, period);
           }
           else
                ovi->MeasureCurrent(viCM.slot, viCM.chan, &tmp); 
        }
    }
    else if(viCM.slotType == TH_SLOT_HCOVI)
    {
        HCOVI_CHANNEL_MODE Instr_Meas_Mode;
        StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
        if (!hcovi)
        {
            printf("***ERROR*** - ev_vi_measure(...) cannot get hcovi driver pointer\n"); 
            return -1;
        }
        if(!ev_hcovi_get_measure_mode(&viCM, &Instr_Meas_Mode))
            return -1;
      
        if(meas_mode == ev_VISettings::VOLTAGE)
        {
            if(Instr_Meas_Mode != HCOVI_MODE_VOLTAGE)
                hcovi->SetMeasure(viCM.slot, viCM.chan, HCOVI_MODE_VOLTAGE,HCOVI_RANGE_8V);// set highest range if the user does not specify range
        }
        else if(meas_mode == ev_VISettings::CURRENT)
        {
            if(Instr_Meas_Mode != HCOVI_MODE_CURRENT)
                hcovi->SetMeasure(viCM.slot, viCM.chan, HCOVI_MODE_CURRENT,HCOVI_RANGE_1A);// set highest range if the user does not specify range
        }
        else
        {
            printf("***ERROR*** ev_vi_measure() - Invalid measure mode: %s\n",get_mode_string(meas_mode));
            return -1;
        }
        if(!I_SPECIFIED(samples))
            samples = 1;
        if(!F_SPECIFIED(period))
            period = SAMPLE_PERIOD_MINIMUM;	
        
        if(meas_mode == ev_VISettings::VOLTAGE)
            tmp = hcovi->MeasureAverageVoltage(viCM.slot, viCM.chan, HCOVI_RANGE_NO_CHANGE, samples, period);
        else
            tmp =  hcovi->MeasureAverageCurrent(viCM.slot, viCM.chan, samples, period);
                 
    }
    else
        printf("***ERROR*** - ev_vi_measure(...) SLOT TYPE not yet supported\n");

    TR_DEBUG1(EV_VI_ACTION_EXECUTE, BIT_0, 0,"\n\t\tMeasured data     : %f\n",tmp);
    if(tmp == INVALID_FLOAT)
        tmp = TR_NO_FLOAT;
    *res = (float)tmp;
     
    return 0; 
}

boolean ev_hcovi_get_measure_mode(ev_ChanMap *viCM, HCOVI_CHANNEL_MODE *meas_mode)
{
    boolean flag = FALSE;
    HcoviHardwareStatus *hs = NULL;
    StiHcoviBoard       *board = NULL;

    if(meas_mode == NULL || viCM == NULL)
        return FALSE;

    if(!(viCM->valid_chan_slot))
    {
        printf("***ERROR*** - ev_hcovi_get_measure_mode(): cannot get VI slot/chan\n");
        return FALSE;
    }

    StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
    if (!hcovi)
    {
        printf("***ERROR*** - ev_hcovi_get_measure_mode(...) cannot get ovi driver pointer\n");
        return flag;
    }
    board = hcovi->GetBoard(viCM->slot);
    if (board)
    {
        hs = board->GetHs();
        if(hs)
        {
            *meas_mode = hs->channelStatus[viCM->chan-1].measureMode;
            flag = TRUE;
        }
        else
            printf("***ERROR*** - ev_hcovi_get_measure_mode(...) cannot get hardware status\n");
    }
    else
        printf("***ERROR*** - ev_hcovi_get_measure_mode(...) cannot get board data\n");
    return flag;
}


void ev_vi_set_compensation(int ev_chan, float capValue, float compIRange, float gain, float timeConst)
{
    
    ev_ChanMap viCM;
    ev_vi_get_chan_slot(ev_chan, &viCM); //convert enVision chan to instrument slot and chan 
    if(!viCM.valid_chan_slot)
    {
        printf("***ERROR*** - ev_vi_set_compensation(): cannot get VI slot/chan for %s\n",get_vi_chan_string(ev_chan));
        return;
    }

    if(viCM.slotType == TH_SLOT_HCOVI)
    {
        StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
        if (!hcovi)
        {
            printf("***ERROR*** - ev_vi_set_compensation(...) cannot get hcovi driver pointer\n");
            return;
        }
        hcovi->SetCompensation(viCM.slot, viCM.chan, capValue, compIRange, gain, timeConst);
        TR_DEBUG6(EV_VI_ACTION_EXECUTE, BIT_0, 0,"\nhcovi->SetCompensation: \n\tSlot: %d\n\tChan: %d\n\tCapVal: %f\n\tCurrent Range: %f\n\tGain: %f\n\tTimeConst: %f\n",
                  viCM.slot, viCM.chan, capValue, compIRange, gain, timeConst);
    }
    else
        printf("***ERROR*** - ev_vi_set_compensation(...) SLOT TYPE not yet supported\n");
}
void ev_vi_set_parallel(int ev_masterChan, unsigned int *slaveChans, unsigned short chanNum, ev_VISettings::ev_VIParallelMode parallelMode)
{
    ev_ChanMap viCM;
    ev_vi_get_chan_slot(ev_masterChan, &viCM); //convert enVision chan to instrument slot and chan 
    if(!viCM.valid_chan_slot)
    {
        printf("***ERROR*** - ev_vi_set_parallel(): cannot get VI slot/chan for %s\n",get_vi_chan_string(ev_masterChan));
        return;
    }

    if(viCM.slotType == TH_SLOT_HCOVI)
    {
        StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
        if (!hcovi)
        {
            printf("***ERROR*** - ev_vi_set_parallel(...) cannot get hcovi driver pointer\n");
            return;
        }
        boolean parallel = TRUE;
        if(parallelMode != ev_VISettings::CONNECT_PARALLEL)
            parallel = FALSE;
        hcovi->SetParallel(viCM.slot, viCM.chan, slaveChans, chanNum, parallel);
        if(TR_DEBUG(EV_VI_ACTION_EXECUTE, BIT_0, 0))
        {
            printf("\n\thcovi->SetParallel\n");
            printf("\tMode: %s\n", parallelMode == ev_VISettings::CONNECT_PARALLEL ? "CONNECT" : "DISCONNECT");
            printf("\tMaster chan:  slot: %d chan: %d\n", viCM.slot, viCM.chan);
            printf("\tSlave chans:  ");
            for(int i = 0; i < chanNum; i++)
                printf("%d ", slaveChans[i]);
        }
    }
    else
        printf("***ERROR*** - ev_vi_set_parallel(...) SLOT TYPE not yet supported\n");
}

boolean ev_vi_cbit( int ev_chan, int command )
{

    ev_ChanMap        viCM;
    int               sts = -1;

    ev_vi_get_chan_slot(ev_chan, &viCM); //convert enVision chan to instrument slot and chan
    if(!viCM.valid_chan_slot)
    {
        printf("***ERROR*** - ev_vi_cbit(): cannot get VI slot/chan for %s\n",get_vi_chan_string(ev_chan));
        return sts;
    }
    
    if(viCM.slotType == TH_SLOT_OVI )
    {
        StiVi* ovi = (StiVi *)GetIDriverPointer(TH_SLOT_OVI);     

        if (!ovi)
        {
            printf("***ERROR*** - ev_vi_cbit (...) cannot get ovi driver pointer\n"); 
            return sts;
        }
      // UINT pin ; pin  = CHAN(x)  CHAN(x)
        if(command ==1)
            ovi->SetCBits(viCM.slot, viCM.chan, VI_RELAY_OPEN );
        else 
            ovi->SetCBits(viCM.slot, viCM.chan, VI_RELAY_CLOSE );	
        return 0;      
    }
    else if(viCM.slotType == TH_SLOT_HCOVI)
    {
        StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
        if (!hcovi)
        {
            printf("***ERROR*** - ev_vi_cbit (...): cannot get hcovi driver pointer\n");
            return sts;
        }
        if(command ==1)
            hcovi->SetCBits(viCM.slot, viCM.chan, HCOVI_RELAY_OPEN );
        else 
            hcovi->SetCBits(viCM.slot, viCM.chan, HCOVI_RELAY_CLOSE );
        return 0;	
    }   
    else
    {
        printf("***ERROR*** - ev_vi_cbit(...) SLOT TYPE not yet supported\n");
        return sts;
    }
}

int ev_vi_get_cbit( int ev_chan )
{
    ev_ChanMap        viCM;
    ev_vi_get_chan_slot(ev_chan, &viCM); //convert enVision chan to instrument slot and chan
    if(!viCM.valid_chan_slot)
    {
        printf("***ERROR*** - ev_vi_get_cbit(): cannot get VI slot/chan for %s\n",get_vi_chan_string(ev_chan));
        return 0;
    }

    if( viCM.slotType == TH_SLOT_OVI ) {
        StiVi* ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
        // 0 = open, 1 = closed
        STEPREG controlRegisterValue = GetShadowedRegister(viCM.slot, CBITS);
        UINT chanMask = ( 1 << (viCM.chan - 1) ); // chan is 1 based so subtract 1 to get 0 based
        return ( controlRegisterValue & chanMask );
    } else if( viCM.slotType == TH_SLOT_HCOVI ) {
        StiHcovi* hcovi = (StiHcovi*) GetIDriverPointer(TH_SLOT_HCOVI);
        // 0 = open, 1 = closed
        STEPREG controlRegisterValue = GetShadowedRegister(viCM.slot, HCOVI_RELAY_CBIT + RELAY_FORCE);
        UINT chanMask = ( 1 << (viCM.chan - 1) ); // chan is 1 based so subtract 1 to get 0 based
        return ( controlRegisterValue & chanMask );
    } else {
        printf("***ERROR*** - ev_vi_cbit(...) SLOT TYPE not yet supported\n");
        return 0;
    }
}

boolean ev_fpga_cbit( int reg, int data )
{
  StiIDriver::WriteDutBusRegister(reg,data);
  return 0;
}

boolean ev_DVM_connect (evTestCh *chanList, unsigned short chanNum)
{
    int               sts = -1;
    
    Sba* sba = (Sba*) GetIDriverPointer(TH_SLOT_SSBA);
    if (!sba)
    {
      printf("***ERROR*** - ev_DVM_connect(...) cannot get SSBA driver pointer\n"); 
      return sts;
    }
    for (int count = 0; count < chanNum; count++)
      sts = sba->ConnectDVMVoltage(chanList[count]);

     return sts;  
}

boolean ev_DVM_disconnect (evTestCh *chanList, unsigned short chanNum)
{
    int               sts = -1;
  
    Sba* sba = (Sba*) GetIDriverPointer(TH_SLOT_SSBA);
    if (!sba)
    {
      printf("***ERROR*** - ev_DVM_connect(...) cannot get SSBA driver pointer\n"); 
      return sts;
    }
    sts = sba->DisconnectDVM();

     return sts;  
}
#else // not TPA or TPA_SIM

int32 ev_get_testheadtype( )
{
   int32 test_head = StiIDriver::GetSysType();
   return test_head;
}

#endif








