
/* 
 * This class provides a VI driver wrapper on top of tc_driver_comm
 *
 * 2/2005 Brune
 *
 */


#include <stdio.h>
#include <tc_driver_vi.hxx>
#include <tpa_struct.h>
#include <tpa_stage3.h>

#if defined(PHASE_TPA) || defined(PHASE_TPA_SIM)
//FIXME!!!
#if defined (VX6) && defined (VI_FROM_TPA)
#include "IDrivers.h"
#include "Ovi/ViBoard.h"
#include "Hcovi/HcoviBoard.h"
#include "InitTester.h"
#include "mtplib/evx_typedefs.hxx"
#include <rtts_macros.h>


// From EVm_TM_vi.h

typedef struct ev_ChanMap{
     int slot;
     int chan;
     TESTHEAD_SLOT_TYPE slotType;
     boolean valid_chan_slot;
     ev_ChanMap(){valid_chan_slot = FALSE;} 
};

#define EVr_AUTO_DEF_VRANGE     16.0
#define EVr_AUTO_START_RANGE    200e-3      /* default starting current range for TR_AUTO_RANGE */
  
void ev_vi_gate(int ev_chan, ev_VISettings::ev_VIGate gate);
void ev_vi_connect(int ev_chan, ev_VISettings::ev_VIConnectMode cm, ev_VISettings::ev_VISwitchMode sm);
void ev_vi_connect_analog_bus(int ev_chan, ev_VISettings::ev_VIAbusMode abm, ev_VISettings::ev_VISwitchMode sm);
boolean ev_ovi_get_meas_vrange(ev_ChanMap *viCM, VI_RANGES *vrange);
boolean ev_hcovi_get_meas_vrange(ev_ChanMap *viCM, HCOVI_RANGES *vrange);
void ev_vi_get_chan_slot(int ev_chan, ev_ChanMap *chMap=NULL);
void ev_vi_set_force(int ev_chan, ev_VISettings *vis=NULL);
boolean ev_ovi_get_frange(ev_ChanMap *viCM, VI_CHANNEL_MODE fmode, VI_RANGES *frange=NULL);
boolean ev_ovi_get_clamps(ev_ChanMap *viCM, VI_CHANNEL_MODE fmode, double *clamp_lo=NULL, double *clamp_hi=NULL, VI_RANGES *clamp_range=NULL);
boolean ev_hcovi_get_clamps(ev_ChanMap *viCM, HCOVI_CHANNEL_MODE fmode, double *clamp_lo, double *clamp_hi, HCOVI_RANGES *clamp_range);
int ev_vi_measure(int ev_chan, ev_VISettings::ev_VIMode meas_mode, float *res=NULL, int samples=1, double period=TR_NO_FLOAT);
int ev_vi_get_settings(int ev_chan, ev_VISettings *vis);
boolean ev_ovi_get_force_mode(ev_ChanMap *viCM, VI_CHANNEL_MODE *fmode);
boolean ev_ovi_set_meas_mode(ev_ChanMap *viCM, VI_CHANNEL_MODE mode, VI_RANGES range);
boolean ev_hcovi_set_meas_mode(ev_ChanMap *viCM, HCOVI_CHANNEL_MODE mode, HCOVI_RANGES range);
boolean ev_ovi_get_fval(ev_ChanMap *viCM, VI_CHANNEL_MODE fmode, double *fval);

#include <ev_TM_vi.hxx>
#endif
#endif


#if !defined(PHASE_TPA) && !defined(PHASE_TPA_SIM)

void
tc_driver_VI::tc_driver_VI_action_server()
{
#if 0
	commReady(TC_2_TPA,OVI);  // ready to read from TPA
	int num_channels = 0;
	int32 *channels = NULL;
	int32 *settings = NULL;
	int32 *data = NULL;
	int ret = 0;
	int action_size;
	ev_VIAction action;
	ev_VISettings *vis;
	int32 *measuriments = NULL;
	int wait;
	int wait_size;
	int dummy = 0;
	int32 *wait_ptr = &wait;

	// read the channels out
	readData(TPA_2_TC, num_channels, channels );

	// read the action command
	readData(TPA_2_TC, action_size, data);
	action = (ev_VIAction)*data;

	// read the setttings out
	switch (action)
	{
		case VI_SET_AND_MEASURE:
		case VI_MULTI_SET_AND_MEASURE:
			measuriments = new int32[num_channels];
		case VI_SET:
		case VI_MULTI_SET:
		    readData(TPA_2_TC, dummy, settings );
		    vis = (ev_VISettings *)settings;
		    break;
		case VI_GET_SETTINGS:
		    vis = new ev_VISettings[num_channels];
		    break;
	}

	readData(TPA_2_TC, wait_size, wait_ptr );

	// ok now make the call
	//ret = ev_vi_action_execute(/*(evTestCh *)*/channels, (unsigned short)num_channels, action, vis, (float *)measuriments, *wait_ptr);
	if( action == VI_GET_SETTINGS )
	{
		writeData(TC_2_TPA, num_channels, sizeof(ev_VISettings), (int32 *)vis );
		free( vis );
	}
	else if( *wait_ptr )
	{
		writeData( TC_2_TPA, num_channels, sizeof(int32), measuriments );
		free(measuriments);
	}
	// send the return value back
	writeData(TC_2_TPA, 1, sizeof(int), &ret);
#endif

}

#else


// TPA interface

int
tc_driver_VI::tc_driver_VI_action_execute( 
		evTestCh *channels, 
		unsigned short num_channels, 
		ev_VIAction action, 
                ev_VISettings *vis, 
		float * measuriments, 
		boolean wait )
{
	int ret = 0;
	int dummy = 0;
	int num_measuriments = 0;
	int num_settings = 0;
	int *ret_ptr = &ret;

	int32* measuriment_data = NULL;
	int32* settings_ptr = NULL;


	commReady(TPA_2_TC,OVI);

	// send the channels across
	writeData(TPA_2_TC, (int) num_channels, sizeof(int), (int *)channels);

	// send the action command over
	writeData(TPA_2_TC, 1, sizeof(action), (int *)&action);

	// send the settings over
	switch (action)
	{
		case VI_SET:
		case VI_SET_AND_MEASURE:
		    // just get 1 struct -all channels are the same
		    writeData(TPA_2_TC, 1, sizeof(ev_VISettings), (int *)vis);
		    break;
		case VI_MULTI_SET:
		case VI_MULTI_SET_AND_MEASURE:
		    // get a struct for each channel
		    writeData(TPA_2_TC, (int) num_channels, sizeof(ev_VISettings), (int *)vis);
		    break;
		case VI_GET_SETTINGS:
		    break;
	}

	writeData(TPA_2_TC, 1, sizeof(int), (int *)&wait);
	//TR_DEBUG1(TC_DRIVERS,BIT_1,0," tc_driver_VI_action_execute: Action: %d: \n",action);
	
	if( action == VI_GET_SETTINGS )
	{
		readData(TC_2_TPA, num_settings, settings_ptr );
		if(vis)
			memcpy(vis,settings_ptr,num_settings * sizeof(int32));
	}
	else if( wait )
	{
		readData(TC_2_TPA, num_measuriments, measuriment_data );
                if(measuriments)
                    memcpy(measuriments, measuriment_data, num_measuriments * sizeof(int32));

	}

	// get the return value and return it
	readData(TC_2_TPA, dummy, ret_ptr );

	return ret;

}

#endif

#if !defined(TPA)
// thise routines map our class into global space

void
tc_driver_vi_Server ()
{
	tc_driver_VI *tdc = (tc_driver_VI *)&tr_tpa[0].tpa_dpr->tc_comm;
	tdc->tc_driver_VI_action_server();

}

boolean
tc_driver_vi_dataWaiting()
{
	tc_driver_VI *tdc = (tc_driver_VI *)&tr_tpa[0].tpa_dpr->tc_comm;
	return tdc->tc_driver_VI_dataWaiting();
}

#else

#if defined (VX6) && defined (VI_FROM_TPA)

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
            return NULL;
        }
        StiHcoviBoard *HcoviBoard = hcovi->GetBoard(viCM.slot);
        if(HcoviBoard)
        {
     /*       HcoviHardwareStatus *HcoviHs = HcoviBoard->GetHs();   
            if(HcoviHs)
            {
                vis->ForceValue = (float)HcoviHs->channelStatus[viCM.chan-1].forceDac;
                vis->ForceMode  = (ev_VISettings::ev_VIMode)HcoviHs->channelStatus[viCM.chan-1].mode;
                vis->MeasMode   = (ev_VISettings::ev_VIMode)HcoviHs->channelStatus[viCM.chan-1].measureMode;
                vis->ForceRange = hcovi->RangeMaximum(HcoviHs->channelStatus[viCM.chan].range);
                vis->MeasRange  = hcovi->MVRangeMaximum(HcoviHs->channelStatus[viCM.chan-1].measureRange);
                if(vis->MeasMode == ev_VISettings::CURRENT)
                {
                    vis->ClampMax   = (float)HcoviHs->channelStatus[viCM.chan-1].clampIHiDac;
                    vis->ClampMin   = (float)HcoviHs->channelStatus[viCM.chan-1].clampILoDac;
                    vis->ClampRange = hcovi->RangeMaximum(HcoviHs->channelStatus[viCM.chan-1].iClampRange);
                }
                else if(vis->MeasMode == ev_VISettings::VOLTAGE)
                {
                    vis->ClampMax   = (float)HcoviHs->channelStatus[viCM.chan-1].clampVHiDac;
                    vis->ClampMin   = (float)HcoviHs->channelStatus[viCM.chan-1].clampVLoDac;
                    vis->ClampRange = hcovi->RangeMaximum(HcoviHs->channelStatus[viCM.chan-1].vClampRange);
                }
                else
                {
                    vis->ClampMax   = TR_NO_FLOAT;
                    vis->ClampMin   = TR_NO_FLOAT;
                    vis->ClampRange = TR_NO_FLOAT;
                }           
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
            else*/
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
    VI_RANGES         FRange, VRange, Clamp_Range;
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
        StiVi* ovi = (StiVi *)GetIDriverPointer(viCM.slotType);
        if (!ovi)
        {
            printf("***ERROR*** - ev_vi_set_force(...) cannot get ovi driver pointer\n"); 
            return; 
        }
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
            if(!shouldSend) 
                return;

            //clamps 
            if(F_SPECIFIED(vis->ClampMax) && F_SPECIFIED(vis->ClampMin))
            {
                clampMax = vis->ClampMax;
                clampMin = vis->ClampMin;   
                if(F_SPECIFIED(vis->MeasRange))
                {
                    if(vis->ForceMode == ev_VISettings::VOLTAGE)
                        Clamp_Range = ovi->GetCurrentRange(viCM.slot,vis->MeasRange);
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
                        Clamp_Range = ovi->GetCurrentRange(viCM.slot,vis->MeasRange);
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
                    shouldSend = ev_ovi_get_clamps(&viCM,VI_MODE_VOLTAGE, &clampMin, &clampMax, &Clamp_Range);
                    //support cadence syntax set ps <pin> to fv measure i max <float>
                    if(F_SPECIFIED(vis->MeasRange))
                        Clamp_Range = ovi->GetCurrentRange(viCM.slot,vis->MeasRange);
                }
                else 
                    shouldSend = ev_ovi_get_clamps(&viCM,VI_MODE_CURRENT, &clampMin, &clampMax, &Clamp_Range); 
                
            }
            if(!shouldSend)
                 return;
           
            if(vis->ForceMode == ev_VISettings::VOLTAGE)
                VRange = FRange;
            else //current
            {
                if(F_SPECIFIED(vis->MeasRange))
                    VRange = ovi->GetMeasureVoltageRange ( viCM.slot,vis->MeasRange);
                else
                    shouldSend = ev_ovi_get_meas_vrange(&viCM, &VRange);
                if(!shouldSend)
                    return;
            }

            //program the instrument
            //all required parameters are expected to be set by now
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
        StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
        /*if (!hcovi)
        {*/
            printf("***ERROR*** - ev_vi_set_force(...) cannot get hcovi driver pointer\n"); 
            return; 
        /*}
        if(F_SPECIFIED(vis->ForceValue))
        {
            HCOVI_RANGES hcoviFRange;
            // force range
            if(F_SPECIFIED(vis->ForceRange))
            {
                if(vis->ForceMode == ev_VISettings::VOLTAGE)
                        hcoviFRange = hcovi->GetVoltageRange((double)vis->ForceRange);
                else
                        hcoviFRange = hcovi->GetCurrentRange((double)vis->ForceRange);;
                
            }
            else 
                hcoviFRange = HCOVI_RANGE_NO_CHANGE;
            if(vi_debug())
            {
                printf("\novi->SetForce: \n\tSlot: %d\n\tChan: %d\n\tForce mode: %s"
                       "\n\tForce value: %f\n\tForce range: %s\n",viCM.slot, viCM.chan, 
                       get_mode_string(vis->ForceMode), vis->ForceValue, get_hcovi_range_string(hcoviFRange),
                       get_hcovi_range_string(hcoviFRange));
                fflush(stderr);
            }
            if(vis->ForceMode == ev_VISettings::VOLTAGE)
                hcovi->SetVoltage(viCM.slot, viCM.chan, vis->ForceValue, hcoviFRange);    
            else
                hcovi->SetCurrent(viCM.slot, viCM.chan, vis->ForceValue, hcoviFRange);
				
        }
            //clamps 
        if(F_SPECIFIED(vis->ClampMax) && F_SPECIFIED(vis->ClampMin))
        {
            clampMax = vis->ClampMax;
            clampMin = vis->ClampMin;   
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
        }
        if(F_SPECIFIED(vis->ClampMax) || F_SPECIFIED(vis->ClampMin))
        {
            if(vis->ForceMode == ev_VISettings::VOLTAGE)
            {
                if(vi_debug())
                {
                    printf("\nhcovi->SeVClamp: \n\tSlot: %d\n\tChan: %d\n\tClampVMax: %f\n\tClampVMin: %f\n",viCM.slot, viCM.chan, 
                           clampMax, clampMin);
                    fflush(stderr);
                }
                hcovi->SetVClamps(viCM.slot, viCM.chan, clampMax, clampMin);
            }
            else
            {
                if(vi_debug())
                {
                    printf("\nhcovi->SeVIlamp: \n\tSlot: %d\n\tChan: %d\n\tClampIMax: %f\n\tClampIMin: %f\n",viCM.slot, viCM.chan, 
                           clampMax, clampMin);
                    fflush(stderr);
                }
                hcovi->SetIClamps(viCM.slot, viCM.chan, clampMax, clampMin);
            }
        }            
        if(F_SPECIFIED(vis->MeasRange)) 
        {   
            HCOVI_RANGES HcoviMeasRange;

            if(vis->MeasRange == TR_AUTO_RANGE)
            {
                if(vis->MeasMode == ev_VISettings::VOLTAGE)
                {
                   HcoviMeasRange = hcovi->GetMeasureVoltageRange(EVr_AUTO_START_RANGE);
                   hcovi->SetMeasure(viCM.slot, viCM.chan, HCOVI_MODE_VOLTAGE, HcoviMeasRange);
                   double v_range;
                   ev_vi_measure(ev_chan, ev_VISettings::VOLTAGE, (float*)&v_range);
                   v_range = (v_range < 0.0) ? v_range * -1.05 : v_range * 1.05;
                   HcoviMeasRange = hcovi->GetMeasureVoltageRange(v_range);
                         
                }
                else //MeasMode == CURRENT
                {
                    double i_range = EVr_AUTO_START_RANGE;
                    if(!ev_hcovi_get_clamps(&viCM, HCOVI_MODE_CURRENT, &clampMin, &clampMax, &HcoviMeasRange));
                    	return;
                    for(int ii = 0; ii < 3; ii++)
                    {
                        hcovi->SetIClamps(viCM.slot, viCM.chan, clampMax, clampMin,HcoviMeasRange);                             
                        float five_percent = i_range * 0.05;
                        //should there be a delay here????
                        ev_vi_measure(ev_chan, ev_VISettings::CURRENT, (float *)&i_range);
                        i_range = (i_range < 0.0) ? i_range * -1.05 : i_range * 1.05;
                                     
                        if(i_range > five_percent)
                        {
                            HcoviMeasRange = hcovi->GetCurrentRange(i_range);
                            break;
                        }
                        i_range = five_percent;
                        HcoviMeasRange = hcovi->GetCurrentRange(i_range);
                    }

                }
            }
            else
            {
                if(vis->MeasMode == ev_VISettings::VOLTAGE)
                    HcoviMeasRange = hcovi->GetVoltageRange(vis->MeasRange);
                else
                    HcoviMeasRange = hcovi->GetCurrentRange(vis->MeasRange);
            }
            if(vi_debug())
            {
                printf("\nhcovi->SetMeasure: \n\tSlot: %d\n\tChan: %d\n\tMeas mode: %s\n\tMeasure range: %s\nn",
                       viCM.slot, viCM.chan, get_mode_string(vis->MeasMode), get_hcovi_range_string(HcoviMeasRange));
                fflush(stderr);
            }
            if(vis->MeasMode == ev_VISettings::VOLTAGE)
                hcovi->SetMeasure(viCM.slot, viCM.chan, HCOVI_MODE_VOLTAGE, HcoviMeasRange); 
            else
            {
                hcovi->SetIClamps(viCM.slot, viCM.chan, clampMax, clampMin,HcoviMeasRange);
                 //This is a hack - Ken Spargo will revisit this issue for OVI/VI16
                ev_hcovi_set_meas_mode(&viCM, HCOVI_MODE_CURRENT, HcoviMeasRange);
            }
        }//else if(F_SPECIFIED(vis->MeasRange))
        */ 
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
    
    if(viCM->slotType == TH_SLOT_OVI || viCM->slotType == TH_SLOT_VI16)
    {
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
    }                
    return flag;
}

boolean ev_ovi_get_fval(ev_ChanMap *viCM, VI_CHANNEL_MODE fmode,  double *fval)
{
    boolean flag = FALSE;
    ViHardwareStatus *hs = NULL;
    StiViBoard       *board = NULL; 

    if(fval == NULL || viCM == NULL)
        return FALSE;
    
    if(viCM->slotType == TH_SLOT_OVI || viCM->slotType == TH_SLOT_VI16)
    {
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
    }                
    return flag;
}



boolean ev_ovi_get_meas_vrange(ev_ChanMap *viCM, VI_RANGES *vRange)
{
    boolean flag = FALSE;
    
    if(vRange == NULL || viCM == NULL)
        return FALSE;
    
    StiVi* ovi = (StiVi *)GetIDriverPointer(viCM->slotType);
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

boolean ev_ovi_get_force_mode(ev_ChanMap *viCM, VI_CHANNEL_MODE *fmode)
{
    boolean flag = FALSE;
    ViHardwareStatus *hs = NULL;
    StiViBoard       *board = NULL; 

    if(fmode == NULL || viCM == NULL)
        return FALSE;
    
    if(viCM->slotType == TH_SLOT_OVI || viCM->slotType == TH_SLOT_VI16)
    {
        StiVi* ovi = (StiVi *)GetIDriverPointer(viCM->slotType);
        if (!ovi)
        {
            printf("***ERROR*** - ev_vi_get_force_mode(...) cannot get ovi driver pointer\n"); 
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
                printf("***ERROR*** - ev_vi_get_force_mode(...) cannot get hardware status\n"); 
        }
        else
            printf("***ERROR*** - ev_vi_get_force_mode(...) cannot get board data\n"); 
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
    
    fmode;
    return FALSE;
	/*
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
            if(fmode == HCOVI_MODE_VOLTAGE)
            {
                *clamp_hi = hs->channelStatus[viCM->chan-1].clampIHiDac;
                *clamp_lo = hs->channelStatus[viCM->chan-1].clampILoDac;
                *clamp_range = hs->channelStatus[viCM->chan-1].iClampRange;     
				
            }
            else
            {
                *clamp_hi = hs->channelStatus[viCM->chan-1].clampVHiDac;
                *clamp_lo = hs->channelStatus[viCM->chan-1].clampVLoDac;
                *clamp_range = hs->channelStatus[viCM->chan-1].vClampRange;     
            }
            flag = TRUE;
        }
        else
            printf("***ERROR*** - ev_vi_get_clamps(...) cannot get hardware status\n"); 
    }
    else
        printf("***ERROR*** - ev_vi_get_clamps(...) cannot get board data\n"); 

    return flag;*/
}

int ev_vi_measure(int ev_chan, ev_VISettings::ev_VIMode meas_mode,float *res, int samples, double period)
{
    int sts = -1;
    double tmp;

    if(res == NULL)
        return sts;
    
    ev_ChanMap viCM;
    ev_vi_get_chan_slot(ev_chan, &viCM); //convert enVision chan to instrument slot and chan 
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

        HCOVI_RANGES measVRange;
        if(meas_mode == ev_VISettings::VOLTAGE)
        {
            ev_hcovi_get_meas_vrange(&viCM, &measVRange);

            if(F_SPECIFIED(samples))
            {
                if(F_SPECIFIED(period))
                    tmp = hcovi->MeasureAverageVoltage(viCM.slot, viCM.chan, measVRange, samples, period);
                else
                    tmp = hcovi->MeasureAverageVoltage(viCM.slot, viCM.chan, measVRange, samples);
            }
            else
                tmp = (int)hcovi->MeasureVoltage(viCM.slot, viCM.chan, measVRange);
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
    
    if(viCM->slotType == TH_SLOT_OVI || viCM->slotType == TH_SLOT_VI16)
    {
        StiVi* ovi = (StiVi *)GetIDriverPointer(viCM->slotType);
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
    }                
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
    
    if(viCM->slotType == TH_SLOT_OVI || viCM->slotType == TH_SLOT_VI16)
    {
        StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(viCM->slotType);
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
    }                
    return flag;
}


int tc_driver_vi_action_execute(evTestCh *chanList, unsigned short chanNum, ev_VIAction action, 
                         ev_VISettings *settings, float *measurement, boolean wait)
{
	wait;
    int sts = 0;

    if (vi_debug())
    {
        //vi_action_execute_dump(VI_EVTC, chanList, chanNum, action, settings, measurement, wait);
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
                ev_vi_set_force(ev_chan, settings);
                if(I_SPECIFIED(settings->Gate))
                    ev_vi_gate(ev_chan, settings->Gate);
                if(I_SPECIFIED(settings->ConnectMode))
                    ev_vi_connect(ev_chan,  settings->ConnectMode, settings->SwitchMode);
                if(I_SPECIFIED(settings->AbusMode))
                    ev_vi_connect_analog_bus(ev_chan, settings->AbusMode, settings->SwitchMode);
                if(F_SPECIFIED(settings->MeasDelay))
                    StiIDriver::Wait(settings->MeasDelay);
                sts = ev_vi_measure(ev_chan, settings->MeasMode, &measurement[i], settings->MeasAverage);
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
                ev_vi_set_force(chanList[i], &settings[i]);
                if(I_SPECIFIED(settings[i].Gate))
                    ev_vi_gate(chanList[i], settings[i].Gate);
                if(I_SPECIFIED(settings[i].ConnectMode))
                    ev_vi_connect(chanList[i],  settings[i].ConnectMode, settings[i].SwitchMode);
                if(I_SPECIFIED(settings[i].AbusMode))
                    ev_vi_connect_analog_bus(chanList[i], settings[i].AbusMode, settings[i].SwitchMode);
                if(F_SPECIFIED(settings[i].MeasDelay))
                    StiIDriver::Wait(settings[i].MeasDelay);
                sts = ev_vi_measure(chanList[i], settings[i].MeasMode, &measurement[i], settings[i].MeasAverage);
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

#else
// these routines map our class into global space

int tc_driver_vi_action_execute( 
		evTestCh *channels, 
		unsigned short num_channels, 
		ev_VIAction action, 
                ev_VISettings *vis, 
		float *measurement, 
		boolean wait )
{
    tc_driver_VI *tcd = (tc_driver_VI *)&tpa_dpr->tc_comm;
    return tcd->tc_driver_VI_action_execute( channels, num_channels, action, vis, measurement, wait);


}
#endif

#endif

void
tc_driver_VI::tc_driver_VI_Dump (int num_channels, int *channels)
{
	for( int i = 0; i < num_channels; i++ )
	{
		TR_DEBUG2(TC_DRIVERS,BIT_1,0,"channel: %d value: %d\n",i,channels[i]);
	}
}






